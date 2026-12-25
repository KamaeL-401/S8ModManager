using System.Text.Json;
using S8.Scripting;

namespace S8.AiMod;

// What the historical AI (policy item 16) keeps for the romance events:
// assets/historical-events.json, made from the game's own event conditions
// (docs/research/romance-events). The file is the player's to edit.
public static class HistoricalEvents
{
    public sealed record Rules(List<(int Event, int Ruler, int City)> Holds, List<(int Event, int Ruler)> Rulers,
        List<int> Enthroners, List<(int Event, int Ruler, int Other, int Year, int Month)> Truces,
        List<(int Event, int Ruler, int Other, int Year, int Month)> Campaigns,
        List<(int Event, int After, bool Romance, int Year, int Month)> Orders,
        List<(int Event, int Year, int Month)> Floors);

    // A line the file gets wrong is told in problems and left out; the rest still applies.
    public static Rules Parse(string json, List<string> problems)
    {
        var rules = new Rules([], [], [], [], [], [], []);
        using var document = JsonDocument.Parse(json, new JsonDocumentOptions
        {
            AllowTrailingCommas = true,
            CommentHandling = JsonCommentHandling.Skip,
        });
        var root = document.RootElement;
        foreach (int ruler in Numbers(root, "enthroners"))
            if (IsOfficer(ruler))
                rules.Enthroners.Add(ruler);
            else
                problems.Add($"enthroners: {ruler} 은(는) 무장 번호가 아닙니다.");

        foreach (var (line, number) in Lines(root, "holds", problems))
        {
            int ruler = line.TryGetProperty("ruler", out var named) && named.TryGetInt32(out int id) ? id : 0;
            if (!IsOfficer(ruler))
            {
                problems.Add($"holds 사건 {number}: ruler 가 무장 번호가 아닙니다.");
                continue;
            }

            foreach (int city in Numbers(line, "cities"))
                if (city is >= 1 and <= GameWorld.CityIdCapacity)
                    rules.Holds.Add((number, ruler, city));
                else
                    problems.Add($"holds 사건 {number}: {city} 은(는) 도시 번호(1~{GameWorld.CityIdCapacity})가 아닙니다.");
        }

        foreach (var (line, number) in Lines(root, "rulers", problems))
            foreach (int ruler in Numbers(line, "rulers"))
                if (IsOfficer(ruler))
                    rules.Rulers.Add((number, ruler));
                else
                    problems.Add($"rulers 사건 {number}: {ruler} 은(는) 무장 번호가 아닙니다.");
        Pairs(root, "truces", "untilYear", "untilMonth", rules.Truces, problems);
        Pairs(root, "campaigns", "sinceYear", "sinceMonth", rules.Campaigns, problems);

        foreach (var (line, number) in Lines(root, "floors", problems))
        {
            int Number(string name) =>
                line.TryGetProperty(name, out var value) && value.TryGetInt32(out int read) ? read : 0;
            var (year, month) = (Number("year"), Number("month"));
            if (year is < 150 or > 400 || month is < 1 or > 12)
                problems.Add($"floors 사건 {number}: year·month 가 날짜가 아닙니다.");
            else
                rules.Floors.Add((number, year, month));
        }

        foreach (var (line, number) in Lines(root, "orders", problems))
        {
            int Number(string name) =>
                line.TryGetProperty(name, out var value) && value.TryGetInt32(out int read) ? read : 0;
            var (year, month) = (Number("year"), Number("month"));
            if (year != 0 && (year is < 150 or > 400 || month is < 1 or > 12))
            {
                problems.Add($"orders 사건 {number}: year·month 가 날짜가 아닙니다.");
                continue;
            }

            foreach (int before in Numbers(line, "after"))
                if (before is >= 1 and <= 1200)
                    rules.Orders.Add((number, before, false, year, month));
                else
                    problems.Add($"orders 사건 {number}: after {before} 은(는) 사건 번호(1~1200)가 아닙니다.");
            foreach (int before in Numbers(line, "afterRomances"))
                if (before is >= 1 and <= 1200)
                    rules.Orders.Add((number, before, true, year, month));
                else
                    problems.Add($"orders 사건 {number}: afterRomances {before} 은(는) 연의전 번호가 아닙니다.");
        }

        return rules;
    }

    // The lines of truces (until a month) and campaigns (since a month): two rulers, an event, a month.
    private static void Pairs(JsonElement root, string list, string yearName, string monthName,
        List<(int Event, int Ruler, int Other, int Year, int Month)> into, List<string> problems)
    {
        if (root.TryGetProperty(list, out var lines) && lines.ValueKind == JsonValueKind.Array)
            foreach (var line in lines.EnumerateArray())
            {
                int Number(string name) =>
                    line.ValueKind == JsonValueKind.Object && line.TryGetProperty(name, out var held) &&
                                           held.TryGetInt32(out int value) ? value : 0;
                var (number, ruler, other, year, month) =
                    (Number("event"), Number("ruler"), Number("other"), Number(yearName),
                    Number(monthName));
                if (!IsOfficer(ruler) || !IsOfficer(other) || ruler == other)
                    problems.Add($"{list}: ruler 와 other 가 서로 다른 무장 번호가 아닌 줄이 있습니다.");
                else if (number is < 0 or > 1200 || (number == 0 && year == 0))
                    problems.Add($"{list} {ruler}-{other}: event(1~1200)나 {yearName} 가운데 하나는 있어야 합니다.");
                else if (year != 0 && (year is < 150 or > 400 || month is < 1 or > 12))
                    problems.Add($"{list} {ruler}-{other}: {yearName}·{monthName} 가 날짜가 아닙니다.");
                else
                    into.Add((number, ruler, other, year, month));
            }
    }

    private static bool IsOfficer(int id) => id is > 0 and <= 0xFFFF;

    private static IEnumerable<int> Numbers(JsonElement parent, string name)
    {
        if (parent.TryGetProperty(name, out var list) && list.ValueKind == JsonValueKind.Array)
            foreach (var each in list.EnumerateArray())
                yield return each.TryGetInt32(out int number) ? number : 0;
    }

    // The lines of one list with their event number (1~1200).
    private static IEnumerable<(JsonElement Line, int Event)> Lines(JsonElement root, string name,
        List<string> problems)
    {
        if (!root.TryGetProperty(name, out var list) || list.ValueKind != JsonValueKind.Array)
            yield break;
        foreach (var line in list.EnumerateArray())
        {
            int number = line.ValueKind == JsonValueKind.Object && line.TryGetProperty("event", out var numbered) &&
                         numbered.TryGetInt32(out int id) ? id : 0;
            if (number is >= 1 and <= 1200)
                yield return (line, number);
            else
                problems.Add($"{name}: event 가 사건 번호(1~1200)가 아닌 줄이 있습니다.");
        }
    }

    private static (bool, long, DateTime)? applied;

    // Read again when it changed, like the regions. What the file gets wrong is written
    // beside the mod, in historical-events.problems.txt.
    public static void Apply(ModContext context)
    {
        string path = Path.Combine(context.AssetDirectory, "historical-events.json");
        string report = Path.Combine(context.ModDirectory, "historical-events.problems.txt");

        // 새로 고침마다 불린다. 파일이 그대로면 넣어 둔 규칙도 그대로이니 다시 읽지 않는다.
        var file = new FileInfo(path);
        var stamp = (file.Exists, file.Exists ? file.Length : 0, file.Exists ? file.LastWriteTimeUtc : default);
        if (stamp == applied)
            return;

        applied = stamp;
        StrategicAi.ClearEventRules();
        if (!File.Exists(path))
            return;

        var problems = new List<string>();
        try
        {
            var rules = Parse(File.ReadAllText(path), problems);
            foreach (var (number, ruler, city) in rules.Holds)
                StrategicAi.SetEventHold(number, ruler, city);
            foreach (var (number, ruler) in rules.Rulers)
                StrategicAi.SetEventRuler(number, ruler);
            foreach (int ruler in rules.Enthroners)
                StrategicAi.SetEnthroner(ruler);
            foreach (var (number, ruler, other, year, month) in rules.Truces)
                StrategicAi.SetEventTruce(number, ruler, other, year, month);
            foreach (var (number, ruler, other, year, month) in rules.Campaigns)
                StrategicAi.SetEventCampaign(number, ruler, other, year, month);
            foreach (var (number, year, month) in rules.Floors)
                StrategicAi.SetEventFloor(number, year, month);
            foreach (var (number, before, romance, year, month) in rules.Orders)
                StrategicAi.SetEventOrder(number, before, romance, year, month);
        }
        catch (JsonException error)
        {
            problems.Add(error.Message);
        }

        if (problems.Count > 0)
            File.WriteAllLines(report, problems);
        else
            File.Delete(report);
    }
}
