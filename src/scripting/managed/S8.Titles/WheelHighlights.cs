using System.Buffers.Binary;
using System.Globalization;
using System.IO.Compression;
using System.Numerics;
using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Titles;

internal sealed class WheelHighlights(GameCanvas canvas, TitleTextures textures, string directory, string maskPath,
    int frameCount, int titleCount) : IDisposable
{
    private const int Width = 1024;
    private const int Height = 512;
    private const int SourceWidth = 2 * Width;
    private const int SourceHeight = 2 * Height;
    private const int HeaderSize = 56;

    private readonly record struct CellBounds(ushort Left, ushort Top, ushort Right, ushort Bottom);

    private readonly int[] acquiredFrames = new int[frameCount];
    private readonly int[] equippedFrames = new int[frameCount];
    private readonly byte[] mask = new byte[SourceWidth * SourceHeight];
    private ZipArchive? maskArchive;
    private byte[]? textureData;
    private CellBounds[] bounds = [];

    private (int Left, int Top, int Right, int Bottom) dirty;
    private int maskFrame = -1;
    private ulong acquired;
    private int equipped;

    public void SetTitles(ulong owned, int active)
    {
        if (acquired != owned)
            Array.Clear(acquiredFrames);
        if (equipped != active)
            Array.Clear(equippedFrames);
        acquired = owned;
        equipped = active;
    }

    public bool HasAcquired => acquired != 0;
    public bool HasEquipped => equipped != 0;

    public void Dispose() => maskArchive?.Dispose();

    public int Image(int frame, bool pulse)
    {
        var frames = pulse ? equippedFrames : acquiredFrames;
        if (frames[frame] != 0)
            return frames[frame] - 1;

        if (maskFrame != frame)
        {
            var archive = maskArchive ??= ZipFile.OpenRead(maskPath);
            if (textureData is null)
            {
                using var metadataStream = archive.GetEntry("header")!.Open();
                Span<byte> metadata = stackalloc byte[12];
                metadataStream.ReadExactly(metadata);
                if (!metadata[..4].SequenceEqual("S8WC"u8) ||
                    BinaryPrimitives.ReadUInt16LittleEndian(metadata[4..]) != SourceWidth ||
                    BinaryPrimitives.ReadUInt16LittleEndian(metadata[6..]) != SourceHeight ||
                    BinaryPrimitives.ReadUInt16LittleEndian(metadata[8..]) != frameCount ||
                    BinaryPrimitives.ReadUInt16LittleEndian(metadata[10..]) != titleCount)
                    throw new InvalidDataException("위명 원판의 칸 정보가 일치하지 않습니다.");

                var cellBounds = new CellBounds[frameCount * titleCount];
                using var boundsStream = archive.GetEntry("bounds")!.Open();
                Span<byte> rectangle = stackalloc byte[8];

                for (int i = 0; i < cellBounds.Length; i++)
                {
                    boundsStream.ReadExactly(rectangle);
                    var box = new CellBounds(BinaryPrimitives.ReadUInt16LittleEndian(rectangle),
                        BinaryPrimitives.ReadUInt16LittleEndian(rectangle[2..]),
                        BinaryPrimitives.ReadUInt16LittleEndian(rectangle[4..]),
                        BinaryPrimitives.ReadUInt16LittleEndian(rectangle[6..]));
                    if (box.Left < 1 || box.Top < 1 || box.Right > Width - 1 || box.Bottom > Height - 1 ||
                        box.Left >= box.Right || box.Top >= box.Bottom)
                        throw new InvalidDataException("위명 원판의 강조 영역이 올바르지 않습니다.");

                    cellBounds[i] = box;
                }

                var data = new byte[HeaderSize + Width * Height * sizeof(uint)];
                textures.Read(Path.Combine(directory, "lineage-path-hidden.g1t"))
                    .AsSpan(0, HeaderSize).CopyTo(data);
                data[38] = 0x9a;
                BinaryPrimitives.WriteInt32LittleEndian(data.AsSpan(8), data.Length);
                bounds = cellBounds;
                textureData = data;
            }

            using var entry = archive.GetEntry(frame.ToString(CultureInfo.InvariantCulture))!.Open();
            entry.ReadExactly(mask);
            maskFrame = frame;
        }

        var colors = MemoryMarshal.Cast<byte, uint>(textureData.AsSpan(HeaderSize));
        for (int y = dirty.Top; y < dirty.Bottom; y++)
            colors.Slice(y * Width + dirty.Left, dirty.Right - dirty.Left).Clear();
        ulong shown = pulse ? 1UL << equipped : acquired;
        int left = Width, top = Height, right = 0, bottom = 0;

        for (ulong cells = shown; cells != 0; cells &= cells - 1)
        {
            var box = bounds[frame * titleCount + BitOperations.TrailingZeroCount(cells) - 1];
            left = Math.Min(left, box.Left);
            top = Math.Min(top, box.Top);
            right = Math.Max(right, box.Right);
            bottom = Math.Max(bottom, box.Bottom);
        }

        uint fill = pulse ? 0x796f40a6u : 0x68ffd568u;
        uint outline = pulse ? 0xeeddb3ffu : 0xc9ffe58au;

        for (int y = top; y < bottom; y++)
        for (int x = left; x < right; x++)
        {
            int index = 2 * (y * SourceWidth + x);
            uint alpha = 0, red = 0, green = 0, blue = 0;

            for (int sampleY = 0; sampleY < 2; sampleY++)
            for (int sampleX = 0; sampleX < 2; sampleX++)
            {
                int sample = index + sampleY * SourceWidth + sampleX;
                byte cell = mask[sample];
                if (cell == 0 || (shown & (1UL << cell)) == 0)
                    continue;

                bool border = mask[sample - 2] != cell || mask[sample + 2] != cell ||
                    mask[sample - 2 * SourceWidth] != cell || mask[sample + 2 * SourceWidth] != cell;
                uint color = border ? outline : fill;
                uint opacity = color >> 24;
                alpha += opacity;
                red += ((color >> 16) & 255) * opacity;
                green += ((color >> 8) & 255) * opacity;
                blue += (color & 255) * opacity;
            }

            if (alpha != 0)
                colors[y * Width + x] = ((alpha + 2) / 4 << 24) | (red / alpha << 16) |
                    (green / alpha << 8) | blue / alpha;
        }

        dirty = (left, top, right, bottom);
        int image = canvas.LoadAnimationFrame(textureData);
        frames[frame] = image + 1;

        return image;
    }
}
