namespace Wind;

// 저장 전 정리와 검사. 규칙은 「8리 유저시나리오 생성기 1.2」의 지휘 자리 정리와 저장 전 검사를 따른다.
internal sealed partial class ScenarioBook
{
    internal sealed record Finding(string Text,ScenarioTable Table,int Id,bool Blocks);
    const int Lordship=1,Marshal=2,Governor=3,Common=7,Chief=8,Comrade=9,Unborn=12,Dead=13;
    int Officer(int id,ScenarioField field)=>Get(ScenarioTable.Officer,id,field);
    int City(int id,ScenarioField field)=>Get(ScenarioTable.City,id,field);
    // 다른 세력의 도시에 있는 장수는 게임이 그 도시 세력의 일반으로 바꾸므로 지휘 자리로 세지 않는다.
    bool Serving(int id)=>Officer(id,Force) is >0 and int force && Officer(id,Place) is >0 and int city && city<=Source.Towns.Length && City(city,Owner)==force && Officer(id,Status) is >=1 and <=9;

    // 한 자리에 지휘관이 셋 이상이면 게임이 다른 도시의 장수까지 강등하고 멈출 수 있다. 미리 한 명만 남긴다.
    internal Dictionary<int,int> LeaderChanges()
    {
        var status=Ids(ScenarioTable.Officer).ToDictionary(id=>id,id=>Officer(id,Status));
        var changes=new Dictionary<int,int>();
        void Change(int id,int to){if(status[id]!=to)changes[id]=status[id]=to;}
        int[] served=[..status.Keys.Where(Serving)];
        foreach(var group in status.Keys.Where(id=>Officer(id,Force)>0 && status[id] is Lordship or Chief).GroupBy(id=>Officer(id,Force)).ToArray())
        {
            int keep=group.FirstOrDefault(Serving,group.First());
            foreach(int id in group)if(id!=keep)Change(id,status[id]==Chief?Comrade:Marshal);
        }
        foreach(var group in served.Where(id=>status[id] is Lordship or Marshal).GroupBy(id=>(Officer(id,Force),City(Officer(id,Place),Corps))).ToArray())
        {
            int keep=group.FirstOrDefault(id=>status[id]==Lordship,group.First());
            foreach(int id in group)if(id!=keep)Change(id,Governor);
        }
        foreach(var group in served.Where(id=>status[id] is >=Lordship and <=Governor).GroupBy(id=>Officer(id,Place)).ToArray())
        {
            int keep=group.MinBy(id=>status[id]);
            foreach(int id in group)if(id!=keep)Change(id,Common);
        }
        // 지휘관이 한 명도 없는 군단은 게임이 지우고 소속 장수를 재야로 돌린다.
        foreach(var group in served.GroupBy(id=>(Officer(id,Force),City(Officer(id,Place),Corps))).ToArray())
        {
            if(group.Any(id=>status[id] is >=Lordship and <=Governor))continue;
            int next=group.FirstOrDefault(id=>status[id] is >=4 and <=Common);
            if(next!=0)Change(next,Governor);
        }
        return changes;
    }

    internal List<Finding> Check()
    {
        var list=new List<Finding>();
        void Add(string text,ScenarioTable table,int id,bool blocks=false)=>list.Add(new(text,table,id,blocks));
        int[] people=Ids(ScenarioTable.Officer);
        var forces=people.Select(id=>Officer(id,Force)).Concat(Source.Towns.Select(t=>City(t.Id,Owner))).Where(f=>f>0).ToHashSet();
        foreach(int force in forces.Order())if(Lord(force)==0)
            Add($"세력 {force}: 군주나 두령이 없습니다. 게임을 시작하면 이 세력은 사라집니다.",ScenarioTable.Force,force);
        foreach(int id in people)
        {
            int force=Officer(id,Force),city=Officer(id,Place),status=Officer(id,Status);
            string name=$"{Source.PersonName(id)} ({id})";
            if(status is >=1 and <=9 && force==0)Add($"{name}: 신분이 {Source.Statuses[status]}인데 세력이 없습니다.",ScenarioTable.Officer,id,Changed(ScenarioTable.Officer,id));
            else if(status is >=1 and <=7 && city==0)Add($"{name}: 세력에 속했는데 있는 도시가 없습니다.",ScenarioTable.Officer,id,Changed(ScenarioTable.Officer,id));
            else if(status is >=1 and <=7 && city<=Source.Towns.Length && City(city,Owner)!=force)
                Add($"{name}: {Source.TownName(city)}의 주인이 다른 세력입니다. 게임을 시작하면 그 도시 세력의 일반 장수가 됩니다.",ScenarioTable.Officer,id);
            else if(status>=10 && force>0)Add($"{name}: 신분이 {Source.Statuses[status]}인데 세력이 남아 있습니다.",ScenarioTable.Officer,id);
            // 가상 시나리오는 게임이 나이를 따지지 않는다.
            if(Entry.Type!=3 && status is >0 and not (Unborn or Dead or 14) && Source.People[id].Birth>Entry.Year)
                Add($"{name}: {Source.People[id].Birth}년생이라 아직 태어나지 않았습니다.",ScenarioTable.Officer,id);
        }
        foreach(var town in Source.Towns)if(City(town.Id,Owner)>0 && City(town.Id,Corps) is <1 or >8)
            Add($"{town.Name}: 군단 번호는 1~8이어야 합니다. 그 밖이면 소속 장수가 재야가 됩니다.",ScenarioTable.City,town.Id,Changed(ScenarioTable.City,town.Id));
        foreach(var table in Fields.Keys.Where(Listed))foreach(int row in Ids(table))
        {
            int[] picks=[..Fields[table].Where(f=>f.Choice is ScenarioChoice.Officer or ScenarioChoice.Force).Select(f=>Get(table,row,f))];
            bool wrong=picks.Contains(0) || picks.Distinct().Count()<picks.Length;
            if(wrong)Add(TableNames[table]+$" {row+1}번 기록: 서로 다른 {(table==ScenarioTable.Diplomacy?"세력":"장수")}을 모두 고르세요.",table,row,added.Contains((table,row)) || Changed(table,row));
            else if(table==ScenarioTable.Diplomacy && picks.Any(f=>Lord(f)==0))Add($"외교 {row+1}번 기록: 군주가 없는 세력이 들어 있어 쓰이지 않습니다.",table,row);
        }
        return list;
    }
    internal static readonly Dictionary<ScenarioTable,string> TableNames=new(){
        [ScenarioTable.Officer]="장수",[ScenarioTable.City]="도시",[ScenarioTable.Force]="세력",[ScenarioTable.Item]="명품",
        [ScenarioTable.Diplomacy]="외교",[ScenarioTable.Marriage]="혼인",[ScenarioTable.Enemy]="원수"};
}
