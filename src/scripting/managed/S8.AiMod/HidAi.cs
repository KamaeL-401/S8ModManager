using System.Text;
using System.Text.RegularExpressions;
using S8.Scripting;

namespace S8.AiMod;

// 겹치는 본항목과 독립 태수 기능의 소유권을 나눈다. 보관 파일은 현재 억제 중인 선택만 가진다.
public static partial class HidAi
{
    [System.Runtime.InteropServices.DllImport("kernel32.dll", ExactSpelling = true,
        CharSet = System.Runtime.InteropServices.CharSet.Unicode)]
    private static extern nint GetModuleHandleW(string path);

    internal static bool Loaded(string gameDirectory) => OperatingSystem.IsWindows() &&
        GetModuleHandleW(Path.GetFullPath(Path.Combine(gameDirectory, "hid.dll"))) != 0;

    public const int Row = 900;

    private const string SharedKey = "shared";
    private const string EmployKey = "ai_combat_governor_employ";
    private const string SchemesKey = "ai_combat_governor_schemes";
    private static readonly string[] Toggle = ["그대로", "중복 방지"];
    private static readonly string[] Missing = ["설정 없음"];
    private static readonly Encoding Bytes = Encoding.Latin1;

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
        [28] = ["ai_combat_wandering_reserve"],
        [29] = ["ai_combat_event_attack_adjustment"],
    };

    public static bool Handles(string gameDirectory, int policy) =>
        Counterparts.ContainsKey(policy) && HandledPolicies(gameDirectory).Contains(policy);

    internal static HashSet<int> HandledPolicies(string gameDirectory)
    {
        string configPath = ConfigOf(gameDirectory);
        if (!File.Exists(configPath))
            return [];

        try
        {
            // 같은 키가 여러 번 있으면 치트는 마지막 값을 읽는다.
            var current = new Dictionary<string, string>(StringComparer.Ordinal);
            foreach (Match match in Choice().Matches(Bytes.GetString(File.ReadAllBytes(configPath))))
                current[match.Groups[1].Value.Split('"')[1]] = match.Groups[2].Value;
            HashSet<int> handled = [];
            foreach (var (policy, keys) in Counterparts)
                if (keys.All(key => current.GetValueOrDefault(key) == "true"))
                    handled.Add(policy);

            return handled;
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException)
        {
            return []; // 치트가 파일을 잡고 있으면 확인할 수 없으니 기존 안내를 쓴다.
        }
    }

    public static void ApplySaved(string gameDirectory, IReadOnlyDictionary<string, string> saved,
        bool? shared = null, bool governorsEnabled = true)
    {
        // 통합치트 제거 뒤 남은 설정과 이전 선택 보관 파일을 그대로 둔다.
        if (!Loaded(gameDirectory))
            return;

        string configPath = ConfigOf(gameDirectory);
        if (!File.Exists(configPath))
            return;

        string keptPath = KeptOf(gameDirectory);
        var original = ReadKept(keptPath);

        // 예전 보관 파일에는 표식이 없다. 그 파일은 기존의 공유 기능 차단 요청으로 해석한다.
        bool blockShared = shared ?? (original is not null && original.GetValueOrDefault(SharedKey) != "false");
        var active = AiProfile.Items.Where(item => AiProfile.IsOn(saved, item))
            .Select(item => item.Key).ToHashSet(StringComparer.Ordinal);
        bool employ = governorsEnabled && active.Contains("governor_employ");
        bool schemes = governorsEnabled && active.Contains("governor_schemes");
        bool focus = active.Contains("main_effort");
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
            bool overlap = key switch
            {
                "ai_combat_attack_candidates" or "ai_combat_refusal_response" => active.Contains("march_decisions"),
                "ai_combat_player_exceptions" => active.Contains("march_decisions") || active.Contains("short_grace"),
                "ai_combat_attack_thresholds" =>
                    focus || active.Overlaps(["weak_points", "eager_attack", "active_stance", "easy_prey"]),
                "ai_combat_vacant_ruler_restriction" => active.Contains("peaceful_rulers"),
                "ai_combat_honor_surrender" => active.Contains("honor_surrender"),
                "ai_combat_formation_budget" => active.Contains("formation_budget"),
                "ai_combat_officer_placement" => focus || active.Contains("front_officers"),
                "ai_combat_resource_transport" => active.Contains("rear_supply"),
                "ai_combat_governor_transport_fallback" => active.Contains("governor_carries"),
                "ai_combat_support_assessment" => active.Contains("support"),
                "ai_combat_stagnation_response" => active.Overlaps(["stalled_forces", "repeated_defeats"]),
                "ai_combat_coordinated_planning" => focus || active.Contains("resupply"),
                "ai_combat_initiative_rotation" => active.Contains("turn_order"),
                "ai_combat_event_attack_adjustment" => active.Contains("event_attack"),
                "ai_combat_rivalry_safety" => active.Contains("rivalry_check"),
                "ai_combat_free_force_routes" => active.Overlaps(["roaming_forces", "repeated_defeats"]),
                "ai_combat_income_jurisdiction" => active.Contains("income_by_office"),
                "ai_combat_wandering_reserve" => active.Contains("wandering_attack"),
                _ => false
            };

            bool suppress = blockShared && overlap || key == EmployKey && employ ||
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

    public static OptionRow RowOf(string gameDirectory) => !Loaded(gameDirectory)
        ? new OptionRow(Row, "치트의 공유 인공지능 기능", "통합치트가 실행 중이지 않습니다.", ["독립 실행"])
        : File.Exists(ConfigOf(gameDirectory))
        ? new OptionRow(Row, "치트의 공유 인공지능 기능",
            "【치트의 공유 인공지능 기능】\n「중복 방지」는 우리 쪽에서 켠 항목과 겹치는 치트 항목만 끕니다.\n" +
            "대응 항목을 모두 끄면 보관한 선택으로 복원합니다. 치트 19번은 주둔 방랑군 토벌을 켰을 때만 끕니다.\n" +
            "공동 전후방 집중의 요청값은 보존합니다. 치트의 무장 배정·수송 항목이 꺼져 있으면 공동 집중도 작동하지 않습니다.\n" +
            "독립 태수 등용·계략은 아래의 우리 해당 항목을 켰을 때만 끄고, 끄면 보관한 선택으로 복원합니다.\n" +
            "「그대로」는 공유 본항목의 원래 선택을 복원합니다. 독립 태수 기능의 제어는 유지됩니다.\n\n" +
            "치트 설정 변경은 게임을 다시 켜야 적용됩니다.", Toggle, IsOn(gameDirectory) ? 1 : 0)
        : new OptionRow(Row, "치트의 공유 인공지능 기능",
            "【치트의 공유 인공지능 기능】\n게임 폴더에 치트 설정 파일이 없습니다.", Missing);
}
