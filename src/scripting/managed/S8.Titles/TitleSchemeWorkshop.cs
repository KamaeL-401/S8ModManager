using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 1단계: 공방 「비책 연구」 메뉴. 규칙은 SchemeWorkshop 에 있고, 여기서는 게임 값을
// 읽어 넘기고 비용을 치르고 상태를 저장한다. 검증이 끝나기 전이라 개발자 모드에서만 메뉴가 보인다.
public sealed partial class TitleMod
{
    private const string SchemeSaveKey = "s8.pungun.schemes.v1";
    private const string LoyaltyPenaltyKey = "s8.pungun.loyaltyPenalties.v1";

    // 수치는 기획서 v0.2 시험값. 연구·준비 자리는 비책과 방책이 함께 쓴다.
    // 비용은 (금, 행동력, 개월)이고 앞이 연구, 뒤가 준비다. 기준은 비책 2400·20·3 / 800·10·1, 방책 1200·15·1 / 450·10·1.
    // 초안(2026-11-24, 사용자 의견을 받아 고칠 값): 치유는 한 번 쓰고 끝나 기준보다 싸게, 연환·무책은 화면 전투를
    // 좌우하고 막는 방책이 없어 기준보다 비싸게, 독천은 기준 그대로.
    private static readonly SchemeDefinition[] Schemes =
    [
        new(SchemeOperations.Alienation, "이간", "인접한 적 도시권의 장수들 충성을 3씩 낮추려 시도합니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeOperations.InternalWatch, "내부 단속", "자기 도시권에 배치해 적의 이간 한 번을 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.Seal, "봉인", "적 세력이 2개월 동안 비책을 쓰지 못하게 하고, 걸어 둔 비책을 풉니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Plunder, "수탈", "인접한 적 도시권의 금·군량·병력 수입 20%를 3개월 동안 빼앗습니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Rabble, "오합", "인접한 적 도시권의 징병 수입을 3개월 동안 절반으로 줄입니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Wealth, "구재", "세력 모든 도시의 금·군량·병력 수입을 3개월 동안 10% 늘립니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Granary, "점량", "3개월 동안 봉록을 주지 않고 군량 수입을 20% 늘립니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.SealGuard, "봉인 방책", "적의 봉인을 당하는 순간 확률로 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.PlunderGuard, "수탈 방책", "적의 수탈을 당하는 순간 확률로 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.RabbleGuard, "오합 방책", "적의 오합을 당하는 순간 확률로 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.Cutoff, "절도", "적 세력 하나의 원군을 3개월 동안 장수당 3,000명, 4부대로 묶습니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.CutoffGuard, "절도 방책", "적의 절도를 당하는 순간 확률로 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.Throng, "용중", "세력 장수들의 지휘 병력을 3개월 동안 20% 늘립니다(상한 30,000명).",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Rally, "고무", "세력 모든 부대의 공격과 방어를 2개월 동안 10% 올립니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.Heal, "치유", "세력의 도시에 남아 있는 부상병을 모두 바로 병력으로 되돌립니다.",
            new SchemeCost(1800, 15, 2), new SchemeCost(600, 10, 1), 2),
        new(SchemeEffects.Poison, "독천", "적 세력 하나의 부상병이 3개월 동안 낫지 못하고 죽게 합니다.",
            new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2),
        new(SchemeEffects.PoisonGuard, "독천 방책", "적의 독천을 당하는 순간 확률로 막습니다.",
            new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2),
        new(SchemeEffects.Chain, "연환", "적 세력 하나의 모든 부대 이동력을 2개월 동안 절반으로 줄입니다.",
            new SchemeCost(3000, 20, 3), new SchemeCost(1000, 10, 1), 2),
        new(SchemeEffects.Artless, "무책", "적 세력 하나의 모든 부대가 전법마다 쓸 수 있는 횟수를 2개월 동안 1씩 줄입니다.",
            new SchemeCost(3000, 20, 3), new SchemeCost(1000, 10, 1), 2),
    ];

    private int schemeMenu;
    private UiScene? schemeScene;

    private void RegisterSchemeWorkshop()
    {
        schemeMenu = AddMenu(MenuSurface.Workshop, "비책 연구", OpenSchemeWorkshop, templateId: 0, insertAfter: 0);
        RefreshSchemeMenu();
        World.MonthChanged += AdvanceSchemeWork;
        World.SessionStarted += RefreshSchemeMenuOnSession;
        World.CityIncomeRequested += ApplySchemeIncome;
    }

    private void UnregisterSchemeWorkshop()
    {
        World.MonthChanged -= AdvanceSchemeWork;
        World.SessionStarted -= RefreshSchemeMenuOnSession;
        World.CityIncomeRequested -= ApplySchemeIncome;
        schemeScene?.Dispose();
        schemeScene = null;
    }

    private void RefreshSchemeMenuOnSession(ulong _)
    {
        RefreshSchemeMenu();
        RestoreLoyaltyPenalties();
        RefreshSchemeEffects();
        RefreshSchemeListMenu();
    }

    // 게임은 감점을 저장하지 않는다. 세션마다 풍운 저장에서 다시 넣는다.
    private void RestoreLoyaltyPenalties()
    {
        foreach (var (id, penalty) in World.SaveData.Get<Dictionary<ushort, int>>(LoyaltyPenaltyKey) ?? [])
            if (World.TryGetOfficer(id) is not null)
                World.Officer(id).LoyaltyPenalty = penalty;
    }

    private void RefreshSchemeMenu() => SetMenuHidden(schemeMenu, !DeveloperMode.IsOn(Context.GameDirectory));

    private SchemeState LoadSchemes() => World.SaveData.Get<SchemeState>(SchemeSaveKey) ?? SchemeState.Empty;

    private void SaveSchemes(SchemeState state) => World.SaveData.Set(SchemeSaveKey, state);

    private void AdvanceSchemeWork(MonthChangedInfo month)
    {
        RefreshSchemeMenu();
        var state = LoadSchemes();
        if (state.Jobs.Count == 0)
            return;
        var result = SchemeWorkshop.AdvanceMonth(state, $"{month.Current.Year}-{month.Current.Month}", JobStatus);
        if (ReferenceEquals(result.State, state))
            return;
        SaveSchemes(result.State);
        foreach (var job in result.Completed)
            System.Diagnostics.Trace.WriteLine($"[풍운] 비책 작업 완료: 세력 {job.Force} {job.Scheme} {job.Kind}");
        foreach (var job in result.Cancelled)
            System.Diagnostics.Trace.WriteLine($"[풍운] 비책 작업 취소(도시 상실): 세력 {job.Force} {job.Scheme}");
    }

    // 도시를 잃으면 취소, 담당 장수가 떠났거나 기술 조건을 잃으면 멈춤.
    private SchemeJobStatus JobStatus(SchemeJob job)
    {
        if (World.TryGetCity(job.City)?.GetComponent<CityAffiliationComponent>()?.Read() is not { } city ||
            city.ForceId != job.Force)
            return SchemeJobStatus.Cancelled;
        var officer = World.TryGetOfficer(job.Officer)?.GetComponent<OfficerAffiliationComponent>()?.Read();
        if (officer is not { } assigned || assigned.ForceId != job.Force || assigned.CityId != job.City ||
            World.City(job.City).Technology < SchemeWorkshop.RequiredTechnology)
            return SchemeJobStatus.Paused;
        return SchemeJobStatus.Active;
    }

    // 1단계에서는 주인공이 지시자이자 담당 장수다. 권한은 군주이거나 이 도시의 태수일 때.
    private WorkContext? SchemeContext()
    {
        if (World.Protagonist is not { } protagonist ||
            protagonist.GetComponent<OfficerAffiliationComponent>()?.Read() is not { ForceId: { } force, CityId: { } cityId } self)
            return null;
        ushort officerId = protagonist.GetComponent<OfficerComponent>()!.Id;
        var cityAffiliation = World.GetCity(cityId).GetComponent<CityAffiliationComponent>()!.Read();
        if (cityAffiliation.ForceId != force)
            return null;
        var city = World.City(cityId);
        bool authority = self.LordId == officerId || cityAffiliation.GovernorId == officerId;
        return new WorkContext(force, cityId, officerId, authority, city.Technology, city.Gold,
            World.Officer(officerId).ActionPoints);
    }

    private void OpenSchemeWorkshop()
    {
        if (SchemeContext() is not { } context)
        {
            if (World.Protagonist?.GetComponent<OfficerComponent>() is { } officer)
                EventEffects.Say(World, officer.Id, "세력에 속한 도시에서만 비책을 연구할 수 있습니다.");
            return;
        }

        schemeScene?.Dispose();
        schemeScene = new UiScene();
        var list = schemeScene.Create("SchemeWorkshop");
        UiRow[] Rows()
        {
            var state = LoadSchemes();
            var rows = Schemes.Select((scheme, index) =>
                new UiRow(index, scheme.Name, SchemeStatus(state, scheme, context.Force))).ToList();
            rows.AddRange(state.Jobs.Where(job => job.Force == context.Force).Select((job, index) =>
                new UiRow(32 + index, "진행 중", JobText(job))));
            return [.. rows];
        }
        list.Clicked = index =>
        {
            if (index >= 0 && index < Schemes.Length)
                ChooseSchemeWork(Schemes[index]);
        };
        list.Resumed = () =>
        {
            foreach (var row in Rows())
                list.SetRow(row);
        };
        list.Closing = (_, _) => { schemeScene?.Dispose(); schemeScene = null; };
        list.Show(DialogKind.Form, "비책 연구 (시험)", Rows(), caption: "연구하거나 준비할 비책을 선택해 주십시오");
    }

    private static string SchemeStatus(SchemeState state, SchemeDefinition scheme, byte force)
    {
        if (!SchemeWorkshop.Knows(state, force, scheme.Id))
            return state.Jobs.Any(job => job.Force == force && job.Scheme == scheme.Id) ? "연구 중" : "미연구";
        int stock = SchemeWorkshop.StockOf(state, force, scheme.Id);
        int preparing = SchemeWorkshop.ReservedStock(state, force, scheme.Id) - stock;
        return preparing > 0 ? $"재고 {stock}/{scheme.StockLimit} · 준비 중 {preparing}" : $"재고 {stock}/{scheme.StockLimit}";
    }

    private string JobText(SchemeJob job)
    {
        string scheme = Schemes.FirstOrDefault(definition => definition.Id == job.Scheme)?.Name ?? job.Scheme;
        string work = job.Kind == SchemeWorkKind.Research ? "연구" : "준비";
        string city = World.TryGetCity(job.City)?.GetComponent<CityComponent>()?.Name ?? $"도시 {job.City}";
        return $"{scheme} {work} · {city} · {job.MonthsLeft}개월 남음{(job.Paused ? " · 멈춤" : "")}";
    }

    private void ChooseSchemeWork(SchemeDefinition scheme)
    {
        if (SchemeContext() is not { } context)
            return;
        var state = LoadSchemes();
        SchemeWorkKind[] kinds = [SchemeWorkKind.Research, SchemeWorkKind.Prepare];
        UiRow Row(int index)
        {
            var kind = kinds[index];
            var cost = SchemeWorkshop.CostOf(scheme, kind);
            string reason = SchemeWorkshop.Check(state, scheme, kind, context) ?? "";
            return new UiRow(index, kind == SchemeWorkKind.Research ? "연구" : "준비",
                $"금 {cost.Gold} · 행동력 {cost.ActionPoints} · {cost.Months}개월{(reason.Length > 0 ? $"\n{reason}" : "")}");
        }
        var list = schemeScene!.Create("SchemeWork");
        list.Closing = (accepted, index) =>
        {
            if (accepted && index >= 0 && index < kinds.Length)
                StartSchemeWork(scheme, kinds[index]);
        };
        list.Show(DialogKind.List, scheme.Name, [Row(0), Row(1)],
            caption: $"{scheme.Description}\n작업을 고르고 결정을 눌러 주십시오");
    }

    // 결정 순간 다시 읽어 확인하고, 도시 금과 장수 행동력을 치른 뒤 저장한다.
    private void StartSchemeWork(SchemeDefinition scheme, SchemeWorkKind kind)
    {
        if (SchemeContext() is not { } context)
            return;
        var state = LoadSchemes();
        if (SchemeWorkshop.Check(state, scheme, kind, context) is { } reason)
        {
            EventEffects.Say(World, context.Officer, reason);
            return;
        }

        if (!PayWork(scheme, kind, context))
        {
            EventEffects.Say(World, context.Officer, "비용을 치르지 못해 작업을 시작하지 못했습니다.");
            return;
        }

        SaveSchemes(SchemeWorkshop.Start(state, scheme, kind, context));
        EventEffects.Say(World, context.Officer,
            $"{scheme.Name} {(kind == SchemeWorkKind.Research ? "연구" : "준비")}를 시작했습니다. " +
            $"{SchemeWorkshop.CostOf(scheme, kind).Months}개월 뒤 끝납니다.");
    }

    // 도시 금과 장수 행동력을 치른다. 하나라도 그대로 적히지 않으면 둘 다 되돌리고 false.
    private bool PayWork(SchemeDefinition scheme, SchemeWorkKind kind, WorkContext context)
    {
        var cost = SchemeWorkshop.CostOf(scheme, kind);
        var city = World.City(context.City);
        var officer = World.Officer(context.Officer);
        city.Gold = context.CityGold - cost.Gold;
        officer.ActionPoints = context.OfficerActionPoints - cost.ActionPoints;
        if (city.Gold == context.CityGold - cost.Gold && officer.ActionPoints == context.OfficerActionPoints - cost.ActionPoints)
            return true;
        city.Gold = context.CityGold;
        officer.ActionPoints = context.OfficerActionPoints;
        return false;
    }
}
