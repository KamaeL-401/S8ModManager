using S8.Scripting;

namespace S8.Titles;

// 구주의 번영 시설 한 단계(technique-facilities.json 한 줄). Existing 은 기존 도시 시설(성문 등 7종)의 증축,
// 아니면 건설형 특수 시설이다. Nodes 는 그 단계를 여는 기법(하나라도 열려 있으면 된다, Lv.1 신축은 없음).
// Feature 는 기존 시설 Lv.3 에서 생기는 기능 이름.
public sealed record TechniqueFacility(string Key, string Line, int Tier, string Name, string Previous,
    string Effect, int Gold, int Work, string[] Nodes, bool Existing = false, string? Feature = null);

public sealed record TechniqueFacilityTable(TechniqueFacility[] Facilities);

// 도시 건설 카드 한 장. Line 은 시설 계열(기존 시설은 원래 시설 이름), Built 는 완공 단계(기존 시설은 처음부터 1),
// Target 은 공사 중인 단계(없으면 0), Points 는 공사 진척, Operated 는 특수 시설을 마지막으로 「운용」한 달
// (연 × 12 + 월, 없으면 0).
public sealed record ConstructionSlot(string? Line = null, int Built = 0, int Target = 0, int Points = 0,
    int Operated = 0);

// 「운용」이 올리는 도시 값.
public enum OperationValue { Development, Commerce, PublicOrder, Defense, Technology, Grain, Gold, Conscripts }

// 완공 시설이 올리는 항목: 내정 다섯 값(그 도시 내정 실행의 오른 양)과 그 도시 비책(Scheme)·방책(Guard) 연구의 배정 진척.
// GrainUpkeep 은 거꾸로 그 도시 주둔 병력의 군량 소비를 그만큼 줄인다(군량고). Recruit 는 그 도시 장수의 징병 인원,
// CavalryCost·ShipCost·SiegeCost 는 그 도시 부대장 부대의 기병·함선·공성 병기 편제금 할인이다.
// OpeningMorale 은 비율이 아니라 그 도시 부대장 부대가 전투 첫날에 얻는 전의다(연병장, 11PK 의 훈련·기력을 옮긴 것).
public enum FacilityBoost
{
    Development, Commerce, PublicOrder, Defense, Technology, SchemeResearch, GuardResearch, GrainUpkeep, Recruit,
    CavalryCost, ShipCost, SiegeCost, OpeningMorale, DiplomacyGift, TavernReward,
}

// 도시 고유 시설(unique-facilities.json 한 줄). Kind 의 값에 Percent% 를 더한다: 금·군량은 그 도시 수입,
// 상업·개발·방어는 그 도시 그 내정의 오른 양, 징병은 그 도시 장수의 징병 인원, 기병·함선은 그 도시 부대장 부대의
// 편제금 할인. 건설·철거·증축은 없다.
public enum UniqueFacilityKind { Gold, Commerce, Grain, Development, Defense, Recruit, Cavalry, Ship }

public sealed record UniqueFacility(ushort City, string Key, string Folder, string Name, UniqueFacilityKind Kind,
    int Percent, string Effect);

public sealed record UniqueFacilityTable(UniqueFacility[] Facilities);

// 고를 수 있는 시설 한 단계. Locked 가 있으면 일람표에 보이되 고를 수 없다(잠금 이유).
public sealed record ConstructionOption(TechniqueFacility Facility, string? Locked);

// 도시마다 카드 다섯 장: 0 번은 특수 시설(건설형, 도시당 하나), 1~4 번은 기존 시설 일곱 가운데 넷의 증축.
// 공사는 기법·비책 연구처럼 진척을 쌓아 목표치에 닿으면 완공한다(2026-11-27 사용자 결정, 기획서의 내정 처리 횟수 대신).
public static class Construction
{
    public const int SlotCount = 5, SpecialSlot = 0;

    // 목표치 초안: 기획서의 공기 회수(2·3·4) × 비책 연구의 한 달 점수.
    public static int Goal(TechniqueFacility facility) => facility.Work * SchemeResearch.PointsPerMonth;

    public static ConstructionSlot[] Empty() => [.. Enumerable.Range(0, SlotCount).Select(_ => new ConstructionSlot())];

    public static ConstructionSlot[] SlotsOf(IReadOnlyDictionary<ushort, ConstructionSlot[]> cities, ushort city) =>
        cities.TryGetValue(city, out var slots) && slots.Length == SlotCount ? slots : Empty();

    // 카드 index 에서 고를 수 있는 시설. 공사 중이면 없다. 빈 카드는 특수(신축 Lv.1) 또는 다른 카드에 없는 기존 시설의
    // Lv.2, 놓인 카드는 같은 계열 다음 단계. opened 는 세력이 연 기법, name 은 기법 이름.
    // 도시당 동시 공사는 한 건이다(기획서 v0.2): 다른 카드가 공사 중이면 모든 줄이 그 공사를 까닭으로 잠긴다.
    public static IReadOnlyList<ConstructionOption> Options(IReadOnlyList<ConstructionSlot> slots, int index,
        IReadOnlyList<TechniqueFacility> facilities, IReadOnlySet<string> opened, Func<string, string> name,
        bool concurrent = false)
    {
        var slot = slots[index];
        if (slot.Target > 0)
            return [];

        bool existing = index != SpecialSlot;
        IEnumerable<TechniqueFacility> candidates = slot.Line is { } line
            ? facilities.Where(each => each.Existing == existing && each.Line == line && each.Tier == slot.Built + 1)
            : existing
                ? facilities.Where(each => each.Existing && each.Tier == 2 &&
                                           !slots.Where((_, other) => other != index)
                                           .Any(other => other.Line == each.Line))
                : facilities.Where(each => !each.Existing && each.Tier == 1);
        string? busy = Enumerable.Range(0, slots.Count).Where(other => !concurrent && Blocks(slots, index, other))
            .Select(other => Shown(slots[other], other != SpecialSlot, facilities) is { } building
                ? $"다른 공사({building.Name}) 진행 중" : "다른 공사 진행 중")
            .FirstOrDefault();

        return [.. candidates.Select(each => new ConstructionOption(each, busy ?? Locked(each, opened, name)))];
    }

    // 도시당 동시 공사 한 건(기획서 v0.2): 다른 카드가 공사 중이면 이 카드는 막힌다(건설 화면은 카드를 비활성으로 그린다).
    public static bool Blocked(IReadOnlyList<ConstructionSlot> slots, int index) =>
        Enumerable.Range(0, slots.Count).Any(other => Blocks(slots, index, other));

    private static bool Blocks(IReadOnlyList<ConstructionSlot> slots, int index, int other) =>
        other != index && slots[other].Target > 0;

    private static string? Locked(TechniqueFacility facility, IReadOnlySet<string> opened, Func<string, string> name) =>
        facility.Nodes.Length == 0 || facility.Nodes.Any(opened.Contains)
            ? null
            : string.Join(" 또는 ", facility.Nodes.Select(node => $"「{name(node)}」")) + " 미개방";

    // 카드 index 에 facility 공사를 시작한다. 기존 시설을 처음 놓으면 Lv.1 이 완공된 것으로 둔다.
    public static ConstructionSlot[] Start(IReadOnlyList<ConstructionSlot> slots, int index, TechniqueFacility facility)
    {
        var slot = slots[index];
        int built = slot.Line is null && facility.Existing ? 1 : slot.Built;
        return [.. slots.Select((each, other) =>
            other == index ? new ConstructionSlot(facility.Line, built, facility.Tier, 0) : each)];
    }

    // 도시 화면 시설 번호: 특수 시설은 빈 판(1), 기존 시설은 그 시설의 판(2 궁성 … 8 주점).
    public const byte SpareFacility = 1;

    private static readonly Dictionary<string, byte> ExistingFacility = new()
    {
        ["궁성"] = 2, ["농촌"] = 3, ["시장"] = 4, ["둔영"] = 5, ["공방"] = 6, ["성문"] = 7, ["주점"] = 8,
    };

    public static byte? FacilityNumber(int index, ConstructionSlot slot) =>
        index == SpecialSlot ? SpareFacility
        : slot.Line is { } line && ExistingFacility.TryGetValue(line, out byte number) ? number : null;

    // 「건설」 한 번의 진척(초안): 비책 연구의 공방 실행과 같은 꼴로 정치 / 세 번. 연계가 터지면 그 절반이 더 붙는다.
    public static int RunGain(int politics) => Math.Max(1, politics / SchemeResearch.ExecutionsPerMonth);

    public static int LinkGain(int gain) => gain / 2;

    // 공사 중인 단계의 시설과 목표치. 공사 중이 아니면 null.
    public static TechniqueFacility? Building(ConstructionSlot slot, int index,
        IReadOnlyList<TechniqueFacility> facilities) =>
        slot.Target > 0 ? Shown(slot, index != SpecialSlot, facilities) : null;

    // 목표치에 닿았다: 다음 달에 완공한다.
    public static bool Ready(ConstructionSlot slot, int index, IReadOnlyList<TechniqueFacility> facilities) =>
        Building(slot, index, facilities) is { } facility && slot.Points >= Goal(facility);

    public static ConstructionSlot[] Advance(IReadOnlyList<ConstructionSlot> slots, int index, int gain) =>
        [.. slots.Select((each, other) =>
            other == index && each.Target > 0 ? each with { Points = each.Points + gain } : each)];

    // 달이 바뀌었다: 목표치에 닿은 공사를 완공한다.
    public static ConstructionSlot[] Complete(IReadOnlyList<ConstructionSlot> slots,
        IReadOnlyList<TechniqueFacility> facilities) =>
        [.. slots.Select((each, index) =>
            Ready(each, index, facilities) ? each with { Built = each.Target, Target = 0, Points = 0 } : each)];

    // 도시 화면에 놓을 자리: 공사 중이면 「건설 중」 아이콘에 건설 명령(목표치에 닿았으면 흐림), 완공된 증축·특수 시설은
    // 그 단계의 아이콘(기존 시설은 원래 명령, 특수 시설은 「운용」). 기존 시설 Lv.1 은 자리를 두지 않는다.
    public const string BuildingIcon = "construction";
    public const string ReadyReason = "공사를 마쳤습니다. 다음 달에 완공됩니다.";
    public const string OperatedReason = "이번 달에는 이미 운용했습니다. 다음 달에 다시 운용할 수 있습니다.";

    // ── 완공한 특수 시설의 「운용」(2026-11-27 설계, 기획서 「특수 시설 운용」) ──
    // 한 달에 한 번, 내정 실행 한 번과 같은 값(행동력 60·금 10, 게임의 실행이 치른다)으로 그 계열의 도시 값을 한 번 올린다.
    // 기준량은 「건설」 한 번의 진척과 같은 정치 / 3, 단계에 따라 Lv.1 100% · Lv.2 125% · Lv.3 150%. 계열마다 기준량에
    // 곱하는 비율은 그 값의 크기에 맞춘다(치안은 0~100 이라 1/6, 군량·금·병역인구는 큰 값이라 몇 배).
    private static readonly Dictionary<string, (OperationValue Value, int Times, int Per)[]> Operations = new()
    {
        ["drill"] = [(OperationValue.Defense, 1, 1)],
        ["guard"] = [(OperationValue.PublicOrder, 1, 6)],
        ["farm"] = [(OperationValue.Development, 1, 1)],
        ["trade"] = [(OperationValue.Commerce, 1, 1)],
        ["granary"] = [(OperationValue.Grain, 20, 1)],
        ["barracks"] = [(OperationValue.Conscripts, 10, 1)],
        ["research"] = [(OperationValue.Technology, 1, 1)],
        ["plot"] = [(OperationValue.PublicOrder, 1, 8)],
        ["diplomacy"] = [(OperationValue.Gold, 5, 1)],
        ["siege"] = [(OperationValue.Defense, 1, 2), (OperationValue.Technology, 1, 2)],
    };

    // ── 완공 시설의 효과(기획서 v0.2 「시설 계열 10종」·「기존 도시 시설 7종」) ──
    // 효과는 지금 완공 단계의 값이다(증축 중에는 앞 단계 그대로, Lv.3 은 Lv.2 를 대체). 기존 시설 Lv.1 은 효과가 없다.
    // 같은 도시에서 같은 항목에 걸리는 건설 시설 가산은 합쳐 BoostCap 까지. 고유 시설 가산은 이 합 밖에서 더한다:
    // 기획서는 고유+건설 합 +20% 한도지만, 고유 시설을 25% 로 올린 결정(2026-11-27)과 부딪혀 2026-11-29 사용자가
    // 지금처럼 따로 더하기로 정했다.
    // 궁성: 기획서의 「지정 임무 하나」 대신 그 도시의 내정 다섯 값 모두에 건다(2026-11-28 사용자 결정, AllDomestic).
    // 외교부: 이 게임의 외교 금은 기본 비용이 아니라 상대에게 건네는 예물뿐이다(수도가 낸다). 그래서 그 도시가 내는
    // 예물 금만 깎고, 상대가 받는 금과 성사 판정은 그대로 둔다(2026-11-28 사용자 지시로 구현, recruitment_services.inl).
    // 연병장: 이 게임에는 훈련 내정이 없어 전투 첫날 전의로 옮겼다(2026-11-28 사용자 결정, 값 3·5·8 은 2026-11-29 확정).
    public const int BoostCap = 20;

    private static readonly Dictionary<string, (FacilityBoost Kind, int[] Percent)> Boosts = new()
    {
        ["guard"] = (FacilityBoost.PublicOrder, [10, 15, 20]),
        ["granary"] = (FacilityBoost.GrainUpkeep, [10, 15, 20]),
        ["barracks"] = (FacilityBoost.Recruit, [5, 8, 12]),
        ["farm"] = (FacilityBoost.Development, [8, 12, 16]),
        ["trade"] = (FacilityBoost.Commerce, [8, 12, 16]),
        ["research"] = (FacilityBoost.SchemeResearch, [10, 15, 20]),
        ["plot"] = (FacilityBoost.GuardResearch, [10, 15, 20]),
        ["siege"] = (FacilityBoost.SiegeCost, [5, 10, 15]),
        ["drill"] = (FacilityBoost.OpeningMorale, [3, 5, 8]),
        ["diplomacy"] = (FacilityBoost.DiplomacyGift, [5, 10, 15]),
        ["tavern"] = (FacilityBoost.TavernReward, [0, 10, 20]),
        ["gate"] = (FacilityBoost.Defense, [0, 10, 20]),
        ["camp"] = (FacilityBoost.PublicOrder, [0, 10, 20]),
        ["market"] = (FacilityBoost.Commerce, [0, 10, 20]),
        ["workshop"] = (FacilityBoost.Technology, [0, 10, 20]),
        ["village"] = (FacilityBoost.Development, [0, 10, 20]),
    };

    private static readonly Dictionary<string, int[]> AllDomestic = new() { ["palace"] = [0, 5, 10] };

    private static readonly FacilityBoost[] DomesticKinds =
    [
        FacilityBoost.Development, FacilityBoost.Commerce, FacilityBoost.PublicOrder, FacilityBoost.Defense,
        FacilityBoost.Technology,
    ];

    // 카드의 완공 단계 시설(공사 중이면 그 앞 단계). 기존 시설 Lv.1 처럼 표에 없으면 null.
    public static TechniqueFacility? Built(ConstructionSlot slot, int index,
        IReadOnlyList<TechniqueFacility> facilities) =>
        slot.Line is not { } line || slot.Built <= 0
            ? null
            : facilities.FirstOrDefault(each => each.Existing == (index != SpecialSlot) && each.Line == line &&
                                                each.Tier == slot.Built);

    // 한 도시의 항목별 시설 가산(%). 0 인 항목은 넣지 않는다.
    public static IReadOnlyDictionary<FacilityBoost, int> CityBoosts(IReadOnlyList<ConstructionSlot> slots,
        IReadOnlyList<TechniqueFacility> facilities)
    {
        var sums = new Dictionary<FacilityBoost, int>();
        void Add(FacilityBoost kind, int percent)
        {
            if (percent > 0)
                sums[kind] = Math.Min(BoostCap, sums.GetValueOrDefault(kind) + percent);
        }

        for (int index = 0; index < slots.Count; ++index)
        {
            if (Built(slots[index], index, facilities) is not { } facility)
                continue;

            string line = facility.Key.Split('-')[0];
            int tier = Math.Clamp(facility.Tier, 1, 3) - 1;
            if (Boosts.TryGetValue(line, out var boost))
                Add(boost.Kind, boost.Percent[tier]);
            if (AllDomestic.TryGetValue(line, out int[]? every))
                foreach (var kind in DomesticKinds)
                    Add(kind, every[tier]);
        }

        return sums;
    }

    public static int TierPercent(int tier) => tier >= 3 ? 150 : tier == 2 ? 125 : 100;

    // facility 를 정치 politics 인 주인공이 한 번 운용하면 올라가는 값(한도는 부르는 쪽이 자른다).
    public static IReadOnlyList<(OperationValue Value, int Amount)> Operation(TechniqueFacility facility,
        int politics) =>
        OperationOf(facility.Key.Split('-')[0], TierPercent(facility.Tier), politics);

    private static IReadOnlyList<(OperationValue Value, int Amount)> OperationOf(string line, int tierPercent,
        int politics)
    {
        int basis = RunGain(politics) * tierPercent / 100;
        return Operations.TryGetValue(line, out var parts)
            ? [.. parts.Select(part => (part.Value, Math.Max(1, (basis * part.Times + part.Per - 1) / part.Per)))]
            : [];
    }

    // ── 도시 고유 시설(기획서 v0.2 「도시별 고유 시설 배치표」, 2026-11-27 사용자 결정) ──
    // 빈 판(시설 1)을 특수 시설과 함께 쓰므로 고유 시설이 있는 도시는 특수 시설을 지을 수 없다. 대신 특수 시설 최고 단계보다
    // 낫게 둔다: 늘 걸린 효과는 Lv.3 최고치(+20%)를 넘는 값(표의 percent)이고, 「운용」은 Lv.3 의 150% 보다 큰 200% 다.
    // 고유 시설 가산은 건설 시설 가산의 합(BoostCap)과 따로 더한다.
    public const int UniqueOperationPercent = 200;
    public const string UniqueReserved = "고유 시설이 있는 도시라 특수 시설을 지을 수 없습니다.";

    // 운용이 올리는 값: 늘 걸린 효과와 같은 쪽(금은 접빈관, 상업은 교역소, 군량은 군량고, 개발은 농정소, 방어는
    // 연병장과 같은 비율).
    private static string UniqueOperationLine(UniqueFacilityKind kind) => kind switch
    {
        UniqueFacilityKind.Gold => "diplomacy", UniqueFacilityKind.Commerce => "trade",
        UniqueFacilityKind.Development => "farm", UniqueFacilityKind.Defense => "drill",
        UniqueFacilityKind.Recruit or UniqueFacilityKind.Cavalry or UniqueFacilityKind.Ship => "barracks",
        _ => "granary",
    };

    // 시설 가산으로 거는 고유 시설의 항목. 금·군량은 수입 쪽이라 없다.
    public static FacilityBoost? UniqueBoost(UniqueFacilityKind kind) => kind switch
    {
        UniqueFacilityKind.Commerce => FacilityBoost.Commerce,
        UniqueFacilityKind.Development => FacilityBoost.Development,
        UniqueFacilityKind.Defense => FacilityBoost.Defense, UniqueFacilityKind.Recruit => FacilityBoost.Recruit,
        UniqueFacilityKind.Cavalry => FacilityBoost.CavalryCost, UniqueFacilityKind.Ship => FacilityBoost.ShipCost,
        _ => null,
    };

    public static IReadOnlyList<(OperationValue Value, int Amount)> Operation(UniqueFacility facility, int politics) =>
        OperationOf(UniqueOperationLine(facility.Kind), UniqueOperationPercent, politics);

    public static string DescribeOperation(UniqueFacility facility, int politics) =>
        $"{facility.Name}: {facility.Effect}. 운용: " + string.Join(", ", Operation(facility, politics)
            .Select(part => $"{OperationValueName(part.Value)} +{part.Amount:N0}"))
            + ". 한 달에 한 번, 정치가 높을수록 큽니다.";

    // 고유 시설의 빈 판 자리. 운용한 달은 그 도시 특수 카드(0 번, 고유 시설 도시에서는 늘 비어 있다)의 Operated 에 적는다.
    public static CityFacilitySite UniqueSite(UniqueFacility facility, ConstructionSlot special, int month,
        string describe) =>
        special.Operated == month && month != 0
            ? new(facility.Key, CityFacilityMenu.OperateDisabled, OperatedReason)
            : new(facility.Key, CityFacilityMenu.Operate, describe);

    // 건설 카드와 기법 화면 그림에 쓰는 시설 꼴(그림 열쇠·이름·효과만 쓴다).
    public static TechniqueFacility AsFacility(UniqueFacility facility) =>
        new(facility.Key, "unique", 1, facility.Name, "", facility.Effect, 0, 0, []);

    public static string OperationValueName(OperationValue value) => value switch
    {
        OperationValue.Development => "개발", OperationValue.Commerce => "상업", OperationValue.PublicOrder => "치안",
        OperationValue.Defense => "방어", OperationValue.Technology => "기술", OperationValue.Grain => "군량",
        OperationValue.Gold => "금", _ => "병역인구",
    };

    public static string DescribeOperation(TechniqueFacility facility, int politics) =>
        $"{facility.Name} 운용: " + string.Join(", ", Operation(facility, politics)
            .Select(part => $"{OperationValueName(part.Value)} +{part.Amount:N0}"))
            + ". 한 달에 한 번, 정치가 높을수록 큽니다.";

    // 완공한 특수 시설이고 이번 달(month = 연 × 12 + 월)에 아직 운용하지 않았다.
    public static TechniqueFacility? Operable(ConstructionSlot slot, int index,
        IReadOnlyList<TechniqueFacility> facilities,
        int month) =>
        index == SpecialSlot && slot.Target == 0 && slot.Operated != month ? Shown(slot, false, facilities) : null;

    public static ConstructionSlot[] Operate(IReadOnlyList<ConstructionSlot> slots, int index, int month) =>
        [.. slots.Select((each, other) => other == index ? each with { Operated = month } : each)];

    // 도시 화면 자리. describe 는 「운용」 설명(주인공 정치로 센 값), month 는 이번 달.
    public static IEnumerable<(byte Facility, CityFacilitySite Site)> Sites(IReadOnlyList<ConstructionSlot> slots,
        IReadOnlyList<TechniqueFacility> facilities, int month = 0, Func<TechniqueFacility, string>? describe = null)
    {
        for (int index = 0; index < slots.Count; ++index)
        {
            var slot = slots[index];
            if (FacilityNumber(index, slot) is not { } number)
                continue;
            if (slot.Target > 0)
            {
                bool ready = Ready(slot, index, facilities);
                yield return (number, new(BuildingIcon,
                    ready ? CityFacilityMenu.ConstructionDisabled : CityFacilityMenu.Construction,
                    ready ? ReadyReason : null));
            }
            else if (Shown(slot, index != SpecialSlot, facilities) is { } built)
                yield return (number, index != SpecialSlot ? new(built.Key, CityFacilityMenu.Original)
                    : slot.Operated == month && month != 0
                    ? new(built.Key, CityFacilityMenu.OperateDisabled, OperatedReason)
                    : new(built.Key, CityFacilityMenu.Operate, describe?.Invoke(built)));
        }
    }

    // 카드의 지금 시설 단계(공사 중이면 짓는 단계, 아니면 완공 단계). 기존 시설 Lv.1 처럼 표에 없는 단계는 null.
    public static TechniqueFacility? Shown(ConstructionSlot slot, bool existing,
        IReadOnlyList<TechniqueFacility> facilities) =>
        slot.Line is not { } line
            ? null
            : facilities.FirstOrDefault(each => each.Existing == existing && each.Line == line &&
                                                each.Tier == (slot.Target > 0 ? slot.Target : slot.Built));
}
