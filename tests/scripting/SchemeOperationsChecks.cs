using System.Text.Json;
using S8.Titles;

// 난세의 암류 2단계: 이간 사용 조건, 대상 고르기, 내부 단속의 사용 시점 확률 대응.
internal static class SchemeOperationsChecks
{
    private const byte Us = 1, Them = 2;
    private const int Month = 2400;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static SchemeState Ready(int alienation = 2, int watch = 2) => SchemeState.Empty with
    {
        Known = new Dictionary<string, string[]>
        {
            [Us.ToString()] = [SchemeOperations.Alienation],
            [Them.ToString()] = [SchemeOperations.InternalWatch],
        },
        Stock = new Dictionary<string, int>
        {
            [$"{Us}:{SchemeOperations.Alienation}"] = alienation,
            [$"{Them}:{SchemeOperations.InternalWatch}"] = watch,
        },
    };

    private static readonly RegionCity[] Region =
    [
        new(20, [201, 202, 203], 50),
        new(21, [211, 212], 50),
        new(22, [221, 222, 223, 224], 50),
        new(23, [231, 232], 50),
    ];

    private static string? Check(SchemeState schemes, SchemeOpsState ops, IReadOnlyList<RegionCity>? region = null,
        int month = Month, int strategyPoints = 100, bool authority = true) =>
        SchemeOperations.CheckAlienation(schemes, ops, Us, authority, strategyPoints, Them, region ?? Region, month);

    public static int Run()
    {
        int checks = 0;
        var empty = SchemeOpsState.Empty;
        var ready = Ready();

        // 감점 회복: 간격으로 나눠떨어지는 달에만 1씩, 0 아래로는 안 내려간다.
        var penalties = new Dictionary<ushort, int> { [201] = 3, [202] = 1, [203] = 0 };
        Expect(ReferenceEquals(SchemeOperations.RecoverPenalties(penalties, 2401, 3), penalties),
            "회복 달이 아닌데 감점이 바뀝니다.");
        var recovered = SchemeOperations.RecoverPenalties(penalties, 2400, 3);
        Expect(recovered[201] == 2 && recovered[202] == 0 && recovered[203] == 0, "감점이 1씩 풀리지 않습니다.");
        Expect(penalties[201] == 3, "감점 회복이 원래 표를 바꿉니다.");
        checks += 3;

        // 사용 조건
        Expect(Check(ready, empty) is null, "조건을 갖췄는데 이간을 쓸 수 없습니다.");
        Expect(Check(ready, empty, authority: false) is not null, "권한 없이 이간을 쓸 수 있습니다.");
        Expect(Check(Ready(alienation: 0), empty) is not null, "재고 없이 이간을 쓸 수 있습니다.");
        Expect(Check(ready, empty, strategyPoints: 0) is not null, "전략 포인트 없이 이간을 쓸 수 있습니다.");
        Expect(Check(ready, empty, region: [Region[0]]) is null, "도시 하나뿐인 권역에 이간을 쓸 수 없습니다.");
        Expect(Check(ready, empty, region: []) is not null, "이어진 적 도시 없이 이간을 쓸 수 있습니다.");
        Expect(Check(ready, empty, region: [new(20, [201], 50), new(21, [], 50)]) is not null,
            "대상 장수 한 명에게 이간을 쓸 수 있습니다.");
        Expect(SchemeOperations.CheckAlienation(ready, empty, Us, true, 100, Us, Region, Month) is not null,
            "자기 세력에 이간을 쓸 수 있습니다.");
        checks += 8;

        // 대상: 도시마다 2명, 합계 6명
        var targets = SchemeOperations.Targets(Region);
        Expect(targets.Count == 6 && targets.Count(t => t.City.City == 20) == 2 && targets.All(t => t.City.City != 23),
            "대상이 도시당 2명·합계 6명으로 잘리지 않았습니다.");
        Expect(SchemeOperations.Chance(100, 50) == 90 && SchemeOperations.Chance(10, 90) == 35 &&
               SchemeOperations.Chance(70, 70) == 65, "성공률 범위가 35~90이 아닙니다.");
        checks += 2;

        // 실행: 재고 1 소모, 같은 씨앗이면 같은 결과, 달·재사용 제한
        var first = SchemeOperations.ResolveAlienation(ready, empty, Us, 100, Them, Region, Month, 7, false, 0);
        var again = SchemeOperations.ResolveAlienation(ready, empty, Us, 100, Them, Region, Month, 7, false, 0);
        Expect(SchemeWorkshop.StockOf(first.Schemes, Us, SchemeOperations.Alienation) == 1,
            "이간 재고가 1 줄지 않았습니다.");
        Expect(first.Attempts.SequenceEqual(again.Attempts), "같은 씨앗인데 결과가 다릅니다.");
        Expect(Check(first.Schemes, first.Ops) is not null, "같은 달에 비책을 두 번 쓸 수 있습니다.");
        Expect(Check(first.Schemes, first.Ops, month: Month + 2) is not null, "2개월 뒤에 이간을 다시 쓸 수 있습니다.");
        Expect(Check(first.Schemes, first.Ops, month: Month + 3) is null, "3개월 뒤에도 이간을 쓸 수 없습니다.");
        Expect(first.Counter is null && first.Attempts.Count == 6, "대응하지 않았는데 대응 결과가 있습니다.");
        checks += 6;

        // 내부 단속: 재고가 있을 때만 대응, 대응하면 성공·실패와 관계없이 1 소모
        Expect(SchemeOperations.CounterChance(100, 0) == 80 && SchemeOperations.CounterChance(0, 100) == 20 &&
               SchemeOperations.CounterChance(70, 70) == 50, "대응 성공률 범위가 20~80이 아닙니다.");
        int Seed(bool countered) => Enumerable.Range(0, 1000).First(s =>
            SchemeOperations.ResolveAlienation(ready, empty, Us, 70, Them, Region, Month, s, true,
                70).Counter!.Countered == countered);
        var blocked =
            SchemeOperations.ResolveAlienation(ready, empty, Us, 70, Them, Region, Month, Seed(true), true, 70);
        var pierced =
            SchemeOperations.ResolveAlienation(ready, empty, Us, 70, Them, Region, Month, Seed(false), true, 70);
        Expect(blocked.Attempts.Count == 0, "막힌 이간이 장수에게 적용됐습니다.");
        Expect(pierced.Attempts.Count == 6, "뚫린 이간이 적용되지 않았습니다.");
        Expect(SchemeWorkshop.StockOf(blocked.Schemes, Them, SchemeOperations.InternalWatch) == 1 &&
               SchemeWorkshop.StockOf(pierced.Schemes, Them, SchemeOperations.InternalWatch) == 1,
            "대응한 단속이 성공·실패와 관계없이 소모되지 않았습니다.");
        Expect(SchemeWorkshop.StockOf(blocked.Schemes, Us, SchemeOperations.Alienation) == 1,
            "막혀도 이간 재고는 써야 합니다.");

        var noStock =
            SchemeOperations.ResolveAlienation(Ready(watch: 0), empty, Us, 70, Them, Region, Month, 1, true, 70);
        Expect(noStock.Counter is null, "재고 없이 대응했습니다.");
        checks += 6;

        // 대응 창은 한 달에 한 번만 묻는다
        var asked = SchemeOperations.MarkAsked(empty, Them, Month);
        Expect(SchemeOperations.MayAsk(empty, Them, Month) && !SchemeOperations.MayAsk(asked, Them, Month) &&
               SchemeOperations.MayAsk(asked, Them, Month + 1), "대응 창 한 달 한 번 규칙이 틀립니다.");
        checks += 1;

        // 저장 왕복
        var loaded = JsonSerializer.Deserialize<SchemeOpsState>(JsonSerializer.Serialize(first.Ops))!;
        Expect(loaded.LastUse.Count == 2 && loaded.LastUse[Us.ToString()] == Month, "저장 뒤 불러온 상태가 다릅니다.");
        checks += 1;

        return checks;
    }
}
