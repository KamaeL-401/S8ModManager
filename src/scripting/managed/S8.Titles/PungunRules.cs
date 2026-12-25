using System.Text.Json;
using System.Text.Json.Serialization;

namespace S8.Titles;

// 난세의 암류의 연구·공방·비책 수치(rules.json). 환경설정 「풍운」 탭에서 고친 값은 settings.user.json 이 덮는다.
// 게임의 계산 콜백(작업자 스레드)에서도 읽으므로 통째로 바꿔 끼우고, 만든 뒤에는 고치지 않는다.
public sealed record PungunRules(PungunRules.ResearchRules Research, PungunRules.WorkshopRules Workshop,
    PungunRules.SchemeRules Schemes, PungunRules.NightRules? Night = null, PungunRules.CampaignRules? Campaign = null,
    int CouncilEventPercent = 20)
{
    // 인공지능 전역 선포. 정기 평정 달(1·4·7·10월)마다 한 번 이 확률로 굴린다.
    public sealed record CampaignRules(int DeclarePercent = 20);
    public CampaignRules CampaignOrDefault => Campaign ?? new();

    // 바람이 가는 길의 밤. 옛 rules.json·개인값에는 없을 수 있다.
    public sealed record NightRules(int CallPercent = 20);
    public NightRules NightOrDefault => Night ?? new();

    public sealed record ResearchRules(long RequiredTechnology = 2000, int PointsPerMonth = 160, int MaxResearchers = 2,
        int MaxTechniqueCities = 3, int InventorBonusPercent = 20);

    public sealed record WorkshopRules(int MaxProducingCities = 3, int JobsPerForce = 2);

    public sealed record SchemeRules(int PlunderPercent = 20, int RabblePercent = 50, int WealthPercent = 10,
        int GranaryPercent = 20, int ThrongPercent = 20, int RallyPercent = 10, int ChainPercent = 50,
        int ReuseMonths = 3, int LoyaltyLoss = 3, int LoyaltyRecoveryMonths = 3, int ReportLevel = 1);

    public static PungunRules Default { get; } = new(new(), new(), new());

    private static volatile PungunRules current = Default;
    public static PungunRules Current { get => current; set => current = value; }

    private static readonly JsonSerializerOptions Options = new(JsonSerializerDefaults.Web)
    {
        UnmappedMemberHandling = JsonUnmappedMemberHandling.Disallow,
        AllowDuplicateProperties = false,
    };

    public static PungunRules Parse(string json, string source)
    {
        PungunRules? rules;
        try
        {
            rules = JsonSerializer.Deserialize<PungunRules>(json, Options);
        }
        catch (JsonException error)
        {
            throw new InvalidDataException($"{source}: {error.Message}", error);
        }

        if (rules?.Research is not { } research || rules.Workshop is not { } workshop ||
            rules.Schemes is not { } schemes)
            throw new InvalidDataException($"{source}: research, workshop, schemes 가 모두 있어야 합니다.");
        if (research is not { RequiredTechnology: >= 0 and <= 2000, PointsPerMonth: > 0, MaxResearchers: > 0,
            MaxTechniqueCities: > 0,
                InventorBonusPercent: >= 0 })
            throw new InvalidDataException($"{source}: 연구 수치를 확인하세요.");
        if (workshop is not { MaxProducingCities: > 0, JobsPerForce: > 0 })
            throw new InvalidDataException($"{source}: 공방 수치를 확인하세요.");

        int[] percents = [schemes.PlunderPercent, schemes.RabblePercent, schemes.WealthPercent, schemes.GranaryPercent,
            schemes.ThrongPercent, schemes.RallyPercent, schemes.ChainPercent];
        if (percents.Any(percent => percent is < 0 or > 100) || schemes.ReuseMonths < 1 ||
            schemes.LoyaltyLoss is < 0 or > 100 ||
            schemes.LoyaltyRecoveryMonths < 1 || schemes.ReportLevel is < 0 or > 3)
            throw new InvalidDataException($"{source}: 비책 수치를 확인하세요(비율 0~100, 재사용·회복 1개월 이상).");
        if (rules.Night is { CallPercent: < 0 or > 50 })
            throw new InvalidDataException($"{source}: 야간 호출 확률은 0~50 이어야 합니다.");
        if (rules.Campaign is { DeclarePercent: < 0 or > 50 })
            throw new InvalidDataException($"{source}: 전역 선포 확률은 0~50 이어야 합니다.");
        if (rules.CouncilEventPercent is < 5 or > 30 || rules.CouncilEventPercent % 5 != 0)
            throw new InvalidDataException($"{source}: 평정 사건 확률은 5부터 30까지 5 단위로 설정하세요.");

        return rules;
    }
}
