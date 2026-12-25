using System.Buffers.Binary;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace S8.Titles;

internal sealed class TitleMusic : IDisposable
{
    private const int LoopStartFrame = 0;
    private const int FrameBytes = 4;
    private const uint LoopFlags = 0xC;
    private static readonly uint HeaderSize = (uint)Marshal.SizeOf<WaveHeader>();
    private const int BackgroundMusicManager = 0x2E99738;
    private const int SetBackgroundMusicVolume = 0x15685B0;
    private const long VolumeFunctionSignature = 0x25100FF328EC8348;

    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int SetVoicePause(nint sound, int voice, float fadeSeconds);

    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int RequestBackgroundMusic(nint channel, int song, int useSavedPosition,
        float fadeInMilliseconds, float fadeOutMilliseconds, int keepCurrent, byte variant);

    private readonly SetVoicePause resume;
    private readonly nint sound;
    private readonly int voice;
    private readonly int outgoingVoice;
    private readonly nint image;
    private readonly nint channel;
    private TitleEngineSound? engine;
    private readonly bool usesEngine;
    private readonly WavePlayback? playback; // Used when the game's stream file lacks the mod's tracks.
    private readonly float gain;
    private readonly int track;

    private TitleMusic(SetVoicePause resume, nint image, nint channel, nint sound, int voice, int outgoingVoice,
        TitleEngineSound? engine, WavePlayback? playback, float gain, int track)
    {
        this.track = track;
        this.resume = resume;
        this.image = image;
        this.channel = channel;
        this.sound = sound;
        this.voice = voice;
        this.outgoingVoice = outgoingVoice;
        this.engine = engine;
        usesEngine = engine is not null;
        this.playback = playback;
        this.gain = gain;
    }

    // path: 게임 스트림 파일에 모드 곡이 없을 때 대신 트는 wav. null 이면 대신 틀 곡이 없다.
    public static TitleMusic? Start(string? path, int track = TitleEngineSound.Music)
    {
        if (path is not null && !File.Exists(Path.ChangeExtension(path, ".flac")) && !File.Exists(path))
            return null;

        using var process = Process.GetCurrentProcess();
        nint image = process.MainModule!.BaseAddress;
        if (Marshal.ReadInt64(image + SetBackgroundMusicVolume) != VolumeFunctionSignature)
            return null;

        nint manager = Marshal.ReadIntPtr(image + BackgroundMusicManager);
        if (manager == 0)
            return null;

        nint channel = manager + 0x50;
        nint audio = Marshal.ReadIntPtr(channel);
        nint sound = audio == 0 ? 0 : Marshal.ReadIntPtr(audio + 0x38);
        int voice = Marshal.ReadInt32(channel + 0xC0);
        int outgoingVoice = Marshal.ReadInt32(channel + 0xC4);
        if (sound == 0)
            return null;

        nint methods = Marshal.ReadIntPtr(sound);
        nint pauseAddress = Marshal.ReadIntPtr(methods + 0x4D8);
        nint resumeAddress = Marshal.ReadIntPtr(methods + 0x4E0);
        if (pauseAddress != image + 0x1038A90 || resumeAddress != image + 0x1038C10)
            return null;

        float volume = BitConverter.Int32BitsToSingle(Marshal.ReadInt32(channel + 0xD4));
        float gain = volume / 100;
        var pause = Marshal.GetDelegateForFunctionPointer<SetVoicePause>(pauseAddress);
        var resume = Marshal.GetDelegateForFunctionPointer<SetVoicePause>(resumeAddress);
        if (voice != 0 && pause(sound, voice, 0) != 0)
            return null;

        if (outgoingVoice != 0 && outgoingVoice != voice && pause(sound, outgoingVoice, 0) != 0)
        {
            if (voice != 0)
                resume(sound, voice, 0);
            return null;
        }

        var engine = TitleEngineSound.Play(image, channel, sound, track);
        var playback = engine is null && path is not null ? WavePlayback.Open(path, gain, LoopStartFrame) : null;
        var music = new TitleMusic(resume, image, channel, sound, voice, outgoingVoice, engine, playback, gain, track);
        if (engine is not null || playback?.Resume() == 0)
            return music;

        music.Dispose();
        return null;
    }

    public void Pause()
    {
        engine?.Dispose();
        engine = null;
        playback?.Pause();
    }

    public void Resume()
    {
        if (usesEngine)
            engine ??= TitleEngineSound.Play(image, channel, sound, track);
        playback?.Resume();
    }

    public static IDisposable? PlayCeremony(string path, TitleMusic? music)
    {
        if (music?.usesEngine == true)
            return TitleEngineSound.Play(music.image, music.channel, music.sound, TitleEngineSound.Ceremony);

        WavePlayback? player;
        try
        {
            player = WavePlayback.Open(path, music?.gain ?? 1, null);
        }
        catch (IOException)
        {
            return null;
        }

        if (player is null || player.Resume() == 0)
            return player;

        player.Dispose();
        return null;
    }

    public void Dispose()
    {
        engine?.Dispose();
        playback?.Dispose();
        int song = Marshal.ReadInt32(channel + 0xC);
        if (usesEngine && (voice != 0 || outgoingVoice != 0) && Marshal.ReadInt32(channel + 0xC0) == voice &&
            Marshal.ReadInt32(channel + 0x14) == -1 && Marshal.ReadInt32(channel + 0xB0) == 0 &&
            song is >= 0 and <= 34)
        {
            var request = Marshal.GetDelegateForFunctionPointer<RequestBackgroundMusic>(image + 0x15678C0);
            request(channel, song, 0, 0, 0, 0, Marshal.ReadByte(channel + 0x18));
        }
        else
        {
            if (voice != 0)
                resume(sound, voice, 0);
            if (outgoingVoice != 0 && outgoingVoice != voice)
                resume(sound, outgoingVoice, 0);
        }
    }

    private sealed class WavePlayback : IDisposable
    {
        private readonly nint device;
        private readonly GCHandle samples;
        private readonly nint intro;
        private readonly nint loop;

        private WavePlayback(nint device, byte[] pcm, int? loopStart)
        {
            this.device = device;
            samples = GCHandle.Alloc(pcm, GCHandleType.Pinned);
            nint data = samples.AddrOfPinnedObject();
            intro = Marshal.AllocHGlobal((int)HeaderSize);

            int start = loopStart ?? 0;
            Marshal.StructureToPtr(new WaveHeader
            {
                Data = data,
                Length = (uint)(start == 0 ? pcm.Length : start),
                Flags = loopStart == 0 ? LoopFlags : 0,
                Loops = loopStart == 0 ? uint.MaxValue : 0
            }, intro, false);
            if (start == 0)
                return;

            loop = Marshal.AllocHGlobal((int)HeaderSize);
            Marshal.StructureToPtr(new WaveHeader
            {
                Data = data + start,
                Length = (uint)(pcm.Length - start),
                Flags = LoopFlags,
                Loops = uint.MaxValue
            }, loop, false);
        }

        public static WavePlayback? Open(string path, float gain, int? loopStartFrame)
        {
            string flac = Path.ChangeExtension(path, ".flac");
            if (File.Exists(flac))
            {
                byte[]? samples = DecodeFlac(flac);
                int? loop = loopStartFrame * FrameBytes;
                if (samples is not null && (loop is null || samples.Length > loop))
                {
                    var flacFormat = new WaveFormat { Tag = 1, Channels = 2, SampleRate = 48000,
                        BytesPerSecond = 48000 * FrameBytes, BlockAlign = FrameBytes, Bits = 16 };
                    return PlayPcm(flacFormat, samples, gain, loop);
                }
            }

            if (!File.Exists(path))
                return null;

            using var reader = new BinaryReader(File.OpenRead(path));
            if (reader.BaseStream.Length < 12 || reader.ReadUInt32() != 0x46464952)
                return null;

            reader.ReadUInt32();
            if (reader.ReadUInt32() != 0x45564157)
                return null;

            var format = new WaveFormat();
            while (reader.BaseStream.Position + 8 <= reader.BaseStream.Length)
            {
                uint chunk = reader.ReadUInt32();
                uint length = reader.ReadUInt32();
                long next = reader.BaseStream.Position + length + (length & 1);
                if (next > reader.BaseStream.Length)
                    return null;

                if (chunk == 0x20746D66 && length >= 16)
                {
                    format = new WaveFormat
                    {
                        Tag = reader.ReadUInt16(),
                        Channels = reader.ReadUInt16(),
                        SampleRate = reader.ReadUInt32(),
                        BytesPerSecond = reader.ReadUInt32(),
                        BlockAlign = reader.ReadUInt16(),
                        Bits = reader.ReadUInt16()
                    };
                }

                if (chunk == 0x61746164)
                {
                    int? start = loopStartFrame * FrameBytes;
                    if (format.Tag != 1 || format.Channels != 2 || format.SampleRate != 48000 ||
                        format.Bits != 16 || format.BlockAlign != FrameBytes ||
                        format.BytesPerSecond != 48000 * FrameBytes || length <= start ||
                        length > int.MaxValue || length % FrameBytes != 0)
                        return null;

                    byte[] pcm = reader.ReadBytes((int)length);
                    return pcm.Length == length ? PlayPcm(format, pcm, gain, start) : null;
                }

                reader.BaseStream.Position = next;
            }

            return null;
        }

        private static byte[]? DecodeFlac(string path)
        {
            Span<byte> header = stackalloc byte[42];
            using (var file = File.OpenRead(path))
            {
                if (file.Length < header.Length)
                    return null;
                file.ReadExactly(header);
            }

            if (!header[..4].SequenceEqual("fLaC"u8) ||
                (BinaryPrimitives.ReadUInt32BigEndian(header[4..]) & 0x7fffffff) != 34)
                return null;

            ulong info = BinaryPrimitives.ReadUInt64BigEndian(header[18..]);
            ulong frames = info & 0xfffffffffUL;
            if ((info >> 36) != ((48000UL << 8) | (1 << 5) | 15) || frames is 0 or > int.MaxValue / FrameBytes)
                return null;

            var pcm = new byte[checked((int)frames * FrameBytes)];
            try
            {
                return S8DecodeFlac(path, pcm, pcm.Length) != 0 ? pcm : null;
            }
            catch (EntryPointNotFoundException)
            {
                return null;
            }
        }

        [DllImport("xinput1_4.dll", ExactSpelling = true, CharSet = CharSet.Unicode)]
        private static extern int S8DecodeFlac(string path, [Out] byte[] pcm, int bytes);

        private static WavePlayback? PlayPcm(WaveFormat format, byte[] pcm, float gain, int? start)
        {
            Span<short> values = MemoryMarshal.Cast<byte, short>(pcm.AsSpan());
            gain = Math.Clamp(gain, 0, 1);
            for (int i = 0; i < values.Length; i++)
                values[i] = (short)(values[i] * gain);

            if (WaveOutOpen(out nint device, uint.MaxValue, in format, 0, 0, 0) != 0)
                return null;

            var player = new WavePlayback(device, pcm, start);
            if (player.Pause() == 0 &&
                WaveOutPrepareHeader(device, player.intro, HeaderSize) == 0 &&
                WaveOutWrite(device, player.intro, HeaderSize) == 0 &&
                (player.loop == 0 ||
                 (WaveOutPrepareHeader(device, player.loop, HeaderSize) == 0 &&
                  WaveOutWrite(device, player.loop, HeaderSize) == 0)))
                return player;

            player.Dispose();
            return null;
        }

        public uint Pause() => WaveOutPause(device);

        public uint Resume() => WaveOutRestart(device);

        public void Dispose()
        {
            WaveOutReset(device);
            WaveOutUnprepareHeader(device, intro, HeaderSize);
            if (loop != 0)
            {
                WaveOutUnprepareHeader(device, loop, HeaderSize);
                Marshal.FreeHGlobal(loop);
            }

            WaveOutClose(device);
            Marshal.FreeHGlobal(intro);
            samples.Free();
        }
    }

    [StructLayout(LayoutKind.Sequential, Pack = 2)]
    private struct WaveFormat
    {
        public ushort Tag, Channels;
        public uint SampleRate, BytesPerSecond;
        public ushort BlockAlign, Bits, ExtraBytes;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct WaveHeader
    {
        public nint Data;
        public uint Length, Recorded;
        public nuint User;
        public uint Flags, Loops;
        public nint Next;
        public nuint Reserved;
    }

    [DllImport("winmm.dll", EntryPoint = "waveOutOpen")]
    private static extern uint WaveOutOpen(out nint device, uint id, in WaveFormat format, nint callback, nint instance,
        uint flags);
    [DllImport("winmm.dll", EntryPoint = "waveOutPrepareHeader")]
    private static extern uint WaveOutPrepareHeader(nint device, nint header, uint size);
    [DllImport("winmm.dll", EntryPoint = "waveOutWrite")]
    private static extern uint WaveOutWrite(nint device, nint header, uint size);
    [DllImport("winmm.dll", EntryPoint = "waveOutPause")]
    private static extern uint WaveOutPause(nint device);
    [DllImport("winmm.dll", EntryPoint = "waveOutRestart")]
    private static extern uint WaveOutRestart(nint device);
    [DllImport("winmm.dll", EntryPoint = "waveOutReset")]
    private static extern uint WaveOutReset(nint device);
    [DllImport("winmm.dll", EntryPoint = "waveOutUnprepareHeader")]
    private static extern uint WaveOutUnprepareHeader(nint device, nint header, uint size);
    [DllImport("winmm.dll", EntryPoint = "waveOutClose")]
    private static extern uint WaveOutClose(nint device);
}
