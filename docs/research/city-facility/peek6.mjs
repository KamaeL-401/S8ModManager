import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(51600);
const sc = await s.createScript(`
const owner=ptr("0x173d833c040");
const ps=[]; for(let i=0;i<10;i++) ps.push(owner.add(0x210+i*8).readPointer());
ps.push(ptr("0x173d83fe610"), ptr("0x173d8404110"));
send(ps.map((p,i)=>({i, p:p.toString(), fac:p.add(0x294).readU8(), s290:p.add(0x290).readS32(), x:p.add(0x20).readS32(), y:p.add(0x24).readS32(), vis:p.add(0x104).readU32().toString(16), menu:p.add(0x29C).readU8(), open:p.add(0x1E0).readPointer().add(0x1C8).readU32()})));`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await sc.unload(); await s.detach();
