using System.Text.Json;
using S8.Scripting;

namespace S8.AiMod;

// The regions the historical AI (policy item 16) reads: for each ruler, how much the
// force wants each city. assets/historical-regions.json groups rulers into houses so
// an heir keeps the regions of the house; the file is the player's to edit.
public static class HistoricalRegions
{
    // City numbers 1..51 in the game's order (src/domain/city_management.h).
    public static readonly string[] Cities =
    [
        "양평", "북평", "계", "남피", "업", "평원", "북해", "제남", "진양", "상당", "하비", "소패",
        "복양", "진류", "허창", "초", "여남", "낙양", "홍농", "장안", "천수", "무위", "광릉", "서평",
        "한중", "무도", "성도", "영안", "자동", "강주", "영창", "완", "신야", "양양", "강하", "상용",
        "강릉", "장사", "영릉", "무릉", "계양", "수춘", "여강", "말릉/건업", "오", "회계", "시상", "파양",
        "건녕", "운남", "교지",
    ];

    // Since: the year the city counts from for that ruler, 0 for always.
    public sealed record Weight(int Ruler, int City, int Percent, int Since = 0);

    // Every (ruler, city, percent) of the file. A line the file gets wrong is told in
    // problems and left out; the rest still applies.
    public static List<Weight> Parse(string json, List<string> problems, List<string>? extraCities = null)
    {
        var weights = new List<Weight>();
        using var document = JsonDocument.Parse(json, new JsonDocumentOptions
        {
            AllowTrailingCommas = true,
            CommentHandling = JsonCommentHandling.Skip,
        });
        var root = document.RootElement;
        if (!root.TryGetProperty("houses", out var houses) || !root.TryGetProperty("rulers", out var rulers))
        {
            problems.Add("rulers 와 houses 가 있어야 합니다.");
            return weights;
        }

        foreach (var ruler in rulers.EnumerateArray())
        {
            string name = ruler.TryGetProperty("name", out var named) ? named.GetString() ?? "" : "";
            string house = ruler.TryGetProperty("house", out var housed) ? housed.GetString() ?? "" : "";
            if (!houses.TryGetProperty(house, out var cities) || !ruler.TryGetProperty("ids", out var ids))
            {
                problems.Add($"{name}: houses 에 「{house}」 가 없거나 ids 가 없습니다.");
                continue;
            }

            foreach (var city in cities.EnumerateObject())
            {
                int number = Array.IndexOf(Cities, city.Name) + 1;
                if (number == 0 && extraCities?.IndexOf(city.Name) is int extra and >= 0)
                    number = Cities.Length + 1 + extra;

                // A value is the percent, or [percent, the year the city counts from].
                var value = city.Value;
                int since = 0;
                bool dated = value.ValueKind == JsonValueKind.Array && value.GetArrayLength() == 2 &&
                             value[1].TryGetInt32(out since) && since is >= 150 and <= 400;
                int percent = -1;

                if (number == 0 || !(dated ? value[0] : value).TryGetInt32(out percent) || percent is < 0 or > 1000 ||
                    (value.ValueKind == JsonValueKind.Array && !dated))
                {
                    problems.Add($"{house}: 「{city.Name}」 은(는) 도시 이름이 아니거나 값이 0~1000(또는 [값, 연도])이 아닙니다.");
                    continue;
                }

                foreach (var id in ids.EnumerateArray())
                    if (id.TryGetInt32(out int officer) && officer is > 0 and <= 0xFFFF)
                        weights.Add(new Weight(officer, number, percent, since));
            }
        }

        return weights;
    }

    // Names of the cities a mod adds after the game's 51, in order from 52, read from
    // assets/extra-cities.json (["제북", ...]). Without the file only the 51 count.
    public static List<string> ParseExtraCities(string json, List<string> problems)
    {
        var names = new List<string>();
        using var document = JsonDocument.Parse(json, new JsonDocumentOptions
        {
            AllowTrailingCommas = true,
            CommentHandling = JsonCommentHandling.Skip,
        });
        if (document.RootElement.ValueKind != JsonValueKind.Array)
        {
            problems.Add("extra-cities.json 은 도시 이름 배열이어야 합니다.");
            return names;
        }

        foreach (var each in document.RootElement.EnumerateArray())
        {
            string name = each.ValueKind == JsonValueKind.String ? each.GetString() ?? "" : "";
            if (name.Length == 0 || Array.IndexOf(Cities, name) >= 0 || names.Contains(name))
            {
                problems.Add($"extra-cities.json: 「{each}」 은(는) 비었거나 이미 있는 도시 이름입니다.");
                // 번호가 밀리지 않게 자리는 남긴다.
                names.Add("");
                continue;
            }

            names.Add(name);
        }

        return names;
    }

    private static (bool, long, DateTime, bool, long, DateTime)? applied;

    // Reads the file again when it changed, so an edit takes effect the next time the
    // options are opened. What the file gets wrong is written beside the mod, in
    // historical-regions.problems.txt, which is removed when there is nothing to say.
    public static void Apply(ModContext context)
    {
        string path = Path.Combine(context.AssetDirectory, "historical-regions.json");
        string report = Path.Combine(context.ModDirectory, "historical-regions.problems.txt");

        // 새로 고침마다 불린다. 파일이 그대로면 넣어 둔 규칙도 그대로이니 다시 읽지 않는다.
        string extraPath = Path.Combine(context.AssetDirectory, "extra-cities.json");
        var file = new FileInfo(path);
        var extraFile = new FileInfo(extraPath);
        var stamp = (file.Exists, file.Exists ? file.Length : 0, file.Exists ? file.LastWriteTimeUtc : default,
                     extraFile.Exists, extraFile.Exists ? extraFile.Length : 0,
                     extraFile.Exists ? extraFile.LastWriteTimeUtc : default);
        if (stamp == applied)
            return;

        applied = stamp;
        StrategicAi.ClearRegionWeights();
        if (!File.Exists(path))
            return;

        var problems = new List<string>();
        try
        {
            var extraCities = extraFile.Exists ? ParseExtraCities(File.ReadAllText(extraPath), problems) : null;
            foreach (var weight in Parse(File.ReadAllText(path), problems, extraCities))
            {
                try
                {
                    StrategicAi.SetRegionWeight(weight.Ruler, weight.City, weight.Percent, weight.Since);
                }
                catch (EngineCallException) when (weight.City > Cities.Length)
                {
                    // 52번 이후 도시가 없는 원본 판은 그 값을 받지 않는다. 그 값만 건너뛴다.
                }
            }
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
