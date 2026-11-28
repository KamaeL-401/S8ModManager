import { readFileSync, readdirSync, existsSync, unlinkSync } from "node:fs";
import { createRequire } from "node:module";
import { resolve } from "node:path";
import { pathToFileURL, fileURLToPath } from "node:url";
// 사용: node run-sets.mjs <게임 pid> <rea 폴더>. sets/<시설>/<조각>.g1t 를 모두 보낸다. stop.flag 로 뗀다.
const [pid, rea] = process.argv.slice(2);
const req = createRequire(pathToFileURL(resolve(rea, "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const here = new URL(".", import.meta.url);
const session = await attach(Number(pid));
const script = await session.createScript(readFileSync(new URL("icon-sets.js", here), "utf8"), { name: "icon-sets" });
script.message.connect(m => console.log(JSON.stringify(m.type === "send" ? m.payload : m)));
await script.load();
const root = fileURLToPath(new URL("sets/", here));
const files = [];
for (const set of readdirSync(root)) for (const f of readdirSync(resolve(root, set))) if (f.endsWith(".g1t")) files.push([set + "/" + f.slice(0, -4), resolve(root, set, f)]);
files.forEach(([key, path], i) => script.post({ type: "picture", key, last: i === files.length - 1 }, readFileSync(path)));
setInterval(() => {
  if (existsSync(new URL("stop.flag", here))) {
    unlinkSync(new URL("stop.flag", here));
    script.unload().then(() => session.detach());
  }
}, 500);
await new Promise(r => session.detached.connect(r));
console.log(JSON.stringify({ event: "detached" }));
process.exit(0);
