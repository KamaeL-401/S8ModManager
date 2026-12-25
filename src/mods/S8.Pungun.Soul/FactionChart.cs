using S8.Scripting;

namespace S8.Soul;

// 당시의 지지 인원과 실제 만족도 차이를 남긴다. 이전 저장의 증감은 추정하지 않는다.
internal sealed record FactionDecision(int Index, int Aligned, int Voters, int? Change);

internal sealed record ChartOutcome(bool Accepted, int? Change)
{
    internal string Text => (Accepted ? "수용" : "미수용") + (Change.HasValue ? $"  {Change:+0;-0;0}" : "");
}

// Cohesion: 결속 매듭 그림 단계(1 와해 … 5 굳건), 0 이면 판단할 근거가 없거나 비공개다.
internal sealed record ChartGroup(string Name, ushort Leader, string Demand, string Influence,
    string Mood, string Unity, ushort[] Members, MarchIssue[] Agenda, string[] Decisions, ChartOutcome[] Effects,
    int Cohesion = 0)
{
    internal ushort[] Advisors { get; init; } = new ushort[4];
    internal bool BoardVisible { get; init; }
    internal string GoalTitle { get; init; } = "장기 목표";

    internal (string Season, string Wins, string Losses)? GoalProgress { get; init; }
    internal string GoalResultText { get; init; } = "";
    internal ushort[] Candidates => Members.Where(id => id != Leader && !Advisors.Contains(id)).ToArray();
}

internal static class FactionChart
{
    internal static (int? Side, string Reason, string Second) Opinion(MarchIssue issue, ushort id)
    {
        var vote = issue.Votes.FirstOrDefault(v => v.Officer == id);
        if (vote == null) return (null, "—", "");

        string first = vote.First == MarchReason.Proposal && id == issue.Proposer
            ? "직접 안건을 건의함" : issue.Reason(vote.First,id);
        if (vote.Second == MarchReason.None) return (vote.Side,first,"");

        string second = issue.Reason(vote.Second,id);
        return (vote.Side,first,second == first ? "" : second);
    }

    private static FactionDecision[] Recent(MarchLedger book, MarchBloc bloc)
    {
        if (bloc.Decisions != null) return bloc.Decisions;
        return Enumerable.Range(bloc.Start, book.Issues.Length - bloc.Start)
            .Where(i => book.Issues[i].Proceeded.HasValue && bloc.Concerns(book.Issues[i])).TakeLast(3)
            .Select(i => Snapshot(book, bloc, i, null)).ToArray();
    }

    private static FactionDecision Snapshot(MarchLedger book, MarchBloc bloc, int index, int? change)
    {
        var votes = book.Issues[index].Votes.Where(v => v.Side != 0 && bloc.Members.Contains(v.Officer)).ToArray();
        return new(index, votes.Count(v => v.Side == bloc.Side), votes.Length, change);
    }

    internal static MarchLedger Record(MarchLedger before, MarchLedger after)
    {
        // 강행으로 기존 결정이 바뀔 때 같은 안건을 두 번 남기지 않는다.
        int index = after.Issues.Length - 1;
        if (after.Issues.Length == before.Issues.Length)
            while (index >= 0 && after.Issues[index] == before.Issues[index]) index--;
        if (index < 0 || after.Issues[index].Proceeded == null) return after;

        var groups = after.Blocs.Select(bloc =>
        {
            if (index < bloc.Start || !bloc.Concerns(after.Issues[index])) return bloc;

            var old = before.Blocs.FirstOrDefault(b => b.Force == bloc.Force && b.Members.Contains(bloc.Members[0]));
            var prior = old == null ? Array.Empty<FactionDecision>() : Recent(before, old);
            var original = prior.FirstOrDefault(d => d.Index == index);
            int? delta = bloc.Satisfaction - (old?.Satisfaction ?? 0);
            if (original != null) delta += original.Change;

            var entry = Snapshot(after, bloc, index, delta);
            return bloc with { Decisions =
                [.. prior.Where(d => d.Index != index).Append(entry).OrderBy(d => d.Index).TakeLast(3)] };
        }).ToArray();
        return after with { Blocs = groups };
    }

    internal static string Topic(MarchIssue issue, Func<ushort,string> city) => issue.Kind switch
    {
        CouncilKind.March => $"{city(issue.Origin)} → {city(issue.Target)} 출진",
        CouncilKind.Domestic => $"{city(issue.Origin)} 내정 협력",
        CouncilKind.Recruit => $"{city(issue.Origin)} 징병 협력",
        CouncilKind.Technology => "기술 개발",
        >= CouncilKind.Conscription => $"{city(issue.Origin)} {CommandReview.Name(issue.Kind)}",
        _ => CouncilStory.Describe(issue)
    };

    internal static ChartGroup[] Build(MarchLedger book, byte force, ushort hero, bool lord, byte? governed,
        Dictionary<ushort,byte?> roster, Func<ushort,string> name, Func<ushort,string> city,
        Func<ushort,AdvisorAbility>? stats = null)
    {
        List<ChartGroup> groups = [];
        var taken = new HashSet<ushort>();
        bool Local(ushort id) => governed.HasValue && roster.GetValueOrDefault(id) == governed;

        foreach (var bloc in book.Blocs.Where(b => b.Force == force).OrderByDescending(b => b.Members.Contains(hero)))
        {
            taken.UnionWith(bloc.Members);
            bool member = bloc.Members.Contains(hero);
            bool all = lord || member;
            var members = bloc.Members.Where(id => roster.ContainsKey(id) && (all || Local(id)))
                .OrderByDescending(id => id == bloc.Leader).ThenByDescending(id => id == hero).ToArray();
            bool detail = lord || hero == bloc.Leader || members.Any(Local);
            var recent = Recent(book, bloc);
            int voters = recent.Sum(d => d.Voters);

            int cohesion = !all || voters == 0 ? 0 :
                (100 * recent.Sum(d => d.Aligned) / voters) switch { >= 90 => 5, >= 75 => 4, >= 50 => 3,
                    >= 25 => 2, _ => 1 };

            string unity = !all ? "비공개" : cohesion switch
                { 0 => "판단 보류", 1 => "와해", 2 => "약함", 3 => "보통", 4 => "강함", _ => "굳건" };
            var agenda = book.Issues.Skip(bloc.Start).Where(i => i.Council == book.Council && bloc.Concerns(i) &&
                i.Votes.Any(v => members.Contains(v.Officer))).Reverse().ToArray();
            string title =
                bloc.Leader == 0 ? "수장 추대 중" : $"{name(bloc.Leader)} {(bloc.Union==null ? "일파" : "연합")}";

            string purpose = bloc.Demand switch
            {
                MarchDemand.Advance => $"{city(bloc.Focus)}에서 진출",
                MarchDemand.Guard => $"{city(bloc.Focus)} 수비",
                MarchDemand.BackProposer => $"{name(bloc.Focus)} 지지",
                _ => $"{name(bloc.Focus)} 견제"
            };

            string mood = detail ? $"{bloc.Satisfaction:+0;-0;0}" : !member ? "비공개" :
                bloc.Satisfaction switch { -3 => "적대", < 0 => "불만", 0 => "보통", 3 => "신임", _ => "만족" };
            string weight = detail ? $"{bloc.Influence:0.#}%" : bloc.Influence switch
                { < 5 => "미미", < 15 => "약소", < 30 => "보통", < 50 => "강대", _ => "압도적" };
            List<string> decisions = [];
            List<ChartOutcome> effects = [];

            foreach (var d in recent)
            {
                var issue = book.Issues[d.Index];
                if (!all && !issue.Votes.Any(v => members.Contains(v.Officer))) continue;

                decisions.Add($"{(issue.Date-1)%12+1}월  {Topic(issue, city)}");
                effects.Add(new(issue.Proceeded == (bloc.Side > 0), detail ? d.Change : null));
            }

            string aim = bloc.Demand switch
            {
                MarchDemand.Advance => $"{city(bloc.Focus)} 출진안 통과",
                MarchDemand.Guard => $"{city(bloc.Focus)} 출진안 저지",
                MarchDemand.BackProposer => $"{name(bloc.Focus)}의 건의 관철",
                _ => $"{name(bloc.Focus)}의 건의 저지"
            };

            groups.Add(new(title, bloc.Leader, purpose, weight,
                mood, unity, members, agenda, decisions.ToArray(), effects.ToArray(), cohesion)
            {
                BoardVisible = all,
                GoalTitle = all ? $"장기 목표   {aim}" : "장기 목표",
                GoalProgress = all ? bloc.Goal?.Progress(bloc,book.Issues) : null,
                GoalResultText = all ? bloc.Goal?.ResultText(detail) ?? "" : "",
                Advisors = AdvisoryBoard.Arrange(bloc,hero,roster.ContainsKey,
                    (id,slot) => stats?.Invoke(id).Score(slot) ?? 0)
                    .Select(id => members.Contains(id) ? id : (ushort)0).ToArray()
            });
        }

        var free = roster.Keys.Where(id => !taken.Contains(id) && (lord || Local(id) || id == hero))
            .OrderByDescending(id => id == hero).ThenBy(id => id).ToArray();
        groups.Add(new("무소속", 0, "공통 요구 없음", "—", "—", "—", free,
            book.Issues.Where(i => i.Force == force && i.Council == book.Council &&
                i.Votes.Any(v => free.Contains(v.Officer))).Reverse().ToArray(), [], []));
        return groups.ToArray();
    }
}
