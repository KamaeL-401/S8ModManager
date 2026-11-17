namespace S8.Scripting;

public sealed unsafe partial class GameWorld
{
    // Adds percent points (-100..100) to the chance that the player's raid wounds the target
    // lethally (the game's own chance is 50). Kept until set again; 0 restores the game's.
    public void SetRaidLethalBonus(int percent) =>
        Native.Call(Operation.SetRaidLethalBonus, unchecked((ulong)Math.Clamp(percent, -100, 100)));
}
