"use strict";
const m = Process.getModuleByName("SAN8RPK.exe");
const nm = a => { try { if (m.base.compare(a) <= 0 && a.compare(m.base.add(m.size)) < 0) return "exe+" + a.sub(m.base).toString(16); const d = Process.findModuleByAddress(a); return d ? d.name + "+" + a.sub(d.base).toString(16) : a.toString(); } catch (e) { return "?"; } };
const ps = __PANELS__.map(x => ptr(x));
const objs = [];
for (const p of ps) {
    objs.push(["panel", p]);
    for (const [n, o] of [["menu", 0x1D8], ["icon", 0x1E0], ["e8", 0x1E8], ["f0", 0x1F0], ["f8", 0x1F8], ["200", 0x200], ["208", 0x208]]) { const c = p.add(o).readPointer(); if (!c.isNull()) objs.push([n, c]); }
    const menu = p.add(0x1D8).readPointer();
    for (let i = 0; i < 8; ++i) { const b = menu.add(0x1A0 + i * 8).readPointer(); if (!b.isNull()) objs.push(["btn" + i, b]); }
}
const ranges = objs.map(([, b]) => ({ base: b, size: 0x2C0 }));
const seen = {}; let hits = 0;
function arm() { try { MemoryAccessMonitor.disable(); } catch (e) {} MemoryAccessMonitor.enable(ranges, { onAccess(d) {
    const [name, b] = objs[d.rangeIndex]; const off = d.address.sub(b).toInt32();
    if (off < 0 || off >= 0x2C0) return;
    const from = nm(d.from); const k = name + from + "@" + off.toString(16);
    if (seen[k]) return; seen[k] = 1;
    if (++hits <= 80) send({ event: "touch", obj: name, off: off.toString(16), op: d.operation, from, tid: Process.getCurrentThreadId() });
} }); }

arm();
send({ event: "memwatch-loaded", objs: objs.length });
