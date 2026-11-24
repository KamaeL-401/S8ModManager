using System.Collections.Concurrent;
using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 3단계: 기간이 있는 비책(봉인·수탈·오합·구재·점량)의 발동, 방책 대응, 수입 보정, AI 운용.
// 규칙은 SchemeEffects 에 있다. 흐름은 이간(TitleSchemeOperations)과 같다.
public sealed partial class TitleMod
{
    private const string SchemeEffectsKey = "s8.pungun.schemeEffects.v1";

    // 수입 계산은 게임의 작업 스레드에서도 불린다. 저장을 거기서 읽지 않도록 걸린 효과를 따로 들고 있는다.
    private volatile ActiveEffect[] activeEffects = [];
    // 수입에 미치는 효과. 정산 중인 계산에는 막 끝난 달에 걸려 있던 것을, 예상치에는 다음 정산까지 남는 것을 쓴다.
    private volatile ActiveEffect[] settlingEffects = [], forecastEffects = [];
    // 도시의 종류별 수입으로 마지막에 본 값. 수탈한 몫을 받는 도시의 계산에 쓴다.
    private readonly ConcurrentDictionary<(ushort City, IncomeKind Kind), long> incomeSeen = new();
    private readonly Dictionary<string, byte[][]> timedTitles = [];

    private SchemeEffectsState LoadSchemeEffects() =>
        World.SaveData.Get<SchemeEffectsState>(SchemeEffectsKey) ?? SchemeEffectsState.Empty;

    // 달이 바뀔 때, 세션이 시작될 때, 비책을 쓴 뒤에 부른다.
    private void RefreshSchemeEffects()
    {
        GrantPlayerForProbe();
        var effects = LoadSchemeEffects();
        var pruned = SchemeEffects.Prune(effects, SchemeMonth(), CityForce);
        if (!ReferenceEquals(pruned, effects))
            World.SaveData.Set(SchemeEffectsKey, pruned);
        activeEffects = [.. pruned.Active];
        forecastEffects = SchemeEffects.ForSettlement(activeEffects, SchemeMonth(), settling: false);
        // 용중: 걸어 둔 세력의 지휘 병력을 올린다. 게임이 부대의 최대 병사 수를 묻는 자리에서 더해진다.
        World.SetForceUnitCapacity(null, 0);
        foreach (var effect in activeEffects.Where(effect => effect.Scheme == SchemeEffects.Throng))
            World.SetForceUnitCapacity(effect.Force, SchemeEffects.ThrongPercent);
        rallyForces.Clear();
        if (activeEffects.Length == 0 && settlingEffects.Length == 0)
            incomeSeen.Clear();
    }

    private void ApplySchemeIncome(CityIncomeRequest request)
    {
        var active = request.Settling ? settlingEffects : forecastEffects;
        if (active.Length == 0 || request.SessionId != World.SessionId)
            return;
        incomeSeen[(request.CityId, request.Kind)] = request.Amount;
        long delta = SchemeEffects.IncomeDelta(active, request.Kind, request.CityId, request.Amount,
            (city, kind) => incomeSeen.GetValueOrDefault((city, kind)));
        request.Delta += delta;
        if (request.Settling && delta != 0)
            ProbeSchemeBattle($"정산 보정: 도시 {request.CityId} {request.Kind} {request.Amount} {delta:+#;-#}");
    }

    private string SchemeName(string id) => Schemes.FirstOrDefault(scheme => scheme.Id == id)?.Name ?? id;

    // 연출 제목의 네 겹. 그림이 아직 없는 비책은 제목 없이 연출한다.
    private byte[][] TimedTitle(TimedScheme scheme)
    {
        if (timedTitles.TryGetValue(scheme.Id, out var title))
            return title;
        var files = new[] { "name", "white", "blur", "mask" }
            .Select(layer => Asset($"scheme-title-{scheme.Title}-{layer}.g1t")).ToArray();
        return timedTitles[scheme.Id] = files.All(File.Exists) ? [.. files.Select(File.ReadAllBytes)] : [];
    }

    private List<ushort> TimedCities(TimedScheme scheme, ushort launchCity, byte force, byte targetForce) =>
        scheme.Target switch
        {
            TimedTarget.Self => CitiesOf(force),
            TimedTarget.EnemyForce => CitiesOf(targetForce),
            _ => RegionOf(launchCity, targetForce),
        };

    // 발동은 평정의 명령 하나다. 플레이어가 평정에서 쓰면 게임의 평정 명령과 같은 것을 치른다:
    //   「통상」 탭: 주인공의 전략P 하나. 군주도 그 도시의 태수도 아니면 특권 하나를 더(원작의 특권 제안).
    //   「상주」 탭: 상주 하나만. 전략P 와 특권은 치르지 않는다.
    // AI 세력의 발동과, 출진에 딸려 걸리는 발동(command: false)은 치르지 않는다.
    private bool SpendsCommand(WorkContext context, bool command) => command && context.Force == PlayerForce();

    private bool Petitions(WorkContext context, bool command = true) =>
        SpendsCommand(context, command) &&
        World.Protagonist?.GetComponent<OfficerComponent>()?.Id == context.Officer &&
        World.Officer(context.Officer).IsPetitioning;

    private int CommandPoints(WorkContext context, bool command = true) =>
        Petitions(context, command) ? World.Officer(context.Officer).Petitions
        : SpendsCommand(context, command) ? World.Officer(context.Officer).StrategyPoints
        : SchemeOperations.UseStrategyPoints;

    private bool UsesPrivilege(WorkContext context, bool command = true) =>
        SpendsCommand(context, command) && !context.HasAuthority && !Petitions(context, command) &&
        World.Protagonist?.GetComponent<OfficerComponent>()?.Id == context.Officer;

    private bool MayCommand(WorkContext context, bool command = true) =>
        context.HasAuthority || Petitions(context, command) ||
        (UsesPrivilege(context, command) && World.Officer(context.Officer).Privileges >= 1);

    // 확인 창에 적는 값.
    private string CommandCost(WorkContext context) =>
        Petitions(context) ? "상주 1"
        : $"전략P {SchemeOperations.UseStrategyPoints}{(UsesPrivilege(context) ? ", 특권 1" : "")}";

    private void SpendCommand(WorkContext context, int points, bool command = true)
    {
        if (!SpendsCommand(context, command))
            return;
        var executor = World.Officer(context.Officer);
        if (Petitions(context, command))
        {
            executor.Petitions = points - 1;
            return;
        }
        executor.StrategyPoints = points - SchemeOperations.UseStrategyPoints;
        if (UsesPrivilege(context, command))
            executor.SpendPrivilege();
    }

    private string? CheckTimed(WorkContext context, TimedScheme scheme, byte targetForce, IReadOnlyList<ushort> cities,
        bool command = true) =>
        SchemeEffects.Check(LoadSchemes(), LoadSchemeOps(), LoadSchemeEffects(), scheme, context.Force,
            MayCommand(context, command), CommandPoints(context, command), targetForce, cities, SchemeMonth()) ??
        (scheme.Id == SchemeEffects.Heal && WoundedOf(context.Force) < 1 ? "돌아올 부상병이 없습니다." : null);

    // 자기 세력용은 바로 묻고, 적에게 쓰는 것은 주인공이 있는 도시와 이어진 세력 가운데서 고른다.
    private void ChooseTimedTarget(WorkContext context, TimedScheme scheme)
    {
        if (scheme.Target == TimedTarget.Self)
        {
            if (CheckTimed(context, scheme, context.Force, CitiesOf(context.Force)) is { } reason)
            {
                RefuseFromMenu(reason);
                return;
            }
            World.Confirm($"{scheme.Name}을 발동하시겠습니까?\n(재고 1, {CommandCost(context)}, {(scheme.Months > 0 ? $"{scheme.Months}개월" : "즉시")})",
                yes =>
                {
                    if (yes)
                        RunFromMenu(current => UseTimed(current, scheme, current.City, current.Force));
                });
            return;
        }

        if (scheme.Target == TimedTarget.EnemyForce)
        {
            ChooseTimedForce(context, scheme);
            return;
        }

        var forces = NeighbourForces(context.Force, [context.City]);
        if (forces.Count == 0)
        {
            RefuseFromMenu("이웃한 적 도시가 없습니다.");
            return;
        }

        UseOnNeighbour(context, scheme.Name,
            forces.Select(force => (force,
                CheckTimed(context, scheme, force, TimedCities(scheme, context.City, context.Force, force)))).ToList(),
            always: false, (current, target) => UseTimed(current, scheme, current.City, target));
    }

    // 적에게 거는 비책의 대상 세력을 정해 발동한다. 쓸 수 있는 대상이 하나뿐이면 묻지 않고 바로 발동하고,
    // 여럿이거나 always 이면 지도에서 세력을 고르게 한다. 일람에서 온 것이라 일람부터 닫는다. 지도는 평정
    // 화면이 한가해졌을 때 띄운다(RunFromMenu).
    private void UseOnNeighbour(WorkContext context, string name, IReadOnlyList<(byte Force, string? Reason)> candidates,
        bool always, System.Action<WorkContext, byte> use)
    {
        if (candidates.Count == 0)
        {
            RefuseFromMenu("이웃한 적 도시가 없습니다.");
            return;
        }
        var forces = candidates.Where(candidate => candidate.Reason is null).Select(candidate => candidate.Force)
            .Distinct().ToList();
        if (forces.Count == 0)
        {
            RefuseFromMenu(candidates[0].Reason!);
            return;
        }

        closeSchemeList?.Invoke();
        if (forces.Count == 1 && !always)
        {
            RunFromMenu(current => use(current, forces[0]));
            return;
        }
        RunFromMenu(_ =>
        {
            ShowSchemeCaption(true);
            if (!World.ChooseForce(forces, $"{name}을 걸 세력을 골라 주십시오", chosen =>
                {
                    ShowSchemeCaption(false);
                    if (chosen is { } target && forces.Contains(target))
                        RunFromMenu(current => use(current, target));
                }, overCouncilMenu: true))
            {
                ShowSchemeCaption(false);
                AskPendingCounter();
            }
        });
    }

    // 세력 하나에 거는 비책(봉인지책)의 대상은 지도에서 고른다. 고를 수 있는 것은 우리 세력의 도시와 길이
    // 이어진 세력이다. 지도는 일람 창을 닫고 평정 화면이 한가해졌을 때 띄운다(RunFromMenu).
    private void ChooseTimedForce(WorkContext context, TimedScheme scheme)
    {
        var neighbours = NeighbourForces(context.Force, CitiesOf(context.Force));
        UseOnNeighbour(context, scheme.Name,
            neighbours.Select(force => (force, CheckTimed(context, scheme, force, CitiesOf(force)))).ToList(),
            always: true, (current, target) => UseTimed(current, scheme, current.City, target));
    }

    // 플레이어와 AI 가 함께 쓰는 실행. 차례는 이간(UseAlienation)과 같다.
    // AI 가 자기 세력에 쓴 것은 플레이어와 상관이 없어 연출하지 않는다.
    private void UseTimed(WorkContext context, TimedScheme scheme, ushort launchCity, byte targetForce)
    {
        var cities = TimedCities(scheme, launchCity, context.Force, targetForce);
        byte? player = PlayerForce();
        if (CheckTimed(context, scheme, targetForce, cities) is { } reason)
        {
            if (context.Force == player)
                EventEffects.Say(World, context.Officer, reason);
            else
                AskPendingCounter();
            return;
        }

        // 대응 장수는 대상 도시 가운데 첫 도시의 태수, 없으면 군주.
        var affiliation = CityAffiliationOf(cities[0]);
        int counterIntelligence = (affiliation.GovernorId ?? affiliation.LordId) is { } responder
            ? World.Officer(responder).Intelligence
            : SchemeOperations.DefaultDefenderIntelligence;

        if (targetForce != player || context.Force == player)
        {
            FinishTimed(context, scheme, launchCity, targetForce, cities, counter: true, counterIntelligence);
            return;
        }

        EventEffects.Say(World, MessengerOfficer,
            $"큰일입니다! {ForceName(context.Force)}의 {OfficerName(context.Officer)}이(가) " +
            $"{(scheme.Target == TimedTarget.EnemyForce ? "우리 세력" : $"{CityName(cities[0])} 일대")}에 {scheme.Name}을 걸어 왔습니다.");
        int month = SchemeMonth();
        var ops = LoadSchemeOps();
        if (SchemeEffects.CanCounter(LoadSchemes(), targetForce, scheme.Counter) &&
            PlayerDecidesCounter(targetForce, cities) && SchemeOperations.MayAsk(ops, targetForce, month))
        {
            World.SaveData.Set(SchemeOpsKey, SchemeOperations.MarkAsked(ops, targetForce, month));
            int chance = SchemeOperations.CounterChance(counterIntelligence, World.Officer(context.Officer).Intelligence);
            int stock = SchemeWorkshop.StockOf(LoadSchemes(), targetForce, scheme.Counter!);
            void Answer(bool counter)
            {
                counterAsking = false;
                FinishTimed(context, scheme, launchCity, targetForce, cities, counter, counterIntelligence);
            }
            counterAsking = World.Confirm(
                $"대응 방책 「{SchemeName(scheme.Counter!)}」을 발동하시겠습니까?\n(막을 확률 {chance}%, 재고 {stock}→{stock - 1})", Answer);
            if (!counterAsking)
                Answer(true);
            return;
        }
        FinishTimed(context, scheme, launchCity, targetForce, cities, counter: true, counterIntelligence);
    }

    private void FinishTimed(WorkContext context, TimedScheme scheme, ushort launchCity, byte targetForce,
        IReadOnlyList<ushort> cities, bool counter, int counterIntelligence)
    {
        byte? player = PlayerForce();
        if (ResolveTimed(context, scheme, launchCity, targetForce, cities, counter, counterIntelligence) is not { } result ||
            (scheme.Target == TimedTarget.Self && context.Force != player))
        {
            AskPendingCounter();
            return;
        }

        SetSchemeEffects();
        // 뒤의 대사와 지도는 연출이 닫힌 다음에 띄운다(PresentOutcome 과 같다).
        bool fromMenu = context.Force == player;
        if (!World.ShowActivation(TimedTitle(scheme), scheme.Name, scheme.Summary,
                lingers: result.Counter is not { Countered: true }, closed: After, overCouncilMenu: fromMenu))
            After();
        void After()
        {
            EventEffects.Say(World, context.Officer, $"때가 왔다. 지금 {scheme.Name}을 시행하라!");
            World.ShowCityMap([.. cities], overCouncilMenu: fromMenu);
            EventEffects.Say(World, MessengerOfficer, TimedReport(context, scheme, targetForce, cities, result));
        }
        // 다음 것은 이 연출이 다 닫힌 뒤에 보여 준다(FinishIncoming 과 같다).
        if (pendingCounters.Count > 0)
            World.RequestPlayerReady();
    }

    // 결정 순간 다시 읽어 확인한다. 쓸 수 없게 됐으면 아무것도 치르지 않고 null 을 돌려준다.
    private TimedResult? ResolveTimed(WorkContext context, TimedScheme scheme, ushort launchCity, byte targetForce,
        IReadOnlyList<ushort> cities, bool counter, int counterIntelligence, bool command = true)
    {
        var schemes = LoadSchemes();
        var ops = LoadSchemeOps();
        var effects = LoadSchemeEffects();
        int month = SchemeMonth();
        var executor = World.Officer(context.Officer);
        int points = CommandPoints(context, command);
        if (SchemeEffects.Check(schemes, ops, effects, scheme, context.Force, MayCommand(context, command), points,
                targetForce, cities, month) is not null)
            return null;
        SpendCommand(context, points, command);

        int seed = HashCode.Combine(month, context.Force, targetForce, scheme.Id, schemes.NextJobId);
        var result = SchemeEffects.Resolve(schemes, ops, effects, scheme, context.Force, executor.Intelligence,
            targetForce, launchCity, cities, month, seed, counter, counterIntelligence);
        SaveSchemes(result.Schemes);
        World.SaveData.Set(SchemeOpsKey, result.Ops);
        World.SaveData.Set(SchemeEffectsKey, result.Effects);
        RefreshSchemeEffects();
        if (scheme.Id == SchemeEffects.Heal)
            HealWounded(context.Force);
        System.Diagnostics.Trace.WriteLine($"[풍운] {scheme.Id}: 세력 {context.Force} → {targetForce}, " +
            $"도시 {cities.Count}곳, 대응 {result.Counter?.Countered.ToString() ?? "없음"}");
        return result;
    }

    private static string TimedEffectText(TimedScheme scheme) => scheme.Id switch
    {
        SchemeEffects.Heal => "다친 병사들이 모두 병력으로 돌아옵니다",
        SchemeEffects.Poison => $"{scheme.Months}개월 동안 다친 병사들이 낫지 못하고 죽습니다",
        SchemeEffects.Chain => $"{scheme.Months}개월 동안 모든 부대의 이동력이 {SchemeEffects.ChainPercent}% 줄어듭니다",
        SchemeEffects.Artless => $"{scheme.Months}개월 동안 모든 부대가 전법마다 쓸 수 있는 횟수가 1씩 줄어듭니다",
        SchemeEffects.Seal => $"{scheme.Months}개월 동안 비책을 쓰지 못하고, 걸어 둔 비책도 풀립니다",
        SchemeEffects.Plunder => $"{scheme.Months}개월 동안 금, 군량, 병력 수입의 {SchemeEffects.PlunderPercent}%를 빼앗깁니다",
        SchemeEffects.Rabble => $"{scheme.Months}개월 동안 징병 수입이 {SchemeEffects.RabblePercent}% 줄어듭니다",
        SchemeEffects.Wealth => $"{scheme.Months}개월 동안 금, 군량, 병력 수입이 {SchemeEffects.WealthPercent}% 늘어납니다",
        SchemeEffects.Throng => $"{scheme.Months}개월 동안 장수들의 지휘 병력이 {SchemeEffects.ThrongPercent}% 늘어납니다(상한 30,000명)",
        SchemeEffects.Rally => $"{scheme.Months}개월 동안 모든 부대의 공격과 방어가 {SchemeEffects.RallyPercent}% 오릅니다",
        SchemeEffects.Cutoff => $"{scheme.Months}개월 동안 그 세력의 원군이 장수당 {SchemeEffects.CutoffReliefSoldiers:N0}명, {SchemeEffects.CutoffReliefUnits}부대로 묶입니다",
        _ => $"{scheme.Months}개월 동안 봉록을 주지 않고 군량 수입이 {SchemeEffects.GranaryPercent}% 늘어납니다",
    };

    // 전령이 읽는 결과. 우리가 건 것, 우리가 당한 것, 남의 세력끼리의 일을 구분해 말한다.
    private string TimedReport(WorkContext context, TimedScheme scheme, byte targetForce, IReadOnlyList<ushort> cities,
        TimedResult result)
    {
        byte? player = PlayerForce();
        string effect = TimedEffectText(scheme);
        if (scheme.Target == TimedTarget.Self)
            return $"보고드립니다. {scheme.Name}을 시행했습니다. 우리 세력은 {effect}.";

        string counterName = scheme.Counter is { } guard ? SchemeName(guard) : "";
        string counter = result.Counter is { } outcome
            ? $"({counterName} {(outcome.Countered ? "성공" : "실패")}, 막을 확률 {outcome.Chance}%)"
            : "";
        string where = scheme.Target == TimedTarget.EnemyForce ? "" : $" {string.Join(", ", cities.Select(CityName))}은(는)";
        string target = ForceName(targetForce);
        string user = ForceName(context.Force);
        bool blocked = result.Counter is { Countered: true };
        if (context.Force == player)
            return blocked
                ? $"보고드립니다. {target}이(가) {counterName}으로 {scheme.Name}을 막아 냈습니다{counter}."
                : $"보고드립니다. {scheme.Name}이 통했습니다{counter}. {target}{(where.Length > 0 ? "의" + where : "은(는)")} {effect}.";
        if (targetForce == player)
            return blocked
                ? $"보고드립니다. {counterName}으로 {user}의 {scheme.Name}을 막아 냈습니다{counter}."
                : $"보고드립니다. {user}의 {scheme.Name}에 당했습니다{counter}.{(where.Length > 0 ? where : " 우리 세력은")} {effect}.";
        return blocked
            ? $"보고드립니다. {user}이(가) {target}에 {scheme.Name}을 걸었으나 {counterName}에 막혔습니다."
            : $"보고드립니다. {user}이(가) {target}에 {scheme.Name}을 걸었습니다.";
    }

    private bool HasSchemeStock(byte force)
    {
        var schemes = LoadSchemes();
        return SchemeWorkshop.StockOf(schemes, force, SchemeOperations.Alienation) >= 1 ||
               SchemeEffects.All.Any(scheme => SchemeWorkshop.StockOf(schemes, force, scheme.Id) >= 1);
    }

    // AI 가 이간을 쓰지 못한 달에, 쓸 수 있는 첫 비책을 쓴다(SchemeAi.TimedOrder 순서, 봉인은 드물게).
    // 적에게 쓰는 것은 가장 적대하는 이웃 세력에게, 같으면 번호가 작은 발동 도시에서. 썼으면 true.
    private bool UseAiTimed(byte force)
    {
        var cities = CitiesOf(force);
        if (cities.Select(city => CityAffiliationOf(city).LordId).OfType<ushort>().FirstOrDefault() is not (> 0 and var lord) ||
            World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } lordCity)
            return false;
        var context = new WorkContext(force, lordCity, lord, true, 0, 0, World.Officer(lord).ActionPoints);
        var schemes = LoadSchemes();
        int month = SchemeMonth();
        if (WoundedOf(force) is >= 1000 and var wounded)
            ProbeSchemeBattle($"AI 차례: 세력 {force} 부상병 {wounded} 재고 {string.Join(",", SchemeEffects.All.Where(scheme => SchemeWorkshop.StockOf(schemes, force, scheme.Id) >= 1).Select(scheme => scheme.Id))}");
        foreach (var scheme in SchemeAi.TimedOrder.Where(scheme => SchemeWorkshop.StockOf(schemes, force, scheme.Id) >= 1))
        {
            if (scheme.Id == SchemeEffects.Seal && !SchemeAi.MaySeal(force, month))
                continue;
            // 전투에 걸리는 비책은 자기 출진 직전에 쓴다(TitleSchemeBattle).
            if (SchemeEffects.BeforeBattle(scheme.Id))
                continue;
            if (scheme.Id == SchemeEffects.Heal && WoundedOf(force) < AiWoundedMinimum)
                continue;
            if (scheme.Target == TimedTarget.Self)
            {
                if (CheckTimed(context, scheme, force, cities) is { } refused)
                {
                    ProbeSchemeBattle($"AI {scheme.Name} 못 씀: 세력 {force} {refused}");
                    continue;
                }
                UseTimed(context, scheme, lordCity, force);
                return true;
            }

            var choice = cities.Order().SelectMany(launch => World.City(launch).AdjacentCityIds.Select(CityForce)
                    .OfType<byte>().Where(target => target != force).Distinct()
                    .Select(target => (launch, target, hostility: HostilityToward(launch, force, target))))
                .Where(candidate => CheckTimed(context, scheme, candidate.target,
                    TimedCities(scheme, candidate.launch, force, candidate.target)) is null)
                .Where(candidate => scheme.Id != SchemeEffects.Poison || WoundedOf(candidate.target) >= AiWoundedMinimum)
                .OrderByDescending(candidate => candidate.hostility).ThenBy(candidate => candidate.launch)
                .ThenBy(candidate => candidate.target).Cast<(ushort launch, byte target, int hostility)?>().FirstOrDefault();
            if (choice is not { } chosen)
                continue;
            UseTimed(context, scheme, chosen.launch, chosen.target);
            return true;
        }
        return false;
    }
}
