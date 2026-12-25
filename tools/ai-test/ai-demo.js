// Watches a demo play: the game runs every force itself, battles included, and this
// only reports the date until the months asked for have passed. Loaded with
// ../battle-test/start-fresh-scenario.js in a disposable game instance; `fixture` is
// prepended by run-ai-test.mjs. What the forces did is in scripts\mod_manager.log.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const worldAddress = base.add(0x2E98BC8);
let first = 0, last = 0;

// The expansion relocates the ID-indexed table. Slot zero is unused.
function demoCities(world) {
    const start = base.add(0xCDE46).readS32();
    const end = base.add(0x164ED3E).readS32();
    const count = (end - start) / Process.pointerSize - 1;
    if (start <= 0 || !Number.isInteger(count) || count < 51 || count > 67)
        throw new Error("Invalid demo city table: " + start + ".." + end);

    return Array.from({ length: count }, (_, index) =>
        world.add(start + (index + 1) * Process.pointerSize).readPointer());
}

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
        onEnter(args) {
            turn = { event: "ai-demo-turn", city: number(args[1]), cityPointer: args[1], flag: args[2].toInt32() };
        },
        onLeave() {
            if (turn && !turn.decided) {
                delete turn.cityPointer;
                send(turn);
            }

            turn = null;
        },
    });
    Interceptor.attach(base.add(0x145D620), { onLeave(result) {
        if (turn && turn.gate === undefined) turn.gate = result.toInt32();
    } });
    Interceptor.attach(base.add(0x1464AC0), { onLeave(result) {
        if (turn && turn.entered && turn.grace === undefined) turn.grace = result.toInt32();
    } });
    Interceptor.attach(base.add(0x145BDC0), { onEnter() {
        if (!turn) return;

        const city = turn.cityPointer;
        turn.entered = true;
        turn.governor = !city.add(0x98).readPointer().isNull();
        turn.state = [city.add(0xE9).readU8(), city.add(0xF8).readS32(), city.add(0xFC).readU16(),
            city.add(0xFE).readU8(), city.add(0xC4).readS32()];
    } });
    Interceptor.attach(base.add(0x145B440), { onEnter() { if (turn) turn.decided = true; } });
    Interceptor.attach(base.add(0x145A6B0), { onEnter() {
        if (decision) {
            decision.attempt = true;
            decision.target = number(decision.cityPointer.add(0xA8).readPointer());
        }
    } });
    Interceptor.attach(base.add(0x1461CD0), { onLeave(result) {
        if (decision && decision.attempt) decision.route = result.toInt32() & 0xFF;
    } });
    Interceptor.attach(base.add(0x1462CC0), { onLeave(result) {
        if (decision && decision.attempt) decision.formation = result.toInt32() & 0xFF;
    } });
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
            units.push([leader.isNull() ? 0 : leader.add(8).readU16(), unit.add(0x20).readPointer().isNull() ? 0 : 1,
                unit.add(0x28).readS32()]);
        }

        decision.units = units;
        decision.soldiers = decision.cityPointer.add(0xC4).readS32();
    });

    // 145AF58: what the march keeps (edi) against a share of [rsp + 64] (edx); it goes on only above it.
    Interceptor.attach(base.add(0x145AF58), function () {
        if (decision) {
            decision.kept = this.context.rdi.toUInt32();
            decision.need = this.context.rdx.toUInt32();
            decision.of = this.context.r12.toUInt32();
        }
    });
    Interceptor.attach(base.add(0x145ACB7), () => { if (decision) decision.pastSlots = true; });
    Interceptor.attach(base.add(0x189BB50), { onLeave(result) {
        if (decision && decision.attempt) decision.power = result.toInt32();
    } });
    Interceptor.attach(base.add(0x17A4070), { onLeave(result) {
        if (decision && decision.attempt) decision.defence = result.toInt32();
    } });

    // 145B4CE: the force is one of the pair at world + 1EBE00, and 145B760 picks its target
    // among the other's cities. 145B71B: the roll (esi) against a random 0..100 (eax).
    Interceptor.attach(base.add(0x145B4CE), () => { if (decision) decision.pair = true; });
    Interceptor.attach(base.add(0x145B71B), function () {
        if (decision) {
            decision.roll = this.context.rsi.toInt32();
            decision.dice = this.context.rax.toInt32();
        }
    });

    // What the ten-unit check looks at: the thing between the two cities and each unit's + 18 and + 20.
    const kindOf = pointer =>
        pointer.isNull() ? 0 : [pointer.readPointer().sub(base).toString(16), pointer.add(8).readU16()];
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
const unitCall = (unit, offset) =>
    new NativeFunction(unit.readPointer().add(offset).readPointer(), "uint8", ["pointer"])(unit);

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

        ended = {
            winner: args[1].toInt32() & 0xFF, turn: war.add(0x60).readU32(), limit: war.add(0x64).readU32(), sides
        };
    } catch (error) {
        ended = { error: String(error) };
    }

    // With every city's holder and soldiers as the war ends: the city that lost soldiers since
    // the war before is the one that marched, and the next war's entry says how this one came out.
    if (fixture.bare === 2) {
        const world = worldAddress.readPointer();
        const cities = demoCities(world).map(city => {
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
        onEnter(args) {
            this.city = args[0].readPointer();
            this.army = args[1];
        },
        onLeave() {
            if (relief && !this.city.isNull())
                relief.push([name, number(this.city), owner(this.city), this.city.add(0xC4).readS32(),
                    armyValid(this.army)]);
        },
    });
// REA 17AF090 (force, force): whether the two stand together (one force, an alliance or a coalition).
const together = new NativeFunction(base.add(0x17AF090), "uint8", ["pointer", "pointer"]);

const forceOf = city => {
    const corps = city.add(0x90).readPointer();
    return corps.isNull() ? NULL : corps.add(0x10).readPointer();
};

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

        this.march = {
            near: neighbours(to), event: "ai-demo-march", from: number(from), to: number(to), attacker: owner(from),
                holder: owner(to),
            soldiers: [from.add(0xC4).readS32(), to.add(0xC4).readS32()], fromPointer: from, toPointer: to
        };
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
        delete march.fromPointer;
        delete march.toPointer;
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
        return [0x2E5C, 0x2E60, 0x2E64, 0x2E68, 0x3A58, 0x3A5C, 0x3A68, 0x3A74, 0x3A4C]
            .map(offset => settings.add(offset).readS32());
    } catch (error) { return String(error); }
};

// fixture.player: after that many months the ruler of the smallest force becomes the player
// (world + E0), with the demo flag left on, to see what a player's presence does to the play.
let seated = 0, stalled = 0;

const stateNames = () => {
    const manager = new NativeFunction(base.add(0xF0B0), "pointer", [])();
    const count = manager.add(0x10).readU32(), states = manager.add(0x20).readPointer();
    return Array.from({ length: Math.min(count, 16) },
        (unused, index) => states.add(index * 8).readPointer().readPointer().sub(base).toString(16));
};

// The innermost state's own fields: the strategy phase keeps its step at + 478, the force in
// turn at + 488, a sub-step object at + 498 and a queued presentation at + 4E0.
const topState = () => {
    const manager = new NativeFunction(base.add(0xF0B0), "pointer", [])();
    const count = manager.add(0x10).readU32();
    if (!count)
        return null;

    const state = manager.add(0x20).readPointer().add((count - 1) * 8).readPointer();
    return { step: state.add(0x478).readU32(), force: state.add(0x488).readPointer().toString(),
        sub: state.add(0x498).readPointer().toString(),
        queued: state.add(0x4E0).readPointer().toString(), turn: worldAddress.readPointer().add(0x73A8).readU8() };
};

const seatPlayer = world => {
    const forceOf = new NativeFunction(base.add(0x17121D0), "pointer", ["pointer"]);
    const held = new Map();

    for (const city of demoCities(world)) {
        const force = city.isNull() ? NULL : forceOf(city);
        const ruler = force.isNull() ? NULL : force.add(0xC0).readPointer();
        if (!ruler.isNull())
            held.set(ruler.toString(),
                [ruler, force.add(8).readU8(), (held.get(ruler.toString()) || [0, 0, 0])[2] + 1]);
    }

    // fixture.officer -1 seats an officer who serves no one (officer + 18 empty) and stands in
    // a city (REA 1706E20): he has no strategy turn and commands no war, so none of their
    // dialogs open, yet the game looks for events as with any player.
    if (fixture.officer < 0) {
        const valid = new NativeFunction(base.add(0x16F8A40), "bool", ["pointer"]);
        const cityOf = new NativeFunction(base.add(0x1706E20), "pointer", ["pointer"]);

        for (let id = 1; id <= 1200; ++id) {
            const officer = world.add(0x21BDF0 + id * 8).readPointer();
            if (officer.isNull() || !valid(officer) || !officer.add(0x18).readPointer().isNull())
                continue;

            const city = cityOf(officer);
            if (city.isNull())
                continue;

            world.add(0xE0).writePointer(officer);
            send({ event: "ai-demo-seated", officer: id, force: 0, city: city.add(8).readU8(), states: stateNames() });
            return;
        }

        send({ event: "ai-demo-seated", officer: 0, error: "no free officer" });
        return;
    }

    // fixture.officer names the ruler to seat; the ruler of the smallest force otherwise.
    const [ruler, force, cities] =[...held.values()].find(each => each[0].add(8).readU16() === fixture.officer) ||
        [...held.values()].sort((left, right) => left[2] - right[2])[0];
    world.add(0xE0).writePointer(ruler);
    send({ event: "ai-demo-seated", officer: ruler.add(8).readU16(), force, cities, states: stateNames() });
};

// The romance events as a month ends (docs/research/romance-events): the player (world + E0),
// the emperor's city (world + 192F60) with its holder and that force's ruler, the romances the
// game has opened (+ 48), and the events (world + 554E08 + number * 8, of a romance at + 10)
// that have run (+ FD) or can no longer run (+ F9).
const romanceOf = world => {
    try {
        const player = world.add(0xE0).readPointer(), court = world.add(0x192F60).readPointer();
        const force = court.isNull() ? NULL : forceOf(court);
        const ruler = force.isNull() ? NULL : force.add(0xC0).readPointer();
        const ran = [], lost = [];
        let opened = 0;

        for (let index = 0; index < 301; ++index) {
            const romance = world.add(0x583038 + index * 8).readPointer();
            if (!romance.isNull() && romance.add(0x58).readU8() && !romance.add(0x61).readU8())
                ++opened;
        }

        for (let index = 1; index <= 0x4B0; ++index) {
            const event = world.add(0x554E08 + index * 8).readPointer();
            if (event.isNull() || event.add(0x10).readPointer().isNull())
                continue;
            if (event.add(0xFD).readU8()) ran.push(index);
            else if (event.add(0xF9).readU8()) lost.push(index);
        }

        // REA 17B0A40, the months since the scenario began: 0 (no events looked for) unless
        // world + 72E0 <= 999999, + 72EC > 0 and + 72EA is 1..9.
        const scenario =
            [world.add(0x72E0).readU32(), world.add(0x72E6).readU16(), world.add(0x72E8).readU8(),
                world.add(0x72EA).readU8(), world.add(0x72EC).readU16()];
        return { scenario, player: player.isNull() ? 0 : player.add(8).readU16(),
            dynastyOver: world.add(0x7353).readU8(),
            court: court.isNull() ? [0, 0, 0]
                : [number(court), owner(court), ruler.isNull() ? 0 : ruler.add(8).readU16()],
            romancesOpen: opened, eventsRun: ran, eventsLost: lost };
    } catch (error) {
        return { romanceError: String(error) };
    }
};

// With a player seated the romance events can run (REA 1B8B120 looks for them only when there
// is a player; 1B8E720 runs one). The player's own turns would wait for input for ever, so the
// player is hidden (world + E0 emptied) from the two places that open them: REA 1BD2C30, the
// strategy phase's step for each commander, and REA 1BD6190, the personal phase's step. Both
// then let the computer play that officer. (Hiding the player from UserStrategyPhaseGameState
// itself, 1BD19B0, makes it step aside but the phase then asks for the same officer for ever.)
// The search for events inside them still sees the player.
const eventCalls = {}, eventsFired = [];
let hidden = null, dialogsClosed = 0, eventLooks = 0, pressDecide = false, decidesPressed = 0;
const eventAnswers = [];
let eventsReady = [], eventsHistoric = [];

// A player would not run these as soon as the game allows: their conditions leave out what the
// history waited for. The month (year * 12 + month) before which the event is left alone.
const eventNotBefore = {
    597: 197 * 12 + 1,  // 원술의 제위 참칭
    774: 198 * 12 + 1,  // 하후돈의 눈
    913: 199 * 12 + 3,  // 공손찬의 최후
    // 유비의 독립 seats 유비, left roaming in the empty 소패 by 592, in that city, and 593 and 594 follow
    // it. Run in the month of 592 it seated no one (four plays); three months on it did (two plays).
    914: 196 * 12 + 3,
    // 동승의 밀칙 and 조조의 유비 토벌 came after 여포 fell (198); their conditions hold as soon as
    // 유비 stands next to 조조.
    601: 199 * 12 + 1, 602: 199 * 12 + 1, 603: 199 * 12 + 1, 604: 199 * 12 + 1,
    605: 199 * 12 + 6, 606: 199 * 12 + 6, 607: 199 * 12 + 6,
};

const eventsTried = [];

// fixture.probe: the calls that came before a watched ruler stopped leading his force, for finding the
// game's code for it. Each call of a probed function looks at the rulers; the last calls go out once.
if (fixture.probe && fixture.probe.length) {
    const ring = [], rare = [], seen = {};
    const lords = new Map();
    const forceOfCity = new NativeFunction(base.add(0x17121D0), "pointer", ["pointer"]);
    let calls = 0, told = 0, moved = 0;
    const homes = {};
    let watching = false, hits = 0;

    const look = context => {
        const world = worldAddress.readPointer();
        if (world.isNull())
            return;

        // Every ruler who holds a city is watched from the next scan on.
        const cities = demoCities(world);
        if (calls++ % 256 === 0)
            for (const city of cities) {
                const force = city.isNull() ? NULL : forceOfCity(city);
                const ruler = force.isNull() ? NULL : force.add(0xC0).readPointer();
                if (!ruler.isNull() && !lords.has(ruler.toString()))
                    lords.set(ruler.toString(), [ruler, force]);
            }

        // A city whose corps (city + 90) changed went to another force: the calls around it are the game's code for it.
        // Many at once is a scenario or a save being read.
        // fixture.watchCity: a write watchpoint on that city's corps from the play's second month on, for the
        // instruction that hands a city over.
        if (!watching && Number(fixture.watchCity) &&
            world.add(0x72D0).readU16() * 12 + world.add(0x72D2).readU8() >= 195 * 12 + 5) {
            watching = true;
            const watched = cities[Number(fixture.watchCity) - 1];
            if (!watched || watched.isNull()) return;

            const spot = watched.add(0x90);
            const me = Process.getCurrentThreadId();
            const thread = Process.enumerateThreads().find(each => each.id === me);

            try {
                Process.setExceptionHandler(details => {
                    if (details.type !== "single-step" && details.type !== "breakpoint") return false;
                    if (hits++ < 6)
                        send({ event: "ai-demo-city-write", type: details.type,
                            pc: details.address.sub(base).toString(16), now: spot.readPointer().toString(),
                            stack: Thread.backtrace(details.context, Backtracer.ACCURATE)
                                .map(a => a.sub(base).toString(16)) });
                    return true;
                });
                thread.setHardwareWatchpoint(0, spot, 8, "w");
                send({ event: "ai-demo-city-watch", city: Number(fixture.watchCity), spot: spot.toString() });
            } catch (error) { send({ event: "ai-demo-city-watch-failed", error: String(error) }); }
        }

        const gone = [];
        for (const city of cities) {
            if (city.isNull()) continue;

            const index = city.add(8).readU8();
            const corps = city.add(0x90).readPointer().toString();
            if (homes[index] !== undefined && homes[index] !== corps) gone.push(index);
            homes[index] = corps;
        }

        if (gone.length && gone.length <= 2 && moved++ < 8)
            send({ event: "ai-demo-city-moved", city: gone[0], rare: rare.slice(-60).map(rva => rva.toString(16)),
                stack: Thread.backtrace(context, Backtracer.ACCURATE).map(a => a.sub(base).toString(16)) });
        for (const [key, [officer, led]] of lords) {
            const force = officer.add(0x18).readPointer();
            if (!force.isNull() && force.add(0xC0).readPointer().equals(officer))
                continue;

            lords.delete(key);
            // A ruler who now serves another force gave his up; one whose force fell in battle serves none or his own.
            if (force.isNull() || force.equals(led) || told++ >= 12)
                continue;

            const counts = {};
            ring.forEach(rva => { counts[rva] = (counts[rva] || 0) + 1; });
            send({ event: "ai-demo-lost-force", officer: officer.add(8).readU16(),
                now: force.isNull() ? 0 : force.add(8).readU8(),
                last: ring.slice(-200).map(rva => rva.toString(16)),
                rare: rare.slice(-120).map(rva => rva.toString(16)),
                stack: Thread.backtrace(context, Backtracer.ACCURATE).map(a => a.sub(base).toString(16)),
                counts: Object.keys(counts).map(rva => Number(rva).toString(16) + ":" + counts[rva]) });
        }
    };

    fixture.probe.forEach(rva => {
        try {
            Interceptor.attach(base.add(rva), { onEnter() {
                look(this.context);
                if ((seen[rva] = (seen[rva] || 0) + 1) <= 300) {
                    rare.push(rva);
                    if (rare.length > 2000) rare.splice(0, 1000);
                }

                if (ring[ring.length - 1] !== rva) ring.push(rva);
                if (ring.length > 4000) ring.splice(0, 2000);
            } });
        } catch (error) { send({ event: "ai-demo-probe-skipped", rva: rva.toString(16) }); }
    });
}

const hide = {
    onEnter() {
        const slot = worldAddress.readPointer().add(0xE0);
        this.mine = !hidden && !slot.readPointer().isNull();
        if (this.mine && hide.look) hide.look(worldAddress.readPointer());
        if (this.mine) {
            hidden = { slot, player: slot.readPointer() };
            slot.writePointer(NULL);
        }
    },
    onLeave() {
        if (this.mine) {
        hidden.slot.writePointer(hidden.player);
        hidden = null;
    } },
};

if (fixture.player || fixture.real) {
    Interceptor.attach(base.add(0x1BD2C30), hide);
    Interceptor.attach(base.add(0x1BD6190), hide);
    Interceptor.attach(base.add(0x1B8B120), {
        onEnter(args) {
            const key = this.returnAddress.sub(base)
                .toString(16) + ":" + (args[0].toInt32() & 0xFF) + "/" + (args[1].toInt32() & 0xFF);
            eventCalls[key] = (eventCalls[key] || 0) + 1;
            this.shown = hidden;
            if (hidden) hidden.slot.writePointer(hidden.player);
        },
        onLeave() { if (this.shown && hidden === this.shown) hidden.slot.writePointer(NULL); },
    });
    Interceptor.attach(base.add(0x1B8E720), { onEnter(args) { eventsFired.push(args[0].toInt32() & 0xFFFF); } });

    // An event's scenes wait for the player. REA 5B1D70 is the game's own "the skip key is
    // held" question, asked by the event playback and by CmnEventInputWaitState (1CA27E1),
    // which then step on by themselves; EventResultState closes once REA 17EDF60 says the
    // decide key was pressed (17CB3CC). Both are answered yes here.
    Interceptor.attach(base.add(0x5B1D70), { onLeave(retval) { retval.replace(ptr(1)); } });
    // Any other screen that waits (a turning point's momentum, a choice put to the player):
    // once the same state has been on top for three seconds, the next question "was the
    // decide key pressed" (REA 17EDF60, asked by some eighty screens) is answered yes, once a
    // second, which takes the choice the screen offers first.
    Interceptor.attach(base.add(0x17EDF60), {
        onEnter() { this.result = this.returnAddress.equals(base.add(0x17CB3D1)); },
        onLeave(retval) {
            if (this.result || pressDecide) {
                if (!this.result) {
                    pressDecide = false;
                    ++decidesPressed;
                }

                retval.replace(ptr(1));
            }
        },
    });

    // A game started with no player never reaches the monthly look for events (REA 1B88CC0:
    // 1B8B120(0, 0, 0) as a season opens, then 1B8B120(2, 0, its answer) every month), so the
    // same two calls are made here once a month, on the game's thread, before the first
    // turn the player would have had that month.
    const refreshRomances = new NativeFunction(base.add(0x1B8D720), "void", ["uint32", "uint32"]);
    let looked0 = false;
    const runEvent = new NativeFunction(base.add(0x1B8E720), "void", ["uint16", "uint8"]);
    const conditionsHold = new NativeFunction(base.add(0x1B41930), "bool", ["pointer"]);
    const lookForEvents = new NativeFunction(base.add(0x1B8B120), "uint32", ["uint8", "uint32", "uint32"]);
    let looked = 0;

    const lookOnce = world => {
        const month = world.add(0x72D0).readU16() * 12 + world.add(0x72D2).readU8();
        if (month === looked)
            return;

        looked = month;
        ++eventLooks;
        // REA 1B8D720 brings every romance up to date (1B87EF0 for each): the game calls it
        // with (1, 0) as a play with a player begins (16CAAD0) and with (0, 0) as the player's
        // own turn opens (1BD67C0), neither of which this play reaches.
        if (fixture.real && !looked0) {
            // The scripted start skips REA 16CAAD0, which opens the romances for the player.
            refreshRomances(1, 0);
            looked0 = true;
        }

        // A real play (fixture.real) does all of this itself.
        if (!fixture.real) {
            refreshRomances(looked0 ? 0 : 1, 0);
            looked0 = true;
            const season = month % 3 === 1 ? lookForEvents(0, 0, 0) : 0;
            eventAnswers.push([season, lookForEvents(2, 0, season)]);
        }

        // The romance list shows an event as ready when REA 1B41930 says all its conditions
        // hold; the player then runs it. The same question is asked of every event still open.
        const ready = [];
        for (let number = 1; number <= 0x4B0; ++number) {
            const event = world.add(0x554E08 + number * 8).readPointer();
            if (event.isNull() || event.add(0x10).readPointer().isNull() || event.add(0xC).readU8() !== 1 ||
                event.add(0xF9).readU8() || event.add(0xFD).readU8() || event.add(0xFE).readU8())
                continue;

            const romance = event.add(0x10).readPointer();
            // A romance under way has its events listed (+ 58 how many) and is not over (+ 61).
            if (romance.add(0x58).readU8() && !romance.add(0x61).readU8() && conditionsHold(event))
                ready.push(number);
        }

        eventsReady = ready;
        eventsHistoric =
            ready.filter(number =>
                world.add(0x554E08 + number * 8).readPointer().add(0x10).readPointer().add(0xC).readU8() === 1);

        // The player's part: the romance screen runs the chosen event with REA 1B8E720(number,
        // 0) (17D4348). One ready event a month is run here in his place, each tried once.
        // Only the romances the game calls history (romance + C is 1) are run.
        const historic = number =>
            world.add(0x554E08 + number * 8).readPointer().add(0x10).readPointer().add(0xC).readU8() === 1;
        const chosen = fixture.real
            ? ready.find(number => historic(number) && !eventsTried.includes(number) &&
                month >= (eventNotBefore[number] || 0)) : undefined;
        if (chosen) {
            eventsTried.push(chosen);
            runEvent(chosen, 0);
        }
    };

    hide.look = lookOnce;
    // A narration the game shows the player waits for a key. REA 1C98F50 is such a dialog's
    // step: with an input part (dialog + 1F0) it closes itself once that part's answer
    // (+ 1B8) is 0..5, so the answer 0 (decided) is written half a second after it opens.
    const waited = new Map();
    Interceptor.attach(base.add(0x1C98F50), { onEnter(args) {
        const dialog = args[0], input = dialog.add(0x1F0).readPointer();
        if (input.isNull())
            return;

        const key = dialog.toString(), frames = (waited.get(key) || 0) + 1;
        waited.set(key, frames);
        if (frames < 30 || input.add(0x1B8).readS32() === 0)
            return;

        waited.delete(key);
        ++dialogsClosed;
        input.add(0x1B8).writeS32(0);
    } });
}

// Which state the game has stood in for eight seconds or more: told once for each, to find the
// screens that wait for the player.
let topSeen = "", topSince = 0, topTold = false;
// The states a play stands in for long by itself: the game's own, the phases and the war on the map.
const phaseStates = ["26cf330", "26cf060", "26cf608", "26cf720", "26cf3d8", "26cf480", "26cf528"];

const dwell = () => {
    try {
        const manager = new NativeFunction(base.add(0xF0B0), "pointer", [])();
        const count = manager.add(0x10).readU32();
        if (!count)
            return;

        const state = manager.add(0x20).readPointer().add((count - 1) * 8).readPointer();
        const key = state.toString();
        if (key !== topSeen) {
            topSeen = key;
            topSince = Date.now();
            topTold = false;

            return;
        }

        if (Date.now() - topSince >= 3000 && !phaseStates.includes(state.readPointer().sub(base).toString(16)))
            pressDecide = true;
        if (!topTold && Date.now() - topSince >= 8000) {
            topTold = true;
            send({ event: "ai-demo-wait", states: stateNames() });
        }
    } catch (error) { /* the stack changed under the read */ }
};

const watch = setInterval(() => {
    const world = worldAddress.readPointer();
    if (fixture.real && !world.isNull())
        dwell();

    // REA 16CAAD0: world + 1ED4AC is set for a game started with no player.
    // fixture.real: a play begun with a player (start-fresh-scenario.js seats an officer who
    // serves no one), where the romances open as in any play.
    if (world.isNull() || (fixture.real ? world.add(0xE0).readPointer().isNull() : world.add(0x1ED4AC).readU32() === 0))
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
    if (fixture.real && !seated)
        seated = month;
    if (fixture.player && !seated && month - first >= fixture.player) {
        seated = month;
        seatPlayer(world);
    }

    if (month === last) {
        // A date that stands still with a player seated: which states the game is in.
        if (seated && ++stalled % 120 === 0 && stalled <= 600)
            send({ event: "ai-demo-stalled", seconds: stalled, states: stateNames(), top: topState(), eventCalls,
                eventsFired, dialogsClosed, eventLooks });
        return;
    }

    last = month;
    stalled = 0;
    const citiesThisMonth = demoCities(world);
    send(Object.assign(romanceOf(world),
        { eventCalls: Object.assign({}, eventCalls), eventsFired: eventsFired.splice(0), dialogsClosed, eventLooks,
            decidesPressed, eventAnswers: eventAnswers.splice(0), eventsReady, eventsHistoric,
            eventsTried: eventsTried.slice(), event: "ai-demo-month",
            date: [Math.floor((month - 1) / 12), (month - 1) % 12 + 1], passed: month - first,
        held: marches.map(march => [march.to, march.attacker, owner(march.toPointer)]),
        // REA 17A5750: a force's activity adds [2E5C..2E68] by the game's option 0x55.
        stance: stanceOf(), settings: settingsOf(),
        random: [world.add(0x7358).readU16(), base.add(0x2E99700).readU32()],
        // Where the rulers of the history stand: [officer, his force's number, force + 1E0 (roaming),
        // the force's base city (REA 170FF80), the city he is in (REA 1706E20)].
        watch: [952, 987, 893, 671, 683].map(id => {
            const officer = world.add(0x21BDF0 + id * 8).readPointer();
            const force = officer.isNull() ? NULL : officer.add(0x18).readPointer();
            const number = pointer => pointer.isNull() ? 0 : pointer.add(8).readU8();
            const home = force.isNull() ? NULL : new NativeFunction(base.add(0x170FF80), "pointer", ["pointer"])(force);
            const stands =
                officer.isNull() ? NULL : new NativeFunction(base.add(0x1706E20), "pointer", ["pointer"])(officer);

            return [id, number(force), force.isNull() ? 0 : force.add(0x1E0).readU8(), number(home), number(stands),
                force.isNull() || force.add(0xC0).readPointer().isNull() ? 0
                : force.add(0xC0).readPointer().add(8).readU16()];
        }),
        owners: citiesThisMonth.map(owner),
        soldiers: citiesThisMonth.map(city => city.isNull() ? 0 : city.add(0xC4).readS32()) }));

    if (month - first >= fixture.demo) {
        clearInterval(watch);
        send({ event: "ai-test-result", demo: true, months: month - first });
    }
}, 1000);
