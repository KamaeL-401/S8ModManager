using System.Text.Json;
using S8.Titles;

// 난세의 암류: 임무지원 「고급 연구」의 규칙. 목표 지정, 지력 점수, 약소 보정, AI 자동 지원, 저장 왕복.
internal static class SchemeResearchChecks
{
    private const byte Force = 1;
    private const ushort City = 10;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    private static ResearchState Target(ResearchState state, string target = "test", int months = 3, int cities = 10,
        ResearchTrack track = ResearchTrack.Scheme) =>
        SchemeResearch.SetTarget(state, Force, City, track, target, months, cities);

    public static int Run()
    {
        int checks = 0;
        var empty = ResearchState.Empty;

        // 목표치: 개월 수에 비례하고, 도시가 적으면 줄어든다.
        Expect(SchemeResearch.Goal(3, 10) == 480, "큰 세력의 3개월 비책 목표치가 480이 아닙니다.");
        Expect(SchemeResearch.Goal(3, 5) == 360, "도시 5개 세력의 목표치가 4분의 3이 아닙니다.");
        Expect(SchemeResearch.Goal(3, 2) == 240, "도시 2개 세력의 목표치가 절반이 아닙니다.");
        Expect(SchemeResearch.Goal(3, 6) == 480, "도시 6개 세력이 보정을 받습니다.");
        checks += 4;

        // 기여: 지력, 발명이면 2할 더.
        Expect(SchemeResearch.Contribution(new Researcher(1, 80, false)) == 80, "기여가 지력과 다릅니다.");
        Expect(SchemeResearch.Contribution(new Researcher(1, 80, true)) == 96, "발명 가산이 2할이 아닙니다.");
        checks += 2;

        // 목표 지정: 목표치는 지정한 순간의 도시 수로 굳는다. 같은 목표를 다시 지정해도 점수와 목표치가 남는다.
        var small = Target(empty, cities: 2);
        Expect(small.Projects.Single() is { Goal: 240, Points: 0, Target: "test" },
            "지정한 목표가 저장되지 않았습니다.");
        Expect(Target(small, cities: 10).Projects.Single().Goal == 240, "도시가 늘자 굳은 목표치가 바뀌었습니다.");
        Expect(Target(small, target: "other").Projects.Single() is { Target: "other", Points: 0 },
            "목표를 바꿨는데 새 목표로 시작하지 않았습니다.");
        Expect(SchemeResearch.SetTarget(small, Force, City, ResearchTrack.Scheme, null, 0, 0).Projects.Count == 0,
            "목표를 비웠는데 연구가 남았습니다.");
        Expect(Target(small, track: ResearchTrack.Guard).Projects.Count == 2,
            "갈래가 다른 연구를 함께 둘 수 없습니다.");
        checks += 5;

        // 지원 조건
        var set = Target(empty);
        Expect(SchemeResearch.CheckApply(empty, Force, City, ResearchTrack.Scheme, 100, 2000) is not null,
            "목표 없이 지원할 수 있습니다.");
        Expect(SchemeResearch.CheckApply(set, Force, City, ResearchTrack.Scheme, 100, 1999) is not null,
            "기술 1999에서 지원할 수 있습니다.");
        Expect(SchemeResearch.CheckApply(set, Force, City, ResearchTrack.Scheme, 100, 2000) is null,
            "기술 2000에서 지원할 수 없습니다.");

        var oneApplied = SchemeResearch.Apply(set, Force, City, ResearchTrack.Scheme, 100);
        Expect(SchemeResearch.CheckApply(oneApplied, Force, City, ResearchTrack.Scheme, 100, 2000) is not null,
            "같은 장수가 두 번 지원할 수 있습니다.");
        var twoApplied = SchemeResearch.Apply(oneApplied, Force, City, ResearchTrack.Scheme, 101);
        Expect(SchemeResearch.CheckApply(twoApplied, Force, City, ResearchTrack.Scheme, 102, 2000) is not null,
            "셋째 장수가 지원할 수 있습니다.");
        Expect(SchemeResearch.CheckApply(twoApplied, Force, City, ResearchTrack.Scheme, 102, 2000,
            player: 102) is null &&
               SchemeResearch.CheckApply(SchemeResearch.Apply(twoApplied, Force, City, ResearchTrack.Scheme,
                   102), Force,
                   City, ResearchTrack.Scheme, 103, 2000, player: 102) is not null &&
               SchemeResearch.CheckApply(oneApplied, Force, City, ResearchTrack.Scheme, 103, 2000, player: 100) is null,
            "플레이어가 정원에 막히거나, 플레이어가 다른 장수의 정원을 차지했습니다.");
        ++checks;

        var both = Target(twoApplied, track: ResearchTrack.Guard);
        Expect(SchemeResearch.CheckApply(both, Force, City, ResearchTrack.Guard, 100, 2000) is not null,
            "한 장수가 두 연구에 지원할 수 있습니다.");
        Expect(SchemeResearch.IsResearcher(twoApplied, 101) && !SchemeResearch.IsResearcher(twoApplied, 102),
            "연구원 판정이 틀립니다.");
        Expect(!SchemeResearch.IsResearcher(SchemeResearch.Withdraw(twoApplied, 101), 101) &&
               SchemeResearch.IsResearcher(SchemeResearch.Withdraw(twoApplied, 101), 100) &&
               ReferenceEquals(SchemeResearch.Withdraw(twoApplied, 102), twoApplied),
            "지원 거두기가 그 장수만 빼지 않습니다.");
        checks += 8;

        // 월 진행: 지원한 사람의 기여만큼 쌓이고, 지원은 달마다 비워진다. 한 명만으로도 쌓인다.
        Researcher? Lookup(ushort id) => id switch
        {
            100 => new Researcher(100, 80, false),
            101 => new Researcher(101, 80, true),
            _ => null,
        };

        var month1 = SchemeResearch.Advance(twoApplied, Lookup);
        Expect(month1.State.Projects.Single() is { Points: 176, Officers.Length: 2 } && month1.Completed.Count == 0,
            "한 달 진척이 두 사람의 기여 합과 다르거나 분기 중에 지원이 비었습니다.");
        var nextPeriod = SchemeResearch.StartPeriod(month1.State, 5);
        Expect(nextPeriod is { Period: 5 } && nextPeriod.Projects.Single() is { Points: 176, Officers.Length: 0 } &&
               ReferenceEquals(SchemeResearch.StartPeriod(nextPeriod, 5), nextPeriod),
            "새 분기에 지원이 비지 않았거나 같은 분기에 다시 비웠습니다.");
        Expect(SchemeResearch.Advance(nextPeriod, Lookup).State.Projects.Single().Points == 176,
            "지원한 사람이 없는데 진척이 쌓였습니다.");

        var alone = SchemeResearch.Advance(SchemeResearch.Apply(nextPeriod, Force, City, ResearchTrack.Scheme,
            100), Lookup);
        Expect(alone.State is { Period: 5 } && alone.State.Projects.Single().Points == 256,
            "한 명만 지원한 달의 진척이 틀리거나 분기 표시가 사라졌습니다.");
        var gone = SchemeResearch.Advance(SchemeResearch.Apply(set, Force, City, ResearchTrack.Scheme, 999), Lookup);
        Expect(gone.State.Projects.Single().Points == 0, "없는 장수가 진척을 올렸습니다.");
        checks += 5;

        // 직접 실행: 지원한 연구에 기여의 1/3 이 쌓이고, 지원하지 않은 장수는 아무것도 바꾸지 않는다.
        Expect(SchemeResearch.MonthlyRecord(new Researcher(100, 80, false)) == 10 &&
               SchemeResearch.MonthlyRecord(new Researcher(100, 1, false)) == 1,
            "a month of research earns a researcher a third of the quarter's goal at 지력 80");
        Expect(SchemeResearch.ExecutionRecord(new Researcher(100, 80, false)) == 8 &&
               SchemeResearch.ExecutionRecord(new Researcher(100, 1, false)) == 1,
            "한 번 실행의 임무실적이 초안과 다르거나 0 이 됩니다.");
        ++checks;
        Expect(SchemeResearch.Execute(twoApplied, new Researcher(101, 80, true),
            linked: true).Projects.Single().Points ==
               96 / 3 + 96 / 3 / 2,
            "연계가 터진 실행에 절반이 더 붙지 않았습니다.");
        ++checks;

        var executed = SchemeResearch.Execute(twoApplied, new Researcher(101, 80, true));
        Expect(executed.Projects.Single().Points == 96 / 3 && executed.Projects.Single().Officers.Length == 2 &&
               ReferenceEquals(SchemeResearch.Execute(twoApplied, new Researcher(102, 90, false)), twoApplied) &&
               SchemeResearch.ProjectOf(twoApplied, 100)?.Target == "test" &&
               SchemeResearch.ProjectOf(twoApplied, 102) is null,
            "직접 실행의 점수가 틀리거나 지원하지 않은 장수가 점수를 올렸습니다.");
        ++checks;

        // 완료: 목표치에 닿으면 끝난 연구로 돌려주고 목록에서 뺀다.
        var state = twoApplied;
        IReadOnlyList<ResearchProject> completed = [];
        int months = 0;

        while (completed.Count == 0 && months < 10)
        {
            var result = SchemeResearch.Advance(state, Lookup);
            completed = result.Completed;
            state = result.State;
            ++months;
        }

        Expect(months == 3 && completed.Single().Target == "test", "480점 연구가 석 달에 끝나지 않았습니다.");
        Expect(state.Projects.Count == 0, "끝난 연구가 목록에 남았습니다.");
        checks += 2;

        // 달성예측
        Expect(SchemeResearch.Forecast(month1.State.Projects.Single(),
            [new(100, 80, false), new(101, 80, true)]) == 352,
            "달성예측이 지금 점수에 기여를 더한 값이 아닙니다.");
        Expect(SchemeResearch.PeriodForecast(month1.State.Projects.Single(),
                   [new(100, 80, false), new(101, 80, true)]) == 176 + 3 * 176,
            "분기 달성예측이 석 달 기여를 더한 값이 아닙니다.");
        checks += 2;

        // 연구를 마친 비책은 공방 상태의 「아는 비책」에 들어간다.
        var learned = SchemeWorkshop.Learn(SchemeState.Empty, Force, "test");
        Expect(SchemeWorkshop.Knows(learned, Force, "test") &&
               SchemeWorkshop.Learn(learned, Force, "test").Known[Force.ToString()].Length == 1,
            "배운 비책이 기록되지 않았거나 두 번 기록됐습니다.");
        ++checks;

        // 목표 순서: 아는데 재고가 없는 비책의 준비 → 모르는 비책의 연구 → 재고 채우기.
        ResearchCandidate[] mixed = [new("a", true, 1, 2), new("b", false, 0, 2), new("c", true, 0, 2)];
        Expect(SchemeResearch.NextTarget(mixed) == ("c", true) &&
               SchemeResearch.NextTarget([mixed[0], mixed[1]]) == ("b", false) &&
               SchemeResearch.NextTarget([mixed[0]]) == ("a", true) &&
               SchemeResearch.NextTarget([new("a", true, 2, 2)]) is null,
            "연구와 준비 가운데 다음 목표를 고르는 순서가 틀립니다.");
        var preparing = SchemeResearch.SetTarget(ResearchState.Empty, Force, City, ResearchTrack.Scheme, "test", 1, 10,
            prepare: true);
        Expect(preparing.Projects.Single() is { Prepare: true, Goal: 160 } &&
               ReferenceEquals(SchemeResearch.SetTarget(preparing, Force, City, ResearchTrack.Scheme, "test", 1, 10,
                   prepare: true), preparing) &&
               SchemeResearch.SetTarget(preparing, Force, City, ResearchTrack.Scheme, "test", 3, 10).Projects.Single()
                   is { Prepare: false, Goal: 480 },
            "준비 목표가 연구 목표와 구별되지 않습니다.");

        var stocked = SchemeWorkshop.AddStock(learned, Force, "test", 2);
        Expect(SchemeWorkshop.StockOf(stocked, Force, "test") == 1 &&
               ReferenceEquals(SchemeWorkshop.AddStock(SchemeWorkshop.AddStock(stocked, Force, "test", 2),
                   Force, "test", 2),
                   SchemeWorkshop.AddStock(stocked, Force, "test", 2)) is false &&
               SchemeWorkshop.StockOf(SchemeWorkshop.AddStock(SchemeWorkshop.AddStock(stocked, Force, "test", 2), Force,
                   "test", 2), Force, "test") == 2,
            "준비를 마친 재고가 하나 늘지 않았거나 상한을 넘었습니다.");
        checks += 3;

        // 태수의 목표 지정: 고를 수 있는 것만 목록에 오르고, 바꾸면 장수는 남고 점수는 0, 되돌아오면 점수가 살아난다.
        var choices = SchemeResearch.Choices([new("a", true, 2, 2), new("b", false, 0, 2), new("c", true, 0, 2)]);
        Expect(choices.SequenceEqual([("b", false), ("c", true)]),
            "태수가 고를 목표의 차례가 틀립니다.");
        var opened = SchemeResearch.Execute(twoApplied, new Researcher(101, 80, true)).Projects.Single();
        var openedState = new ResearchState([opened]);
        var turned = SchemeResearch.Retarget(openedState, Force, City, ResearchTrack.Scheme, "other", 1, 10,
            true, opened);
        Expect(turned.Projects.Single() is { Target: "other", Prepare: true, Points: 0, Goal: 160 } changed &&
               changed.Officers.SequenceEqual(opened.Officers) &&
               SchemeResearch.Retarget(turned, Force, City, ResearchTrack.Scheme, opened.Target, 3, 10, opened.Prepare,
                   opened).Projects.Single() == opened with { Officers = changed.Officers } &&
               ReferenceEquals(SchemeResearch.Retarget(openedState, Force, City, ResearchTrack.Scheme, opened.Target, 3,
                   10, opened.Prepare, opened), openedState),
            "태수가 목표를 바꿀 때 장수나 점수가 틀립니다.");
        checks += 2;

        // 준비 갈래가 생기기 전의 저장: 비책·방책 연구 갈래의 준비 목표는 준비 갈래로 옮긴다.
        var old = new ResearchState([new(Force, City, ResearchTrack.Scheme, "a", 160, 10, [], true),
            new(Force, City, ResearchTrack.Guard, "b", 160, 0, [], true),
            new(Force, City, ResearchTrack.Scheme, "c", 480, 0, [])]);
        var migrated = ResearchTracks.Migrated(old);
        Expect(migrated.Projects.Select(project => project.Track).SequenceEqual(
                   [ResearchTrack.SchemeStock, ResearchTrack.GuardStock, ResearchTrack.Scheme]) &&
               migrated.Projects[0].Points == 10 && ReferenceEquals(ResearchTracks.Migrated(migrated), migrated) &&
               ResearchTrack.GuardStock.Base() == ResearchTrack.Guard &&
               ResearchTrack.Scheme.Stock() == ResearchTrack.SchemeStock,
            "옛 저장의 준비 목표를 준비 갈래로 옮기지 못했습니다.");
        ++checks;

        // 저장 왕복
        var json = JsonSerializer.Serialize(twoApplied);
        var loaded = JsonSerializer.Deserialize<ResearchState>(json)!;
        Expect(loaded.Projects.Single() is { Target: "test", Goal: 480, Officers.Length: 2 },
            "저장 왕복에서 연구가 바뀌었습니다.");
        ++checks;

        var bookResearch = new ResearchState([
            new(Force, City, ResearchTrack.Technique, "기법 개방서", 1000, 990, [101]),
            new(Force, 11, ResearchTrack.Technique, "기법 개방서", 1000, 990, [102])])
        { Techniques = new() { [Force] = new(990, 2) } };

        var credited = SchemeResearch.Execute(bookResearch, new(101, 90, false));
        Expect(credited.Techniques[Force] == new TechniqueStock(20, 3) &&
            credited.Projects.All(p => p.Points == 20), "공방 개방서 발급과 도시 간 잔여 점수 공유 실패");
        var monthly = SchemeResearch.Advance(credited, id => id == 102 ? new Researcher(id, 80, false) : null);
        Expect(monthly.Completed.Count == 0 && monthly.State.Techniques[Force] == new TechniqueStock(100, 3) &&
            monthly.State.Projects.All(p => p.Points == 100), "월간 기법 점수 중복 정산");

        var savedBooks = JsonSerializer.Deserialize<ResearchState>(
            JsonSerializer.Serialize(SchemeResearch.StartPeriod(monthly.State, 4)))!;
        Expect(savedBooks.Techniques[Force] == new TechniqueStock(100, 3), "분기 변경 후 개방서 저장 실패");
        var first = SchemeResearch.UnlockTechnique(savedBooks, Force, "first", []);
        Expect(first.Techniques[Force] is { Books: 2, Points: 100 } &&
            ReferenceEquals(first, SchemeResearch.UnlockTechnique(first, Force, "first", [])) &&
            ReferenceEquals(first, SchemeResearch.UnlockTechnique(first, Force, "last", ["first", "second"])),
            "중복 개방 또는 선행 기법 미충족 상태에서 개방서 소비");

        var next = SchemeResearch.UnlockTechnique(first, Force, "second", ["first"]);
        var retained = JsonSerializer.Deserialize<ResearchState>(JsonSerializer.Serialize(
            SchemeResearch.Advance(next, _ => null).State))!;
        Expect(retained.Techniques[Force].Opened!.SequenceEqual(["first", "second"]) &&
            retained.Techniques[Force].Books == 1 &&
            ReferenceEquals(retained, SchemeResearch.UnlockTechnique(retained, Force + 1, "first", [])),
            "개방 기록 저장 또는 세력별 개방서 분리 실패");
        var withoutBooks = bookResearch with { Techniques = new() { [Force] = new(990, 0) } };
        var issued = SchemeResearch.Advance(withoutBooks, id => id == 102 ? new Researcher(id, 80, false) : null).State;
        var spent = SchemeResearch.UnlockTechnique(issued, Force, "first", []);
        Expect(issued.Techniques[Force] is { Points: 70, Books: 1 } &&
            spent.Techniques[Force] is { Points: 70, Books: 0 } &&
            spent.Projects.All(project => project.Points == 70), "월말 첫 개방서 발급·사용 뒤 잔여 점수 오류");

        return checks + 6;
    }
}
