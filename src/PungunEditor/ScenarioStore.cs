namespace Wind;

// 시나리오 저장과 유저 시나리오 파일 다루기.
internal sealed partial class ScenarioBook
{
    const int InfoText=7,InfoFile=11,InfoDescription=15,InfoColors=17,InfoHeroes=72,NoOwner=255;

    internal static void CheckText(string name,string description)
    {
        Require(name.Trim().Length>0,"시나리오 이름을 입력하세요.");
        Require(name.Length<=23,"시나리오 이름은 23자까지입니다.");
        string[] lines=ScenarioText.Visible(description).Split('\n');
        Require(lines.Length<=6 && lines.All(l=>l.Length<=33) && lines.Sum(l=>l.Length)<=200,"설명은 6줄, 한 줄 33자, 모두 200자까지입니다.");
        Require(!(name+description).Any(c=>c<' ' && c!='\n'),"이름이나 설명에 쓸 수 없는 글자가 있습니다.");
    }

    // 저장하면 백업 위치를 돌려준다. 신분을 자동으로 고친 장수는 fixedOfficers에 담는다.
    internal string Save(out int[] fixedOfficers)
    {
        if(Check().FirstOrDefault(f=>f.Blocks) is {} wrong)throw new InvalidDataException(wrong.Text);
        if(Entry.User)CheckText(Name,Description);
        var before=File.Snapshot();
        byte[][] info=[..File.Info.Select(b=>(byte[])b.Clone())];
        try{
            fixedOfficers=Fact?[]:Finish();
            Paint();
            WriteHeroes(File.Info[Entry.Slot],Source,Heroes,firstHeroes);
            var next=new Dictionary<string,byte[]>();
            var previous=new Dictionary<string,byte[]>{[Source.PathOf(Entry.File)]=original};
            if(Entry.User && (Name!=firstName || Description!=firstDescription))
            {
                File.Text=new(Name,Description,File.Text?.Rest??[]);
                if(Entry.Listed)PutMenu(Source,Entry.Text,Name,Description,next,previous);
            }
            next[Source.PathOf(Entry.File)]=File.Encode();
            return Transactions.WithWriteLock(()=>Transactions.Replace(next,previous,()=>{}));
        }catch{
            File.Restore(before);Index();
            for(int i=0;i<info.Length;i++)info[i].CopyTo(File.Info[i],0);
            throw;
        }
    }
    // 소속이 바뀐 장수의 기록 날짜는 새 세력에 들어간 날이다. 게임이 이 날짜로 근무 기간을 센다.
    int[] Finish()
    {
        var changes=LeaderChanges();
        foreach(var (id,status) in changes)Set(ScenarioTable.Officer,id,Status,status);
        foreach(var ((table,id),row) in rows)
            if(table==ScenarioTable.Officer && Read(File.Row(table,row),Force)!=Read(File.CleanRow(table,row),Force))
                Stamp(table,File.Row(table,row),id,Entry.Date);
        return [..changes.Keys];
    }
    // 시나리오를 고르는 화면의 지도 색. 원작 도시 51곳만 자리가 있다.
    void Paint()
    {
        foreach(var entry in Fact?Source.Entries.Where(e=>e.Fact && e.Error==null):[Entry])
            foreach(var town in Source.Towns.Take(ScenarioSource.NativeCities))
            {
                int row=Fact?RowAt(ScenarioTable.City,town.Id,town.Rows,entry.Date):RowOf(ScenarioTable.City,town.Id);
                if(row<0 || Read(File.Row(ScenarioTable.City,row),Owner)==Read(File.CleanRow(ScenarioTable.City,row),Owner))continue;
                File.Info[entry.Slot][InfoColors+town.Id-1]=ColorOf(Source,Read(File.Row(ScenarioTable.City,row),Owner));
            }
    }
    static byte ColorOf(ScenarioSource source,int force)=>(byte)(source.Forces.TryGetValue(force,out var f)?f.Color:NoOwner);
    static void WriteHeroes(byte[] info,ScenarioSource source,int[] heroes,int[]? before=null)
    {
        for(int i=0;i<heroes.Length;i++)
        {
            if(before!=null && heroes[i]==before[i])continue;
            var p=heroes[i]>0?source.People[heroes[i]]:null;
            int[] values=p==null?[0,0xFFFF,0,0,0]:[p.Id,p.Face,p.Family,p.Given,p.Style];
            for(int k=0;k<values.Length;k++)ScenarioFile.Word(info,InfoHeroes+10*i+2*k,values[k]);
        }
    }

    static void PutMenu(ScenarioSource source,int number,string name,string description,Dictionary<string,byte[]> next,Dictionary<string,byte[]> previous)
    {
        byte[] names=System.IO.File.ReadAllBytes(source.NamePath),texts=System.IO.File.ReadAllBytes(source.DescriptionPath);
        previous[source.NamePath]=names;previous[source.DescriptionPath]=texts;
        next[source.NamePath]=ScenarioText.SetNames(names,new Dictionary<int,string>{[ScenarioText.Names+number]=name});
        next[source.DescriptionPath]=ScenarioText.SetDescriptions(texts,new Dictionary<int,string>{[number]=description});
    }

    // 유저 시나리오는 비어 있는 이름 번호를 받아야 게임 메뉴에 나온다.
    internal static void Show(ScenarioSource source,ScenarioEntry entry,bool show)=>Transactions.WithWriteLock(()=>{
        Require(entry.User && entry.Error==null,"유저 시나리오만 켜고 끌 수 있습니다.");
        if(entry.Listed==show)return 0;
        string path=source.PathOf(entry.File);
        byte[] bytes=System.IO.File.ReadAllBytes(path);
        var file=new ScenarioFile(bytes);
        var info=file.Info[entry.Slot];
        var next=new Dictionary<string,byte[]>();
        var previous=new Dictionary<string,byte[]>{[path]=bytes};
        var story=StoryOf(source,entry,file);
        file.Text=story;
        int number=0;
        if(show)
        {
            byte[] texts=System.IO.File.ReadAllBytes(source.DescriptionPath);
            number=ScenarioText.Slots.Prepend(entry.Text).FirstOrDefault(n=>ScenarioText.Slots.Contains(n) && source.Name(ScenarioText.Names+n)=="" && ScenarioText.Description(texts,n)=="");
            Require(number>0,$"게임에 켜 둘 수 있는 유저 시나리오는 {ScenarioText.Slots.Length}개까지입니다. 쓰지 않는 시나리오를 먼저 끄세요.");
            PutMenu(source,number,story.Name,story.Description,next,previous);
        }
        else if(ScenarioText.Slots.Contains(entry.Text))PutMenu(source,entry.Text,"","",next,previous);
        ScenarioFile.Word(info,InfoText,number);ScenarioFile.Word(info,InfoDescription,number);
        next[path]=file.Encode();
        Transactions.Replace(next,previous,()=>{});
        source.Refresh();
        return 0;
    });
    static ScenarioFile.Story StoryOf(ScenarioSource source,ScenarioEntry entry,ScenarioFile file)=>file.Text
        ??new(entry.Name.Length>0?entry.Name:$"유저 시나리오 {entry.File}",
            entry.Listed?ScenarioText.Description(System.IO.File.ReadAllBytes(source.DescriptionPath),U(file.Info[entry.Slot],InfoDescription)):"",[]);

    internal static string Delete(ScenarioSource source,ScenarioEntry entry)
    {
        Require(entry.User,"유저 시나리오만 지울 수 있습니다.");
        if(entry.Error==null)Show(source,entry,false);
        string path=source.PathOf(entry.File);
        string backup=Transactions.WithWriteLock(()=>Transactions.DeleteFile(path,$"scenario-{entry.File}",System.IO.File.ReadAllBytes(path)));
        source.Refresh();
        return backup;
    }
    internal static byte[] Export(ScenarioSource source,ScenarioEntry entry)
    {
        Require(entry.User && entry.Error==null,"유저 시나리오만 내보낼 수 있습니다.");
        var file=new ScenarioFile(System.IO.File.ReadAllBytes(source.PathOf(entry.File)));
        file.Text=StoryOf(source,entry,file);
        ScenarioFile.Word(file.Info[entry.Slot],InfoText,0);ScenarioFile.Word(file.Info[entry.Slot],InfoDescription,0);
        return file.Encode();
    }
    internal static int Import(ScenarioSource source,byte[] bytes)
    {
        var file=new ScenarioFile(bytes);
        int slot=file.MainSlot();
        Require(slot>=0 && file.Info[slot][69] is 2 or 3,"유저 시나리오 파일이 아닙니다.");
        file.Text??=new("받은 시나리오","",[]);
        int wanted=U(file.Info[slot],InfoFile);
        return AddFile(source,file,slot,wanted is >=ScenarioEntry.FirstUser and <=ScenarioEntry.LastUser && !System.IO.File.Exists(source.PathOf(wanted))?wanted:0);
    }
    static int AddFile(ScenarioSource source,ScenarioFile file,int slot,int number)
    {
        if(number==0)number=Enumerable.Range(ScenarioEntry.FirstUser+1,ScenarioEntry.LastUser-ScenarioEntry.FirstUser).FirstOrDefault(n=>!System.IO.File.Exists(source.PathOf(n)));
        Require(number>0,"유저 시나리오 파일 번호가 모두 차 있습니다.");
        var info=file.Info[slot];
        ScenarioFile.Word(info,InfoFile,number);ScenarioFile.Word(info,70,number-215);
        ScenarioFile.Word(info,InfoText,0);ScenarioFile.Word(info,InfoDescription,0);
        info[13]=0;
        Transactions.WithWriteLock(()=>StoryStore.Write(source.PathOf(number),file.Encode(),null));
        source.Refresh();
        return number;
    }
}
