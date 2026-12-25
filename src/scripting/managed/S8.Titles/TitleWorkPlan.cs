using S8.Scripting;

namespace S8.Titles;

// 도시 장수들의 분기 임무를 WorkPlan 의 우선순위로 나눈다.
// 태수(군주·도독이 도시에 있으면 그가 태수다)는 어느 쪽에서도 임무를 맡지 않는다(명령을 비운다).
// - 주인공이 태수인 임무명령 창이 열릴 때(고급 연구 Describe): 주인공을 뺀 장수들에게 명령을 쓰고, 연구 몫은 그 도시의
//   연구 카드에 넣는다. 주인공이 태수가 아니면(임무지원 창) 연구 몫만 지원시킨다. 나머지는 태수가 나눈다(아래).
// - 컴퓨터 태수가 나눈 직후(Govern): 그 도시의 연구 장수는 기술(연구가 얹히는 임무)에 두고, 나머지를 다시 나눈다.
// - 건설 몫(공사 중인 건설 카드)은 두 쪽 모두 넣는다: AI 장수도 건설에 지원한다(ConstructionDuty).
public sealed partial class TitleMod
{
    // 통합치트 최초 적용을 기다리는 동안에도 현재 게임의 임명 한도를 따른다.
    private int WorkOrderLimit => World.ReadWorkOrderLimit();

    // 임명 한 건의 도시 금(게임 설정 685840() +0x26C 의 기본값. 창의 1E9EFC0 이 임명 수 × 이 값을 도시 금과 견준다).
    private const int WorkOrderCost = 50;

    private static readonly CityWork[] CityWorks =
        [CityWork.Farming, CityWork.Commerce, CityWork.Technology, CityWork.Repair, CityWork.PublicOrder];

    // 이 세력·도시에 속한 장수들.
    private List<ushort> CityOfficers(byte force, ushort city)
    {
        var officers = new List<ushort>();
        for (ushort id = 1; id <= 5200; ++id)
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                { ForceId: { } own, CityId: { } where } && own == force && where == city)
                officers.Add(id);
        return officers;
    }

    // 태수는 임무를 맡지 않는다(명령을 비운다). 군주나 도독이 도시에 있으면 그 도시의 태수다.
    private HashSet<ushort> CityLeaders(ushort city) =>
        CityAffiliationOf(city).GovernorId is { } governor ? [governor] : [];

    // 임명 한도: 주인공이 이 도시의 일반 장수면 한 자리는 주인공이 지원하도록 비워 둔다(태수면 다 쓴다).
    private int WorkOrdersFor(IReadOnlyCollection<ushort> everyone, IReadOnlySet<ushort> leaders) =>
        ProtagonistId() is { } self && everyone.Contains(self) && !leaders.Contains(self) ? WorkOrderLimit - 1
        : WorkOrderLimit;

    private ushort? ProtagonistId() => World.Protagonist?.GetComponent<OfficerComponent>()?.Id;

    private WorkOfficer WorkOfficerOf(ushort id)
    {
        var officer = World.Officer(id);
        int[] gains = [0, .. CityWorks.Select(work => Math.Max(World.ReadWorkGain(id, work), 0))];
        int[] stats = [officer.Leadership, officer.Strength, officer.Intelligence, officer.Politics, officer.Charm];

        return new(id, gains, stats, ResearcherOf(id) is { } researcher ? SchemeResearch.Contribution(researcher) : 0);
    }

    private WorkCity WorkCityOf(ushort cityId, IReadOnlyList<ushort> everyone, int orderLimit,
        IReadOnlyDictionary<ResearchTrack, int> rooms, IReadOnlySet<ResearchTrack>? urgent = null,
        IReadOnlyDictionary<int, int>? builds = null)
    {
        var city = World.City(cityId);
        int salaries = everyone.Sum(id => World.ReadOfficerSalary(id));
        int[] values =
            [0, (int)city.Development, (int)city.Commerce, (int)city.Technology, (int)city.Defense,
                (int)city.PublicOrder];
        int[] limits =
            [0, (int)city.DevelopmentLimit, (int)city.CommerceLimit, (int)city.TechnologyLimit,
                (int)city.DefenseLimit, 100];

        return new(values, limits,
            gain => World.ReadCityWorkBalance(cityId, CityWork.Commerce, gain) - salaries,
            gain => World.ReadCityWorkBalance(cityId, CityWork.Farming, gain), orderLimit, rooms, urgent, builds,
            CityReserveNeeds(cityId), World.IsTrainingOpen());
    }

    private IReadOnlyList<CityWork> CityReserveNeeds(ushort cityId)
    {
        var city = World.City(cityId);
        return WorkPlan.ReserveNeeds(city.Gold, city.Grain, city.Troops, city.Commerce < city.CommerceLimit,
            city.Development < city.DevelopmentLimit);
    }

    // 임무명령·임무지원 창이 열릴 때. 연구 목표가 정해진 state 를 받아 연구 몫을 넣은 state 를 돌려준다.
    private ResearchState PlanWindowWork(ResearchState state, WorkContext context)
    {
        bool governor = CityAffiliationOf(context.City).GovernorId == context.Officer;
        var everyone = CityOfficers(context.Force, context.City);

        // 연구 갈래: 이 도시에 목표가 선 갈래마다 두 명까지. 기법 연구는 세력당 세 도시까지다.
        var rooms = new Dictionary<ResearchTrack, int>();
        if (context.CityTechnology >= SchemeWorkshop.RequiredTechnology)
            foreach (var project in state.Projects.Where(each =>
                each.Force == context.Force && each.City == context.City))
                if (project.Track != ResearchTrack.Technique ||
                    state.Projects.Count(each => each.Force == context.Force && each.Track == ResearchTrack.Technique &&
                                                 each.City != context.City && each.Officers.Length > 0) <
                    SchemeResearch.MaxTechniqueCities)
                    rooms[project.Track] = SchemeResearch.MaxResearchers;

        // 준비 목표의 재고(예약 포함)가 바닥났으면 그 준비가 연구보다 먼저다(배워 놓고 못 쓰는 일이 없게).
        var known = LoadSchemes();
        var urgent = state.Projects.Where(project => project.Force == context.Force && project.City == context.City &&
                                                     project.Track.IsStock() &&
                                                     SchemeWorkshop.ReservedStock(known, context.Force,
                                                         project.Target) == 0)
            .Select(project => project.Track).ToHashSet();
        var leaders = CityLeaders(context.City);
        var officers = everyone.Where(id => id != context.Officer && !leaders.Contains(id) && !SpyAssigned(id))
            .Select(WorkOfficerOf).ToList();
        var duty = LoadConstructionDuty();

        // 임명 한 건마다 도시 금이 든다. 금이 모자라면 창이 한도를 금 ÷ 임명비로 줄이고 「결정」을 막으므로,
        // 낼 수 있는 수까지만 나눈다(우선순위 뒤쪽부터 빠진다).
        int affordable = (int)Math.Min(World.City(context.City).Gold / WorkOrderCost, WorkOrderLimit);
        var plan = WorkPlan.Plan(WorkCityOf(context.City, everyone,
            Math.Min(WorkOrdersFor(everyone, leaders), affordable),
            rooms, urgent, ConstructionRooms(duty, context.City)), officers);
        foreach (var assignment in plan)
            if (assignment.Research is { } track)
                state = SchemeResearch.Apply(state, context.Force, context.City, track, assignment.Officer);
            else if (assignment.Construction is { } card)
                duty = ConstructionDuties.Apply(duty, context.City, card, assignment.Officer);
        SaveConstructionDuty(duty);
        if (governor)
            GiveWorkOrders(officers.Select(officer => officer.Id).Concat(everyone.Where(leaders.Contains)), plan);
        System.Diagnostics.Trace.WriteLine(
            $"[풍운] [임무 배정] 도시 {context.City} {(governor ? "태수 창" : "지원 창")}: {DescribePlan(plan)}");

        return state;
    }

    // 컴퓨터 태수가 나눈 직후: 연구 장수는 그대로 기술에 두고 나머지를 다시 나눈다.
    private void PlanGovernedWork(ushort cityId)
    {
        if (CityAffiliationOf(cityId).ForceId is not { } force)
            return;

        var research = LoadResearch();
        var duty = ConstructionDuties.StartPeriod(LoadConstructionDuty(), ConstructionMonth);
        var researchers = research.Projects.Where(project => project.Force == force && project.City == cityId)
            .SelectMany(project => project.Officers)
            .Concat(duty.Duties.Where(each => each.City == cityId).SelectMany(each => each.Officers)).ToHashSet();
        var everyone = CityOfficers(force, cityId);
        var leaders = CityLeaders(cityId);
        researchers.ExceptWith(leaders);

        // 일반 장수인 주인공의 명령은 건드리지 않는다(지원한 것이거나 게임이 준 것).
        ushort? self = ProtagonistId();
        researchers.RemoveWhere(id => id == self);
        var officers =
            everyone.Where(id => id != self && !researchers.Contains(id) && !leaders.Contains(id) && !SpyAssigned(id))
            .Select(WorkOfficerOf).ToList();
        int held = everyone.Count(researchers.Contains);
        var plan = WorkPlan.Plan(WorkCityOf(cityId, everyone, Math.Max(WorkOrdersFor(everyone, leaders) - held, 0),
            new Dictionary<ResearchTrack, int>(), builds: ConstructionRooms(duty, cityId)), officers);
        foreach (var assignment in plan)
            if (assignment.Construction is { } card)
                duty = ConstructionDuties.Apply(duty, cityId, card, assignment.Officer);
        SaveConstructionDuty(duty);
        foreach (var each in duty.Duties.Where(each => each.City == cityId))
            ProbeSchemeBattle(
                $"컴퓨터 태수 건설 배정: 도시 {cityId} 카드 {each.Index} 장수 {string.Join(",", each.Officers)}");
        foreach (ushort id in everyone.Where(researchers.Contains))
            World.SetWorkOrder(id, CityWork.Technology);
        GiveWorkOrders(officers.Select(officer => officer.Id).Concat(everyone.Where(leaders.Contains)), plan);
    }

    // 배정에 든 장수는 그 명령을, 들지 못한 장수(한도 밖)는 명령 없음을 쓴다. 연구 몫은 기술이다.
    private void GiveWorkOrders(IEnumerable<ushort> officers, IReadOnlyList<WorkAssignment> plan)
    {
        var given = plan.ToDictionary(assignment => assignment.Officer);
        foreach (ushort id in officers.Where(id => !SpyAssigned(id)))
            if (given.TryGetValue(id, out var assignment))
                World.SetWorkOrder(id, assignment.Work, assignment.Training);
            else
                World.SetWorkOrder(id, CityWork.None);
    }

    private static string DescribePlan(IReadOnlyList<WorkAssignment> plan) =>
        string.Join(" ", plan.Select(assignment => assignment.Research is { } track
            ? $"{assignment.Officer}:연구{(int)track}"
            : assignment.Construction is { } card ? $"{assignment.Officer}:건설{card}"
            : assignment.Work != CityWork.None ? $"{assignment.Officer}:{assignment.Work}"
            : $"{assignment.Officer}:단련{assignment.Training}"));
}
