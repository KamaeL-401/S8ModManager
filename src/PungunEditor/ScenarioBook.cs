namespace Wind;

internal enum ScenarioChoice{Number,Force,City,Status,Post,Officer,Rank,Kingdom,Alliance}
internal sealed record ScenarioField(string Name,int At,int Width,int Max,ScenarioChoice Choice=ScenarioChoice.Number,int Min=0);

// 시나리오 하나의 시작 상태를 편집한다.
// IF와 가상 시나리오는 번호마다 줄이 하나씩 있고, 사실 시나리오는 시작 날짜 이전의 마지막 연표 줄을 쓴다.
internal sealed partial class ScenarioBook
{
    internal static readonly ScenarioField Owner=new("세력",4,1,120,ScenarioChoice.Force),Corps=new("군단",5,1,8),
        Force=new("소속 세력",5,1,120,ScenarioChoice.Force),Place=new("있는 도시",6,1,255,ScenarioChoice.City),Status=new("신분",7,1,14,ScenarioChoice.Status);
    internal static readonly Dictionary<ScenarioTable,ScenarioField[]> Fields=new(){
        [ScenarioTable.Officer]=[Force,Place,Status,new("충성",8,1,100),new("계급",9,1,22),new("관직",16,1,250,ScenarioChoice.Post),
            new("무명",10,2,9999),new("문명",12,2,9999),new("악명",14,2,9999)],
        [ScenarioTable.City]=[Owner,Corps,new("인구",6,4,3000000),new("금",10,4,999999),new("군량",14,4,999999),new("병사",18,4,999999),
            new("치안",22,1,100),new("개발",23,2,9999),new("상업",25,2,9999),new("방어",29,2,9999),new("기술",27,2,2000)],
        [ScenarioTable.Force]=[new("관작",4,1,50,ScenarioChoice.Rank),new("국호",5,1,200,ScenarioChoice.Kingdom)],
        [ScenarioTable.Item]=[new("소유자",2,2,5200,ScenarioChoice.Officer)],
        [ScenarioTable.Diplomacy]=[new("세력",8,1,120,ScenarioChoice.Force),new("상대 세력",9,1,120,ScenarioChoice.Force),new("우호",7,1,100),
            new("협정",6,1,1,ScenarioChoice.Alliance),new("시작 연도",0,2,999),new("시작 월",2,1,12,Min:1),new("끝 연도",3,2,999),new("끝 월",5,1,12,Min:1)],
        [ScenarioTable.Marriage]=[new("남편",4,2,5200,ScenarioChoice.Officer),new("아내",6,2,5200,ScenarioChoice.Officer),new("시작 연도",0,2,999),new("끝 연도",2,2,999)],
        [ScenarioTable.Enemy]=[new("장수",0,2,5200,ScenarioChoice.Officer),new("원수",2,2,5200,ScenarioChoice.Officer),
            new("살해된 장수",4,2,5200,ScenarioChoice.Officer),new("끝 연도",6,2,999)]};
    internal static bool Listed(ScenarioTable table)=>table is ScenarioTable.Diplomacy or ScenarioTable.Marriage or ScenarioTable.Enemy;
    const int NativeCityRows=1740;

    readonly byte[] original;
    internal ScenarioFile File {get;}
    internal ScenarioSource Source {get;}
    internal ScenarioEntry Entry {get;}
    readonly Dictionary<(ScenarioTable,int),int> rows=[];
    readonly Stack<byte[]> undo=new();
    // 새로 만든 줄은 장수나 세력을 고르기 전에도 목록에 보인다.
    readonly HashSet<(ScenarioTable,int)> added=[];
    internal bool Fact=>Entry.Fact;
    internal string Name="",Description="";
    internal int[] Heroes {get;}
    readonly string firstName="",firstDescription="";
    readonly int[] firstHeroes;

    internal ScenarioBook(ScenarioSource source,ScenarioEntry entry)
    {
        Require(entry.Error==null,entry.Error??"");
        Source=source;Entry=entry;
        original=System.IO.File.ReadAllBytes(source.PathOf(entry.File));
        File=new(original);
        Name=firstName=entry.Name;
        if(System.IO.File.Exists(source.DescriptionPath) && entry.Text is >0 and <1000)
            Description=ScenarioText.Description(System.IO.File.ReadAllBytes(source.DescriptionPath),U(File.Info[entry.Slot],15));
        if(entry.User && File.Text is {} text)Description=text.Description;
        firstDescription=Description;
        Heroes=[..Enumerable.Range(0,3).Select(i=>U(File.Info[entry.Slot],72+10*i) is var id && id==0xFFFF?0:id)];
        firstHeroes=[..Heroes];
        Index();
    }

    // 번호와 날짜 칸의 자리. 표마다 앞부분의 배치가 다르다.
    static (int Id,int Wide,int Year,int Month) Layout(ScenarioTable table)=>table switch{
        ScenarioTable.Officer=>(0,2,2,4),ScenarioTable.Item=>(0,2,4,6),_=>(0,1,1,3)};
    static int IdOf(ScenarioTable table,ReadOnlySpan<byte> row)=>Layout(table).Wide==1?row[0]:row[0]|row[1]<<8;
    static int DateOf(ScenarioTable table,ReadOnlySpan<byte> row){var at=Layout(table);return (row[at.Year]|row[at.Year+1]<<8)*16+row[at.Month];}
    static void Stamp(ScenarioTable table,Span<byte> row,int id,int date)
    {
        var at=Layout(table);
        if(at.Wide==1)row[0]=(byte)id;else ScenarioFile.Word(row,0,id);
        ScenarioFile.Word(row,at.Year,date/16);row[at.Month]=(byte)(date%16);
    }
    static int Slot(ScenarioTable table,int id)=>table!=ScenarioTable.Officer?id-1:id is >=1 and <=1000?id-1:id is >=5001 and <=5200?id-4001:-1;

    IEnumerable<(ScenarioTable Table,int Id,(int From,int To) Range)> Known()=>
        Source.People.Values.Select(p=>(ScenarioTable.Officer,p.Id,p.Rows))
        .Concat(Source.Towns.Select(t=>(ScenarioTable.City,t.Id,t.Id<=ScenarioSource.NativeCities?t.Rows:(NativeCityRows,ScenarioFile.Count(ScenarioTable.City)-1))))
        .Concat(Source.Forces.Select(f=>(ScenarioTable.Force,f.Key,f.Value.Rows)))
        .Concat(Source.Items.Select(i=>(ScenarioTable.Item,i.Key,i.Value.Rows)));
    void Index()
    {
        rows.Clear();lords=null;
        foreach(var (table,id,range) in Known())
        {
            int row=Fact?RowAt(table,id,range,Entry.Date):Slot(table,id);
            if(row>=0 && IdOf(table,File.Row(table,row))==id)rows[(table,id)]=row;
        }
    }
    int RowAt(ScenarioTable table,int id,(int From,int To) range,int date)
    {
        if(range.From<0)return -1;
        for(int i=Math.Min(range.To,ScenarioFile.Count(table)-1);i>=range.From;i--)
        {
            var row=File.Row(table,i);
            if(IdOf(table,row)==id && DateOf(table,row)<=date)return i;
        }
        return -1;
    }

    // 목록 표는 줄 번호, 나머지 표는 장수·도시·세력·명품 번호를 쓴다.
    internal int[] Ids(ScenarioTable table)=>table switch{
        ScenarioTable.City=>[..Source.Towns.Select(t=>t.Id)],
        ScenarioTable.Force=>[..rows.Keys.Where(k=>k.Item1==table).Select(k=>k.Item2).Where(f=>Lord(f)!=0 || Source.Towns.Any(t=>Get(ScenarioTable.City,t.Id,Owner)==f)).Order()],
        ScenarioTable.Officer or ScenarioTable.Item=>[..rows.Keys.Where(k=>k.Item1==table).Select(k=>k.Item2).Order()],
        _=>[..Enumerable.Range(0,ScenarioFile.Count(table)).Where(i=>added.Contains((table,i)) || !Blank(table,i))]};
    bool Blank(ScenarioTable table,int row)
    {
        var b=File.Row(table,row);
        return (table switch{ScenarioTable.Diplomacy=>b[8..10],ScenarioTable.Marriage=>b[4..8],_=>b[..6]}).IndexOfAnyExcept((byte)0)<0;
    }
    int RowOf(ScenarioTable table,int id)=>Listed(table)?id:rows.GetValueOrDefault((table,id),-1);
    internal bool HasRow(ScenarioTable table,int id)=>RowOf(table,id)>=0;
    static int Read(ReadOnlySpan<byte> row,ScenarioField f)
    {
        int value=0;
        for(int i=f.Width-1;i>=0;i--)value=value<<8|row[f.At+i];
        return value;
    }
    internal int Get(ScenarioTable table,int id,ScenarioField field)
    {
        int row=RowOf(table,id);
        if(row>=0)return Read(File.Row(table,row),field);
        // 기록이 없는 추가 도시는 풍운 모드가 주인 없이 이웃 도시의 내정값으로 채운다.
        int donor=table==ScenarioTable.City && field.At is 6 or >=22?Source.Towns[id-1].Donor:0;
        return donor>0 && donor!=id?Get(table,donor,field):0;
    }
    internal bool Changed(ScenarioTable table,int id)
    {
        int row=RowOf(table,id);
        return row>=0 && !File.Row(table,row).SequenceEqual(File.CleanRow(table,row));
    }
    internal bool Dirty=>File.Changed || Name!=firstName || Description!=firstDescription || !Heroes.SequenceEqual(firstHeroes);

    // 여러 값을 바꾸는 동작 하나를 한 번에 되돌릴 수 있게 묶는다.
    internal void Edit(Action action)
    {
        var before=File.Snapshot();
        try{action();}
        catch{File.Restore(before);Index();throw;}
        if(!File.Data.AsSpan().SequenceEqual(before))undo.Push(before);
    }
    internal bool Undo()
    {
        if(!undo.TryPop(out var before))return false;
        File.Restore(before);added.Clear();Index();
        return true;
    }

    internal void Set(ScenarioTable table,int id,ScenarioField field,int value)
    {
        if(value==Get(table,id,field))return;
        Require(value>=field.Min && value<=field.Max && (field.Choice!=ScenarioChoice.City || value<=Source.Towns.Length),$"{field.Name}: {field.Min} ~ {field.Max:N0} 범위로 입력하세요.");
        if(!HasRow(table,id))
        {
            Require(table==ScenarioTable.City && id>ScenarioSource.NativeCities,"이 시나리오에 기록이 없는 항목입니다.");
            AddCity(id);
        }
        Write(File.Row(table,RowOf(table,id)),field,value);
        lords=null;
        // 주인이 생긴 도시는 1~8 군단에 속해야 한다. 그 밖이면 게임이 소속 장수를 재야로 돌린다.
        if(table==ScenarioTable.City && field==Owner && value>0 && Get(table,id,Corps) is <1 or >8)Set(table,id,Corps,1);
    }
    static void Write(Span<byte> row,ScenarioField f,int value){for(int i=0;i<f.Width;i++)row[f.At+i]=(byte)(value>>8*i);}

    // 도시 주인을 바꾸고, 원하면 그 도시에 있던 옛 세력 장수도 함께 옮긴다. 군주는 자리를 지킨다.
    internal void SetOwner(int city,int force,bool withOfficers)
    {
        int old=Get(ScenarioTable.City,city,Owner);
        if(old==force)return;
        Set(ScenarioTable.City,city,Owner,force);
        if(!withOfficers || old==0)return;
        foreach(int id in Ids(ScenarioTable.Officer))
        {
            if(Get(ScenarioTable.Officer,id,Place)!=city || Get(ScenarioTable.Officer,id,Force)!=old || Get(ScenarioTable.Officer,id,Status) is <2 or >7)continue;
            SetForce(id,force);
            Set(ScenarioTable.Officer,id,Status,force==0?10:7);
        }
    }

    // 세력을 바꾸면 신분도 맞춘다. 세력이 없는데 일반 장수이거나 그 반대면 게임이 장수를 잘못 다룬다.
    internal void SetForce(int id,int force)
    {
        Set(ScenarioTable.Officer,id,Force,force);
        int status=Get(ScenarioTable.Officer,id,Status);
        if(force>0 && status>=10)Set(ScenarioTable.Officer,id,Status,7);
        if(force==0 && status<10){Set(ScenarioTable.Officer,id,Status,10);Set(ScenarioTable.Officer,id,Fields[ScenarioTable.Officer][5],0);}
    }

    // 장수를 도시로 옮긴다. 주인이 다른 도시로 가거나 데려오면 그 도시의 세력에 들어간다.
    internal void Move(int id,int city,bool join)
    {
        int force=Get(ScenarioTable.Officer,id,Force),owner=Get(ScenarioTable.City,city,Owner),status=Get(ScenarioTable.Officer,id,Status);
        Require(status is not (1 or 8) || owner==force,$"{Source.PersonName(id)}: 군주는 자기 세력의 도시로만 옮길 수 있습니다.");
        Set(ScenarioTable.Officer,id,Place,city);
        if(owner==force || force==0 && !join)return;
        SetForce(id,owner);
        Set(ScenarioTable.Officer,id,Status,owner==0?10:7);
    }

    // 추가 도시 줄은 원작이 쓰지 않는 자리에 둔다. IF와 가상은 도시 번호 순서, 사실 연표는 1740번 뒤의 빈 줄이다.
    void AddCity(int id)
    {
        int donor=Source.Towns[id-1].Donor;
        var row=new byte[ScenarioFile.Size(ScenarioTable.City)];
        if(HasRow(ScenarioTable.City,donor))File.Row(ScenarioTable.City,RowOf(ScenarioTable.City,donor)).CopyTo(row);
        row.AsSpan(4,2).Clear();row.AsSpan(10,12).Clear();
        Stamp(ScenarioTable.City,row,id,Entry.Date);
        if(!Fact)row.CopyTo(File.Row(ScenarioTable.City,id-1));
        else ArrangeAdded(list=>[..list,row]);
        Index();
    }
    internal void RemoveCity(int id)
    {
        if(id<=ScenarioSource.NativeCities || !HasRow(ScenarioTable.City,id))return;
        if(!Fact)File.Row(ScenarioTable.City,id-1).Clear();
        else ArrangeAdded(list=>[..list.Where(r=>r[0]!=id || DateOf(ScenarioTable.City,r)!=DateOf(ScenarioTable.City,File.Row(ScenarioTable.City,rows[(ScenarioTable.City,id)])))]);
        Index();
    }
    void ArrangeAdded(Func<List<byte[]>,List<byte[]>> change)
    {
        int end=ScenarioFile.Count(ScenarioTable.City);
        var list=change([..Enumerable.Range(NativeCityRows,end-NativeCityRows).Select(i=>File.Row(ScenarioTable.City,i).ToArray()).Where(r=>r[0]!=0)]);
        Require(list.Count<=end-NativeCityRows,$"사실 연표에 넣을 수 있는 추가 도시 기록은 {end-NativeCityRows}줄까지입니다.");
        list=[..list.OrderBy(r=>r[0]).ThenBy(r=>DateOf(ScenarioTable.City,r))];
        for(int i=NativeCityRows;i<end;i++)
        {
            var row=File.Row(ScenarioTable.City,i);
            row.Clear();
            if(i-NativeCityRows<list.Count)list[i-NativeCityRows].CopyTo(row);
        }
    }

    internal int Add(ScenarioTable table)
    {
        int row=Enumerable.Range(0,ScenarioFile.Count(table)).FirstOrDefault(i=>!added.Contains((table,i)) && Blank(table,i),-1);
        Require(row>=0,"기록을 더 추가할 수 없습니다.");
        added.Add((table,row));
        var b=File.Row(table,row);
        b.Clear();
        if(table==ScenarioTable.Diplomacy){ScenarioFile.Word(b,0,Entry.Year);b[2]=(byte)Entry.Month;ScenarioFile.Word(b,3,500);b[5]=12;b[7]=50;}
        else if(table==ScenarioTable.Marriage){ScenarioFile.Word(b,0,Entry.Year);ScenarioFile.Word(b,2,500);}
        else ScenarioFile.Word(b,6,500);
        return row;
    }
    internal void Delete(ScenarioTable table,int row)
    {
        added.Remove((table,row));
        var b=File.Row(table,row);
        b.Clear();
        if(table==ScenarioTable.Diplomacy){ScenarioFile.Word(b,3,500);b[5]=12;}
    }

    // 세력마다 군주나 두령 한 명. 본문이 바뀌면 다시 찾는다.
    Dictionary<int,int>? lords;
    internal int Lord(int force)=>(lords??=FindLords()).GetValueOrDefault(force);
    Dictionary<int,int> FindLords()=>Ids(ScenarioTable.Officer)
        .Where(id=>Get(ScenarioTable.Officer,id,Force)>0 && Get(ScenarioTable.Officer,id,Status) is 1 or 8)
        .GroupBy(id=>Get(ScenarioTable.Officer,id,Force)).ToDictionary(g=>g.Key,g=>g.Min());
    internal string ForceName(int force)=>force==0?"없음":Lord(force) is >0 and int id?$"{Source.PersonName(id)} 세력":$"세력 {force}";

    internal string RowName(ScenarioTable table,int id)=>table switch{ScenarioTable.Officer=>Source.PersonName(id),ScenarioTable.City=>Source.TownName(id),
        ScenarioTable.Force=>ForceName(id),ScenarioTable.Item=>Source.Items[id].Name,_=>$"{id+1}"};
    internal string Describe(ScenarioField field,int value)=>field.Choice switch{
        ScenarioChoice.Force=>ForceName(value),ScenarioChoice.City=>Source.TownName(value),ScenarioChoice.Officer=>Source.PersonName(value),
        ScenarioChoice.Status=>value<Source.Statuses.Length?Source.Statuses[value]:$"{value}",
        ScenarioChoice.Post=>value==0?"없음":Source.Name(21004+value),ScenarioChoice.Rank=>value==0?"없음":Source.Name(15235+value),
        ScenarioChoice.Kingdom=>value==0?"없음":Source.Name(14421+value),ScenarioChoice.Alliance=>value==1?"동맹":value==0?"없음":$"{value}",
        _=>value.ToString("N0")};
    internal IEnumerable<(int Value,string Text)> Choices(ScenarioField field)
    {
        int count=field.Choice==ScenarioChoice.City?Source.Towns.Length:field.Max;
        var all=Enumerable.Range(0,count+1).Select(i=>(Value:i,Text:Describe(field,i)));
        // 살아 있는 세력을 앞에 둔다. 빈 세력은 새 군주를 세울 때 쓴다.
        return field.Choice switch{
            ScenarioChoice.Force=>all.OrderBy(c=>c.Value==0?0:Lord(c.Value)!=0?1:2).ThenBy(c=>c.Value),
            ScenarioChoice.Status=>all.Skip(1),
            ScenarioChoice.Post or ScenarioChoice.Rank or ScenarioChoice.Kingdom=>all.Where(c=>c.Text.Length>0),
            _=>all};
    }

    // 사실 연표의 같은 줄을 쓰는 다른 시나리오. 고친 값이 그 시나리오에도 이어진다.
    internal ScenarioEntry[] Sharing(ScenarioTable table,int id)
    {
        if(!Fact || Listed(table) || !HasRow(table,id))return [];
        var range=Known().First(k=>k.Table==table && k.Id==id).Range;
        int row=RowOf(table,id);
        return [..Source.Entries.Where(e=>e.Fact && e!=Entry && RowAt(table,id,range,e.Date)==row)];
    }
}
