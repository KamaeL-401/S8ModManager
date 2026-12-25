using S8.Scripting;

namespace S8.Soul;

internal sealed record CouncilDecision(string Subject, string Proposal, string Alternative, string Evidence)
{
    internal string Outcome(byte choice) => choice switch
    {
        0 => Alternative + " 지지", 1 => Proposal + " 지지", _ => "의견 유보"
    };
}

internal readonly record struct CouncilBorder(byte City, string Name, long Troops, int Friendship, uint Defense);
internal readonly record struct CouncilTown(string Name, long Troops, long Grain, long Gold, long Order,
    long Defense, long DefenseLimit, long Farms, long FarmLimit, long Commerce, long CommerceLimit);

internal sealed record CouncilAgenda(CouncilDecision Decision, string Opening, string Objection,
    string Counter, string Summary, string Support, string Caution, string Accept, string Defer,
    byte Target = 0, int Home = 0, int Away = 0, bool Offensive = false)
{
    // 군량과 병력의 비교는 논의 우선순위에만 쓴다. 소비량이나 버틸 날짜를 추정하지 않는다.
    internal static CouncilAgenda? Select(CouncilTown t, CouncilBorder? border)
    {
        string city = t.Name;
        if (t.Order < 70)
            return new(new("치안과 민생", "순찰 강화", "민생 안정", $"치안 {t.Order}, 금 {t.Gold}"),
                $"{city}의 치안이 {t.Order}입니다.\n밤에는 군사를 풀어 순찰을 돌립시다.",
                $"성 안에 군사부터 풀어서야 되겠소?\n백성들 사정부터 들어 봅시다.",
                "그렇다면 장터와 성문부터 살피지요.",
                "순찰을 늘릴까, 백성부터 만나 볼까?",
                "성문과 장터에 순찰을 더 두는 게 좋겠소.", "먼저 마을 어른들을 불러 봅시다.",
                "백성들이 놀라지 않게 일러 두지요.", "그럼 어느 마을부터 살필지 알아보지요.");

        if (t.Grain < t.Troops)
        {
            bool buy = t.Gold >= 1000;
            return new(new("군량 확보", buy ? "군량 매입" : "군량 지원 요청", "군량 절약",
                    $"병력 {t.Troops}, 군량 {t.Grain}, 금 {t.Gold}"),
                $"{city}의 병사는 {t.Troops}명입니다.\n군량은 {t.Grain}이니 더 마련해야 합니다.",
                $"금고에 남은 돈은 {t.Gold}입니다.\n먼저 창고에서 새는 곡식이 없나 살피지요.",
                buy ? "곡가를 알아보고 싼 때에 사들입시다." : "그럼 군량을 지원받을 길을 찾읍시다.",
                buy ? "곡식을 살까, 지출부터 줄일까?" : "군량을 청할까, 씀씀이부터 줄일까?",
                buy ? "시세를 알아보고 군량을 사들입시다." : "군량을 구할 곳부터 알아봅시다.",
                "먼저 군량 장부부터 살펴봅시다.",
                buy ? "상인들이 얼마를 부르는지 알아보지요." : "얼마가 필요한지 헤아려 보지요.",
                "어디에 곡식이 쓰였는지 살펴보지요.");
        }

        if (border is { } b && t.Troops > 0)
        {
            bool stronger = t.Troops > b.Troops;
            string target = b.Name;
            string evidence = $"병력 {t.Troops} 대 {b.Troops}, 군량 {t.Grain}, 우호 {b.Friendship}";
            if (stronger && t.Troops >= 10000 && b.Friendship < 70)
                return new(new($"{target} 공략", "공략 준비", "수비 우선", evidence),
                    $"{target}의 병력은 {b.Troops}명입니다.\n{city}에서 군사를 내면 어떻겠습니까?",
                    $"우리 병사 {t.Troops}명을 다 보낼 셈이오?\n{city}에도 지킬 군사가 필요하오.",
                    $"군량은 {t.Grain}입니다.\n수비병을 빼고 얼마나 나갈지 따져 봅시다.",
                    $"{target} 공략을 준비할까?\n아니면 {city} 수비에 힘쓸까?",
                    $"{target} 공략을 준비하는 게 좋겠소.", $"{city} 수비가 먼저요.",
                    "그럼 성에 남길 병력부터 헤아려 보지요.", "출진은 뒤로 미루고 성을 살피겠습니다.",
                    b.City, (int)t.Troops, (int)b.Troops, Offensive: true);

            return new(new($"{target} 방면 경계", "정찰 강화", "성내 수비", evidence),
                $"{target}에 군사가 {b.Troops}명 있습니다.\n그 방면에 척후를 더 보내시지요.",
                b.Friendship >= 70 ? "사이가 좋은 이웃을 자극할까 염려되오.\n성 안의 경계만 다집시다."
                    : $"{city}의 병력은 {t.Troops}명이오.\n우선 성문부터 굳게 지킵시다.",
                "멀리 나갈 것 없이 길목만 살피겠습니다.",
                $"{target} 쪽에 척후를 보낼까?\n성문 경계에 힘을 쏟을까?",
                $"{target} 쪽 길목을 살피는 게 좋겠소.", "성 안의 경계부터 다집시다.",
                "국경을 넘지 않도록 이르겠습니다.", "성문마다 파수를 살펴보겠습니다.",
                b.City, (int)t.Troops, (int)b.Troops);
        }

        if (t.Defense < t.DefenseLimit)
            return new(new("성벽 보수", "성벽 보수", "군자금 비축", $"방어 {t.Defense}/{t.DefenseLimit}, 금 {t.Gold}"),
                $"{city}의 방어는 {t.Defense}입니다.\n성벽을 더 손볼 여지가 있습니다.",
                $"금고에는 {t.Gold}이 남았소.\n급할 때 쓸 돈도 남겨 두어야 하오.",
                "그럼 손볼 곳을 먼저 골라 봅시다.",
                "성벽을 보수할까, 돈을 더 모을까?",
                "허술한 곳부터 손보는 게 좋겠소.", "당분간은 군자금을 아껴 둡시다.",
                "먼저 성벽을 한 바퀴 돌아보지요.", "그럼 공사에 들 비용만 알아두지요.");
        if (t.Farms < t.FarmLimit && t.Commerce < t.CommerceLimit)
            return new(new("내정 우선순위", "개간", "상업 진흥", $"개발 {t.Farms}, 상업 {t.Commerce}"),
                $"{city}의 개발은 {t.Farms}입니다.\n농지를 더 일구는 게 어떻겠습니까?",
                $"상업도 아직 {t.Commerce}에 그칩니다.\n장터를 키워 세입부터 늘립시다.",
                $"지금 군량은 {t.Grain}입니다.\n앞날을 생각하면 곡식도 더 필요합니다.",
                "논밭을 늘릴까, 장터를 넓힐까?",
                "논밭을 더 일구는 게 좋겠소.", "장터부터 돌보는 게 좋겠소.",
                "개간할 땅을 찾아보겠습니다.", "상인들의 사정을 들어 보지요.");

        return null;
    }
}

public sealed partial class SoulMod
{
    private CouncilAgenda? LocalAgenda(byte city, byte force)
    {
        var home = World.City(city);
        var town = new CouncilTown(home.Name, home.Troops, home.Grain, home.Gold, home.PublicOrder,
            home.Defense, home.DefenseLimit, home.Development, home.DevelopmentLimit, home.Commerce,
            home.CommerceLimit);
        CouncilBorder? border = null;
        if (town.Order >= 70 && town.Grain >= town.Troops && town.Troops > 0)
        {
            // 원작의 인접·공격 대상 판정 결과에서 빈 도시와 우군을 제외한다.
            foreach (var candidate in World.GetCity(city).GetComponent<CityAiComponent>()!.GetAttackCandidates())
            {
                var target = candidate.Target;
                if (target.GetComponent<CityAffiliationComponent>()!.Read().ForceId is not { } owner
                    || owner == force) continue;

                var id = checked((byte)target.GetComponent<CityComponent>()!.Id);
                if (home.AlliedWith(id)) continue;

                int friendship = home.ForceFriendship(owner);
                if (border is { } best && (friendship >= 70, candidate.EstimatedDefense, id)
                    .CompareTo((best.Friendship >= 70, best.Defense, best.City)) >= 0) continue;

                var other = World.City(id);
                border = new(id, other.Name, other.Troops, friendship, candidate.EstimatedDefense);
            }
        }

        return CouncilAgenda.Select(town, border);
    }
}
