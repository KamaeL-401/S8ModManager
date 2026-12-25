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
        Check(old is { Id: "old.mod", Version: "1.2.3", Runtime: "aot", Enabled: false, State: ModLoadState.Skipped,
            ApiVersion: 20, GameBuild: 0x12345678 } &&
              old.Reason.Contains("꺼진") && old.Conflicts.SequenceEqual(["other"]),
            "Skipped mod keeps its reason and declarations");
        Check(catalog.Mods[1].Dependencies.SequenceEqual(["s8.core>=1.0.0"]), "Dependencies listed");

        var rows = ManagerMod.Rows(catalog);
        Check(rows.Count == 3 && rows[0].Choices.Count == 1 && rows[1].Choices.SequenceEqual(["끔", "켬"]) &&
              rows[1].Current == 1 && rows[2].Current == 0,
            "Manager row has no toggle; other rows show their mods.json state");
        Check(rows[1].Label == "기재/보주 편집" && !rows[1].Description.Contains('・'),
            "No middle dot, which the options font draws blank");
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
        var extreme =
            new Dictionary<string, string> { ["level"] = "2", ["item.city_work"] = "off", ["value.1"] = "60" };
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
        Check(AiProfile.ValueOf(hard, AiProfile.Values[0]) == 30 &&
            AiProfile.ValueOf(extreme, AiProfile.Values[0]) == 60 &&
              AiProfile.ValueOf(extreme, AiProfile.Values.Single(value => value.Parameter == 8)) == 12,
            "Value rows follow the level unless set");
        Check(AiProfile.Values.All(value => (value.Hard == null || value.Choices.Contains(value.Hard.Value)) &&
                                            (value.Extreme == null || value.Choices.Contains(value.Extreme.Value))),
            "Every level value can also be picked by hand");

        var owned = AiProfile.Items.SelectMany(candidate => candidate.Values.Select(value => value.Parameter))
            .Concat(AiProfile.Values.Select(value => value.Parameter)).ToList();
        Check(owned.Count == owned.Distinct().Count() &&
            owned.All(parameter => parameter is >= 1 and <= 40 or >= 42 and <= 46),
            "Each tuning parameter belongs to one row");
        var codeItems =
            AiProfile.Items.Where(candidate => candidate.Policy != 0).Select(candidate => candidate.Policy).ToList();
        Check(codeItems.Order().SequenceEqual(Enumerable.Range(1, 37)), "Each native AI policy has one settings row");

        var reach = item("wide_relief");
        Check(!AiProfile.IsOn(basic, reach) && AiProfile.IsOn(extreme, reach) &&
              AiProfile.IsOn(new Dictionary<string, string> { ["item.historical"] = "on" }, reach) &&
              !AiProfile.IsOn(new Dictionary<string, string>(extreme) { ["item.wide_relief"] = "off" }, reach) &&
              AiProfile.IsOn(new Dictionary<string, string> { ["item.wide_relief"] = "on" }, reach),
              "Explicit reinforcement reach overrides the inherited historical and main-effort policies");
        Check(AiProfile.IsOn(extreme, item("main_effort")) && !AiProfile.IsOn(hard, item("main_effort")),
            "The main effort comes on at the extreme level only");
        Check(new[] { "formation_budget", "support", "governor_carries", "turn_order", "repeated_defeats", "resupply",
            "income_by_office" }
                  .All(key => AiProfile.IsOn(hard, item(key)) && !AiProfile.IsOn(basic, item(key))),
            "The seven items written in place of hid.dll's come on from the hard level");
        Check(AiProfile.LevelOf(new Dictionary<string, string> { ["level"] = "7" }) == 0,
            "An unknown level reads as basic");

        // 게임에서 사용하는 추가 도시 순서까지 포함한다.
        var regionProblems = new List<string>();
        var extraCities =
            HistoricalRegions.ParseExtraCities(
                File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "ai-extra-cities.json")), regionProblems);
        var regions =
            HistoricalRegions.Parse(
                File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "ai-historical-regions.json")), regionProblems,
                extraCities);
        Check(regionProblems.Count == 0 && regions.Count > 300 &&
            regions.All(weight =>
                weight.City >= 1 && weight.City <= HistoricalRegions.Cities.Length + extraCities.Count) &&
              regions.Any(weight => weight is { Ruler: 521, City: 15, Percent: 300 }) &&
              regions.Any(weight => weight is { Ruler: 526, City: 15, Percent: 300 }),
            "The historical regions parse whole, and an heir has the regions of the house");

        // The romance event rules: read whole, and a line the file gets wrong is told and left out.
        var eventProblems = new List<string>();
        var eventRules =
            HistoricalEvents.Parse(
                File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "ai-historical-events.json")), eventProblems);
        Check(eventProblems.Count == 0 && eventRules.Holds.Contains((619, 521, 15)) &&
            eventRules.Holds.Contains((619, 35, 5)) &&
              eventRules.Rulers.Contains((619, 35)) && eventRules.Enthroners.SequenceEqual([132, 736, 893, 521, 526]) &&
              eventRules.Truces.Contains((619, 521, 35, 0, 0)) &&
              eventRules.Truces.Contains((632, 521, 954, 0, 0)) &&
              eventRules.Campaigns.Contains((597, 521, 32, 0, 0)) &&
              eventRules.Orders.Contains((598, 594, false, 197, 1)) && eventRules.Floors.Contains((660, 215, 7)),
            "The event rules parse whole: Guandu asks for Cao Cao in Xuchang and Yuan Shao in Ye and alive");
        var badProblems = new List<string>();
        var badRules =
            HistoricalEvents.Parse(
                """{"enthroners":[0],"holds":[{"event":619,"ruler":521,"cities":[15,99]},{"event":0,"ruler":521,"cities":[1]}],"rulers":[{"event":619,"rulers":[35,-1]}]}""", badProblems);
        Check(badProblems.Count == 4 && badRules.Holds.SequenceEqual([(619, 521, 15)]) &&
            badRules.Rulers.SequenceEqual([(619, 35)]) &&
              badRules.Enthroners.Count == 0, "A wrong event rule is told and left out, the rest applies");
        Check(!AiProfile.IsOn(extreme, item("historical")), "The historical AI is never turned on by a level");

        // The native side refuses the whole tab when one row is over its limits (native_options.inl).
        string empty = Path.Combine(Path.GetTempPath(), "s8-ai-rows-" + Guid.NewGuid().ToString("N"));
        var aiRows = AiProfile.Rows(empty);
        Directory.CreateDirectory(empty);
        string config = Path.Combine(empty, "S8RPK_cheat_config.json");
        File.WriteAllText(config, """
            {"ai_combat_honor_surrender":false,"ai_combat_honor_surrender":true,
             "ai_combat_player_exceptions":true,"ai_combat_rivalry_safety":true}
            """);
        Check(HidAi.Handles(empty, 2) && HidAi.Handles(empty, 4) && !HidAi.Handles(empty, 1),
            "중복 항목의 마지막 값과 여러 조건을 모두 반영");
        File.WriteAllText(config, """{"ai_combat_honor_surrender":false}""");
        Check(!HidAi.Handles(empty, 2), "다음 갱신 때 설정 변경 반영");

        string kept = Path.Combine(empty, "scripts", "ai_hid_choices.txt");
        Directory.CreateDirectory(Path.GetDirectoryName(kept)!);
        const string keptText = "shared=true\nai_combat_honor_surrender=true\n";
        File.WriteAllText(kept, keptText);
        HidAi.ApplySaved(empty, new Dictionary<string, string>(), shared: false);
        Check(File.ReadAllText(kept) == keptText &&
            File.ReadAllText(config) == """{"ai_combat_honor_surrender":false}""",
            "독립 실행에서는 통합치트 설정과 보관값을 유지");
        File.Delete(kept);
        Directory.Delete(Path.GetDirectoryName(kept)!);
        File.Delete(config);
        Directory.Delete(empty);
        Check(aiRows.Count <= 63 && aiRows.All(row => row.Label.Length < 64 && row.Description.Length + 120 < 1024 &&
                                                     row.Choices.Count <= 16 &&
                                                     row.Choices.All(choice => choice.Length < 32)),
            "Every AI row fits the options tab limits, with room for the refused note");

        return checks;
    }
}
