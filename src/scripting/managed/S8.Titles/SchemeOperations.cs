namespace S8.Titles;

// 난세의 암류 2단계: 이간(비책) 실행과 내부 단속(방책) 대응(기획서 v0.3, 12PK식 사용 시점 확률 대응).
// SchemeWorkshop 처럼 게임을 직접 읽지 않는다. 호출하는 쪽이 도시권과 장수 목록을 넘기고,
// 모든 함수는 새 상태를 돌려준다. 재고는 SchemeState.Stock 을 함께 쓴다.

// 권역 안 도시 하나. Officers 는 대상 세력의 군주 아닌 현역 장수, DefenderIntelligence 는 태수 지력(없으면 70).
public sealed record RegionCity(ushort City, IReadOnlyList<ushort> Officers, int DefenderIntelligence);

// LastUse 키: 세력 번호 문자열(세력의 마지막 비책 사용 달), "세력:비책"(그 비책의 마지막 사용 달),
// "ask:세력"(그 세력 플레이어에게 대응 창을 마지막으로 띄운 달).
public sealed record SchemeOpsState(IReadOnlyDictionary<string, int> LastUse)
{
    public static SchemeOpsState Empty { get; } = new(new Dictionary<string, int>());
}

public sealed record AlienationAttempt(ushort City, ushort Officer, int Chance, bool Success);

// 대응: 방어 측이 내부 단속을 썼는지와 그 판정. Countered 면 이간 전체가 무효다.
public sealed record LoyaltyLossSource(byte? Force, int Points);

public sealed record CounterOutcome(int Chance, bool Countered);

public sealed record AlienationResult(SchemeState Schemes, SchemeOpsState Ops,
    IReadOnlyList<AlienationAttempt> Attempts,
    CounterOutcome? Counter);

public static class SchemeOperations
{
    public const string Alienation = "alienation";
    public const string InternalWatch = "internal-watch";
    // 발동은 평정의 명령 하나다: 전략P 하나.
    public const int UseStrategyPoints = 1;
    public static int ReuseMonths => PungunRules.Current.Schemes.ReuseMonths;
    public const int OfficersPerCity = 2;
    public const int OfficersPerRegion = 6;
    public static int LoyaltyLoss => PungunRules.Current.Schemes.LoyaltyLoss;
    public const int DefaultDefenderIntelligence = 70;

    public static int LoyaltyRecoveryMonths => PungunRules.Current.Schemes.LoyaltyRecoveryMonths;

    public static int MonthIndex(int year, int month) => year * 12 + month - 1;

    // 회복 달(월 번호가 간격으로 나눠떨어지는 달)이면 모든 감점을 1씩 줄인 새 표를 돌려준다. 0 이 된 장수도 0 으로 남겨
    // 부르는 쪽이 게임 칸을 0 으로 되돌릴 수 있게 한다. 회복 달이 아니면 같은 표를 그대로 돌려준다.
    public static IReadOnlyDictionary<ushort, int> RecoverPenalties(IReadOnlyDictionary<ushort, int> penalties,
        int month, int interval) =>
        month % interval != 0
            ? penalties
            : penalties.ToDictionary(pair => pair.Key, pair => Math.Max(0, pair.Value - 1));

    // Each recovered point retires the oldest outstanding loss first. Older
    // saves only contain the total, so an unattributed balance stays explicit.
    public static List<LoyaltyLossSource> OutstandingLosses(IReadOnlyList<LoyaltyLossSource>? sources, int total)
    {
        var remaining = new List<LoyaltyLossSource>();
        for (int i = (sources?.Count ?? 0) - 1; i >= 0 && total > 0; --i)
        {
            var entry = sources![i];
            int points = Math.Clamp(entry.Points, 0, total);
            if (points > 0)
                remaining.Add(entry with { Points = points });
            total -= points;
        }

        if (total > 0)
            remaining.Add(new(null, total));
        remaining.Reverse();
        return remaining;
    }

    public static int Chance(int executorIntelligence, int defenderIntelligence) =>
        Math.Clamp(65 + executorIntelligence - defenderIntelligence, 35, 90);

    public static int CounterChance(int defenderIntelligence, int executorIntelligence) =>
        Math.Clamp(50 + defenderIntelligence - executorIntelligence, 20, 80);

    // 방어 세력이 대응할 수 있는가(연구했고 재고가 있음).
    public static bool CanCounter(SchemeState schemes, byte force) =>
        SchemeWorkshop.Knows(schemes, force, InternalWatch)
        && SchemeWorkshop.StockOf(schemes, force, InternalWatch) > 0;

    // 이번 달 이 세력 플레이어에게 대응 창을 아직 안 띄웠으면 true. 띄우면 MarkAsked 로 남긴다.
    public static bool MayAsk(SchemeOpsState ops, byte force, int month) =>
        !ops.LastUse.TryGetValue($"ask:{force}", out int asked) || asked != month;

    public static SchemeOpsState MarkAsked(SchemeOpsState ops, byte force, int month) =>
        ops with { LastUse = new Dictionary<string, int>(ops.LastUse) { [$"ask:{force}"] = month } };

    // 대상 장수: 도시마다 앞에서 2명, 권역 합계 6명. 목록 순서는 호출하는 쪽이 고정한다.
    public static IReadOnlyList<(RegionCity City, ushort Officer)> Targets(IReadOnlyList<RegionCity> region) =>
        region.SelectMany(city => city.Officers.Take(OfficersPerCity).Select(officer => (city, officer)))
            .Take(OfficersPerRegion).ToList();

    public static string? CheckAlienation(SchemeState schemes, SchemeOpsState ops, byte force, bool hasAuthority,
        int strategyPoints, byte targetForce, IReadOnlyList<RegionCity> region, int month)
    {
        if (!hasAuthority)
            return "군주나 태수가 아니면 특권이 있어야 합니다.";
        if (targetForce == force)
            return "자기 세력에는 쓸 수 없습니다.";
        if (SchemeEffects.IsSealed(ops, force, month))
            return "봉인당해 비책을 쓸 수 없습니다.";
        if (!SchemeWorkshop.Knows(schemes, force, Alienation))
            return "먼저 이간 연구를 마쳐야 합니다.";
        if (SchemeWorkshop.StockOf(schemes, force, Alienation) < 1)
            return "준비된 이간이 없습니다.";
        if (strategyPoints < UseStrategyPoints)
            return "전략 포인트가 부족합니다.";
        if (ops.LastUse.TryGetValue(force.ToString(), out int used) && used == month)
            return "이번 달에는 이미 비책을 썼습니다.";
        if (ops.LastUse.TryGetValue($"{force}:{Alienation}", out int last) && month - last < ReuseMonths)
            return $"이간은 {ReuseMonths}개월마다 한 번 쓸 수 있습니다.";
        if (region.Count < 1)
            return "이 도시와 이어진 적 도시가 없습니다.";
        if (Targets(region).Count < 2)
            return "권역에 대상 장수가 둘 이상 있어야 합니다.";

        return null;
    }

    // CheckAlienation 이 null 일 때만 부른다. 비용(재고 1)은 결과와 관계없이 치른다.
    // counter 가 true 면 방어 세력이 내부 단속 재고 1을 쓰고 확률로 막는다. 막으면 이간 전체가 무효.
    public static AlienationResult ResolveAlienation(SchemeState schemes, SchemeOpsState ops, byte force,
        int executorIntelligence, byte targetForce, IReadOnlyList<RegionCity> region, int month, int seed,
        bool counter, int counterIntelligence)
    {
        var random = new Random(seed);
        var stock = schemes.Stock.ToDictionary(pair => pair.Key, pair => pair.Value);
        stock[$"{force}:{Alienation}"] -= 1;

        CounterOutcome? outcome = null;
        if (counter && CanCounter(schemes, targetForce))
        {
            stock[$"{targetForce}:{InternalWatch}"] -= 1;
            int chance = CounterChance(counterIntelligence, executorIntelligence);
            outcome = new CounterOutcome(chance, random.Next(100) < chance);
        }

        var attempts = outcome is { Countered: true }
            ? []
            : Targets(region).Select(target =>
            {
                int chance = Chance(executorIntelligence, target.City.DefenderIntelligence);
                return new AlienationAttempt(target.City.City, target.Officer, chance, random.Next(100) < chance);
            }).ToList();

        var lastUse = ops.LastUse.ToDictionary(pair => pair.Key, pair => pair.Value);
        lastUse[force.ToString()] = month;
        lastUse[$"{force}:{Alienation}"] = month;

        return new(schemes with { Stock = stock }, new SchemeOpsState(lastUse), attempts, outcome);
    }
}
