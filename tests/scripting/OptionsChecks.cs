using S8.AiMod;
using S8.ManagerMod;
using S8.Scripting;

// The mods tab: the manager's mod list text and the rows the manager mod builds from it.
internal static class OptionsChecks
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

        var catalog = ModCatalog.Parse(
            "21\t69A67ED1\n" +
            "s8.manager\t모드 관리\t0.0.1\tjit\t1\tloaded\t\t21\t\t\t\n" +
            "s8.editors\t기재·보주 편집\t0.0.1\tjit\t1\tloaded\t\t21\t69A67ED1\ts8.core>=1.0.0\tother\n" +
            "old.mod\t옛 모드\t1.2.3\taot\t0\tskipped\tmods.json에서 꺼진 모드입니다.\t20\t12345678\t\tother\n");
        Check(catalog.HostApiVersion == 21 && catalog.GameBuild == 0x69A67ED1 && catalog.Mods.Count == 3,
            "Mod list header and lines parsed");
        var old = catalog.Mods[2];
        Check(old is { Id: "old.mod", Version: "1.2.3", Runtime: "aot", Enabled: false, State: ModLoadState.Skipped, ApiVersion: 20, GameBuild: 0x12345678 } &&
              old.Reason.Contains("꺼진") && old.Conflicts.SequenceEqual(["other"]),
            "Skipped mod keeps its reason and declarations");
        Check(catalog.Mods[1].Dependencies.SequenceEqual(["s8.core>=1.0.0"]), "Dependencies listed");

        var rows = ManagerMod.Rows(catalog);
        Check(rows.Count == 3 && rows[0].Choices.Count == 1 && rows[1].Choices.SequenceEqual(["끔", "켬"]) &&
              rows[1].Current == 1 && rows[2].Current == 0,
            "Manager row has no toggle; other rows show their mods.json state");
        Check(rows[1].Label == "기재/보주 편집" && !rows[1].Description.Contains('・'), "No middle dot, which the options font draws blank");
        Check(rows[1].Description.Contains("일치") && !rows[1].Description.Contains("불일치"),
            "Matching API and game build reported");
        Check(rows[2].Description.Contains("건너뜀") && rows[2].Description.Contains("사유:") &&
              rows[2].Description.Contains("불일치") && rows[2].Description.Contains("현재 충돌 없음"),
            "Skipped mod shows state, reason, mismatches and conflicts");
        Check(ModCatalog.Parse("21\t\n").GameBuild == 0, "Unknown game build parses as zero");
        var external = ManagerMod.Rows(ModCatalog.Parse(
            "21\t\nexternal.hid\thid.dll\t-\texternal\t1\tloaded\t\t0\t\t\t\n"))[0];
        Check(external.Choices.SequenceEqual(["외부"]) && external.Description.Contains("외부 DLL") &&
              !external.Description.Contains("EXTERNAL") && !external.Description.Contains("켜고 끄면"),
            "External DLL is listed as a mod without a toggle");
        var reordered = ManagerMod.Ordered(catalog with { Mods = [catalog.Mods[2], catalog.Mods[0], catalog.Mods[1]] });
        Check(reordered.Mods.Select(mod => mod.Id).SequenceEqual(["old.mod", "s8.editors", "s8.manager"]),
            "Tab rows keep one order whatever the manager's list order");

        // The AI tab: what each level turns on, and that a row's own choice wins.
        var basic = new Dictionary<string, string>();
        var hard = new Dictionary<string, string> { ["level"] = "1" };
        var extreme = new Dictionary<string, string> { ["level"] = "2", ["item.city_work"] = "off", ["value.1"] = "60" };
        var item = (string key) => AiProfile.Items.Single(candidate => candidate.Key == key);
        Check(AiProfile.Items.All(candidate => !AiProfile.IsOn(basic, candidate)) &&
              AiProfile.Values.All(value => AiProfile.ValueOf(basic, value) == null),
            "The basic level leaves the game as it is");
        Check(AiProfile.IsOn(hard, item("eager_attack")) && !AiProfile.IsOn(hard, item("weak_points")) &&
              !AiProfile.IsOn(hard, item("city_work")) && !AiProfile.IsOn(hard, item("schemes")) &&
              !AiProfile.IsOn(hard, item("event_attack")),
            "The hard level leaves the extreme items and the manual item off");
        Check(AiProfile.IsOn(extreme, item("weak_points")) && AiProfile.IsOn(extreme, item("schemes")) &&
              !AiProfile.IsOn(extreme, item("city_work")) &&
              !AiProfile.IsOn(extreme, item("event_attack")),
            "A row set by hand wins over the level; the manual item is never on by level");
        Check(AiProfile.ValueOf(hard, AiProfile.Values[0]) == 30 && AiProfile.ValueOf(extreme, AiProfile.Values[0]) == 60 &&
              AiProfile.ValueOf(extreme, AiProfile.Values.Single(value => value.Parameter == 8)) == 12,
            "Value rows follow the level unless set");
        Check(AiProfile.Values.All(value => (value.Hard == null || value.Choices.Contains(value.Hard.Value)) &&
                                            (value.Extreme == null || value.Choices.Contains(value.Extreme.Value))),
            "Every level value can also be picked by hand");
        var owned = AiProfile.Items.SelectMany(candidate => candidate.Values.Select(value => value.Parameter))
            .Concat(AiProfile.Values.Select(value => value.Parameter)).ToList();
        Check(owned.Count == owned.Distinct().Count() && owned.All(parameter => parameter is >= 1 and <= 40),
            "Each tuning parameter belongs to one row");
        var codeItems = AiProfile.Items.Where(candidate => candidate.Policy != 0).Select(candidate => candidate.Policy).ToList();
        Check(codeItems.Order().SequenceEqual(Enumerable.Range(1, 15)), "The fifteen code items are each on one row");
        Check(AiProfile.IsOn(extreme, item("main_effort")) && !AiProfile.IsOn(hard, item("main_effort")),
            "The main effort comes on at the extreme level only");
        Check(new[] { "formation_budget", "support", "governor_carries", "turn_order", "repeated_defeats", "resupply", "income_by_office" }
                  .All(key => AiProfile.IsOn(hard, item(key)) && !AiProfile.IsOn(basic, item(key))),
            "The seven items written in place of hid.dll's come on from the hard level");
        Check(AiProfile.LevelOf(new Dictionary<string, string> { ["level"] = "7" }) == 0, "An unknown level reads as basic");
        // The native side refuses the whole tab when one row is over its limits (native_options.inl).
        string empty = Path.Combine(Path.GetTempPath(), "s8-ai-rows-" + Guid.NewGuid().ToString("N"));
        var aiRows = AiProfile.Rows(empty);
        Check(aiRows.Count <= 63 && aiRows.All(row => row.Label.Length < 64 && row.Description.Length + 120 < 1024 &&
                                                     row.Choices.Count <= 16 && row.Choices.All(choice => choice.Length < 32)),
            "Every AI row fits the options tab limits, with room for the refused note");
        return checks;
    }
}
