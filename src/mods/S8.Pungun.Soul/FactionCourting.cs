using S8.Scripting;

namespace S8.Soul;

internal sealed partial record MarchLedger
{
    // 정기평정마다 세력별로 한 수장씩 차례를 돌린다. 주인공의 응답은 평정 대화에서만 받는다.
    internal MarchLedger RunFactionPolitics(MarchLedger prior,ushort hero,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,ushort,int> bond,Func<ushort,int,int> skill,Func<ushort,Profile?>? profile=null)
    {
        if (prior.Council==Council) return this;

        var next=ReviewAccords(hero,bond,seats);
        foreach (var force in Blocs.Where(b=>b.Leader!=hero && b.Leader!=0 && b.Contest==null)
                     .GroupBy(b=>b.Force))
        {
            // 전체 순번과 소규모 일파 순번을 번갈아 진행한다. 일파 수가 짝수여도 매번 같은 수장이 빠지지 않는다.
            var leaders=force.OrderBy(b=>b.Leader).ToArray();
            int turn=(Council-1)/3;
            if (leaders.Any(b=>b.Dominant) && leaders.Any(b=>!b.Dominant))
            {
                if (turn%2==1) leaders=leaders.Where(b=>!b.Dominant).ToArray();
                turn/=2;
            }

            var target=leaders[turn%leaders.Length];
            ushort leader=target.Leader;
            var picks=new List<(ushort Id,int Score,Admission Review)>();

            foreach (var (id,post) in seats)
            {
                if (post.Force!=force.Key || post.Role is <1 or >7 || id==hero || !next.CanInvite(leader,id)) continue;

                var origin=next.Blocs.FirstOrDefault(b=>b.Members.Contains(id));
                var relation=origin==null ? null : next.Relation(force.Key,leader,origin.Leader);
                if (relation?.Allied==true || relation?.Promise!=null) continue;

                int loyalty=origin?.Regard(id) ?? 0;
                int tie=bond(id,leader);
                if (tie<0 || tie==0 && loyalty>-2 && (origin!=null || skill(id,2)<80)) continue;

                var review=Admission.Assess(target,id,profile);
                if (review.Objection(tie)!=null) continue;

                int score=15*(review.Adjustment-(origin==null ? review.Independence : 0))+(relation?.Trust<0 ? 15
                    : 0)+30*(tie-loyalty)+Math.Max(skill(id,0),skill(id,2));
                picks.Add((id,score,review));
            }

            var pick=picks.OrderByDescending(p=>p.Score).ThenBy(p=>p.Id).FirstOrDefault();
            if (pick.Id!=0)
                next=next.MoveMember(force.Key,leader,pick.Id,leader,seats,bond,0,skill(leader,2),out _,pick.Review);
        }

        var updated=next.Blocs.Select(b=>
        {
            if (b.Leader==0 || b.Contest!=null && !(b.Leader==hero && b.Contest.Revolt)) return b;

            b=AdvisoryBoard.Reconcile(b);
            var state=b.BoardState(Council);
            var opinions=new Dictionary<ushort,BoardOpinion>();
            foreach (var (member,opinion) in state.Opinions)
                if (opinion.Age(Council) is { } aged) opinions[member]=aged;

            var current=b with { Internal=state with { Opinions=opinions } };
            if (b.Leader!=hero)
            {
                var ties=next.Treaties?.Where(t=>t.Force==b.Force && t.Includes(b.Leader)).ToArray() ?? [];
                current=current.Govern(Council,profile?.Invoke(b.Leader) ?? default,skill,seats.ContainsKey,
                    ties.Any(t=>t.Allied),ties.Any(t=>t.Trust<0),seats.GetValueOrDefault(b.Leader));
                opinions=current.Internal!.Opinions;
            }

            if (current.Board is { Jobs: { } jobs } board)
            {
                if (b.Leader==hero)
                    current=current with { Board=board with { Jobs=jobs.Select((job,i)=>job==null ? null :
                        job with { Skill=skill(board.Seats[i],i),Restored=0 }).ToArray() } };

                if (current.Working(Duty.Reconcile))
                {
                    ushort unhappy=opinions.Where(p=>p.Value.Trust<0 && p.Key!=board.Seats[2])
                        .OrderBy(p=>p.Value.Trust).ThenBy(p=>p.Key).Select(p=>p.Key).FirstOrDefault();
                    if (unhappy!=0) opinions[unhappy]=opinions[unhappy] with { Trust=opinions[unhappy].Trust+1 };
                    current.Board!.Jobs![2]=current.Board.Jobs[2]! with { Restored=unhappy };
                }
            }

            if (b.Leader==hero)
            {
                var vacant=state.Vacant.ToArray();
                for (int slot=0;slot<4;slot++)
                    if ((b.Board?.Seats[slot] ?? 0)==0 && vacant[slot]==0) vacant[slot]=Council;
                current=current with { Internal=current.Internal! with { Vacant=vacant } };
            }

            return current;
        }).ToArray();
        next=(next with { Blocs=updated, Operations=next.Operations?.Where(o=>o.Date>Council-12).ToArray() })
            .Measure(seats);
        next=next.ReviewInsiders(hero,seats,bond,profile);

        foreach (var actor in next.Blocs.Where(b=>b.Leader!=0 && b.Leader!=hero && b.Contest==null &&
                     (b.Board?.Policy==Direction.Intrigue || b.Working(Duty.Disrupt))))
        {
            var peer=next.Blocs.Where(b=>
                b.Force==actor.Force && b.Leader!=0 && b.Leader!=actor.Leader && b.Contest==null)
                .Where(b=>next.Relation(actor.Force,actor.Leader,b.Leader) is { Trust:<=-2, Allied:false,
                    Promise:null })
                .OrderByDescending(b=>b.Weight).ThenBy(b=>b.Leader).FirstOrDefault();
            if (peer==null) continue;

            int seed=Council/3+actor.Leader*31+peer.Leader*17;
            if (seed%3*2+seed%6/3>=2+seats.GetValueOrDefault(actor.Leader).Drive) continue;

            var action=peer.AgentTarget(Embassy.Bribe)!=0 && seed%2==0 ? Embassy.Bribe : Embassy.Divide;
            next=next.Operate(actor.Force,actor.Leader,peer.Leader,action,skill,(seed*37)%100);
        }

        return next;
    }

    internal (ushort Id,int Slot,bool Request) BoardSpeaker(ushort hero,HashSet<ushort> present,
        Func<ushort,int,int> skill)
    {
        var bloc=Blocs.FirstOrDefault(b=>b.Leader==hero);
        if (bloc?.Internal is not { } state) return default;

        foreach (var (id,opinion) in state.Opinions.OrderBy(p=>p.Value.Trust).ThenBy(p=>p.Key))
            if (present.Contains(id) && opinion.Trust<=-2 && opinion.Cause is BoardCause.Dismissed
                or BoardCause.PassedOver or BoardCause.Outsider)
                return (id,opinion.Slot,false);
        bool recommend=bloc.Working(Duty.Recommend) && present.Contains(bloc.Board!.Seats[2]);

        for (int slot=0;slot<4;slot++)
        {
            if (state.Vacant[slot]==0 || Council-state.Vacant[slot]<(recommend ? 3 : 6) ||
                (bloc.Board?.Seats[slot] ?? 0)!=0) continue;
            var candidate=bloc.Members.Where(id=>id!=hero && present.Contains(id) &&
                bloc.Board?.Seats.Contains(id)!=true &&
                (!state.Opinions.TryGetValue(id,out var view) || view.Cause==BoardCause.Decision && view.Trust>=0) &&
                skill(id,slot)>=(recommend ? 70 : 75))
                .OrderByDescending(id=>skill(id,slot)).ThenBy(id=>id).FirstOrDefault();
            if (candidate!=0) return (candidate,slot,true);
        }

        return default;
    }
}

public sealed partial class SoulMod
{
    private bool DiscussBoard(SoulSession current,byte force,ushort hero,HashSet<ushort> present)
    {
        var before=current.Politics;
        var own=before.Blocs.FirstOrDefault(b=>b.Members.Contains(hero));
        if (own?.Leader==hero)
        {
            var (id,slot,request)=before.BoardSpeaker(hero,present,current.OfficeSkill);
            if (id==0) return false;

            string office=FactionScreen.Offices[slot];
            bool polite=ExchangeCommand.Speech(id,hero)==SpeechLevel.Up;
            string line=request ? (polite ? $"아직 {office} 자리가 비어 있습니다.\n제가 그 소임을 맡아도 되겠습니까?" :
                $"{office} 자리가 오래 비었소.\n내게 맡겨 보는 건 어떻소?") :
                (polite ? $"지난 {office} 인사를 납득하기 어렵습니다.\n제게도 해명해 주시겠습니까?" :
                $"지난 {office} 인사는 도무지 납득이 가지 않소.\n무슨 까닭이었는지 듣고 싶소.");
            if (request && own.Working(Duty.Recommend) && present.Contains(own.Board!.Seats[2]))
            {
                if (!OfficerDialogue.ShowKeep((own.Board.Seats[2],
                    $"비어 있는 {office} 자리에 {OfficerName(id)} 장수를 천거합니다."),(id,line))) return true;
            }
            else if (!OfficerDialogue.ShowKeep((id,line))) return true;

            int choice=BoardAnswer(request ? $"{office} 자리를 맡기시겠습니까?"
                : "인사에 대한 항의에 어떻게 답하시겠습니까?",
                request ? "임명한다" : "설전한다",request ? "사양한다" : "일축한다");
            if (choice<0) return true;

            if (request && choice==0)
            {
                if (!current.AssignAdvisor(slot,id)) return true;
                OfficerDialogue.Show((id,
                    polite ? "기대에 어긋나지 않도록 힘쓰겠습니다." : "좋소. 내 소임을 다하겠소."));
            }
            else
            {
                var result=choice==0 ? current.CouncilBridge.DebateCommand(hero,id) : MarchDebate.None;
                if (result is MarchDebate.Unavailable or MarchDebate.Draw) return true;

                bool resolved=result==MarchDebate.Won;
                current.AnswerBoard(id,slot,resolved);
                OfficerDialogue.Show((id,
                    resolved ? (polite ? "그런 뜻이셨군요. 이만 물러가겠습니다." : "그런 사정이라면 납득하겠소.") :
                    (polite ? "알겠습니다. 앞으로 제 거취를 생각해 보겠습니다."
                        : "그렇다면 나도 내 길을 생각해 보겠소.")));
            }

            LogPolitics(before);
            return true;
        }

        if (own?.Offer!=null || own?.Contest!=null) return false;

        var inviting=before.Blocs.Where(b=>b.Force==force && b.Leader!=0 && b.Contest==null &&
            present.Contains(b.Leader) && b!=own && (before.Council/3+b.Leader)%3==0 &&
            (own==null || before.Relation(force,own.Leader,b.Leader) is { Allied:false,Promise:null }))
            .Select(b=>(b.Leader,Tie:current.PoliticalBond(hero,b.Leader),
                Review:Admission.Assess(b,hero,current.CouncilBridge.Get)))
            .Where(p=>p.Tie>=0 && current.PoliticalBond(p.Leader,hero)>=0 && p.Review.Objection(p.Tie)==null)
            .OrderByDescending(p=>p.Tie+p.Review.Adjustment).ThenBy(p=>p.Leader).FirstOrDefault();
        if (inviting.Leader==0) return false;

        ushort leader=inviting.Leader;
        bool up=ExchangeCommand.Speech(leader,hero)==SpeechLevel.Up;
        string proposal=own==null
            ? up ? "저희와 뜻을 함께해 주시겠습니까?\n평정에서 큰 힘이 될 것입니다." :
                "그대와 함께라면 더 큰일을 이룰 수 있겠소.\n우리와 뜻을 함께하지 않겠소?"
            : up ? $"{OfficerName(own.Leader)} 공께는 비밀로 해 주십시오.\n저희 일파로 옮기실 생각은 없으십니까?" :
                $"그대가 {OfficerName(own.Leader)} 공 곁에만 있기엔 아깝소.\n이제 우리와 뜻을 함께하지 않겠소?";
        if (!OfficerDialogue.ShowKeep((leader,proposal))) return true;

        string warning=own==null ? "" : own.Members.Length==2 ? "기존 일파 해산 후 " : "탈퇴 후 ";
        int answer=BoardAnswer($"{warning}「{OfficerName(leader)} 일파」에 가입합니까?","가입한다","거절한다",
            own==null ? null : "수장에게 알린다");
        if (answer==0)
        {
            current.ChangeMembership(force,hero,leader,0);
            LogPolitics(before);
            bool joined=current.Politics.Blocs.Any(b=>b.Leader==leader && b.Members.Contains(hero));
            OfficerDialogue.Show((leader,
                joined ? (up ? "뜻을 모아 주셔서 감사합니다." : "이제 그대와 한뜻이니 든든하오.") :
                (up ? "지금은 때가 아닌 듯합니다." : "다음 기회를 기다립시다.")));
        }
        else if (answer==2 && own!=null)
        {
            current.ReportInvitation(force,own.Leader,leader);
            LogPolitics(before);
            OfficerDialogue.Show((hero,$"{OfficerName(own.Leader)} 공에게 서신을 보내\n오늘의 일을 알려야겠군."));
        }
        else OfficerDialogue.Show((leader,up ? "뜻을 존중하겠습니다." : "아쉽지만 그대의 뜻을 존중하겠소."));

        File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
            $"영입 밀담 / 제안 {OfficerName(leader)} / 대상 {OfficerName(hero)} / " +
            (answer==2 ? "수장에게 알림" : answer!=0 ? "거절" :
                current.Politics.Blocs.Any(b=>b.Leader==leader && b.Members.Contains(hero)) ? "가입"
                : "가입 불발")+"\n");
        return true;
    }

    private static int BoardAnswer(string question,string first,string second,string? third=null)
    {
        try
        {
            return third==null ? TalkChoice.Ask(question,first,second) : TalkChoice.Ask(question,first,second,third);
        }
        catch (EngineCallException error) when (error.Status==ConnectionStatus.InvalidApi) { return -1; }
    }
}
