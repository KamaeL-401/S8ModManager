namespace S8.Titles;

// 난세의 암류 2단계: AI 세력의 비책 연구·준비·사용 판단(기획서 v0.3 10장).
// AI 는 플레이어와 같은 검사·비용·재고·재사용 기간을 쓴다. 게임을 읽지 않고 후보와 형편을 받아 고르기만 한다.

// 이간을 쓸 수 있는지 검사한 후보: 발동 도시와, 그 도시에 이어진 대상 세력 도시들(Region). Reason 이 null 이면 쓸 수 있다.
// Hostility 는 발동 세력이 대상 세력을 얼마나 적대하는지(클수록 적대).
public sealed record AlienationCandidate(ushort LaunchCity, byte TargetForce, IReadOnlyList<RegionCity> Region,
    string? Reason, int Hostility = 0);

public sealed record PlannedWork(SchemeDefinition Scheme, SchemeWorkKind Kind, WorkContext Context);

// AI 세력의 형편. BorderTroops 는 다른 세력과 맞닿은 우리 도시의 병력 합, EnemyBorderTroops 는 이웃 세력 가운데
// 우리와 맞닿은 도시 병력이 가장 많은 세력의 그 합이다. HarmedBy 는 지금 우리에게 비책 효과를 걸어 둔 세력들.
public sealed record ForceOutlook(long Gold, long Grain, long Troops, int Cities, int Wounded, long BorderTroops,
    long EnemyBorderTroops, IReadOnlyCollection<byte> HarmedBy)
{
    // 금이 도시마다 이만큼에 못 미치면 금이 모자라다고 본다.
    public const int GoldPerCity = 2000;

    public bool Threatened => EnemyBorderTroops > BorderTroops;
    public bool AtWar => EnemyBorderTroops > 0;
    public bool GoldShort => Gold < (long)Cities * GoldPerCity;

    // 군량이 병력보다 적으면 한 해를 버티기 어렵다고 본다.
    public bool GrainShort => Grain < Troops;
}

// 이웃 적 세력 하나의 형편. TheirBorder 는 우리와 맞닿은 그 세력 도시의 병력, OurBorder 는 그 세력과 맞닿은
// 우리 도시의 병력. Stock 은 그 세력이 쌓아 둔 비책 재고의 합.
public sealed record TargetOutlook(byte Force, int Hostility, long TheirBorder, long OurBorder, int Wounded, int Stock);

// AI 가 이번 달에 쓸 수 있는 비책 하나(검사를 마친 것). Target 이 자기 세력이면 자기 세력용이다.
// RegionCities 는 효과가 미치는 도시 수, Officers 는 이간이 노리는 장수 수.
public sealed record SchemeOption(string Scheme, byte Target, ushort LaunchCity, int RegionCities = 0,
    int Officers = 0);

// AI 가 준비 연구를 맡길 수 있는 도시와 그 도시의 장수.
public sealed record PrepareCity(ushort City, IReadOnlyList<Researcher> Researchers);

public static class SchemeAi
{
    // 작업 비용의 이 배수 이상 금이 있는 도시만 쓴다. 식량·유지비·병력 지출을 먼저 남겨 두기 위함.
    public const int GoldReserveFactor = 2;

    // 봉인은 상대의 비책을 통째로 막아 자주 쓰이면 비책 자체가 죽는다. AI 는 봉인을 맨 나중에 연구하고,
    // 다른 비책을 쓸 수 없는 달에만, 그것도 세력마다 넉 달에 한 번 돌아오는 달에만 쓴다.
    public const int SealEveryMonths = 4;

    public static bool MaySeal(byte force, int month) => (month + force) % SealEveryMonths == 0;

    // 노리는 세력: 적대가 크고, 맞닿은 곳에서 우리가 힘이 앞서는 세력(쳐들어갈 상대). 없으면 null.
    public static byte? Focus(IEnumerable<TargetOutlook> targets) =>
        targets.OrderByDescending(target =>
                target.Hostility + 50 * target.OurBorder / Math.Max(1, target.OurBorder + target.TheirBorder))
            .ThenBy(target => target.Force).Select(target => (byte?)target.Force).FirstOrDefault();

    // 위협하는 세력: 맞닿은 곳의 병력이 우리보다 가장 많이 앞서는 세력. 앞서는 세력이 없으면 null.
    public static byte? Threat(IEnumerable<TargetOutlook> targets) =>
        targets.Where(target => target.TheirBorder > target.OurBorder)
            .OrderByDescending(target => target.TheirBorder - target.OurBorder).ThenBy(target => target.Force)
            .Select(target => (byte?)target.Force).FirstOrDefault();

    // 재고를 만들 순서의 점수. 형편에 맞는 비책이 앞선다. 봉인은 맨 나중.
    public static int PrepareScore(string scheme, ForceOutlook self) => scheme switch
    {
        SchemeOperations.Alienation => 70,
        SchemeEffects.Plunder => 65,
        SchemeEffects.Rabble => self.Threatened ? 80 : 55,
        SchemeEffects.Rally or SchemeEffects.Throng => self.AtWar ? 72 : 40,
        SchemeEffects.Cutoff => self.AtWar ? 60 : 35,
        SchemeEffects.Heal => self.AtWar ? 58 : 30,
        SchemeEffects.Poison => self.AtWar ? 50 : 30,
        SchemeEffects.Wealth => self.GoldShort ? 78 : 45,
        SchemeEffects.Granary => self.GrainShort ? 78 : 35,
        SchemeEffects.Chain or SchemeEffects.Artless => 42,
        SchemeOperations.InternalWatch => self.Threatened ? 62 : 48,
        SchemeEffects.SealGuard => 15,
        SchemeEffects.Seal => 10,
        _ => self.Threatened ? 45 : 25, // 나머지 방책
    };

    // 형편에 맞춘 재고 순서. 같은 점수면 받은 순서.
    public static IReadOnlyList<SchemeDefinition> PrepareOrder(IEnumerable<SchemeDefinition> schemes,
        ForceOutlook self) =>
        [.. schemes.Select((scheme, index) => (scheme, index))
            .OrderByDescending(pair => PrepareScore(pair.scheme.Id, self)).ThenBy(pair => pair.index)
            .Select(pair => pair.scheme)];

    // 이번 달 비책 하나의 쓸 값. 0 이면 쓰지 않는다. 노리는 세력(focus)·위협하는 세력(threat)에 쓰면 값이 오른다.
    // 자기를 해치는 세력의 봉인, 부상병이 쌓였을 때의 치유처럼 지금 써야 할 것이 앞선다.
    public static int UseScore(SchemeOption option, byte force, ForceOutlook self, TargetOutlook? target,
        byte? focus, byte? threat, int month, int woundedMinimum)
    {
        bool focused = target is not null && target.Force == focus;
        bool threatening = target is not null && target.Force == threat;
        int hostility = target?.Hostility ?? 0;

        return option.Scheme switch
        {
            SchemeEffects.Heal => self.Wounded >= woundedMinimum ? 80 + Math.Min(self.Wounded / 1000, 20) : 0,
            SchemeEffects.Wealth => self.GoldShort ? 60 : 0,
            SchemeEffects.Granary => self.GrainShort ? 65 : 0,
            SchemeEffects.Seal => target is null ? 0
                : self.HarmedBy.Contains(target.Force) ? 85
                : target.Stock >= 3 && MaySeal(force, month) ? 35 : 0,
            SchemeEffects.Poison => target is not null && target.Wounded >= woundedMinimum
                ? 55 + Math.Min(target.Wounded / 1000, 25) + (focused ? 10 : 0) : 0,
            SchemeEffects.Plunder => 30 + 5 * option.RegionCities + (focused ? 20 : 0) + hostility / 5,
            SchemeEffects.Rabble => threatening || focused ? (threatening ? 70 : 40) + hostility / 10 : 0,
            SchemeOperations.Alienation => 40 + 3 * option.Officers + (focused ? 20 : 0) + hostility / 10,
            _ => 0,
        };
    }

    // 가장 값이 큰 것(같으면 받은 순서). 값이 0 이면 아껴 둔다.
    public static SchemeOption? ChooseUse(IEnumerable<SchemeOption> options, Func<SchemeOption, int> score) =>
        options.Select((option, index) => (option, index, value: score(option))).Where(each => each.value > 0)
            .OrderByDescending(each => each.value).ThenBy(each => each.index)
            .Select(each => each.option).FirstOrDefault();

    // 전투 직전 비책의 기대값. 한 전투의 형편: Own 은 우리 병력(수비면 원군 도시 병력까지), Enemy 는 상대가 바로
    // 싣는 병력, EnemyRelief 는 상대가 이웃 도시에서 부를 수 있는 원군 병력(공격할 때만).
    public readonly record struct BattleOdds(long Own, long Enemy, long EnemyRelief = 0);

    // 비책을 건 뒤 이길 가능성이 이만큼(천분율) 넘게 오를 때만 쓴다. 이미 이기거나 질 것이 뻔한 싸움에는 아낀다.
    public const int BattleGainMinimum = 30;

    // 초안(2026-11-26): 연환(이동 절반)·무책(전법 횟수 -1)은 화면 전투에서 상대 힘을 이만큼 깎는 것으로 본다.
    public const int ChainEnemyPercent = 85, ArtlessEnemyPercent = 85;

    // 병력 비 r 에서 이길 가능성: 란체스터 제곱 법칙을 본떠 r² / (r² + 1).
    public static double WinChance(double own, double enemy)
    {
        if (own <= 0)
            return 0;
        if (enemy <= 0)
            return 1;

        double ratio = own / enemy;
        return ratio * ratio / (ratio * ratio + 1);
    }

    // 비책을 걸었을 때 이길 가능성이 오르는 양(천분율). 고무는 공격·방어가 함께 올라 주고받는 피해 비가 그 제곱만큼,
    // 용중은 부대 상한이 늘어 실을 수 있는 병력이 그 절반만큼 는다고 본다. 절도는 원군을 장수당 상한·부대 수로 묶는다.
    public static int BattleGain(string scheme, BattleOdds odds)
    {
        double own = odds.Own, enemy = odds.Enemy + odds.EnemyRelief;
        double before = WinChance(own, enemy);
        double rally = 1 + SchemeEffects.RallyPercent / 100.0;

        (double ownAfter, double enemyAfter) = scheme switch
        {
            SchemeEffects.Rally => (own * rally * rally, enemy),
            SchemeEffects.Throng => (own * (1 + SchemeEffects.ThrongPercent / 200.0), enemy),
            SchemeEffects.Chain => (own, enemy * ChainEnemyPercent / 100),
            SchemeEffects.Artless => (own, enemy * ArtlessEnemyPercent / 100),
            SchemeEffects.Cutoff => (own, odds.Enemy + Math.Min(odds.EnemyRelief,
                (long)SchemeEffects.CutoffReliefSoldiers * SchemeEffects.CutoffReliefUnits)),
            _ => (own, enemy),
        };

        return (int)Math.Round((WinChance(ownAfter, enemyAfter) - before) * 1000);
    }

    // 쓸 수 있는 전투 직전 비책 가운데 기대값이 가장 큰 것(같으면 받은 순서). BattleGainMinimum 에 못 미치면 null.
    public static string? ChooseBattleScheme(IEnumerable<string> usable, BattleOdds odds) =>
        usable.Select((scheme, index) => (scheme, index, gain: BattleGain(scheme, odds)))
            .Where(each => each.gain >= BattleGainMinimum)
            .OrderByDescending(each => each.gain).ThenBy(each => each.index)
            .Select(each => each.scheme).FirstOrDefault();

    // 준비 연구와 공방 준비 작업을 합친 예약 재고.
    public static int ReservedWithResearch(SchemeState state, IEnumerable<ResearchProject> projects, byte force,
        string scheme) =>
        SchemeWorkshop.ReservedStock(state, force, scheme) +
        projects.Count(project => project.Force == force && project.Prepare && project.Target == scheme);

    // 세력 전체의 비축 목표. targets에는 동맹·연합을 제외한 접경 세력만 들어온다.
    public static int StockGoal(string scheme, bool guard, ForceOutlook self, IReadOnlyList<TargetOutlook> targets,
        int woundedMinimum)
    {
        if (scheme == SchemeEffects.Wealth)
            return self.GoldShort ? 1 : 0;
        if (scheme == SchemeEffects.Granary)
            return self.GrainShort ? 1 : 0;
        if (scheme == SchemeEffects.Heal)
            return self.Wounded >= woundedMinimum ? 1 : 0;
        if (scheme == SchemeEffects.Poison)
            return targets.Any(target => target.Wounded >= woundedMinimum) ? 1 : 0;
        if (targets.Count == 0)
            return 0;
        if ((guard || SchemeEffects.BeforeBattle(scheme)) &&
            targets.Any(target => target.TheirBorder > target.OurBorder))
            return 2;

        return 1;
    }

    // 세력 안에서 한 목표는 한 도시만 배운다. 기법에 장수가 모두 몰리지 않도록 갈래마다 한 명씩 나눈다.
    public static ResearchState PlanLearning(ResearchState research, SchemeState schemes, byte force,
        IReadOnlyList<SchemeDefinition> order, IReadOnlyList<ushort> owned, IReadOnlyList<PrepareCity> cities,
        Func<SchemeDefinition, ResearchTrack> track)
    {
        bool Learning(ResearchProject p) => p.Force == force && !p.Prepare &&
            p.Track is ResearchTrack.Scheme or ResearchTrack.Guard;
        var projects = research.Projects.Where(p => !Learning(p)).ToList();
        var busy = projects.Where(p => p.Force != force || p.Track != ResearchTrack.Technique)
            .SelectMany(p => p.Officers).ToHashSet();
        busy.UnionWith(schemes.Jobs.Select(job => job.Officer));

        var taken = schemes.Jobs.Where(job => job.Force == force && job.Kind == SchemeWorkKind.Research)
            .Select(job => job.Scheme).ToHashSet();
        var unknown = order.Where(s => !SchemeWorkshop.Knows(schemes, force, s.Id)).ToArray();

        // 기술이 내려가거나 장수가 비면 점수만 남긴다. 도시를 잃거나 이미 배운 목표는 거둔다.
        foreach (var p in research.Projects.Where(Learning).OrderByDescending(p => p.Points))
            if (owned.Contains(p.City) && unknown.Any(s => s.Id == p.Target) && taken.Add(p.Target))
                projects.Add(p with { Officers = [] });

        foreach (var city in cities.OrderByDescending(c => c.Researchers.Sum(SchemeResearch.Contribution))
                     .ThenBy(c => c.City))
        {
            var officers = city.Researchers.Where(r => !busy.Contains(r.Officer))
                .OrderByDescending(SchemeResearch.Contribution).ThenBy(r => r.Officer).Select(r => r.Officer).ToArray();
            var slots = projects.FindAll(p => Learning(p) && p.City == city.City);

            foreach (var scheme in unknown)
            {
                if (slots.Count >= officers.Length || slots.Count == 2)
                    break;

                var kind = track(scheme);
                if (slots.Any(p => p.Track == kind) || !taken.Add(scheme.Id))
                    continue;

                var next = new ResearchProject(force, city.City, kind, scheme.Id,
                    SchemeResearch.Goal(scheme.Research.Months, owned.Count), 0, []);
                slots.Add(next);
                projects.Add(next);
            }

            if (slots.Count == 0)
                continue;

            if (projects.Find(p => p.Force == force && p.City == city.City && p.Track == ResearchTrack.Technique)
                is { } technique)
                slots.Add(technique);
            for (int i = 0; i < slots.Count; i++)
            {
                ushort[] assigned = [.. officers.Where((_, index) => index % slots.Count == i)
                    .Take(SchemeResearch.MaxResearchers)];
                projects[projects.IndexOf(slots[i])] = slots[i] with { Officers = assigned };
                busy.UnionWith(assigned);
            }
        }

        return research with { Projects = projects };
    }

    // AI 의 준비 연구를 달마다 다시 짠다. 이미 있는 준비 목표는 장수를 새로 맞추고(도시를 잃었거나 맡을 장수가
    // 없으면 거둔다), 재고를 만드는 도시가 MaxProducingCities 에 못 미치면 남는 도시에 order 순으로 재고가 빈
    // 비책의 준비를 맡긴다. 장수는 다른 연구·공방 작업을 맡지 않은 기여 큰 장수(정원만큼)다.
    public static ResearchState PlanPrepareResearch(ResearchState research, SchemeState schemes, byte force,
        IReadOnlyList<SchemeDefinition> order, IReadOnlyList<PrepareCity> cities, Func<SchemeDefinition, int> limit,
        Func<SchemeDefinition, int> goal, Func<SchemeDefinition, ResearchTrack> track)
    {
        var byCity = cities.ToDictionary(city => city.City);
        var jobOfficers = schemes.Jobs.Select(job => job.Officer).ToHashSet();
        bool Mine(ResearchProject project) =>
            project.Force == force && project.Prepare && project.Track != ResearchTrack.Technique;

        // 이미 비용을 치른 공방 작업을 먼저 세고, 남은 자리에는 가장 많이 진척된 준비 연구부터 남긴다.
        var limits = order.ToDictionary(scheme => scheme.Id, limit);
        var retained = research.Projects.Where(project => Mine(project) && byCity.ContainsKey(project.City) &&
                byCity[project.City].Researchers.Count > 0)
            .GroupBy(project => project.Target)
            .SelectMany(group => group.OrderByDescending(project => (double)project.Points / Math.Max(1, project.Goal))
                .ThenBy(project => project.City)
                .Take(limits.GetValueOrDefault(group.Key) - SchemeWorkshop.ReservedStock(schemes, force, group.Key)))
            .ToHashSet();
        var projects = research.Projects.Where(project => !Mine(project) || retained.Contains(project)).ToList();

        ushort[] Pick(ushort city, ResearchProject self)
        {
            var busy = projects.Where(project => project != self).SelectMany(project => project.Officers).ToHashSet();
            return [.. byCity[city].Researchers
                .Where(each => !busy.Contains(each.Officer) && !jobOfficers.Contains(each.Officer))
                .OrderByDescending(SchemeResearch.Contribution).ThenBy(each => each.Officer)
                .Take(SchemeResearch.MaxResearchers).Select(each => each.Officer)];
        }

        for (int i = 0; i < projects.Count; i++)
            if (Mine(projects[i]))
                projects[i] = projects[i] with { Officers = Pick(projects[i].City, projects[i]) };

        projects.RemoveAll(project => Mine(project) && project.Officers.Length == 0);

        foreach (var city in cities.OrderByDescending(city => city.Researchers.Sum(SchemeResearch.Contribution))
                     .ThenBy(city => city.City))
        {
            var producing = SchemeWorkshop.ProducingCities(schemes, projects, force);
            if (producing.Contains(city.City))
                continue;
            if (SchemeWorkshop.CheckProducingCity(producing, city.City) is not null)
                break;

            var scheme = order.FirstOrDefault(each => SchemeWorkshop.Knows(schemes, force, each.Id) &&
                ReservedWithResearch(schemes, projects, force, each.Id) < limits[each.Id] &&
                SchemeResearch.Find(new ResearchState(projects), force, city.City, track(each)) is null);
            if (scheme is null)
                break;

            var made = new ResearchProject(force, city.City, track(scheme), scheme.Id, goal(scheme), 0, [], true);
            projects.Add(made);
            var officers = Pick(city.City, made);
            projects.Remove(made);
            if (officers.Length > 0)
                projects.Add(made with { Officers = officers });
        }

        return projects.Count == research.Projects.Count &&
            projects.Zip(research.Projects).All(pair => Same(pair.First, pair.Second))
            ? research
            : research with { Projects = projects };
    }

    private static bool Same(ResearchProject a, ResearchProject b) =>
        a.Force == b.Force && a.City == b.City && a.Track == b.Track && a.Target == b.Target && a.Goal == b.Goal &&
        a.Points == b.Points && a.Prepare == b.Prepare && a.Officers.SequenceEqual(b.Officers);

    // schemes 순서가 우선순위다. 앞 비책부터 연구, 그다음 준비를 본다. 한 번에 작업 하나만 고른다.
    // 같은 조건이면 금이 많은 도시, 그다음 도시 번호가 작은 곳.
    // producing 은 재고를 만드는 도시(SchemeWorkshop.ProducingCities)다. reserved 는 준비 연구까지 친 예약 재고로,
    // 아는데 예약까지 바닥난 비책의 준비가 맨 먼저다(배워 놓고 못 쓰는 일이 없게).
    public static PlannedWork? PlanWork(SchemeState state, IReadOnlyList<SchemeDefinition> schemes,
        IReadOnlyList<WorkContext> cities, IReadOnlySet<ushort>? producing = null, Func<string, int>? reserved = null,
        Func<SchemeDefinition, int>? stockGoal = null)
    {
        if (cities.Count == 0)
            return null;

        byte force = cities[0].Force;
        int Reserved(string id) => reserved?.Invoke(id) ?? SchemeWorkshop.ReservedStock(state, force, id);

        PlannedWork? Try(SchemeDefinition scheme, SchemeWorkKind kind)
        {
            if (kind == SchemeWorkKind.Prepare &&
                Reserved(scheme.Id) >= (stockGoal?.Invoke(scheme) ??
                    Math.Min(1, scheme.StockLimit + cities[0].StockBonus)))
                return null;
            var cost = SchemeWorkshop.CostOf(scheme, kind);
            return cities
                .Where(context => context.CityGold >= (long)cost.Gold * GoldReserveFactor &&
                                  SchemeWorkshop.Check(state, scheme, kind, context, producing) is null)
                .OrderByDescending(context => context.CityGold).ThenBy(context => context.City)
                .Select(context => new PlannedWork(scheme, kind, context)).FirstOrDefault();
        }

        foreach (var scheme in schemes.Where(scheme =>
            SchemeWorkshop.Knows(state, force, scheme.Id) && Reserved(scheme.Id) == 0))
            if (Try(scheme, SchemeWorkKind.Prepare) is { } empty)
                return empty;
        foreach (var scheme in schemes)
            foreach (var kind in new[] { SchemeWorkKind.Research, SchemeWorkKind.Prepare })
                if (Try(scheme, kind) is { } plan)
                    return plan;
        return null;
    }
}
