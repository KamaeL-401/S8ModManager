namespace S8.Soul;

internal enum Embassy : byte { Alliance, Leave, Conciliate, March, Levy, Develop, Intrigue, Renounce, Unite, Leak,
    Divide, Bribe, Federate }
internal enum AccordEvent : byte { Neutral, Agreement, Dispute, Alliance, Leave, Rejected, Conciliation, Promise, Kept,
    Broken, Expired, Poached, Containment, Disclosed, Thaw }

internal sealed record Accord(byte Force,ushort A,ushort B,int Trust=0,bool Allied=false,
    Embassy? Promise=null,int LastTalk=0,AccordEvent Result=AccordEvent.Neutral)
{
    public int QuietSince { get; init; }
    internal bool Includes(ushort id) => A==id || B==id;
    internal bool Valid(int now) => A>0 && A<B && Trust is >=-3 and <=3 && LastTalk>=0 && LastTalk<=now &&
        QuietSince>=0 && QuietSince<=now && Enum.IsDefined(Result) &&
        (Promise==null || Promise is >=Embassy.March and <=Embassy.Intrigue);

    internal bool Matches(CouncilKind kind) => Promise switch
    {
        Embassy.March => kind==CouncilKind.March,
        Embassy.Levy => kind==CouncilKind.Conscription,
        Embassy.Develop => kind==CouncilKind.Technology,
        Embassy.Intrigue => kind>=CouncilKind.Discord,
        _ => false
    };

    internal Accord Shift(int amount,AccordEvent result)
    {
        int trust=Math.Clamp(Trust+amount,-3,3);
        return this with { Trust=trust,Allied=Allied && trust>-2,Result=result,QuietSince=0 };
    }
}

internal sealed partial record MarchLedger
{
    internal Accord Relation(byte force,ushort a,ushort b) =>
        Treaties?.FirstOrDefault(t=>t.Force==force && t.Includes(a) && t.Includes(b))
        ?? new(force,Math.Min(a,b),Math.Max(a,b));

    internal MarchLedger RecordAccord(Accord pact) => this with
    {
        Treaties=[.. (Treaties ?? []).Where(t=>t.A!=pact.A || t.B!=pact.B || t.Force!=pact.Force),
            pact is { Trust:<0,QuietSince:0 } ? pact with { QuietSince=Council } : pact]
    };

    internal MarchLedger PruneAccords()
    {
        if (Treaties is not { Length:>0 }) return this;

        var leaders=Blocs.Select(b=>(b.Force,b.Leader)).ToHashSet();
        var kept=Treaties.Where(t=>leaders.Contains((t.Force,t.A)) && leaders.Contains((t.Force,t.B))).ToArray();
        return kept.Length==Treaties.Length ? this : this with { Treaties=kept };
    }

    internal MarchLedger Talk(byte force,ushort actor,ushort target,Embassy action,int bond,out string message,
        CouncilSeat recipient=default)
    {
        message="수장 경합이 끝나야 교섭할 수 있습니다.";
        var own=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==actor);
        var peer=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==target);
        if (action>=Embassy.Unite || actor==0 || target==0 || actor==target || own==null || peer==null ||
            own.Contest!=null || peer.Contest!=null) return this;

        var pact=Relation(force,actor,target);
        if (action==Embassy.Renounce && pact.Promise!=null || action==Embassy.Leave && pact.Allied)
        {
            bool broken=pact.Promise!=null;
            message=broken ? "지지 약속을 깨뜨려 신뢰가 크게 떨어졌습니다." : "연대를 해소했습니다.";
            return RecordAccord(pact.Shift(broken ? -2 : -1,broken ? AccordEvent.Broken : AccordEvent.Leave)
                with { Allied=false,Promise=null,LastTalk=Council });
        }

        message="이 일파와는 다음 정기평정에 다시 교섭할 수 있습니다.";
        if (pact.LastTalk==Council || pact.Promise!=null || action is Embassy.Leave or Embassy.Renounce ||
            action==Embassy.Alliance && pact.Allied) return this;

        int goodwill=pact.Trust+Math.Clamp(bond,-1,1)+(own.Working(Duty.Negotiate) ? 1 : 0);
        pact=pact with { LastTalk=Council };
        if (action==Embassy.Conciliate)
        {
            if (pact.Trust>=1)
            {
                message="이미 우호적인 관계입니다.";
                return this;
            }

            message="서로의 오해를 풀어 관계가 개선됐습니다.";
            return RecordAccord(pact.Shift(1,AccordEvent.Conciliation));
        }

        bool alliance=action==Embassy.Alliance;
        bool conflict=action==Embassy.March && peer.Board?.Policy==Direction.Guard;
        goodwill-=Math.Sign(recipient.Defection);
        if (goodwill+(pact.Allied ? 1 : 0)<(alliance || conflict ? 2 : 1))
        {
            message="상대 일파가 제안을 거절했습니다.";
            return RecordAccord(pact with { Result=AccordEvent.Rejected });
        }

        message=alliance ? "두 일파가 연대를 맺었습니다."
            : "다음 정기평정 전까지 해당 안건을 함께 지지하기로 했습니다.";
        return RecordAccord(alliance ? pact with { Allied=true,Result=AccordEvent.Alliance } :
            pact with { Promise=action,Result=AccordEvent.Promise });
    }

    internal int Mandate(MarchBloc? bloc,CouncilKind kind,ushort proposer,CouncilSeat voter=default)
    {
        if (bloc==null) return 0;

        int weight=bloc.OrderBias(kind);
        if (bloc.Power is { } power)
        {
            if (proposer==bloc.Leader) weight+=power.Support;
            if (proposer==power.Lord && power.Stage==PowerStage.Refused) weight--;
        }

        if (bloc.Union is { } union && union.Deputy==proposer && bloc.Regard(proposer)>-2) weight++;
        if (Treaties is not { Length:>0 }) return weight;
        if (Treaties.Any(t=>t.Force==bloc.Force && t.Includes(bloc.Leader) && t.Matches(kind)))
            return weight+1-Math.Sign(voter.Defection);
        if (proposer==bloc.Leader) return weight;

        var pact=Treaties.FirstOrDefault(t=>t.Force==bloc.Force && t.Includes(bloc.Leader) && t.Includes(proposer));
        return weight+(pact switch { { Allied:true }=>1, { Trust:<=-2 }=>-1, _=>0 });
    }

    internal MarchLedger HonorPromises(MarchIssue issue)
    {
        if (issue.Proceeded==null || Treaties is not { Length:>0 }) return this;

        var next=this;
        foreach (var t in Treaties)
        {
            if (issue.Force!=t.Force || !t.Matches(issue.Kind)) continue;

            int Vote(ushort leader)
            {
                var side=Blocs.First(b=>b.Force==t.Force && b.Leader==leader);
                return Math.Sign(issue.Votes.Where(v=>side.Members.Contains(v.Officer) &&
                    v.First!=MarchReason.Approval).Sum(v=>v.Side));
            }

            int a=Vote(t.A), b=Vote(t.B);
            if (a==0 || b==0) continue;

            bool kept=a>0 && b>0;
            next=next.RecordAccord(t.Shift(kept ? 1 : -2,kept ? AccordEvent.Kept : AccordEvent.Broken)
                with { Promise=null, Allied=kept && t.Allied });
        }

        return next;
    }

    internal MarchLedger ReviewAccords(ushort hero,Func<ushort,ushort,int> bond,Dictionary<ushort,CouncilSeat> seats)
    {
        var next=PruneAccords();
        foreach (var force in Blocs.Where(b=>b.Leader!=0).GroupBy(b=>b.Force))
        {
            var recent=Issues.Select((issue,index)=>(issue,index))
                .Where(row=>row.issue.Force==force.Key && row.issue.Council>=Council-3 &&
                row.issue.Council<Council && row.issue.Proceeded!=null).ToArray();
            var leaders=force.OrderBy(b=>b.Leader).ToArray();

            foreach (var left in leaders)
            foreach (var right in leaders)
            {
                if (left.Leader>=right.Leader) continue;

                var old=Relation(force.Key,left.Leader,right.Leader);
                var t=old;
                if (t.Promise!=null) t=t with { Promise=null,Result=AccordEvent.Expired };
                int common=0;

                foreach (var (issue,index) in recent)
                {
                    if (index<left.Start || index<right.Start) continue;
                    int Side(MarchBloc b)=>Math.Sign(issue.Votes.Where(v=>b.Members.Contains(v.Officer) &&
                        v.First!=MarchReason.Approval).Sum(v=>v.Side));
                    common+=Side(left)*Side(right);
                }

                if (common!=0) t=t.Shift(Math.Sign(common),common>0 ? AccordEvent.Agreement : AccordEvent.Dispute);
                if (t.Trust<0 && !t.Allied && t.Promise==null)
                {
                    if (t.QuietSince==0) t=t with { QuietSince=Council };
                    else if (Council-t.QuietSince>=12)
                        t=t.Shift(1,AccordEvent.Thaw) with { QuietSince=t.Trust<-1 ? Council : 0 };
                }

                if (!t.Includes(hero) && left.Contest==null && right.Contest==null && common!=0)
                {
                    // 연대에는 두 수장의 동의가 필요하고, 해소는 한쪽만 원해도 가능하다.
                    int reluctance=Math.Sign(Math.Max(seats.GetValueOrDefault(left.Leader).Defection,
                        seats.GetValueOrDefault(right.Leader).Defection));
                    if (t.Allied && common<0 && t.Trust<=0 && reluctance>0)
                        t=t with { Allied=false,Result=AccordEvent.Leave,LastTalk=Council };
                    else if (!t.Allied && t.Trust>=1 && common>0 && bond(left.Leader,right.Leader)>=0)
                    {
                        bool rival=leaders.Any(b=>
                            b.Weight>Math.Max(left.Weight,right.Weight) && b.Side!=left.Side && left.Side==right.Side);
                        int willingness=t.Trust-reluctance;
                        if (willingness>=2 || rival && willingness>=1)
                            t=t with { Allied=true,Result=AccordEvent.Alliance,LastTalk=Council };
                        else if (willingness>=1 && left.Board?.Policy is { } policy && policy==right.Board?.Policy)
                        {
                            Embassy? topic=policy switch
                            {
                                Direction.Advance => Embassy.March, Direction.Guard => Embassy.Levy,
                                Direction.Develop => Embassy.Develop, Direction.Intrigue => Embassy.Intrigue,_=>null
                            };

                            if (topic!=null) t=t with { Promise=topic,Result=AccordEvent.Promise,LastTalk=Council };
                        }
                    }
                }

                if (old!=t) next=next.RecordAccord(t);
            }
        }

        return next;
    }
}

internal sealed partial class SoulSession
{
    internal string Negotiate(byte force,ushort target,Embassy action,Func<ushort,string> officerName)
    {
        if (action is >=Embassy.Leak and <=Embassy.Bribe)
        {
            var changed=Politics.Operate(force,marchHero,target,action,OfficeSkill,Random.Shared.Next(100));
            if (changed==Politics) return "지금은 공작을 실행할 수 없습니다.";

            SavePolitics(changed);
            var op=changed.Operations![^1];
            if (!op.Success)
                return (op.Traced ? "상대가 공작을 차단하고 배후를 알아냈습니다." : "공작이 발각됐습니다.")+
                $" 일파 간 신뢰 {changed.Relation(force,marchHero,target).Trust}";

            string notice=op.Detected ? "\n흔적이 발각돼 일파 간 신뢰가 1 하락했습니다." : "";
            var peer=changed.Blocs.First(b=>b.Force==force && b.Leader==target);
            if (action==Embassy.Leak)
            {
                string work=peer.Board?.Seats[0] is null or 0 ? "공석" :
                    FactionScreen.Tasks[(int)(peer.Board.Jobs?[0]?.Work ?? Duty.Auto)].Name;
                return $"정책  {FactionScreen.OrderName(peer.Board?.Policy ?? Direction.Free,Duty.Auto,-1)}\n책사  {work}"+notice;
            }

            var name=officerName(op.Member);
            return $"{name}의 일파 신뢰가 {op.Before}에서 {op.After}로 떨어졌습니다."+notice;
        }

        bool merging=action is Embassy.Unite or Embassy.Federate;
        if (merging) roster=null;
        string message;
        var next=merging
            ? Politics.Unite(force,marchHero,target,Roster(),PoliticalBond,bridge.Get,out message,
                action==Embassy.Federate)
            : Politics.Talk(force,marchHero,target,action,PoliticalBond(target,marchHero),out message,
                Seat(target).GetValueOrDefault());

        if (action==Embassy.Federate && next.Blocs.Length<Politics.Blocs.Length)
        {
            var union=next.Blocs.First(b=>b.Members.Contains(marchHero)).Union!;
            message+=$"\n대표  {officerName(union.Chief)}    부대표  {officerName(union.Deputy)}";
        }

        SavePolitics(next);
        return message;
    }
}

