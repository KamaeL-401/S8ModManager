using System.Text.Json;
using S8.Scripting;

namespace S8.Soul;

internal sealed record MemoryEntry(ushort Year, byte Month, ushort Officer, string Text);
internal enum DreamReview : byte { None, Fall, Leave }
internal sealed record Post(ushort Hero, byte Role, byte? Force, bool Fallen = false,
    DreamReview Review = DreamReview.None);

internal sealed partial class SoulSession
{
    internal Func<GameDate?> Today { get; init; } = () => null;
    private static readonly Dictionary<string, string> Names = ReadNames();

    private static Dictionary<string, string> ReadNames()
    {
        using var stream = typeof(SoulSession).Assembly.GetManifestResourceStream("memory-names.json")!;
        return JsonSerializer.Deserialize<Dictionary<string, string>>(stream)!;
    }

    private static ushort Next(ushort count) => count == ushort.MaxValue ? count : (ushort)(count + 1);

    // 연의전 완료를 보고 있는 주인공과 실제 사건의 당사자는 다를 수 있다.
    private bool Remember(ushort hero, string key, Dictionary<ushort, History> changes, List<Experience> entries,
                          MemoryKind kind, ushort partner = 0, string outcome = "Completed")
    {
        (ushort, ushort, MemoryKind, string) details = key switch
        {
            "ChronicleDone.558" => (987, 694, MemoryKind.Betrayal, "정원을 배신하고 동탁에게 귀순했다."),
            "ChronicleDone.574" => (987, 736, MemoryKind.Betrayal, "왕윤과 함께 동탁을 쳤다."),
            "ChronicleDone.592" => (987, 952, MemoryKind.Recovery, "하비를 차지하여 다시 일어섰다."),
            "ChronicleDone.619" => (217, 35, MemoryKind.Betrayal, "원소를 떠나 조조에게 투항했다."),
            "ChronicleDone.735" => (hero, 0, MemoryKind.Rescue, "두목을 구출했다."),
            "ChronicleDone.907" => (959, 147, MemoryKind.Rescue, "관우가 상용으로 탈출하도록 도왔다."),
            _ when key.StartsWith("User.", StringComparison.Ordinal) &&
                storage?.Get<string>($"s8.pungun.record.user.{key[5..^2]}") is { } caption =>
                (hero, partner, kind,
                    $"창작 연의전 「{caption}」에서 {(outcome == "A" ? "첫" : "두")} 번째 길을 택했다."),
            _ when key.StartsWith("User.", StringComparison.Ordinal) =>
                (hero, partner, kind,
                    outcome == "A" ? "창작 연의전에서 첫 번째 길을 택했다." : "창작 연의전에서 두 번째 길을 택했다."),
            _ when kind == MemoryKind.Chronicle &&
                storage?.Get<string>($"s8.pungun.record.{key["ChronicleDone.".Length..]}") is { } title =>
                (hero, partner, kind, $"연의전 「{title}」 완료"),
            _ => (hero, partner, kind, Names.GetValueOrDefault(key) ??
                $"{(kind == MemoryKind.Tavern ? "주점 의뢰" : "연의전")} {key[(key.IndexOf('.') + 1)..]}번 완료")
        };

        var (actor, other, category, text) = details;
        if (category is MemoryKind.Betrayal or MemoryKind.Rescue &&
            (entries.Any(e => e.Source == key) || Recall(actor, kind: category).Any(e => e.Source == key)))
            return false;

        var h = changes.GetValueOrDefault(actor) ?? GetHistory(actor) ?? new History();
        changes[actor] = category switch
        {
            MemoryKind.Betrayal => h with { Betrayals = Next(h.Betrayals) },
            MemoryKind.Rescue => h with { Rescues = Next(h.Rescues) },
            MemoryKind.Recovery => h with { Recoveries = Next(h.Recoveries) },
            _ => h
        };

        var date = Today().GetValueOrDefault();
        entries.Add(new(date.Year, date.Month, actor, text, category, key, other, outcome));
        return true;
    }

    private sealed record Promise(ushort Year, byte Month, ushort Hero, byte Kind, bool Done, Guid Completion,
        ushort Officer);

    internal void CheckPromise()
    {
        if (state is null || storage?.Get<Promise>("s8.pungun.duel-promise.v3") is not
            { Done: true, Hero: > 0 and < ushort.MaxValue, Kind: <= 3 } p ||
            p.Completion == Guid.Empty || state.LastPromise == p.Completion) return;

        string text = p.Kind switch
        {
            0 => "설전 약속을 지켰다.",
            1 => "대련 약속을 지켰다.",
            2 => "함께 술을 마시기로 한 약속을 지켰다.",
            _ => "함께 책을 읽기로 한 약속을 지켰다."
        };

        var h = GetHistory(p.Hero) ?? new History();
        Dictionary<ushort, Profile> profiles = [];
        Score(profiles, p.Hero, "Promise");
        Commit(profiles, new Dictionary<ushort, History>
            { [p.Hero] = h with { Promises = Next(h.Promises) } }, state.DreamHero,
            [new(p.Year, p.Month, p.Hero, text, MemoryKind.Promise, $"Promise.{p.Kind}", p.Officer, "Fulfilled")],
            promise: p.Completion);
    }

    internal Post? LastPost => state?.LastPost;

    internal void Observe(Post now, GameDate date, bool lostForce)
    {
        if (state is null || AwaitingSuccession || now.Role is 0 or > 10) return;

        var old = LastPost;
        if (!lostForce && old == now && !(now.Fallen && now.Role == 1 && now.Force.HasValue))
            return;

        List<Experience> entries = [];
        Dictionary<ushort, History> changes = [];
        if (old?.Hero == now.Hero)
        {
            var h = GetHistory(now.Hero) ?? new History();
            // 직책 변화와 재선택 기회를 한 번에 저장한다. 재기하거나 다시 사관해도 답하기 전에는 남긴다.
            var review = old.Review;
            if (state.DreamHero != 0 && old.Force.HasValue && old.Force != now.Force)
            {
                if (lostForce) review = DreamReview.Fall;
                else if (old.Role is >= 2 and <= 7 && now.Role == 10 && now.Force == null && review == DreamReview.None)
                    review = DreamReview.Leave;
            }

            now = now with { Fallen = old.Fallen, Review = review };
            if (lostForce)
            {
                h = h with { Falls = Next(h.Falls), Faction = 0 };
                entries.Add(new(date.Year, date.Month, now.Hero, "몸담았던 세력이 멸망했다.",
                    MemoryKind.Fall, $"Force.{old.Force}", Outcome: "Fallen"));
                now = now with { Fallen = true };
            }

            if (now.Fallen && now.Role == 1 && now.Force.HasValue)
            {
                h = h with { Recoveries = Next(h.Recoveries) };
                entries.Add(new(date.Year, date.Month, now.Hero, "세력이 멸망한 뒤 다시 군주로 일어섰다.",
                    MemoryKind.Recovery, $"Force.{now.Force}", Outcome: "Recovered"));
                now = now with { Fallen = false };
            }

            // 같은 세력 안에서 일반 장수와 지휘직 사이의 이동만 센다. 군사와 태수 사이에는 서열을 매기지 않는다.
            if (old.Force != null && old.Force == now.Force)
            {
                if ((old.Role == 7 && now.Role is >= 2 and <= 6) || (old.Role == 3 && now.Role == 2))
                {
                    h = h with { Promotions = Next(h.Promotions) };
                    string role = now.Role switch { 2 => "도독", 3 => "태수", _ => "군사" };
                    entries.Add(new(date.Year, date.Month, now.Hero, $"{role}에 임명되었다.",
                        MemoryKind.Promotion, $"Force.{now.Force}", Outcome: $"Role.{old.Role}.{now.Role}"));
                }
                else if ((now.Role == 7 && old.Role is >= 2 and <= 6) || (old.Role == 2 && now.Role == 3))
                {
                    h = h with { Demotions = Next(h.Demotions) };
                    entries.Add(new(date.Year, date.Month, now.Hero,
                        now.Role == 7 ? "직책을 내려놓고 일반 장수가 되었다." : "도독에서 태수로 물러났다.",
                        MemoryKind.Demotion, $"Force.{now.Force}", Outcome: $"Role.{old.Role}.{now.Role}"));
                }
            }

            if (entries.Count > 0) changes[now.Hero] = h;
        }

        if (old != now || entries.Count > 0)
            Commit(new Dictionary<ushort, Profile>(), changes, state.DreamHero, entries, now);
    }
}

public sealed partial class SoulMod
{
    private void ObservePost()
    {
        var player = World.Protagonist;
        if (player?.GetComponent<OfficerComponent>() is not { } hero || World.Date is not { } date) return;

        var office = player.GetComponent<OfficerAffiliationComponent>()!.Read();
        bool lost = false;
        if (session!.LastPost is { Force: { } previous } old && old.Hero == hero.Id && previous != office.ForceId)
        {
            // 이적만으로 멸망을 추정하지 않는다. 이전 세력에 도시가 남았는지 확인한다.
            HashSet<byte> forces = [];
            var last = World.MaxCityId;
            for (ushort id = 1; id <= last; ++id)
                if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId is { } force)
                    forces.Add(force);
            if (forces.Count == 0) return;

            lost = !forces.Contains(previous);
        }

        var before = session.PendingDream;
        session.Observe(new(hero.Id, office.RoleId, office.ForceId), date, lost);
        if (before == DreamReview.None && session.PendingDream != DreamReview.None)
            World.RequestScreenReady();
    }
}
