using System.Text.Json.Nodes;

namespace S8.ManagerMod;

// The launcher's updater (XINPUT1_3.dll, docs/design/Auto_Update.md) reads "enabled" from
// scripts\update\state.json. The file also holds the versions the player skipped, so only
// that one key is rewritten.
public static class UpdateCheck
{
    private static string StatePath(string gameDirectory) =>
        Path.Combine(gameDirectory, "scripts", "update", "state.json");

    public static bool IsOn(string gameDirectory)
    {
        var path = StatePath(gameDirectory);
        if (!File.Exists(path)) return true;

        try
        {
            var state = JsonNode.Parse(File.ReadAllText(path)) as JsonObject;
            return state?["enabled"]?.GetValue<bool>() ?? true;
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException
            or System.Text.Json.JsonException or InvalidOperationException)
        {
            return true; // no file yet, or unreadable: the default is on
        }
    }

    public static void Set(string gameDirectory, bool on)
    {
        var path = StatePath(gameDirectory);
        JsonObject? state = null;
        if (File.Exists(path))
        {
            try
            {
                state = JsonNode.Parse(File.ReadAllText(path)) as JsonObject;
            }
            catch (Exception error) when (error is IOException or UnauthorizedAccessException
                or System.Text.Json.JsonException)
            {
                state = new JsonObject();
            }
        }

        state ??= new JsonObject();
        state["enabled"] = on;
        Directory.CreateDirectory(Path.GetDirectoryName(path)!);
        File.WriteAllText(path,
            state.ToJsonString(new System.Text.Json.JsonSerializerOptions { WriteIndented = true }));
    }
}
