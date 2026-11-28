import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(Number(process.env.PID));
const sc = await s.createScript(`const sp=ptr("${process.argv[2]}"); let r=null; for (const off of [0x240,0x248,0x250]) { const o=sp.add(off).readPointer(); try { if (o.add(0x210).readPointer().equals(sp)) r=o.toString(); } catch(e){} } send(r);`);
sc.message.connect(m=>console.log(m.payload));
await sc.load(); await sc.unload(); await s.detach();
