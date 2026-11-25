using System.Text.Json;
using System.Text.Json.Serialization;

namespace S8.Titles;

// 풍운 기법의 효과. 세력이 개방한 기법의 효과를 합쳐 도시 수입·전투 능력·연구 점수·치안에 더한다.
// 수치는 technique-balance.json 에서 읽는다(플레이어가 균형을 고칠 수 있게). 게임을 직접 읽지 않는다.

// SoldierType: 출진 편제에서 hid.dll 의 신병종(17 근위병, 18 친위대, 19 금위궁, 20 호표기)을 고를 수 있게 한다.
public enum TechniqueEffectKind { Gold, Grain, Troops, Salary, GrainUpkeep, Attack, Defense, Move, Research, PublicOrder, SoldierType }
public enum TechniqueTroop { All, Infantry, Cavalry, Archer, Ship }
public enum TechniqueSide { Any, Defending, Attacking }

// Percent: 백분율 가감. PublicOrder 는 Amount(달마다 도시마다 더하는 치안), SoldierType 은 Amount(병종 번호 17~20)를 쓴다.
// Troop·Side 는 공격·방어에, Track 은 연구에만 쓴다(Track 이 없으면 모든 고급 연구).
public sealed record TechniqueEffect(TechniqueEffectKind Kind, int Percent = 0, int Amount = 0,
    TechniqueTroop Troop = TechniqueTroop.All, TechniqueSide Side = TechniqueSide.Any, ResearchTrack? Track = null);

// Name 은 표를 손으로 고칠 때 기법을 알아보기 위한 표기이고 동작에는 쓰이지 않는다.
public sealed record TechniqueDefinition(string? Name, TechniqueEffect[] Effects);

public sealed class TechniqueBalance
{
    // 종류마다 여러 기법을 합친 최종 한도. 비용을 줄이는 종류(Salary·GrainUpkeep)는 음수 한도다.
    public Dictionary<TechniqueEffectKind, int> Limits { get; init; } = [];
    public Dictionary<string, TechniqueDefinition> Techniques { get; init; } = [];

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
        foreach (var (key, definition) in balance.Techniques)
        {
            if (definition?.Effects is null)
                throw new InvalidDataException($"{source}: 기법 {key} 에 effects 가 없습니다.");
            foreach (var effect in definition.Effects)
            {
                bool bad = effect.Kind switch
                {
                    TechniqueEffectKind.PublicOrder => effect.Amount is <= 0 or > 20,
                    TechniqueEffectKind.SoldierType => !TechniqueText.SoldierTypeNames.ContainsKey(effect.Amount),
                    _ => effect.Percent is < -90 or > 200 or 0,
                };
                if (bad)
                    throw new InvalidDataException($"{source}: 기법 {key} 의 {effect.Kind} 수치를 확인하세요 " +
                        "(치안은 amount 1~20, 신병종은 amount 17~20, 나머지는 percent -90~200, 0 제외).");
                if (effect.Track is not null && effect.Kind != TechniqueEffectKind.Research)
                    throw new InvalidDataException($"{source}: 기법 {key} 의 track 은 research 에만 씁니다.");
                if ((effect.Troop != TechniqueTroop.All || effect.Side != TechniqueSide.Any) &&
                    effect.Kind is not (TechniqueEffectKind.Attack or TechniqueEffectKind.Defense))
                    throw new InvalidDataException($"{source}: 기법 {key} 의 troop·side 는 attack·defense 에만 씁니다.");
            }
        }
        return balance;
    }

    // 손으로 고친 표의 오타(없는 효과 종류·항목)를 어느 파일 어디인지와 함께 알린다.
    internal static T Read<T>(string json, string source) where T : class
    {
        try
        {
            return JsonSerializer.Deserialize<T>(json, Options) ?? throw new InvalidDataException($"{source}: 내용이 비었습니다.");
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
    private readonly IReadOnlyDictionary<TechniqueEffectKind, int> limits;

    public TechniqueBonus(TechniqueBalance balance, IEnumerable<string> opened)
    {
        effects = [.. opened.Distinct().SelectMany(key =>
            balance.Techniques.GetValueOrDefault(key)?.Effects ?? [])];
        limits = balance.Limits;
    }

    public bool IsEmpty => effects.Length == 0;

    private int Clamp(TechniqueEffectKind kind, int total) =>
        limits.TryGetValue(kind, out int limit) ? limit < 0 ? Math.Max(total, limit) : Math.Min(total, limit) : total;

    public int Percent(TechniqueEffectKind kind) =>
        Clamp(kind, effects.Where(effect => effect.Kind == kind).Sum(effect => effect.Percent));

    // 공격·방어: troop 은 게임의 병종 번호(1~4 보병, 5~8 기병, 9~12 궁병, 13~16 배, 0 모름).
    public int BattlePercent(TechniqueEffectKind kind, byte troop, bool defending) =>
        Clamp(kind, effects.Where(effect => effect.Kind == kind && Fits(effect.Troop, troop) &&
            (effect.Side == TechniqueSide.Any || (effect.Side == TechniqueSide.Defending) == defending))
            .Sum(effect => effect.Percent));

    public int ResearchPercent(ResearchTrack track) =>
        Clamp(TechniqueEffectKind.Research, effects.Where(effect => effect.Kind == TechniqueEffectKind.Research &&
            (effect.Track is null || effect.Track == track)).Sum(effect => effect.Percent));

    // 출진 편제에 붙일 신병종 번호들.
    public IEnumerable<int> SoldierTypes =>
        effects.Where(effect => effect.Kind == TechniqueEffectKind.SoldierType).Select(effect => effect.Amount).Distinct();

    public int PublicOrder =>
        Clamp(TechniqueEffectKind.PublicOrder, effects.Where(effect => effect.Kind == TechniqueEffectKind.PublicOrder)
            .Sum(effect => effect.Amount));

    private static bool Fits(TechniqueTroop wanted, byte troop) => wanted switch
    {
        TechniqueTroop.All => true,
        // 17~20 은 hid.dll 신병종이다(17 근위병 보병, 18 친위대·20 호표기 기병, 19 금위궁 궁병).
        TechniqueTroop.Infantry => troop is >= 1 and <= 4 or 17,
        TechniqueTroop.Cavalry => troop is >= 5 and <= 8 or 18 or 20,
        TechniqueTroop.Archer => troop is >= 9 and <= 12 or 19,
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
    };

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

    // 설명판에 적는 한 줄. 효과 수치가 바뀌면 설명도 따라 바뀐다.
    public static string Describe(TechniqueEffect effect) => effect.Kind switch
    {
        TechniqueEffectKind.Gold => $"도시 금 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Grain => $"도시 군량 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Troops => $"도시 병력 수입 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Salary => $"장수 봉록 {Signed(effect.Percent)}%",
        TechniqueEffectKind.GrainUpkeep => $"병량 소비 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Attack => $"{Side(effect.Side)}{Troop(effect.Troop)}공격 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Defense => $"{Side(effect.Side)}{Troop(effect.Troop)}방어 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Move => $"부대 이동력 {Signed(effect.Percent)}%",
        TechniqueEffectKind.Research => $"{Track(effect.Track)} 점수 {Signed(effect.Percent)}%",
        TechniqueEffectKind.PublicOrder => $"매달 도시 치안 +{effect.Amount}",
        TechniqueEffectKind.SoldierType => $"출진 병종 「{SoldierTypeNames.GetValueOrDefault(effect.Amount)}」 편제",
        _ => effect.Kind.ToString(),
    };
}
