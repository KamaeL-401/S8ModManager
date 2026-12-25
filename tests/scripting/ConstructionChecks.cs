using S8.Titles;

// 평정 건설 카드 다섯 장: 0 번 특수(신축 Lv.1), 1~4 번 기존 시설 증축(다른 카드와 겹치지 않음), 놓인 카드는 다음 단계.
internal static class ConstructionChecks
{
    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static TechniqueFacility Special(string line, int tier, params string[] nodes) =>
        new($"{line}-{tier}", line, tier, $"{line}{tier}", "", "", 500, tier + 1, nodes);

    private static TechniqueFacility Existing(string line, int tier, params string[] nodes) =>
        new($"{line}-{tier}", line, tier, $"{line}{tier}", line, "", 750, tier + 1, nodes, Existing: true);

    public static int Run()
    {
        int checks = 0;
        TechniqueFacility[] table =
        [
            Special("연병장", 1), Special("연병장", 2, "drill"), Special("농정소", 1),
            Existing("성문", 2, "gate"), Existing("성문", 3, "gate2"), Existing("시장", 2, "market"),
        ];
        var opened = new HashSet<string> { "gate" };
        string Name(string node) => node == "drill" ? "조련법" : node;
        var slots = Construction.Empty();

        var special = Construction.Options(slots, 0, table, opened, Name);
        Expect(special.Select(each => each.Facility.Key).SequenceEqual(["연병장-1", "농정소-1"]) &&
               special.All(each => each.Locked is null), "빈 특수 카드는 신축 Lv.1 둘이어야 합니다.");
        var existing = Construction.Options(slots, 1, table, opened, Name);
        Expect(existing.Select(each => each.Facility.Key).SequenceEqual(["성문-2", "시장-2"]),
            "빈 기존 카드는 기존 시설 Lv.2 여야 합니다.");
        Expect(existing[0].Locked is null && existing[1].Locked == "「market」 미개방",
            "열지 않은 기법이 잠금 이유로 보여야 합니다.");
        checks += 3;

        // 기존 시설을 놓으면 Lv.1 이 완공된 채 Lv.2 공사, 다른 카드에서는 그 시설이 빠진다.
        var placed = Construction.Start(slots, 1, table[3]);
        Expect(placed[1] == new ConstructionSlot("성문", 1, 2, 0) && slots[1] == new ConstructionSlot(),
            "공사 시작이 새 카드를 만들어야 합니다.");
        Expect(Construction.Options(placed, 2, table, opened, Name).Select(each => each.Facility.Line)
            .SequenceEqual(["시장"]),
            "다른 카드에 놓인 기존 시설은 빠져야 합니다.");
        Expect(Construction.Options(placed, 1, table, opened, Name).Count == 0,
            "공사 중인 카드는 고를 것이 없어야 합니다.");
        Expect(Construction.Options(placed, 0, table, opened, Name)
            .All(each => each.Locked == "다른 공사(성문2) 진행 중"),
            "도시당 동시 공사는 한 건이라 다른 카드는 그 공사를 까닭으로 잠겨야 합니다.");
        Expect(Construction.Shown(placed[1], true, table) == table[3], "공사 중이면 짓는 단계를 보여야 합니다.");
        Expect(Construction.Blocked(placed, 0) && Construction.Blocked(placed, 2) && !Construction.Blocked(placed, 1) &&
               !Construction.Blocked(slots, 0),
               "공사 중인 카드만 열리고 나머지 카드는 막혀야 합니다(공사가 없으면 모두 열림).");
        checks += 6;

        // 완공된 특수 카드는 같은 계열 다음 단계, 기법 이름으로 잠금 이유.
        var built = Construction.Start(slots, 0, table[0]) is var started
            ? started.Select((each, index) => index == 0 ? each with { Built = 1, Target = 0 } : each).ToArray()
            : slots;
        var next = Construction.Options(built, 0, table, opened, Name);
        Expect(next.Count == 1 && next[0].Facility.Key == "연병장-2" && next[0].Locked == "「조련법」 미개방",
            "완공 카드의 다음 단계와 잠금 이유가 맞지 않습니다.");
        Expect(Construction.Goal(table[1]) == 3 * SchemeResearch.PointsPerMonth,
            "목표치는 공기 회수 × 한 달 점수입니다.");
        checks += 2;

        // 도시 화면 자리: 공사 중인 성문(7)은 「건설 중」에 건설 명령, 특수 카드는 빈 판(1).
        var both = Construction.Start(placed, 0, table[2]);
        var sites = Construction.Sites(both, table).ToArray();
        Expect(sites.Length == 2 && sites[0].Facility == Construction.SpareFacility && sites[1].Facility == 7 &&
               sites.All(each => each.Site == new S8.Scripting.CityFacilitySite(Construction.BuildingIcon,
                   S8.Scripting.CityFacilityMenu.Construction)),
                   "공사 중인 자리는 「건설 중」 아이콘과 건설 명령이어야 합니다.");
        checks++;

        // 진척: 목표치 전에는 완공하지 않고, 닿으면 흐린 건설 명령, 달이 바뀌면 완공 단계의 아이콘과 원래 명령.
        int goal = Construction.Goal(table[3]);
        var almost = Construction.Advance(both, 1, goal - 1);
        Expect(!Construction.Ready(almost[1], 1, table) && Construction.Complete(almost, table)[1] == almost[1],
            "목표치 전에는 완공하지 않아야 합니다.");
        var reached = Construction.Advance(almost, 1, 1);
        Expect(Construction.Ready(reached[1], 1, table) &&
               Construction.Sites(reached, table).Single(each => each.Facility == 7).Site.Menu ==
               S8.Scripting.CityFacilityMenu.ConstructionDisabled, "목표치에 닿으면 건설 명령이 흐려야 합니다.");

        var done = Construction.Complete(reached, table);
        Expect(done[1] == new ConstructionSlot("성문", 2, 0, 0) &&
               Construction.Sites(done, table).Single(each => each.Facility == 7).Site ==
               new S8.Scripting.CityFacilitySite("성문-2", S8.Scripting.CityFacilityMenu.Original),
            "완공하면 그 단계 아이콘과 원래 명령이어야 합니다.");
        Expect(Construction.Advance(done, 1, 5)[1] == done[1], "공사 중이 아닌 카드는 진척이 오르지 않아야 합니다.");
        Expect(Construction.RunGain(90) == 30 && Construction.LinkGain(30) == 15 && Construction.RunGain(1) == 1,
            "한 번 실행 진척은 정치 / 3, 연계는 그 절반입니다.");
        checks += 5;

        // 특수 시설 「운용」: 정치 / 3 × 단계 배율, 한 달에 한 번.
        TechniqueFacility[] farms =
            [Special("farm", 1), Special("farm", 3), Special("siege", 1), Special("granary", 2)];
        Expect(Construction.Operation(farms[0], 90).SequenceEqual([(OperationValue.Development, 30)]) &&
               Construction.Operation(farms[1], 90).SequenceEqual([(OperationValue.Development, 45)]),
            "운용 값은 정치 / 3 에 단계 배율(100·125·150%)입니다.");
        Expect(Construction.Operation(farms[2], 1)
            .SequenceEqual([(OperationValue.Defense, 1), (OperationValue.Technology, 1)]) &&
               Construction.Operation(farms[3], 60).SequenceEqual([(OperationValue.Grain, 500)]),
            "나눠 오르는 값도 1 이상이고, 군량은 배수로 오릅니다.");
        var farm = new ConstructionSlot[] { new("farm", 1), new(), new(), new(), new() };
        const int month = 190 * 12 + 3;
        Expect(Construction.Operable(farm[0], 0, farms, month) == farms[0] &&
               Construction.Sites(farm, farms, month, _ => "설명").Single().Site ==
               new S8.Scripting.CityFacilitySite("farm-1", S8.Scripting.CityFacilityMenu.Operate, "설명"),
            "완공한 특수 시설은 「운용」을 켜야 합니다.");

        var used = Construction.Operate(farm, 0, month);
        Expect(Construction.Operable(used[0], 0, farms, month) is null &&
               Construction.Sites(used, farms, month)
               .Single().Site.Menu == S8.Scripting.CityFacilityMenu.OperateDisabled &&
               Construction.Operable(used[0], 0, farms, month + 1) == farms[0],
            "운용한 달에는 흐리고 다음 달에 다시 켜져야 합니다.");
        Expect(Construction.Operable(both[0], 0, table, month) is null, "공사 중인 특수 시설은 운용할 수 없습니다.");
        checks += 5;

        // 도시 고유 시설: 운용은 특수 시설 Lv.3(150%)보다 큰 200%, 운용한 달은 특수 카드에 적힌 달로 흐린다.
        var luoyang =
            new UniqueFacility(18, "unique-luoyang", "낙양", "황도 관청", UniqueFacilityKind.Gold, 25,
                "계절 금 수입 +25%");
        var chengdu = luoyang with { Kind = UniqueFacilityKind.Commerce };
        Expect(Construction.Operation(chengdu, 90).SequenceEqual([(OperationValue.Commerce, 60)]) &&
               Construction.Operation(luoyang, 90).SequenceEqual([(OperationValue.Gold, 300)]) &&
               Construction.Operation(chengdu, 90)[0].Amount > Construction.Operation(Special("trade", 3),
                   90)[0].Amount,
            "고유 시설 운용은 정치 / 3 의 200% 이고 특수 시설 최고 단계보다 커야 합니다.");
        Expect(Construction.UniqueSite(luoyang, new(), month, "설명") ==
               new S8.Scripting.CityFacilitySite("unique-luoyang", S8.Scripting.CityFacilityMenu.Operate, "설명") &&
               Construction.UniqueSite(luoyang, new(Operated: month), month, "설명").Menu ==
               S8.Scripting.CityFacilityMenu.OperateDisabled,
            "고유 시설은 빈 판에 「운용」을 두고, 운용한 달에는 흐려야 합니다.");
        Expect(Construction.UniqueBoost(UniqueFacilityKind.Development) == FacilityBoost.Development &&
               Construction.UniqueBoost(UniqueFacilityKind.Defense) == FacilityBoost.Defense &&
               Construction.UniqueBoost(UniqueFacilityKind.Gold) is null &&
               Construction.Operation(luoyang with { Kind = UniqueFacilityKind.Defense }, 90)
                   .SequenceEqual([(OperationValue.Defense, 60)]),
            "개발·방어 고유 시설은 그 내정에 가산하고, 금·군량은 내정 가산이 없어야 합니다.");
        TechniqueFacility[] granaries = [Special("granary", 1), Special("granary", 3)];
        Expect(Construction.CityBoosts([new("granary", 1), new(), new(), new(), new()],
            granaries)[FacilityBoost.GrainUpkeep] == 10 &&
               Construction.CityBoosts([new("granary", 3), new(), new(), new(), new()],
                   granaries)[FacilityBoost.GrainUpkeep] == 20,
            "군량고는 단계마다 군량 소비를 10·20% 줄여야 합니다.");
        TechniqueFacility[] barracks = [Special("barracks", 2)];
        Expect(Construction.CityBoosts([new("barracks", 2), new(), new(), new(), new()],
            barracks)[FacilityBoost.Recruit] == 8 &&
               Construction.UniqueBoost(UniqueFacilityKind.Cavalry) == FacilityBoost.CavalryCost &&
               Construction.UniqueBoost(UniqueFacilityKind.Ship) == FacilityBoost.ShipCost &&
               Construction.UniqueBoost(UniqueFacilityKind.Recruit) == FacilityBoost.Recruit,
            "병영은 징병 인원을, 기병·함선 고유 시설은 편제금 할인을 걸어야 합니다.");
        TechniqueFacility[] sieges = [Special("siege", 1), Special("siege", 3)];
        Expect(Construction.CityBoosts([new("siege", 1), new(), new(), new(), new()],
            sieges)[FacilityBoost.SiegeCost] == 5 &&
               Construction.CityBoosts([new("siege", 3), new(), new(), new(), new()],
                   sieges)[FacilityBoost.SiegeCost] == 15,
            "공성공방은 단계마다 공성 병기 편제금을 5·15% 깎아야 합니다.");
        TechniqueFacility[] drills = [Special("drill", 1), Special("drill", 3)];
        Expect(Construction.CityBoosts([new("drill", 1), new(), new(), new(), new()],
            drills)[FacilityBoost.OpeningMorale] == 3 &&
               Construction.CityBoosts([new("drill", 3), new(), new(), new(), new()],
                   drills)[FacilityBoost.OpeningMorale] == 8,
            "연병장은 단계마다 전투 시작 전의를 3·8 올려야 합니다.");
        TechniqueFacility[] envoys = [Special("diplomacy", 1), Special("diplomacy", 3)];
        Expect(Construction.CityBoosts([new("diplomacy", 1), new(), new(), new(), new()],
            envoys)[FacilityBoost.DiplomacyGift] == 5 &&
               Construction.CityBoosts([new("diplomacy", 3), new(), new(), new(), new()],
                   envoys)[FacilityBoost.DiplomacyGift] == 15,
            "외교부는 단계마다 외교 예물로 내는 금을 5·15% 깎아야 합니다.");
        TechniqueFacility[] taverns =
        [
            new("tavern-2", "주점", 2, "객잔", "주점", "", 750, 3, [], Existing: true),
            new("tavern-3", "주점", 3, "대객잔", "객잔", "", 1200, 4, [], Existing: true),
        ];
        Expect(Construction.CityBoosts([new(), new("주점", 2), new(), new(), new()],
            taverns)[FacilityBoost.TavernReward] == 10 &&
               Construction.CityBoosts([new(), new("주점", 3), new(), new(), new()],
                   taverns)[FacilityBoost.TavernReward] == 20,
            "주점 증축은 단계마다 의뢰 금 보수를 10·20% 늘려야 합니다.");
        TechniqueFacility[] halls =
        [
            new("palace-2", "궁성", 2, "정청", "궁성", "", 1100, 3, [], Existing: true),
            new("palace-3", "궁성", 3, "대정전", "정청", "", 1800, 4, [], Existing: true),
            new("market-3", "시장", 3, "대시장", "장시", "", 1200, 4, [], Existing: true),
        ];

        var hall = Construction.CityBoosts([new(), new("궁성", 2), new(), new(), new()], halls);
        var grand = Construction.CityBoosts([new(), new("궁성", 3), new("시장", 3), new(), new()], halls);
        Expect(hall.Count == 5 && hall[FacilityBoost.Development] == 5 && hall[FacilityBoost.Technology] == 5 &&
               grand[FacilityBoost.PublicOrder] == 10 && grand[FacilityBoost.Commerce] == Construction.BoostCap,
            "궁성 증축은 내정 다섯 값 모두에 5·10% 를 더하고, 같은 항목의 합은 한도를 넘지 않아야 합니다.");
        checks += 10;

        // 건설 임무: 공사 중이고 목표치 전인 카드에만, 카드마다 정원까지(주인공은 세지 않음), 한 장수는 한 곳.
        var duty = ConstructionDutyState.Empty;
        Expect(ConstructionDuties.CheckApply(duty, done, 1, table, 9, 101) is not null,
            "공사가 없는 카드에 지원되면 안 됩니다.");
        Expect(ConstructionDuties.CheckApply(duty, reached, 1, table, 9, 101) is not null,
            "목표치에 닿은 카드에 지원되면 안 됩니다.");
        duty = ConstructionDuties.Apply(ConstructionDuties.Apply(duty, 9, 1, 101), 9, 1, 102);
        Expect(ConstructionDuties.CheckApply(duty, both, 1, table, 9, 103) is not null &&
               ConstructionDuties.CheckApply(duty, both, 1, table, 9, 104, player: 104) is null &&
               ConstructionDuties.CheckApply(duty, both, 0, table, 9, 101) is not null,
            "정원과 겹친 지원의 거절이 맞지 않습니다.");
        checks += 3;

        // 달마다 맡은 장수의 정치만큼(빠진 장수는 0), 분기 예측은 석 달 몫, 새 분기에는 지원을 비운다.
        var cities = new Dictionary<ushort, ConstructionSlot[]> { [9] = both };
        var monthly = ConstructionDuties.Advance(cities, duty, (officer, _) => officer == 101 ? 70 : null);
        Expect(monthly[9][1].Points == 70 && monthly[9][0] == both[0], "한 달 진척은 맡은 장수 정치의 합입니다.");
        Expect(ConstructionDuties.PeriodForecast(10, [70, 50]) == 10 + 3 * 120 &&
            ConstructionDuties.MonthlyRecord(80) == 10,
            "분기 예측과 임무실적이 맞지 않습니다.");
        Expect(ConstructionDuties.StartPeriod(duty with { Period = 1 }, 2).Duties.Count == 0 &&
               ConstructionDuties.StartPeriod(duty with { Period = 2 }, 2).Duties.Count == 1,
               "새 분기에만 지원을 비웁니다.");
        Expect(ConstructionDuties.Withdraw(duty, 101).Duties.Single().Officers.SequenceEqual(new ushort[] { 102 }) &&
               ConstructionDuties.Prune(duty, new Dictionary<ushort, ConstructionSlot[]> { [9] = done },
                   table).Duties.Count == 0,
            "거두기와 끝난 공사의 지원 정리가 맞지 않습니다.");
        checks += 4;

        // 완공 시설 효과: 지금 완공 단계의 값(증축 중에는 앞 단계), 기존 시설 Lv.1 은 없음, 같은 항목은 합쳐 20% 까지.
        TechniqueFacility[] effects =
        [
            Special("farm", 2), Existing("village", 3), Existing("market", 2), Existing("market", 3),
            Existing("gate", 2),
        ];
        ConstructionSlot[] city =
        [
            new("farm", 2), new("village", 3), new("gate", 1, 2, 30), new("market", 2, 3, 10), new(),
        ];
        var boosts = Construction.CityBoosts(city, effects);
        Expect(boosts[FacilityBoost.Development] == 20 && boosts[FacilityBoost.Commerce] == 10 &&
               !boosts.ContainsKey(FacilityBoost.Defense) && boosts.Count == 2,
            "시설 효과는 완공 단계 값이고 같은 항목은 20% 까지입니다.");
        Expect(Construction.CityBoosts([new("research", 1), new(), new(), new(), new()], [Special("research", 1)])
                   .SequenceEqual([new KeyValuePair<FacilityBoost, int>(FacilityBoost.SchemeResearch, 10)]),
            "공방(연구 공방) Lv.1 은 비책 연구 +10% 입니다.");
        checks += 2;

        return checks;
    }
}
