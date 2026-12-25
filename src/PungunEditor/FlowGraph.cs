using System.Text.Json.Serialization;
using System.Collections.Immutable;

namespace Wind;

enum UnitKind {
    Event,Branch,Return,Value,Param,Amount,Morale,Soldiers,Capacity,Defending,Number,
    Add,Subtract,Multiply,Divide,Percent,Min,Max,AtLeast,AtMost,Equal,And,Or,Not,
    Troop,Terrain,Weather,Allies,Enemies,Officer,Less,Greater,IsTroop,IsTerrain,IsWeather,
    For,While,Repeat,Break,Index,Read,Set,Accumulate,Modulo,Power,Negate,NotEqual,True,False,
    ReturnBool,StartingUses,NoChange,ShowLine,UnitMorale,CityName,
    DistrictSentiment=107,InspectionCost=108,Heal=315,RestoreSoldiers=316,AddMorale=317,
    PlayerInfo=400,OfficerInfo,LookupOfficer,CityInfo,LookupCity,TraitInfo,DomesticInfo,UnitInfo,
    BattleInfo,OtherInfo,OtherOfficer,FieldUnit,ChangeOfficer,ChangeCity,TextLiteral,
    CityValue,FacilityValue,SiteValue,PositionValue,TroopValue,TerrainValue,WeatherValue,Decimal,Toggle,
    NumberToBool,BoolToNumber,Floor,Ceiling,Round,NumberToText,OfficerValue
}

record UnitSpec(string Group,string Name,string Inputs,string Outputs,string Expression=""){
    public override string ToString()=>Group+"    "+Name;
}

sealed record FlowUnit(int Id,UnitKind Kind,int X,int Y,int A=0,int B=0){
    public int Mask {get;init;}
    [JsonIgnore(Condition=JsonIgnoreCondition.WhenWritingDefault)] public decimal Real {get;init;}
    [JsonIgnore] public bool Constant=>Kind is UnitKind.Number or UnitKind.Decimal or UnitKind.OfficerValue;

    public string ValueText(int pin)=>Kind==UnitKind.Decimal?
        Real.ToString("0.###",System.Globalization.CultureInfo.InvariantCulture):
        ValueAt(pin).ToString(System.Globalization.CultureInfo.InvariantCulture);
    public bool Checked(int i)=>(Mask&(1<<i))!=0;
    [JsonIgnore] public UnitKind[]? Choices=>FlowGraph.QueryFields(Kind);

    [JsonIgnore] public bool Changes=>Kind is UnitKind.ChangeOfficer or UnitKind.ChangeCity;
    public ImmutableDictionary<int,int> Values {get;init;}=ImmutableDictionary<int,int>.Empty;
    public int ValueAt(int pin)=>Changes?Values.GetValueOrDefault(pin):pin==0?A:B;
    public FlowUnit WithValue(int pin,int value)=>Changes?this with{Values=Values.SetItem(pin,value)}:
        pin==0?this with{A=value}:this with{B=value};
    public bool HasPin(bool output,int pin)=>
        Choices==null||(Changes?output||pin==0||Checked(pin-1):!output||Checked(pin));

    public string FieldName(int i){
        string name=FlowGraph.Library[Choices![i]].Name;
        return Changes?name.Replace("도시 ","").Replace(" 지정",""):name;
    }

    public string InputLabel(int i){
        if(Constant)return Spec.Name;
        if(Spec.Inputs[i]=='f')return "실행";
        if(Spec.Inputs[i]=='s')return "대사";
        if(Changes)return FieldName(i-1);
        if(Choices!=null)return FlowGraph.InputName(Kind);

        return Kind switch{
            UnitKind.DistrictSentiment=>i==0?"도시":"시설",
            UnitKind.InspectionCost=>i==0?"무장 번호":"견문 장소",
            UnitKind.UnitMorale=>i==1?"부대 순번":"전의 증감",
            UnitKind.Heal=>"치료량",UnitKind.RestoreSoldiers=>"회복량",UnitKind.AddMorale=>"전의 증감",
            UnitKind.For=>"반복 횟수",UnitKind.StartingUses=>"시작 횟수",
            UnitKind.Set=>"지정값",UnitKind.Accumulate=>"더할 값",
            UnitKind.Return or UnitKind.ReturnBool=>"반환값",
            UnitKind.Add=>i==0?"기준값":"더할 값",
            UnitKind.Subtract=>i==0?"기준값":"뺄 값",
            UnitKind.Multiply=>i==0?"기준값":"곱할 값",
            UnitKind.Divide or UnitKind.Modulo=>i==0?"나눌 수":"나누는 수",
            UnitKind.Percent=>i==0?"기준값":"비율(%)",
            UnitKind.Power=>i==0?"밑":"지수",
            UnitKind.Negate or UnitKind.Floor or UnitKind.Ceiling or UnitKind.Round=>"원래 값",
            UnitKind.NumberToBool or UnitKind.NumberToText=>"숫자",
            UnitKind.Min or UnitKind.Max=>i==0?"후보 1":"후보 2",
            UnitKind.AtLeast or UnitKind.AtMost or UnitKind.Equal or UnitKind.NotEqual or
                UnitKind.Less or UnitKind.Greater=>i==0?"대상값":"비교값",
            UnitKind.And or UnitKind.Or=>i==0?"조건 1":"조건 2",
            UnitKind.Not or UnitKind.While or UnitKind.Branch or UnitKind.BoolToNumber=>"조건",
            UnitKind.Repeat=>"종료 조건",
            _=>Spec.Name
        };
    }

    public string? Line {get;init;}
    public string? Caption {get;init;}
    [JsonIgnore] public UnitSpec Spec=>FlowGraph.Library[Kind];
}

sealed record Wire(int From,int Output,int To,int Input);

sealed partial record FlowGraph(List<FlowUnit> Units,List<Wire> Wires)
{
    // f = 실행, n = 숫자, b = 논리, s = 문자열. 식은 정의된 항목만 사용한다.
    public static readonly Dictionary<UnitKind,UnitSpec> Library=new(){
        [UnitKind.Event]=new("시작","발동 시점","","f"),
        [UnitKind.Branch]=new("흐름","조건 분기","fb","ff"),
        [UnitKind.Return]=new("흐름","효과 반환","fns",""),
        [UnitKind.ReturnBool]=new("흐름","논리 반환","fbs",""),
        [UnitKind.StartingUses]=new("흐름","시작 횟수 지정","fn",""),
        [UnitKind.NoChange]=new("흐름","변경 없이 종료","f",""),
        [UnitKind.ShowLine]=new("부대","발동 대사","fs","f"),
        [UnitKind.TextLiteral]=new("문자","문자열","","s"),
        [UnitKind.CityName]=new("도시","도시 이름 비교","","b"),
        [UnitKind.UnitMorale]=new("전장","전의 가산","fnn","f"),
        [UnitKind.For]=new("흐름","횟수 반복","fn","ff"),
        [UnitKind.While]=new("흐름","조건 반복","fb","ff"),
        [UnitKind.Repeat]=new("흐름","먼저 반복","fb","ff"),
        [UnitKind.Break]=new("흐름","반복 중단","f",""),
        [UnitKind.Index]=new("숫자","반복 순번","","n","iteration"),
        [UnitKind.Read]=new("숫자","변수 읽기","","n","total"),
        [UnitKind.Set]=new("흐름","변수 지정","fn","f"),
        [UnitKind.Accumulate]=new("흐름","변수에 더하기","fn","f"),
        [UnitKind.Modulo]=new("계산","나머지","nn","n","{1} ~= 0 and {0} % {1} or 0"),
        [UnitKind.Power]=new("계산","거듭제곱","nn","n","({0}) ^ ({1})"),
        [UnitKind.Negate]=new("계산","부호 반전","n","n","-({0})"),
        [UnitKind.NotEqual]=new("비교","다름","nn","b","{0} ~= {1}"),
        [UnitKind.True]=new("논리","참","","b","true"),
        [UnitKind.False]=new("논리","거짓","","b","false"),
        [UnitKind.Value]=new("기재","배정값","","n","value"),
        [UnitKind.Param]=new("기재","매개변수","","n","(e.param or 0)"),
        [UnitKind.Amount]=new("기재","기본 수치","","n","e.amount"),
        [UnitKind.Morale]=new("전투","전의","","n","e.morale"),
        [UnitKind.Soldiers]=new("전투","병력","","n","e.soldiers"),
        [UnitKind.Capacity]=new("전투","최대 병력","","n","e.capacity"),
        [UnitKind.Defending]=new("전투","수비 측","","b","e.defending"),
        [UnitKind.IsTroop]=new("조건","병종","","b","e.troop == {0}"),
        [UnitKind.IsTerrain]=new("조건","지형","","b","e.terrain == {0}"),
        [UnitKind.IsWeather]=new("조건","날씨","","b","e.weather == {0}"),
        [UnitKind.Troop]=new("전투","병종 번호","","n","e.troop"),
        [UnitKind.Terrain]=new("전투","지형 번호","","n","e.terrain"),
        [UnitKind.Weather]=new("전투","날씨 번호","","n","e.weather"),
        [UnitKind.Allies]=new("전투","아군 수","","n","e.allies"),
        [UnitKind.Enemies]=new("전투","적군 수","","n","e.enemies"),
        [UnitKind.Officer]=new("기재","무장 번호","","n","officer.id"),
        [UnitKind.Number]=new("숫자","상수","","n"),
        [UnitKind.Decimal]=new("숫자","소수 상수","","n"),
        [UnitKind.OfficerValue]=new("이름","무장","","n"),
        [UnitKind.CityValue]=new("이름","도시","","n","{0}"),
        [UnitKind.FacilityValue]=new("이름","시설","","n","{0}"),
        [UnitKind.SiteValue]=new("이름","견문 장소","","n","{0}"),
        [UnitKind.PositionValue]=new("이름","무장 순번","","n","{0}"),
        [UnitKind.TroopValue]=new("이름","병종","","n","{0}"),
        [UnitKind.TerrainValue]=new("이름","지형","","n","{0}"),
        [UnitKind.WeatherValue]=new("이름","날씨","","n","{0}"),
        [UnitKind.Toggle]=new("논리","참 · 거짓","","b"),
        [UnitKind.NumberToBool]=new("변환","숫자를 논리로","n","b","{0} ~= 0"),
        [UnitKind.BoolToNumber]=new("변환","논리를 숫자로","b","n","{0} and 1 or 0"),
        [UnitKind.Floor]=new("변환","정수로 · 내림","n","n","math.floor({0})"),
        [UnitKind.Ceiling]=new("변환","정수로 · 올림","n","n","math.ceil({0})"),
        [UnitKind.Round]=new("변환","정수로 · 반올림","n","n","math.floor({0} + 0.5)"),
        [UnitKind.NumberToText]=new("변환","숫자를 글로","n","s","tostring(math.floor({0} * 1000 + 0.5) / 1000)"),
        [UnitKind.Add]=new("계산","더하기  +","nn","n","{0} + {1}"),
        [UnitKind.Subtract]=new("계산","빼기  −","nn","n","{0} - {1}"),
        [UnitKind.Multiply]=new("계산","곱하기  ×","nn","n","{0} * {1}"),
        [UnitKind.Divide]=new("계산","나누기  ÷","nn","n","{1} ~= 0 and math.floor({0} / {1}) or 0"),
        [UnitKind.Percent]=new("계산","비율  %","nn","n","math.floor({0} * {1} / 100)"),
        [UnitKind.Min]=new("계산","최솟값","nn","n","math.min({0}, {1})"),
        [UnitKind.Max]=new("계산","최댓값","nn","n","math.max({0}, {1})"),
        [UnitKind.AtLeast]=new("비교","이상  ≥","nn","b","{0} >= {1}"),
        [UnitKind.AtMost]=new("비교","이하  ≤","nn","b","{0} <= {1}"),
        [UnitKind.Less]=new("비교","미만  <","nn","b","{0} < {1}"),
        [UnitKind.Greater]=new("비교","초과  >","nn","b","{0} > {1}"),
        [UnitKind.Equal]=new("비교","같음  =","nn","b","{0} == {1}"),
        [UnitKind.And]=new("논리","모두 충족","bb","b","{0} and {1}"),
        [UnitKind.Or]=new("논리","하나라도 충족","bb","b","{0} or {1}"),
        [UnitKind.Not]=new("논리","반대","b","b","not {0}")
    };

    public static string Explain(UnitKind kind)=>kind switch{
        UnitKind.Event=>"효과를 호출할 시점과 계산 항목을 선택합니다.",
        UnitKind.Branch=>"조건이 맞으면 참, 맞지 않으면 거짓으로 실행합니다. 거짓을 비우면 효과가 없습니다.",
        UnitKind.Return=>"선택한 시점의 규칙에 따라 결과를 반환합니다.",
        UnitKind.ReturnBool=>"참 또는 거짓을 그대로 반환합니다. 화재 피해와 전법 피격은 거짓이 차단입니다.",
        UnitKind.StartingUses=>"전법의 시작 사용 횟수를 지정합니다.",
        UnitKind.NoChange=>"추가 보정이나 대사 없이 실행을 끝냅니다.",
        UnitKind.TextLiteral=>"칸을 눌러 대사를 입력하고 분홍색 단자를 발동 대사나 반환 노드의 대사에 연결하세요.",
        UnitKind.ShowLine=>"턴 및 행동 시점에 기재 발동 대사를 표시합니다.",
        UnitKind.CityName=>"대상 도시의 이름이 입력한 이름과 같으면 참입니다.",
        UnitKind.UnitMorale=>"부대 순번으로 대상을 고르고 전의를 증감합니다.",
        UnitKind.For=>"지정한 횟수만큼 본문을 실행한 뒤 완료로 이동합니다. 전체 반복은 최대 256회입니다.",
        UnitKind.While=>"조건이 참인 동안 본문을 반복합니다. 전체 반복은 최대 256회입니다.",
        UnitKind.Repeat=>"본문을 먼저 실행하고 조건이 참이면 끝냅니다. 전체 반복은 최대 256회입니다.",
        UnitKind.Break=>"가장 안쪽 반복을 끝내고 완료로 이동합니다.",
        UnitKind.Index=>"현재 반복의 순번입니다. 1부터 시작하며 반복 밖에서는 0입니다.",
        UnitKind.Read=>"이번 효과 실행에서 공유하는 숫자 변수입니다. 처음 값은 0입니다.",
        UnitKind.Set=>"숫자 변수에 입력값을 저장합니다. 본문에서 다음 연결이 없으면 다음 회차로 넘어갑니다.",
        UnitKind.Accumulate=>"숫자 변수에 입력값을 더합니다. 반복이 끝나면 변수 읽기로 합계를 꺼낼 수 있습니다.",
        UnitKind.Modulo=>"나눌 수를 나누는 수로 나눈 나머지입니다. 0으로 나누면 0입니다.",
        UnitKind.Power=>"밑을 지수만큼 거듭제곱합니다.",
        UnitKind.Negate=>"양수와 음수의 부호를 뒤집습니다.",
        UnitKind.NotEqual=>"두 숫자가 다르면 참입니다.",
        UnitKind.True=>"항상 참인 논리값입니다.",
        UnitKind.False=>"항상 거짓인 논리값입니다.",
        UnitKind.Value=>"기재 편집에서 이 효과 칸에 지정한 값을 읽습니다.",
        UnitKind.Param=>"효과 칸의 매개변수를 읽습니다. 지정하지 않으면 0입니다.",
        UnitKind.Amount=>"효과가 적용되기 전의 수입, 비용, 계략 수치 또는 전투 수치입니다.",
        UnitKind.Morale=>"현재 부대의 전의를 숫자로 읽습니다.",
        UnitKind.Soldiers=>"현재 부대에 남아 있는 병사 수입니다.",
        UnitKind.Capacity=>"현재 부대가 보유할 수 있는 최대 병력입니다.",
        UnitKind.Defending=>"수비 측으로 참전한 부대이면 참입니다.",
        UnitKind.Number=>"직접 입력한 고정 숫자를 출력합니다.",
        UnitKind.Decimal=>"소수점 셋째 자리까지 입력합니다. 게임에 반영되는 최종 수치는 내림합니다.",
        UnitKind.OfficerValue=>
            "초상화와 이름으로 고른 무장의 번호를 출력합니다. 무장 번호와 비교하거나 무장 조회에 연결하세요.",
        UnitKind.CityValue=>"고른 도시의 번호를 출력합니다. 도시 조회에 연결하거나 도시 번호와 비교하세요.",
        UnitKind.FacilityValue=>"고른 시설의 번호를 출력합니다. 시설 민심에 연결하세요.",
        UnitKind.SiteValue=>"고른 견문 장소의 번호를 출력합니다. 견문 비용에 연결하거나 견문 번호와 비교하세요.",
        UnitKind.PositionValue=>"대장, 부장1, 부장2의 순번을 출력합니다. 상대 무장에 연결하세요.",
        UnitKind.TroopValue=>"고른 병종의 번호를 출력합니다. 상대 부대의 병종과 비교할 때 사용하세요.",
        UnitKind.TerrainValue=>"고른 지형의 번호를 출력합니다. 상대 지형이나 목적지 지형과 비교하세요.",
        UnitKind.WeatherValue=>"고른 날씨의 번호를 출력합니다. 전투의 날씨와 비교하세요.",
        UnitKind.NumberToBool=>"0이면 거짓, 그 외에는 참입니다.",
        UnitKind.BoolToNumber=>"참이면 1, 거짓이면 0입니다. 보정값에 곱하면 조건이 맞을 때만 적용할 수 있습니다.",
        UnitKind.Floor=>"입력값을 넘지 않는 가장 큰 정수로 바꿉니다. -2.5는 -3입니다.",
        UnitKind.Ceiling=>"입력값보다 작지 않은 가장 작은 정수로 바꿉니다. -2.5는 -2입니다.",
        UnitKind.Round=>"가장 가까운 정수로 바꿉니다. 정확히 절반이면 큰 쪽을 고릅니다. 2.5는 3, -2.5는 -2입니다.",
        UnitKind.NumberToText=>"숫자를 소수점 셋째 자리까지 글로 바꿔 대사 단자에 연결합니다.",
        UnitKind.Toggle=>"칸을 누를 때마다 참과 거짓이 바뀝니다.",
        UnitKind.IsTroop=>"목록에서 고른 병종과 현재 부대의 병종이 같으면 참입니다.",
        UnitKind.IsTerrain=>"부대가 서 있는 칸이 선택한 지형이면 참입니다.",
        UnitKind.IsWeather=>"현재 전장 날씨가 선택한 날씨와 같으면 참입니다.",
        UnitKind.Troop=>"부대의 병종 번호를 읽습니다.",
        UnitKind.Terrain=>"부대가 있는 칸의 지형 번호를 읽습니다.",
        UnitKind.Weather=>"현재 전장의 날씨 번호를 읽습니다.",
        UnitKind.Allies=>"현재 계산에 전달된 아군 수입니다.",
        UnitKind.Enemies=>"현재 계산에 전달된 적군 수입니다.",
        UnitKind.Officer=>"이 기재를 보유한 무장의 번호입니다.",
        UnitKind.Add=>"기준값에 지정한 값을 더합니다.",
        UnitKind.Subtract=>"기준값에서 지정한 값을 뺍니다.",
        UnitKind.Multiply=>"두 값을 곱합니다.",
        UnitKind.Divide=>"나눌 수를 나누는 수로 나누고 내림합니다. 0으로 나누면 0입니다.",
        UnitKind.Percent=>"기준값에 지정한 백분율을 곱하고 내림합니다. 예를 들어 200의 15%는 30입니다.",
        UnitKind.Min=>"두 값 중 작은 값을 출력합니다.",
        UnitKind.Max=>"두 값 중 큰 값을 출력합니다.",
        UnitKind.AtLeast=>"대상값이 비교값보다 크거나 같으면 참입니다.",
        UnitKind.AtMost=>"대상값이 비교값보다 작거나 같으면 참입니다.",
        UnitKind.Equal=>"두 값이 같으면 참입니다.",
        UnitKind.Less=>"대상값이 비교값보다 작으면 참입니다.",
        UnitKind.Greater=>"대상값이 비교값보다 크면 참입니다.",
        UnitKind.And=>"두 조건이 모두 참일 때만 참입니다.",
        UnitKind.Or=>"두 조건 중 하나라도 참이면 참입니다.",
        UnitKind.Not=>"참을 거짓으로, 거짓을 참으로 바꿉니다.",
        UnitKind.ChangeOfficer or UnitKind.ChangeCity=>
            "월 변경 때 체크한 항목만 지정합니다. 왼쪽에 숫자를 연결하거나 칸을 눌러 값을 입력하세요.",
        UnitKind.OtherOfficer=>
            "상대 부대의 대장, 부장1, 부장2 중 한 명을 고르고 조회할 항목을 체크하세요. 해당 무장이 없으면 0을 반환합니다.",
        _ when Queries.ContainsKey(kind)=>
            InputName(kind) is {Length:>0} label
            ?$"{label}를 입력하고 노드에서 조회할 항목을 체크하세요. 순번은 1부터 시작합니다."
            :"노드에서 조회할 항목을 체크하세요. 선택한 항목마다 출력 단자가 생깁니다.",
        _=>Fields[kind].Help
    };

    public FlowUnit Get(int id)=>Units.First(n=>n.Id==id);
    public FlowGraph Copy()=>new([..Units],[..Wires]);

    public int Add(UnitKind kind,int x,int y,int a=0,int b=0){
        int id=Units.Count==0?1:Units.Max(n=>n.Id)+1;
        Units.Add(new(id,kind,x,y,a,b));
        return id;
    }

    public void Validate(){
        if(Units.Count is <1 or >128||Units.Select(n=>n.Id).Distinct().Count()!=Units.Count||
           Units.Count(n=>n.Kind==UnitKind.Event)!=1||
           Units.Any(n=>n.Id<=0||!Library.ContainsKey(n.Kind)||Math.Abs((long)n.X)>100000||Math.Abs((long)n.Y)>100000||
             n.Kind==UnitKind.Event&&(uint)n.A>=Moments.Length||
             n.Choices is {} choices&&(uint)n.Mask>>choices.Length!=0))
            throw new InvalidDataException("노드 종류, 위치 또는 시작점이 잘못되었습니다.");
        if(Units.Any(n=>Math.Abs(n.Real)>1000000||decimal.Round(n.Real,3)!=n.Real))
            throw new InvalidDataException("소수 상수는 -1000000부터 1000000까지, 소수점 셋째 자리까지 입력하세요.");

        HashSet<(int,int)> occupied=[],flow=[];
        var degrees=Units.ToDictionary(u=>u.Id,_=>0);

        foreach(var w in Wires){
            if(!degrees.ContainsKey(w.From)||!degrees.ContainsKey(w.To)||
               (uint)w.Output>=Get(w.From).Spec.Outputs.Length||(uint)w.Input>=Get(w.To).Spec.Inputs.Length||
               !Get(w.From).HasPin(true,w.Output)||!Get(w.To).HasPin(false,w.Input)||
               Get(w.From).Spec.Outputs[w.Output]!=Get(w.To).Spec.Inputs[w.Input]||
               !occupied.Add((w.To,w.Input))||Get(w.From).Spec.Outputs[w.Output]=='f'&&!flow.Add((w.From,w.Output)))
                throw new InvalidDataException("같은 종류의 출력과 입력을 연결하세요.");
            degrees[w.To]++;
        }

        var queue=new Queue<int>(degrees.Where(p=>p.Value==0).Select(p=>p.Key));
        while(queue.TryDequeue(out int id))
            foreach(var edge in Wires.Where(w=>w.From==id))
                if(--degrees[edge.To]==0)queue.Enqueue(edge.To);
        if(degrees.Values.Any(d=>d!=0))
            throw new InvalidDataException("자기 자신으로 돌아오는 연결은 사용할 수 없습니다.");
    }

    public void Connect(Wire wire){
        var next=Copy();
        next.Wires.RemoveAll(w=>w.To==wire.To&&w.Input==wire.Input||
            w.From==wire.From&&w.Output==wire.Output&&Get(w.From).Spec.Outputs[w.Output]=='f');
        next.Wires.Add(wire);
        next.Validate();
        Wires.Clear();
        Wires.AddRange(next.Wires);
    }

    public static FlowGraph From(EffectGraph? old){
        if(old?.Flow is {} saved)return saved.Copy().UpgradeQueries();

        FlowGraph g=new([],[]);
        int start=g.Add(UnitKind.Event,0,0,old?.Trigger??0);
        if(old==null){
            g.Wires.Add(new(start,0,g.Add(UnitKind.Return,360,0),0));
            return g;
        }

        int previous=start,x=224;
        foreach(var step in old.Steps){
            int branch=g.Add(UnitKind.Branch,x+218,0);
            g.Wires.Add(new(previous,0,branch,0));
            previous=branch;
            int source=g.Add(step.Kind switch{3 or 4=>UnitKind.Defending,2 or 5=>UnitKind.Soldiers,
                _=>UnitKind.Morale},x-224,184);

            if(step.Kind!=3){
                int check=g.Add(step.Kind switch{4=>UnitKind.Not,1 or 2=>UnitKind.AtMost,_=>UnitKind.AtLeast},x,150,0,
                    step.Threshold);
                if(step.Kind==2){
                    int max=g.Add(UnitKind.Capacity,x-224,480);
                    int percentage=g.Add(UnitKind.Multiply,x,480,0,step.Threshold);
                    int scale=g.Add(UnitKind.Multiply,x,320,0,100);
                    g.Wires.AddRange([new(max,0,percentage,0),new(percentage,0,check,1),new(source,0,scale,0)]);
                    source=scale;
                }

                g.Wires.Add(new(source,0,check,0));
                source=check;
            }

            g.Wires.Add(new(source,0,branch,1));
            x+=454;
        }

        int end=g.Add(UnitKind.Return,x+20,-45),value=g.Add(UnitKind.Value,x-224,184);
        if(old?.Result is >0){
            int op=g.Add(old.Result==1?UnitKind.Subtract:UnitKind.Percent,x-224,320);
            if(old.Result!=1)g.Wires.Add(new(g.Add(old.Result==2?UnitKind.Amount:UnitKind.Capacity,x-245,480),0,op,0));
            g.Wires.Add(new(value,0,op,1));
            value=op;
        }

        g.Wires.AddRange([new(previous,0,end,0),new(value,0,end,1)]);
        return g.UpgradeQueries();
    }

    public bool Available(UnitKind kind){
        if(Queries.TryGetValue(kind,out var options))return options.Any(Available);
        var moment=Current;

        return kind switch{
                UnitKind.CityName=>moment.Handler is "month_changed" or "city_income" or "scheme",
                UnitKind.Officer=>!moment.Turn,
                UnitKind.Amount=>moment.Mode!=Result.Line,
                UnitKind.Morale or UnitKind.Soldiers or UnitKind.Capacity or UnitKind.Defending=>
                    moment.Battle||moment.Turn,
                UnitKind.Param or UnitKind.IsTroop or UnitKind.IsTerrain or UnitKind.IsWeather or UnitKind.Troop or
                    UnitKind.Terrain or UnitKind.Weather or UnitKind.Allies or UnitKind.Enemies or
                    UnitKind.PositionValue or UnitKind.TroopValue or UnitKind.TerrainValue or UnitKind.WeatherValue=>
                    moment.Battle,
                UnitKind.TextLiteral or UnitKind.NumberToText=>moment.Turn||Speech,
                UnitKind.ShowLine or UnitKind.UnitMorale=>moment.Turn,
                UnitKind.ReturnBool=>moment.Mode is Result.Allow or Result.Block or Result.Burn,
                UnitKind.StartingUses=>moment.Mode==Result.Uses,
                _=>!Fields.TryGetValue(kind,out var field)||field.Available(moment)
            };
    }

    public string Compile(string id,string name,string? description=null){
        var start=Units.Single(n=>n.Kind==UnitKind.Event);
        var moment=Moments[start.A];
        var locals=new List<string>();

        foreach(var u in Units){
            if(u.Choices is {} fields)
                for(int i=0;i<fields.Length;i++)
                    if(u.Checked(i)&&!Available(fields[i]))
                    throw new InvalidDataException(
                        $"{moment.Name} 시점에는 {u.Spec.Name}의 {u.FieldName(i)} 항목을 해제하세요.");
            if(!Available(u.Kind))
                throw new InvalidDataException(
                    $"{moment.Name} 시점에는 {u.Spec.Group} · {u.Spec.Name} 노드를 사용할 수 없습니다.");
        }

        if(Units.Any(u=>u.Kind is UnitKind.OtherOfficer or UnitKind.OtherInfo||u.Spec.Group is "상대" or "상대 무장"))
            locals.Add("    local side = e.opponent or e.caster");
        if(Units.Any(u=>u.Kind==UnitKind.FieldUnit||u.Spec.Group=="전장"))
            locals.Add("    local units = battle.units()");
        HashSet<int> used=[start.Id];
        bool loops=Units.Any(n=>n.Kind is UnitKind.For or UnitKind.While or UnitKind.Repeat);
        if(loops)locals.Add("    local budget, iteration = 256, 0");
        if(Units.Any(n=>n.Kind is UnitKind.Set or UnitKind.Accumulate or UnitKind.Read))
            locals.Add("    local total = 0");

        HashSet<string> dynamicValues=[],emitted=[];
        // 무장·도시 지정, 회복량, 월 변경은 정수가 아니면 게임에서 효과가 취소된다.
        bool fractional=Units.Any(n=>n.Kind==UnitKind.Decimal);
        string Whole(string value)=>fractional?$"math.floor({value})":value;
        static string Key(Wire w)=>$"v{w.From}_{w.Output}";

        string Input(FlowUnit node,int index){
            var wire=Wires.Find(w=>w.To==node.Id&&w.Input==index);
            if(wire==null){
                if(node.Spec.Inputs[index]=='n')
                    return node.ValueAt(index).ToString(System.Globalization.CultureInfo.InvariantCulture);
                throw new InvalidDataException($"{node.Spec.Name}에 논리값을 연결하세요.");
            }

            var src=Get(wire.From);
            if(src.Kind==UnitKind.TextLiteral&&string.IsNullOrWhiteSpace(src.Line))
                throw new InvalidDataException("문자열 노드에 대사를 입력하세요.");
            if(src.Kind==UnitKind.Index&&!loops)
                throw new InvalidDataException("반복 순번을 사용하려면 반복 노드를 추가하세요.");

            used.Add(src.Id);
            string key=Key(wire);
            if(emitted.Add(key)){
                if(src.Choices is {} choices)src=src with{Kind=choices[wire.Output]};
                string formula=src.Kind is UnitKind.IsTroop or UnitKind.IsTerrain or UnitKind.IsWeather or
                    >=UnitKind.CityValue and <=UnitKind.WeatherValue?
                    string.Format(System.Globalization.CultureInfo.InvariantCulture,src.Spec.Expression,src.A):
                    src.Kind==UnitKind.TextLiteral?"\""+Quote(src.Line!)+"\"":
                    src.Kind==UnitKind.CityName?"e.city.name == \""+Quote(src.Line??"")+"\"":
                    src.Kind==UnitKind.Toggle?(src.A!=0?"true":"false"):
                    src.Constant?src.ValueText(0):
                    string.Format(src.Spec.Expression,
                        Enumerable.Range(0,src.Spec.Inputs.Length).Select(i=>(object)Input(src,i)).ToArray());
                if(moment.Turn&&
                    src.Kind is (UnitKind.Morale or UnitKind.Soldiers or UnitKind.Capacity or UnitKind.Defending))
                    formula="unit."+formula[2..];
                if(moment.Mode==Result.Line||(int)src.Kind>=100||src.Kind is UnitKind.Index or UnitKind.Read||
                    Wires.Any(w=>w.To==src.Id&&dynamicValues.Contains(Key(w)))){
                    dynamicValues.Add(key);
                    locals.Add($"    local function {key}() return {formula} end");
                }else locals.Add($"    local {key} = {formula}");
            }

            string value=dynamicValues.Contains(key)?key+"()":key;
            bool whole=node.Spec.Inputs[index]=='n'&&
                ((int)node.Kind>=100&&node.Kind<UnitKind.TextLiteral||node.Kind==UnitKind.UnitMorale);
            return whole?Whole(value):value;
        }

        string Route(int from,int output,string pad,int depth=0){
            var wire=Wires.Find(w=>w.From==from&&w.Output==output);
            if(wire==null){
                if(output==1&&Get(from).Kind==UnitKind.Branch||depth>0&&Get(from).Spec.Outputs=="f")return "";
                throw new InvalidDataException($"{Get(from).Spec.Name}의 실행 출력을 연결하세요.");
            }

            var node=Get(wire.To);
            used.Add(node.Id);
            if(node.Kind==UnitKind.Break){
                if(depth==0)throw new InvalidDataException("반복 중단은 반복 본문 안에서만 사용하세요.");
                return pad+"break\n";
            }

            int linePin=node.Spec.Inputs.IndexOf('s');
            string line=linePin>=0&&Wires.Any(w=>w.To==node.Id&&w.Input==linePin)?Input(node,linePin):
                string.IsNullOrWhiteSpace(node.Line)?"nil":"\""+Quote(node.Line)+"\"";
            if(node.Kind==UnitKind.NoChange)return pad+"return nil\n";

            if(node.Kind==UnitKind.ShowLine){
                if(line=="nil")throw new InvalidDataException("발동 대사를 입력하세요.");
                return pad+"e:show("+line+")\n"+Route(node.Id,0,pad,depth);
            }

            if(node.Kind==UnitKind.Return&&moment.Mode==Result.Line){
                if(Wires.Any(w=>w.To==node.Id&&w.Input==1)||node.B!=0)
                    throw new InvalidDataException(
                        "이 시점은 숫자를 반환하지 않습니다. 실행 노드로 변경하고 반환 수치를 비우세요.");
                return pad+"return "+line+"\n";
            }

            if(node.Changes){
                if(node.Mask==0)throw new InvalidDataException($"{node.Spec.Name}에서 변경할 항목을 체크하세요.");

                var pins=Enumerable.Range(0,node.Choices!.Length).Where(node.Checked).ToArray();
                var targets=pins.Select(i=>Library[node.Choices[i]].Expression);
                var values=pins.Select(i=>Input(node,i+1));

                return pad+string.Join(", ",targets)+" = "+string.Join(", ",values)+"\n"+Route(node.Id,0,pad,depth);
            }

            string val=Input(node,1);
            if(node.Kind==UnitKind.Return&&(moment.Mode==Result.Area||moment.Handler=="inspection_cost"))val=Whole(val);
            if(node.Kind==UnitKind.StartingUses)return pad+"return "+val+", true\n";

            if(node.Kind is UnitKind.Return or UnitKind.ReturnBool){
                string speech=Speech&&line!="nil"?", "+line+
                    (string.IsNullOrWhiteSpace(node.Caption)?"":", \""+Quote(node.Caption)+"\""):"";
                if(node.Kind==UnitKind.Return&&moment.Mode==Result.Block)
                    return pad+"if "+val+" == 0 then return nil end\n"+pad+"return false"+speech+"\n";

                string result=node.Kind==UnitKind.ReturnBool?val:moment.Mode switch{
                    Result.Allow=>val+" ~= 0 or nil",
                    Result.Fire=>val+" ~= 0 and 'ignite' or nil",
                    Result.Area=>$"({{[1]='through_target',[2]='around_target',[3]='around_secondary'}})[{val}]",
                    _=>val
                };

                return pad+"return "+result+speech+"\n";
            }

            if(node.Kind==UnitKind.UnitMorale)
                return pad+$"if units[{val}] then units[{val}]:add_morale({Input(node,2)}) end\n"
                +Route(node.Id,0,pad,depth);
            if(Fields.ContainsKey(node.Kind))
                return pad+(LegacyFields.ContainsKey(node.Kind)?node.Spec.Expression+" = "+val
                    :string.Format(node.Spec.Expression,val))+"\n"+Route(node.Id,0,pad,depth);
            if(node.Kind is UnitKind.Set or UnitKind.Accumulate)
                return pad+"total = "+(node.Kind==UnitKind.Set?"":"total + ")+val+"\n"+Route(node.Id,0,pad,depth);

            if(node.Kind==UnitKind.Branch){
                string yes=Route(node.Id,0,pad+"  ",depth),no=Route(node.Id,1,pad+"  ",depth);
                return pad+"if "+val+" then\n"+yes+(no==""?"":pad+"else\n"+no)+pad+"end\n";
            }

            string index="i"+node.Id,outer="outer"+node.Id;
            string head=node.Kind switch{
                UnitKind.For=>$"for {index} = 1, {val} do",
                UnitKind.While=>$"while {val} do",
                _=>"repeat"
            };

            string tail=node.Kind==UnitKind.Repeat?"until "+val:"end";
            string body=Route(node.Id,0,pad+"    ",depth+1);
            return pad+$"do\n{pad}  local {outer} = iteration\n{pad}  iteration = 0\n{pad}  {head}\n"+
                pad+"    if budget <= 0 then break end\n"+pad+"    budget = budget - 1\n"+
                pad+"    iteration = "+(node.Kind==UnitKind.For?index:"iteration + 1")+"\n"+
                body+pad+"  "+tail+"\n"+pad+"  iteration = "+outer+"\n"+pad+"end\n"+Route(node.Id,1,pad,depth);
        }

        string route=Route(start.Id,0,"    ");
        if(used.Count!=Units.Count)throw new InvalidDataException("연결되지 않은 노드를 연결하거나 삭제하세요.");

        static string Quote(string text)=>
            text.Replace("\\","\\\\").Replace("\"","\\\"").Replace("\r"," ").Replace("\n"," ");
        string safe=Quote(name),desc=Quote(description??(Events[start.A]+" · "+name));
        return "effect \""+safe+"\" {\n  id = \""+id+"\",\n  description = \""+desc+"\",\n"+
            "  "+moment.Handler+" = function("+(moment.Turn?"unit":"officer")+", value, e)\n"+
            (moment.Kind==""?"":"    if e.kind ~= \""+moment.Kind+"\" then return nil end\n")+
            string.Concat(locals.Select(line=>line+"\n"))+route+"  end,\n}";
    }
}
