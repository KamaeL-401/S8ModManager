using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum BattleStatKind { Attack, Defense }

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatUnitRecord
{
    public BattleUnitRecord Unit;
    public int Morale, Reserved;
}

// The game computed a battle unit's final attack or defense for one exchange, after its
// own trait bonus. Handlers add to Delta; the deltas of every mod are summed and the
// result kept at 0 or more. Officers are the unit's (0xFFFF for an empty place), each
// with the IDs of their three traits (0 for none).
public sealed unsafe class BattleStatRequest
{
    internal BattleStatRequest(ulong sessionId, BattleStatKind kind, long amount, BattleStatUnitRecord unit)
    {
        SessionId = sessionId;
        Kind = kind;
        Amount = amount;
        Soldiers = unit.Unit.Soldiers;
        Capacity = unit.Unit.Capacity;
        Morale = unit.Morale;
        var officers = new ushort[3];
        var traits = new ushort[3][];
        for (int member = 0; member < 3; ++member)
        {
            officers[member] = unit.Unit.Officers[member];
            traits[member] = [unit.Unit.Personalities[member * 3], unit.Unit.Personalities[member * 3 + 1],
                unit.Unit.Personalities[member * 3 + 2]];
        }
        Officers = officers;
        Traits = traits;
    }

    public ulong SessionId { get; }
    public BattleStatKind Kind { get; }
    public long Amount { get; }
    public uint Soldiers { get; }
    public uint Capacity { get; }
    public int Morale { get; }
    public IReadOnlyList<ushort> Officers { get; }
    public IReadOnlyList<IReadOnlyList<ushort>> Traits { get; }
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
