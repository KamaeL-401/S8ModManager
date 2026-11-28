import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(51600);
const sc = await s.createScript(`
const m=Process.getModuleByName("SAN8RPK.exe");
const name=a=>{ if(m.base.compare(a)<=0 && a.compare(m.base.add(m.size))<0) return "exe+"+a.sub(m.base).toString(16); const md=Process.findModuleByAddress(a); return md?md.name+"+"+a.sub(md.base).toString(16):a.toString(); };
const rows=[]; for (const t of Process.enumerateThreads()){ let bt=[]; try{ bt=Thread.backtrace(t.context, Backtracer.FUZZY).slice(0,40).map(name);}catch(e){bt=[String(e)];} if (t.id===22744) rows.push([t.id, name(t.context.pc), bt]); }
send(rows);`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await sc.unload(); await s.detach();
