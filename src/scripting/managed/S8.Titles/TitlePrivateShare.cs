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

    // 부대장이 AI 출진에서 정규군 대신 실을 사병 수. 정규군과 사병의 합은 부대 병사 상한을 넘지 않으므로
    // 사병만큼 정규군 자리를 비운다. 「사병운용」 세력은 상한의 CapacityPercent% 까지, 그 밖에는 상한 전부까지.
    private int PrivateReserve(ushort officer, int privateSoldiers, int capacity)
    {
        int percent = World.TryGetOfficer(officer)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
            TechniqueBonusOf(force)?.PrivateShare is { Percent: > 0, CapacityPercent: var shared }
                ? shared
                : 100;
        return PrivateShare.Reserve(privateSoldiers, capacity, percent);
    }

    // 출진 부대에 더 실을 수 있는 사병 수. 정규군과 사병의 합은 부대 병사 상한을 넘지 않는다.
    // capacity 는 편성 화면이 읽은 상한(부장 가산 포함)이고, 0 이면 장수 하나의 상한을 읽는다.
    // 상한을 읽지 못하면(0) 16비트 한도만 지킨다.
    private int SortiePrivateRoom(ushort officer, uint regular, uint capacity = 0)
    {
        int room = ushort.MaxValue - (int)regular;
        int limit = capacity > 0 ? (int)capacity : World.OfficerTroopCapacity(officer);
        if (limit > 0)
            room = Math.Min(room, limit - (int)regular);
        return Math.Max(0, room);
    }

    // 마지막 징병에서 사병으로 나눈 내역 한 줄. 평정 징병의 결과 대사가 나온 뒤(CouncilRecruitmentReported) 보여 준다.
    // 결과 대사는 나누기 전 합계를 말하므로 그 뒤에 덧붙인다. AI 징병은 그 알림이 오지 않으므로 다음 징병 때 지워진다.
    private string? councilShareLine;

    // AI 전력 판단(ai_services.inl ai_city_soldiers)에 「사병운용」 세력 장수가 출진에 실을 수 있는 사병을 알린다.
    // 출진하면 사병부터 싣고 수비 부대도 싣고 나오므로, 도시 병사만 견주면 그 세력이 실제보다 약해 보인다.
    // 실을 수 있는 수는 가진 사병과 사병 상한(부대 병사 상한의 70%) 가운데 작은 쪽, 이미 나가 있으면 0 이다.
    // 바뀐 장수만 다시 알린다. 세션이 바뀌면 모두 지우고 새로 알린다(OnTitleSessionStarted).
    // 가진 사병(도시정보 화면의 사병 줄)은 세력과 상관없이 도시에 남아 있는 사병이다(출진 중인 몫은 뺀다).
    private readonly Dictionary<ushort, (int Deployable, int Held)> publishedPrivates = [];

    private void PublishDeployablePrivates(Dictionary<ushort, OfficerTitle> titles)
    {
        if (World.SessionId == 0) // 판 밖(게임 밖 시험 포함)에서는 게임을 읽지 않는다.
            return;
        int changed = 0;
        foreach (var (id, title) in titles)
        {
            int deployable = 0;
            if (title.DeployedPrivateTroops is null && title.PrivateSoldiers > 0 && title.Title is { } name &&
                referenceEffects.TryGetValue(name, out var effects) && CanFieldPrivateTroops(effects) &&
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is { } force &&
                SharedPrivateCapacity(id, force) is { } capacity)
                deployable = Math.Min(title.PrivateSoldiers, (int)capacity);
            int held = Math.Max(0, title.PrivateSoldiers - (title.DeployedPrivateTroops?.Private ?? 0));
            if (publishedPrivates.GetValueOrDefault(id) == (deployable, held))
                continue;
            World.SetOfficerPrivates(id, deployable, held);
            publishedPrivates[id] = (deployable, held);
            changed++;
        }
        if (changed > 0)
            ProbeSchemeBattle($"알린 사병: {changed}명 바뀜, 출진 가능 합 " +
                $"{publishedPrivates.Values.Sum(pair => pair.Deployable):N0}, 가진 합 {publishedPrivates.Values.Sum(pair => pair.Held):N0}");
    }

    // 세력이 기법을 얻거나 잃고, 장수가 세력을 옮기고, 부대 상한이 바뀌는 것은 달마다 다시 본다.
    private void PublishDeployablePrivatesOnMonthChange(MonthChangedInfo month)
    {
        if (World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) is { } titles)
            PublishDeployablePrivates(titles);
    }

    private void ResetDeployablePrivates()
    {
        publishedPrivates.Clear();
        World.SetOfficerPrivates(0, 0, 0);
    }

    private void SharePrivateRecruits(RecruitmentRequest request)
    {
        councilShareLine = null;
        if (World.TryGetOfficer(request.OfficerId)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, CityId: { } city } ||
            TechniqueBonusOf(force)?.PrivateShare is not { Percent: > 0 } share)
            return;
        var given = SharePrivates(force, city, request.Amount * share.Percent / 100, "징병");
        if (given.Count == 0)
            return;
        request.Taken = given.Values.Sum();
        councilShareLine = $"그중 {request.Taken:N0}명을 사병으로 나눴습니다(" +
            string.Join(", ", given.Select(pair => $"{OfficerName(pair.Key)} {pair.Value:N0}명")) + ").";
    }

    // 계절 병사 수입: 정산 때 수입의 PrivateIncomeShare% 를 징병과 같은 규칙으로 나누고, 나눈 만큼 도시 수입에서 뺀다.
    // 도시 화면·평정·AI 의 예상치(Settling 아님)는 그대로 둔다(도시와 장수가 받는 합은 같다).
    private void SharePrivateIncome(CityIncomeRequest request)
    {
        if (!request.Settling || request.Kind != IncomeKind.Troops || request.Amount <= 0 ||
            request.SessionId != World.SessionId ||
            World.TryGetCity(request.CityId)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId is not { } force ||
            TechniqueBonusOf(force) is not { PrivateIncomeShare: > 0 and var percent })
            return;
        var given = SharePrivates(force, request.CityId, (int)Math.Min(int.MaxValue, request.Amount * percent / 100), "계절 수입");
        request.Delta -= given.Values.Sum();
    }

    // pool 명을 force 세력 city 도시의 사병 위명 장수들에게 빈자리만큼 고루 나누고 위명 기록에 적는다. 나눈 내역을 돌려준다.
    // 그달 개인 모집을 한 장수는 빠진다(기획서 7.2). 사병 상한은 「사병운용」 PrivateShare 의 상한 %.
    private Dictionary<ushort, int> SharePrivates(byte force, byte city, int pool, string source)
    {
        if (pool <= 0 || TechniqueBonusOf(force)?.PrivateShare is not { CapacityPercent: > 0 and var capacityPercent } ||
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) is not { } titles)
            return [];

        int month = CurrentMonthIndex;
        var rooms = new List<(ushort Id, int Room)>();
        foreach (var (id, title) in titles)
        {
            if (title.Title is not { } name || !CanFieldPrivateTroops(referenceEffects[name]) ||
                PrivateShare.Blocks(title.PrivateMonth, title.PrivateSource, month, PrivateSource.Shared) ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                    { RoleId: > 0 } affiliation || affiliation.ForceId != force || affiliation.CityId != city)
                continue;
            int capacity = (int)((long)World.OfficerTroopCapacity(id) * capacityPercent / 100);
            if (capacity > title.PrivateSoldiers)
                rooms.Add((id, Math.Min(capacity, ushort.MaxValue) - title.PrivateSoldiers));
        }

        var given = PrivateShare.Split(pool, rooms);
        if (given.Count == 0)
        {
            ProbeSchemeBattle($"사병운용({source}): 도시 {city} 받을 장수 없음(빈자리 있는 장수 {rooms.Count}명)");
            return given;
        }
        foreach (var (id, count) in given)
            titles[id] = titles[id] with
            {
                PrivateSoldiers = (ushort)(titles[id].PrivateSoldiers + count),
                PrivateMonth = month,
                PrivateSource = PrivateSource.Shared,
            };
        World.SaveData.Set(SaveKey, titles);
        PublishDeployablePrivates(titles);
        RefreshTitleMenus(titles);
        ProbeSchemeBattle($"사병운용({source}): 도시 {city} {pool}명 중 {given.Values.Sum()}명을 " +
            string.Join(", ", given.Select(pair => $"{pair.Key}={pair.Value}")));
        return given;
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
