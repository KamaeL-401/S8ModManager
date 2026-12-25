namespace S8.Soul;

internal sealed record SecretOperation(int Date,byte Force,ushort Actor,ushort Target,Embassy Action,
    ushort Member,int Chance,int Roll,int Before,int After,bool Guarded=false)
{
    internal bool Success=>Roll<Chance;
    internal bool Detected=>!Success || Guarded && Roll>=Chance-10;
    internal bool Traced=>Guarded && Roll>=Chance+10;

    internal bool Valid(int now)=>Date>0 && Date<=now && Actor!=0 && Target!=0 && Actor!=Target &&
        Action is >=Embassy.Leak and <=Embassy.Bribe && (Action==Embassy.Leak)==(Member==0) &&
        Chance is >=15 and <=90 && Roll is >=0 and <100 && Before is >=-3 and <=3 && After is >=-3 and <=3;
}

internal enum Betrayal { Leak, Escape, Caught }

internal sealed record Insider(int Date,byte Force,ushort Source,ushort Contact,ushort Officer,Betrayal Result)
{
    internal bool Valid(int now)=>Date>0 && Date<=now && Source!=0 && Contact!=0 && Source!=Contact &&
        Officer!=0 && Officer!=Source && Officer!=Contact && Enum.IsDefined(Result);
}

internal enum InquiryResult { Abandoned, Unsolved, Exposed, Pardoned, Concealed }

internal sealed record RaidInquiry(int Date,byte Force,ushort Hero,ushort Sponsor,ushort Patron,
    int Chance,int Roll,InquiryResult Result)
{
    internal bool Valid()=>Date>0 && Hero!=0 && Sponsor!=0 && Hero!=Sponsor && Hero!=Patron &&
        Chance is >=0 and <=100 && Roll is >=0 and <100 && Enum.IsDefined(Result);
}

internal sealed partial record MarchBloc
{
    internal ushort AgentTarget(Embassy action)=>Members.Where(id=>id!=Leader && Regard(id)>-3 &&
            (action!=Embassy.Bribe || Board?.Seats.Contains(id)==true))
        .OrderBy(Regard).ThenBy(id=>id).FirstOrDefault();

    internal MarchBloc ShiftTrust(ushort member,int amount,int date)
    {
        var state=BoardState(date);
        var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);
        var old=opinions.GetValueOrDefault(member) ?? new BoardOpinion(0,date,0,BoardCause.Decision);
        int trust=Math.Clamp(old.Trust+amount,-3,3);
        opinions[member]=old with { Trust=trust,Round=date,Start=trust,Net=0,OfficeTrust=old.OfficeTrust ?? old.Trust };

        return this with { Internal=state with { Opinions=opinions } };
    }
}

internal sealed partial record MarchLedger
{
    internal bool HasEvidence(byte force,ushort defender,ushort enemy)=>enemy!=0 &&
        (Operations?.Any(o=>
            o.Force==force && o.Target==defender && o.Actor==enemy && o.Traced && o.Date>Council-12)==true ||
         Insiders?.Any(i=>i.Force==force && i.Source==defender && i.Contact==enemy && i.Result==Betrayal.Caught &&
             i.Date>Council-12)==true);

    internal MarchLedger ReviewInsiders(ushort hero,Dictionary<ushort,CouncilSeat> seats,Func<ushort,ushort,int> bond,
        Func<ushort,Profile?>? profile=null)
    {
        var history=Insiders?.Where(i=>i.Date>Council-12).ToList() ?? [];
        var next=this;

        foreach (var bloc in Blocs.Where(b=>b.Leader!=0 && b.Contest==null && b.Offer==null))
        {
            ushort officer=bloc.Members.Where(id=>id!=hero && id!=bloc.Leader && bloc.Regard(id)<=-2 &&
                    !history.Any(i=>i.Officer==id))
                .OrderBy(bloc.Regard).ThenByDescending(id=>seats.GetValueOrDefault(id).Defection).ThenBy(id=>id)
                .FirstOrDefault();
            if (officer==0 || history.Any(i=>i.Source==bloc.Leader && i.Force==bloc.Force && i.Date==Council)) continue;

            var contact=next.Blocs.Where(b=>
                b.Force==bloc.Force && b.Leader!=0 && b.Leader!=bloc.Leader && b.Contest==null &&
                    next.Relation(b.Force,bloc.Leader,b.Leader) is { Trust:<=-2, Allied:false, Promise:null } &&
                    bond(officer,b.Leader)>=0)
                .OrderByDescending(b=>bond(officer,b.Leader)).ThenBy(b=>b.Leader).FirstOrDefault();
            if (contact==null) continue;

            int seed=Council/3+officer*31+contact.Leader*17;
            // 여섯 번의 기회 중 중립은 기존 순번(0, 3)을 그대로 쓴다.
            int good=profile?.Invoke(officer)?.Good ?? 0;
            int opportunities=good>=40 ? 1 : good<=-40 ? 3 : 2;
            opportunities+=seats.GetValueOrDefault(officer).Defection;
            if (seed%3*2+seed%6/3>=opportunities) continue;

            var result=Betrayal.Leak;
            if (bloc.Working(Duty.Unity) && seed*37%100<bloc.Board!.Jobs![0]!.Skill)
            {
                result=Betrayal.Caught;
                var pact=next.Relation(bloc.Force,bloc.Leader,contact.Leader);
                next=next.RecordAccord(pact.Shift(-1,AccordEvent.Disclosed));
            }
            else if (bloc.Regard(officer)==-3 && bloc.Members.Length>2)
            {
                var left=next.MoveMember(bloc.Force,officer,officer,0,seats,bond,0,0,out _);
                if (left!=next) result=Betrayal.Escape;
                next=left;
            }

            history.Add(new(Council,bloc.Force,bloc.Leader,contact.Leader,officer,result));
        }

        return next with { Insiders=history.Count==0 ? null : history.ToArray() };
    }

    internal MarchLedger ScheduleRaid(int? roll)=>ScheduleRaid(roll,default,_=>0,out _);

    internal MarchLedger ScheduleRaid(int? roll,ReprisalMotive motive,Func<ushort,int> readPatron,out int chance)
    {
        var s=Silence!;
        chance=0;
        if (roll==null) return this with { Silence=s with { RaidRoll=null,Sponsor=0,Patron=0,
            LastRaid=s.RaidRoll.HasValue ? s.Date : s.LastRaid } };
        if (s.RaidChance==0 || s.Pending || s.RaidRoll.HasValue) return this;

        int first=motive.First-s.Trust.GetValueOrDefault(s.First);
        int second=motive.Second-s.Trust.GetValueOrDefault(s.Second);
        bool chooseFirst=s.Second==s.Hero || s.First!=s.Hero && first>=second;
        ushort sponsor=chooseFirst ? s.First : s.Second;
        int intent=chooseFirst ? motive.First : motive.Second;

        // 보복이 극에 달해도 기존 상한을 넘지 않는다.
        chance=Math.Clamp(s.RaidChance+2*intent,0,s.RaidChance);
        if (roll>=chance) return this;

        var own=Blocs.FirstOrDefault(b=>b.Force==s.Force && b.Members.Contains(s.Hero));
        var peer=Blocs.FirstOrDefault(b=>b.Force==s.Force && b.Leader!=0 && b.Members.Contains(sponsor));
        ushort patron=0;
        if (peer!=null && peer!=own && own is { Leader:>0 } && peer.Contest==null)
        {
            var pact=Relation(s.Force,peer.Leader,own.Leader);
            bool recent=Operations?.Any(o=>o.Force==s.Force && o.Actor==peer.Leader && o.Target==own.Leader &&
                o.Date>Council-12)==true;
            if (!pact.Allied && pact.Promise==null && (pact.Trust<=-2 || recent))
            {
                int backing=peer.Leader==sponsor ? intent : peer.Leader==s.First ? motive.First :
                    peer.Leader==s.Second ? motive.Second : readPatron(peer.Leader);
                if (backing+(pact.Trust==-3 ? 1 : 0)>=0) patron=peer.Leader;
            }
        }

        return this with { Silence=s with { RaidRoll=roll,Sponsor=sponsor,Patron=patron } };
    }

    internal MarchLedger ResolveInquiry(RaidInquiry inquiry)
    {
        if (Inquiry?.Date==inquiry.Date && Inquiry.Hero==inquiry.Hero && Inquiry.Force==inquiry.Force ||
            Silence is not { RaidRoll:null } s || s.Date!=inquiry.Date ||
            s.Hero!=inquiry.Hero || s.Force!=inquiry.Force) return this;

        var next=this with { Inquiry=inquiry };
        if (inquiry.Result is not (InquiryResult.Exposed or InquiryResult.Pardoned)) return next;

        bool forgive=inquiry.Result==InquiryResult.Pardoned;
        var trust=new Dictionary<ushort,int>(s.Trust);
        trust[inquiry.Sponsor]=forgive ? 0 : -3;
        next=next with { Silence=s with { Trust=trust,Reprisals=Math.Max(0,s.Reprisals-1) } };

        var own=Blocs.FirstOrDefault(b=>b.Force==s.Force && b.Members.Contains(s.Hero));
        if (inquiry.Patron==0 || own is not { Leader:>0 } || own.Leader==inquiry.Patron ||
            !Blocs.Any(b=>b.Force==s.Force && b.Leader==inquiry.Patron)) return next;

        var pact=Relation(s.Force,own.Leader,inquiry.Patron);
        return next.RecordAccord(forgive ? pact.Shift(1,AccordEvent.Conciliation) :
            pact.Shift(-2,AccordEvent.Disclosed) with { Allied=false,Promise=null });
    }

    internal bool CanOperate(Accord pact,ushort actor)=>!pact.Allied && pact.Promise==null && pact.LastTalk!=Council &&
        Operations?.Any(o=>o.Force==pact.Force && o.Actor==actor && o.Date==Council)!=true;

    internal MarchLedger Operate(byte force,ushort actor,ushort target,Embassy action,
        Func<ushort,int,int> skill,int roll)
    {
        if (actor==0 || target==0 || actor==target || action is <Embassy.Leak or >Embassy.Bribe) return this;

        var pact=Relation(force,actor,target);
        if (!CanOperate(pact,actor)) return this;

        var own=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==actor && b.Contest==null);
        var peer=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==target && b.Contest==null);
        if (own==null || peer==null) return this;

        ushort member=action==Embassy.Leak ? (ushort)0 : peer.AgentTarget(action);
        if (member==0 && action!=Embassy.Leak) return this;

        int Ability(MarchBloc b)=>b.Board?.Seats[0] is ushort id && id!=0 && b.Regard(id)>-2
            ? Math.Max(skill(id,0),skill(b.Leader,0)) : skill(b.Leader,0);
        int before=peer.Regard(member);
        int repeats=Operations?.Count(o=>o.Force==force && o.Actor==actor && o.Target==target &&
            o.Date>Council-12 && o.Detected) ?? 0;
        int difficulty=action switch { Embassy.Leak=>75, Embassy.Divide=>55, _=>40 };
        bool guarded=peer.Working(Duty.Unity);
        bool informed=Insiders?.LastOrDefault(i=>i.Force==force && i.Source==target && i.Contact==actor &&
            i.Date>Council-6) is { Result:not Betrayal.Caught };
        int chance=Math.Clamp(difficulty+(Ability(own)-Ability(peer))/2-5*before+
            (own.Working(Duty.Disrupt) ? 15 : 0)+(informed ? 15 : 0)-(guarded ? 20 : 0)
            -Math.Min(2,repeats)*(guarded ? 15 : 10),15,90);
        var next=this;
        int after=before;
        if (roll>=chance) pact=pact.Shift(-2,AccordEvent.Disclosed);
        else if (member!=0)
        {
            var changed=peer.ShiftTrust(member,action==Embassy.Bribe ? -2 : -1,Council);
            next=this with { Blocs=Blocs.Select(b=>b==peer ? changed : b).ToArray() };
            after=changed.Regard(member);
        }
        var op=new SecretOperation(Council,force,actor,target,action,member,chance,roll,before,after,guarded);
        if (op.Success && op.Detected) pact=pact.Shift(-1,AccordEvent.Disclosed);

        return next.RecordAccord(pact with { LastTalk=Council }) with { Operations=[.. Operations ?? [],op] };
    }
}
