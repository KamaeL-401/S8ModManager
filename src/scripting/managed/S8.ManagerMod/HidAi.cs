using System.Text;
using System.Text.RegularExpressions;
using S8.Scripting;

namespace S8.ManagerMod;

// The "인공지능" tab's switch for hid.dll's own AI patches. hid.dll reads its
// choices from S8RPK_cheat_config.json in the game folder; while the switch is on
// every "ai_combat_*" choice there is kept false, so hid.dll leaves the AI sites to
// this manager. The choices as they were are kept in scripts/ai_hid_choices.txt and
// put back when the switch goes off. Nothing else in that file is touched.
public static partial class HidAi
{
    public const int Row = 900;

    private static readonly string[] Toggle = ["그대로", "끔"];
    private static readonly string[] Missing = ["hid.dll 없음"];

    // The file is rewritten byte for byte around the edited words.
    private static readonly Encoding Bytes = Encoding.Latin1;

    [GeneratedRegex("(\"ai_combat_(?!legacy_)[a-z_]+\"\\s*:\\s*)(true|false)")]
    private static partial Regex Choice();

    private static string ConfigOf(string gameDirectory) => Path.Combine(gameDirectory, "S8RPK_cheat_config.json");

    private static string KeptOf(string gameDirectory) => Path.Combine(gameDirectory, "scripts", "ai_hid_choices.txt");

    public static bool IsOn(string gameDirectory) => File.Exists(KeptOf(gameDirectory));

    // hid.dll writes its file again when a choice changes there, so the switch is
    // applied again whenever the manager loads or refreshes.
    public static void ApplySaved(string gameDirectory)
    {
        if (IsOn(gameDirectory))
            Rewrite(gameDirectory, _ => "false");
    }

    public static void Set(string gameDirectory, bool on)
    {
        if (!File.Exists(ConfigOf(gameDirectory)) || on == IsOn(gameDirectory))
            return;
        if (on)
        {
            var kept = Choice().Matches(Bytes.GetString(File.ReadAllBytes(ConfigOf(gameDirectory))))
                .Select(match => match.Groups[1].Value.Split('"')[1] + "=" + match.Groups[2].Value);
            File.WriteAllLines(KeptOf(gameDirectory), kept);
            Rewrite(gameDirectory, _ => "false");
            return;
        }

        var choices = File.ReadAllLines(KeptOf(gameDirectory)).Select(line => line.Split('='))
            .Where(parts => parts.Length == 2 && parts[1] is "true" or "false")
            .ToDictionary(parts => parts[0], parts => parts[1]);
        Rewrite(gameDirectory, key => choices.GetValueOrDefault(key));
        File.Delete(KeptOf(gameDirectory));
    }

    public static OptionRow RowOf(string gameDirectory) => File.Exists(ConfigOf(gameDirectory))
        ? new OptionRow(Row, "hid.dll의 AI 전투 빈도 기능",
            "【hid.dll의 AI 전투 빈도 기능】\n「끔」으로 두면 hid.dll 설정 파일의 AI 전투 빈도 항목을 모두 꺼 둡니다.\n" +
            "같은 자리를 두 곳에서 고치지 않게 하려는 것으로, 이 탭의 항목을 쓰려면 꺼 두는 편이 좋습니다.\n" +
            "hid.dll의 다른 기능은 건드리지 않습니다. 「그대로」로 돌리면 원래 선택을 되살립니다.\n\n" +
            "게임을 다시 켜야 적용됩니다.", Toggle, IsOn(gameDirectory) ? 1 : 0)
        : new OptionRow(Row, "hid.dll의 AI 전투 빈도 기능",
            "【hid.dll의 AI 전투 빈도 기능】\n게임 폴더에 hid.dll 설정 파일이 없습니다.", Missing);

    // value: the word for a key, or null to leave that choice as it is.
    private static void Rewrite(string gameDirectory, Func<string, string?> value)
    {
        string path = ConfigOf(gameDirectory);
        if (!File.Exists(path))
            return;
        string text = Bytes.GetString(File.ReadAllBytes(path));
        string edited = Choice().Replace(text,
            match => match.Groups[1].Value + (value(match.Groups[1].Value.Split('"')[1]) ?? match.Groups[2].Value));
        if (edited != text)
            File.WriteAllBytes(path, Bytes.GetBytes(edited));
    }
}
