using System.Text.Json;
using static Wind.Codec;

namespace PungunAgent;

static class Catalog
{
    internal record Tool(string description,Dictionary<string,object> fields,string[] required,bool writes=false);
    static object Text(string description)=>new{type="string",description};
    static object Number(int minimum,int maximum)=>new{type="integer",minimum,maximum};
    static readonly object Save=Text("saves에 나온 PK 슬롯 파일명. 생략하면 설정과 원작만 엽니다.");
    static readonly object Slot=Number(1,40);
    static readonly object Confirm=Text("생략 시 검증만 수행. 저장하려면 변경안의 token과 동일한 문자열을 입력.");
    static readonly object Book=new{type="object",description="story_read가 반환한 book 전체. 대소문자와 Id 유지."};
    static readonly object Revision=Text("search, story_read, effect_list 또는 effect_read에서 받은 revision");
    static readonly object Changes=new{type="array",minItems=1,maxItems=100,items=new{
        type="object",additionalProperties=false,required=new[]{"id","value"},
        properties=new{id=Text("search 결과의 id"),value=Text("새 값. 숫자도 문자열로 지정")}}};
    static readonly object Scenario=Text("scenario_list의 id. 예: 000-3");
    static readonly object Table=new{type="string",@enum=Wind.ScenarioBook.TableNames.Values.ToArray()};
    static readonly object OfficerChanges=new{type="array",minItems=1,maxItems=100,items=new{
        type="object",additionalProperties=false,required=new[]{"id","field","value"},
        properties=new{id=Text("장수 번호"),field=Text("officer_options의 항목, 전법 또는 특기 이름. 기재 전체는 \"기재\""),
            value=Text("새 값. 숫자나 선택지 이름. 전법과 특기는 0~3, 기재와 흥미는 쉼표로 나열하고 비우려면 \"없음\"")}}};
    static readonly object ScenarioChanges=new{type="array",minItems=1,maxItems=100,items=new{
        type="object",additionalProperties=false,required=new[]{"table"},
        properties=new{
            table=Table,
            action=new{type="string",@enum=Agent.ScenarioActions,description="set 값 바꾸기(기본), move 장수를 city로 이동, bring 장수를 city로 옮기고 그 세력에 넣기, owner_with_officers 도시 주인과 그곳 장수를 함께 바꾸기, add 외교·혼인·원수 기록 추가, delete 기록 삭제, reset 추가 도시를 풍운 기본값으로"},
            id=Text("scenario_search의 id 또는 정확한 이름. add에서는 생략"),
            city=Text("move와 bring의 목적지 도시 번호나 이름"),
            values=new{type="object",description="항목 이름과 새 값. 값은 숫자나 선택지 이름을 문자열로 지정",additionalProperties=new{type="string"}}}}};
    internal static readonly Dictionary<string,Tool> Tools=new(){
        ["officer_options"]=new("장수 상세 편집 항목의 범위와 선택지, 전법과 특기 이름, 기재 70종의 설명 조회",new(),[]),
        ["officer_search"]=new("공용 장수 정보 검색. 이름, 번호, 기재 이름으로 찾기",new(){
            ["query"]=Text("이름 일부, 정확한 번호 또는 기재 이름"),["offset"]=Number(0,10000),["limit"]=Number(1,100)},[]),
        ["officer_read"]=new("장수 한 명의 공용 능력치, 성향, 전법과 특기 단계, 기재 조회",new(){["id"]=Text("장수 번호 또는 정확한 이름")},["id"]),
        ["officer_write"]=new("장수의 공용 정보 변경안 검증. 모든 시나리오의 새 게임에 적용. confirm이 있으면 백업 후 저장",new(){
            ["revision"]=Revision,["changes"]=OfficerChanges,["confirm"]=Confirm},["revision","changes"],true),
        ["scenario_list"]=new("원작과 유저 시나리오 목록 조회",new(),[]),
        ["scenario_options"]=new("시나리오 표마다 편집할 항목과 범위, 선택지 이름 조회",new(){["scenario"]=Scenario},["scenario"]),
        ["scenario_search"]=new("시나리오의 이름, 설명, 주인공과 시작 상태 검색",new(){
            ["scenario"]=Scenario,["table"]=Table,["query"]=Text("이름이나 선택지 이름의 일부 또는 정확한 id"),
            ["offset"]=Number(0,10000),["limit"]=Number(1,100)},["scenario","table"]),
        ["scenario_write"]=new("시나리오 변경안 검증. 군주와 태수 정리, 함께 바뀌는 사실 시나리오도 보고. confirm이 있으면 백업 후 저장",new(){
            ["scenario"]=Scenario,["revision"]=Revision,["changes"]=ScenarioChanges,
            ["name"]=Text("유저 시나리오 이름. 23자까지"),["description"]=Text("유저 시나리오 설명. 6줄, 한 줄 33자까지"),
            ["heroes"]=Text("고르는 화면의 주인공 세 명. 장수 번호나 이름을 쉼표로 나열"),["confirm"]=Confirm},["scenario","revision"],true),
        ["scenario_create"]=new("기존 시나리오를 바탕으로 새 유저 시나리오 만들기",new(){
            ["scenario"]=Scenario,["name"]=Text("23자까지"),["description"]=Text("6줄, 한 줄 33자까지"),
            ["year"]=Number(184,999),["month"]=Number(1,12),["confirm"]=Confirm},["scenario","name","description"],true),
        ["scenario_menu"]=new("유저 시나리오를 게임 메뉴에 넣거나 빼기",new(){
            ["scenario"]=Scenario,["show"]=new{type="boolean"},["confirm"]=Confirm},["scenario","show"],true),
        ["scenario_delete"]=new("유저 시나리오 삭제 검토. confirm이 있으면 백업 후 삭제",new(){["scenario"]=Scenario,["confirm"]=Confirm},["scenario"],true),
        ["effect_list"]=new("비주얼 편집 가능한 기재 효과 목록 및 현재 revision 조회. 직접 작성한 루아는 제외",new(),[]),
        ["effect_options"]=new("발동 시점 목록과 선택한 시점의 노드 종류, 단자, 반환 방식, 연결 예시 조회. 생략 시 공격력",new(){
            ["event"]=Number(0,Wind.FlowGraph.Events.Length-1)},[]),
        ["effect_read"]=new("기재 효과의 이름, 설명, 편집 가능한 노드와 생성 코드 조회",new(){
            ["id"]=Text("effect_list의 id")},["id"]),
        ["effect_write"]=new("노드 효과 생성 또는 수정. effect_options로 단자를 확인하고 먼저 confirm 없이 코드를 검토한 후, 동일한 요청에 confirm만 추가하면 백업 후 저장",new(){
            ["id"]=Text("기존 효과 수정 시에만 지정. 새 효과는 확인 단계에서도 생략"),
            ["revision"]=Revision,["name"]=Text("효과 이름"),["description"]=Text("효과 설명"),
            ["flow"]=new{type="object",description="effect_read의 flow 또는 effect_options의 example 형식. 대소문자 유지",
                required=new[]{"Units","Wires"},additionalProperties=false,properties=new{
                    Units=new{type="array",items=new{type="object"},minItems=1,maxItems=128},
                    Wires=new{type="array",items=new{type="object"}}}},
            ["confirm"]=Confirm},["revision","name","description","flow"],true),
        ["status"]=new("연결 경로, 저장 권한, 편집 가능한 분류와 항목 수, 연결 파일과 주의 사항 조회",new(){["save"]=Save},[]),
        ["saves"]=new("연결 폴더의 PK 슬롯과 보조 파일 유무 조회",new(),[]),
        ["search"]=new("설정, 원작 밸런스 또는 슬롯 검색. 검색한 revision과 id를 patch에 사용",new(){
            ["save"]=Save,["query"]=Text("대상, 경로, 항목 또는 값의 일부"),["page"]=Text("분류 이름과 정확히 일치"),
            ["offset"]=Number(0,10000000),["limit"]=Number(1,100)},[]),
        ["patch"]=new("편집 허용된 수치 변경안 검증. confirm이 있으면 백업 후 반영",new(){
            ["save"]=Save,["revision"]=Revision,["changes"]=Changes,["confirm"]=Confirm},["revision","changes"],true),
        ["story_list"]=new("사용자 연의전 40칸과 등록 상태 조회",new(),[]),
        ["story_options"]=new("연의전 배경, 음악, 인물 배치, 조건 및 효과 목록",new(),[]),
        ["story_read"]=new("각본 전체 조회. 빈 칸이면 새 각본 예시 반환",new(){["slot"]=Slot},["slot"]),
        ["story_delete"]=new("사용자 각본의 모든 단계 삭제 검토. 삭제 전용 token을 confirm에 넣으면 백업 후 삭제",new(){
            ["slot"]=Slot,["revision"]=Revision,["confirm"]=Confirm},["slot","revision"],true),
        ["story_write"]=new("사용자 연의전 전체 검증. confirm이 있으면 지정 칸에 저장",new(){
            ["slot"]=Slot,["revision"]=Revision,["book"]=Book,["confirm"]=Confirm},["slot","revision","book"],true),
        ["story_preview"]=new("저장된 각본 또는 전달한 초안의 장면을 에디터에서 PNG로 렌더링. 단계와 대사는 1부터 시작",new(){
            ["slot"]=Slot,["book"]=Book,["stage"]=Number(1,4),["line"]=Number(1,10),
            ["mode"]=new{type="string",@enum=new[]{"dialogue","choice","resultA","resultB"}},
            ["season"]=new{type="string",@enum=new[]{"봄","여름","가을","겨울"}},["night"]=new{type="boolean"}},[])
    };
    internal static object List()=>Tools.Select(t=>new{name=t.Key,t.Value.description,
        inputSchema=new{type="object",properties=t.Value.fields,t.Value.required,additionalProperties=false},
        annotations=new{readOnlyHint=!t.Value.writes,destructiveHint=t.Value.writes,openWorldHint=false}});
    internal static void Check(string name,JsonElement args){
        if(!Tools.TryGetValue(name,out var tool))throw new ArgumentException("지원하지 않는 도구입니다.");
        Require(args.ValueKind==JsonValueKind.Object,"인수는 JSON 객체여야 합니다.");
        foreach(string key in tool.required)Require(args.TryGetProperty(key,out _),$"{key} 필수");
        foreach(var arg in args.EnumerateObject()){
            if(!tool.fields.TryGetValue(arg.Name,out var field))throw new ArgumentException($"잘못된 인수 {arg.Name}");
            var spec=JsonSerializer.SerializeToElement(field);
            var value=arg.Value;
            bool valid=spec.GetProperty("type").GetString() switch{
                "integer"=>value.TryGetInt32(out int n) && n>=spec.GetProperty("minimum").GetInt32() && n<=spec.GetProperty("maximum").GetInt32(),
                "array"=>value.GetArrayLength() is >=1 and <=100,
                "object"=>value.ValueKind==JsonValueKind.Object,
                "boolean"=>value.ValueKind is JsonValueKind.True or JsonValueKind.False,
                _=>value.ValueKind==JsonValueKind.String && (!spec.TryGetProperty("enum",out var set) ||
                    set.EnumerateArray().Any(item=>item.GetString()==value.GetString()))
            };
            Require(valid,$"인수 {arg.Name}의 형식 또는 범위를 확인하세요.");
        }
    }
}
