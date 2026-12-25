using S8.Scripting;
using S8.Titles;
using System.Text.Json;

static void Check(bool ok, string reason)
{
    if (!ok) throw new InvalidOperationException(reason);
}

#if PUNGUN_NEXT_CHRONICLES
const int count = 65;
#else
const int count = 57;
#endif
Check(ChronicleEvents.Slots == count && ChronicleEvents.Stages == 4, "SDK and test build switches differ");
HashSet<int> events = [];

for (int room = 0; room < count; ++room)
    for (int stage = 0; stage < 4; ++stage)
    {
        int unit = ChronicleEvents.Unit(room, stage);
        int id = ChronicleEvents.EventId(unit);
        int first = room switch { < 17 => 1100 + room * 4, < 57 => 940 + (56 - room) * 4, _ => 1168 + (room - 57) * 4 };
        Check(id == first + stage && events.Add(id), $"Collision or remap at {room}/{stage}");
    }

foreach (int bad in new[] { -1, count * 4 })
{
    try
    {
        ChronicleEvents.EventId(bad);
        throw new Exception("Accepted invalid unit");
    }
    catch (ArgumentOutOfRangeException) { }
}

Console.WriteLine($"{count} rooms, {events.Count} stages. All 40 editor slots unchanged.");

#if PUNGUN_NEXT_CHRONICLES
Check(Enum.GetValues<TalentChronicle>().Select(x => (int)x).SequenceEqual(Enumerable.Range(57, 6)), "Talent rooms");
var table = BattleGroupTable.Load(Path.Combine(AppContext.BaseDirectory, "battle-groups.json"));
const ushort hero = 266;

BattleGroupState Assigned(string key) => BattleGroups.Assign(new(key, 1) { FounderId = hero }, hero, key);
var direct = Assigned("baima-lord");
var city = Assigned("baima");

Check(table.Find("baima")?.Name == table.Find("baima-lord")!.Name, "Expected same name");
var gate = new BattleGroupTalent();
ulong battle = 0;

void Exercise(BattleGroupState state, bool expected = false, ushort leader = hero, ushort finalHero = hero,
    uint soldiers = 1000, bool settled = true)
{
    ++battle;
    gate.Observe(battle, hero, leader, soldiers, state, table);
    gate.Observe(battle, hero, leader, soldiers, state, table);
    var referral = gate.Finish(battle, finalHero, state, settled);
    Check((referral != null) == expected, $"Referral mismatch {battle}");
    gate.Observe(battle, hero, leader, soldiers, state, table);
    Check(gate.Finish(battle, hero, state, true) is null, "Repeated settlement");
}

Exercise(JsonSerializer.Deserialize<BattleGroupState>(JsonSerializer.Serialize(direct))!, true);
Exercise(Assigned("hufen"), true);
Exercise(city);
Exercise(new());
Exercise(Assigned("unregistered"));
Exercise(Assigned("xianzhen"));
Exercise(direct with { FounderId = null });
Exercise(direct with { FounderId = 99 });
Exercise(direct with { ProtagonistLevel = 0 });
Exercise(direct, leader: 99);
Exercise(direct, finalHero: 99);
Exercise(direct, soldiers: 0);
Exercise(direct, settled: false);
Exercise(BattleGroups.Assign(direct, hero, null));
Exercise(BattleGroups.Assign(direct, hero, "baima"));
Exercise(BattleGroups.Assign(direct, 99, "baima-lord"));
Check(gate.Finish(++battle, hero, direct, true) is null, "Preview alone is not participation");
Console.WriteLine($"{battle} battle group scenarios passed.");
#endif
