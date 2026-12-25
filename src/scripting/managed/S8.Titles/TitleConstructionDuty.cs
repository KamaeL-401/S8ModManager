using S8.Scripting;

namespace S8.Titles;

// 임무 창 「건설」 탭(카드 5~9 = 도시 건설 카드 0~4). 연구 탭과 같은 틀이다: 주인공은 「지원」, 태수는 「선택」으로
// 장수를 넣는다. 건설 장수도 게임에는 기술 임무로 지원·배정되고, 분기 임무가 확정되면 연구자처럼 임무를 지운다
// (TitleResearchDuty). 달마다 맡은 장수의 정치만큼 진척이 쌓이고 임무실적이 붙는다(주인공은 도시 화면 「건설」로 직접).
public sealed partial class TitleMod
{
    private const string ConstructionDutySaveKey = "s8.pungun.construction.duty.v1";

    private ConstructionDutyState LoadConstructionDuty() =>
        World.SaveData.Get<ConstructionDutyState>(ConstructionDutySaveKey) ?? ConstructionDutyState.Empty;

    private void SaveConstructionDuty(ConstructionDutyState state) =>
        World.SaveData.Set(ConstructionDutySaveKey, state);

    private static bool IsConstructionCard(WorkResearchRequest request) =>
        request.Card >= ConstructionDuties.FirstCard &&
        request.Action is WorkResearchAction.Apply or WorkResearchAction.Assign or WorkResearchAction.Choose;

    // 공사 중이고 목표치 전인 카드마다 더 붙일 수 있는 수(주인공은 정원에 세지 않는다).
    private Dictionary<int, int> ConstructionRooms(ConstructionDutyState state, ushort city)
    {
        var slots = Construction.SlotsOf(LoadConstruction(), city);
        var facilities = FacilityTable();
        ushort? self = ProtagonistId();
        var rooms = new Dictionary<int, int>();

        for (int index = 0; index < slots.Length; ++index)
            if (Construction.Building(slots[index], index, facilities) is not null &&
                !Construction.Ready(slots[index], index, facilities))
            {
                int room = ConstructionDuties.MaxBuilders -
                           ConstructionDuties.Officers(state, city, index).Count(each => each != self);
                if (room > 0)
                    rooms[index] = room;
            }

        return rooms;
    }

    // 창이 열릴 때(연구 준비보다 먼저): 지난 분기의 지원을 비우고 끝난 공사의 지원을 거둔다.
    private void PrepareConstructionDuty()
    {
        var state = ConstructionDuties.Prune(ConstructionDuties.StartPeriod(LoadConstructionDuty(), ConstructionMonth),
            LoadConstruction(), FacilityTable());
        SaveConstructionDuty(state);
    }

    private bool HasConstructionDuty(ushort city) =>
        LoadConstructionDuty().Duties.Any(duty => duty.City == city && duty.Officers.Length > 0);

    private void DescribeConstructionCards(WorkContext context)
    {
        var state = LoadConstructionDuty();
        var slots = Construction.SlotsOf(LoadConstruction(), context.City);
        var facilities = FacilityTable();
        for (int index = 0; index < Construction.SlotCount; ++index)
            World.SetWorkResearchCard(ConstructionDuties.FirstCard + index,
                DescribeConstructionCard(state, slots, facilities, context, index));
    }

    private WorkResearchCard DescribeConstructionCard(ConstructionDutyState state,
        IReadOnlyList<ConstructionSlot> slots,
        IReadOnlyList<TechniqueFacility> facilities, WorkContext context, int index)
    {
        var slot = slots[index];
        if (Construction.Building(slot, index, facilities) is not { } facility)
        {
            string? built = Construction.Shown(slot, index != Construction.SpecialSlot, facilities)?.Name ?? slot.Line;
            return new(built is null ? "공사 없음" : $"{built} 공사 없음", "", 0, 1, false, [],
                built ?? (index == Construction.SpecialSlot ? "특수 건설" : "기존 증축"));
        }

        var officers = ConstructionDuties.Officers(state, context.City, index);
        int forecast = ConstructionDuties.PeriodForecast(slot.Points,
            officers.Where(each => each != context.Officer).Select(each => World.Officer(each).Politics));
        string line =
            Construction.Ready(slot, index, facilities) ? "목표치 도달, 다음 달 완공" : $"Lv.{facility.Tier} 공사 중";

        return new(line, $"{forecast}(+{forecast - slot.Points})", slot.Points, Construction.Goal(facility),
            officers.Contains(context.Officer), officers, facility.Name);
    }

    // 건설 카드의 「지원」·「선택」 배정(목록 제목은 연구 쪽 ListOpened 가 건설 그림으로 단다).
    private void OnConstructionDuty(WorkResearchRequest request, WorkContext context)
    {
        int index = request.Card - ConstructionDuties.FirstCard;
        switch (request.Action)
        {
            case WorkResearchAction.Apply:
                ToggleConstruction(context, index);
                break;
            case WorkResearchAction.Assign:
                AssignConstruction(context, index, request.Officer);
                break;
            default:
                return;
        }

        RefreshResearchCards(context);
        DescribeConstructionCards(context);
    }

    // 다시 누르면 거둔다. 다른 건설 카드나 연구에 지원해 둔 것은 옮긴다.
    private void ToggleConstruction(WorkContext context, int index)
    {
        var before = LoadConstructionDuty();
        bool applied = ConstructionDuties.Officers(before, context.City, index).Contains(context.Officer);
        if (!applied && SpyAssigned(context.Officer)) return;

        var withdrawn = ConstructionDuties.Withdraw(before, context.Officer);
        if (applied)
        {
            SaveConstructionDuty(withdrawn);
            return;
        }

        if (ConstructionDuties.CheckApply(withdrawn, Construction.SlotsOf(LoadConstruction(), context.City), index,
                FacilityTable(), context.City, context.Officer, context.Officer) is { } reason)
        {
            System.Diagnostics.Trace.WriteLine($"[구주의 번영] 건설 지원 거절: {reason}");
            return;
        }

        SaveConstructionDuty(ConstructionDuties.Apply(withdrawn, context.City, index, context.Officer));
        WithdrawResearch(context.Officer);
    }

    // 태수가 건설 카드의 「선택」 목록에서 명한 장수. 받지 않으면 네이티브가 그 장수의 명령을 비운다.
    private void AssignConstruction(WorkContext context, int index, ushort officer)
    {
        if (SpyAssigned(officer)) return;

        var state = LoadConstructionDuty();
        if (SchemeResearch.ProjectOf(LoadResearch(), officer) is not null ||
            ConstructionDuties.CheckApply(state, Construction.SlotsOf(LoadConstruction(), context.City), index,
                FacilityTable(), context.City, officer, context.Officer) is { } reason)
        {
            ProbeSchemeBattle($"건설 배정 거절: 장수 {officer} 카드 {index}");
            return;
        }

        SaveConstructionDuty(ConstructionDuties.Apply(state, context.City, index, officer));
    }

    // 연구 쪽에서 장수가 빠지거나 다른 데 지원했다: 건설 지원도 거둔다.
    private void WithdrawConstruction(ushort officer)
    {
        var state = LoadConstructionDuty();
        var withdrawn = ConstructionDuties.Withdraw(state, officer);
        if (!ReferenceEquals(state, withdrawn))
            SaveConstructionDuty(withdrawn);
    }

    private void WithdrawResearch(ushort officer)
    {
        var state = LoadResearch();
        var withdrawn = SchemeResearch.Withdraw(state, officer);
        if (!ReferenceEquals(state, withdrawn))
            SaveResearch(withdrawn);
    }

    // 달이 바뀔 때(완공 전에): 맡은 장수의 정치만큼 진척을 더하고 임무실적을 붙인다. 주인공·도시를 떠난 장수는 빠진다.
    private Dictionary<ushort, ConstructionSlot[]> AdvanceConstructionDuty(Dictionary<ushort, ConstructionSlot[]> all,
        MonthChangedInfo month)
    {
        var state = LoadConstructionDuty();
        if (state.Duties.Count == 0)
            return all;

        ushort? self = ProtagonistId();
        int? Politics(ushort officer, ushort city) =>
            officer != self && CityOf(officer) == city ? World.Officer(officer).Politics : null;
        var advanced = ConstructionDuties.Advance(all, state, Politics);
        foreach (var duty in state.Duties)
            foreach (ushort officer in duty.Officers)
                if (Politics(officer, duty.City) is { } politics)
                    AddWorkRecord(officer, month.Previous.Month, ConstructionDuties.MonthlyRecord(politics));
        foreach (var duty in state.Duties)
            if (advanced.TryGetValue(duty.City, out var slots) && duty.Index < slots.Length)
                ProbeSchemeBattle(
                    $"건설 임무: 도시 {duty.City} 카드 {duty.Index} 장수 {string.Join(",", duty.Officers)} → " +
                                  $"{slots[duty.Index].Points}");

        return advanced;
    }
}
