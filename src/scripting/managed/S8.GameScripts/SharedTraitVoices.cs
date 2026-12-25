using S8.Scripting;

[assembly: System.Runtime.CompilerServices.InternalsVisibleTo("S8.Scripting.Smoke")]

namespace S8.GameScripts;

internal sealed class SharedTraitVoices(string directory)
{
    readonly string path = Path.Combine(directory, TraitVoices.FileName);
    readonly Dictionary<ushort,(MemoryReference Record, ushort Original, ushort Written)> applied = [];
    readonly PersonalityComponent trait = new();
    Dictionary<ushort,ushort> settings = [];
    DateTime modified;
    long nextCheck;

    public void Refresh(bool force)
    {
        long now = Environment.TickCount64;
        if (!force && now < nextCheck) return;

        nextCheck = now + 500;
        var stamp = File.GetLastWriteTimeUtc(path);
        if (stamp != modified)
        {
            Dictionary<ushort,ushort> next;
            try
            {
                next = TraitVoices.Read(File.Exists(path) ? File.ReadAllText(path) : null);
            }
            catch (Exception error) when (error is InvalidDataException or IOException or UnauthorizedAccessException
                or System.Text.Json.JsonException or InvalidOperationException)
            {
                System.Diagnostics.Trace.WriteLine($"[S8 mods] {path} 발동 음성 읽기 실패: {error.Message}");
                return;
            }

            foreach (var id in applied.Keys.Except(next.Keys).ToArray()) Restore(id);
            settings = next;
            modified = stamp;
        }

        foreach (var (id, voice) in settings)
        {
            // 확장판 기재는 게임의 기본 기재표 밖에 있다.
            if (id > 202 || !trait.Bind(id)) continue;

            ushort original = trait.Voice;
            if (applied.TryGetValue(id, out var prior) && prior.Record.Equals(trait.Memory)
                && prior.Written == trait.Voice)
                original = prior.Original;
            if (trait.Voice != voice)
                MemoryAccess.Write(trait.Memory.Offset(0x30), voice);
            applied[id] = (trait.Memory, original, voice);
        }
    }

    void Restore(ushort id)
    {
        var prior = applied[id];
        if (prior.Original != prior.Written && trait.Bind(id) && prior.Record.Equals(trait.Memory)
            && trait.Voice == prior.Written)
            MemoryAccess.Write(trait.Memory.Offset(0x30), prior.Original);
        applied.Remove(id);
    }

    public void Clear()
    {
        foreach (var id in applied.Keys.ToArray()) Restore(id);
    }
}
