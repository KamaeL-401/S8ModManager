namespace S8.Soul;

internal enum DissentAction { Persuade, Debate, Dismiss, Expel, Yield, Observe, Defer }
internal enum DissentOutcome { Reconciled, Stayed, Transferred, Divided, Dismissed, Expelled, Unresolved }

internal sealed record DissentPlan(DissentAction Action,DissentOutcome Outcome,ushort[] Departed)
{
    internal static DissentPlan Decide(MarchBloc bloc,DissentAction action,int persuasion=0,
        MarchDebate debate=MarchDebate.None)
    {
        var c=bloc.Contest!;
        bool majority=c.Followers.Length*2>bloc.Members.Length;
        var unattended=majority ? DissentOutcome.Transferred :
            c.CanSplit(bloc) ? DissentOutcome.Divided : DissentOutcome.Stayed;
        if (action==DissentAction.Expel)
        {
            var departed=c.Followers.Where(id=>id==c.Candidate || bloc.Regard(id)==-3).ToArray();
            return new(action,DissentOutcome.Expelled,departed);
        }

        return new(action,action switch
        {
            DissentAction.Defer => DissentOutcome.Unresolved,
            DissentAction.Persuade when persuasion>=75 => DissentOutcome.Reconciled,
            DissentAction.Debate => debate switch
            {
                MarchDebate.Won => DissentOutcome.Stayed,
                MarchDebate.Lost => DissentOutcome.Transferred,
                _ => DissentOutcome.Unresolved
            },
            DissentAction.Dismiss => DissentOutcome.Dismissed,
            DissentAction.Yield => DissentOutcome.Transferred,
            _ => unattended
        },[]);
    }
}

internal sealed partial record MarchBloc
{
    internal ushort Reporter(Func<ushort,bool> available)
    {
        var excluded=Contest!.Followers;
        return (Board?.Seats ?? []).Concat(Members).FirstOrDefault(id=>
            id!=0 && id!=Leader && !excluded.Contains(id) && Regard(id)>=0 && available(id));
    }

    internal int Persuasion(int ability,int affinity)
    {
        var c=Contest!;
        return ability+Math.Clamp(affinity,-1,2)*10+(Working(Duty.Reconcile) ? 10 : 0)
            -5*(c.Followers.Length-2)+(Satisfaction<0 ? -5 : 0);
    }
}

internal sealed partial record MarchLedger
{
    internal MarchLedger AnswerDissent(MarchBloc bloc,DissentPlan plan,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,int,int> skill)
    {
        if (bloc.Contest is not { Revolt:true } c || !Blocs.Any(b=>ReferenceEquals(b,bloc))) return this;

        var book=this with { DiscussionDate=Council };
        if (plan.Outcome==DissentOutcome.Transferred)
            return book.ResolveLeadership(bloc,LeadershipResult.Transfer,seats);
        if (plan.Outcome==DissentOutcome.Divided)
            return book.ResolveLeadership(bloc,LeadershipResult.Split,seats);
        if (plan.Outcome==DissentOutcome.Stayed)
            return book.ResolveLeadership(bloc,LeadershipResult.Stay,seats);

        int index=Array.IndexOf(Blocs,bloc);
        var updated=Blocs.ToArray();
        updated[index]=bloc with { Contest=null };
        book=book with { Blocs=updated };

        if (plan.Outcome==DissentOutcome.Dismissed)
        {
            int slot=Array.IndexOf(bloc.Board?.Seats ?? [],c.Candidate);
            return slot<0 ? this : book.Appoint(bloc.Leader,slot,0,skill,seats);
        }

        if (plan.Outcome==DissentOutcome.Expelled)
        {
            var remaining=bloc.Members.Except(plan.Departed).ToArray();
            var reset=new Dictionary<ushort,int>(ResetAt ?? []);
            foreach (var id in plan.Departed) reset[id]=Issues.Length;
            if (remaining.Length<2)
            {
                reset[bloc.Leader]=Issues.Length;
                updated=updated.Where(b=>b.Leader!=bloc.Leader).ToArray();
            }
            else
            {
                var vacant=bloc.BoardState(Council).Vacant.ToArray();
                if (bloc.Board is { } board)
                    for (int i=0;i<4;i++)
                        if (plan.Departed.Contains(board.Seats[i])) vacant[i]=Council;

                updated[index]=updated[index] with
                {
                    Members=remaining,
                    Internal=bloc.BoardState(Council) with { Vacant=vacant },
                    Personnel=bloc.Personnel is { } grievance && plan.Departed.Contains(grievance.Candidate)
                        ? null : bloc.Personnel,
                    Activity=bloc.Activity?.Where(row=>remaining.Contains(row.Officer)).ToArray()
                };
            }

            return (book with { Blocs=updated,ResetAt=reset,
                Approached=[.. (Approached ?? []).Union(plan.Departed)] }).Measure(seats).PruneAccords();
        }

        if (plan.Outcome==DissentOutcome.Reconciled)
        {
            var state=bloc.BoardState(Council);
            var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);
            foreach (ushort id in c.Followers)
                opinions[id]=new(0,Council,opinions.GetValueOrDefault(id)?.Slot ?? 0,BoardCause.Settled);
            updated[index]=updated[index] with { Internal=state with { Opinions=opinions } };

            return book.Measure(seats);
        }

        // 설전 무승부는 신뢰를 바꾸지 않고 다음 정기평정에서 다시 판단한다.
        return book;
    }
}

internal sealed partial class SoulSession
{
    internal void SettleDissent(MarchBloc bloc,DissentPlan plan,byte? city)
    {
        if (marchHero!=bloc.Leader) return;

        var next=Politics.AnswerDissent(bloc,plan,Roster(),OfficeSkill);
        if (ReferenceEquals(next,Politics)) return;

        if (city.HasValue && plan.Outcome is DissentOutcome.Transferred or DissentOutcome.Divided &&
            bloc.Demand is MarchDemand.Advance or MarchDemand.Guard)
            next=next with { Blocs=next.Blocs.Select(b=>b.Leader==bloc.Contest!.Candidate
                ? b with { Focus=city.Value } : b).ToArray() };

        SavePolitics(next);
    }
}
