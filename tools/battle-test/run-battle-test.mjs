import { readFile } from "node:fs/promises";
import { createRequire } from "node:module";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";

const [pid, moduleDirectory, fixturePath] = process.argv.slice(2);
const gamePid = Number(pid);
const observeMarch = fixturePath === "--observe-march";
let session;
let ready = false;
let fixtureReady = false;
let failStartup;
const failed = new Promise((_, reject) => { failStartup = reject; });
// Script loading can report an error before the host reaches its wait.
failed.catch(() => {});
const timeout = setTimeout(() => failStartup(new Error("시험 전투 준비 시간이 초과됐습니다.")), 120_000);
process.once("SIGINT", () => {
    if (!ready || !fixtureReady)
        failStartup(new Error("시험 전투 준비를 취소했습니다."));
    else
        session.detach();
});

try {
    const fixture = observeMarch ? { traceMarchTroops: true } :
        JSON.parse((await readFile(fixturePath, "utf8")).replace(/^\uFEFF/, ""));
    const setupTreatment = !observeMarch && fixture.setup !== "battle";
    const resolveModule = createRequire(pathToFileURL(resolve(moduleDirectory, "package.json")));
    const { attach } = await import(pathToFileURL(resolveModule.resolve("frida")));
    session = await attach(gamePid);
    const detached = new Promise(resolve => session.detached.connect(resolve));
    const scripts = setupTreatment ? ["trace-treatment.js", "prepare-treatment.js"] : [];
    if (fixture.traceMarchTroops)
        scripts.push("trace-march-troops.js");
    if (fixture.traceUnitFlags)
        scripts.push("trace-unit-flags.js");
    if (!observeMarch)
        scripts.push("enter-fresh-battle.js", "start-fresh-scenario.js");
    fixtureReady = !setupTreatment;
    for (const file of scripts) {
        const source = await readFile(new URL(file, import.meta.url), "utf8");
        const setup = file === "prepare-treatment.js" || file === "enter-fresh-battle.js";
        const script = await session.createScript(setup
            ? '"use strict"; const automatic = true; const fixture = ' + JSON.stringify(fixture) + ";\n" + source
            : source, { name: file });
        script.message.connect(message => {
            if (message.type === "send") {
                const { payload } = message;
                console.log(JSON.stringify(payload));
                ready ||= payload.event === "battle-ready";
                fixtureReady ||= payload.event === "treatment-fixture-ready";
                if (ready && fixtureReady)
                    clearTimeout(timeout);
            } else {
                console.error(JSON.stringify(message));
                if (!ready || !fixtureReady)
                    failStartup(new Error("시험 전투 준비 중 오류가 발생했습니다. " + file));
            }
        });
        await script.load();
    }
    if (observeMarch) {
        ready = true;
        clearTimeout(timeout);
        console.log(JSON.stringify({ event: "march-observer-ready", pid: gamePid }));
    }
    await Promise.race([detached, failed]);
    if (!ready || !fixtureReady)
        throw new Error("시험 전투 준비를 마치기 전에 게임이 닫혔습니다.");
} catch (error) {
    // The launcher owns this process. Stop it if setup left temporary patches installed.
    if (!observeMarch && (!ready || !fixtureReady) && (!session || !session.isDetached))
        process.kill(gamePid);
    throw error;
} finally {
    clearTimeout(timeout);
    if (session && !session.isDetached)
        await session.detach();
}
