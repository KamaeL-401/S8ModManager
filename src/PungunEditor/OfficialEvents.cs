using Wind.Stories;
using static Wind.Stories.OfficialSceneData;
using System.Text.Json;

namespace Wind;

internal sealed class EventLine
{
    internal readonly int Group,Kind;
    internal readonly int[] Values;
    internal short Flag;
    internal string Text="";
    internal EventKind Spec=>OfficialSchema.Kinds[Group][Kind];

    internal EventLine(int group,int kind,params int[] values){
        Require(group is >=0 and <3 && (uint)kind<OfficialSchema.Kinds[group].Length,"미지원 편집 이벤트 유형입니다.");
        Group=group;
        Kind=kind;
        Values=new int[group==2?2:4];
        if(kind==0 && group!=1)Array.Fill(Values,-1);
        for(int i=0;i<Spec.Fields.Length;i++)Values[i]=Spec.Fields[i].Initial;
        values.CopyTo(Values,0);
    }

    internal void Validate(){
        for(int i=0;i<Spec.Fields.Length;i++)Spec.Fields[i].ToGame(Values[i]);
        if(Group==0 && Kind==1)Require(Values[0]<=Values[1],"시작년이 종료년보다 늦습니다.");
        if(Group==2 && Kind!=0)Require(!string.IsNullOrWhiteSpace(Text),"비어 있는 연출 대사가 있습니다.");
    }
}

internal sealed class OfficialEvent
{
    internal short Version=2,Id,Priority,Interval=-1;
    internal string Title="",Memo="";
    internal EventDirection Direction=new();
    internal int LastLine;
    internal readonly EventLine[][] Rows=Enumerable.Range(0,3)
        .Select(group=>Enumerable.Range(0,5).Select(_=>new EventLine(group,0)).ToArray()).ToArray();

    internal IEnumerable<EventLine> Active(int group)=>Rows[group].Where(x=>x.Kind!=0);

    internal void Validate(){
        Require(!string.IsNullOrWhiteSpace(Title),"이벤트명을 입력하세요.");
        Require(Priority is >=0 and <=100 && Interval is >=-1 and <=100,"우선도 또는 중지 기간이 범위를 벗어났습니다.");
        Require(Active(0).Any() && (Active(1).Any() || Active(2).Any()),
            "조건 1개 이상과 결과 또는 연출 1개 이상이 필요합니다.");
        foreach(var row in Rows.SelectMany(x=>x))row.Validate();
    }
}

// S8RPK Event Editor 1.0.0.1. Disk records are packed. Game object offsets differ.
internal sealed class OfficialEvents
{
    internal const string Source="S8RUSREV.usd1",Runtime="S8RUSREV.bin";
    internal const int Slots=100;
    const int EditorSize=2152,GameSize=1850;
    const short End=0x0e0a;
    static readonly UnicodeEncoding Utf16=new(false,false,true);
    internal readonly List<OfficialEvent> Entries=[];
    readonly Dictionary<string,byte[]> originals=new(StringComparer.OrdinalIgnoreCase);
    internal string Folder{get;private set;}="";

    static byte[] Header(bool source)=>Encoding.ASCII.GetBytes(source?"SN8REVEDITOR010\0":"SN8REVENTDATA00\0");

    internal void Add(OfficialEvent item){
        Require(Entries.Count<Slots,"공식 편집 이벤트는 최대 100개입니다.");
        item.Id=checked((short)Enumerable.Range(1,Slots).First(id=>Entries.All(e=>e.Id!=id)));
        Entries.Add(item);
    }

    static string ReadText(BinaryReader reader,int size,bool source){
        if(source)Require(reader.ReadInt32()==size,"편집 문자열 크기 오류");
        var raw=reader.ReadBytes(2*size);
        Require(raw.Length==2*size,"문자열이 잘렸습니다.");
        int length=0;
        while(length<raw.Length && (raw[length]!=0 || raw[length+1]!=0))length+=2;
        Require(length<raw.Length,"문자열 종료 표시가 없습니다.");

        return Utf16.GetString(raw,0,length);
    }

    static void WriteText(BinaryWriter writer,string value,int size,bool source){
        Require(value.Length<size && !value.Any(c=>char.IsControl(c) && c!='\n' && c!='\r'),
            $"문자열은 {size-1}자까지입니다. 탭과 제어 문자는 사용할 수 없습니다.");
        if(source)writer.Write(size);
        writer.Write(Utf16.GetBytes(value));
        writer.Write(new byte[2*(size-value.Length)]);
    }

    internal static OfficialEvents Parse(byte[] bytes,bool source){
        using var reader=new BinaryReader(new MemoryStream(bytes,false));
        Require(reader.ReadBytes(16).SequenceEqual(Header(source)) && reader.ReadInt16()==1,
            "지원하는 공식 이벤트 파일이 아닙니다.");
        int count=source?reader.ReadInt32():Slots;
        Require(count is >=0 and <=Slots && bytes.Length==(source?22+count*EditorSize:18+Slots*GameSize),
            "편집 이벤트 개수 또는 파일 크기가 잘못되었습니다.");

        var result=new OfficialEvents();
        for(int i=0;i<count;i++){
            short first=reader.ReadInt16();
            Require(source?first==2:first==i+1,"편집 이벤트 버전 또는 슬롯 순서가 다릅니다.");
            var item=new OfficialEvent{Title=ReadText(reader,31,source),Memo=source?ReadText(reader,101,true):"",
                Id=reader.ReadInt16(),Priority=reader.ReadInt16(),Interval=reader.ReadInt16()};

            for(int g=0;g<3;g++){
                if(source)Require(reader.ReadInt32()==5,"항목 수가 올바르지 않습니다.");
                for(int j=0;j<5;j++){
                    var row=item.Rows[g][j]=new EventLine(g,reader.ReadInt16());
                    if(g==0)row.Flag=reader.ReadInt16();
                    if(source)Require(reader.ReadInt32()==row.Values.Length,"인수 개수 오류");

                    for(int k=0;k<row.Values.Length;k++){
                        int value=reader.ReadInt32();
                        row.Values[k]=!source && k<row.Spec.Fields.Length?row.Spec.Fields[k].FromGame(value):value;
                    }

                    if(g==2)row.Text=ReadText(reader,151,source);
                    Require(reader.ReadInt16()==End,"행 종료 표시가 손상되었습니다.");
                }
            }

            if(!source && item.Title=="" && item.Id==0)continue;

            Require(item.Id>0 && result.Entries.All(x=>x.Id!=item.Id),"공식 이벤트 ID가 중복되거나 잘못되었습니다.");
            result.Entries.Add(item);
        }

        return result;
    }

    internal byte[] Encode(bool source){
        using var output=new MemoryStream();
        using var writer=new BinaryWriter(output);
        writer.Write(Header(source));
        writer.Write((short)1);
        Require(Entries.Count<=Slots && Entries.Select(e=>e.Id).Distinct().Count()==Entries.Count,
            "이벤트 수 또는 ID 오류");
        if(source)writer.Write(Entries.Count);

        var empty=new OfficialEvent{Interval=0};
        for(int i=0;i<(source?Entries.Count:Slots);i++){
            var item=i<Entries.Count?Entries[i]:empty;
            if(item!=empty){
                Require(item.Id>0,"이벤트 ID가 잘못되었습니다.");
                try{
                    item.Validate();
                }catch(InvalidDataException e){throw new InvalidDataException(
                    $"{i+1}번 「{item.Title}」\n{e.Message}",e);
                }
            }

            writer.Write(source?item.Version:(short)(i+1));
            WriteText(writer,item.Title,31,source);
            if(source)WriteText(writer,item.Memo,101,true);
            writer.Write(item.Id);
            writer.Write(item.Priority);
            writer.Write(item.Interval);

            for(int g=0;g<3;g++){
                if(source)writer.Write(5);
                foreach(var row in item.Rows[g]){
                    writer.Write((short)row.Kind);
                    if(g==0)writer.Write(row.Flag);
                    if(source)writer.Write(row.Values.Length);

                    for(int k=0;k<row.Values.Length;k++){
                        int value=row.Values[k];
                        writer.Write(!source && k<row.Spec.Fields.Length?row.Spec.Fields[k].ToGame(value):value);
                    }

                    if(g==2)WriteText(writer,row.Text,151,source);
                    writer.Write(End);
                }
            }
        }

        return output.ToArray();
    }

    static byte[] Read(string path){
        using var input=File.OpenRead(path);
        Require(input.Length is >=18 and <=22+Slots*EditorSize,"이벤트 파일 크기가 잘못되었습니다.");
        byte[] bytes=new byte[input.Length];
        input.ReadExactly(bytes);

        return bytes;
    }

    internal const string Scenes=OfficialSceneData.Scenes;

    byte[] WriteScenes(byte[] runtime){
        var list=new List<OfficialSceneData.Entry>();
        for(int i=0;i<Entries.Count;i++){
            var item=Entries[i];
            if(item.Direction==new EventDirection())continue;

            item.Direction.Validate();
            list.Add(new(item.Id,Fingerprint(runtime,i),item.Direction));
        }

        return JsonSerializer.SerializeToUtf8Bytes(new Project(1,list.ToArray()),Json);
    }

    internal string? SceneWarning;

    void LoadScenes(byte[] raw,byte[] runtime){
        var matched=Match(raw,runtime,out bool mismatch);
        foreach(var (index,direction) in matched)
            Entries[index].Direction=direction;
        if(mismatch)SceneWarning="공식 이벤트와 내용이 달라진 연출 설정을 제외했습니다. 다른 폴더에 저장하세요.";
    }

    internal static OfficialEvents Open(string folder){
        folder=Path.GetFullPath(folder);
        string path=Path.Combine(folder,Source),game=Path.Combine(folder,Runtime);
        bool source=File.Exists(path);
        if(!source && !File.Exists(game))return new OfficialEvents{Folder=folder};

        byte[] raw=Read(source?path:game);
        var events=Parse(raw,source);
        events.Folder=folder;
        events.originals[source?path:game]=raw;
        if(source && File.Exists(game))events.originals[game]=Read(game);
        foreach(var (file,original) in events.originals)
            Require(events.Encode(file==path).SequenceEqual(original),
                $"읽은 파일을 동일하게 재구성할 수 없습니다. 버전이나 두 파일의 저장 시점을 확인하세요.\n{file}");

        string scenes=Path.Combine(folder,Scenes);
        if(File.Exists(scenes)){
            try{
                byte[] settings=Read(scenes);
                events.LoadScenes(settings,events.Encode(false));
                events.originals[scenes]=settings;
            }catch(Exception ex)when(ex is JsonException or InvalidDataException or IOException
                or UnauthorizedAccessException){
                events.SceneWarning="풍운 연출 설정을 읽지 못했습니다. 다른 폴더에 저장하세요.\n"+ex.Message;
            }
        }

        return events;
    }

    internal bool WritesScenes(string folder)=>originals.ContainsKey(Path.Combine(Path.GetFullPath(folder),Scenes)) ||
        Entries.Any(e=>e.Direction!=new EventDirection());
    internal string Save(string folder)=>Transactions.WithWriteLock(()=>{
        folder=Path.GetFullPath(folder);
        var next=new Dictionary<string,byte[]>(StringComparer.OrdinalIgnoreCase){
            [Path.Combine(folder,Source)]=Encode(true),[Path.Combine(folder,Runtime)]=Encode(false)
        };

        foreach(var (file,bytes) in next)
            Require(Parse(bytes,file.EndsWith(".usd1")).Encode(file.EndsWith(".usd1")).SequenceEqual(bytes),
                "저장 전 재검증 실패");
        Directory.CreateDirectory(folder);
        string settings=Path.Combine(folder,Scenes);
        bool hasSettings=originals.ContainsKey(settings);
        Require(!File.Exists(settings) || hasSettings && SceneWarning==null,
            "기존 연출 설정을 덮어쓸 수 없습니다. 다른 폴더를 선택하세요.");
        Require(!hasSettings || File.Exists(settings),"외부에서 연출 설정이 삭제되었습니다. 다시 열어 주세요.");

        bool withScenes=WritesScenes(folder);
        byte[]? sceneBytes=withScenes?WriteScenes(next[Path.Combine(folder,Runtime)]):null;
        if(hasSettings)next.Add(settings,sceneBytes!);
        string backup="";

        if(next.Keys.Any(File.Exists)){
            Require(next.Keys.All(k=>originals.ContainsKey(k) && File.Exists(k)),
                "이미 파일이 있거나 한쪽만 존재합니다. 기존 두 파일을 먼저 열거나 빈 폴더를 선택하세요.");
            foreach(var file in next.Keys)
                Require(Read(file).SequenceEqual(originals[file]),"외부에서 수정되었습니다. 다시 열어 주세요.");
            // Include an empty settings document in the first backup when adding a companion to a pre-existing pair.
            if(!hasSettings && sceneBytes!=null){
                var empty=JsonSerializer.SerializeToUtf8Bytes(new Project(1,[]),Json);
                CreatePair(new(){{settings,empty}});
                originals[settings]=empty;
                next.Add(settings,sceneBytes);
            }

            if(next.Any(x=>!originals[x.Key].SequenceEqual(x.Value)))
                backup=Transactions.Replace(next,originals,()=>{});
        }else{
            Require(!next.Keys.Any(originals.ContainsKey),"기존 파일이 외부에서 삭제되었습니다. 다시 열어 주세요.");
            if(sceneBytes!=null)next[settings]=sceneBytes;
            CreatePair(next);
        }

        originals.Clear();
        foreach(var kv in next)originals.Add(kv.Key,kv.Value);
        Folder=folder;
        SceneWarning=null;

        return backup;
    });

    static void CreatePair(Dictionary<string,byte[]> files){
        var temps=new Dictionary<string,string>();
        var created=new List<string>();

        try{
            foreach(var (path,bytes) in files){
                string temp=path+"."+Guid.NewGuid().ToString("N")+".tmp";
                using var stream=new FileStream(temp,FileMode.CreateNew,FileAccess.Write);
                temps[path]=temp;
                stream.Write(bytes);
                stream.Flush(true);
            }

            foreach(var (path,temp) in temps){
                File.Move(temp,path);
                created.Add(path);
                Require(Read(path).SequenceEqual(files[path]),"새 파일 검증 실패");
            }
        }catch{
            foreach(string path in created)
                if(File.Exists(path) && Read(path).SequenceEqual(files[path]))File.Delete(path);
            throw;
        }finally{foreach(string temp in temps.Values)if(File.Exists(temp))File.Delete(temp);}
    }
}
