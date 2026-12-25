"use strict";

// Load at the title screen of a disposable test instance.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const getManager = new NativeFunction(base.add(0xF0B0), "pointer", []);
const loadScenario = new NativeFunction(base.add(0x16C84F0), "uint8", ["pointer", "uint"]);
const completeTitle = new NativeFunction(base.add(0x1C07F00), "void", ["pointer", "pointer"]);
// A loader may name a scenario in globalThis.s8Scenario; the player is then the
// ruler of that scenario's smallest force.
const scenario = globalThis.s8Scenario || 195004;
let playerId = 521;
const showLoading = new NativeFunction(base.add(0x1EBD7C0), "void", ["pointer"]);
const loadingVisibility = new NativeFunction(base.add(0x1EBBE50), "void", ["pointer", "int"]);
const setLayoutLayer = new NativeFunction(base.add(0x1EDF960), "void", ["pointer", "int"]);
let loading = NULL;
let originalLayer;
const titleSkip = base.add(0x1C09117);
const titleBranch = [0x0f, 0x85, 0x18, 0x02, 0, 0];
let titleSkipInstalled = false;

const keepLoading = Interceptor.attach(base.add(0x1EBBE50), {
    onEnter(args) {
        if (!loading.isNull() && args[0].equals(loading) && args[1].isNull())
            args[1] = ptr(1);
    },
});

const reveal = Interceptor.attach(base.add(0x1D7A180), {
    onLeave() {
        reveal.detach();
        keepLoading.detach();
        if (!loading.isNull()) {
            loadingVisibility(loading, 0);
            setLayoutLayer(loading, originalLayer);
            send({ event: "startup-loading-hidden" });
        }
    },
});

// A demo play, or one begun for an officer who serves no one, never reaches the reveal above, so the loading layout would cover the whole
// play: it is taken away as the first personal or strategy turn is dealt with (REA 1BD6190, 1BD2C30; the frame
// function below is not called once the title has gone). A ruler's play was seen to miss the reveal as well (12-16:
// Now Loading stayed over the scenario scene and the council), so it is also taken away when the first scene starts
// (REA 1B95110), whichever comes first.
const uncover = () => {
    const turns = [0x1B95110, 0x1BD2C30, 0x1BD6190].map(address => Interceptor.attach(base.add(address), {
        onEnter() {
            turns.forEach(each => each.detach());
            reveal.detach();
            keepLoading.detach();
            if (!loading.isNull()) {
                loadingVisibility(loading, 0);
                setLayoutLayer(loading, originalLayer);
                send({ event: "startup-loading-hidden" });
            }
        },
    }));
};

const frame = Interceptor.attach(base.add(0x685690), {
    onEnter() {
        const manager = getManager();
        const count = manager.add(0x10).readU32();
        if (!count)
            return;

        const states = manager.add(0x20).readPointer();
        const title = states.add((count - 1) * 8).readPointer();
        if (!title.readPointer().equals(base.add(0x26D3668)))
            return;

        if (loading.isNull()) {
            for (let i = 0; i < count - 1; ++i) {
                const state = states.add(i * 8).readPointer();
                if (!state.readPointer().equals(base.add(0x26CF608)))
                    continue;

                const layout = state.add(0x478).readPointer();
                if (!layout.isNull()) {
                    loading = layout;
                    originalLayer = layout.add(0x14).readS32();
                    showLoading(layout);
                    setLayoutLayer(layout, 11);
                    send({ event: "startup-loading-shown" });
                }

                break;
            }
        }

        const phase = title.add(0x47C).readU32();
        // The logos, movie and title fade only affect the startup presentation.
        if (phase >= 2 && phase <= 4) {
            title.add(0x47C).writeU32(7);
            send({ event: "startup-presentation-skipped", phase });
            return;
        }

        if (phase === 7 && !titleSkipInstalled) {
            const bytes = new Uint8Array(titleSkip.readByteArray(titleBranch.length));
            if (!titleBranch.every((byte, index) => byte === bytes[index]))
                throw new Error("시험 전투가 지원하는 제목 화면 명령과 다릅니다.");

            Memory.patchCode(titleSkip, titleBranch.length,
                code => code.writeByteArray([0xe9, 0x19, 0x02, 0, 0, 0x90]));
            titleSkipInstalled = true;
        }

        if (phase !== 0x13 && phase !== 9)
            return;

        const world = base.add(0x2E98BC8).readPointer();
        if (world.isNull() || !world.add(0xE0).readPointer().isNull())
            return;

        frame.detach();
        if (titleSkipInstalled)
            Memory.patchCode(titleSkip, titleBranch.length, code => code.writeByteArray(titleBranch));

        // REA 16C84F0: world + 3C21740 heads the list of scenarios, a node's number at + 18.
        const known = [];
        const head = world.add(0x3C21740).readPointer();
        for (let node = head.readPointer(); !node.equals(head) && known.length < 64; node = node.readPointer())
            known.push(node.add(0x18).readU32());
        send({ event: "scenarios", known });
        if (!loadScenario(world, scenario))
            throw new Error("새 시험 시나리오를 초기화할 수 없습니다.");

        if (globalThis.s8Demo) {
            // REA 16CAAD0: a game started with no player is a demo play, world + 1ED4AC.
            world.add(0x1ED4AC).writeU32(1);
            const completion = Memory.alloc(0x10);
            completion.add(8).writeU32(0x7FFFFFFD);
            completeTitle(title, completion);
            send({ event: "fresh-scenario-start", scenario, demo: true, phase: title.add(0x47C).readU32() });
            uncover();

            return;
        }

        if (globalThis.s8Scenario) {
            // REA: world + 546808 + number * 8 is a city, 17121D0 its force, force + C0 the ruler.
            // The force with the fewest cities, so the large ones stay with the computer.
            const forceOf = new NativeFunction(base.add(0x17121D0), "pointer", ["pointer"]);
            const held = new Map();

            for (let number = 1; number <= 51; ++number) {
                const city = world.add(0x546808 + number * 8).readPointer();
                const force = city.isNull() ? NULL : forceOf(city);
                const ruler = force.isNull() ? NULL : force.add(0xC0).readPointer();
                if (!ruler.isNull())
                    held.set(ruler.add(8).readU16(), (held.get(ruler.add(8).readU16()) ?? 0) + 1);
            }

            playerId = [...held].sort((left, right) => left[1] - right[1])[0][0];
        }

        if (globalThis.s8FreePlayer) {
            // An officer who serves no one (officer + 18 empty) and stands in a city (REA
            // 1706E20): a real play whose player has no strategy turn and commands no war.
            const valid = new NativeFunction(base.add(0x16F8A40), "bool", ["pointer"]);
            const cityOf = new NativeFunction(base.add(0x1706E20), "pointer", ["pointer"]);

            for (let id = 1; id <= 1200; ++id) {
                const officer = world.add(0x21BDF0 + id * 8).readPointer();
                if (officer.isNull() || !valid(officer) || !officer.add(0x18).readPointer().isNull()
                    || cityOf(officer).isNull())
                    continue;

                playerId = id;
                break;
            }
        }

        const player = world.add(0x21BDF0 + playerId * 8).readPointer();
        if (player.isNull() || player.add(8).readU16() !== playerId)
            throw new Error("시험 시나리오에서 조조를 찾을 수 없습니다.");

        world.add(0xE0).writePointer(player);
        uncover();

        // The stock title completion selects the phase that opens InGameState.
        const completion = Memory.alloc(0x10);
        completion.add(8).writeU32(0x7FFFFFFD);
        completeTitle(title, completion);
        send({ event: "fresh-scenario-start", scenario, player: playerId,
            phase: title.add(0x47C).readU32() });
    },
});
