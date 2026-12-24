using S8.Scripting;

namespace S8.Titles;

// 풍운 기법의 효과를 세력 단위로 게임에 건다. 기법을 개방한 세력의 도시 수입, 그 세력 장수가 이끄는 부대의
// 공격·방어·이동, 고급 연구 점수, 도시 치안에 붙는다. 플레이어와 AI 세력에 같은 규칙이다.
// 새로 시작한 판에는 technique-start.json 의 시나리오별 시작 기법을 넣는다.
public sealed partial class TitleMod
{
    private const string TechniquePublicOrderKey = "s8.pungun.technique.public-order-month";
    private TechniqueBalance techniqueBalance = TechniqueBalance.Empty;
    private TechniqueStartTable techniqueStart = TechniqueStartTable.Empty;
    // 게임의 계산 콜백(작업자 스레드)이 읽는다. 통째로 바꿔 끼우기만 한다.
    private volatile IReadOnlyDictionary<byte, TechniqueBonus> techniqueBonuses = new Dictionary<byte, TechniqueBonus>();
    // hid.dll 의 신병종(근위병·친위대·금위궁·호표기)이 켜져 있을 때만 기법이 출진 편제에 붙인다.
    private bool hidSoldierTypes;
    private readonly HashSet<byte> soldierTypeForces = [];
    private readonly HashSet<byte> orderRecoveryForces = [];
    private readonly HashSet<byte> buildingGuardForces = [];

    private void RegisterTechniques()
    {
        hidSoldierTypes = HidSoldierTypesEnabled(Context.GameDirectory);
        var requires = CouncilReformNodes().ToDictionary(node => node.Key, node => node.Requires);
        foreach (string key in requires.Keys.Where(key => !techniqueBalance.Techniques.ContainsKey(key)))
            System.Diagnostics.Trace.WriteLine($"[풍운] 기법 {key} 의 효과가 technique-balance.json 에 없습니다.");
        techniqueStart = TechniqueStartTable.Parse(File.ReadAllText(Asset("technique-start.json")),
            Asset("technique-start.json"), requires);
        World.SessionStarted += OnTechniqueSession;
        World.CityIncomeAdjusting += ApplyTechniqueIncome;
        World.CityIncomeAdjusting += SharePrivateIncome;
        World.BattleStatRequested += ApplyTechniqueBattle;
        World.MonthChanged += ApplyTechniquePublicOrder;
        if (World.SessionId != 0)
            OnTechniqueSession(World.SessionId);
    }

    private void UnregisterTechniques()
    {
        World.SessionStarted -= OnTechniqueSession;
        World.CityIncomeAdjusting -= ApplyTechniqueIncome;
        World.CityIncomeAdjusting -= SharePrivateIncome;
        World.BattleStatRequested -= ApplyTechniqueBattle;
        World.MonthChanged -= ApplyTechniquePublicOrder;
        techniqueBonuses = new Dictionary<byte, TechniqueBonus>();
        if (soldierTypeForces.Count > 0)
            World.ClearForceSoldierTypes();
        soldierTypeForces.Clear();
        if (orderRecoveryForces.Count > 0)
            World.ClearForcePublicOrderBonus();
        orderRecoveryForces.Clear();
        if (buildingGuardForces.Count > 0)
            World.ClearForceBuildingGuard();
        buildingGuardForces.Clear();
    }

    // 게임 폴더의 hid.dll(삼국지8 리메이크 PK 편집기) 설정에서 신병종(bBattleUnit)이 켜져 있는가.
    private static bool HidSoldierTypesEnabled(string gameDirectory) => HidOptionEnabled(gameDirectory, "bBattleUnit");

    // hid.dll 설정의 켬/끔 항목 하나. hid.dll 이나 설정 파일이 없으면 꺼진 것으로 본다.
    private static bool HidOptionEnabled(string gameDirectory, string key)
    {
        string config = Path.Combine(gameDirectory, "S8RPK_cheat_config.json");
        if (!File.Exists(Path.Combine(gameDirectory, "hid.dll")) || !File.Exists(config))
            return false;
        try
        {
            using var document = System.Text.Json.JsonDocument.Parse(File.ReadAllText(config));
            return document.RootElement.TryGetProperty(key, out var value) &&
                   value.ValueKind == System.Text.Json.JsonValueKind.True;
        }
        catch (System.Text.Json.JsonException)
        {
            return false;
        }
    }

    private void RefreshTechniqueBonuses(ResearchState state)
    {
        var opened = state.Techniques.ToDictionary(entry => entry.Key, entry => (IEnumerable<string>)(entry.Value.Opened ?? []));
        // 시험 표식에 shareall 이 있으면 도시를 가진 모든 세력이 「사병운용」을 연 것으로 친다(저장하지 않는다).
        if (File.Exists(SchemeBattleProbe) && File.ReadAllText(SchemeBattleProbe).Split().Contains("shareall"))
            foreach (byte force in CurrentRulers().Keys)
                opened[force] = opened.GetValueOrDefault(force, []).Append("s8_unique_private_army");
        // 시험 표식에 troopall 이 있으면 플레이어 세력이 모드 병종(21~26)을 여는 고유 기법을 모두 연 것으로 친다(저장하지 않는다).
        if (File.Exists(SchemeBattleProbe) && File.ReadAllText(SchemeBattleProbe).Split().Contains("troopall") &&
            PlayerForce() is { } player)
            opened[player] = opened.GetValueOrDefault(player, []).Concat(["s8_unique_tuntian", "s8_unique_mobilization",
                "s8_unique_fierce_charge", "s8_unique_han_restoration", "s8_unique_private_army"]);
        var bonuses = opened
            .Select(entry => (entry.Key, Bonus: new TechniqueBonus(techniqueBalance, entry.Value)))
            .Where(entry => !entry.Bonus.IsEmpty)
            .ToDictionary(entry => entry.Key, entry => entry.Bonus);
        techniqueBonuses = bonuses;
        // 「사병운용」을 얻거나 잃으면 사병 모집 메뉴도 바로 바뀐다(기획서 7.2, 전환은 즉시).
        RefreshTitleMenus(World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey));
        // 신병종을 연 세력만 알리고, 더는 없는 세력은 지운다. hid.dll 병종(17~20)은 hid.dll 이 켜져 있을 때만 붙인다.
        var current = new HashSet<byte>();
        foreach (var (force, bonus) in bonuses)
            if (bonus.SoldierTypes.Where(type => hidSoldierTypes || !TechniqueText.IsHidSoldierType(type)).ToArray()
                is { Length: > 0 } types)
            {
                World.SetForceSoldierTypes(force, types);
                current.Add(force);
            }
        foreach (byte gone in soldierTypeForces.Except(current))
            World.SetForceSoldierTypes(gone, []);
        soldierTypeForces.Clear();
        soldierTypeForces.UnionWith(current);
        // 안민정치(치안 명령 회복 가산)도 세력마다 게임 쪽에 알린다. 군주·AI 모두 같은 계산을 지난다.
        var recovering = new HashSet<byte>();
        foreach (var (force, bonus) in bonuses)
            if (bonus.OrderRecovery is { Percent: > 0 } recovery)
            {
                World.SetForcePublicOrderBonus(force, recovery.Percent, recovery.Ceiling);
                recovering.Add(force);
            }
        foreach (byte gone in orderRecoveryForces.Except(recovering))
            World.SetForcePublicOrderBonus(gone, 0, 0);
        orderRecoveryForces.Clear();
        orderRecoveryForces.UnionWith(recovering);
        // 본진강화(수비전 방어시설 피해 감소)도 같은 방식으로 알린다.
        var guarding = new HashSet<byte>();
        foreach (var (force, bonus) in bonuses)
            if (bonus.BuildingGuard is > 0 and var guard)
            {
                World.SetForceBuildingGuard(force, guard);
                guarding.Add(force);
            }
        foreach (byte gone in buildingGuardForces.Except(guarding))
            World.SetForceBuildingGuard(gone, 0);
        buildingGuardForces.Clear();
        buildingGuardForces.UnionWith(guarding);
    }

    private TechniqueBonus? TechniqueBonusOf(byte force) => techniqueBonuses.GetValueOrDefault(force);

    // 지금 판의 세력과 그 군주(도시를 가진 세력만).
    private Dictionary<byte, ushort> CurrentRulers()
    {
        var rulers = new Dictionary<byte, ushort>();
        for (ushort id = 1; id <= World.MaxCityId; id++)
            if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()?.Read() is { ForceId: { } force, LordId: { } lord })
                rulers[force] = lord;
        return rulers;
    }

    private void OnTechniqueSession(ulong _)
    {
        var state = LoadResearch();
        if (!state.StartChecked)
        {
            // 처음 보는 판이다. 시나리오 시작 날짜이면 시작 기법을 넣고, 아니면(풍운 이전의 저장) 그대로 둔다.
            var rulers = CurrentRulers();
            int? scenario = World.Date is { } date ? techniqueStart.Match(date.Year, date.Month, rulers.Values) : null;
            if (scenario is { } number)
            {
                state = techniqueStart.Apply(state, number, rulers);
                ProbeSchemeBattle($"시작 기법: 시나리오 {number}, 세력 {state.Techniques.Count}곳");
            }
            state = state with { StartChecked = true };
            World.SaveData.Set(ResearchSaveKey, state);
        }
        if (!state.LineageChecked && CurrentRulers() is { Count: > 0 } current)
        {
            // 계통 도입 전의 저장이거나 시나리오 표에 계통이 빠진 세력: 지금 군주로 한 번 채운다.
            state = techniqueStart.FillLineages(state, current);
            World.SaveData.Set(ResearchSaveKey, state);
        }
        // 계통 세력이 대표 기법(공통)을 이미 열어 두었으면 그 자리의 고유 기법을 연 것으로 바꾼다.
        if (techniqueBalance.WithUniqueSwaps(state) is var swapped && !ReferenceEquals(swapped, state))
        {
            state = swapped;
            World.SaveData.Set(ResearchSaveKey, state);
        }
        state = FillAiFoundings(state);
        // 앞 판(같은 실행에서 불러온 다른 저장)의 신병종 허용이 남지 않게 새 판마다 비우고 다시 건다.
        World.ClearForceSoldierTypes();
        soldierTypeForces.Clear();
        World.ClearForcePublicOrderBonus();
        orderRecoveryForces.Clear();
        World.ClearForceBuildingGuard();
        buildingGuardForces.Clear();
        RefreshTechniqueBonuses(state);
    }

    private void ApplyTechniqueIncome(in CityIncomeContext request, ref long adjustment)
    {
        var bonuses = techniqueBonuses;
        if (request.SessionId != World.SessionId || bonuses.Count == 0 ||
            request.ReadAffiliation().ForceId is not { } force ||
            !bonuses.TryGetValue(force, out var bonus))
            return;
        var kind = request.Kind switch
        {
            IncomeKind.Gold => TechniqueEffectKind.Gold,
            IncomeKind.Grain => TechniqueEffectKind.Grain,
            IncomeKind.Troops => TechniqueEffectKind.Troops,
            IncomeKind.Salary => TechniqueEffectKind.Salary,
            IncomeKind.GrainUpkeep => TechniqueEffectKind.GrainUpkeep,
            _ => (TechniqueEffectKind?)null,
        };
        if (kind is { } wanted && bonus.Percent(wanted) is var percent and not 0)
            adjustment += TechniqueBonus.Scale(request.Amount, percent);
    }

    // 화면 전투와 지도에서 셈하는 전투(AI 세력끼리, 위임)를 함께 본다. 부대의 세력은 이끄는 장수의 세력이다.
    private void ApplyTechniqueBattle(BattleStatRequest request)
    {
        var kind = request.Kind switch
        {
            BattleStatKind.Attack or BattleStatKind.MapAttack => TechniqueEffectKind.Attack,
            BattleStatKind.Defense or BattleStatKind.MapDefense => TechniqueEffectKind.Defense,
            BattleStatKind.Move => TechniqueEffectKind.Move,
            _ => (TechniqueEffectKind?)null,
        };
        if (kind is not { } wanted || techniqueBonuses.Count == 0 || SchemeUnitForce(request) is not { } force ||
            TechniqueBonusOf(force) is not { } bonus)
            return;
        int percent = wanted == TechniqueEffectKind.Move
            ? bonus.Percent(wanted)
            : bonus.BattlePercent(wanted, request.Self.Troop, request.Self.Defending, request.Tactic);
        if (percent != 0)
            request.Delta += TechniqueBonus.Scale(request.Amount, percent);
    }

    // 고급 연구 점수 가산(SchemeResearch.Execute·Advance 에 넘긴다).
    private int TechniqueResearchPercent(byte force, ResearchTrack track) =>
        TechniqueBonusOf(force)?.ResearchPercent(track.Base()) ?? 0;

    // 비책비축: 익힌 비책마다 더하는 재고 상한.
    private int SchemeStockBonus(byte force) => TechniqueBonusOf(force)?.SchemeStock ?? 0;

    private int SchemeStockLimit(byte force, SchemeDefinition scheme) => scheme.StockLimit + SchemeStockBonus(force);

    // 한실부흥: 비책 준비 목표치 가감(음수). 연구(모르는 비책 배우기)에는 붙지 않는다.
    private int PrepareGoalPercent(ResearchState state, byte force, bool prepare) =>
        prepare ? TechniqueBonusOf(force)?.MandatePercent(state.Techniques.GetValueOrDefault(force)?.Mandate ?? 0) ?? 0 : 0;

    // 분기 첫 달(1·4·7·10월)마다 한실부흥을 연 세력의 명분을 쌓는다.
    private static ResearchState AccrueMandate(ResearchState state, GameDate date,
        IReadOnlyDictionary<byte, TechniqueBonus> bonuses)
    {
        if (date.Month is not (1 or 4 or 7 or 10))
            return state;
        Dictionary<byte, TechniqueStock>? changed = null;
        foreach (var (force, stock) in state.Techniques)
            if (bonuses.GetValueOrDefault(force)?.HasMandate == true && stock.Mandate < TechniqueBonus.MandateMax)
                (changed ??= new(state.Techniques))[force] = stock with
                {
                    Mandate = Math.Min(TechniqueBonus.MandateMax, stock.Mandate + TechniqueBonus.MandatePerQuarter),
                };
        return changed is null ? state : state with { Techniques = changed };
    }

    // 달마다 한 번, 기법이 있는 세력의 도시 치안을 올린다(100 까지). 같은 달에 두 번 와도 한 번만 한다.
    // 멸망한 세력(도시가 없다)의 기법 기록을 지운다. 같은 번호로 다시 생기는 세력은 별개다.
    private void DropVanishedTechniques()
    {
        var rulers = CurrentRulers();
        if (rulers.Count == 0)
            return;
        var state = LoadResearch();
        var kept = TechniqueStartTable.DropVanished(state, rulers.Keys);
        foreach (byte gone in state.Techniques.Keys.Except(kept.Techniques.Keys))
            ProbeSchemeBattle($"멸망 세력 기법 기록 지움: 세력 {gone}");
        if (!ReferenceEquals(kept, state))
            World.SaveData.Set(ResearchSaveKey, kept);
        // 새로 생긴 창업 세력도 달마다 고른다.
        if (!ReferenceEquals(FillAiFoundings(kept), state))
            RefreshTechniqueBonuses(LoadResearch());
    }

    // 주인공이 군주인 세력(그 세력의 창업 기법은 주인공이 기법 화면에서 고른다). 아니면 null.
    private byte? ProtagonistLordForce()
    {
        var self = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        return World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read() is { ForceId: { } force, LordId: { } lord } &&
               lord == self ? force : null;
    }

    // 아직 고르지 않은 창업 세력의 고유 기법을 AI 가 정한다. 바뀌었으면 저장한다.
    private ResearchState FillAiFoundings(ResearchState state)
    {
        var filled = techniqueBalance.WithAiFoundings(state, CurrentRulers().Keys, ProtagonistLordForce());
        if (ReferenceEquals(filled, state))
            return state;
        foreach (var (force, stock) in filled.Techniques)
            if (stock.Founding is { } key && state.Techniques.GetValueOrDefault(force)?.Founding is null)
                ProbeSchemeBattle($"창업 고유 기법(AI): 세력 {force} {techniqueBalance.Techniques[key].Name}");
        World.SaveData.Set(ResearchSaveKey, filled);
        return filled;
    }

    private void ApplyTechniquePublicOrder(MonthChangedInfo _)
    {
        DropVanishedTechniques();
        if (World.Date is not { } date || techniqueBonuses.Count == 0)
            return;
        int month = date.Year * 12 + date.Month;
        if (World.SaveData.Get<int?>(TechniquePublicOrderKey) == month)
            return;
        World.SaveData.Set(TechniquePublicOrderKey, month);
        var research = LoadResearch();
        if (AccrueMandate(research, date, techniqueBonuses) is var accrued && !ReferenceEquals(accrued, research))
            World.SaveData.Set(ResearchSaveKey, accrued);
        for (ushort id = 1; id <= World.MaxCityId; id++)
        {
            if (World.TryGetCity(id) is not { } city ||
                city.GetComponent<CityAffiliationComponent>()!.Read().ForceId is not { } force ||
                TechniqueBonusOf(force)?.PublicOrder is not (> 0 and var amount))
                continue;
            var administration = city.GetComponent<CityAdministrationComponent>()!;
            uint order = administration.Get(CityValue.PublicOrder);
            if (order < 100)
                administration.Set(CityValue.PublicOrder, Math.Min(100u, order + (uint)amount));
        }
    }
}
