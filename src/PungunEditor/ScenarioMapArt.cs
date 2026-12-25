using System.Drawing.Imaging;
using System.Runtime.InteropServices;

namespace Wind;

// 게임 전국도 그림. 도시마다 영역 그림이 따로 있어 세력 색을 입히고, 누른 자리의 도시도 이 그림으로 찾는다.
sealed class ScenarioMapArt : IDisposable
{
    internal const int Width=1920,Height=1080;
    const string Prefix="910_prt_map_",Base=Prefix+"base_m",Roads=Prefix+"base_m_road",Edge=Prefix+"egde";
    static readonly Point roadAt=new(263,25),edgeAt=new(103,5);

    // 원작 도시 51곳의 영역 왼쪽 위와 도시 표식 자리(1920x1080 기준). 게임의 배치 자료와 같은 값이다.
    static readonly (int X,int Y,int MarkX,int MarkY)[] stock=[
        (1383,3,1530,58),(1230,32,1299,102),(1093,66,1138,104),(1048,92,1144,172),(1013,174,1078,213),
        (1161,143,1255,176),
        (1274,168,1371,239),(1189,183,1248,245),(935,88,1008,144),(908,187,977,229),(1262,239,1356,346),
        (1185,266,1254,333),
        (1064,216,1164,265),(1015,267,1080,302),(971,314,1044,369),(1088,325,1168,387),(975,373,1099,447),
        (893,261,956,313),
        (812,261,862,325),(619,272,714,326),(447,252,540,292),(340,105,449,162),(1332,344,1411,443),(381,153,449,232),
        (550,333,664,431),(519,325,567,369),(360,505,446,602),(620,490,730,578),(448,394,528,506),(443,472,614,612),
        (105,605,275,734),(775,347,957,391),(901,411,942,454),(849,430,918,519),(957,470,1052,539),(700,365,778,475),
        (821,514,903,597),(944,611,1041,699),(728,694,856,796),(734,581,873,672),(889,740,1028,814),(1146,371,1236,456),
        (1149,478,1236,545),(1257,457,1348,503),(1293,474,1490,520),(1242,549,1458,592),(1031,564,1142,628),
        (1153,540,1249,677),
        (381,614,572,747),(260,729,404,837),(413,778,772,932),
    ];
    // 게임 실행 파일의 세력 색 표. 색 번호는 fixdata 세력 표에 있다.
    const string palette=
        "FFFFFF2828E8387800C90636E4BC1AD6789A5A5A5A36363672B8C0F76D2077511620007080D974CBB6D75B1646812231CCE3ABC4437A7086D012495C29928C5A2C00423A809C9C9C7A6536005B9DAD556EE27070"+
        "E68B19D0B059900E5F77009486461E007150F69964B73F51DCDE909AC045866BB70383C57FA5CBEDD3AADCD3078EB38245581700A53C00A5C3CDCCCBE3A3A3BE8EAEAB46A746C44A805B5B994C4CFF00009A0000"+
        "FFAF998C5546FF7752B53A17FF4000992600B48C758C6E5DB27049E05300E4AA629D5D0DFFEBC58C7D5F604D00FFF975AAA651949400F2FFB291996ACEFF6273993D80FF00BAFCA428A20000FF00AFFFCC648C72"+
        "6BFFA14EAF71B9FFEB6E9A8D70FFD5489E8500FFB403AA7980FFFF007777003737406A6F00E5FF80DFFF3BCDFF00AAFF607D9998BAFF52658C3276FF002D88B0A6FF8373FFB994FFAA00FF674A5DFF46C7FFB5E6"+
        "8F6581FF85A8FF5C76";
    internal static Color ColorOf(int number)=>
        number>=0 && number*6+6<=palette.Length
        ?Color.FromArgb(255,Color.FromArgb(Convert.ToInt32(palette.Substring(number*6,6),16))):Color.White;

    readonly int[] ground=new int[Width*Height];
    readonly byte[] city=new byte[Width*Height],shade=new byte[Width*Height],cover=new byte[Width*Height];
    readonly Bitmap lines=new(Width,Height,PixelFormat.Format32bppArgb);
    internal Point[] Markers {get;}

    // 풍운이 있으면 나눈 영역과 더한 길을 함께 쓴다.
    internal ScenarioMapArt(string game,int cities)
    {
        var parts=new SceneAssets(game)
            .LoadMap(name=>name is Base or Roads or Edge
                || name.Length==Prefix.Length+2 && name.StartsWith(Prefix,StringComparison.Ordinal));
        try{
            Require(parts.ContainsKey(Base) && stock.Index().All(s=>parts.ContainsKey($"{Prefix}{s.Index+1:D2}")),
                "게임의 전국도 그림을 찾지 못했습니다.");
            Read(parts[Base],new(0,0,Width,Height)).CopyTo(ground,0);
            Markers=new Point[cities+1];
            string folder=Path.Combine(game,"scripts/mods/s8.pungun/map");
            var changed=cities>stock.Length?Changed(folder):[];

            for(int id=1;id<=cities;id++)
            {
                if(changed.TryGetValue(id,out var own))
                {
                    using var image=SceneAssets.MapFile(Path.Combine(folder,$"area{id}.g1t"),own.Frame.Size);
                    Cut(id,image,own.Frame.Location);
                    Markers[id]=own.Marker;
                }
                else
                {
                    var at=stock[id-1];
                    Cut(id,parts[$"{Prefix}{id:D2}"],new(at.X,at.Y));
                    Markers[id]=new(at.MarkX,at.MarkY);
                }
            }

            using var g=Graphics.FromImage(lines);
            // 풍운의 길 그림에는 더하거나 고친 길만 있어 원작의 길을 먼저 깐다.
            g.DrawImage(parts[Roads],new Rectangle(roadAt,parts[Roads].Size));
            if(changed.Count==0)
            {
                g.DrawImage(parts[Edge],new Rectangle(edgeAt,parts[Edge].Size));
                return;
            }

            using var places=JsonDocument.Parse(File.ReadAllBytes(Path.Combine(folder,"place.json")));
            foreach(string name in new[]{"road66","road67","edge"})
            {
                var frame=Area(places.RootElement.GetProperty(name));
                using var image=SceneAssets.MapFile(Path.Combine(folder,name+".g1t"),frame.Size);
                g.DrawImage(image,frame,new Rectangle(Point.Empty,frame.Size),GraphicsUnit.Pixel);
            }
        }finally{foreach(var part in parts.Values)part.Dispose();}
    }

    static Rectangle Area(JsonElement e)=>new(e[0].GetInt32(),e[1].GetInt32(),e[2].GetInt32(),e[3].GetInt32());

    static Dictionary<int,(Rectangle Frame,Point Marker)> Changed(string folder)
    {
        using var json=JsonDocument.Parse(File.ReadAllBytes(Path.Combine(folder,"cities-map.json")));
        return json.RootElement.GetProperty("cities").EnumerateObject()
            .Where(c=>c.Value.GetProperty("override").GetBoolean())
            .ToDictionary(c=>int.Parse(c.Name),
                c=>(Area(c.Value.GetProperty("frame")),
                    new Point(c.Value.GetProperty("marker")[0].GetInt32(),
                        c.Value.GetProperty("marker")[1].GetInt32())));
    }

    static int[] Read(Bitmap image,Rectangle area)
    {
        var pixels=new int[area.Width*area.Height];
        var bits=image.LockBits(area,ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
        try{for(int y=0;y<area.Height;y++)Marshal.Copy(bits.Scan0+y*bits.Stride,pixels,y*area.Width,area.Width);}
        finally{image.UnlockBits(bits);}

        return pixels;
    }

    // 영역이 겹치는 가장자리는 더 진한 도시의 땅으로 본다.
    void Cut(int id,Bitmap image,Point at)
    {
        int[] pixels=Read(image,new(Point.Empty,image.Size));
        for(int i=0;i<pixels.Length;i++)
        {
            int x=at.X+i%image.Width,y=at.Y+i/image.Width,alpha=pixels[i]>>>24,to=y*Width+x;
            if((uint)x>=Width || (uint)y>=Height || alpha<=cover[to])continue;

            city[to]=(byte)id;
            cover[to]=(byte)alpha;
            shade[to]=(byte)(pixels[i]>>8);
        }
    }

    internal int CityAt(int x,int y)=>(uint)x<Width && (uint)y<Height && cover[y*Width+x]>=128?city[y*Width+x]:0;

    // 도시 번호마다 색을 받아 칠한다. 고른 도시는 밝게 하고 흰 테두리를 두른다.
    internal Bitmap Paint(Color[] colors,int chosen)
    {
        const int Rim=3;
        var pixels=new int[ground.Length];
        bool Out(int x,int y)=>CityAt(x,y)!=chosen;
        Parallel.For(0,Height,y=>{
            for(int x=0;x<Width;x++)
            {
                int i=y*Width+x,id=city[i];
                if(id==0)
                {
                    pixels[i]=ground[i];
                    continue;
                }

                var tint=colors[id];
                int light=128+shade[i]/2,over=cover[i],under=ground[i];
                if(id==chosen)
                {
                    if(over>=128 && (Out(x-Rim,y)||Out(x+Rim,y)||Out(x,y-Rim)||Out(x,y+Rim)))
                    {
                        pixels[i]=-1;
                        continue;
                    }

                    light+=(255-light)/2;
                    tint=Color.FromArgb((tint.R*2+255)/3,(tint.G*2+255)/3,(tint.B*2+255)/3);
                }

                int Mix(int value,int back)=>(value*light/255*over+back*(255-over))/255;
                pixels[i]=255<<24|Mix(tint.R,under>>16&255)<<16|Mix(tint.G,under>>8&255)<<8|Mix(tint.B,under&255);
            }
        });

        var image=new Bitmap(Width,Height,PixelFormat.Format32bppPArgb);
        var bits=image.LockBits(new(0,0,Width,Height),ImageLockMode.WriteOnly,PixelFormat.Format32bppPArgb);
        try{Marshal.Copy(pixels,0,bits.Scan0,pixels.Length);}finally{image.UnlockBits(bits);}
        using var g=Graphics.FromImage(image);
        g.DrawImage(lines,new Rectangle(0,0,Width,Height));

        return image;
    }

    public void Dispose()=>lines.Dispose();
}

sealed partial class SceneAssets
{
    internal Dictionary<string,Bitmap> LoadMap(Func<string,bool> wanted)=>LoadParts("map",wanted);

    // 풍운의 영역 그림은 오른쪽과 아래를 빈칸으로 채운 파일이라 쓰는 크기만 푼다.
    internal static Bitmap MapFile(string path,Size size)
    {
        byte[] bytes=File.ReadAllBytes(path);
        return bytes.Length>37 && bytes[37]==1?Decode(bytes):Decode(bytes,region:new Rectangle(Point.Empty,size));
    }
}
