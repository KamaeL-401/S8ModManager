using System.Buffers.Binary;
using System.Globalization;
using System.IO.Compression;
using S8.Scripting;

namespace S8.Titles;

internal static class TitlePortrait
{
    public static byte[] Read(string gameDirectory, ushort face)
    {
        const int customFaceStart = 7000;
        if (face >= customFaceStart)
        {
            int slot = face - customFaceStart;
            string path = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
                "KoeiTecmo", "SAN8R", "ADD_FACE", "EDIT_KAO_L", $"EDIT_KAO_L_{slot}.bin.zp");
            if (File.Exists(path))
                return ReadCustomFace(File.ReadAllBytes(path));
        }

        string directory = Path.Combine(gameDirectory, "0002");
        uint hash = 0;
        foreach (var (file, name) in new[]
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

    private static byte[] ReadCustomFace(byte[] packed)
    {
        const int payloadOffset = 2048;
        const int alignment = 128;
        const int minimumTextureLength = 56;
        if (packed.Length < payloadOffset || !packed.AsSpan(0, 4).SequenceEqual("zp1\0"u8))
            return [];

        uint size = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(4));
        uint blocks = BinaryPrimitives.ReadUInt32LittleEndian(packed.AsSpan(12));
        if (size < minimumTextureLength || size > 16 * 1024 * 1024 ||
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

        ReadOnlySpan<byte> texture = decoded.GetBuffer().AsSpan(0, (int)decoded.Length);
        if (texture.Length != size || !texture[..8].SequenceEqual("GT1G0600"u8))
            return [];

        uint textureLength = BinaryPrimitives.ReadUInt32LittleEndian(texture[8..]);
        return textureLength >= minimumTextureLength && textureLength <= texture.Length
            ? texture[..(int)textureLength].ToArray()
            : [];
    }
}
