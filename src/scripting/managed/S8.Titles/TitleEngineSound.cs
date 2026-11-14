using System.Runtime.InteropServices;

namespace S8.Titles;

// Plays one of the mod's tracks through the game's sound engine. The tracks sit at the end of the
// game's background music stream file (mod.json appends files/bgm.append). The engine only plays
// sounds its loaded bank lists, so a listed stream is pointed at the track while it plays and put
// back afterwards.
internal sealed class TitleEngineSound : IDisposable
{
    public const int Music = 0, Ceremony = 1;

    private const string StreamFile = @"0002\data\0x272c6efb.file";
    private const long GameStreamFileSize = 76741720;
    private const int StreamBase = 0x48; // File offset the bank's stream offsets count from.
    private const uint TableMagic = 0x4D543853; // "S8TM", see tools/title-music/build_append.py.
    private const int TableSize = 0x30;

    private const int StreamTree = 0xFE8; // Sound object: stream entries of every loaded bank by id.
    private const uint StreamEntry = 0x70CBCCC5, StreamInfo = 0x7D43D038;
    private const int SongSounds = 0x2C67484, AlternateSongSounds = 0x2C67634, SongStride = 12;
    private const int SongCount = 35;
    // Game tracks lent to the mod: looping ones for the music, the game's only one-shot for the ceremony.
    private static readonly uint[][] Hosts = [[0xE3BD67D4, 0xCC504A12], [0xBA48E1CC]];

    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int PlaySound(nint sound, nint request, out int voice);
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int StopVoice(nint sound, int voice, byte immediate);

    private readonly nint sound;
    private readonly int voice;
    private readonly nint fields;
    private readonly uint[] original;

    private TitleEngineSound(nint sound, int voice, nint fields, uint[] original)
    {
        this.sound = sound;
        this.voice = voice;
        this.fields = fields;
        this.original = original;
    }

    public static TitleEngineSound? Play(nint image, nint channel, nint sound, int track)
    {
        string path = Path.Combine(Path.GetDirectoryName(Environment.ProcessPath)!, StreamFile);
        uint[] table = new uint[TableSize / 4];
        long length;
        try
        {
            using var file = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.ReadWrite);
            length = file.Length;
            if (length < GameStreamFileSize + TableSize)
                return null;
            file.Position = GameStreamFileSize;
            file.ReadExactly(MemoryMarshal.AsBytes(table.AsSpan()));
        }
        catch (IOException)
        {
            return null;
        }
        if (table[0] != TableMagic || table[1] <= track)
            return null;
        uint offset = table[2 + track * 4], size = table[3 + track * 4];
        uint samples = table[4 + track * 4], loopStart = table[5 + track * 4];
        if (GameStreamFileSize + offset + size > length)
            return null;

        int song = Marshal.ReadInt32(channel + 0xC);
        uint[] busy = song is >= 0 and < SongCount
            ? [(uint)Marshal.ReadInt32(image + SongSounds + song * SongStride),
               (uint)Marshal.ReadInt32(image + AlternateSongSounds + song * SongStride)]
            : [];
        uint host = Hosts[track].FirstOrDefault(id => !busy.Contains(id));
        nint node = host == 0 ? 0 : FindStream(sound, host);
        if (node == 0)
            return null;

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
        nint holder = Marshal.ReadIntPtr(Marshal.ReadIntPtr(node + 0x48) + 0x88);
        nint streamFile = holder == 0 ? 0 : Marshal.ReadIntPtr(holder + 8);
        if (streamFile == 0)
            return null;
        long handle = Marshal.ReadInt64(streamFile + 0x38);
        nint view = (nint)((handle >> 3) & ~0x1FL); // A handle is its view's address times 8 plus a counter.
        if (!IsWritable(view, 0x48) || Marshal.ReadInt64(view + 8) != handle ||
            Marshal.ReadInt64(view + 0x38) != StreamBase)
            return null;
        long gameSize = GameStreamFileSize - StreamBase, size64 = length - StreamBase;
        long limit = Marshal.ReadInt64(streamFile + 0x48), viewSize = Marshal.ReadInt64(view + 0x40);
        if ((limit != gameSize && limit != size64) || (viewSize != gameSize && viewSize != size64))
            return null;
        Marshal.WriteInt64(view + 0x40, size64);
        Marshal.WriteInt64(streamFile + 0x48, size64);

        nint fields = info + 0x1C; // samples, 0, loop start, channels mask, 0, 0, offset, size
        uint[] original = [Read(fields), Read(fields + 8), Read(fields + 0x18), Read(fields + 0x1C)];
        Write(fields, [samples, loopStart, (uint)(GameStreamFileSize - StreamBase) + offset, size]);

        nint request = Marshal.AllocHGlobal(0x80);
        try
        {
            Marshal.Copy(new byte[0x80], 0, request, 0x80);
            Marshal.WriteInt32(request, 0x62);
            Marshal.WriteInt32(request + 4, (int)host);
            Marshal.WriteInt32(request + 8, 1);
            Marshal.WriteInt32(request + 0xC, Marshal.ReadInt32(channel + 0x1C));
            Marshal.WriteInt32(request + 0x10, BitConverter.SingleToInt32Bits(1));
            Marshal.WriteInt32(request + 0x14, Marshal.ReadInt32(channel + 0xDC));
            Marshal.WriteInt32(request + 0x28, Marshal.ReadInt32(channel + 0xBC));
            var play = Method<PlaySound>(sound, 0x3A8);
            if (play(sound, request, out int voice) == 0 && voice != 0)
                return new TitleEngineSound(sound, voice, fields, original);
        }
        finally
        {
            Marshal.FreeHGlobal(request);
        }
        Write(fields, original);
        return null;
    }

    public void Dispose()
    {
        Method<StopVoice>(sound, 0x4A8)(sound, voice, 0);
        Write(fields, original);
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
