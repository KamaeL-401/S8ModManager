namespace S8.Scripting;

// Developer mode: while on, a saved .lua file reloads its mod in the running game.
// Kept as a marker file beside the mod list so the host can read it without the
// manager mod; checked at most once a second.
public static class DeveloperMode
{
    private const string FileName = "developer_mode";
    private static bool cached;
    private static long checkedAt;
    private static bool everChecked;

    private static string PathIn(string gameDirectory) => Path.Combine(gameDirectory, "scripts", FileName);

    public static bool IsOn(string gameDirectory)
    {
        long now = Environment.TickCount64;
        if (!everChecked || now - checkedAt >= 1000)
        {
            cached = File.Exists(PathIn(gameDirectory));
            checkedAt = now;
            everChecked = true;
        }
        return cached;
    }

    public static void Set(string gameDirectory, bool on)
    {
        string path = PathIn(gameDirectory);
        if (on)
            File.WriteAllText(path, "");
        else
            File.Delete(path);
        cached = on;
        checkedAt = Environment.TickCount64;
        everChecked = true;
    }
}
