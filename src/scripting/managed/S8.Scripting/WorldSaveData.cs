using System.Buffers;
using System.Text.Json;

namespace S8.Scripting;

// Values are snapshots: changing a returned object requires another Set call.
// Every mod has its own WorldSaveData over the one blob the game saves, so nothing is
// cached by value only: each call reads the blob (a parse is reused while its bytes are unchanged), and Set writes back only its own key over what
// the other mods have staged since.
public sealed class WorldSaveData
{
    private sealed record Envelope(int Version, Dictionary<string, JsonElement> Values);
    private static readonly Dictionary<string, JsonElement> Empty = [];

    private readonly ulong session;
    private readonly uint generation;
    // 같은 회차의 모드는 같은 저장 원본을 읽는다. 게시한 사전은 수정하지 않는다.
    private sealed record Snapshot(byte[] Bytes, Dictionary<string, JsonElement> Values);

    private sealed class SharedSave(ulong session, uint generation)
    {
        public readonly ulong Session = session;
        public readonly uint Generation = generation;
        public volatile Snapshot? Current;
    }

    private static readonly WeakReference<SharedSave> latest = new(null!);
    private SharedSave? shared;

    internal WorldSaveData(ulong session, uint generation)
    {
        this.session = session;
        this.generation = generation;
        if (!latest.TryGetTarget(out shared) || shared.Session != session || shared.Generation != generation)
        {
            shared = new SharedSave(session, generation);
            latest.SetTarget(shared);
        }

        Read();
    }

    // 같은 항목을 다시 변환할 필요가 있는지 원본 문서와 위치로 구별한다.
    public JsonElement GetElement(string key)
    {
        ObjectDisposedException.ThrowIf(shared is null, this);
        return Read().GetValueOrDefault(key);
    }

    public T? Get<T>(string key)
    {
        var value = GetElement(key);
        return value.ValueKind == JsonValueKind.Undefined ? default : value.Deserialize<T>();
    }

    // 장수 번호별로 저장한 사전에서 한 항목만 독립된 객체로 읽는다.
    public T? GetEntry<T>(string key, ushort id)
    {
        ObjectDisposedException.ThrowIf(shared is null, this);
        if (!Read().TryGetValue(key, out var map) || map.ValueKind == JsonValueKind.Null)
            return default;

        Span<byte> digits = stackalloc byte[5];
        System.Buffers.Text.Utf8Formatter.TryFormat(id, digits, out int length);
        return map.TryGetProperty(digits[..length], out var value) ? value.Deserialize<T>() : default;
    }

    public void Set<T>(string key, T value)
    {
        ObjectDisposedException.ThrowIf(shared is null, this);
        ArgumentException.ThrowIfNullOrWhiteSpace(key);
        var next = new Dictionary<string, JsonElement>(Read()); // Read 는 공유하는 풀이를 돌려주므로 사본에 쓴다
        next[key] = JsonSerializer.SerializeToElement(value);
        Stage(next);
    }

    // 같은 사건에서 함께 확정한 두 값을 한 번의 저장 요청으로 전달한다.
    public void SetPair<T, U>(string firstKey, T first, string secondKey, U second)
    {
        ObjectDisposedException.ThrowIf(shared is null, this);
        ArgumentException.ThrowIfNullOrWhiteSpace(firstKey);
        ArgumentException.ThrowIfNullOrWhiteSpace(secondKey);

        var next = new Dictionary<string, JsonElement>(Read())
        {
            [firstKey] = JsonSerializer.SerializeToElement(first),
            [secondKey] = JsonSerializer.SerializeToElement(second)
        };

        Stage(next);
    }

    private unsafe void Stage(Dictionary<string, JsonElement> next)
    {
        byte[] data = JsonSerializer.SerializeToUtf8Bytes(new Envelope(1, next));
        fixed (byte* pointer = data)
            Native.Call(Operation.StageWorldSaveData, session, generation, pointer, (uint)data.Length);

        // 반영에 성공한 내용은 이미 해석되어 있다. 다음 조회에서도 게임 쪽 바이트와 비교한다.
        shared!.Current = new Snapshot(data, next);
    }

    internal void Invalidate() => shared = null;

    private unsafe Dictionary<string, JsonElement> Read()
    {
        int length = checked((int)Native.Call(Operation.ReadWorldSaveData, session, generation));
        var cache = shared!;
        if (length == 0)
        {
            cache.Current = null;
            return Empty;
        }

        // 길이가 다르면 새 원본이 필요하다. 길이가 같을 때만 비교용 배열을 빌린다.
        var snapshot = cache.Current;
        bool compare = snapshot?.Bytes.Length == length;
        byte[] buffer = compare ? ArrayPool<byte>.Shared.Rent(length) : new byte[length];

        try
        {
            fixed (byte* pointer = buffer)
                Native.Call(Operation.ReadWorldSaveData, session, generation, pointer, (uint)length);
            var data = buffer.AsSpan(0, length);
            if (compare && data.SequenceEqual(snapshot!.Bytes))
                return snapshot.Values;

            var envelope = JsonSerializer.Deserialize<Envelope>(data)
                ?? throw new InvalidDataException("Missing world save envelope.");
            if (envelope.Version != 1 || envelope.Values == null)
                throw new InvalidDataException("Unsupported world save schema.");

            cache.Current = new Snapshot(compare ? data.ToArray() : buffer, envelope.Values);
            return envelope.Values;
        }
        finally
        {
            if (compare)
                ArrayPool<byte>.Shared.Return(buffer);
        }
    }
}
