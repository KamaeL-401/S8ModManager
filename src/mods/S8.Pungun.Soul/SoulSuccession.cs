using S8.Scripting;

namespace S8.Soul;

internal enum LeadershipResult { Stay, Transfer, Split }

internal sealed record LeadershipContest(ushort Candidate, LeaderScore CandidateScore, LeaderScore IncumbentScore,
    bool Resists, ushort[] Followers, bool Revolt=false)
{
    internal bool Valid(MarchBloc bloc) => bloc.Offer == null && Candidate != bloc.Leader &&
        bloc.Members.Contains(Candidate) && CandidateScore != null && IncumbentScore != null &&
        Followers != null && (!Revolt || Resists && Followers.Length>=2) &&
        Followers.Contains(Candidate) && !Followers.Contains(bloc.Leader) &&
        Followers.Distinct().Count() == Followers.Length && Followers.All(bloc.Members.Contains);

    internal bool CanSplit(MarchBloc bloc) => Followers.Length >= 2 && bloc.Members.Length - Followers.Length >= 2;

    internal LeadershipResult Debate(ushort hero, MarchDebate result) =>
        (hero == Candidate ? result == MarchDebate.Won : result == MarchDebate.Lost)
            ? LeadershipResult.Transfer : LeadershipResult.Stay;
}

internal sealed partial record MarchLedger
{
    private const int IncumbentBonus = 10, RequiredLead = 10;

    internal MarchLedger ReviewLeaders(MarchLedger prior, Dictionary<ushort, CouncilSeat> seats, ushort hero,
        Func<ushort, ushort, int> affinity)
    {
        if (prior.Council == Council) return this;

        var next = this;
        foreach (var original in Blocs)
        {
            var bloc=next.Blocs.First(b=>b.Leader==original.Leader);
            // 이번에 공석을 채웠거나 최초 추대를 기다리는 파벌은 다시 뽑지 않는다.
            if (bloc.Leader == 0 || bloc.Contest != null || !prior.Blocs.Any(b => b.Leader == bloc.Leader)) continue;

            var core = Issues.Skip(bloc.Start).Where(bloc.Concerns).ToArray();
            var ranked = Rank(bloc, core, Council, seats).ToArray();
            var dissent = ranked.Where(x => bloc.Regard(x.Id)<=-2).ToArray();
            bool revolt = dissent.Length>=2 && dissent.Any(x=>bloc.Regard(x.Id)==-3);
            var candidate = revolt ? dissent[0] : ranked[0];
            if (candidate.Id == bloc.Leader) continue;

            var incumbent = ranked.First(x => x.Id == bloc.Leader).Score;
            int challenge=candidate.Id==hero ? 0 : seats.GetValueOrDefault(candidate.Id).Defection;
            if (!revolt &&
                candidate.Score.Total + challenge < incumbent.Total + IncumbentBonus + RequiredLead) continue;

            // 친분 차이에 이탈 성향을 더하고 중립인 무관계 장수는 활동 실적을 본다.
            List<ushort> followers = [candidate.Id];
            int loyal = 0;

            foreach (ushort id in bloc.Members)
            {
                if (id == candidate.Id || id == bloc.Leader) continue;

                int old = affinity(id, bloc.Leader), fresh = affinity(id, candidate.Id);
                int shift=id==hero ? 0 : seats.GetValueOrDefault(id).Defection;
                if (revolt ? bloc.Regard(id)<=-2 || bloc.Regard(id)==-1 && fresh+shift>old && fresh>0
                           : fresh+shift > old ||
                           shift==0 && fresh == 0 && old == 0 && candidate.Score.Activity > incumbent.Activity)
                    followers.Add(id);
                else if (old > 0) loyal++;
            }

            int tie = affinity(bloc.Leader, candidate.Id);
            bool resists = revolt || tie < 0 || tie == 0 && (loyal > 0 || bloc.Satisfaction < 0 ||
                incumbent.Activity >= candidate.Score.Activity);
            var contest =
                new LeadershipContest(candidate.Id, candidate.Score, incumbent, resists, followers.ToArray(),revolt);
            var pending = bloc with { Contest = contest };
            var updated = (MarchBloc[])next.Blocs.Clone();
            updated[Array.IndexOf(updated, bloc)] = pending;
            next = next with { Blocs = updated };
            if (hero == candidate.Id || hero == bloc.Leader) continue;

            var result = !resists ? LeadershipResult.Transfer :
                contest.CanSplit(bloc) ? LeadershipResult.Split :
                followers.Count * 2 > bloc.Members.Length ? LeadershipResult.Transfer : LeadershipResult.Stay;
            next = next.ResolveLeadership(pending, result, seats);
        }

        return next;
    }

    internal MarchLedger ResolveLeadership(MarchBloc bloc, LeadershipResult result,
        Dictionary<ushort, CouncilSeat> seats)
    {
        if (bloc.Contest is not { } c) return this;

        int index = Array.FindIndex(Blocs, b => ReferenceEquals(b.Contest, c));
        if (index < 0) return this;

        bloc = Blocs[index];
        var updated = Blocs.ToList();
        if (result == LeadershipResult.Split)
        {
            if (!c.CanSplit(bloc)) return this;

            var remaining = bloc.Members.Except(c.Followers).ToArray();
            var grievance = bloc.Personnel;
            bool moves = grievance is { Candidate: > 0 } && c.Followers.Contains(grievance.Candidate);

            updated[index] = bloc with { Members = remaining, Contest = null, Election = c.IncumbentScore,
                Activity=bloc.Activity?.Where(row=>remaining.Contains(row.Officer)).ToArray(),
                Personnel = moves ? null : grievance };

            updated.Insert(index + 1, bloc with { Leader = c.Candidate, Members = c.Followers,ChronicleId=0,
                Activity=null,
                Goal = FactionGoal.Start(Council,Issues.Length),
                Camp = null, LastChange = null,
                Contest = null, Election = c.CandidateScore, Personnel = moves ? grievance : null });
        }
        else
            updated[index] = result == LeadershipResult.Transfer
                ? bloc with { Leader = c.Candidate, Election = c.CandidateScore, Contest = null }
                : bloc with { Election = c.IncumbentScore, Contest = null };

        if (result==LeadershipResult.Stay && bloc.Internal is { } state && bloc.Regard(c.Candidate)<=-2)
        {
            var opinions=new Dictionary<ushort,BoardOpinion>(state.Opinions);
            foreach (var id in c.Followers)
                if (opinions.TryGetValue(id,out var o) && o.Trust<=-2)
                    opinions[id]=new(-1,Council,o.Slot,BoardCause.Settled,OfficeTrust:o.OfficeTrust==0 ? 0 : -1);
            updated[index]=updated[index] with { Internal=state with { Opinions=opinions } };
        }

        return (this with { Blocs = updated.ToArray() }).Measure(seats).PruneAccords();
    }
}

internal sealed partial class SoulSession
{
    internal Func<ushort, ushort, int> LeadershipAffinity { get; init; } = (_, _) => 0;
    internal ushort LeadershipHero => marchHero;

    internal void ResolveContest(MarchBloc bloc, LeadershipResult result, byte? city)
    {
        var next = Politics.ResolveLeadership(bloc, result, Roster());
        if (ReferenceEquals(next, Politics)) return;

        if (city.HasValue && result != LeadershipResult.Stay && bloc.Demand is MarchDemand.Advance or MarchDemand.Guard)
            next = next with { Blocs = next.Blocs.Select(b => b.Leader == bloc.Contest!.Candidate
                ? b with { Focus = city.Value } : b).ToArray() };

        SavePolitics(next);
    }
}

public sealed partial class SoulMod
{
    private void DiscussLeadership(SoulSession current, MarchBloc bloc, LeadershipContest contest)
    {
        ushort hero = current.LeadershipHero;
        bool nominated = hero == contest.Candidate;
        ushort rival = nominated ? bloc.Leader : contest.Candidate;
        if (current.Seat(hero)?.Force != bloc.Force || current.Seat(rival)?.Force != bloc.Force) return;

        if (!nominated && contest.Revolt)
        {
            HearDissent(current,bloc,contest);
            return;
        }

        ushort witness = bloc.Members.FirstOrDefault(id => id != hero && id != rival);
        ushort speaker = witness == 0 ? rival : witness;
        bool polite = ExchangeCommand.Speech(speaker, hero) == SpeechLevel.Up;
        bool rivalPolite = ExchangeCommand.Speech(rival, hero) == SpeechLevel.Up;
        string opening = nominated && witness == 0 && contest.Resists
            ? polite ? "직접 앞장서실 생각이라고 들었습니다.\n정녕 제가 물러나기를 바라십니까?"
                     : "이제 그대가 앞장서겠다는 말이 들리던데,\n정녕 그럴 생각이오?"
            : nominated
            ? polite ? "요즘 평정에서 뜻을 모을 때마다 다들 먼저 의견을 여쭙더군요.\n이제 저희를 이끌어 주시겠습니까?"
                     : "다들 그대의 뜻을 먼저 묻더군.\n이제 그대가 우리를 이끌어 주겠소?"
            : witness == 0
                ? polite ? "이번에는 제가 앞장서 보려 합니다.\n허락해 주시겠습니까?"
                : "이제는 내가 앞장서고 싶소.\n그대 생각은 어떻소?"
                : polite ? $"이번에는 {OfficerName(rival)} 공을 앞세우자는 의견이 나왔습니다.\n어찌하시겠습니까?"
                         : $"이번에는 {OfficerName(rival)} 공을 앞세우자는 말이 있소.\n그대 뜻은 어떻소?";
        if (contest.Revolt)
            opening = polite ? "수장에게 등을 돌린 이들이 모였습니다.\n이제 그분 대신 저희를 이끌어 주시겠습니까?"
                : "수장을 바꾸자는 이들이 그대를 찾고 있소.\n이제 그대가 나서 주겠소?";
        if (!OfficerDialogue.ShowKeep((speaker, opening))) return;

        int Choose(string prompt, string first, string second, bool split = false)
        {
            try
            {
                return split ? TalkChoice.Ask(prompt, first, second, "따로 나선다") :
                    TalkChoice.Ask(prompt, first, second);
            }
            catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi) { return -1; }
        }

        bool canSplit = contest.CanSplit(bloc);
        int choice = nominated ? Choose("동료들의 추대를 받아들이시겠습니까?", "수락한다", "사양한다")
            : Choose("수장 자리를 넘기시겠습니까?", "물러난다", "설전한다", canSplit);
        if (choice < 0) return;

        bool standDown = nominated && choice == 1;
        if (nominated && choice == 0 && contest.Resists)
        {
            if (!OfficerDialogue.ShowKeep((rival, rivalPolite
                ? "그간 저와 뜻을 함께한 이들도 있습니다.\n무슨 까닭으로 제가 물러나야 합니까?"
                : "아직 나를 따르는 이들이 있소.\n그대가 앞장서야 하는 까닭을 듣고 싶소."))) return;

            choice = Choose("현 수장이 교체에 반대합니다.", "물러선다", "설전한다", canSplit);
            if (choice < 0) return;

            standDown = choice == 0;
        }

        var debate = MarchDebate.None;
        var result = standDown ? LeadershipResult.Stay : choice switch
        {
            0 => LeadershipResult.Transfer,
            2 => LeadershipResult.Split,
            _ => LeadershipResult.Stay
        };

        if (!standDown && choice == 1)
        {
            OfficerDialogue.Show((hero, "누가 앞장서야 할지, 이 자리에서 서로의 뜻을 밝혀 봅시다."));
            debate = current.CouncilBridge.DebateCommand(hero, rival);
            result = contest.Debate(hero, debate);
        }

        var before = current.Politics;
        current.ResolveContest(bloc, result, World.TryGetOfficer(contest.Candidate)?
            .GetComponent<OfficerAffiliationComponent>()?.Read().CityId);
        if (ReferenceEquals(before, current.Politics)) return;

        LogPolitics(before);
        string decision = result switch
        {
            LeadershipResult.Split => "분열", LeadershipResult.Transfer => "교체", _ => "유임"
        };

        string outcome = debate switch
        {
            MarchDebate.Won => "주인공 설전 승리", MarchDebate.Lost => "주인공 설전 패배",
            MarchDebate.Unavailable => "설전 불가", MarchDebate.Draw => "설전 무승부",
            _ => standDown ? "후보 사양" : result == LeadershipResult.Split ? "결별" : "승복"
        };

        File.AppendAllText(Path.Combine(Context.ModDirectory, "march-opinions.log"),
            $"수장 논의 · {OfficerName(bloc.Leader)} / {OfficerName(contest.Candidate)} · {outcome} · {decision}\n");
        string ending = result switch
        {
            LeadershipResult.Split => "끝내 뜻이 갈렸군요.\n앞으로는 각자 뜻을 같이하는 이들과 나아갑시다.",
            _ when debate is MarchDebate.Draw or MarchDebate.Unavailable =>
                "오늘은 결론을 짓기 어렵겠군요.\n당분간은 지금대로 합시다.",
            _ when debate == MarchDebate.Won => "내 뜻을 알아주니 고맙소.\n모두의 의견에 귀를 기울이겠소.",
            _ when debate == MarchDebate.Lost =>
                "말씀을 듣고 보니 제가 미처 헤아리지 못한 일이 많군요.\n결과에 따르겠습니다.",
            LeadershipResult.Transfer when nominated => "여러분이 맡겨 주신 만큼 제가 앞장서겠습니다.",
            LeadershipResult.Transfer => "좋소. 이제부터는 그대가 앞장서시오.\n나도 힘을 보태겠소.",
            _ => "앞장서는 일은 지금처럼 맡아 주십시오.\n저는 곁에서 돕겠습니다."
        };

        OfficerDialogue.Show((hero, ending));
    }

    private int LeadershipAffinity(ushort member, ushort leader)
    {
        var a = World.Officer(member);
        var b = World.Officer(leader);

        return a.Relation(b) switch
        {
            OfficerRelation.SwornSibling or OfficerRelation.Spouse => 3,
            OfficerRelation.Enemy => -1,
            _ => a.Stage(b) switch
            {
                IntimacyStage.Devotion => 2, IntimacyStage.Trust => 1, IntimacyStage.Hatred => -1, _ => 0
            }
        };
    }
}
