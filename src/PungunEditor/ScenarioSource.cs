using System.Buffers.Binary;

namespace Wind;

internal sealed record ScenarioEntry(int File,int Slot,int Type,int Year,int Month,string Name,int Text,
    string? Error=null)
{
    internal const int FirstUser=300,LastUser=470;
    // 사실 시나리오는 파일 하나의 연표를 날짜로 골라 쓴다.
    internal bool Fact=>File==0;
    internal bool User=>File is >=FirstUser and <=LastUser;

    // 추가 콘텐츠는 내용을 다른 파일로 옮기지 않는다.
    internal bool Purchased=>File is (>=101 and <=150) or (>=221 and <=255);
    internal bool Listed {get;init;}
    internal int Date=>Year*16+Month;
}

// 모든 시나리오가 함께 쓰는 이름, 장수, 도시, 세력, 명품 자료와 시나리오 목록.
internal sealed class ScenarioSource
{
    internal sealed record Person(int Id,string Name,int Face,int Family,int Given,int Style,int Birth,int Death,
        (int From,int To) Rows);
    internal sealed record Town(int Id,string Name,(int From,int To) Rows,int Donor);
    internal const int NativeCities=51;

    // 이름 번호 1000 이상은 추가 콘텐츠의 글 파일에 있어 여기서 읽을 수 없다.
    static readonly Dictionary<int,string> purchased=
        new(){[1001]="여걸집결",[2001]="한의 충신 여기에 있노라",[3001]="거침없이 휩쓰는 호랑이와 늑대",
        [4001]="삼국호장, 격돌!",[5001]="맹호비장 진군 중원",[5003]="사국지",[5005]="삼의 삼국지"};

    readonly string[] names;
    internal string Root {get;}
    internal Dictionary<int,Person> People {get;}=[];
    internal Town[] Towns {get;}

    internal Dictionary<int,(int Color,(int From,int To) Rows)> Forces {get;}=[];
    internal Dictionary<int,(string Name,(int From,int To) Rows)> Items {get;}=[];
    internal string[] Statuses {get;}
    internal ScenarioEntry[] Entries {get;private set;}=[];

    internal ScenarioSource(string root)
    {
        Root=Path.GetFullPath(root);
        names=Workspace.Names(Root);
        var b=Payload(new Document(Path.Combine(Root,"0010_PK","fixdata.bin")),false);
        var tables=Workspace.FixedOffsets(b);
        IEnumerable<int> Rows(int table,int size)=>
            Enumerable.Range(1,Math.Max(0,I(b,tables[table]-4)-1)).Select(i=>tables[table]+i*size);
        (int,int) Range(int at)=>((short)U(b,at),(short)U(b,at+2));
        foreach(int at in Rows(1,65))
            if(U(b,at)!=0 && b.AsSpan(at+18,5).IndexOfAnyExcept((byte)0)>=0)
                People[U(b,at)]=
                new(U(b,at),Name(U(b,at+2))+Name(U(b,at+4)),U(b,at+8),U(b,at+2),U(b,at+4),U(b,at+6),U(b,at+13),
                    U(b,at+15),Range(at+58));

        var towns=Rows(6,29).Where(at=>b[at] is >0 and <=NativeCities)
            .Select(at=>new Town(b[at],Name(9026+U(b,at+1)),Range(at+24),0)).OrderBy(t=>t.Id).ToList();
        Require(towns.Count==NativeCities,"원작 도시 표의 구조가 다릅니다.");
        towns.AddRange(Added());
        Towns=[..towns];
        foreach(int at in Rows(16,52))if(b[at] is >0 and <=120)Forces[b[at]]=(b[at+1],Range(at+48));
        foreach(int at in Rows(22,24))if(U(b,at)!=0 && Name(9253+U(b,at+2)) is {Length:>0} item)
            Items[U(b,at)]=(item,Range(at+20));
        Statuses=[..Enumerable.Range(0,15)
            .Select(i=>i switch{0=>"없음",4=>"세력 군사",5=>"군단 군사",6=>"도시 군사",_=>Name(19399+i)})];
        Refresh();
    }

    // 풍운 모드가 있으면 더한 도시를 52번부터 잇는다. 번호는 설정 파일의 순서다.
    IEnumerable<Town> Added()
    {
        string path=Path.Combine(Root,"scripts/mods/s8.pungun/cities.json");
        if(!File.Exists(path))return [];

        using var json=JsonDocument.Parse(File.ReadAllBytes(path));
        return [..json.RootElement.GetProperty("cities").EnumerateArray()
            .Select((city,i)=>new Town(NativeCities+1+i,city.GetProperty("name").GetString()!,(-1,-1),
            city.TryGetProperty("statsFrom",out var donor)?donor.GetInt32():0))];
    }

    internal string Name(int id)=>id>=0 && id<names.Length?names[id]:"";
    internal string PersonName(int id)=>id==0?"없음":People.TryGetValue(id,out var p)?p.Name:$"번호 {id}";
    internal string TownName(int id)=>id==0?"없음":id<=Towns.Length?Towns[id-1].Name:$"번호 {id}";
    internal string PathOf(int file)=>Path.Combine(Root,"0010_PK",$"scenario{file:D3}.bin");
    internal static bool UserFile(string path)=>
        Path.GetFileName(Path.GetDirectoryName(path))=="0010_PK"
        && Path.GetFileNameWithoutExtension(path) is {Length:11} name
        && name.StartsWith("scenario",StringComparison.Ordinal) && int.TryParse(name[8..],out int number)
        && number is >=ScenarioEntry.FirstUser and <=ScenarioEntry.LastUser;
    internal string NamePath=>Path.Combine(Root,"0001_PK_KR","data_msg.bin");
    internal string DescriptionPath=>Path.Combine(Root,"0001_PK_KR","GameMsg.bin");

    internal void Refresh()
    {
        Workspace.Names(Root).CopyTo(names,0);
        var list=new List<ScenarioEntry>();

        foreach(string path in Directory.EnumerateFiles(Path.Combine(Root,"0010_PK"),"scenario???.bin").Order())
        {
            if(!int.TryParse(Path.GetFileNameWithoutExtension(path)[8..],out int number))continue;
            try{list.AddRange(Read(number,new ScenarioFile(File.ReadAllBytes(path))));}
            catch(Exception e)when(e is IOException or InvalidDataException or UnauthorizedAccessException)
            {
                list.Add(new(number,-1,0,0,0,$"시나리오 {number:D3}",0,e.Message));
            }
        }

        Entries=[..list];
    }

    IEnumerable<ScenarioEntry> Read(int number,ScenarioFile file)
    {
        ScenarioEntry Entry(int slot,string? name,bool listed)
        {
            var b=file.Info[slot];
            int text=U(b,7);
            name??=text>=1000?purchased.GetValueOrDefault(text,$"추가 시나리오 {number:D3}")
                :Name(ScenarioText.Names+text);

            return new(number,slot,b[69],U(b,4),b[6],name,text){Listed=listed};
        }

        if(number==0)
            return Enumerable.Range(0,ScenarioFile.InfoCount)
            .Where(i=>ScenarioFile.Valid(file.Info[i]) && U(file.Info[i],7)!=0 && file.Info[i][69]==1
                && U(file.Info[i],11)==0).Select(i=>Entry(i,null,true));

        int main=file.MainSlot();
        if(main<0)return [];

        int id=U(file.Info[main],7);
        if(number is <ScenarioEntry.FirstUser or >ScenarioEntry.LastUser)return [Entry(main,null,true)];

        // 다른 도구나 무결성 검사가 글 파일을 되돌리면 파일의 이름과 메뉴의 이름이 달라진다.
        string shown=id>0?Name(ScenarioText.Names+id):"";
        return [Entry(main,file.Text?.Name??shown,shown.Length>0 && (file.Text==null || file.Text.Name==shown))];
    }
}
