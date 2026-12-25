using System.Text.Json.Nodes;
using System.Text.Encodings.Web;
using S8.Titles;

namespace Wind;

// 기법 효과와 병종 변경을 같은 문서에 저장한다.
internal sealed class SoldierBook
{
    static readonly JsonSerializerOptions Json = new(JsonSerializerDefaults.Web) {
        WriteIndented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping, AllowDuplicateProperties = false
    };

    readonly byte[] original;
    readonly JsonObject root;
    readonly JsonObject techniques;
    readonly string path;
    internal readonly List<SoldierDefinition> Rows;
    internal readonly SoldierOverride[] Existing =
        Enumerable.Range(1, 20).Select(id => new SoldierOverride(id)).ToArray();
    internal readonly Dictionary<int, SoldierOverride> Defaults = [];
    internal readonly string[] Keys;

    internal SoldierBook(string mod, string? fixedFile = null)
    {
        path = Path.GetFullPath(Path.Combine(mod, "assets/data/technique-balance.json"));
        original = File.ReadAllBytes(path);
        root = JsonNode.Parse(original)!.AsObject();
        var changes = root["soldierOverrides"]?.Deserialize<SoldierOverride[]>(Json) ?? [];
        SoldierOverride.Validate(changes);
        foreach (var row in changes) Existing[row.Id - 1] = row;
        if (!File.Exists(fixedFile)) fixedFile = Path.Combine(mod, "../../../0010_PK/fixdata.bin");

        if (File.Exists(fixedFile))
        {
            var bytes = Payload(new Document(fixedFile), false);
            int start = Workspace.FixedOffsets(bytes)[39];
            Require(I(bytes, start - 4) >= 17, "원작 병종 표에 기본 16종이 없습니다.");

            for (int id = 1; id <= 16; id++)
            {
                int p = start + id * 30;
                Require(bytes[p] == id, "원작 병종 번호가 다릅니다.");
                Defaults[id] = new(id, bytes[p+7], bytes[p+11], bytes[p+12], bytes[p+8], bytes[p+9], bytes[p+10]);
            }
        }

        Defaults[17] = new(17, 30, 120, 140, 30, 120, 0);
        Defaults[18] = new(18, 30, 130, 110, 70, 100, 0);
        Defaults[19] = new(19, 30, 110, 70, 10, 100, 2);
        Defaults[20] = new(20, 30, 120, 60, 50, 100, 1);
        Rows = root["soldierTypes"]?.Deserialize<List<SoldierDefinition>>(Json)
            ?? throw new InvalidDataException(
                "이 버전의 풍운 모드에는 병종 설정이 없습니다. 모드를 먼저 업데이트하세요.");
        techniques = root["techniques"]!.AsObject();
        Keys = techniques.Select(p => p.Key).OrderByDescending(k => Node(k)["lineage"] != null)
            .ThenBy(Name, StringComparer.CurrentCulture).ToArray();
        Validate();
    }

    JsonObject Node(string key) => techniques[key]!.AsObject();
    JsonArray Effects(string key) => Node(key)["effects"]!.AsArray();
    static int TypeId(JsonNode? effect) => effect?["kind"]?.GetValue<string>() == "soldierType"
        ? effect["amount"]!.GetValue<int>() : 0;

    internal string Name(string key) => Node(key)["name"]!.GetValue<string>();

    static string Lineage(string key) => key switch {
        "liang" => "서량", "yuan" => "원소", "cao" => "조조", "sun" => "손씨",
        "liu" => "유비", "founder" => "창업", _ => key
    };

    internal string Caption(string key) => Node(key)["lineage"] is {} lineage
        ? $"고유 · {Name(key)}   ({Lineage(lineage.GetValue<string>())} / {Name(Node(key)["replaces"]!.GetValue<string>())} 대체)"
        : "일반 · " + Name(key);
    internal string Intro(string key) => Node(key)["description"]?.GetValue<string>() ?? "";

    internal void SetIntro(string key, string text)
    {
        if (string.IsNullOrWhiteSpace(text)) Node(key).Remove("description");
        else Node(key)["description"] = text;
    }

    internal string UnlockText(int id) => string.Join(" / ", techniques.Select(p => p.Key)
        .Where(k => Linked(k, id)).Order(StringComparer.Ordinal).Select(Name));

    internal SoldierDefinition Add()
    {
        if (Rows.Count >= 9) throw new InvalidOperationException("신규 병종 세 칸을 모두 사용했습니다.");

        int id = 21 + Rows.Count;
        var row = new SoldierDefinition(id, 3, 20, 100, 100, $"신병종{id}", "새로 창설한 보병", 3);
        Rows.Add(row);

        return row;
    }

    internal bool Linked(string key, int id) => Effects(key).Any(e => TypeId(e) == id);

    internal void Toggle(string key, int id)
    {
        if (id < 17 || id >= 21 + Rows.Count) throw new InvalidDataException("추가 병종을 선택하세요.");

        var effects = Effects(key);
        var old = effects.FirstOrDefault(e => TypeId(e) == id);
        if (old != null) effects.Remove(old);
        else effects.Add(new JsonObject { ["kind"] = "soldierType", ["amount"] = id });
    }

    void Validate()
    {
        SoldierDefinition.Validate([.. Rows]);
        foreach (string key in Keys)
        {
            var ids = Effects(key).Select(TypeId).Where(id => id != 0).ToArray();
            if (ids.Any(id => id < 17 || id >= 21 + Rows.Count) || ids.Distinct().Count() != ids.Length)
                throw new InvalidDataException($"{Name(key)}에 잘못된 병종 연결이 있습니다.");
            if (Intro(key).Length > 100 || Intro(key).Any(char.IsControl))
                throw new InvalidDataException($"{Name(key)} 소개는 한 줄 100자 이내로 입력하세요.");
            if (Node(key)["art"] != null && string.IsNullOrWhiteSpace(Intro(key)))
                throw new InvalidDataException($"{Name(key)} 고유 기법의 소개를 입력하세요.");
        }
    }

    internal string Save()
    {
        Validate();
        var changes = Existing.Where(r => r != new SoldierOverride(r.Id)).ToArray();
        SoldierOverride.Validate(changes);
        if (changes.Length == 0) root.Remove("soldierOverrides");
        else root["soldierOverrides"] = JsonSerializer.SerializeToNode(changes, Json);
        root["soldierTypes"] = JsonSerializer.SerializeToNode(Rows, Json);
        byte[] next = JsonSerializer.SerializeToUtf8Bytes(root, Json);

        return Transactions.WithWriteLock(() =>
            Transactions.Replace(new() { [path] = next }, new() { [path] = original },
            () => Require(File.ReadAllBytes(path).SequenceEqual(original),
                "외부에서 기법 파일을 변경했습니다. 다시 열어 주세요.")));
    }
}
