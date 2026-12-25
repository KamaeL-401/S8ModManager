namespace Wind;

sealed partial record FlowGraph
{
    // 단자 번호는 목록의 고정 위치다. 체크 순서와 화면에 보이는 줄 번호는 저장하지 않는다.
    static readonly Dictionary<UnitKind,UnitKind[]> Queries=[];
    static readonly Dictionary<UnitKind,(UnitKind Query,int Pin)> LegacyFields=[];

    static void RegisterQueries(){
        static UnitKind[] Range(int first,int count)=>Enumerable.Range(first,count).Select(i=>(UnitKind)i).ToArray();
        void Query(UnitKind kind,string title,UnitKind[] fields){
            Queries.Add(kind,fields);
            for(int i=0;i<fields.Length;i++)LegacyFields.Add(fields[i],(kind,i));
            if(kind is UnitKind.ChangeOfficer or UnitKind.ChangeCity)
                Library.Add(kind,new("변경",title,"f"+new string('n',fields.Length),"f"));
            else Library.Add(kind,new("조회",title,Library[fields[0]].Inputs,
                string.Concat(fields.Select(f=>Library[f].Outputs))));
        }

        Query(UnitKind.PlayerInfo,"플레이어",[(UnitKind)110,..Range(140,10)]);
        Query(UnitKind.OfficerInfo,"무장",[UnitKind.Officer,..Range(120,10)]);
        Query(UnitKind.LookupOfficer,"무장 조회",Range(160,10));
        Query(UnitKind.CityInfo,"소속·대상 도시",[(UnitKind)109,..Range(220,16)]);
        Query(UnitKind.LookupCity,"도시 조회",Range(240,16));
        Query(UnitKind.TraitInfo,"기재",[UnitKind.Value,UnitKind.Param,(UnitKind)100,UnitKind.Amount]);
        Query(UnitKind.DomesticInfo,"내정",Range(101,6));
        Query(UnitKind.UnitInfo,"부대",[UnitKind.Morale,UnitKind.Soldiers,UnitKind.Capacity,UnitKind.Defending,
            UnitKind.Troop,UnitKind.Terrain,..Range(310,5)]);
        Query(UnitKind.BattleInfo,"전투",[UnitKind.Weather,UnitKind.Allies,UnitKind.Enemies,..Range(280,15)]);
        Query(UnitKind.OtherInfo,"상대 부대",Range(300,8));
        Query(UnitKind.OtherOfficer,"상대 무장",[(UnitKind)308,..Range(180,10)]);
        Query(UnitKind.FieldUnit,"전장 부대",Range(321,10));
        Query(UnitKind.ChangeOfficer,"무장 변경",Range(200,10));
        Query(UnitKind.ChangeCity,"도시 변경",Range(260,14));
    }

    public static IEnumerable<KeyValuePair<UnitKind,UnitSpec>> MenuEntries=>
        Library.Where(p=>
            p.Key is not (UnitKind.Event or UnitKind.True or UnitKind.False)&&!LegacyFields.ContainsKey(p.Key));
    public static UnitKind[]? QueryFields(UnitKind kind)=>Queries.GetValueOrDefault(kind);

    public bool Matches(UnitKind kind,string search){
        if(!Available(kind))return false;

        string text=Library[kind].ToString();
        if(text.Contains("무장"))text+=" 장수";
        if(Queries.TryGetValue(kind,out var fields))
            text+=" "+string.Join(" ",fields.Where(Available).Select(f=>Library[f].Name));

        return search.Split(' ',StringSplitOptions.RemoveEmptyEntries)
            .All(word=>text.Contains(word,StringComparison.OrdinalIgnoreCase));
    }

    public static string InputName(UnitKind kind)=>kind switch{
        UnitKind.LookupOfficer=>"무장 번호",UnitKind.LookupCity=>"도시 번호",
        UnitKind.OtherOfficer=>"무장 순번",UnitKind.FieldUnit=>"부대 순번",_=>""
    };

    FlowGraph UpgradeQueries(){
        for(int i=0;i<Units.Count;i++){
            var n=Units[i];
            if(!LegacyFields.TryGetValue(n.Kind,out var field))continue;

            var upgraded=n with{Kind=field.Query,Mask=1<<field.Pin};
            if(upgraded.Changes){
                int input=field.Pin+1;
                Units[i]=upgraded.WithValue(input,n.B);
                for(int j=0;j<Wires.Count;j++)
                    if(Wires[j].To==n.Id&&Wires[j].Input==1)Wires[j]=Wires[j] with{Input=input};
                continue;
            }

            Units[i]=upgraded;
            for(int j=0;j<Wires.Count;j++)
                if(Wires[j].From==n.Id)Wires[j]=Wires[j] with{Output=field.Pin};
        }

        return this;
    }
}
