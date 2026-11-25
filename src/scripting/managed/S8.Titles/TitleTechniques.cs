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

    private void RegisterTechniques()
    {
        techniqueBalance = TechniqueBalance.Load(Asset("technique-balance.json"));
        hidSoldierTypes = HidSoldierTypesEnabled(Context.GameDirectory);
        var requires = CouncilReformNodes().ToDictionary(node => node.Key, node => node.Requires);
        foreach (string key in requires.Keys.Where(key => !techniqueBalance.Techniques.ContainsKey(key)))
            System.Diagnostics.Trace.WriteLine($"[풍운] 기법 {key} 의 효과가 technique-balance.json 에 없습니다.");
        techniqueStart = TechniqueStartTable.Parse(File.ReadAllText(Asset("technique-start.json")),
            Asset("technique-start.json"), requires);
        World.SessionStarted += OnTechniqueSession;
        World.CityIncomeRequested += ApplyTechniqueIncome;
        World.BattleStatRequested += ApplyTechniqueBattle;
        World.MonthChanged += ApplyTechniquePublicOrder;
        if (World.SessionId != 0)
            OnTechniqueSession(World.SessionId);
    }

    private void UnregisterTechniques()
    {
        World.SessionStarted -= OnTechniqueSession;
        World.CityIncomeRequested -= ApplyTechniqueIncome;
        World.BattleStatRequested -= ApplyTechniqueBattle;
        World.MonthChanged -= ApplyTechniquePublicOrder;
        techniqueBonuses = new Dictionary<byte, TechniqueBonus>();
        if (soldierTypeForces.Count > 0)
            World.ClearForceSoldierTypes();
        soldierTypeForces.Clear();
    }

    // 게임 폴더의 hid.dll(삼국지8 리메이크 PK 편집기) 설정에서 신병종(bBattleUnit)이 켜져 있는가.
    private static bool HidSoldierTypesEnabled(string gameDirectory)
    {
        string config = Path.Combine(gameDirectory, "S8RPK_cheat_config.json");
        if (!File.Exists(Path.Combine(gameDirectory, "hid.dll")) || !File.Exists(config))
            return false;
        try
        {
            using var document = System.Text.Json.JsonDocument.Parse(File.ReadAllText(config));
            return document.RootElement.TryGetProperty("bBattleUnit", out var value) &&
                   value.ValueKind == System.Text.Json.JsonValueKind.True;
        }
        catch (System.Text.Json.JsonException)
        {
            return false;
        }
    }

    private void RefreshTechniqueBonuses(ResearchState state)
    {
        var bonuses = state.Techniques
            .Select(entry => (entry.Key, Bonus: new TechniqueBonus(techniqueBalance, entry.Value.Opened ?? [])))
            .Where(entry => !entry.Bonus.IsEmpty)
            .ToDictionary(entry => entry.Key, entry => entry.Bonus);
        techniqueBonuses = bonuses;
        if (!hidSoldierTypes)
            return;
        // 신병종을 연 세력만 알리고, 더는 없는 세력은 지운다.
        var current = new HashSet<byte>();
        foreach (var (force, bonus) in bonuses)
            if (bonus.SoldierTypes.Any())
            {
                World.SetForceSoldierTypes(force, bonus.SoldierTypes);
                current.Add(force);
            }
        foreach (byte gone in soldierTypeForces.Except(current))
            World.SetForceSoldierTypes(gone, []);
        soldierTypeForces.Clear();
        soldierTypeForces.UnionWith(current);
    }

    private TechniqueBonus? TechniqueBonusOf(byte force) => techniqueBonuses.GetValueOrDefault(force);

    // 지금 판의 세력과 그 군주(도시를 가진 세력만).
    private Dictionary<byte, ushort> CurrentRulers()
    {
        var rulers = new Dictionary<byte, ushort>();
        for (ushort id = 1; id <= 51; id++)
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
        // 앞 판(같은 실행에서 불러온 다른 저장)의 신병종 허용이 남지 않게 새 판마다 비우고 다시 건다.
        if (hidSoldierTypes)
            World.ClearForceSoldierTypes();
        soldierTypeForces.Clear();
        RefreshTechniqueBonuses(state);
    }

    private void ApplyTechniqueIncome(CityIncomeRequest request)
    {
        if (request.SessionId != World.SessionId || World.TryGetCity(request.CityId) is not { } city ||
            city.GetComponent<CityAffiliationComponent>()!.Read().ForceId is not { } force ||
            TechniqueBonusOf(force) is not { } bonus)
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
            request.Delta += TechniqueBonus.Scale(request.Amount, percent);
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
            : bonus.BattlePercent(wanted, request.Self.Troop, request.Self.Defending);
        if (percent != 0)
            request.Delta += TechniqueBonus.Scale(request.Amount, percent);
    }

    // 고급 연구 점수 가산(SchemeResearch.Execute·Advance 에 넘긴다).
    private int TechniqueResearchPercent(byte force, ResearchTrack track) =>
        TechniqueBonusOf(force)?.ResearchPercent(track) ?? 0;

    // 달마다 한 번, 기법이 있는 세력의 도시 치안을 올린다(100 까지). 같은 달에 두 번 와도 한 번만 한다.
    private void ApplyTechniquePublicOrder(MonthChangedInfo _)
    {
        if (World.Date is not { } date || techniqueBonuses.Count == 0)
            return;
        int month = date.Year * 12 + date.Month;
        if (World.SaveData.Get<int?>(TechniquePublicOrderKey) == month)
            return;
        World.SaveData.Set(TechniquePublicOrderKey, month);
        for (ushort id = 1; id <= 51; id++)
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
