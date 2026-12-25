namespace S8.Soul;

internal enum HeirAction { Court, Discredit }
internal enum SuccessionStand { None, Pending, Accepted, Defiant }

internal readonly record struct HeirTemper(CouncilSeat Seat,int Good,byte? Dream=null)
{
    internal HeirTemper(CouncilSeat seat,Profile? profile):this(seat,profile?.Good ?? 0,profile?.Dream) {}
    internal int Moral=>Good>=40 ? 1 : Good<=-40 ? -1 : 0;
    internal int Risk=>Seat.Pursuit(Dream).Power-Seat.Loyalty-Moral;

    internal int Endorsement(HeirTemper candidate,bool self,bool expected,bool retained)
    {
        int score=(expected ? 8*Seat.Loyalty : 0)+(retained ? 6*Seat.Loyalty : 0);
        if (expected && Seat.Drive>0 && Dream is 0 or 7) score+=8;
        return score+(self ? 12*Seat.Pursuit(Dream).Power :
            6*Moral*candidate.Moral+4*Seat.Loyalty*candidate.Seat.Loyalty-4*Seat.Drive*candidate.Seat.Drive);
    }

    internal bool Resists(bool claimant,int satisfaction,int preference)=>
        preference+Risk>0 || (claimant || satisfaction<=-2) && Risk>=0;
}

internal sealed record HeirBid(int Date,byte Force,ushort Lord,ushort Leader,ushort Candidate,
    HeirAction Action,int Chance,int Roll)
{
    internal bool Won=>Roll<Chance;
    internal bool Valid(int now)=>Date>0 && Date<=now && Lord is >0 and <=1000 && Leader is >0 and <=1000 &&
        Candidate is >0 and <=1000 && Lord!=Leader && Candidate!=Lord && Candidate!=Leader && Enum.IsDefined(Action) &&
        Chance is >=10 and <=90 && Roll is >=0 and <100;
    internal string Result=>Action==HeirAction.Court ? (Won ? "회유 성공" : "회유 거절") :
        (Won ? "경쟁자 실각" : "모함 발각");
}

internal sealed partial record MarchLedger
{
    internal HeirAction? HeirOption(MarchBloc b,HeirCandidate candidate)
    {
        if (Council<=0 || b.Leader==0 || b.Contest!=null || b.Camp is not { Support:>0 } camp ||
            camp.Leader!=b.Leader || camp.Lord==b.Leader || candidate.Id==b.Leader || candidate.Disgraced ||
            HeirBids?.Any(a=>a.Force==b.Force && a.Leader==b.Leader && a.Date>Council-3)==true) return null;
        if (candidate.Id==camp.Support) return candidate.Courted ? null : HeirAction.Court;
        return Blocs.Any(x=>x.Force==b.Force && x.Camp?.Lord==camp.Lord && x.Camp.Support==candidate.Id)
            ? HeirAction.Discredit : null;
    }

    internal HeirCandidate? CampaignTarget(MarchBloc bloc,HeirTemper chief)
    {
        var camp=bloc.Camp!;
        var own=camp.Candidates.FirstOrDefault(c=>HeirOption(bloc,c)==HeirAction.Court);
        if (chief.Seat.Loyalty>0 || chief.Moral>0) return own;

        bool plot=bloc.Working(Duty.Disrupt) || bloc.Board?.Policy==Direction.Intrigue;
        bool aggressive=chief.Risk>=2;
        if (!aggressive && (own!=null || !plot)) return own;

        HeirCandidate? fallback=null;
        foreach (var c in camp.Candidates)
        {
            if (HeirOption(bloc,c)!=HeirAction.Discredit) continue;

            bool protectedByPact=false,hostile=false;
            foreach (var peer in Blocs)
            {
                if (peer.Force!=bloc.Force || peer.Camp?.Lord!=camp.Lord || peer.Camp.Support!=c.Id) continue;

                var pact=Relation(bloc.Force,bloc.Leader,peer.Leader);
                if (pact.Allied || pact.Promise!=null) protectedByPact=true;
                if (pact.Trust<=-2) hostile=true;
            }

            if (protectedByPact) continue;
            if (aggressive && hostile) return c;

            if (plot) fallback??=c;
        }

        return own ?? fallback;
    }

    internal MarchLedger Campaign(ushort leader,ushort target,HeirAction action,int skill,int bond,int roll,
        HeirTemper chief=default,HeirTemper candidate=default)
    {
        var own=Blocs.FirstOrDefault(b=>b.Leader==leader);
        if (own?.Camp is not { } camp || camp.Candidates.FirstOrDefault(c=>c.Id==target) is not { } cnd ||
            HeirOption(own,cnd)!=action) return this;

        bool court=action==HeirAction.Court;
        var rivals=Blocs.Where(b=>b.Force==own.Force && b.Leader!=leader && b.Leader!=0 &&
            b.Camp?.Lord==camp.Lord && b.Camp.Support==target).ToArray();

        // 야망이 큰 후보는 후원을 반기며, 의리와 평판이 좋은 후보에게는 모함이 잘 통하지 않는다.
        int adjustment=
            court ? 5*(candidate.Seat.Pursuit(candidate.Dream).Power-candidate.Seat.Loyalty+chief.Moral*candidate.Moral)
            : 5*(chief.Risk-candidate.Seat.Loyalty-candidate.Moral);
        int chance=Math.Clamp(adjustment+(court ? 55+10*Math.Clamp(bond,-2,2) : 40-(cnd.Courted ? 20 : 0)
            -(rivals.Any(b=>b.Working(Duty.Unity)) ? 15 : 0))+(skill-60)/2+
            (own.Power?.Support ?? 0)*5+(own.Working(court ? Duty.Negotiate : Duty.Disrupt) ? 10 : 0),10,90);
        var bid=new HeirBid(Council,own.Force,camp.Lord,leader,target,action,chance,roll);
        var next=this with { HeirBids=[..HeirBids ?? [],bid] };

        if (!court)
            foreach (var rival in rivals)
            {
                var pact=next.Relation(own.Force,leader,rival.Leader);
                next=next.RecordAccord(pact.Shift(bid.Won ? -1 : -2,AccordEvent.Disclosed)
                    with { Allied=false,Promise=null,LastTalk=Council });
            }

        if (!bid.Won) return next;

        return next with { Blocs=Blocs.Select(b=>
        {
            if (b.Force!=own.Force || b.Camp is not { } old || old.Lord!=camp.Lord) return b;
            bool lost=!court && old.Support==target;

            return b with { Camp=old with { Candidates=old.Candidates.Select(c=>c.Id==target ?
                c with { Courted=court,Disgraced=!court } : c).ToArray(),
                Support=lost ? (ushort)0 : old.Support,Declared=!lost && old.Declared } };
        }).ToArray() };
    }

    internal MarchLedger SettleClaim(ushort leader,SuccessionStand stand,Dictionary<ushort,CouncilSeat> seats)
    {
        var bloc=Blocs.FirstOrDefault(b=>b.Leader==leader);
        if (bloc?.LastChange is not { Stand:SuccessionStand.Pending } last || last.Leader!=leader ||
            stand is not (SuccessionStand.Accepted or SuccessionStand.Defiant) || Council-last.Date is <0 or >=6 ||
            !seats.TryGetValue(last.Successor,out var lord) || lord.Role!=1 || lord.Force!=bloc.Force) return this;

        var resolved=last with { Stand=stand };
        var next=this with { Blocs=Blocs.Select(b=>b==bloc ? b with { LastChange=resolved } : b).ToArray(),
            LordChanges=LordChanges?.Select(c=>c==last ? resolved : c).ToArray() };

        foreach (var other in Blocs.Where(b=>b.Force==bloc.Force && b.Leader!=0 && b!=bloc &&
                     b.LastChange is { } c && c.Former==last.Former && c.Successor==last.Successor &&
                     c.Date==last.Date && c.Support==last.Successor))
        {
            var pact=next.Relation(bloc.Force,leader,other.Leader);
            next=next.RecordAccord(stand==SuccessionStand.Accepted ? pact.Shift(1,AccordEvent.Conciliation) :
                pact.Shift(-2,AccordEvent.Dispute) with { Allied=false,Promise=null });
        }

        return next.Measure(seats);
    }
}

internal sealed partial class SoulSession
{
    internal HeirTemper SuccessionTemper(ushort id)=>new(Roster().GetValueOrDefault(id),bridge.Get(id));

    internal string InfluenceHeir(ushort lord,ushort candidate,HeirAction action)
    {
        RefreshHeirs();
        var own=Politics.Blocs.FirstOrDefault(b=>b.Leader==marchHero);
        if (own?.Camp?.Lord!=lord || Seat(marchHero)?.Force!=own.Force || Seat(candidate)?.Force!=own.Force ||
            Seat(lord) is not { Role:1 } ruler || ruler.Force!=own.Force)
            return "군주나 후보의 소속이 바뀌어 중단했습니다.";

        var next=Politics.Campaign(marchHero,candidate,action,OfficeSkill(marchHero,action==HeirAction.Court ? 3 : 0),
            PoliticalBond(candidate,marchHero),Random.Shared.Next(100),SuccessionTemper(marchHero),
            SuccessionTemper(candidate));
        if (next==Politics) return "후계 경쟁 상황이 바뀌어 중단했습니다.";

        var bid=next.HeirBids![^1];
        if (bid.Won && LordChild!=null)
            next=next.ReviewSuccession(Roster(),marchHero,LordChild,LeadershipAffinity,bridge.ExpectedHeir,bridge.Get);
        SavePolitics(next);

        return $"{bid.Result}  (성공률 {bid.Chance}%)";
    }

    internal MarchLedger ReviewRivalry(MarchLedger book)
    {
        foreach (var b in book.Blocs)
        {
            if (b.Leader==0 || b.Leader==marchHero || b.LastChange is not { Stand:SuccessionStand.Pending } last ||
                last.Successor==marchHero || last.Leader!=b.Leader || book.Council-last.Date is <0 or >=6) continue;
            bool resist=SuccessionTemper(b.Leader).Resists(b.Leader==last.Support,b.Satisfaction,
                PoliticalBond(b.Leader,last.Support)-PoliticalBond(b.Leader,last.Successor));
            book=book.SettleClaim(b.Leader,resist ? SuccessionStand.Defiant : SuccessionStand.Accepted,Roster());
        }

        if (book.Council%3!=1 || LordChild==null) return book;

        int count=book.HeirBids?.Length ?? 0;
        foreach (var force in book.Blocs.Where(b=>b.Leader!=marchHero && b.Camp is { Support:>0 })
                     .GroupBy(b=>(b.Force,b.Camp!.Lord)))
        {
            if (book.HeirBids?.Any(a=>a.Force==force.Key.Force && a.Lord==force.Key.Lord &&
                a.Leader!=marchHero && a.Date>book.Council-6)==true) continue;
            foreach (var b in force.OrderBy(b=>book.HeirBids?.Count(a=>a.Leader==b.Leader && a.Force==b.Force &&
                         a.Date>book.Council-12) ?? 0).ThenByDescending(b=>b.Weight).ThenBy(b=>b.Leader))
            {
                var chief=SuccessionTemper(b.Leader);
                var target=book.CampaignTarget(b,chief);
                if (target==null) continue;

                var action=target.Id==b.Camp!.Support ? HeirAction.Court : HeirAction.Discredit;
                book=book.Campaign(b.Leader,target.Id,action,OfficeSkill(b.Leader,action==HeirAction.Court ? 3 : 0),
                    PoliticalBond(target.Id,b.Leader),(book.Council/3*37+b.Leader*17+target.Id*13)%100,
                    chief,SuccessionTemper(target.Id));
                break;
            }
        }

        return (book.HeirBids?.Length ?? 0)==count ? book :
            book.ReviewSuccession(Roster(),marchHero,LordChild,LeadershipAffinity,bridge.ExpectedHeir,bridge.Get);
    }

    internal void AnswerClaim(ushort leader,SuccessionStand stand)
    {
        roster=null;
        SavePolitics(Politics.SettleClaim(leader,stand,Roster()));
    }
}

public sealed partial class SoulMod
{
    private bool DiscussClaim(SoulSession current,byte force,ushort hero)
    {
        var before=current.Politics;
        var bloc=before.Blocs.Where(b=>b.Force==force && b.Contest==null &&
            b.LastChange is { Stand:SuccessionStand.Pending } claim && claim.Leader==b.Leader &&
            before.Council-claim.Date is >=0 and <6 && (hero==b.Leader || hero==claim.Successor))
            .OrderByDescending(b=>b.Weight).FirstOrDefault();
        if (bloc?.LastChange is not { } last) return false;

        bool ruler=last.Successor==hero;
        string losing=OfficerName(last.Support);
        string opening=ruler
            ? $"{OfficerName(bloc.Leader)} 일파는 {losing}의 즉위를 바랐지.\n아직도 내게 승복하지 않는 모양이군." :
            $"우리가 지지한 후보는 {losing}였건만…\n{OfficerName(last.Successor)}에게 군주의 자리가 돌아갔군.";
        ulong epoch=World.SessionId;
        if (!OfficerDialogue.ShowKeep((hero,opening))) return true;

        int answer=ruler
            ? BoardAnswer("후계 문제로 반발하는 일파를 어떻게 대하시겠습니까?","화해를 청한다","복종을 명한다") :
            BoardAnswer("새 군주에게 승복하시겠습니까? 불복하면 지지파와의 연대가 깨집니다.","승복한다","불복한다");
        if (answer is not (0 or 1) || World.SessionId!=epoch || session!=current || current.LeadershipHero!=hero ||
            current.Politics!=before) return true;

        bool accept=answer==0;
        if (ruler)
        {
            int tie=current.PoliticalBond(bloc.Leader,hero);
            int resistance=current.SuccessionTemper(bloc.Leader).Risk;
            accept=answer==0 ? current.OfficeSkill(hero,3)+10*tie>=current.OfficeSkill(bloc.Leader,3)-10+5*resistance :
                tie>=1 || current.OfficeSkill(hero,1)>=current.OfficeSkill(bloc.Leader,1)+15+5*resistance;
        }

        current.AnswerClaim(bloc.Leader,accept ? SuccessionStand.Accepted : SuccessionStand.Defiant);
        if (current.Politics==before) return true;

        LogPolitics(before);
        World.Notify(accept ? "새 군주에게 승복해 계승 불만이 해소됐습니다." :
            "새 군주에게 불복했습니다. 계승 불만이 커지고 새 군주 지지파와의 관계가 악화됐습니다.");
        return true;
    }
}
