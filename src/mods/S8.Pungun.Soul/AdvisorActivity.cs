namespace S8.Soul;

internal enum DutyState : byte { Ready, Waiting, Success, Blocked }

internal readonly record struct DutyStrip(DutyState State, string Detail)
{
    internal (string Text,string Band) Style => State switch
    {
        DutyState.Ready => ("준비","duty-ready"),
        DutyState.Success => ("성공","duty-success"),
        DutyState.Blocked => ("불가","duty-blocked"),
        _ => ("대기","duty-waiting")
    };

    internal static DutyStrip For(MarchBloc bloc,int slot,ushort officer,int skill,int council)
    {
        if (bloc.Board?.Jobs?[slot] is { } job)
        {
            string task=FactionScreen.Tasks[(int)job.Work].Name;
            if (job.Skill<70) return new(DutyState.Blocked,task+"  역량 부족");
            if (bloc.Regard(officer)<=-2) return new(DutyState.Blocked,task+"  신뢰 부족");
            if (job.Restored!=0) return new(DutyState.Success,"불만 해소  신뢰 +1");

            return new(DutyState.Ready,task);
        }

        var last = bloc.Activity?.FirstOrDefault(a => a.Council == council && a.Leader == bloc.Leader &&
            a.Officer == officer && CouncilAdvisors.Office(a.Kind) == slot);
        if (last != null) return last.Strip;
        if (skill < 70) return new(DutyState.Blocked,"설득 역량 부족");
        if (bloc.Regard(officer) <= -2) return new(DutyState.Blocked,"설득 신뢰도 부족");

        return new(DutyState.Ready,slot switch
        {
            0 => "계략 설득", 1 => "출진 및 기법 설득", 2 => "징병 및 기술 설득", _ => "이간 및 내통 설득"
        });
    }
}

// 현재 평정에서 확정된 마지막 설득 결과만 직책별로 보관한다.
internal enum DutyResult : byte { Persuaded, LowSkill, LowTrust, Absent, Undecided, NoTarget }

internal sealed record AdvisorActivity(int Council, ushort Leader, ushort Officer, CouncilKind Kind,
    DutyResult Result, bool Letter, int Count)
{
    internal DutyStrip Strip
    {
        get
        {
            string topic = Kind == CouncilKind.March ? "출진" : CommandReview.Name(Kind);
            string route = Letter ? "서신" : "현장";
            return Result switch
            {
                DutyResult.Persuaded => new(DutyState.Success,$"{topic}  {route} 설득 {Count}명"),
                DutyResult.LowSkill => new(DutyState.Blocked,$"{route} 설득 역량 부족"),
                DutyResult.LowTrust => new(DutyState.Blocked,$"{route} 설득 신뢰 부족"),
                DutyResult.Absent => new(DutyState.Waiting,$"{topic}  표결 불참"),
                DutyResult.Undecided => new(DutyState.Waiting,$"{topic}  입장 유보"),
                _ => new(DutyState.Waiting,$"{topic}  설득 대상 없음")
            };
        }
    }

    internal static MarchBloc Record(MarchBloc bloc, MarchIssue issue, AdvisorReport report)
    {
        var entry = new AdvisorActivity(issue.Council,report.Leader,report.Officer,issue.Kind,
            report.Result,report.LetterCity.HasValue,report.Targets.Count);
        return bloc with { Activity = [.. (bloc.Activity ?? []).Where(a => a.Council == issue.Council &&
            a.Leader == bloc.Leader && CouncilAdvisors.Office(a.Kind) != report.Slot),entry] };
    }
}
