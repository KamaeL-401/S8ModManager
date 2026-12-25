using System.Runtime.InteropServices;
using System.Text.Json;

namespace S8.Soul;

internal enum EventKind : ushort { Event = 1, ChronicleRun, ChronicleDone, Tavern, Execution, Release,
    ChronicleQuiet, EventQuiet,
    DuelWon, DuelLost, DuelDraw, DebateWon, DebateLost, DebateDraw }

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct SoulEvent(ushort Officer, EventKind Kind, ushort Number);

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<ushort, int, void> player;
    private readonly delegate* unmanaged<SoulEvent*, uint, uint> events;

    private readonly delegate* unmanaged<uint, uint, ushort*, uint, uint> executionKin;

    internal ushort[] ExecutionKin(ushort victim, ushort executor)
    {
        ushort* ids = stackalloc ushort[5200];
        int count = (int)executionKin(victim, executor, ids, 5200);
        return new ReadOnlySpan<ushort>(ids, count).ToArray();
    }

    public void Player(ushort id, bool reset) => player(id, reset ? 1 : 0);

    public int Peek(Span<SoulEvent> buffer)
    {
        fixed (SoulEvent* p = buffer)
            return checked((int)events(p, (uint)buffer.Length));
    }

    public void Acknowledge(int count) => events(null, (uint)count);
}

internal sealed partial class SoulSession
{
    internal Func<ushort, ushort, ushort[]> ExecutionKin { get; init; } = bridge.ExecutionKin;
    private Dictionary<string, int> rules = [];

    // 등록되지 않은 행동은 중립. 연의전은 각본 실행이 아니라 완료에만 점수를 준다.
    public void LoadRules(string path)
    {
        if (!File.Exists(path)) return;

        var next = new Dictionary<string, int>();
        using var doc = JsonDocument.Parse(File.ReadAllBytes(path));

        foreach (var pair in doc.RootElement.EnumerateObject())
        {
            var key = pair.Name;
            var parts = key.Split('.');
            bool allowed = key is "Execution" or "Release" or "Betrayal" or "Rescue" or "Relief" or "Promise" ||
                ChoiceKey(parts) || Enum.GetNames<Activity>().Contains(key) ||
                (parts.Length == 2 && parts[0] is "Event" or "ChronicleDone" or "Tavern" &&
                 ushort.TryParse(parts[1], out var n) && n > 0 && n <= (parts[0] == "Tavern" ? 600 : 1200)
                 && parts[1] == n.ToString());
            if (!allowed || !pair.Value.TryGetInt32(out var delta) || delta is < -200 or > 200 ||
                !next.TryAdd(key, delta))
                throw new InvalidDataException($"잘못된 선악 규칙: {key}");
        }

        rules = next;
    }

    public void SelectPlayer(ushort id)
    {
        if (marchHero != id)
        {
            pendingContest = null;
            generalReflection = null;
            reflections.Clear();
        }

        marchHero = state is null ? (ushort)0 : id;
        bridge.Player(marchHero, false);
        pendingJewels = jewels.TryGetValue(marchHero, out var growth) && growth.Opened != 0;
        RefreshMarchBlock(Today());
        FinishSuccession();
    }

    internal bool AwaitingSuccession => marchHero != 0 && state is { DreamHero: > 0 } current &&
        current.DreamHero != marchHero;

    internal void FinishSuccession()
    {
        if (AwaitingSuccession)
        {
            // 군주 교체나 후계 후보 지명만으로는 처리하지 않는다. 실제 조작 장수를 기준으로 한다.
            ushort former = state!.DreamHero;
            if (Today() is not { } day ||
                (bridge.Get(marchHero) ?? bridge.AdditionalHero(marchHero)) is not { } heir) return;

            Dictionary<ushort,Profile> profiles = [];
            if (state.DormantDream is { } secondary && bridge.Get(former) is { } predecessor)
                profiles[former] = predecessor with { Secondary = secondary };
            profiles[marchHero] = heir with { Secondary = heir.Dream };

            // 두 사람의 기억 색인을 연결하지 않는다. 기록서에는 후계자의 행적으로 한 번 남긴다.
            string text =
                $"「{ChronicleName(former)}」의 뒤를 이어 「{DreamTitles[heir.Dream]}」의 꿈을 품고 나아갔다.";
            Commit(profiles, new Dictionary<ushort, History>(), marchHero,
                [new(day.Year, day.Month, marchHero, text, MemoryKind.Succession, $"Player.{former}")],
                dormantDream: heir.Secondary);
        }

        RetryJewels();
    }

    public void Flush()
    {
        if (state is null) return;

        FlushSuccession();
        Span<SoulEvent> buffer = stackalloc SoulEvent[128];

        while (bridge.Peek(buffer) is int n && n > 0)
        {
            Record(buffer[..n]);
            bridge.Acknowledge(n);
        }
    }

    private void Score(Dictionary<ushort, Profile> profiles, ushort id, string key)
    {
        if (!rules.TryGetValue(key, out int delta) || delta == 0) return;
        if (!profiles.TryGetValue(id, out var current))
        {
            if (bridge.Get(id) is not { } original) return;
            current = original;
        }

        profiles[id] = current with { Good = (sbyte)Math.Clamp(current.Good + delta, -100, 100) };
    }

    public void Record(ReadOnlySpan<SoulEvent> rows)
    {
        if (state is null) return;

        List<Experience> memories = [];
        Dictionary<ushort, History> changes = [];
        Dictionary<ushort, Profile> profiles = [];
        HashSet<SoulEvent>? decisions = null;
        SoulEvent? contest = null;
        List<(ushort Hero, ushort Stage, int Sequence, Profile Profile, string? General)>? completed = null;

        foreach (var (id, source, number) in rows)
        {
            var kind = source switch
            {
                EventKind.ChronicleQuiet => EventKind.ChronicleDone,
                EventKind.EventQuiet => EventKind.Event,
                _ => source
            };

            if (id is 0 or ushort.MaxValue || !Enum.IsDefined(kind) ||
                number == 0) continue;

            if (kind >= EventKind.DuelWon)
            {
                if (id == marchHero && number <= 5200 && number != id)
                    contest = new(id, kind, number);
                continue;
            }

            var key = $"{kind}.{number}";
            if (kind is EventKind.Execution or EventKind.Release)
            {
                if (number > 5200 || number == id || !(decisions ??= []).Add(new(id, kind, number))) continue;

                bool kill = kind == EventKind.Execution;
                var action = kill ? MemoryKind.Execution : MemoryKind.Release;
                var date = Today().GetValueOrDefault();
                if (Recall(id, number, action).Any(e => e.Officer == id &&
                    (kill || (e.Year == date.Year && e.Month == date.Month)))) continue;

                string text = $"포로로 잡은 「{ChronicleName(number)}」을 {(kill ? "처형" : "석방")}했다.";
                memories.Add(new(date.Year, date.Month, id, text, action, key, number));
                if (kill)
                {
                    // 가족별 기억을 함께 저장해 불러올 때 현재 가족 관계로 다시 판정하지 않는다.
                    foreach (ushort relative in ExecutionKin(number, id))
                        memories.Add(new(date.Year, date.Month, id, text, MemoryKind.Grudge, key, relative));
                }

                Score(profiles, id, kind.ToString());
                continue;
            }

            if (number > (kind == EventKind.Tavern ? 600 : 1200)) continue;

            if (!changes.TryGetValue(id, out var h))
            {
                h = GetHistory(id) ?? new History();
                h = h with { Events = h.Events is null ? [] : new(h.Events) };
            }

            var counts = h.Events!;
            uint before = counts.GetValueOrDefault(key);
            if (before == uint.MaxValue || (kind == EventKind.ChronicleDone && before != 0))
                continue;

            counts[key] = before + 1;
            changes[id] = h;
            if (kind is EventKind.ChronicleDone or EventKind.Tavern)
            {
                if (!Remember(id, key, changes, memories,
                    kind == EventKind.Tavern ? MemoryKind.Tavern : MemoryKind.Chronicle))
                    continue;
                var action = memories[^1];
                Score(profiles, action.Officer,
                    !rules.ContainsKey(key) && action.Kind is MemoryKind.Betrayal or MemoryKind.Rescue
                    ? action.Kind.ToString() : key);
            }
            else if (kind == EventKind.Event) Score(profiles, id, key);

            if (id != marchHero || before != 0) continue;

            string? general = source == EventKind.Event ? GeneralReflections.Line(number) : null;
            if (general == null &&
                (source != EventKind.ChronicleDone || !ChronicleReflections.Lines.ContainsKey(number)))
                continue;

            if ((profiles.TryGetValue(id, out var updated) ? updated : bridge.Get(id)) is { } speaker)
                (completed ??= []).Add((id, number, lastSequence + memories.Count, speaker, general));
        }

        Commit(profiles, changes, state.DreamHero, memories);
        if (contest.HasValue) pendingContest = contest;
        if (completed == null) return;

        foreach (var (hero, stage, sequence, profile, general) in completed)
        {
            Recollection memory = Recollection.None;
            foreach (var item in Recall(hero))
            {
                if (item.Sequence > sequence || item.Other == 0) continue;

                var peer = item.Officer == hero ? item.Other : item.Officer;
                var relation = reactions.GetValueOrDefault(hero < peer ? (hero,peer) : (peer,hero));
                if (item.Kind == MemoryKind.Choice &&
                    relation.Reason is (Recollection.Friend or Recollection.Marriage) ||
                    item.Other == hero && relation.Actor == item.Officer && relation.Matches(item.Kind))
                {
                    memory = relation.Reason;
                    break;
                }
            }

            if (general != null)
            {
                if (reflections.Count == 0)
                    generalReflection = (hero, GeneralReflections.Compose(stage, general, profile, memory));
            }
            else
            {
                generalReflection = null;
                reflections.Enqueue((hero, ChronicleReflections.Compose(stage, profile, memory)));
            }
        }
    }
}
