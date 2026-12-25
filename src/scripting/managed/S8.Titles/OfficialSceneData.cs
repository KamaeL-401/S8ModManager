using System.Buffers.Binary;
using System.Text.Json;

namespace Wind.Stories;

internal sealed record EventDirection(string Place="주점",string Music="수경의 가르침",string Cast="자동",int Hero=0,
    int Actor=0,int City=0,bool? Enabled=null)
{
    internal void Validate(){
        if(!(Place!=null && UserBook.Places.ContainsKey(Place) && Music!=null && UserBook.Music.ContainsKey(Music) &&
            UserChapter.Casts.Contains(Cast) && Hero is >=0 and <=5199 && Actor is >=0 and <=5199 && City is >=0
            and <=67))throw new InvalidDataException(
            "풍운 연출 설정의 배경, 음악, 인물 배치 또는 번호를 확인하세요.");
    }
}

internal static class OfficialSceneData
{
    const int GameSize=1850;
    internal const string Scenes="S8RUSREV.pungun.json";
    internal sealed record Entry(short Id,string Digest,EventDirection Direction);
    internal sealed record Project(int Version,Entry[] Events);

    internal static readonly JsonSerializerOptions Json=
        new(){WriteIndented=true,Encoder=System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping};
    internal static string Fingerprint(byte[] runtime,int index)=>Convert.ToHexString(
        System.Security.Cryptography.SHA256.HashData(runtime.AsSpan(18+index*GameSize+2,GameSize-2)));

    internal static List<(int Index,EventDirection Direction)> Match(byte[] raw,byte[] runtime,out bool mismatch){
        mismatch=false;
        if(runtime.Length!=18+100*GameSize || !runtime.AsSpan(0,18).SequenceEqual("SN8REVENTDATA00\0\u0001\0"u8))
            throw new InvalidDataException("공식 이벤트 파일 형식이 다릅니다.");

        var project=JsonSerializer.Deserialize<Project>(raw,Json);
        if(project is not {Version:1,Events:{Length:<=100}})
            throw new InvalidDataException("지원하지 않는 연출 설정입니다.");

        var ids=new Dictionary<short,int>();
        for(int i=0;i<100;i++){
            var row=runtime.AsSpan(18+i*GameSize,GameSize);
            short id=BinaryPrimitives.ReadInt16LittleEndian(row[64..]);
            if(BinaryPrimitives.ReadInt16LittleEndian(row)!=i+1 || id<0 || (id!=0 && !ids.TryAdd(id,i)))
                throw new InvalidDataException("공식 이벤트 슬롯 또는 고유 ID가 잘못되었습니다.");
        }

        var used=new HashSet<int>();
        var result=new List<(int,EventDirection)>();

        foreach(var entry in project.Events){
            if(entry?.Direction==null || !used.Add(entry.Id))
                throw new InvalidDataException("중복되거나 잘못된 연출 설정입니다.");

            if(!ids.TryGetValue(entry.Id,out int index) || entry.Digest!=Fingerprint(runtime,index)){
                mismatch=true;
                continue;
            }

            entry.Direction.Validate();
            result.Add((index,entry.Direction));
        }

        return result;
    }

    internal static byte Layout(string cast,ReadOnlySpan<byte> record){
        var speakers=new List<string>();
        for(int j=0;j<5;j++){
            var line=record.Slice(280+j*314,314);
            int kind=BinaryPrimitives.ReadUInt16LittleEndian(line);
            if(kind is >=2 and <=5)
                speakers.Add(kind==2 && BinaryPrimitives.ReadInt32LittleEndian(line[2..])==1?"주인공":"상대");
        }

        var show=UserChapter.Visible(cast,speakers);
        return (byte)((show.Hero?1:0)|(show.Other?2:0)|(UserChapter.Centered(cast,"")?4
            :0)|(UserChapter.Reversed(cast)?8:0));
    }
}
