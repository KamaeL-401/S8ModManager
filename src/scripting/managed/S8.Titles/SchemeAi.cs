namespace S8.Titles;

// 난세의 암류 2단계: AI 세력의 비책 연구·준비·사용 판단(기획서 v0.3 10장).
// AI 는 플레이어와 같은 검사·비용·재고·재사용 기간을 쓴다. 게임을 읽지 않고 후보를 받아 고르기만 한다.

// 이간을 쓸 수 있는지 검사한 후보: 발동 도시와, 그 도시에 이어진 대상 세력 도시들(Region). Reason 이 null 이면 쓸 수 있다.
// Hostility 는 발동 세력이 대상 세력을 얼마나 적대하는지(클수록 적대).
public sealed record AlienationCandidate(ushort LaunchCity, byte TargetForce, IReadOnlyList<RegionCity> Region,
    string? Reason, int Hostility = 0);

public sealed record PlannedWork(SchemeDefinition Scheme, SchemeWorkKind Kind, WorkContext Context);

public static class SchemeAi
{
    // 작업 비용의 이 배수 이상 금이 있는 도시만 쓴다. 식량·유지비·병력 지출을 먼저 남겨 두기 위함.
    public const int GoldReserveFactor = 2;

    // 봉인은 상대의 비책을 통째로 막아 자주 쓰이면 비책 자체가 죽는다. AI 는 봉인을 맨 나중에 연구하고,
    // 다른 비책을 쓸 수 없는 달에만, 그것도 세력마다 넉 달에 한 번 돌아오는 달에만 쓴다.
    public const int SealEveryMonths = 4;

    public static bool MaySeal(byte force, int month) => (month + force) % SealEveryMonths == 0;

    // AI 가 기간 비책을 살펴보는 순서: 봉인이 맨 뒤.
    public static IReadOnlyList<TimedScheme> TimedOrder { get; } =
        [.. SchemeEffects.All.OrderBy(scheme => scheme.Id == SchemeEffects.Seal ? 1 : 0)];

    // schemes 순서가 우선순위다. 앞 비책부터 연구, 그다음 준비를 본다. 한 번에 작업 하나만 고른다.
    // 같은 조건이면 금이 많은 도시, 그다음 도시 번호가 작은 곳.
    public static PlannedWork? PlanWork(SchemeState state, IReadOnlyList<SchemeDefinition> schemes,
        IReadOnlyList<WorkContext> cities)
    {
        foreach (var scheme in schemes)
            foreach (var kind in new[] { SchemeWorkKind.Research, SchemeWorkKind.Prepare })
            {
                var cost = SchemeWorkshop.CostOf(scheme, kind);
                var city = cities
                    .Where(context => context.CityGold >= (long)cost.Gold * GoldReserveFactor &&
                                      SchemeWorkshop.Check(state, scheme, kind, context) is null)
                    .OrderByDescending(context => context.CityGold).ThenBy(context => context.City)
                    .Cast<WorkContext?>().FirstOrDefault();
                if (city is { } chosen)
                    return new PlannedWork(scheme, kind, chosen);
            }
        return null;
    }

    // 쓸 수 있는 후보 중 가장 적대하는 세력, 그 안에서 대상 장수가 가장 많은 권역, 같으면 발동 도시 번호가 작은 곳.
    public static AlienationCandidate? ChooseAlienation(IEnumerable<AlienationCandidate> candidates) =>
        candidates.Where(candidate => candidate.Reason is null)
            .OrderByDescending(candidate => candidate.Hostility)
            .ThenByDescending(candidate => SchemeOperations.Targets(candidate.Region).Count)
            .ThenBy(candidate => candidate.LaunchCity).ThenBy(candidate => candidate.TargetForce)
            .FirstOrDefault();
}
