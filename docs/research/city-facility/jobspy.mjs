import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(Number(process.env.PID));
const sc = await s.createScript(`
const b=Process.getModuleByName("SAN8RPK.exe").base; const r=a=>{try{return a.sub(b).toString(16)}catch(e){return "?"}};
const seen={}; const hs=[];
for (const f of [0xB15DB0, 0xB15E80]) hs.push(Interceptor.attach(b.add(f),{onEnter(a){ const k=f.toString(16); seen[k]=(seen[k]||0)+1; if(seen[k]>3) return;
  const o=a[0]; const t=o.add(0xF0).readPointer(); const vt=t.isNull()?NULL:t.readPointer();
  send({f:k, obj:o.toString(), task:t.toString(), vt:r(vt), v28:vt.isNull()?0:r(vt.add(0x28).readPointer()), v30:vt.isNull()?0:r(vt.add(0x30).readPointer()), v70:vt.isNull()?0:r(vt.add(0x70).readPointer()), va0:vt.isNull()?0:r(vt.add(0xa0).readPointer()), vb8:vt.isNull()?0:r(vt.add(0xb8).readPointer()), ret:r(this.returnAddress)}); }}));
setTimeout(()=>{ send({counts:seen}); hs.forEach(h=>h.detach()); }, 2500);`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await new Promise(r=>setTimeout(r,3000)); await sc.unload(); await s.detach();
