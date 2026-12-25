using System.Text.Json;
using S8.Titles;

// 난세의 암류 1단계: 공방 연구·준비 규칙, 월 진행, 저장 왕복.
internal static class SchemeWorkshopChecks
{
    private static readonly SchemeDefinition Scheme = new("test", "시험 비책", "",
        new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2);

    private static WorkContext Context(byte force = 1, ushort city = 10, ushort officer = 100) =>
        new(force, city, officer, true, 2000, 10000, 100);

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static SchemeState Months(SchemeState state, int count, int from = 0)
    {
        for (int i = 0; i < count; ++i)
            state = SchemeWorkshop.AdvanceMonth(state, $"m{from + i}", _ => SchemeJobStatus.Active).State;
        return state;
    }

    public static int Run()
    {
        int checks = 0;
        var empty = SchemeState.Empty;

        // 시작 조건
        Expect(SchemeWorkshop.Check(empty, Scheme, SchemeWorkKind.Research,
            Context() with { HasAuthority = false }) is not null,
            "권한 없이 연구를 시작할 수 있습니다.");
        Expect(SchemeWorkshop.Check(empty, Scheme, SchemeWorkKind.Research,
            Context() with { CityTechnology = 1999 }) is not null,
            "기술 1999에서 연구를 시작할 수 있습니다.");
        Expect(SchemeWorkshop.Check(empty, Scheme, SchemeWorkKind.Research, Context()) is null,
            "기술 2000에서 연구를 시작할 수 없습니다.");
        Expect(SchemeWorkshop.Check(empty, Scheme, SchemeWorkKind.Research,
            Context() with { CityGold = 2399 }) is not null,
            "금이 모자라도 연구를 시작할 수 있습니다.");
        Expect(SchemeWorkshop.Check(empty, Scheme, SchemeWorkKind.Prepare, Context()) is not null,
            "연구 없이 준비를 시작할 수 있습니다.");
        checks += 5;

        // 자리 제한: 장수 하나·도시 하나·세력 둘
        var one = SchemeWorkshop.Start(empty, Scheme, SchemeWorkKind.Research, Context());
        Expect(SchemeWorkshop.Check(one, Scheme, SchemeWorkKind.Research, Context(city: 11)) is not null,
            "한 장수가 두 작업을 맡을 수 있습니다.");
        Expect(SchemeWorkshop.Check(one, Scheme, SchemeWorkKind.Research, Context(officer: 101)) is not null,
            "한 도시에서 두 작업을 할 수 있습니다.");
        Expect(SchemeWorkshop.Check(one, Scheme, SchemeWorkKind.Research, Context(city: 11, officer: 101)) is not null,
            "같은 비책을 두 번 연구할 수 있습니다.");

        var other = new SchemeDefinition("other", "다른 비책", "", Scheme.Research, Scheme.Prepare, 2);
        var two = SchemeWorkshop.Start(one, other, SchemeWorkKind.Research, Context(city: 11, officer: 101));
        Expect(SchemeWorkshop.Check(two, new SchemeDefinition("third", "", "", Scheme.Research, Scheme.Prepare, 2),
                SchemeWorkKind.Research, Context(city: 12, officer: 102)) is not null,
            "세력 작업이 두 개를 넘을 수 있습니다.");
        Expect(SchemeWorkshop.Check(two, Scheme, SchemeWorkKind.Research,
            Context(force: 2, city: 12, officer: 102)) is null,
            "다른 세력이 같은 비책을 연구할 수 없습니다.");
        checks += 5;

        // 월 진행: 3개월 뒤 완료, 같은 달 두 번은 한 번만
        var after2 = Months(one, 2);
        Expect(!SchemeWorkshop.Knows(after2, 1, "test") && after2.Jobs.Single().MonthsLeft == 1,
            "2개월 만에 연구가 끝났습니다.");
        var repeat = SchemeWorkshop.AdvanceMonth(after2, "m1", _ => SchemeJobStatus.Active).State;
        Expect(repeat.Jobs.Single().MonthsLeft == 1, "같은 달을 두 번 진행했습니다.");

        var done = SchemeWorkshop.AdvanceMonth(after2, "m2", _ => SchemeJobStatus.Active);
        Expect(SchemeWorkshop.Knows(done.State, 1, "test") && done.State.Jobs.Count == 0 && done.Completed.Count == 1,
            "3개월 뒤 연구가 끝나지 않았습니다.");
        checks += 3;

        // 멈춤과 취소
        var paused = SchemeWorkshop.AdvanceMonth(one, "p0", _ => SchemeJobStatus.Paused).State;
        Expect(paused.Jobs.Single() is { MonthsLeft: 3, Paused: true }, "멈춘 작업이 진행됐습니다.");
        var cancelled = SchemeWorkshop.AdvanceMonth(one, "c0", _ => SchemeJobStatus.Cancelled);
        Expect(cancelled.State.Jobs.Count == 0 && cancelled.Cancelled.Count == 1 &&
            !SchemeWorkshop.Knows(cancelled.State, 1, "test"),
            "도시를 잃은 작업이 남거나 완료됐습니다.");
        checks += 2;

        // 준비와 재고 상한(예약 포함)
        var known = done.State;
        var prep1 = SchemeWorkshop.Start(known, Scheme, SchemeWorkKind.Prepare, Context());
        var prep2 = SchemeWorkshop.Start(prep1, Scheme, SchemeWorkKind.Prepare, Context(city: 11, officer: 101));
        Expect(SchemeWorkshop.ReservedStock(prep2, 1, "test") == 2, "준비 중 예약량이 재고에 잡히지 않습니다.");

        var stocked = Months(prep2, 1, 10);
        Expect(SchemeWorkshop.StockOf(stocked, 1, "test") == 2 && stocked.Jobs.Count == 0,
            "준비가 끝나도 재고가 2가 아닙니다.");
        Expect(SchemeWorkshop.Check(stocked, Scheme, SchemeWorkKind.Prepare, Context()) is not null,
            "재고 상한을 넘겨 준비할 수 있습니다.");
        checks += 3;

        // 저장 왕복
        string json = JsonSerializer.Serialize(prep1);
        var loaded = JsonSerializer.Deserialize<SchemeState>(json)!;
        Expect(loaded.NextJobId == prep1.NextJobId && loaded.Jobs.SequenceEqual(prep1.Jobs) &&
               SchemeWorkshop.Knows(loaded, 1, "test") && loaded.LastMonth == prep1.LastMonth,
            "저장 뒤 불러온 상태가 다릅니다.");
        checks += 1;

        return checks;
    }
}
