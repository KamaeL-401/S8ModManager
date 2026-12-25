using System.Buffers.Binary;
using System.Globalization;
using System.IO.Compression;
using S8.Scripting;

namespace S8.Titles;

internal static class TitlePortrait
{
    public static byte[] Read(string gameDirectory, ushort face, bool small = false)
    {
        const int customFaceStart = 7000;
        if (face >= customFaceStart)
        {
            string custom = small ? "EDIT_KAO_S" : "EDIT_KAO_L";
            int slot = face - customFaceStart;
            string path = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
                "KoeiTecmo", "SAN8R", "ADD_FACE", custom, $"{custom}_{slot}.bin.zp");
            if (File.Exists(path))
                return ReadCustomFace(File.ReadAllBytes(path));
        }

        string directory = Path.Combine(gameDirectory, "0002");
        uint hash = 0;

        foreach (var (file, name) in small ?
        [
            ("CharaCenter_PK", "texture_chara_center_pk"),
            ("CharaCenterTexture", "texture_chara_center"),
        ] : new[]
        {
            ("CharaUniqueOtomo_PK", "texture_chara_unique_otomo_pk"),
            ("CharaUniqueOtomoTexture", "texture_chara_unique_otomo"),
        })
        {
            string metadata = Path.Combine(directory, file + ".fdata.info");
            if (!File.Exists(metadata))
                continue;

            string textureName = $"{name}_{face:D4}］";
            foreach (string line in File.ReadLines(metadata))
            {
                string[] fields = line.Split(',', 4);
                if (fields.Length == 4 && fields[2].StartsWith("R_G1T", StringComparison.Ordinal) &&
                    fields[2].EndsWith(textureName, StringComparison.Ordinal) &&
                    uint.TryParse(fields[1], NumberStyles.HexNumber, CultureInfo.InvariantCulture, out hash))
                    break;
            }

            if (hash != 0)
                break;
        }

        if (hash == 0)
            return [];

        return UiArchive.ReadTexture(gameDirectory, hash);
    }

    public const int PixelStart = 56;

    /// 얼굴 그림(512x512, BC1·BC3)을 어두운 바탕 위의 둥근 그림(256x256)으로 바꾼다.
    public static byte[] Round(byte[] face)
    {
        const int source = 512, size = 256, cropX = 34, cropY = 24, crop = 416;
        ReadOnlySpan<byte> backdrop = [34, 38, 20]; // 파랑·초록·빨강
        int entry = BinaryPrimitives.ReadInt32LittleEndian(face.AsSpan(12)) + 4;
        bool hasAlpha = face[entry + 1] == 0x5b;
        if (!hasAlpha && face[entry + 1] != 0x06 || face[entry + 2] != 0x99)
            return face;

        int start = entry + 20, block = hasAlpha ? 16 : 8;

        byte[] result = new byte[PixelStart + size * size * 4];
        // 압축 없는 256x256 그림 묶음의 머리
        Convert.FromHexString(
            "47543147303630303800040020000000010000000a00000000000000000000000400000010018800111021100c0000000000000000000001").CopyTo(result, 0);
        BinaryPrimitives.WriteInt32LittleEndian(result.AsSpan(8), result.Length);
        Span<int> texel = stackalloc int[4];
        Span<int> sum = stackalloc int[3];

        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++)
            {
                float dx = x - 127.5f, dy = y - 127.5f;
                if (dx * dx + dy * dy > 127.5f * 127.5f) continue;

                sum.Clear();
                for (int i = 0; i < 4; i++)
                {
                    int sx = cropX + x * crop / size + (i & 1), sy = cropY + y * crop / size + (i >> 1);
                    ReadTexel(face.AsSpan(start + (sy / 4 * (source / 4) + sx / 4) * block, block),
                        (sy & 3) * 4 + (sx & 3), texel);
                    for (int c = 0; c < 3; c++) sum[c] += texel[c] * texel[3] + backdrop[c] * (255 - texel[3]);
                }

                int at = PixelStart + (y * size + x) * 4;
                for (int c = 0; c < 3; c++) result[at + c] = (byte)(sum[c] / (4 * 255));
                result[at + 3] = 255;
            }

        return result;
    }

    // 압축 조각(BC1 8바이트, BC3 16바이트)의 한 점을 파랑·초록·빨강·불투명으로 읽는다.
    private static void ReadTexel(ReadOnlySpan<byte> block, int index, Span<int> texel)
    {
        bool hasAlpha = block.Length == 16;
        var colors = block[^8..];
        int first = BinaryPrimitives.ReadUInt16LittleEndian(colors),
            second = BinaryPrimitives.ReadUInt16LittleEndian(colors[2..]);
        int code = colors[4 + index / 4] >> (index % 4 * 2) & 3;
        bool four = hasAlpha || first > second;

        var (a, b, scale) =
            code switch { 0 => (1, 0, 1), 1 => (0, 1, 1), 2 => four ? (2, 1, 3) : (1, 1, 2),
                _ => four ? (1, 2, 3) : (0, 0, 1) };

        texel[0] = ((first & 31) * a + (second & 31) * b) * 255 / (31 * scale);
        texel[1] = ((first >> 5 & 63) * a + (second >> 5 & 63) * b) * 255 / (63 * scale);
        texel[2] = ((first >> 11) * a + (second >> 11) * b) * 255 / (31 * scale);
        texel[3] = four || code != 3 ? 255 : 0;
        if (!hasAlpha) return;

        int high = block[0], low = block[1];
        int step = (int)(BinaryPrimitives.ReadUInt64LittleEndian(block) >> (16 + 3 * index) & 7);

        texel[3] = step switch
        {
            0 => high,
            1 => low,
            _ when high > low => ((8 - step) * high + (step - 1) * low) / 7,
            6 => 0,
            7 => 255,
            _ => ((6 - step) * high + (step - 1) * low) / 5,
        };
    }

    private static byte[] ReadCustomFace(byte[] packed)
    {
        ReadOnlySpan<byte> texture = PackedGameData.Unpack(packed);
        const int minimumTextureLength = 56;
        if (texture.Length < minimumTextureLength || !texture[..8].SequenceEqual("GT1G0600"u8))
            return [];

        uint textureLength = BinaryPrimitives.ReadUInt32LittleEndian(texture[8..]);
        return textureLength >= minimumTextureLength && textureLength <= texture.Length
            ? texture[..(int)textureLength].ToArray()
            : [];
    }
}

internal static class PackedGameData
{
    internal static byte[] Unpack(byte[] packed)
    {
        const int payloadOffset = 2048;
        const int alignment = 128;
        if (packed.Length < payloadOffset || !packed.AsSpan(0, 4).SequenceEqual("zp1\0"u8))
            return [];

        uint size = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(4));
        uint blocks = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(12));
        if (size == 0 || size > 16 * 1024 * 1024 ||
            blocks == 0 || blocks > (payloadOffset - 16) / sizeof(uint))
            return [];

        using var decoded = new MemoryStream((int)size);
        int offset = payloadOffset;

        for (int block = 0; block < blocks; block++)
        {
            uint length = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(16 + block * sizeof(uint)));
            if (length < sizeof(uint) || length > packed.Length - offset)
                return [];

            uint compressedLength = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(offset));
            if (compressedLength != length - sizeof(uint))
                return [];

            using var input = new MemoryStream(packed, offset + sizeof(uint), (int)compressedLength, writable: false);
            using var inflater = new ZLibStream(input, CompressionMode.Decompress);
            inflater.CopyTo(decoded);
            if (decoded.Length > size)
                return [];

            offset += ((int)length + alignment - 1) & -alignment;
        }

        return decoded.Length == size ? decoded.GetBuffer() : [];
    }
}
