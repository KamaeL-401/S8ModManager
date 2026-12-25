"use strict";

// Prepend const fixture = <treatment.json>; when loading this development probe.
const moduleBase = Process.getModuleByName("SAN8RPK.exe").base;
const makeCall = (rva, result, args) => new NativeFunction(moduleBase.add(rva), result, args);
const setSoldiers = makeCall(0x1E3A880, "void", ["pointer", "uint"]);
const getSoldiers = makeCall(0x1E3A8D0, "uint", ["pointer"]);
const ignite = makeCall(0x1E4AA20, "void", ["pointer", "pointer"]);

for (const [key, min, max] of [
    ["caster", 0, 65535], ["target", 0, 65535], ["burningAlly", 0, 65535],
    ["trait", 1, 254], ["targetSoldiers", 1, 65535], ["allySoldiers", 1, 65535], ["rank", 1, 3],
]) {
    const value = fixture[key];
    if (value === undefined && (key === "target" || key === "burningAlly"))
        continue;
    if (!Number.isInteger(value) || value < min || value > max)
        throw new Error("시험 설정값 범위 오류: " + key);
}

function distance(a, b) {
    const dx = a.add(8).readS32() - b.add(8).readS32();
    const dy = a.add(12).readS32() - b.add(12).readS32();
    return Math.max(Math.abs(dx), Math.abs(dy), Math.abs(dx + dy));
}

function applyFixture(root) {
    const services = root.add(0x50).readPointer();
    const collection = services.add(0x108).readPointer();
    const unitsEnd = collection.add(0x28).readPointer();
    const units = new Map();

    for (let p = collection.add(0x20).readPointer(); p.compare(unitsEnd) < 0; p = p.add(8)) {
        const unit = p.readPointer();
        if (!unit.readPointer().equals(moduleBase.add(0x2718188)))
            continue;

        const model = unit.add(8).readPointer();
        const tile = model.add(0x40).readPointer();
        const officer = model.add(0x60).readPointer();
        units.set(officer.add(8).readU16(), { unit, model, tile, officer });
    }

    const caster = units.get(fixture.caster);
    if (!caster || caster.tile.isNull())
        throw new Error("시험 전투에서 치료를 쓸 장수를 찾을 수 없습니다.");

    for (const { officer, x, y } of fixture.placement ?? []) {
        const tile = units.get(officer)?.tile;
        if (!tile || tile.isNull() || tile.add(8).readS32() !== x || tile.add(12).readS32() !== y)
            throw new Error("첫 차례에서 지정한 배치 좌표가 유지되지 않았습니다. " + officer);
    }

    const side = makeCall(0x1E3A710, "uint8", ["pointer"]);
    const casterSide = side(caster.unit);
    const allies = [...units.values()].filter(unit => !unit.tile.isNull() && side(unit.unit) === casterSide);
    const candidates = key => fixture[key] === undefined
        ? allies.filter(unit => unit !== caster)
        : allies.filter(unit => unit === units.get(fixture[key]));
    const fireCandidates = candidates("burningAlly");
    const targets = candidates("target").sort((a, b) => distance(a.tile, caster.tile) - distance(b.tile, caster.tile));
    let target;
    let ally;

    for (const candidate of targets) {
        ally = fireCandidates.find(unit => distance(unit.tile, candidate.tile) === 1);
        if (ally) {
            target = candidate;
            break;
        }
    }

    if (!target)
        throw new Error("시험 배치에서 서로 이웃한 치료 대상과 발화 아군을 찾을 수 없습니다.");

    const world = moduleBase.add(0x2E98BC8).readPointer();
    const trait = world.add(0x57A4D0 + fixture.trait * 8).readPointer();
    const treatment = world.add(0x5454D8 + 29 * 8).readPointer();
    if (trait.isNull() || treatment.isNull() || treatment.add(8).readU16() !== 29)
        throw new Error("시험 기재나 치료 전법을 찾을 수 없습니다.");

    const list = caster.model.add(0x5D0);
    const begin = list.add(8).readPointer();
    const end = list.add(0x10).readPointer();
    let entry = begin;
    while (!entry.equals(end) && !entry.readPointer().equals(treatment))
        entry = entry.add(0x28);

    if (entry.equals(end)) {
        const index = end.sub(begin).toInt32() / 0x28;
        if (end.equals(list.add(0x18).readPointer())) {
            entry = makeCall(0x75AA50, "pointer", ["pointer", "pointer"])(list.add(8), end);
        } else {
            entry.writeByteArray(new Uint8Array(0x28).buffer);
            list.add(0x10).writePointer(end.add(0x28));
        }

        entry.writePointer(treatment);
        entry.add(0xC).writeU32(index);
    }

    entry.add(8).writeU32(fixture.rank);
    entry.add(0x10).writeU32(1);
    caster.officer.add(0x88).writePointer(trait);
    setSoldiers(target.unit, fixture.targetSoldiers);
    setSoldiers(ally.unit, fixture.allySoldiers);
    ignite(services.add(0x100).readPointer(), ally.tile);

    const fireDirection = Memory.alloc(0x20);
    makeCall(0x1D645B0, "pointer", ["pointer"])(fireDirection);
    makeCall(0x1D64560, "void", ["pointer", "pointer", "pointer"])(
        fireDirection, ally.model.add(0x10).readPointer(), ally.tile.readPointer());
    makeCall(0x1D64510, "void", ["pointer"])(fireDirection);

    const snapshot = ({ unit, tile, officer }) => ({
        officer: officer.add(8).readU16(),
        cell: [tile.add(8).readS32(), tile.add(12).readS32()],
        soldiers: getSoldiers(unit),
        cellOnFire: tile.add(0x38).readU8() !== 0,
    });
    const before = { target: snapshot(target), ally: snapshot(ally) };
    if (!before.ally.cellOnFire)
        throw new Error("아군 칸에 불이 붙지 않았습니다.");

    send({ event: "treatment-fixture-ready", caster: fixture.caster, trait: fixture.trait,
        fireDirection: fireDirection.add(0x18).readU32(), before });
}

if (typeof automatic !== "undefined" && automatic) {
    const command = Interceptor.attach(moduleBase.add(0x1D7A180), {
        onEnter(args) {
            command.detach();
            applyFixture(args[0].add(0x18).readPointer().readPointer());
        },
    });
} else {
    // Manual attachment starts from an existing player's command screen.
    const session = moduleBase.add(0x3510578).readPointer().add(0x100).readPointer().add(0x78).readPointer();
    const root = session.readPointer();
    const once = Interceptor.attach(moduleBase.add(0x685690), {
        onEnter() {
            once.detach();
            if (root.isNull() || !session.readPointer().equals(root))
                throw new Error("시험 전투가 바뀌었습니다.");
            applyFixture(root);
        },
    });
}

send({ event: "treatment-fixture-armed" });
