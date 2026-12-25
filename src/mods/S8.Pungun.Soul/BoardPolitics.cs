using S8.Scripting;

namespace S8.Soul;

internal enum BoardCause { Joined, Appointed, Dismissed, PassedOver, Outsider, Settled, Rejected, Decision }

internal sealed record BoardOpinion(int Trust,int Date,int Slot,BoardCause Cause,
    int Round=0,int Start=0,int Net=0,int? OfficeTrust=null)
{
    internal BoardOpinion? Age(int now)
    {
        // 인사에 따른 만족도 보정은 기존대로 일 년만 유지한다.
        var aged=now-Date>=12 ? this with { OfficeTrust=0,Cause=BoardCause.Decision } : this;
        int years=(now-Math.Max(Date,Round))/12;
        if (years<=0) return aged;
        if (Math.Abs(Trust)<=years) return null;

        return new(Trust-Math.Sign(Trust)*years,Math.Max(Date,Round)+years*12,Slot,BoardCause.Decision,OfficeTrust:0);
    }
}

internal sealed record BoardPolitics(ushort Leader,Dictionary<ushort,BoardOpinion> Opinions,int[] Vacant)
{
    internal bool Valid(MarchBloc b) => Leader == b.Leader && Leader != 0 && Vacant is { Length:4 } &&
        Vacant.All(v=>v>=0) && Opinions != null && Opinions.All(p=>p.Key!=Leader && b.Members.Contains(p.Key) &&
            p.Value is { Trust: >= -3 and <= 3, Round: >= 0, Start: >= -3 and <= 3,
                OfficeTrust: null or (>= -3 and <= 3), Slot: >= 0 and < 4, Date: >= 0 } &&
                    Enum.IsDefined(p.Value.Cause));

    internal static MarchBloc Reconcile(MarchBloc b)
    {
        if (b.Internal is not { } state) return b;
        if (state.Leader!=b.Leader) return b with { Internal=null };
        if (state.Opinions.Keys.All(b.Members.Contains)) return b;

        return b with { Internal=
            state with { Opinions=state.Opinions.Where(p=>b.Members.Contains(p.Key)).ToDictionary() } };
    }
}

internal sealed partial record MarchBloc
{
    internal int Regard(ushort id) => Internal?.Opinions.GetValueOrDefault(id)?.Trust ?? 0;
    internal int BoardMood => Math.Sign(Internal?.Opinions.Values.Sum(o=>o.OfficeTrust ?? o.Trust) ?? 0);
    internal BoardPolitics BoardState(int date) => Internal ?? new(Leader,[],[date,date,date,date]);

    // 확정된 수장 안건에서만 장수별 입장을 반영한다. 같은 평정의 여러 결정은 합산 후 한 단계로 제한한다.
    internal MarchBloc DecideTrust(MarchIssue issue,MarchIssue? previous)
    {
        if (issue.Proceeded is not bool passed || issue.Council<=0 ||
            issue.Kind!=CouncilKind.March && issue.Kind<CouncilKind.Conscription) return this;

        var state=BoardState(issue.Council);
        var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);

        // 강행으로 교체되면 재판정에서 빠진 장수의 이전 표도 되돌린다.
        var changes=new Dictionary<ushort,int>();
        if (previous?.Proceeded is bool prior && previous.Council==issue.Council && previous.Proposer==Leader)
            foreach (var vote in previous.Votes)
                if (vote.First!=MarchReason.Approval && opinions.GetValueOrDefault(vote.Officer)?.Round==issue.Council)
                    changes[vote.Officer]=prior ? -vote.Side : vote.Side;

        foreach (var vote in issue.Votes)
        {
            ushort id=vote.Officer;
            if (id==Leader || !Members.Contains(id) || vote.First==MarchReason.Approval) continue;
            changes[id]=changes.GetValueOrDefault(id)+(passed ? vote.Side : -vote.Side);
        }

        foreach (var (id,change) in changes)
        {
            if (change==0) continue;

            var old=opinions.GetValueOrDefault(id) ?? new BoardOpinion(0,issue.Council,0,BoardCause.Decision);
            int start=old.Round==issue.Council ? old.Start : old.Trust;
            int net=(old.Round==issue.Council ? old.Net : 0)+change;
            opinions[id]=old with { Trust=Math.Clamp(start+Math.Sign(net),-3,3),
                Round=issue.Council,Start=start,Net=net,OfficeTrust=old.OfficeTrust ?? old.Trust };
        }

        return this with { Internal=state with { Opinions=opinions } };
    }

    internal MarchBloc ChangeOffices(ushort[] previous,ushort[] current,int date,Func<ushort,int,int> skill)
    {
        var state=BoardState(date);
        var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);
        var vacant=state.Vacant.ToArray();

        for (int slot=0;slot<4;slot++)
        {
            ushort old=previous[slot], fresh=current[slot];
            if (old==fresh) continue;

            vacant[slot]=fresh==0 ? date : 0;
            if (old!=0 && Members.Contains(old) && !current.Contains(old))
            {
                int difference=fresh==0 ? 0 : skill(fresh,slot)-skill(old,slot);
                int penalty=difference>0 ? 1 : difference<0 ? 3 : 2;
                opinions[old]=new(Math.Max(-3,Math.Min(0,Regard(old))-penalty),date,slot,
                    difference<0 ? BoardCause.PassedOver : BoardCause.Dismissed);
            }

            if (fresh==0 || previous.Contains(fresh)) continue;

            if (state.Opinions.GetValueOrDefault(fresh) is { Cause:BoardCause.Joined } join && date-join.Date<=6)
            {
                foreach (ushort member in Members.Where(id=>id!=Leader && id!=old && !current.Contains(id) &&
                    skill(id,slot)>=skill(fresh,slot)))
                    opinions[member]=new(Math.Max(-3,Regard(member)-1),date,slot,BoardCause.Outsider);
            }

            opinions[fresh]=new(1,date,slot,BoardCause.Appointed);
        }

        return this with { Internal=new(Leader,opinions,vacant),
            Activity=Activity?.Where(a => current[CouncilAdvisors.Office(a.Kind)] == a.Officer).ToArray() };
    }
}

internal sealed partial record MarchLedger
{
    internal MarchLedger Appoint(ushort hero,int slot,ushort candidate,Func<ushort,int,int> skill,
        Dictionary<ushort,CouncilSeat> seats)
    {
        var next=AdvisoryBoard.Assign(this,hero,slot,candidate);
        if (ReferenceEquals(this,next)) return this;

        int i=Array.FindIndex(Blocs,b=>b.Leader==hero);
        next.Blocs[i]=next.Blocs[i].ChangeOffices(Blocs[i].Board?.Seats ?? new ushort[4],
            next.Blocs[i].Board!.Seats,Council,skill);
        return next.Measure(seats);
    }

    internal MarchLedger RespondToBoard(ushort leader,ushort member,int slot,bool resolved,
        Dictionary<ushort,CouncilSeat> seats)
    {
        var blocs=Blocs.ToArray();
        int index=Array.FindIndex(blocs,b=>b.Leader==leader && b.Members.Contains(member));
        if (index<0) return this;

        var b=blocs[index];
        var state=b.BoardState(Council);

        var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions)
        {
            [member]=new(resolved ? 0 : Math.Max(-3,b.Regard(member)-1),Council,slot,
                resolved ? BoardCause.Settled : BoardCause.Rejected)
        };

        blocs[index]=b with { Internal=state with { Opinions=opinions } };
        return (this with { Blocs=blocs }).Measure(seats);
    }
}

internal sealed partial class SoulSession
{
    internal int OfficeSkill(ushort id,int slot) => AdvisorStats?.Invoke(id)?.Ability.Score(slot) ?? 0;

    internal void AnswerBoard(ushort id,int slot,bool resolved) =>
        SavePolitics(Politics.RespondToBoard(marchHero,id,slot,resolved,Roster()));

    internal int PoliticalBond(ushort id,ushort leader)
    {
        int ties=LeadershipAffinity(id,leader);
        if (ties<0) return -1;

        var memory=reactions.GetValueOrDefault(id<leader ? (id,leader) : (leader,id));
        if (memory.Trust<0) return -1;

        if (bridge.Bond(id,leader)) ties=Math.Max(2,ties);
        return ties+Math.Min(2,(int)memory.Trust);
    }
}
