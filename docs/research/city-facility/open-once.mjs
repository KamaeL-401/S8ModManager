import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(Number(process.env.PID));
const sc = await s.createScript(`
const b=Process.getModuleByName("SAN8RPK.exe").base;
const open=new NativeFunction(b.add(0x1EDF240),"void",["pointer"]);
const ps=${JSON.stringify(process.argv.slice(2))}.map(x=>ptr(x)); let done=false;
const h=Interceptor.attach(b.add(0x16B04B0),{onEnter(){ if(done) return; done=true;
  try { for (const p of ps) open(p); send({opened: ps.length}); } catch(e) { send({err:String(e)}); } }});
setTimeout(()=>h.detach(),3000);`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await new Promise(r=>setTimeout(r,3500)); await sc.unload(); await s.detach();
