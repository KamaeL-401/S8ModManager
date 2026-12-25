namespace S8.Scripting;

// Developer mode: while on, a saved .lua file reloads its mod in the running game.
// Kept as a marker file beside the mod list so the host can read it without the
// manager mod; checked at most once a second.
// Its text picks the level: empty is on, "automation" also lets test tools drive the game
// (scripts\battle_cmd.txt moves battle units), for an agent operating the game. Any level
// counts as on for the host and the updater, which only look whether the file exists.
public static class DeveloperMode
{
    public const int Off = 0, On = 1, Automation = 2;
    private const string FileName = "developer_mode";
    private const string AutomationText = "automation";
    private static int cached;
    private static long checkedAt;
    private static bool everChecked;

    private static string PathIn(string gameDirectory) => Path.Combine(gameDirectory, "scripts", FileName);

    public static int Level(string gameDirectory)
    {
        long now = Environment.TickCount64;
        if (!everChecked || now - checkedAt >= 1000)
        {
            string path = PathIn(gameDirectory);
            cached = !File.Exists(path) ? Off : File.ReadAllText(path).Trim() == AutomationText ? Automation : On;
            checkedAt = now;
            everChecked = true;
        }

        return cached;
    }

    public static bool IsOn(string gameDirectory) => Level(gameDirectory) != Off;

    public static void Set(string gameDirectory, bool on) => SetLevel(gameDirectory, on ? On : Off);

    public static void SetLevel(string gameDirectory, int level)
    {
        string path = PathIn(gameDirectory);
        if (level == Off)
            File.Delete(path);
        else
            File.WriteAllText(path, level == Automation ? AutomationText : "");
        cached = level == Automation ? Automation : level == Off ? Off : On;
        checkedAt = Environment.TickCount64;
        everChecked = true;
    }
}
