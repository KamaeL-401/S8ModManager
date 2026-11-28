import { readFileSync, existsSync, unlinkSync } from "node:fs";
import { createRequire } from "node:module";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
// 사용: node run-layers.mjs <게임 pid> <rea 폴더>. 같은 폴더의 mk-*.g1t 여섯 장을 보낸다. stop.flag 로 뗀다.
const [pid, rea] = process.argv.slice(2);
const req = createRequire(pathToFileURL(resolve(rea, "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const here = new URL(".", import.meta.url);
const session = await attach(Number(pid));
const script = await session.createScript(readFileSync(new URL("icon-layers.js", here), "utf8"), { name: "icon-layers" });
script.message.connect(m => console.log(JSON.stringify(m.type === "send" ? m.payload : m)));
await script.load();
if (process.env.EXTRA) script.post({ type: "slots", list: JSON.parse(process.env.EXTRA) });
const keys = ["text-normal", "text-hi", "text-dim", "base-normal", "base-hi", "base-dim", ...(process.env.KEYS ? process.env.KEYS.split(",") : [])];
keys.forEach((k, i) => script.post({ type: "picture", key: k, last: i === keys.length - 1 }, readFileSync(new URL(`mk-${k}.g1t`, here))));
setInterval(() => {
  if (existsSync(new URL("stop.flag", here))) {
    unlinkSync(new URL("stop.flag", here));
    script.unload().then(() => session.detach());
  }
}, 500);
await new Promise(r => session.detached.connect(r));
console.log(JSON.stringify({ event: "detached" }));
process.exit(0);
