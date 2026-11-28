import { readFile, writeFile, existsSync } from "node:fs";
import { readFile as rf } from "node:fs/promises";
import { createRequire } from "node:module";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
// 사용: node run-facility.mjs <게임 pid> <rea 폴더>. 파일 click.flag 가 생기면 눌림을 흉내 낸다.
const [pid, rea] = process.argv.slice(2);
const req = createRequire(pathToFileURL(resolve(rea, "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const session = await attach(Number(pid));
const repo = "C:/Users/lance/source/S8ModManager/tools/battle-test/";
const here = new URL(".", import.meta.url);
const names = (process.env.SCRIPT || "facility-probe.js").split(",");
const sources = [];
for (const nm of names) sources.push([nm, await rf(new URL(nm, here), "utf8")]);
let probe, scripts = [];
for (const [name, source] of sources) {
  const script = await session.createScript(source, { name });
  script.message.connect(m => console.log(JSON.stringify(m.type === "send" ? m.payload : m)));
  await script.load();
  scripts.push(script);
  probe ??= script;
}
if (process.env.PICTURE) probe.post({ type: "picture" }, (await import("node:fs")).readFileSync(new URL(process.env.PICTURE, here)));
if (process.env.ADOPT) probe.post(process.env.ADOPT.startsWith("{") ? Object.assign({ type: "adopt" }, JSON.parse(process.env.ADOPT)) : { type: "adopt", panel: process.env.ADOPT, fill: Number(process.env.FILL || 0) });
const flag = new URL("click.flag", here);
setInterval(() => {
  if (existsSync(flag)) {
    import("node:fs").then(fs => fs.unlinkSync(flag));
    probe.post({ type: "click" });
    console.log(JSON.stringify({ event: "click-posted" }));
  }
  // stop.flag 가 생기면 가로채기를 정상적으로 떼고 끝낸다(강제 종료 금지).
  if (existsSync(new URL("stop.flag", here))) {
    import("node:fs").then(fs => fs.unlinkSync(new URL("stop.flag", here)));
    Promise.all(scripts.map(x => x.unload())).then(() => session.detach());
  }
}, 500);
await new Promise(r => session.detached.connect(r));
console.log(JSON.stringify({ event: "detached" }));
process.exit(0);
