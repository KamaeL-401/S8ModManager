using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Soul;

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct CouncilRow(int Date, ushort Hero, ushort First, ushort Second,
    byte Force, byte City, CouncilKind Kind, byte Choice, byte Story, byte Reserved = 0);

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<CouncilRow*, int, int> councilRow;
    private readonly delegate* unmanaged<int, void> councilRate;
    private readonly delegate* unmanaged<int, uint, int> councilDraw;

    internal void SetRate(int rate) => councilRate(rate);
    internal bool Selected(int stamp, uint fallback) => councilDraw(stamp, fallback) != 0;
    private readonly delegate* unmanaged<uint, uint, char*> councilLine;
    private readonly delegate* unmanaged<uint, uint, int> councilBond;

    internal CouncilRow? PeekCouncil()
    {
        CouncilRow row;
        return councilRow(&row, 0) == 0 ? null : row;
    }

    internal void AcceptCouncil() => councilRow(null, 1);
    internal string Line(byte story, uint part) => new(councilLine(story, part));
    internal bool Bond(ushort hero, ushort other) => councilBond(hero, other) != 0;
}

internal static class CouncilStory
{
    // 원작 설전의 여섯 발언과 같은 순서로 찬반을 기록한다. 기존 기록의 각본 번호는 따로 해석한다.
    private static readonly CouncilDecision[] debates =
    [
        new("치안과 민생", "순찰 강화", "민심 수습", ""),
        new("군량 확보", "군량 매입", "지출 점검", ""),
        new("군자금 확보", "상업 진흥", "지출 절감", ""),
        new("수비 병력", "징병", "조련", ""),
        new("성 방비", "성벽 보수", "파수 강화", ""),
        new("농지 개간", "개간", "농가 보호", ""),
        new("장터 확장", "상업 진흥", "길목 경계", ""),
        new("병사 조련", "교대 훈련", "휴식", "")
    ];

    internal static string Describe(MarchIssue issue)
    {
        if (issue.Agenda is { } agenda)
            return $"{agenda.Subject} · {agenda.Outcome(issue.ChoiceIndex)}";
        if (issue.Motion is { } motion) return $"파벌 공동 건의 · {motion.Label}";
        if (issue.Kind >= CouncilKind.Conscription)
            return CommandReview.Name(issue.Kind) + (issue.Speaker == 0 ? " 확정 · 간언 없이 찬반 기록" : " 간언");
        if (issue.Kind == CouncilKind.Petition)
            return "징병 건의 · " + (issue.ChoiceIndex switch { 0 => "대신 제안", 1 => "거들기", _ => "지켜봄" });

        string[] titles = ["군량 수레", "불어난 강", "성벽 보수", "투항병의 보고", "추수", "봉화", "군마", "원군"];
        return (issue.Kind == CouncilKind.Dispute ? "평정 설득" : "추가 논의") + " · " + titles[issue.Story] +
            " · " + (issue.ChoiceIndex switch { 0 => "두 장수 설득", 1 => "결재자 설득", _ => "방관" });
    }

    internal static MarchIssue Issue(CouncilRow row, CouncilAgenda? agenda = null)
    {
        bool petition = row.Kind == CouncilKind.Petition;
        bool substitute = petition && row.Choice == 0;

        // 순찰·개간에 동의한 장수를 출진파로 분류하지 않는다.
        bool local = row.Reserved == 2 || agenda is { Offensive: false };
        var support = local ? MarchDemand.BackProposer : MarchDemand.Advance;
        var oppose = local ? MarchDemand.OpposeProposer : MarchDemand.Guard;
        var votes = new List<MarchVote> { new(row.First, 1, support, MarchReason.Proposal) };
        if (!petition) votes.Add(new(row.Second, -1, oppose, MarchReason.Stability));

        if (row.Choice != 2)
        {
            bool advance = petition || row.Choice == 1;
            votes.Add(new(row.Hero, advance ? 1 : -1, advance ? support : oppose,
                substitute ? MarchReason.Proposal : MarchReason.Answer));
        }

        return new(row.Date, row.Date, row.Force, row.City, agenda?.Target ?? 0, substitute ? row.Hero : row.First,
            agenda?.Home ?? 0, agenda?.Away ?? 0, votes.ToArray(), Kind: row.Kind, ChoiceIndex: row.Choice,
            Story: row.Story, Agenda: row.Reserved == 2 ? debates[row.Story] : agenda?.Decision);
    }

    internal static bool AlreadyDiscussed(MarchLedger book) =>
        book.DiscussionDate == book.Council ||
        book.Issues.Any(i => i.Date == book.Council && i.Kind is > CouncilKind.March and <= CouncilKind.FollowUp);
}

internal sealed partial class SoulSession
{
    internal SoulBridge CouncilBridge => bridge;

    internal void RecordCouncil(CouncilRow row, CouncilAgenda? agenda = null)
    {
        if (row.Hero != marchHero || storage == null) return;

        if (row.Reserved == 1)
        {
            SavePolitics(FactionPolicy.Notified(Politics, new(row.Date, row.Force, row.First),CouncilPost(row.First),
                bridge.Get(row.First)?.Dream));
            return;
        }

        if (row.Kind is CouncilKind.Domestic or CouncilKind.Recruit)
        {
            var aid = (Politics.Aid ?? []).Where(a => row.Date - a.Date <= 6 &&
                (a.Hero != row.Hero || a.Helper != row.First || a.Force != row.Force));
            SavePolitics(Politics with { Aid = [.. aid, new(row.Hero, row.First, row.Force, row.Date, row.Kind)] });
            return;
        }

        var next = Politics.Add(CouncilStory.Issue(row, agenda), Roster, marchHero, bridge.Get);
        if (ReferenceEquals(next,Politics)) return;

        if (row.Kind is CouncilKind.Dispute or CouncilKind.Discussion)
            next=next.ObserveSilence(row,Seat(row.Hero)?.Role ?? 7,bridge.Get);
        if (next != Politics && next.Blocs.Length != 0) next = next.Measure(Roster());
        SavePolitics(next);
    }

    internal void MarkDiscussion() => SavePolitics(Politics with { DiscussionDate = Politics.Council });
    internal IEnumerable<ushort> LocalCandidates(byte force) =>
        Roster().Where(p => p.Value.Force == force && p.Value.Role is >= 1 and <= 7).Select(p => p.Key);
}

public sealed partial class SoulMod
{
    private bool discussionDue;

    private void ReadCouncilEvents()
    {
        var current = session!;
        while (current.CouncilBridge.PeekCouncil() is { } row)
        {
            var before = current.Politics;
            current.RecordCouncil(row);
            current.CouncilBridge.AcceptCouncil();
            if (before == current.Politics) continue;

            if (row.Reserved == 1)
            {
                File.AppendAllText(Path.Combine(Context.ModDirectory, "march-opinions.log"),
                    $"{(row.Date-1)/12}년 {(row.Date-1)%12+1}월  원작 관직 불만 안내 · {OfficerName(row.First)}\n");
                if (before.Blocs != current.Politics.Blocs) LogPolitics(before);
                continue;
            }

            if (row.Kind is CouncilKind.Domestic or CouncilKind.Recruit)
                File.AppendAllText(Path.Combine(Context.ModDirectory, "march-opinions.log"),
                    $"{(row.Date-1)/12}년 {(row.Date-1)%12+1}월  {OfficerName(row.First)} · " +
                    (row.Kind == CouncilKind.Domestic ? "내정" : "징병") + " 협력\n");
            else LogPolitics(before);
        }
    }

    private void DiscussCouncil()
    {
        if (!discussionDue || hearingSilence || World.PlayerReadyPlace != PlayerReadyPlace.CouncilMenu) return;

        var current = session!;
        if (current.NeedsDream || dreamView != null)
        {
            World.RequestScreenReady();
            return;
        }

        discussionDue = false;
        var book = current.Politics;
        if (CouncilStory.AlreadyDiscussed(book) || current.PendingLeadership != null ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } actor ||
            actor.GameObject.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, CityId: { } city, RoleId: >= 1 and <= 7 } post) return;

        current.MarkDiscussion();
        var bridge = current.CouncilBridge;
        if (CommandReview.RestingMask(book, book.Council, actor.Id).HasValue || approvedOrder != null) return;
        if (DiscussClaim(current,force,actor.Id)) return;
        if (book.Council%3==1 && DiscussRebellion(current,actor.Id)) return;

        if (post.RoleId==1 && book.Council%3==1 && book.Blocs.FirstOrDefault(b=>b.Force==force &&
            b.Power?.Lord==actor.Id && b.CanPressure(book.Council) &&
            current.CouncilPost(b.Leader)
            .PursuesPower(book.Council,b.Leader,bridge.Get(b.Leader)?.Dream))?.Power is { } demand)
        {
            bool control=demand.Stage==PowerStage.Delegated;
            var (power, duties) = OfficerStyle.Of(demand.Chief) switch
            {
                1 or 2 => ("인사며 평정이며 저희에게 맡기십시오!", "정무라면 저희가 도맡겠습니다!"),
                3 or 7 => ("인사와 평정을 넘겨주십시오.", "정무를 맡겠습니다."),
                4 or 5 => ("인사와 평정을 저희에게 일임하시지요.", "정무는 저희 손으로 처리하지요."),
                6 or 9 => ("이참에 인사와 평정도 맡기시지요.", "정무쯤은 저희 손에 맡겨 두시지요."),
                8 or 11 => ("인사와 평정도 부디 맡겨 주시옵소서.", "정무만은 저희가 거들게 해 주십시오."),
                10 => ("인사와 평정도 저희가 맡아야겠습니다!", "정무는 저희에게 맡겨 주세요!"),
                _ => ("인사도 평정도 저희에게 맡겨 주십시오.", "정무는 저희가 맡아 처리하겠습니다.")
            };

            string letter = CouncilSpeech.Opening(actor.Id, $"{OfficerName(demand.Chief)}의 서신인가.", null);
            if (!TalkLines.ShowKeep((actor.Id, $"{letter}\n「{(control ? power : duties)}」"))) return;

            int answer=BoardAnswer($"요직 {demand.Total}자리 중 {demand.Held}자리를 차지한 일파가 "+
                (control ? "실권을 요구합니다." : "정무 위임을 요구합니다."),"받아들인다","거절한다");
            if (answer is not (0 or 1) || current!=session ||
                World.Protagonist?.GetComponent<OfficerComponent>()?.Id!=actor.Id) return;

            string report=current.ResolvePressure(force,demand,answer==0);
            LogPolitics(book);
            World.Notify(report);

            return;
        }

        if (!bridge.Selected(book.Council, (uint)Random.Shared.Next(100))) return;

        ushort hero = actor.Id;
        var governor = World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read().GovernorId;
        if (governor is not > 0) return;

        if (book.Blocs.Length > 0)
        {
            var present = current.LocalCandidates(force).Where(id =>
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                    { CityId: { } home, ForceId: { } own, RoleId: >= 1 and <= 7 } &&
                    own == force && home == city).ToHashSet();
            if (DiscussEpisode(current,force,hero,present)) return;
            if (DiscussBoard(current,force,hero,present)) return;

            if (FactionPolicy.Protest(book, force, post.RoleId == 1 ? hero : governor.Value, present) is { } protest)
            {
                HearProtest(protest, hero, governor.Value, post.RoleId, present);
                return;
            }

            if (DiscussMeeting(current,force,hero,present)) return;

            if (JointCouncil.Select(book, force, city, hero, present, bridge.Get, governor.Value) is { } meeting)
            {
                HearJointCouncil(meeting.Negotiate(current.Advisors(force,hero),present,hero,governor.Value),
                    hero, governor.Value, city, post.RoleId);
                return;
            }
        }

        if (LocalAgenda(city, force) is not { } agenda) return;

        var player = World.Officer(hero);
        var candidates = new List<(ushort Id, bool Aid, bool Bond, int Stance, int Prior)>();

        foreach (ushort id in current.LocalCandidates(force))
        {
            if (id == hero || id == governor ||
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read()
                is not { CityId: { } home } || home != city) continue;

            var other = World.Officer(id);
            bool bond = player.Relation(other) != OfficerRelation.Enemy &&
                (bridge.Bond(hero, id) || player.Stage(other) >= IntimacyStage.Trust);
            bool aid = book.Aid?.Any(a => a.Force == force && a.Helper == id && a.Hero == hero &&
                book.Council - a.Date is >= 0 and <= 6) == true;
            var prior = book.Issues.LastOrDefault(i => i.Force == force && i.Origin == city &&
                (agenda.Offensive ? i.Kind == CouncilKind.March || i.Agenda?.Proposal == agenda.Decision.Proposal
                    : i.Agenda?.Subject == agenda.Decision.Subject) && i.Votes.Any(v => v.Officer == id));
            int stance = prior?.Votes.First(v => v.Officer == id).Side ??
                (bridge.Get(id)?.Dream switch { 3 or 4 => 1, 7 or 8 or 10 => -1,
                    var dream => current.CouncilPost(id).Pursuit(dream).Aim(CouncilKind.March,false) });
            candidates.Add((id, aid, bond, stance, prior?.Date ?? 0));
        }

        if (candidates.Count < 2) return;

        var ranked = candidates.OrderByDescending(c => c.Aid).ThenByDescending(c => c.Bond)
            .ThenByDescending(c => c.Prior).ThenBy(c => c.Id).ToArray();
        var friend = ranked[0];
        var rival = ranked.Skip(1).OrderByDescending(c => Math.Abs(c.Stance - friend.Stance)).First();
        ushort first = friend.Stance < rival.Stance ? rival.Id : friend.Id;
        ushort second = first == friend.Id ? rival.Id : friend.Id;
        var decision = agenda.Decision;
        if (!TalkLines.ShowKeep((first, CouncilSpeech.Opening(first, agenda.Opening, null)),
            (second, CouncilSpeech.Opening(second, agenda.Objection, false)),
            (first, CouncilSpeech.Opening(first, agenda.Counter, false)),
            (governor.Value, CouncilSpeech.Opening(governor.Value, agenda.Summary, null)))) return;

        int choice;
        try
        {
            choice = TalkChoice.Ask($"{decision.Subject}에 대해 어느 쪽을 지지하시겠습니까?",
                decision.Alternative, decision.Proposal, "의견 유보");
        }
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi)
        {
            TalkLines.Show((hero, "이 일은 조금 더 생각해 보겠소."));
            return;
        }

        if (choice is < 0 or > 2) return;

        var before = current.Politics;
        current.RecordCouncil(new(book.Council, hero, first, second, force, city,
            CouncilKind.Discussion, (byte)choice, 0), agenda);
        LogPolitics(before);
        if (choice == 2)
        {
            TalkLines.Show((hero, CouncilSpeech.Opening(hero, "두 분 말씀을 더 생각해 보겠소.", null)));
            if (current.Politics.Silence is { Pending:true }) World.RequestScreenReady();
            return;
        }

        ushort speaker = choice == 0 ? first : second;
        TalkLines.Show((hero, CouncilSpeech.Opening(hero, choice == 1 ? agenda.Support : agenda.Caution, null)),
            (speaker, CouncilSpeech.Opening(speaker, choice == 1 ? agenda.Accept : agenda.Defer, true)));
    }
}
