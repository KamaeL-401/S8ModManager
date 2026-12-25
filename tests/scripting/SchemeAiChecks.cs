using S8.Titles;

// 난세의 암류 2단계: AI 의 비책 작업 고르기와 이간 대상 고르기.
internal static class SchemeAiChecks
{
    private const byte Force = 3;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static readonly SchemeDefinition Watch = new(SchemeOperations.InternalWatch, "내부 단속", "",
        new SchemeCost(1200, 15, 1), new SchemeCost(450, 10, 1), 2);
    private static readonly SchemeDefinition Alienation = new(SchemeOperations.Alienation, "이간", "",
        new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2);
    private static readonly SchemeDefinition[] Order = [Watch, Alienation];

    private static WorkContext City(ushort city, long gold, ushort officer = 0, long technology = 2000) =>
        new(Force, city, officer == 0 ? (ushort)(city + 100) : officer, true, technology, gold, 100);

    private static SchemeState Known(params string[] schemes) => SchemeState.Empty with
    {
        Known = new Dictionary<string, string[]> { [Force.ToString()] = schemes },
    };

    public static int Run()
    {
        int checks = LearningChecks();

        // 우선순위: 내부 단속 연구 → 준비 → 이간 연구 → 준비
        var first = SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 5000)]);
        Expect(first is { Kind: SchemeWorkKind.Research } && first.Scheme == Watch,
            "처음에 내부 단속 연구를 고르지 않았습니다.");
        var prepare = SchemeAi.PlanWork(Known(SchemeOperations.InternalWatch), Order, [City(10, 5000)]);
        Expect(prepare is { Kind: SchemeWorkKind.Prepare } && prepare.Scheme == Watch,
            "연구 뒤 내부 단속 준비를 고르지 않았습니다.");

        var full = Known(SchemeOperations.InternalWatch) with
        {
            Stock = new Dictionary<string, int> { [$"{Force}:{SchemeOperations.InternalWatch}"] = 2 },
        };

        var next = SchemeAi.PlanWork(full, Order, [City(10, 5000)]);
        Expect(next is { Kind: SchemeWorkKind.Research } && next.Scheme == Alienation,
            "단속 재고가 차면 이간 연구로 넘어가지 않았습니다.");
        checks += 3;

        // 금 여유: 비용의 2배 미만이면 건너뛰고, 여러 도시면 금이 많은 곳
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 2399)]) is null,
            "금이 비용의 2배 미만인데 작업했습니다.");
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 2400)]) is not null,
            "금이 비용의 2배인데 작업하지 않았습니다.");
        var richer = SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 3000), City(11, 9000), City(12, 9000)]);
        Expect(richer?.Context.City == 11, "금이 많은 도시(같으면 번호가 작은 곳)를 고르지 않았습니다.");
        Expect(SchemeAi.PlanWork(SchemeState.Empty, Order, [City(10, 9000, technology: 1999)]) is null,
            "기술이 모자란 도시에서 작업했습니다.");
        checks += 4;

        checks += ProducingCityChecks();
        checks += PurposeChecks();
        checks += ReserveChecks();
        checks += PrepareResearchChecks();
        checks += BattleGainChecks();
        checks += TechniqueChoiceChecks();

        return checks;
    }

    private static SchemeState WithPrepareJob(SchemeState state, ushort city) => state with
    {
        Jobs = [.. state.Jobs, new SchemeJob(state.NextJobId, Force, city, (ushort)(city + 100), SchemeWorkKind.Prepare,
            SchemeOperations.InternalWatch, 1)],
        NextJobId = state.NextJobId + 1,
    };

    private static ResearchProject PrepareProject(ushort city, string target = SchemeOperations.InternalWatch) =>
        new(Force, city, ResearchTrack.Guard, target, 160, 0, [(ushort)(city + 200)], true);

    // 재고를 만드는 도시는 세력마다 3곳. 플레이어 세력은 주인공 도시 한 자리를 비워 두고 나머지 2곳.
    private static int ProducingCityChecks()
    {
        var two = WithPrepareJob(WithPrepareJob(Known(SchemeOperations.InternalWatch), 10), 11);
        var producing = SchemeWorkshop.ProducingCities(two, [PrepareProject(12)], Force);
        Expect(producing.SetEquals(new ushort[] { 10, 11, 12 }), "공방 준비와 준비 연구 도시를 함께 세지 않았습니다.");
        Expect(SchemeWorkshop.CheckProducingCity(producing, 13) is not null, "넷째 도시에서 재고를 만들게 했습니다.");
        Expect(SchemeWorkshop.CheckProducingCity(producing, 12) is null, "이미 만드는 도시를 막았습니다.");
        Expect(SchemeWorkshop.ProducingCities(two, [PrepareProject(12) with { Prepare = false }], Force).Count == 2,
            "배우는 연구를 재고 만드는 도시로 셌습니다.");
        Expect(SchemeWorkshop.ProducingCities(two, [], 9).Count == 0, "다른 세력의 작업을 셌습니다.");

        // 공방 검사도 막는다(이미 작업 중인 도시가 아닌 곳, 작업 정원이 남은 경우).
        var one = WithPrepareJob(Known(SchemeOperations.InternalWatch), 10);
        var watch = new SchemeDefinition(SchemeOperations.InternalWatch, "", "", new SchemeCost(1200, 15, 1),
            new SchemeCost(450, 10, 1), 9);
        var full = SchemeWorkshop.ProducingCities(one, [PrepareProject(11), PrepareProject(12)], Force);
        Expect(SchemeWorkshop.Check(one, watch, SchemeWorkKind.Prepare, City(13, 5000), full) is not null,
            "공방이 넷째 도시에서 준비를 시작했습니다.");
        Expect(SchemeWorkshop.Check(one, watch, SchemeWorkKind.Prepare, City(13, 5000)) is null,
            "준비 연구를 넘기지 않았는데 막았습니다.");

        // 플레이어 세력: 주인공 도시(20)는 늘 되고, 다른 도시는 2곳까지.
        var others = new HashSet<ushort> { 10, 11 };
        Expect(SchemeWorkshop.CheckProducingCity(others, 12, reserved: 20) is not null,
            "주인공 도시 말고 셋째 도시를 열었습니다.");
        Expect(SchemeWorkshop.CheckProducingCity(others, 20, reserved: 20) is null, "주인공 도시를 막았습니다.");
        Expect(SchemeWorkshop.CheckProducingCity(new HashSet<ushort> { 10, 20 }, 11, reserved: 20) is null,
            "주인공 도시를 다른 도시 자리로 셌습니다.");

        return 10;
    }

    private static ForceOutlook Outlook(long gold = 50000, long grain = 100000, long troops = 50000, int wounded = 0,
        long border = 30000, long enemy = 20000, params byte[] harmed) =>
        new(gold, grain, troops, 5, wounded, border, enemy, harmed);

    // 비책 쓰기: 형편에 맞는 것이 앞선다.
    private static int PurposeChecks()
    {
        TargetOutlook prey = new(4, 60, 10000, 30000, 0, 0), threat = new(5, 30, 60000, 20000, 0, 4);
        Expect(SchemeAi.Focus([prey, threat]) == 4, "약하고 적대하는 세력을 노리지 않았습니다.");
        Expect(SchemeAi.Threat([prey, threat]) == 5, "병력이 앞서는 세력을 위협으로 보지 않았습니다.");
        Expect(SchemeAi.Threat([prey]) is null, "앞서는 세력이 없는데 위협을 골랐습니다.");

        int Score(SchemeOption option, ForceOutlook self, TargetOutlook? target, int month = 1) =>
            SchemeAi.UseScore(option, Force, self, target, 4, 5, month, 2000);
        var self = Outlook();

        // 치유는 부상병이 쌓였을 때만.
        Expect(Score(new(SchemeEffects.Heal, Force, 1), self, null) == 0, "부상병이 없는데 치유를 썼습니다.");
        Expect(Score(new(SchemeEffects.Heal, Force, 1), Outlook(wounded: 5000), null) >= 80,
            "부상병이 쌓였는데 치유를 미뤘습니다.");

        // 봉인은 자기를 해치는 세력에, 아니면 재고가 쌓인 세력에 봉인 달에만.
        Expect(Score(new(SchemeEffects.Seal, 5, 1), Outlook(harmed: 5), threat) >= 85,
            "해치는 세력을 봉인하지 않았습니다.");
        int sealMonth = Enumerable.Range(1, 4).First(month => SchemeAi.MaySeal(Force, month));
        Expect(Score(new(SchemeEffects.Seal, 5, 1), self, threat, sealMonth + 1) == 0,
            "봉인 달이 아닌데 봉인했습니다.");
        Expect(Score(new(SchemeEffects.Seal, 4, 1), self, prey, sealMonth) == 0, "재고가 없는 세력을 봉인했습니다.");

        // 오합은 위협하는 세력에, 수탈은 노리는 세력에.
        Expect(Score(new(SchemeEffects.Rabble, 5, 1, 2), self, threat) > Score(new(SchemeEffects.Rabble, 4, 1, 2),
            self, prey),
            "오합을 위협하는 세력보다 다른 세력에 먼저 걸었습니다.");
        Expect(Score(new(SchemeEffects.Plunder, 4, 1, 2), self, prey) > Score(new(SchemeEffects.Plunder, 5, 1, 2),
            self, threat),
            "수탈을 노리는 세력에 먼저 걸지 않았습니다.");

        // 금이 모자라면 구재가 수탈보다 앞선다. 금이 넉넉하면 수탈이 앞선다.
        var poor = Outlook(gold: 1000);
        SchemeOption wealth = new(SchemeEffects.Wealth, Force, 1), plunder = new(SchemeEffects.Plunder, 5, 1, 1);
        Expect(SchemeAi.ChooseUse([plunder, wealth],
            option => Score(option, poor, option.Target == 5 ? threat : null)) == wealth,
            "금이 모자란데 구재를 미뤘습니다.");
        Expect(SchemeAi.ChooseUse([wealth, plunder],
            option => Score(option, self, option.Target == 5 ? threat : null)) == plunder,
            "금이 넉넉한데 구재를 먼저 썼습니다.");

        // 독천은 부상병이 쌓인 세력에만.
        Expect(Score(new(SchemeEffects.Poison, 4, 1), self, prey) == 0, "부상병이 없는 세력에 독천을 썼습니다.");
        Expect(Score(new(SchemeEffects.Poison, 4, 1), self, prey with { Wounded = 4000 }) > 0,
            "부상병이 쌓인 세력에 독천을 미뤘습니다.");
        Expect(SchemeAi.ChooseUse([new(SchemeEffects.Seal, 4, 1)], option => Score(option, self, prey)) is null,
            "쓸 값이 없는 비책을 골랐습니다.");

        // 재고 순서: 위협받으면 오합, 금이 모자라면 구재가 앞선다.
        SchemeDefinition Def(string id) => new(id, id, "", new SchemeCost(2400, 20, 3), new SchemeCost(800, 10, 1), 2);
        SchemeDefinition[] defs =
            [Def(SchemeOperations.Alienation), Def(SchemeEffects.Rabble), Def(SchemeEffects.Wealth)];
        Expect(SchemeAi.PrepareOrder(defs, Outlook(border: 1000, enemy: 9000))[0].Id == SchemeEffects.Rabble,
            "위협받는데 오합 재고를 먼저 만들지 않았습니다.");
        Expect(SchemeAi.PrepareOrder(defs, Outlook(gold: 100, border: 9000, enemy: 1000))[0].Id == SchemeEffects.Wealth,
            "금이 모자란데 구재 재고를 먼저 만들지 않았습니다.");
        Expect(SchemeAi.PrepareOrder(defs, Outlook(border: 9000, enemy: 1000))[0].Id == SchemeOperations.Alienation,
            "평소 순서가 바뀌었습니다.");

        return 18;
    }

    // 전투 직전 비책: 걸었을 때 이길 가능성이 가장 많이 오르는 것을, 오르는 양이 작으면 아낀다.
    private static int BattleGainChecks()
    {
        string[] own = [SchemeEffects.Rally, SchemeEffects.Throng];
        var even = new SchemeAi.BattleOdds(10000, 10000);
        Expect(SchemeAi.BattleGain(SchemeEffects.Rally, even) == 94, "고무의 기대값 셈이 바뀌었습니다.");
        Expect(SchemeAi.BattleGain(SchemeEffects.Throng, even) == 48, "용중의 기대값 셈이 바뀌었습니다.");
        Expect(SchemeAi.ChooseBattleScheme([SchemeEffects.Throng, SchemeEffects.Rally], even) == SchemeEffects.Rally,
            "팽팽한 싸움에서 기대값이 큰 고무를 고르지 않았습니다.");
        Expect(SchemeAi.ChooseBattleScheme(own, new(40000, 10000)) is null, "이길 것이 뻔한 싸움에 비책을 썼습니다.");
        Expect(SchemeAi.ChooseBattleScheme(own, new(2000, 20000)) is null, "질 것이 뻔한 싸움에 비책을 썼습니다.");

        // 원군이 많으면 절도가 고무보다 낫고, 원군이 없으면 절도는 값이 없다.
        var relief = new SchemeAi.BattleOdds(10000, 8000, 20000);
        Expect(SchemeAi.BattleGain(SchemeEffects.Cutoff, relief) > SchemeAi.BattleGain(SchemeEffects.Rally, relief),
            "원군이 많은데 절도가 고무보다 못하다고 봤습니다.");
        Expect(SchemeAi.BattleGain(SchemeEffects.Cutoff, new(10000, 8000, 12000)) == 0,
            "묶을 원군이 없는데 절도에 값을 줬습니다.");

        // 상대를 깎는 연환·무책도 같은 잣대로 견준다.
        Expect(SchemeAi.BattleGain(SchemeEffects.Chain, even) > 0 &&
               SchemeAi.BattleGain(SchemeEffects.Chain, even) < SchemeAi.BattleGain(SchemeEffects.Rally, even),
            "연환의 기대값이 고무와 견줘 어긋났습니다.");
        return 8;
    }

    private static int ReserveChecks()
    {
        TargetOutlook border = new(4, 80, 5000, 5000, 0, 0);
        var self = Outlook(gold: ForceOutlook.GoldPerCity * 5, grain: 50000);
        int Use(string id, ForceOutlook outlook, TargetOutlook? target = null) =>
            SchemeAi.UseScore(new(id, target?.Force ?? Force, 10), Force, outlook, target, null, null, 0, 3000);
        Expect(Use(SchemeEffects.Wealth, self) == 0 && Use(SchemeEffects.Granary, self) == 0 &&
               Use(SchemeEffects.Rabble, self, border) == 0, "비축이 충분하거나 목표가 없는 평시 발동");
        Expect(Use(SchemeEffects.Wealth, self with { Gold = self.Gold - 1 }) > 0 &&
               Use(SchemeEffects.Granary, self with { Grain = self.Grain - 1 }) > 0, "비축 부족 시 발동");

        int Goal(string id, bool guard, params TargetOutlook[] targets) =>
            SchemeAi.StockGoal(id, guard, self, targets, 3000);
        var stronger = border with { TheirBorder = border.OurBorder + 1 };
        Expect(Goal(SchemeEffects.Rally, false) == 0 && Goal(SchemeEffects.Wealth, false, stronger) == 0 &&
               Goal(SchemeEffects.Rally, false, border) == 1 && Goal(SchemeEffects.Rally, false, stronger) == 2 &&
               Goal(Watch.Id, true, stronger) == 2 && Goal(Alienation.Id, false, stronger) == 1,
            "접경 세력과 용도에 따른 비축 목표");
        var known = Known(Watch.Id);
        PlannedWork? Workshop(SchemeState state, int goal, params ResearchProject[] projects) =>
            SchemeAi.PlanWork(state, [Watch], [City(13, 5000)], reserved:
                id => SchemeAi.ReservedWithResearch(state, projects, Force, id), stockGoal: _ => goal);
        Expect(Workshop(known, 0) is null && Workshop(SchemeState.Empty, 0)?.Kind == SchemeWorkKind.Research,
            "비축 목표 0일 때 최초 연구만 허용");
        Expect(Workshop(known, 1, PrepareProject(10)) is null &&
               Workshop(known, 2, PrepareProject(10))?.Kind == SchemeWorkKind.Prepare &&
               Workshop(WithPrepareJob(known, 12), 2, PrepareProject(10)) is null, "두 경로의 예약을 합산");
        PrepareCity[] places = [new(10, [new(210, 80, false)]), new(11, [new(211, 80, false)])];

        var old = new ResearchState([PrepareProject(10), PrepareProject(11) with { Points = 80 }]);
        ResearchState Prepare(SchemeState state) => SchemeAi.PlanPrepareResearch(old, state, Force, [Watch],
            places, _ => 1, _ => 160, _ => ResearchTrack.Guard);
        Expect(Prepare(known).Projects.Single() is { City: 11, Points: 80 }, "진척이 높은 기존 예약 보존");
        Expect(Prepare(WithPrepareJob(known, 12)).Projects.Count == 0, "기존 공방 작업을 중복 예약");

        return 7;
    }

    // 기법 개방: 고유 기법이 있으면 그 길을 먼저, 아니면 형편에 맞는 기법.
    private static int TechniqueChoiceChecks()
    {
        TechniqueAi.Node N(string key, params string[] requires) => new(key, requires);
        // root → gold, root → path → unique, root → attack
        TechniqueAi.Node[] tree =
            [N("root"), N("gold", "root"), N("path", "root"), N("unique", "path"), N("attack", "root")];
        var values = new Dictionary<string, int> { ["root"] = 1, ["gold"] = 50, ["path"] = 5, ["unique"] = 1,
            ["attack"] = 40 };
        int Value(string key) => values[key];
        Expect(TechniqueAi.PathTo(tree, "unique").SetEquals(["unique", "path", "root"]),
            "고유 기법의 선행 길을 잘못 셌습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string>(), "unique", Value) == "root",
            "처음에 열 수 있는 노드를 고르지 않았습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string> { "root" }, "unique", Value) == "path",
            "고유 기법의 선행보다 값 큰 다른 기법을 먼저 열었습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string> { "root", "path" }, "unique", Value) == "unique",
            "열 수 있는 고유 기법을 미뤘습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string> { "root" }, null, Value) == "gold",
            "값이 큰 기법을 고르지 않았습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string> { "root", "path", "unique" }, "unique", Value) == "gold",
            "고유 기법을 연 뒤 값 순서로 돌아가지 않았습니다.");
        Expect(TechniqueAi.Choose(tree, new HashSet<string>(tree.Select(node => node.Key)), "unique", Value) is null,
            "다 열었는데 고를 것을 냈습니다.");

        // 형편: 금이 모자라면 금 기법, 위협받으면 수비 기법, 치안이 낮으면 치안 기법이 앞선다.
        TechniqueDefinition Def(TechniqueEffectKind kind, TechniqueSide side = TechniqueSide.Any) =>
            new(null, [new TechniqueEffect(kind, 10, 5, Side: side)]);
        var gold = Def(TechniqueEffectKind.Gold);
        var defend = Def(TechniqueEffectKind.Defense, TechniqueSide.Defending);
        var order = Def(TechniqueEffectKind.PublicOrder);
        var calm = Outlook(border: 9000, enemy: 1000);
        Expect(TechniqueAi.Score(gold, Outlook(gold: 100, border: 9000, enemy: 1000), 90) >
               TechniqueAi.Score(defend, Outlook(gold: 100, border: 9000, enemy: 1000), 90),
               "금이 모자란데 금 기법을 미뤘습니다.");
        Expect(TechniqueAi.Score(defend, Outlook(border: 1000, enemy: 9000), 90) >
               TechniqueAi.Score(gold, Outlook(border: 1000, enemy: 9000), 90), "위협받는데 수비 기법을 미뤘습니다.");
        Expect(TechniqueAi.Score(order, calm, 50) > TechniqueAi.Score(gold, calm, 50),
            "치안이 낮은데 치안 기법을 미뤘습니다.");
        Expect(TechniqueAi.Score(order, calm, 90) < TechniqueAi.Score(gold, calm, 90),
            "치안이 높은데 치안 기법을 앞세웠습니다.");

        return 11;
    }

    private static int LearningChecks()
    {
        ResearchState Plan(ResearchState state, SchemeState schemes, params PrepareCity[] eligible) =>
            SchemeAi.PlanLearning(state, schemes, Force, Order, [10, 11], eligible,
                scheme => scheme == Watch ? ResearchTrack.Guard : ResearchTrack.Scheme);
        PrepareCity city = new(10, [new(1, 90, false), new(2, 85, false), new(3, 70, false)]);
        var technique = SchemeResearch.AutoTechnique(ResearchState.Empty, Force, [(city.City, city.Researchers)]);
        var plan = Plan(technique, SchemeState.Empty, city, new PrepareCity(11, [new(4, 60, false)]));
        Expect(plan.Projects.Count == 3 && plan.Projects.All(p => p.City == 10 && p.Officers.Length == 1) &&
            plan.Projects.SelectMany(p => p.Officers).Distinct().Count() == 3,
            "기법·비책·방책에 한 명씩 나누거나 세력 내 중복 연구를 막지 못했습니다.");

        var scheme = plan.Projects.Single(p => p.Track == ResearchTrack.Scheme);
        Expect(!scheme.Prepare && scheme.Target == Alienation.Id && scheme.Goal == SchemeResearch.Goal(3, 2),
            "신규 비책에 플레이어와 같은 연구 목표치를 쓰지 않았습니다.");
        var guard = plan.Projects.Single(p => p.Track == ResearchTrack.Guard) with { Points = 1 };
        var paused = Plan(new ResearchState([guard]), SchemeState.Empty);
        Expect(paused.Projects.Single() is { Points: 1, Officers.Length: 0 },
            "기술 미달 도시에서 진행도를 잃었거나 연구를 계속했습니다.");

        PrepareCity lone = new(10, [new(7, 80, false)]);
        var resumed = Plan(SchemeResearch.AutoTechnique(paused, Force, [(lone.City, lone.Researchers)]),
            SchemeState.Empty, lone);
        Expect(resumed.Projects.Single(p => p.Track == ResearchTrack.Guard) is { Points: 1, Officers: [7] } &&
            resumed.Projects.Single(p => p.Track == ResearchTrack.Technique).Officers.Length == 0,
            "한 명뿐인 장수가 기존 방책 연구를 이어받지 않았습니다.");
        var result = SchemeResearch.Advance(resumed, id => new Researcher(id, guard.Goal, false));
        Expect(result.Completed.Single() is { Track: ResearchTrack.Guard, Prepare: false },
            "월별 정산에서 방책 연구를 끝내지 못했습니다.");

        var paid = SchemeState.Empty with { Jobs =
            [new SchemeJob(1, Force, 10, 1, SchemeWorkKind.Research, Watch.Id, 1)] };
        var remaining = Plan(ResearchState.Empty, paid, city).Projects.Single();
        Expect(remaining.Target == Alienation.Id && !remaining.Officers.Contains((ushort)1),
            "공방과 연구 목표나 담당 장수가 겹쳤습니다.");
        Expect(Plan(plan, Known(Watch.Id, Alienation.Id), city).Projects.All(p => p.Track == ResearchTrack.Technique),
            "이미 배운 목표를 다시 연구했습니다.");

        return 7;
    }

    // AI 의 준비 연구: 재고를 만드는 도시가 3곳이 될 때까지 장수가 있는 도시에 맡긴다.
    private static int PrepareResearchChecks()
    {
        var known = Known(SchemeOperations.InternalWatch, SchemeOperations.Alienation);
        SchemeDefinition[] order = [Alienation, Watch];
        PrepareCity Place(ushort city, params int[] intelligence) =>
            new(city, [.. intelligence.Select((value, i) => new Researcher((ushort)(city * 10 + i), value, false))]);
        ResearchState Plan(ResearchState research, SchemeState schemes, params PrepareCity[] cities) =>
            SchemeAi.PlanPrepareResearch(research, schemes, Force, order, cities, scheme => scheme.StockLimit,
                _ => 160, scheme => scheme == Watch ? ResearchTrack.Guard : ResearchTrack.Scheme);

        var planned =
            Plan(ResearchState.Empty, known, Place(10, 50), Place(11, 90, 80, 70), Place(12, 60), Place(13, 40),
            Place(14));
        var mine = planned.Projects.Where(project => project.Prepare).ToList();
        Expect(mine.Count == 3, "준비 연구를 세 도시에 맡기지 않았습니다.");
        Expect(mine.Select(project => project.City).Order().SequenceEqual(new ushort[] { 10, 11, 12 }),
            "기여가 큰 도시부터 맡기지 않았습니다.");

        var first = mine.Single(project => project.City == 11);
        Expect(first.Target == SchemeOperations.Alienation && first.Officers.SequenceEqual(new ushort[] { 110, 111 }),
            "첫 도시에 이간 준비와 기여 큰 두 장수를 두지 않았습니다.");

        // 재고 상한(2)을 예약까지 쳐서 넘지 않는다: 이간 둘, 단속 하나.
        Expect(mine.Count(project => project.Target == SchemeOperations.Alienation) == 2 &&
               mine.Count(project => project.Target == SchemeOperations.InternalWatch) == 1,
            "예약 재고를 넘겨 준비를 맡겼습니다.");
        Expect(ReferenceEquals(Plan(planned, known, Place(10, 50), Place(11, 90, 80, 70), Place(12, 60), Place(13, 40)),
            planned), "바뀐 것이 없는데 새 상태를 만들었습니다.");

        // 공방 준비 작업이 있는 도시도 세므로 두 곳만 더 맡긴다.
        var withJob = Plan(ResearchState.Empty, WithPrepareJob(known, 20), Place(10, 50), Place(11, 90), Place(12, 60));
        Expect(withJob.Projects.Count == 2, "공방 준비 도시를 세지 않고 맡겼습니다.");

        // 도시를 잃으면 거두고, 장수가 없으면 맡기지 않는다.
        Expect(Plan(planned, known,
            Place(11, 90, 80, 70)).Projects.All(project => project.City != 10 && project.City != 12),
            "잃은 도시의 준비 연구를 남겼습니다.");
        Expect(Plan(ResearchState.Empty, known, Place(14)).Projects.Count == 0, "장수가 없는 도시에 맡겼습니다.");

        // 기법 연구를 맡은 장수는 데려가지 않는다.
        var technique =
            new ResearchState([new ResearchProject(Force, 11, ResearchTrack.Technique, "기법 개방서", 1000, 0, [110])]);
        Expect(Plan(technique, known, Place(11, 90, 80, 70)).Projects.Single(project => project.Prepare).Officers
            .SequenceEqual(new ushort[] { 111, 112 }), "기법 연구 장수를 준비 연구에 데려갔습니다.");

        // 모르는 비책은 맡기지 않는다.
        Expect(Plan(ResearchState.Empty, SchemeState.Empty, Place(10, 50)).Projects.Count == 0,
            "모르는 비책의 준비를 맡겼습니다.");
        return 10;
    }
}
