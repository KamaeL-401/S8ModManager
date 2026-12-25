using S8.Scripting;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.Encodings.Web;

namespace S8.GameScripts;

public static class TraitConfiguration
{
    public const string FileName = "san8r_traits_config.json";

    // 묶음에 포함된 기재만 교체한다. 다른 기재와 별도 스크립트 설정은 그대로 둔다.
    public static JsonObject MergeBundle(JsonObject current, IReadOnlyList<TraitDefinition?> bundle)
    {
        var next = current.DeepClone().AsObject();
        var rows = next["traits"]!.AsArray();
        var names = (next["customNames"] ??= new JsonObject()).AsObject();
        for (int i = rows.Count - 1; i >= 0; --i)
            if (bundle[rows[i]!["index"]!.GetValue<int>()]?.Effects != null)
                rows.RemoveAt(i);

        for (int i = 0; i < bundle.Count; ++i)
        {
            if (bundle[i] is not { Effects: { } effects } item) continue;

            rows.Add(new JsonObject {
                ["index"] = i, ["id"] = i + 1,
                ["effects"] = new JsonArray(effects.Select(e => (JsonNode)new JsonObject {
                    ["type"] = e.Type, ["value"] = e.Value, ["param"] = e.Parameter
                }).ToArray())
            });
            if (!item.HasMetadata) continue;

            var info = new JsonObject();
            if (item.Name != null) info["name"] = item.Name;
            if (item.Description != null) info["desc"] = item.Description;
            if (item.Grade != -1) info["grade"] = item.Grade;
            if (item.Voice != -1) info["voice"] = item.Voice;
            if (item.CloneSource != -1) info["cloneSrc"] = item.CloneSource;
            if (item.BackgroundTrait != -1) info["bgTrait"] = item.BackgroundTrait;
            names[i.ToString()] = info;
        }

        return next;
    }

    // 통합치트는 한 줄에서 기재 한 개 또는 이름 정보 한 개를 읽는다.
    public static string WriteShared(JsonObject root)
    {
        var format = new JsonSerializerOptions { Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping };
        var lines = new List<string> { "{", "  \"version\": 2,", "  \"traits\": [" };
        lines.Add(string.Join(",\n", root["traits"]!.AsArray().Select(row => "    " + row!.ToJsonString(format))));
        lines.Add("  ],");
        lines.Add("  \"customNames\": {");
        if (root["customNames"] is JsonObject names)
            lines.Add(string.Join(",\n", names.Select(pair =>
                $"    \"{int.Parse(pair.Key)}\": {pair.Value!.ToJsonString(format)}")));
        lines.Add("  }");
        lines.Add("}");

        return string.Join('\n', lines) + "\n";
    }

    public static bool Official(int id) => id is >= 1 and <= 70 or 201 or 202;

    internal static string? Publish(SharedTraits shared)
    {
        string path = shared.Path;
        if (!File.Exists(path))
            return null;

        var definitions = Read(File.ReadAllBytes(path), out string? error);
        if (definitions == null)
            return error;

        for (int i = 0; i < definitions.Length; ++i)
        {
            if (Official(i+1) || definitions[i] is not { } entry) continue;
            if (!shared.ExtrasEnabled) definitions[i] = null;
            else if (shared.Display.GetValueOrDefault(-3,1) != 0 && entry.HasMetadata && entry.Effects != null)
            {
                var lines = entry.Effects.Where(e => e.Type != 0)
                    .Select(e => shared.DescribeEffect(new(e.Type,e.Value,e.Parameter)));
                // 원작 기재정보는 한 줄만 그린다. 편집기 목록은 별도로 줄바꿈한다.
                var parts = lines.Prepend(entry.Description ?? "").Where(s => !string.IsNullOrWhiteSpace(s));
                definitions[i] = entry with { Description = string.Join(" · ",parts).ReplaceLineEndings(" ") };
            }
        }

        TraitCatalog.Publish(definitions);
        return null;
    }

    public static TraitDefinition?[]? Read(ReadOnlySpan<byte> json, out string? error, bool extended = false)
    {
        error = "기재 설정 파일 형식이 올바르지 않습니다.";
        JsonDocument document;

        try
        {
            document = JsonDocument.Parse(json.ToArray());
        }
        catch (JsonException)
        {
            return null;
        }

        using (document)
        {
            var root = document.RootElement;
            if (root.ValueKind != JsonValueKind.Object || !root.TryGetProperty("traits", out var traits) ||
                traits.ValueKind != JsonValueKind.Array)
                return null;

            int offset = extended ? 1000 : 0;
            int count = extended ? 300 : TraitCatalog.Count;
            var effects = new TraitEffectValue[count][];

            foreach (var row in traits.EnumerateArray())
            {
                if (row.ValueKind != JsonValueKind.Object ||
                    !Integer(row, "index", offset, offset + count - 1, out int index) ||
                    !Integer(row, "id", offset + 1, offset + count, out int id) || id != index + 1 ||
                    !row.TryGetProperty("effects", out var slots) || slots.ValueKind != JsonValueKind.Array ||
                    slots.GetArrayLength() != 6)
                    return null;

                var values = new TraitEffectValue[6];
                int slot = 0;

                foreach (var effect in slots.EnumerateArray())
                {
                    if (effect.ValueKind != JsonValueKind.Object || !Integer(effect, "type", 0, 65535, out int type) ||
                        !Integer(effect, "value", 0, 65535, out int value) ||
                        !Integer(effect, "param", 0, 65535, out int parameter))
                        return null;
                    values[slot++] = new((ushort)type, (ushort)value, (ushort)parameter);
                }

                // Repeated indices: the last row wins, as in the original file format.
                effects[index - offset] = values;
            }

            if (effects.All(row => row == null))
                return null;

            var definitions = new TraitDefinition?[count];
            for (int index = 0; index < definitions.Length; ++index)
                if (effects[index] != null)
                    definitions[index] = new TraitDefinition { Effects = effects[index] };

            if (!root.TryGetProperty("customNames", out var names))
            {
                error = null;
                return definitions;
            }

            if (names.ValueKind != JsonValueKind.Object)
                return null;

            foreach (var entry in names.EnumerateObject())
            {
                if (!int.TryParse(entry.Name, out int index) || index < offset || index >= offset + count ||
                    entry.Value.ValueKind != JsonValueKind.Object ||
                    !Text(entry.Value, "name", out string? name) ||
                    !Text(entry.Value, "desc", out string? description) ||
                    !Optional(entry.Value, "cloneSrc", int.MinValue, int.MaxValue, out int clone) ||
                    !Optional(entry.Value, "bgTrait", int.MinValue, int.MaxValue, out int background) ||
                    !Optional(entry.Value, "grade", extended ? -1 : 1, 3, out int grade) || grade == 0 ||
                    !Optional(entry.Value, "voice", 0, 140, out int voice))
                    return null;

                index -= offset;
                definitions[index] = (definitions[index] ?? new TraitDefinition()) with
                {
                    HasMetadata = true,
                    Name = name,
                    Description = description,
                    CloneSource = clone,
                    BackgroundTrait = background,
                    Grade = grade,
                    Voice = voice
                };
            }

            error = null;
            return definitions;
        }
    }

    private static bool Integer(JsonElement row, string key, int minimum, int maximum, out int value)
    {
        value = 0;
        return row.TryGetProperty(key, out var field) && field.ValueKind == JsonValueKind.Number &&
               field.TryGetInt64(out long number) && number >= minimum && number <= maximum &&
               (value = (int)number) == number;
    }

    private static bool Optional(JsonElement row, string key, int minimum, int maximum, out int value)
    {
        value = -1;
        return !row.TryGetProperty(key, out _) || Integer(row, key, minimum, maximum, out value);
    }

    private static bool Text(JsonElement row, string key, out string? value)
    {
        value = null;
        if (!row.TryGetProperty(key, out var field))
            return true;
        if (field.ValueKind != JsonValueKind.String)
            return false;

        value = field.GetString();
        return value != null && !value.Contains('\0');
    }
}
