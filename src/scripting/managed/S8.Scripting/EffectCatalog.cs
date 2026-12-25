using System.Runtime.CompilerServices;
using System.Text;

namespace S8.Scripting;

// One trait slot holding a scripted effect and the value the trait gives it.
public readonly record struct EffectSlot(string Id, int Value, int? Parameter = null);

// Scripted effects shared by every loaded mod: a Lua mod defines an effect here and the
// trait editor (another mod) lists it, renders its description and supplies the trait
// slots that hold it. JIT mods share one S8.Scripting, but every NativeAOT mod compiles
// its own, so the shared state lives in the manager (SetEffectShare/ReadEffectShare):
// each owner publishes its definitions or bindings, and every copy reads them all.
// Without the manager (tests) the copy keeps only its own.
public static unsafe class EffectCatalog
{
    private const char Field = '\x1F', Record = '\x1E', Part = '\x1D';
    private const int DefinitionsKind = 0, BindingsKind = 1;

    private static readonly Dictionary<string, (ScriptEffectDefinition Definition, object Owner)> definitions = [];
    private static (object Owner, Func<ushort, IReadOnlyList<EffectSlot?>?> Source)? bindings;
    private static readonly ConditionalWeakTable<object, StrongBox<int>> ownerIds = new();

    private static readonly Dictionary<int, (long Revision, string Text)> shared = [];
    private static (string? Text, Dictionary<ushort, IReadOnlyList<EffectSlot?>> Slots) sharedSlots = (null, []);

    // Raised when this copy's definitions are added or withdrawn, for editors that cache the list.
    public static event Action? Changed;

    public static IReadOnlyList<ScriptEffectDefinition> Definitions =>
        AllDefinitions().Values.OrderBy(definition => definition.Name, StringComparer.Ordinal).ToArray();

    public static ScriptEffectDefinition? Find(string id) => AllDefinitions().GetValueOrDefault(id);

    // "{value}" in the description becomes the slot's value.
    public static string Render(EffectSlot slot) => Find(slot.Id) is { } definition
        ? definition.Description.Replace("{value}", slot.Value.ToString())
            .Replace("{param}", slot.Parameter?.ToString() ?? "—")
        : $"(없는 효과 {slot.Id})";

    // The mod that owns the trait slot file. One provider at a time. Call PublishBindings
    // when its slots change.
    public static void UseBindings(object owner, Func<ushort, IReadOnlyList<EffectSlot?>?> source)
    {
        ArgumentNullException.ThrowIfNull(owner);
        bindings = (owner, source);
        PublishBindings(owner);
    }

    public static void PublishBindings(object owner)
    {
        if (bindings is not { } current || !ReferenceEquals(current.Owner, owner))
            return;

        var text = new StringBuilder();
        for (ushort personality = 1; personality <= 1300;
            personality = personality == 254 ? (ushort)1001 : (ushort)(personality + 1))
        {
            if (current.Source(personality) is not { } slots || slots.All(slot => slot == null))
                continue;

            text.Append(personality);
            foreach (var slot in slots)
            {
                text.Append(Field);
                if (slot is not { } held)
                    continue;

                text.Append(held.Id).Append(Part).Append(held.Value);
                if (held.Parameter is { } parameter)
                    text.Append(Part).Append(parameter);
            }

            text.Append(Record);
        }

        Publish(BindingsKind, owner, text.ToString());
    }

    public static void Withdraw(object owner)
    {
        bool removed = false;

        foreach (string id in definitions.Where(entry => ReferenceEquals(entry.Value.Owner, owner))
            .Select(entry => entry.Key).ToArray())
            removed |= definitions.Remove(id);
        if (bindings is { } current && ReferenceEquals(current.Owner, owner))
        {
            bindings = null;
            Publish(BindingsKind, owner, "");
        }

        if (removed)
        {
            PublishDefinitions(owner);
            Changed?.Invoke();
        }
    }

    internal static void Define(object owner, ScriptEffectDefinition definition)
    {
        if (string.IsNullOrWhiteSpace(definition.Id))
            throw new ArgumentException("효과 ID가 비어 있습니다.");
        if (definitions.TryGetValue(definition.Id, out var existing) && !ReferenceEquals(existing.Owner, owner))
            throw new ArgumentException($"효과 {definition.Id} 는 다른 모드가 이미 정의했습니다.");
        if (!definitions.ContainsKey(definition.Id) && Shared(DefinitionsKind) is { } text &&
            ParseDefinitions(text).ContainsKey(definition.Id))
            throw new ArgumentException($"효과 {definition.Id} 는 다른 모드가 이미 정의했습니다.");

        definitions[definition.Id] = (definition, owner);
        PublishDefinitions(owner);
        Changed?.Invoke();
    }

    internal static IReadOnlyList<EffectSlot?>? SlotsOf(ushort personality)
    {
        if (bindings is { } local)
            return local.Source(personality);
        if (Shared(BindingsKind) is not { } text)
            return null;

        if (!ReferenceEquals(sharedSlots.Text, text))
        {
            var slots = new Dictionary<ushort, IReadOnlyList<EffectSlot?>>();
            foreach (string row in text.Split(Record, StringSplitOptions.RemoveEmptyEntries))
            {
                string[] fields = row.Split(Field);
                if (fields.Length != 7 || !ushort.TryParse(fields[0], out var id) || slots.ContainsKey(id))
                    continue;

                var entries = new EffectSlot?[6];
                for (int index = 0; index < entries.Length; ++index)
                {
                    var parts = fields[index + 1].Split(Part);
                    if (parts.Length is 2 or 3 && parts[0].Length > 0 && int.TryParse(parts[1], out int value))
                        entries[index] = new EffectSlot(parts[0], value,
                            parts.Length == 3 && int.TryParse(parts[2], out int parameter) ? parameter : null);
                }

                slots.Add(id, Array.AsReadOnly(entries));
            }

            sharedSlots = (text, slots);
        }

        return sharedSlots.Slots.GetValueOrDefault(personality);
    }

    private static Dictionary<string, ScriptEffectDefinition> AllDefinitions()
    {
        var all = Shared(DefinitionsKind) is { } text ? ParseDefinitions(text) : [];
        foreach (var (id, entry) in definitions)
            all[id] = entry.Definition;
        return all;
    }

    private static Dictionary<string, ScriptEffectDefinition> ParseDefinitions(string text)
    {
        var parsed = new Dictionary<string, ScriptEffectDefinition>();
        foreach (string row in text.Split(Record, StringSplitOptions.RemoveEmptyEntries))
        {
            string[] fields = row.Split(Field);
            if (fields.Length == 3)
                parsed.TryAdd(fields[0], new ScriptEffectDefinition(fields[0], fields[1], fields[2]));
        }

        return parsed;
    }

    private static void PublishDefinitions(object owner) => Publish(DefinitionsKind, owner, string.Concat(
        definitions.Values.Where(entry => ReferenceEquals(entry.Owner, owner)).Select(entry =>
            $"{entry.Definition.Id}{Field}{entry.Definition.Name}{Field}{entry.Definition.Description}{Record}")));

    private static void Publish(int kind, object owner, string text)
    {
        if (!ownerIds.TryGetValue(owner, out var id))
        {
            if (!TryCall(() => Native.NewUiId(), out int number))
                return;
            id = ownerIds.GetValue(owner, _ => new StrongBox<int>(number));
        }

        byte[] bytes = Encoding.UTF8.GetBytes(text);
        TryCall(() =>
        {
            fixed (byte* data = bytes)
                return Native.Call(Operation.SetEffectShare, (ulong)kind, id.Value, data, (uint)bytes.Length);
        }, out long _);
    }

    // The joined blobs of every owner, cached by the manager's revision; null without the manager.
    private static string? Shared(int kind)
    {
        if (!TryCall(() => Native.Call(Operation.ReadEffectShare, (ulong)kind, 0), out long revision))
            return null;
        if (shared.TryGetValue(kind, out var cached) && cached.Revision == revision)
            return cached.Text;
        if (!TryCall(() => Native.Call(Operation.ReadEffectShare, (ulong)kind, 1), out long length))
            return null;

        byte[] bytes = new byte[length];
        if (length > 0)
        {
            // Another owner may publish between the two reads; a changed length is retried next time.
            bool read = TryCall(() =>
            {
                fixed (byte* data = bytes)
                    return Native.Call(Operation.ReadEffectShare, (ulong)kind, 1, data, (uint)bytes.Length);
            }, out long copied);
            if (!read || copied != length)
                return null;
        }

        string text = Encoding.UTF8.GetString(bytes);
        shared[kind] = (revision, text);
        return text;
    }

    private static bool TryCall<T>(Func<T> call, out T result)
    {
        try
        {
            result = call();
            return true;
        }
        catch (InvalidOperationException)
        {
            result = default!;
            return false;
        }
    }
}
