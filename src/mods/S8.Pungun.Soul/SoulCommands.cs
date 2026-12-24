using S8.Scripting;

namespace S8.Soul;

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<uint, void> setCommands;
    private readonly delegate* unmanaged<uint> takeCommand;
    private readonly delegate* unmanaged<uint*, char*> plotAdvice;
    internal (ushort Speaker, string Text)? PlotAdvice()
    {
        uint id;
        char* line = plotAdvice(&id);
        return line == null ? null : ((ushort)id, new string(line));
    }
    private readonly delegate* unmanaged<uint, uint, MarchDebate> commandDebate;
    internal void SetCommands(uint mask) => setCommands(mask);
    internal uint TakeCommand() => takeCommand();
    internal MarchDebate DebateCommand(ushort hero, ushort speaker) => commandDebate(hero, speaker);
}

internal static class CommandReview
{
    internal static (ushort Speaker, string Text)[] Lines((ushort Speaker, string Text) objection,
        (ushort Speaker, string Text)? advice) =>
        advice is { } line && line != objection ? [objection, line] : [objection];

    internal static bool CanForce(ushort hero, ushort? governor, byte role) =>
        governor == hero || role is 1 or 3;

    // 공용 평정 메뉴와 비트 순서를 맞춘다. 기존 출진과 징병 협력은 별도 사건이다.
    internal static uint Bit(CouncilKind kind) => 1u << (kind - CouncilKind.Conscription);

    internal static bool CanSpeak(MarchVote[] opponents, int voters, bool resting) =>
        !resting && opponents.Length != 0 && (opponents.Length * 4 >= voters ||
            opponents.Any(v => v.First is MarchReason.Betrayal or MarchReason.Overruled));

    internal static MarchIssue Confirm(MarchIssue issue, MarchIssue? approved) =>
        approved != null && approved.Council == issue.Council && approved.Force == issue.Force &&
        approved.Proposer == issue.Proposer && approved.Kind == issue.Kind && approved.Origin == issue.Origin
            ? approved : issue with { Proceeded = true, Speaker = 0 };

    // 간언을 마친 평정에는 철회된 명령만 잠근다. 이전 저장에서 여러 번 철회한 경우도 보존한다.
    internal static uint? RestingMask(MarchLedger book, int date, ushort hero)
    {
        uint? mask = book.ProtestDate == date && book.ProtestHero == hero ? 0u : null;
        foreach (var issue in book.Issues)
        {
            if (issue.Date == date && issue.Motion?.Hero == hero) mask ??= 0;
            if (issue.Date != date || issue.Proposer != hero || issue.Speaker == 0 ||
                (issue.Kind != CouncilKind.March && issue.Kind < CouncilKind.Conscription) ||
                issue.Debate == MarchDebate.Unavailable ||
                (issue.Debate == MarchDebate.None && issue.Choice != MarchOverride.Force)) continue;
            mask ??= 0;
            if (issue.Kind >= CouncilKind.Conscription && issue.Proceeded == false)
                mask |= Bit(issue.Kind) << 16;
        }
        return mask;
    }
    internal static string Name(CouncilKind kind) => kind switch
    {
        CouncilKind.Conscription => "징병", CouncilKind.Technology => "기술", CouncilKind.Technique => "기법",
        CouncilKind.Discord => "이간", CouncilKind.Sabotage => "파괴", CouncilKind.Agitation => "선동",
        CouncilKind.Collusion => "내통", CouncilKind.Ambush => "매복", CouncilKind.Scheme => "비책",
        _ => throw new ArgumentOutOfRangeException(nameof(kind))
    };

    internal static string Policy(CouncilKind kind, bool support) => kind switch
    {
        CouncilKind.Conscription => support ? "징병으로 병력 보충" : "징병보다 다른 군무 우선",
        CouncilKind.Technology => support ? "새 병종과 병기를 편제해 세력 전력 강화" : "기술 개발보다 수비 병력 보충 우선",
        CouncilKind.Technique => support ? "새 기법 습득으로 전술 선택 폭 확대" : "기법 습득보다 수비 병력 보충 우선",
        CouncilKind.Discord => support ? "이간으로 적장과 군주 사이에 불신 조성" : "이간이 발각되면 적의 결속이 강해질 우려",
        CouncilKind.Sabotage => support ? "파괴로 적의 방어력 약화" : "파괴 공작이 발각될 우려",
        CouncilKind.Agitation => support ? "선동으로 적지의 치안 약화" : "선동이 실패해 적의 경계가 강해질 우려",
        CouncilKind.Collusion => support ? "내통으로 적장의 협조 확보" : "내통 상대가 거짓으로 호응할 우려",
        CouncilKind.Ambush => support ? "매복으로 적의 허점 공략" : "매복이 드러나 역습을 받을 우려",
        CouncilKind.Scheme => support ? "비책으로 전세를 유리하게 전환" : "비책을 쓰기에는 시기가 이름",
        _ => throw new ArgumentOutOfRangeException(nameof(kind))
    };

    internal static string Advice(CouncilKind kind, MarchReason reason, SpeechLevel tone, ushort speaker = 0)
    {
        string? office = reason switch
        {
            MarchReason.Strategist => "책사", MarchReason.Military => "군무를 맡은 이",
            MarchReason.Administration => "내정을 맡은 이", MarchReason.Diplomacy => "교섭을 맡은 이",
            _ => null
        };
        string Say(string down, string level, string up) => tone switch
        {
            SpeechLevel.Down => down, SpeechLevel.Level => level, _ => up
        };
        string warning = reason switch
        {
            _ when office != null => Say($"{office}의 말에도 일리가 있지 않은가?", $"{office}의 말도 일리가 있소.", $"{office}의 말을 흘려듣지 마십시오!"),
            MarchReason.Discontent => Say("몇 번을 간해도 우리 뜻은 닿지 않는군.", "우리 뜻이 번번이 묵살되니 답답하오.", "여러 차례 저희 뜻을 외면하셨습니다."),
            MarchReason.Expense => Say("곳간이 비면 장졸에게 줄 녹봉은 어쩔 텐가?", "곳간이 비면 녹봉은 무엇으로 주겠소?", "곳간이 비면 장졸에게 내릴 녹봉조차 모자랍니다."),
            MarchReason.Unrest => Say("민심이 흉흉한데 장정까지 데려갈 셈인가?", "민심이 흉흉한데 장정까지 데려가겠소?", "민심이 흉흉한데 장정까지 데려가면 난이 납니다."),
            MarchReason.Overruled => Say("지난번에도 여러 장수가 나서서 말리지 않았나?", "지난번에도 여럿이 나서서 말리지 않았소?", "지난번에도 여러 장수의 만류를 뿌리치셨습니다."),
            MarchReason.Silence => Say("지난 평정에서 묻던 일부터 답을 듣고 싶네.", "지난 평정에서 묻던 일부터 답해 주시오.", "지난 평정에서 저희가 여쭌 일부터 답해 주십시오."),
            MarchReason.Betrayal => Say("한 번 잃은 믿음을 어찌 말 한마디로 되찾겠나?", "지난 일을 겪고도 다시 믿으란 말이오?", "지난 일을 겪고도 다시 믿으라 하십니까?"),
            MarchReason.Bloc => Say("자네 편이 몇이나 될 것 같은가?", "나만 말리는 게 아니오. 주위를 보시오!", "저만 이러는 게 아닙니다. 주위를 보십시오!"),
            MarchReason.Directive => Say("다들 자네를 꼭 좀 말려 달라더군.", "다들 내게 그대를 말려 달라더군.", "다들 제게 매달리며 꼭 말려 달라 했습니다."),
            MarchReason.HeirRival => Say("벌써 후계라도 정해진 줄 아는가?", "후계도 정하기 전에 그쪽만 밀어주겠소?", "후계도 정해지기 전에 그분만 밀어주실 겁니까?"),
            _ => kind switch
            {
                CouncilKind.Conscription => Say("장정을 다 불러들이면 누가 벼를 거두겠나?", "장정을 다 데려가면 누가 벼를 거두겠소?", "장정까지 불러들이면 누가 벼를 거두겠습니까?"),
                CouncilKind.Technology => Say("새 병기를 만들기 전에 성벽부터 손봐야 하네.", "새 병기를 만들기 전에 성벽부터 손봅시다.", "새 병기를 만들기 전에 성벽부터 보강해야 합니다."),
                CouncilKind.Technique => Say("숙련된 장졸까지 훈련에 매여서야 되겠나?", "숙련된 장졸까지 훈련에 매일 판이오.", "숙련된 장졸까지 훈련에 매이게 됩니다."),
                CouncilKind.Discord => Say("헛소문이 들통나면 적끼리 더 뭉칠 걸세.", "헛소문이 들통나면 적끼리 더 뭉칠 거요.", "헛소문이 들통나면 적의 결속만 다져 줄 겁니다."),
                CouncilKind.Sabotage => Say("불길이 민가로 번지면 백성만 다치네.", "불길이 민가로 번지면 백성만 다치오.", "불길이 민가로 번지면 죄 없는 백성이 다칩니다."),
                CouncilKind.Agitation => Say("백성이 들고일어나면 누가 수습하겠나?", "백성이 들고일어나면 누가 수습하겠소?", "백성이 들고일어나면 누가 수습하겠습니까?"),
                CouncilKind.Collusion => Say("저들이 거짓으로 호응하면 우리 사람만 잃네.", "저들이 거짓으로 호응하면 우리 사람만 잃소.", "저들이 거짓으로 호응하면 우리 쪽만 드러납니다."),
                CouncilKind.Ambush => Say("복병이 들키면 누가 구하러 가겠나?", "복병이 들키면 누가 구하러 가겠소?", "복병이 발각되면 구하러 갈 길마저 막힙니다."),
                _ => Say("벌써 패를 보이면 위급할 때는 어쩔 텐가?", "지금 패를 보이면 위급할 때는 어찌하겠소?", "지금 패를 보이면 위급할 때 쓸 수가 없습니다.")
            }
        };
        string plea = kind switch
        {
            CouncilKind.Conscription => Say("징병은 뒤로 미루게.", "징병은 좀 더 기다립시다.", "부디 징병만은 미뤄 주십시오!"),
            CouncilKind.Technology => Say("기술을 익히는 건 뒤로 미루게.", "기술을 익힐 때가 아니오.", "기술을 익히는 건 나중에 해도 됩니다."),
            CouncilKind.Technique => Say("새 기법은 다음에 익히게.", "새 기법은 다음에 익힙시다.", "새 기법을 익히는 일은 잠시 미루시지요."),
            CouncilKind.Discord => Say("이간이라니, 그만두게!", "이간은 관둡시다.", "이간이라니요! 다시 생각해 주십시오."),
            CouncilKind.Sabotage => Say("파괴 공작은 그만두게.", "파괴 공작은 관두는 게 좋겠소.", "파괴 공작은 거두어 주십시오!"),
            CouncilKind.Agitation => Say("백성을 선동하다니, 그만두게!", "백성을 선동하다니, 당치 않소!", "백성을 선동하는 건 너무 위험합니다!"),
            CouncilKind.Collusion => Say("내통할 자를 믿을 수 있겠나?", "내통이라니, 난 못 믿겠소.", "적과 내통하는 일은 삼가 주십시오."),
            CouncilKind.Ambush => Say("매복은 안 되네.", "매복은 피합시다.", "매복만은 다시 생각해 주십시오."),
            _ => Say("그 비책은 아껴 두게.", "그 비책은 아껴 둡시다.", "그 비책은 아껴 두시지요.")
        };
        return $"{CouncilSpeech.Plea(speaker, kind, tone, plea)}\n{CouncilSpeech.Warning(speaker, kind, reason, tone, office, warning)}";
    }

    internal static MarchVote Vote(CouncilKind kind, ushort id, Profile profile, bool close, Reaction relation,
        MarchDemand alignment, int resistance, bool poor, bool unrest, bool exposed, int satisfaction = 0, int heirBias = 0, int order = 0,int silence=0,
        CouncilSeat seat=default)
    {
        int score = 0;
        MarchReason reason = MarchReason.Priority;
        bool plot = kind >= CouncilKind.Discord;
        bool expansion = profile.Dream is 3 or 4;
        bool cautious = profile.Dream is 7 or 8 or 10;
        if (plot)
        {
            score = (expansion || profile.Dream == 2 ? 1 : 0) - (cautious ? 1 : 0);
            reason = MarchReason.Risk;
            if (kind is CouncilKind.Sabotage or CouncilKind.Agitation && profile.Good >= 30)
                (score, reason) = (score - 2, MarchReason.Humane);
            if (kind is CouncilKind.Discord or CouncilKind.Collusion && profile.Good >= 50) score -= 2;
            if (kind is CouncilKind.Ambush or CouncilKind.Scheme && exposed) score--;
        }
        else if (kind == CouncilKind.Conscription)
        {
            score = (exposed || expansion ? 2 : 0) - (cautious ? 1 : 0);
            if (unrest) (score, reason) = (score - 3, MarchReason.Unrest);
        }
        else
        {
            score = (profile.Dream == 2 || cautious ? 1 : 0) - (exposed ? 2 : 0);
            if (kind == CouncilKind.Technique && expansion) score++;
        }
        if (poor) (score, reason) = (score - 2, MarchReason.Expense);
        if (score == 0 && alignment is MarchDemand.Guard or MarchDemand.Advance)
            reason = MarchReason.Bloc;
        if (alignment == MarchDemand.Guard) score--;
        if (alignment == MarchDemand.Advance) score++;
        int personal = (close ? 2 : 0) + Math.Clamp((int)relation.Trust, -3, 2) - resistance + silence;
        int bias = FactionPolicy.Bias(satisfaction);
        var opinion=seat.Opinion(kind,unrest || poor,profile.Dream);
        int before = score + personal + bias + heirBias + opinion.Weight;
        int side = Math.Sign(before + order);
        if (side == 0) return new(id, 0, MarchDemand.None, MarchReason.None);
        if (Math.Sign(before)!=side)
            return new(id,side,side>0 ? MarchDemand.Advance : MarchDemand.Guard,MarchReason.Directive);
        if (Math.Sign(before-opinion.Weight)!=side)
            return new(id,side,side>0 ? MarchDemand.Advance : MarchDemand.Guard,opinion.Reason);
        score+=opinion.Weight;
        if (Math.Sign(before-silence)!=side || silence*side>0 && Math.Abs(silence)>=Math.Abs(personal))
            return new(id,side,side>0 ? MarchDemand.BackProposer : MarchDemand.OpposeProposer,MarchReason.Silence);
        if (score + personal + bias == 0)
            return new(id, side, side > 0 ? MarchDemand.BackProposer : MarchDemand.OpposeProposer,
                side > 0 ? MarchReason.HeirSupport : MarchReason.HeirRival);
        if (Math.Sign(score + personal) != side)
            return new(id, side, side > 0 ? MarchDemand.Advance : MarchDemand.Guard,
                side > 0 ? MarchReason.Confidence : MarchReason.Discontent);
        if (Math.Sign(personal) == side && Math.Abs(personal) >= Math.Abs(score))
            return new(id, side, side > 0 ? MarchDemand.BackProposer : MarchDemand.OpposeProposer,
                side > 0 ? (close ? MarchReason.Close : MarchReason.Trust) :
                resistance > 0 ? MarchReason.Overruled : MarchReason.Betrayal);
        return new(id, side, side > 0 ? MarchDemand.Advance : MarchDemand.Guard,
            side > 0 && reason != MarchReason.Bloc ? MarchReason.PolicySupport : reason);
    }

    internal static MarchIssue Decide(MarchIssue issue, MarchDebate result, bool force)
    {
        int opposed = issue.Votes.Count(v => v.Side < 0);
        int cost = 1 + (opposed * 2 > issue.Votes.Length - 1 ? 1 : 0) + (result == MarchDebate.Lost ? 1 : 0);
        return issue with { Debate = result, Proceeded = force || result == MarchDebate.Won,
            Choice = force ? MarchOverride.Force : MarchOverride.None, Penalty = force ? (byte)cost : (byte)0 };
    }
}

internal sealed partial class SoulSession
{
    internal void SaveReview(MarchIssue issue)
    {
        var next = Politics.Add(issue, Roster, marchHero, bridge.Get);
        SavePolitics(next.Measure(Roster()));
    }

    internal Reaction CommandRelation(ushort id) =>
        reactions.GetValueOrDefault(id < marchHero ? (id, marchHero) : (marchHero, id));
}

public sealed partial class SoulMod
{
    private bool reviewingCommand;
    private MarchIssue? approvedOrder;

    private void ReviewCommands() => ReviewOrders(null);
    private void CompletedOrder(CouncilOrder order) =>
        ReviewOrders(order == CouncilOrder.Technique ? CouncilKind.Technique : CouncilKind.Scheme);

    private void ReviewOrders(CouncilKind? completed)
    {
        // 입장 보고 중 다시 요청하면 같은 단계가 반복된다. CouncilEntered가 명령창 준비를 요청한다.
        if ((completed == null && World.PlayerReadyPlace != PlayerReadyPlace.CouncilMenu) || reviewingCommand ||
            session is not { NeedsDream: false } current || dreamView != null) return;
        var bridge = current.CouncilBridge;
        uint request = completed is { } done ? CommandReview.Bit(done) : bridge.TakeCommand();
        bridge.SetCommands(0);
        var book = current.Politics;
        if (World.Date is not { } date ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor ||
            actor.GameObject.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, CityId: { } city, RoleId: >= 1 and <= 7 } post) return;
        if (book.Council != date.Year * 12 + date.Month)
        {
            current.OpenCouncil(date, id => World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId);
            book = current.Politics;
        }
        ushort hero = actor.Id;
        uint? withheld = CommandReview.RestingMask(book, book.Council, hero);
        bool resting = withheld.HasValue || approvedOrder != null;
        if (resting && request == 0)
        {
            bridge.SetCommands(withheld ?? 0);
            return;
        }
        var governor = World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read().GovernorId;
        bool authority = CommandReview.CanForce(hero, governor, post.RoleId);
        var town = World.City(city);
        bool poor = town.Gold < 1000, unrest = town.PublicOrder < 70, exposed = town.Troops < 10000;
        var voters = new List<(ushort Id, Profile Profile, bool Close, Reaction Relation, MarchDemand Bloc, int Resistance, int Mood, int Heir, MarchBloc? Group,CouncilSeat Seat)>();
        foreach (ushort id in current.LocalCandidates(force))
        {
            if (id == hero || World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { CityId: { } home, ForceId: { } own, RoleId: >= 1 and <= 7 } || home != city || own != force) continue;
            var bloc = book.Blocs.FirstOrDefault(b => b.Force == force && b.Members.Contains(id));
            voters.Add((id, bridge.Get(id) ?? default, bridge.Bond(hero, id), current.CommandRelation(id),
                bloc?.Demand ?? MarchDemand.None, book.Resistance(book.Council, force, hero, id), bloc?.Satisfaction ?? 0,
                bloc?.HeirBias(hero) ?? 0,bloc,current.CouncilPost(id)));
        }

        var boards = current.Advisors(force,hero);
        uint mask = withheld ?? 0;
        MarchIssue? proposal = null;
        for (var kind = CouncilKind.Conscription; kind <= CouncilKind.Scheme; kind++)
        {
            uint bit = CommandReview.Bit(kind);
            if (resting && request != bit) continue;
            var prior = book.Issues.LastOrDefault(i => i.Date == book.Council && i.Force == force &&
                i.Proposer == hero && i.Kind == kind);
            if (prior != null)
            {
                if (prior.Proceeded == false) mask |= bit << 16;
                continue;
            }
            var votes = new List<MarchVote> { new(hero, 1, MarchDemand.Advance, MarchReason.Proposal) };
            foreach (var v in voters)
            {
                int weight=book.Mandate(v.Group,kind,hero,v.Seat);
                votes.Add(CommandReview.Vote(kind,v.Id,v.Profile,v.Close,v.Relation,v.Bloc,v.Resistance,
                    poor,unrest,exposed,v.Mood,v.Heir,weight,book.SilenceTrust(force,hero,v.Id),v.Seat) with { OrderWeight=weight });
            }
            var reports = request == bit ? current.StartReports(force,kind,boards) : null;
            foreach (var board in boards)
                board.Persuade(kind,votes,hero,reports,city,id =>
                {
                    var seat=current.CouncilPost(id);
                    return CommandReview.Vote(kind,id,bridge.Get(id) ?? default,bridge.Bond(hero,id),
                        current.CommandRelation(id),board.Bloc.Demand,book.Resistance(book.Council,force,hero,id),
                        poor,unrest,exposed,board.Bloc.Satisfaction,board.Bloc.HeirBias(hero),book.Mandate(board.Bloc,kind,hero,seat),
                        book.SilenceTrust(force,hero,id),seat).Side;
                });
            var opponents = votes.Where(v => v.Side < 0).ToArray();
            bool speak = completed != kind && CommandReview.CanSpeak(opponents, voters.Count, resting);
            if (speak) mask |= bit;
            if (request != bit) continue;
            // 기법과 비책은 첫 누름이 아직 실행이 아니다. 확정 통보가 올 때만 조용한 표결을 남긴다.
            if (!speak && completed == null && kind is CouncilKind.Technique or CouncilKind.Scheme) continue;
            var recordedVotes = votes.ToArray();
            current.AdvisorReports.Add(recordedVotes,reports!);
            if (!speak)
            {
                proposal = CommandReview.Confirm(new(book.Council, book.Council, force, city, 0, hero,
                    0, 0, recordedVotes, Kind: kind), approvedOrder);
                continue;
            }
            var speaker = opponents.OrderByDescending(v => v.Officer == governor)
                .ThenByDescending(v => book.Blocs.Any(b => b.Leader == v.Officer && b.Force == force))
                .ThenByDescending(v => v.First == MarchReason.Betrayal).ThenBy(v => v.Officer).First();
            proposal = new(book.Council, book.Council, force, city, 0, hero, 0, 0,
                recordedVotes, Speaker: speaker.Officer, Kind: kind);
        }
        if (proposal == null)
        {
            bridge.SetCommands(mask);
            return;
        }
        reviewingCommand = true;
        try
        {
            MarchIssue? decision;
            if (proposal.Proceeded==null && book.Silence?.Blocks(force,hero,
                proposal.Votes.Count(v=>v.Side<0),proposal.Votes.Length-1)==true)
            {
                decision=CommandReview.Decide(proposal,MarchDebate.Blocked,false);
                TalkLines.Show((proposal.Speaker, CouncilSpeech.Opening(proposal.Speaker, "저희가 다툴 때마다 외면하시더니\n이제 와서 누구더러 따르라는 겁니까?", false)),
                    (proposal.Speaker, CouncilSpeech.Continuation(proposal.Speaker, $"보십시오! 절반 넘게 나섰습니다.\n{CommandReview.Name(proposal.Kind)}만은 저희가 막겠습니다!")));
            }
            else decision = proposal.Proceeded == true ? proposal : HearCommand(proposal, authority, bridge);
            if (decision == null)
            {
                if (proposal.Kind is CouncilKind.Technique or CouncilKind.Scheme) return;
                decision = CommandReview.Confirm(proposal, null);
            }
            if (completed == null && decision.Proceeded == true &&
                decision.Kind is CouncilKind.Technique or CouncilKind.Scheme)
            {
                approvedOrder = decision;
                mask = 0;
                return;
            }
            current.SaveReview(decision);
            if (completed == approvedOrder?.Kind && completed != null) approvedOrder = null;
            mask = CommandReview.RestingMask(current.Politics, book.Council, hero) ?? (mask & ~request);
            LogPolitics(book);
        }
        finally
        {
            reviewingCommand = false;
            if (current.Politics.Council == book.Council) bridge.SetCommands(mask);
        }
    }

    private static MarchIssue? HearCommand(MarchIssue issue, bool authority, SoulBridge bridge)
    {
        ushort hero = issue.Proposer, speaker = issue.Speaker;
        string name = CommandReview.Name(issue.Kind);
        var reason = issue.Votes.Single(v => v.Officer == speaker).First;
        var objection = CommandReview.Advice(issue.Kind, reason, ExchangeCommand.Speech(speaker, hero), speaker);
        if (!TalkLines.ShowKeep(CommandReview.Lines((speaker, objection), bridge.PlotAdvice())))
            return null;
        int choice;
        try
        {
            string question = $"{name}에 {issue.Votes.Count(v => v.Side < 0)}명이 반대합니다. 어떻게 하시겠습니까?";
            choice = authority
                ? TalkChoice.Ask(question, "철회한다", "설전한다", $"강행한다(-{CommandReview.Decide(issue, MarchDebate.None, true).Penalty})")
                : TalkChoice.Ask(question, "철회한다", "설전한다");
        }
        catch (EngineCallException e) when (e.Status == ConnectionStatus.InvalidApi)
        {
            TalkLines.Show((hero, "잠시 더 생각해 보겠소."));
            return null;
        }
        if (choice == 1)
        {
            TalkLines.Show((hero, CouncilSpeech.Challenge(hero, authority)));
            var result = bridge.DebateCommand(hero, speaker);
            if (result == MarchDebate.Unavailable)
            {
                TalkLines.Show((hero, "흠… 오늘은 이쯤 해 둡시다."));
                return null;
            }
            if (result == MarchDebate.Won)
                TalkLines.Show((speaker, ExchangeCommand.Speech(speaker, hero) == SpeechLevel.Down
                    ? OfficerDialogue.Apply(speaker, "그대의 말에 일리가 있군. 내가 잘못 짚었네.")
                    : CouncilSpeech.Opening(speaker, "아… 거기까진 미처 생각지 못했습니다.\n더는 말리지 않겠습니다.", true)));
            else
                TalkLines.Show((hero, authority ? "좋네. 이번에는 그 뜻을 따르겠네." : "이번 건의는 거두겠습니다."));
            return CommandReview.Decide(issue, result, false);
        }
        bool force = authority && choice == 2;
        TalkLines.Show((hero, force ? CouncilSpeech.Continuation(hero, "그만! 더는 듣지 않겠네.\n내가 이른 대로 하게.")
            : OfficerDialogue.Apply(hero, authority ? "그대의 말을 따르겠네. 이번에는 보류하지." : "알겠습니다. 이번 건의는 거두겠습니다.")));
        return CommandReview.Decide(issue, force ? MarchDebate.None : MarchDebate.Accepted, force);
    }
}
