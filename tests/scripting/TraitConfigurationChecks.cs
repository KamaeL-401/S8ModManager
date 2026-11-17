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

            string lua = Path.Combine(game, "scripts", "mods", "s8.lua-effect");
            Directory.CreateDirectory(lua);
            File.WriteAllText(Path.Combine(lua, "main.lua"), "");
            string slotsPath = Path.Combine(mod, "san8r_script_traits.json");
            File.WriteAllText(slotsPath, """
                {"version":3,"traits":{"77":[{"id":"local.own","value":44},null,null,null,null,null]}}
                """);
            File.WriteAllText(own, """
                {"traits":[{"index":76,"id":77,"effects":[
                    {"type":0,"value":0,"param":0},{"type":1,"value":7,"param":0},
                    {"type":2,"value":8,"param":0},{"type":3,"value":9,"param":0},
                    {"type":4,"value":10,"param":0},{"type":0,"value":0,"param":0}
                ]}],"customNames":{"76":{"name":"내 기재","desc":"내 설명"}}}
                """);
            const string import = """
                {"traits":[
                    {"index":76,"id":77,"effects":[
                        {"type":237,"value":2,"param":37},{"type":237,"value":3,"param":92},
                        {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0},
                        {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]},
                    {"index":130,"id":131,"effects":[
                        {"type":234,"value":31,"param":71},{"type":235,"value":52,"param":84},
                        {"type":156,"value":5,"param":50},{"type":0,"value":0,"param":0},
                        {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]},
                    {"index":254,"id":255,"effects":[
                        {"type":274,"value":0,"param":0},{"type":0,"value":0,"param":0},
                        {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0},
                        {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]}
                ],"customNames":{"76":{"name":"가져온 이름","desc":"가져온 설명"}}}
                """;
            File.WriteAllText(shared, import);
            TraitConfiguration.TakeOverCheatFile(game, mod);
            var imported = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(own))!;
            var scripted = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(slotsPath))!["traits"]!;
            var skipped = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(
                Path.Combine(mod, "san8r_traits_import_overflow.json")) )![0]!["skipped"]!;
            Check(scripted["77"]![0]!["id"]!.GetValue<string>() == "local.own" &&
                imported["customNames"]!["76"]!["name"]!.GetValue<string>() == "내 기재",
                "Local traits and bindings have priority");
            Check(scripted["77"]![5]!["value"]!.GetValue<int>() == 37 &&
                scripted["77"]![5]!["param"]!.GetValue<int>() == 2 &&
                skipped[0]!["effects"]![0]!["param"]!.GetValue<int>() == 92 &&
                skipped[1]!["id"]!.GetValue<int>() == 255,
                "The first import fills the free slot and the overflow keeps exact source data");
            Check(scripted["131"]![0]!["param"]!.GetValue<int>() == 71 &&
                scripted["131"]![1]!["param"]!.GetValue<int>() == 84 &&
                imported["traits"]![1]!["effects"]![0]!["type"]!.GetValue<int>() == 0 &&
                imported["traits"]![1]!["effects"]![2]!["type"]!.GetValue<int>() == 156,
                "Independent conditions survive and native effects stay native");
            var firstBindings = File.ReadAllText(slotsPath);
            File.WriteAllText(shared, import);
            TraitConfiguration.TakeOverCheatFile(game, mod);
            Check(File.ReadAllText(slotsPath) == firstBindings, "Reimport does not duplicate converted effects");

            // Taken over before s8.lua-effect existed: converted once it is installed.
            Directory.Delete(lua, true);
            foreach (string file in Directory.GetFiles(mod))
                File.Delete(file);
            File.Delete(shared + ".taken-by-modmanager");
            File.WriteAllText(shared, """
                {"traits":[{"index":9,"id":10,"effects":[
                    {"type":274,"value":0,"param":0},{"type":0,"value":0,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]}]}
                """);
            string pending = Path.Combine(mod, TraitConfiguration.PendingConversionFileName);
            TraitConfiguration.TakeOverCheatFile(game, mod);
            Check(File.Exists(pending) && !File.Exists(slotsPath) &&
                  System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(own))!["traits"]![0]!["effects"]![0]!["type"]!
                      .GetValue<int>() == 274,
                "Without s8.lua-effect the cheat's effect stays native and the conversion is left pending");
            TraitConfiguration.TakeOverCheatFile(game, mod);
            Check(File.Exists(pending) && !File.Exists(slotsPath), "Still pending while s8.lua-effect is missing");
            Directory.CreateDirectory(lua);
            File.WriteAllText(Path.Combine(lua, "main.lua"), "");
            TraitConfiguration.TakeOverCheatFile(game, mod);
            var late = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(slotsPath))!["traits"]!["10"]!;
            Check(!File.Exists(pending) && File.Exists(shared + ".taken-by-modmanager") &&
                  late.AsArray().Any(slot => slot?["id"]?.GetValue<string>() == "s8.lua-effect.ambush-detection-bypass") &&
                  System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(own))!["traits"]![0]!["effects"]!.AsArray()
                      .All(effect => effect!["type"]!.GetValue<int>() != 274),
                "Installing s8.lua-effect later converts the kept source and clears the dead native effect");

            // A mod folder that never saw the takeover (a JIT build replacing an AOT one) still converts.
            string fresh = Path.Combine(game, "scripts", "mods", "s8.editors.jit");
            Directory.CreateDirectory(fresh);
            string freshSlots = Path.Combine(fresh, "san8r_script_traits.json");
            string freshOwn = Path.Combine(fresh, TraitConfiguration.FileName);
            // Our own row holds the cheat's types; the kept source has a plain effect for the same id.
            File.WriteAllText(shared + ".taken-by-modmanager", """
                {"traits":[{"index":70,"id":71,"effects":[
                    {"type":125,"value":0,"param":0},{"type":0,"value":0,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]}]}
                """);
            File.WriteAllText(freshOwn, """
                {"traits":[{"index":70,"id":71,"effects":[
                    {"type":205,"value":100,"param":0},{"type":183,"value":100,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0},
                    {"type":0,"value":0,"param":0},{"type":0,"value":0,"param":0}]}]}
                """);
            TraitConfiguration.TakeOverCheatFile(game, fresh);
            var freshEffects = System.Text.Json.Nodes.JsonNode.Parse(File.ReadAllText(freshOwn))!["traits"]![0]!["effects"]!
                .AsArray().Select(effect => effect!["type"]!.GetValue<int>()).ToArray();
            Check(File.Exists(freshSlots) && File.ReadAllText(freshSlots).Contains("s8.lua-effect.defense-up") &&
                  File.Exists(Path.Combine(fresh, TraitConfiguration.ConvertedFileName)),
                "A folder that never saw the takeover converts the cheat's types in its own file");
            Check(!freshEffects.Contains(205) && freshEffects.Contains(183) && !freshEffects.Contains(125),
                "Own native effects stay and the kept source is not merged into existing traits");
            DateTime stamp = File.GetLastWriteTimeUtc(freshSlots);
            File.SetLastWriteTimeUtc(freshSlots, stamp.AddDays(-1));
            TraitConfiguration.TakeOverCheatFile(game, fresh);
            Check(File.GetLastWriteTimeUtc(freshSlots) == stamp.AddDays(-1), "The same source is converted only once per folder");
        }
        finally
        {
            Directory.Delete(game, true);
        }

        return checks;
    }
}
