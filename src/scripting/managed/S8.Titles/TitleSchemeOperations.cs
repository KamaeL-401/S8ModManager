using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 2단계: 평정 「계략」 하위 「비책」에서 여는 비책 일람(기획서 v0.3).
// 규칙은 SchemeOperations 에 있고, 여기서는 도시권·장수를 읽어 넘기고 비용과 충성 감점을 적용한다.
// 상대(AI) 세력은 내부 단속 재고가 있으면 자동으로 대응한다. AI 의 비책 사용과 플레이어 대응 창은 다음 단계다.
public sealed partial class TitleMod
{
    private const string SchemeOpsKey = "s8.pungun.schemeOps.v2";
    private const string SchemeMonthKey = "s8.pungun.schemeMonth.v1";

    private int schemeListMenu;

    private void RegisterSchemeOperations()
    {
        schemeListMenu = AddMenu(MenuSurface.CouncilPlot, "비책", OpenSchemeList, templateId: 0, insertAfter: 0);
        SetMenuHidden(schemeListMenu, !DeveloperMode.IsOn(Context.GameDirectory));
        World.MonthChanged += RecordSchemeMonth;
    }

    private void UnregisterSchemeOperations() => World.MonthChanged -= RecordSchemeMonth;

    private SchemeOpsState LoadSchemeOps() => World.SaveData.Get<SchemeOpsState>(SchemeOpsKey) ?? SchemeOpsState.Empty;

    // 게임 날짜를 바로 읽는 함수가 없어, 월이 바뀔 때 받은 달을 저장해 둔다.
    private int SchemeMonth() => World.SaveData.Get<int?>(SchemeMonthKey) ?? 0;

    private void RecordSchemeMonth(MonthChangedInfo month) =>
        World.SaveData.Set<int?>(SchemeMonthKey, SchemeOperations.MonthIndex(month.Current.Year, month.Current.Month));

    private byte? CityForce(ushort city) =>
        World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId;

    // 기준 도시와 지도로 바로 이어진 같은 세력 도시들. 다른 세력 도시를 넘어 넓히지 않는다.
    private List<ushort> RegionOf(ushort baseCity, byte force) =>
        [baseCity, .. World.City(baseCity).AdjacentCityIds.Where(id => CityForce(id) == force).Distinct().Order()];

    // 세력의 도시별 현역 장수(군주 제외), 번호 순.
    private Dictionary<ushort, List<ushort>> OfficersByCity(byte force)
    {
        var map = new Dictionary<ushort, List<ushort>>();
        for (ushort id = 1; id <= 5200; ++id)
        {
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } owner, CityId: { } city, RoleId: not 0 } affiliation ||
                owner != force || affiliation.LordId == id)
                continue;
            if (!map.TryGetValue(city, out var list))
                map[city] = list = [];
            list.Add(id);
        }
        return map;
    }

    private List<RegionCity> AlienationRegion(ushort baseCity, byte targetForce,
        Dictionary<ushort, List<ushort>> officers) =>
        RegionOf(baseCity, targetForce).Select(city =>
        {
            ushort? governor = World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read().GovernorId;
            int defender = governor is { } id ? World.Officer(id).Intelligence : SchemeOperations.DefaultDefenderIntelligence;
            return new RegionCity(city, officers.GetValueOrDefault(city) ?? [], defender);
        }).ToList();

    private string CityName(ushort city) =>
        World.TryGetCity(city)?.GetComponent<CityComponent>()?.Name ?? $"도시 {city}";

    private string OfficerName(ushort officer) =>
        World.TryGetOfficer(officer)?.GetComponent<OfficerComponent>()?.Name ?? $"{officer}";

    // 12PK 비책 일람처럼 연구한 비책을 줄마다 보여 준다. 방책은 쓰는 메뉴가 아니라 당할 때 대응하는 것이라 싣지 않는다.
    private void OpenSchemeList()
    {
        if (SchemeContext() is not { } context)
        {
            if (World.Protagonist?.GetComponent<OfficerComponent>() is { } officer)
                EventEffects.Say(World, officer.Id, "세력에 속한 도시에서만 비책을 쓸 수 있습니다.");
            return;
        }

        schemeScene?.Dispose();
        schemeScene = new UiScene();
        var list = schemeScene.Create("SchemeList");
        UiRow[] Rows()
        {
            var schemes = LoadSchemes();
            return
            [
                new(0, "이간책",
                    $"재고 {SchemeWorkshop.StockOf(schemes, context.Force, SchemeOperations.Alienation)} · 행동력 " +
                    $"{SchemeOperations.UseActionPoints} · 실행 {OfficerName(context.Officer)}\n" +
                    "인접한 적 도시권 장수들의 충성을 낮춘다" +
                    (SchemeWorkshop.Knows(schemes, context.Force, SchemeOperations.Alienation) ? "" : " (미연구)")),
            ];
        }
        list.Clicked = index =>
        {
            if (index == 0)
                ChooseAlienationTarget(context);
        };
        list.Resumed = () =>
        {
            foreach (var row in Rows())
                list.SetRow(row);
        };
        list.Closing = (_, _) => { schemeScene?.Dispose(); schemeScene = null; };
        list.Show(DialogKind.Form, "비책 발동", Rows(), caption: "쓸 비책을 선택해 주십시오");
    }

    // 우리 도시와 지도로 이어진 적 도시를 기준 도시 후보로 보여 준다.
    private void ChooseAlienationTarget(WorkContext context)
    {
        var own = Enumerable.Range(1, 255).Select(id => (ushort)id).Where(id => CityForce(id) == context.Force).ToList();
        var bases = own.SelectMany(city => World.City(city).AdjacentCityIds)
            .Where(id => CityForce(id) is { } force && force != context.Force).Distinct().Order().ToList();
        if (bases.Count == 0)
        {
            EventEffects.Say(World, context.Officer, "이웃한 적 도시가 없습니다.");
            return;
        }

        var officersByForce = new Dictionary<byte, Dictionary<ushort, List<ushort>>>();
        var schemes = LoadSchemes();
        var ops = LoadSchemeOps();
        int month = SchemeMonth();
        var choices = bases.Select(baseCity =>
        {
            byte force = CityForce(baseCity)!.Value;
            if (!officersByForce.TryGetValue(force, out var officers))
                officersByForce[force] = officers = OfficersByCity(force);
            var region = AlienationRegion(baseCity, force, officers);
            string? reason = SchemeOperations.CheckAlienation(schemes, ops, context.Force, context.HasAuthority,
                context.OfficerActionPoints, force, region, month);
            return (baseCity, force, region, reason);
        }).ToList();

        var list = schemeScene!.Create("SchemeAlienation");
        list.Closing = (accepted, index) =>
        {
            if (accepted && index >= 0 && index < choices.Count)
                ExecuteAlienation(choices[index].baseCity);
        };
        list.Show(DialogKind.List, "이간 대상 권역",
            choices.Select((choice, index) => new UiRow(index, CityName(choice.baseCity),
                $"{string.Join(", ", choice.region.Select(city => CityName(city.City)))} · 대상 " +
                $"{SchemeOperations.Targets(choice.region).Count}명{(choice.reason is { } r ? $"\n{r}" : "")}")).ToArray(),
            caption: $"재고 1 · 행동력 {SchemeOperations.UseActionPoints}\n기준 도시를 고르고 결정을 눌러 주십시오");
    }

    // 결정 순간 다시 읽어 확인한다. 대상이 바뀌어 쓸 수 없게 됐으면 아무것도 치르지 않는다.
    private void ExecuteAlienation(ushort baseCity)
    {
        if (SchemeContext() is not { } context || CityForce(baseCity) is not { } targetForce)
            return;
        var schemes = LoadSchemes();
        var ops = LoadSchemeOps();
        int month = SchemeMonth();
        var region = AlienationRegion(baseCity, targetForce, OfficersByCity(targetForce));
        if (SchemeOperations.CheckAlienation(schemes, ops, context.Force, context.HasAuthority,
                context.OfficerActionPoints, targetForce, region, month) is { } reason)
        {
            EventEffects.Say(World, context.Officer, reason);
            return;
        }

        var executor = World.Officer(context.Officer);
        executor.ActionPoints = context.OfficerActionPoints - SchemeOperations.UseActionPoints;
        if (executor.ActionPoints != context.OfficerActionPoints - SchemeOperations.UseActionPoints)
        {
            executor.ActionPoints = context.OfficerActionPoints;
            EventEffects.Say(World, context.Officer, "행동력을 치르지 못해 이간을 쓰지 못했습니다.");
            return;
        }

        // 상대 세력은 재고가 있으면 자동 대응한다. 대응 장수는 기준 도시 태수, 없으면 군주.
        var baseAffiliation = World.GetCity(baseCity).GetComponent<CityAffiliationComponent>()!.Read();
        ushort? responder = baseAffiliation.GovernorId ?? baseAffiliation.LordId;
        int seed = HashCode.Combine(month, context.Force, baseCity, schemes.NextJobId);
        var result = SchemeOperations.ResolveAlienation(schemes, ops, context.Force, executor.Intelligence, targetForce,
            region, month, seed, counter: true,
            counterIntelligence: responder is { } r ? World.Officer(r).Intelligence : SchemeOperations.DefaultDefenderIntelligence);
        SaveSchemes(result.Schemes);
        World.SaveData.Set(SchemeOpsKey, result.Ops);

        var penalties = World.SaveData.Get<Dictionary<ushort, int>>(LoyaltyPenaltyKey) ?? [];
        var lowered = new List<string>();
        foreach (var attempt in result.Attempts.Where(attempt => attempt.Success))
        {
            penalties[attempt.Officer] = Math.Min(100, penalties.GetValueOrDefault(attempt.Officer) + SchemeOperations.LoyaltyLoss);
            World.Officer(attempt.Officer).LoyaltyPenalty = penalties[attempt.Officer];
            lowered.Add(OfficerName(attempt.Officer));
        }
        World.SaveData.Set(LoyaltyPenaltyKey, penalties);

        string message = result.Counter is { Countered: true } counter
            ? $"적이 내부 단속으로 이간을 막았습니다(막을 확률 {counter.Chance}%)."
            : lowered.Count > 0
                ? $"이간이 통했습니다. {string.Join(", ", lowered)}의 충성이 {SchemeOperations.LoyaltyLoss} 떨어졌습니다."
                : "이간이 하나도 통하지 않았습니다.";
        if (result.Counter is { Countered: false } pierced)
            message += $" 적의 내부 단속을 뚫었습니다(막을 확률 {pierced.Chance}%).";
        EventEffects.Say(World, context.Officer, message);
    }
}
