using System.Buffers.Binary;
using S8.Scripting;

namespace S8.Titles;

internal static class TitleDissolve
{
    public const int FrameMilliseconds = 50;

    public static int[] Load(GameCanvas canvas, ReadOnlySpan<byte> image, int original, int transparent)
    {
        if (image.Length < 52 || !image[..8].SequenceEqual("GT1G0600"u8) ||
            BinaryPrimitives.ReadUInt32LittleEndian(image[16..]) != 1)
            return [];

        int table = BinaryPrimitives.ReadInt32LittleEndian(image[12..]);
        if (table is not (28 or 32) || BinaryPrimitives.ReadInt32LittleEndian(image[table..]) != 4)
            return [];

        int texture = table + 4;
        int payloadOffset = texture + 20;
        int width = 1 << (image[texture + 2] & 15);
        int height = 1 << (image[texture + 2] >> 4);
        int format = image[texture + 1];
        int stride = format == 1 ? 4 : 16;
        if (format is not (1 or 8) || image.Length - payloadOffset < (long)width * height * (format == 1 ? 4 : 1))
            return [];

        int[] frames = [original, original, original, original, original, original,
            original, original, original, original, transparent];
        byte[] faded = image.ToArray();

        for (int step = 1; step <= 5; step++)
        {
            int numerator = 6 - step;
            for (int offset = payloadOffset; offset <= faded.Length - stride; offset += stride)
            {
                if (format == 1)
                    faded[offset + 3] = (byte)((image[offset + 3] * numerator + 3) / 6);
                else
                    FadeBlock(image.Slice(offset, 8), faded.AsSpan(offset, 8), numerator);
            }

            frames[step + 4] = canvas.LoadAnimationFrame(faded);
        }

        return frames;
    }

    private static void FadeBlock(ReadOnlySpan<byte> source, Span<byte> destination, int numerator)
    {
        int high = source[0];
        int low = source[1];
        ulong indices = BinaryPrimitives.ReadUInt64LittleEndian(source) >> 16;
        int fadedHigh = (high * numerator + 3) / 6;
        int fadedLow = (low * numerator + 3) / 6;

        if (high > low && fadedHigh > fadedLow)
        {
            destination[0] = (byte)fadedHigh;
            destination[1] = (byte)fadedLow;
            return;
        }

        // Six-alpha blocks include an implicit 255. Re-encode it against the faded maximum.
        int maximum = (255 * numerator + 3) / 6;
        ulong encoded = (uint)maximum;

        for (int pixel = 0; pixel < 16; pixel++)
        {
            int index = (int)(indices & 7);
            int alpha = index switch
            {
                0 => high,
                1 => low,
                _ when high > low => ((8 - index) * high + (index - 1) * low) / 7,
                6 => 0,
                7 => 255,
                _ => ((6 - index) * high + (index - 1) * low) / 5
            };

            int level = (alpha * 7 + 127) / 255;
            int fadedIndex = level == 7 ? 0 : level == 0 ? 1 : 8 - level;
            encoded |= (ulong)fadedIndex << (16 + pixel * 3);
            indices >>= 3;
        }

        BinaryPrimitives.WriteUInt64LittleEndian(destination, encoded);
    }
}
