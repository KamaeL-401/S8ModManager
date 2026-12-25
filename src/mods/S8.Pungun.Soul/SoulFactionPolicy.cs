using S8.Scripting;

namespace S8.Soul;

internal enum PetitionReply : byte { Pending, Review, Promise, Explained, Ignored, Fulfilled, Broken, Accepted }
internal sealed record OfficeNotice(int Date, byte Force, ushort Officer, bool Reviewed = false);
internal sealed record PersonnelCase(int Date, ushort Candidate, ushort Promoted, int Adjustment,
    PetitionReply Reply = PetitionReply.Pending, int Answered = 0, bool Native = false);

internal static class FactionPolicy
{
    internal static int Bias(int mood) => mood > 0 ? mood - 1 : mood;
    internal static int Refusal(int mood) => mood switch { -3 => 50, -2 => 25, -1 => 10, _ => 0 };

    internal static MarchLedger Notified(MarchLedger book, OfficeNotice notice,CouncilSeat officer=default,
        byte? dream=null)
    {
        var notices = book.OfficeNotices ?? [];
        if (notices.Any(n => n.Date == notice.Date && n.Force == notice.Force && n.Officer == notice.Officer))
            return book;

        var updated = book with { OfficeNotices = [.. notices.Where(n => n.Date >= notice.Date - 6),
            notice with { Reviewed = book.Council == notice.Date }] };
        int index = Array.FindIndex(book.Blocs, b => b.Force == notice.Force && b.Members.Contains(notice.Officer));
        if (index < 0) return updated;

        var bloc = book.Blocs[index];
        var prior = bloc.Personnel;

        // 안내 한 번에 여러 사람이 포함돼도 한 파벌의 불만은 한 번만 반영한다.
        if (prior is { Native: true } && prior.Date == notice.Date) return updated;

        int old = prior?.Adjustment ?? 0;
        int adjustment = prior is { Reply: PetitionReply.Pending } && prior.Date == notice.Date
            ? old : Math.Max(-3, Math.Min(0, old) - officer.Grievance(dream));
        var blocs = (MarchBloc[])book.Blocs.Clone();

        blocs[index] = bloc with
        {
            Personnel = new(notice.Date, notice.Officer, 0, adjustment, Native: true),
            Satisfaction = Math.Clamp(book.PolicyScore(bloc) + adjustment + (bloc.Goal?.Adjustment ?? 0)
                + bloc.SuccessionEffect(book.Council) + bloc.BoardMood, -3, 3)
        };

        return updated with { Blocs = blocs };
    }

    internal static bool Advanced(CouncilSeat old, CouncilSeat now) =>
        old.Force == now.Force && (now.Role is >= 2 and <= 6 && now.Role < old.Role ||
        now.Grade is >= 1 and <= 9 && (old.Grade is 0 or > 9 || now.Grade < old.Grade) ||
        now.OfficeGrade is >= 4 and <= 9 && (old.OfficeGrade is < 4 or > 9 || now.OfficeGrade < old.OfficeGrade));

    internal static MarchLedger ComparePosts(MarchLedger book, Dictionary<ushort, CouncilSeat> roster,
        Func<ushort,Profile?>? profile=null)
    {
        var forces = book.Blocs.Select(b => b.Force).ToHashSet();
        var posts = roster.Where(p => forces.Contains(p.Value.Force)).ToDictionary();
        var prior = book.Posts;
        var notices = book.OfficeNotices;
        if (notices != null) book = book with { OfficeNotices = notices.Where(n => book.Council - n.Date <= 6)
            .Select(n => n with { Reviewed = true }).ToArray() };
        if (prior == null) return book with { Posts = posts };

        var promoted = posts.Where(p => prior.TryGetValue(p.Key, out var old) && Advanced(old, p.Value))
            .OrderBy(p => p.Value.Merit).ThenBy(p => p.Key).ToArray();
        PersonnelCase? Review(MarchBloc bloc)
        {
            var last = bloc.Personnel;
            if (last != null && last.Candidate != 0 && !bloc.Members.Contains(last.Candidate)) last = null;
            bool notified = notices?.Any(n => n.Force == bloc.Force && (!n.Reviewed || n.Date == book.Council)) == true;
            if (notified && last is { Native: true, Reply: PetitionReply.Pending } &&
                notices!.Any(n => n.Force == bloc.Force && n.Date == last.Date && n.Officer == last.Candidate))
                return last;
            if (last != null && last.Candidate != 0 && promoted.Any(p => p.Key == last.Candidate))
                return last with { Adjustment = 1, Reply = PetitionReply.Fulfilled, Answered = book.Council };

            if (last is { Reply: PetitionReply.Promise or PetitionReply.Review })
                return last with { Adjustment =
                    Math.Max(-3, last.Adjustment - (last.Reply == PetitionReply.Promise ? 2 : 1)),
                    Reply = PetitionReply.Broken, Answered = book.Council };

            // 같은 신분에서 출발한 장수끼리 비교하고 이번에 승진한 장수는 제외한다.
            foreach (var other in promoted)
            {
                if (notified) break;
                if (other.Value.Force != bloc.Force || bloc.Members.Contains(other.Key)) continue;

                var candidate = bloc.Members.Where(id => prior.TryGetValue(id, out var old) &&
                    old.Force == bloc.Force && old.Role == prior[other.Key].Role &&
                    old.Grade == prior[other.Key].Grade &&
                    posts[id].Merit > other.Value.Merit && !Advanced(old, posts[id]))
                    .OrderByDescending(id => posts[id].Merit).ThenBy(id => id).FirstOrDefault();
                if (candidate != 0)
                    return new(book.Council, candidate, other.Key,
                        Math.Max(-3, Math.Min(0, last?.Adjustment ?? 0) - posts[candidate]
                            .Grievance(profile?.Invoke(candidate)?.Dream)));
            }

            if (last == null) return null;

            if (last.Candidate == 0)
            {
                // 같은 불만은 최근 세 결정의 내용이 바뀌어 적대가 풀린 뒤에만 다시 제기한다.
                if (book.PolicyScore(bloc) == -3)
                    return last with { Adjustment = book.Council - last.Answered >= 6 ? 0 : last.Adjustment };
            }

            if (last.Reply == PetitionReply.Pending) return book.Council - last.Date >= 9 ? null : last;
            if (book.Council - last.Answered >= 6) return null;

            return last;
        }

        return (book with { Posts = posts, Blocs = book.Blocs.Select(b => b with { Personnel = Review(b) }).ToArray() })
            .Measure(roster);
    }

    internal static MarchBloc? Protest(MarchLedger book, byte force, ushort governor, HashSet<ushort> present) =>
        book.Blocs.Where(b => b.Force == force && b.Influence >= 5 && b.Leader != 0 && b.Leader != governor &&
            present.Contains(b.Leader) &&
            b.Members.Any(id => id != b.Leader && id != governor && present.Contains(id)) &&
            (b.Personnel is { Reply: PetitionReply.Pending } && b.Satisfaction <= -2 ||
             b.Satisfaction == -3 && b.Personnel == null))
            .OrderBy(b => b.Satisfaction).ThenByDescending(b => b.Weight).ThenBy(b => b.Leader).FirstOrDefault();

    internal static MarchLedger Answer(MarchLedger book, MarchBloc bloc, ushort hero, PetitionReply reply,
        Dictionary<ushort, CouncilSeat> roster)
    {
        var grievance = bloc.Personnel ?? new PersonnelCase(book.Council, 0, 0, 0);
        int change = reply switch
        {
            PetitionReply.Accepted or PetitionReply.Explained => 2,
            PetitionReply.Promise or PetitionReply.Review => 1,
            _ => -1
        };

        var answered = grievance with { Reply = reply, Answered = book.Council,
            Adjustment = Math.Clamp(grievance.Adjustment + change, -3, 3) };
        return (book with { ProtestDate = book.Council, ProtestHero = hero,
            Blocs = book.Blocs.Select(b => b == bloc ? b with { Personnel = answered } : b).ToArray() })
                .Measure(roster);
    }
}

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<ushort*, void> cooperation;

    internal void PublishCooperation(MarchLedger book,Dictionary<ushort,CouncilSeat>? roster=null)
    {
        Span<ushort> values = stackalloc ushort[1001];
        values.Clear();

        foreach (var bloc in book.Blocs)
        {
            foreach (var id in bloc.Members)
            {
                int chance = bloc.CooperationRefusal(id);
                if (chance>0)
                {
                    var seat=roster?.GetValueOrDefault(id) ?? ReadSeat(id).GetValueOrDefault();
                    chance=seat.RefusalChance(chance);
                }

                if (chance > 0 && id < values.Length) values[id] = (ushort)((bloc.Force << 8) | chance);
            }
        }

        fixed (ushort* data = values) cooperation(data);
    }
}

internal sealed partial class SoulSession
{
    internal void AnswerProtest(MarchBloc bloc, ushort hero, PetitionReply reply) =>
        SavePolitics(FactionPolicy.Answer(Politics, bloc, hero, reply, Roster()));
}

public sealed partial class SoulMod
{
    private void HearProtest(MarchBloc bloc, ushort hero, ushort governor, byte role, HashSet<ushort> present)
    {
        var current = session!;
        var before = current.Politics;
        ushort leader = bloc.Leader;
        ushort member = bloc.Members.First(id => id != leader && id != governor && present.Contains(id));
        bool chief = governor == hero || role == 1;
        ushort judge = chief ? hero : governor;
        bool personnel = bloc.Personnel is { Candidate: > 0 };
        string complaint = personnel
            ? bloc.Personnel!.Native
                ? bloc.Personnel.Candidate == leader
                    ? "이번에 제게 내리신 처우를 납득하기 어렵습니다.\n제가 세운 공을 다시 살펴 주십시오."
                    : $"이번 관직 변경으로 {OfficerName(bloc.Personnel.Candidate)}도 마음이 상했습니다.\n부디 그간의 공을 다시 살펴 주십시오."
                : $"{OfficerName(bloc.Personnel.Promoted)}의 승진을 탓하는 게 아닙니다.\n그보다 공이 큰 {OfficerName(bloc.Personnel.Candidate)}의 공적도 살펴 주십시오."
            : "여러 차례 뜻을 모아 말씀드렸으나\n번번이 받아들여지지 않았습니다.";
        var reply = PetitionReply.Pending;
        var result = MarchDebate.None;

        try
        {
            if (hero == leader)
            {
                if (!OfficerDialogue.ShowKeep((member, "이번에는 저희를 대신해 말씀해 주십시오."))) return;
                if (TalkChoice.Ask(personnel ? "인사를 재검토해 달라고 건의하시겠습니까?"
                    : "동료들의 불만을 전하시겠습니까?",
                    "건의한다", "보류한다") != 0)
                {
                    OfficerDialogue.Show((hero, "지금은 때를 기다립시다."));
                    return;
                }
            }

            List<(ushort, string)> lines = [(leader, complaint)];
            if (member != hero) lines.Add((member, personnel ?
                "공을 세워도 알아주지 않으신다면\n누가 앞장서서 싸우겠습니까?" :
                "저희도 한마음입니다. 한 번만 더 헤아려 주십시오."));
            if (!OfficerDialogue.ShowKeep(lines.ToArray())) return;

            if (chief)
            {
                int choice = TalkChoice.Ask("장수들의 항의에 어떻게 답하시겠습니까?",
                    personnel ? "인사 재검토" : "의견 수용", "설득한다", "일축한다");
                if (choice < 0) return;
                if (choice == 0 && personnel)
                {
                    if (!OfficerDialogue.ShowKeep((hero, "그대들이 세운 공을 다시 살펴보겠소."))) return;

                    int promise = TalkChoice.Ask("다음 평정까지 승진을 약속하시겠습니까?", "재검토만", "승진 약속");
                    if (promise < 0) return;

                    reply = promise == 1 ? PetitionReply.Promise : PetitionReply.Review;
                }
                else if (choice == 1)
                {
                    OfficerDialogue.Show((hero, "내가 그리 결정한 까닭도 들어 보시오."));
                    result = current.CouncilBridge.DebateCommand(hero, leader);
                    if (result is MarchDebate.Unavailable or MarchDebate.Draw)
                    {
                        OfficerDialogue.Show((hero, "결론을 내리기 어렵군. 다시 논합시다."));
                        return;
                    }

                    reply = result == MarchDebate.Won ? PetitionReply.Explained : PetitionReply.Ignored;
                }
                else reply = choice == 0 ? PetitionReply.Accepted : PetitionReply.Ignored;
            }
            else
            {
                int support = 0;
                if (hero != leader)
                {
                    int choice = TalkChoice.Ask("이 항의를 어떻게 보십니까?", "지지", "반대", "방관");
                    if (choice < 0) return;
                    support = choice == 0 ? 1 : choice == 1 ? -1 : 0;
                }

                reply = bloc.Influence + support * 5 >= 10
                    ? (personnel ? PetitionReply.Review : PetitionReply.Accepted) : PetitionReply.Ignored;
            }
        }
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi)
        {
            OfficerDialogue.Show((hero, "이 일은 좀 더 생각해 봅시다."));
            return;
        }

        current.AnswerProtest(bloc, hero, reply);
        LogPolitics(before);

        string line = reply switch
        {
            PetitionReply.Review => "공적을 다시 따져 인사를 검토하겠소.",
            PetitionReply.Promise => "다음 평정까지 승진시키겠소. 내 약속하리다.",
            PetitionReply.Accepted => "그간 그대들의 뜻을 너무 가볍게 여겼군.\n이번에는 받아들이겠소.",
            PetitionReply.Explained => "이제야 그 뜻을 알겠습니다. 동료들에게도 전하겠습니다.",
            _ => result == MarchDebate.Lost ? "그대의 말에 답하기 어렵군. 허나 결정은 바꾸지 않겠소." :
                "이미 내린 결정이오. 더는 이 일을 논하지 않겠소."
        };

        OfficerDialogue.Show((reply == PetitionReply.Explained ? leader : judge, line));
    }
}
