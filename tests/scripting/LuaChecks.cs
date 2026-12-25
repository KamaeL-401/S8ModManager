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
    private static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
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

            return 1;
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

        if (operation == 69)
        {
            background = (int)target;
            return 0;
        }

        return (int)ConnectionStatus.InvalidApi;
    }

    private static int background;
    private static int nextOwner;
    private static long shareRevision;

    private static readonly Dictionary<(int, long), byte[]> shares = [];

    // Asks the season-background sample for one background; 0 = left as the game's.
    private static int Background(LuaMod mod, int scene, bool alternate, int original, int officer, int month = 3,
        int count = 99, int location = 0)
    {
        background = 0;
        mod.World.DispatchActivity(ScriptEvent.BackgroundRequested,
            scene | (alternate ? 0x10 : 0) | (month << 8) | (count << 16) | (location << 24),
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
            Connection = new() { Capabilities = NativeCapability.GameData },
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

            Check(text.Contains("gold=525 int=99 id=565"),
                "Lua reads and writes officer values through the handle: " + text);
            Check(text.Contains("sandbox=nilnilnilnilnilnilnil"),
                "The sandbox exposes no file, module or debug access: " + text);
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
            Check(text.Contains("no_handler=false")
                && EffectCatalog.Find(Path.GetFileName(directory) + "/빈 효과") == null,
                "An effect without any battle moment is refused");

            mod.World.DispatchActivity(ScriptEvent.MonthChanged, 200 | (1 << 16), 200 | (2 << 16));
            Check(File.ReadAllText(log).Contains("month=200/2 from 1 keep=true"),
                "Lua receives world events with dates");

            ++session;
            mod.World.RefreshSession();
            mod.World.DispatchActivity(ScriptEvent.MonthChanged, 200 | (2 << 16), 200 | (3 << 16));
            Check(File.ReadAllText(log).Contains("month=200/3 from 2 keep=false"),
                "An officer kept from an earlier session is refused");
            module.Dispose();
            Check(EffectCatalog.Find(healId) == null && EffectCatalog.Find("lua.pinned") == null,
                "Unloading the Lua mod withdraws its effects");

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
            Check(Background(seasons, 1, false, 13, 103, 8) == 82 << 16
                && Background(seasons, 1, false, 13, 103, 11) == 83 << 16,
                "Autumn and winter show the season pictures under the same background");
            Check(Background(seasons, 1, false, 34, 103, 11) == (35 | 73 << 16),
                "A role background takes its winter picture as well");
            Check(Background(seasons, 1, false, 34, 103, 11, 65) == (35 | 73 << 16),
                "Season pictures do not need a raised background count");
            Check(Background(seasons, 2, false, 5, 103, 10) == 77 << 16
                && Background(seasons, 2, false, 34, 103, 10) == 72 << 16
                    && Background(seasons, 2, false, 34, 103, 5) == 0,
                "The monthly sweep gives each background its own season picture, and none in summer");
            Check(Background(seasons, 2, false, 5, 103, 10, 99, 31) == 0
                && Background(seasons, 2, false, 5, 103, 10, 99, 25) == 77 << 16,
                "No season picture while the player is in Yongchang, one in Hanzhong");
            Check(Background(seasons, 2, false, 1, 103, 10) == 0, "교체 대상 밖의 그림 유지");

            long start = GC.GetAllocatedBytesForCurrentThread();
            int changed = 0;
            for (int round = 0; round < 100; ++round)
                for (int id = 1; id <= 99; ++id)
                    if (Background(seasons, 2, false, id, 103, 10) != 0) ++changed;
            long allocated = GC.GetAllocatedBytesForCurrentThread() - start;
            Console.WriteLine($"월별 그림 9900회 조회 할당 {allocated}바이트, 교체 {changed}건");
            Check(changed == 1700, "겨울 그림 17종을 매번 교체");
            ((IScriptModule)seasons).Dispose();

            File.WriteAllText(Path.Combine(directory, "main.lua"),
                "events.on('background', function(e) if e.scene == 'picture' then return nil, 42 end end)");
            using var unfiltered = new LuaMod();
            ((IScriptModule)unfiltered).Initialize(new ModContext("fixture", directory));
            Check(Background(unfiltered, 2, false, 1, 103) == 42 << 16, "목록 없는 기존 처리기는 모든 그림 수신");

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
