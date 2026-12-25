using S8.Scripting;

namespace S8.Soul;

internal enum JointAction : byte { Adopt, Hold, Reject, Debate, Support, Oppose, Mediate, Observe, Present }

internal sealed record JointMotion(ushort Hero, MarchDemand Demand, ushort Focus, ushort[] Leaders, JointAction Action)
{
    internal string Label => Demand switch
    {
        MarchDemand.Advance => "진출 준비", MarchDemand.Guard => "수비 강화",
        MarchDemand.BackProposer => "장수 지지", _ => "장수 견제"
    };

    // 장부의 양수 방향은 진출·지지다. 수비·견제를 채택하면 음수 방향이 된다.
    internal bool? Accepted(bool? positive) => positive == null ? null :
        positive == (Demand is MarchDemand.Advance or MarchDemand.BackProposer);
}

internal sealed record JointCouncil(MarchBloc[] Allies, MarchBloc[] Rivals)
{
    internal MarchBloc Lead => Allies[0];
    internal Accord[] Treaties { get; init; } = [];
    internal Dictionary<ushort,int> Abstaining { get; init; } = [];
    internal ushort Mediator { get; init; }
    internal ushort AllyEnvoy { get; init; }
    internal ushort RivalEnvoy { get; init; }

    internal JointCouncil Negotiate(CouncilAdvisors[] boards, HashSet<ushort> present, ushort hero, ushort governor)
    {
        // 같은 뜻의 두 파벌 이상이 모였을 때만 한쪽당 대표 교섭자 한 명을 세운다.
        ushort Envoy(MarchBloc[] side) => side.Length < 2 ? (ushort)0 : boards
            .Where(b => side.Contains(b.Bloc) && b.Skills[3] >= (b.Bloc.Working(Duty.Negotiate) ? 70 : 80) &&
                present.Contains(b.Seats[3]) &&
                !Abstaining.ContainsKey(b.Seats[3]) && b.Seats[3] != hero && b.Seats[3] != governor &&
                b.Bloc.Regard(b.Seats[3]) > -2)
            .OrderByDescending(b => b.Skills[3]).ThenBy(b => b.Seats[3])
            .Select(b => b.Seats[3]).FirstOrDefault();
        return this with { AllyEnvoy = Envoy(Allies), RivalEnvoy = Envoy(Rivals) };
    }

    internal static JointCouncil? Select(MarchLedger book, byte force, byte city, ushort hero, HashSet<ushort> present,
        Func<ushort,Profile?>? profile=null, ushort governor=0)
    {
        var abstaining=new Dictionary<ushort,int>();
        if (profile!=null)
            foreach (var bloc in book.Blocs.Where(b=>b.Force==force))
                foreach (var id in bloc.Members)
                    if (id!=hero && profile(id)?.Dream==10)
                        abstaining[id]=book.Posts?.GetValueOrDefault(id).Weight ?? 1;
        var local = book.Blocs.Where(b =>
            b.Force == force && b.Leader != 0 && present.Contains(b.Leader) && !abstaining.ContainsKey(b.Leader) &&
            (b.Demand is MarchDemand.Advance or MarchDemand.Guard ? b.Focus == city : present.Contains(b.Focus)))
            .OrderByDescending(b => b.Leader == hero).ThenByDescending(b => b.Weight).ThenBy(b => b.Leader);
        var last = book.Issues.LastOrDefault(i => i.Force == force && i.Motion != null)?.Motion;
        var topics = local.GroupBy(b =>
            (b.Focus, Personal: b.Demand is MarchDemand.BackProposer or MarchDemand.OpposeProposer))
            .OrderBy(g => last != null && g.Any(b => last.Leaders.Contains(b.Leader)))
            .ThenByDescending(g => g.Any(b => b.Leader == hero))
            .ThenByDescending(g => g.Count()).ThenByDescending(g => g.Sum(b => b.Weight)).ToArray();
        if (topics.Length == 0) return null;

        var topic = topics[0];
        var sides = topic.GroupBy(b => b.Side)
            .OrderByDescending(g => g.Any(b => b.Leader == hero))
            .ThenByDescending(g => g.Sum(b => b.Weight)).ThenByDescending(g => g.Count()).ToArray();
        ushort mediator=0;
        if (sides.Length==2 && profile!=null)
        {
            var occupied=book.Blocs.SelectMany(b=>b.Members).ToHashSet();
            mediator=present.Where(id=>id!=hero && id!=governor && !occupied.Contains(id) &&
                    (!topic.Key.Personal || id!=topic.Key.Focus))
                .Select(id=>(Id:id,Dream:profile(id)?.Dream)).Where(p=>p.Dream is 8 or 10)
                .OrderByDescending(p=>p.Dream).ThenBy(p=>p.Id).Select(p=>p.Id).FirstOrDefault();
        }

        return new(sides[0].ToArray(), sides.Length == 2 ? sides[1].ToArray() : [])
            { Abstaining=abstaining, Mediator=mediator,
                Treaties=book.Treaties?.Where(t=>t.Force==force).ToArray() ?? [] };
    }

    internal static string ActionName(JointAction action) => action switch
    {
        JointAction.Adopt => "채택", JointAction.Hold => "보류", JointAction.Reject => "기각",
        JointAction.Debate => "양측 설전", JointAction.Support => "지지", JointAction.Oppose => "반대",
        JointAction.Mediate => "중재", JointAction.Observe => "방관", JointAction.Present => "직접 건의",
        _ => throw new ArgumentOutOfRangeException(nameof(action))
    };

    internal JointAction[] Options(ushort hero, ushort governor, byte role)
    {
        if (hero == governor || role == 1)
            return Rivals.Length > 0 ? [JointAction.Adopt, JointAction.Reject, JointAction.Debate] :
                [JointAction.Adopt, JointAction.Reject, JointAction.Hold];
        if (Lead.Leader == hero) return [JointAction.Present, JointAction.Hold];
        return [JointAction.Support, JointAction.Oppose,
            role is >= 4 and <= 6 ? JointAction.Mediate : JointAction.Observe];
    }

    internal MarchIssue Decide(int date, byte city, ushort hero, byte role, JointAction action, MarchDebate debate)
    {
        var blocs = Allies.Concat(Rivals).ToArray();
        int stance = action switch
        {
            JointAction.Adopt or JointAction.Support or JointAction.Present => Lead.Side,
            JointAction.Reject or JointAction.Oppose => -Lead.Side,
            _ => 0
        };

        // 항의 중인 구성원은 공동 건의에 자기 몫의 지지를 보태지 않는다.
        int Support(MarchBloc b) => Math.Max(0,b.Weight+(b.Power?.Support ?? 0)-b.Members.Sum(id=>
            Abstaining.TryGetValue(id,out int weight) ? weight : id!=hero && b.Regard(id)<=-2 ? 1 : 0));
        int Strength(MarchBloc[] side,MarchBloc[] opposed) => Math.Max(0,side.Sum(Support)
            + (side.Length>1 ? side.Count(b=>b.Working(Duty.Coalition)) : 0)
            + (Treaties.Any(t=>t.Allied && side.Count(b=>t.Includes(b.Leader))==2) ? 1 : 0)
            - opposed.Count(b=>b.Working(Duty.Disrupt)));
        int balance = Strength(Allies,Rivals) - Strength(Rivals,Allies);
        balance += (AllyEnvoy != 0 ? 1 : 0) - (RivalEnvoy != 0 ? 1 : 0);
        if (hero != Lead.Leader) balance += stance * Lead.Side * (role is >= 4 and <= 6 ? 2 : 1);

        bool mediated = action==JointAction.Observe && Mediator!=0 && Math.Abs(balance)<=1;
        int result = action switch
        {
            JointAction.Hold or JointAction.Mediate => 0,
            JointAction.Observe when mediated => 0,
            JointAction.Adopt or JointAction.Reject => stance,
            JointAction.Debate => debate switch
            {
                MarchDebate.Won => Lead.Side, MarchDebate.Lost => -Lead.Side, _ => 0
            },
            _ => Math.Sign(balance) * Lead.Side
        };

        // 실제 발언한 수장과 교섭 담당만 기록한다.
        var votes = blocs.Where(b => b.Leader != hero)
            .Select(b => new MarchVote(b.Leader, b.Side, b.Demand, MarchReason.Bloc)).ToList();
        if (mediated) votes.Add(new(Mediator,0,MarchDemand.None,MarchReason.Mediation));
        if (AllyEnvoy != 0) votes.Add(new(AllyEnvoy, Lead.Side, Lead.Demand, MarchReason.Alliance));
        if (RivalEnvoy != 0) votes.Add(new(RivalEnvoy, Rivals[0].Side, Rivals[0].Demand, MarchReason.Alliance));

        var opposite = Lead.Demand switch
        {
            MarchDemand.Advance => MarchDemand.Guard, MarchDemand.Guard => MarchDemand.Advance,
            MarchDemand.BackProposer => MarchDemand.OpposeProposer, _ => MarchDemand.BackProposer
        };

        if (action == JointAction.Debate && Lead.Leader == hero) stance = Lead.Side;
        if (action != JointAction.Observe)
            votes.Add(new(hero, stance, stance == 0 ? MarchDemand.None : stance == Lead.Side ? Lead.Demand : opposite,
                MarchReason.Answer));
        return new(date, date, Lead.Force, city, 0, Lead.Leader, 0, 0, votes.ToArray(), Debate: debate,
            Proceeded: result == 0 ? null : result > 0, Kind: CouncilKind.Discussion,
            Motion: new(hero, Lead.Demand, Lead.Focus, blocs.Select(b => b.Leader).ToArray(), action));
    }
}

public sealed partial class SoulMod
{
    private void HearJointCouncil(JointCouncil meeting, ushort hero, ushort governor, byte city, byte role)
    {
        var current = session!;
        var lead = meeting.Lead;
        bool chief = hero == governor || role == 1;
        string place = World.City(city).Name;
        string subject = lead.Demand is MarchDemand.Advance or MarchDemand.Guard ? place : OfficerName(lead.Focus);
        string proposal = CouncilDialogue.Proposal(lead.Demand, subject,
            ((current.Politics.Council / 3 + (lead.Leader <= 1000 ? OfficerStyle.Variant(lead.Leader)
                : lead.Leader)) & 1) != 0);
        var options = meeting.Options(hero, governor, role);
        JointAction action;

        try
        {
            if (lead.Leader == hero)
            {
                var deputy = lead.Members.FirstOrDefault(id => id != hero && !meeting.Abstaining.ContainsKey(id) &&
                    World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                        { ForceId: { } own, CityId: { } home, RoleId: >= 1 and <= 7 } && own == lead.Force &&
                        home == city);
                if (!TalkLines.ShowKeep(deputy == 0
                    ? (hero, "흠… 다들 나만 쳐다보는군.")
                    : (deputy, CouncilSpeech.Opening(deputy,
                        "어제부터 다들 그 말씀만 기다렸습니다.\n오늘은 나서 주시겠지요?", null)))) return;

                int present = TalkChoice.Ask(lead.Demand switch
                {
                    MarchDemand.Advance => $"{place}에서 진출 준비를 건의하시겠습니까?",
                    MarchDemand.Guard => $"{place} 수비 강화를 건의하시겠습니까?",
                    MarchDemand.BackProposer => $"{subject} 지지를 밝히시겠습니까?",
                    _ => $"{subject} 견제를 건의하시겠습니까?"
                }, "직접 건의", "보류");
                if (present != 0)
                {
                    TalkLines.Show((hero, CouncilSpeech.Deliberate(hero, null)));
                    return;
                }
            }

            List<(ushort, string)> lines = [(lead.Leader, CouncilSpeech.Opening(lead.Leader, proposal, null))];
            for (int i = 1; i < meeting.Allies.Length; i++)
                lines.Add((meeting.Allies[i].Leader,
                    CouncilSpeech.Opening(meeting.Allies[i].Leader,
                        CouncilDialogue.Argument(meeting.Allies[i].Demand, i), true)));
            if (meeting.AllyEnvoy != 0)
                lines.Add((meeting.AllyEnvoy,
                    CouncilSpeech.Opening(meeting.AllyEnvoy,
                        "두 분이 모처럼 한목소리를 내셨습니다.\n저도 거들 테니 부디 허락해 주십시오.", true)));
            for (int i = 0; i < meeting.Rivals.Length; i++)
                lines.Add((meeting.Rivals[i].Leader,
                    CouncilSpeech.Opening(meeting.Rivals[i].Leader,
                        CouncilDialogue.Argument(meeting.Rivals[i].Demand, i), false)));
            if (meeting.RivalEnvoy != 0)
                lines.Add((meeting.RivalEnvoy,
                    CouncilSpeech.Continuation(meeting.RivalEnvoy,
                        "아닙니다! 아까 저와 함께 온 이들에게도\n한번 물어보십시오. 누가 좋다 합니까?")));

            if (lead.Leader == hero && !chief)
            {
                if (!TalkLines.Show(lines.ToArray())) return;
                action = JointAction.Present;
            }
            else
            {
                if (!TalkLines.ShowKeep(lines.ToArray())) return;

                int pick = TalkChoice.Ask("이 건의에 어떻게 답하시겠습니까?",
                    JointCouncil.ActionName(options[0]), JointCouncil.ActionName(options[1]),
                    options[2] == JointAction.Debate ? "설전·보류" : JointCouncil.ActionName(options[2]));
                if (pick is < 0 or > 2) return;

                action = options[pick];
                if (action == JointAction.Debate)
                {
                    if (!TalkLines.ShowKeep((hero, "흠… 어느 쪽 말이 옳은지 모르겠군."))) return;
                    if (TalkChoice.Ask("두 수장에게 설전을 명하시겠습니까?",
                        "설전 지시", "보류") != 0) action = JointAction.Hold;
                }
            }
        }
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi)
        {
            TalkLines.Show((hero, CouncilSpeech.Opening(hero, "다음 평정에서 다시 논합시다.", null)));
            return;
        }

        var debate = MarchDebate.None;
        if (action == JointAction.Debate)
        {
            TalkLines.Show((hero,
                CouncilSpeech.Continuation(hero, "좋소, 두 사람이 직접 시비를 가려 보시오.\n내 여기서 듣고 있겠소.")));
            debate = current.CouncilBridge.DebateCommand(lead.Leader, meeting.Rivals[0].Leader);
        }
        else if (action is JointAction.Support or JointAction.Oppose or JointAction.Mediate)
            TalkLines.Show((hero, CouncilSpeech.Continuation(hero, action switch
            {
                JointAction.Support => "제 생각도 같습니다. 그리하시지요!",
                JointAction.Oppose => "잠깐만 기다려 주십시오!\n저는 따를 수 없습니다.",
                _ => "두 분, 잠시만 기다려 주십시오.\n제가 한번 나서 보겠습니다."
            })));

        var before = current.Politics;
        var issue = meeting.Decide(before.Council, city, hero, role, action, debate);
        if (meeting.Mediator!=0 && issue.Votes.Any(v=>v.Officer==meeting.Mediator))
            TalkLines.Show((meeting.Mediator,
                CouncilSpeech.Continuation(meeting.Mediator,
                    "이러다간 두 분 다 칼이라도 뽑겠습니다!\n오늘은 이만들 하시지요.")));
        current.SaveReview(issue);
        LogPolitics(before);

        ushort judge = chief ? hero : governor;
        var reply = CouncilSpeech.Deliberate(judge, issue.Motion!.Accepted(issue.Proceeded));
        if (debate == MarchDebate.Draw)
            reply = CouncilSpeech.Opening(judge, "한 치도 물러서지 않는군.\n오늘은 여기까지 합시다.", null);
        TalkLines.Show((judge, reply));
    }
}
