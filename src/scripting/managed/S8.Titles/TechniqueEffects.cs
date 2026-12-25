using System.Text.Json;
using System.Text.Json.Serialization;

namespace S8.Titles;

// 풍운 기법의 효과. 세력이 개방한 기법의 효과를 합쳐 도시 수입·전투 능력·연구 점수·치안에 더한다.
// 수치는 technique-balance.json 에서 읽는다(플레이어가 균형을 고칠 수 있게). 게임을 직접 읽지 않는다.

// SoldierType: 출진 편제에서 공용 병종(17 근위병, 18 친위대, 19 금위궁, 20 호표기)을 고를 수 있게 한다.
// SchemeStock: 익힌 비책마다 재고 상한 +Amount. Mandate: 분기마다 세력 명분이 쌓이고, 명분에 따라 비책 준비 점수를 줄인다
// (Percent 는 가장 많이 줄이는 백분율, 음수). OrderRecovery: 치안이 Amount 미만인 도시에서 치안 명령으로 오르는 양
// +Percent%(더한 몫은 Amount 까지). BuildingGuard: 수비전에서 아군 방어시설이 받는 피해 -Percent%.
// PrivateShare: 징병으로 확정된 병사의 Percent% 를 그 도시의 사병 위명 장수들에게 나눈다(총량 보존). 장수마다 사병 상한은
// 그 장수 부대 병사 상한의 Amount%. PrivateIncomeShare: 계절 병사 수입의 Percent% 를 같은 규칙으로 나눈다(사병 상한은
// PrivateShare 의 Amount 를 따른다).
public enum TechniqueEffectKind
{
    Gold, Grain, Troops, Salary, GrainUpkeep, Attack, Defense, Move, Research, PublicOrder, SoldierType,
    SchemeStock, Mandate,
    OrderRecovery, BuildingGuard, PrivateShare, PrivateIncomeShare,
}

public enum TechniqueTroop { All, Infantry, Cavalry, Archer, Ship }
public enum TechniqueSide { Any, Defending, Attacking }

// Percent: 백분율 가감. PublicOrder 는 Amount(달마다 도시마다 더하는 치안), SoldierType 은 Amount(병종 번호 17~29)를 쓴다.
// Troop·Side·Tactics 는 공격·방어에, Track 은 연구에만 쓴다(Track 이 없으면 모든 고급 연구).
// Tactics 는 게임 전법 번호(효과 157 의 번호: 4 맹돌, 7 돌격 …)이고, 있으면 그 전법으로 싸울 때만 붙는다.
public sealed record TechniqueEffect(TechniqueEffectKind Kind, int Percent = 0, int Amount = 0,
    TechniqueTroop Troop = TechniqueTroop.All, TechniqueSide Side = TechniqueSide.Any, ResearchTrack? Track = null,
    int[]? Tactics = null);

// Name 은 표를 손으로 고칠 때 기법을 알아보기 위한 표기이고 동작에는 쓰이지 않는다.
// Lineage 가 있으면 세력 고유 기법이다: 그 계통 세력에서는 Replaces(공통 기법) 노드가 이 기법으로 바뀐다.
// 자리·선행은 그 노드 그대로이고, 그 노드를 선행으로 둔 기법은 이 기법으로 선행을 채운다.
// Art 는 기법 화면 그림 폴더(reform-bloom/unique/<Art>), Description 은 설명판 본문.
public sealed record TechniqueDefinition(string? Name, TechniqueEffect[] Effects, string? Lineage = null,
    string? Replaces = null, string? Art = null, string? Description = null);

public sealed class TechniqueBalance
{
    // 종류마다 여러 기법을 합친 최종 한도. 비용을 줄이는 종류(Salary·GrainUpkeep)는 음수 한도다.
    public Dictionary<TechniqueEffectKind, int> Limits { get; init; } = [];
    public Dictionary<string, TechniqueDefinition> Techniques { get; init; } = [];

    public SoldierDefinition[]? SoldierTypes { get; init; }
    public SoldierOverride[] SoldierOverrides { get; init; } = [];

    public static TechniqueBalance Empty { get; } = new();

    internal static readonly JsonSerializerOptions Options = new(JsonSerializerDefaults.Web)
    {
        UnmappedMemberHandling = JsonUnmappedMemberHandling.Disallow,
        AllowDuplicateProperties = false,
        Converters = { new JsonStringEnumConverter(JsonNamingPolicy.CamelCase, allowIntegerValues: false) },
    };

    public static TechniqueBalance Parse(string json, string source)
    {
        var balance = Read<TechniqueBalance>(json, source);
        SoldierOverride.Validate(balance.SoldierOverrides);
        if (balance.SoldierTypes is { } catalog)
            SoldierDefinition.Validate(catalog);

        foreach (var (key, definition) in balance.Techniques)
        {
            if (definition?.Effects is null)
                throw new InvalidDataException($"{source}: 기법 {key} 에 effects 가 없습니다.");
            if ((definition.Lineage is null) != (definition.Replaces is null) ||
                (definition.Lineage is not null &&
                    (definition.Art is null || !balance.Techniques.ContainsKey(definition.Replaces!) ||
                    balance.Techniques[definition.Replaces!].Lineage is not null)))
                throw new InvalidDataException(
                    $"{source}: 고유 기법 {key} 은 lineage·replaces(공통 기법)·art 를 함께 적습니다.");

            // 창업 세력만 여러 고유 기법 가운데 하나를 고른다. 같은 노드를 둘이 차지할 수는 없다.
            if (definition.Lineage is { } lineage && lineage != FounderLineage &&
                balance.Techniques.Count(entry => entry.Value.Lineage == lineage) > 1)
                throw new InvalidDataException($"{source}: 계통 {lineage} 의 고유 기법이 둘 이상입니다.");
            if (definition.Lineage is not null && balance.Techniques.Count(entry =>
                    entry.Value.Lineage == definition.Lineage && entry.Value.Replaces == definition.Replaces) > 1)
                throw new InvalidDataException(
                    $"{source}: 계통 {definition.Lineage} 의 고유 기법 둘이 같은 노드를 차지합니다.");

            foreach (var effect in definition.Effects)
            {
                bool bad = effect.Kind switch
                {
                    TechniqueEffectKind.PublicOrder => effect.Amount is <= 0 or > 20,
                    TechniqueEffectKind.SoldierType => effect.Amount >= 21 && balance.SoldierTypes != null
                        ? !balance.SoldierTypes.Any(row => row.Id == effect.Amount)
                        : !TechniqueText.SoldierTypeNames.ContainsKey(effect.Amount),
                    TechniqueEffectKind.SchemeStock => effect.Amount is <= 0 or > 3,
                    TechniqueEffectKind.Mandate => effect.Percent is >= 0 or < -50,
                    TechniqueEffectKind.OrderRecovery =>
                        effect.Percent is <= 0 or > 100 || effect.Amount is <= 0 or > 100,
                    TechniqueEffectKind.BuildingGuard => effect.Percent is <= 0 or > 90,
                    TechniqueEffectKind.PrivateShare =>
                        effect.Percent is <= 0 or > 50 || effect.Amount is <= 0 or > 100,
                    TechniqueEffectKind.PrivateIncomeShare => effect.Percent is <= 0 or > 50,
                    _ => effect.Percent is < -90 or > 200 or 0,
                };

                if (bad)
                    throw new InvalidDataException($"{source}: 기법 {key} 의 {effect.Kind} 수치를 확인하세요 " +
                        "(치안은 amount 1~20, 병종은 표의 번호, 비책 재고는 amount 1~3, 명분은 percent -50~-1, " +
                        "치안 회복은 percent 1~100·amount(상한) 1~100, 방어시설은 percent 1~90, " +
                        "사병 배분은 percent 1~50·amount(상한 %) 1~100, " +
                        "나머지는 percent -90~200, 0 제외).");
                if (effect.Track is not null && effect.Kind != TechniqueEffectKind.Research)
                    throw new InvalidDataException($"{source}: 기법 {key} 의 track 은 research 에만 씁니다.");
                if ((effect.Troop != TechniqueTroop.All || effect.Side != TechniqueSide.Any ||
                    effect.Tactics is not null) &&
                    effect.Kind is not (TechniqueEffectKind.Attack or TechniqueEffectKind.Defense))
                    throw new InvalidDataException(
                        $"{source}: 기법 {key} 의 troop·side·tactics 는 attack·defense 에만 씁니다.");
                if (effect.Tactics is { } tactics &&
                    (tactics.Length == 0 || tactics.Any(tactic => tactic is < 1 or > 255)))
                    throw new InvalidDataException($"{source}: 기법 {key} 의 tactics 는 전법 번호(1~255) 목록입니다.");
            }
        }

        return balance;
    }

    // 시나리오 표에 계통이 없는 세력(창업 세력 등)의 계통. 후보 고유 기법 가운데 하나를 고른다
    // (주인공이 군주이면 기법 화면에 처음 들어갈 때, 아니면 AI 가 정한다).
    public const string FounderLineage = "founder";

    public static string LineageOf(TechniqueStock? stock) => stock?.Lineage ?? FounderLineage;

    public IReadOnlyList<KeyValuePair<string, TechniqueDefinition>> FounderCandidates =>
        [.. Techniques.Where(entry => entry.Value.Lineage == FounderLineage)
            .OrderBy(entry => entry.Key, StringComparer.Ordinal)];

    // 세력이 기법 화면에서 보는 고유 기법들. 창업 세력은 고른 것 하나뿐이고, 아직 고르지 않았으면 없다.
    public IReadOnlyList<KeyValuePair<string, TechniqueDefinition>> UniquesFor(TechniqueStock? stock)
    {
        string lineage = LineageOf(stock);
        var all = Techniques.Where(entry => entry.Value.Lineage == lineage).ToArray();
        if (lineage != FounderLineage)
            return all;

        // 고르기 전의 저장에서 후보를 이미 열었으면 그것을 고른 것으로 본다.
        return [.. all.Where(entry => entry.Key == stock?.Founding ||
                                      (stock?.Founding is null && stock?.Opened?.Contains(entry.Key) == true)).Take(1)];
    }

    // 창업 세력이 아직 고르지 않았는가(후보가 있을 때만).
    public bool NeedsFounding(TechniqueStock? stock) =>
        LineageOf(stock) == FounderLineage && FounderCandidates.Count > 0 && UniquesFor(stock).Count == 0;

    // 창업 세력의 고유 기법을 정한다. 이미 정했거나 창업 세력이 아니거나 후보가 아니면 그대로 돌려준다.
    public ResearchState WithFounding(ResearchState state, byte force, string key)
    {
        var stock = state.Techniques.GetValueOrDefault(force);
        if (!NeedsFounding(stock) || FounderCandidates.All(entry => entry.Key != key))
            return state;
        return state with { Techniques =
            new(state.Techniques) { [force] = (stock ?? new TechniqueStock()) with { Founding = key } } };
    }

    // AI 의 선택: 세력 번호로 후보를 고루 나눈다(같은 판에서 늘 같다).
    public string? AiFounding(byte force) =>
        FounderCandidates is { Count: > 0 } candidates ? candidates[force % candidates.Count].Key : null;

    // 아직 고르지 않은 창업 세력에 AI 의 선택을 넣는다. skip(주인공이 군주인 세력)은 주인공이 고르도록 둔다.
    public ResearchState WithAiFoundings(ResearchState state, IEnumerable<byte> forces, byte? skip)
    {
        foreach (byte force in forces)
            if (force != skip && AiFounding(force) is { } key)
                state = WithFounding(state, force, key);
        return state;
    }

    // 같은 계통에서 이 기법과 함께 열 수 없는 고유 기법들(창업 세력의 다른 후보).
    public string[] RivalsOf(string key) =>
        Techniques.GetValueOrDefault(key)?.Lineage is { } lineage
            ? [.. Techniques.Where(entry => entry.Value.Lineage == lineage && entry.Key != key)
                .Select(entry => entry.Key)]
            : [];

    // 계통의 고유 기법(없거나 고를 후보가 여럿이면 null).
    public KeyValuePair<string, TechniqueDefinition>? UniqueOf(string? lineage) =>
        lineage is null ? null
        : Techniques.Where(entry => entry.Value.Lineage == lineage).ToArray() is { Length: 1 } one
            ? one[0] : null;

    // 계통 세력이 바뀐 노드의 공통 기법을 이미 연 기록(시작 표·계통 도입 전 저장)은 고유 기법을 연 것으로 바꾼다.
    // 창업 세력은 고를 후보가 여럿이라 바꾸지 않는다.
    public ResearchState WithUniqueSwaps(ResearchState state)
    {
        Dictionary<byte, TechniqueStock>? changed = null;
        foreach (var (force, stock) in state.Techniques)
        {
            if (UniqueOf(stock.Lineage) is not { } unique || stock.Opened is not { } opened ||
                !opened.Contains(unique.Value.Replaces!))
                continue;
            var swapped = opened.Where(key => key != unique.Key)
                .Select(key => key == unique.Value.Replaces ? unique.Key : key).ToArray();
            (changed ??= new(state.Techniques))[force] = stock with { Opened = swapped };
        }

        return changed is null ? state : state with { Techniques = changed };
    }

    // 손으로 고친 표의 오타(없는 효과 종류·항목)를 어느 파일 어디인지와 함께 알린다.
    internal static T Read<T>(string json, string source) where T : class
    {
        try
        {
            return JsonSerializer.Deserialize<T>(json, Options) ??
                throw new InvalidDataException($"{source}: 내용이 비었습니다.");
        }
        catch (JsonException error)
        {
            throw new InvalidDataException($"{source}: {error.Path} 를 읽지 못했습니다({error.Message}).", error);
        }
    }

    public static TechniqueBalance Load(string path) => Parse(File.ReadAllText(path), path);
}

// 한 세력이 개방한 기법의 효과 모음. 게임의 계산 콜백(작업자 스레드)에서 읽으므로 만든 뒤 바꾸지 않는다.
public sealed class TechniqueBonus
{
    private readonly TechniqueEffect[] effects;
    private readonly SoldierDefinition[]? soldiers;
    private readonly IReadOnlyDictionary<TechniqueEffectKind, int> limits;

    public TechniqueBonus(TechniqueBalance balance, IEnumerable<string> opened)
    {
        effects = [.. opened.Distinct().SelectMany(key =>
            balance.Techniques.GetValueOrDefault(key)?.Effects ?? [])];
        limits = balance.Limits;
        soldiers = balance.SoldierTypes;
    }

    public bool IsEmpty => effects.Length == 0;

    private int Clamp(TechniqueEffectKind kind, int total) =>
        limits.TryGetValue(kind, out int limit) ? limit < 0 ? Math.Max(total, limit) : Math.Min(total, limit) : total;

    public int Percent(TechniqueEffectKind kind) =>
        Clamp(kind, effects.Where(effect => effect.Kind == kind).Sum(effect => effect.Percent));

    // 공격·방어: troop 은 게임의 병종 번호(1~4 보병, 5~8 기병, 9~12 궁병, 13~16 배, 0 모름).
    // tactic 은 이 교전의 전법 번호(0 = 일반 공격).
    public int BattlePercent(TechniqueEffectKind kind, byte troop, bool defending, int tactic = 0) =>
        Clamp(kind, effects.Where(effect => effect.Kind == kind && Fits(effect.Troop, troop) &&
            (effect.Side == TechniqueSide.Any || (effect.Side == TechniqueSide.Defending) == defending) &&
            (effect.Tactics is null || effect.Tactics.Contains(tactic)))
            .Sum(effect => effect.Percent));

    public int ResearchPercent(ResearchTrack track) =>
        Clamp(TechniqueEffectKind.Research, effects.Where(effect => effect.Kind == TechniqueEffectKind.Research &&
            (effect.Track is null || effect.Track == track)).Sum(effect => effect.Percent));

    // 출진 편제에 붙일 신병종 번호들.
    public IEnumerable<int> SoldierTypes =>
        effects.Where(effect => effect.Kind == TechniqueEffectKind.SoldierType).Select(effect => effect.Amount)
        .Distinct();

    public int PublicOrder =>
        Clamp(TechniqueEffectKind.PublicOrder, effects.Where(effect => effect.Kind == TechniqueEffectKind.PublicOrder)
            .Sum(effect => effect.Amount));

    // 익힌 비책마다 더하는 재고 상한.
    public int SchemeStock =>
        Clamp(TechniqueEffectKind.SchemeStock, effects.Where(effect => effect.Kind == TechniqueEffectKind.SchemeStock)
            .Sum(effect => effect.Amount));

    public bool HasMandate => effects.Any(effect => effect.Kind == TechniqueEffectKind.Mandate);

    // 명분(0~100)에 따른 비책 준비 점수 가감(음수). 명분 MandateStep 마다 1%, 기법이 정한 만큼까지.
    public int MandatePercent(int mandate) =>
        HasMandate ? Math.Max(Percent(TechniqueEffectKind.Mandate),
            -(Math.Clamp(mandate, 0, MandateMax) / MandateStep)) : 0;

    public const int MandateMax = 100, MandateStep = 20, MandatePerQuarter = 5;

    // 치안 명령 회복 가산(비율 %, 상한). 여러 개면 비율은 더하고 상한은 가장 높은 것.
    public (int Percent, int Ceiling) OrderRecovery =>
        effects.Where(effect => effect.Kind == TechniqueEffectKind.OrderRecovery).ToArray() is { Length: > 0 } found
            ? (Clamp(TechniqueEffectKind.OrderRecovery, found.Sum(effect => effect.Percent)),
                found.Max(effect => effect.Amount))
            : (0, 0);

    // 수비전 방어시설 피해 감소율(%, 양수). 여러 개면 더하고 한도를 넘지 않는다.
    public int BuildingGuard =>
        Math.Min(90, Clamp(TechniqueEffectKind.BuildingGuard,
            effects.Where(effect => effect.Kind == TechniqueEffectKind.BuildingGuard)
            .Sum(effect => effect.Percent)));

    // 징병 사병 배분(배분 %, 사병 상한 = 부대 병사 상한의 %). 여러 개면 가장 큰 값. 없으면 (0, 0).
    public (int Percent, int CapacityPercent) PrivateShare =>
        effects.Where(effect => effect.Kind == TechniqueEffectKind.PrivateShare).ToArray() is { Length: > 0 } found
            ? (found.Max(effect => effect.Percent), found.Max(effect => effect.Amount))
            : (0, 0);

    // 계절 병사 수입 사병 배분 %. 여러 개면 가장 큰 값. 없으면 0.
    public int PrivateIncomeShare =>
        effects.Where(effect => effect.Kind == TechniqueEffectKind.PrivateIncomeShare).Select(effect => effect.Percent)
            .DefaultIfEmpty(0).Max();

    private bool Fits(TechniqueTroop wanted, byte troop)
    {
        if (soldiers != null && troop >= 21 && troop - 21 < soldiers.Length)
            troop = (byte)soldiers[troop - 21].Base;
        return FitsBase(wanted, troop);
    }

    private static bool FitsBase(TechniqueTroop wanted, byte troop) => wanted switch
    {
        TechniqueTroop.All => true,
        // 17~20 은 공용 병종이다(17 근위병 보병, 18 친위대·20 호표기 기병, 19 금위궁 궁병). 21 부터는 모드 병종:
        // 21 서량철기·25 오환돌기 기병, 22 청주병·23 대극사·24 단양병 보병, 26 원융노병 궁병.
        TechniqueTroop.Infantry => troop is >= 1 and <= 4 or 17 or 22 or 23 or 24,
        TechniqueTroop.Cavalry => troop is >= 5 and <= 8 or 18 or 20 or 21 or 25,
        TechniqueTroop.Archer => troop is >= 9 and <= 12 or 19 or 26,
        TechniqueTroop.Ship => troop is >= 13 and <= 16,
        _ => false,
    };

    // 값에 백분율을 적용한 가감. 0 쪽으로 버린다.
    public static long Scale(long amount, int percent) => amount * percent / 100;
}

public static class TechniqueText
{
    public static readonly IReadOnlyDictionary<int, string> SoldierTypeNames = new Dictionary<int, string>
    {
        [17] = "근위병", [18] = "친위대", [19] = "금위궁", [20] = "호표기",
        [21] = "서량철기", [22] = "청주병", [23] = "대극사", [24] = "단양병", [25] = "오환돌기", [26] = "원융노병",
    };

    // 공용 병종(17~20)은 독립 실행에서 풍운이, 병용 시 통합치트가 채운다.
    public static bool IsHidSoldierType(int type) => type is >= 17 and <= 20;

    private static string Troop(TechniqueTroop troop) => troop switch
    {
        TechniqueTroop.Infantry => "보병 ",
        TechniqueTroop.Cavalry => "기병 ",
        TechniqueTroop.Archer => "궁병 ",
        TechniqueTroop.Ship => "수군 ",
        _ => "",
    };

    private static string Side(TechniqueSide side) => side switch
    {
        TechniqueSide.Defending => "수비 시 ",
        TechniqueSide.Attacking => "공격 시 ",
        _ => "",
    };

    private static string Track(ResearchTrack? track) => track switch
    {
        ResearchTrack.Scheme => "비책 연구",
        ResearchTrack.Guard => "방책 연구",
        ResearchTrack.Technique => "공방 연구",
        _ => "고급 연구",
    };

    private static string Signed(int value) => value > 0 ? $"+{value}" : value.ToString();

    // 게임 전법 번호 1~35 의 이름(효과 157 의 번호 순서).
    private static readonly string[] TacticNames =
    [
        "강격", "난격", "교란", "맹돌", "창금", "연격", "돌격", "급습", "기사", "차현",
        "제사", "난사", "화시", "원사", "시람", "화전", "난전", "연환", "돌관", "폭선",
        "열화", "격류", "낙석", "요격", "동토", "분기", "고무", "매성", "치료", "천계",
        "풍변", "천변", "요술", "환술", "낙뢰",
    ];

    private static string Tactics(int[]? tactics) => tactics is null ? "" :
        // 게임 글꼴에 가운뎃점이 없어(점 두 개로 보인다) 빗금으로 잇는다.
        string.Join("/",
            tactics.Select(tactic => tactic <= TacticNames.Length ? TacticNames[tactic - 1] : $"전법{tactic}")) + " ";

    // 설명판에 적는 한 줄. 효과 수치가 바뀌면 설명도 따라 바뀐다.
    public static string Describe(TechniqueEffect effect) => Describe(effect, null);

    public static string Describe(TechniqueEffect effect, SoldierDefinition[]? soldiers) => effect.Kind switch
    {
        TechniqueEffectKind.Gold => $"도시 금 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Grain => $"도시 군량 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Troops => $"도시 병력 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Salary => $"장수 봉록 {Signed(effect.Percent)}%",
        TechniqueEffectKind.GrainUpkeep => $"병량 소비 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Attack =>
            $"{Side(effect.Side)}{Troop(effect.Troop)}{Tactics(effect.Tactics)}공격 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Defense =>
            $"{Side(effect.Side)}{Troop(effect.Troop)}{Tactics(effect.Tactics)}방어 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Move => $"부대 이동력 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Research => $"{Track(effect.Track)} 점수 {Signed(effect.Percent)}%",
        TechniqueEffectKind.PublicOrder => $"매달 도시 치안 +{effect.Amount}",
        TechniqueEffectKind.SoldierType =>
            $"출진 병종 「{soldiers?.FirstOrDefault(row => row.Id == effect.Amount)?.Name ?? SoldierTypeNames.GetValueOrDefault(effect.Amount)}」 편제",
        TechniqueEffectKind.SchemeStock => $"익힌 비책마다 재고 상한 +{effect.Amount}",
        TechniqueEffectKind.Mandate =>
            $"분기마다 명분 +{TechniqueBonus.MandatePerQuarter}(최대 {TechniqueBonus.MandateMax}), " +
            $"명분 {TechniqueBonus.MandateStep}마다 비책 준비 점수 -1%(최대 {effect.Percent}%)",
        TechniqueEffectKind.OrderRecovery =>
            $"치안 {effect.Amount} 미만에서 치안 회복량 +{effect.Percent}%({effect.Amount}까지)",
        TechniqueEffectKind.BuildingGuard => $"수비전 아군 방어시설 피해 -{effect.Percent}%",
        TechniqueEffectKind.PrivateShare =>
            $"징병의 {effect.Percent}%를 사병 위명 장수에게 배분(부대 병력의 {effect.Amount}%까지)",
        TechniqueEffectKind.PrivateIncomeShare => $"계절 병사 수입의 {effect.Percent}%를 사병 위명 장수에게 배분",
        _ => effect.Kind.ToString(),
    };
}
