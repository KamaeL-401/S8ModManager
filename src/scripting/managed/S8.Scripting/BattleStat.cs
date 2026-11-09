using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum BattleStatKind { Attack, Defense }

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatSideRecord
{
    public BattleUnitRecord Unit;
    public int Morale, Present;
}

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatUnitRecord
{
    public BattleStatSideRecord Self, Opponent;
}

// One side of an exchange. Officers are the unit's (0xFFFF for an empty place), each
// with the IDs of their three traits (0 for none).
public sealed unsafe class BattleStatSide
{
    internal BattleStatSide(BattleStatSideRecord side)
    {
        Soldiers = side.Unit.Soldiers;
        Capacity = side.Unit.Capacity;
        Morale = side.Morale;
        var officers = new ushort[3];
        var traits = new ushort[3][];
        for (int member = 0; member < 3; ++member)
        {
            officers[member] = side.Unit.Officers[member];
            traits[member] = [side.Unit.Personalities[member * 3], side.Unit.Personalities[member * 3 + 1],
                side.Unit.Personalities[member * 3 + 2]];
        }
        Officers = officers;
        Traits = traits;
    }

    public uint Soldiers { get; }
    public uint Capacity { get; }
    public int Morale { get; }
    public IReadOnlyList<ushort> Officers { get; }
    public IReadOnlyList<IReadOnlyList<ushort>> Traits { get; }
}

// The game computed a battle unit's final attack or defense for one exchange, after its
// own trait bonus. Handlers add to Delta; the deltas of every mod are summed and the
// result kept at 0 or more. Opponent is the unit hit (attack) or the attacker (defense),
// null when the game asks without one (the forecast screen may).
public sealed class BattleStatRequest
{
    internal BattleStatRequest(ulong sessionId, BattleStatKind kind, long amount, in BattleStatUnitRecord unit)
    {
        SessionId = sessionId;
        Kind = kind;
        Amount = amount;
        Self = new BattleStatSide(unit.Self);
        Opponent = unit.Opponent.Present != 0 ? new BattleStatSide(unit.Opponent) : null;
    }

    public ulong SessionId { get; }
    public BattleStatKind Kind { get; }
    public long Amount { get; }
    public BattleStatSide Self { get; }
    public BattleStatSide? Opponent { get; }
    public long Delta { get; set; }
}

public sealed unsafe partial class GameWorld
{
    private Action<BattleStatRequest>? battleStatRequested;

    // Runs inside the game's battle computation, many times per exchange (the forecast
    // shown before an attack asks too); keep handlers short. Subscribing turns the native
    // event on.
    public event Action<BattleStatRequest>? BattleStatRequested
    {
        add
        {
            battleStatRequested += value;
            Native.Call(Operation.WatchBattleStat, 1);
        }
        remove => battleStatRequested -= value;
    }

    private bool DispatchBattleStat(int owner, int value)
    {
        BattleStatUnitRecord unit;
        Native.Call(Operation.ReadBattleStatUnit, 0, 0, &unit, (uint)sizeof(BattleStatUnitRecord));
        var request = new BattleStatRequest(SessionId, owner == 0 ? BattleStatKind.Attack : BattleStatKind.Defense, value, unit);
        battleStatRequested?.Invoke(request);
        if (request.Delta != 0)
            Native.Call(Operation.AddBattleStat, unchecked((ulong)request.Delta));
        return true;
    }
}
