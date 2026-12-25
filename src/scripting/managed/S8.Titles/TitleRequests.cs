using S8.Scripting;

namespace S8.Titles;

// 위명 의뢰(574~600): 주점 청부 목록에 매달 무작위 네 개가 뜬다. 수락하면 게임의 진행 중 의뢰로
// 등록되어 지정 시설에 명령이 생기고, 그 명령을 수행하면 TavernMissionCompleted 사건이 온다.
// 목록 등록·수락·시설 명령은 매니저의 TavernRequests 가 맡고, 여기서는 표를 넘기고 보상을 준다.
public sealed partial class TitleMod
{
    // 일반 인물(화면에서 확인한 이름): 5014 문관, 5016 위사, 5017 병사, 5021 상인, 5022 백성(청년),
    // 5023 백성(처녀), 5029 동자, 5032 농민, 5036 노동자, 5038 남성, 5053 백성(장년), 5075 주점여인.
    // 제목은 메시지 블록 54의 제목과 같다. 문구는 tools/title-tavern/build_messages.py 의 REQUESTS 와 같다.
    private static readonly TavernRequest[] TitleRequestTable =
    [
        new(574, 3, 5032, "두더지 퇴치"), new(575, 5, 5032, "바위 치우기"), new(576, 6, 5032, "찻잎 따기"),
        new(577, 3, 5022, "우물 파기"), new(578, 5, 5053, "그물 수선"), new(579, 14, 5023, "분실물 찾기"),
        new(580, 16, 5021, "상인 경호"), new(581, 14, 5021, "시장 경비"), new(582, 16, 5029, "읽고 쓰기 교습"),
        new(583, 15, 5029, "산수 교습"), new(584, 35, 5017, "궁술 지도"), new(585, 37, 5022, "승마 지도"),
        new(586, 35, 5022, "무예 지도"), new(587, 37, 5017, "난폭한 말 길들이기"), new(588, 44, 5036, "농기구 제작"),
        new(589, 45, 5036, "달구지 수리"), new(590, 28, 5016, "위병 적발"), new(591, 55, 5014, "목간 정리"),
        new(592, 56, 5022, "결혼 입회"), new(593, 68, 5038, "술 마시기 대회"), new(594, 15, 5021, "상품 운반"),
        new(595, 4, 5032, "가축 사육"), new(596, 43, 5036, "공구 수리"), new(597, 36, 5017, "도적 포박"),
        new(598, 29, 5017, "마굿간 수리"), new(599, 57, 5014, "서적 배달"), new(600, 69, 5075, "소문 수집"),
    ];
    // 블록 53의 977번(키 0x103071)부터 의뢰마다 수락·현장·완료 세 줄을 넣는다(files/story-messages.json).
    private const uint TitleRequestDialogBase = 0x103071;
    private const ushort TitleRequestHost = 5075; // 수락 대사를 말하는 주점여인
    private const ushort TitleRequestCost = 50;   // 수락할 때 드는 행동력
    private const int TitleRequestOffers = 4;
    private const string StoryMessagesFile = "0001_PK_KR/GameMsg.bin";

    private bool titleRequestsRegistered;

    // 의뢰 대사는 풍운이 바꾼 GameMsg.bin 에만 있으므로, 그 파일이 적용된 실행에서만 등록한다.
    private void RegisterTitleRequests()
    {
        if (!GameFiles.IsReplaced(StoryMessagesFile))
            System.Diagnostics.Trace.WriteLine("[풍운] GameMsg.bin 이 바뀌지 않아 위명 의뢰를 등록하지 않습니다.");
        else if (!TavernRequests.Register(TitleRequestTable, TitleRequestOffers, TitleRequestDialogBase,
            TitleRequestHost, TitleRequestCost))
            System.Diagnostics.Trace.WriteLine("[풍운] 위명 의뢰를 등록하지 못했습니다.");
        else
            titleRequestsRegistered = true;
    }

    private void PickTitleRequestsOnMonthChange(MonthChangedInfo _) => PickTitleRequests();
    private void PickTitleRequestsOnSessionStart(ulong _) => PickTitleRequests();

    // 이번 달 목록에 올릴 의뢰를 고른다. 원작 의뢰가 먼저 칸을 차지하고 남은 칸에만 들어간다(MayEvict 없음).
    // 시설 명령이 같은 의뢰는 단추 하나를 두고 겹치므로 같은 달에 함께 내지 않는다.
    private void PickTitleRequests()
    {
        if (!titleRequestsRegistered)
            return;
        try
        {
            TavernRequests.SetOffers(ChooseTitleRequests(TitleRequestTable, TitleRequestOffers, Random.Shared));
        }
        catch (EngineCallException error)
        {
            // 매니저 0.0.2 는 이 호출을 모른다. 그때는 매니저가 스스로 고른 목록을 그대로 쓴다.
            titleRequestsRegistered = false;
            System.Diagnostics.Trace.WriteLine(
                $"[풍운] 주점 의뢰 목록을 정하지 못해 매니저 고르기를 씁니다: {error.Message}");
        }
    }

    internal static ushort[] ChooseTitleRequests(IReadOnlyList<TavernRequest> table, int offers, Random random)
    {
        var commands = new HashSet<byte>();
        return table.OrderBy(_ => random.Next())
            .Where(request => commands.Add(request.Command))
            .Take(offers)
            .Select(request => request.Id)
            .ToArray();
    }

    // 금 500·위명 명성 6을 주는 의뢰: 상인 경호, 난폭한 말 길들이기, 위병 적발, 도적 포박, 서적 배달.
    // 나머지는 금 300·위명 명성 4. 문구는 tools/title-tavern/build_messages.py 의 REQUESTS 와 같다.
    private static readonly HashSet<int> HardRequests = [580, 587, 590, 597, 599];

    // 574~600 완료 처리: 금은 매번, 위명 명성은 의뢰마다 한 번만 준다.
    private FameStory? CompleteTitleRequest(int mission)
    {
        var hard = HardRequests.Contains(mission);
        int gold = hard ? 500 : 300;

        // 주점 증축: 주인공 소속 도시의 금전 보수 가산.
        if (World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is { } city &&
            LoadConstruction().TryGetValue(city, out var slots))
            gold += gold * Construction.CityBoosts(slots, FacilityTable())
            .GetValueOrDefault(FacilityBoost.TavernReward) / 100;
        World.GetPlayer().Resources.AddMoney(gold);
        return new FameStory($"request.{mission}", hard ? 6 : 4);
    }
}
