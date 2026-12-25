namespace S8.Titles;

// 임무 창 「건설」 탭: 도시 건설 카드 한 장(Index 0~4)을 맡은 장수들.
public sealed record ConstructionDuty(ushort City, int Index, ushort[] Officers);

// Period 는 지원을 받은 분기를 연 달(연 × 12 + 월). 새 임무 창이 다른 달에 열리면 지난 지원을 비운다.
public sealed record ConstructionDutyState(IReadOnlyList<ConstructionDuty> Duties, int Period = 0)
{
    public static ConstructionDutyState Empty { get; } = new([]);
}

// 건설 임무(2026-11-27 사용자 결정: 연구 탭의 카드·지원·배정·평가 틀을 쓴다, AI 장수도 지원한다).
// 공사 중인 카드에 장수가 지원하면 달마다 그 장수의 정치만큼 진척이 쌓인다(연구의 지력 자리). 주인공은 도시 화면
// 「건설」로 직접 실행하므로 달마다 저절로 쌓이지 않는다.
public static class ConstructionDuties
{
    // 임무 창 카드 번호: 0~4 는 연구, 5~9 는 건설 카드 0~4.
    public const int FirstCard = 5;

    public static int MaxBuilders => SchemeResearch.MaxResearchers;

    public static ushort[] Officers(ConstructionDutyState state, ushort city, int index) =>
        state.Duties.FirstOrDefault(duty => duty.City == city && duty.Index == index)?.Officers ?? [];

    public static bool IsBuilder(ConstructionDutyState state, ushort officer) =>
        state.Duties.Any(duty => duty.Officers.Contains(officer));

    public static ConstructionDutyState StartPeriod(ConstructionDutyState state, int period) =>
        state.Period == period ? state : new([], period);

    // 지원할 수 없는 까닭. player 는 정원에 세지 않는다(연구와 같다).
    public static string? CheckApply(ConstructionDutyState state, IReadOnlyList<ConstructionSlot> slots, int index,
        IReadOnlyList<TechniqueFacility> facilities, ushort city, ushort officer, ushort? player = null)
    {
        if (index < 0 || index >= slots.Count || Construction.Building(slots[index], index, facilities) is null)
            return "공사 중인 시설이 없습니다.";
        if (Construction.Ready(slots[index], index, facilities))
            return "공사가 목표치에 닿았습니다. 다음 달에 완공합니다.";
        if (IsBuilder(state, officer))
            return "이미 건설에 지원했습니다.";
        if (officer != player && Officers(state, city, index).Count(each => each != player) >= MaxBuilders)
            return $"건설은 카드마다 {MaxBuilders}명까지만 맡을 수 있습니다.";

        return null;
    }

    // CheckApply 가 null 일 때만 부른다.
    public static ConstructionDutyState Apply(ConstructionDutyState state, ushort city, int index, ushort officer)
    {
        var others = state.Duties.Where(duty => !(duty.City == city && duty.Index == index));
        return state with { Duties = [.. others, new(city, index, [.. Officers(state, city, index), officer])] };
    }

    public static ConstructionDutyState Withdraw(ConstructionDutyState state, ushort officer) =>
        !IsBuilder(state, officer)
            ? state
            : state with
            {
                Duties = [.. state.Duties.Select(duty =>
                    duty with { Officers = [.. duty.Officers.Where(each => each != officer)] })
                    .Where(duty => duty.Officers.Length > 0)],
            };

    // 장수 한 명의 한 달 기여(정치)와 분기 끝 예측(카드의 달성예측).
    public static int Contribution(int politics) => Math.Max(1, politics);

    public static int PeriodForecast(int points, IEnumerable<int> politics) =>
        points + SchemeResearch.MonthsPerPeriod * politics.Sum(Contribution);

    // 주인공이 아닌 건설 장수가 한 달에 얻는 임무실적(연구의 MonthlyRecord 와 같은 꼴).
    public static int MonthlyRecord(int politics) => Math.Max(1, Contribution(politics) / 8);

    // 한 달 진행: 공사 중인 카드에 맡은 장수의 기여를 더한다. 완공은 Construction.Complete 가 한다.
    // politics 가 null 을 주는 장수(주인공·떠난 장수)는 기여하지 않는다.
    public static Dictionary<ushort, ConstructionSlot[]> Advance(IReadOnlyDictionary<ushort, ConstructionSlot[]> cities,
        ConstructionDutyState state, Func<ushort, ushort, int?> politics)
    {
        var result = cities.ToDictionary(pair => pair.Key, pair => pair.Value);
        foreach (var duty in state.Duties)
        {
            if (!result.TryGetValue(duty.City, out var slots) || duty.Index >= slots.Length)
                continue;
            int gain = duty.Officers.Select(officer => politics(officer, duty.City)).OfType<int>().Sum(Contribution);
            if (gain > 0)
                result[duty.City] = Construction.Advance(slots, duty.Index, gain);
        }

        return result;
    }

    // 공사가 끝났거나 없는 카드의 지원은 거둔다.
    public static ConstructionDutyState Prune(ConstructionDutyState state,
        IReadOnlyDictionary<ushort, ConstructionSlot[]> cities, IReadOnlyList<TechniqueFacility> facilities) =>
        state with
        {
            Duties = [.. state.Duties.Where(duty =>
                cities.TryGetValue(duty.City, out var slots) && duty.Index < slots.Length &&
                                                    Construction.Building(slots[duty.Index], duty.Index,
                                                        facilities) is not null)],
        };
}
