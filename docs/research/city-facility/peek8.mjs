import { createRequire } from "node:module"; import { resolve } from "node:path"; import { pathToFileURL } from "node:url";
const req = createRequire(pathToFileURL(resolve("C:/Users/lance/Downloads/rea", "package.json")));
const { attach } = await import(pathToFileURL(req.resolve("frida")));
const s = await attach(Number(process.env.PID));
const sc = await s.createScript(`
const ps=${JSON.stringify(process.argv.slice(2))}.map(x=>ptr(x));
const h=v=>v.toString(16);
send(ps.map(p=>{ const ic=p.add(0x1E0).readPointer(), mn=p.add(0x1D8).readPointer();
 return [p.toString().slice(-5), "288="+p.add(0x288).readS32(), "2a8="+h(p.add(0x2A8).readU16()), "40="+h(p.add(0x40).readU32()), "10="+p.add(0x10).readS32(), "14="+p.add(0x14).readS32(), "8="+p.add(8).readPointer().toString().slice(-6), "68="+(p.add(0x68).readPointer().isNull()?"0":h(p.add(0x68).readPointer().readU32())),
  "ic1a0="+ic.add(0x1A0).readU32(), "ic40="+h(ic.add(0x40).readU32()), "ic68="+(ic.add(0x68).readPointer().isNull()?"0":h(ic.add(0x68).readPointer().readU32())), "ic2b0="+h(ic.add(0x2B0).readU32()), "mn40="+h(mn.add(0x40).readU32()), "mn2b0="+mn.add(0x2B0).readU32(), "mn68="+(mn.add(0x68).readPointer().isNull()?"0":h(mn.add(0x68).readPointer().readU32()))].join(" "); }));`);
sc.message.connect(m=>console.log(JSON.stringify(m.payload||m)));
await sc.load(); await sc.unload(); await s.detach();
