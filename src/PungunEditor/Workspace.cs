global using System.Globalization;
global using System.Text;
global using System.Text.Json;
global using System.Security.Cryptography;
global using static Wind.Codec;
using Wind.Stories;
namespace Wind;

sealed class Entry(string path,string name,string value,string hint, Action<string> validate, Action<string> write)
{
    public string Path=path, Name=name, Initial=value, Value=value, Hint=hint;
    public bool Changed => Initial!=Value;
    public void Validate(string v){ if(v!=Initial)validate(v); }

    public void Set(string v) {
        Validate(v);
        Value=v;
    }

    public void Apply()=>write(Value);
}

sealed class Page(string title,string group,Document doc)
{
    public string Title=title, Group=group;
    public Document File=doc;
    public List<Entry> Rows=new();

    public bool Dirty=>Rows.Any(x=>x.Changed);
}

sealed class Document(string path)
{
    public string Path=System.IO.Path.GetFullPath(path);
    public byte[] Original=File.ReadAllBytes(path);
    public List<Page> Pages=new();

    public bool Dirty=>Pages.Any(x=>x.Dirty);
    public Func<byte[]> Encode=()=>throw new InvalidOperationException();

    public Page Add(string title,string group)
    {
        Page page=new(title,group,this);
        Pages.Add(page);
        return page;
    }

    public byte[] Build(){
        if(!Dirty)return Original;
        foreach(var p in Pages)foreach(var r in p.Rows)r.Apply();
        return Encode();
    }
}

sealed partial class Workspace
{
    public readonly List<Document> Files=new();
    public readonly List<string> Notes=new();
    public readonly List<string> Absent=new();

    public IEnumerable<Page> Pages=>Files.SelectMany(f=>f.Pages);
    public Document? Slot,State;
    public string Root="", Mod="", SavePath="";

    public int Changes=>Pages.Sum(p=>p.Rows.Count(r=>r.Changed));

    public Document Add(string path){
        Document d=new(path);
        Files.Add(d);
        return d;
    }

    public static Workspace Open(string mod,string save="",string fix=""){
        Workspace w=new(){Mod=mod,SavePath=save};
        if(mod.Length>0){
            mod=Path.GetFullPath(mod);
            if(!Directory.Exists(mod))throw new DirectoryNotFoundException(mod);

            w.Mod=mod;
            w.Root=Path.GetFullPath(Path.Combine(mod,"../../.."));
            w.ReadConfigs();
            if(fix=="")fix=Path.Combine(w.Root,"0010_PK","fixdata.bin");
        }

        if(File.Exists(fix)){
            try {w.ReadFixed(fix);}
            catch(Exception e){
                w.Files.RemoveAll(d=>d.Path==Path.GetFullPath(fix));
                w.Notes.Add("원작 편집 비활성 · "+e.Message);
            }
        }else if(mod!="")w.Notes.Add("원작 fixdata.bin을 찾지 못했습니다. 원작 파일 열기로 선택하세요.");

        if(save.Length>0)w.ReadSave(Path.GetFullPath(save));
        return w;
    }

    public Dictionary<string,byte[]> Plan(bool export=false){
        var result=new Dictionary<string,byte[]>(StringComparer.OrdinalIgnoreCase);
        foreach(var f in Files){
            if(export && !IsSlot(f))continue;
            if(export || f.Dirty)result.Add(f.Path,f.Build());
        }

        if(!export)ValidateRecruitment(result);
        if(Slot!=null && State!=null && result.TryGetValue(Slot.Path,out var game)){
            var paired=(byte[])(result.GetValueOrDefault(State.Path)??State.Original).Clone();
            SHA256.HashData(game).CopyTo(paired,12);
            result[State.Path]=paired;
        }

        return result;
    }

    bool IsSlot(Document d)=>Slot!=null && (d==Slot || d==State || d.Path==Slot.Path+".cities.bin");

    public void Export(string dir){
        CheckSource();
        var batch=Plan(true);
        if(Slot==null)throw new InvalidOperationException("세이브를 먼저 여세요.");

        var to=Path.Combine(dir,Path.GetFileName(Slot.Path));
        foreach(string suffix in new[]{"",".s8mods",".s8mods.bin",".cities.bin"})
            Require(!File.Exists(to+suffix),"대상 폴더에 같은 슬롯이 있습니다. 빈 폴더를 선택하세요.");
        var created=new List<string>();

        try{
            foreach(var (file,data) in batch){
                var dest=Path.Combine(dir,Path.GetFileName(file));
                using var fs=new FileStream(dest,FileMode.CreateNew,FileAccess.Write);
                created.Add(dest);
                fs.Write(data);
                fs.Flush(true);
            }

            new Workspace().ReadSave(to);
        }catch{foreach(var f in created)File.Delete(f);throw;}
    }

    void CheckSource(){
        foreach(var f in Files.Where(f=>f.Dirty || IsSlot(f)))
            Require(File.ReadAllBytes(f.Path).AsSpan().SequenceEqual(f.Original),
                "디스크에서 파일이 바뀌었습니다. 다시 열어 주세요.\n"+f.Path);
        foreach(var f in Absent)Require(!File.Exists(f),"새 보조 파일이 생겼습니다. 슬롯을 다시 여세요.");
    }

    public string Commit(){
        CheckSource();
        var batch=Plan();
        if(batch.Count==0)throw new InvalidOperationException("변경한 항목이 없습니다.");

        if(Slot!=null && Files.Any(f=>IsSlot(f)&&f.Dirty))
            foreach(var f in Files.Where(IsSlot))batch.TryAdd(f.Path,f.Original);
        var original=Files.Where(d=>batch.ContainsKey(d.Path)).ToDictionary(d=>d.Path,d=>d.Original);
        return Transactions.Replace(batch,original,CheckSource);
    }
}

// Backups are outside the game and Steam save folders. A receipt ties every
// backup to the exact bytes written, so restore cannot overwrite a newer save.
static class Transactions
{
    internal record Item(string Path,string Backup,string Before,string After);
    static string Hash(byte[] data)=>Convert.ToHexString(SHA256.HashData(data));
    public static string Home=>
        Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
            "PungunEditor","Backups");

    const string Deleted="deleted";

    internal static T WithWriteLock<T>(Func<T> action){
        using var gate=new Mutex(false,@"Local\PungunEditor.AgentWrite.1");
        try{if(!gate.WaitOne(0))throw new IOException("다른 창이나 에이전트가 저장 중입니다.");}
        catch(AbandonedMutexException){} // The current thread now owns the mutex.
        try{return action();}
        finally{gate.ReleaseMutex();}
    }

    internal static string DeleteStory(string root,int slot,byte[] original)=>
        DeleteFile(UserBook.FileAt(root,slot),$"story-{slot:D2}",original);

    internal static string DeleteFile(string path,string label,byte[] original){
        path=Path.GetFullPath(path);
        // Keep writers out until deletion. The file disappears when the last handle closes.
        using var input=new FileStream(path,FileMode.Open,FileAccess.Read,FileShare.Delete);
        Require(input.Length==original.Length,"외부에서 파일이 변경되었습니다.");
        byte[] current=new byte[original.Length];
        input.ReadExactly(current);
        Require(current.SequenceEqual(original),"외부에서 파일이 변경되었습니다.");

        string dir=Directory.CreateDirectory(Path.Combine(Home,
            $"{DateTime.Now:yyyyMMdd-HHmmss}-{Guid.NewGuid().ToString("N")[..8]}-{label}")).FullName;
        var item=new Item(path,"000.bak",Hash(current),Deleted);
        string backup=Path.Combine(dir,item.Backup);

        using(var stream=new FileStream(backup,FileMode.CreateNew,FileAccess.Write)){
            stream.Write(current);
            stream.Flush(true);
        }

        Require(Hash(File.ReadAllBytes(backup))==item.Before,"백업 검증 실패");
        File.WriteAllText(Path.Combine(dir,"changes.json"),JsonSerializer.Serialize(new[]{item}));
        Require(Receipt(dir).Single()==item,"백업 내역 검증 실패");
        File.Delete(path);

        return dir;
    }

    // 백신이나 색인 프로그램이 파일을 잠깐 열고 있으면 교체가 거절된다. 이때 두 파일은 그대로라서 다시 해도 안전하다.
    static void Swap(string temp,string path){
        const int Refused=unchecked((int)0x80070497),Tries=10,Pause=100;
        for(int i=1;;i++)
            try{
                File.Replace(temp,path,null);
                return;
            }
            catch(IOException e)when(e.HResult==Refused && i<Tries){Thread.Sleep(Pause);}
    }

    public static string Replace(Dictionary<string,byte[]> next,Dictionary<string,byte[]> previous,Action check){
        string id=Guid.NewGuid().ToString("N");
        string dir=Directory.CreateDirectory(Path.Combine(Home,
            DateTime.Now.ToString("yyyyMMdd-HHmmss-")+id[..8])).FullName;
        var list=new List<Item>();
        var done=new List<Item>();
        string Temp(Item i)=>i.Path+"."+id+".tmp";

        try{
            foreach(var (path,bytes) in next){
                var item=new Item(path,$"{list.Count:D3}.bak",Hash(previous[path]),Hash(bytes));
                list.Add(item);
                File.WriteAllBytes(Path.Combine(dir,item.Backup),previous[path]);
                Require(Hash(File.ReadAllBytes(Path.Combine(dir,item.Backup)))==item.Before,"백업 검증 실패");
                if(item.Before==item.After)continue;

                using var stream=new FileStream(Temp(item),FileMode.CreateNew,FileAccess.Write);
                stream.Write(bytes);
                stream.Flush(true);
            }

            File.WriteAllText(Path.Combine(dir,"changes.json"),JsonSerializer.Serialize(list));
            check();

            foreach(var item in list.Where(i=>i.Before!=i.After)){
                Require(Hash(File.ReadAllBytes(item.Path))==item.Before,"외부에서 파일을 변경했습니다.");
                Swap(Temp(item),item.Path);
                done.Add(item);
                Require(Hash(File.ReadAllBytes(item.Path))==item.After,"저장 결과가 다릅니다.");
            }

            return dir;
        }catch(Exception e){
            List<string> failed=new();
            foreach(var i in done.AsEnumerable().Reverse()){
                try{
                    Require(Hash(File.ReadAllBytes(i.Path))==i.After,"동시 변경");
                    File.WriteAllBytes(Temp(i),previous[i.Path]);
                    File.Replace(Temp(i),i.Path,null);
                }catch{failed.Add(i.Path);}
            }

            throw new IOException(e.Message+(failed.Count>0
                ?"\n복구 필요\n"+string.Join("\n",failed)+"\n백업 "+dir:""),e);
        }finally{foreach(var i in list)try{File.Delete(Temp(i));}catch(IOException){}}
    }

    public static Item[] Receipt(string dir){
        Require(string.Equals(Directory.GetParent(Path.GetFullPath(dir))?.FullName,Home,
            StringComparison.OrdinalIgnoreCase),"백업 목록에서 날짜별 폴더를 선택하세요.");
        var items=JsonSerializer.Deserialize<Item[]>(File.ReadAllBytes(Path.Combine(dir,"changes.json")))!;
        Require(items.Length>0 &&
            items.Select((i,n)=>i.Backup==$"{n:D3}.bak" && Path.IsPathFullyQualified(i.Path)).All(v=>v),
            "잘못된 백업 내역입니다.");

        return items;
    }

    public static string Restore(string dir)=>WithWriteLock(()=>RestoreLocked(dir));

    static string RestoreLocked(string dir){
        var items=Receipt(dir);
        if(items is [{After:Deleted} item]){
            if(ScenarioSource.UserFile(item.Path)){
                Require(!File.Exists(item.Path),"같은 번호의 시나리오가 이미 있습니다. 덮어쓰지 않습니다.");
                byte[] scenario=File.ReadAllBytes(Path.Combine(dir,item.Backup));
                Require(Hash(scenario)==item.Before,"시나리오 백업이 변경되었습니다.");
                StoryStore.Write(item.Path,scenario,null);

                return "";
            }

            string? root=Directory.GetParent(item.Path)?.Parent?.FullName;
            if(root==null || !int.TryParse(Path.GetFileNameWithoutExtension(item.Path),out int slot) ||
                item.Path!=UserBook.FileAt(root,slot))
                throw new InvalidDataException("각본 백업 경로가 잘못되었습니다.");

            Require(!File.Exists(item.Path),"이미 사용 중인 각본 칸입니다. 기존 각본을 덮어쓰지 않습니다.");
            var book=UserBook.Read(Path.Combine(dir,item.Backup),out var bytes);
            Require(Hash(bytes)==item.Before,"각본 백업이 변경되었습니다.");
            StoryStore.Validate(root,slot,book);
            StoryStore.Write(item.Path,bytes,null);

            return "";
        }

        Dictionary<string,byte[]> old=new(), now=new();
        foreach(var i in items){
            old[i.Path]=File.ReadAllBytes(Path.Combine(dir,i.Backup));
            now[i.Path]=File.ReadAllBytes(i.Path);
            Require(Hash(old[i.Path])==i.Before && Hash(now[i.Path])==i.After,
                "백업 이후 바뀐 파일이 있습니다. 복원을 중지했습니다.\n"+i.Path);
        }

        return Replace(old,now,()=>{});
    }
}
