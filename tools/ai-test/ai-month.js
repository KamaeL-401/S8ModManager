"use strict";

// Runs one month of the computer forces' strategy on a fresh scenario and counts what
// they decided. Loaded after ../battle-test/start-fresh-scenario.js in a disposable
// game instance; `fixture` is prepended by run-ai-test.mjs.
const base = Process.getModuleByName("SAN8RPK.exe").base;
// The game's and the mods' own exceptions stay theirs: a log line raises one that its
// own handler takes, and a call that steals it ends in a bare "system error".
const call = (rva, result, args) => new NativeFunction(base.add(rva), result, args, { exceptions: "propagate" });
const manager = call(0xF0B0, "pointer", []);
const settingsOf = call(0x685840, "pointer", []);
const forceOf = call(0x17121D0, "pointer", ["pointer"]);
const planForce = call(0x144C0D0, "void", ["pointer", "pointer"]);
const runForce = call(0x145C270, "void", ["pointer", "pointer", "int"]);
const runCity = call(0x145D1D0, "void", ["pointer", "pointer", "int"]);
const refreshForce = call(0x1464C10, "void", ["pointer", "pointer", "int"]);
// Every game object answers "am I in use" at vtable + 0x48.
const valid = object => !object.isNull() &&
    new NativeFunction(object.readPointer().add(0x48).readPointer(), "uint8", ["pointer"])(object) !== 0;
const strategy = base.add(0x2EFD548);
const worldAddress = base.add(0x2E98BC8);
const patches = [];
let advancing = false;
let councilSince = 0;

function patchCalls(sites) {
    for (const [rva, original] of sites) {
        const bytes = new Uint8Array(base.add(rva).readByteArray(original.length));
        if (!original.every((byte, index) => bytes[index] === byte))
            throw new Error("시험대가 지원하는 실행 파일과 명령이 다릅니다. " + rva.toString(16));
    }

    for (const [rva, original, replacement] of sites) {
        const address = base.add(rva);
        Memory.patchCode(address, original.length, writable => writable.writeByteArray(replacement));
        patches.push([address, original]);
    }
}

// What the month did. Each counter is the number of times the game ran that step.
const counts = {
    attackDecisions: 0, vacantDecisions: 0, marchesOnForces: 0, marchesOnPlayer: 0, marchesOnVacant: 0,
    transports: 0, drafts: 0, schemes: 0, cityWorkOfficers: 0, cityWork: 0,
    postings: 0, postingPasses: 0, officersMoved: 0,
};

function count(rva, name) {
    Interceptor.attach(base.add(rva), {
        onLeave() {
            ++counts[name];
        },
    });
}

function vector(world, offset) {
    const items = [];
    const end = world.add(offset + 8).readPointer();
    for (let item = world.add(offset).readPointer(); item.compare(end) < 0; item = item.add(8))
        if (!item.readPointer().isNull())
            items.push(item.readPointer());

    return items;
}

function totals(cities) {
    const sum = { cities: cities.length, gold: 0, food: 0, soldiers: 0 };
    for (const city of cities) {
        sum.gold += city.add(0xBC).readS32();
        sum.food += city.add(0xC0).readS32();
        sum.soldiers += city.add(0xC4).readS32();
    }

    return sum;
}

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
                // The same advisor and prologue skips as the battle test.
                [0x150FA07, [0x0f, 0x84, 0x41, 1, 0, 0], [0xe9, 0x42, 1, 0, 0, 0x90]],
                [0x150FBC8, [0x75, 7], [0x90, 0x90]],
                [0x150FF0B, [0xe8, 0x50, 0xb4, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x151020A, [0xe8, 0x51, 0xb1, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x15103EA, [0xe8, 0x71, 0xaf, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x151050E, [0xe8, 0x4d, 0xae, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x15106A1, [0xe8, 0xba, 0xac, 0xc4, 0xfe], [0x90, 0x90, 0x90, 0x90, 0x90]],
                [0x152872F, [0xe8, 0xec, 0x1c, 0x2c, 0x00], [0xb8, 1, 0, 0, 0]],
                [0x1CA27E1, [0xe8, 0x8a, 0xf5, 0x90, 0xfe], [0xb8, 1, 0, 0, 0]],
                [0x66AD71, [0x0f, 0x85, 0xbc, 2, 0, 0], [0xe9, 0xbd, 2, 0, 0, 0x90]],
                [0x66B0A5, [0xe8, 0x66, 0xb6, 0x9a, 0xff], [0xb8, 1, 0, 0, 0]],
            ]);
            advancing = true;
        }

        const states = manager();
        const stateCount = states.add(0x10).readU32();
        if (!stateCount)
            return;

        const top = states.add(0x20).readPointer().add((stateCount - 1) * 8).readPointer();
        if (!top.readPointer().equals(base.add(0x269D3D0)))
            return;

        councilSince ||= Date.now();
        if (Date.now() - councilSince < (fixture.settleMs ?? 6000))
            return;

        frame.detach();
        // Frida runs no hooks for calls made inside a hook callback, so the month is
        // run from a replaced game function instead: the state manager getter, which
        // the game thread calls every frame.
        const gameThread = Process.getCurrentThreadId();
        const getter = base.add(0xF0B0);
        let started = false;
        Interceptor.replace(getter, new NativeCallback(() => {
            const result = manager();
            if (!started && Process.getCurrentThreadId() === gameThread) {
                started = true;
                measure(world, player);
                Interceptor.revert(getter);
            }

            return result;
        }, "pointer", []));
        Interceptor.flush();
    },
});

function measure(world, player) {
    {
        // The scenario opens inside the months the game keeps the computer quiet;
        // the year moves the whole test past them unless the fixture keeps it.
        if (fixture.year)
            world.add(0x72D0).writeU16(fixture.year);
        const settings = settingsOf();
        const read = offset => settings.add(offset).readS32();
        const site = (rva, size) => Array.from(new Uint8Array(base.add(rva).readByteArray(size)),
            byte => byte.toString(16).padStart(2, "0")).join("");
        send({
            event: "ai-test-state",
            date: [world.add(0x72D0).readU16(), world.add(0x72D2).readU8()],
            // Cao Cao's leadership, war and intelligence: the mark for a ruler's feint.
            caoCao: (officer => officer.isNull() ? null
                : [officer.add(0x39).readU8(), officer.add(0x3A).readU8(), officer.add(0x3B).readU8()])(
                world.add(0x21BDF0 + 521 * 8).readPointer()),
            // The tuning values in force, so a result names the profile it measured.
            settings: {
                grace: read(0x3A64), attackRoll: read(0x3A4C), margin: read(0x3A38), narrowRoll: read(0x3A3C),
                vacantNeed: read(0x3A58), frontOfficers: read(0x39FC), rearFood: read(0x31B4), rearGold: read(0x31B0),
                schemeRoll: read(0x3AD0), schemePenalty: read(0x3AD8), draftMinimum: read(0x3ABC), prey: read(0x3900),
                workDivisor: read(0x3B80), workBonus: read(0x3B84), foodDays: read(0x3A68), foodKept: read(0x3A74),
            },
            // Game bytes where hid.dll and the manager patch, to tell which is active.
            sites: {
                hidUpperRatio145B1CB: site(0x145B1CB, 6), hidChance145B250: site(0x145B250, 6),
                rivalry145B161: site(0x145B161, 6), rulers145BD60: site(0x145BD60, 3),
                attack145B440: site(0x145B440, 5), candidate144D248: site(0x144D248, 6),
                cityWork1443FF0: site(0x1443FF0, 5),
                formation1462CC0: site(0x1462CC0, 5), governor1458434: site(0x1458434, 6),
                turn1BD3C60: site(0x1BD3C60, 5),
                march194A050: site(0x194A050, 5), demand17A6190: site(0x17A6190, 5),
                playerForce17B95B0: site(0x17B95B0, 5),
            },
        });

        // Why a city did nothing: how far the game's own checks let it go.
        const reached = {
            cityStep: 0, marchStep: 0, attackAllowed: 0, attackHeld: 0, queued: 0, afterMarch: 0,
            marchAttempts: 0, formations: 0, formationsFailed: 0, routes: 0, routesClosed: 0
        };

        // REA 145A6B0: the march attempt, once the roll passed; 1461CD0 the route to the
        // target and 1462CC0 the army it could put together.
        if (fixture.trace) {
            // Where a march attempt came from and how far it got: REA 145A6B0 is entered
            // from the vacant city step (return 145BD4B) or the attack step; 1462CC0 puts the
            // army together, 17A5AA0 counts it for the officer check, 189BB50 weighs it.
            reached.vacantAttempts = 0;
            reached.officerChecks = 0;
            reached.weighed = 0;
            Interceptor.attach(base.add(0x145A6B0), { onEnter() {
                ++reached.marchAttempts;
                if (this.returnAddress.equals(base.add(0x145BD4B))) ++reached.vacantAttempts;
            } });
            Interceptor.attach(base.add(0x17A5AA0), { onEnter() { ++reached.officerChecks; } });
            Interceptor.attach(base.add(0x189BB50), { onEnter() { ++reached.weighed; } });

            // The two sides of the strength ratio: REA 189BB50 the army's power, 17A4070
            // the target's estimated defense (args: city, target, target's force).
            const ratios = [];
            let power = 0;
            Interceptor.attach(base.add(0x189BB50), { onLeave(result) { power = result.toInt32(); } });
            Interceptor.attach(base.add(0x17A4070), {
                onEnter(args) {
                    this.city = args[0];
                    this.target = args[1];
                },
                onLeave(result) {
                    if (this.city.isNull() || this.target.isNull() || !valid(this.city) || !valid(this.target))
                        return;
                    ratios.push([this.city.add(8).readU16(), this.city.add(0xC4).readS32(),
                        this.target.add(8).readU16(),
                        this.target.add(0xC4).readS32(), forceOf(this.target).isNull() ? 0 : 1, power,
                        result.toInt32()]);
                },
            });
            counts.ratios = ratios;
            Interceptor.attach(base.add(0x1461CD0), { onLeave(result) {
                ++reached.routes;
                if (result.toInt32() === 0) ++reached.routesClosed;
            } });
            Interceptor.attach(base.add(0x1462CC0), { onLeave(result) {
                ++reached.formations;
                if ((result.toInt32() & 0xFF) === 0) ++reached.formationsFailed;
            } });
            Interceptor.attach(base.add(0x145D1D0), { onEnter() { ++reached.cityStep; } });
            Interceptor.attach(base.add(0x145BDC0), { onEnter() { ++reached.marchStep; } });
            Interceptor.attach(base.add(0x1464AC0), { onLeave(result) {
                ++reached[result.toInt32() & 0xFF ? "attackAllowed" : "attackHeld"];
            } });
            Interceptor.attach(base.add(0x1BE4C50), { onLeave(result) {
                if (result.toInt32() !== 0) ++reached.queued;
            } });

            // Whether the city already names a target (city + A8) when the attack step starts.
            reached.attackWithTarget = reached.attackLead = 0;
            Interceptor.attach(base.add(0x145B440), { onEnter(args) {
                const target = args[1].add(0xA8).readPointer();
                if (target.isNull()) return;

                ++reached.attackWithTarget;
                if (args[1].add(0xC4).readS32() * 2 >= target.add(0xC4).readS32() * 3) ++reached.attackLead;
            } });
            Interceptor.attach(base.add(0x14595D0), { onEnter() { ++reached.afterMarch; } });

            // Inside 145A6B0 after the food check: 145AC4B asks for the kind of the target,
            // 145AC77 starts the "every one of the ten unit slots is filled" loop that only
            // some kinds need, 145ACB7 is where both ways go on.
            reached.pastFood = reached.slotChecks = reached.pastSlots = 0;
            Interceptor.attach(base.add(0x145AC4B), () => { ++reached.pastFood; });
            Interceptor.attach(base.add(0x145AC77), () => { ++reached.slotChecks; });
            Interceptor.attach(base.add(0x145ACB7), () => { ++reached.pastSlots; });
        }

        counts.reached = reached;
        count(0x145B440, "attackDecisions");
        count(0x145BA10, "vacantDecisions");

        // A march is counted where the game hands it over to be carried out, and is
        // not carried out: the battle that follows waits on the main thread's screens.
        // REA 194A050: packet + 8 is the destination city.
        const playerForceOfTest = player.add(0x18).readPointer();
        Interceptor.replace(base.add(0x194A050), new NativeCallback(packet => {
            const destination = packet.add(8).readPointer();
            const owner = destination.isNull() ? NULL : forceOf(destination);
            ++counts[owner.isNull() ? "marchesOnVacant" : owner.equals(playerForceOfTest) ? "marchesOnPlayer"
                : "marchesOnForces"];

            return 0;
        }, "uint8", ["pointer"]));
        count(0x194F880, "transports");

        // REA 1451550 fills a force's cities with officers, 144F0A0 is one pass of it
        // and 1450910 moves one officer.
        count(0x1451550, "postings");
        count(0x144F0A0, "postingPasses");
        count(0x1450910, "officersMoved");
        count(0x1934510, "drafts");
        count(0x17A8B10, "cityWork");

        // The five schemes are counted where the game starts one, and not started:
        // their effect on the target city waits on the main thread's screens.
        for (const rva of [0x19359F0, 0x1937BC0, 0x1936920, 0x1939820, 0x1938E20])
            Interceptor.replace(base.add(rva), new NativeCallback(() => {
                ++counts.schemes;
                return 0;
            }, "uint64", []));
        // Hooks attached inside a hook only take effect once flushed.
        Interceptor.flush();

        const playerForce = player.add(0x18).readPointer();
        const cities = vector(world, 0x7378);
        const owned = cities.filter(valid).map(city => [city, forceOf(city)])
            .filter(([, force]) => !force.isNull() && !force.equals(playerForce));
        let forces = vector(world, 0x7360).filter(force => valid(force) && !force.equals(playerForce));

        // A scenario whose order of forces is not drawn up yet: the owners of the cities, once each.
        if (forces.length === 0)
            forces = owned.map(([, force]) => force)
            .filter((force, index, all) => all.findIndex(other => other.equals(force)) === index);
        send({ event: "ai-test-forces", forces: forces.length, cities: owned.length });
        const before = totals(owned.map(([city]) => city));
        let step = "start";
 if (fixture.trace) send({ event: "step", step, counts });

        try {
            for (let round = 0; round < (fixture.rounds ?? 1); ++round) {
                for (const force of forces) {
                    // REA 1BD3C60: plan, then a settled force goes city by city and a
                    // roaming one takes its single force step.
                    step = "plan force " + force.add(8).readU8();
                    if (fixture.trace) send({ event: "step", step, counts });
                    planForce(strategy, force);
                    if (force.add(0x1E0).readU8() !== 0 || (force.add(0x288).readU8() & 4) !== 0) {
                        step = "run roaming force " + force.add(8).readU8();
                        if (fixture.trace) send({ event: "step", step, counts });
                        runForce(strategy, force, 0);
                        continue;
                    }

                    step = "refresh force " + force.add(8).readU8();
                    if (fixture.trace) send({ event: "step", step, counts });
                    refreshForce(force, force, 0);

                    for (const [city, owner] of owned) {
                        if (!owner.equals(force) || !forceOf(city).equals(force))
                            continue;

                        step = "run city " + city.add(8).readU16();
                        if (fixture.trace) send({ event: "step", step, counts });
                        runCity(strategy, city, 0);
                    }
                }
            }

            // REA 1443FF0: the month's city work of every officer who holds a duty.
            const work = call(0x1443FF0, "void", ["pointer", "pointer"]);
            for (let id = 1; id < 2000; ++id) {
                const officer = world.add(0x21BDF0 + id * 8).readPointer();
                if (officer.isNull() || !valid(officer) || officer.add(8).readU16() !== id)
                    continue;

                const force = officer.add(0x18).readPointer();
                if (force.isNull() || force.equals(playerForce) || officer.add(0xF8).readU8() === 0)
                    continue;

                step = "city work " + id;
                ++counts.cityWorkOfficers;
                work(strategy, officer);
            }

            send({ event: "ai-test-result", forces: forces.length, before,
                after: totals(owned.map(([city]) => city)), counts });
        } catch (error) {
            send({ event: "ai-test-failed", step, message: String(error), counts });
        }
    }
}
