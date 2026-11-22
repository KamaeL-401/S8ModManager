using System.Globalization;
using S8.Scripting;

namespace S8.ManagerMod;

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
    public const int LevelRow = 1, FirstItemRow = 10, FirstValueRow = 100;

    // Policy: the native code item, 0 for a settings item. From: the lowest level
    // that turns the item on (3: never by level). Values: parameter, 어려움, 극악.
    public sealed record Item(string Key, string Label, string Description, int Policy, int From,
        params (int Parameter, int Hard, int Extreme)[] Values);

    public sealed record Value(int Parameter, string Label, string Description, int[] Choices, string Unit,
        int? Hard = null, int? Extreme = null);

    public static readonly IReadOnlyList<Item> Items =
    [
        new("march_decisions", "출진 판단과 권고 실패 대응",
            "【출진 판단과 권고 실패 대응】\n컴퓨터 세력의 출진 판단 네 곳을 고칩니다.\n" +
            "주인공 소속 도시만 따로 받던 공격 유예와 문턱을 없애고,\n빈 도시 판정을 바로잡습니다.\n" +
            "항복 권고를 거절당한 세력은 석 달 동안 그 상대를 먼저 공격하고\n다시 권고하지 않습니다.", 1, 1),
        new("honor_surrender", "의리 높은 군주의 권고 수락 억제",
            "【의리 높은 군주의 권고 수락 억제】\n의리가 높은 군주는 항복 권고를 좀처럼 받아들이지 않습니다.", 2, 1),
        new("peaceful_rulers", "평화 성향 군주의 출진 제한 해제",
            "【평화 성향 군주의 출진 제한 해제】\n게임이 따로 정해 둔 군주 열한 명은 빈 도시로 출진하지 않고\n" +
            "다른 세력을 칠 때도 출진 확률이 50 깎입니다.\n켜면 이 군주들도 다른 군주와 같은 기준으로 판단합니다.", 3, 1),
        new("rivalry_check", "이호경식 출진도 전력 확인",
            "【이호경식 출진도 전력 확인】\n이호경식에 걸린 세력은 전력을 따지지 않고 출진합니다.\n" +
            "켜면 이 출진도 다른 출진처럼 병력 우위를 먼저 확인합니다.", 4, 1),
        new("stalled_forces", "오래 출진하지 않은 세력의 기준 완화",
            "【오래 출진하지 않은 세력의 기준 완화】\n여섯 달 동안 출진하지 못한 세력은 그 세력의 판단에 한해\n" +
            "출진 확률을 20 올리고 병력 우위 문턱을 15 낮춥니다.\n열두 달이 넘으면 두 배로 완화합니다. 출진하면 처음으로 돌아갑니다.\n\n" +
            "달 수는 게임을 켠 뒤부터 셉니다.", 5, 1),
        new("weak_points", "빈틈 노리기",
            "【빈틈 노리기】\n도시가 노리는 상대 도시의 수비 병력을 자기 병력과 견줍니다.\n" +
            "세 배 이상이면 그 달의 출진 확률을 30, 두 배 이상이면 15 올리고,\n" +
            "상대의 7할에 못 미치면 25 낮춰 병력을 아낍니다.\n" +
            "병사가 1.5배·2배·3배 이상이면 병력 우위 문턱도 40·70·100 깎습니다.\n" +
            "게임은 편성한 부대만 상대 방어와 견주어서, 병사가 몇 배 많아도 출진을 접기 때문입니다.\n약한 곳은 놓치지 않고, 질 싸움은 걸지 않습니다.", 6, 2),
        new("short_grace", "시나리오 초반 출진 유예 단축",
            "【시나리오 초반 출진 유예 단축】\n컴퓨터 세력은 시나리오 시작 뒤 24개월 동안 다른 세력을 치지 않습니다.\n" +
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
            "남는 만큼 그 달에 바로 전선으로 보냅니다. 자원을 만들어 주지는 않습니다.", 0, 1,
            (16, 1, 1), (17, 1, 1), (18, 1500, 1000), (37, 12, 15)),
        new("schemes", "계략 적극 사용",
            "【계략 적극 사용】\n컴퓨터 세력이 이웃 도시에 계략 다섯 가지(파괴·선동 등)를 걸\n기본 확률은 10%에 감점 10이 붙습니다.\n" +
            "기본 확률을 20%(극악 30%)로 올리고 감점을 없앱니다.\n치기 전에 상대 도시의 방어와 치안부터 깎습니다.", 0, 2,
            (26, 20, 30), (27, 20, 30), (28, 20, 30), (29, 20, 30), (30, 20, 30),
            (31, 0, 0), (32, 0, 0), (33, 0, 0), (34, 0, 0), (35, 0, 0)),
        new("city_work", "컴퓨터 세력의 내정 가속",
            "【컴퓨터 세력의 내정 가속】\n도시 임무를 맡은 무장이 한 달에 내정을 처리하는 횟수는 숙련도로 정해집니다.\n" +
            "컴퓨터 세력의 무장만 그 횟수를 두 배로 늘려 후방 도시가 빨리 자라게 합니다.\n플레이어 세력의 무장은 그대로입니다.", 7, 2),
        new("small_drafts", "징병 문턱 낮춤",
            "【징병 문턱 낮춤】\n도시는 한 번에 2000명 이상 뽑을 수 있을 때만 징병합니다.\n1500명(극악 1000명)으로 낮춰 병력을 끊기지 않게 채웁니다.", 0, 2, (36, 1500, 1000)),
        new("roaming_forces", "방랑군의 본거 이동 적극화",
            "【방랑군의 본거 이동 적극화】\n컴퓨터 방랑군이 본거를 옮길 기본 확률은 10%입니다.\n어려움은 25%, 극악은 40%로 올립니다.", 0, 1, (19, 25, 40)),
        new("formation_budget", "군량에 맞춘 편성",
            "【군량에 맞춘 편성】\n도시의 군량이 편성한 부대를 먹이기에 모자라면 게임은 출진을 접습니다.\n군량이 그 부대의 4할 이상을 감당하면, 감당하는 만큼으로 부대마다 병사를 줄여 출진합니다.\n군량을 만들어 주지는 않습니다. 병사가 줄어든 만큼 병력 우위 확인은 더 엄격해집니다.", 8, 1),
        new("support", "원군을 헤아린 출진",
            "【원군을 헤아린 출진】\n노리는 도시 둘레의 도시를 봅니다. 상대 세력의 이웃 도시 병사가 우리 도시의 병사만큼 되면\n병력 우위 문턱을 20 올려 신중해지고, 우리 세력의 다른 이웃 도시 병사가 그 두 배를 넘으면 15 낮춥니다.", 9, 1),
        new("governor_carries", "수송 담당이 없으면 태수가",
            "【수송 담당이 없으면 태수가】\n도시에 손이 빈 무장이 없으면 게임은 그 달의 수송을 건너뜁니다.\n켜면 그때도 태수를 후보로 올립니다. 태수가 이미 행동했거나 움직일 수 없으면 수송하지 않습니다.", 10, 1),
        new("turn_order", "세력 처리 순서 돌리기",
            "【세력 처리 순서 돌리기】\n컴퓨터 세력은 늘 같은 순서로 한 달을 처리해서, 앞선 세력이 빈 도시와 약한 이웃을 먼저 차지합니다.\n켜면 달마다 시작하는 세력이 하나씩 밀립니다. 전투 안의 행동 순서와는 상관없습니다.", 11, 1),
        new("repeated_defeats", "거듭 진 상대는 피하기",
            "【거듭 진 상대는 피하기】\n한 도시를 여섯 달 안에 두 번 쳐서 빼앗지 못하면, 석 달 동안 그 도시 대신\n이웃한 다른 도시 가운데 수비가 가장 약한 곳을 노립니다. 칠 곳이 없으면 병력을 아낍니다.\n\n패배는 게임을 켠 뒤부터 셉니다. 플레이어가 낀 전투는 세지 않습니다.", 12, 1),
        new("resupply", "싸운 도시 먼저 채우기",
            "【싸운 도시 먼저 채우기】\n다른 세력의 도시로 출진한 도시는 석 달 동안 군량·병사·금을 평소의 1.5배 요청하고,\n500명만 뽑을 수 있어도 징병합니다. 후방은 그만큼 그 도시로 먼저 보냅니다.\n자원을 만들어 주지는 않습니다.", 13, 1),
        new("income_by_office", "플레이어 수입 판정을 직위에 맞춤",
            "【플레이어 수입 판정을 직위에 맞춤】\n게임은 플레이어가 속한 세력의 모든 도시에 플레이어용 수입·징병 기준을 씁니다.\n켜면 군주일 때는 세력 전체, 도독일 때는 맡은 군단, 태수일 때는 맡은 도시에만 그 기준을 쓰고\n나머지 도시는 컴퓨터 세력의 도시와 같은 기준으로 계산합니다.\n수입을 몇 배로 늘리는 기능은 아닙니다.", 14, 1),
        new("main_effort", "주공 집중",
            "【주공 집중】\n세력마다 전략 차례(한 철에 한 번)에 이웃한 상대 도시를 점수로 매겨 주공 하나를 고릅니다.\n" +
            "가치: 개발·상업·기술의 합에 도시 크기(병력 상한) 가중치 1.5·1.0·0.7을 곱합니다.\n" +
            "수비: 병사를 그 도시의 뛰어난 무장 셋의 통솔·무력으로 0.5~1.5배 칩니다. 방어 시설은 넣지 않습니다(전투 152번에서 승패와 무관했습니다).\n" +
            "원군: 목표에 닿은 수비 세력과 그 동맹의 도시 병사 절반을 수비에 더합니다.\n수비병이 적은 도시도 같은 기준으로 원군을 셉니다. 공격은 목표에 닿은 같은 세력의 지원 도시 한 곳을 보고, 그 전력의 절반을 주력 전력의 절반까지 더합니다. 별도 목표를 치는 부공은 제외합니다.\n" +
            "망치가 될 우리 도시 하나의 전력이 그 값의 1.15배를 넘는 곳 가운데, 수비에 견주어 가치가 가장 큰 도시를 칩니다.\n" +
            "출발지를 칠 수 있는 이웃마다 자체 수비병·무장 수·군량을 반영해 예상 출전 병력을 구하고 총병력 80%를 상한으로 정한 뒤 가장 큰 값을 수비용으로 남깁니다. 적 도시 공략은 최소 한 할을 남기며 빈 도시로 갈 때도 반격 위험을 계산합니다. 이번 달 행동 순서가 지난 컴퓨터 세력에 대해서는 출발 병력의 한 할까지만 남깁니다.\n편성 뒤 다시 잼: 적정 투입과 군량 조정을 마친 뒤 부대별 병사와 부대장의 통솔·무력 중 높은 값으로 다시 재서 수비와 같은 수준에 못 미치면 출진을 접습니다. 단, 적의 마지막 도시라면 두 부대 이상이고 최종 우세가 90 이상일 때 접전을 허용합니다.\n" +
            "무장이 한 명뿐인 도시는 전력을 절반으로 칩니다. 망치가 아닌 도시도 전력이 그 값에 못 미치면 출진을 접습니다.\n" +
            "약소 세력 먼저: 목표의 주인이 가진 도시가 1·2·3곳이면 점수를 2·1.5·1.25배로 칩니다.\n" +
            "게임이 부대 열 칸을 다 채워야만 출진시키는 길의 도시는 주공에서 뺍니다.\n\n" +
            "망치: 그 둘레에서 가장 강한 우리 도시가 반드시 출진을 검토하고, 게임 자체의 병력 우위 문턱은 90 깎아 위의 계산에 맡깁니다.\n" +
            "물자를 두 배 요청하고, 세력의 무장도 이 도시에 먼저 모읍니다(한 달 6명까지).\n" +
            "주공이 출진하지 못하면 그 도시는 이번 차례에 쉬고, 이후 행동하는 이웃 도시에서 같은 목표를 칠 대체 주공을 찾습니다.\n" +
            "타격: 주공에 닿지 않은 전선 도시도 전력이 1.15배를 넘는 이웃이 있으면 같은 방식으로 칩니다.\n" +
            "적정 투입: 다른 세력의 도시를 칠 때 우세 3배에 맞춰 병사를 줄여 보내고(게임이 짠 군의 절반 밑으로는 안 줄임) 나머지는 도시에 남깁니다. 우세가 그보다 낮아도 도시 병사의 1할은 늘 남깁니다(다 데려가면 게임이 출진을 막습니다).\n" +
            "게임이 건 도시 상태를 푸느라 그 차례에 공격 결정을 받지 못하는 도시는 망치로 뽑지 않습니다.\n" +
            "모루: 주공 도시에 닿은 나머지 우리 도시는 그 차례의 독립 공격과 빈 도시 출진을 쉬고 원군 병력을 남깁니다. 부공 도시는 별도 목표를 칩니다.\n" +
            "부공: 지력 70 이상인 군주는 가장 강한 도시를 주공으로 두고, 다른 아군 도시에서 적 원군 출발지를 칠 수 있는지 봅니다. 두 공격 모두 우세 115 이상이어야 합니다.\n" +
            "전격: 도시를 빼앗으면 다음 차례(석 달 뒤)에 그 도시에 닿은 상대 도시를 먼저 노리고 문턱을 20 더 깎습니다.\n\n" +
            "병사나 무장을 만들어 주지는 않습니다.", 15, 2),
        new("event_attack", "전기 중 출진 가산 축소",
            "【전기 중 출진 가산 축소】\n전기가 진행되는 동안 출진 확률에 붙는 가산을 50에서 25로 줄입니다.\n" +
            "단계로는 켜지지 않고, 여기서 직접 켤 때만 적용됩니다.", 0, 3, (20, 25, 25)),
    ];

    public static readonly IReadOnlyList<Value> Values =
    [
        new(1, "출진 병력 우위 문턱",
            "【출진 병력 우위 문턱】\n컴퓨터 세력은 공격 전력이 상대 방어 평가보다\n이만큼(%) 넘게 앞서야 망설임 없이 출진합니다. 게임 기본은 40%입니다.\n" +
            "낮출수록 자주 공격하고, 높일수록 신중해집니다.", [10, 20, 30, 40, 60, 80], "%", 30, 20),
        new(3, "근소 우위 문턱",
            "【근소 우위 문턱】\n전력이 이만큼(%)만 앞서도 아래 「근소 우위 출진 확률」로\n출진을 시도합니다. 게임 기본은 5%입니다.", [0, 5, 10, 20, 30], "%"),
        new(2, "근소 우위 출진 확률",
            "【근소 우위 출진 확률】\n전력이 근소하게만 앞설 때 출진할 확률입니다. 게임 기본은 50%입니다.\n0이면 확실한 우위일 때만 출진합니다.",
            [0, 25, 50, 75, 100], "%", null, 75),
        new(6, "숙적/이벤트 상대 문턱 감면",
            "【숙적/이벤트 상대 문턱 감면】\n특별한 상대에게는 출진 문턱을 이만큼 낮춥니다. 게임 기본은 50입니다.\n0이면 상대를 가리지 않고 같은 문턱을 씁니다.",
            [0, 25, 50, 75, 100], ""),
        new(4, "출진 군량 요구 계수",
            "【출진 군량 요구 계수】\n출진할 병력에 비례해 도시에 있어야 하는 군량의 계수입니다. 게임 기본은 30입니다.\n높일수록 군량이 넉넉할 때만 출진합니다.",
            [15, 30, 45, 60, 90], ""),
        new(5, "출진 뒤 남길 군량",
            "【출진 뒤 남길 군량】\n도시에 이만큼의 군량은 남겨 두고 출진을 따집니다. 게임 기본은 1000입니다.", [0, 1000, 3000, 5000, 10000], ""),
        new(7, "전투: 수비측 거점 철수 시작 턴",
            "【전투: 수비측 거점 철수 시작 턴】\n이 턴부터, 가까이에 적이 없는 거점의 수비 부대가\n본진으로 물러나 지키기 시작합니다. 게임 기본은 5턴입니다.\n" +
            "늦출수록 수비 부대가 거점을 오래 지킵니다.", [5, 10, 20, 30, 9999], "턴"),
        new(8, "전투: 거점 경계 범위",
            "【전투: 거점 경계 범위】\n경계 중인 거점의 수비 부대가 반응하는 적과의 거리입니다. 게임 기본은 7칸입니다.\n" +
            "넓힐수록 수비 부대가 멀리 있는 적에게도 먼저 움직입니다.", [7, 10, 12, 15, 20, 30], "칸", null, 12),
    ];

    private static readonly string[] Levels = ["기본", "어려움", "극악"];
    private static readonly string[] ItemChoices = ["단계 따름", "끔", "켬"];
    private static readonly string[] Refused = ["사용 불가"];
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
        saved.TryGetValue("level", out var text) && int.TryParse(text, NumberStyles.None, CultureInfo.InvariantCulture, out int level) &&
        level is >= 0 and <= 2 ? level : 0;

    public static bool IsOn(IReadOnlyDictionary<string, string> saved, Item item) =>
        saved.TryGetValue("item." + item.Key, out var choice) && choice is "on" or "off"
            ? choice == "on"
            : LevelOf(saved) >= item.From;

    // The value a row's parameter takes; null leaves the game's own value.
    public static int? ValueOf(IReadOnlyDictionary<string, string> saved, Value value)
    {
        if (saved.TryGetValue("value." + value.Parameter.ToString(CultureInfo.InvariantCulture), out var text) &&
            int.TryParse(text, NumberStyles.AllowLeadingSign, CultureInfo.InvariantCulture, out int chosen) &&
            value.Choices.Contains(chosen))
            return chosen;
        return LevelOf(saved) switch { 1 => value.Hard, 2 => value.Extreme, _ => null };
    }

    // Every parameter and code item is set to what the choices say. Safe to repeat,
    // and repeated on every refresh: the game may not have filled its settings yet
    // when the mod loads.
    public static void Apply(string gameDirectory)
    {
        var saved = Read(gameDirectory);
        bool extreme = LevelOf(saved) == 2;
        refused.Clear();
        foreach (var item in Items)
        {
            bool on = IsOn(saved, item);
            if (item.Policy != 0)
            {
                if (!StrategicAi.SetPolicy(item.Policy, on) && on)
                    refused.Add(item.Key);
                continue;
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
                "극악: 어려움에 더해 상대의 빈틈을 읽어 치고, 계략으로 먼저 깎고, 내정과 징병을 서두르며\n          후방의 물자를 그 달에 바로 전선으로 보내고, 병력을 한 곳에 모아 칩니다.\n\n" +
                "아래 행은 「단계 따름」이면 이 단계를 따르고, 따로 고르면 그 값을 씁니다.\n고르는 즉시 적용됩니다.",
                Levels, LevelOf(saved)),
        };
        rows.AddRange(Items.Select((item, index) => refused.Contains(item.Key)
            ? new OptionRow(FirstItemRow + index, item.Label, item.Description +
                "\n\n지금은 쓸 수 없습니다. 다른 모드(hid.dll 등)가 같은 자리를 이미 고쳤습니다.\n" +
                "그쪽의 같은 기능을 끄고 게임을 다시 켜 주세요.", Refused)
            : new OptionRow(FirstItemRow + index, item.Label,
                item.Description + "\n\n지금: " + (IsOn(saved, item) ? "켜짐" : "꺼짐"), ItemChoices,
                saved.TryGetValue("item." + item.Key, out var choice) && choice is "on" or "off" ? choice == "on" ? 2 : 1 : 0)));
        rows.AddRange(Values.Select((value, index) =>
        {
            int? now = ValueOf(saved, value);
            int selected = saved.TryGetValue("value." + value.Parameter.ToString(CultureInfo.InvariantCulture), out var text) &&
                           int.TryParse(text, NumberStyles.AllowLeadingSign, CultureInfo.InvariantCulture, out int number)
                ? Array.IndexOf(value.Choices, number) + 1
                : 0;
            return new OptionRow(FirstValueRow + index, value.Label,
                value.Description + "\n\n지금: " + (now is int current ? current + value.Unit : "게임 기본"),
                value.Choices.Select(number => number + value.Unit).Prepend(Follow).ToArray(), selected);
        }));
        return rows;
    }
}
