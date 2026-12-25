// Read the same player and current-city query as the existing personal-turn tests.
// A matching record establishes location. Rendering and command execution need UI evidence.
(function () {
    const base = Process.mainModule.base;
    const cityOf = new NativeFunction(base.add(0x1706E20), "pointer", ["pointer"]);
    let nextSample = 0;
    let previous = "";

    function report(state) {
        const signature = JSON.stringify(state);
        if (signature === previous) return;

        previous = signature;
        send({event: "player-city", at: new Date().toISOString(), ...state});
    }

    Interceptor.attach(base.add(0x685690), {onEnter() {
        const now = Date.now();
        if (now < nextSample) return;

        nextSample = now + 500;
        try {
            const world = base.add(0x2E98BC8).readPointer();
            const player = world.isNull() ? NULL : world.add(0xE0).readPointer();
            if (player.isNull()) {
                report({playerId: null, cityId: null});
                return;
            }

            const city = cityOf(player);
            const registered = globalThis.s8CityTable.add(52 * Process.pointerSize).readPointer();
            report({playerId: player.add(8).readU16(), cityId: city.isNull() ? null : city.add(8).readU8(),
                matchesCity52: !city.isNull() && city.equals(registered),
                year: world.add(0x72D0).readU16(), month: world.add(0x72D2).readU8()});
        } catch (error) {
            report({error: String(error)});
        }
    }});
})();
