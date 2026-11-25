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
        Expect(new TechniqueBonus(balance, ["a"]).Percent(TechniqueEffectKind.Gold) == 6, "한 기법의 금 수입이 다릅니다.");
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
        var state = SchemeResearch.Apply(SchemeResearch.SetTarget(ResearchState.Empty, 1, 10, ResearchTrack.Scheme, "x", 3, 10),
            1, 10, ResearchTrack.Scheme, 7);
        var boosted = SchemeResearch.Execute(state, new Researcher(7, 90, false), boost: (_, track) => study.ResearchPercent(track));
        Expect(boosted.Projects.Single().Points == 34, $"연구 가산 뒤 점수가 34가 아닙니다({boosted.Projects.Single().Points}).");
        var month = SchemeResearch.Advance(state, id => new Researcher(id, 80, false), (_, track) => study.ResearchPercent(track));
        Expect(month.State.Projects.Single().Points == 92, "달마다 진행에 연구 가산이 붙지 않았습니다.");
        checks += 2;

        // 잘못된 값은 읽을 때 막는다.
        Rejects(() => TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"gold","percent":0}]}}}""", "시험"),
            "0% 효과를 받아들였습니다.");
        Rejects(() => TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"gold","percent":3,"troop":"cavalry"}]}}}""", "시험"),
            "금 수입에 병종을 받아들였습니다.");
        Rejects(() => TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"golds","percent":3}]}}}""", "시험"),
            "없는 효과 종류를 받아들였습니다.");
        checks += 3;

        // 배포하는 균형 표와 시작 표: 기법 83종 모두 효과가 있고, 시작 표의 기법은 모두 균형 표에 있다.
        var shipped = TechniqueBalance.Load(Path.Combine(AppContext.BaseDirectory, "technique-balance.json"));
        Expect(shipped.Techniques.Count == 83 && shipped.Techniques.Values.All(each => each.Effects.Length > 0),
            "배포 균형 표의 기법 수나 효과가 다릅니다.");
        var flat = shipped.Techniques.Keys.ToDictionary(key => key, _ => Array.Empty<string>());
        var start = TechniqueStartTable.Parse(File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "technique-start.json")),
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
        Expect(applied.Techniques[1] is { Points: 300, Books: 1, Opened: ["a", "b"] }, "조조 세력의 시작 기법이 다릅니다.");
        Expect(applied.Techniques[2].Opened is ["c"], "기록이 있던 세력의 기법을 덮어썼습니다.");
        Expect(!applied.Techniques.ContainsKey(3), "표에 없는 군주의 세력에 기법을 넣었습니다.");
        Rejects(() => TechniqueStartTable.Parse("""{"scenarios":{"200001":{"forces":{"1":{"opened":["b","a"]}}}}}""", "시험",
            new Dictionary<string, string[]> { ["a"] = [], ["b"] = ["a"] }), "선행보다 앞에 적은 기법을 받아들였습니다.");
        checks += 4;

        // 설명판 문구.
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.Attack, 4, Troop: TechniqueTroop.Cavalry)) == "기병 공격 +4%" &&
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
        Expect(guard.SoldierTypes.Order().SequenceEqual([17, 20]), "신병종 목록이 다릅니다.");
        Expect(new TechniqueBonus(guards, ["g"]).SoldierTypes.SequenceEqual([17]), "연 기법의 신병종만 모으지 않았습니다.");
        Expect(guard.BattlePercent(TechniqueEffectKind.Attack, 17, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 20, false) == 4 &&
               guard.BattlePercent(TechniqueEffectKind.Attack, 19, false) == 0, "신병종의 병과 가산이 다릅니다.");
        Rejects(() => TechniqueBalance.Parse("""{"techniques":{"a":{"effects":[{"kind":"soldierType","amount":5}]}}}""", "시험"),
            "신병종이 아닌 병종 번호를 받아들였습니다.");
        Expect(TechniqueText.Describe(new(TechniqueEffectKind.SoldierType, Amount: 18)) == "출진 병종 「친위대」 편제",
            "신병종 문구가 다릅니다.");
        Expect(shipped.Techniques.Values.SelectMany(each => each.Effects)
                   .Where(effect => effect.Kind == TechniqueEffectKind.SoldierType).Select(effect => effect.Amount)
                   .Order().SequenceEqual([17, 18, 19, 20]), "배포 균형 표의 신병종이 넷이 아닙니다.");
        checks += 6;

        // AI 기법 연구: 한 도시에 기여 큰 장수 둘, 다른 연구를 맡은 장수는 빼고, 다른 도시의 예전 기법 연구는 거둔다.
        var busyState = ResearchState.Empty with
        {
            Projects = [new(3, 9, ResearchTrack.Scheme, "x", 100, 0, [30]), new(3, 8, ResearchTrack.Technique, "기법 개방서", 1000, 0, [40])],
            Techniques = new() { [3] = new TechniqueStock(250) },
        };
        var ai = SchemeResearch.AutoTechnique(busyState, 3, 9,
            [new(30, 99, false), new(31, 70, false), new(32, 60, true), new(33, 50, false)]);
        var technique = ai.Projects.Single(project => project.Track == ResearchTrack.Technique);
        Expect(technique is { City: 9, Points: 250, Goal: SchemeResearch.BookPoints } &&
               technique.Officers.SequenceEqual(new ushort[] { 32, 31 }),
            $"AI 기법 연구 지원이 다릅니다({string.Join(",", technique.Officers)}).");
        Expect(ai.Projects.Any(project => project.Track == ResearchTrack.Scheme), "다른 연구를 지웠습니다.");
        var month2 = SchemeResearch.Advance(ai, id => id switch { 31 => new Researcher(31, 70, false), 32 => new Researcher(32, 60, true), _ => null });
        Expect(month2.State.Techniques[3].Points == 250 + 70 + 72, "AI 기법 연구 점수가 달마다 쌓이지 않았습니다.");
        Expect(!SchemeResearch.AutoTechnique(ai, 3, null, []).Projects.Any(project => project.Track == ResearchTrack.Technique),
            "연구할 도시가 없는데 기법 연구가 남았습니다.");
        checks += 4;
        return checks;
    }
}
