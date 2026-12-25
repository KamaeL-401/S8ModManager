using System.IO.Compression;
using System.Text.Json;
using S8.Scripting;

namespace S8.Soul;

internal enum MarchDemand : byte { None, Advance, Guard, BackProposer, OpposeProposer }

internal enum CouncilKind : byte
{
    March, Dispute, Petition, Domestic, Recruit, Discussion, FollowUp,
    Conscription, Technology, Technique, Discord, Sabotage, Agitation, Collusion, Ambush, Scheme
}

internal sealed record CouncilAid(ushort Hero, ushort Helper, byte Force, int Date, CouncilKind Kind);
internal enum MarchDebate : uint { None, Won, Lost, Draw, Unavailable, Accepted, Blocked }
internal enum MarchOverride : uint { None, Force, Insist }
internal enum GovernorDecision : byte { None, Withdraw, Proceed, Overrule }

internal enum MarchReason : byte
{
    None, Proposal, Answer, Superior, Exposed, Governor, Expansion, Stability,
    Bold, Cautious, Close, Compatible, Distant, Rescue, Betrayal, Recovery, Humane, Trust, Bloc, Overruled, Approval,
    Expense, Unrest, Priority, Risk, PolicySupport, Discontent, Confidence,
    Strategist, Military, Administration, Diplomacy, Alliance, HeirSupport, HeirRival, Directive, Silence, Mediation,
    Release, Grudge,
    Ambition, Consolidation, DutyBound, Expediency, DreamAim
}

internal sealed record MarchVote(ushort Officer, int Side, MarchDemand Demand, MarchReason First,
    MarchReason Second = MarchReason.None, int Memory = 0)
{
    [System.Text.Json.Serialization.JsonIgnore]
    internal int OrderWeight { get; init; }
}

internal sealed record MarchIssue(int Date, int Council, byte Force, byte Origin, byte Target,
    ushort Proposer, int Home, int Away, MarchVote[] Votes, MarchDebate Debate = MarchDebate.None,
    ushort Speaker = 0, MarchOverride Choice = MarchOverride.None, byte Penalty = 0, bool? Proceeded = null,
    GovernorDecision GovernorAction = GovernorDecision.None, CouncilKind Kind = CouncilKind.March,
    byte ChoiceIndex = 0, byte Story = 0, JointMotion? Motion = null, CouncilDecision? Agenda = null)
{
    internal string Reason(MarchReason reason, ushort officer) => reason switch
    {
        MarchReason.Proposal when Agenda != null => Agenda.Proposal,
        MarchReason.Stability when Agenda != null => Agenda.Alternative,
        MarchReason.Answer when Agenda != null => Agenda.Outcome(ChoiceIndex),
        MarchReason.Proposal when Kind == CouncilKind.March => "출진 제안",
        MarchReason.Proposal when Kind == CouncilKind.Petition => "징병 건의",
        MarchReason.Proposal when Kind < CouncilKind.Conscription => "평정 안건 제안",
        MarchReason.Proposal when officer == Proposer => $"{CommandReview.Name(Kind)} 제안",
        // 이전 저장에서는 명령에 찬성한 장수도 제안자로 기록했다.
        MarchReason.Proposal or MarchReason.PolicySupport => CommandReview.Policy(Kind, true),
        MarchReason.Mediation => "무소속 장수의 중재",
        MarchReason.Answer => "주인공의 직접 응답",
        MarchReason.Approval => "출진 건의 승인",
        MarchReason.Superior => "병력 우세", MarchReason.Exposed => "수비 병력 부족",
        MarchReason.Governor => "태수의 수비 책임", MarchReason.Expansion => "영토 확장",
        MarchReason.Stability => "현상 유지", MarchReason.Bold => "과감한 진군 선호",
        MarchReason.Cautious => "신중한 진군 선호", MarchReason.Close => "가족·결의·상생 관계",
        MarchReason.Compatible => "제안자와 뜻이 맞음", MarchReason.Distant => "제안자와 불화",
        MarchReason.Release => "석방의 은혜", MarchReason.Grudge => "가족을 처형한 원한",
        MarchReason.Ambition => "전공과 세력 확장 우선",
        MarchReason.Consolidation => "진출보다 내실 우선",
        MarchReason.DutyBound when Kind==CouncilKind.March => "수비와 장졸의 안전 중시",
        MarchReason.DutyBound when Kind==CouncilKind.Conscription => "민심과 백성의 생업 중시",
        MarchReason.DutyBound => "공작보다 신의 중시",
        MarchReason.Expediency => "명분보다 실리 우선",
        MarchReason.DreamAim => "자신의 꿈에 따른 우선순위",
        MarchReason.Rescue => "구조받은 은혜", MarchReason.Betrayal => "배신당한 기억",
        MarchReason.Humane when Kind == CouncilKind.Sabotage => "파괴 공작으로 민가가 피해를 볼 우려",
        MarchReason.Humane when Kind == CouncilKind.Agitation => "선동으로 백성의 생계가 흔들릴 우려",
        MarchReason.Recovery => "세력 멸망 뒤 재건", MarchReason.Humane => "병력 손실 우려",
        MarchReason.Trust => "쌓인 신뢰", MarchReason.Bloc => "파벌의 공동 입장",
        MarchReason.Strategist => "책사의 계략 검토를 따름",
        MarchReason.Military => "군사 담당의 판단을 따름",
        MarchReason.Administration => "내정 담당의 판단을 따름",
        MarchReason.Diplomacy => "교섭 담당의 판단을 따름",
        MarchReason.Alliance => "교섭 담당으로서 파벌 간 연대를 주선함",
        MarchReason.HeirSupport => "후계자로 지지하는 장수의 건의",
        MarchReason.Directive => "파벌 정책과 자문회 지시, 일파 간 교섭",
        MarchReason.Silence => "평정에서 거듭 침묵한 데 대한 평가",
        MarchReason.HeirRival => "후계 경쟁자의 건의 견제",
        MarchReason.Discontent => "파벌의 누적된 불만", MarchReason.Confidence => "파벌의 정책 신뢰",
        MarchReason.Expense => "군자금 부족", MarchReason.Unrest => "민심 불안",
        MarchReason.Priority or MarchReason.Risk => CommandReview.Policy(Kind, false),
        MarchReason.Overruled => "이전 강행에 대한 반감", _ => "뚜렷한 근거 없음"
    };

    public bool Divided => Votes.Any(v => v.Side > 0) && Votes.Any(v => v.Side < 0);
}

internal sealed record LeadershipOffer(ushort Hero, LeaderScore Score, ushort Deputy, LeaderScore DeputyScore,
    bool Succession);

internal sealed partial record MarchBloc(byte Force, MarchDemand Demand, ushort Focus, ushort Leader, ushort[] Members,
    int Start = 0, int Weight = 0, int Total = 0, int Satisfaction = 0, LeaderScore? Election = null,
    LeadershipOffer? Offer = null, PersonnelCase? Personnel = null, LeadershipContest? Contest = null,
    FactionDecision[]? Decisions = null, AdvisoryBoard? Board = null, FactionGoal? Goal = null,
    SuccessionCamp? Camp = null, LordChange? LastChange = null, BoardPolitics? Internal = null,
    AdvisorActivity[]? Activity = null,Federation? Union=null,FactionPower? Power=null,int ChronicleId=0)
{
    internal int SuccessionEffect(int date) => LastChange is { } c && date-c.Date is >= 0 and < 6 ? c.Effect : 0;

    internal int HeirBias(ushort proposer)
    {
        if (Camp is not { Support: > 0 } camp || camp.Leader != Leader) return 0;

        var candidate=camp.Candidates.FirstOrDefault(c=>c.Id==proposer);
        if (candidate==null) return 0;
        if (camp.Support==proposer) return candidate.Courted ? 2 : 1;

        return candidate.Disgraced ? -2 : -1;
    }

    internal int Side => Demand is MarchDemand.Advance or MarchDemand.BackProposer ? 1 : -1;
    internal bool Concerns(MarchIssue issue) => Force == issue.Force &&
        (issue.Motion is { } motion ? motion.Leaders.Any(Members.Contains) :
        Demand is MarchDemand.Advance or MarchDemand.Guard
            ? Focus == issue.Origin ||
            issue.Kind != CouncilKind.March && issue.Votes.Any(v => Members.Contains(v.Officer))
            : Focus == issue.Proposer);
    internal double Influence => Total == 0 ? 0 : 100.0 * Weight / Total;
    internal bool Dominant => Members.Length>=5 && Influence>=55;
}

internal sealed record LeaderScore(decimal Activity, int Role, decimal Office, decimal Grade,
    int Years, decimal Service, decimal Fame, decimal Merit,int SilenceLoss=0)
{
    internal decimal Total => Activity + Role + Office + Grade + Service + Fame + Merit - SilenceLoss;

    internal static LeaderScore Rate(CouncilSeat post, int year, int support, int decisions)
    {
        // 무장정보 0x63e49b와 같은 연차. 사관 연도가 없는 군주에게 가상의 근속을 주지 않는다.
        int years = post.Year == 0 ? 0 : Math.Max(0, year - post.Year + 1);
        return new(decisions == 0 ? 0 : 30m * support / decisions,
            post.Role switch { 1 => 20, 2 => 17, 3 => 14, 4 => 12, 5 => 10, 6 => 8, _ => 0 },
            post.OfficeGrade is >= 4 and <= 9 ? (10 - post.OfficeGrade) * 10m / 6 : 0,
            post.Grade is >= 1 and <= 9 ? (10 - post.Grade) * 10m / 9 : 0,
            years, Math.Min(10, years) * 1.5m,
            Math.Min(10000, (int)Math.Max(post.Civil, post.Martial)) / 1000m,
            Math.Min(30000, (int)post.Merit) / 6000m);
    }
}

internal sealed partial record MarchLedger(int Council, MarchIssue[] Issues, MarchBloc[] Blocs,
    int WithdrawnDate = 0, ushort WithdrawnHero = 0, Dictionary<ushort, int>? ResetAt = null,
    CouncilAid[]? Aid = null, int DiscussionDate = 0, Dictionary<ushort, CouncilSeat>? Posts = null,
    int ProtestDate = 0, ushort ProtestHero = 0, OfficeNotice[]? OfficeNotices = null,
    LordChange[]? LordChanges = null, ushort[]? Approached = null, Accord[]? Treaties = null,
    CouncilSilence? Silence=null, SecretOperation[]? Operations=null, RaidInquiry? Inquiry=null,
    Insider[]? Insiders=null,
    PurgeRecord[]? Purges=null,UprisingResult[]? Uprisings=null,HeirBid[]? HeirBids=null,
    FactionEntry[]? Chronicle=null,FactionEpisode? Episode=null)
{
    internal static readonly MarchLedger Empty = new(0, [], []);

    // 강행한 사람에게만 남는 반감. 같은 달 재시도나 여러 번의 강행으로 수치를 합산하지 않는다.
    internal int Resistance(int date, byte force, ushort proposer, ushort member)
    {
        int value = 0;
        foreach (var issue in Issues)
        {
            int age = date - issue.Date;
            if (age is < 1 or > 6 || issue.Choice != MarchOverride.Force ||
                issue.Proposer != proposer || issue.Force != force) continue;

            int remaining = issue.Penalty - (age > 3 ? 1 : 0);
            if (remaining > value && issue.Votes.Any(v => v.Officer == member && v.Side < 0))
                value = remaining;
        }

        return value;
    }

    // 1은 전진, -1은 수비. 인연에 의한 표는 해당 제안자에 대한 요구로만 센다.
    internal static MarchVote Judge(ushort id, Profile profile, int nature, bool governor, int home, int away,
        int distance, bool close, Reaction relation, int memory, bool rebuilding, MarchDemand bloc = MarchDemand.None,
        int resistance = 0, int satisfaction = 0, int heirBias = 0, int order = 0,int silence=0,
        CouncilSeat seat=default)
    {
        List<(int Weight, MarchReason Reason, MarchDemand Demand)> reasons = [];
        void Add(int weight, MarchReason reason, MarchDemand demand = MarchDemand.None) =>
            reasons.Add((weight, reason, demand));
        if (home <= away)
            Add(governor ? -6 : -3, governor ? MarchReason.Governor : MarchReason.Exposed, MarchDemand.Guard);
        else if (home >= 2L * away) Add(2, MarchReason.Superior, MarchDemand.Advance);
        if (rebuilding) Add(-3, MarchReason.Recovery, MarchDemand.Guard);
        if (resistance > 0) Add(-resistance, MarchReason.Overruled, MarchDemand.OpposeProposer);
        if (silence!=0)
            Add(silence,MarchReason.Silence,silence>0 ? MarchDemand.BackProposer : MarchDemand.OpposeProposer);

        int bias = FactionPolicy.Bias(satisfaction);
        if (order!=0) Add(order,MarchReason.Directive,order>0 ? MarchDemand.Advance : MarchDemand.Guard);
        if (heirBias != 0) Add(heirBias,heirBias > 0 ? MarchReason.HeirSupport : MarchReason.HeirRival,
            heirBias > 0 ? MarchDemand.BackProposer : MarchDemand.OpposeProposer);
        if (bias != 0) Add(bias, bias < 0 ? MarchReason.Discontent : MarchReason.Confidence,
            bias < 0 ? MarchDemand.Guard : MarchDemand.Advance);
        if (bloc != MarchDemand.None)
            Add(bloc is MarchDemand.Guard or MarchDemand.OpposeProposer ? -1 : 1, MarchReason.Bloc, bloc);
        if (relation.Reason == Recollection.Grudge && relation.Other == id)
            Add(-5 + Math.Sign(relation.Trust + 10), MarchReason.Grudge, MarchDemand.OpposeProposer);
        else if (relation.Reason == Recollection.Release && relation.Other == id)
            Add(3 + Math.Sign(relation.Trust - 4), MarchReason.Release, MarchDemand.BackProposer);
        else if (relation.Reason == Recollection.Betrayal && relation.Other == id)
            Add(-5 + Math.Sign(relation.Trust + 8), MarchReason.Betrayal, MarchDemand.OpposeProposer);
        else if (relation.Reason == Recollection.Rescue && relation.Other == id)
            Add(4 + Math.Sign(relation.Trust - 6), MarchReason.Rescue, MarchDemand.BackProposer);
        else if (close) Add(2, MarchReason.Close, MarchDemand.BackProposer);
        else if (relation.Trust > 0) Add(1, MarchReason.Trust, MarchDemand.BackProposer);
        else if (distance <= 12) Add(1, MarchReason.Compatible, MarchDemand.BackProposer);
        else if (distance >= 60) Add(-1, MarchReason.Distant, MarchDemand.OpposeProposer);
        if (profile.Dream is 3 or 4) Add(2, MarchReason.Expansion, MarchDemand.Advance);
        if (profile.Dream is 7 or 8 or 10) Add(-2, MarchReason.Stability, MarchDemand.Guard);
        if (nature is 1 or 2) Add(1, MarchReason.Bold, MarchDemand.Advance);
        if (nature is 4 or 5) Add(-1, MarchReason.Cautious, MarchDemand.Guard);
        if (profile.Good >= 40 && home < 2L * away) Add(-1, MarchReason.Humane, MarchDemand.Guard);

        var opinion=seat.Opinion(CouncilKind.March,home<2L*away || rebuilding,profile.Dream);
        if (opinion.Weight!=0)
            Add(opinion.Weight,opinion.Reason,opinion.Weight>0 ? MarchDemand.Advance : MarchDemand.Guard);
        int side = Math.Sign(reasons.Sum(r => r.Weight));
        var ranked = reasons.OrderByDescending(r => Math.Abs(r.Weight)).ToArray();
        var first = ranked.FirstOrDefault(r => side == 0 || Math.Sign(r.Weight) == side);
        var second = ranked.FirstOrDefault(r =>
            r != first && (side != 0 || Math.Sign(r.Weight) != Math.Sign(first.Weight)));

        return new(id, side, side == 0 ? MarchDemand.None : first.Demand, first.Reason, second.Reason,
            memory) { OrderWeight=order };
    }

    private IEnumerable<(ushort Id, LeaderScore Score)> Rank(MarchBloc bloc, MarchIssue[] core, int stamp,
        Dictionary<ushort, CouncilSeat>? seats)
    {
        var support = new Dictionary<ushort, int>();
        foreach (var issue in core)
            foreach (var vote in issue.Votes)
                if (vote.Demand == bloc.Demand)
                    support[vote.Officer] = support.GetValueOrDefault(vote.Officer) + 1;
        return bloc.Members.Select(id =>
        {
            var seat=seats?.GetValueOrDefault(id) ?? default;
            if (Purges?.Any(p=>p.Force==bloc.Force && p.Motion.Action==PurgeAction.Petition &&
                p.Motion.Target==id && p.Passed && p.Date>stamp-6)==true)
                seat=seat with { OfficeGrade=0 };

            return (Id:id,Score:LeaderScore.Rate(seat,(stamp-1)/12,support.GetValueOrDefault(id),core.Length) with
                { SilenceLoss=(Silence?.Penalty(id,bloc.Force) ?? 0) switch { 2=>8,3=>12,_=>0 } });
        })
            .OrderByDescending(c => c.Score.Total).ThenByDescending(c => c.Score.Activity)
            .ThenByDescending(c => c.Score.Years).ThenBy(c => c.Id);
    }

    private MarchBloc Elect(MarchBloc bloc, MarchIssue[] core, int stamp,
        Dictionary<ushort, CouncilSeat>? seats, ushort hero, bool succession)
    {
        var ranked = Rank(bloc, core, stamp, seats).Take(2).ToArray();
        var first = ranked[0];
        if (first.Id != hero)
            return bloc with { Leader = first.Id, Election = first.Score, Offer = null };

        return bloc with { Leader = 0, Election = null,
            Offer = new(hero, first.Score, ranked[1].Id, ranked[1].Score, succession) };
    }

    internal MarchLedger Answer(LeadershipOffer offer, bool accept)
    {
        int index = Array.FindIndex(Blocs, b => ReferenceEquals(b.Offer, offer));
        if (index < 0) return this;

        var updated = (MarchBloc[])Blocs.Clone();
        updated[index] = updated[index] with { Leader = accept ? offer.Hero : offer.Deputy,
            Election = accept ? offer.Score : offer.DeputyScore, Offer = null };
        return this with { Blocs = updated };
    }

    internal static int OppositionRounds(IEnumerable<MarchIssue> core, ushort id, int side) =>
        core.Select(i => (i.Council, Vote: i.Votes.FirstOrDefault(v => v.Officer == id)))
            .Where(x => x.Vote != null).GroupBy(x => x.Council).TakeLast(3).Reverse()
            .TakeWhile(r => r.All(x => x.Vote!.Side == -side)).Count();

    // 평정이 끝난 뒤에만 이탈을 판정한다. 같은 평정에서 찬반이 섞이면 연속 반대로 세지 않는다.
    internal MarchLedger Reorganize(int stamp, Dictionary<ushort, CouncilSeat> seats, ushort hero = 0)
    {
        var reset = ResetAt is null ? new Dictionary<ushort, int>() : new(ResetAt);
        var retained = new List<MarchBloc>(Blocs.Length);
        var relevant = new List<int>();
        var rounds = new Dictionary<int, int>();
        var opposed = new List<bool>();

        foreach (var bloc in Blocs)
        {
            relevant.Clear();
            for (int i = Math.Max(0, bloc.Start); i < Issues.Length; i++)
                if (bloc.Concerns(Issues[i])) relevant.Add(i);
            var members = new List<ushort>(bloc.Members.Length);
            int limit = bloc.Working(Duty.Unity) ? 3 : 2;

            // 정기평정에서 수장 교체를 요구할 장수는 심의 전에 자동 이탈시키지 않는다.
            bool Present(ushort id)=>seats.TryGetValue(id,out var s) && s.Force==bloc.Force;
            ushort[] dissent=stamp%3==1 && bloc.Leader!=0 && Present(bloc.Leader)
                ? bloc.Members.Where(id=>bloc.Regard(id)<=-2 && Present(id)).ToArray() : [];
            bool hearing=dissent.Length>=2 && dissent.Any(id=>bloc.Regard(id)==-3);

            foreach (ushort id in bloc.Members)
            {
                if (!Present(id))
                {
                    reset[id] = Issues.Length;
                    continue;
                }

                int settled=bloc.Internal?.Opinions.GetValueOrDefault(id) is { Cause:BoardCause.Settled } o
                    ? o.Date : 0;
                if (!(hearing && dissent.Contains(id)) && HasOpposed(id, settled))
                    reset[id] = Issues.Length;
                else members.Add(id);
            }

            // 처음 투표한 평정 순서를 지킨다. 한 평정에 찬반이 섞이면 연속 반대에서 제외한다.
            bool HasOpposed(ushort id, int settled)
            {
                rounds.Clear();
                opposed.Clear();
                int first = reset.GetValueOrDefault(id);

                foreach (int index in relevant)
                {
                    if (index < first) continue;

                    var issue = Issues[index];
                    if (issue.Council <= 0 || issue.Council < settled || issue.Council >= stamp) continue;

                    foreach (var vote in issue.Votes)
                    {
                        if (vote.Officer != id) continue;

                        bool against = vote.Side == -bloc.Side;
                        if (rounds.TryGetValue(issue.Council, out int slot))
                            opposed[slot] &= against;
                        else
                        {
                            rounds.Add(issue.Council, opposed.Count);
                            opposed.Add(against);
                        }

                        break;
                    }
                }

                return opposed.Count >= limit && opposed[^1] && opposed[^2] && (limit == 2 || opposed[^3]);
            }

            if (members.Count < 2)
            {
                foreach (var id in members) reset[id] = Issues.Length;
                continue;
            }

            // 이전 분기 수장과 거점으로 먼저 마감한다. 이후의 인사이동은 다음 분기에 적용한다.
            var next = bloc with { Members = members.ToArray(), Contest = null,
                Goal = bloc.Goal?.Close(bloc,Issues,stamp) ?? FactionGoal.Start(stamp,Issues.Length) };
            if (bloc.Offer is { } pending && members.Contains(pending.Hero) && members.Contains(pending.Deputy))
            {
                if (pending.Hero != hero)
                    next = next with { Leader = pending.Hero, Election = pending.Score, Offer = null };
            }
            else if (!members.Contains(bloc.Leader))
                next = Elect(next, relevant.Select(i => Issues[i]).ToArray(), stamp, seats, hero, true);

            retained.Add(next);
        }

        return (this with { Council = stamp, Blocs = retained.ToArray(), ResetAt = reset,
            Approached = stamp == Council ? Approached : null }).Measure(seats);
    }

    internal int PolicyScore(MarchBloc bloc)
    {
        int score = 0, count = 0;
        for (int i = Issues.Length - 1; i >= Math.Max(0, bloc.Start) && count < 3; i--)
        {
            if (Issues[i].Proceeded is not bool proceeded || !bloc.Concerns(Issues[i])) continue;
            score += proceeded == (bloc.Side > 0) ? 1 : -1;
            count++;
        }

        return score;
    }

    internal MarchLedger Measure(Dictionary<ushort, CouncilSeat> seats)
    {
        if (Blocs.Length == 0) return this;

        var totals = new Dictionary<byte, (int Weight, ushort Lord, int Offices)>();
        foreach (var (id, seat) in seats)
        {
            var total = totals.GetValueOrDefault(seat.Force);
            total.Weight += seat.Weight;
            if (seat.Role == 1 && total.Lord == 0) total.Lord = id;
            if (seat.Role is >= 2 and <= 6) total.Offices++;
            totals[seat.Force] = total;
        }

        return this with { Blocs =
            Blocs.Select(AdvisoryBoard.Reconcile).Select(BoardPolitics.Reconcile).Select(b => b with
        {
            Union=b.Union is { } union && union.Chief==b.Leader && b.Members.Contains(union.Deputy) ? union : null,
            Weight = b.Members.Sum(id => seats.TryGetValue(id, out var s) && s.Force == b.Force ? s.Weight : 0),
            Total = totals.GetValueOrDefault(b.Force).Weight,
            Satisfaction = Math.Clamp(PolicyScore(b) + (b.Personnel?.Adjustment ?? 0) + (b.Goal?.Adjustment ?? 0)
                + b.SuccessionEffect(Council) + b.BoardMood, -3, 3)
        }).Select(b=>b with
        {
            Power=b.MeasurePower(seats,totals.GetValueOrDefault(b.Force).Lord,
                totals.GetValueOrDefault(b.Force).Offices,Council)
        }).ToArray() };
    }

    internal MarchLedger Add(MarchIssue next, Func<Dictionary<ushort, CouncilSeat>>? roster = null, ushort hero = 0,
        Func<ushort,Profile?>? profile = null)
    {
        int prior = Array.FindIndex(Issues, i => i.Date == next.Date && i.Force == next.Force &&
                            i.Kind == next.Kind && (i.Kind < CouncilKind.Conscription || i.Proposer == next.Proposer) &&
                            (i.Kind != CouncilKind.March ||
                            (i.Origin == next.Origin && i.Target == next.Target)));
        if (prior>=0 && (next.Choice!=MarchOverride.Force || Issues[prior].Choice==MarchOverride.Force)) return this;

        var blocs=Blocs.ToList();
        if (hero!=0 && next.Proposer==hero)
        {
            int index=blocs.FindIndex(b=>b.Leader==hero && b.Force==next.Force);
            if (index>=0) blocs[index]=blocs[index].DecideTrust(next,prior>=0 ? Issues[prior] : null);
        }

        if (prior >= 0)
        {
            var updated = (MarchIssue[])Issues.Clone();
            updated[prior] = next;
            return this with { Issues = updated, Blocs=blocs.ToArray() };
        }

        MarchIssue[] all = [.. Issues, next];
        var taken = blocs.SelectMany(b => b.Members).ToHashSet();

        foreach (var group in next.Votes.Where(v => v.Side != 0).GroupBy(v => v.Demand))
        {
            bool personal = group.Key is MarchDemand.BackProposer or MarchDemand.OpposeProposer;
            ushort focus = personal ? next.Motion?.Focus ?? next.Proposer : next.Origin;
            var positions =
                Enumerable.Range(0, all.Length).Where(n => all[n].Force == next.Force && all[n].Council > 0).ToArray();
            var history = positions.Select(n => all[n]).ToArray();
            if (history.Length < 3) continue;

            var sides = history.Select(i => i.Votes.Where(v => v.Side == group.First().Side)
                .ToDictionary(v => v.Officer)).ToArray();
            // 전체 구성원이 함께 표명한 입장만 센다. 두 쌍의 연대를 이어 붙이지 않는다.
            bool Together(List<ushort> members, ushort candidate)
            {
                int common = 0, demands = 0, first = 0;
                int start = ResetAt == null ? 0 : members.Append(candidate).Max(id => ResetAt.GetValueOrDefault(id));
                bool split = false, repeated = false;
                int required=3;

                for (int k = history.Length - 1; k >= 0; k--)
                {
                    var issue = history[k];
                    if (positions[k] < start) break;

                    var votes = sides[k];
                    if (!votes.TryGetValue(candidate, out var vote) || !members.All(votes.ContainsKey)) continue;

                    common++;
                    if (first == 0) first = issue.Council;
                    repeated |= first != issue.Council;
                    if ((!personal || (issue.Motion?.Focus ?? issue.Proposer) == focus) && vote.Demand == group.Key &&
                        members.All(id => votes[id].Demand == group.Key))
                    {
                        demands++;
                        split |= issue.Divided;
                    }

                    if (common < 3 || !repeated || demands < 2 || !split) continue;

                    // 무소속 장수는 같은 입장을 더 오래 함께해야 자동으로 합류한다.
                    if (required==3 && profile!=null)
                        foreach (var id in members.Append(candidate))
                            if (id!=hero && !taken.Contains(id))
                                required=Math.Max(required,3+Admission.Reluctance(profile(id)?.Dream));
                    if (common >= required) return true;
                }

                return false;
            }

            var available = group.Select(v => v.Officer).Where(id => !taken.Contains(id)).Order().ToList();
            foreach (var bloc in blocs.Where(b =>
                b.Force == next.Force && b.Demand == group.Key && (!personal || b.Focus == focus)).ToArray())
            {
                var members = bloc.Members.ToList();
                if (!members.All(id => group.Any(v => v.Officer == id))) continue;

                foreach (var id in available.ToArray())
                    if (!Exiled(bloc.Leader,id) && Together(members, id))
                    {
                        members.Add(id);
                        available.Remove(id);
                        taken.Add(id);
                    }

                if (members.Count != bloc.Members.Length)
                    blocs[blocs.IndexOf(bloc)] = bloc with { Members = members.ToArray() };
            }

            while (available.Count >= 2)
            {
                var members = new List<ushort> { available[0] };
                available.RemoveAt(0);

                foreach (var id in available.ToArray())
                    if (Together(members, id))
                    {
                        members.Add(id);
                        available.Remove(id);
                    }

                if (members.Count < 2) continue;

                int since = ResetAt == null ? 0 : members.Max(id => ResetAt.GetValueOrDefault(id));
                var core = history.Where((i, k) => positions[k] >= since &&
                    (personal ? (i.Motion?.Focus ?? i.Proposer) == focus
                        : i.Votes.Any(v => members.Contains(v.Officer)))).ToArray();
                blocs.Add(Elect(new(next.Force, group.Key, focus, 0, members.ToArray(), Issues.Length,
                    Goal: FactionGoal.Start(next.Date,all.Length)),
                    core, next.Date, roster?.Invoke(), hero, false));
                taken.UnionWith(members);
            }
        }

        return this with { Issues = all, Blocs = blocs.ToArray() };
    }

    internal byte[] Pack()
    {
        using var buffer = new MemoryStream();
        using (var zip = new BrotliStream(buffer, CompressionLevel.Fastest, true))
        {
            // 평정과 토론 날짜만 있으면 전체 파벌 자료형의 변환 정보를 만들 필요가 없다.
            if (Issues.Length == 0 && Blocs.Length == 0 &&
                this == (Empty with { Council = Council, DiscussionDate = DiscussionDate, Issues = Issues,
                    Blocs = Blocs }))
            {
                using var writer = new Utf8JsonWriter(zip);
                writer.WriteStartObject();
                writer.WriteNumber(nameof(Council), Council);
                writer.WriteNumber(nameof(DiscussionDate), DiscussionDate);
                writer.WriteStartArray(nameof(Issues));
                writer.WriteEndArray();
                writer.WriteStartArray(nameof(Blocs));
                writer.WriteEndArray();
                writer.WriteEndObject();
            }
            else JsonSerializer.Serialize(zip, this);
        }

        return buffer.ToArray();
    }

    internal static MarchLedger Restore(byte[]? bytes)
    {
        if (bytes is null) return Empty;

        using var zip = new BrotliStream(new MemoryStream(bytes), CompressionMode.Decompress);
        var book = JsonSerializer.Deserialize<MarchLedger>(zip);
        if (book is not { Issues: not null, Blocs: not null } ||
            !book.ValidChronicle() ||
            book.Issues.Any(i => i?.Votes is null || !Enum.IsDefined(i.Debate) || !Enum.IsDefined(i.Choice) ||
                !Enum.IsDefined(i.GovernorAction) || !Enum.IsDefined(i.Kind) || i.Story >= 8 || i.ChoiceIndex > 2 ||
                (i.Choice == MarchOverride.Force ? i.Penalty is < 1 or > 3 : i.Penalty != 0) ||
                i.Votes.Any(v => v is null || v.Side is < -1 or > 1) ||
                i.Votes.DistinctBy(v => v.Officer).Count() != i.Votes.Length) ||
            book.Issues.Any(i => i.Motion is { } m && (i.Kind != CouncilKind.Discussion ||
                m.Leaders is not { Length: > 0 } || !Enum.IsDefined(m.Action) || !Enum.IsDefined(m.Demand) ||
                m.Demand == MarchDemand.None || m.Leaders.Any(id => !i.Votes.Any(v => v.Officer == id)))) ||
            book.Blocs.Any(b => b?.Members is null || b.Members.Length < 2 || b.Members.Contains((ushort)0) ||
                b.Board is { } board && !board.Valid(b) ||
                b.Power is { } power && !power.Valid(b,book.Council) ||
                b.Union is { } union && (union.Date<=0 || union.Date>book.Council || union.Chief!=b.Leader ||
                    union.Chief==0 || union.Deputy==union.Chief || !b.Members.Contains(union.Deputy)) ||
                b.Internal is { } politics && !politics.Valid(b) ||
                b.Activity is { } rows && (rows.Length > 4 || rows.Any(a => a == null ||
                    CouncilAdvisors.Office(a.Kind) < 0 || !Enum.IsDefined(a.Result) || a.Count is < 0 or > 2 ||
                    (a.Result == DutyResult.Persuaded) != (a.Count > 0))) ||
                b.Camp is { } camp && !camp.Valid() ||
                b.LastChange is { } change && (change.Force != b.Force || !change.Valid()) ||
                b.Goal is { } goal && (goal.Quarter < 0 || goal.Quarter > ushort.MaxValue * 4 + 3 ||
                    goal.First < b.Start || goal.First > book.Issues.Length || goal.Elapsed is < 0 or > 3 ||
                    goal.Wins < 0 || goal.Losses < 0 || (long)goal.Wins + goal.Losses > goal.Elapsed ||
                    !Enum.IsDefined(goal.Previous)) ||
                b.Contest is { } contest && !contest.Valid(b) ||
                b.Decisions is { } decisions && (decisions.Length > 3 || decisions.Any(d =>
                    d == null || (uint)d.Index >= book.Issues.Length || book.Issues[d.Index].Force != b.Force ||
                    d.Aligned < 0 || d.Voters < d.Aligned || d.Change is < -6 or > 6)) ||
                b.Personnel is { } grievance && (!Enum.IsDefined(grievance.Reply) ||
                    grievance.Adjustment is < -3 or > 3 ||
                    grievance.Candidate != 0 && !b.Members.Contains(grievance.Candidate)) ||
                (b.Offer is { } o ? b.Leader != 0 || b.Election != null || o.Hero == o.Deputy ||
                    !b.Members.Contains(o.Hero) || !b.Members.Contains(o.Deputy) || o.Score == null ||
                    o.DeputyScore == null
                    : !b.Members.Contains(b.Leader)) ||
                b.Start < 0 || b.Start > book.Issues.Length || b.Satisfaction is < -3 or > 3 ||
                b.Weight < 0 || b.Weight > b.Total) ||
            book.Treaties is { } links && (links.Any(t=>t==null || !t.Valid(book.Council)) ||
                links.DistinctBy(t=>(t.Force,t.A,t.B)).Count()!=links.Length) ||
            book.Silence is { } silence && !silence.Valid() ||
            book.Inquiry is { } inquiry && !inquiry.Valid() ||
            book.Episode is { } episode && !episode.Valid(book.Council) ||
            book.HeirBids is { } bids && (bids.Any(a=>a==null || !a.Valid(book.Council)) ||
                bids.DistinctBy(a=>(a.Date,a.Force,a.Leader)).Count()!=bids.Length) ||
            book.Uprisings is { } revolts && (revolts.Any(r=>r==null || !r.Valid(book.Council)) ||
                revolts.DistinctBy(r=>(r.Date,r.Chief)).Count()!=revolts.Length) ||
            book.Purges is { } purges && (purges.Any(p=>p==null || !p.Valid(book.Council)) ||
                purges.DistinctBy(p=>(p.Date,p.Force,p.Actor)).Count()!=purges.Length) ||
            book.Insiders is { } spies && (spies.Any(i=>i==null || !i.Valid(book.Council)) ||
                spies.DistinctBy(i=>(i.Date,i.Force,i.Source)).Count()!=spies.Length) ||
            book.Operations is { } ops && (ops.Any(o=>o==null || !o.Valid(book.Council)) ||
                ops.DistinctBy(o=>(o.Date,o.Force,o.Actor)).Count()!=ops.Length) ||
            book.Approached?.Any(id => id == 0) == true ||
            book.LordChanges?.Any(c => c == null || !c.Valid()) == true ||
            book.OfficeNotices?.Any(n => n == null || n.Date <= 0 || n.Officer == 0) == true ||
            book.ResetAt?.Values.Any(n => n < 0 || n > book.Issues.Length) == true ||
            book.Blocs.SelectMany(b => b.Members).Distinct().Count() != book.Blocs.Sum(b => b.Members.Length))
            throw new InvalidDataException("잘못된 출진 논의 기록입니다.");

        // 구판의 결정은 최근 결정에만 남기고 장기 목표에는 소급하지 않는다.
        if (book.Council > 0 && book.Blocs.Any(b => b.Goal == null))
            book = book with { Blocs = book.Blocs.Select(b => b.Goal != null ? b :
                b with { Goal = FactionGoal.Start(book.Council,book.Issues.Length) }).ToArray() };

        return book.PruneAccords();
    }
}
