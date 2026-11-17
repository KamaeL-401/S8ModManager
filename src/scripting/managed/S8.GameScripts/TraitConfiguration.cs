using S8.Scripting;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace S8.GameScripts;

// Turns san8r_traits_config.json into the trait catalog
// the native runtime applies. The rules follow the cheat's config reader so an
// existing file keeps meaning the same thing.
public static class TraitConfiguration
{
    public const string FileName = "san8r_traits_config.json";
    public const string VoiceFileName = "san8r_trait_voices.json";
    public const string PendingConversionFileName = "san8r_traits_convert_pending";
    public const string ConvertedFileName = "san8r_traits_converted";

    // hid.dll writes the trait table itself whenever its file is in the game folder, and
    // two writers break each other's clones, voices and activation display. Traits are the
    // mod manager's alone: the cheat's file is taken over once and renamed so the cheat
    // leaves the table to us.
    public static string ConfigPath(string modDirectory) => Path.Combine(modDirectory, FileName);

    // Publishes the configuration. No file means nothing custom to apply.
    public static string? Publish(ModContext context)
    {
        TakeOverCheatFile(context.GameDirectory, context.ModDirectory);
        string path = ConfigPath(context.ModDirectory);
        if (!File.Exists(path))
            return null;

        var definitions = Read(File.ReadAllBytes(path), out string? error);
        if (definitions == null)
            return error;

        TraitCatalog.Publish(definitions);
        return null;
    }

    // The cheat's file holds the latest edits; the voices it could not hold were kept in a
    // file of their own beside this mod. Both join this mod's file. Nothing is deleted: the
    // earlier mod file and both sources are kept under new names.
    // The cheat's own effect types only work as Lua effects. Taken over before s8.lua-effect
    // was installed, they stay as dead native types; a marker file remembers that, and the
    // kept source is converted again once s8.lua-effect is there.
    public static void TakeOverCheatFile(string gameDirectory, string modDirectory)
    {
        string shared = Path.Combine(gameDirectory, FileName);
        string taken = shared + ".taken-by-modmanager";
        string pendingPath = Path.Combine(modDirectory, PendingConversionFileName);
        bool luaInstalled = false;
#if S8_EXPERIMENTAL
        luaInstalled = File.Exists(Path.Combine(gameDirectory, "scripts", "mods", "s8.lua-effect", "main.lua"));
#endif
        // With nothing new to take over, the cheat's types still sit in this folder's own file
        // (taken over earlier, or a JIT build replacing an AOT one). That file is converted in
        // place; the kept source is never merged again, it would refill slots the user emptied.
        // The marker holds the hash of the file as last converted, so it runs once per change.
        string own = ConfigPath(modDirectory);
        string convertedPath = Path.Combine(modDirectory, ConvertedFileName);
        static string Hash(string text) => Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(text)));
        bool retry = !File.Exists(shared);
        if (retry && !(luaInstalled && File.Exists(own)))
            return;
        string source = File.ReadAllText(retry ? own : shared);
        if (retry && File.Exists(convertedPath) && File.ReadAllText(convertedPath).Trim() == Hash(source))
            return;

        var root = JsonNode.Parse(source) as JsonObject
                   ?? throw new InvalidDataException("The cheat's trait file is not a JSON object.");
        string voicesPath = Path.Combine(modDirectory, VoiceFileName);
        if (File.Exists(voicesPath) && JsonNode.Parse(File.ReadAllText(voicesPath)) is JsonObject voices &&
            root["customNames"] is JsonObject names)
            foreach (var (key, voice) in voices)
                if (names[key] is JsonObject fields && voice != null)
                    fields["voice"] = voice.DeepClone();

        string bindingsPath = Path.Combine(modDirectory, "san8r_script_traits.json");
        string overflowPath = Path.Combine(modDirectory, "san8r_traits_import_overflow.json");
        string? oldBindings = File.Exists(bindingsPath) ? File.ReadAllText(bindingsPath) : null;
        Dictionary<ushort, EffectSlot?[]> bindings = [];
        bool convertToScript = false;
#if S8_EXPERIMENTAL
        bindings = ScriptedTraitCatalog.ReadBindings(oldBindings, modDirectory);
        convertToScript = luaInstalled;
#endif
        bool hadTraits = File.Exists(own);
        var merged = hadTraits ? JsonNode.Parse(File.ReadAllText(own))!.AsObject()
            : new JsonObject { ["version"] = root["version"]?.DeepClone(), ["traits"] = new JsonArray() };
        var overflow = new JsonArray();
        bool converted = HidTraitEffects.Merge(root["traits"]!.AsArray(), merged, bindings, overflow, convertToScript);
        // The import kept our own rows first; their cheat types are converted the same way.
        if (convertToScript && !retry)
            // Rows built in code hold int values; a text round trip gives the parsed form Merge reads.
            converted |= HidTraitEffects.Merge(JsonNode.Parse(merged["traits"]!.ToJsonString())!.AsArray(),
                merged, bindings, overflow, true);
        if (root["customNames"] is JsonObject incomingNames)
        {
            var mergedNames = merged["customNames"] as JsonObject;
            if (mergedNames == null)
                merged["customNames"] = mergedNames = new JsonObject();
            foreach (var (index, fields) in incomingNames)
            {
                if (!int.TryParse(index, out int number) || number is < 0 or >= 254)
                    overflow.Add((JsonNode)new JsonObject { ["index"] = index, ["customName"] = fields?.DeepClone() });
                else if (!mergedNames.ContainsKey(index))
                    mergedNames[index] = fields?.DeepClone();
            }
        }
        var options = new JsonSerializerOptions { WriteIndented = true };
        bool hadOverflow = File.Exists(overflowPath);
        string? overflowText = null;
        if (overflow.Count != 0)
        {
            var history = hadOverflow ? JsonNode.Parse(File.ReadAllText(overflowPath))!.AsArray() : new JsonArray();
            history.Add((JsonNode)new JsonObject { ["skipped"] = overflow });
            overflowText = history.ToJsonString(options);
        }
        // A retry keeps the backups of the first takeover.
        if (hadTraits && !(retry && File.Exists(own + ".before-takeover")))
            File.Copy(own, own + ".before-takeover", true);
        if (converted && oldBindings != null && !(retry && File.Exists(bindingsPath + ".before-takeover")))
            File.Copy(bindingsPath, bindingsPath + ".before-takeover", true);
        string temporary = own + "." + Guid.NewGuid().ToString("N") + ".tmp";
        string temporaryBindings = temporary + ".bindings";
        string temporaryOverflow = temporary + ".overflow";
        if (overflowText != null && hadOverflow)
            File.Copy(overflowPath, overflowPath + ".before-takeover", true);
        bool wroteBindings = false, wroteTraits = false, wroteOverflow = false, imported = false;
        try
        {
            File.WriteAllText(temporary, merged.ToJsonString(options));
#if S8_EXPERIMENTAL
            if (converted)
            {
                File.WriteAllText(temporaryBindings, ScriptedTraitCatalog.WriteBindings(bindings));
                File.Move(temporaryBindings, bindingsPath, true);
                wroteBindings = true;
            }
#endif
            File.Move(temporary, own, true);
            wroteTraits = true;
            if (overflowText != null)
            {
                File.WriteAllText(temporaryOverflow, overflowText);
                File.Move(temporaryOverflow, overflowPath, true);
                wroteOverflow = true;
            }
            if (!retry)
                File.Move(shared, taken, true);
            if (convertToScript)
            {
                File.Delete(pendingPath);
                File.WriteAllText(convertedPath, Hash(File.ReadAllText(own)));
            }
            else
                File.WriteAllText(pendingPath, "s8.lua-effect 을 설치하면 가져온 기재 효과를 다시 변환합니다.");
            imported = true;
        }
        finally
        {
            if (!imported)
            {
                if (wroteTraits && hadTraits)
                    File.Copy(own + ".before-takeover", own, true);
                else if (wroteTraits)
                    File.Delete(own);
                if (wroteBindings && oldBindings != null)
                    File.Copy(bindingsPath + ".before-takeover", bindingsPath, true);
                else if (wroteBindings)
                    File.Delete(bindingsPath);
                if (wroteOverflow && hadOverflow)
                    File.Copy(overflowPath + ".before-takeover", overflowPath, true);
                else if (wroteOverflow)
                    File.Delete(overflowPath);
            }
            File.Delete(temporary);
            File.Delete(temporaryBindings);
            File.Delete(temporaryOverflow);
        }
        if (File.Exists(voicesPath))
            File.Move(voicesPath, voicesPath + ".merged", true);
    }

    public static TraitDefinition?[]? Read(ReadOnlySpan<byte> json, out string? error)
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

            var effects = new TraitEffectValue[TraitCatalog.Count][];
            foreach (var row in traits.EnumerateArray())
            {
                if (row.ValueKind != JsonValueKind.Object || !Integer(row, "index", 0, 253, out int index) ||
                    !Integer(row, "id", 1, 254, out int id) || id != index + 1 ||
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
                effects[index] = values;
            }
            if (effects.All(row => row == null))
                return null;

            var definitions = new TraitDefinition?[TraitCatalog.Count];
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
                if (!int.TryParse(entry.Name, out int index) || index < 0 || index >= TraitCatalog.Count ||
                    entry.Value.ValueKind != JsonValueKind.Object ||
                    !Text(entry.Value, "name", out string? name) || !Text(entry.Value, "desc", out string? description) ||
                    !Optional(entry.Value, "cloneSrc", int.MinValue, int.MaxValue, out int clone) ||
                    !Optional(entry.Value, "bgTrait", int.MinValue, int.MaxValue, out int background) ||
                    !Optional(entry.Value, "grade", 1, 3, out int grade) ||
                    !Optional(entry.Value, "voice", 0, 140, out int voice))
                    return null;

                definitions[index] = (definitions[index] ?? new TraitDefinition()) with
                {
                    HasMetadata = true,
                    Name = name ?? "",
                    Description = description ?? "",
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
