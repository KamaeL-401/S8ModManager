using System.Runtime.InteropServices;

namespace S8.Titles;

// Plays one of the mod's tracks through the game's sound engine. The tracks sit at the end of the
// game's background music stream file (mod.json appends files/bgm.append). The engine only plays
// sounds its loaded bank lists, so a listed stream is pointed at the track while it plays and put
// back afterwards.
internal sealed class TitleEngineSound : IDisposable
{
    // Technique: 평정 기법 화면 곡(삼국지 12 시작 화면 곡, 처음부터 반복). Construction: 평정 건설 화면 곡(반복).
    // Dream: 꿈 선택 화면 곡(유성 다시 만든 곡, 반복). 4~11 은 도시 곡(city_music.cpp)이 쓴다.
    public const int Music = 0, Ceremony = 1, Technique = 2, Construction = 3, Dream = 12, Faction = 13;

    private const string StreamFile = @"0002\data\0x272c6efb.file";
    private const long GameStreamFileSize = 76741720;
    private const int StreamBase = 0x48; // File offset the bank's stream offsets count from.
    private const uint TableMagic = 0x4D543853; // "S8TM", see tools/title-music/build_append.py.
    private const int TableHead = 8, TableEntry = 16; // magic, count; then offset, size, samples, loop start.

    private const int StreamTree = 0xFE8; // Sound object: stream entries of every loaded bank by id.
    private const uint StreamEntry = 0x70CBCCC5, StreamInfo = 0x7D43D038;
    private const int SongSounds = 0x2C67484, AlternateSongSounds = 0x2C67634, SongStride = 12;
    private const int SongCount = 35;
    // Game tracks lent to the mod: looping ones for the music, the game's only one-shot for the ceremony.
    private static readonly uint[] Looping = [0xE3BD67D4, 0xCC504A12], OneShot = [0xBA48E1CC];

    private static uint[]? HostsOf(int track) =>
        track is Music or Technique or Construction or Dream or Faction ? Looping : track == Ceremony ? OneShot : null;
    // Stopping a voice fades it out over a while. Borrowing the same stream again during the fade
    // makes the engine fail the request or carry on the fading voice, so a host just released is
    // skipped while another is free.
    private const long ReleaseFadeMilliseconds = 3000;
    private static readonly Dictionary<uint, long> ReleasedAt = [];
    // The game's own values of each borrowed stream, kept from the first borrow, and how many of our
    // sounds use it now. Values read while another of ours still borrows it are ours, not the game's;
    // restoring those would leave the game's track pointing at the mod's track for good.
    private static readonly Dictionary<nint, uint[]> GameFields = [];
    private static readonly Dictionary<nint, int> Borrows = [];

    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int PlaySound(nint sound, nint request, out int voice);
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int StopVoice(nint sound, int voice, byte immediate);

    private readonly nint sound;
    private readonly uint host;
    private readonly int voice;
    private readonly nint fields;
    private readonly uint[] original;

    private TitleEngineSound(nint sound, uint host, int voice, nint fields, uint[] original)
    {
        this.sound = sound;
        this.host = host;
        this.voice = voice;
        this.fields = fields;
        this.original = original;
    }

    // 마지막 Play 가 어디서 멈췄는지(성공하면 null). 곡이 안 나올 때 원인을 보는 용도.
    public static string? LastFailure { get; private set; }

    public static TitleEngineSound? Play(nint image, nint channel, nint sound, int track)
    {
        LastFailure = "곡 파일";
        string path = Path.Combine(Path.GetDirectoryName(Environment.ProcessPath)!, StreamFile);
        uint[] table = new uint[(TableHead + (track + 1) * TableEntry) / 4];
        long length;

        try
        {
            using var file = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.ReadWrite);
            length = file.Length;
            if (length < GameStreamFileSize + table.Length * 4)
                return null;

            file.Position = GameStreamFileSize;
            file.ReadExactly(MemoryMarshal.AsBytes(table.AsSpan()));
        }
        catch (IOException)
        {
            return null;
        }

        LastFailure = "곡 표";
        var hosts = HostsOf(track);
        if (table[0] != TableMagic || table[1] <= track || hosts is null)
            return null;

        uint offset = table[2 + track * 4], size = table[3 + track * 4];
        uint samples = table[4 + track * 4], loopStart = table[5 + track * 4];
        if (GameStreamFileSize + offset + size > length)
            return null;

        LastFailure = "곡 위치";
        int song = Marshal.ReadInt32(channel + 0xC);
        uint[] busy = song is >= 0 and < SongCount
            ? [(uint)Marshal.ReadInt32(image + SongSounds + song * SongStride),
               (uint)Marshal.ReadInt32(image + AlternateSongSounds + song * SongStride)]
            : [];
        long now = Environment.TickCount64;
        var free = hosts.Where(id => !busy.Contains(id)).ToArray();
        uint host = free.FirstOrDefault(id =>
            now - ReleasedAt.GetValueOrDefault(id, long.MinValue / 2) >= ReleaseFadeMilliseconds);
        if (host == 0)
            host = free.MinBy(id => ReleasedAt.GetValueOrDefault(id, long.MinValue / 2));

        nint node = host == 0 ? 0 : FindStream(sound, host);
        if (node == 0)
            return null;

        LastFailure = "빌릴 항목";
        nint entry = Marshal.ReadIntPtr(node + 0x38);
        int entrySize = Marshal.ReadInt32(entry + 4);
        nint info = entry + entrySize - 0x40;
        if ((uint)Marshal.ReadInt32(entry) != StreamEntry || entrySize < 0x70 ||
            (uint)Marshal.ReadInt32(info) != StreamInfo || Marshal.ReadInt32(info + 4) != 0x40 ||
            Marshal.ReadInt32(info + 0xC) != 2 || Marshal.ReadInt32(info + 0x18) != 48000)
            return null;

        // The engine took the stream file's size from the file's own header and keeps it in two
        // places: the sound layer's file object and the file layer's view of it. Reads past either
        // fail, and a position past the view's size leaves the view unable to read anything again.
        LastFailure = "곡 파일 객체·보기";
        nint holder = Marshal.ReadIntPtr(Marshal.ReadIntPtr(node + 0x48) + 0x88);
        nint streamFile = holder == 0 ? 0 : Marshal.ReadIntPtr(holder + 8);
        if (streamFile == 0)
            return null;

        long handle = Marshal.ReadInt64(streamFile + 0x38);
        nint view = (nint)((handle >> 3) & ~0x1FL); // A handle is its view's address times 8 plus a counter.
        if (!IsWritable(view, 0x48) || Marshal.ReadInt64(view + 8) != handle ||
            Marshal.ReadInt64(view + 0x38) != StreamBase)
            return null;

        LastFailure =
            $"파일 크기 {Marshal.ReadInt64(streamFile + 0x48)}/{Marshal.ReadInt64(view + 0x40)}/{length - StreamBase}";
        long gameSize = GameStreamFileSize - StreamBase, size64 = length - StreamBase;
        long limit = Marshal.ReadInt64(streamFile + 0x48), viewSize = Marshal.ReadInt64(view + 0x40);
        if ((limit != gameSize && limit != size64) || (viewSize != gameSize && viewSize != size64))
            return null;

        Marshal.WriteInt64(view + 0x40, size64);
        Marshal.WriteInt64(streamFile + 0x48, size64);

        LastFailure = "원래 값";
        nint fields = info + 0x1C; // samples, 0, loop start, channels mask, 0, 0, offset, size
        if (!GameFields.TryGetValue(fields, out uint[]? original))
        {
            original = [Read(fields), Read(fields + 8), Read(fields + 0x18), Read(fields + 0x1C)];
            if (original[2] >= GameStreamFileSize - StreamBase) // already ours: the game's values are lost
                return null;
            GameFields[fields] = original;
        }

        Write(fields, [samples, loopStart, (uint)(GameStreamFileSize - StreamBase) + offset, size]);

        LastFailure = "재생 요청";
        nint request = Marshal.AllocHGlobal(0x80);

        try
        {
            Marshal.Copy(new byte[0x80], 0, request, 0x80);
            Marshal.WriteInt32(request, 0x62);
            Marshal.WriteInt32(request + 4, (int)host);
            Marshal.WriteInt32(request + 8, 1);

            // +0xC is the fade-in in seconds; the game copies its last request's (channel + 0x1C, 1567806),
            // which made the start of a track inaudible. The mod's tracks start at full volume.
            Marshal.WriteInt32(request + 0xC, 0);
            Marshal.WriteInt32(request + 0x10, BitConverter.SingleToInt32Bits(1));
            Marshal.WriteInt32(request + 0x14, Marshal.ReadInt32(channel + 0xDC));
            Marshal.WriteInt32(request + 0x28, Marshal.ReadInt32(channel + 0xBC));

            var play = Method<PlaySound>(sound, 0x3A8);
            if (play(sound, request, out int voice) == 0 && voice != 0)
            {
                LastFailure = null;
                Borrows[fields] = Borrows.GetValueOrDefault(fields) + 1;
                return new TitleEngineSound(sound, host, voice, fields, original);
            }
        }
        finally
        {
            Marshal.FreeHGlobal(request);
        }

        if (Borrows.GetValueOrDefault(fields) == 0)
            Write(fields, original);
        return null;
    }

    public void Dispose() => Stop(0);

    internal int StopImmediately() => Stop(1);

    private int Stop(byte immediate)
    {
        int result = Method<StopVoice>(sound, 0x4A8)(sound, voice, immediate);
        int left = Borrows.GetValueOrDefault(fields) - 1;
        Borrows[fields] = Math.Max(0, left);
        if (left <= 0)
            Write(fields, original);
        ReleasedAt[host] = Environment.TickCount64;

        return result;
    }

    private static nint FindStream(nint sound, uint id)
    {
        nint node = Marshal.ReadIntPtr(sound + StreamTree);
        while (node != 0)
        {
            uint key = (uint)Marshal.ReadInt32(node + 0x30);
            if (key == id)
                return node;
            node = Marshal.ReadIntPtr(node + (key <= id ? 0x18 : 0x10));
        }

        return 0;
    }

    private static bool IsWritable(nint address, int bytes)
    {
        const uint Committed = 0x1000, ReadWrite = 0x04;
        return address != 0 &&
            VirtualQuery(address, out MemoryInformation memory, (nuint)Marshal.SizeOf<MemoryInformation>()) != 0 &&
            memory.State == Committed && memory.Protect == ReadWrite &&
            address + bytes <= memory.BaseAddress + (nint)memory.RegionSize;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct MemoryInformation
    {
        public nint BaseAddress, AllocationBase;
        public uint AllocationProtect;
        public nuint RegionSize;
        public uint State, Protect, Type;
    }

    [DllImport("kernel32.dll")]
    private static extern nuint VirtualQuery(nint address, out MemoryInformation buffer, nuint length);

    private static T Method<T>(nint sound, int slot) where T : Delegate =>
        Marshal.GetDelegateForFunctionPointer<T>(Marshal.ReadIntPtr(Marshal.ReadIntPtr(sound) + slot));

    private static uint Read(nint address) => (uint)Marshal.ReadInt32(address);

    private static void Write(nint fields, uint[] values)
    {
        Marshal.WriteInt32(fields, (int)values[0]);
        Marshal.WriteInt32(fields + 8, (int)values[1]);
        Marshal.WriteInt32(fields + 0x18, (int)values[2]);
        Marshal.WriteInt32(fields + 0x1C, (int)values[3]);
    }
}
