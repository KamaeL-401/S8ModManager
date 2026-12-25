using System.Runtime.InteropServices;

namespace S8.Soul;

public sealed partial class SoulMod
{
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int EffectState(nint effects, int slot);
    [UnmanagedFunctionPointer(CallingConvention.Winapi)]
    private delegate int SetEffectPause(nint sound, int voice, float fadeSeconds);

    private readonly List<(nint Sound, int Slot, int Id, int Voice)> chartPaused = [];

    private void SetChartAmbience(bool pause)
    {
        var (image, channel) = MusicChannel();
        if (channel == 0) return;

        nint effects = channel + 0xf0;
        nint audio = Marshal.ReadIntPtr(effects + 0x70);
        if (audio == 0) return;

        nint sound = Marshal.ReadIntPtr(audio + 0x38);
        if (sound == 0) return;

        nint methods = Marshal.ReadIntPtr(sound);
        nint stop = Marshal.ReadIntPtr(methods + 0x4d8);
        nint start = Marshal.ReadIntPtr(methods + 0x4e0);
        if (stop != image + 0x1038a90 || start != image + 0x1038c10) return;

        var change = Marshal.GetDelegateForFunctionPointer<SetEffectPause>(pause ? stop : start);
        var playing = Marshal.GetDelegateForFunctionPointer<EffectState>(image + 0x1568920);
        var paused = Marshal.GetDelegateForFunctionPointer<EffectState>(image + 0x1567f50);

        // 도시에서 파벌도를 연 뒤에도 계속 재생되던 두 효과음만 대상으로 한다.
        for (int slot = 0; slot < 21; slot++)
        {
            int id = Marshal.ReadInt32(effects + 8 + slot * 4);
            if (id is not (0xfb or 0x107)) continue;

            int voice = Marshal.ReadInt32(effects + 0xec + slot * 4);
            var entry = (sound, slot, id, voice);
            if (pause ? playing(effects, slot) == 0 || paused(effects, slot) != 0
                      : !chartPaused.Contains(entry) || paused(effects, slot) == 0) continue;

            bool ok = change(sound, voice, 0) == 0;
            if (pause && ok) chartPaused.Add(entry);
            TraceMusic($"파벌도 도시 환경음 {id} {(pause ? "멈춤" : "재개")}", ok);
        }
    }
}
