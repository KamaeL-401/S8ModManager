namespace S8.Soul;

internal enum Direction : byte { Free, Advance, Guard, Develop, Intrigue, Recruit }

internal enum Duty : byte
{
    Auto, Unity, Disrupt, Research, March, Military, Scout,
    Recommend, Reconcile, Assist, Negotiate, Coalition, Invite
}

internal sealed record Assignment(Duty Work, int Skill, ushort Restored=0)
{
    internal static int Slot(Duty work) => ((int)work-1)/3;
}

internal sealed partial record MarchBloc
{
    internal bool Working(Duty work)
    {
        int slot=Assignment.Slot(work);
        return Board?.Leader==Leader && Board.Jobs?[slot] is { Skill: >= 70 } job && job.Work==work &&
            Regard(Board.Seats[slot]) > -2;
    }

    internal int OrderBias(CouncilKind kind)
    {
        int policy=Board?.Policy switch
        {
            Direction.Advance when kind is CouncilKind.March or CouncilKind.Technique => 1,
            Direction.Guard when kind==CouncilKind.March => -1,
            Direction.Guard when kind==CouncilKind.Conscription => 1,
            Direction.Develop when kind is CouncilKind.Technology or CouncilKind.Conscription => 1,
            Direction.Intrigue when kind>=CouncilKind.Discord => 1,
            _ => 0
        };

        if (policy!=0 && Working(Duty.Research)) policy*=2;
        if (kind==CouncilKind.March && Working(Duty.March) ||
            kind is CouncilKind.Conscription or CouncilKind.Technology
            or CouncilKind.Technique && Working(Duty.Military))
            policy++;
        return policy;
    }

    internal int RecruitmentBonus(bool independent) =>
        (Board?.Policy==Direction.Recruit ? 1 : 0) +
        (Working(independent ? Duty.Invite : Duty.Scout) ? 1 : 0);

    internal int CooperationRefusal(ushort id) =>
        FactionPolicy.Refusal(Math.Clamp(Satisfaction+Regard(id)+(Working(Duty.Assist) ? 1 : 0),-3,3));
}

internal sealed partial record MarchLedger
{
    internal MarchLedger Direct(ushort hero,byte force,ushort officer,Direction policy,Duty work,int slot,int skill)
    {
        int index=Array.FindIndex(Blocs,b=>b.Leader==hero && hero!=0 && b.Force==force && b.Contest==null);
        if (index<0) return this;

        var bloc=Blocs[index];
        var board=bloc.Board ?? new AdvisoryBoard(hero,new ushort[4]);
        if (slot<0) board=board with { Policy=policy };
        else
        {
            if (officer==0 || board.Seats[slot]!=officer || work!=Duty.Auto && Assignment.Slot(work)!=slot)
                return this;

            var jobs=board.Jobs?.ToArray() ?? new Assignment?[4];
            jobs[slot]=work==Duty.Auto ? null : new(work,skill);
            board=board with { Jobs=jobs };
            bloc=bloc with { Activity=bloc.Activity?.Where(a=>a.Officer!=officer).ToArray() };
        }
        var updated=Blocs.ToArray();
        updated[index]=bloc with { Board=board };

        return this with { Blocs=updated };
    }
}

internal sealed partial class SoulSession
{
    internal bool Direct(byte force,ushort officer,Direction policy,Duty work,int slot)
    {
        var next=Politics.Direct(marchHero,force,officer,policy,work,slot,slot<0 ? 0 : OfficeSkill(officer,slot));
        if (ReferenceEquals(next,Politics)) return false;

        SavePolitics(next);
        return true;
    }
}
