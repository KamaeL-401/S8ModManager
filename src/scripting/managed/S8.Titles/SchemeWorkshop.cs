namespace S8.Titles;

// 난세의 암류 1단계: 공방의 비책 연구·준비 작업과 재고.
// 게임을 직접 읽지 않는다. 호출하는 쪽이 도시·장수 값을 WorkContext 로 넘기고,
// 모든 함수는 바뀐 새 상태를 돌려준다. 저장은 SchemeState 하나를 통째로 쓴다.

public enum SchemeWorkKind { Research, Prepare }

public readonly record struct SchemeCost(int Gold, int ActionPoints, int Months);

public sealed record SchemeDefinition(
    string Id, string Name, string Description, SchemeCost Research, SchemeCost Prepare, int StockLimit);

public sealed record SchemeJob(
    int Id, byte Force, ushort City, ushort Officer, SchemeWorkKind Kind, string Scheme, int MonthsLeft,
    bool Paused = false);

// Known·Stock 의 키는 세력 번호 문자열과 "세력:비책" 이다(저장 JSON 의 사전 키가 문자열이어야 함).
public sealed record SchemeState(
    int NextJobId,
    IReadOnlyList<SchemeJob> Jobs,
    IReadOnlyDictionary<string, string[]> Known,
    IReadOnlyDictionary<string, int> Stock,
    string? LastMonth)
{
    public static SchemeState Empty { get; } =
        new(1, [], new Dictionary<string, string[]>(), new Dictionary<string, int>(), null);
}

// StockBonus: 세력 기법(비책비축)이 더하는 비책 재고 상한.
public readonly record struct WorkContext(
    byte Force, ushort City, ushort Officer, bool HasAuthority, long CityTechnology, long CityGold,
    int OfficerActionPoints, int StockBonus = 0);

// 월이 바뀔 때 작업마다 호출하는 쪽이 판정해 넘긴다.
public enum SchemeJobStatus { Active, Paused, Cancelled }

public sealed record SchemeMonthResult(SchemeState State, IReadOnlyList<SchemeJob> Completed,
    IReadOnlyList<SchemeJob> Cancelled);

public static class SchemeWorkshop
{
    // 수치는 rules.json(PungunRules)에서 읽는다.
    public static long RequiredTechnology => PungunRules.Current.Research.RequiredTechnology;
    public static int JobsPerForce => PungunRules.Current.Workshop.JobsPerForce;
    // 재고를 만드는(공방 준비 작업이나 준비 연구가 있는) 도시는 세력마다 이만큼까지다.
    public static int MaxProducingCities => PungunRules.Current.Workshop.MaxProducingCities;

    // 재고를 만드는 도시: 공방의 준비 작업과 고급 연구의 준비 목표가 있는 도시.
    public static IReadOnlySet<ushort> ProducingCities(SchemeState state, IEnumerable<ResearchProject> projects,
        byte force) =>
        state.Jobs.Where(job => job.Force == force && job.Kind == SchemeWorkKind.Prepare).Select(job => job.City)
            .Concat(projects.Where(project => project.Force == force && project.Prepare)
                .Select(project => project.City))
            .ToHashSet();

    // 이 도시에서 새로 재고를 만들 수 없으면 그 이유. 이미 만들고 있는 도시는 늘 된다.
    // reserved 는 플레이어 세력에서 주인공이 있는 도시다: 그 도시 한 자리는 늘 비워 두고, 나머지 도시는
    // MaxProducingCities - 1 곳까지다.
    public static string? CheckProducingCity(IReadOnlySet<ushort> producing, ushort city, ushort? reserved = null)
    {
        if (producing.Contains(city) || city == reserved)
            return null;

        int others = producing.Count(each => each != reserved);
        int limit = reserved is null ? MaxProducingCities : MaxProducingCities - 1;
        if (others < limit)
            return null;

        return reserved is null
            ? $"재고를 만드는 도시는 세력마다 {MaxProducingCities}곳까지입니다."
            : $"재고를 만드는 도시는 주인공이 있는 도시 말고 {limit}곳까지입니다.";
    }

    public static bool Knows(SchemeState state, byte force, string scheme) =>
        state.Known.TryGetValue(force.ToString(), out var known) && known.Contains(scheme);

    public static int StockOf(SchemeState state, byte force, string scheme) =>
        state.Stock.GetValueOrDefault(StockKey(force, scheme));

    // 연구를 마친 비책을 「아는 비책」에 넣는다. 이미 알면 그대로 돌려준다.
    public static SchemeState Learn(SchemeState state, byte force, string scheme)
    {
        if (Knows(state, force, scheme))
            return state;

        var known = state.Known.ToDictionary(pair => pair.Key, pair => pair.Value);
        known[force.ToString()] = [.. known.GetValueOrDefault(force.ToString()) ?? [], scheme];
        return state with { Known = known };
    }

    // 준비를 마친 비책의 재고를 하나 늘린다. 상한에 닿아 있으면 그대로 돌려준다.
    public static SchemeState AddStock(SchemeState state, byte force, string scheme, int limit)
    {
        int stock = StockOf(state, force, scheme);
        if (stock >= limit)
            return state;

        var stocks = state.Stock.ToDictionary(pair => pair.Key, pair => pair.Value);
        stocks[StockKey(force, scheme)] = stock + 1;
        return state with { Stock = stocks };
    }

    // 보유량에 준비 중인 예약량을 더한 값. 재고 상한은 이 값으로 잰다.
    public static int ReservedStock(SchemeState state, byte force, string scheme) =>
        StockOf(state, force, scheme) + state.Jobs.Count(job =>
            job.Force == force && job.Scheme == scheme && job.Kind == SchemeWorkKind.Prepare);

    // 시작할 수 없으면 그 이유를, 할 수 있으면 null 을 돌려준다. producing 은 재고를 만드는 도시(ProducingCities)다.
    // 없으면 공방 작업만으로 센다.
    public static string? Check(SchemeState state, SchemeDefinition scheme, SchemeWorkKind kind, WorkContext context,
        IReadOnlySet<ushort>? producing = null)
    {
        if (!context.HasAuthority)
            return "군주나 이 도시의 태수만 지시할 수 있습니다.";
        if (context.CityTechnology < RequiredTechnology)
            return $"도시 기술이 {RequiredTechnology} 이상이어야 합니다.";
        if (state.Jobs.Any(job => job.Officer == context.Officer))
            return "이미 다른 작업을 맡고 있습니다.";
        if (state.Jobs.Any(job => job.City == context.City))
            return "이 도시의 공방은 이미 작업 중입니다.";
        if (state.Jobs.Count(job => job.Force == context.Force) >= JobsPerForce)
            return $"세력 전체에서 작업은 {JobsPerForce}개까지만 할 수 있습니다.";

        if (kind == SchemeWorkKind.Research)
        {
            if (Knows(state, context.Force, scheme.Id))
                return "이미 연구를 마쳤습니다.";
            if (state.Jobs.Any(job => job.Force == context.Force && job.Scheme == scheme.Id &&
                                      job.Kind == SchemeWorkKind.Research))
                return "이미 연구 중입니다.";
        }
        else
        {
            if (!Knows(state, context.Force, scheme.Id))
                return "먼저 연구를 마쳐야 합니다.";

            int limit = scheme.StockLimit + context.StockBonus;
            if (ReservedStock(state, context.Force, scheme.Id) >= limit)
                return $"재고는 준비 중인 것까지 {limit}개까지만 둘 수 있습니다.";
            if (CheckProducingCity(producing ?? ProducingCities(state, [], context.Force), context.City) is { } full)
                return full;
        }

        var cost = CostOf(scheme, kind);
        if (context.CityGold < cost.Gold)
            return "도시 금이 부족합니다.";
        if (context.OfficerActionPoints < cost.ActionPoints)
            return "행동력이 부족합니다.";

        return null;
    }

    public static SchemeCost CostOf(SchemeDefinition scheme, SchemeWorkKind kind) =>
        kind == SchemeWorkKind.Research ? scheme.Research : scheme.Prepare;

    // Check 가 null 일 때만 부른다. 비용 지불은 호출하는 쪽이 이 상태를 저장하기 전에 한다.
    public static SchemeState Start(SchemeState state, SchemeDefinition scheme, SchemeWorkKind kind,
        WorkContext context)
    {
        if (Check(state, scheme, kind, context) is { } reason)
            throw new InvalidOperationException(reason);
        var job = new SchemeJob(state.NextJobId, context.Force, context.City, context.Officer, kind, scheme.Id,
            CostOf(scheme, kind).Months);
        return state with { NextJobId = state.NextJobId + 1, Jobs = [.. state.Jobs, job] };
    }

    // 한 달을 진행한다. 같은 달 키로 두 번 부르면 아무것도 바꾸지 않는다.
    public static SchemeMonthResult AdvanceMonth(SchemeState state, string monthKey,
        Func<SchemeJob, SchemeJobStatus> status)
    {
        if (state.LastMonth == monthKey)
            return new(state, [], []);

        var jobs = new List<SchemeJob>();
        var completed = new List<SchemeJob>();
        var cancelled = new List<SchemeJob>();
        var known = state.Known.ToDictionary(pair => pair.Key, pair => pair.Value);
        var stock = state.Stock.ToDictionary(pair => pair.Key, pair => pair.Value);

        foreach (var job in state.Jobs)
        {
            switch (status(job))
            {
                case SchemeJobStatus.Cancelled:
                    cancelled.Add(job);
                    continue;
                case SchemeJobStatus.Paused:
                    jobs.Add(job with { Paused = true });
                    continue;
            }

            var next = job with { MonthsLeft = job.MonthsLeft - 1, Paused = false };
            if (next.MonthsLeft > 0)
            {
                jobs.Add(next);
                continue;
            }

            completed.Add(next);
            string force = job.Force.ToString();
            if (job.Kind == SchemeWorkKind.Research)
                known[force] = [.. known.GetValueOrDefault(force) ?? [], job.Scheme];
            else
                stock[StockKey(job.Force, job.Scheme)] = stock.GetValueOrDefault(StockKey(job.Force, job.Scheme)) + 1;
        }

        return new(state with { Jobs = jobs, Known = known, Stock = stock, LastMonth = monthKey }, completed,
            cancelled);
    }

    private static string StockKey(byte force, string scheme) => $"{force}:{scheme}";
}
