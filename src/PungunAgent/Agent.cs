using System.Security.Cryptography;
using System.Text.Json;
using System.Text.RegularExpressions;
using Wind;
using Wind.Stories;
using static Wind.Codec;

namespace PungunAgent;

// Every invocation opens a fresh editor model. Only launch options can select directories.
sealed partial class Agent(string mod,string? saves,bool writes)
{
    readonly string? effectPath=
        Editor.TraitRoot(mod) is string root?Path.Combine(root,"scripts/mods/s8.lua-effect/main.lua"):null;
    readonly bool hasPungun=Editor.FindMod(mod)!=null;
    static readonly Regex SaveName=
        new(@"\A(?:auto_)?savedataPK[0-9]{2}KR\.bin\z",RegexOptions.IgnoreCase|RegexOptions.CultureInvariant);

    static readonly JsonSerializerOptions Strict=new(){
        UnmappedMemberHandling=System.Text.Json.Serialization.JsonUnmappedMemberHandling.Disallow,
        AllowDuplicateProperties=false,MaxDepth=8
    };

    static string Hash(byte[] bytes)=>Convert.ToHexString(SHA256.HashData(bytes));
    static string Digest(object data)=>Hash(JsonSerializer.SerializeToUtf8Bytes(data));
    static string? Str(JsonElement a,string key)=>a.TryGetProperty(key,out var v)?v.GetString():null;
    static int Num(JsonElement a,string key,int fallback)=>a.TryGetProperty(key,out var v)?v.GetInt32():fallback;

    string Save(string? name){
        if(name==null)return "";
        Require(saves!=null && SaveName.IsMatch(name),"유효한 PK 세이브 파일명을 지정하고 --saves 폴더를 연결하세요.");
        return Path.Combine(saves!,name);
    }

    object Saves(){
        if(saves==null)return new{connected=false,message="세이브 폴더 연결 옵션을 켜세요."};
        return new{connected=true,
            files=Directory.EnumerateFiles(saves,"*.bin").Where(p=>SaveName.IsMatch(Path.GetFileName(p)))
            .OrderByDescending(File.GetLastWriteTimeUtc)
            .Select(p=>new{name=Path.GetFileName(p),utc=File.GetLastWriteTimeUtc(p),
                mod=File.Exists(p+".s8mods.bin")||File.Exists(p+".s8mods"),cities=File.Exists(p+".cities.bin")})
                    .ToArray()};
    }

    internal object Call(string name,JsonElement args){
        Catalog.Check(name,args);
        if(args.TryGetProperty("confirm",out _)){
            Require(writes,"읽기 전용입니다. 에디터에서 저장 허용을 선택하고 연결 설정을 갱신하세요.");
            return Transactions.WithWriteLock(()=>Invoke(name,args));
        }

        return Invoke(name,args);
    }

    object Invoke(string name,JsonElement args){
        if(name.StartsWith("effect_",StringComparison.Ordinal))return Effects(name,args);

        if(!hasPungun){
            Require(name=="status","풍운 모드가 없는 연결에서는 기재 효과 도구만 사용할 수 있습니다.");
            return new{mod,writes,effects=File.Exists(effectPath),saves=(string?)null};
        }

        if(name=="saves")return Saves();
        if(name.StartsWith("story_",StringComparison.Ordinal))return Stories(name,args);
        if(name.StartsWith("officer_",StringComparison.Ordinal))return Officers(name,args);
        if(name.StartsWith("scenario_",StringComparison.Ordinal))return Scenarios(name,args);

        var w=Workspace.Open(mod,Save(Str(args,"save")));
        var revision=Digest(w.Files.Select(f=>new{f.Path,hash=Hash(f.Original)}));
        if(name=="status")
            return new{mod,saves,writes,effects=File.Exists(effectPath),revision,notes=w.Notes,
                files=w.Files.Select(f=>Path.GetFileName(f.Path)),
            pages=w.Pages.Select(p=>new{group=p.Group,page=p.Title,count=p.Rows.Count})};

        var rows=w.Pages.SelectMany((p,i)=>p.Rows.Select((r,j)=>new{id=$"{i+1}.{j+1}",p,r}));
        if(name=="search"){
            var q=Str(args,"query")??"";
            string? page=Str(args,"page");
            int offset=Num(args,"offset",0),limit=Num(args,"limit",30);
            bool Matches(string value)=>value.Contains(q,StringComparison.OrdinalIgnoreCase);
            var found=rows.Where(x=>(page==null || x.p.Title==page) &&
                (Matches(x.p.Title)||Matches(x.r.Path)||Matches(x.r.Name)||Matches(x.r.Value))).ToList();

            return new{revision,total=found.Count,offset,notes=w.Notes,
                rows=found.Skip(offset).Take(limit).Select(x=>new{
                x.id,group=x.p.Group,page=x.p.Title,path=x.r.Path,name=x.r.Name,value=x.r.Value,hint=x.r.Hint})};
        }

        Require(name=="patch" && revision==Str(args,"revision"),"파일이 바뀌었습니다. 같은 슬롯으로 다시 검색하세요.");
        var index=rows.ToDictionary(x=>x.id);
        var seen=new HashSet<string>();
        var diffs=new List<object>();

        foreach(var change in args.GetProperty("changes").EnumerateArray()){
            string id=change.GetProperty("id").GetString()!;
            string? value=change.GetProperty("value").GetString();
            Require(change.EnumerateObject().Count()==2 && value is {Length:>0 and <=128} && seen.Add(id),
                "변경 항목의 형식이나 중복을 확인하세요.");
            if(!index.TryGetValue(id,out var x))throw new ArgumentException("알 수 없는 항목 "+id);

            x.r.Set(value!);
            if(x.r.Changed)
                diffs.Add(new{id,page=x.p.Title,path=x.r.Path,name=x.r.Name,before=x.r.Initial,after=x.r.Value});
        }

        Require(diffs.Count>0,"변경 사항이 없습니다.");
        var plan=w.Plan();
        string token=Digest(new{revision,diffs,files=plan.Select(x=>new{x.Key,hash=Hash(x.Value)})});
        bool apply=Confirmed(args,token);
        var backup=apply?w.Commit():null;

        return new{applied=apply,token,diffs,files=plan.Keys.Select(Path.GetFileName),backup,notes=w.Notes};
    }

    static bool Confirmed(JsonElement args,string token){
        if(Str(args,"confirm") is not {} supplied)return false;
        Require(supplied==token,"검증한 변경안과 다릅니다. confirm 없이 다시 검증하세요.");
        return true;
    }

    object Story(int n){
        var path=UserBook.FileAt(mod,n);
        if(!File.Exists(path))return new{slot=n,empty=true};

        try{
            var b=UserBook.Read(path,out _);
            return new{slot=n,title=b.Title,enabled=b.Enabled,id=b.Id,stages=b.Stages.Count};
        }catch(Exception e){return new{slot=n,error=e.Message};}
    }

    object Stories(string name,JsonElement args){
        if(name=="story_list")return new{stories=Enumerable.Range(1,UserBook.Slots).Select(Story).ToArray()};
        if(name=="story_options")return new{kinds=UserBook.Kinds,times=UserBook.Times,places=UserBook.Places.Keys,
            music=UserBook.Music.Keys,casts=UserChapter.Casts,conditions=StoryRule.Groups,states=StoryRule.States,
            ranges=StoryRule.Numbers.ToDictionary(x=>x.Key,x=>new{x.Value.Min,x.Value.Max}),
            effects=StoryEffect.Targets.ToDictionary(t=>t,StoryEffect.Fields),maxStages=UserBook.MaxStages};

        int slot=Num(args,"slot",0);
        var path=slot==0?"":UserBook.FileAt(mod,slot);
        byte[]? original=null;
        var old=File.Exists(path)?UserBook.Read(path,out original):null;
        string revision=Digest(new{path,original=original==null?"new":Hash(original)});
        if(name=="story_read")return new{slot,revision,empty=old==null,book=old??new UserBook()};

        if(name=="story_delete"){
            if(old==null || original==null)throw new InvalidDataException("삭제할 각본이 없는 빈 칸입니다.");

            Require(Str(args,"revision")==revision,"각본이 바뀌었습니다. 다시 읽어 주세요.");
            string deletionToken=Digest(new{operation="story_delete",revision});
            bool remove=Confirmed(args,deletionToken);
            string? directory=null;
            if(remove)directory=StoryStore.Delete(mod,slot,original);
            else StoryStore.CheckDeletion(mod,slot,original);

            return new{slot,applied=remove,token=deletionToken,backup=directory,title=old.Title,id=old.Id,
                stages=old.Stages.Count};
        }

        var book=args.TryGetProperty("book",out var payload)?payload.Deserialize<UserBook>(Strict):old;
        if(book==null)throw new ArgumentException("각본 내용 또는 저장된 칸을 지정하세요.");

        var bytes=book.Encode();
        if(name=="story_preview"){
            int stage=Num(args,"stage",1);
            if(stage>book.Stages.Count)throw new ArgumentException("해당 단계가 없습니다.");

            var c=book.Stages[stage-1];
            int season=Str(args,"season") switch{
                "봄"=>0,"여름"=>1,"가을"=>2,"겨울"=>3,_=>c.Year>0?(c.Month-1)/3:0};
            bool night=args.TryGetProperty("night",out var light)?light.GetBoolean():c.Time=="야간";
            var image=Editor.Render(Workspace.Open(mod),book,stage,Num(args,"line",1),Str(args,"mode")??"dialogue",
                season,night);

            return new ImageReply(image.Source,image.Png);
        }

        Require(name=="story_write" && Str(args,"revision")==revision,"각본이 바뀌었습니다. 다시 읽어 주세요.");
        Require(old==null || old.Id==book.Id,"기존 각본의 고유 번호를 바꿀 수 없습니다.");
        Require(original==null || !bytes.SequenceEqual(original),"변경한 각본 내용이 없습니다.");
        StoryStore.Validate(mod,slot,book);

        string token=Digest(new{revision,hash=Hash(bytes)});
        bool apply=Confirmed(args,token);
        var backup=apply?StoryStore.Write(path,bytes,original):null;

        return new{slot,applied=apply,token,backup,created=apply&&old==null,before=old,after=book};
    }
}
