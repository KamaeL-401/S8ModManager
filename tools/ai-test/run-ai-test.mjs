import { readFile } from "node:fs/promises";
import { createRequire } from "node:module";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";

// node run-ai-test.mjs <game pid> <rea directory> <year, 0 to keep the date> <trace|quiet> <scenario, 0 for 195> <months of demo play, 0 to measure one month>
// Prints one JSON line per event; ends when the month has been measured.
const [pid, moduleDirectory, year, trace, scenario, demo] = process.argv.slice(2);
const fixture = { year: Number(year) || 0, trace: trace === "trace", demo: Number(demo) || 0, bare: Number(process.env.S8_DEMO_BARE) || 0, player: Number(process.env.S8_DEMO_PLAYER) || 0, officer: Number(process.env.S8_DEMO_OFFICER) || 0, real: Number(process.env.S8_DEMO_REAL) || 0, seed: Number(process.env.S8_DEMO_SEED) || 0,
    // S8_DEMO_PROBE: a JSON file of function addresses (RVA) to watch for what makes a ruler lose his force.
    watchCity: Number(process.env.S8_DEMO_WATCH_CITY) || 0,
    probe: process.env.S8_DEMO_PROBE ? JSON.parse(await readFile(process.env.S8_DEMO_PROBE, 'utf8')) : [], timeoutMs: Number(demo) ? 2_700_000 : 900_000 };
const measuring = fixture.demo ? "ai-demo.js" : "ai-month.js";
const resolveModule = createRequire(pathToFileURL(resolve(moduleDirectory, "package.json")));
const { attach } = await import(pathToFileURL(resolveModule.resolve("frida")));
const session = await attach(Number(pid));
let finish;
const done = new Promise(resolve => { finish = resolve; });
const timeout = setTimeout(() => finish("시험 시간이 초과됐습니다."), fixture.timeoutMs ?? 240_000);
session.detached.connect(() => finish("게임이 닫혔습니다."));

for (const file of [measuring, "../battle-test/start-fresh-scenario.js"]) {
    const source = await readFile(new URL(file, import.meta.url), "utf8");
    const script = await session.createScript(file === measuring
        ? '"use strict"; const fixture = ' + JSON.stringify(fixture) + ";\n" + source
        : '"use strict"; globalThis.s8Scenario = ' + (Number(scenario) || 0) + "; globalThis.s8Demo = " + (fixture.demo > 0 && !fixture.real) + "; globalThis.s8FreePlayer = " + (fixture.real > 0) +
            ";\n" + source, { name: file });
    script.message.connect(message => {
        if (message.type !== "send") {
            console.log(JSON.stringify({ event: "script-error", file, message }));
            finish("스크립트 오류");
            return;
        }
        console.log(JSON.stringify(message.payload));
        if (message.payload.event === "ai-test-result" || message.payload.event === "ai-test-failed")
            finish();
    });
    await script.load();
}

const problem = await done;
clearTimeout(timeout);
if (problem)
    console.log(JSON.stringify({ event: "ai-test-ended", problem }));
if (!session.isDetached)
    await session.detach();
process.exit(problem ? 1 : 0);
