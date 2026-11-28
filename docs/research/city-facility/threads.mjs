import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(51600);
const sc = await s.createScript(`
const m=Process.getModuleByName("SAN8RPK.exe"); const out={};
for (let k=0;k<5;k++){ for (const t of Process.enumerateThreads()){ const pc=t.context.pc; const r=m.base.compare(pc)<=0 && pc.compare(m.base.add(m.size))<0 ? "exe+"+pc.sub(m.base).toString(16) : (Process.findModuleByAddress(pc)||{name:"?"}).name; (out[t.id]=out[t.id]||[]).push(r+(t.state==="running"?"*":"")); } Thread.sleep(0.05);}
send(Object.entries(out).filter(([id,v])=>v.some(x=>x.startsWith("exe+")||x.endsWith("*"))));`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await sc.unload(); await s.detach();
