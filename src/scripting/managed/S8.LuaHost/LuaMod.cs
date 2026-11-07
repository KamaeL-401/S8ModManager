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
    private string logPath = "";

    // An officer or city as Lua sees it: bound to the session it was taken in.
    private sealed record EntityRef(LuaMod Mod, bool IsOfficer, ulong Session, ushort Id);

    protected override void OnLoad()
    {
        string directory = Context.ModDirectory;
        logPath = Path.Combine(directory, "lua.log");
        script = new Script(Sandbox);
        script.Options.DebugPrint = Log;

        Run(Prelude.Source, "prelude", RawTable(script));
        Run(File.ReadAllText(Path.Combine(directory, "main.lua")), "main.lua", null);
    }

    protected override void OnUnload()
    {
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
        Add("events_on", EventsOn);
        Add("effect_define", EffectDefine);
        Add("trait_show", a => { Trait.Show(String(a, 0, "대사")); return []; });
        Add("trait_get", TraitGet);
        Add("unit_get", UnitGet);
        Add("unit_restore", a => [DynValue.NewNumber(Trait.Unit.RestoreSoldiers(Whole<uint>(Number(a, 0, "회복량"), "회복량")))]);
        Add("log", a => { Log(a[0].ToPrintString()); return []; });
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
        a[index].Type == DataType.String ? a[index].String : throw new ArgumentException($"{what}: 문자열이 필요합니다.");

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

    private DynValue? Call(DynValue function, DynValue? argument = null)
    {
        if (script == null)
            return null;
        try
        {
            return argument == null ? script.Call(function) : script.Call(function, argument);
        }
        catch (InterpreterException error)
        {
            Log($"오류: {error.DecoratedMessage ?? error.Message}");
            return null;
        }
    }

    private void Log(string text) =>
        File.AppendAllText(logPath, $"{DateTimeOffset.Now:yyyy-MM-dd HH:mm:ss} {text}{Environment.NewLine}");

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
            var other => throw new ArgumentException($"알 수 없는 메뉴 위치: {other} (title_edit, in_game_edit, function, palace)")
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
                World.BackgroundRequested += request =>
                {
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
                    t["scene"] = request.Scene switch { BackgroundScene.Talk => "talk", BackgroundScene.Picture => "picture", _ => "scene" };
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
                    var values = result.Type == DataType.Tuple ? result.Tuple : [result];
                    static bool Whole(DynValue v, double max) =>
                        v.Type == DataType.Number && v.Number >= 1 && v.Number <= max && v.Number == Math.Floor(v.Number);
                    var first = values.Length > 0 ? values[0] : DynValue.Nil;
                    var second = values.Length > 1 ? values[1] : DynValue.Nil;
                    if ((first.IsNil() || Whole(first, ushort.MaxValue)) && (second.IsNil() || Whole(second, byte.MaxValue)))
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
                try { Invoke(function); }
                finally { currentTrait = null; }
            };
        }

        var start = Handler(3);
        var action = Handler(4);
        var end = Handler(5);
        if (start == null && action == null && end == null)
            throw new ArgumentException("turn_start, unit_action_end, turn_end 중 하나는 있어야 합니다.");
        Effects.Register(new ScriptEffectDefinition(id, name, description), start, action, end);
        return [];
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
        return [DynValue.NewNumber(String(a, 0, "이름") switch
        {
            "soldiers" => unit.Soldiers,
            "capacity" => unit.Capacity,
            var other => throw new ArgumentException($"부대에 없는 값: {other} (soldiers, capacity, wounded, heal, restore_soldiers)")
        })];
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
            index.Type == DataType.String ? index.String : throw new ScriptRuntimeException("이름: 문자열이 필요합니다.");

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
