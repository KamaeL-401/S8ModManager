namespace S8.Scripting;

// The strategic (map) AI policy items the manager can switch. Item numbers are the
// native side's, 1..15, listed above set_ai_policy in ai_services.inl.
public static class StrategicAi
{
    // False when the item's sites no longer hold the game's own bytes (another mod
    // changed them first) or the write failed; nothing is changed then.
    public static unsafe bool SetPolicy(int item, bool enabled) =>
        Native.Call(Operation.SetAiPolicy, (ulong)item, enabled ? 1 : 0) == 1;

    // Parameters 9..20 are listed in ai_services.inl.
    // One of the game's own AI tuning values: 1 sure-march margin (percent over even),
    // 2 roll for a narrow lead, 3 narrow-lead margin, 4 food days a march must have,
    // 5 food kept back, 6 margin taken off against a rival, 7 battle turn the defender's
    // outposts start to fall back, 8 alert reach of a guarded building in tiles.
    // null puts the game's value back. Returns the game's own value, or null when refused.
    public static unsafe int? SetParameter(int parameter, int? value)
    {
        long original = Native.Call(Operation.SetAiParameter, (ulong)parameter, value ?? -1000000);
        return original < 0 ? null : (int)(original - 0x100000000);
    }
}
