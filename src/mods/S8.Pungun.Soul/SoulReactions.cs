using System.Runtime.InteropServices;

namespace S8.Soul;

// soul_reactions.h와 같은 순서. Actor는 사건을 일으킨 장수이며 말하는 장수와 다를 수 있다.
internal enum Recollection : byte
{
    None, Rescue, Betrayal, Promise, Friend, Marriage, Promotion, Demotion, Fall, Recovery, Release, Grudge
}

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct Reaction(ushort Actor, ushort Other, Recollection Reason, sbyte Trust)
{
    internal bool Matches(MemoryKind kind) => (kind, Reason) is
        (MemoryKind.Rescue, Recollection.Rescue) or (MemoryKind.Betrayal, Recollection.Betrayal) or
        (MemoryKind.Release, Recollection.Release) or (MemoryKind.Grudge, Recollection.Grudge) or
        (MemoryKind.Promise, Recollection.Promise);
}

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<Reaction*, int, void> publishReactions;
    private readonly delegate* unmanaged<ushort, ushort, Reaction*, void> readReaction;
    private readonly delegate* unmanaged<uint, int> readHonor;

    internal int ReadHonor(ushort id) => readHonor(id);

    internal void PublishReactions(Reaction[] rows)
    {
        fixed (Reaction* p = rows) publishReactions(p, rows.Length);
    }

    internal Reaction ReadReaction(ushort speaker, ushort listener)
    {
        Reaction result;
        readReaction(speaker, listener, &result);
        return result;
    }
}

internal sealed partial class SoulSession
{
    // 저장된 사건을 순번대로 읽을 때와 새 사건을 확정할 때 같은 규칙을 적용한다.
    private readonly Dictionary<(ushort, ushort), Reaction> reactions = [];
    internal Func<ushort, int> Honor { get; init; } = bridge.ReadHonor;

    private bool RememberReaction(Experience item)
    {
        var reason = item.Kind switch
        {
            MemoryKind.Release => Recollection.Release,
            MemoryKind.Grudge => Recollection.Grudge,
            MemoryKind.Rescue => Recollection.Rescue,
            MemoryKind.Betrayal => Recollection.Betrayal,
            MemoryKind.Promise when item.Outcome == "Fulfilled" => Recollection.Promise,
            MemoryKind.Choice when item.Outcome == "Friend" => Recollection.Friend,
            MemoryKind.Choice when item.Outcome == "Married" => Recollection.Marriage,
            MemoryKind.Promotion => Recollection.Promotion,
            MemoryKind.Demotion => Recollection.Demotion,
            MemoryKind.Fall => Recollection.Fall,
            MemoryKind.Recovery => Recollection.Recovery,
            _ => Recollection.None
        };

        if (reason == Recollection.None) return false;

        var actor = item.Officer;
        // 직책과 세력 변화는 개인의 화제다. 같은 사건에 등장한 장수에게 임의로 원한을 부여하지 않는다.
        bool personal = reason is >= Recollection.Promotion and <= Recollection.Recovery;
        ushort other = personal ? (ushort)0 : item.Other;
        if (actor == other || (other == 0 && !personal)) return false;

        var pair = actor < other ? (actor, other) : (other, actor);
        var previous = reactions.GetValueOrDefault(pair);
        int strength = 2 * item.HonorBand;

        int trust = reason switch
        {
            Recollection.Grudge => -10 - strength,
            Recollection.Release => 4 + strength,
            Recollection.Betrayal => -8 - strength,
            Recollection.Rescue => 6 + strength,
            Recollection.Promise => previous.Trust >= 3 ? previous.Trust : previous.Trust + 1,
            Recollection.Friend => Math.Max(3, (int)previous.Trust),
            Recollection.Marriage => Math.Max(5, (int)previous.Trust),
            _ => 0
        };

        // 석방으로 가족의 원한이나 구명의 은혜를 덮지 않는다.
        if (reason == Recollection.Release &&
            (previous.Reason is Recollection.Grudge or Recollection.Rescue || previous.Trust > trust))
            return false;

        // 약속을 지켜도 남은 불신이나 큰 은혜의 방향은 뒤집히지 않는다.
        var next = reason == Recollection.Promise && (trust < 0 || previous.Trust >= 3)
            ? previous with { Trust = (sbyte)trust }
            : new Reaction(actor, other, reason, (sbyte)trust);
        if (previous == next) return false;

        reactions[pair] = next;
        return true;
    }
}
