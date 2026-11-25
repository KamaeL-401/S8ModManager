using S8.Scripting;

namespace S8.Titles;

// 사병을 얻은 방식. 같은 달에 두 방식을 함께 쓰지 못한다(기획서 7.2, 전환은 즉시).
public enum PrivateSource : byte { None, Personal, Shared }

// 풍운 고유 기법 「사병운용」: 징병으로 확정된 병사의 일부를 그 도시의 사병 위명 장수에게 나눈다(기획서 7.2).
// 도시가 얻는 정규군과 장수들이 얻는 사병의 합은 확정된 수 그대로다. 플레이어와 AI 에 같은 규칙이다.
public sealed partial class TitleMod
{
    private int CurrentMonthIndex => World.Date is { } date ? date.Year * 12 + date.Month : 0;

    // 「사병운용」 세력의 사병 위명 장수는 사병 상한이 부대 병사 상한의 CapacityPercent% 다. 그 밖에는 null.
    private ushort? SharedPrivateCapacity(ushort officer, byte force)
    {
        if (TechniqueBonusOf(force)?.PrivateShare is not { Percent: > 0, CapacityPercent: var percent })
            return null;
        return (ushort)Math.Clamp((long)World.OfficerTroopCapacity(officer) * percent / 100, 0, ushort.MaxValue);
    }

    // AI 출진 편성 때 부대장별로 물어본 정규군 상한. 그 부대가 실제로 나가면(PrivateTroopDeployment) 꺼내 쓴다.
    // 저장하지 않는다. 편성 후보로만 물어본 장수의 값은 다음 편성 때 덮어써진다.
    private readonly Dictionary<ushort, int> formedSortieCapacity = [];

    // 「사병운용」 세력의 부대장이 AI 출진에서 정규군 대신 실을 사병 수. 그 밖에는 0.
    private int SharedPrivateReserve(ushort officer, int privateSoldiers, int capacity) =>
        World.TryGetOfficer(officer)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
        TechniqueBonusOf(force)?.PrivateShare is { Percent: > 0, CapacityPercent: var percent }
            ? PrivateShare.Reserve(privateSoldiers, capacity, percent)
            : 0;

    // 출진 부대에 더 실을 수 있는 사병 수. 「사병운용」 세력은 정규군과 사병의 합이 부대 병사 상한을 넘지 않는다(기획서 7.2).
    // 상한을 읽지 못하면(0) 예전처럼 16비트 한도만 지킨다.
    private int SortiePrivateRoom(ushort officer, uint regular)
    {
        int room = ushort.MaxValue - (int)regular;
        if (World.TryGetOfficer(officer)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
            TechniqueBonusOf(force)?.PrivateShare is { Percent: > 0 } &&
            World.OfficerTroopCapacity(officer) is > 0 and var capacity)
            room = Math.Min(room, capacity - (int)regular);
        return Math.Max(0, room);
    }

    // 마지막 징병에서 사병으로 나눈 내역 한 줄. 평정 징병의 결과 대사가 나온 뒤(CouncilRecruitmentReported) 보여 준다.
    // 결과 대사는 나누기 전 합계를 말하므로 그 뒤에 덧붙인다. AI 징병은 그 알림이 오지 않으므로 다음 징병 때 지워진다.
    private string? councilShareLine;

    private void SharePrivateRecruits(RecruitmentRequest request)
    {
        councilShareLine = null;
        var recruiter = World.TryGetOfficer(request.OfficerId)?.GetComponent<OfficerAffiliationComponent>()?.Read();
        ProbeSchemeBattle($"징병 확정: 무장 {request.OfficerId} {request.Amount}명, 세력 {recruiter?.ForceId} 도시 {recruiter?.CityId}, " +
            $"사병 배분 {(recruiter?.ForceId is { } f ? TechniqueBonusOf(f)?.PrivateShare : null)}");
        if (World.TryGetOfficer(request.OfficerId)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, CityId: { } city } ||
            TechniqueBonusOf(force)?.PrivateShare is not { Percent: > 0 } share ||
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) is not { } titles)
        {
            ProbeSchemeBattle("사병운용: 위명 기록을 읽지 못함");
            return;
        }

        int month = CurrentMonthIndex;
        var rooms = new List<(ushort Id, int Room)>();
        foreach (var (id, title) in titles)
        {
            if (title.Title is not { } name || !CanFieldPrivateTroops(referenceEffects[name]) ||
                PrivateShare.Blocks(title.PrivateMonth, title.PrivateSource, month, PrivateSource.Shared) ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                    { RoleId: > 0 } affiliation || affiliation.ForceId != force || affiliation.CityId != city)
                continue;
            int capacity = (int)((long)World.OfficerTroopCapacity(id) * share.CapacityPercent / 100);
            if (capacity > title.PrivateSoldiers)
                rooms.Add((id, Math.Min(capacity, ushort.MaxValue) - title.PrivateSoldiers));
        }

        var given = PrivateShare.Split(request.Amount * share.Percent / 100, rooms);
        if (given.Count == 0)
        {
            ProbeSchemeBattle($"사병운용: 받을 장수 없음(위명 기록 {titles.Count}명, 빈자리 있는 장수 {rooms.Count}명)");
            return;
        }
        foreach (var (id, count) in given)
            titles[id] = titles[id] with
            {
                PrivateSoldiers = (ushort)(titles[id].PrivateSoldiers + count),
                PrivateMonth = month,
                PrivateSource = PrivateSource.Shared,
            };
        World.SaveData.Set(SaveKey, titles);
        request.Taken = given.Values.Sum();
        councilShareLine = $"그중 {request.Taken:N0}명을 사병으로 나눴습니다(" +
            string.Join(", ", given.Select(pair => $"{OfficerName(pair.Key)} {pair.Value:N0}명")) + ").";
        ProbeSchemeBattle($"사병운용: 무장 {request.OfficerId} 징병 {request.Amount}명 중 {request.Taken}명을 " +
            string.Join(", ", given.Select(pair => $"{pair.Key}={pair.Value}")));
    }
}

public static class PrivateShare
{
    // 같은 달에 다른 방식으로 이미 사병을 얻었으면 그 방식만 쓸 수 있다(기획서 7.2, 전환은 즉시).
    public static bool Blocks(int lastMonth, PrivateSource lastSource, int month, PrivateSource wanted) =>
        lastMonth == month && lastSource != PrivateSource.None && lastSource != wanted;

    // 사병을 먼저 싣는다: 부대 상한 capacity 가운데 가진 사병만큼(상한의 capacityPercent% 까지) 정규군 자리를 비운다.
    // 정규군 자리가 하나도 남지 않으면 부대가 짜이지 않으므로 최소 1명분은 정규군에 둔다.
    public static int Reserve(int privateSoldiers, int capacity, int capacityPercent) =>
        capacity <= 1 ? 0
            : Math.Clamp(Math.Min(privateSoldiers, (int)((long)capacity * capacityPercent / 100)), 0, capacity - 1);

    // pool 명을 빈자리(Room)가 있는 장수들에게 고루 나눈다. 고르게 나누고 남는 몫은 장수 번호순으로 하나씩.
    // 빈자리를 넘겨 주지 않으며, 빈자리가 모자라면 남은 병사는 나누지 않는다(정규군으로 남는다).
    public static Dictionary<ushort, int> Split(int pool, IEnumerable<(ushort Id, int Room)> candidates)
    {
        var room = candidates.Where(candidate => candidate.Room > 0).OrderBy(candidate => candidate.Id)
            .ToDictionary(candidate => candidate.Id, candidate => candidate.Room);
        var given = new Dictionary<ushort, int>();
        while (pool > 0 && room.Count > 0)
        {
            int each = Math.Max(1, pool / room.Count);
            foreach (ushort id in room.Keys.ToArray())
            {
                if (pool == 0)
                    break;
                int count = Math.Min(each, Math.Min(room[id], pool));
                given[id] = given.GetValueOrDefault(id) + count;
                pool -= count;
                if ((room[id] -= count) == 0)
                    room.Remove(id);
            }
        }
        return given;
    }
}
