using S8.Scripting;

namespace S8.Titles;

// AI 세력의 비책 판단에 넘길 형편을 지도에서 읽는다. 판단 규칙은 SchemeAi 에 있다.
public sealed partial class TitleMod
{
    private ForceOutlook OutlookOf(byte force, IReadOnlyList<ushort> cities, List<TargetOutlook>? targets = null)
    {
        long gold = 0, grain = 0, troops = 0, border = 0;
        foreach (ushort city in cities)
        {
            var handle = World.City(city);
            gold += handle.Gold;
            grain += handle.Grain;
            troops += handle.Troops;
            if (handle.AdjacentCityIds.Any(next => CityForce(next) is { } owner && owner != force))
                border += handle.Troops;
        }

        long enemy = (targets ?? TargetsOf(force, cities)).Select(target => target.TheirBorder).DefaultIfEmpty(0).Max();
        byte[] harmed = [.. activeEffects.Where(effect => effect.Target == force && effect.Force != force)
            .Select(effect => effect.Force).Distinct()];
        return new(gold, grain, troops, cities.Count, WoundedOf(force), border, enemy, harmed);
    }

    // 우리 도시와 길로 이어진 다른 세력들의 형편.
    private List<TargetOutlook> TargetsOf(byte force, IReadOnlyList<ushort> cities, bool enemiesOnly = false)
    {
        var schemes = LoadSchemes();
        var targets = new List<TargetOutlook>();

        foreach (byte other in NeighbourForces(force, cities))
        {
            var ours = cities.Where(city =>
                World.City(city).AdjacentCityIds.Any(next => CityForce(next) == other)).ToList();
            var theirs = ours.SelectMany(city => World.City(city).AdjacentCityIds)
                .Where(next => CityForce(next) == other).Distinct().ToList();
            if (enemiesOnly && World.City(ours[0]).AlliedWith(theirs[0]))
                continue;

            targets.Add(new TargetOutlook(other, HostilityToward(ours[0], force, other),
                theirs.Sum(city => World.City(city).Troops), ours.Sum(city => World.City(city).Troops),
                WoundedOf(other),
                Schemes.Sum(scheme => SchemeWorkshop.StockOf(schemes, other, scheme.Id))));
        }

        return targets;
    }

    private (IReadOnlyList<SchemeDefinition> Order, Dictionary<string, int> Goals) AiSupplyPlan(byte force,
        IReadOnlyList<ushort> cities)
    {
        var targets = TargetsOf(force, cities, enemiesOnly: true);
        var outlook = OutlookOf(force, cities, targets);
        int bonus = SchemeStockBonus(force), woundedMinimum = AiWoundedMinimum;
        var goals = Schemes.ToDictionary(scheme => scheme.Id, scheme => Math.Min(scheme.StockLimit + bonus,
            SchemeAi.StockGoal(scheme.Id, IsGuard(scheme), outlook, targets, woundedMinimum)));

        return (SchemeAi.PrepareOrder(Schemes, outlook), goals);
    }

    // 풍운의 기술 기준을 충족한 도시에서 비책·방책을 배우고 재고를 만든다.
    private ResearchState WithAiSchemeResearch(ResearchState state,
        Dictionary<(byte Force, ushort City), List<Researcher>> researchers)
    {
        byte? player = PlayerForce();
        var schemes = LoadSchemes();
        var forces = Enumerable.Range(1, World.MaxCityId).Select(id => CityForce((ushort)id)).OfType<byte>()
            .Concat(state.Projects.Where(project => project.Track != ResearchTrack.Technique)
                .Select(project => project.Force))
            .Where(force => force != player).Distinct().Order().ToList();

        foreach (byte force in forces)
        {
            var cities = CitiesOf(force);
            int count = cities.Count;
            var (order, goals) = AiSupplyPlan(force, cities);
            PrepareCity[] places =
                [.. cities.Where(city => World.City(city).Technology >= SchemeWorkshop.RequiredTechnology)
                .Select(city => new PrepareCity(city, researchers.GetValueOrDefault((force, city)) ?? []))];
            state = SchemeAi.PlanLearning(state, schemes, force, order, cities, places,
                scheme => IsGuard(scheme) ? ResearchTrack.Guard : ResearchTrack.Scheme);

            var before = state;
            state = SchemeAi.PlanPrepareResearch(state, schemes, force, order, places,
                scheme => goals[scheme.Id],
                scheme => SchemeResearch.Goal(scheme.Prepare.Months, count, PrepareGoalPercent(before, force, true)),
                scheme => IsGuard(scheme) ? ResearchTrack.GuardStock : ResearchTrack.SchemeStock);
        }

        return state;
    }

    // 동맹·연합 세력에는 비책을 쓰지 않는다. 출발 도시의 주인과 대상 세력의 첫 도시로 판정한다.
    private bool AlliedWithForce(ushort launchCity, byte target) =>
        CitiesOf(target).FirstOrDefault() is > 0 and var theirs && World.City(launchCity).AlliedWith(theirs);

    // 이번 달 AI 가 쓸 비책(이간·기간 비책)을 형편으로 골라 쓴다. 썼으면 true.
    private bool UseAiPurposeful(byte force)
    {
        var cities = CitiesOf(force);
        if (cities.Select(city => CityAffiliationOf(city).LordId).OfType<ushort>()
            .FirstOrDefault() is not (> 0 and var lord) ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } lordCity)
            return false;

        var context = new WorkContext(force, lordCity, lord, true, 0, 0, World.Officer(lord).ActionPoints);
        var schemes = LoadSchemes();
        int month = SchemeMonth();
        var targets = TargetsOf(force, cities, enemiesOnly: true);
        var self = OutlookOf(force, cities, targets);
        byte? focus = SchemeAi.Focus(targets);
        byte? threat = SchemeAi.Threat(targets);

        var options = new List<SchemeOption>();
        var alienations = new Dictionary<SchemeOption, AlienationCandidate>();
        if (SchemeWorkshop.StockOf(schemes, force, SchemeOperations.Alienation) >= 1)
            foreach (var candidate in AlienationCandidates(context, cities, OfficersByForce())
                .Where(each => each.Reason is null &&
                         !AlliedWithForce(each.LaunchCity, each.TargetForce)))
            {
                var option = new SchemeOption(SchemeOperations.Alienation, candidate.TargetForce, candidate.LaunchCity,
                    candidate.Region.Count, SchemeOperations.Targets(candidate.Region).Count);
                options.Add(option);
                alienations[option] = candidate;
            }

        foreach (var scheme in SchemeEffects.All.Where(scheme => !SchemeEffects.BeforeBattle(scheme.Id) &&
                                                                  SchemeWorkshop.StockOf(schemes, force,
                                                                      scheme.Id) >= 1))
        {
            if (scheme.Target == TimedTarget.Self)
            {
                if (CheckTimed(context, scheme, force, cities) is null)
                    options.Add(new SchemeOption(scheme.Id, force, lordCity, cities.Count));
                continue;
            }

            foreach (ushort launch in cities.Order())
                foreach (byte target in World.City(launch).AdjacentCityIds.Select(CityForce).OfType<byte>()
                             .Where(target => target != force && !AlliedWithForce(launch, target)).Distinct())
                {
                    var region = TimedCities(scheme, launch, force, target);
                    if (CheckTimed(context, scheme, target, region) is null)
                        options.Add(new SchemeOption(scheme.Id, target, launch, region.Count));
                }
        }

        var chosen = SchemeAi.ChooseUse(options, option => SchemeAi.UseScore(option, force, self,
            targets.FirstOrDefault(target => target.Force == option.Target), focus, threat, month, AiWoundedMinimum));
        ProbeSchemeBattle(
            $"AI 비책 판단: 세력 {force} 노림 {focus?.ToString() ?? "-"} 위협 {threat?.ToString() ?? "-"} " +
                          $"후보 {options.Count} 고름 {chosen?.Scheme ?? "없음"}→{chosen?.Target.ToString() ?? "-"}");
        if (chosen is null)
            return false;

        if (alienations.TryGetValue(chosen, out var alienation))
        {
            UseAlienation(context, alienation.LaunchCity, alienation.TargetForce);
            return true;
        }

        UseTimed(context, SchemeEffects.Find(chosen.Scheme)!, chosen.LaunchCity, chosen.Target);
        return true;
    }
}
