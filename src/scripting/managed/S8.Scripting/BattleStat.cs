using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum BattleStatKind { Attack, Defense, Move, BurnDamage, TacticReceive, TacticUses, TacticEnvironment }

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatSideRecord
{
    public BattleUnitRecord Unit;
    public int Morale, Present;
    public byte Terrain, Troop, Side;
    private byte reserved0;
    private uint reserved1;
}

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatUnitRecord
{
    public BattleStatSideRecord Self, Opponent;
    public int Tactic, TacticKind;
    public int Allies, Enemies;
    public int Weather, Wind, WindDirection;
    public int StepCost;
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
        Terrain = side.Terrain;
        Troop = side.Troop;
        Defending = side.Side != 0;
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
    // The tile's terrain (1 road, 2 plain, 3 wasteland, 4 grassland, 5 forest, 6 marsh,
    // 7 mountain, 8 river, 9 lake, 10 bridge, 11 ford, 12 rock), 0 when unknown.
    public byte Terrain { get; }
    // The troop type (1..4 infantry, 5..8 cavalry, 9..12 archers, 13..16 ships), 0 when unknown.
    public byte Troop { get; }
    // On the defending side of the battle (the side game effect 183 applies to).
    public bool Defending { get; }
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
        Tactic = unit.Tactic;
        TacticKind = unit.TacticKind;
        Allies = unit.Allies;
        Enemies = unit.Enemies;
        Weather = unit.Weather;
        Wind = unit.Wind;
        WindDirection = unit.WindDirection;
        StepCost = unit.StepCost;
    }

    public ulong SessionId { get; }
    public BattleStatKind Kind { get; }
    public long Amount { get; }
    public BattleStatSide Self { get; }
    public BattleStatSide? Opponent { get; }
    // The tactic of the exchange (the numbers of game effect 157) and its line (1 infantry,
    // 2 cavalry, 3 archer, 4 ship, 5 strategy, 6 support, 7 sorcery, 8 siege); 0 for a
    // normal attack.
    public int Tactic { get; }
    public int TacticKind { get; }
    // Units with soldiers left on this unit's side (itself included) and on the other.
    public int Allies { get; }
    public int Enemies { get; }
    // The battle's weather (0 clear, 1 cloudy, 2 rain, 3 heavy rain, 4 snow), wind strength
    // (0 calm .. 3) and wind direction (0 north, 1 north-east, 2 south-east, 3 south,
    // 4 south-west, 5 north-west; 255 with no wind).
    public int Weather { get; }
    public int Wind { get; }
    public int WindDirection { get; }
    // Move only: what one open-ground tile costs this unit's troop (the budget is 60).
    public int StepCost { get; }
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

    private Action<BattleStatRequest>? tacticReceiveRequested;
    private Action<BattleStatRequest>? tacticUsesRequested;
    private Action<BattleStatRequest>? tacticEnvironmentRequested;

    // Set Delta to -1 to block this tactic effect on the receiving unit.
    public event Action<BattleStatRequest>? TacticReceiveRequested
    {
        add
        {
            if (tacticReceiveRequested == null)
                Native.Call(Operation.WatchTacticReceive, 1);
            tacticReceiveRequested += value;
        }
        remove
        {
            if (tacticReceiveRequested == null)
                return;
            tacticReceiveRequested -= value;
            if (tacticReceiveRequested == null)
                Native.Call(Operation.WatchTacticReceive);
        }
    }

    // At tactic-list initialization, Amount is the starting count. Set a negative Delta
    // to lower it. Across mods the lowest resulting count wins, with a minimum of zero.
    // Only the unit's officers and traits, tactic number and tactic line are available.
    public event Action<BattleStatRequest>? TacticUsesRequested
    {
        add
        {
            if (tacticUsesRequested == null)
                Native.Call(Operation.WatchTacticUses, 1);
            tacticUsesRequested += value;
        }
        remove
        {
            if (tacticUsesRequested == null)
                return;
            tacticUsesRequested -= value;
            if (tacticUsesRequested == null)
                Native.Call(Operation.WatchTacticUses);
        }
    }

    // Amount is the primary environmental condition code. A positive Delta bypasses it.
    public event Action<BattleStatRequest>? TacticEnvironmentRequested
    {
        add
        {
            if (tacticEnvironmentRequested == null)
                Native.Call(Operation.WatchTacticEnvironment, 1);
            tacticEnvironmentRequested += value;
        }
        remove
        {
            if (tacticEnvironmentRequested == null)
                return;
            tacticEnvironmentRequested -= value;
            if (tacticEnvironmentRequested == null)
                Native.Call(Operation.WatchTacticEnvironment);
        }
    }

    private bool DispatchBattleStat(int owner, int value)
    {
        BattleStatUnitRecord unit;
        Native.Call(Operation.ReadBattleStatUnit, 0, 0, &unit, (uint)sizeof(BattleStatUnitRecord));
        var request = new BattleStatRequest(SessionId, (BattleStatKind)owner, value, unit);
        if (request.Kind == BattleStatKind.TacticReceive)
            tacticReceiveRequested?.Invoke(request);
        else if (request.Kind == BattleStatKind.TacticUses)
            tacticUsesRequested?.Invoke(request);
        else if (request.Kind == BattleStatKind.TacticEnvironment)
            tacticEnvironmentRequested?.Invoke(request);
        else
            battleStatRequested?.Invoke(request);
        if (request.Delta != 0)
            Native.Call(Operation.AddBattleStat, unchecked((ulong)request.Delta));
        return true;
    }
}
