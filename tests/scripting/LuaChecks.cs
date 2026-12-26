using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.LuaHost;
using S8.Scripting;

// Runs MoonSharp over a fake engine: main.lua reaches officers and cities
// through the SDK handles, the sandbox hides files, and errors stay in Lua.
internal static unsafe class LuaChecks
{
    [StructLayout(LayoutKind.Sequential)]
    private struct Request
    {
        public ulong Session;
        public uint Kind, Index;
        public long Value;
    }

    private static ulong session = 40;
    private static readonly Dictionary<(ulong Id, uint Kind, uint Index), long> values = [];

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    internal static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
    {
        if (operation == 29)
        {
            new Span<byte>(data, (int)bytes).Clear();
            *(ulong*)data = session;
            *(ushort*)((byte*)data + 8) = 565;
            return 0;
        }
        if (operation is 30 or 31)
        {
            new Span<byte>(data, (int)bytes).Clear();
            *(ulong*)data = 0x100000 + target * 0x1000;
            *(ulong*)((byte*)data + 8) = session;
            *(ushort*)((byte*)data + 16) = (ushort)target;
            if (operation == 30)
                *(ushort*)((byte*)data + 18) = (ushort)values.GetValueOrDefault((target, (uint)EntityValueKind.Personality, 0u));
            return 1;
        }

        if (operation == (int)Operation.ReadOfficerName)
        {
            string name = "장수" + target;
            name.CopyTo(new Span<char>(data, name.Length));
            return name.Length;
        }

        if (operation == (int)Operation.ReadWorldSaveData)
        {
            if (data != null)
                saved.CopyTo(new Span<byte>(data, (int)bytes));
            return data == null ? saved.Length : 0;
        }

        if (operation == (int)Operation.StageWorldSaveData)
        {
            saved = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
            return 0;
        }

        if (operation is 33 or 34)
        {
            var request = *(Request*)data;
            if (request.Session != session)
                return (int)ConnectionStatus.StaleSession;
            var key = (target, request.Kind, request.Index);
            if (operation == 34)
                values[key] = request.Value;
            return values.GetValueOrDefault(key);
        }
        if (operation == 37)
        {
            // Officers for the season-background rules: 100 an emperor, 101 rank 3 and
            // 102 rank 9 of role 7, 103 role 4.
            var record = new Span<byte>(data, (int)bytes);
            record.Clear();
            var (role, rank, title) = target switch
            {
                100 => (1, 0, 1), 101 => (7, 3, 0), 102 => (7, 9, 0), _ => (4, 0, 0)
            };
            record[6] = (byte)rank;
            record[7] = (byte)title;
            record[8] = (byte)role;
            record[11] = (byte)((rank != 0 ? 32 : 0) | (title != 0 ? 64 : 0));

            // 200 은 1번 도시의 장수, 201 은 같은 도시의 미등장 장수, 202 는 3번 도시의 재야.
            if (target is >= 200 and <= 202)
            {
                record[8] = (byte)(target == 201 ? 13 : target == 202 ? 9 : 7);
                record[9] = 2;
                record[10] = (byte)(target == 202 ? 3 : 1);
                record[11] = (byte)(target == 202 ? 2 : 3);
            }

            return 0;
        }
        if (operation == 68) // NewUiId
            return ++nextOwner;
        if (operation == 70) // SetEffectShare: the manager's store, as in script_host.cpp.
        {
            var key = ((int)target, argument);
            if (bytes == 0) shares.Remove(key);
            else shares[key] = new ReadOnlySpan<byte>(data, (int)bytes).ToArray();
            return ++shareRevision;
        }
        if (operation == 71) // ReadEffectShare
        {
            if (argument == 0)
                return shareRevision;
            byte[] joined = shares.Where(entry => entry.Key.Item1 == (int)target).OrderBy(entry => entry.Key.Item2)
                .SelectMany(entry => entry.Value).ToArray();
            if (data != null && joined.Length <= bytes)
                joined.CopyTo(new Span<byte>(data, (int)bytes));
            return joined.Length;
        }
        if (operation == (int)Operation.ReadCityAffiliation)
        {
            new Span<byte>(data, (int)bytes).Clear();
            return 0;
        }

        if (operation == (int)Operation.RequestPlayerReady)
            return 0;

        if (operation == (int)Operation.RegisterMenu)
        {
            if (*(MenuSurface*)data == MenuSurface.InGameEdit)
                editAction = ((int*)data)[1];
            return 0;
        }
        if (operation == (int)Operation.ReleaseUiRegistration)
            return 0;
        if (operation == 69)
        {
            background = (int)target;
            return 0;
        }
        return (int)ConnectionStatus.InvalidApi;
    }

    private static byte[] saved = [];
    private static int background;
    private static int nextOwner, editAction;
    private static long shareRevision;
    private static readonly Dictionary<(int, long), byte[]> shares = [];

    // Asks the season-background sample for one background; 0 = left as the game's.
    private static int Background(LuaMod mod, int scene, bool alternate, int original, int officer, int month = 3, int count = 99, int location = 0)
    {
        background = 0;
        mod.World.DispatchActivity(ScriptEvent.BackgroundRequested, scene | (alternate ? 0x10 : 0) | (month << 8) | (count << 16) | (location << 24),
            original | (officer << 16));
        return background;
    }

    private const string Script = """
        local me = game.player
        me.gold = 500
        me.gold = me.gold + 25
        me.intelligence = 99
        log("gold=" .. me.gold .. " int=" .. me.intelligence .. " id=" .. me.id)
        log("sandbox=" .. tostring(io) .. tostring(os) .. tostring(require) .. tostring(ffi)
          .. tostring(loadstring) .. tostring(dofile) .. tostring(debug))
        me.gold = -1
        me.strength = 300
        log("clamped=" .. me.gold .. "," .. me.strength)
        local ok, err = pcall(function() me.gold = 1.5 end)
        log("fraction=" .. tostring(ok) .. " " .. err)
        log("unknown=" .. tostring((pcall(function() return me.nope end))))
        local city = game.city(1)
        city.grain = 300
        log("grain=" .. city.grain .. " limit_write=" .. tostring((pcall(function() city.technology_limit = 3 end))))
        keep = me
        effect "Lua 회복" {
          description = "턴이 끝날 때 {value}% 회복",
          turn_end = function(unit, value) log("ran " .. value) end,
        }
        effect "고정" { id = "lua.pinned", description = "y", turn_start = function() end }
        log("no_handler=" .. tostring((pcall(function() effect "빈 효과" { description = "y" } end))))
        events.on("month_changed", function(d)
          log("month=" .. d.year .. "/" .. d.month .. " from " .. d.previous_month
            .. " keep=" .. tostring((pcall(function() return keep.gold end))))
        end)
        """;

    // mod_p.wind 는 풍운이 없으면 0, 있으면 사건 처리 안에서도 풍운이 가진 값을 돌려준다.
    private static void CheckWind(string directory, Action<bool, string> check)
    {
        string log = Path.Combine(directory, "lua.log");
        File.WriteAllText(Path.Combine(directory, "main.lua"), """
            log("old=" .. tostring(wind) .. " absent=" .. mod_p.wind("title.id", 7))
            events.on("month_changed", function()
              local w = mod_p.wind
              log("wind=" .. w("title.id", 7) .. "," .. w("title.points", 7) .. "," .. w("facility.tier", 1, 3)
                .. "," .. w("force.on", 2, 1) .. "," .. w("force.months", 2, 1) .. "," .. w("city.schemes", 1))
              log("typo=" .. select(2, pcall(function() return w("title.nope", 7) end)))
              log("group=" .. select(2, pcall(function() return w("title") end)))
            end)
            """);
        using var mod = new LuaMod();
        ((IScriptModule)mod).Initialize(new ModContext("fixture", directory));
        check(File.ReadAllText(log).Contains("old=nil absent=0"), "풍운이 없으면 0, 옛 이름은 없음");

        var facts = new S8.Titles.WindFacts(
            new Dictionary<ushort, S8.Titles.TitleMod.OfficerTitle> { [7] = new(30, "양장") }, 0,
            new Dictionary<ushort, S8.Titles.ConstructionSlot[]>(), [], new HashSet<ushort>(),
            [new S8.Titles.ActiveEffect(S8.Titles.SchemeEffects.Seal, 3, 2, 0, [], 12)], [], 10, 10, 6, _ => 2, _ => 0);
        AppDomain.CurrentDomain.SetData(S8.Titles.WindCodes.Service,
            (Func<string, int, int, bool, double>)((key, first, second, _) => facts.Ask(key, first, second)));
        try
        {
            mod.World.DispatchActivity(ScriptEvent.MonthChanged, 200 | (3 << 16), 200 | (4 << 16));
        }
        finally
        {
            AppDomain.CurrentDomain.SetData(S8.Titles.WindCodes.Service, null);
        }

        string text = File.ReadAllText(log);
        check(text.Contains("wind=102,30,1,1,3,1"), "월 변경 사건에서 풍운 값 조회: " + text);
        check(text.Contains("풍운에 없는 조회 항목: title.nope") && text.Contains("풍운에 없는 조회 항목: title" + Environment.NewLine),
            "없는 항목은 이름을 알려 주는 오류: " + text);
    }

    private static void CheckWindPhases(string directory, Action<bool, string> check)
    {
        string log = Path.Combine(directory, "lua.log");
        File.Delete(log);
        Put(565, EntityValueKind.Date, 0, 207 | (9 << 16));
        Put(200, EntityValueKind.Personality, 0, 9);
        var owner = new object();
        EffectCatalog.UseBindings(owner, personality => personality == 9 ? [new EffectSlot("wind.rest", 80)] : null);
        string Count(string word) => File.ReadAllText(log).Split(word).Length - 1 + "번";

        var mod = Load(directory, """
            local function recover()
              local me = game.player
              me.action_points = math.min(255, math.max(0, me.action_points + 300))
              log(string.format("[행동력 %d]", me.action_points))
            end
            menu.add("in_game_edit", "행동력 회복", recover)
            events.on("mod_p_wind_night", function(d)
              log("[밤 " .. d.year .. "/" .. d.month .. "]")
              recover()
            end)
            events.on("mod_p_wind_dawn", function(d) log("[새벽 " .. d.year .. "/" .. d.month .. "]") end)
            effect "야간 회복" { id = "wind.rest", description = "{value}",
              mod_p_wind_night = function(o, value, e)
                o.action_points = value
                log("[효과 " .. o.id .. " " .. e.city.id .. " " .. e.month .. "]")
              end,
            }
            log("bad=" .. tostring((pcall(function() effect "x" { description = "", mod_p_wind_dawn = 1 } end))))
            """);

        void Rest(int kind) => mod.World.DispatchActivity(ScriptEvent.PlayerReady, 0, kind);
        void Dawn() => (AppDomain.CurrentDomain.GetData(S8.Titles.WindCodes.DawnSignal) as Action)?.Invoke();

        Rest(8); // 야간을 건너뛴 휴양
        Rest(0);
        Rest(7);
        Rest(2);
        check(Count("[밤") == "0번", "밤 신호만으로는 실행하지 않음");
        Rest(0);
        Rest(0);
        string text = File.ReadAllText(log);
        check(Count("[밤 207/9]") == "1번" && Count("[효과 200 1 9]") == "1번" && Count("[새벽") == "0번",
            "밤이 되면 사건과 효과가 한 번씩 실행: " + text);
        check(values.GetValueOrDefault((200ul, (uint)EntityValueKind.ActionPoints, 0u)) == 80, "밤 효과가 행동력을 바꿈");
        check(Count("[행동력 255]") == "1번", "야간에 주인공 행동력 상한 적용");
        ((IScriptModule)mod).Dispatch(ScriptEvent.MenuClick, 0, editAction);
        check(Count("[행동력 255]") == "2번", "게임 중 편집 메뉴에서 주인공 행동력 회복");
        check(text.Contains("bad=false"), "함수가 아닌 처리기 거절");

        Dawn();
        Rest(0);
        check(Count("[새벽 207/9]") == "1번" && Count("[밤") == "1번", "새벽 사건은 한 번 실행");

        Rest(7);
        Put(565, EntityValueKind.Date, 0, 207 | (10 << 16));
        Rest(0);
        check(Count("[밤") == "1번", "기다리는 사이 달이 넘어가면 버림");

        ((IDisposable)mod).Dispose();
        check(AppDomain.CurrentDomain.GetData(S8.Titles.WindCodes.DawnSignal) is null, "모드를 내리면 새벽 신호에서 빠짐");
        EffectCatalog.Withdraw(owner);
        values.Remove((200, (uint)EntityValueKind.Personality, 0));
    }

    private static LuaMod Load(string directory, string script)
    {
        File.WriteAllText(Path.Combine(directory, "main.lua"), script);
        var mod = new LuaMod();
        ((IScriptModule)mod).Initialize(new ModContext("fixture", directory));
        return mod;
    }

    private static void Put(ushort id, EntityValueKind kind, uint index, long value) =>
        values[(id, (uint)kind, index)] = value;

    // 날짜, 목록, 새로 연 값과 세이브 저장.
    private static void CheckWorldValues(string directory, Action<bool, string> check)
    {
        string log = Path.Combine(directory, "lua.log");
        Put(565, EntityValueKind.Date, 0, 207 | (9 << 16));
        Put(200, EntityValueKind.Loyalty, 0, 88);
        Put(200, EntityValueKind.Sex, 0, 1);
        Put(200, EntityValueKind.Intimacy, 202, 75);
        Put(200, EntityValueKind.Relation, 202, 2);
        Put(1, EntityValueKind.AdjacentCity, 0, 3);
        Put(1, EntityValueKind.ForceFriendship, 2, 64);
        Put(1, EntityValueKind.Allied, 3, 1);

        using (Load(directory, """
            log("date=" .. game.date.year .. "/" .. game.date.month)
            local ids = {}
            for _, o in ipairs(game.officers()) do ids[#ids + 1] = o.id end
            log("officers=" .. table.concat(ids, ",") .. " cities=" .. #game.cities())
            local a, b, c = game.officer(200), game.officer(202), game.city(1)
            a.strategy_points = 99
            log("officer=" .. a.name .. "," .. a.loyalty .. "," .. tostring(a.female) .. "," .. tostring(b.female)
              .. "," .. a.strategy_points .. "," .. a:intimacy(b) .. "," .. a:relation(b) .. "," .. b:relation(a))
            a:set_intimacy(b, 500)
            log("intimacy=" .. a:intimacy(b))
            c.conscripts = 1234
            local near = c:adjacent()
            log("city=" .. c.conscripts .. "," .. #near .. "," .. near[1].id .. "," .. c:friendship(2)
              .. "," .. tostring(c:allied(near[1])) .. "," .. tostring(near[1]:allied(c)))
            for i, f in ipairs({ function() a.loyalty = 1 end, function() a.name = 1 end, function() c.force_id = 1 end,
                function() return a:intimacy(c) end, function() return a.intimacy(b) end,
                function() return c:friendship(99) end }) do
              log("refuse" .. i .. "=" .. select(2, pcall(f)))
            end
            """)) { }

        string text = File.ReadAllText(log);
        check(text.Contains("date=207/9"), "현재 날짜: " + text);
        check(text.Contains("officers=200,202 cities=67"), "미등장 장수를 뺀 무장 목록과 도시 목록: " + text);
        check(text.Contains("officer=장수200,88,true,false,15,45,spouse,none"), "무장 이름과 값: " + text);
        check(text.Contains("intimacy=100"), "친밀은 범위 안으로 잘림: " + text);
        check(text.Contains("city=1234,1,3,64,true,false"), "도시 값과 관계: " + text);
        check(text.Contains("무장의 loyalty 는 읽기 전용") && text.Contains("무장의 name 는 읽기 전용")
            && text.Contains("도시의 force_id 는 읽기 전용"), "읽기 전용 값: " + text);
        check(text.Contains("무장이 필요합니다") && text.Contains("a:intimacy") == false && text.Contains(":intimacy(")
            && text.Contains("세력 번호는 1–51"), "잘못된 인자 안내: " + text);

        CheckSave(directory, log, check);
    }

    private static void CheckSave(string directory, string log, Action<bool, string> check)
    {
        saved = System.Text.Encoding.UTF8.GetBytes("""{"Version":1,"Values":{"other.mod":7}}""");
        string manifest = Path.Combine(directory, "mod.json");
        File.WriteAllText(manifest, """{"id":"my.save"}""");

        using (Load(directory, """
            log("empty=" .. tostring(save.get("bonus")) .. "," .. save.get("bonus", 5))
            save.set("bonus", 10.5) save.set("name", "가나") save.set("on", false) save.set("gone", 1)
            save.set("gone", nil)
            for i, v in ipairs({ {}, 0/0, string.rep("x", 70000) }) do
              log("save_refuse" .. i .. "=" .. select(2, pcall(save.set, "bad", v)))
            end
            """)) { }
        // 새 모듈은 게임을 다시 켠 것과 같다. 끄기(false)를 저장한 값은 기본값으로 바뀌지 않아야 한다.
        const string Reader = "log('read=' .. tostring(save.get('bonus')) .. ',' .. tostring(save.get('name'))"
            + " .. ',' .. tostring(save.get('on', true)) .. ',' .. tostring(save.get('gone')))";
        using (Load(directory, Reader)) { }
        string text = File.ReadAllText(log);
        check(text.Contains("empty=nil,5"), "저장한 적 없는 값: " + text);
        check(text.Contains("read=10.5,가나,false,nil"), "다시 불러온 저장 값: " + text);
        check(text.Contains("숫자, 문자열, 참·거짓") && text.Contains("64KB"), "저장할 수 없는 값 거절: " + text);

        File.WriteAllText(manifest, """{"id":"other.save"}""");
        using (Load(directory, Reader)) { }
        check(File.ReadAllText(log).Contains("read=nil,nil,true,nil"), "다른 모드의 저장 값은 보이지 않음");
        string json = System.Text.Encoding.UTF8.GetString(saved);
        check(json.Contains("\"other.mod\":7") && json.Contains("\"lua:my.save\""), "다른 자료 유지: " + json);
        File.Delete(manifest);
    }

    public static int Run()
    {
        int checks = 0;
        void Check(bool value, string message)
        {
            if (!value)
                throw new Exception(message);
            ++checks;
        }

        string directory = Path.Combine(Path.GetTempPath(), "s8-lua-checks-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(directory);
        string log = Path.Combine(directory, "lua.log");

        NativeApi api = new()
        {
            Version = NativeContract.Version,
            Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities = NativeCapability.GameData | NativeCapability.Ui },
            Invoke = &Invoke
        };
        nint previous = Native.Enter(&api);
        try
        {
            File.WriteAllText(Path.Combine(directory, "main.lua"), Script);
            var mod = new LuaMod();
            IScriptModule module = mod;
            module.Initialize(new ModContext("fixture", directory));
            string text = File.ReadAllText(log);

            Check(text.Contains("gold=525 int=99 id=565"), "Lua reads and writes officer values through the handle: " + text);
            Check(text.Contains("sandbox=nilnilnilnilnilnilnil"), "The sandbox exposes no file, module or debug access: " + text);
            Check(text.Contains("clamped=0,255"), "An out-of-range value clamps to the field range: " + text);
            Check(text.Contains("fraction=false main.lua:(11,") && text.Contains("gold"),
                "A fractional value raises a Lua error at the script line: " + text);
            Check(text.Contains("unknown=false"), "An unknown field is an error, not nil");
            Check(text.Contains("grain=300 limit_write=false"), "City fields write, read-only fields refuse");
            string healId = Path.GetFileName(directory) + "/Lua 회복";
            Check(EffectCatalog.Find(healId)?.Name == "Lua 회복"
                && EffectCatalog.Render(new(healId, 25)) == "턴이 끝날 때 25% 회복",
                "An effect is keyed by mod folder and name, and its description takes the slot value");
            Check(EffectCatalog.Find("lua.pinned")?.Name == "고정", "An explicit id pins the effect key");
            Check(text.Contains("no_handler=false") && EffectCatalog.Find(Path.GetFileName(directory) + "/빈 효과") == null,
                "An effect without any battle moment is refused");

            mod.World.DispatchActivity(ScriptEvent.MonthChanged, 200 | (1 << 16), 200 | (2 << 16));
            Check(File.ReadAllText(log).Contains("month=200/2 from 1 keep=true"), "Lua receives world events with dates");

            ++session;
            mod.World.RefreshSession();
            mod.World.DispatchActivity(ScriptEvent.MonthChanged, 200 | (2 << 16), 200 | (3 << 16));
            Check(File.ReadAllText(log).Contains("month=200/3 from 2 keep=false"),
                "An officer kept from an earlier session is refused");
            module.Dispose();
            Check(EffectCatalog.Find(healId) == null && EffectCatalog.Find("lua.pinned") == null, "Unloading the Lua mod withdraws its effects");
            // A NativeAOT mod has its own SDK copy: what another copy published reaches
            // this one only through the manager's store.
            shares[(0, 999)] = System.Text.Encoding.UTF8.GetBytes("aot.effect다른 사본 효과값 {value}");
            ++shareRevision;
            Check(EffectCatalog.Find("aot.effect") is { Name: "다른 사본 효과" }
                    && EffectCatalog.Render(new EffectSlot("aot.effect", 7)) == "값 7",
                "An effect another SDK copy published is listed and rendered");
            shares.Remove((0, 999));
            ++shareRevision;
            Check(EffectCatalog.Find("aot.effect") == null, "Its withdrawal reaches this copy too");

            string sample = Path.Combine(AppContext.BaseDirectory, "season-bg", "main.lua");
            File.Copy(sample, Path.Combine(directory, "main.lua"), true);
            var seasons = new LuaMod();
            ((IScriptModule)seasons).Initialize(new ModContext("season", directory));
            Check(Background(seasons, 0, true, 34, 100) == 39, "An emperor met in a talk gets the palace");
            Check(Background(seasons, 0, true, 34, 101) == 35 && Background(seasons, 0, true, 34, 102) == 0,
                "A rank range rule comes before the role's plain rule");
            Check(Background(seasons, 0, false, 5, 103) == 0, "The first talk set keeps the game's background");
            Check(Background(seasons, 1, false, 34, 103) == 35 && Background(seasons, 1, false, 13, 103) == 0,
                "A scene changes only background 34, by the player's role");
            // The answer is background | picture << 16: a season picture shows under the
            // background's own number, so the game's background count does not limit it.
            Check(Background(seasons, 1, false, 13, 103, 8) == 82 << 16 && Background(seasons, 1, false, 13, 103, 11) == 83 << 16,
                "Autumn and winter show the season pictures under the same background");
            Check(Background(seasons, 1, false, 34, 103, 11) == (35 | 73 << 16),
                "A role background takes its winter picture as well");
            Check(Background(seasons, 1, false, 34, 103, 11, 65) == (35 | 73 << 16),
                "Season pictures do not need a raised background count");
            Check(Background(seasons, 2, false, 5, 103, 10) == 77 << 16 && Background(seasons, 2, false, 34, 103, 10) == 72 << 16
                    && Background(seasons, 2, false, 34, 103, 5) == 0,
                "The monthly sweep gives each background its own season picture, and none in summer");
            Check(Background(seasons, 2, false, 5, 103, 10, 99, 31) == 0 && Background(seasons, 2, false, 5, 103, 10, 99, 25) == 77 << 16,
                "No season picture while the player is in Yongchang, one in Hanzhong");
            ((IScriptModule)seasons).Dispose();

            File.WriteAllText(Path.Combine(directory, "main.lua"),
                "events.on('background', function(e) if e.scene == 'picture' then return nil, 42 end end)");
            using var unfiltered = new LuaMod();
            ((IScriptModule)unfiltered).Initialize(new ModContext("fixture", directory));
            Check(Background(unfiltered, 2, false, 1, 103) == 42 << 16, "목록 없는 기존 처리기는 모든 그림 수신");

            CheckWind(directory, Check);
            CheckWindPhases(directory, Check);
            CheckWorldValues(directory, Check);

            File.WriteAllText(Path.Combine(directory, "main.lua"), "local x = = 1");
            bool rejected = false;
            try { ((IScriptModule)new LuaMod()).Initialize(new ModContext("fixture", directory)); }
            catch (InvalidOperationException error) { rejected = error.Message.Contains("main.lua:(1,"); }
            Check(rejected, "A syntax error fails the load with the script position");
        }
        finally
        {
            Native.Leave(previous);
        }

        return checks;
    }
}
