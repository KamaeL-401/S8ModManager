namespace SoulUtility;

internal sealed record Memory(string Id, string Kind, string Subject);
internal sealed record Proposal(string Target, string Source, string? Proposer = null, bool AidsTarget = true);
internal sealed record Reason(string MemoryId, int Weight);
internal sealed record Judgment(string Stance, int Score, IReadOnlyList<Reason> Reasons);

internal static class SoulJudgment
{
    // Only completed stages enter here. The caller owns a separate ledger per campaign and officer.
    public static Memory? ReadStage(int chronicle, int stage, string officer) =>
        (chronicle, stage, officer) switch
        {
            (208, 907, "관우") => new("208/907", "rescue", "유봉"),
            (208, 907, "유봉") => new("208/907", "rescuedOther", "관우"),
            (208, 670, "관우") => new("208/670", "captured", "손권군"),
            _ => null
        };

    public static Judgment Decide(string dream, IEnumerable<Memory> memories, Proposal proposal)
    {
        var reasons = new List<Reason>();
        foreach (var memory in memories.DistinctBy(item => item.Id))
        {
            bool target = proposal.Target == memory.Subject;
            bool source = proposal.Source == memory.Subject;

            int weight = (dream, memory.Kind) switch
            {
                ("의협", "rescue") when target => proposal.AidsTarget ? 2 : -2,
                ("의협", "rescue") when proposal.Proposer == memory.Subject => 1,
                ("의협", "pledge") when source => -3,
                ("안전", "shelter") when target && proposal.AidsTarget => 2,
                ("안전", "loss") when source => -3,
                ("할거", "pledge") when source => -3,
                ("할거", "supply") when target && proposal.AidsTarget => 2,
                _ => 0
            };

            if (weight != 0) reasons.Add(new(memory.Id, weight));
        }

        int score = reasons.Sum(reason => reason.Weight);
        return new(score > 0 ? "support" : score < 0 ? "oppose" : "defer", score,
            reasons.OrderByDescending(reason => Math.Abs(reason.Weight))
                .ThenBy(reason => reason.MemoryId, StringComparer.Ordinal).ToArray());
    }
}
