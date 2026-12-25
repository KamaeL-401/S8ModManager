using System.Text.Json;
using MoonSharp.Interpreter;
using S8.Scripting;

namespace S8.LuaHost;

// game.date, game.officers, game.cities, 무장·도시의 이름 있는 값과 함수, save.
public sealed partial class LuaMod
{
    private const int MaxSaveBytes = 64 * 1024;
    private const int MaxForceId = 51;
    private string? saveKey;

    // 세이브 자료는 모든 모드가 한 덩어리를 함께 쓴다. mod.json 의 id 로 칸을 나눠, 폴더 이름이 바뀌어도 이어진다.
    private string SaveKey => saveKey ??= "lua:" + ModId(Context.ModDirectory);

    private static string ModId(string directory)
    {
        string manifest = Path.Combine(directory, "mod.json");
        if (File.Exists(manifest))
        {
            using var json = JsonDocument.Parse(File.ReadAllText(manifest));
            if (json.RootElement.TryGetProperty("id", out var id) && id.GetString() is { Length: > 0 } text)
                return text;
        }

        return Path.GetFileName(Path.TrimEndingDirectorySeparator(directory));
    }

    private void RequireSession(string what)
    {
        World.RefreshSession();
        if (World.SessionId == 0)
            throw new InvalidOperationException($"{what}: 세이브를 불러온 뒤에 쓸 수 있습니다.");
    }

    private DynValue[] DateGet(CallbackArguments a)
    {
        World.RefreshSession();
        if (World.Date is not { } date)
            return [DynValue.Nil];

        var t = new Table(script);
        t["year"] = (double)date.Year;
        t["month"] = (double)date.Month;
        return [DynValue.NewTable(t)];
    }

    // 게임의 무장 번호에는 죽거나 아직 나오지 않은 무장도 있다. 신분 0 과 11~14(미등장 등)는 뺀다.
    private DynValue[] OfficerList(CallbackArguments a)
    {
        RequireSession("game.officers");
        var list = new Table(script);
        for (ushort id = 1; id <= MaxOfficerId; ++id)
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                { RoleId: not (0 or (>= 11 and <= 14)), CityId: not null })
                list.Append(Entity(true, id));
        return [DynValue.NewTable(list)];
    }

    private DynValue[] CityList(CallbackArguments a)
    {
        RequireSession("game.cities");
        var list = new Table(script);
        for (ushort id = 1; id <= World.MaxCityId; ++id)
            if (World.TryGetCity(id) != null)
                list.Append(Entity(false, id));
        return [DynValue.NewTable(list)];
    }

    private Dictionary<string, JsonElement> SavedValues()
    {
        // 수입 계산은 게임의 작업 스레드에서 돈다. 그때는 세이브 자료를 건드리지 않는다.
        if (calculatingIncome)
            throw new InvalidOperationException("save: city_income 함수 안에서는 쓸 수 없습니다.");
        RequireSession("save");
        return World.SaveData.Get<Dictionary<string, JsonElement>>(SaveKey) ?? [];
    }

    private DynValue[] SaveGet(CallbackArguments a)
    {
        string key = String(a, 0, "저장 이름");
        var fallback = a[1].IsNil() ? DynValue.Nil : a[1]; // 빠진 인자는 nil 이 아니라 void 다
        if (!SavedValues().TryGetValue(key, out var value))
            return [fallback];

        return [value.ValueKind switch
        {
            JsonValueKind.Number => DynValue.NewNumber(value.GetDouble()),
            JsonValueKind.String => DynValue.NewString(value.GetString()),
            JsonValueKind.True => DynValue.True,
            JsonValueKind.False => DynValue.False,
            _ => fallback
        }];
    }

    private DynValue[] SaveSet(CallbackArguments a)
    {
        string key = String(a, 0, "저장 이름");
        var next = SavedValues();
        var value = a[1];

        if (value.IsNil())
            next.Remove(key);
        else
            next[key] = value.Type switch
            {
                DataType.Number when double.IsFinite(value.Number) => JsonSerializer.SerializeToElement(value.Number),
                DataType.String => JsonSerializer.SerializeToElement(value.String),
                DataType.Boolean => JsonSerializer.SerializeToElement(value.Boolean),
                _ => throw new ArgumentException($"save.set {key}: 숫자, 문자열, 참·거짓만 저장할 수 있습니다.")
            };

        // 한 모드가 함께 쓰는 자리(1MB)를 채워 다른 모드의 저장을 막지 않게 한다.
        if (JsonSerializer.SerializeToUtf8Bytes(next).Length > MaxSaveBytes)
            throw new ArgumentException($"save.set {key}: 한 모드는 64KB까지만 저장할 수 있습니다.");
        World.SaveData.Set(SaveKey, next);
        return [];
    }

    // EntityFields 의 숫자 값이 아닌 것. 해당하는 이름이 없으면 null.
    private DynValue? Member(EntityRef e, string key) =>
        e.IsOfficer ? OfficerMember(e, World.Officer(e.Id), key) : CityMember(e, World.City(e.Id), key);

    private DynValue? OfficerMember(EntityRef e, Officer officer, string key) => key switch
    {
        "name" => DynValue.NewString(World.GetOfficer(e.Id).GetComponent<OfficerComponent>()!.Name),
        "female" => DynValue.NewBoolean(officer.IsFemale),
        "intimacy" => Method(e, key, "무장", a => DynValue.NewNumber(officer.Intimacy(World.Officer(Other(a, true))))),
        "set_intimacy" => Method(e, key, "무장, 값", a =>
        {
            officer.SetIntimacy(World.Officer(Other(a, true)),
                (int)Math.Clamp(Whole<long>(Number(a, 2, "친밀"), "친밀"), -30, 100));
            return DynValue.Nil;
        }),
        "relation" => Method(e, key, "무장", a => DynValue.NewString(
            officer.Relation(World.Officer(Other(a, true))) switch
            {
                OfficerRelation.SwornSibling => "sworn",
                OfficerRelation.Spouse => "spouse",
                OfficerRelation.Enemy => "enemy",
                _ => "none"
            })),
        _ => null
    };

    private DynValue? CityMember(EntityRef e, City city, string key) => key switch
    {
        "name" => DynValue.NewString(city.Name),
        "adjacent" => Method(e, key, "", _ =>
        {
            var list = new Table(script);
            foreach (ushort id in city.AdjacentCityIds)
                list.Append(Entity(false, id));
            return DynValue.NewTable(list);
        }),
        "friendship" => Method(e, key, "세력 번호", a =>
        {
            int force = Whole<int>(Number(a, 1, "세력 번호"), "세력 번호");
            return force is >= 1 and <= MaxForceId ? DynValue.NewNumber(city.ForceFriendship((byte)force))
                : throw new ArgumentException($"세력 번호는 1–{MaxForceId} 입니다 ({force}).");
        }),
        "allied" => Method(e, key, "도시", a => DynValue.NewBoolean(city.AlliedWith(Other(a, false)))),
        _ => null
    };

    // officer:intimacy(other) 처럼 부르는 함수. 점으로 부르면 첫 인자가 자신이 아니므로 알려 준다.
    private static DynValue Method(EntityRef self, string name, string arguments, Func<CallbackArguments, DynValue> body) =>
        DynValue.NewCallback((_, args) =>
        {
            if (args[0].Type != DataType.UserData || !self.Equals(args[0].UserData.Object))
                throw new ScriptRuntimeException($":{name}({arguments}) 처럼 쌍점으로 부르십시오.");
            try
            {
                EntityDescriptor.Live(self);
                return body(args);
            }
            catch (Exception error) when (error is not InterpreterException)
            {
                throw new ScriptRuntimeException(error.Message);
            }
        });

    private static ushort Other(CallbackArguments a, bool officer) =>
        a[1].Type == DataType.UserData && a[1].UserData.Object is EntityRef other && other.IsOfficer == officer
            ? EntityDescriptor.Live(other).Id
            : throw new ArgumentException(officer ? "무장이 필요합니다." : "도시가 필요합니다.");
}
