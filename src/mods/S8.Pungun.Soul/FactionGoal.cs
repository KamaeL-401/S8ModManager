namespace S8.Soul;

// Quarter는 아직 마감하지 않은 분기, First는 결성·분열 전의 안건을 제외하는 시작 위치다.
internal enum GoalResult : byte { None, Achieved, Failed, Inconclusive }

internal sealed record FactionGoal(int Quarter, int First, int Elapsed = 0, int Wins = 0,
    int Losses = 0, GoalResult Previous = GoalResult.None)
{
    private const int Period = 4, RequiredWins = 2;
    internal static FactionGoal Start(int date, int first) => new((date - 1) / 3, first);
    internal int Adjustment => Previous switch { GoalResult.Achieved => 1, GoalResult.Failed => -1, _ => 0 };

    internal string ResultText(bool detail) => Previous switch
    {
        GoalResult.Achieved => detail ? "직전 달성  만족도 +1" : "직전 달성",
        GoalResult.Failed => detail ? "직전 실패  만족도 -1" : "직전 실패",
        GoalResult.Inconclusive => "직전 판정 보류", _ => "첫 평가 전"
    };

    // 공동 건의의 Proceeded는 진출·지지를 양수로 환산한 결과다. 단순 논의와 보류는 세지 않는다.
    internal int Balance(MarchBloc bloc, MarchIssue[] issues, int quarter)
    {
        int balance = 0;
        bool personal = bloc.Demand is MarchDemand.BackProposer or MarchDemand.OpposeProposer;

        for (int i = First; i < issues.Length; i++)
        {
            var issue = issues[i];
            if (issue.Force != bloc.Force || issue.Proceeded is not bool positive ||
                (issue.Date - 1) / 3 != quarter) continue;

            if (issue.Motion is { } motion)
            {
                bool personalMotion = motion.Demand is MarchDemand.BackProposer or MarchDemand.OpposeProposer;
                if (personal != personalMotion || motion.Focus != bloc.Focus ||
                    !motion.Leaders.Contains(bloc.Leader)) continue;
            }
            else if (personal)
            {
                if (issue.Proposer != bloc.Focus ||
                    (issue.Kind != CouncilKind.March && issue.Kind < CouncilKind.Conscription)) continue;
            }
            else if (issue.Kind != CouncilKind.March || issue.Origin != bloc.Focus) continue;

            balance += positive == (bloc.Side > 0) ? 1 : -1;
        }

        return balance;
    }

    internal FactionGoal Close(MarchBloc bloc, MarchIssue[] issues, int date)
    {
        int next = (date - 1) / 3;
        if (next <= Quarter) return this;

        int elapsed = Elapsed, wins = Wins, losses = Losses;
        var previous = Previous;

        for (int q = Quarter; q < next; q++)
        {
            int balance = Balance(bloc,issues,q);
            if (balance > 0) wins++;
            if (balance < 0) losses++;
            if (++elapsed < Period) continue;

            previous = wins >= RequiredWins ? GoalResult.Achieved :
                losses >= 2 ? GoalResult.Failed : GoalResult.Inconclusive;
            elapsed = wins = losses = 0;
        }

        int first = First;
        while (first < issues.Length && (issues[first].Date - 1) / 3 < next) first++;
        return new(next,first,elapsed,wins,losses,previous);
    }

    internal (string Season, string Wins, string Losses) Progress(MarchBloc bloc, MarchIssue[] issues)
    {
        string trend = Balance(bloc,issues,Quarter) switch { > 0 => "우세", < 0 => "열세", _ => "미정" };
        string season = (Quarter % 4) switch { 0 => "봄", 1 => "여름", 2 => "가을", _ => "겨울" };
        return ($"{season} {trend}", $"관철 ({Wins}/{RequiredWins})", $"무산 {Losses}회");
    }
}
