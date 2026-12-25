using System.Globalization;
using S8.Scripting;

namespace S8.AiMod;

// The "인공지능" tab. One row picks the level of the computer forces' strategy:
//   기본   the game as it is;
//   어려움 the changes the well known AI patch makes, done here with the game's own
//          tuning values and a few small code items;
//   극악   on top of that: stronger values, faster work in the cities, more goods
//          sent to the front, and the weak point reading of item 6.
// Under it, every item and value has its own row that follows the level unless the
// player sets it. The choices are kept in scripts/ai_settings.txt.
//
// A code item's sites are checked against the game's own bytes before the native
// side writes, so an item whose sites another mod already changed is refused,
// never stacked. A settings item changes the game's tuning values in place.
public static class AiProfile
{
    private static readonly string[] StallScopes = ["기존 2단계", "도시", "세력", "도시와 세력"];
    private static int StallScopeOf(IReadOnlyDictionary<string, string> saved) =>
        saved.TryGetValue("stall_scope", out var value) && int.TryParse(value, out int scope) && scope is >= 0 and <= 3
        ? scope : 0;

    public const int LevelRow = 1, StallScopeRow = 2, FirstItemRow = 10, FirstValueRow = 100;

    // Policy: the native code item, 0 for a settings item. From: the lowest level
    // that turns the item on (3: never by level). Values: parameter, 어려움, 극악.
    public sealed record Item(string Key, string Label, string Description, int Policy, int From,
        params (int Parameter, int Hard, int Extreme)[] Values);

    public sealed record Value(int Parameter, string Label, string Description, int[] Choices, string Unit,
        int? Hard = null, int? Extreme = null);

    public static readonly IReadOnlyList<Item> Items =
    [
        new("march_decisions", "출진 판단과 권고 실패 대응",
            "【출진 판단과 권고 실패 대응】\n컴퓨터 세력의 출진 후보와 우선순위를 조정합니다.\n" +
            "주인공 소속 도시만 따로 받던 공격 유예와 문턱을 없애고,\n빈 도시 판정을 바로잡습니다.\n" +
            "항복 권고를 거절당한 달과 다음 달에 전력 평가가 1.10 이상이면 그 상대의 공격 점수를 1.25배로 올립니다.\n다시 권고할 수도 있습니다.", 1, 1),
        new("honor_surrender", "의리 높은 군주의 권고 수락 억제",
            "【의리 높은 군주의 권고 수락 억제】\n의리가 높은 군주는 항복 권고를 좀처럼 받아들이지 않습니다.", 2, 1),
        new("peaceful_rulers", "평화 성향 군주의 출진 제한 해제",
            "【평화 성향 군주의 출진 제한 해제】\n게임이 따로 정해 둔 군주 열한 명은 빈 도시로 출진하지 않고\n" +
            "다른 세력을 칠 때도 출진 확률이 50 깎입니다.\n켜면 이 군주들도 다른 군주와 같은 기준으로 판단합니다.", 3,
            1),
        new("rivalry_check", "이호경식 출진도 전력 확인",
            "【이호경식 출진도 전력 확인】\n이호경식에 걸린 세력은 전력을 따지지 않고 출진합니다.\n" +
            "켜면 이 출진도 다른 출진처럼 병력 우위를 먼저 확인합니다.", 4, 1),
        new("stalled_forces", "교착 상태에서 출진 기준 완화",
            "【교착 상태에서 출진 기준 완화】\n선택한 판정 범위에서 교착 상태가 되면 한 단계마다\n" +
            "출진 확률을 20 올리고 병력 우위 문턱을 15 낮춥니다.\n\n" +
            "저장을 불러오면 기록을 초기화합니다.", 5, 1),
        new("weak_points", "빈틈 노리기",
            "【빈틈 노리기】\n도시가 노리는 상대 도시의 수비 병력을 자기 병력과 견줍니다.\n" +
            "세 배 이상이면 그 달의 출진 확률을 30, 두 배 이상이면 15 올리고,\n" +
            "상대의 7할에 못 미치면 25 낮춰 병력을 아낍니다.\n" +
            "병사가 1.5배·2배·3배 이상이면 병력 우위 문턱도 40·70·100 깎습니다.\n" +
            "게임은 편성한 부대만 상대 방어와 견주어서, 병사가 몇 배 많아도 출진을 접기 때문입니다.\n약한 곳은 놓치지 않고, 질 싸움은 걸지 않습니다.", 6, 2),
        new("short_grace", "시나리오 초반 출진 유예 단축",
            "【시나리오 초반 출진 유예 단축】\n컴퓨터 세력은 시나리오 시작 뒤 24개월 동안 다른 세력을 치지 않습니다.\n"
            +
            "어려움은 6개월로 줄이고, 극악은 없앱니다.\n" +
            "게임 설정의 컴퓨터 성향에 따라 어떤 출진도 하지 않는 기간(12/9/6개월)도\n6개월, 극악은 3개월로 맞춥니다.",
            0, 1, (9, 6, 0), (38, 6, 3), (39, 6, 3), (40, 6, 3)),
        new("eager_attack", "출진 시도 확률 상향",
            "【출진 시도 확률 상향】\n달마다 도시가 출진을 검토할 기본 확률은 25%입니다.\n어려움은 70%, 극악은 85%로 올립니다.\n" +
            "출진하려면 병력 우위와 군량 조건은 여전히 맞아야 합니다.", 0, 1, (10, 70, 85)),
        new("active_stance", "소극적인 세력도 적극적으로",
            "【소극적인 세력도 적극적으로】\n게임 설정의 컴퓨터 성향이 낮아도 세력의 적극성을 높게 치고,\n출진에 필요한 무장 수 문턱을 가장 낮은 단계로 맞춥니다.", 0, 1,
            (21, 2, 3), (22, 2, 3), (23, 1, 1), (24, 1, 1)),
        new("easy_prey", "약한 세력 우선 공격",
            "【약한 세력 우선 공격】\n자기 전력이 상대의 다섯 배를 넘으면 그 세력을 먼저 노립니다.\n어려움은 네 배, 극악은 세 배부터 먹잇감으로 봅니다.", 0, 1, (25, 4, 3)),
        new("vacant_cities", "빈 도시 점령 적극화",
            "【빈 도시 점령 적극화】\n빈 도시로 출진하는 데 필요한 적극성을 2에서 1로 낮춥니다.\n극악은 적극성 1마다 붙는 확률도 20%에서 50%로 올립니다.",
            0, 1, (11, 1, 1), (12, 20, 50)),
        new("front_officers", "전선 도시 무장 집중",
            "【전선 도시 무장 집중】\n전선 도시에 채우려는 무장 수는 세 단계로 5/8/10명입니다.\n어려움은 7/11/14명, 극악은 8/12/16명으로 늘립니다.\n" +
            "후방에 남겨 두는 무장 수는 그대로입니다.", 0, 1, (13, 7, 8), (14, 11, 12), (15, 14, 16)),
        new("rear_supply", "후방 물자의 전선 수송 확대",
            "【후방 물자의 전선 수송 확대】\n후방 도시가 남겨 두는 군량과 병사를 수용량의 2할에서 1할로 줄이고,\n" +
            "남겨 두는 금을 3000에서 1500(극악 1000)으로 줄입니다.\n극악은 전선 도시가 받으려는 병사도 수용량의 1.2배에서 1.5배로 늘립니다.\n" +
            "남는 만큼 그 달에 바로 전선으로 보냅니다.\n수송·행정 담당자를 보전하고, 출발 직전에 목적지 수요와 여유 물자를 다시 확인합니다.\n자원을 만들어 주지는 않습니다.", 23, 1,
            (16, 1, 1), (17, 1, 1), (18, 1500, 1000), (37, 12, 15)),
        new("schemes", "계략 적극 사용",
            "【계략 적극 사용】\n컴퓨터 세력이 이웃 도시에 계략 다섯 가지(파괴·선동 등)를 걸\n기본 확률은 10%에 감점 10이 붙습니다.\n" +
            "기본 확률을 20%(극악 30%)로 올리고 감점을 없앱니다.\n치기 전에 상대 도시의 방어와 치안부터 깎습니다.", 0,
            2,
            (26, 20, 30), (27, 20, 30), (28, 20, 30), (29, 20, 30), (30, 20, 30),
            (31, 0, 0), (32, 0, 0), (33, 0, 0), (34, 0, 0), (35, 0, 0)),
        new("city_work", "컴퓨터 세력의 내정 가속",
            "【컴퓨터 세력의 내정 가속】\n도시 임무를 맡은 무장이 한 달에 내정을 처리하는 횟수는 숙련도로 정해집니다.\n"
            +
            "컴퓨터 세력의 무장만 그 횟수를 두 배로 늘려 후방 도시가 빨리 자라게 합니다.\n플레이어 세력의 무장은 그대로입니다.", 7, 2),
        new("small_drafts", "징병 문턱 낮춤",
            "【징병 문턱 낮춤】\n도시는 한 번에 2000명 이상 뽑을 수 있을 때만 징병합니다.\n1500명(극악 1000명)으로 낮춰 병력을 끊기지 않게 채웁니다.", 0, 2, (36, 1500, 1000)),
        new("roaming_forces", "방랑군의 본거 이동 적극화",
            "【방랑군의 본거 이동 적극화】\n컴퓨터 방랑군이 본거를 옮길 기본 확률은 10%입니다.\n어려움은 25%, 극악은 40%로 올립니다.", 0, 1, (19, 25, 40)),
        new("formation_budget", "군량·장비 예산에 맞춘 편성",
            "【군량·장비 예산에 맞춘 편성】\n도시의 군량이 편성한 부대를 먹이기에 모자라면 게임은 출진을 접습니다.\n군량이 그 부대의 4할 이상을 감당하면, 감당하는 만큼으로 부대마다 병사를 줄여 출진합니다.\n" +
            "컴퓨터 도시의 출진 편성을 마친 뒤, 실제 금과 연구된 장비 비용으로 병과·병기를 다시 맞춥니다.\n병기가 필요한 전장은 그 비용을 먼저 남기고, 예산 안에서 원래 병과·병기로 되돌립니다.\n" +
            "부장 후보의 적성과 특기·기재 증가분을 비교하고 선발 뒤에도 조합을 재검토합니다.\n자원 차감은 원본 출진이 처리하며, 병사가 줄어든 만큼 병력 우위도 다시 확인합니다.", 8, 1),
        new("support", "원군을 헤아린 출진",
            "【원군을 헤아린 출진】\n노리는 도시 둘레의 도시를 봅니다. 상대 세력의 이웃 도시 병사가 우리 도시의 병사만큼 되면\n병력 우위 문턱을 20 올려 신중해지고, 우리 세력의 다른 이웃 도시 병사가 그 두 배를 넘으면 15 낮춥니다.", 9, 1),
        new("governor_carries", "수송 담당이 없으면 태수가",
            "【수송 담당이 없으면 태수가】\n도시에 손이 빈 무장이 없으면 게임은 그 달의 수송을 건너뜁니다.\n켜면 그때도 태수를 후보로 올립니다. 태수가 이미 행동했거나 움직일 수 없으면 수송하지 않습니다.", 10, 1),
        new("turn_order", "세력 처리 순서 돌리기",
            "【세력 처리 순서 돌리기】\n세 달마다 먼저 행동하는 세력이 한 자리씩 바뀝니다. 세력 구성이 바뀌면 기준 순서를 새로 잡습니다.\n전투 안의 행동 순서에는 영향을 주지 않습니다.", 11, 1),
        new("repeated_defeats", "거듭 진 상대는 피하기",
            "【거듭 진 상대는 피하기】\n같은 출발 도시에서 같은 목표에 두 번 이상 연패하면 목표 점수를 75%로 낮춥니다.\n승리하거나 양쪽 도시 중 한 곳의 소속이 바뀌면 기록을 지웁니다.\n" +
            "12개월이 지난 뒤에도 36개월까지는 그때보다 전력이 1할 늘지 않았으면 계속 피합니다.\n" +
            "늦게 오는 원군에 뒤집힐 뻔한 목표는 3개월 동안 15% 낮춥니다.\n\n" +
            "방랑군은 수비 측의 이웃 원군까지 헤아립니다. 출진하지 못한 도시는 다음 후보 판단에서 한 번 제외합니다.\n" +
            "같은 세력의 같은 도시를 12개월 이내에 두 번 공격해 빼앗지 못하면 마지막 실패 후 3개월까지 피합니다.\n두령·주둔지·목표 소유 세력이 바뀌면 해당 기록을 지웁니다.\n\n" +
            "기록은 저장을 불러오거나 시나리오를 바꾸면 초기화합니다. 플레이어가 수비한 전투도 컴퓨터 세력의 패배로 기록할 수 있습니다.", 12, 1),
        new("resupply", "싸운 도시 먼저 채우기",
            "【싸운 도시 먼저 채우기】\n출진한 도시의 군량·병사·금 요청을 1.5배로 늘리고 500명만 뽑을 수 있어도 징병합니다.\n" +
            "후방 수송과 함께 켜면 지난 3개월의 수송 기록과 현재 재고를 비교해 전선의 부족분을 먼저 보냅니다.\n" +
            "최근 잰 전력비가 70~99%인 전선도 급한 보강 대상으로 견줍니다.\n" +
            "주공 집중도 켜면 최대 6개월간 목표와 소유 세력을 추적합니다. 두 차례 이상 보급한 도시의 요청은 남은 부족분을 기준으로 조정합니다.", 13, 1),
        new("front_retreat", "함락 때 새 전선 도시로 퇴각",
            "【함락 때 새 전선 도시로 퇴각】\n컴퓨터 세력의 도시가 함락되면, 물러나는 수비 무장과 병사를 함락된 도시와 맞닿은 자기 도시 가운데\n이번 함락으로 처음 적과 맞닿게 된 후방 도시로 보냅니다. 그런 도시가 여럿이면 나눠 보내고, 없으면 게임 그대로 둡니다.\n" +
            "주인공이 군주인 세력과 주인공이 도독인 군단은 게임 그대로 둡니다.", 26, 1),
        new("retreat_wounded", "물러난 수비군의 부상병을 전선 도시에",
            "【물러난 수비군의 부상병을 전선 도시에】\n「함락 때 새 전선 도시로 퇴각」이 켜져 있을 때, 함락된 도시에서 물러난 수비군의 부상병도\n그 전선 도시에 남겨 회복시킵니다. 풍운 모드의 부상병 규칙을 씁니다.", 27, 2),
        new("income_by_office", "플레이어 수입 판정을 직위에 맞춤",
            "【플레이어 수입 판정을 직위에 맞춤】\n게임은 플레이어가 속한 세력의 모든 도시에 플레이어용 수입·징병 기준을 씁니다.\n켜면 군주일 때는 세력 전체, 도독일 때는 맡은 군단, 태수일 때는 맡은 도시에만 그 기준을 쓰고\n나머지 도시는 컴퓨터 세력의 도시와 같은 기준으로 계산합니다.\n수입을 몇 배로 늘리는 기능은 아닙니다.", 14, 1),
        new("main_effort", "주공 집중",
            "【주공 집중】\n세력마다 전략 차례(한 철에 한 번)에 이웃한 상대 도시 가운데 주공 하나를 고릅니다.\n" +
            "가치: 개발·상업·기술의 합에 도시 크기 가중치 1.5·1.0·0.7을 곱합니다.\n" +
            "수비: 병사를 뛰어난 무장 셋의 통솔·무력으로 0.5~1.5배 치고,\n목표에 닿은 수비 세력과 동맹 도시 병사의 절반을 원군으로 더합니다.\n" +
            "우리 도시 하나의 전력이 그 값의 1.15배를 넘는 곳 가운데, 수비에 견주어 가치가 가장 큰 도시를 칩니다.\n" +
            "도시가 1·2·3곳뿐인 세력은 점수를 2·1.5·1.25배로 쳐 먼저 노립니다.\n\n" +
            "망치: 그 둘레에서 가장 강한 우리 도시가 출진합니다. 물자를 두 배 요청하고 무장도 먼저 모읍니다(한 달 6명까지).\n" +
            "모루: 주공 도시에 닿은 나머지 우리 도시는 그 차례의 독립 공격을 쉬고 원군으로 남습니다.\n" +
            "부공: 지력 70 이상인 군주는 다른 도시로 적 원군의 출발지를 함께 칩니다. 두 공격 모두 우세 115 이상이어야 합니다.\n" +
            "전격: 도시를 빼앗으면 다음 차례에 그 도시에 닿은 상대 도시를 먼저 노립니다.\n" +
            "원군은 군량과 상위 10명의 사병을 고려해 7일 안에 도착하면 70%, 이후에는 도착일에 따라 50~70%를 반영합니다.\n" +
            "비동맹 방랑군의 주둔지와 이웃 도시는 전선으로 보고 병사를 최소 2할 남깁니다. 그 밖의 적 도시 출진은 1~4할을 남깁니다.\n" +
            "재배치한 무장은 같은 세력과 배치 도시에 있는 동안 6개월간 다시 옮기지 않습니다.\n" +
            "편성을 마친 뒤 다시 재어 수비에 못 미치면 출진을 접습니다. 무장이 한 명뿐인 도시는 전력을 절반으로 칩니다.\n" +
            "주공이 출진하지 못하면 이웃 도시에서 같은 목표를 칠 대체 주공을 찾습니다.\n\n" +
            // The native side refuses a tab whose row description reaches 1024 characters.
            "병사나 무장을 만들어 주지는 않습니다.", 15, 2),
        new("event_attack", "전기 중 출진 문턱 감면 축소",
            "【전기 중 출진 문턱 감면 축소】\n원작이 출진 보정을 허용한 전기에서 전력 문턱을 50 대신 25만 낮춥니다. 출진 확률 가산 50은 그대로입니다.\n" +
            "숙적 상대 감면은 별도로 적용됩니다. 여기서 직접 켤 때만 적용됩니다.", 29, 3),
        new("turn_reverse", "세력 처리 순서 뒤집기",
            "【세력 처리 순서 뒤집기】\n세력 처리 순서 돌리기가 켜져 있을 때만 적용됩니다.\n세 달마다 돌리는 대신 기준 순서의 마지막 세력부터 거꾸로 진행합니다.", 30, 3),
        new("battle_defender_sight", "전투: 수비측 자동 부대 전체 시야",
            "【전투: 수비측 자동 부대 전체 시야】\n수비측 컴퓨터 부대는 전장 전체의 생존 부대를 보고 판단합니다.\n" +
            "플레이어 수비측과 직접 조작 부대는 원래 시야를 사용합니다.\n화면의 안개와 표시 범위는 바꾸지 않습니다.",
            17, 1),
        new("battle_tactics", "전투: 수비 구역과 요격 판단",
            "【전투: 수비 구역과 요격 판단】\n원래 방침 판단 뒤에 성·관문·방어 건물 주변의 수비 구역과 적 분포를 비교합니다.\n" +
            "본진 주변은 5칸, 외곽 거점은 3칸을 핵심 구역으로 삼고, 요격 범위는 각각 12칸과 7칸입니다.\n" +
            "지휘관과 거점의 수비대를 남기고, 병력·사기로 추정한 주변 전력이 우세할 때 요격합니다.\n" +
            "주변 전력이 두 배 이상이면 진출 한계를 6칸 넓혀 돌파를 시도합니다.\n" +
            "양측 컴퓨터 부대는 공격 후보 안에서 약한 부대·격파 가능한 부대와, 호위가 적고 전력이 낮은 지휘관을 먼저 노립니다.\n" +
            "이동과 전법 실행은 게임의 경로·사거리 검사를 그대로 거칩니다. 플레이어 소속 부대에는 적용하지 않습니다.",
            18, 1),
        new("battle_arrival", "전투: 도착한 원군도 즉시 행동",
            "【전투: 도착한 원군도 즉시 행동】\n턴 끝의 원군 도착을 행동 완료 표시 해제보다 먼저 처리합니다.\n" +
            "새로 도착한 원군도 다음 부대 처리에서 행동할 수 있습니다. 양측에 적용됩니다.\n" +
            "다른 모드가 같은 순서를 이미 적용한 경우 그 변경을 덮어쓰지 않습니다.", 19, 1),
        new("battle_placement", "전투: 수비 원군의 본진 인근 배치",
            "【전투: 수비 원군의 본진 인근 배치】\n컴퓨터 수비측 원군이 지휘관 주변 1~5칸의 빈칸에 도착하도록 합니다.\n"
            +
            "지휘관 위치가 없으면 본진을 기준으로 삼고, 배치 가능한 칸이 없으면 원래 위치 선택을 사용합니다.\n" +
            "공격측과 플레이어 수비측은 그대로입니다. 다른 모드가 도착 위치 호출을 바꿨으면 중복 적용하지 않습니다.",
            20, 1),
        new("battle_outposts", "전투: 첫날 외곽 거점 수비대 편성",
            "【전투: 첫날 외곽 거점 수비대 편성】\n컴퓨터 수비측의 요새·관문 같은 외곽 거점에, 1일째에 성 수비대 일부를 수비대로 보냅니다.\n" +
            "거점마다 우리 전력의 3할이 될 때까지 거점에 가까운 부대부터 보내고, 성에는 지휘관 말고 두 부대 이상을 남깁니다.\n" +
            "원래 그 거점을 지키던 부대가 있으면 그만큼 덜 보냅니다. 수비 지정은 게임의 원래 함수를 씁니다.\n" +
            "게임은 「전투: 수비측 거점 철수 시작 턴」(기본 5턴)부터 주변에 적이 없는 외곽 수비대를 본진으로 되돌립니다.", 25, 3),
        new("governor_employ", "부하 후보가 없으면 태수도 등용",
            "【부하 후보가 없으면 태수도 등용】\n컴퓨터 도시의 등용 담당 후보가 없을 때 태수를 추가로 검토합니다.\n" +
            "행동 가능 여부와 등용 대상·자원·성공 조건은 게임의 원래 검사를 사용합니다.\n" +
            "치트의 같은 독립 기능은 이 항목을 켠 동안 꺼 두고, 끄면 원래 선택을 복원합니다.\n치트 설정 변경은 게임을 다시 켜야 적용됩니다.", 21, 1),
        new("governor_schemes", "부하 후보가 없으면 태수도 계략",
            "【부하 후보가 없으면 태수도 계략】\n컴퓨터 도시의 계략 담당 후보가 없을 때 태수를 추가로 검토합니다.\n" +
            "선동·내통·매복·파괴·이간의 행동 가능 여부와 대상·자원·성공 조건은 게임의 원래 검사를 사용합니다.\n" +
            "치트의 같은 독립 기능은 이 항목을 켠 동안 꺼 두고, 끄면 원래 선택을 복원합니다.\n치트 설정 변경은 게임을 다시 켜야 적용됩니다.", 22, 1),
        new("historical", "역사적 AI",
            "【역사적 AI】\n「켬」이면 컴퓨터 세력이 역사에서 영향력을 가졌던 지역을 먼저 노립니다.\n" +
            "「끔」이면 지역을 가리지 않습니다(비역사적).\n\n" +
            "군주마다 도시에 선호도를 매긴 표를 씁니다. 보통 도시가 100, 근거지가 300입니다.\n" +
            "도시가 노리던 이웃보다 선호도가 높은 이웃이 있으면 그쪽을 치고,\n" +
            "「주공 집중」이 켜져 있으면 주공 점수에도 선호도를 곱합니다.\n" +
            "선호도가 0인 도시는 그 군주가 치지 않습니다.\n" +
            "세력권 안에 칠 곳이 남은 동안에는 세력권 밖을 치지 않습니다.\n" +
            "후계자는 같은 가문의 지역을 이어받습니다(조조→조비, 유비→유선, 손책→손권).\n\n" +
            "연의전 사건도 지킵니다. 아직 일어나지 않은 사건이 요구하는 도시와 군주,\n" +
            "황제가 머무는 도시는 다른 컴퓨터 세력이 치지 않습니다.\n\n" +
            "표는 모드 폴더 assets 의 historical-regions.json, historical-events.json 이고\n" +
            "직접 고칠 수 있습니다. 표에 없는 군주는 지역을 가리지 않습니다.\n" +
            "단계로는 켜지지 않고, 여기서 직접 켤 때만 적용됩니다.", 16, 3),
        new("wide_relief", "원군 범위 확대",
            "주인공이 군주인 세력은 공격·수비 모두 게임의 보주 개방 상태에 따릅니다. 그 밖의 세력은 두 도시 거리까지 원군을 찾고, 주인공이 속하지 않은 세력은 더 먼 자국 도시 한 곳도 검토합니다. 끄면 모든 세력이 게임의 원군 범위를 사용합니다. 단계 따름은 주공 집중 또는 역사적 AI가 켜져 있을 때 적용됩니다.", 24, 3),
        new("wandering_attack", "주둔 방랑군 토벌",
            "일반 공격이 성립하지 않으면 자기 도시에 있는 비동맹 방랑군을 검토합니다.\n우호도가 낮은 순서로, 같은 경우에는 방어력이 낮은 순서로 고릅니다.\n태수 성향으로 출진을 추첨하고 선발된 원군 전력을 합산합니다. 주인공 소속 세력은 토벌을 시작하지 않습니다.", 28, 2),
        new("strong_relief", "수비 원군의 초기 평가 강화",
            "「싸운 도시 먼저 채우기」를 쓸 때 적용합니다.\n기본 계수 35 대신 70을 쓰고, 7일 이내 도착하는 수비 원군은 전력의 70%를 반영합니다.", 31, 3),
        new("weighted_assault", "공격 지원군으로 열세 만회",
            "「싸운 도시 먼저 채우기」를 쓸 때 적용합니다.\n공격력이 방어력의 95% 이상이면서 열세일 때 공격력의 10%까지 지원을 더합니다.\n켜면 도착일을 반영한 방어력, 끄면 수비 원군 전력을 전부 더한 방어력에 도달해야 지원을 인정합니다.", 32, 2),
        new("measured_march", "출진 전력비 하한과 재탐색",
            "【출진 전력비 하한과 재탐색】\n문턱 감면이 겹쳐도 전력비가 100% 미만이면 출진하지 않습니다.\n" +
            "근소 우위 출진 확률은 전력비 105% 미만에서 20%, 110% 미만에서 40%를 넘지 않습니다.\n" +
            "군단 목표가 아닌 이웃은 점수가 30%에 못 미치면 후보에서 뺍니다. 전선이 6개월·9개월 막히면 20%·10%로 낮춥니다.\n\n" +
            "출진하려던 공격이 편성·군량·전력에서 막히면 같은 차례에 다른 이웃을 최대 5곳까지 다시 검토합니다.\n" +
            "주공 집중이 고른 출진에는 하한과 재탐색을 적용하지 않습니다. 재탐색은 플레이어 세력에도 적용하지 않습니다.", 33, 1),
        new("private_selection", "사병이 많은 무장 먼저 편성",
            "【사병이 많은 무장 먼저 편성】\n컴퓨터 세력의 출진 무장을 고를 때 사병 1,000명마다 점수를 5% 올립니다. 최대 100%입니다.\n" +
            "「거듭 진 상대는 피하기」도 켜져 있으면, 두 번 이상 진 목표에는 무장 순서를 조금 바꿔 같은 편성을 되풀이하지 않습니다.", 34, 1),
        new("staff_guard", "전선 무장 보호",
            "【전선 무장 보호】\n전선 도시의 동원 병력을 채우는 데 필요한 사병 상위 무장은 행정·내정 후보에서 뺍니다. 내정을 맡을 한 사람은 남깁니다.\n" +
            "전선에 새로 배치된 무장은 3개월 동안 다시 옮기지 않습니다. 행동을 마치거나 그 도시가 전선이 아니게 되면 풀립니다.", 35, 1),
        new("gold_supply", "전선 병기 자금 보급",
            "【전선 병기 자금 보급】\n병기를 갖춰야 하는 전장과 맞닿은 전선 도시가 예상 출진 병력에 맞춰 금 20,000~80,000을 목표로 요청합니다.\n" +
            "최근 12개월 안에 병기 값이 모자랐으면 그때 쓴 금액과 부족분에 10,000을 더한 값도 견주어 큰 쪽을 씁니다.\n"
            +
            "수입이 봉급보다 많은 후방 도시는 금 10,000을 남기고 20,000까지 보냅니다.", 36, 1),
        new("roaming_retreat", "막힌 방랑군의 근거지 이동",
            "【막힌 방랑군의 근거지 이동】\n같은 도시에 두 번 이상 졌거나 이웃 원군에 두 달 이상 막힌 방랑군은 이동 확률이 있을 때 반드시 옮깁니다.\n" +
            "옮길 곳은 도시와 이웃 원군의 전력을 견주어 1할 넘게 약한 후보로 바꿉니다. 근거지를 가진 세력의 이웃 도시도 후보에 넣습니다.\n" +
            "이동에 실패한 도시는 3개월 동안 뒤로 미룹니다. 전투 기록은 「거듭 진 상대는 피하기」가 켜져 있어야 쌓입니다.", 37, 1),
    ];

    public static readonly IReadOnlyList<Value> Values =
    [
        new(1, "출진 병력 우위 문턱",
            "【출진 병력 우위 문턱】\n컴퓨터 세력은 공격 전력이 상대 방어 평가보다\n이만큼(%) 넘게 앞서야 망설임 없이 출진합니다. 게임 기본은 40%입니다.\n" +
            "낮출수록 자주 공격하고, 높일수록 신중해집니다.", [10, 20, 30, 40, 60, 80], "%", 30, 20),
        new(3, "근소 우위 문턱",
            "【근소 우위 문턱】\n전력이 이만큼(%)만 앞서도 아래 「근소 우위 출진 확률」로\n출진을 시도합니다. 게임 기본은 5%입니다.", [0, 5, 10, 20, 30], "%", 0, 0),
        new(2, "근소 우위 출진 확률",
            "【근소 우위 출진 확률】\n전력이 근소하게만 앞설 때 출진할 확률입니다. 게임 기본은 50%입니다.\n0이면 확실한 우위일 때만 출진합니다.",
            [0, 25, 50, 75, 80, 100], "%", 80, 80),
        new(6, "숙적/이벤트 상대 문턱 감면",
            "【숙적/이벤트 상대 문턱 감면】\n특별한 상대에게는 출진 문턱을 이만큼 낮춥니다. 게임 기본은 50입니다.\n0이면 상대를 가리지 않고 같은 문턱을 씁니다.",
            [0, 25, 50, 75, 100], ""),
        new(4, "출진 군량 요구 계수",
            "【출진 군량 요구 계수】\n출진할 병력에 비례해 도시에 있어야 하는 군량의 계수입니다. 게임 기본은 30입니다.\n높일수록 군량이 넉넉할 때만 출진합니다.",
            [15, 30, 45, 60, 90], ""),
        new(5, "출진 뒤 남길 군량",
            "【출진 뒤 남길 군량】\n도시에 이만큼의 군량은 남겨 두고 출진을 따집니다. 게임 기본은 1000입니다.",
            [0, 1000, 3000, 5000, 10000], ""),
        new(7, "전투: 수비측 거점 철수 시작 턴",
            "【전투: 수비측 거점 철수 시작 턴】\n이 턴부터, 가까이에 적이 없는 거점의 수비 부대가\n본진으로 물러나 지키기 시작합니다. 게임 기본은 5턴입니다.\n" +
            "늦출수록 수비 부대가 거점을 오래 지킵니다.", [5, 10, 20, 30, 9999], "턴"),
        new(8, "전투: 거점 경계 범위",
            "【전투: 거점 경계 범위】\n경계 중인 거점의 수비 부대가 반응하는 적과의 거리입니다. 게임 기본은 7칸입니다.\n" +
            "넓힐수록 수비 부대가 멀리 있는 적에게도 먼저 움직입니다.", [7, 10, 12, 15, 20, 30], "칸", null, 12),
        new(42, "전선 병력 동원율",
            "전선의 동원 가능 병력과 증원 목표를 계산할 때 쓰는 정규병 비율입니다. 기본은 99%입니다.",
            [50, 60, 70, 80, 90, 95, 99, 100], "%"),
        new(43, "전선 군량 보존율",
            "전선에서 동원용으로 쓰지 않고 남겨 둘 군량의 비율입니다. 기본은 0%입니다.",
            [0, 5, 10, 15, 20, 30, 40, 50], "%"),
        new(44, "전선 군량 확보 일수",
            "전선의 목표 병력이 사용할 군량을 계산합니다. 기본은 30일이며, 전선 보강으로 요청하는 군량은 한 번에 최대 50,000입니다.",
            [15, 30, 45, 60, 75, 90], "일"),
        new(45, "전선 동원 제한",
            "1이면 동원율과 가용 군량에 따라 병력을 제한합니다. 0이면 정규병 전원을 계산합니다. 기본은 1입니다.",
            [0, 1], ""),
        new(46, "근접 전력 공격 지원",
            "100%일 때 공격력이 방어력의 95% 이상 100% 미만이면 지원 전력을 최대 10%까지 더해 승산을 다시 판단합니다. 0%면 끕니다. 기본은 100%입니다.",
            [0, 100], "%"),
    ];

    private static readonly string[] Levels = ["기본", "어려움", "극악"];
    private static readonly string[] ItemChoices = ["단계 따름", "끔", "켬"];
    private static readonly string[] Refused = ["사용 불가"];
    private static readonly string[] ByCheat = ["통합치트가 처리 중"];
    private const string Follow = "단계 따름";

    // Code items the native side refused this session: their sites belong to another mod.
    private static readonly HashSet<string> refused = [];

    private static string PathOf(string gameDirectory) => Path.Combine(gameDirectory, "scripts", "ai_settings.txt");

    // level=0..2, item.<key>=on|off, value.<parameter>=<number>; anything else is dropped.
    public static Dictionary<string, string> Read(string gameDirectory)
    {
        var saved = new Dictionary<string, string>(StringComparer.Ordinal);
        if (!File.Exists(PathOf(gameDirectory)))
            return saved;

        foreach (var line in File.ReadAllLines(PathOf(gameDirectory)))
        {
            int split = line.IndexOf('=');
            if (split > 0)
                saved[line[..split].Trim()] = line[(split + 1)..].Trim();
        }

        return saved;
    }

    public static int LevelOf(IReadOnlyDictionary<string, string> saved) =>
        saved.TryGetValue("level", out var text) &&
        int.TryParse(text, NumberStyles.None, CultureInfo.InvariantCulture, out int level) &&
        level is >= 0 and <= 2 ? level : 0;

    public static bool IsOn(IReadOnlyDictionary<string, string> saved, Item item) =>
        saved.TryGetValue("item." + item.Key, out var choice) && choice is "on" or "off"
            ? choice == "on"
            : item.Key == "wide_relief"
                ? Items.Any(other => (other.Key is "main_effort" or "historical") && IsOn(saved, other))
                : LevelOf(saved) >= item.From;

    // The value a row's parameter takes; null leaves the game's own value.
    public static int? ValueOf(IReadOnlyDictionary<string, string> saved, Value value)
    {
        if (saved.TryGetValue("value." + value.Parameter.ToString(CultureInfo.InvariantCulture), out var text) &&
            int.TryParse(text, NumberStyles.AllowLeadingSign, CultureInfo.InvariantCulture, out int chosen) &&
            value.Choices.Contains(chosen))
            return chosen;
        // 단계별 확률이 없으면 하한 0·확률 80은 지나치다. 그 항목을 끄면 전에 쓰던 값으로 둔다.
        if (value.Parameter is 2 or 3 && !IsOn(saved, Items.First(item => item.Key == "measured_march")))
            return value.Parameter == 2 && LevelOf(saved) == 2 ? 75 : null;
        return LevelOf(saved) switch { 1 => value.Hard, 2 => value.Extreme, _ => null };
    }

    // Every parameter and code item is set to what the choices say. Safe to repeat,
    // and repeated on every refresh: the game may not have filled its settings yet
    // when the mod loads.
    public static void Apply(string gameDirectory)
    {
        var saved = Read(gameDirectory);
        StrategicAi.SetParameter(41, StallScopeOf(saved));
        bool extreme = LevelOf(saved) == 2;

        try
        {
            HidAi.ApplySaved(gameDirectory, saved);
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException)
        {
            // 치트나 게임이 설정 파일을 잡고 있으면 이번엔 넘기고 다음 새로고침에서 다시 쓴다.
        }

        refused.Clear();
        foreach (var item in Items)
        {
            bool on = IsOn(saved, item);
            if (item.Policy != 0 && !StrategicAi.SetPolicy(item.Policy, on) && on)
            {
                refused.Add(item.Key);
                on = false; // 정책이 거절되면 그 정책을 전제로 한 매개변수도 게임 값으로 둔다.
            }

            foreach (var (parameter, hard, most) in item.Values)
                StrategicAi.SetParameter(parameter, on ? extreme ? most : hard : null);
        }

        foreach (var value in Values)
            StrategicAi.SetParameter(value.Parameter, ValueOf(saved, value));
    }

    public static void Set(string gameDirectory, int row, int choice)
    {
        var saved = Read(gameDirectory);
        if (row == LevelRow && choice is >= 0 and <= 2)
        {
            saved["level"] = choice.ToString(CultureInfo.InvariantCulture);
        }
        else if (row == StallScopeRow && choice is >= 0 and <= 3)
        {
            saved["stall_scope"] = choice.ToString(CultureInfo.InvariantCulture);
        }
        else if (row >= FirstValueRow && row - FirstValueRow < Values.Count)
        {
            var value = Values[row - FirstValueRow];
            string key = "value." + value.Parameter.ToString(CultureInfo.InvariantCulture);
            if (choice >= 1 && choice <= value.Choices.Length)
                saved[key] = value.Choices[choice - 1].ToString(CultureInfo.InvariantCulture);
            else
                saved.Remove(key);
        }
        else if (row >= FirstItemRow && row - FirstItemRow < Items.Count)
        {
            string key = "item." + Items[row - FirstItemRow].Key;
            if (choice is 1 or 2)
                saved[key] = choice == 2 ? "on" : "off";
            else
                saved.Remove(key);
        }
        else
        {
            return;
        }

        File.WriteAllLines(PathOf(gameDirectory), saved.OrderBy(pair => pair.Key, StringComparer.Ordinal)
            .Select(pair => pair.Key + "=" + pair.Value));
        Apply(gameDirectory);
    }

    public static List<OptionRow> Rows(string gameDirectory)
    {
        var saved = Read(gameDirectory);
        var rows = new List<OptionRow>
        {
            new(LevelRow, "컴퓨터 세력의 호전성",
                "【컴퓨터 세력의 호전성】\n기본: 게임 그대로입니다.\n" +
                "어려움: 출진 유예와 문턱을 낮추고, 권고 실패 대응과 전선 무장·수송을 손봅니다.\n" +
                "전투에서는 컴퓨터 수비측의 전체 시야·수비 구역·요격 판단과 원군 처리를 보강합니다.\n" +
                "극악: 어려움에 더해 상대의 빈틈을 읽어 치고, 계략으로 먼저 깎고, 내정과 징병을 서두르며\n          후방의 물자를 그 달에 바로 전선으로 보내고, 병력을 한 곳에 모아 칩니다.\n\n" +
                "아래 행은 「단계 따름」이면 이 단계를 따르고, 따로 고르면 그 값을 씁니다.\n고르는 즉시 적용됩니다.",
                Levels, LevelOf(saved)),
            new(StallScopeRow, "교착 상태 판정 범위",
                "【교착 상태 판정 범위】\n교착 완화를 켰을 때 적용합니다. 6개월간 미출진 또는 12개월간 미점령이면 교착입니다.\n" +
                "기존 2단계는 도시가 교착이면 한 단계, 그 도시가 12개월간 미점령이고 세력도 교착이면 두 단계 완화합니다.\n" +
                "도시 또는 세력은 선택한 쪽이, 도시와 세력은 양쪽 모두가 교착일 때 한 단계 완화합니다.",
                StallScopes, StallScopeOf(saved)),
        };

        var handled = refused.Count == 0 || !HidAi.Loaded(gameDirectory) ? null : HidAi.HandledPolicies(gameDirectory);
        rows.AddRange(Items.Select((item, index) => refused.Contains(item.Key) && handled?.Contains(item.Policy) == true
            ? new OptionRow(FirstItemRow + index, item.Label, item.Description +
                "\n\n지금: 통합치트가 같은 기능을 처리하고 있습니다. 세부 조건은 통합치트를 따릅니다.\n" +
                "우리 것을 쓰려면 아래 「치트의 공유 인공지능 기능」을 「중복 방지」로 바꾸고 게임을 다시 켜 주세요.",
                ByCheat)
            : refused.Contains(item.Key)
            ? new OptionRow(FirstItemRow + index, item.Label, item.Description +
                "\n\n지금은 쓸 수 없습니다. 다른 모드(hid.dll 등)가 같은 자리를 이미 고쳤습니다.\n" +
                "그쪽의 같은 기능을 끄고 게임을 다시 켜 주세요.", Refused)
            : new OptionRow(FirstItemRow + index, item.Label,
                item.Description + "\n\n지금: " + (IsOn(saved, item) ? "켜짐" : "꺼짐"), ItemChoices,
                saved.TryGetValue("item." + item.Key, out var choice) && choice is "on" or "off" ? choice == "on"
                ? 2 : 1 : 0)));
        rows.AddRange(Values.Select((value, index) =>
        {
            int? now = ValueOf(saved, value);
            int selected =
                saved.TryGetValue("value." + value.Parameter.ToString(CultureInfo.InvariantCulture), out var text) &&
                           int.TryParse(text, NumberStyles.AllowLeadingSign, CultureInfo.InvariantCulture,
                               out int number)
                ? Array.IndexOf(value.Choices, number) + 1
                : 0;
            return new OptionRow(FirstValueRow + index, value.Label,
                value.Description + "\n\n지금: " + (now is int current ? current + value.Unit : "게임 기본"),
                value.Choices.Select(number => number + value.Unit).Prepend(Follow).ToArray(), selected);
        }));

        return rows;
    }
}
