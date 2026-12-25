using Microsoft.Win32;
using System.Text.RegularExpressions;

namespace Wind;

internal static class ModDiscovery
{
    const string AppId = "2288150";
    const string RelativeMod = "scripts/mods/s8.pungun";
    static readonly string Preference = Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "PungunEditor", "mod-path.txt");

    static bool Unavailable(Exception e) => e is IOException or UnauthorizedAccessException
        or ArgumentException or NotSupportedException or System.Security.SecurityException;

    public static void Remember(string folder)
    {
        try
        {
            Directory.CreateDirectory(Path.GetDirectoryName(Preference)!);
            File.WriteAllText(Preference, folder);
        }
        catch (Exception e) when (Unavailable(e)) { /* A read-only profile can still edit. */ }
    }

    static string? RegistryPath(RegistryHive hive, RegistryView view, string key, string name)
    {
        try
        {
            using var root = RegistryKey.OpenBaseKey(hive, view);
            using var entry = root.OpenSubKey(key);
            return entry?.GetValue(name) as string;
        }
        catch (Exception e) when (Unavailable(e)) { return null; }
    }

    static IEnumerable<string?> SteamRoots()
    {
        const string key = @"SOFTWARE\Valve\Steam";
        yield return RegistryPath(RegistryHive.CurrentUser, RegistryView.Default, key, "SteamPath");
        yield return RegistryPath(RegistryHive.LocalMachine, RegistryView.Registry32, key, "InstallPath");
        yield return RegistryPath(RegistryHive.LocalMachine, RegistryView.Registry64, key, "InstallPath");
        yield return Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86), "Steam");
    }

    public static string? Detect() => Locate(Preference, AppContext.BaseDirectory,
        new[] { RegistryView.Registry64, RegistryView.Registry32 }.Select(view =>
            RegistryPath(RegistryHive.LocalMachine, view,
                @"SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\Steam App " + AppId, "InstallLocation")),
        SteamRoots());

    // Steam writes quoted key/value pairs on individual lines. Older library lists use numeric keys.
    static IEnumerable<string> Values(string file, string key, bool legacy = false)
    {
        string[] lines;
        try { lines = File.ReadAllLines(file); }
        catch (Exception e) when (Unavailable(e)) { yield break; }

        foreach (var line in lines)
        {
            var pair = Regex.Match(line, """^\s*"([^"]+)"\s+"([^"]+)"\s*$""");
            if (!pair.Success) continue;

            var name = pair.Groups[1].Value;
            if (name.Equals(key, StringComparison.OrdinalIgnoreCase) || (legacy && int.TryParse(name, out _)))
                yield return pair.Groups[2].Value.Replace(@"\\", @"\");
        }
    }

    static string? Absolute(string? path)
    {
        if (string.IsNullOrWhiteSpace(path) || !Path.IsPathFullyQualified(path)) return null;
        try { return Path.TrimEndingDirectorySeparator(Path.GetFullPath(path)); }
        catch (Exception e) when (Unavailable(e)) { return null; }
    }

    static IEnumerable<string?> Games(IEnumerable<string?> roots)
    {
        var libraries = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        foreach (var root in roots.Select(Absolute).Distinct(StringComparer.OrdinalIgnoreCase))
        {
            if (root == null) continue;
            var paths = Values(Path.Combine(root, "steamapps/libraryfolders.vdf"), "path", true)
                .Concat(Values(Path.Combine(root, "config/libraryfolders.vdf"), "path", true));

            foreach (var library in paths.Prepend(root).Select(Absolute))
            {
                if (library == null || !libraries.Add(library)) continue;
                var apps = Path.Combine(library, "steamapps");

                foreach (var name in Values(Path.Combine(apps, $"appmanifest_{AppId}.acf"), "installdir"))
                {
                    if (name is "." or ".." || name.IndexOfAny(Path.GetInvalidFileNameChars()) >= 0) continue;
                    yield return Path.Combine(apps, "common", name);
                }
            }
        }
    }

    internal static string? Locate(string preference, string baseDirectory,
        IEnumerable<string?> registered, IEnumerable<string?> roots)
    {
        try
        {
            if (File.Exists(preference) && Absolute(File.ReadAllText(preference).Trim()) is string saved
                && (Editor.FindMod(saved) ?? Editor.TraitRoot(saved)) is string selected) return selected;
        }
        catch (Exception e) when (Unavailable(e)) { }

        // Keep portable installs working without prioritizing a sibling development test tree.
        for (var dir = new DirectoryInfo(baseDirectory); dir != null; dir = dir.Parent)
        {
            if (dir.Name.Equals("s8.pungun", StringComparison.OrdinalIgnoreCase)
                && Editor.FindMod(dir.FullName) is string local) return local;
            if ((Editor.FindMod(Path.Combine(dir.FullName, RelativeMod))
                ?? Editor.TraitRoot(dir.FullName)) is string nearby) return nearby;
        }

        foreach (var game in registered.Concat(Games(roots)).Select(Absolute))
            if (game != null && File.Exists(Path.Combine(game, "SAN8RPK.exe"))
                && (Editor.FindMod(Path.Combine(game, RelativeMod)) ?? Editor.TraitRoot(game)) is string installed)
                return installed;

        for (var dir = new DirectoryInfo(baseDirectory); dir != null; dir = dir.Parent)
            if (Editor.FindMod(dir.FullName) is string fallback) return fallback;
        return null;
    }
}
