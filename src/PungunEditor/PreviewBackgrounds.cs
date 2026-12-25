using S8.Scripting;

namespace Wind;

sealed partial class SceneAssets
{
    // finridori.season-bg/main.lua, TitleNightBackgrounds.SetNightBackgrounds.
    // An image number is not a scene place. Never persist these keys in a chapter.
    static readonly Dictionary<int,(int Fall,int Winter)> seasonal=new(){
        [33]=(66,71),[34]=(67,72),[35]=(68,73),[36]=(69,74),[37]=(70,75),
        [5]=(76,77),[17]=(78,79),[18]=(80,81),[13]=(82,83),[20]=(84,85),
        [19]=(86,87),[43]=(88,89),[44]=(90,91),[45]=(92,93),[40]=(94,95),
        [41]=(96,97),[42]=(98,99)
    };

    static readonly HashSet<int> nightPlaces=[1,2,3,6,8,9,11,14,38,39,5,34,35,36,37,42,43,44,45];
    const string SeasonMod="finridori.season-bg",WindMod="s8.pungun";
    readonly HashSet<string> activeMods=[];

    internal readonly record struct Picture(string Key,string Description);

    internal Picture Background(ChronicleBackground place,int season,bool night,int city){
        bool Available(string key)=>
            textures.TryGetValue(key,out uint id) && (records.ContainsKey(id)||packages.ContainsKey(id));
        return Resolve(place,season,night,city,activeMods.Contains(SeasonMod),activeMods.Contains(WindMod),Available);
    }

    internal static Picture Resolve(ChronicleBackground place,int season,bool night,int city,bool seasons,bool wind,
        Func<string,bool> available){
        int day=place.Place;
        bool pair=seasonal.TryGetValue(day,out var variants) && season>=2;
        int number=pair?(season==2?variants.Fall:variants.Winter):day;
        string when=season==2?"가을":"겨울";
        bool exempt=city is 31 or 49 or 50 or 51;
        string note="";

        // Wind registers a seasonal night directly against the day slot even if Lua skipped the season.
        if(night){
            if(wind && nightPlaces.Contains(day)){
                if(available($"night{number}"))return new($"night{number}",pair?$"풍운 · {when} 야간":"풍운 · 야간");
                note="야간 자료 없음";
            }else note=wind?"야간 그림 없음":"풍운 모드 꺼짐";
        }

        if(pair && seasons && !exempt && available($"season{number}"))
            return new($"season{number}",$"배경 모드 · {when}"+(note==""?"":$" ({note})"));

        if(pair && note=="")note=exempt?"계절 예외 도시":!seasons?"배경 모드 꺼짐":"계절 자료 없음";
        return new(place.Texture,note==""?"기본 배경":$"기본 배경 ({note})");
    }

    // Same as background_picture_key in background_services.inl for pictures 66–99.
    static uint PictureHash(int id)=>unchecked((uint)(id/10)*0xA98DAB55u+(uint)id*0x8D3AB181u+0x648E2F5Fu);

    void IndexMods(string game){
        string scripts=Path.Combine(game,"scripts");
        var disabled=new HashSet<string>();

        try{
            string path=Path.Combine(scripts,"mods.json");
            if(File.Exists(path)){
                using var settings=JsonDocument.Parse(File.ReadAllText(path));
                foreach(var mod in settings.RootElement.GetProperty("mods").EnumerateArray())
                    if(mod.TryGetProperty("enabled",out var e) && e.ValueKind==JsonValueKind.False &&
                       mod.TryGetProperty("id",out var id) && id.GetString() is {} key)disabled.Add(key);
            }
        }catch(Exception e)when(OptionalDataError(e)){System.Diagnostics.Debug.WriteLine(e.Message);}

        foreach(string mod in new[]{SeasonMod,WindMod}){
            var dir=Path.Combine(scripts,"mods",mod);
            string archive=mod==WindMod?"night.append.lz4":"seasons.bin.lz4";
            var file=Path.Combine(dir,"files",archive);
            if(disabled.Contains(mod) || !File.Exists(Path.Combine(dir,"mod.json")))continue;

            activeMods.Add(mod);
            var keys=new HashSet<uint>();

            for(int n=1;n<=99;n++){
                if(mod==SeasonMod && n<=65)continue;

                uint hash=mod==WindMod?0x4e7a0000u|(uint)n:PictureHash(n);
                textures[(mod==WindMod?"night":"season")+n]=hash;
                keys.Add(hash);
            }

            if(!File.Exists(file))continue;

            try{IndexPackage(file,keys);}
            catch(Exception e)when(OptionalDataError(e)){System.Diagnostics.Debug.WriteLine(e.Message);}
        }
    }

    static bool OptionalDataError(Exception e)=>e is IOException or UnauthorizedAccessException or JsonException
        or InvalidDataException or InvalidOperationException or KeyNotFoundException or FormatException
        or OverflowException;

    // Before the first game launch the manager may not have appended the files to root.rdb yet.
    // Read only the independent legacy LZ4 blocks covering this picture, without writing a game file.
    const int Block=8*1024*1024;
    sealed record Package(string File,long[] Starts,int Offset,int Size);
    readonly Dictionary<uint,Package> packages=[];

    void IndexPackage(string file,HashSet<uint> keys){
        var folder=Path.GetDirectoryName(file)!;
        using var manifest=JsonDocument.Parse(File.ReadAllText(Path.Combine(folder,"..","mod.json")));
        var entry=manifest.RootElement.GetProperty("gameFiles").EnumerateArray().First(e=>
            e.TryGetProperty("appendLz4",out var name) && Path.GetFileName(name.GetString())==Path.GetFileName(file));
        int start=entry.GetProperty("size").GetInt32(),length=entry.GetProperty("unpackedSize").GetInt32();
        Require(start>=0 && length is >0 and <=512*1024*1024,"배경 묶음 크기 오류");
        using var stream=File.OpenRead(file);
        using var input=new BinaryReader(stream);
        Require(input.ReadUInt32()==0x184C2102,"배경 압축 형식 오류");
        long[] starts=new long[(length+Block-1)/Block+1];

        for(int i=0;i<starts.Length-1;i++){
            int bytes=input.ReadInt32();
            starts[i]=stream.Position;
            Require(bytes is >0 and <=Block+65536 && stream.Position+bytes<=stream.Length,"압축 블록 크기 오류");
            stream.Position+=bytes;
        }

        starts[^1]=stream.Position+4;
        string path=Path.Combine(folder,"root.records");
        Require(new FileInfo(path).Length<=1<<20,"배경 목록 크기 오류");
        var index=File.ReadAllBytes(path);

        for(int p=0;p<=index.Length-48;){
            int n=I(index,p+8);
            Require(n>=61 && n<=index.Length-p && index.AsSpan(p,8).SequenceEqual("IDRK0000"u8),"배경 목록 오류");
            uint hash=(uint)I(index,p+36);
            if(keys.Contains(hash) && I(index,p+16)==13){
                int loc=p+n-13;
                int at=checked(I(index,loc+2)-start),size=I(index,loc+6);
                if(at>=0 && size is >48 and <=16777216 && at<=length-size)packages[hash]=new(file,starts,at,size);
            }

            p+=(n+3)&~3;
        }
    }

    static byte[] ReadPicture(Package package,uint hash){
        using var input=new BinaryReader(File.OpenRead(package.File));
        var bytes=new byte[package.Size];
        var block=new byte[Block];

        for(int w=0;w<bytes.Length;){
            int at=package.Offset+w,i=at/Block,skip=at%Block;
            input.BaseStream.Position=package.Starts[i];
            int count=(int)(package.Starts[i+1]-package.Starts[i]-4);
            int unpacked=Unpack(input.ReadBytes(count),block);
            int take=Math.Min(bytes.Length-w,unpacked-skip);
            Require(take>0,"배경 압축 자료 부족");
            Array.Copy(block,skip,bytes,w,take);
            w+=take;
        }

        int size=I(bytes,8),stored=I(bytes,16);
        Require(bytes.AsSpan(0,8).SequenceEqual("IDRK0000"u8) && (uint)I(bytes,36)==hash &&
            size==bytes.Length && stored>56 && stored==I(bytes,24) && stored<=size-48,"배경 그림 번호 불일치");
        return bytes[(size-stored)..];
    }
}
