using S8.Scripting;
using S8.Titles;

// 도시 임무 우선순위: 치안 → (보수가 낮으면 보수) → 적자 상업·개간 → 기술 → 고급 연구 → 보수 → 흑자 상업·개간 → 단련.
internal static class WorkPlanChecks
{
    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    // 능력이 모두 같은 장수: 임무마다 한 번에 gain 씩(분기 세 번), 단련 능력은 stats.
    private static WorkOfficer Officer(ushort id, int gain = 10, int[]? stats = null, int research = 50) =>
        new(id, [0, gain, gain, gain, gain, gain], stats ?? [70, 70, 70, 70, 70], research);

    // 개발·상업·기술·보수·치안의 지금 값과 상한. 수지는 오를 양 하나에 1 씩 오른다고 본다.
    private static WorkCity City(int order = 95, int repair = 2000, int gold = 100, int grain = 100,
        int technology = 2000,
        int limit = 12, Dictionary<ResearchTrack, int>? rooms = null, HashSet<ResearchTrack>? urgent = null) =>
        new([0, 5000, 5000, technology, repair, order], [0, 9000, 9000, 9999, 9000, 100],
            gain => gold + gain, gain => grain + gain, limit, rooms ?? [], urgent);

    private static int Count(IReadOnlyList<WorkAssignment> plan, CityWork work) =>
        plan.Count(assignment =>
            assignment.Research is null && assignment.Construction is null && assignment.Work == work);

    public static int Run()
    {
        int checks = 0;
        var officers = Enumerable.Range(1, 8).Select(id => Officer((ushort)id)).ToList();

        // 치안 30 이면 95 를 넘길 때까지 붙인다(한 명이 분기 30 이므로 셋).
        var order = WorkPlan.Plan(City(order: 30), officers);
        Expect(Count(order, CityWork.PublicOrder) == 3,
            $"치안 30 에 붙인 장수가 {Count(order, CityWork.PublicOrder)}명입니다.");
        Expect(order.Take(3).All(assignment => assignment.Work == CityWork.PublicOrder), "치안이 맨 앞이 아닙니다.");
        checks += 2;

        // 금수지가 적자면 상업을 흑자가 될 때까지(-50 → 두 명), 그다음 군량 적자면 개간.
        var deficit = WorkPlan.Plan(City(gold: -50, grain: -20), officers);
        Expect(Count(deficit, CityWork.Commerce) == 2 && Count(deficit, CityWork.Farming) == 1 &&
               deficit[0].Work == CityWork.Commerce && deficit[2].Work == CityWork.Farming,
            "적자 상업·개간의 수나 차례가 다릅니다.");
        checks += 1;

        // 보수 1000 이하면 상업·개간보다 먼저 보수.
        var low = WorkPlan.Plan(City(repair: 950, gold: -10), officers);
        Expect(low.TakeWhile(assignment => assignment.Work == CityWork.Repair).Count() == 2 &&
            low[2].Work == CityWork.Commerce,
            "보수가 낮은데 상업이 먼저이거나, 보수를 1000 넘게 붙이지 않았습니다.");
        checks += 1;

        // 건설: 적자 메우기 다음, 기술보다 먼저 공사 중인 카드에 한 명씩 돌아가며, 정치 높은 장수부터.
        var politicians =
            Enumerable.Range(1, 8).Select(id => Officer((ushort)id, stats: [70, 70, 70, id * 10, 70])).ToList();
        var building = WorkPlan.Plan(City(gold: -10, technology: 1940) with
            { ConstructionRooms = new Dictionary<int, int> { [0] = 2, [3] = 1 } }, politicians);
        var builders = building.Where(assignment => assignment.Construction is not null).ToArray();
        Expect(building[0].Work == CityWork.Commerce && building[1].Construction == 0 &&
            building[2].Construction == 3 &&
               building[3].Construction == 0 && builders.Length == 3 &&
               builders.All(assignment => assignment.Work == CityWork.Technology) && builders[0].Officer == 8,
            "건설 몫의 차례·수·임무가 다릅니다.");
        checks += 1;

        // 기술 2000 미만이면 2000 까지.
        var technology = WorkPlan.Plan(City(technology: 1940), officers);
        Expect(Count(technology, CityWork.Technology) == 2, "기술 2000 까지 붙인 장수 수가 다릅니다.");
        checks += 1;

        // 고급 연구: 갈래를 돌며 한 명씩 고르게, 연구 기여가 큰 장수부터.
        var researchers = Enumerable.Range(1, 8).Select(id => Officer((ushort)id, research: id * 10)).ToList();
        var research = WorkPlan.Plan(City(rooms: new() { [ResearchTrack.Scheme] = 2, [ResearchTrack.Guard] = 2,
            [ResearchTrack.Technique] = 2 }), researchers);
        var tracks = research.Where(assignment => assignment.Research is not null).ToArray();
        Expect(tracks.Length == 6 && tracks.Take(3).Select(assignment => assignment.Research).Distinct().Count() == 3 &&
               tracks[0].Officer == 8 && tracks.All(assignment => assignment.Work == CityWork.Technology),
            "연구 몫이 갈래마다 고르게 가지 않았습니다.");
        checks += 1;

        // 연구가 준비보다 먼저다. 준비할 것의 재고가 바닥났으면 그 준비가 연구보다 먼저다.
        var three = Enumerable.Range(1, 3).Select(id => Officer((ushort)id, research: id * 10)).ToList();
        Dictionary<ResearchTrack, int> both = new() { [ResearchTrack.Scheme] = 2, [ResearchTrack.SchemeStock] = 2 };
        var studyFirst = WorkPlan.Plan(City(limit: 3, rooms: both), three);
        Expect(studyFirst.Count(assignment => assignment.Research == ResearchTrack.Scheme) == 2 &&
               studyFirst.Count(assignment => assignment.Research == ResearchTrack.SchemeStock) == 1,
            "연구보다 준비에 장수가 먼저 갔습니다.");

        var stockFirst = WorkPlan.Plan(City(limit: 3, rooms: both, urgent: [ResearchTrack.SchemeStock]), three);
        Expect(stockFirst.Count(assignment => assignment.Research == ResearchTrack.SchemeStock) == 2 &&
               stockFirst.First(assignment => assignment.Research is not null).Research == ResearchTrack.SchemeStock,
            "재고가 바닥났는데 준비가 연구보다 먼저가 아닙니다.");
        checks += 2;

        // 남는 장수는 보수·상업·개간에 셋까지, 나머지는 가장 낮은 능력(같으면 왼쪽)의 단련.
        var many = Enumerable.Range(1, 12)
            .Select(id => Officer((ushort)id, stats: id == 12 ? [80, 60, 60, 90, 90] : null))
            .ToList();
        var calm = WorkPlan.Plan(City(), many);
        Expect(Count(calm, CityWork.Repair) == 3 && Count(calm, CityWork.Commerce) == 3 &&
            Count(calm, CityWork.Farming) == 3,
            "흑자일 때 보수·상업·개간이 셋씩이 아닙니다.");
        var trained = calm.Where(assignment => assignment.Training != WorkTraining.None).ToArray();
        Expect(trained.Length == 3 && trained.All(assignment => assignment.Work == CityWork.None) &&
               trained.Single(assignment => assignment.Officer == 12).Training == WorkTraining.War &&
               trained.Where(assignment => assignment.Officer != 12)
               .All(assignment => assignment.Training == WorkTraining.Leadership),
            "단련이 가장 낮은 능력(같으면 왼쪽 카드)이 아닙니다.");
        checks += 2;

        // 단련을 여는 보주가 없으면 아무도 단련하지 않고, 올릴 것이 남은 임무를 모두가 나눠 맡는다.
        var closed = WorkPlan.Plan(City() with { TrainingOpen = false }, many);
        Expect(closed.Count == 12 && closed.All(assignment => assignment.Training == WorkTraining.None &&
                                                              assignment.Work != CityWork.None),
            "단련이 닫혔는데 단련하거나 노는 장수가 있습니다.");
        var full = City() with { TrainingOpen = false, Values = [0, 9000, 9000, 9999, 9000, 100] };
        Expect(WorkPlan.Plan(full, many).Count == 0, "올릴 것이 없는데 임무를 맡겼습니다.");
        checks += 2;

        // 임명은 한도까지다.
        var limited = WorkPlan.Plan(City(limit: 5), many);
        Expect(limited.Count == 5, "임명 한도를 넘었습니다.");
        checks += 1;
        var scarce = City(limit: 2, rooms: new() { [ResearchTrack.Scheme] = 2 }) with
            { ReserveNeeds = WorkPlan.ReserveNeeds(1999, 4999, 5000, true, true) };
        var saving = WorkPlan.Plan(scarce, officers);
        Expect(saving[0].Work == CityWork.Commerce && saving[1].Research == ResearchTrack.Scheme,
            "금·군량 비축 부족 시 내정 한 자리 먼저 배정");

        var farm = WorkPlan.Plan(scarce with { ReserveNeeds =
            WorkPlan.ReserveNeeds(1999, 4999, 5000, false, true) }, officers);
        Expect(farm[0].Work == CityWork.Farming && farm[1].Research == ResearchTrack.Scheme, "상업 상한에서 개간 배정");
        var recovering = WorkPlan.Plan(scarce with { GrainBalance = gain => gain - 1 }, officers);
        Expect(recovering[0].Work == CityWork.Farming && recovering[1].Research == ResearchTrack.Scheme,
            "적자 해소에 이미 배정한 내정 담당자를 중복 배정");
        Expect(WorkPlan.ReserveNeeds(2000, 5000, 5000, true, true).Count == 0, "비축 경계값에 내정 자리를 예약");
        checks += 4;

        return checks;
    }
}
