using S8.Scripting;

namespace S8.Titles;

// 위명 의뢰(574~600): 주점 청부 목록에 매달 무작위 네 개가 뜬다. 수락하면 게임의 진행 중 의뢰로
// 등록되어 지정 시설에 명령이 생기고, 그 명령을 수행하면 TavernMissionCompleted 사건이 온다.
// 목록 등록·수락·시설 명령은 native_ui.cpp 의 title_requests 가 맡고, 여기서는 보상만 준다.
public sealed partial class TitleMod
{
    // 금 500·위명 명성 6을 주는 의뢰: 상인 경호, 난폭한 말 길들이기, 위병 적발, 도적 포박, 서적 배달.
    // 나머지는 금 300·위명 명성 4. 문구는 tools/title-tavern/build_messages.py 의 REQUESTS 와 같다.
    private static readonly HashSet<int> HardRequests = [580, 587, 590, 597, 599];

    // 574~600 완료 처리: 금은 매번, 위명 명성은 의뢰마다 한 번만 준다.
    private FameStory? CompleteTitleRequest(int mission)
    {
        var hard = HardRequests.Contains(mission);
        World.GetPlayer().Resources.AddMoney(hard ? 500 : 300);
        return new FameStory($"request.{mission}", hard ? 6 : 4);
    }
}
