using System.Text.Json.Nodes;

namespace Wind;

sealed record TraitChoice(int Type,string? Script,string Label)
{
    public string Template { get; init; }="";
    public JsonNode? Values { get; init; }
    public JsonNode? Parameters { get; init; }

    public override string ToString()=>Label;

    public string Describe(int value,string parameter){
        if(Template.Length==0)return Type==0&&Script==null?"":"설명을 찾을 수 없습니다. 현재 배정은 그대로 유지됩니다.";

        string key=value.ToString();
        string number=Values?[key]?.GetValue<string>()??key;
        string p=parameter.Trim();
        if(p=="")p=Script==null?"0":"기본값";

        return Template.Replace("{value}",number).Replace("{param}",Parameters?[p]?.GetValue<string>()??p);
    }

    // 통합치트의 값 칸은 효과에 따라 대상 번호 또는 적용량을 뜻한다.
    public static IEnumerable<TraitChoice> SharedEffects(List<TraitChoice> choices){
        var tactics=choices.FirstOrDefault(c=>c.Type==161)?.Values;
        var groups=choices.FirstOrDefault(c=>c.Type==156)?.Values;
        var city=new JsonObject{["1"]="상업",["2"]="개발",["3"]="치안",["4"]="방어"};
        var weather=new JsonObject{["0"]="맑음",["1"]="흐림",["2"]="비",["3"]="호우",["4"]="눈"};
        var terrain=new JsonObject();
        for(int i=0;i<Workspace.TerrainNames.Length;i++)terrain[(i+1).ToString()]=Workspace.TerrainNames[i];

        foreach(var (type,template) in descriptions){
            var values=type switch{
                54 or 55=>city,201 or 203 or 204 or 209=>groups,
                230 or 231 or 250 or 264 or 267 or 275 or 281 or 284=>tactics,
                242=>weather,245=>terrain,
                274=>new JsonObject{["0"]="복병 기습 시 간파 무시",["1"]="지형에 관계없이 복병으로 배치",
                    ["2"]="복병 배치와 간파 무시 모두 적용"},
                _=>null
            };

            var parameters=type switch{
                287=>new JsonObject{["0"]="통상 공격만",["1"]="통상 공격과 전법"},
                289=>new JsonObject{["0"]="전법",["1"]="통상 공격"},
                291=>new JsonObject{["0"]="유지",["1"]="무효화"},
                _=>null
            };

            yield return new(type,null,
                $"{type}  "+(type==274?"복병 배치와 간파 무시"
                    :template.Replace("{value}","[값]").Replace("{param}","[매개변수]"))){
                Template=template,Values=values,Parameters=parameters
            };
        }
    }

    static readonly Dictionary<int,string> descriptions=new(){
        [54]="계절마다 소재 도시의 {value} 수치가 {param} 증가",
        [55]="계절마다 소재 도시의 {value} 수치가 {param} 감소",
        [56]="소재 도시 금 수입 {value}% 감소",
        [57]="태수나 군사일 때 금 수입 {value}% 증가",
        [59]="소재 도시 금 지출 {value}% 증가",
        [60]="태수나 군사일 때 금 지출 {value}% 감소",
        [61]="소재 도시 군량 수입 {value}% 감소",
        [62]="태수나 군사일 때 군량 수입 {value}% 증가",
        [63]="소재 도시 군량 지출 {value}% 증가",
        [64]="태수나 군사일 때 군량 지출 {value}% 감소",
        [65]="소재 도시의 병사 수입 {value}% 감소",
        [66]="파괴 효과량 {value}% 증가",[67]="선동 효과량 {value}% 증가",
        [69]="같은 도시의 의형제나 상생 무장과 내정할 때 반드시 연계",
        [70]="같은 도시의 의형제나 상생 무장과 단련할 때 반드시 연계",
        [71]="도시 활동 중 가세 가능한 의형제나 상생 무장이 반드시 가세",
        [72]="평정 명령 중 가세 가능한 의형제나 상생 무장이 반드시 가세",
        [73]="내정 상승량의 {value}%를 다른 항목마다 추가 적용 (치안 1은 다른 항목 3으로 환산)",
        [74]="상한에 이르지 않은 다른 내정 항목 하나에 상승량의 {value}% 추가 적용",
        [94]="소재 도시의 풍작 확률이 {value}%포인트 상승",
        [114]="악역무도 연동 · 태수일 때 매년 금과 병사가 늘고 치안이 하락합니다. 악명이 높을수록 효과가 커집니다.",
        [115]="악역무도 연동 · 태수일 때 매년 금과 병사가 늘고 치안이 하락합니다. 악명이 높을수록 효과가 커집니다.",
        [195]="자기 부대 선공치 {value} 증가 (중복 시 최댓값)",
        [196]="자기 부대 선공치 {value} 감소 (중복 시 최댓값)",
        [198]="공격 측으로 출전할 때 방어력 {value} 감소",
        [200]="수비 측으로 출전할 때 방어력 {value} 감소",
        [201]="{value} 부대 지휘 시 공격력 {param} 증가",
        [203]="{value} 부대 지휘 시 방어력 {param} 감소",
        [204]="{value} 부대 지휘 시 이동 소모 {param} 증가",
        [205]="공격 측으로 출전할 때 방어력 {value} 증가",
        [206]="수비 측으로 출전할 때 공격력 {value} 증가",
        [207]="전의가 {param} 이상이면 공격력 {value} 증가",
        [209]="{value} 전법에 피격 시 방어력 {param} 감소",
        [211]="불 계열 전법에 피격 시 방어력 {value} 감소",
        [213]="전의가 {param} 미만이면 매일 주변 아군의 전의가 {value} 감소",
        [214]="적 격파 시 자신의 전의 {value} 증가",
        [215]="적 격파 시 아군 전체의 전의 {value} 증가",
        [216]="무력 {param} 미만인 적을 공격하면 병종 전법 공격력 {value} 증가",
        [217]="아군 부대 수가 적 이상이면 공격력 {value} 증가",
        [218]="남은 병력이 출진 시의 {value}% 이하면 방어력 {param} 증가",
        [222]="적 부대가 더 많으면 공격력 {value} 감소",
        [223]="아군 부대 수가 적 이상이면 공격력 {value} 감소",
        [224]="만병 또는 병력 {value} 초과 정예보병을 근위병으로 전환",
        [225]="유목기병 또는 병력 {value} 초과 정예기병을 친위대로 전환",
        [226]="연노병 또는 병력 {value} 초과 정예궁병을 금위궁으로 전환",
        [227]="유목기병 또는 병력 {value} 초과 정예기병을 호표기로 전환",
        [228]="적 부대가 더 많으면 방어력 {value} 증가",
        [229]="아군 부대 수가 적 이상이면 방어력 {value} 증가",
        [230]="{value} 최소 사거리 1칸 감소 (최소 0칸)",
        [231]="{value} 최대 사거리 1칸 증가",
        [232]="전의 {param} 이상일 때 주변 적군 공격력 {value} 감소",
        [233]="전의 {param} 이상일 때 주변 적군 방어력 {value} 감소",
        [234]="전의 {param} 이상일 때 자신을 제외한 주변 아군 공격력 {value} 증가",
        [235]="전의 {param} 이상일 때 자신을 제외한 주변 아군 방어력 {value} 증가",
        [236]="전의 {param} 이상이면 매일 최대 병력의 {value}% 회복",
        [237]="풍속 {value}단계에서 공격력 {param} 증가",
        [242]="날씨가 {value}일 때 방어력 {param} 증가",
        [245]="지형이 {value}일 때 공격력 {param} 증가",
        [249]="전투 시작 시 모든 전법을 {value}회씩 사용 가능하도록 설정",
        [250]="전투 시작 시 {value} 사용 횟수를 {param}회로 설정",
        [251]="궁병 전법의 최대 사거리 1칸 증가",
        [252]="강격 관통 공격과 맹돌 주변 동시 공격 적용",
        [253]="연격과 기사 사용 시 반드시 점화",
        [254]="분기와 고무의 효과가 주변 아군에게도 적용",
        [255]="보병·기병·궁병 전법을 병종 제한 없이 사용",
        [256]="매 턴 공격과 전법 등 주요 행동을 두 번 실행 가능",
        [257]="교란·급습·요격은 반드시 상태이상 유발, 복병 기습 성공 시 반드시 공황 유발",
        [258]="주변 적에게 동시에 매성을 사용하고 냉정을 무시",
        [259]="함선 종류와 탑승 조건을 무시하고 함선 전법 사용",
        [260]="함선 종류 조건을 유지하면서 지상에서도 함선 전법 사용",
        [261]="지형·함선 화재로 입는 병력·전의 피해 {value}% 증가",
        [262]="지형·함선 화재로 입는 병력·전의 피해 {value}% 감소",
        [263]="낙뢰를 제외한 군략·둔갑 전법의 지형과 날씨 제한 해제",
        [264]="{value} 전법의 지형과 날씨 제한 해제",
        [265]="자신에게 치료 사용 가능, 주변 아군의 상태이상 회복 및 소화",
        [266]="자신의 차례에 통상 공격 사거리 1칸 증가",
        [267]="병기 전법 {value} 사용 횟수 1회 추가",
        [268]="충차가 직선으로 3개 부대를 공격하며 위력을 {value}로 설정",
        [269]="투석 최대 사거리 4칸, 일반 부대 상대 위력을 {value}로 설정",
        [270]="저지·혼란·공황 무효 (함정·매복·성걸 제외)",
        [271]="함정·매복·성걸을 포함해 저지·혼란·공황 무효",
        [272]="자신의 차례에 통과 가능한 험지의 이동 비용을 평지와 같게 적용",
        [273]="수비 측 총대장·참군일 때 함정 예측과 간파를 무시하고 전의를 {value}만큼 추가로 감소",
        [274]="복병 효과 · {value}",
        [275]="{value}의 주효과와 부효과에 범위 도형 {param}번 적용",
        [276]="공격 시 적의 반격을 받지 않음 (절대반격 포함)",
        [277]="반격할 수 없는 통상 공격과 전법에도 반격 가능",
        [278]="반격 피해량 {value}% 증가",
        [279]="적 부대가 더 많으면 방어력 {value} 감소",
        [280]="아군 부대 수가 적 이상이면 방어력 {value} 감소",
        [281]="{value} 사용에 필요한 전의 {param} 감소 (최소 0)",
        [282]="모든 전법 사용에 필요한 전의 {value} 감소 (최소 0)",
        [283]="여성 무장이 여성 없는 적 부대를 공격할 때 공격형 전법 위력 {value} 증가",
        [284]="{value} 효과량 {param} 증가 (매성은 전의 감소량 증가)",
        [285]="저지·혼란·공황 상태의 적을 공격할 때 공격형 전법 위력 {value} 증가",
        [286]="피격 전 병력이 {value}명을 초과하면 해당 공격으로 병력이 {value}명 아래로 떨어지지 않음",
        [287]="적이 실제로 잃은 병력의 {value}% 흡수 ({param})",
        [288]="적 부대 격파 시 {value}% 확률로 적 무장의 명품 1개 획득",
        [289]="{param}으로 받는 피해를 최대 {value}로 제한",
        [290]="적의 책략 무효 (신산화계 제외)",
        [291]="적 격파 시 포박 확률 {value}%포인트 증가, 명마의 퇴각 보장 {param}"
    };
}
