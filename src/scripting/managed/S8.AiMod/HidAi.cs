using System.Text;
using System.Text.RegularExpressions;
using S8.Scripting;

namespace S8.AiMod;

// 겹치는 본항목과 독립 태수 기능의 소유권을 나눈다. 보관 파일은 현재 억제 중인 선택만 가진다.
public static partial class HidAi
{
    public const int Row = 900;

    private const string SharedKey = "shared";
    private const string EmployKey = "ai_combat_governor_employ";
    private const string SchemesKey = "ai_combat_governor_schemes";
    private static readonly string[] Toggle = ["그대로", "중복 방지"];
    private static readonly string[] Missing = ["설정 없음"];
    private static readonly Encoding Bytes = Encoding.Latin1;
    private static readonly HashSet<string> SharedChoices = new(StringComparer.Ordinal)
    {
        "ai_combat_attack_candidates", "ai_combat_attack_thresholds", "ai_combat_player_exceptions",
        "ai_combat_vacant_ruler_restriction", "ai_combat_refusal_response", "ai_combat_honor_surrender",
        "ai_combat_formation_budget", "ai_combat_officer_placement", "ai_combat_resource_transport",
        "ai_combat_governor_transport_fallback", "ai_combat_support_assessment", "ai_combat_stagnation_response",
        "ai_combat_coordinated_planning", "ai_combat_initiative_rotation", "ai_combat_event_attack_adjustment",
        "ai_combat_rivalry_safety", "ai_combat_free_force_routes", "ai_combat_income_jurisdiction",
        "ai_combat_wandering_reserve", // V1.16 의 19번. 방랑군 전선·증원·침공 판단을 바꾼다.
    };

    [GeneratedRegex("(\"ai_combat_(?!legacy_)[a-z_]+\"\\s*:\\s*)(true|false)")]
    private static partial Regex Choice();

    private static string ConfigOf(string gameDirectory) => Path.Combine(gameDirectory, "S8RPK_cheat_config.json");
    private static string KeptOf(string gameDirectory) => Path.Combine(gameDirectory, "scripts", "ai_hid_choices.txt");

    private static Dictionary<string, string>? ReadKept(string path)
    {
        if (!File.Exists(path))
            return null;
        var choices = new Dictionary<string, string>(StringComparer.Ordinal);
        foreach (string line in File.ReadAllLines(path))
        {
            int split = line.IndexOf('=');
            if (split < 1)
                continue;
            string key = line[..split].Trim();
            string value = line[(split + 1)..].Trim();
            if ((key == SharedKey || key.StartsWith("ai_combat_", StringComparison.Ordinal) &&
                    !key.StartsWith("ai_combat_legacy_", StringComparison.Ordinal)) && value is "true" or "false")
                choices[key] = value;
        }
        return choices;
    }

    public static bool IsOn(string gameDirectory) =>
        ReadKept(KeptOf(gameDirectory)) is { } kept && kept.GetValueOrDefault(SharedKey) != "false";

    // 우리 항목과 같은 자리를 고치는 치트 항목. 모두 켜져 있으면 거절된 우리 항목의 일을 치트가 맡고 있다.
    private static readonly Dictionary<int, string[]> Counterparts = new()
    {
        [1] = ["ai_combat_attack_candidates", "ai_combat_player_exceptions", "ai_combat_refusal_response"],
        [2] = ["ai_combat_honor_surrender"],
        [3] = ["ai_combat_vacant_ruler_restriction"],
        [4] = ["ai_combat_rivalry_safety"],
        [10] = ["ai_combat_governor_transport_fallback"],
    };

    public static bool Handles(string gameDirectory, int policy)
    {
        string configPath = ConfigOf(gameDirectory);
        if (!Counterparts.TryGetValue(policy, out var keys) || !File.Exists(configPath))
            return false;
        try
        {
            // 같은 키가 여러 번 있으면 치트는 마지막 값을 읽는다.
            var current = new Dictionary<string, string>(StringComparer.Ordinal);
            foreach (Match match in Choice().Matches(Bytes.GetString(File.ReadAllBytes(configPath))))
                current[match.Groups[1].Value.Split('"')[1]] = match.Groups[2].Value;
            return keys.All(key => current.GetValueOrDefault(key) == "true");
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException)
        {
            return false; // 치트가 파일을 잡고 있으면 확인할 수 없으니 기존 안내를 쓴다.
        }
    }

    public static void ApplySaved(string gameDirectory, IReadOnlyDictionary<string, string> saved,
        bool? shared = null, bool governorsEnabled = true)
    {
        string configPath = ConfigOf(gameDirectory);
        if (!File.Exists(configPath))
            return;
        string keptPath = KeptOf(gameDirectory);
        var original = ReadKept(keptPath);
        // 예전 보관 파일에는 표식이 없다. 그 파일은 기존의 공유 기능 차단 요청으로 해석한다.
        bool blockShared = shared ?? (original is not null && original.GetValueOrDefault(SharedKey) != "false");
        bool employ = governorsEnabled && AiProfile.IsOn(saved, AiProfile.Items.First(item => item.Policy == 21));
        bool schemes = governorsEnabled && AiProfile.IsOn(saved, AiProfile.Items.First(item => item.Policy == 22));
        var pending = original is null ? new Dictionary<string, string>(StringComparer.Ordinal) :
            new Dictionary<string, string>(original, StringComparer.Ordinal);
        pending[SharedKey] = blockShared ? "true" : "false";
        var next = new Dictionary<string, string>(pending, StringComparer.Ordinal);
        string text = Bytes.GetString(File.ReadAllBytes(configPath));
        // 같은 키가 여러 번 있으면 치트가 읽는 마지막 값을 한 번만 선택한다.
        var current = new Dictionary<string, string>(StringComparer.Ordinal);
        foreach (Match match in Choice().Matches(text))
            current[match.Groups[1].Value.Split('"')[1]] = match.Groups[2].Value;
        var replacements = new Dictionary<string, string>(current, StringComparer.Ordinal);
        foreach (var (key, value) in current)
        {
            bool suppress = blockShared && SharedChoices.Contains(key) || key == EmployKey && employ ||
                            key == SchemesKey && schemes;
            if (suppress)
            {
                if (!pending.TryGetValue(key, out string? kept))
                    pending[key] = kept = value;
                next[key] = kept;
                replacements[key] = "false";
            }
            // 공동 집중과 독립 기능을 예전 구현이 껐더라도 보관 선택을 한 번 복구하고 소유권을 놓는다.
            else if (next.Remove(key, out string? restored))
                replacements[key] = restored;
        }
        string edited = Choice().Replace(text, match =>
            match.Groups[1].Value + replacements[match.Groups[1].Value.Split('"')[1]]);

        // 새로 억제할 선택을 먼저 보관한다. 복구 완료된 선택은 설정 쓰기가 성공한 뒤에만 보관에서 뺀다.
        StoreKept(keptPath, pending, original);
        if (edited != text)
            WriteCompleteFile(configPath, Bytes.GetBytes(edited));
        StoreKept(keptPath, next, pending);
    }

    private static void StoreKept(string path, Dictionary<string, string> choices,
        IReadOnlyDictionary<string, string>? previous)
    {
        if (choices.Count == 1 && choices[SharedKey] == "false")
        {
            if (previous is not null)
                File.Delete(path);
            return;
        }
        if (previous is not null && previous.Count == choices.Count &&
            choices.All(pair => previous.TryGetValue(pair.Key, out var value) && value == pair.Value))
            return;
        string text = string.Join(Environment.NewLine, choices.OrderBy(pair => pair.Key, StringComparer.Ordinal)
            .Select(pair => pair.Key + "=" + pair.Value)) + Environment.NewLine;
        WriteCompleteFile(path, Encoding.UTF8.GetBytes(text));
    }

    private static void WriteCompleteFile(string path, byte[] bytes)
    {
        string temporary = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        using (var file = new FileStream(temporary, FileMode.CreateNew, FileAccess.Write, FileShare.None))
        {
            file.Write(bytes);
            file.Flush(flushToDisk: true);
        }
        // 완전히 기록한 같은 폴더의 파일로 교체한다. 쓰기가 실패하면 기존 파일은 그대로 남는다.
        if (File.Exists(path))
            File.Replace(temporary, path, null);
        else
            File.Move(temporary, path);
    }

    public static void Set(string gameDirectory, bool on)
    {
        try
        {
            ApplySaved(gameDirectory, AiProfile.Read(gameDirectory), on);
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException)
        {
            // 치트나 게임이 설정 파일을 잡고 있으면 이번엔 넘긴다. AiProfile.Apply 와 같은 처리다.
        }
    }

    public static void RestoreAll(string gameDirectory) =>
        ApplySaved(gameDirectory, AiProfile.Read(gameDirectory), shared: false, governorsEnabled: false);

    public static OptionRow RowOf(string gameDirectory) => File.Exists(ConfigOf(gameDirectory))
        ? new OptionRow(Row, "치트의 공유 인공지능 기능",
            "【치트의 공유 인공지능 기능】\n「중복 방지」는 같은 판단을 함께 수정하는 치트 본항목 19개(1.16 이전 판은 18개)를 꺼 둡니다.\n" +
            "우리 모드가 그 기능을 전부 똑같이 대체한다는 뜻은 아닙니다.\n" +
            "공동 전후방 집중의 요청값은 보존합니다. 치트의 무장 배정·수송 항목이 꺼져 있으면 공동 집중도 작동하지 않습니다.\n" +
            "독립 태수 등용·계략은 아래의 우리 해당 항목을 켰을 때만 끄고, 끄면 보관한 선택으로 복원합니다.\n" +
            "「그대로」는 공유 본항목의 원래 선택을 복원합니다. 독립 태수 기능의 제어는 유지됩니다.\n\n" +
            "치트 설정 변경은 게임을 다시 켜야 적용됩니다.", Toggle, IsOn(gameDirectory) ? 1 : 0)
        : new OptionRow(Row, "치트의 공유 인공지능 기능",
            "【치트의 공유 인공지능 기능】\n게임 폴더에 치트 설정 파일이 없습니다.", Missing);
}
