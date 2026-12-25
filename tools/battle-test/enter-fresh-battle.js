"use strict";

const base = Process.getModuleByName("SAN8RPK.exe").base;
const call = (rva, result, args) => new NativeFunction(base.add(rva), result, args, { traps: "all" });
const manager = call(0xF0B0, "pointer", []);
const worldAddress = base.add(0x2E98BC8);
const patches = [];
const hooks = [];
let departed = false;
let councilSince = 0;
const placement = fixture.placement ?? [];
const types = fixture.sortieTypes ?? [];

if (!Array.isArray(types) || types.some(row => !Number.isInteger(row?.officer) ||
    row.officer < 1 || row.officer > 65535 || !Number.isInteger(row.id) || row.id < 17 || row.id > 20))
    throw new Error("장수와 공용 병종 번호 17~20번을 지정하세요.");
const assigned = new Map(types.map(({ officer, id }) => [officer, id]));
if (assigned.size !== types.length) throw new Error("병종 시험 장수가 중복됩니다.");

const traitAssignments = fixture.traitAssignments ?? [];
if (!Array.isArray(traitAssignments) || traitAssignments.some(({ officer, slot, trait }) =>
    !Number.isInteger(officer) || officer < 0 || officer > 65535 ||
    !Number.isInteger(slot) || slot < 1 || slot > 3 ||
    !Number.isInteger(trait) || trait < 1 || trait > 254))
    throw new Error("출진 전 기재 배정 설정이 잘못됐습니다.");
const officerIds = new Set();
const destinations = new Set();

if (!Array.isArray(placement))
    throw new Error("배치 설정은 목록이어야 합니다.");

for (const entry of placement) {
    const { officer, x, y, side = 0, ambush = false } = entry ?? {};
    if (![officer, x, y].every(Number.isSafeInteger) || officer < 0 || officer > 65535 ||
        ![0, 1].includes(side) || typeof ambush !== "boolean")
        throw new Error("배치에는 장수 번호, 정수 칸 좌표, 올바른 진영이 필요합니다.");

    const cell = x + "," + y;
    if (officerIds.has(officer) || destinations.has(cell))
        throw new Error("배치에서 장수나 목적지가 겹칩니다.");

    officerIds.add(officer);
    destinations.add(cell);
}

function patchCalls(sites) {
    for (const [rva, original] of sites) {
        const bytes = new Uint8Array(base.add(rva).readByteArray(original.length));
        if (!original.every((byte, index) => bytes[index] === byte))
            throw new Error("시험 전투가 지원하는 실행 파일과 명령이 다릅니다. " + rva.toString(16));
    }

    for (const [rva, original, replacement] of sites) {
        const address = base.add(rva);
        Memory.patchCode(address, original.length, writable => writable.writeByteArray(replacement));
        patches.push([address, original]);
    }
}

function cleanup() {
    for (const [address, original] of patches.splice(0).reverse()) {
        // The disposable process must keep the tutorial option off during the first turn.
        if (!address.equals(base.add(0x152872F)))
            Memory.patchCode(address, original.length, writable => writable.writeByteArray(original));
    }

    for (const hook of hooks.splice(0))
        hook.detach();
}

let advancing = false;
const frame = Interceptor.attach(base.add(0x685690), {
    onEnter() {
        const world = worldAddress.readPointer();
        if (world.isNull())
            return;

        const player = world.add(0xE0).readPointer();
        if (player.isNull())
            return;

        if (!advancing) {
            patchCalls([
                // Skip the fresh-scenario advisor prompts and select the tutorial-disabled branch.
                [0x150FA07, [0x0f, 0x84, 0x41, 1, 0, 0], [0xe9, 0x42, 1, 0, 0, 0x90]],
                [0x150FBC8, [0x75, 7], [0x90, 0x90]],
                [0x150FF0B, [0xe8, 0x50, 0xb4, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x151020A, [0xe8, 0x51, 0xb1, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x15103EA, [0xe8, 0x71, 0xaf, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x151050E, [0xe8, 0x4d, 0xae, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x15106A1, [0xe8, 0xba, 0xac, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x152872F, [0xe8, 0xec, 0x1c, 0x2c, 0x00], [0xb8, 1, 0, 0, 0]],
                // Advance stock event pages and the voiced scenario prologue.
                [0x1CA27E1, [0xe8, 0x8a, 0xf5, 0x90, 0xfe], [0xb8, 1, 0, 0, 0]],
                [0x66AD71, [0x0f, 0x85, 0xbc, 2, 0, 0], [0xe9, 0xbd, 2, 0, 0, 0x90]],
                [0x66B0A5, [0xe8, 0x66, 0xb6, 0x9a, 0xff], [0xb8, 1, 0, 0, 0]],
            ]);
            advancing = true;
        }

        const states = manager();
        const count = states.add(0x10).readU32();
        if (!count)
            return;

        const top = states.add(0x20).readPointer().add((count - 1) * 8).readPointer();
        if (!top.readPointer().equals(base.add(0x269D3D0)))
            return;

        councilSince ||= Date.now();
        if (Date.now() - councilSince < 4000)
            return;

        frame.detach();
        const source = world.add(0x546808 + 14 * 8).readPointer();
        const destination = world.add(0x546808 + 12 * 8).readPointer();
        const changes = traitAssignments.map(({ officer, slot, trait }) => {
            const person = world.add(0x21BDF0 + officer * 8).readPointer();
            const personality = world.add(0x57A4D0 + trait * 8).readPointer();
            if (person.isNull() || person.add(8).readU16() !== officer ||
                personality.isNull() || personality.add(8).readU16() !== trait)
                throw new Error("출진 전에 배정할 장수 또는 기재를 찾을 수 없습니다. " + officer + "/" + trait);

            return [person.add(0x88 + (slot - 1) * 8), personality];
        });
        for (const [slot, personality] of changes)
            slot.writePointer(personality);
        if (changes.length)
            send({ event: "sortie-traits-assigned", assignments: traitAssignments });

        const packet = Memory.alloc(0x380);
        const formation = packet.add(0x18);
        patchCalls([
            // Select native auto formation, skip two departure messages, accept manual control.
            [0x194A33B, [0xe8, 0xa0, 0xcb, 0xdf, 0xff], [0x31, 0xc0, 0x90, 0x90, 0x90]],
            [0x194AD5D, [0xe8, 0x1e, 0x91, 0x76, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
            [0x18F78D7, [0xe8, 0x84, 0x84, 0x71, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
            [0x18F7F9D, [0xe8, 0x6e, 0xe7, 0x71, 0xfe], [0xb8, 1, 0, 0, 0]],
        ]);
        call(0xEA4A0, "void", ["pointer"])(packet);

        try {
            packet.writePointer(player);
            packet.add(8).writePointer(destination);
            packet.add(0x10).writePointer(call(0x17121D0, "pointer", ["pointer"])(destination));
            formation.writePointer(source);
            formation.add(0x10).writePointer(destination);
            call(0x1899D10, "void", ["pointer", "uint8"])(formation, 1);
            call(0x1899E30, "void", ["pointer"])(formation);
            call(0x189B9D0, "uint8", ["pointer"])(formation);

            departed = true;
            send({ event: "battle-departure", source: 14, destination: 12 });

            // 출진 처리는 안에서 C++ 예외를 던지고 게임이 받는다. 기본(steal)은 Frida 가 먼저 가로채
            // 「system error」로 멈추므로 게임의 처리기로 흘려보낸다.
            new NativeFunction(base.add(0x194A050), "uint8", ["pointer"], { exceptions: "propagate" })(packet);
        } finally {
            call(0x1228DA4, "void", ["pointer", "size_t", "size_t", "pointer"])(
                packet.add(0x48), 0x48, 10, base.add(0x189E780));
        }
    },
});
hooks.push(frame);

hooks.push(Interceptor.attach(base.add(0x7608D0), {
    onEnter(args) {
        if (!departed || !this.returnAddress.equals(base.add(0x1E6E9A5)))
            return;
        send({ event: "direct-meeting-transition", from: args[1].toInt32(), to: 12 });
        args[1] = ptr(12);
    },
}));

if (placement.length || assigned.size) {
    const setCell = call(0x1E3C740, "void", ["pointer", "pointer"]);
    const setAmbush = call(0x1E3C7E0, "void", ["pointer", "uint8"]);
    const getSide = call(0x1E3A710, "uint8", ["pointer"]);
    const initialize = Interceptor.attach(base.add(0x1D8B080), {
        onEnter(args) {
            const state = args[0];
            const dialog = state.add(0x38).readPointer();
            if (dialog.isNull() || dialog.add(0x1A4).readU32() !== 3)
                return;

            initialize.detach();
            const root = state.add(0x18).readPointer().readPointer();
            const services = root.add(0x50).readPointer();
            const collection = services.add(0x108).readPointer();
            const board = services.add(0x18).readPointer();
            const tiles = board.add(0x1A0).readPointer();
            const count = board.add(0x198).readU32();
            const cells = new Map();

            for (let index = 0; index < count; ++index) {
                const cell = tiles.add(index * 0x40);
                if (!cell.add(0x10).readPointer().isNull())
                    cells.set(cell.add(8).readS32() + "," + cell.add(12).readS32(), cell);
            }

            const end = collection.add(0x28).readPointer();
            const units = new Map();

            for (let item = collection.add(0x20).readPointer(); item.compare(end) < 0; item = item.add(8)) {
                const unit = item.readPointer();
                if (!unit.readPointer().equals(base.add(0x2718188)))
                    continue;

                const model = unit.add(8).readPointer();
                const officer = model.add(0x60).readPointer().add(8).readU16();
                units.set(officer, { unit, cell: model.add(0x40).readPointer(), side: getSide(unit) });
            }

            const setType = call(0x1D5E400, "void", ["pointer", "uint8"]);
            for (const [officer, id] of assigned) {
                const from = units.get(officer);
                if (!from || from.side !== 0)
                    throw new Error("아군 출진 명단에 없는 장수입니다. " + officer);

                const record = from.unit.add(8).readPointer().add(0x18).readPointer();
                if (record.add(0x20).readPointer().add(8).readU8() === id) continue;

                const type = worldAddress.readPointer().add(0x5841B8 + id * 8).readPointer();
                if (type.isNull() || type.add(8).readU8() !== id || !type.add(0x15).readU8())
                    throw new Error("미등록 병종입니다. " + id);

                setType(record, id);
                send({ event: "battle-type-adjusted", officer, id });
            }

            const moves = placement.map(({ officer, x, y, side = 0, ambush = false }) => {
                const from = units.get(officer);
                if (!from || from.side !== side || from.cell.isNull())
                    throw new Error("지정한 진영에서 출진 장수를 찾을 수 없습니다. " + officer);

                const cell = cells.get(x + "," + y);
                if (!cell || cell.add(0x10).readPointer().add(8).readU8() === 0)
                    throw new Error("배치할 수 없는 지형입니다. " + x + "," + y);

                return { ...from, to: cell, ambush };
            });
            const moving = new Set(moves.map(move => move.unit.toString()));

            for (const { to } of moves) {
                const occupant = to.add(0x18).readPointer();
                if (!occupant.isNull() && !moving.has(occupant.toString()))
                    throw new Error("다른 부대가 배치 좌표를 사용 중입니다.");
            }

            for (const { unit, cell } of moves) {
                if (!cell.isNull() && cell.add(0x18).readPointer().equals(unit))
                    cell.add(0x18).writePointer(NULL);
            }

            for (const { unit, to, ambush } of moves) {
                setCell(unit, to);
                to.add(0x18).writePointer(unit);
                if (ambush)
                    setAmbush(unit, 1);
            }

            send({ event: "battle-placement-applied", placement });
        },
    });
    hooks.push(initialize);
}

const introduction = Interceptor.attach(base.add(0x1D8B080), {
    onEnter(args) {
        const state = args[0];
        const dialog = state.add(0x38).readPointer();
        if (state.add(0x28).readU32() !== 4 || dialog.isNull() || state.add(0x2E).readU8() ||
            !dialog.readPointer().equals(base.add(0x270F498)) ||
            dialog.add(0x1A4).readU32() !== 3)
            return;

        introduction.detach();
        // Accept the stock opening animation's input and let it restore color before closing.
        patchCalls([
            [0x1DBCF7B, [0xe8, 0x50, 0x0d, 0xa3, 0xff], [0xb8, 1, 0, 0, 0]],
        ]);
        send({ event: "battle-intro-continue" });
    },
});
hooks.push(introduction);

const ready = Interceptor.attach(base.add(0x1D7A180), {
    onEnter(args) {
        this.root = args[0].add(0x18).readPointer().readPointer();
    },
    onLeave() {
        const collection = this.root.add(0x50).readPointer().add(0x108).readPointer();
        if (assigned.size) {
            const pending = new Map(assigned);
            const end = collection.add(0x28).readPointer();

            for (let p = collection.add(0x20).readPointer(); p.compare(end) < 0; p = p.add(8)) {
                const unit = p.readPointer();
                if (!unit.readPointer().equals(base.add(0x2718188))) continue;

                const model = unit.add(8).readPointer();
                const leader = model.add(0x60).readPointer().add(8).readU16();
                const cell = model.add(0x40).readPointer();
                const actual = model.add(0x18).readPointer().add(0x20).readPointer().add(8).readU8();
                const expected = assigned.get(leader);
                const variant = call(0x1E3A650, "uint8", ["pointer"])(unit);
                const range = call(0x1E25D00, "int", ["pointer", "uint8"])(unit, variant);
                send({ event: "deployed", leader, expected, actual, range, soldiers: model.add(0x38).readU16(),
                    x: cell.add(8).readS32(), y: cell.add(12).readS32() });
                if (expected === actual) pending.delete(leader);
            }

            if (pending.size) throw new Error("병종이 일치하지 않는 장수 " + [...pending.keys()].join(", "));
        }

        const acting = collection.add(0x50).readPointer();
        const officer = acting.add(8).readPointer().add(0x60).readPointer();
        const soldiers = call(0x1e3a8d0, "uint", ["pointer"]);
        cleanup();
        send({ event: "battle-ready", officer: officer.add(8).readU16(),
            soldiers: soldiers(acting) });
    },
});
hooks.push(ready);
