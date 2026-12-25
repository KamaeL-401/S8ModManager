using S8.Titles;

// 풍운 기법 효과: 균형 표 읽기, 세력 효과 합산과 한도, 병종·수비 조건, 연구 가산, 시나리오 시작 기법.
internal static class TechniqueChecks
{
    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static void Rejects(Action action, string message)
    {
        try
        {
            action();
        }
        catch (InvalidDataException)
        {
            return;
        }

        throw new InvalidOperationException(message);
    }

    private const string Small = """
        {
          "limits": { "gold": 10, "salary": -6, "attack": 5 },
          "techniques": {
            "a": { "name": "가", "effects": [ { "kind": "gold", "percent": 6 }, { "kind": "salary", "percent": -4 } ] },
            "b": { "effects": [ { "kind": "gold", "percent": 7 }, { "kind": "salary", "percent": -4 } ] },
            "c": { "effects": [ { "kind": "attack", "percent": 4, "troop": "cavalry" },
                               { "kind": "defense", "percent": 3, "side": "defending" } ] },
            "d": { "effects": [ { "kind": "research", "percent": 10, "track": "scheme" }, { "kind": "research", "percent": 5 },
                               { "kind": "publicOrder", "amount": 2 } ] }
          }
        }
        """;

    public static int Run()
    {
        int checks = 0;
        var balance = TechniqueBalance.Parse(Small, "시험");

        // 합산과 한도: 금 6+7=13 은 10 에서, 봉록 -8 은 -6 에서 멈춘다. 같은 기법을 두 번 적어도 한 번만 센다.
        var both = new TechniqueBonus(balance, ["a", "b", "a"]);
        Expect(both.Percent(TechniqueEffectKind.Gold) == 10, "금 수입 한도가 걸리지 않았습니다.");
        Expect(both.Percent(TechniqueEffectKind.Salary) == -6, "봉록 감소 한도가 걸리지 않았습니다.");
        Expect(new TechniqueBonus(balance, ["a"]).Percent(TechniqueEffectKind.Gold) == 6,
            "한 기법의 금 수입이 다릅니다.");
        Expect(new TechniqueBonus(balance, ["없음"]).IsEmpty, "없는 기법이 효과를 냈습니다.");
        checks += 4;

        // 병종·수비 조건: 기병(5~8)만, 수비할 때만.
        var army = new TechniqueBonus(balance, ["c"]);
        Expect(army.BattlePercent(TechniqueEffectKind.Attack, 6, false) == 4, "기병 공격 가산이 없습니다.");
        Expect(army.BattlePercent(TechniqueEffectKind.Attack, 2, false) == 0, "보병이 기병 가산을 받았습니다.");
        Expect(army.BattlePercent(TechniqueEffectKind.Defense, 2, true) == 3, "수비 방어 가산이 없습니다.");
        Expect(army.BattlePercent(TechniqueEffectKind.Defense, 2, false) == 0, "공격 측이 수비 가산을 받았습니다.");
        Expect(TechniqueBonus.Scale(1234, 4) == 49 && TechniqueBonus.Scale(1234, -6) == -74, "백분율 적용이 다릅니다.");
        checks += 5;

        // 연구: 갈래를 정한 가산은 그 갈래만, 정하지 않은 가산은 모든 갈래.
        var study = new TechniqueBonus(balance, ["d"]);
        Expect(study.ResearchPercent(ResearchTrack.Scheme) == 15 && study.ResearchPercent(ResearchTrack.Technique) == 5,
            "연구 갈래별 가산이 다릅니다.");
        Expect(study.PublicOrder == 2, "치안 가산이 다릅니다.");
        checks += 2;

        // 연구 점수에 가산이 붙는다: 지력 90 한 번 실행(30)에 15% → 34.
        var state = SchemeResearch.Apply(SchemeResearch.SetTarget(ResearchState.Empty, 1, 10, ResearchTrack.Scheme,
            "x", 3, 10),
            1, 10, ResearchTrack.Scheme, 7);
        var boosted =
            SchemeResearch.Execute(state, new Researcher(7, 90, false),
                boost: (_, track) => study.ResearchPercent(track));
        Expect(boosted.Projects.Single().Points == 34,
            $"연구 가산 뒤 점수가 34가 아닙니다({boosted.Projects.Single().Points}).");
        var month = SchemeResearch.Advance(state, id => new Researcher(id, 80, false),
            (_, track) => study.ResearchPercent(track));
        Expect(month.State.Projects.Single().Points == 92, "달마다 진행에 연구 가산이 붙지 않았습니다.");
        checks += 2;

        // 잘못된 값은 읽을 때 막는다.
        Rejects(() =>
            TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"gold","percent":0}]}}}""", "시험"),
            "0% 효과를 받아들였습니다.");
        Rejects(() =>
            TechniqueBalance.Parse(
                """{"techniques":{"a":{"effects":[{"kind":"gold","percent":3,"troop":"cavalry"}]}}}""", "시험"),
            "금 수입에 병종을 받아들였습니다.");
        Rejects(() =>
            TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"golds","percent":3}]}}}""", "시험"),
            "없는 효과 종류를 받아들였습니다.");
        checks += 3;

        // 배포하는 균형 표와 시작 표: 공통 기법 83종과 고유 기법 8종 모두 효과가 있고, 시작 표의 기법은 모두 균형 표에 있다.
        var shipped = TechniqueBalance.Load(Path.Combine(AppContext.BaseDirectory, "technique-balance.json"));
        Expect(shipped.Techniques.Count(entry => entry.Value.Lineage is null) == 83 &&
               shipped.Techniques.Count(entry => entry.Value.Lineage is not null) == 8 &&
               shipped.Techniques.Values.All(each => each.Effects.Length > 0),
            "배포 균형 표의 기법 수나 효과가 다릅니다.");
        Expect(shipped.UniqueOf("cao")?.Value.Name == "둔전제" && shipped.UniqueOf("liang")?.Value.Name == "맹습돌격" &&
               shipped.UniqueOf("liu")?.Value.Name == "한실부흥" &&
               shipped.UniqueOf("sun") is { Value: { Name: "사병운용",
                   Effects: [{ Kind: TechniqueEffectKind.PrivateShare, Percent: 10, Amount: 70 },
                   { Kind: TechniqueEffectKind.PrivateIncomeShare, Percent: 10 },
                   { Kind: TechniqueEffectKind.SoldierType, Amount: 24 }] } } &&
               shipped.FounderCandidates.Any(entry => entry.Value.Name == "비책비축") &&
               shipped.FounderCandidates.Any(entry => entry.Value.Name == "안민정치") &&
               shipped.FounderCandidates.Any(entry => entry.Value.Name == "본진강화"),
            "배포 표의 계통별 고유 기법이 다릅니다.");
        checks += 1;

        var flat = shipped.Techniques.Keys.ToDictionary(key => key, _ => Array.Empty<string>());
        var start = TechniqueStartTable.Parse(
            File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "technique-start.json")),
            "시작 표", flat);
        Expect(start.Scenarios.Count == 64, "시나리오 수가 64가 아닙니다.");
        checks += 2;

        // 시나리오 찾기: 같은 날짜(184년 1월)의 실제·가상 시나리오를 군주로 가른다.
        Expect(start.Match(184, 1, [607, 132, 266]) == 184001, "184년 1월 장각 판을 찾지 못했습니다.");
        Expect(start.Match(200, 1, [521]) == 200001, "200년 1월 조조 판을 찾지 못했습니다.");
        Expect(start.Match(200, 2, [521]) is null, "시작 날짜가 아닌데 시나리오를 찾았습니다.");
        checks += 3;

        // 시작 기법 넣기: 군주로 찾고, 이미 기록이 있는 세력은 그대로 둔다.
        var table = TechniqueStartTable.Parse("""
            { "scenarios": { "200001": { "name": "시험", "forces": {
                "521": { "lord": "조조", "opened": ["a", "b"], "books": 1, "points": 300 },
                "222": { "lord": "원소", "opened": ["a"] } } } } }
            """, "시험", new Dictionary<string, string[]> { ["a"] = [], ["b"] = ["a"] });
        var kept = ResearchState.Empty with { Techniques = new() { [2] = new TechniqueStock(5, 0, ["c"]) } };
        var applied = table.Apply(kept, 200001, new Dictionary<byte, ushort> { [1] = 521, [2] = 222, [3] = 9 });
        Expect(applied.Techniques[1] is { Points: 300, Books: 1, Opened: ["a", "b"] },
            "조조 세력의 시작 기법이 다릅니다.");
        Expect(applied.Techniques[2].Opened is ["c"], "기록이 있던 세력의 기법을 덮어썼습니다.");
        Expect(!applied.Techniques.ContainsKey(3), "표에 없는 군주의 세력에 기법을 넣었습니다.");
        Rejects(() =>
            TechniqueStartTable.Parse("""{"scenarios":{"200001":{"forces":{"1":{"opened":["b","a"]}}}}}""", "시험",
            new Dictionary<string, string[]> { ["a"] = [], ["b"] = ["a"] }),
            "선행보다 앞에 적은 기법을 받아들였습니다.");
        checks += 4;

        // 세력 고유 기법: 계통 세력만 열고, 대표 기법을 연 기록은 고유 기법으로 바뀌며, 전법 조건이 걸린다.
        var uniques = TechniqueBalance.Parse("""
            {"techniques":{"a":{"effects":[{"kind":"gold","percent":2}]},
                           "u":{"lineage":"cao","replaces":"a","art":"x",
                                "effects":[{"kind":"attack","percent":5,"troop":"cavalry","tactics":[4,7]}]}}}
            """, "시험");
        var lineageState = ResearchState.Empty with { Techniques = new()
        {
            [1] = new TechniqueStock(0, 1, ["a", "b"], "cao"),
            [2] = new TechniqueStock(0, 1, [], "yuan"),
        } };

        Expect(SchemeResearch.UnlockTechnique(lineageState, 2, "u", [], "cao") == lineageState,
            "다른 계통이 고유 기법을 열었습니다.");
        Expect(SchemeResearch.UnlockTechnique(lineageState, 1, "u", [], "cao").Techniques[1].Opened!.Contains("u"),
            "계통 세력이 고유 기법을 열지 못했습니다.");
        var swappedState = uniques.WithUniqueSwaps(lineageState);
        Expect(swappedState.Techniques[1].Opened is ["u", "b"] &&
            swappedState.Techniques[2] == lineageState.Techniques[2] &&
               ReferenceEquals(uniques.WithUniqueSwaps(swappedState), swappedState),
               "대표 기법이 고유 기법으로 바뀌지 않았습니다.");

        var charge = new TechniqueBonus(uniques, ["u"]);
        Expect(charge.BattlePercent(TechniqueEffectKind.Attack, 6, false, 7) == 5 &&
               charge.BattlePercent(TechniqueEffectKind.Attack, 6, false, 0) == 0 &&
               charge.BattlePercent(TechniqueEffectKind.Attack, 2, false, 4) == 0, "전법 조건이 다르게 걸렸습니다.");
        Expect(TechniqueText.Describe(uniques.Techniques["u"].Effects[0]) == "기병 맹돌/돌격 공격 +5%",
            "전법 효과 문구가 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse(
                """{"techniques":{"u":{"lineage":"cao","effects":[{"kind":"gold","percent":2}]}}}""", "시험"),
            "대체할 노드 없는 고유 기법을 받아들였습니다.");
        checks += 6;

        // 창업 세력: 고르기 전에는 고유 기법이 없고, 고르면 그것 하나만 보이며 바꿀 수 없다.
        // AI 는 주인공이 군주인 세력을 건너뛰고 고르며, 고른 기법만 열 수 있다.
        var founders = TechniqueBalance.Parse("""
            {"techniques":{"a":{"effects":[{"kind":"gold","percent":2}]},"b":{"effects":[{"kind":"gold","percent":2}]},
                           "s":{"lineage":"founder","replaces":"a","art":"x","effects":[{"kind":"schemeStock","amount":1}]},
                           "t":{"lineage":"founder","replaces":"b","art":"y","effects":[{"kind":"gold","percent":3}]}}}
            """, "시험");
        var founderState = ResearchState.Empty with { Techniques = new() { [4] = new TechniqueStock(0, 2, []) } };
        Expect(founders.NeedsFounding(founderState.Techniques[4]) &&
            founders.UniquesFor(founderState.Techniques[4]).Count == 0 &&
               founders.UniqueOf(TechniqueBalance.FounderLineage) is null &&
               !founders.NeedsFounding(lineageState.Techniques[1]),
            "고르기 전의 창업 세력 판정이 다릅니다.");
        var picked = founders.WithFounding(founderState, 4, "s");
        Expect(picked.Techniques[4].Founding == "s" &&
               founders.UniquesFor(picked.Techniques[4]).Select(entry => entry.Key).SequenceEqual(["s"]) &&
               ReferenceEquals(founders.WithFounding(picked, 4, "t"), picked) &&
               ReferenceEquals(founders.WithFounding(lineageState, 1, "s"), lineageState),
            "창업 고유 기법을 고르지 못했거나 바꿀 수 있습니다.");

        var opened = SchemeResearch.UnlockTechnique(picked, 4, "s", [], "founder", founders.RivalsOf("s"));
        Expect(opened.Techniques[4].Opened is ["s"] &&
               SchemeResearch.UnlockTechnique(opened, 4, "t", [], "founder", founders.RivalsOf("t")) == opened &&
               SchemeResearch.UnlockTechnique(lineageState, 1, "s", [], "founder") == lineageState,
            "고른 창업 기법만 여는 규칙이 다릅니다.");
        var aiFounded = founders.WithAiFoundings(ResearchState.Empty, [4, 5, 6], skip: 6);
        Expect(aiFounded.Techniques[4].Founding == "s" && aiFounded.Techniques[5].Founding == "t" &&
               !aiFounded.Techniques.ContainsKey(6),
            "AI 의 창업 기법 선택이 다릅니다.");
        Rejects(() => TechniqueBalance.Parse("""
            {"techniques":{"a":{"effects":[{"kind":"gold","percent":2}]},
                           "s":{"lineage":"founder","replaces":"a","art":"x","effects":[{"kind":"gold","percent":1}]},
                           "t":{"lineage":"founder","replaces":"a","art":"y","effects":[{"kind":"gold","percent":1}]}}}
            """, "시험"), "같은 노드를 차지하는 창업 후보 둘을 받아들였습니다.");
        checks += 5;

        // 비책비축과 한실부흥: 재고 상한 가산, 명분 20마다 준비 점수 1%(기법이 정한 만큼까지), 분기 첫 달에만 쌓인다.
        Expect(new TechniqueBonus(founders, ["s"]).SchemeStock == 1 &&
            new TechniqueBonus(founders, ["t"]).SchemeStock == 0,
            "비책 재고 상한 가산이 다릅니다.");
        var mandate = new TechniqueBonus(TechniqueBalance.Parse(
            """{"techniques":{"m":{"effects":[{"kind":"mandate","percent":-5}]}}}""", "시험"), ["m"]);
        Expect(mandate.MandatePercent(0) == 0 && mandate.MandatePercent(59) == -2 &&
            mandate.MandatePercent(100) == -5 &&
               new TechniqueBonus(founders, ["s"]).MandatePercent(100) == 0, "명분에 따른 준비 점수 감소가 다릅니다.");
        Expect(SchemeResearch.Goal(3, 9, -5) == 456 && SchemeResearch.Goal(3, 9) == 480,
            "준비 목표치 감소가 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse("""{"techniques":{"m":{"effects":[{"kind":"mandate","percent":5}]}}}""", "시험"),
            "명분 효과의 양수 백분율을 받아들였습니다.");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.SchemeStock, Amount: 1)) == "익힌 비책마다 재고 상한 +1",
            "비책 재고 문구가 다릅니다.");
        checks += 5;

        // 안민정치: 비율은 더하고 상한은 가장 높은 것, 범위 밖 수치는 받지 않는다.
        var recovery = new TechniqueBonus(TechniqueBalance.Parse(
            """{"techniques":{"r":{"effects":[{"kind":"orderRecovery","percent":20,"amount":60}]}}}""", "시험"), ["r"]);
        Expect(recovery.OrderRecovery == (20, 60) && new TechniqueBonus(founders, ["s"]).OrderRecovery == (0, 0),
            "치안 회복 가산이 다릅니다.");
        Rejects(() => TechniqueBalance.Parse(
                """{"techniques":{"r":{"effects":[{"kind":"orderRecovery","percent":20}]}}}""", "시험"),
            "상한 없는 치안 회복 효과를 받아들였습니다.");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.OrderRecovery, 20, 60)) ==
               "치안 60 미만에서 치안 회복량 +20%(60까지)", "치안 회복 문구가 다릅니다.");
        checks += 3;

        // 본진강화: 감소율은 더하고 90% 를 넘지 않는다. 0 이나 음수는 받지 않는다.
        var fortified = TechniqueBalance.Parse(
            """{"techniques":{"g":{"effects":[{"kind":"buildingGuard","percent":5}]},"h":{"effects":[{"kind":"buildingGuard","percent":8}]}}}""",
            "시험");
        Expect(new TechniqueBonus(fortified, ["g", "h"]).BuildingGuard == 13 &&
            new TechniqueBonus(fortified, []).BuildingGuard == 0,
            "방어시설 피해 감소가 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse(
                """{"techniques":{"g":{"effects":[{"kind":"buildingGuard","percent":-5}]}}}""", "시험"),
            "음수 방어시설 감소를 받아들였습니다.");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.BuildingGuard, 5)) == "수비전 아군 방어시설 피해 -5%",
            "방어시설 문구가 다릅니다.");
        checks += 3;

        // 사병운용: 배분율·상한 % 를 읽고, 범위를 벗어나면 받지 않는다. 나누기는 기획서 7.2 의 예와 같다.
        var privateArmy = TechniqueBalance.Parse(
            """{"techniques":{"p":{"effects":[{"kind":"privateShare","percent":10,"amount":70}]}}}""", "시험");
        Expect(new TechniqueBonus(privateArmy, ["p"]).PrivateShare == (10, 70) &&
            new TechniqueBonus(privateArmy, []).PrivateShare == (0, 0),
            "사병 배분 효과가 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse(
                """{"techniques":{"p":{"effects":[{"kind":"privateShare","percent":10}]}}}""", "시험"),
            "상한 없는 사병 배분을 받아들였습니다.");

        // 계절 병사 수입 배분: 배분율만 읽고, 0 이나 50 을 넘으면 받지 않는다.
        var incomeShare = TechniqueBalance.Parse(
            """{"techniques":{"p":{"effects":[{"kind":"privateIncomeShare","percent":10}]}}}""", "시험");
        Expect(new TechniqueBonus(incomeShare, ["p"]).PrivateIncomeShare == 10 &&
            new TechniqueBonus(incomeShare, []).PrivateIncomeShare == 0,
            "계절 수입 사병 배분 효과가 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse(
                """{"techniques":{"p":{"effects":[{"kind":"privateIncomeShare","percent":60}]}}}""", "시험"),
            "50% 를 넘는 계절 수입 배분을 받아들였습니다.");
        var split = PrivateShare.Split(100, [(20, 80), (10, 30)]);
        Expect(split.Count == 2 && split[10] == 30 && split[20] == 70,
            "빈자리 30·80 에 100 명을 30·70 으로 나누지 않았습니다.");
        Expect(PrivateShare.Split(100, [(10, 30), (20, 30)]).Values.Sum() == 60, "빈자리보다 많이 나눴습니다.");

        var even = PrivateShare.Split(7, [(30, 50), (10, 50), (20, 50)]);
        Expect(even[10] == 3 && even[20] == 2 && even[30] == 2, "남는 몫을 장수 번호순으로 주지 않았습니다.");
        Expect(PrivateShare.Split(0, [(1, 10)]).Count == 0 && PrivateShare.Split(5, [(1, 0)]).Count == 0,
            "나눌 병사나 빈자리가 없는데 나눴습니다.");

        // 같은 달 다른 방식은 막고, 같은 방식이나 다음 달은 허용한다.
        Expect(PrivateShare.Blocks(100, PrivateSource.Shared, 100, PrivateSource.Personal) &&
               PrivateShare.Blocks(100, PrivateSource.Personal, 100, PrivateSource.Shared) &&
               !PrivateShare.Blocks(100, PrivateSource.Shared, 100, PrivateSource.Shared) &&
               !PrivateShare.Blocks(99, PrivateSource.Shared, 100, PrivateSource.Personal) &&
               !PrivateShare.Blocks(100, PrivateSource.None, 100, PrivateSource.Personal),
            "같은 달 사병 방식 막기가 다릅니다.");
        // 사병 먼저 싣기: 가진 사병만큼, 부대 상한의 70% 까지 정규군 자리를 비운다.
        Expect(PrivateShare.Reserve(3000, 10000, 70) == 3000 &&
               PrivateShare.Reserve(9000, 10000, 70) == 7000 &&
               PrivateShare.Reserve(0, 10000, 70) == 0 &&
               PrivateShare.Reserve(500, 1, 100) == 0 &&
               PrivateShare.Reserve(500, 400, 100) == 399,
            "사병 먼저 싣기의 정규군 자리 비우기가 다릅니다.");
        checks += 8;

        // 계통 채우기와 멸망 세력 지우기.
        var lineageTable = TechniqueStartTable.Parse("""
            { "scenarios": { "200001": { "forces": { "521": { "opened": [], "lineage": "cao" } } },
                             "190001": { "forces": { "522": { "opened": [], "lineage": "yuan" } } } } }
            """, "시험", new Dictionary<string, string[]>());
        var filled = lineageTable.FillLineages(ResearchState.Empty with { Techniques =
            new() { [1] = new TechniqueStock(5) } },
            new Dictionary<byte, ushort> { [1] = 521, [2] = 522, [3] = 9 });
        Expect(filled.LineageChecked && filled.Techniques[1] is { Points: 5, Lineage: "cao" } &&
            filled.Techniques[2].Lineage == "yuan" &&
               !filled.Techniques.ContainsKey(3), "군주로 계통을 채우지 못했습니다.");
        var dropped = TechniqueStartTable.DropVanished(filled, [1]);
        Expect(dropped.Techniques.Keys.SequenceEqual([(byte)1]) &&
            ReferenceEquals(TechniqueStartTable.DropVanished(dropped, [1]), dropped),
            "멸망 세력의 기록을 지우지 못했습니다.");
        checks += 2;

        // 설명판 문구.
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.Attack, 4, Troop: TechniqueTroop.Cavalry))
            == "기병 공격 +4%" &&
               TechniqueText.Describe(new(TechniqueEffectKind.Salary, -4)) == "장수 봉록 -4%" &&
               TechniqueText.Describe(new(TechniqueEffectKind.PublicOrder, Amount: 1)) == "매달 도시 치안 +1",
            "효과 문구가 다릅니다.");
        checks += 1;

        // hid.dll 신병종: 연 기법의 병종만 모으고, 17~20 의 병과(보병·기병·궁병) 가산이 붙으며, 다른 번호는 막는다.
        var guards = TechniqueBalance.Parse("""
            {"techniques":{"g":{"effects":[{"kind":"soldierType","amount":17},{"kind":"attack","percent":4,"troop":"infantry"}]},
                           "h":{"effects":[{"kind":"soldierType","amount":20},{"kind":"attack","percent":4,"troop":"cavalry"}]}}}
            """, "시험");
        var guard = new TechniqueBonus(guards, ["g", "h"]);
        var custom = new SoldierDefinition(27, 5, 20, 120, 95, "시험기병", "외형과 기반 분리", 8);

        var customBalance = new TechniqueBalance {
            SoldierTypes = [..shipped.SoldierTypes!, custom],
            Techniques = new() {
                ["a"] = new("일반", [new(TechniqueEffectKind.SoldierType, Amount: 27),
                    new(TechniqueEffectKind.Attack, Percent: 5, Troop: TechniqueTroop.Cavalry)]),
                ["b"] = new("추가", [new(TechniqueEffectKind.SoldierType, Amount: 27)])
            }
        };

        var reread = TechniqueBalance.Parse(System.Text.Json.JsonSerializer.Serialize(customBalance,
            new System.Text.Json.JsonSerializerOptions(System.Text.Json.JsonSerializerDefaults.Web) {
                Converters = { new System.Text.Json.Serialization.JsonStringEnumConverter(
                    System.Text.Json.JsonNamingPolicy.CamelCase) }
            }), "신규 병종");
        var cavalry = new TechniqueBonus(reread, ["a", "b"]);
        Expect(cavalry.SoldierTypes.SequenceEqual([27]) &&
            cavalry.BattlePercent(TechniqueEffectKind.Attack, 27, false) == 5 &&
               cavalry.BattlePercent(TechniqueEffectKind.Attack, 22, false) == 0 &&
               !new TechniqueBonus(reread, []).SoldierTypes.Any() &&
               new TechniqueBonus(reread, ["b"]).SoldierTypes.SequenceEqual([27]), "병종 해금 또는 병과 판정 오류");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.SoldierType, Amount: 27), reread.SoldierTypes)
            .Contains(custom.Name), "새 이름이 기법에 표시되지 않습니다.");
        Rejects(() => SoldierDefinition.Validate([..shipped.SoldierTypes!, custom with { Model = 3 }]),
            "다른 병과의 모형 허용");
        Rejects(() => SoldierDefinition.Validate([..shipped.SoldierTypes!, custom with { Id = 30 }]),
            "미지원 번호 허용");
        checks += 4;
        Expect(guard.SoldierTypes.Order().SequenceEqual([17, 20]), "신병종 목록이 다릅니다.");
        Expect(new TechniqueBonus(guards, ["g"]).SoldierTypes.SequenceEqual([17]),
            "연 기법의 신병종만 모으지 않았습니다.");
        Expect(guard.BattlePercent(TechniqueEffectKind.Attack, 17, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 20, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 19, false) == 0, "신병종의 병과 가산이 다릅니다.");
        Rejects(() =>
            TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"soldierType","amount":5}]}}}""", "시험"),
            "신병종이 아닌 병종 번호를 받아들였습니다.");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.SoldierType, Amount: 18)) == "출진 병종 「친위대」 편제",
            "신병종 문구가 다릅니다.");
        Expect(shipped.Techniques.Values.SelectMany(each => each.Effects)
                   .Where(effect => effect.Kind == TechniqueEffectKind.SoldierType).Select(effect => effect.Amount)
                   .Order().SequenceEqual([17, 18, 19, 20, 21, 22, 23, 24, 25, 26]),
            "배포 균형 표의 신병종이 hid.dll 넷과 모드 병종 여섯이 아닙니다.");
        Expect(TechniqueText.IsHidSoldierType(20) && !TechniqueText.IsHidSoldierType(21) &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 21, false) == 4,
               "서량철기가 모드 병종의 기병이 아닙니다.");
        Expect(guard.BattlePercent(TechniqueEffectKind.Attack, 25, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 22, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 26, false) == 0, "새 모드 병종의 병과 가산이 다릅니다.");
        checks += 8;

        // AI 기법 연구: 한 도시에 기여 큰 장수 둘, 다른 연구를 맡은 장수는 빼고, 다른 도시의 예전 기법 연구는 거둔다.
        var busyState = ResearchState.Empty with
        {
            Projects = [new(3, 9, ResearchTrack.Scheme, "x", 100, 0, [30]),
                new(3, 8, ResearchTrack.Technique, "기법 개방서", 1000, 0, [40])],
            Techniques = new() { [3] = new TechniqueStock(250) },
        };

        var ai = SchemeResearch.AutoTechnique(busyState, 3,
            [(9, [new(30, 99, false), new(31, 70, false), new(32, 60, true), new(33, 50, false)])]);
        var technique = ai.Projects.Single(project => project.Track == ResearchTrack.Technique);
        Expect(technique is { City: 9, Points: 250, Goal: SchemeResearch.BookPoints } &&
               technique.Officers.SequenceEqual(new ushort[] { 32, 31 }),
            $"AI 기법 연구 지원이 다릅니다({string.Join(",", technique.Officers)}).");
        Expect(ai.Projects.Any(project => project.Track == ResearchTrack.Scheme), "다른 연구를 지웠습니다.");

        var month2 = SchemeResearch.Advance(ai,
            id => id switch { 31 => new Researcher(31, 70, false), 32 => new Researcher(32, 60, true), _ => null });
        Expect(month2.State.Techniques[3].Points == 250 + 70 + 72, "AI 기법 연구 점수가 달마다 쌓이지 않았습니다.");
        Expect(!SchemeResearch.AutoTechnique(ai, 3,
            []).Projects.Any(project => project.Track == ResearchTrack.Technique),
            "연구할 도시가 없는데 기법 연구가 남았습니다.");

        // 세력당 세 도시까지, 앞선 도시부터. 한 장수는 한 도시에서만.
        var four = SchemeResearch.AutoTechnique(ResearchState.Empty, 3,
            [(1, [new(1, 90, false)]), (2, [new(2, 80, false), new(1, 90, false)]), (3, [new(3, 70, false)]),
             (4, [new(4, 60, false)])]);
        var cities = four.Projects.Where(project => project.Track == ResearchTrack.Technique).ToArray();
        Expect(cities.Select(project => project.City).SequenceEqual(new ushort[] { 1, 2, 3 }) &&
               cities[1].Officers.SequenceEqual(new ushort[] { 2 }),
            $"AI 기법 연구 도시가 세 곳까지가 아닙니다({string.Join(",", cities.Select(project => project.City))}).");
        checks += 5;

        return checks;
    }
}
