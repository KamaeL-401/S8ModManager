using S8.Titles;

// 풍운 규칙 수치(rules.json): 배포 파일은 예전 상수와 같고, 틀린 값은 거절한다.
internal static class RulesChecks
{
    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static void Rejects(string json, string message)
    {
        try
        {
            PungunRules.Parse(json, "시험");
        }
        catch (InvalidDataException)
        {
            return;
        }

        throw new InvalidOperationException(message);
    }

    public static int Run()
    {
        var shipped =
            PungunRules.Parse(File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "rules.json")), "rules.json");
        Expect(shipped.CouncilEventPercent == 20, "평정 사건 기본 확률");
        const string previous = """{"research":{},"workshop":{},"schemes":{}}""";
        Expect(PungunRules.Parse(previous, "이전 설정").CouncilEventPercent == 20, "이전 설정 기본값");

        foreach (int rate in new[] { 5, 10, 15, 20, 25, 30, 0, 7, 35 })
        {
            string json = previous[..^1] + ",\"councilEventPercent\":" + rate + "}";
            if (rate is 0 or 7 or 35) Rejects(json, "잘못된 평정 사건 확률");
            else Expect(PungunRules.Parse(json, "평정").CouncilEventPercent == rate, "평정 사건 확률 반영");
        }

        Expect(shipped == PungunRules.Default ||
               (shipped.Research == PungunRules.Default.Research && shipped.Workshop == PungunRules.Default.Workshop &&
                shipped.Schemes == PungunRules.Default.Schemes),
            "배포 rules.json 이 기본 수치와 다릅니다.");
        Expect(SchemeWorkshop.RequiredTechnology == 2000 && SchemeResearch.MaxResearchers == 2 &&
               SchemeEffects.ChainPercent == 50, "기본 규칙이 예전 상수와 다릅니다.");

        var lowered = shipped with { Research = shipped.Research with { RequiredTechnology = 1500 } };
        PungunRules.Current = lowered;

        try
        {
            Expect(SchemeWorkshop.RequiredTechnology == 1500 &&
                   SchemeResearch.CheckApply(ResearchState.Empty, 1, 1, ResearchTrack.Scheme, 1, 1500) !=
                   "도시 기술이 1500 이상이어야 합니다.", "바꾼 연구 기술 조건이 쓰이지 않습니다.");
            Expect(WorkPlan.TechnologyTarget == 1500, "임무 배정의 기술 목표가 연구 기술 조건을 따르지 않습니다.");
            Expect(SchemeResearch.CheckApply(ResearchState.Empty, 1, 1, ResearchTrack.Scheme, 1, 1499) ==
                   "도시 기술이 1500 이상이어야 합니다.", "연구 기술 조건 미만이 거절되지 않습니다.");
        }
        finally
        {
            PungunRules.Current = PungunRules.Default;
        }

        Rejects("""{"research":{},"workshop":{}}""", "schemes 가 없는 규칙을 받았습니다.");
        Rejects("""{"research":{"maxResearchers":0},"workshop":{},"schemes":{}}""", "연구 인원 0 을 받았습니다.");
        Rejects("""{"research":{},"workshop":{},"schemes":{"chainPercent":120}}""", "100 넘는 비율을 받았습니다.");
        Rejects("""{"research":{"unknown":1},"workshop":{},"schemes":{}}""", "모르는 항목을 받았습니다.");
        Rejects("""{"research":{"requiredTechnology":2500},"workshop":{},"schemes":{}}""",
            "도시 기술 상한 2000 을 넘는 연구 기술 조건을 받았습니다.");

        return 19;
    }
}
