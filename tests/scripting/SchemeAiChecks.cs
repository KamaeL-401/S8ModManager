using S8.Titles;

// 난세의 암류 2단계: AI 의 비책 작업 고르기와 이간 대상 고르기.
internal static class SchemeAiChecks
{
    private const byte Force = 3;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static readonly SchemeDefinition Watch = new(SchemeOperations.InternalWatch, "내부 단속", "",
        new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2);
    private static readonly SchemeDefinition Alienation = new(SchemeOperations.Alienation, "이간", "",
        new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2);
    private static readonly SchemeDefinition[] Order = [Watch, Alienation];

    private static WorkContext City(ushort city, long gold, ushort officer = 0, long technology = 2000) =>
        new(Force, city, officer == 0 ? (ushort)(city + 100) : officer, true, technology, gold, 100);

    private static SchemeState Known(params string[] schemes) => SchemeState.Empty with
    {
        Known = new Dictionary<string, string[]> { [Force.ToString()] = schemes },
    };

    public static int Run()
    {
        int checks = 0;

        // 우선순위: 내부 단속 연구 → 준비 → 이간 연구 → 준비
        var first = SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 5000)]);
        Expect(first is { Kind: SchemeWorkKind.Research } && first.Scheme == Watch, "처음에 내부 단속 연구를 고르지 않았습니다.");
        var prepare = SchemeAi.PlanWork(Known(SchemeOperations.InternalWatch), Order, [City(10, 5000)]);
        Expect(prepare is { Kind: SchemeWorkKind.Prepare } && prepare.Scheme == Watch, "연구 뒤 내부 단속 준비를 고르지 않았습니다.");
        var full = Known(SchemeOperations.InternalWatch) with
        {
            Stock = new Dictionary<string, int> { [$"{Force}:{SchemeOperations.InternalWatch}"] = 2 },
        };
        var next = SchemeAi.PlanWork(full, Order, [City(10, 5000)]);
        Expect(next is { Kind: SchemeWorkKind.Research } && next.Scheme == Alienation, "단속 재고가 차면 이간 연구로 넘어가지 않았습니다.");
        checks += 3;

        // 금 여유: 비용의 2배 미만이면 건너뛰고, 여러 도시면 금이 많은 곳
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 2399)]) is null, "금이 비용의 2배 미만인데 작업했습니다.");
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 2400)]) is not null, "금이 비용의 2배인데 작업하지 않았습니다.");
        var richer = SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 3000), City(11, 9000), City(12, 9000)]);
        Expect(richer?.Context.City == 11, "금이 많은 도시(같으면 번호가 작은 곳)를 고르지 않았습니다.");
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 9000, technology: 1999)]) is null,
            "기술이 모자란 도시에서 작업했습니다.");
        checks += 4;

        // 이간 대상: 쓸 수 있는 것 중 대상이 많은 권역, 같으면 번호가 작은 곳
        RegionCity Region(ushort city, int officers) =>
            new(city, Enumerable.Range(0, officers).Select(i => (ushort)(city * 10 + i)).ToArray(), 50);
        AlienationCandidate[] candidates =
        [
            new(30, 2, [Region(30, 2), Region(31, 1)], null),
            new(20, 2, [Region(20, 2), Region(21, 2)], null),
            new(25, 2, [Region(25, 2), Region(26, 2)], null),
            new(10, 2, [Region(10, 2), Region(11, 2), Region(12, 2)], "이번 달에는 이미 비책을 썼습니다."),
        ];
        Expect(SchemeAi.ChooseAlienation(candidates)?.LaunchCity == 20, "대상이 많고 번호가 작은 권역을 고르지 않았습니다.");
        Expect(SchemeAi.ChooseAlienation([candidates[3]]) is null, "쓸 수 없는 후보를 골랐습니다.");
        Expect(SchemeAi.ChooseAlienation([.. candidates, new(40, 3, [Region(41, 2)], null, Hostility: 5)])?.TargetForce == 3,
            "더 적대하는 세력을 먼저 고르지 않았습니다.");
        checks += 3;

        return checks;
    }
}
