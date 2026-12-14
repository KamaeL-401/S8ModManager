using System.Text.Json;

namespace S8.Scripting;

// Values are snapshots: changing a returned object requires another Set call.
// Every mod has its own WorldSaveData over the one blob the game saves, so nothing is
// cached by value only: each call reads the blob (a parse is reused while its bytes are unchanged), and Set writes back only its own key over what
// the other mods have staged since.
public sealed class WorldSaveData
{
    private sealed record Envelope(int Version, Dictionary<string, JsonElement> Values);

    private readonly ulong session;
    private readonly uint generation;
    private bool invalidated;
    private byte[]? parsedBytes;
    private Dictionary<string, JsonElement>? parsedValues;

    internal WorldSaveData(ulong session, uint generation)
    {
        this.session = session;
        this.generation = generation;
        Read();
    }

    public T? Get<T>(string key)
    {
        ObjectDisposedException.ThrowIf(invalidated, this);
        return Read().TryGetValue(key, out var value) ? value.Deserialize<T>() : default;
    }

    public unsafe void Set<T>(string key, T value)
    {
        ObjectDisposedException.ThrowIf(invalidated, this);
        ArgumentException.ThrowIfNullOrWhiteSpace(key);
        var next = new Dictionary<string, JsonElement>(Read()); // Read 는 공유하는 풀이를 돌려주므로 사본에 쓴다
        next[key] = JsonSerializer.SerializeToElement(value);
        byte[] data = JsonSerializer.SerializeToUtf8Bytes(new Envelope(1, next));
        fixed (byte* pointer = data)
            Native.Call(Operation.StageWorldSaveData, session, generation, pointer, (uint)data.Length);
    }

    internal void Invalidate() => invalidated = true;

    private unsafe Dictionary<string, JsonElement> Read()
    {
        int length = checked((int)Native.Call(Operation.ReadWorldSaveData, session, generation));
        if (length == 0)
            return [];

        byte[] data = new byte[length];
        fixed (byte* pointer = data)
            Native.Call(Operation.ReadWorldSaveData, session, generation, pointer, (uint)length);
        // 덩어리가 지난번과 같으면 지난번 풀이를 그대로 쓴다. 메뉴 하나 열 때 Get 이 수십 번 불리고, 풀기가
        // 덩어리 전체(모든 모드 몫)를 매번 다시 풀어 렉이 났다(12-09). 바이트 비교는 풀기보다 훨씬 싸다.
        if (parsedBytes is not null && parsedValues is not null && data.AsSpan().SequenceEqual(parsedBytes))
            return parsedValues;

        // Disk JSON is checked here, before any component receives it.
        var envelope = JsonSerializer.Deserialize<Envelope>(data)
            ?? throw new InvalidDataException("Missing world save envelope.");
        if (envelope.Version != 1 || envelope.Values == null)
            throw new InvalidDataException("Unsupported world save schema.");
        (parsedBytes, parsedValues) = (data, envelope.Values);
        return envelope.Values;
    }
}
