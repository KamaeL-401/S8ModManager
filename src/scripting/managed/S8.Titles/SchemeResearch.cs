namespace S8.Titles;

// 난세의 암류: 임무지원 「고급 연구」 탭의 연구 규칙.
// 태수가 갈래마다 목표를 지정하고, 달마다 지원한 장수의 지력만큼 점수가 쌓여 목표치에 닿으면 끝난다.
// 정원(2명)은 다른 장수에게만 적용한다. 플레이어는 정원과 따로 언제나 지원할 수 있다.
// 지원은 임무지원 화면이 열리는 분기 단위다. 분기 동안 유지되고 다음 임무지원 때 비운다.
// 게임을 직접 읽지 않는다. 모든 함수는 바뀐 새 상태를 돌려준다.

// 갈래 번호는 카드 번호이고 저장 자료에 남는다: 뒤에만 붙인다. 연구(Scheme·Guard)는 모르는 비책·방책을 배우고,
// 준비(SchemeStock·GuardStock)는 아는 것의 재고를 하나 만든다.
public enum ResearchTrack { Scheme, Guard, Technique, SchemeStock, GuardStock }

public static class ResearchTracks
{
    public static bool IsStock(this ResearchTrack track) =>
        track is ResearchTrack.SchemeStock or ResearchTrack.GuardStock;

    // 준비 갈래가 만드는 것의 연구 갈래(비책준비 → 비책연구). 기법 보정·후보 목록은 이것으로 본다.
    public static ResearchTrack Base(this ResearchTrack track) => track switch
    {
        ResearchTrack.SchemeStock => ResearchTrack.Scheme,
        ResearchTrack.GuardStock => ResearchTrack.Guard,
        _ => track,
    };

    public static ResearchTrack Stock(this ResearchTrack track) => track switch
    {
        ResearchTrack.Scheme => ResearchTrack.SchemeStock,
        ResearchTrack.Guard => ResearchTrack.GuardStock,
        _ => track,
    };

    // 준비 갈래가 생기기 전의 저장: 비책·방책 연구 갈래의 준비 목표를 준비 갈래로 옮긴다.
    public static ResearchState Migrated(ResearchState state) =>
        state.Projects.Any(project =>
            project.Prepare && !project.Track.IsStock() && project.Track != ResearchTrack.Technique)
            ? state with { Projects = [.. state.Projects.Select(project =>
                project.Prepare && project.Track != ResearchTrack.Technique
                ? project with { Track = project.Track.Stock() } : project)] }
            : state;
}

// Goal 은 목표를 지정한 순간의 세력 크기로 굳는다. Officers 는 이번 분기에 지원한 장수다.
// Prepare 면 이미 아는 비책의 재고를 하나 만드는 일이고, 아니면 모르는 비책을 배우는 연구다.
public sealed record ResearchProject(
    byte Force, ushort City, ResearchTrack Track, string Target, int Goal, int Points, ushort[] Officers,
    bool Prepare = false);

// 목표를 고를 때 보는 비책 하나의 형편.
public readonly record struct ResearchCandidate(string Scheme, bool Known, int Stock, int StockLimit);

// Period 는 지원을 마지막으로 받은 임무지원의 때(연*12+월)다.
// Lineage 는 세력의 계통 표식(technique-start.json)이다. 같은 세력의 군주가 바뀌어도 이어진다. 없으면 창업 세력이다.
// Mandate 는 한실부흥으로 쌓는 세력 명분(0~100)이다. Founding 은 창업 세력이 고른 고유 기법(기법 키)이다.
public sealed record TechniqueStock(int Points = 0, int Books = 0, string[]? Opened = null, string? Lineage = null,
    int Mandate = 0, string? Founding = null);

public sealed record ResearchState(IReadOnlyList<ResearchProject> Projects, int Period = 0)
{
    public Dictionary<byte, TechniqueStock> Techniques { get; init; } = [];
    // 시나리오 시작 기법을 넣을지 이미 살펴본 판인가(technique-start.json).
    public bool StartChecked { get; init; }
    // 계통 표식을 이미 채운 판인가(계통 도입 전의 저장에 한 번 채운다).
    public bool LineageChecked { get; init; }
    public static ResearchState Empty { get; } = new([]);
}

public readonly record struct Researcher(ushort Officer, int Intelligence, bool Inventor);


public sealed record ResearchMonthResult(ResearchState State, IReadOnlyList<ResearchProject> Completed);

public static class SchemeResearch
{
    public const int BookPoints = 1000;

    // lineage: 고유 기법이면 그 계통. 다른 계통 세력은 열 수 없다(계통이 없는 세력은 창업 세력 계통).
    // rivals: 함께 열 수 없는 고유 기법(창업 세력의 다른 후보). 하나라도 열었으면 열지 않는다.
    public static ResearchState UnlockTechnique(ResearchState state, byte force, string key,
        IReadOnlyList<string> prerequisites, string? lineage = null, IReadOnlyCollection<string>? rivals = null)
    {
        if (!state.Techniques.TryGetValue(force, out var stock) || stock.Books == 0 ||
            (lineage is not null && TechniqueBalance.LineageOf(stock) != lineage))
            return state;

        var opened = stock.Opened ?? [];
        if (opened.Contains(key) || prerequisites.Any(required => !opened.Contains(required)) ||
            rivals?.Any(opened.Contains) == true)
            return state;

        return state with { Techniques = new(state.Techniques)
        {
            [force] = stock with { Books = stock.Books - 1, Opened = [.. opened, key] },
        } };
    }

    internal static ResearchState CreditTechnique(ResearchState state, byte force, int gain)
    {
        var stock = state.Techniques.GetValueOrDefault(force) ?? new TechniqueStock();
        int total = stock.Points + gain;
        int points = total % BookPoints;

        return state with
        {
            Techniques = new(state.Techniques) { [force] =
                stock with { Points = points, Books = stock.Books + total / BookPoints } },
            Projects = [.. state.Projects.Select(p => p.Track == ResearchTrack.Technique && p.Force == force
                ? p with { Points = points } : p)],
        };
    }

    // 초안(2026-11-24): 지력 80 두 명이 한 달에 쌓는 점수를 예전 「1개월」로 본다.
    public static int PointsPerMonth => PungunRules.Current.Research.PointsPerMonth;
    public static int MaxResearchers => PungunRules.Current.Research.MaxResearchers;
    public const int MonthsPerPeriod = 3;
    // 초안(2026-11-24): 주인공은 공방에서 직접 실행한다. 세 번 실행이 다른 장수의 한 달 기여와 같다.
    public const int ExecutionsPerMonth = 3;
    public static int InventorBonusPercent => PungunRules.Current.Research.InventorBonusPercent;
    // 약소 보정: 도시가 적은 세력은 목표치가 낮다.
    public const int SmallForceCities = 2, MiddleForceCities = 5;

    // percent: 목표치 가감(한실부흥의 비책 준비 점수 감소 등, 음수면 줄인다).
    public static int Goal(int months, int cityCount, int percent = 0)
    {
        int goal = months * PointsPerMonth;
        goal = cityCount <= SmallForceCities ? goal / 2 : cityCount <= MiddleForceCities ? goal * 3 / 4 : goal;
        return goal * (100 + percent) / 100;
    }

    public static int Contribution(Researcher researcher) =>
        researcher.Inventor ? researcher.Intelligence * (100 + InventorBonusPercent) / 100 : researcher.Intelligence;

    public static ResearchProject? Find(ResearchState state, byte force, ushort city, ResearchTrack track) =>
        state.Projects.FirstOrDefault(project =>
            project.Force == force && project.City == city && project.Track == track);

    // 초안(2026-11-24, 태수의 목표 지정 화면이 생기기 전의 순서): 아는데 재고가 없는 비책의 준비가 먼저다(배워
    // 놓고 못 쓰는 일이 없게). 다음은 모르는 비책의 연구, 마지막이 재고를 상한까지 채우는 준비다. 없으면 null.
    public static (string Scheme, bool Prepare)? NextTarget(IReadOnlyList<ResearchCandidate> schemes)
    {
        if (schemes.FirstOrDefault(each => each.Known && each.Stock == 0) is { Scheme: { } empty })
            return (empty, true);
        if (schemes.FirstOrDefault(each => !each.Known) is { Scheme: { } unknown })
            return (unknown, false);
        return schemes.FirstOrDefault(each => each.Known && each.Stock < each.StockLimit) is { Scheme: { } low }
            ? (low, true)
            : null;
    }

    // 태수가 고를 수 있는 목표: 모르는 비책의 연구와, 아는데 재고가 상한에 못 미친 비책의 준비. 목록 순서 그대로다.
    public static IReadOnlyList<(string Scheme, bool Prepare)> Choices(IReadOnlyList<ResearchCandidate> schemes) =>
        [.. schemes.Where(each => !each.Known || each.Stock < each.StockLimit)
            .Select(each => (each.Scheme, each.Known))];

    // 태수가 목표를 바꾼다. 지원한 장수는 그대로 남고 점수는 0 에서 다시 쌓인다. kept(화면을 열 때의 연구)가 같은
    // 목표이면 되돌아온 것이므로 그 점수와 목표치를 되살린다.
    public static ResearchState Retarget(ResearchState state, byte force, ushort city, ResearchTrack track,
        string target, int months, int cityCount, bool prepare, ResearchProject? kept = null, int goalPercent = 0)
    {
        var current = Find(state, force, city, track);
        if (current?.Target == target && current.Prepare == prepare)
            return state;

        bool back = kept is not null && kept.Target == target && kept.Prepare == prepare;
        ResearchProject next = new(force, city, track, target, back ? kept!.Goal : Goal(months, cityCount, goalPercent),
            back ? kept!.Points : 0, current?.Officers ?? [], prepare);
        return state with { Projects = [.. state.Projects.Where(project => project != current), next] };
    }

    // target 이 null 이면 그 갈래의 연구를 비운다. 같은 목표를 다시 지정하면 아무것도 바꾸지 않는다.
    public static ResearchState SetTarget(ResearchState state, byte force, ushort city, ResearchTrack track,
        string? target, int months, int cityCount, bool prepare = false, int goalPercent = 0)
    {
        var current = Find(state, force, city, track);
        if (current?.Target == target && (target is null || current!.Prepare == prepare))
            return state;

        var others = state.Projects.Where(project => project != current);
        return target is null
            ? state with { Projects = [.. others] }
            : state with { Projects = [.. others,
                new(force, city, track, target, Goal(months, cityCount, goalPercent), 0, [], prepare)] };
    }

    public static int Execution(Researcher researcher) => Contribution(researcher) / ExecutionsPerMonth;

    // 초안(2026-11-24): 한 번 실행이 임무실적에 더하는 값. 지력 80 이면 8, 분기 목표(30)는 네 번이면 찬다.
    public static int ExecutionRecord(Researcher researcher) => Math.Max(1, Execution(researcher) / 3);

    // 초안(2026-11-24): 주인공이 아닌 연구자가 한 달에 얻는 임무실적. 연구하는 도시는 기술이 상한이라 게임이 주는
    // 실적이 0 이므로 풍운이 채운다. 지력 80 이면 10, 석 달이면 분기 목표(30)가 찬다.
    public static int MonthlyRecord(Researcher researcher) => Math.Max(1, Contribution(researcher) / 8);

    public static ResearchProject? ProjectOf(ResearchState state, ushort officer) =>
        state.Projects.FirstOrDefault(project => project.Officers.Contains(officer));

    // 초안(2026-11-24): 연계가 터지면 한 번 실행 점수의 절반이 더 붙는다.
    public static int LinkBonus(Researcher researcher) => Execution(researcher) / 2;

    // 연구에 지원한 장수가 공방에서 한 번 실행했다. 지원한 연구가 없으면 같은 상태를 돌려준다.
    // boost 는 세력·갈래마다 기법이 더하는 백분율이다(없으면 0).
    public static ResearchState Execute(ResearchState state, Researcher researcher, bool linked = false,
        Func<byte, ResearchTrack, int>? boost = null)
    {
        if (ProjectOf(state, researcher.Officer) is not { } project)
            return state;

        int gain = Boosted(Execution(researcher) + (linked ? LinkBonus(researcher) : 0), project, boost);
        if (project.Track == ResearchTrack.Technique)
            return CreditTechnique(state, project.Force, gain);

        return state with { Projects = [.. state.Projects.Select(each =>
            each == project ? each with { Points = each.Points + gain } : each)] };
    }

    public static bool IsResearcher(ResearchState state, ushort officer) =>
        state.Projects.Any(project => project.Officers.Contains(officer));

    // 지원할 수 없으면 그 이유를, 할 수 있으면 null 을 돌려준다. player 는 정원에 세지 않는 플레이어 장수다.
    public static string? CheckApply(ResearchState state, byte force, ushort city, ResearchTrack track, ushort officer,
        long cityTechnology, ushort? player = null)
    {
        if (cityTechnology < SchemeWorkshop.RequiredTechnology)
            return $"도시 기술이 {SchemeWorkshop.RequiredTechnology} 이상이어야 합니다.";
        if (Find(state, force, city, track) is not { } project)
            return "연구 목표가 정해지지 않았습니다.";
        if (IsResearcher(state, officer))
            return "이미 연구에 지원했습니다.";
        if (officer != player && project.Officers.Count(each => each != player) >= MaxResearchers)
            return $"연구는 {MaxResearchers}명까지만 맡을 수 있습니다.";

        return null;
    }

    // CheckApply 가 null 일 때만 부른다.
    public static ResearchState Apply(ResearchState state, byte force, ushort city, ResearchTrack track, ushort officer)
    {
        var project = Find(state, force, city, track) ?? throw new InvalidOperationException("연구 목표가 없습니다.");
        return state with
        {
            Projects = [.. state.Projects.Select(each =>
                each == project ? each with { Officers = [.. each.Officers, officer] } : each)],
        };
    }

    // 장수가 낸 지원을 거둔다. 지원한 적이 없으면 같은 상태를 돌려준다.
    public static ResearchState Withdraw(ResearchState state, ushort officer) =>
        !IsResearcher(state, officer)
            ? state
            : state with
            {
                Projects = [.. state.Projects.Select(project =>
                    project with { Officers = [.. project.Officers.Where(each => each != officer)] })],
            };

    // 새 임무지원이 열렸으면 지난 분기의 지원을 비운다. 같은 때에 다시 부르면 같은 상태를 돌려준다.
    public static ResearchState StartPeriod(ResearchState state, int period) =>
        state.Period == period
            ? state
            : state with { Projects = [.. state.Projects.Select(project => project with { Officers = [] })],
                Period = period };

    // 한 달 뒤의 점수.
    public static int Forecast(ResearchProject project, IEnumerable<Researcher> researchers) =>
        project.Points + researchers.Sum(Contribution);

    // 분기 끝의 점수(카드의 달성예측).
    public static int PeriodForecast(ResearchProject project, IEnumerable<Researcher> researchers) =>
        project.Points + MonthsPerPeriod * researchers.Sum(Contribution);

    // 한 달을 진행한다. 지원한 장수의 기여를 더한다. 지원은 그대로 둔다. lookup 이 null 을 주는 장수는 기여하지 않는다.
    // facility 는 연구하는 도시의 시설 가산(%, 구주의 번영 연구 공방·계략부)이다. 기법 가산과 합쳐 한 번 곱한다.
    public static ResearchMonthResult Advance(ResearchState state, Func<ushort, Researcher?> lookup,
        Func<byte, ResearchTrack, int>? boost = null, Func<ushort, ResearchTrack, int>? facility = null)
    {
        foreach (var group in state.Projects.Where(p => p.Track == ResearchTrack.Technique).GroupBy(p => p.Force))
            state = CreditTechnique(state, group.Key, Boosted(group.SelectMany(p => p.Officers)
                .Select(lookup).OfType<Researcher>().Sum(Contribution), group.First(), boost));
        var advanced =
            state.Projects.Select(project => project.Track == ResearchTrack.Technique ? project : project with
        {
            Points = project.Points + Boosted(project.Officers.Select(lookup).OfType<Researcher>().Sum(Contribution),
                project, boost, facility),
        }).ToList();
        return new(state with { Projects = [.. advanced.Where(project => project.Points < project.Goal)] },
            [.. advanced.Where(project => project.Points >= project.Goal)]);
    }

    private static int Boosted(int gain, ResearchProject project, Func<byte, ResearchTrack, int>? boost,
        Func<ushort, ResearchTrack, int>? facility = null) =>
        boost is null && facility is null
            ? gain
            : gain * (100 + (boost?.Invoke(project.Force, project.Track) ?? 0) +
                      (facility?.Invoke(project.City, project.Track) ?? 0)) / 100;

    // AI 세력의 기법 연구를 달마다 다시 짠다. 세력마다 한 도시(city)에서만 연구하고, 그 도시 장수 가운데 다른 연구를
    // 맡지 않은 기여 큰 장수(정원만큼)가 지원한다. 장수가 옮기거나 죽어도 다음 달에 바로 맞춰진다.
    // city 가 null 이면(연구할 도시가 없으면) 그 세력의 기법 연구를 거둔다.
    // 기법 연구는 세력마다 이 수의 도시까지 한다(점수는 세력에 함께 쌓인다).
    public static int MaxTechniqueCities => PungunRules.Current.Research.MaxTechniqueCities;

    // AI 기법 연구: 앞선 도시부터 MaxTechniqueCities 곳까지, 도시마다 기여가 큰 장수 둘(다른 연구를 맡은 장수는 뺀다).
    public static ResearchState AutoTechnique(ResearchState state, byte force,
        IReadOnlyList<(ushort City, IReadOnlyList<Researcher> Candidates)> cities)
    {
        var others = state.Projects.Where(project =>
            !(project.Force == force && project.Track == ResearchTrack.Technique))
            .ToList();
        if (cities.Count == 0)
            return others.Count == state.Projects.Count ? state : state with { Projects = others };

        var busy = others.SelectMany(project => project.Officers).ToHashSet();
        int points = state.Techniques.GetValueOrDefault(force)?.Points ?? 0;

        foreach (var (city, candidates) in cities.Take(MaxTechniqueCities))
        {
            ushort[] officers = [.. candidates.Where(candidate => !busy.Contains(candidate.Officer))
                .OrderByDescending(Contribution).ThenBy(candidate => candidate.Officer)
                .Take(MaxResearchers).Select(candidate => candidate.Officer)];
            busy.UnionWith(officers);
            others.Add(new(force, city, ResearchTrack.Technique, "기법 개방서", BookPoints, points, officers));
        }

        return state with { Projects = others };
    }
}
