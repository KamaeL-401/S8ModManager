// Watches a demo play: the game runs every force itself, battles included, and this
// only reports the date until the months asked for have passed. Loaded with
// ../battle-test/start-fresh-scenario.js in a disposable game instance; `fixture` is
// prepended by run-ai-test.mjs. What the forces did is in scripts\mod_manager.log.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const worldAddress = base.add(0x2E98BC8);
let first = 0, last = 0;

// A fault that would close the game, with where it was; the game's own raised
// exceptions (type "system") are its business.
const where = address => {
    const module = Process.findModuleByAddress(address);
    return module ? module.name + "+" + address.sub(module.base).toString(16) : address.toString();
};
Process.setExceptionHandler(details => {
    if (details.type !== "system")
        send({ event: "ai-demo-fault", type: details.type, at: where(details.address), memory: details.memory,
            stack: Thread.backtrace(details.context, Backtracer.FUZZY).slice(0, 24).map(where) });
    return false;
});

// How far each attack decision got (REA 145B440, its city in the second argument):
// 145A6B0 is the march attempt once the roll passed, 1461CD0 the route, 1462CC0 the
// formation, 145AC4B past the food check, 145AC77 the "all ten unit slots" check that
// some targets need and 145ACB7 past it, 189BB50 the army's power and 17A4070 the
// target's defence, 194A050 the march itself.
let decision = null;
const number = city => city.isNull() ? 0 : city.add(8).readU8();
// Only with fixture.trace: hooks at these heads take away what hid.dll patches there.
if (fixture.trace) {
    Interceptor.attach(base.add(0x145B440), {
        onEnter(args) { decision = { event: "ai-demo-decision", city: number(args[1]), cityPointer: args[1] }; },
        onLeave(result) {
            if (decision) {
                decision.result = result.toInt32();
                delete decision.cityPointer;
                send(decision);
            }
            decision = null;
        },
    });
    // A city's turn (REA 145D1D0: self, city, flag) that never reached the attack decision:
    // 145D620 must answer non-zero, the city needs a governor (+ 98), the flag must be 0,
    // and 145BDC0 turns away on the months' grace (1464AC0), on the city's state at + E9
    // (with its value at + F8 and date at + FC / + FE) and on the player's own city.
    let turn = null;
    Interceptor.attach(base.add(0x145D1D0), {
        onEnter(args) { turn = { event: "ai-demo-turn", city: number(args[1]), cityPointer: args[1], flag: args[2].toInt32() }; },
        onLeave() {
            if (turn && !turn.decided) { delete turn.cityPointer; send(turn); }
            turn = null;
        },
    });
    Interceptor.attach(base.add(0x145D620), { onLeave(result) { if (turn && turn.gate === undefined) turn.gate = result.toInt32(); } });
    Interceptor.attach(base.add(0x1464AC0), { onLeave(result) { if (turn && turn.entered && turn.grace === undefined) turn.grace = result.toInt32(); } });
    Interceptor.attach(base.add(0x145BDC0), { onEnter() {
        if (!turn) return;
        const city = turn.cityPointer;
        turn.entered = true;
        turn.governor = !city.add(0x98).readPointer().isNull();
        turn.state = [city.add(0xE9).readU8(), city.add(0xF8).readS32(), city.add(0xFC).readU16(), city.add(0xFE).readU8(), city.add(0xC4).readS32()];
    } });
    Interceptor.attach(base.add(0x145B440), { onEnter() { if (turn) turn.decided = true; } });
    Interceptor.attach(base.add(0x145A6B0), { onEnter() {
        if (decision) { decision.attempt = true; decision.target = number(decision.cityPointer.add(0xA8).readPointer()); }
    } });
    Interceptor.attach(base.add(0x1461CD0), { onLeave(result) { if (decision && decision.attempt) decision.route = result.toInt32() & 0xFF; } });
    Interceptor.attach(base.add(0x1462CC0), { onLeave(result) { if (decision && decision.attempt) decision.formation = result.toInt32() & 0xFF; } });
    Interceptor.attach(base.add(0x145AC4B), () => { if (decision) decision.pastFood = true; });
    Interceptor.attach(base.add(0x145AC77), function () {
        if (!decision) return;
        decision.slotCheck = true;
        // The formation's ten units (0x48 each from rbp + 98): + 0 the leader, + 20 what
        // the check wants, + 28 the soldiers.
        const units = [];
        for (let i = 0; i < 10; i++) {
            const unit = this.context.rbp.add(0x98 + i * 0x48);
            const leader = unit.readPointer();
            units.push([leader.isNull() ? 0 : leader.add(8).readU16(), unit.add(0x20).readPointer().isNull() ? 0 : 1, unit.add(0x28).readS32()]);
        }
        decision.units = units;
        decision.soldiers = decision.cityPointer.add(0xC4).readS32();
    });
    // 145AF58: what the march keeps (edi) against a share of [rsp + 64] (edx); it goes on only above it.
    Interceptor.attach(base.add(0x145AF58), function () {
        if (decision) { decision.kept = this.context.rdi.toUInt32(); decision.need = this.context.rdx.toUInt32(); decision.of = this.context.r12.toUInt32(); }
    });
    Interceptor.attach(base.add(0x145ACB7), () => { if (decision) decision.pastSlots = true; });
    Interceptor.attach(base.add(0x189BB50), { onLeave(result) { if (decision && decision.attempt) decision.power = result.toInt32(); } });
    Interceptor.attach(base.add(0x17A4070), { onLeave(result) { if (decision && decision.attempt) decision.defence = result.toInt32(); } });
    // 145B4CE: the force is one of the pair at world + 1EBE00, and 145B760 picks its target
    // among the other's cities. 145B71B: the roll (esi) against a random 0..100 (eax).
    Interceptor.attach(base.add(0x145B4CE), () => { if (decision) decision.pair = true; });
    Interceptor.attach(base.add(0x145B71B), function () {
        if (decision) { decision.roll = this.context.rsi.toInt32(); decision.dice = this.context.rax.toInt32(); }
    });
    // What the ten-unit check looks at: the thing between the two cities and each unit's + 18 and + 20.
    const kindOf = pointer => pointer.isNull() ? 0 : [pointer.readPointer().sub(base).toString(16), pointer.add(8).readU16()];
    Interceptor.attach(base.add(0x145AC50), function () {
        if (decision) decision.between = kindOf(this.context.rax);
    });
    Interceptor.attach(base.add(0x145AC96), function () {
        if (!decision || decision.slots) return;
        decision.slots = [];
        for (let i = 0; i < 10; i++) {
            const unit = this.context.rbp.add(0x98 + i * 0x48);
            decision.slots.push([kindOf(unit.add(0x18).readPointer()), kindOf(unit.add(0x20).readPointer())]);
        }
    });
}

// The march itself: who holds the two cities and how many soldiers they have, before
// and after, and whether the target changes hands later (the monthly follow-up).
const owner = city => {
    const corps = city.isNull() ? NULL : city.add(0x90).readPointer();
    const force = corps.isNull() ? NULL : corps.add(0x10).readPointer();
    return force.isNull() ? 0 : force.add(8).readU8();
};
const marches = [];
// The map war a march runs (REA 13A9E40, on another thread than the march): a
// turn-based battle without a screen. 13A1CB0 receives the winner; both sides can
// still have surviving units at entry. self -> the war: + 60 the turn, + 64 the turn limit,
// + 260 -> + 10 / + 18 the units (16 bytes each, an object whose + 70 says whether it
// is alive, + 78 its side, + 80 its kind: 0 the army, 1 and 2 reinforcements).
let ended = null;
const unitCall = (unit, offset) => new NativeFunction(unit.readPointer().add(offset).readPointer(), "uint8", ["pointer"])(unit);
// fixture.bare 1 leaves the game untouched and 2 keeps this hook alone: the hook on the march
// (194A050) takes away what hid.dll does there.
if (fixture.bare !== 1) Interceptor.attach(base.add(0x13A1CB0), { onEnter(args) {
    try {
        const war = args[0].readPointer(), list = war.add(0x260).readPointer();
        const units = list.add(0x10).readPointer(), count = list.add(0x18).readU32();
        const sides = [{ alive: 0, all: 0, kinds: {} }, { alive: 0, all: 0, kinds: {} }];
        for (let i = 0; i < count && i < 64; i++) {
            const unit = units.add(i * 16), side = sides[unitCall(unit, 0x78) & 1], kind = unitCall(unit, 0x80);
            side.all++;
            side.alive += unitCall(unit, 0x70) ? 1 : 0;
            side.kinds[kind] = (side.kinds[kind] || 0) + 1;
        }
        ended = { winner: args[1].toInt32() & 0xFF, turn: war.add(0x60).readU32(), limit: war.add(0x64).readU32(), sides };
    } catch (error) {
        ended = { error: String(error) };
    }
    // With every city's holder and soldiers as the war ends: the city that lost soldiers since
    // the war before is the one that marched, and the next war's entry says how this one came out.
    if (fixture.bare === 2) {
        const world = worldAddress.readPointer();
        const cities = Array.from({ length: 51 }, (unused, index) => {
            const city = world.add(0x546808 + (index + 1) * 8).readPointer();
            return city.isNull() ? [0, 0] : [owner(city), city.add(0xC4).readS32()];
        });
        send(Object.assign({ event: "ai-demo-war", cities }, ended));
    }
} });
// Reinforcements: REA 18FBB30 / 18FB3B0 (request, army) form one from the city at the
// head of the request; 189BE90 (army) says whether it came to anything.
let relief = null;
const armyValid = new NativeFunction(base.add(0x189BE90), "uint8", ["pointer"]);
for (const [address, name] of fixture.trace ? [[0x18FBB30, "a"], [0x18FB3B0, "b"]] : [])
    Interceptor.attach(base.add(address), {
        onEnter(args) { this.city = args[0].readPointer(); this.army = args[1]; },
        onLeave() {
            if (relief && !this.city.isNull())
                relief.push([name, number(this.city), owner(this.city), this.city.add(0xC4).readS32(), armyValid(this.army)]);
        },
    });
// REA 17AF090 (force, force): whether the two stand together (one force, an alliance or a coalition).
const together = new NativeFunction(base.add(0x17AF090), "uint8", ["pointer", "pointer"]);
const forceOf = city => { const corps = city.add(0x90).readPointer(); return corps.isNull() ? NULL : corps.add(0x10).readPointer(); };
const neighbours = city => {
    const out = [], mine = forceOf(city);
    for (let i = 0; i < 6; i++) {
        const other = city.add(0x20 + i * 8).readPointer();
        if (other.isNull())
            continue;
        const theirs = forceOf(other);
        const tie = !mine.isNull() && !theirs.isNull() && !theirs.equals(mine) ? String(together(theirs, mine)) : "";
        out.push([number(other), owner(other), other.add(0xC4).readS32(), tie]);
    }
    return out;
};
if (!fixture.bare) Interceptor.attach(base.add(0x194A050), {
    onEnter(args) {
        if (decision) decision.marched = true;
        const from = args[0].add(0x18).readPointer(), to = args[0].add(8).readPointer();
        if (from.isNull() || to.isNull())
            return;
        ended = null;
        relief = [];
        this.march = { near: neighbours(to), event: "ai-demo-march", from: number(from), to: number(to), attacker: owner(from), holder: owner(to),
            soldiers: [from.add(0xC4).readS32(), to.add(0xC4).readS32()], fromPointer: from, toPointer: to };
    },
    onLeave() {
        const march = this.march;
        if (!march)
            return;
        march.ended = ended;
        march.relief = relief;
        relief = null;
        march.after = [march.fromPointer.add(0xC4).readS32(), march.toPointer.add(0xC4).readS32()];
        march.holderAfter = owner(march.toPointer);
        marches.push({ to: march.to, toPointer: march.toPointer, attacker: march.attacker });
        delete march.fromPointer; delete march.toPointer;
        send(march);
    },
});

const optionsOf = new NativeFunction(base.add(0x17EA330), "pointer", []);
const optionOf = new NativeFunction(base.add(0x17EA420), "uint8", ["pointer", "uint32"]);
const settingsObject = new NativeFunction(base.add(0x685840), "pointer", []);
const stanceOf = () => { try { return optionOf(optionsOf().add(8), 0x55); } catch (error) { return String(error); } };
const settingsOf = () => {
    try {
        const settings = settingsObject();
        return [0x2E5C, 0x2E60, 0x2E64, 0x2E68, 0x3A58, 0x3A5C, 0x3A68, 0x3A74, 0x3A4C].map(offset => settings.add(offset).readS32());
    } catch (error) { return String(error); }
};
// fixture.player: after that many months the ruler of the smallest force becomes the player
// (world + E0), with the demo flag left on, to see what a player's presence does to the play.
let seated = 0, stalled = 0;
const stateNames = () => {
    const manager = new NativeFunction(base.add(0xF0B0), "pointer", [])();
    const count = manager.add(0x10).readU32(), states = manager.add(0x20).readPointer();
    return Array.from({ length: Math.min(count, 16) }, (unused, index) => states.add(index * 8).readPointer().readPointer().sub(base).toString(16));
};
const seatPlayer = world => {
    const forceOf = new NativeFunction(base.add(0x17121D0), "pointer", ["pointer"]);
    const held = new Map();
    for (let index = 1; index <= 51; ++index) {
        const city = world.add(0x546808 + index * 8).readPointer();
        const force = city.isNull() ? NULL : forceOf(city);
        const ruler = force.isNull() ? NULL : force.add(0xC0).readPointer();
        if (!ruler.isNull())
            held.set(ruler.toString(), [ruler, force.add(8).readU8(), (held.get(ruler.toString()) || [0, 0, 0])[2] + 1]);
    }
    const [ruler, force, cities] = [...held.values()].sort((left, right) => left[2] - right[2])[0];
    world.add(0xE0).writePointer(ruler);
    send({ event: "ai-demo-seated", officer: ruler.add(8).readU16(), force, cities, states: stateNames() });
};
const watch = setInterval(() => {
    const world = worldAddress.readPointer();
    // REA 16CAAD0: world + 1ED4AC is set for a game started with no player.
    if (world.isNull() || world.add(0x1ED4AC).readU32() === 0)
        return;
    if (fixture.year && first === 0)
        world.add(0x72D0).writeU16(fixture.year);
    // REA 125AA0: the game's random numbers are a hash of a call counter (image + 2E99700),
    // the date, the word at world + 7358 and the caller's own numbers. fixture.seed sets both
    // at the start, to see how far two plays then stay the same.
    if (fixture.seed && first === 0) {
        world.add(0x7358).writeU16(fixture.seed);
        base.add(0x2E99700).writeU32(0);
    }
    const month = world.add(0x72D0).readU16() * 12 + world.add(0x72D2).readU8();
    if (first === 0)
        first = month;
    if (fixture.player && !seated && month - first >= fixture.player) {
        seated = month;
        seatPlayer(world);
    }
    if (month === last) {
        // A date that stands still with a player seated: which states the game is in.
        if (seated && ++stalled % 120 === 0 && stalled <= 600)
            send({ event: "ai-demo-stalled", seconds: stalled, states: stateNames() });
        return;
    }
    last = month;
    stalled = 0;
    send({ event: "ai-demo-month", date: [Math.floor((month - 1) / 12), (month - 1) % 12 + 1], passed: month - first,
        held: marches.map(march => [march.to, march.attacker, owner(march.toPointer)]),
        // REA 17A5750: a force's activity adds [2E5C..2E68] by the game's option 0x55.
        stance: stanceOf(), settings: settingsOf(), random: [world.add(0x7358).readU16(), base.add(0x2E99700).readU32()],
        // Who holds each city (REA: world + 546808 + number * 8), for counting what changed hands.
        owners: Array.from({ length: 51 }, (unused, index) => owner(world.add(0x546808 + (index + 1) * 8).readPointer())),
        soldiers: Array.from({ length: 51 }, (unused, index) => {
            const city = world.add(0x546808 + (index + 1) * 8).readPointer();
            return city.isNull() ? 0 : city.add(0xC4).readS32();
        }) });
    if (month - first >= fixture.demo) {
        clearInterval(watch);
        send({ event: "ai-test-result", demo: true, months: month - first });
    }
}, 1000);
