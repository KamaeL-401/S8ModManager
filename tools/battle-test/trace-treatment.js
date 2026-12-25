"use strict";

const game = Process.getModuleByName("SAN8RPK.exe");
const unitTable = game.base.add(0x2718188);
const soldiers = new NativeFunction(game.base.add(0x1E3A8D0), "uint", ["pointer"]);
const activeStatus = new NativeFunction(game.base.add(0x1E2B3E0), "pointer", ["pointer"]);
const hasStatus = new NativeFunction(game.base.add(0x1E27D60), "bool", ["pointer", "uint8"]);
let sequence = 0;

function officerIds(model) {
    const officers = [];
    for (let i = 0; i < 3; ++i) {
        const officer = model.add(0x60 + i * Process.pointerSize).readPointer();
        if (!officer.isNull())
            officers.push(officer.add(8).readU16());
    }

    return officers;
}

function snapshot(root, caster) {
    const collection = root.add(0x50).readPointer().add(0x108).readPointer();
    const begin = collection.add(0x20).readPointer();
    const end = collection.add(0x28).readPointer();
    const count = end.sub(begin).toInt32() / Process.pointerSize;
    if (!Number.isInteger(count) || count < 0 || count > 60)
        throw new Error("전투 부대 목록의 길이가 범위를 벗어났습니다.");

    const units = [];
    for (let i = 0; i < count; ++i) {
        const unit = begin.add(i * Process.pointerSize).readPointer();
        if (unit.isNull() || !unit.readPointer().equals(unitTable))
            continue;

        const model = unit.add(8).readPointer();
        const tile = model.add(0x40).readPointer();
        const statuses = model.add(0x228);
        const abnormal = activeStatus(statuses);
        units.push({
            unit: unit.toString(),
            caster: unit.equals(caster),
            officers: officerIds(model),
            soldiers: soldiers(unit),
            status: abnormal.isNull() ? null : {
                kind: abnormal.add(8).readU8(),
                turns: abnormal.add(0x18).readU32(),
            },
            cell: tile.isNull() ? null : [tile.add(8).readS32(), tile.add(12).readS32()],
            cellOnFire: !tile.isNull() && tile.add(0x38).readU8() !== 0,
            unitBurning: hasStatus(statuses, 4),
        });
    }

    return units;
}

// Observe the command wrapper so the inner game's return-address checks stay intact.
Interceptor.attach(game.base.add(0x1E0FCF0), {
    onEnter(args) {
        const tactic = args[0].readPointer();
        if (tactic.add(8).readU16() !== 29)
            return;

        const caster = args[1];
        const root = caster.add(8).readPointer().add(0x10).readPointer().readPointer();
        const center = [args[2].readS32(), args[2].add(4).readS32()];
        const caller = this.returnAddress.sub(game.base).toString();
        this.treatment = { sequence: ++sequence, root, caster, center, caller, before: snapshot(root, caster) };
    },
    onLeave(result) {
        if (!this.treatment)
            return;
        const { sequence, root, caster, center, caller, before } = this.treatment;
        send({
            event: "treatment",
            sequence,
            center,
            caller,
            result: result.toInt32() & 0xff,
            before,
            after: snapshot(root, caster),
        });
    },
});
send({ event: "treatment-trace-ready" });
