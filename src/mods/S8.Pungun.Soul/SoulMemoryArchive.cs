using System.IO.Compression;

namespace S8.Soul;

// 저장에 쓰는 번호이므로 기존 값은 바꾸지 않는다.
internal enum MemoryKind : byte
{
    Legacy = 0, Chronicle = 1, Tavern = 2, Choice = 3, Promise = 4, Promotion = 5,
    Demotion = 6, Fall = 7, Recovery = 8, Rescue = 9, Betrayal = 10,
    Visit = 11, Relief = 12, Revenge = 13, Succession = 14, Execution = 15, Release = 16, Grudge = 17,
    Resignation = 18
}

internal sealed record Experience(ushort Year, byte Month, ushort Officer, string Text,
    MemoryKind Kind, string Source, ushort Other = 0, string Outcome = "Completed", int Sequence = 0,
    sbyte HonorBand = 0);

internal sealed partial class SoulSession
{
    private readonly Dictionary<ushort, List<Experience>> byActor = [];
    private readonly Dictionary<ushort, List<Experience>> byParticipant = [];
    private int lastSequence;

    // 상대가 있는 사건은 양쪽에서 같은 사건을 찾는다. Officer가 행위자이고 Other가 상대다.
    internal IEnumerable<Experience> Recall(ushort officer, ushort? counterpart = null, MemoryKind? kind = null)
    {
        if (!byParticipant.TryGetValue(officer, out var list)) yield break;
        for (int i = list.Count - 1; i >= 0; i--)
        {
            var item = list[i];
            if (kind.HasValue && item.Kind != kind) continue;
            if (counterpart.HasValue && (item.Officer == officer ? item.Other : item.Officer) != counterpart) continue;

            yield return item;
        }
    }

    private bool IndexMemory(Experience item)
    {
        static void Add(Dictionary<ushort, List<Experience>> index, ushort id, Experience entry)
        {
            if (!index.TryGetValue(id, out var list)) index[id] = list = [];
            list.Add(entry);
        }

        Add(byActor, item.Officer, item);
        Add(byParticipant, item.Officer, item);
        if (item.Other != 0 && item.Other != item.Officer) Add(byParticipant, item.Other, item);
        lastSequence = item.Sequence;

        return RememberReaction(item);
    }

    // 한 장수의 사건만 묶는다. 앞 사건과의 순번 차이를 저장해 다른 장수와 섞인 순서도 복원한다.
    private static byte[] Pack(IEnumerable<Experience> items)
    {
        using var output = new MemoryStream();
        using (var writer = new BinaryWriter(new ZLibStream(output, CompressionLevel.Fastest, leaveOpen: true)))
        {
            writer.Write((byte)2);
            int previous = 0;

            foreach (var item in items)
            {
                writer.Write7BitEncodedInt(item.Sequence - previous);
                previous = item.Sequence;
                writer.Write(item.Year);
                writer.Write(item.Month);
                writer.Write((byte)item.Kind);
                writer.Write(item.Other);
                writer.Write(item.HonorBand);
                writer.Write(item.Source);
                writer.Write(item.Outcome);
                writer.Write(item.Text);
            }

            writer.Write7BitEncodedInt(0);
        }

        return output.ToArray();
    }

    private Dictionary<ushort, byte[]>? RestoreMemories(SoulSave saved)
    {
        if (saved.MemoryArchive is null)
        {
            if (saved.Memories is not { Length: > 0 }) return null;
            // 이전 판은 연월·장수·문장만 남겼다. 누계나 문장에서 상대와 선택 결과를 추측하지 않는다.
            foreach (var row in saved.Memories)
            {
                if (row is null || row.Officer is 0 or ushort.MaxValue || row.Month > 12 || row.Text is null)
                    throw new InvalidDataException("이전 기록서의 기억이 올바르지 않습니다.");
                IndexMemory(new(row.Year, row.Month, row.Officer, row.Text, MemoryKind.Legacy,
                    "Legacy", Outcome: "Unknown", Sequence: lastSequence + 1));
            }

            return byActor.ToDictionary(pair => pair.Key, pair => Pack(pair.Value));
        }

        List<Experience> all = [];
        foreach (var (actor, packed) in saved.MemoryArchive)
        {
            if (actor is 0 or ushort.MaxValue || packed is null)
                throw new InvalidDataException("장수별 기억 자료가 올바르지 않습니다.");

            using var reader = new BinaryReader(new ZLibStream(new MemoryStream(packed), CompressionMode.Decompress));
            var version = reader.ReadByte();
            if (version is not (1 or 2)) throw new InvalidDataException("지원하지 않는 기억 저장 형식입니다.");

            int sequence = 0;
            while (reader.Read7BitEncodedInt() is int delta && delta != 0)
            {
                var year = reader.ReadUInt16();
                var month = reader.ReadByte();
                var kind = (MemoryKind)reader.ReadByte();
                var other = reader.ReadUInt16();
                var band = version == 1 ? (sbyte)0 : reader.ReadSByte();
                if (delta < 0 || month > 12 || !Enum.IsDefined(kind) || other == ushort.MaxValue || band is < -1 or > 1)
                    throw new InvalidDataException("사건 기억의 저장값이 올바르지 않습니다.");

                sequence = checked(sequence + delta);
                var source = reader.ReadString();
                var outcome = reader.ReadString();
                all.Add(new(year, month, actor, reader.ReadString(), kind, source, other, outcome, sequence, band));
            }

            if (reader.BaseStream.ReadByte() != -1)
                throw new InvalidDataException("기억 자료에 불필요한 값이 남아 있습니다.");
        }

        foreach (var item in all.OrderBy(e => e.Sequence))
        {
            if (item.Sequence != lastSequence + 1) throw new InvalidDataException("사건 순번이 이어지지 않습니다.");
            IndexMemory(item);
        }

        return saved.MemoryArchive;
    }

    private SoulSave AppendMemories(SoulSave next, List<Experience> additions)
    {
        // 저장에 실패하면 기존 색인·압축 자료·순번이 모두 그대로 남아야 한다.
        var archive = new Dictionary<ushort, byte[]>(next.MemoryArchive ?? []);
        for (int i = 0; i < additions.Count; ++i)
        {
            var item = additions[i];
            // 은혜를 입거나 피해를 본 당사자의 사건 당시 의리만 보존한다.
            bool affected = item.Other != 0 && item.Other != item.Officer &&
                item.Kind is MemoryKind.Rescue or MemoryKind.Release or MemoryKind.Betrayal or MemoryKind.Grudge;

            additions[i] = item with
            {
                Sequence = checked(lastSequence + i + 1),
                HonorBand = affected ? (sbyte)CouncilSeat.HonorBand(Honor(item.Other)) : (sbyte)0
            };
        }

        foreach (var group in additions.GroupBy(e => e.Officer))
            archive[group.Key] =
            Pack(byActor.TryGetValue(group.Key, out var previous) ? previous.Concat(group) : group);
        var rows = additions.Where(e => e.Kind != MemoryKind.Grudge)
            .Select(e => new MemoryEntry(e.Year, e.Month, e.Officer, e.Text));

        return next with
        {
            MemoryArchive = archive,
            // 기록서 모듈은 이 목록만 읽는다. 전체 기억을 다시 풀 필요가 없다.
            Memories = [.. (next.Memories ?? []).Concat(rows).TakeLast(24)]
        };
    }
}
