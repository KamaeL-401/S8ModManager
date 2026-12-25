// Entry point for the project's disposable SAN8RPK test copy.
(function () {
    const exe = Process.mainModule.path.replace(/\\/g, "/");
    const suffix = "/out/scheme-battle-test/game/SAN8RPK.exe";
    if (!exe.toLowerCase().endsWith(suffix.toLowerCase()))
        throw new Error("Expected the S8ModManager test copy");

    const root = exe.slice(0, -suffix.length);
    globalThis.s8CityTestRoot = root;
    if (globalThis.s8InteractiveTest) globalThis.s8Feed = [];
    const kernel = Process.getModuleByName("kernel32.dll");
    const setDirectory = new NativeFunction(kernel.getExportByName("SetCurrentDirectoryW"), "int", ["pointer"]);
    const setEnv = new NativeFunction(kernel.getExportByName("SetEnvironmentVariableW"), "int", ["pointer", "pointer"]);
    setDirectory(Memory.allocUtf16String(exe.slice(0, exe.lastIndexOf("/"))));
    for (const key of ["SteamAppId", "SteamGameId"])
        setEnv(Memory.allocUtf16String(key), Memory.allocUtf16String("2288150"));

    const files = ["out/city52/middle-map-runtime-test.js"];
    if (globalThis.s8ObserveCityEntry) {
        files.push("tools/city52-test/observe-player-city.js");
        if (globalThis.s8CityMissions) files.push("tools/city52-test/facility-missions.js");
        if (!globalThis.s8SelectPlayer) files.push("tools/battle-test/start-fresh-scenario.js");
    }

    if (!globalThis.s8InteractiveTest)
        files.push("tools/city52-test/visual-probe.js", "out/city52/middle-map-demo.js",
            "out/city52/middle-map-scenario.js");
    const timer = setInterval(() => {
        const base = Process.mainModule.base;
        if (base.add(0x16479fd).readU8() !== 0x4c || base.add(0x2e98bc8).readPointer().isNull()) return;

        clearInterval(timer);
        try {
            for (const file of files)
                Script.evaluate("/" + file, "(function(){" + File.readAllText(root + "/" + file) + "\n})();");
            send({event: "city52-test-ready", interactive: !!globalThis.s8InteractiveTest});
        } catch (error) {
            send({event: "city52-test-error", message: String(error), stack: error.stack});
            throw error;
        }
    }, 200);
})();
