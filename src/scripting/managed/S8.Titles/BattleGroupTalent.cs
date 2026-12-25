#if PUNGUN_NEXT_CHRONICLES
namespace S8.Titles;

// IDs are logical ChronicleScript rooms. Editor files 01..40 retain rooms 17..56.
internal enum TalentChronicle
{
    Recommendation = 57, WhiteHorseTemple, GanluTemple, HandanTerrace, LangyaTerrace, Appointment
}

// One instance per world session. Observe a deployed, living unit in battle, never a formation preview.
// A session reset can also mean loading another save. Only a confirmed settlement can issue a referral.
internal sealed class BattleGroupTalent
{
    internal sealed record Referral(ulong Battle, ushort Founder, string GroupKey);
    private Referral? fielded;
    private ulong closedThrough;

    internal void Observe(ulong battle, ushort hero, ushort leader, uint soldiers,
        BattleGroupState state, BattleGroupTable table)
    {
        if (battle <= closedThrough || hero is 0 or ushort.MaxValue || leader != hero || soldiers == 0 ||
            state.FounderId != hero || state.ProtagonistKey is not { Length: > 0 } key ||
            state.ProtagonistLevel < 1 || state.ProtagonistLevel > table.MaxLevel ||
            state.Assignments.GetValueOrDefault(leader) != key ||
            table.Find(key) is not { Protagonist: true } group ||
            (group.Officer != 0 && group.Officer != hero) ||
            BattleGroups.Refusal(group, leader, hero, false, state.Assignments) is not null)
            return;
        if (fielded is null || fielded.Battle < battle)
            fielded = new(battle, hero, key);
    }

    internal Referral? Finish(ulong battle, ushort hero, BattleGroupState state, bool settled)
    {
        if (battle <= closedThrough) return null;

        closedThrough = battle;
        if (fielded is not { } seen || seen.Battle > battle) return null;

        fielded = null;
        return settled && seen.Battle == battle && seen.Founder == hero &&
            state.FounderId == hero && state.ProtagonistKey == seen.GroupKey ? seen : null;
    }
}
#endif
