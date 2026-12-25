"use strict";
// Logs each battle unit's state bytes (model +5C, +5D) and flag word (model +6C0) whenever
// they change, so a player action (move, attack, wait, entering an ambush) can be matched
// with the bits it sets. Root path and unit list follow battle_stat_root / count_battle_sides.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const unitVtable = base.add(0x2718188);
const last = new Map();

function readPointer(p) {
    try { return p.readPointer(); } catch (e) { return ptr(0); }
}

function units() {
    let node = readPointer(base.add(0x3510578));
    for (const offset of [0x100, 0x78, 0x0]) {
        if (node.isNull())
            return [];
        node = readPointer(node.add(offset));
    }

    if (node.isNull())
        return [];

    const services = readPointer(node.add(0x50));
    const collection = services.isNull() ? ptr(0) : readPointer(services.add(0x108));
    if (collection.isNull())
        return [];

    const begin = readPointer(collection.add(0x20)), end = readPointer(collection.add(0x28));
    const count = end.sub(begin).toInt32() / 8;
    if (count <= 0 || count > 60)
        return [];

    const result = [];
    for (let k = 0; k < count; ++k) {
        const unit = readPointer(begin.add(k * 8));
        if (unit.isNull() || !readPointer(unit).equals(unitVtable))
            continue;
        result.push(unit);
    }

    return result;
}

function snapshot(unit) {
    const model = readPointer(unit.add(8));
    const officer = readPointer(model.add(0x60));
    const cell = readPointer(model.add(0x40));

    return {
        officer: officer.isNull() ? -1 : officer.add(8).readU16(),
        side: readPointer(readPointer(model.add(0x30))).add(0x18).readU8(),
        soldiers: model.add(0x38).readU16(),
        x: cell.isNull() ? -1 : cell.add(8).readS32(),
        y: cell.isNull() ? -1 : cell.add(0xC).readS32(),
        b5c: model.add(0x5C).readU8(),
        b5d: model.add(0x5D).readU8(),
        flags: model.add(0x6C0).readU32(),
    };
}

setInterval(() => {
    for (const unit of units()) {
        let state;
        try { state = snapshot(unit); } catch (e) { continue; }
        const key = unit.toString();
        const before = last.get(key);
        const text = `${state.b5c}/${state.b5d}/${state.flags}/${state.x},${state.y}`;
        if (before === text)
            continue;

        last.set(key, text);
        send({ event: "unit-flags", ...state, flagBits: state.flags.toString(2).padStart(9, "0") });
    }
}, 150);

send({ event: "unit-flags-ready" });
