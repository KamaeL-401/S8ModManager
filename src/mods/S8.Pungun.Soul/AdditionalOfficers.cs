using System.Buffers.Binary;
using System.Runtime.InteropServices;

namespace S8.Soul;

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct AdditionalOfficer(ushort Id, byte Command, byte Strength, byte Intellect,
    byte Politics, byte Charm, byte Personality, byte Greed, byte Values)
{
    internal Profile Initial()
    {
        // 열전이 없는 장수의 시험값. 현재 명성 수치와 무관하게 중시하는 명성과 성향만 선악에 반영한다.
        int good = (Greed switch { 1 => 25, 3 => -25, _ => 0 })
            + (Personality == 3 ? 15 : 0) - (Values == 4 ? 25 : 0);
        int peak = Math.Max(Math.Max(Command, Strength), Math.Max(Math.Max(Intellect, Politics), Charm));

        Span<int> scores = stackalloc int[]
        {
            (Politics + Command) / 2 + (Values == 2 ? 10 : 0),       // 왕좌
            Charm + good / 2,                                        // 대의
            peak >= 86 ? peak - 3 : Intellect - 5,                   // 재간
            Command + (Personality == 1 ? 15 : 0),                    // 패권
            (Command + Strength) / 2 + (Personality == 2 ? 20 : 0),  // 정복
            Politics + (Greed == 3 ? 25 : 0),                         // 출세
            (Intellect + Command) / 2 + (Values == 4 ? 15 : 0),      // 할거
            (Politics + Charm) / 2 + (Personality == 4 ? 10 : 0),    // 유지
            40 + (Personality == 5 ? 65 : 0),                        // 안전
            Strength + good / 3 + (Values == 1 ? 10 : 0),            // 의협
            (Intellect + Charm) / 2 + (Greed == 1 ? 20 : -15)        // 은둔
        };

        // 동점은 장수 번호에 따라 시작점을 달리해 가른다. 게임의 난수 순서는 바꾸지 않는다.
        int first = Id % scores.Length, second = (first + 1) % scores.Length;
        if (scores[second] > scores[first]) (first, second) = (second, first);

        for (int i = 2; i < scores.Length; i++)
        {
            int index = (Id + i) % scores.Length;
            if (scores[index] > scores[first]) (first, second) = (index, first);
            else if (scores[index] > scores[second]) second = index;
        }

        return new((byte)first, (sbyte)good, (byte)second);
    }
}

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<AdditionalOfficer*, uint, int> additional;
    private readonly delegate* unmanaged<uint, AdditionalOfficer*, int> additionalHero;

    internal Profile? AdditionalHero(ushort id)
    {
        AdditionalOfficer officer;
        return additionalHero(id, &officer) != 0 ? officer.Initial() : null;
    }

    private readonly AdditionalOfficer[] candidates = new AdditionalOfficer[5200 - 1000];

    internal ReadOnlySpan<AdditionalOfficer> Additional()
    {
        fixed (AdditionalOfficer* p = candidates)
            return candidates.AsSpan(0, additional(p, (uint)candidates.Length));
    }
}

internal sealed partial class SoulSession
{
    internal void AddOfficers(ReadOnlySpan<AdditionalOfficer> officers)
    {
        if (officers.IsEmpty) return;

        // 명부와 저장 자료는 모두 번호순이다. 기존 장수의 5바이트는 그대로 복사한다.
        var saved = state!.Profiles;
        int cursor = 3000;
        List<(AdditionalOfficer Officer, int Offset)>? missing = null;

        foreach (var officer in officers)
        {
            while (cursor < saved.Length && BinaryPrimitives.ReadUInt16LittleEndian(saved.AsSpan(cursor)) < officer.Id)
                cursor += 5;
            if (cursor == saved.Length || BinaryPrimitives.ReadUInt16LittleEndian(saved.AsSpan(cursor)) != officer.Id)
                (missing ??= []).Add((officer, cursor));
        }

        if (missing == null) return;

        var merged = new byte[saved.Length + 5 * missing.Count];
        int start = 0, dest = 0;

        foreach (var (officer, offset) in missing)
        {
            saved.AsSpan(start, offset - start).CopyTo(merged.AsSpan(dest));
            dest += offset - start;
            start = offset;
            var soul = officer.Initial();
            BinaryPrimitives.WriteUInt16LittleEndian(merged.AsSpan(dest), officer.Id);
            merged[dest + 2] = soul.Dream;
            merged[dest + 3] = unchecked((byte)soul.Good);
            merged[dest + 4] = soul.Secondary;
            dest += 5;
        }

        saved.AsSpan(start).CopyTo(merged.AsSpan(dest));
        var next = state with { Profiles = merged };
        storage!.Set(Key, next);
        bridge.Publish(merged);
        state = next;
    }
}
