// Disposable test fixture. Use normal suggestion callbacks and enabled city commands.
(function () {
    const base = Process.mainModule.base;
    const native = (rva, result, args) => new NativeFunction(base.add(rva), result, args);
    const cityOf = native(0x1706E20, "pointer", ["pointer"]);
    const managerOf = native(0xF0B0, "pointer", []);
    const apply = native(0x1E9F990, "void", ["pointer", "uint8"]);
    const decide = native(0x764D40, "void", ["pointer"]);
    const click = native(0x16E7A0, "void", ["pointer", "pointer"]);
    const callback = Memory.alloc(16), argument = Memory.alloc(8);
    const steam = Process.getModuleByName("steam_api64.dll");
    const screenshots = new NativeFunction(steam.getExportByName("SteamAPI_SteamScreenshots_v003"), "pointer", []);
    const capture =
        new NativeFunction(steam.getExportByName("SteamAPI_ISteamScreenshots_TriggerScreenshot"), "void", ["pointer"]);
    const missions = [
        {name:"개간", facility:3, command:0x4f, activity:1},
        {name:"상업", facility:4, command:0x50, activity:11},
        {name:"기술", facility:6, command:0x53, activity:41},
        {name:"보수", facility:7, command:0x51, activity:21},
        {name:"치안", facility:5, command:0x52, activity:31}
    ];
    const file = new File(globalThis.s8CityTestRoot + "/out/city52/missions-" + Date.now() + ".jsonl", "w");
    let index = 0, stage = "waiting", officerId = 0, quarter = -1, blocked = "", clickedAt = 0;

    function record(event, extra = {}) {
        const row = {event, time:Date.now(), mission:missions[index]?.name, officerId, quarter, ...extra};
        file.write(JSON.stringify(row) + "\n");
        file.flush();
        send(row);
    }

    function shot() {
        const ctx = screenshots();
        if (!ctx.isNull()) capture(ctx);
    }

    function player() {
        const world = base.add(0x2e98bc8).readPointer();
        if (world.isNull()) return null;

        const officer = world.add(0xe0).readPointer();
        if (officer.isNull()) return null;

        const city = cityOf(officer);
        if (city.isNull() || city.add(8).readU8() !== 52 ||
            !city.equals(globalThis.s8CityTable.add(52*8).readPointer())) return null;

        const month = world.add(0x72d2).readU8();
        return {officer, city, id:officer.add(8).readU16(),
            quarter:world.add(0x72d0).readU16()*4 + Math.floor((month-1)/3)};
    }

    // In the suggestion state's polling step the work record holds the live
    // callback owner at +10 and the window at +20 (see 1E8B2C0).
    Interceptor.attach(base.add(0x1e8b2c0), {onEnter(args) {
        if (index === missions.length || stage === "clicked" || stage === "failed") return;

        const p = player();
        if (!p || (officerId && p.id !== officerId) || p.quarter === quarter) return;

        const rec = args[0].add(0x18).readPointer().readPointer().add(0x58).readPointer();
        const win = rec.add(0x20).readPointer();
        if (win.isNull() || !win.readPointer().equals(base.add(0x271aad8)) ||
            !win.add(0x1d0).readPointer().equals(p.city)) return;

        const card = win.add(0x1d8 + index*8).readPointer();
        if (card.isNull() || card.add(0x220).readU8() !== index+1) return;

        const handler = card.add(0x258+0x38).readPointer();
        if (handler.isNull() || !handler.add(8).readPointer().equals(rec.add(0x10))) return;

        if (stage === "applied") record("previous-quarter-uncompleted");
        quarter = p.quarter;
        officerId = p.id;
        if (p.officer.add(0x350).readU8() !== index+1) apply(rec.add(0x10),index+1);

        if (p.officer.add(0x350).readU8() !== index+1) {
            record("application-rejected");
            return;
        }

        stage = "applied";
        blocked = "";
        record("applied");
        shot();
        decide(handler);
    }});
    Interceptor.attach(base.add(0x1600e60), {onEnter(args) {this.layout=args[0];}, onLeave() {
        if (stage !== "applied") return;

        const mission = missions[index], layout = this.layout;
        if (!layout.readPointer().equals(base.add(0x25e5250)) || layout.add(0x294).readU8() !==
            mission.facility) return;

        const manager = managerOf(), count = manager.add(0x10).readU32();
        if (!count || manager.add(0x30).readU32() ||
            !manager.add(0x20).readPointer().add((count-1)*8).readPointer().readPointer()
            .equals(base.add(0x26cf258))) return;

        const p = player();
        if (!p || p.id !== officerId || p.quarter !== quarter || p.officer.add(0xf8).readU8() !== index+1) return;

        const menu = layout.add(0x1d8).readPointer();
        if (menu.isNull()) return;

        for (let i=0; i<8; ++i) {
            const btn = menu.add(0x1a0+8*i).readPointer();
            if (btn.isNull() || btn.add(0x288).readU16() !== mission.command) continue;

            if (!(btn.add(0x40).readU32() & 4)) {
                if (!blocked) {
                    blocked="disabled";
                    record("command-disabled");
                }

                return;
            }

            stage="clicked";
            clickedAt=Date.now();
            callback.add(8).writePointer(menu);
            argument.writePointer(btn);
            record("command-click",{facility:mission.facility, command:mission.command});
            shot();
            click(callback,argument);

            return;
        }
    }});
    Interceptor.attach(base.add(0x1840ab0), {onEnter(args) {
        if (stage !== "clicked") return;

        const state=args[0], activity=state.add(0x20).readPointer(), p=player();
        if (!p || p.id !== officerId || p.quarter !== quarter || activity.isNull() ||
            activity.add(0x38c).readU8() !== missions[index].activity) return;

        this.cityState=state.add(0x18).readPointer().add(0x130).readPointer();
    },onLeave() {
        if (!this.cityState || stage !== "clicked") return;

        const next=this.cityState.add(0x40).readPointer();
        if (next.isNull() || !next.readPointer().equals(base.add(0x2699018))) return;

        record("command-completed",{activity:missions[index].activity});
        shot();
        ++index;
        stage="waiting";
        if(index===missions.length) record("all-completed");
    }});
    setInterval(() => {
        if (stage === "clicked" && Date.now() - clickedAt >= 120000 && blocked !== "awaiting-result") {
            blocked = "awaiting-result";
            record("awaiting-command-result");
            shot();
        }
    }, 5000);
    record("waiting-for-city52-volunteer");
})();
