namespace S8.Scripting;

// The strategic (map) AI policy items the manager can switch. Item numbers are the
// native side's, 1..25, listed above set_ai_policy in ai_services.inl.
// 17..20은 전장 시야·전술·원군 처리다.
// 21·22는 태수 등용·계략의 담당 후보 보강이다.
// 24는 원군 탐색 범위와 그 병력을 예상하는 전략 판단이다.
// 23은 수송 담당 보전과 목적지·운반량 재판단이다.
public static class StrategicAi
{
    // False when the policy request could not be completed. Owned byte patches
    // awaiting a safe apply/restore boundary keep their pending request.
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

    // The historical regions of policy item 16: how much the force of this ruler wants a city, in
    // percent of an ordinary one (0 = never march on it, at most 1000).
    // sinceYear: the year from which the city counts for him; before it he never marches on it.
    public static unsafe bool SetRegionWeight(int rulerOfficerId, int cityId, int percent, int sinceYear = 0) =>
        Native.Call(Operation.SetAiRegionWeight, (ulong)(rulerOfficerId | cityId << 16),
            percent | (long)sinceYear << 16) == 1;

    public static unsafe void ClearRegionWeights() => Native.Call(Operation.SetAiRegionWeight, 0, 0);

    // What the romance events ask of the map, kept by policy item 16 until the event has run or can
    // no longer run. A hold: no other AI force marches on the city while this ruler holds it, and he
    // wants it while he does not.
    public static unsafe bool SetEventHold(int eventId, int rulerOfficerId, int cityId) =>
        Native.Call(Operation.SetAiEventRule, EventRule(1, eventId, rulerOfficerId, cityId), 0) == 1;

    // No AI force takes this ruler's last city.
    public static unsafe bool SetEventRuler(int eventId, int rulerOfficerId) =>
        Native.Call(Operation.SetAiEventRule, EventRule(2, eventId, rulerOfficerId, 0), 0) == 1;

    // No other AI force marches on the emperor's city while this ruler holds it.
    public static unsafe bool SetEnthroner(int rulerOfficerId) =>
        Native.Call(Operation.SetAiEventRule, EventRule(3, 0, rulerOfficerId, 0), 0) == 1;

    // The two rulers' AI forces do not march on each other until the event has run or cannot run,
    // or until the month named; the event or the year may be 0.
    public static unsafe bool SetEventTruce(int eventId, int rulerOfficerId, int otherOfficerId, int untilYear,
        int untilMonth) =>
        Native.Call(Operation.SetAiEventRule, EventRule(4, eventId, rulerOfficerId, 0),
            (long)(ushort)otherOfficerId | (long)(untilYear > 0 ? untilYear * 12 + untilMonth : 0) << 16) == 1;

    // Once the event has run (0 for none) and the month has come (year 0 for none) this ruler's AI
    // goes for every city of the other ruler, and no other AI force marches on them.
    public static unsafe bool SetEventCampaign(int afterEventId, int rulerOfficerId, int againstOfficerId,
        int sinceYear,
        int sinceMonth) =>
        Native.Call(Operation.SetAiEventRule, EventRule(5, afterEventId, rulerOfficerId, 0),
            (long)(ushort)againstOfficerId | (long)(sinceYear > 0 ? sinceYear * 12 + sinceMonth : 0) << 16) == 1;

    // The event comes after another event (or a whole romance) and waits for a month (year 0 for none).
    // When those have come and the event still cannot run for six months, or the game marks it
    // impossible, the history has gone another way and every limit of the historical AI is lifted.
    public static unsafe bool SetEventOrder(int eventId, int afterId, bool afterRomance, int sinceYear,
        int sinceMonth) =>
        Native.Call(Operation.SetAiEventRule, EventRule(6, eventId, afterId, afterRomance ? 1 : 0),
            sinceYear > 0 ? sinceYear * 12 + sinceMonth : 0) == 1;

    // The event does not come before the month its history happened in: until then its conditions do not hold.
    public static unsafe bool SetEventFloor(int eventId, int year, int month) =>
        Native.Call(Operation.SetAiEventRule, EventRule(7, eventId, 0, 0), year * 12 + month) == 1;

    public static unsafe void ClearEventRules() => Native.Call(Operation.SetAiEventRule, 0, 0);

    private static ulong EventRule(int kind, int eventId, int rulerOfficerId, int cityId) =>
        (ulong)kind << 56 | (ulong)(ushort)eventId << 32 | (ulong)(ushort)rulerOfficerId << 16 | (byte)cityId;
}
