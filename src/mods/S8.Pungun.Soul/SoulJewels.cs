using System.Buffers.Binary;
using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Soul;

[StructLayout(LayoutKind.Sequential)]
internal readonly record struct JewelStudent(ushort Id, ushort Merit);
internal readonly record struct JewelGrowth(ushort Merit, byte Points, uint Opened);

internal sealed unsafe partial class SoulBridge
{
    private readonly delegate* unmanaged<JewelStudent*, uint, int> jewelRoster;
    private readonly delegate* unmanaged<uint, ulong, void> jewelBonus;
    private readonly delegate* unmanaged<uint, byte*, uint, int> openJewels;
    private readonly JewelStudent[] students = new JewelStudent[5200];

    internal ReadOnlySpan<JewelStudent> JewelRoster()
    {
        fixed (JewelStudent* p = students)
            return students.AsSpan(0, jewelRoster(p, (uint)students.Length));
    }

    internal void SetJewelBonus(ushort id, ulong stats) => jewelBonus(id, stats);

    internal bool OpenJewels(ushort hero, ReadOnlySpan<byte> bits)
    {
        fixed (byte* p = bits) return openJewels(hero, p, (uint)bits.Length) != 0;
    }
}

internal readonly record struct StatJewel(ushort Raw, byte Stat, byte Amount)
{
    // jewel_definitions.json의 원작 개방 번호. 저장 비트 순서이므로 기존 항목은 재배열하지 않는다.
    internal static readonly StatJewel[] Nodes =
    [
        new(67, 5, 1), new(69, 5, 1), new(76, 5, 1), new(78, 5, 1),
        new(84, 5, 1), new(164, 3, 1), new(171, 3, 2), new(172, 3, 3),
        new(174, 3, 5), new(179, 5, 3), new(188, 1, 1), new(190, 1, 3),
        new(192, 1, 10), new(194, 1, 2), new(196, 5, 3), new(200, 3, 3),
        new(201, 5, 3), new(204, 4, 3), new(212, 1, 3), new(214, 1, 10),
        new(221, 1, 3), new(222, 1, 5), new(225, 5, 1), new(226, 5, 2),
        new(235, 5, 5), new(237, 5, 5), new(250, 2, 10), new(255, 3, 10)
    ];
    // 왕좌부터 은둔까지 꿈마다 우선하는 능력. 통솔 1, 무력 2, 지력 3, 정치 4, 매력 5.
    private static ReadOnlySpan<byte> Specialty => [4,5,3,1,1,4,1,4,3,2,3];
    internal const uint All = (1u << 28) - 1;

    internal static JewelGrowth Advance(ushort id, Profile profile, JewelGrowth previous, ushort merit, bool known)
    {
        int points = previous.Points + 1 + (known && merit > previous.Merit ? 1 : 0);
        int best = -1, price = int.MaxValue;

        for (int n = 0; n < Nodes.Length; n++)
        {
            int index = (id + n) % Nodes.Length;
            if ((previous.Opened & (1u << index)) != 0) continue;

            var jewel = Nodes[index];
            int priority = jewel.Amount * 6 - (jewel.Stat == Specialty[profile.Dream] ? 15 :
                jewel.Stat == Specialty[profile.Secondary] ? 7 : 0);
            if (priority < price) (best, price) = (index, priority);
        }

        int cost = Nodes[best].Amount * 6;
        return points < cost ? new(merit, (byte)points, previous.Opened)
            : new(merit, (byte)(points - cost), previous.Opened | (1u << best));
    }

    internal static ulong Bonuses(uint opened)
    {
        ulong total = 0;
        for (int i = 0; i < Nodes.Length; i++)
            if ((opened & (1u << i)) != 0)
                total += (ulong)Nodes[i].Amount << (8 * (Nodes[i].Stat - 1));
        return total;
    }
}

internal sealed partial class SoulSession
{
    internal const string JewelKey = "s8.pungun-soul.jewels.v1";
    private Dictionary<ushort,JewelGrowth> jewels = [];
    private int jewelMonth;
    private bool pendingJewels;

    internal delegate bool JewelOpener(ushort hero, ReadOnlySpan<byte> bits);
    internal JewelOpener OpenEarned { get; init; } = bridge.OpenJewels;

    internal void RestoreJewels(byte[]? bytes)
    {
        if (bytes == null) return;

        int month = bytes.Length >= 4 ? BinaryPrimitives.ReadInt32LittleEndian(bytes) : 0;
        if (month <= 0 || (bytes.Length - 4) % 9 != 0)
            throw new InvalidDataException("보주 성장 기록 형식이 올바르지 않습니다.");

        var loaded = new Dictionary<ushort,JewelGrowth>();
        for (int pos = 4; pos < bytes.Length; pos += 9)
        {
            var row = bytes.AsSpan(pos, 9);
            ushort id = BinaryPrimitives.ReadUInt16LittleEndian(row);
            var value = new JewelGrowth(BinaryPrimitives.ReadUInt16LittleEndian(row[2..]), row[4],
                BinaryPrimitives.ReadUInt32LittleEndian(row[5..]));
            if (id is 0 or > 5200 || value.Points >= 60 || value.Opened > StatJewel.All || !loaded.TryAdd(id, value))
                throw new InvalidDataException("장수별 보주 성장 기록이 올바르지 않습니다.");
        }

        jewels = loaded;
        jewelMonth = month;
        foreach (var (id, growth) in jewels)
            if (growth.Opened != 0) bridge.SetJewelBonus(id, StatJewel.Bonuses(growth.Opened));
    }

    internal void GrowJewels(int month, ReadOnlySpan<JewelStudent> active)
    {
        if (month <= jewelMonth || active.IsEmpty) return;

        var next = new Dictionary<ushort,JewelGrowth>(jewels);
        foreach (var student in active)
        {
            ushort id = student.Id;
            bool known = jewels.TryGetValue(id, out var previous);
            if (id == marchHero || previous.Opened == StatJewel.All || bridge.Get(id) is not { } soul) continue;

            next[id] = StatJewel.Advance(id, soul, previous, student.Merit, known);
        }

        var bytes = new byte[4 + next.Count * 9];
        BinaryPrimitives.WriteInt32LittleEndian(bytes, month);
        int pos = 4;

        foreach (var (id, value) in next)
        {
            var row = bytes.AsSpan(pos, 9);
            BinaryPrimitives.WriteUInt16LittleEndian(row, id);
            BinaryPrimitives.WriteUInt16LittleEndian(row[2..], value.Merit);
            row[4] = value.Points;
            BinaryPrimitives.WriteUInt32LittleEndian(row[5..], value.Opened);
            pos += 9;
        }

        storage!.Set(JewelKey, bytes);
        foreach (var (id, value) in next)
            if (value.Opened != jewels.GetValueOrDefault(id).Opened)
                bridge.SetJewelBonus(id, StatJewel.Bonuses(value.Opened));
        jewels = next;
        jewelMonth = month;
    }

    internal void RetryJewels()
    {
        if (!pendingJewels) return;

        Span<byte> bits = stackalloc byte[34];
        bits.Clear();
        uint earned = jewels[marchHero].Opened;

        for (int i = 0; i < StatJewel.Nodes.Length; i++)
        {
            if ((earned & (1u << i)) == 0) continue;
            int raw = StatJewel.Nodes[i].Raw;
            bits[raw >> 3] |= (byte)(1 << (raw & 7));
        }

        pendingJewels = !OpenEarned(marchHero, bits);
    }
}
