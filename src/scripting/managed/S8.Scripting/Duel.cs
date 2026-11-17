namespace S8.Scripting;

public sealed unsafe partial class GameWorld
{
    // In every duel the officer takes part in, plain cards (1..5) below floor are raised to it
    // when the duel is dealt. Only one officer at a time; floor 0 (or officerId 0) turns it off.
    public void SetDuelCardFloor(ushort officerId, int floor) =>
        Native.Call(Operation.SetDuelCardFloor, officerId, Math.Clamp(floor, 0, 5));
}
