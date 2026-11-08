using S8.GameScripts;
using S8.Scripting;

// The trait file belongs to the mod manager; the overlay cheat's file is taken over once.
internal static class TraitConfigurationChecks
{
    public static int Run()
    {
        int checks = 0;
        void Check(bool result, string message)
        {
            if (!result)
                throw new Exception(message);
            ++checks;
        }

        string game = Path.Combine(Path.GetTempPath(), "s8-trait-config-" + Guid.NewGuid().ToString("N"));
        string mod = Path.Combine(game, "scripts", "mods", "s8.editors");
        Directory.CreateDirectory(mod);
        try
        {
            string own = Path.Combine(mod, TraitConfiguration.FileName), shared = Path.Combine(game, TraitConfiguration.FileName);
            Check(TraitConfiguration.ConfigPath(mod) == own, "The editor always keeps its own file");
            TraitConfiguration.TakeOverCheatFile(game, mod);
            Check(!File.Exists(own), "Nothing to take over without the cheat's file");

            File.WriteAllText(own, "{\"traits\":[]}");
            File.WriteAllText(shared, "{\"traits\":[],\"customNames\":{\"3\":{\"name\":\"a\"},\"4\":{\"name\":\"b\"}}}");
            File.WriteAllText(Path.Combine(mod, TraitConfiguration.VoiceFileName), "{\"3\":12,\"9\":7}");
            TraitConfiguration.TakeOverCheatFile(game, mod);
            var root = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(own))!;
            Check(root["customNames"]?["3"]?["voice"]?.GetValue<int>() == 12 && root["customNames"]?["4"]?["voice"] == null &&
                  root["customNames"]?["9"] == null,
                "The cheat's edits become ours with the split voices joined to the traits they name");
            Check(!File.Exists(shared) && File.Exists(shared + ".taken-by-modmanager") &&
                  File.ReadAllText(own + ".before-takeover") == "{\"traits\":[]}" &&
                  File.Exists(Path.Combine(mod, TraitConfiguration.VoiceFileName) + ".merged"),
                "The cheat's file leaves the game folder; every source is kept under a new name");
        }
        finally
        {
            Directory.Delete(game, true);
        }

        return checks;
    }
}
