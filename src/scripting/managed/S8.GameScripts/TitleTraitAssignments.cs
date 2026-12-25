using System.Buffers.Binary;
using S8.Scripting;

namespace S8.GameScripts;

internal static class TitleTraitAssignments
{
    internal static Dictionary<ushort,ushort[]> Read(string folder)
    {
        var result = new Dictionary<ushort,ushort[]>();
        bool found = false;

        foreach (var (file,first,count) in new[] {
            ("edit_history_personKR_pk.bin",1,1000), ("edit_legacy_personKR_pk.bin",2001,100) })
        {
            string path = Path.Combine(folder,file);
            if (!File.Exists(path)) continue;

            found = true;
            var data = File.ReadAllBytes(path);
            const int stride = 250;
            if (data.Length != count*stride) throw new InvalidDataException("타이틀 편집 파일 크기가 다릅니다.");

            for (int i=0; i<count; ++i)
            {
                var record = data.AsSpan(i*stride,stride);
                if (BinaryPrimitives.ReadUInt16LittleEndian(record[2..]) != 0x040C)
                    throw new InvalidDataException("한국어판 타이틀 편집 자료가 아닙니다.");

                ushort id = BinaryPrimitives.ReadUInt16LittleEndian(record);
                if (id == 0) continue;
                if (id != first+i) throw new InvalidDataException($"무장 번호 불일치 · {first+i}번");

                var slots = new ushort[3];
                for (int j=0;j<slots.Length;++j)
                {
                    slots[j] = BinaryPrimitives.ReadUInt16LittleEndian(record[(232+j*2)..]);
                    if (slots[j]>TraitCatalog.Count)
                        throw new InvalidDataException($"{id}번 무장의 기재 번호가 범위를 벗어났습니다.");
                }

                result.Add(id,slots);
            }
        }

        if (!found) throw new FileNotFoundException("한국어판 타이틀 무장 편집 기록이 없습니다.");

        return result;
    }
}
