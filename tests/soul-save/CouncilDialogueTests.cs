using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    private static void CheckCouncilDialogue()
    {
        foreach (var demand in new[] { MarchDemand.Advance, MarchDemand.Guard, MarchDemand.BackProposer,
            MarchDemand.OpposeProposer })
        {
            string subject = demand is MarchDemand.Advance or MarchDemand.Guard ? "강릉" : "장료";
            string first = CouncilDialogue.Proposal(demand, subject, false);
            string next = CouncilDialogue.Proposal(demand, subject, true);
            Check(first != next && first.Contains(subject) && next.Contains(subject), "합동 건의 대상 유지");
            Check(Enumerable.Range(0, 3).Select(i => CouncilDialogue.Argument(demand, i)).Distinct().Count() == 3,
                "같은 입장 장수의 논거 구분");
        }

        var town = new CouncilTown("평원", 15000, 32000, 2800, 90, 80, 100, 50, 100, 55, 100);
        var border = new CouncilBorder(12, "남피", 5000, 30, 2300);
        var attack = CouncilAgenda.Select(town, border)!;
        Check(attack.Target == 12 && attack.Opening.Contains("남피") && attack.Opening.Contains("5000") &&
            attack.Objection.Contains("평원") && attack.Objection.Contains("15000") &&
            attack.Counter.Contains("32000") && attack.Decision.Proposal == "공략 준비",
            "현지 병력과 군량을 들어 공략 논의");
        Check(CouncilAgenda.Select(town, border with { Troops = 15000 })!.Decision.Proposal == "정찰 강화" &&
            CouncilAgenda.Select(town, border with { Friendship = 70 })!.Decision.Proposal == "정찰 강화" &&
            CouncilAgenda.Select(town with { Troops = 9000 }, border)!.Decision.Proposal == "정찰 강화",
            "상대 병력·우호도·아군 규모에 따른 공략 보류");
        Check(CouncilAgenda.Select(town with { Order = 69 }, border)!.Decision.Proposal == "순찰 강화" &&
            CouncilAgenda.Select(town with { Grain = 2000 }, border)!.Decision.Proposal == "군량 매입" &&
            CouncilAgenda.Select(town with { Grain = 2000, Gold = 500 }, border)!.Decision.Proposal == "군량 지원 요청",
            "치안과 군량 및 자금에 따른 내정 우선");
        Check(CouncilAgenda.Select(town, null)!.Decision.Proposal == "성벽 보수" &&
            CouncilAgenda.Select(town with { Defense = 100 }, null)!.Decision.Proposal == "개간" &&
            CouncilAgenda.Select(town with { Defense = 100, Farms = 100, Commerce = 100 }, null) == null,
            "공략 대상이 없으면 내정 검토 후 안건이 없을 때 생략");

        var row = new CouncilRow(2308, 147, 100, 101, 2, 37, CouncilKind.Discussion, 0, 0);
        for (byte choice = 0; choice < 3; choice++)
        {
            var issue = CouncilStory.Issue(row with { Choice = choice }, attack);
            var savedIssue = MarchLedger.Restore(MarchLedger.Empty.Add(issue).Pack()).Issues.Single();
            Check(savedIssue.Agenda == attack.Decision && savedIssue.Target == 12 &&
                savedIssue.Home == 15000 && savedIssue.Away == 5000 &&
                CouncilStory.Describe(savedIssue).Contains(new[] { "수비 우선", "공략 준비", "의견 유보" }[choice]) &&
                savedIssue.Votes.FirstOrDefault(v => v.Officer == 147)?.Side ==
                    (choice == 2 ? (int?)null : choice == 0 ? -1 : 1), "실제 논제와 표결 저장 복원 " + choice);
        }

        var old = row with { Kind = CouncilKind.Dispute, Story = 1 };
        Check(CouncilStory.Describe(CouncilStory.Issue(old)).Contains("불어난 강") &&
            CouncilStory.Describe(CouncilStory.Issue(old with { Reserved = 2 })).Contains("군량 확보"),
            "이전 각본과 새 설전의 기록 구분");

        foreach (var kind in Enum.GetValues<CouncilKind>().Where(k => k >= CouncilKind.Conscription))
        {
            foreach (var reason in new[] { MarchReason.Priority, MarchReason.Expense, MarchReason.Betrayal,
                MarchReason.Directive, MarchReason.HeirRival, MarchReason.Military })
            {
                var lines = Enum.GetValues<SpeechLevel>()
                    .Select(tone => CommandReview.Advice(kind, reason, tone)).ToArray();
                Check(lines.Distinct().Count() == 3 && lines.All(l => l.Contains(CommandReview.Name(kind)) &&
                    l.Split('\n') is [ { Length: > 0 and <= 27 }, { Length: > 0 and <= 27 } ]),
                    "간언 말투와 명령명, 두 줄 길이");
            }
        }

        foreach (var kind in Enum.GetValues<CouncilKind>().Where(k => k >= CouncilKind.Conscription))
        {
            var voices = new HashSet<string>();
            bool valid = true;

            for (ushort id = 1; id <= 1000; id++)
            {
                foreach (var tone in new[] { SpeechLevel.Down, SpeechLevel.Level, SpeechLevel.Up })
                {
                    string advice = CommandReview.Advice(kind, MarchReason.Expense, tone, id);
                    valid &= advice.Contains(CommandReview.Name(kind)) && advice.Contains("녹봉") &&
                        advice.Split('\n') is [{ Length: > 0 and <= 27 }, { Length: > 0 and <= 27 }];
                    voices.Add(advice);
                }
            }

            Check(valid && voices.Count >= 30, "천 장수의 명령별 간언 화법과 반대 사유 유지");
        }

        for (ushort id = 1; id <= 1000; id++)
        {
            var accepted = CouncilSpeech.Deliberate(id, true);
            var rejected = CouncilSpeech.Deliberate(id, false);
            var pending = CouncilSpeech.Deliberate(id, null);
            Check(accepted != rejected && accepted != pending && rejected != pending &&
                CouncilSpeech.Opening(id, "고개에 복병을 두면 되겠군요!", true).Contains("복병"),
                "장수별 안건 채택·거절·보류와 원안 유지");
        }

        Check(CouncilSpeech.Opening(1001, "원문", false) == "원문" &&
            CommandReview.Advice(CouncilKind.Technology, MarchReason.Priority, SpeechLevel.Up, 1001) ==
            CommandReview.Advice(CouncilKind.Technology, MarchReason.Priority, SpeechLevel.Up),
            "명부 바깥 장수는 종전 간언 유지");
        Check(Enum.GetValues<MarchReason>().All(r => CouncilDialogue.MarchObjection(r).Length is > 0 and <= 127),
            "출진 간언 버퍼 범위");
        Check(CouncilDialogue.MarchObjection(MarchReason.Grudge).Contains("가족") &&
            CouncilDialogue.MarchObjection(MarchReason.HeirRival).Contains("후계"), "출진 반대 동기 구분");
    }
}
