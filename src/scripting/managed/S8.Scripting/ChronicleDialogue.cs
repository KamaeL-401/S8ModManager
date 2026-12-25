using System.Buffers.Binary;

namespace S8.Scripting;

public readonly record struct ChronicleActor(ushort Id, ushort Flag);
public readonly record struct ChronicleCommand(ushort Kind, ushort Argument);

/// <summary>One Korean PK XL dialogue row. Message is an XL message number, not a GameMsg key.</summary>
public sealed record ChronicleDialogueRow(ushort Place, ChronicleActor Left, ChronicleActor Center,
    ChronicleActor Right, ushort SpeakingSide, ushort Speaker, ushort Message, ushort Face,
    ChronicleCommand[] Commands, ushort[] Inserts, ChronicleCommand[] ExtraCommands, uint Tail);

/// <summary>Read and author the game's native XL dialogue resource, including non-speaking control rows.</summary>
public static class ChronicleDialogue
{
    private const int Header = 60, Stride = 78;

    private static byte[] HeaderFor(int rows)
    {
        int length = checked(Header + rows * Stride);
        var h = new byte[Header];
        "XL\x13\0"u8.CopyTo(h);
        BinaryPrimitives.WriteUInt16LittleEndian(h.AsSpan(4), rows == 0 ? (ushort)0 : checked((ushort)length));
        BinaryPrimitives.WriteUInt16LittleEndian(h.AsSpan(6), 38);
        BinaryPrimitives.WriteUInt16LittleEndian(h.AsSpan(8), checked((ushort)rows));
        BinaryPrimitives.WriteUInt16LittleEndian(h.AsSpan(10), Stride);
        h[16] = Header;
        h.AsSpan(20, 37).Fill(2);
        h[57] = 4;
        h[58] = h[59] = 255;

        return h;
    }

    public static ChronicleDialogueRow[] Read(ReadOnlySpan<byte> resource)
    {
        if (resource.Length < Header) throw new InvalidDataException("Missing XL header.");

        int count = BinaryPrimitives.ReadUInt16LittleEndian(resource[8..]);
        if (resource.Length != Header + count * Stride || resource.Length > ushort.MaxValue ||
            !resource[..Header].SequenceEqual(HeaderFor(count)))
            throw new InvalidDataException("Unsupported XL layout.");

        var result = new ChronicleDialogueRow[count];
        for (int i = 0; i < count; ++i)
        {
            var row = resource.Slice(Header + i * Stride, Stride);
            var w = new ushort[37];
            for (int j = 0; j < w.Length; ++j)
                w[j] = BinaryPrimitives.ReadUInt16LittleEndian(row[(2 * j)..]);
            ChronicleCommand[] Commands(int start, int n) =>
                Enumerable.Range(0, n).Select(k => new ChronicleCommand(w[start + k*2], w[start + k*2 + 1])).ToArray();
            result[i] = new(w[0], new(w[1],w[2]), new(w[3],w[4]), new(w[5],w[6]), w[7], w[8], w[9], w[10],
                Commands(11,5), w[21..25], Commands(25,6), BinaryPrimitives.ReadUInt32LittleEndian(row[74..]));
        }

        return result;
    }

    public static byte[] Write(IReadOnlyList<ChronicleDialogueRow> rows)
    {
        ArgumentNullException.ThrowIfNull(rows);
        var header = HeaderFor(rows.Count);
        using var stream = new MemoryStream(Header + rows.Count * Stride);
        using var writer = new BinaryWriter(stream);
        writer.Write(header);

        foreach (var row in rows)
        {
            if (row.Commands.Length != 5 || row.Inserts.Length != 4 || row.ExtraCommands.Length != 6)
                throw new ArgumentException("XL rows require five commands, four inserts and six extra command pairs.",
                    nameof(rows));

            writer.Write(row.Place);
            foreach (var actor in new[] {row.Left, row.Center, row.Right})
            {
                writer.Write(actor.Id);
                writer.Write(actor.Flag);
            }

            writer.Write(row.SpeakingSide);
            writer.Write(row.Speaker);
            writer.Write(row.Message);
            writer.Write(row.Face);

            void Put(ChronicleCommand cmd)
            {
                writer.Write(cmd.Kind);
                writer.Write(cmd.Argument);
            }

            foreach (var cmd in row.Commands) Put(cmd);
            foreach (var insert in row.Inserts) writer.Write(insert);
            foreach (var cmd in row.ExtraCommands) Put(cmd);
            writer.Write(row.Tail);
        }

        return stream.ToArray();
    }
}

public sealed class SceneActor
{
    private SceneActor(ushort id) => Id = id;
    internal ushort Id { get; }
    public EventTalkLine Center(string text) => EventTalkLine.Center(Id, text);

    public static SceneActor Empty { get; } = new(0);
    public static SceneActor Protagonist { get; } = new(EventTalk.Protagonist);
    public static SceneActor CivilOfficer { get; } = new(5014);
    public static SceneActor Soldier { get; } = new(5017);
    public static SceneActor SimaHui { get; } = new(5005);

    public static SceneActor FromOfficer(OfficerComponent officer) => new(officer.Id);
}
