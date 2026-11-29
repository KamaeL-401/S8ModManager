namespace S8.ManagerMod;

// 「통합치트 연결」: the command palette's hooks into the overlay cheat (palette_cheat.inl).
// Off is the file scripts\cheat_link_off, which the native side reads once at start.
public static class CheatLink
{
    private static string PathIn(string gameDirectory) => Path.Combine(gameDirectory, "scripts", "cheat_link_off");

    public static bool IsOn(string gameDirectory) => !File.Exists(PathIn(gameDirectory));

    public static void Set(string gameDirectory, bool on)
    {
        string path = PathIn(gameDirectory);
        if (on)
            File.Delete(path);
        else
            File.WriteAllText(path, "");
    }
}
