using S8.Scripting;
using S8.Titles;

// 전투단: 정의 자료, 병과에 따른 주 효과·특성, 붙이기 규칙, 주인공 전투단 고르기·강화.
internal static class BattleGroupChecks
{
    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static bool Rejects(Action action)
    {
        try
        {
            action();
            return false;
        }
        catch (ArgumentException)
        {
            return true;
        }
    }

    private static BattleGroupCheck Check(BattleStatKind kind, byte troop, int tactic = 0, int tacticKind = 0,
        byte opponent = 0, uint soldiers = 5000, uint opponentSoldiers = 5000, int terrain = 0) =>
        new(kind, 1000, troop, tactic, tacticKind, opponent, soldiers, opponentSoldiers, terrain);

    public static int Run()
    {
        int checks = 0;
        var table = BattleGroupTable.Load(Path.Combine(AppContext.BaseDirectory, "battle-groups.json"));
        Expect(table.Groups.Count(group => !group.Protagonist) == 12 && table.ProtagonistChoices.Count() == 20,
            "고유 시설 전투단 열둘과 주인공 전투단 스물이어야 합니다.");
        Expect(table.Groups.Select(group => group.Key).Distinct().Count() == table.Groups.Length,
            "전투단 열쇠가 겹칩니다.");
        ++checks;
        Expect(table.Groups.Where(group => !group.Protagonist).Select(group => group.City).Distinct().Count() == 12,
            "고유 시설 전투단은 도시마다 하나여야 합니다.");
        Expect(table.UniqueLevel == 2 && table.MaxLevel == 3 && table.UpgradeCostFrom(1) == 4000 &&
               table.UpgradeCostFrom(2) == 10000 && table.UpgradeCostFrom(3) is null,
               "단계는 셋, 강화 값은 4,000·10,000 이어야 합니다.");
        checks += 3;

        // 연의전 사건 후보: 특정 무장 전투단은 그 무장이 주인공일 때만, 나머지 여섯은 누구나.
        string Keys(ushort officer) =>
            string.Join(",", table.ProtagonistChoicesFor(officer).Select(group => group.Key));
        const string Open = "wunan,hufen,sisi,tuji,louchuan,mufu";
        Expect(Keys(254) == "xianzhen," + Open, "고순은 함진영과 누구나 고르는 여섯이어야 합니다.");
        Expect(Keys(663) == "hefei," + Open, "장료는 합비 팔백과 누구나 고르는 여섯이어야 합니다.");
        Expect(Keys(565) == Open, "다른 주인공은 누구나 고르는 여섯만이어야 합니다.");

        // 고유 시설 전투단과 이름이 같은 것: 그 무장이 주인공이면 도시 없이도 고른다(공손찬 266 백마의종).
        var own = table.Find("baima-lord")!;
        Expect(Keys(266) == "baima-lord," + Open && own.Protagonist && own.City == 0 &&
            own.Name == table.OfCity(3)!.Name,
            "공손찬은 도시 없이 백마의종을 고를 수 있어야 합니다.");
        Expect(table.ProtagonistChoices.Where(group => group.Officer != 0).Select(group => group.Officer).Distinct()
            .Count() == 14,
            "특정 무장 전투단은 무장마다 하나여야 합니다.");
        checks += 5;

        // 설명 문구: 주인공 ★1 은 특성이 닫힌 것으로, ★3 은 달라진 특성으로, 네 계통 모두면 「모든 부대」로 보인다.
        var described = table.Find("wunan")!;
        Expect(BattleGroups.Describe(described, 1) == "★1  궁병 부대  공격력 +6%  특성(★2부터): 궁병계 전법 사거리 +1",
            $"무난영 ★1 설명이 다릅니다: {BattleGroups.Describe(described, 1)}");
        Expect(BattleGroups.Describe(described, 3)
            == "★3  궁병 부대  공격력 +15%  특성: 궁병계 전법 사거리 +1, 궁병계 전법 공격력 +10%",
            $"무난영 ★3 설명이 다릅니다: {BattleGroups.Describe(described, 3)}");
        Expect(BattleGroups.Describe(table.Find("xiyuan")!, 2)
            == "★2  모든 부대  공격력 +5%, 방어력 +5%  특성: 전투 첫날 선공 +20%",
            $"서원군 설명이 다릅니다: {BattleGroups.Describe(table.Find("xiyuan")!, 2)}");
        checks += 3;

        // 백마의종(계, 기병 공격 +8%): 기병이면 다, 보병이면 절반, 방어에는 없음.
        var baima = table.OfCity(3)!;
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.Attack, 5)) == 80,
            "맞는 병과면 주 효과가 다 붙어야 합니다.");
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.Attack, 1)) == 40,
            "다른 병과면 주 효과가 절반이어야 합니다.");
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.Defense, 5)) == 0,
            "공격 전투단은 방어에 붙지 않아야 합니다.");
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.MapAttack, 6)) == 80, "지도 전투에도 붙어야 합니다.");
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.UnitPanelAttack, 5)) == 80,
            "부대 상세 화면 공격 표시에도 붙어야 합니다.");
        Expect(BattleGroups.Delta(baima, 2, Check(BattleStatKind.UnitPanelDefense, 5)) == 0,
            "공격 전투단은 방어 표시를 바꾸지 않아야 합니다.");
        checks += 4;

        // 비웅군: 돌격 전법이면 특성 +15%가 더해지고, 보병에 붙으면 특성이 없다.
        var feixiong = table.OfCity(22)!;
        Expect(BattleGroups.Delta(feixiong, 2, Check(BattleStatKind.Attack, 5, tactic: 7)) == 270,
            "기병 돌격은 120+150 이어야 합니다.");
        Expect(BattleGroups.Delta(feixiong, 2, Check(BattleStatKind.Attack, 1, tactic: 4)) == 60,
            "보병이면 특성 없이 절반이어야 합니다.");
        checks += 2;

        // 화계: 형주 수군은 함선일 때만 -30%, 등갑군 약점은 어디서나 +50%.
        Expect(BattleGroups.Delta(table.OfCity(34)!, 2, Check(BattleStatKind.BurnDamage, 13)) == -300,
            "형주 수군 화계 피해 -30%.");
        Expect(BattleGroups.Delta(table.OfCity(34)!, 2, Check(BattleStatKind.BurnDamage, 1)) == 0,
            "함선이 아니면 화계 감소가 없어야 합니다.");
        Expect(BattleGroups.Delta(table.OfCity(51)!, 2, Check(BattleStatKind.BurnDamage, 9)) == 500,
            "등갑군 약점은 병과와 상관없이 붙어야 합니다.");
        checks += 3;

        // 무당비군 숲·산지 이동, 선등사 기병 상대 방어.
        Expect(BattleGroups.Delta(table.OfCity(25)!, 2, Check(BattleStatKind.MoveCost, 10, terrain: 7)) == -300,
            "산지 이동 비용 -30%.");
        Expect(BattleGroups.Delta(table.OfCity(25)!, 2, Check(BattleStatKind.MoveCost, 10, terrain: 2)) == 0,
            "평지는 그대로여야 합니다.");
        Expect(BattleGroups.Delta(table.OfCity(5)!, 2, Check(BattleStatKind.Defense, 1, opponent: 6)) == 200,
            "선등사는 기병 상대 방어 +20%.");
        Expect(BattleGroups.Delta(table.OfCity(5)!, 2, Check(BattleStatKind.Defense, 1, opponent: 2)) == 0,
            "보병 상대에는 없어야 합니다.");
        checks += 4;

        // 해번영: 군략 전법 공격에만.
        Expect(BattleGroups.Delta(table.OfCity(46)!, 2,
            Check(BattleStatKind.Attack, 1, tactic: 21, tacticKind: 5)) == 100 &&
               BattleGroups.Delta(table.OfCity(46)!, 2, Check(BattleStatKind.Attack, 1)) == 0,
               "해번영은 군략 전법 공격만 올려야 합니다.");
        checks += 1;

        // 합비 팔백: ★1 +6%, ★2 부터 더 많은 상대에게 +10%, ★3 은 +15%·+20%.
        var hefei = table.Find("hefei")!;
        var bigger = Check(BattleStatKind.Attack, 5, opponentSoldiers: 9000);
        Expect(BattleGroups.Delta(hefei, 1, bigger) == 60, "★1 은 특성 없이 주 효과만이어야 합니다.");
        Expect(BattleGroups.Delta(hefei, 2, bigger) == 200, "★2 는 100+100 이어야 합니다.");
        Expect(BattleGroups.Delta(hefei, 3, bigger) == 350, "★3 은 150+200 이어야 합니다.");
        Expect(BattleGroups.Delta(hefei, 3, Check(BattleStatKind.Attack, 5, opponentSoldiers: 3000)) == 150,
            "적은 상대에는 특성이 없어야 합니다.");
        checks += 4;

        // 붙이기: 주인공 전투단은 주인공만, 고유 시설은 그 세력만, 같은 전투단은 한 부대만.
        var state = new BattleGroupState();
        Expect(BattleGroups.Refusal(hefei, 7, 9, true, state.Assignments) is not null &&
               BattleGroups.Refusal(hefei, 9, 9, false, state.Assignments) is null,
               "주인공 전투단은 주인공 부대장만 써야 합니다.");
        Expect(BattleGroups.Refusal(baima, 7, 9, false, state.Assignments) is not null,
            "남의 세력 고유 시설 전투단은 못 써야 합니다.");
        state = BattleGroups.Assign(state, 7, baima.Key);
        Expect(BattleGroups.Refusal(baima, 8, 9, true, state.Assignments) is not null &&
               BattleGroups.Refusal(baima, 7, 9, true, state.Assignments) is null,
               "같은 전투단을 두 부대에 붙이면 안 됩니다.");
        Expect(BattleGroups.Assign(state, 7, null).Assignments.Count == 0 && state.Assignments.Count == 1,
            "떼기는 새 상태여야 합니다.");
        checks += 4;

        // 세력 도시에서 고유 시설 전투단 찾기.
        Expect(BattleGroups.UniqueGroupsOf(table, [3, 49, 44]).Select(group => group.Name)
            .SequenceEqual(["백마의종", "금범적"]),
            "가진 고유 시설 도시의 전투단만 나와야 합니다.");
        checks += 1;

        // AI 세력: 병과가 맞고 아직 안 쥐인 첫 전투단만 쥐다.
        var aiOwned = BattleGroups.UniqueGroupsOf(table, [3, 5, 44]).ToArray();
        var aiClaims = new HashSet<string>();
        Expect(BattleGroups.AiChoice(aiOwned, 5, group => aiClaims.Add(group.Key))?.Name == "백마의종",
            "AI 기병은 백마의종을 쥐어야 합니다.");
        Expect(BattleGroups.AiChoice(aiOwned, 5, group => aiClaims.Add(group.Key)) is null,
            "같은 전투단을 두 AI 부대가 쥐면 안 됩니다.");
        Expect(BattleGroups.AiChoice(aiOwned, 1, group => aiClaims.Add(group.Key))?.Name == "선등사",
            "AI 보병은 선등사를 쥐어야 합니다.");
        Expect(BattleGroups.AiChoice(aiOwned, 13, group => aiClaims.Add(group.Key))?.Name == "금범적" &&
            aiClaims.Count == 3,
            "AI 함선은 금범적을 쥐어야 합니다.");
        Expect(BattleGroups.AiChoice([hefei], 5, _ => true) is null, "AI 는 주인공 전투단을 쓰지 않습니다.");
        checks += 5;

        // 주인공 고르기는 한 번만, 강화는 ★3 까지.
        var chosen = BattleGroups.ChooseProtagonist(new BattleGroupState(), hefei);
        Expect(chosen.ProtagonistKey == "hefei" && chosen.ProtagonistLevel == 1, "고르면 ★1 이어야 합니다.");
        Expect(ReferenceEquals(BattleGroups.ChooseProtagonist(chosen, table.Find("hufen")!), chosen),
            "한 번 고르면 바꾸지 않아야 합니다.");
        Expect(BattleGroups.ChooseProtagonist(new BattleGroupState(), baima).ProtagonistKey is null,
            "고유 시설 전투단은 주인공용으로 못 골라야 합니다.");

        var top = BattleGroups.Upgrade(BattleGroups.Upgrade(chosen, table), table);
        Expect(top.ProtagonistLevel == 3 && BattleGroups.Upgrade(top, table) == top, "강화는 ★3 에서 멈춰야 합니다.");
        checks += 4;

        // 기존 판정에 건 특성 열(2026-11-28). 판정 값은 1,000.
        long Trait(BattleGroupDefinition group, int level, BattleGroupCheck check) =>
            BattleGroups.Delta(group, level, check);
        Expect(Trait(table.OfCity(18)!, 2, Check(BattleStatKind.Initiative, 1) with { BattleDay = 1 }) == 200 &&
               Trait(table.OfCity(18)!, 2, Check(BattleStatKind.Initiative, 1) with { BattleDay = 2 }) == 0,
               "서원군: 첫날 선공 +20%.");
        Expect(Trait(table.OfCity(27)!, 2, Check(BattleStatKind.MoraleLoss, 1)) == -300, "백이병: 전의 손실 -30%.");
        Expect(Trait(table.OfCity(20)!, 2,
            Check(BattleStatKind.StatusReceive, 5) with { Status = 3, DirectStatus = true }) == 1 &&
               Trait(table.OfCity(20)!, 2,
                   Check(BattleStatKind.StatusReceive, 5) with { Status = 1, DirectStatus = true }) == 0,
            "우림군: 혼란만 막습니다.");
        Expect(Trait(table.OfCity(15)!, 2, Check(BattleStatKind.Defense, 1) with { Allies = 2, Enemies = 3 }) == 160 &&
               Trait(table.OfCity(15)!, 2, Check(BattleStatKind.Defense, 1) with { Allies = 3, Enemies = 3 }) == 60,
            "무위영: 아군이 적으면 방어 60+100.");
        Expect(Trait(table.OfCity(46)!, 2, Check(BattleStatKind.StatusChance, 1, tacticKind: 5)) == 15 &&
               Trait(table.OfCity(46)!, 2, Check(BattleStatKind.StatusChance, 1, tacticKind: 3)) == 0,
               "해번영: 군략 전법 상태이상 +15.");
        Expect(Trait(baima, 2, Check(BattleStatKind.TacticGrant, 5, tactic: 9))
            == BattleGroups.GrantedHorseArcheryUses &&
               Trait(baima, 2, Check(BattleStatKind.TacticGrant, 1, tactic: 9)) == 0,
               "백마의종: 기병만 기사를 얻습니다.");
        Expect(Trait(table.OfCity(44)!, 2, Check(BattleStatKind.Initiative, 13) with { Terrain = 8 }) == 300 &&
               Trait(table.OfCity(44)!, 2, Check(BattleStatKind.Initiative, 13) with { Terrain = 2 }) == 0,
               "금범적: 물 위 선공 +30%.");

        var assault = Check(BattleStatKind.Attack, 1) with { OpponentDefending = true };
        Expect(Trait(table.Find("xianzhen")!, 2, assault) == 200 && Trait(table.Find("xianzhen")!, 3, assault) == 350 &&
               Trait(table.Find("xianzhen")!, 2, assault with { Defending = true }) == 100,
               "함진영: 수비 측을 치면 +10%·+20%.");
        var wunan = table.Find("wunan")!;
        Expect(Trait(wunan, 2, Check(BattleStatKind.TacticRange, 9, tacticKind: 3)) == 1 &&
               Trait(wunan, 1, Check(BattleStatKind.TacticRange, 9, tacticKind: 3)) == 0 &&
               Trait(wunan, 3, Check(BattleStatKind.Attack, 9, tactic: 14, tacticKind: 3)) == 250,
               "무난영: 사거리 +1, ★3 궁병 전법 150+100.");

        var hufen = table.Find("hufen")!;
        Expect(Trait(hufen, 2, Check(BattleStatKind.Defense, 1, soldiers: 2000) with { Capacity = 5000 }) == 200 &&
               Trait(hufen, 2, Check(BattleStatKind.Defense, 1, soldiers: 4000) with { Capacity = 5000 }) == 100,
            "호분위: 병사 절반 이하면 방어 100+100.");
        checks += 10;

        // 원작 대화 연출: 줄 부호(왼쪽, 오른쪽, 말하는 쪽, 말하는 사람, 표정, 글자 수, 글자)와 대본 글자 수.
        ushort[] encoded =
            EventTalk.Encode([new EventTalkLine(565, 5014, false, "가나"), new EventTalkLine(565, 5014, true, "다")]);
        Expect(encoded.SequenceEqual(new ushort[] { 565, 5014, 3, 5014, 0xFFFF, 2, '가', '나', 565, 5014, 1, 565,
            0xFFFF, 1, '다' }),
            $"대화 줄 부호가 다릅니다: {string.Join(",", encoded)}");
        Expect(Rejects(() => EventTalk.Encode([])) &&
            Rejects(() => EventTalk.Encode([new EventTalkLine(1, 2, true, new string('가', 151))])),
            "빈 대화와 151자 대사는 거절해야 합니다.");

        // 대사창은 두 줄, 한 줄 32자(사건 편집기 설명서). 이름 자리는 네 글자로 셈한다.
        using var story = System.Text.Json.JsonDocument.Parse(
            File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "battle-group-story.json")));
        var texts = story.RootElement.GetProperty("intro").EnumerateArray()
            .Concat(story.RootElement.GetProperty("muster").EnumerateArray())
            .Concat(story.RootElement.GetProperty("outro").EnumerateArray())
            .Concat(story.RootElement.GetProperty("chosen").EnumerateObject()
                .SelectMany(group => group.Value.EnumerateArray()))
            .Select(line => line.GetProperty("text").GetString()!.Replace("{protagonist}", "가나다라")
                .Replace("{group}", "가나다라"))
            .ToArray();
        var rendered = texts.Select(ChronicleText.Format).ToArray();
        Expect(rendered.All(text => !text.Contains('<') && !text.Contains('>') && text.Length <= EventTalk.MaxText),
            "Unresolved color markup or oversized encoded dialogue.");

        string? tooLong = rendered.Select(text => System.Text.RegularExpressions.Regex.Replace(text, @"\^0[0BCD]", ""))
            .FirstOrDefault(text =>
                text.Split('\n') is var rows && (rows.Length > 2 || rows.Any(row => row.Length > 32)));
        Expect(tooLong is null, $"대사창에 들어가지 않는 대사가 있습니다: {tooLong}");
        checks += 4;

        return checks + FoundingEventChecks.Run();
    }
}
