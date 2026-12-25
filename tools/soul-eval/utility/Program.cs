using System.Text.Json;
using SoulUtility;

var options = new JsonSerializerOptions { PropertyNameCaseInsensitive = true };
var families = JsonSerializer.Deserialize<Family[]>(
    File.ReadAllText(Path.Combine(AppContext.BaseDirectory, "cases.json")), options)!;
int passed = 0, failed = 0;

void Check(string name, bool condition)
{
    Console.WriteLine($"{(condition ? "PASS" : "FAIL")}  {name}");
    if (condition) passed++;
    else failed++;
}

foreach (var family in families)
    foreach (var variant in family.Variants)
    {
        var decision = SoulJudgment.Decide(family.Dream, family.Memories, new(variant.Target, variant.Source));
        var strongest = decision.Reasons.FirstOrDefault()?.MemoryId;
        Check($"{family.Id}/{variant.Id}: {decision.Stance} ({decision.Score}, {strongest})",
            variant.Accept.Any(pair => pair[0] == decision.Stance && pair[1] == strongest));
    }

var rescue = SoulJudgment.ReadStage(208, 907, "관우")!;
var capture = SoulJudgment.ReadStage(208, 670, "관우")!;
var aid = new Proposal("유봉", "상용");

Judgment Guan(Proposal proposal, params Memory[] events) => SoulJudgment.Decide("의협", events, proposal);

Check("907 / beneficiary", Guan(aid, rescue) is { Score: 2, Stance: "support" });
Check("907 / proposer only", Guan(new("다른 장수", "상용", "유봉"), rescue).Score == 1);
Check("907 / hostile target", Guan(aid with { AidsTarget = false }, rescue).Score == -2);
Check("907 / unrelated", Guan(new("다른 장수", "상용"), rescue).Reasons.Count == 0);
Check("907 / replay", Guan(aid, rescue, rescue).Reasons.Count == 1);
Check("670 / no blame or rescue", Guan(aid, capture) is { Score: 0, Stance: "defer" } &&
    SoulJudgment.ReadStage(208, 670, "유봉") == null);
Check("907 / participant knowledge", SoulJudgment.ReadStage(208, 907, "유봉")?.Kind == "rescuedOther"
    && SoulJudgment.ReadStage(208, 907, "조조") == null);
Check("668 / prerequisite alone", SoulJudgment.ReadStage(208, 668, "관우") == null);

var history = new CouncilHistory();

void Both(int force, int council, string agenda, string stance)
{
    history.Record(force, council, agenda, 1, stance);
    history.Record(force, council, agenda, 2, stance);
}

Both(1, 1, "A", "support");
Both(1, 1, "A", "support");
Both(1, 1, "B", "oppose");
Both(2, 2, "C", "support");
Both(1, 2, "D", "defer");
history.Record(1, 2, "E", 1, "support");
Check("different force / replay / abstention / absent", !history.IsAllianceCandidate(1, 1, 2));
Both(1, 1, "F", "support");
Check("one council", !history.IsAllianceCandidate(1, 1, 2));
history.Record(1, 2, "E", 2, "support");
Check("recorded alliance candidate", history.IsAllianceCandidate(1, 1, 2));

Console.WriteLine($"{passed}/{passed + failed} passed");
return failed == 0 ? 0 : 1;

internal sealed record Family(string Id, string Dream, Memory[] Memories, Variant[] Variants);
internal sealed record Variant(string Id, string Target, string Source, string?[][] Accept);
