(function () {
    const base = Process.mainModule.base;
    const owner = new NativeFunction(base.add(0x17121d0), "pointer", ["pointer"]);
    const directory = globalThis.s8CityTestRoot + "/out/city52/";
    const file = new File(directory + "visual-test.jsonl", "w");
    const steam = Process.getModuleByName("steam_api64.dll");
    const screenshots = new NativeFunction(steam.getExportByName("SteamAPI_SteamScreenshots_v003"), "pointer", []);
    const capture =
        new NativeFunction(steam.getExportByName("SteamAPI_ISteamScreenshots_TriggerScreenshot"), "void", ["pointer"]);
    const captured = new Set();

    function log(event, data) {
        file.write(JSON.stringify({time: Date.now(), event, ...data}) + "\n");
        file.flush();
    }

    function shot(tag) {
        if (captured.has(tag)) return;

        const screen = screenshots();
        if (screen.isNull()) throw new Error("Steam screenshot interface is unavailable");

        capture(screen);
        captured.add(tag);
        log("frame", {tag});
    }

    function owner52() {
        return owner(globalThis.s8CityTable.add(52 * 8).readPointer());
    }

    function snapshot(war, tag) {
        if (captured.has(tag)) return;

        const map = war.add(0x1a8).readPointer();
        const slots = map.add(0x148).readPointer();
        const force = owner52();
        const areas = [20, 30, 266].map(i => {
            const pane = slots.add(i * 8).readPointer();
            return {flags: pane.add(0x104).readU32(), color: pane.add(0x160).readU32().toString(16)};
        });
        const states = [8, 13, 52].map(i => war.add(0x378 + i * 8).readPointer().add(0x1a0).readU32());
        log("map", {tag, force: force.isNull() ? 0 : force.add(8).readU8(), areas, states});
        shot(tag);
    }

    Interceptor.attach(base.add(0x1647ba9), function () {
        const war = this.context.rbx;
        const route = war.add(0x368).readPointer();
        if (route.isNull()) return;

        const cityId = offset => route.add(offset).readPointer().add(8).readU8();
        const src = cityId(8), dst = cityId(0x20), t = war.add(0x370).readFloat();
        if (!captured.has("empty") && dst !== 52 && t > 0.3 && owner52().isNull()) snapshot(war, "empty");
        if (dst === 52 && !captured.has("end")) {
            const portrait = war.add(0x1b8).readPointer();
            log("path", {src, dst, t, x: 960 + portrait.add(0x20).readFloat(),
                y: 540 + portrait.add(0x24).readFloat()});
            if (t === 0) snapshot(war, "start");
            if (t > 0.48 && t < 0.62) snapshot(war, "middle");
            if (t >= 0.8 && t < 0.9) snapshot(war, "approach");
            if (t === 1) snapshot(war, "end");
        }

        if (captured.has("occupied") && !captured.has("after") && !owner52().isNull()) snapshot(war, "after");
    });
    Interceptor.attach(base.add(0x1deac29), function () {
        if ((this.context.r14.toUInt32() & 255) !== 52 || captured.has("occupation")) return;

        log("occupation-begin", {});
        setTimeout(() => shot("occupation"), 220);
        setTimeout(() => shot("occupied"), 1300);
    });
    log("ready", {pid: Process.id});
})();
