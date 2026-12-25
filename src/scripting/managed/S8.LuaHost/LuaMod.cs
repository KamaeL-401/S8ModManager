using MoonSharp.Interpreter;
using MoonSharp.Interpreter.Interop;
using S8.Scripting;

namespace S8.LuaHost;

// Runs main.lua from the mod folder over the SDK's flat layer, on MoonSharp (a Lua
// interpreter written in C#). Lua gets only base (without load/dofile/require),
// string, table, math, bit32, coroutine and error handling: no io, os or debug,
// so a script cannot reach files or the process.
public sealed class LuaMod : ScriptMod
{
    private const CoreModules Sandbox =
        CoreModules.GlobalConsts | CoreModules.TableIterators | CoreModules.Metatables | CoreModules.String
        | CoreModules.Table | CoreModules.Basic | CoreModules.ErrorHandling | CoreModules.Math
        | CoreModules.Bit32 | CoreModules.Coroutine;

    private Script? script;
    private ScriptedTraitComponent? currentTrait;
    private ModLog log = null!;

    private readonly List<(string Id, DynValue Function)> monthly = [];
    private readonly List<(string Id, DynValue Function, string Description)> incomeEffects = [];
    private readonly List<(string Id, DynValue Function)> statEffects = [];
    private readonly List<(string Id, DynValue Function)> tacticReceiveEffects = [];
    private readonly List<(string Id, DynValue Function)> tacticUsesEffects = [];
    private readonly List<(string Id, DynValue Function)> tacticEnvironmentEffects = [];
    private readonly List<(string Id, DynValue Function)> tacticAreaEffects = [];
    private readonly List<(string Id, DynValue Function)> schemeEffects = [];
    private readonly List<(string Id, DynValue Function)> inspectionCostEffects = [];
    private sealed record IncomeHolder(ushort Officer, ushort Personality, string Effect, int Value, byte Role,
        bool Governor);

    private Dictionary<byte, List<IncomeHolder>>? incomeHolders;
    private ulong incomeHoldersSession;
    private long incomeHoldersBuilt;
    // Traits can be given or taken in the editor mid-month, so the index is rebuilt
    // when it is older than this.
    private const long IncomeHoldersLifetimeMs = 2000;

    // An officer or city as Lua sees it: bound to the session it was taken in.
    private sealed record EntityRef(LuaMod Mod, bool IsOfficer, ulong Session, ushort Id);

    protected override void OnLoad()
    {
        string directory = Context.ModDirectory;
        log = new ModLog(Path.Combine(directory, "lua.log"));
        Log($"루아 {typeof(LuaMod).Assembly.GetName().Version} 적재 시작");
        script = new Script(Sandbox);
        script.Options.DebugPrint = Log;

        try
        {
            Run(Prelude.Source, "prelude", RawTable(script));
            string path = Path.Combine(directory, "main.lua");
            if (!File.Exists(path) && Path.GetFileName(Path.TrimEndingDirectorySeparator(directory)) == "s8.lua-effect")
            {
                using var file = File.Open(path, FileMode.CreateNew, FileAccess.Write);
                Log("새 main.lua 생성");
            }

            string source = File.ReadAllText(path);
            string user = LegacyExamples.UserSource(source);
            if (source != user && user != source.ReplaceLineEndings("\n"))
                Log("기존 예제 등록문 제외");
            Run(user, "main.lua", null);
        }
        catch (Exception error)
        {
            // The host reports load failures nowhere a player can read; keep them beside the script.
            Log($"적재 실패 {error.GetType().Name} {error.Message}");
            throw;
        }

        Log($"적재: 월 변경 효과 {monthly.Count}개, 수입 효과 {incomeEffects.Count}개, 전투 능력치 효과 {statEffects.Count}개, 계략 효과 {schemeEffects.Count}개");
    }

    protected override void OnUnload()
    {
        if (monthly.Count != 0)
            World.MonthChanged -= RunMonthly;
        monthly.Clear();
        if (incomeEffects.Count != 0)
        {
            World.CityIncomeRequested -= RunIncome;
            World.MonthChanged -= ForgetIncomeHolders;
            World.MonthChanged -= AnnounceIncome;
        }

        incomeEffects.Clear();
        if (statEffects.Count != 0)
            World.BattleStatRequested -= RunBattleStat;
        statEffects.Clear();
        if (tacticReceiveEffects.Count != 0)
            World.TacticReceiveRequested -= RunBattleStat;
        tacticReceiveEffects.Clear();
        if (tacticUsesEffects.Count != 0)
            World.TacticUsesRequested -= RunBattleStat;
        tacticUsesEffects.Clear();
        if (tacticEnvironmentEffects.Count != 0)
            World.TacticEnvironmentRequested -= RunBattleStat;
        tacticEnvironmentEffects.Clear();
        if (tacticAreaEffects.Count != 0)
            World.TacticAreaRequested -= RunBattleStat;
        tacticAreaEffects.Clear();
        if (schemeEffects.Count != 0)
            World.SchemeRequested -= RunScheme;
        schemeEffects.Clear();
        if (inspectionCostEffects.Count != 0)
            World.InspectionCostRequested -= RunInspectionCost;
        inspectionCostEffects.Clear();
        incomeHolders = null;
        script = null;
        currentTrait = null;
    }

    private void Run(string code, string name, Table? raw)
    {
        try
        {
            var chunk = script!.LoadString(code, null, name);
            if (raw == null)
                script.Call(chunk);
            else
                script.Call(chunk, DynValue.NewTable(raw));
        }
        catch (InterpreterException error)
        {
            throw new InvalidOperationException($"Lua 오류: {error.DecoratedMessage ?? error.Message}");
        }
    }

    private Table RawTable(Script s)
    {
        var raw = new Table(s);
        void Add(string name, Func<CallbackArguments, DynValue[]> body) =>
            raw[name] = DynValue.NewCallback((_, args) => Guard(args, body));

        Add("menu_add", MenuAdd);
        Add("player", _ => [Entity(true, World.PlayerOfficer.Id)]);
        Add("officer", a => [Entity(true, World.Officer(Whole<ushort>(Number(a, 0, "무장 번호"), "무장 번호")).Id)]);
        Add("city", a => [Entity(false, World.City(Whole<ushort>(Number(a, 0, "도시 번호"), "도시 번호")).Id)]);
        Add("inspection_cost", a => [DynValue.NewNumber(
            World.Officer(Whole<ushort>(Number(a, 0, "무장 번호"), "무장 번호"))
                .InspectionCost(Whole<byte>(Number(a, 1, "견문 번호"), "견문 번호")))]);
        Add("district_sentiment", a =>
        {
            var city = World.City(Whole<ushort>(Number(a, 0, "도시 번호"), "도시 번호"));
            var district = Whole<byte>(Number(a, 1, "시설 번호"), "시설 번호");
            if (a[2].IsNil())
                return [DynValue.NewNumber(city.DistrictSentiment(district))];

            city.SetDistrictSentiment(district, Whole<int>(Number(a, 2, "민심"), "민심"));
            return [];
        });
        Add("events_on", EventsOn);
        Add("effect_define", EffectDefine);
        Add("trait_show", a => {
            Trait.Show(String(a, 0, "대사"));
            return [];
        });
        Add("trait_get", TraitGet);
        Add("unit_get", UnitGet);
        Add("unit_restore",
            a => [DynValue.NewNumber(Trait.Unit.RestoreSoldiers(Whole<uint>(Number(a, 0, "회복량"), "회복량")))]);
        Add("unit_morale", a => [DynValue.NewNumber(Trait.Unit.AddMorale(Whole<int>(Number(a, 0, "전의"), "전의")))]);
        Add("battle_units", BattleUnits);
        Add("battle_morale", a =>
        {
            ulong id = Whole<ulong>(Number(a, 0, "부대 번호"), "부대 번호");
            var unit = Effects.Battle.FindUnit(id)?.GetComponent<BattleUnitComponent>()
                ?? throw new ArgumentException($"전투에 없는 부대: {id}");
            _ = Trait;

            return [DynValue.NewNumber(unit.AddMorale(Whole<int>(Number(a, 1, "전의"), "전의")))];
        });
        Add("log", a => {
            Log(a[0].ToPrintString());
            return [];
        });

        return raw;
    }

    // Every raw entry reports failure as (false, message); the prelude raises it
    // with error() so the position points at the script line.
    private static DynValue Guard(CallbackArguments args, Func<CallbackArguments, DynValue[]> body)
    {
        try
        {
            return DynValue.NewTuple([DynValue.True, .. body(args)]);
        }
        catch (Exception exception) when (exception is not InterpreterException)
        {
            return DynValue.NewTuple(DynValue.False, DynValue.NewString(exception.Message));
        }
    }

    private static string String(CallbackArguments a, int index, string what) =>
        a[index].Type == DataType.String ? a[index].String
        : throw new ArgumentException($"{what}: 문자열이 필요합니다.");

    private static double Number(CallbackArguments a, int index, string what) =>
        a[index].Type == DataType.Number ? a[index].Number : throw new ArgumentException($"{what}: 숫자가 필요합니다.");

    private static DynValue Function(CallbackArguments a, int index) =>
        a[index].Type == DataType.Function ? a[index] : throw new ArgumentException("함수가 필요합니다.");

    private static T Whole<T>(double value, string what) where T : struct, System.Numerics.INumber<T>
    {
        if (value != Math.Floor(value))
            throw new ArgumentException($"{what}: 정수가 필요합니다.");
        try { return T.CreateChecked(value); }
        catch (OverflowException) { throw new ArgumentException($"{what}: 범위를 벗어났습니다 ({value})."); }
    }

    private void Invoke(DynValue function, DynValue? argument = null) => Call(function, argument);

    private DynValue? Call(DynValue function, DynValue? argument = null, string? effect = null)
    {
        if (script == null)
            return null;
        try
        {
            return argument == null ? script.Call(function) : script.Call(function, argument);
        }
        catch (InterpreterException error)
        {
            Log($"호출 오류 효과={effect ?? "일반"} {error.DecoratedMessage ?? error.Message}");
            return null;
        }
    }

    private void Log(string text) => log.Write(text);


    private DynValue Entity(bool isOfficer, ushort id) =>
        UserData.Create(new EntityRef(this, isOfficer, World.SessionId, id), EntityDescriptor.Instance);

    private DynValue[] MenuAdd(CallbackArguments a)
    {
        var surface = String(a, 0, "메뉴 위치") switch
        {
            "title_edit" => MenuSurface.TitleEdit,
            "in_game_edit" => MenuSurface.InGameEdit,
            "function" => MenuSurface.Function,
            "palace" => MenuSurface.Palace,
            var other => throw new ArgumentException(
                $"알 수 없는 메뉴 위치: {other} (title_edit, in_game_edit, function, palace)")
        };

        string label = String(a, 1, "메뉴 이름");
        var function = Function(a, 2);
        AddMenu(surface, label, () => Invoke(function));

        return [];
    }

    private DynValue[] EventsOn(CallbackArguments a)
    {
        string name = String(a, 0, "사건 이름");
        var function = Function(a, 1);

        void PutDate(Table t, string prefix, GameDate date)
        {
            t[prefix + "year"] = (double)date.Year;
            t[prefix + "month"] = (double)date.Month;
        }

        switch (name)
        {
            case "month_changed":
                World.MonthChanged += month =>
                {
                    var t = new Table(script);
                    PutDate(t, "", month.Current);
                    PutDate(t, "previous_", month.Previous);
                    Invoke(function, DynValue.NewTable(t));
                };

                break;

            case "council_entered":
                World.CouncilEntered += council =>
                {
                    var t = new Table(script);
                    PutDate(t, "", council.Date);
                    Invoke(function, DynValue.NewTable(t));
                };

                break;

            // The handler returns a background number to show instead, or nil.
            case "background":
                // 선택한 월별 그림만 처리한다. 일반 장면과 교류는 전체를 전달한다.
                var pictureIds = a.Count > 2 && a[2].Type == DataType.Table
                    ? a[2].Table.Get("picture_ids").Table : null;
                World.BackgroundRequested += request =>
                {
                    if (request.Scene == BackgroundScene.Picture && pictureIds != null &&
                        pictureIds.Get((int)request.Original).IsNil())
                        return;
                    // Runs inside the game's scene code: an exception here would be lost
                    // and the background left as the game's, so it is logged instead.
                    try { AskBackground(function, request); }
                    catch (Exception error) when (error is not InterpreterException)
                    {
                        Log($"오류: background 처리 중 {error.GetType().Name}: {error.Message}");
                    }
                };

                break;

            default:
                throw new ArgumentException($"알 수 없는 사건: {name} (month_changed, council_entered, background)");
        }

        return [];
    }

    private void AskBackground(DynValue function, BackgroundRequest request)
    {
                    var officer = request.Officer;
                    var affiliation = officer.GetComponent<OfficerAffiliationComponent>()!.Read();
                    var t = new Table(script);
                    t["scene"] = request.Scene switch { BackgroundScene.Talk => "talk",
                        BackgroundScene.Picture => "picture", _ => "scene" };
                    t["original"] = (double)request.Original;
                    t["alternate"] = request.Alternate;
                    t["month"] = (double)request.Month;
                    t["background_count"] = (double)request.BackgroundCount;
                    if (request.Location != 0)
                        t["player_city"] = (double)request.Location;
                    t["officer"] = Entity(true, officer.GetComponent<OfficerComponent>()!.Id);
                    t["role"] = (double)affiliation.RoleId;
                    if (affiliation.RankId is { } rank) t["rank"] = (double)rank;
                    if (affiliation.TitleGrade is { } title) t["title"] = (double)title;

                    var result = Call(function, DynValue.NewTable(t));
                    if (result == null || result.IsNil())
                        return;

                    // return background[, picture]: picture shows under that background's number.
                    var values = result.Type == DataType.Tuple ? result.Tuple : null;
                    static bool Whole(DynValue v, double max) =>
                        v.Type == DataType.Number && v.Number >= 1 && v.Number <= max &&
                        v.Number == Math.Floor(v.Number);
                    var first = values is null ? result : values.Length > 0 ? values[0] : DynValue.Nil;
                    var second = values is { Length: > 1 } ? values[1] : DynValue.Nil;

                    if ((first.IsNil() || Whole(first, ushort.MaxValue)) &&
                        (second.IsNil() || Whole(second, byte.MaxValue)))
                    {
                        if (!first.IsNil()) request.Background = (ushort)first.Number;
                        if (!second.IsNil()) request.Picture = (byte)second.Number;
                    }
                    else
                        Log($"오류: background 처리기는 배경 번호(와 그림 번호)나 nil 을 돌려줘야 합니다 ({result}).");
    }

    private DynValue[] EffectDefine(CallbackArguments a)
    {
        string name = String(a, 1, "효과 이름");
        // Without an explicit id the effect is keyed by mod folder and name, so renaming
        // it unlinks the trait slots that hold it; `id = "..."` pins it.
        string id = a[0].IsNil()
            ? Path.GetFileName(Path.TrimEndingDirectorySeparator(Context.ModDirectory)) + "/" + name
            : String(a, 0, "id");
        string description = String(a, 2, "description");

        Action<ScriptedTraitComponent>? Handler(int index)
        {
            if (a[index].IsNil())
                return null;
            var function = Function(a, index);

            return component =>
            {
                currentTrait = component;
                try { Call(function, effect: id); }
                finally { currentTrait = null; }
            };
        }

        var start = Handler(3);
        var action = Handler(4);
        var end = Handler(5);
        var month = a[6].IsNil() ? null : Function(a, 6);
        var income = a[7].IsNil() ? null : Function(a, 7);
        var stat = a[8].IsNil() ? null : Function(a, 8);
        var scheme = a[9].IsNil() ? null : Function(a, 9);
        var inspectionCost = a[10].IsNil() ? null : Function(a, 10);
        var tacticReceive = a[11].IsNil() ? null : Function(a, 11);
        var tacticUses = a[12].IsNil() ? null : Function(a, 12);
        var tacticEnvironment = a[13].IsNil() ? null : Function(a, 13);
        var tacticArea = a[14].IsNil() ? null : Function(a, 14);
        if (start == null && action == null && end == null && month == null && income == null && stat == null &&
            scheme == null && inspectionCost == null && tacticReceive == null && tacticUses == null &&
            tacticEnvironment == null && tacticArea == null)
            throw new ArgumentException("전투·도시·계략·견문·전법 효과 처리기를 하나 이상 정의해야 합니다.");

        try { Effects.Register(new ScriptEffectDefinition(id, name, description), start, action, end); }
        catch (Exception error)
        {
            Log($"효과 등록 실패 {id} {error.GetType().Name} {error.Message}");
            throw;
        }

        Log($"효과 등록 {id}");
        if (month != null)
        {
            if (monthly.Count == 0)
                World.MonthChanged += RunMonthly;
            monthly.Add((id, month));
        }

        if (income != null)
        {
            if (incomeEffects.Count == 0)
            {
                World.CityIncomeRequested += RunIncome;
                // Officers move and change roles; index them again each month.
                World.MonthChanged += ForgetIncomeHolders;
                World.MonthChanged += AnnounceIncome;
            }

            incomeEffects.Add((id, income, description));
        }

        if (stat != null)
        {
            if (statEffects.Count == 0)
                World.BattleStatRequested += RunBattleStat;
            statEffects.Add((id, stat));
        }

        if (scheme != null)
        {
            if (schemeEffects.Count == 0)
                World.SchemeRequested += RunScheme;
            schemeEffects.Add((id, scheme));
        }

        if (inspectionCost != null)
        {
            if (inspectionCostEffects.Count == 0)
                World.InspectionCostRequested += RunInspectionCost;
            inspectionCostEffects.Add((id, inspectionCost));
        }

        if (tacticReceive != null)
        {
            if (tacticReceiveEffects.Count == 0)
                World.TacticReceiveRequested += RunBattleStat;
            tacticReceiveEffects.Add((id, tacticReceive));
        }

        if (tacticUses != null)
        {
            if (tacticUsesEffects.Count == 0)
                World.TacticUsesRequested += RunBattleStat;
            tacticUsesEffects.Add((id, tacticUses));
        }

        if (tacticEnvironment != null)
        {
            if (tacticEnvironmentEffects.Count == 0)
                World.TacticEnvironmentRequested += RunBattleStat;
            tacticEnvironmentEffects.Add((id, tacticEnvironment));
        }

        if (tacticArea != null)
        {
            if (tacticAreaEffects.Count == 0)
                World.TacticAreaRequested += RunBattleStat;
            tacticAreaEffects.Add((id, tacticArea));
        }

        return [];
    }

    // Domestic effects run once per month for every officer holding them, with the
    // officer's own city (PersonData +20: the city they belong to, measured to stay the
    // same while the officer visits another city). Officers without a city (not yet
    // appeared, dead) are skipped. One officer runs one effect once even if two of
    // their traits hold it.
    private void RunMonthly(MonthChangedInfo month)
    {
        var done = new HashSet<(ushort Officer, string Effect)>();
        int resolved = 0, ran = 0, homeless = 0;

        for (ushort id = 1; id <= MaxOfficerId; ++id)
        {
            GameObject officer;
            try { officer = World.GetOfficer(id); }
            catch (KeyNotFoundException) { continue; }
            ++resolved;

            foreach (ushort personality in officer.GetComponent<OfficerComponent>()!.PersonalityIds)
            {
                if (personality == 0 || EffectCatalog.SlotsOf(personality) is not { } slots)
                    continue;
                foreach (var slot in slots)
                    foreach (var (effectId, function) in monthly)
                    {
                        if (slot is not { } held || held.Id != effectId || !done.Add((id, effectId)))
                            continue;

                        var affiliation = officer.GetComponent<OfficerAffiliationComponent>()!.Read();
                        if (affiliation.CityId is not { } city)
                        {
                            ++homeless;
                            continue;
                        }

                        ++ran;
                        var e = new Table(script);
                        e["id"] = (double)personality;
                        e["value"] = (double)held.Value;
                        e["year"] = (double)month.Current.Year;
                        e["month"] = (double)month.Current.Month;
                        e["role"] = (double)affiliation.RoleId;
                        e["city"] = Entity(false, city);
                        e["governor"] =
                            World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read().GovernorId == id;

                        if (script != null)
                            try
                            {
                                // Text returned shows as the trait's activation, as in battle.
                                var line = script.Call(function, Entity(true, id), DynValue.NewNumber(held.Value),
                                    DynValue.NewTable(e));
                                // Shown only for the player's side: every AI officer holding the
                                // trait would otherwise stop the month for its own activation.
                                if (line.Type == DataType.String && line.String.Length != 0 &&
                                    PlayersSide(id, affiliation))
                                    World.ShowPersonality(id, personality, line.String);
                            }
                            catch (InterpreterException error)
                            {
                                Log($"월 변경 효과={effectId} 기재={personality} {error.DecoratedMessage ?? error.Message}");
                            }
                            catch (Exception error) { Log($"오류: 기재 발동 표시 {error.Message}"); }
                    }
            }
        }

        Log($"월 변경 {month.Current.Year}.{month.Current.Month}: 무장 {resolved}명 중 효과 실행 {ran}번, 도시 없음 {homeless}번");
    }

    private const ushort MaxOfficerId = 5200;

    // Income effects: the game asks for one city's income many times (settlement,
    // forecast, AI), so the officers holding them are indexed by their own city once
    // per month and per loaded game, not looked up on every request.
    private Dictionary<byte, List<IncomeHolder>> IncomeHolders()
    {
        if (incomeHolders != null && incomeHoldersSession == World.SessionId &&
            Environment.TickCount64 - incomeHoldersBuilt < IncomeHoldersLifetimeMs)
            return incomeHolders;

        var index = new Dictionary<byte, List<IncomeHolder>>();
        var governors = new Dictionary<byte, ushort?>();
        var slotsByPersonality = new Dictionary<ushort, IReadOnlyList<EffectSlot?>?>();

        for (ushort id = 1; id <= MaxOfficerId; ++id)
        {
            if (World.TryGetOfficer(id) is not { } officer)
                continue;
            OfficerAffiliation? affiliation = null;

            foreach (ushort personality in officer.GetComponent<OfficerComponent>()!.PersonalityIds)
            {
                if (personality == 0)
                    continue;

                if (!slotsByPersonality.TryGetValue(personality, out var slots))
                    slotsByPersonality[personality] = slots = EffectCatalog.SlotsOf(personality);
                if (slots is null)
                    continue;

                foreach (var slot in slots)
                    foreach (var (effectId, _, _) in incomeEffects)
                    {
                        if (slot is not { } held || held.Id != effectId)
                            continue;

                        affiliation ??= officer.GetComponent<OfficerAffiliationComponent>()!.Read();
                        if (affiliation.Value.CityId is not { } city)
                            continue;

                        if (!governors.TryGetValue(city, out var governor))
                            governors[city] = governor =
                            World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read().GovernorId;
                        if (!index.TryGetValue(city, out var list))
                            index[city] = list = [];
                        list.Add(new(id, personality, effectId, held.Value, affiliation.Value.RoleId, governor == id));
                    }
            }
        }

        incomeHoldersSession = World.SessionId;
        incomeHoldersBuilt = Environment.TickCount64;
        return incomeHolders = index;
    }

    private void ForgetIncomeHolders(MonthChangedInfo _) => incomeHolders = null;

    // The month a settlement takes what the effect changes, the holder's trait activation
    // shows with the effect's description as its line: gold, salaries and troops settle in
    // January, April, July and October, grain and the troops' grain in July. An effect
    // counts as applying when it changes a sample amount for that holder.
    private void AnnounceIncome(MonthChangedInfo month)
    {
        if (script == null)
            return;

        int m = month.Current.Month;
        string[] kinds = m == 7 ? ["gold", "salary", "troops", "grain", "grain_upkeep"]
            : m is 1 or 4 or 10 ? ["gold", "salary", "troops"] : [];
        if (kinds.Length == 0)
            return;

        const double sample = 1000;
        foreach (var (city, holders) in IncomeHolders())
            foreach (var holder in holders)
            {
                var (_, function, description) = incomeEffects.Find(x => x.Id == holder.Effect);
                if (function == null || !Applies(function, holder, city, kinds, sample))
                    continue;

                var affiliation = World.GetOfficer(holder.Officer).GetComponent<OfficerAffiliationComponent>()!.Read();
                if (!PlayersSide(holder.Officer, affiliation))
                    continue;

                try
                {
                    World.ShowPersonality(holder.Officer, holder.Personality,
                        description.Replace("{value}", holder.Value.ToString()));
                }
                catch (Exception error) { Log($"오류: 기재 발동 표시 {error.Message}"); }
            }
    }

    private bool Applies(DynValue function, IncomeHolder holder, byte city, string[] kinds, double sample)
    {
        foreach (var kind in kinds)
        {
            var e = new Table(script);
            e["kind"] = kind;
            e["amount"] = sample;
            e["id"] = (double)holder.Personality;
            e["value"] = (double)holder.Value;
            e["role"] = (double)holder.Role;
            e["governor"] = holder.Governor;
            e["city"] = Entity(false, city);

            try
            {
                var result = script!.Call(function, Entity(true, holder.Officer), DynValue.NewNumber(holder.Value),
                    DynValue.NewTable(e));
                if (result.Type == DataType.Number && Math.Floor(result.Number) != sample)
                    return true;
            }
            catch (InterpreterException error)
            {
                Log($"수입 사전 계산 효과={holder.Effect} {error.DecoratedMessage ?? error.Message}");
            }
        }

        return false;
    }

    // Each income effect runs for every officer of the city holding it and returns the
    // new amount (nil keeps it). As the game does with its own trait bonus, holders of
    // the same effect do not stack: the largest change wins. Different effects add up.
    private void RunIncome(CityIncomeRequest request)
    {
        if (script == null || !IncomeHolders().TryGetValue(request.CityId, out var holders))
            return;
        string kind = request.Kind switch
        {
            IncomeKind.Gold => "gold", IncomeKind.Grain => "grain", IncomeKind.Troops => "troops",
            IncomeKind.Salary => "salary", _ => "grain_upkeep"
        };

        foreach (var (effectId, function, _) in incomeEffects)
        {
            long best = 0;
            foreach (var holder in holders)
            {
                if (holder.Effect != effectId)
                    continue;

                var e = new Table(script);
                e["kind"] = kind;
                e["amount"] = (double)request.Amount;
                e["id"] = (double)holder.Personality;
                e["value"] = (double)holder.Value;
                e["role"] = (double)holder.Role;
                e["governor"] = holder.Governor;
                e["settling"] = request.Settling;
                e["city"] = Entity(false, request.CityId);

                try
                {
                    var result = script.Call(function, Entity(true, holder.Officer), DynValue.NewNumber(holder.Value),
                        DynValue.NewTable(e));
                    if (result.Type != DataType.Number)
                        continue;

                    long delta = (long)Math.Floor(result.Number) - request.Amount;
                    if (Math.Abs(delta) > Math.Abs(best))
                        best = delta;
                }
                catch (InterpreterException error)
                {
                    Log($"수입 효과={effectId} 기재={holder.Personality} {error.DecoratedMessage ?? error.Message}");
                }
            }

            request.Delta += best;
        }
    }

    // Each distinct trait contributes its slots once, even when several unit members share it.
    private void RunBattleStat(BattleStatRequest request)
    {
        // Kinds from 31 on are for C# mods only: Lua has no name for them (see the kind table below).
        if (script is not { } vm || request.Area.HasValue || request.Kind >= BattleStatKind.PrivateTroopDeployment)
            return;

        bool firstOnly = request.Kind == BattleStatKind.TacticReceive;
        Span<ushort> traits = stackalloc ushort[9];
        Span<ushort> holders = stackalloc ushort[9];
        int count = 0;

        for (int member = 0; member < 3; ++member)
        {
            ushort officer = request.Self.Officers[member];
            if (officer == 0xFFFF)
                continue;

            foreach (ushort personality in request.Self.Traits[member])
            {
                if (personality == 0 || (request.NearbyTrait != 0 && personality != request.NearbyTrait) ||
                    traits[..count].Contains(personality))
                    continue;
                traits[count] = personality;
                holders[count++] = officer;
            }
        }

        var effects = request.Kind switch
        {
            BattleStatKind.TacticReceive => tacticReceiveEffects,
            BattleStatKind.TacticUses => tacticUsesEffects,
            BattleStatKind.TacticEnvironment => tacticEnvironmentEffects,
            BattleStatKind.TacticArea => tacticAreaEffects,
            _ => statEffects
        };

        foreach (var (effectId, function) in effects)
        {
            bool handled = false;
            for (int i = 0; i < count && !handled; ++i)
            {
                ushort personality = traits[i];
                if (EffectCatalog.SlotsOf(personality) is not { } slots)
                    continue;

                foreach (var slot in slots)
                {
                    if (slot is not { } binding || binding.Id != effectId)
                        continue;
                    if (RunBattleStatEffect(vm, function, request, holders[i], personality, binding))
                        return;
                    if (firstOnly)
                    {
                        handled = true;
                        break;
                    }
                }
            }
        }
    }

    private bool RunBattleStatEffect(Script vm, DynValue function, BattleStatRequest request, ushort officer,
        ushort personality, EffectSlot binding)
    {
        int value = binding.Value;
        bool receiving = request.Kind == BattleStatKind.TacticReceive;
        bool limitingUses = request.Kind == BattleStatKind.TacticUses;
        bool bypassing = request.Kind is BattleStatKind.TacticEnvironment or BattleStatKind.TacticImmunity
            or BattleStatKind.TacticEquipment or BattleStatKind.TacticDeployment or BattleStatKind.RepeatAttack
            or BattleStatKind.TacticSelfTarget or BattleStatKind.TacticExtinguish or BattleStatKind.NormalAttackRange
            or BattleStatKind.StatusReceive or BattleStatKind.AmbushDetection
            or BattleStatKind.TrapPreview or BattleStatKind.TrapDetection;
        var e = new Table(vm);

        e["kind"] = request.Kind switch
        {
            BattleStatKind.Attack => "attack",
            BattleStatKind.Defense => "defense",
            BattleStatKind.Move => "move",
            BattleStatKind.BurnDamage => "burn_damage",
            BattleStatKind.BurnMorale => "burn_morale",
            BattleStatKind.TacticReceive => "tactic_receive",
            BattleStatKind.TacticUses => "tactic_uses",
            BattleStatKind.TacticEnvironment => "tactic_environment",
            BattleStatKind.TacticArea => "tactic_area",
            BattleStatKind.TacticHit => "tactic_hit",
            BattleStatKind.TacticRange => "tactic_range",
            BattleStatKind.TacticImmunity => "tactic_immunity",
            BattleStatKind.TacticEquipment => "tactic_equipment",
            BattleStatKind.TacticGrant => "tactic_grant",
            BattleStatKind.Initiative => "initiative",
            BattleStatKind.AmbushDetection => "ambush_detection",
            BattleStatKind.MoveCost => "move_cost",
            BattleStatKind.DailyRecovery => "daily_recovery",
            BattleStatKind.NearbyAttack => "nearby_attack",
            BattleStatKind.NearbyDefense => "nearby_defense",
            BattleStatKind.TrapPreview => "trap_preview",
            BattleStatKind.TrapDetection => "trap_detection",
            BattleStatKind.TrapMorale => "trap_morale",
            BattleStatKind.TacticSiegeUnitPower => "tactic_siege_unit_power",
            BattleStatKind.TacticDeployment => "tactic_deployment",
            BattleStatKind.RepeatAttack => "repeat_attack",
            BattleStatKind.StatusChance => "status_chance",
            BattleStatKind.TacticSelfTarget => "tactic_self_target",
            BattleStatKind.TacticExtinguish => "tactic_extinguish",
            BattleStatKind.NormalAttackRange => "normal_attack_range",
            BattleStatKind.StatusReceive => "status_receive",
            _ => throw new ArgumentOutOfRangeException(nameof(request.Kind))
        };

        e["step_cost"] = (double)request.StepCost;
        if (request.Kind == BattleStatKind.MoveCost)
            e["destination_terrain"] = (double)request.DestinationTerrain;
        e["amount"] = (double)request.Amount;
        if (request.Kind == BattleStatKind.TacticArea)
            e["secondary"] = request.SecondaryEffect;

        if (request.Kind == BattleStatKind.StatusChance)
        {
            e["status"] = (double)request.Status;
            e["ambush"] = request.Tactic == 0;
        }

        if (request.Kind == BattleStatKind.StatusReceive)
        {
            e["status"] = (double)request.Status;
            e["source"] = request.StatusSource switch
            {
                BattleStatusSource.Trap => "trap",
                BattleStatusSource.SelfTriggered => "self_triggered",
                BattleStatusSource.BattleEvent => "battle_event",
                _ => "direct"
            };
        }

        if (request.Kind is BattleStatKind.TacticEnvironment or BattleStatKind.TacticDeployment)
            e["condition"] = (double)request.Amount;
        if (request.IsExecuting || request.Kind is BattleStatKind.TacticDeployment or BattleStatKind.StatusChance)
            e["executing"] = request.IsExecuting;
        e["morale"] = (double)request.Self.Morale;
        e["soldiers"] = (double)request.Self.Soldiers;
        e["capacity"] = (double)request.Self.Capacity;
        e["terrain"] = (double)request.Self.Terrain;
        e["troop"] = (double)request.Self.Troop;
        e["tactic"] = (double)request.Tactic;
        e["tactic_kind"] = (double)request.TacticKind;
        e["defending"] = request.Self.Defending;
        e["allies"] = (double)request.Allies;
        e["enemies"] = (double)request.Enemies;
        e["weather"] = (double)request.Weather;
        e["wind"] = (double)request.Wind;
        e["wind_direction"] = (double)request.WindDirection;
        if (request.Opponent is { } opponent)
            e[receiving ? "caster" : "opponent"] = SideTable(opponent);
        e["id"] = (double)personality;
        e["value"] = (double)value;
        if (binding.Parameter is { } parameter)
            e["param"] = (double)parameter;

        try
        {
            var result = vm.Call(function, Entity(true, officer), DynValue.NewNumber(value), DynValue.NewTable(e));
            string? speech = null;
            string? caption = null;
            if (!limitingUses && result.Type == DataType.Tuple)
            {
                var values = result.Tuple;
                result = values[0];
                if (request.IsExecuting && values.Length > 1 && values[1].Type == DataType.String &&
                    values[1].String.Length != 0)
                {
                    speech = values[1].String;
                    if (values.Length > 2 && values[2].Type == DataType.String)
                        caption = values[2].String;
                }
            }

            if (request.Kind == BattleStatKind.TacticHit)
            {
                if (result.Type != DataType.String || result.String != "ignite")
                    return false;
                request.Delta = 1;
                return true;
            }

            if (request.Kind == BattleStatKind.TacticArea)
            {
                request.Area = result.Type == DataType.String ? result.String switch
                {
                    "through_target" when !request.SecondaryEffect => TacticAreaPattern.ThroughTarget,
                    "around_target" when !request.SecondaryEffect => TacticAreaPattern.AroundTarget,
                    "around_secondary" when request.SecondaryEffect => TacticAreaPattern.AroundTarget,
                    _ => null
                } : null;
                return request.Area.HasValue;
            }

            bool preventBurn = request.Kind is BattleStatKind.BurnDamage or BattleStatKind.BurnMorale;
            if ((bypassing || receiving || preventBurn) && result.Type == DataType.Boolean &&
                result.Boolean == bypassing)
            {
                if (preventBurn)
                    request.PreventLoss = true;
                else
                    request.Delta = bypassing ? 1 : -1;
                if (speech != null)
                    request.QueueActivation(officer, personality, speech, caption);
                return true;
            }

            if (limitingUses)
            {
                var values = result.Type == DataType.Tuple ? result.Tuple : [result];
                if (values[0].Type == DataType.Number && double.IsFinite(values[0].Number))
                {
                    int uses = (int)Math.Floor(Math.Clamp(values[0].Number, 0, int.MaxValue));
                    if (values.Length > 1 && values[1].Type == DataType.Boolean && values[1].Boolean)
                        request.StartingUses = Math.Min(request.StartingUses ?? uses, uses);
                    else
                        request.StartingUsesLimit = Math.Min(request.StartingUsesLimit ?? uses, uses);
                }
            }
            else if (!receiving && !bypassing && result.Type == DataType.Number)
            {
                var delta = (long)Math.Floor(result.Number);
                request.Delta += delta;
                if (delta != 0 && speech != null)
                    request.QueueActivation(officer, personality, speech, caption);
            }
        }
        catch (InterpreterException error)
        {
            Log($"전투 {request.Kind} 효과={binding.Id} 기재={personality} 무장={officer} {error.DecoratedMessage ?? error.Message}");
        }

        return false;
    }

    // Scheme effects run for the officer who carried the scheme out, when one of their
    // traits holds the effect; the returned number adds to the amount lowered.
    private void RunScheme(SchemeRequest request)
    {
        if (script == null)
            return;

        ushort[] traits;
        try { traits = World.GetOfficer(request.OfficerId).GetComponent<OfficerComponent>()!.PersonalityIds.ToArray(); }
        catch (KeyNotFoundException) { return; }

        foreach (var (effectId, function) in schemeEffects)
        {
            (ushort Personality, int Value)? held = null;
            foreach (ushort personality in traits)
                if (personality != 0 && EffectCatalog.SlotsOf(personality) is { } slots)
                    foreach (var slot in slots)
                        if (slot is { } s && s.Id == effectId)
                            held ??= (personality, s.Value);
            if (held is not { } h)
                continue;

            var e = new Table(script);
            e["kind"] = request.Kind == SchemeKind.Sabotage ? "sabotage" : "incite";
            e["amount"] = (double)request.Amount;
            e["city"] = Entity(false, request.CityId);
            e["id"] = (double)h.Personality;
            e["value"] = (double)h.Value;

            try
            {
                var result = script.Call(function, Entity(true, request.OfficerId), DynValue.NewNumber(h.Value),
                    DynValue.NewTable(e));
                if (result.Type == DataType.Number)
                    request.Delta += (long)Math.Floor(result.Number);
            }
            catch (InterpreterException error)
            {
                Log($"계략 효과={effectId} 기재={h.Personality} {error.DecoratedMessage ?? error.Message}");
            }
        }
    }

    private void RunInspectionCost(InspectionCostRequest request)
    {
        if (script == null || World.SessionId == 0)
            return;

        var traits = World.GetOfficer(request.OfficerId).GetComponent<OfficerComponent>()!.PersonalityIds;
        var slots = traits.SelectMany(id => EffectCatalog.SlotsOf(id) ?? []).ToArray();

        foreach (var (effectId, function) in inspectionCostEffects)
        {
            var trait = slots.FirstOrDefault(slot => slot?.Id == effectId);
            if (trait is not { } held)
                continue;

            var e = new Table(script);
            e["action"] = (double)request.ActionId;
            e["amount"] = (double)request.Amount;

            try
            {
                var result = script.Call(function, Entity(true, request.OfficerId), DynValue.NewNumber(held.Value),
                    DynValue.NewTable(e));
                if (result.Type == DataType.Number)
                    request.Delta += Whole<int>(result.Number, "견문 행동력 보정");
            }
            catch (InterpreterException error)
            {
                Log($"견문 효과={effectId} 무장={request.OfficerId} {error.DecoratedMessage ?? error.Message}");
            }
        }
    }

    // The other unit of the exchange: its morale, soldiers and its officers as entities
    // (officers[1] is the leader), so a handler can read their strength and the like.
    private Table SideTable(BattleStatSide side)
    {
        var t = new Table(script!);
        t["morale"] = (double)side.Morale;
        t["soldiers"] = (double)side.Soldiers;
        t["capacity"] = (double)side.Capacity;
        t["terrain"] = (double)side.Terrain;
        t["troop"] = (double)side.Troop;
        t["defending"] = side.Defending;

        var officers = new Table(script!);
        int index = 0;
        foreach (ushort officer in side.Officers)
            if (officer != 0xFFFF)
                officers[++index] = Entity(true, officer);
        t["officers"] = officers;

        return t;
    }

    private bool PlayersSide(ushort officer, OfficerAffiliation affiliation)
    {
        ushort player = World.PlayerOfficer.Id;
        if (player == officer)
            return true;

        var force = World.GetOfficer(player).GetComponent<OfficerAffiliationComponent>()!.Read().ForceId;
        return force != null && force == affiliation.ForceId;
    }

    private ScriptedTraitComponent Trait => currentTrait
        ?? throw new InvalidOperationException("전투 효과가 실행되는 동안에만 쓸 수 있습니다.");

    private DynValue[] TraitGet(CallbackArguments a)
    {
        string key = String(a, 0, "이름");
        return [DynValue.NewNumber(key switch
        {
            "id" => Trait.PersonalityId,
            "value" => Trait.Value,
            _ => throw new ArgumentException($"효과에 없는 값: {key} (id, value, unit, show)")
        })];
    }

    private DynValue[] UnitGet(CallbackArguments a)
    {
        var unit = Trait.Unit;
        return [String(a, 0, "이름") switch
        {
            "soldiers" => DynValue.NewNumber(unit.Soldiers),
            "capacity" => DynValue.NewNumber(unit.Capacity),
            "morale" => DynValue.NewNumber(unit.Morale),
            "x" => DynValue.NewNumber(unit.X),
            "y" => DynValue.NewNumber(unit.Y),
            "defending" => DynValue.NewBoolean(unit.Defending),
            "id" => DynValue.NewNumber(unit.Id),
            // Enemy units left without soldiers since the previous battle event: at the
            // unit's action end, the units its action destroyed.
            "destroyed" => DynValue.NewNumber(Effects.Battle.Destroyed.Count(d => d.Defending != unit.Defending)),
            var other => throw new ArgumentException(
                $"부대에 없는 값: {other} (soldiers, capacity, morale, x, y, defending, id, destroyed, wounded, heal, restore_soldiers, add_morale)")
        }];
    }

    // Every unit of the battle seen from the effect's unit: ally (same side), self,
    // distance (hex steps). The prelude adds add_morale to each.
    private DynValue[] BattleUnits(CallbackArguments a)
    {
        var self = Trait.Unit;
        var list = new Table(script);

        foreach (var gameObject in Effects.Battle.Units)
        {
            var unit = gameObject.GetComponent<BattleUnitComponent>()!;
            var t = new Table(script);
            t["id"] = (double)unit.Id;
            t["soldiers"] = (double)unit.Soldiers;
            t["capacity"] = (double)unit.Capacity;
            t["morale"] = (double)unit.Morale;
            t["x"] = (double)unit.X;
            t["y"] = (double)unit.Y;
            t["defending"] = unit.Defending;
            t["ally"] = unit.Defending == self.Defending;
            t["self"] = ReferenceEquals(unit, self);
            t["distance"] = (double)self.DistanceTo(unit);
            list.Append(DynValue.NewTable(t));
        }

        return [DynValue.NewTable(list)];
    }

    // Field access on officers and cities. Errors are raised here as Lua errors,
    // which MoonSharp places at the script line doing the access.
    private sealed class EntityDescriptor : IUserDataDescriptor
    {
        public static readonly EntityDescriptor Instance = new();

        public string Name => "entity";
        public Type Type => typeof(EntityRef);

        private static EntityRef Live(object obj)
        {
            var e = (EntityRef)obj;
            if (e.Session != e.Mod.World.SessionId)
                throw new ScriptRuntimeException("이전 세션에서 얻은 값입니다. 다시 얻으십시오.");
            return e;
        }

        private static string Key(DynValue index) =>
            index.Type == DataType.String ? index.String
            : throw new ScriptRuntimeException("이름: 문자열이 필요합니다.");

        public DynValue Index(Script script, object obj, DynValue index, bool isDirectIndexing)
        {
            var e = Live(obj);
            string key = Key(index);

            try
            {
                if (key == "id")
                    return DynValue.NewNumber(e.Id);
                if (!e.IsOfficer && key == "name")
                    return DynValue.NewString(e.Mod.World.City(e.Id).Name);
                return DynValue.NewNumber(e.IsOfficer
                    ? EntityFields.Get(e.Mod.World.Officer(e.Id), key)
                    : EntityFields.Get(e.Mod.World.City(e.Id), key));
            }
            catch (Exception error) when (error is not InterpreterException)
            {
                throw new ScriptRuntimeException(error.Message);
            }
        }

        public bool SetIndex(Script script, object obj, DynValue index, DynValue value, bool isDirectIndexing)
        {
            var e = Live(obj);
            string key = Key(index);
            if (value.Type != DataType.Number)
                throw new ScriptRuntimeException($"{key}: 숫자가 필요합니다.");

            try
            {
                if (e.IsOfficer)
                    EntityFields.Set(e.Mod.World.Officer(e.Id), key, value.Number);
                else
                    EntityFields.Set(e.Mod.World.City(e.Id), key, value.Number);
            }
            catch (Exception error) when (error is not InterpreterException)
            {
                throw new ScriptRuntimeException(error.Message);
            }

            return true;
        }

        public string AsString(object obj)
        {
            var e = (EntityRef)obj;
            return (e.IsOfficer ? "officer " : "city ") + e.Id;
        }

        public DynValue? MetaIndex(Script script, object obj, string metaname) => null;

        public bool IsTypeCompatible(Type type, object obj) => type.IsInstanceOfType(obj);
    }
}
