using System.Buffers.Binary;
using System.IO.Compression;
using System.Text.Json;
using S8.Scripting;

namespace S8.Soul;

internal static class FactionArt
{
    // 상관도 꾸러미의 첫 장만 단일 그림으로 등록한다. 나머지 아홉 장은 사용하지 않는다.
    internal static byte[] FirstPage(byte[] pack)
    {
        int Read(int offset) => BinaryPrimitives.ReadInt32LittleEndian(pack.AsSpan(offset));
        if (pack.Length < 76 || !pack.AsSpan(0, 8).SequenceEqual("GT1G0600"u8) ||
            Read(12) != 68 || Read(16) != 10 || Read(68) != 40 ||
            Read(72) != 40 + 20 + 4096 * 4096 || pack.Length < 68 + Read(72))
            throw new InvalidDataException("상관도 그림 꾸러미 형식이 다릅니다.");

        var page = new byte[36 + Read(72) - Read(68)];
        pack.AsSpan(0,32).CopyTo(page);
        BinaryPrimitives.WriteInt32LittleEndian(page.AsSpan(8), page.Length);
        BinaryPrimitives.WriteInt32LittleEndian(page.AsSpan(12), 32);
        BinaryPrimitives.WriteInt32LittleEndian(page.AsSpan(16), 1);
        BinaryPrimitives.WriteInt32LittleEndian(page.AsSpan(32), 4);
        pack.AsSpan(108, page.Length - 36).CopyTo(page.AsSpan(36));

        return page;
    }

    internal static Dictionary<string,int> Load(GameCanvas view, string directory)
    {
        var assembly = typeof(FactionArt).Assembly;
        using var gzip =
            new GZipStream(assembly.GetManifestResourceStream("chart.g1t.gz")!, CompressionMode.Decompress);
        byte[] data = new byte[56 + 2048 * 2048 * 4];
        gzip.ReadExactly(data);

        int custom = view.LoadImage(data);
        using var json = assembly.GetManifestResourceStream("regions.json")!;
        var regions = JsonSerializer.Deserialize<Dictionary<string,int[]>>(json)!;
        regions.Remove("assign");
        regions.Remove("assign-disabled");

        var art = regions.ToDictionary(pair => pair.Key, pair => {
            var r = pair.Value;
            return view.LoadImageRegion(custom,2048,2048,r[0],r[1],r[2],r[3]);
        });
        int chart = view.LoadImage(FirstPage(UiArchive.ReadTexture(directory, 0x5c9b6f4eu)));
        int Part(int x,int y,int w,int h) => view.LoadImageRegion(chart,4096,4096,x,y,w,h);
        art["navy"] = Part(1138,3470,1136,96);
        art["red"] = Part(0,3498,1136,96);
        art["gold"] = Part(1522,3372,1136,96);
        art["blueFrame"] = Part(920,1768,172,172);
        art["redFrame"] = Part(572,1934,172,172);
        art["frame"] = Part(572,1760,172,172);
        art["face"] = Part(916,1942,168,168);

        // 원작 장수 초상 texture_chara_center_2198
        int vacant = view.LoadImage(UiArchive.ReadTexture(directory, 0x29d929dbu));
        art["vacant"] = view.LoadImageRegion(vacant,512,512,34,24,416,416);
        art["leader"] = Part(3682,1298,296,412);
        art["border"] = Part(3682,868,312,428);
        art["shadow"] = Part(4048,110,24,96);
        art["caption"] = Part(0,2050,292,92);

        // 한국어판 상관도 170_prt_relationship_0~2. 바깥 여백까지 원본 크기로 유지한다.
        int marks=view.LoadImage(UiArchive.ReadTexture(directory,0xd57aba90u));
        art["보통"]=view.LoadImageRegion(marks,2048,2048,1740,0,72,36);
        art["만족"]=view.LoadImageRegion(marks,2048,2048,1814,0,72,36);
        art["불만"]=view.LoadImageRegion(marks,2048,2048,1888,0,72,36);

        return art;
    }
}
