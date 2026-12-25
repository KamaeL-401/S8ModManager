using System.Runtime.InteropServices;

namespace S8.Scripting;

public enum BattleStatKind { Attack, Defense, Move, BurnDamage, TacticReceive, TacticUses, TacticEnvironment,
    BurnMorale, TacticArea, TacticHit, TacticRange, TacticImmunity, TacticEquipment, TacticSiegeUnitPower,
    TacticDeployment, RepeatAttack, StatusChance, TacticSelfTarget, TacticExtinguish, NormalAttackRange, StatusReceive,
    TacticGrant, Initiative, AmbushDetection, MoveCost, DailyRecovery, NearbyAttack, NearbyDefense, TrapPreview,
    TrapDetection, TrapMorale, PrivateTroopDeployment, PrivateTroopSettlement, PrivateTroopSettled,
    PrivateTroopCapacity, TacticCommitted, NormalAttackCommitted, BowTacticAvailability, TacticDefenseCommitted,
    MoraleLoss, AmbushPanicSucceeded, TacticPower,
    // A unit's attack and defense in a battle the strategy map computes without a battlefield (forces the
    // player does not lead). Only Self's officers and soldiers are known; Delta is added the same way.
    MapAttack, MapDefense,
    // AI 출진에서 부대를 짤 때 부대장의 정규군 상한(Amount, Self.Capacity). Delta 를 음수로 주면 그만큼 정규군 자리를 비워 둔다.
    // 비운 정규군은 도시에 남고, 그 자리는 PrivateTroopDeployment 에서 사병으로 채운다.
    PrivateTroopReserve,
    // 출진 부대 상세 화면 「능력」 패널의 공격·방어 표시 값(Amount). 부대장·병종(Self.Troop)·병사 수만 안다. Delta 를 더해 보인다.
    UnitPanelAttack, UnitPanelDefense }

public enum TacticAreaPattern { ThroughTarget = 3, AroundTarget = 9 }
public enum BattleStatusSource { Direct, Trap, SelfTriggered, BattleEvent }

[StructLayout(LayoutKind.Sequential)]
internal struct BattleStatSideRecord
{
    public BattleUnitRecord Unit;
    public int Morale, Present;
    public byte Terrain, Troop, Side;
    public byte BattleDay;
    public byte HasPosition;
    public byte AmbushAttack;
    private ushort reserved2;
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
        Position = side.HasPosition != 0 ? (side.Unit.X, side.Unit.Y) : null;
        Troop = side.Troop;
        Defending = side.Side != 0;
        AmbushAttack = side.AmbushAttack != 0;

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

    public (int Column, int Row)? Position { get; }
    // The troop type (1..4 infantry, 5..8 cavalry, 9..12 archers, 13..16 ships), 0 when unknown.
    public byte Troop { get; }
    // On the defending side of the battle (the side game effect 183 applies to).
    public bool Defending { get; }
    public bool AmbushAttack { get; }
    public IReadOnlyList<ushort> Officers { get; }
    public IReadOnlyList<IReadOnlyList<ushort>> Traits { get; }
}

// The game computed a battle unit's final attack or defense for one exchange, after its
// own trait bonus. Handlers add to Delta; the deltas of every mod are summed and the
// result kept at 0 or more. Opponent is the unit hit (attack) or the attacker (defense),
// null when the game asks without one (the forecast screen may).
public sealed class BattleStatRequest
{
    internal BattleStatRequest(ulong sessionId, BattleStatKind kind, long amount, in BattleStatUnitRecord unit,
        bool isExecuting)
    {
        SessionId = sessionId;
        Kind = kind;
        Amount = amount;
        Self = new BattleStatSide(unit.Self);
        BattleDay = unit.Self.BattleDay;
        Opponent = unit.Opponent.Present != 0 ? new BattleStatSide(unit.Opponent) : null;
        DestinationTerrain = kind == BattleStatKind.MoveCost ? unit.Tactic : 0;
        Tactic = kind == BattleStatKind.MoveCost ? 0 : unit.Tactic;
        TacticKind = unit.TacticKind;
        Allies = unit.Allies;
        Enemies = unit.Enemies;
        Weather = unit.Weather;
        Wind = unit.Wind;
        WindDirection = unit.WindDirection;
        StepCost = kind is BattleStatKind.Move or BattleStatKind.MoveCost ? unit.StepCost : 0;
        NearbyTrait =
            kind is BattleStatKind.NearbyAttack or BattleStatKind.NearbyDefense ? (ushort)unit.StepCost : (ushort)0;
        Status = kind == BattleStatKind.StatusChance ? unit.StepCost : kind == BattleStatKind.StatusReceive
            ? (int)amount : 0;
        StatusSource =
            kind == BattleStatKind.StatusReceive ? (BattleStatusSource)unit.StepCost : BattleStatusSource.Direct;
        SecondaryEffect = kind == BattleStatKind.TacticArea && unit.StepCost != 0;
        IsExecuting = isExecuting;
    }

    public ulong SessionId { get; }
    public BattleStatKind Kind { get; }
    public long Amount { get; }
    public int BattleDay { get; }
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
    public ushort NearbyTrait { get; }
    // StatusChance and StatusReceive: the game's status ID.
    public int Status { get; }
    public BattleStatusSource StatusSource { get; }
    public bool SecondaryEffect { get; }
    public int DestinationTerrain { get; }
    // TacticUses only: the initial count and its optional upper bound.
    public int? StartingUses { get; set; }
    public int? StartingUsesLimit { get; set; }
    // BurnDamage, BurnMorale and MoraleLoss only: prevents the loss regardless of Delta.
    public bool PreventLoss { get; set; }
    public TacticAreaPattern? Area { get; set; }
    public long Delta { get; set; }
    // The game is processing a committed action or checking the command that will execute it.
    public bool IsExecuting { get; }

    public (ushort Officer, ushort Personality, string Speech)? Activation { get; set; }

    // Collect an applied effect's line. The game shows each holder's unique trait once per action.
    public void QueueActivation(ushort officer, ushort personality, string speech) =>
        QueueActivation(officer, personality, speech, null);

    public unsafe void QueueActivation(ushort officer, ushort personality, string speech, string? caption)
    {
        if (!IsExecuting)
            return;

        bool hasCaption = !string.IsNullOrEmpty(caption);
        var message = hasCaption ? string.Concat(speech, "\0", caption) : speech;
        fixed (char* text = message)
            Native.Call(Operation.QueueTacticActivation, ((ulong)personality << 16) | officer,
                argument: hasCaption ? speech.Length + 1 : 0,
                data: text, bytes: (uint)(message.Length + 1) * sizeof(char));
    }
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

    private Action<BattleStatRequest>? tacticAreaRequested;

    // Amount is the game's current primary area code. Set Area to propose a replacement.
    public event Action<BattleStatRequest>? TacticAreaRequested
    {
        add
        {
            if (tacticAreaRequested == null)
                Native.Call(Operation.WatchTacticArea, 1);
            tacticAreaRequested += value;
        }
        remove
        {
            if (tacticAreaRequested == null)
                return;
            tacticAreaRequested -= value;
            if (tacticAreaRequested == null)
                Native.Call(Operation.WatchTacticArea);
        }
    }

    private bool DispatchBattleStat(int owner, int value)
    {
        var handlers = (BattleStatKind)owner switch
        {
            BattleStatKind.TacticReceive => tacticReceiveRequested,
            BattleStatKind.TacticUses => tacticUsesRequested,
            BattleStatKind.TacticEnvironment => tacticEnvironmentRequested,
            BattleStatKind.TacticArea => tacticAreaRequested,
            _ => battleStatRequested,
        };

        if (handlers is null)
            return true;

        BattleStatUnitRecord unit;
        bool isExecuting =
            Native.Call(Operation.ReadBattleStatUnit, 0, 0, &unit, (uint)sizeof(BattleStatUnitRecord)) == 1;
        var request = new BattleStatRequest(SessionId, (BattleStatKind)owner, value, unit, isExecuting);
        handlers(request);

        if (request.Kind == BattleStatKind.TacticUses)
        {
            if (request.StartingUses is int uses)
                Native.Call(Operation.AddBattleStat, unchecked((ulong)(uses - request.Amount)), 1);
            if (request.StartingUsesLimit is int limit)
                Native.Call(Operation.AddBattleStat, unchecked((ulong)(limit - request.Amount)));
        }
        else if (request.Kind == BattleStatKind.TacticArea)
        {
            if (request.Area is TacticAreaPattern area)
                Native.Call(Operation.AddBattleStat, (ulong)area);
            return true;
        }

        if (request.PreventLoss
            && request.Kind is (BattleStatKind.BurnDamage or BattleStatKind.BurnMorale or BattleStatKind.MoraleLoss))
            Native.Call(Operation.AddBattleStat, argument: 1);
        else if (request.Delta != 0)
            Native.Call(Operation.AddBattleStat, unchecked((ulong)request.Delta));
        if (isExecuting && (request.Delta != 0 || request.PreventLoss) && request.Activation is { } activation)
            request.QueueActivation(activation.Officer, activation.Personality, activation.Speech);
        return true;
    }
}
