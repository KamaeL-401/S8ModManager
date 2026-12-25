using S8.Scripting;

namespace S8.Soul;

internal sealed record SecretMeeting(ushort Envoy,ushort Rival);
internal enum MeetingReply { Resist, Inform, Decline }
internal sealed record Federation(int Date,ushort Chief,ushort Deputy);

internal sealed partial record MarchLedger
{
    internal SecretMeeting? SeekMeeting(byte force,ushort hero,HashSet<ushort> present,
        Func<ushort,ushort,int> bond,Func<ushort,Profile?> read,Func<ushort,CouncilSeat?>? seat=null)
    {
        if (Council%3!=1) return null;

        var parties=Blocs.Where(b=>b.Force==force && b.Leader!=0 && b.Contest==null && b.Offer==null).ToArray();
        var own=parties.FirstOrDefault(b=>b.Leader==hero);
        if (own==null) return null;

        var rival=parties.Where(b=>b.Weight>own.Weight && !Protected(b.Leader,hero))
            .OrderByDescending(b=>b.Weight).ThenBy(b=>b.Leader).FirstOrDefault();
        if (rival==null) return null;

        bool Protected(ushort a,ushort b)
        {
            var pact=Relation(force,a,b);
            return pact.Allied || pact.Promise!=null || pact.LastTalk==Council;
        }

        foreach (var peer in parties.Where(b=>b!=own && b.Weight<rival.Weight && present.Contains(b.Leader))
                     .OrderByDescending(b=>Relation(force,hero,b.Leader).Trust).ThenBy(b=>b.Leader))
        {
            var pact=Relation(force,hero,peer.Leader);
            if (pact.Trust<0 || pact.Promise!=null || pact.LastTalk>0 && Council-pact.LastTalk<6 ||
                Protected(peer.Leader,rival.Leader) || peer.Side==rival.Side &&
                Relation(force,peer.Leader,rival.Leader).Trust>=0) continue;

            int tie=bond(hero,peer.Leader);
            var fit=Admission.Assess(peer,hero,read);
            if (tie<0 || bond(peer.Leader,hero)<0 || fit.Objection(tie)!=null ||
                pact.Trust+tie+fit.Adjustment+Math.Sign(seat?.Invoke(peer.Leader)?.Defection ?? 0)<1) continue;

            return new(peer.Leader,rival.Leader);
        }

        return null;
    }

    internal MarchLedger AnswerMeeting(byte force,ushort hero,SecretMeeting meeting,MeetingReply answer)
    {
        var friend=Relation(force,hero,meeting.Envoy);
        if (friend.LastTalk==Council) return this;
        if (answer==MeetingReply.Decline) return RecordAccord(friend with { LastTalk=Council });

        var enemy=Relation(force,hero,meeting.Rival);
        var others=Relation(force,meeting.Envoy,meeting.Rival);
        Accord Oppose(Accord pact)=>pact with { Trust=Math.Clamp(pact.Trust-1,-3,-2),
            Result=AccordEvent.Containment,LastTalk=Council };
        if (answer==MeetingReply.Inform)
            return RecordAccord(others.Shift(-2,AccordEvent.Disclosed) with { LastTalk=Council })
                .RecordAccord(friend.Shift(-2,AccordEvent.Disclosed) with { Allied=false,LastTalk=Council })
                .RecordAccord(enemy.Shift(2,AccordEvent.Disclosed) with { LastTalk=Council });

        return RecordAccord(friend.Shift(1,AccordEvent.Alliance) with { Allied=true,LastTalk=Council })
            .RecordAccord(Oppose(enemy)).RecordAccord(Oppose(others));
    }

    private static int MergeTrust(MarchBloc own,MarchBloc peer,bool federate)=>
        own.Dominant || federate && peer.Dominant ? 3 :
        !federate && peer.Weight>0 && own.Weight>=2*peer.Weight ? 1 : 2;

    internal string? MergeObstacle(MarchBloc own,MarchBloc peer,bool federate)
    {
        var pact=Relation(own.Force,own.Leader,peer.Leader);
        int needed=MergeTrust(own,peer,federate);
        if (!pact.Allied || pact.Trust<needed) return $"연대 중이며 신뢰가 {needed} 이상이어야 합니다.";
        if (peer.Union!=null || federate && own.Union!=null)
            return "기존 연합을 흡수하거나 두 연합을 겹쳐 맺을 수 없습니다.";
        if (peer.Members.Any(id=>Exiled(own.Leader,id)) || federate && own.Members.Any(id=>Exiled(peer.Leader,id)))
            return "추방 기간이 끝나지 않은 장수가 있습니다.";
        if (pact.LastTalk==Council || Treaties!.Any(t=>t.Force==own.Force && t.Promise!=null &&
            (t.Includes(peer.Leader) || federate && t.Includes(own.Leader))))
            return "이번 평정의 교섭이나 지지 약속이 끝나야 합니다.";

        return null;
    }

    internal MarchLedger Unite(byte force,ushort hero,ushort target,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,ushort,int> bond,Func<ushort,Profile?> read,out string message,bool federate=false)
    {
        message="두 일파의 수장과 소속을 다시 확인하십시오.";
        var own=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==hero);
        var peer=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==target);
        if (own==null || peer==null || own==peer || own.Contest!=null || peer.Contest!=null ||
            hero==0 || target==0 || !own.Members.Concat(peer.Members).All(id=>
                seats.TryGetValue(id,out var seat) && seat.Force==force && seat.Role is >=1 and <=7)) return this;

        if (MergeObstacle(own,peer,federate) is { } obstacle)
        {
            message=obstacle;
            return this;
        }

        var pact=Relation(force,hero,target);
        int required=!federate && peer.Weight>own.Weight ? 4 : MergeTrust(own,peer,federate);

        // 흡수되면 지휘권을 잃지만 연합에서는 적어도 부대표로 남는다.
        var chief=seats[target];
        required+=federate ? Math.Max(0,chief.Defection-1) : chief.Drive+Math.Max(0,-chief.Loyalty);
        int tie=bond(target,hero);
        int reverse=bond(hero,target);
        var fit=Admission.Assess(own,target,read);

        if (tie<0 || reverse<0 || fit.Objection(tie)!=null ||
            federate && Admission.Assess(peer,hero,read).Objection(reverse)!=null ||
            pact.Trust+tie+fit.Adjustment+(own.Working(Duty.Negotiate) ? 1 : 0)<required)
        {
            message="상대 수장이 독자적으로 일파를 이끌겠다고 합니다.";
            return RecordAccord(pact with { LastTalk=Council,Result=AccordEvent.Rejected });
        }

        if (federate)
        {
            LeaderScore Score(MarchBloc b)=>Rank(b,Issues.Skip(b.Start).Where(b.Concerns).ToArray(),Council,seats)
                .First(c=>c.Id==b.Leader).Score;
            var first=Score(own);
            var second=Score(peer);
            if (second.Total>first.Total || second.Total==first.Total && target<hero)
            {
                (own,peer)=(peer,own);
                first=second;
            }

            var advisors=new ushort[4];
            var jobs=new Assignment?[4];

            for (int i=0;i<4;i++)
            {
                var preferred=i%2==0 ? own : peer;
                var board=preferred.Board?.Seats[i] is >0 ? preferred.Board : (i%2==0 ? peer : own).Board;
                advisors[i]=board?.Seats[i] ?? 0;
                jobs[i]=board?.Jobs?[i];
            }

            var unitedBoard=new AdvisoryBoard(own.Leader,advisors,own.Board?.Policy ?? Direction.Free,jobs);
            var politics=own.BoardState(Council);
            var vacant=advisors.Select((id,i)=>
                id!=0 ? 0 : politics.Vacant[i]==0 ? Council : politics.Vacant[i]).ToArray();
            own=own with { Board=unitedBoard,Election=first,Union=new(Council,own.Leader,peer.Leader),
                Internal=politics with { Vacant=vacant },Activity=null };
        }

        // 합류 전의 반대표가 합류 직후 이탈 사유로 계산되지 않게 한다.
        var reset=ResetAt==null ? new Dictionary<ushort,int>() : new(ResetAt);
        var state=own.BoardState(Council);
        var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);

        foreach (ushort id in peer.Members)
        {
            reset[id]=Issues.Length;
            opinions[id]=new(federate ? peer.Regard(id) : 0,Council,0,BoardCause.Joined);
        }

        var united=own with { Members=[..own.Members,..peer.Members],Internal=state with { Opinions=opinions } };
        message=federate ? $"두 일파가 {united.Members.Length}명의 연합을 결성했습니다." :
            $"상대 일파를 흡수했습니다. 합류 {peer.Members.Length}명, 총 {united.Members.Length}명.";
        return (this with { Blocs=Blocs.Where(b=>b!=peer).Select(b=>b.Leader==own.Leader ? united : b).ToArray(),
            ResetAt=reset }).Measure(seats).PruneAccords();
    }
}

internal sealed partial class SoulSession
{
    internal void SettleMeeting(byte force,SecretMeeting meeting,MeetingReply reply) =>
        SavePolitics(Politics.AnswerMeeting(force,marchHero,meeting,reply));

    internal void ReportInvitation(byte force,ushort chief,ushort envoy)
    {
        var pact=Politics.Relation(force,chief,envoy);
        SavePolitics(Politics.RecordAccord(pact.Shift(-1,AccordEvent.Disclosed) with { LastTalk=Politics.Council }));
    }
}

public sealed partial class SoulMod
{
    private bool DiscussMeeting(SoulSession current,byte force,ushort hero,HashSet<ushort> present)
    {
        var before=current.Politics;
        var meeting=before.SeekMeeting(force,hero,present,current.PoliticalBond,current.CouncilBridge.Get,current.Seat);
        if (meeting==null) return false;

        ushort envoy=meeting.Envoy;
        string rival=OfficerName(meeting.Rival);
        bool up=ExchangeCommand.Speech(envoy,hero)==SpeechLevel.Up;
        if (!OfficerDialogue.ShowKeep((envoy,up ? "잠시 귀를 빌려 주십시오.\n남들이 들을까 두렵습니다." :
                "잠시 이리 오시오.\n남들 귀에 들어가선 안 될 말이오."),
            (envoy,up ? $"{rival} 일파의 기세가 대단합니다.\n이러다간 저희가 입도 떼지 못하겠습니다." :
                $"{rival} 일파가 갈수록 힘을 얻고 있소.\n머잖아 우리 말은 들으려 하지도 않을 게요."),
            (hero,"그래서 나를 따로 부른 것이오?"),
            (envoy,up ? "저희와 손을 잡아 주십시오.\n함께 나서면 저들도 함부로 못할 겁니다." :
                "우리 두 일파가 함께 나섭시다.\n저들도 우리 말을 귀담아듣게 될 것이오."))) return true;

        var own=before.Blocs.First(b=>b.Leader==hero);
        var peer=before.Blocs.First(b=>b.Leader==envoy);
        bool canUnite=before.MergeObstacle(own,peer,false)==null;

        int choice=canUnite
            ? BoardAnswer($"「밀담」 {rival} 일파를 견제하시겠습니까?","함께 견제한다","통합을 제안한다","다른 대응")
            : BoardAnswer($"「밀담」 {rival} 일파를 견제하시겠습니까?","함께 견제한다","상대에게 알린다",
                "관여하지 않는다") switch
                { 0=>0,1=>2,_=>-1 };

        string result;
        bool federate=false;
        if (choice==1)
        {
            if (before.MergeObstacle(own,peer,true)==null)
            {
                int form=BoardAnswer("흡수하면 내가 수장을 맡고, 연합하면 두 수장 중 대표를 선출합니다.","흡수한다",
                    "연합을 결성한다","사양한다");
                federate=form==1;
                if (form is not (0 or 1)) choice=-1;
            }
            else if (BoardAnswer("내가 수장을 맡고 상대 일파를 흡수합니다.","흡수한다","사양한다")!=0) choice=-1;
        }

        if (choice==1)
        {
            result=current.Negotiate(force,envoy,federate ? Embassy.Federate : Embassy.Unite,OfficerName);
        }
        else
        {
            if (choice==2)
                choice=BoardAnswer($"{rival} 일파에 밀담을 알리시겠습니까?","알린다","관여하지 않는다")==0 ? 2 : -1;
            var reply=choice switch { 0=>MeetingReply.Resist,2=>MeetingReply.Inform,_=>MeetingReply.Decline };
            current.SettleMeeting(force,meeting,reply);

            result=reply switch
            {
                MeetingReply.Resist=>$"두 일파가 연대하여 {rival} 일파를 견제하기로 했다.",
                MeetingReply.Inform=>$"{rival} 일파에 밀서를 보내 오늘의 일을 알렸다.",
                _=>"어느 편에도 서지 않기로 했다."
            };
        }

        LogPolitics(before);
        File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
            $"밀담 / 수장 {OfficerName(hero)} / 제안 {OfficerName(envoy)} / 견제 대상 {rival} / {result}\n");

        string closing=choice switch
        {
            0=>"좋소. 다음 평정에선 우리 둘이\n한목소리를 냅시다.",
            1 when federate && current.Politics.Blocs.Length<before.Blocs.Length=>result,
            1 when !current.Politics.Blocs.Any(b=>b.Leader==envoy)=>
                "이제 우리는 한 일파요.\n그대의 동료들도 내 식구처럼 맞으리다.",
            1=>"아직 한 깃발 아래 모일 때는 아닌가 보오.",
            2=>$"오늘 들은 이야기를 몰래 적어\n{rival} 공에게 보내야겠군.",
            _=>"그대의 뜻은 알겠소.\n허나 나는 이 일에서 빠지리다."
        };

        OfficerDialogue.Show((hero,closing));
        return true;
    }
}
