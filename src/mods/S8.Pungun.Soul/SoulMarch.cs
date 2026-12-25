using System.Runtime.InteropServices;
using System.Text;
using S8.Scripting;

namespace S8.Soul;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct MarchFrame
{
    internal ushort Year, Proposer, Hero, Count;
    internal byte Month, Force, Origin, Target;
    internal int Home, Away;
    internal sbyte Vote;
    internal byte Direct;
    internal ushort Governor;
    internal MarchDebate Result;
    internal ushort Speaker;
    internal byte Polled, Command;
    internal MarchOverride Choice;
    internal ushort Opposed;
    internal byte Penalty;
    internal GovernorDecision GovernorAction;
    internal fixed byte Members[6000];
    internal fixed byte Ballots[8000];
}

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct MarchBallot(sbyte Side, MarchDemand Demand, MarchReason First, MarchReason Second,
    int Memory);
internal unsafe delegate void CouncilPoll(MarchFrame* frame, char* reason);

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct MarchMember(ushort Id, byte Nature, byte Distance, byte Close, byte Role);

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct CouncilSeat(byte Force, byte Role, byte Grade = 0, byte OfficeGrade = 0,
    ushort Year = 0, ushort Merit = 0, ushort Civil = 0, ushort Martial = 0)
{
    // 0x100은 원작에서 읽은 값임을 표시한다. 기존 저장 자료와 빈 자리는 중립으로 본다.
    internal ushort Temperament { get; init; }
    internal int Ambition => Temperament == 0 ? 8 : (Temperament >> 4) & 15;
    internal int Honor => Temperament == 0 ? 8 : Temperament & 15;
    internal int Drive => Ambition >= 11 ? 1 : Ambition <= 4 ? -1 : 0;

    internal static int HonorBand(int honor) => honor >= 11 ? 1 : honor <= 4 ? -1 : 0;
    internal int Loyalty => HonorBand(Honor);
    internal int Defection => Drive - Loyalty;

    internal DreamAmbition Pursuit(byte? dream)=>new(dream,Drive);
    internal int Grievance(byte? dream)=>1+Math.Sign(Pursuit(dream).Career-Loyalty);
    internal int RefusalChance(int chance)=>chance==0 ? 0 : Math.Clamp(chance+5*Defection,0,50);

    internal (int Weight,MarchReason Reason) Opinion(CouncilKind kind,bool vulnerable,byte dream)
    {
        // 약속·친분과 별개로 안건 자체를 평가한다. 성향만으로는 한 표에 한 점까지 가감한다.
        int aim=Pursuit(dream).Aim(kind,vulnerable);
        int duty=kind switch
        {
            CouncilKind.Discord or CouncilKind.Collusion or CouncilKind.Agitation or CouncilKind.Sabotage => -Loyalty,
            CouncilKind.March or CouncilKind.Conscription when vulnerable => -Loyalty,
            _ => 0
        };

        return (Math.Sign(aim+duty),duty<0 ? MarchReason.DutyBound : duty>0 ? MarchReason.Expediency :
            aim!=(kind==CouncilKind.Technology ? -Drive : Drive) ? MarchReason.DreamAim :
            Drive>0 ? MarchReason.Ambition : MarchReason.Consolidation);
    }

    internal bool PursuesPower(int date,ushort chief,byte? dream=null)
    {
        int pressure=Pursuit(dream).Power-Loyalty;
        return pressure>=0 || (date/3+chief)%(1-pressure)==0;
    }

    internal int Weight => Role == 3 ? 2 : 1;
}

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<uint, CouncilSeat*, int> councilPost;

    internal CouncilSeat? ReadSeat(ushort id)
    {
        CouncilSeat post;
        return councilPost(id, &post) == 0 ? null : post;
    }

    private readonly delegate* unmanaged<MarchFrame*, int, int> march;
    private readonly delegate* unmanaged<byte, byte, ushort, int, void> startMarch;
    private readonly delegate* unmanaged<byte, byte, void> endMarch;
    private readonly delegate* unmanaged<int, void> setBlock;
    private readonly delegate* unmanaged<int, int, int, int, int, int> governorWithdrawal;

    internal void RestoreWithdrawal(MarchIssue issue) =>
        governorWithdrawal(issue.Date, issue.Force, issue.Origin, issue.Target, 1);
    internal void BlockMarch(bool blocked) => setBlock(blocked ? 1 : 0);
    internal void StartMarch(MarchInfo info) =>
        startMarch(info.OriginCity, info.TargetCity, info.Commander, info.AwaitsPlayer ? 1 : 0);
    internal void EndMarch(MarchInfo info) => endMarch(info.OriginCity, info.TargetCity);

    private readonly delegate* unmanaged<nint, void> bindPoll;
    private CouncilPoll? activePoll;

    internal void Bind(CouncilPoll? poll)
    {
        bindPoll(poll == null ? 0 : Marshal.GetFunctionPointerForDelegate(poll));
        activePoll = poll;
    }

    internal int Poll(MarchFrame* frame, char* reason) =>
        ((delegate* unmanaged<MarchFrame*, char*, int>)pollMarch)(frame, reason);
    private readonly nint pollMarch;
    internal void ResetMarches() => march(null, 2);
    internal void AcceptMarch() => march(null, 1);

    internal bool PeekMarch(out MarchFrame frame)
    {
        fixed (MarchFrame* p = &frame) return march(p, 0) != 0;
    }
}

internal sealed partial class SoulSession
{
    internal void StartMarch(MarchInfo info) => bridge.StartMarch(info);
    internal void EndMarch(MarchInfo info) => bridge.EndMarch(info);
    internal const string PoliticsKey = "s8.pungun-soul.marches.v1";
    internal MarchLedger Politics { get; private set; } = MarchLedger.Empty;
    private ushort marchHero;

    internal void RefreshMarchBlock(GameDate? date)
    {
        int stamp = date is { } d ? d.Year * 12 + d.Month : Politics.Council;
        bridge.BlockMarch(marchHero != 0 && marchHero == Politics.WithdrawnHero && stamp == Politics.WithdrawnDate);
    }

    private void SavePolitics(MarchLedger next)
    {
        if (ReferenceEquals(Politics, next)) return;

        if (LordChild != null && next.Blocs.Any(b => b.Camp?.Leader != b.Leader) &&
            (next.Blocs != Politics.Blocs && next.Council == Politics.Council))
            next = next.ReviewSuccession(Roster(),marchHero,LordChild,LeadershipAffinity,bridge.ExpectedHeir,
                bridge.Get);
        if (next.Blocs.Any(b => b.Board != null))
            next = next with { Blocs = next.Blocs.Select(AdvisoryBoard.Reconcile).ToArray() };
        next=next.PruneAccords();
        if (next.Issues != Politics.Issues && next.Blocs.Length > 0)
        {
            next = FactionChart.Record(Politics, next);
            foreach (var issue in next.Issues.Where((item,i) =>
                i >= Politics.Issues.Length || item != Politics.Issues[i]))
            {
                next=next.HonorPromises(issue);
                if (!AdvisorReports.TryGetValue(issue.Votes,out var reports)) continue;

                var blocs = next.Blocs.ToArray();
                foreach (var report in reports)
                {
                    if (report.Officer == 0) continue;
                    int index = Array.FindIndex(blocs,b => b.Force == issue.Force && b.Leader == report.Leader);
                    if (index >= 0) blocs[index] = AdvisorActivity.Record(blocs[index],issue,report);
                }

                next = next with { Blocs = blocs };
            }
        }

        if (next.Blocs.Length == 0) next = next with { Posts = null };
        else if (next.Posts == null)
            next = next with { Posts =
                Roster().Where(p => next.Blocs.Any(b => b.Force == p.Value.Force)).ToDictionary() };

        next=next.ChronicleSince(Politics,marchHero,ChronicleName);
        storage!.Set(PoliticsKey, next.Pack());
        bool refresh = next.Blocs != Politics.Blocs || next.Council != Politics.Council;
        Politics = next;
        if (refresh) RefreshAdvisorPosts();
        bridge.PublishCooperation(next,roster);
    }

    internal Func<ushort, CouncilSeat?> Seat { get; init; } = bridge.ReadSeat;
    private Dictionary<ushort, CouncilSeat>? roster;
    internal CouncilSeat CouncilPost(ushort id)=>roster?.GetValueOrDefault(id) ?? Seat(id).GetValueOrDefault();

    private Dictionary<ushort, CouncilSeat> Roster()
    {
        if (roster != null) return roster;

        var seats = new Dictionary<ushort, CouncilSeat>();
        for (ushort id = 1; id <= 1000; id++)
            if (Seat(id) is { } seat) seats[id] = seat;
        return roster = seats;
    }

    internal void OpenCouncil(GameDate date, Func<ushort, byte?>? cityOf = null)
    {
        FlushSuccession();
        RefreshMarchBlock(date);
        int stamp = date.Year * 12 + date.Month;
        if (Politics.Council == stamp)
        {
            RefreshAdvisorPosts();
            if (Politics.Blocs.Any(b => b.Camp is { Candidates.Length: 0 })) RefreshHeirs();
            return;
        }

        roster = null;
        // 실제 사직이 완료된 뒤의 명부로 파벌·자문회·후계 후보를 한 번만 재편한다.
        if (Politics.Blocs.Length>0 && stamp%3==1 && state!=null &&
            Politics.Resignation(stamp,marchHero,Roster(),bridge.Resign) is ushort departed)
        {
            roster=null;
            Commit(new Dictionary<ushort,Profile>(),new Dictionary<ushort,History>(),state.DreamHero,
                [new(date.Year,date.Month,departed,"일파와 뜻이 갈려 관직을 내려놓고 재야로 물러났다.",
                    MemoryKind.Resignation,"Council.Resignation")]);
        }

        var next = Politics.Blocs.Length == 0 ? Politics with { Council = stamp } :
            Politics.Reorganize(stamp, Roster(), marchHero);
        if (next.Silence is { Pending:false } silence && stamp-silence.Date>=12)
            next=next with { Silence=null };
        if (next.Purges!=null) next=next with { Purges=next.Purges.Where(p=>p.Date>stamp-12).ToArray() };
        if (next.Uprisings!=null) next=next with { Uprisings=next.Uprisings.Where(r=>r.Date>stamp-12).ToArray() };
        if (next.HeirBids!=null) next=next with { HeirBids=next.HeirBids.Where(a=>a.Date>stamp-12).ToArray() };

        if (next.Blocs.Length > 0 && date.Month is 1 or 4 or 7 or 10)
        {
            next = next.ReviewLeaders(Politics, Roster(), marchHero, LeadershipAffinity);
            if (AdvisorStats != null)
            {
                var profiles=new Dictionary<ushort,Profile?>();
                Profile? ReadProfile(ushort id)
                {
                    if (!profiles.TryGetValue(id,out var value)) profiles[id]=value=bridge.Get(id);
                    return value;
                }

                next = next.RunFactionPolitics(Politics,marchHero,Roster(),PoliticalBond,OfficeSkill,ReadProfile);
            }
        }

        if (cityOf != null && next.Blocs.Length > 0)
            next = next with { Blocs = next.Blocs.Select(b =>
                b.Demand is MarchDemand.Advance or MarchDemand.Guard &&
                cityOf(b.Offer?.Hero ?? b.Leader) is byte city ? b with { Focus = city } : b).ToArray() };

        if (next.Blocs.Length > 0) next = FactionPolicy.ComparePosts(next, Roster(),bridge.Get);
        if (next.Blocs.Length > 0 && LordChild != null)
            next = next.ReviewSuccession(Roster(),marchHero,LordChild,LeadershipAffinity,bridge.ExpectedHeir,
                bridge.Get);
        if (next.Blocs.Length>0) next=ReviewRivalry(next).ReviewPressure(marchHero,PoliticalBond,Roster(),bridge.Get);
        SavePolitics(next);
    }

    internal unsafe void FlushMarches()
    {
        if (storage is null) return;
        while (bridge.PeekMarch(out var frame))
        {
            if (frame.Count > 1000 || frame.Month is < 1 or > 12 || frame.Origin == frame.Target ||
                frame.Proposer == 0 || frame.Vote is < -1 or > 1 || !Enum.IsDefined(frame.Result) ||
                !Enum.IsDefined(frame.GovernorAction) ||
                (frame.GovernorAction != GovernorDecision.None && (frame.Direct != 0 || frame.Vote != -1)) ||
                (frame.GovernorAction == GovernorDecision.Overrule && frame.Result != MarchDebate.Won) ||
                frame.Choice is not (MarchOverride.None or MarchOverride.Force) ||
                (frame.Choice == MarchOverride.Force ?
                    frame.Penalty is < 1 or > 3 || frame.Command == 0 : frame.Penalty != 0) ||
                (frame.Choice != MarchOverride.None && (frame.Direct == 0 || frame.Speaker == 0)) ||
                (frame.Direct != 0 ? frame.Proposer != frame.Hero || frame.Vote != 1 ||
                    (frame.Result != MarchDebate.None && frame.Speaker == 0) :
                 frame.Result != MarchDebate.None && (frame.Vote != -1 || frame.Result == MarchDebate.Accepted ||
                 frame.Governor != frame.Proposer || frame.Governor == frame.Hero)))
                throw new InvalidDataException("출진 안건을 읽을 수 없습니다.");
            RecordMarch(frame, new ReadOnlySpan<MarchMember>(frame.Members, frame.Count));
            bridge.AcceptMarch();
        }
    }

    private unsafe void BindCouncil() => bridge.Bind(PollCouncil);

    // 게임 작업을 설전이나 대사로 넘기기 전에 표를 확정한다. 이 호출에서는 저장이나 화면 전환을 하지 않는다.
    private unsafe void PollCouncil(MarchFrame* frame, char* reason)
    {
        if (frame->Count > 1000 || frame->Direct != 1 || frame->Hero != frame->Proposer) return;

        var members = new ReadOnlySpan<MarchMember>(frame->Members, frame->Count);
        var ballots = new Span<MarchBallot>(frame->Ballots, frame->Count);
        var votes = Evaluate(*frame, members, ballots);
        frame->Opposed = (ushort)votes.Count(v => v.Side < 0);
        frame->Polled = 1;

        if (CommandReview.RestingMask(Politics, frame->Year * 12 + frame->Month, frame->Hero).HasValue)
        {
            frame->Speaker = 0;
            return;
        }

        var speaker = votes.Where(v => v.Side < 0)
            .OrderByDescending(v => v.Officer == frame->Governor)
            .ThenByDescending(v =>
                Politics.Blocs.FirstOrDefault(b => b.Force == frame->Force && b.Leader == v.Officer &&
                b.Demand == v.Demand && (v.Demand == MarchDemand.Guard || b.Focus == frame->Proposer))?.Weight ?? 0)
            .ThenByDescending(v => v.First == MarchReason.Betrayal)
            .ThenBy(v => v.Officer).FirstOrDefault();
        frame->Speaker = speaker?.Officer ?? 0;
        if (speaker == null) return;

        if (Politics.Silence?.Blocks(frame->Force,frame->Hero,frame->Opposed,frame->Count)==true)
            frame->Result=MarchDebate.Blocked;
        string line = CouncilDialogue.MarchObjection(speaker.First);
        line = speaker.First is MarchReason.Grudge or MarchReason.Betrayal or MarchReason.Recovery
            ? CouncilSpeech.Continuation(speaker.Officer, line)
            : CouncilSpeech.Opening(speaker.Officer, line, false);
        line.AsSpan().CopyTo(new Span<char>(reason, 127));
        reason[line.Length] = '\0';
    }

    internal unsafe void RecordMarch(in MarchFrame frame, ReadOnlySpan<MarchMember> members)
    {
        fixed (byte* p = frame.Ballots)
        {
            var votes = Evaluate(frame, members, new Span<MarchBallot>(p, members.Length));
            int date = frame.Year * 12 + frame.Month;
            bool withdrawn = frame.Direct != 0 && frame.Choice == MarchOverride.None &&
                frame.Result is MarchDebate.Accepted or MarchDebate.Lost or MarchDebate.Draw or MarchDebate.Blocked;

            bool? proceeded = frame.GovernorAction switch
            {
                GovernorDecision.Withdraw => false,
                GovernorDecision.Proceed or GovernorDecision.Overrule => true,
                _ when frame.Direct != 0 => !withdrawn,
                _ when frame.Result == MarchDebate.Unavailable => null,
                _ => frame.Result != MarchDebate.Won && !(frame.Result == MarchDebate.None && frame.Vote < 0)
            };

            bool overruled = frame.GovernorAction == GovernorDecision.Overrule;
            // 태수가 설전에 패하고도 강행하면 기본 1점과 패배 1점, 반대 과반이면 추가 1점.
            byte penalty =
                overruled ? (byte)(2 + (votes.Count(v => v.Side < 0) * 2 > votes.Length - 1 ? 1 : 0)) : frame.Penalty;
            var next = Politics.Add(new(date, Politics.Council, frame.Force, frame.Origin,
                frame.Target, frame.Proposer, frame.Home, frame.Away, votes, frame.Result, frame.Speaker,
                overruled ? MarchOverride.Force : frame.Choice, penalty, proceeded, frame.GovernorAction), Roster,
                marchHero, bridge.Get);
            if (next != Politics && next.Blocs.Length > 0) next = next.Measure(Roster());
            if (withdrawn)
                next = next with { WithdrawnDate = date, WithdrawnHero = frame.Hero };
            SavePolitics(next);
            if (frame.Direct != 0 && date == next.Council &&
                CommandReview.RestingMask(next, date, frame.Hero) is uint withheld)
                bridge.SetCommands(withheld);
            if (withdrawn) RefreshMarchBlock(new GameDate(frame.Year, frame.Month));
        }
    }

    private MarchVote[] Evaluate(in MarchFrame frame, ReadOnlySpan<MarchMember> members, Span<MarchBallot> ballots)
    {
        int date = frame.Year * 12 + frame.Month;
        ushort proposer = frame.Proposer;
        List<MarchVote> votes = [new(proposer, 1, MarchDemand.Advance, MarchReason.Proposal)];
        if (frame.Direct == 0 && frame.Vote != 0)
            votes.Add(new(frame.Hero, frame.Vote, frame.Vote > 0 ? MarchDemand.Advance : MarchDemand.Guard,
                MarchReason.Answer));

        byte force = frame.Force;
        int home = frame.Home, away = frame.Away;
        ushort governor = frame.Governor;
        int firstMember = votes.Count;

        for (int i = 0; i < members.Length; i++)
        {
            var member = members[i];
            ushort id = member.Id;
            if (frame.Polled != 0)
            {
                var b = ballots[i];
                var group=Politics.Blocs.FirstOrDefault(g=>g.Members.Contains(id));
                votes.Add(new(id,b.Side,b.Demand,b.First,b.Second,b.Memory)
                    { OrderWeight=b.First==MarchReason.Approval || group==null ? 0 :
                        Politics.Mandate(group,CouncilKind.March,proposer,CouncilPost(id)) });
                continue;
            }

            // 원작이 승인한 안건에서 결재권자가 자신의 결정을 바로 뒤집지 않도록 한다.
            if (frame.Direct != 0 && frame.Command == 0 &&
                (id == frame.Governor || (frame.Governor == 0 && member.Role == 1)))
            {
                votes.Add(new(id, 1, MarchDemand.Advance, MarchReason.Approval));
                continue;
            }

            votes.Add(Judge(id,member.Nature,member.Distance,member.Close != 0));
        }

        MarchVote Judge(ushort id, int nature, int distance, bool close)
        {
            var profile = bridge.Get(id) ?? default;
            var seat=CouncilPost(id);
            var bloc = Politics.Blocs.FirstOrDefault(b => b.Force == force && b.Members.Contains(id));
            var alignment =
                bloc != null && (bloc.Demand is MarchDemand.Advance or MarchDemand.Guard || bloc.Focus == proposer)
                ? bloc.Demand : MarchDemand.None;
            var relation = reactions.GetValueOrDefault(id < proposer ? (id, proposer) : (proposer, id));
            var evidence = Recall(id, proposer).FirstOrDefault(e =>
                e.Officer == relation.Actor && relation.Matches(e.Kind));
            var loss = Recall(id).FirstOrDefault(e => e.Kind is MemoryKind.Fall or MemoryKind.Recovery);
            bool rebuilding =
                loss is { Kind: MemoryKind.Fall } && date - (loss.Year * 12 + loss.Month) is >= 0 and <= 6;

            return MarchLedger.Judge(id, profile, nature, governor == id, home, away,
                distance, close, relation, evidence?.Sequence ?? (rebuilding ? loss!.Sequence : 0),
                rebuilding, alignment, Politics.Resistance(date, force, proposer, id), bloc?.Satisfaction ?? 0,
                bloc?.HeirBias(proposer) ?? 0, Politics.Mandate(bloc,CouncilKind.March,proposer,seat),
                Politics.SilenceTrust(force,proposer,id),seat);
        }

        // 설전 복귀 시에는 최초 표결을 그대로 읽고 자문을 거듭 적용하지 않는다.
        var key = (date,force,frame.Hero,frame.Origin,frame.Target);
        List<AdvisorReport>? reports = null;
        if (frame.Polled == 0)
        {
            var boards = Advisors(force,frame.Hero);
            reports = StartReports(force,CouncilKind.March,boards);
            foreach (var board in boards)
                // 서신에는 현장 참석자에게만 제공되는 성격과 상성 자료를 중립으로 둔다.
                board.Persuade(CouncilKind.March,votes,frame.Hero,reports,frame.Origin,
                    id => Judge(id,0,30,false).Side);
            if (frame.Direct != 0)
            {
                for (int i = 0; i < members.Length; i++)
                {
                    var vote = votes[firstMember+i];
                    ballots[i] = new((sbyte)vote.Side, vote.Demand, vote.First, vote.Second, vote.Memory);
                }
            }
        }
        else if (pendingPoll is { } poll && poll.Key == key)
        {
            reports = poll.Reports;
            pendingPoll = null;
        }

        var result = votes.ToArray();
        if (reports != null)
        {
            if (frame.Direct != 0 && frame.Polled == 0) pendingPoll = (key,reports);
            AdvisorReports.Add(result,reports);
        }

        return result;
    }
}

public sealed partial class SoulMod
{
    private void MarchStarting(MarchInfo info) => session!.StartMarch(info);

    private void MarchEnded(MarchInfo info)
    {
        session!.EndMarch(info);
        ReadMarchOpinions();
    }

    private void ReadMarchOpinions()
    {
        var before = session!.Politics;
        session.FlushMarches();
        LogPolitics(before);
    }

    private void LogPolitics(MarchLedger before)
    {
        var book = session!.Politics;
        if (book == before ||
            (before.Blocs.Length == 0 && book.Blocs.Length == 0 && before.Issues == book.Issues)) return;

        if (session.PendingLeadership != null) World.RequestScreenReady();
        string Name(ushort id) => id == 0 ? "미정" : OfficerName(id);
        var text = new StringBuilder();
        if (before.Silence!=book.Silence && book.Silence is { } silence)
            text.AppendLine($"평정 방관 {silence.Count}회 / {Name(silence.Hero)} / " +
                $"{Name(silence.First)} 신뢰 보정 {silence.Trust.GetValueOrDefault(silence.First)} / " +
                $"{Name(silence.Second)} 신뢰 보정 {silence.Trust.GetValueOrDefault(silence.Second)}");
        foreach (var bid in book.HeirBids ?? [])
            if (before.HeirBids?.Contains(bid)!=true)
                text.AppendLine(
                    $"후계 경쟁  {Name(bid.Leader)} 일파  후보 {Name(bid.Candidate)}  {bid.Result}  성공률 {bid.Chance}  추첨 {bid.Roll}");
        foreach (var c in (book.LordChanges ?? []).Skip(before.LordChanges?.Length ?? 0))
            text.AppendLine(c.Cause == SuccessionCause.Split
                ? $"후계 분열 · {Name(c.Former)}군에서 {Name(c.Successor)} 독립"
                : $"{c.Reason}{(c.Story == 0 ? "" : $" {c.Story}")} 확인 {Name(c.Former)} → {Name(c.Successor)} · 직전 대표 {Name(c.Leader)} " +
                $"지지 {Name(c.Support)} · 만족도 보정 {c.Effect:+0;-0;0}");

        foreach (var issue in book.Issues.Where((item, i) => i >= before.Issues.Length || before.Issues[i] != item))
        {
            text.AppendLine($"{(issue.Date-1)/12}년 {(issue.Date-1)%12+1}월  {Name(issue.Proposer)}  " +
                (issue.Kind == CouncilKind.March
                    ? $"{World.City(issue.Origin).Name} → {World.City(issue.Target).Name}  병력 {issue.Home} 대 {issue.Away}"
                    : issue.Kind == CouncilKind.Technology ? FactionChart.Topic(issue, id => World.City(id).Name)
                    : $"{World.City(issue.Origin).Name}  {CouncilStory.Describe(issue)}" +
                      (issue.Agenda is { Evidence.Length: > 0 } a ? $" · {a.Evidence}" : "")));
            var history = book.Issues.Where(i => i.Force == issue.Force && i.Council > 0).ToArray();
            text.AppendLine(
                $"현재 저장의 세력 안건 {history.Length}건 · 평정 {history.Select(i => i.Council).Distinct().Count()}회"
                +
                (issue.Council == 0 ? " · 이번 안건은 평정 정보가 없어 결성 집계 제외" : ""));
            if (issue.Motion is { } motion)
            {
                string outcome =
                    motion.Accepted(issue.Proceeded) switch { true => "채택", false => "기각", null => "보류" };
                string topic = motion.Demand is MarchDemand.Advance or MarchDemand.Guard
                    ? World.City(motion.Focus).Name : Name(motion.Focus);
                text.AppendLine(
                    $"{topic} · 대표 {string.Join(", ", motion.Leaders.Select(Name))} · {Name(motion.Hero)} · " +
                    $"{JointCouncil.ActionName(motion.Action)} · {outcome}");
                if (motion.Action == JointAction.Debate)
                    text.AppendLine(issue.Debate switch
                    {
                        MarchDebate.Won => "건의 측 설전 승리", MarchDebate.Lost => "반대 측 설전 승리",
                        MarchDebate.Draw => "설전 무승부", _ => "설전 진행 불가"
                    });
            }
            else if (issue.GovernorAction == GovernorDecision.Overrule)
                text.AppendLine(
                    $"주인공 설전 승리 · {Name(issue.Proposer)}의 출진 강행 · 반대 장수 지지 점수 -{issue.Penalty}");
            else if (issue.GovernorAction == GovernorDecision.Withdraw)
                text.AppendLine((issue.Debate == MarchDebate.Won ? "주인공 설전 승리 · " : "")
                    + "간언 수용 · 이번 평정 같은 경로 재출진 금지");
            else if (issue.Choice != MarchOverride.None)
            {
                var outcome = issue.Debate switch
                {
                    MarchDebate.Lost => "설전 패배", MarchDebate.Draw => "무승부", _ => "설전 생략"
                };

                text.AppendLine($"{Name(issue.Speaker)}의 반대 · {outcome} · " +
                    (issue.Choice == MarchOverride.Force ? $"강행 · 반대 장수 지지 점수 -{issue.Penalty}"
                        : "건의 고수 · 승인 유지"));
            }
            else if (issue.Speaker != 0)
                text.AppendLine($"{Name(issue.Speaker)}의 반대 · " + (issue.Debate switch
                {
                    MarchDebate.Blocked => "방관 보복으로 강제 취소",
                    MarchDebate.Accepted => "간언 수용으로 철회",
                    MarchDebate.Won =>
                        issue.Kind == CouncilKind.March ? "주인공 승리로 출진" : "주인공 승리로 간언 철회",
                    MarchDebate.Lost => "반대 장수 승리로 철회",
                    MarchDebate.Draw => "무승부로 철회",
                    _ => "설전 미개최 · 원작 판단 유지"
                }));
            else if (issue.Debate != MarchDebate.None)
                text.AppendLine(issue.Debate switch
                {
                    MarchDebate.Won => "설전에서 주인공 승리 · 출진 철회",
                    MarchDebate.Lost => "설전에서 태수 승리 · 출진 강행",
                    MarchDebate.Draw => "설전 무승부 · 출진 강행",
                    _ => "설전 미개최 · 원작 판단 유지"
                });

            if (session.AdvisorReports.TryGetValue(issue.Votes, out var reports))
            {
                foreach (var report in reports) text.AppendLine(report.Describe(Name, city => World.City(city).Name));
                session.AdvisorReports.Remove(issue.Votes);
            }

            foreach (var v in issue.Votes)
            {
                var opinion = v.Side > 0 ? "찬성" : v.Side < 0 ? "반대" : "유보";
                text.Append($"{Name(v.Officer)}  {opinion}  {issue.Reason(v.First, v.Officer)}");
                if (v.OrderWeight!=0) text.Append($"  정책 및 교섭 가중치 {v.OrderWeight:+0;-0}");
                if (v.Second != MarchReason.None) text.Append($" · {issue.Reason(v.Second, v.Officer)}");
                text.AppendLine();
            }
        }

        foreach (var prior in before.Blocs)
        {
            var parts = book.Blocs.Where(b => b.Force == prior.Force && b.Demand == prior.Demand &&
                b.Members.Intersect(prior.Members).Count() >= 2).ToArray();
            if (parts.Length > 1)
            {
                text.AppendLine($"파벌 분열 · {string.Join(" / ", parts.Select(b => Name(b.Leader)))}");
                continue;
            }

            var current = book.Blocs.FirstOrDefault(b => b.Force == prior.Force &&
                (b.Focus == prior.Focus || b.Demand is MarchDemand.Advance or MarchDemand.Guard) &&
                b.Demand == prior.Demand && b.Members.Intersect(prior.Members).Any());
            if (current == null) text.AppendLine($"연대 해산 · 전 대표 {Name(prior.Leader)}");
            else
            {
                foreach (var id in prior.Members.Except(current.Members)) text.AppendLine($"연대 이탈 · {Name(id)}");
                if (prior.Offer is { } old && current.Offer == null)
                    text.AppendLine($"추대 종료 · 대표 {Name(current.Leader)} · 후보 {Name(old.Hero)}");
                else if (prior.Leader != current.Leader && current.Leader != 0)
                    text.AppendLine($"대표 교체 · {Name(prior.Leader)} → {Name(current.Leader)}");
            }
        }

        foreach (var revolt in book.Uprisings ?? [])
            if (before.Uprisings?.Contains(revolt)!=true)
                text.AppendLine($"거병 / {Name(revolt.Chief)} / 군주 {Name(revolt.Lord)} / {revolt.Report}");
        foreach (var p in book.Purges ?? [])
            if (before.Purges?.Contains(p)!=true)
                text.AppendLine(
                    $"{p.Motion.Title} / 발의 {Name(p.Actor)} / 대상 {Name(p.Motion.Target)} / {p.Report(Name)}");
        foreach (var op in book.Operations ?? [])
            if (before.Operations?.Contains(op)!=true)
                text.AppendLine(
                    $"비밀 공작 {op.Action} / {Name(op.Actor)} 일파 → {Name(op.Target)} 일파 / 대상 {Name(op.Member)} / 성공률 {op.Chance} / 추첨 {op.Roll} / {(op.Traced ? "차단·역추적" : !op.Success ? "차단" : op.Detected ? "성공 후 발각" : "성공")} / 신뢰 {op.Before}→{op.After}");
        foreach (var spy in book.Insiders ?? [])
            if (before.Insiders?.Contains(spy)!=true)
                text.AppendLine(
                    $"내통 {Name(spy.Source)} 일파 → {Name(spy.Contact)} 일파 / {Name(spy.Officer)} / {(spy.Result==Betrayal.Caught ? "색출" : spy.Result==Betrayal.Escape ? "유출 후 이탈" : "기밀 유출")}");
        foreach (var t in book.Treaties ?? [])
            if (before.Relation(t.Force,t.A,t.B)!=t)
                text.AppendLine($"일파 교섭  {Name(t.A)} · {Name(t.B)}  {FactionScreen.AccordText(t)}");
        text.AppendLine($"평정 안건 연대 {book.Blocs.Length}개");

        foreach (var bloc in book.Blocs)
        {
            var former=before.Blocs.FirstOrDefault(b=>b.Force==bloc.Force && b.Leader==bloc.Leader);
            if (bloc.LastChange is { Stand:not SuccessionStand.None } claim && claim.Stand!=former?.LastChange?.Stand)
                text.AppendLine(
                    $"계승 분쟁  {Name(bloc.Leader)} 일파  {Name(claim.Support)} 지지  새 군주 {Name(claim.Successor)}  {claim.Position}");
            if (former?.Power!=bloc.Power)
                text.AppendLine(bloc.Power is { } p ?
                    $"{Name(bloc.Leader)} 일파  {p.Status}  요직 {p.Held}/{p.Total}  군주 {Name(p.Lord)}" :
                    $"{Name(bloc.Leader)} 일파  요직 과반 상실");
            if (bloc.Board is { } cabinet && (book.Council!=before.Council || book.Issues!=before.Issues))
            {
                text.AppendLine(
                    $"{Name(bloc.Leader)} 일파  정책 {FactionScreen.OrderName(cabinet.Policy,Duty.Auto,-1)}  " +
                    $"안건 {book.PolicyScore(bloc)}  인사 {bloc.Personnel?.Adjustment ?? 0}  목표 {bloc.Goal?.Adjustment ?? 0}  " +
                    $"승계 {bloc.SuccessionEffect(book.Council)}  자문회 {bloc.BoardMood}");
                for (int slot=0;slot<4;slot++)
                {
                    if (cabinet.Jobs?[slot] is not { } job) continue;
                    ushort officer=cabinet.Seats[slot];
                    text.AppendLine(
                        $"전담 업무  {Name(officer)}  {FactionScreen.Tasks[(int)job.Work].Name}  역량 {job.Skill}  " +
                        $"신뢰 {bloc.Regard(officer)}  {(bloc.Working(job.Work) ? "수행 가능" : "수행 불가")}");
                }
            }

            if (former!=null && bloc.Internal is { } board)
                foreach (var (id,opinion) in board.Opinions)
                {
                    if (former.Internal?.Opinions.GetValueOrDefault(id)==opinion) continue;

                    if (opinion.Round==book.Council && opinion.Round>0)
                    {
                        text.AppendLine(
                            $"일파 신뢰  {Name(bloc.Leader)} 일파  {Name(id)}  평정 합계 {opinion.Net:+0;-0;0}  " +
                            $"{former.Regard(id):+0;-0;0} → {opinion.Trust:+0;-0;0}");
                        continue;
                    }

                    if (opinion.Cause==BoardCause.Decision) continue;

                    string cause=opinion.Cause switch
                    {
                        BoardCause.Joined=>"타 파벌에서 합류", BoardCause.Appointed=>"임명",
                        BoardCause.Dismissed=>"해임", BoardCause.PassedOver=>"후임 역량에 불만",
                        BoardCause.Outsider=>"신입 우대에 불만", BoardCause.Settled=>"승복", _=>"항의 또는 요청 거절"
                    };

                    string office=opinion.Cause==BoardCause.Joined ? "" : FactionScreen.Offices[opinion.Slot];
                    text.AppendLine(
                        $"자문회  {Name(bloc.Leader)} 일파  {Name(id)}  {office} {cause}  신뢰 {opinion.Trust:+0;-0;0}");
                }

            if (bloc.Personnel is { } complaint && !before.Blocs.Any(b => b.Personnel == complaint &&
                b.Force == bloc.Force && b.Members.Intersect(bloc.Members).Any()))
            {
                string status = complaint.Reply switch
                {
                    PetitionReply.Pending => "인사 불만", PetitionReply.Review => "인사 재검토",
                    PetitionReply.Promise => "승진 약속", PetitionReply.Explained => "설전으로 설득",
                    PetitionReply.Accepted => "항의 수용", PetitionReply.Ignored => "항의 일축",
                    PetitionReply.Fulfilled => "승진 확인", _ => "재검토 후 미승진"
                };

                text.AppendLine($"{Name(bloc.Leader)} 일파 · {status} · 만족도 보정 {complaint.Adjustment}" +
                    (complaint.Native ? $" · 원작 관직 불만 {Name(complaint.Candidate)}" :
                    complaint.Candidate == 0 ? ""
                    : $" · 소외 {Name(complaint.Candidate)} · 승진 {Name(complaint.Promoted)}"));
            }

            var purpose = bloc.Demand switch
            {
                MarchDemand.Advance => $"{World.City(bloc.Focus).Name}에서 진출",
                MarchDemand.Guard => $"{World.City(bloc.Focus).Name} 수비",
                MarchDemand.BackProposer => $"{Name(bloc.Focus)} 지지",
                _ => $"{Name(bloc.Focus)} 반대"
            };

            text.AppendLine(
                $"{purpose}  대표 {Name(bloc.Leader)}  영향력 {bloc.Weight}/{bloc.Total} ({bloc.Influence:F1}%)  " +
                $"만족도 {bloc.Satisfaction}  구성원 {string.Join(", ", bloc.Members.Select(Name))}");
            if (bloc.Goal is { } goal)
            {
                var progress = goal.Progress(bloc,book.Issues);
                text.AppendLine(
                    $"장기 목표 {purpose}, {progress.Season}, {progress.Wins}, {progress.Losses}, {goal.ResultText(true)}");
            }

            if (bloc.Camp is { } camp)
                text.AppendLine($"군주 {Name(camp.Lord)} · 후계 지지 {Name(camp.Support)} · 후보 " +
                    string.Join(", ",camp.Candidates.Select(c => Name(c.Id) + (c.Expected ? "(자동 선출 예정)" : ""))));
            if (bloc.Contest is { } c)
                text.AppendLine($"수장 재평가 · 현임 {Name(bloc.Leader)} {c.IncumbentScore.Total:F2}점 + 10점 · " +
                    $"후보 {Name(c.Candidate)} {c.CandidateScore.Total:F2}점 · 후보 지지 {c.Followers.Length}명");
            if (bloc.Offer is { } o)
                text.AppendLine(
                    $"추대 대기 · {Name(o.Hero)} {o.Score.Total:F2}점 · 차순위 {Name(o.Deputy)} {o.DeputyScore.Total:F2}점");
            if (bloc.Election is { } score && !before.Blocs.Any(b => ReferenceEquals(b.Election, score)))
                text.AppendLine(
                    $"대표 선출 · {Name(bloc.Leader)} · {score.Total:F2}점 · 활동 {score.Activity:F2} 신분 {score.Role} " +
                    $"관직 {score.Office:F2} 계급 {score.Grade:F2} 사관 {score.Years}년 차({score.Service:F2}) " +
                    $"명성 {score.Fame:F2} 공적 {score.Merit:F2} 방관 감점 {score.SilenceLoss}");
        }

        File.AppendAllText(Path.Combine(Context.ModDirectory, "march-opinions.log"), text.ToString());
    }
}
