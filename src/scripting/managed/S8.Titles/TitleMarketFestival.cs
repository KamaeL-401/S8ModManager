using S8.Scripting;

namespace S8.Titles;

// 시장 「축제」(docs/design/Wind_Travel_Night_Facilities.md 「시장 축제에 배우자와 나들이하기」): 밤 시장에서 배우자 한 사람과
// 축제를 돌면 다음 달 행동력을 20 더 회복한다. 주인공당 분기(1·4·7·10월 시작) 1회, 참가 무료.
// 다음 달 기본 회복 뒤(월 변경 뒤 처음 맞는 플레이어 차례)에 한 번 +20 한다. 회복량이 20 더 많은 것이라 상한을 넘는 몫은
// 버린다(12-06 사용자 지시: 쌓아 두는 몫 없음). Remaining 은 아직 주지 않았으면 20, 줬으면 0.
public sealed record FestivalVisit(ushort Year, byte Quarter, ushort Spouse, ushort BonusYear, byte BonusMonth,
    int Remaining);

public sealed partial class TitleMod
{
    private const string FestivalSaveKey = "s8.pungun.market-festival.v1";
    private const int FestivalBonus = 20;
    // 장면: 원작 사건 190 「축제」 제목 띠, 등불 거리(50)에서 시작해 돌아가는 길은 황혼 장터(56)로 바꾼다(12-06 사용자 지시: 골목 49 는 범죄 장면용). 곡은 교류 사건 곡 23.
    private const ushort FestivalEvent = 190, FestivalPlace = 50, FestivalHomePlace = 56, FestivalMusic = 23;
    private int festivalMenu;
    private bool festivalPending;
    private ushort? festivalSpousePending;
    private UiScene? festivalScene;

    private void RegisterMarketFestival()
    {
        festivalMenu = AddMenu(MenuSurface.Market, "축제", () => {
            festivalPending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    private static byte Quarter(GameDate date) => (byte)((date.Month - 1) / 3);
    private FestivalVisit? LoadFestival() => World.SaveData.Get<FestivalVisit>(FestivalSaveKey);
    private bool FestivalDoneThisQuarter() =>
        LoadFestival() is { } visit && World.Date is { } date && visit.Year == date.Year &&
        visit.Quarter == Quarter(date);

    // 살아 있는(도시에 있는) 주인공의 배우자.
    private List<Officer> ProtagonistSpouses(Officer me)
    {
        var list = new List<Officer>();
        // 장수 칸 전체(5,200)를 엔진에 하나씩 묻는 것이 메뉴마다 수십 밀리초였다(12-09). 배우자 수를 먼저 읽고 다 찾으면 멈춘다.
        int wanted = me.RelationCount(OfficerRelation.Spouse);

        for (ushort id = 1; id < 0x1450 && wanted > 0; ++id)
        {
            if (id == me.Id || World.TryGetOfficer(id) is not { } handle ||
                handle.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is null)
                continue;

            var other = World.Officer(id);
            if (me.Relation(other) != OfficerRelation.Spouse)
                continue;

            list.Add(other);
            --wanted;
        }

        return list;
    }

    private void RefreshFestivalMenu()
    {
        if (festivalMenu == 0)
            return;

        // 밤에 보일 때는 SetMenuDisabled 가 함께 보이게 한다. 숨김을 먼저 풀면 흐림도 풀렸다가 다시 걸려
        // 시설 명령 목록이 매번 다시 지어지고 마우스 올림 설명 띠가 지워진다.
        if (!IsCityNight())
            SetMenuHidden(festivalMenu, true);
        if (!IsCityNight() || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        // 흐림에는 수만 쓴다(목록 찾기는 장수 칸을 훑어 느리다). 세상을 떠난 배우자가 세어져도 실행 쪽이 다시 확인해 알린다.
        if (World.Officer(self.Id).RelationCount(OfficerRelation.Spouse) == 0)
            SetMenuDisabled(festivalMenu, true, "배우자와 함께하는 축제입니다.");
        else if (FestivalDoneThisQuarter())
            SetMenuDisabled(festivalMenu, true, "이번 분기에는 이미 축제에 다녀왔습니다.");
        else
            SetMenuDisabled(festivalMenu, false);
    }

    // PlayerReady(밤 시장). 배우자가 여럿이면 일람표로 고르고, 고른 뒤 다시 청한 PlayerReady 에서 나들이를 한다.
    private void RunMarketFestival()
    {
        if (festivalSpousePending is { } chosen)
        {
            festivalSpousePending = null;
            festivalScene?.Dispose();
            festivalScene = null;
            Guard("축제", () => GoToFestival(chosen));

            return;
        }

        if (!festivalPending)
            return;

        festivalPending = false;
        Guard("축제", () =>
        {
            if (!IsCityNight() || FestivalDoneThisQuarter() ||
                World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            var spouses = ProtagonistSpouses(World.Officer(self.Id));
            if (spouses.Count == 0)
            {
                World.Notify("배우자와 함께하는 축제입니다.");
                return;
            }

            if (spouses.Count == 1)
            {
                GoToFestival(spouses[0].Id);
                return;
            }

            OpenFestivalSpousePicker(spouses);
        });
    }

    private void OpenFestivalSpousePicker(List<Officer> spouses)
    {
        festivalScene?.Dispose();
        festivalScene = new UiScene();
        var menu = festivalScene.Create("FestivalSpouse");

        void Pick(int index)
        {
            if (festivalSpousePending is not null || index < 0 || index >= spouses.Count)
                return;
            festivalSpousePending = spouses[index].Id;
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            Pick(index);
            if (festivalSpousePending is not null)
                menu.Close();
        };

        menu.Closing = (accepted, index) =>
        {
            if (accepted)
                Pick(index);
        };

        menu.Show(DialogKind.List, "축제",
            [.. spouses.Select((spouse, row) =>
                new UiRow(row, OfficerName(spouse), "함께 축제를 즐기면 다음 달 행동력을 20 더 회복합니다"))],
            caption: "누구와 함께 가겠습니까?");
    }

    private void GoToFestival(ushort spouse)
    {
        if (World.Date is not { } date || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
            FestivalDoneThisQuarter())
            return;

        ushort me = self.Id;
        string name = OfficerName(World.Officer(spouse));
        if (World.AskConfirm(
            $"{name}와(과) 축제에 가겠습니까?\n함께 축제를 즐기면 다음 달 행동력을 {FestivalBonus} 더 회복합니다.")
            != true)
            return;

        EventTalkLine Me((string, string, string) text) => new(me, spouse, true, Line(me, spouse, text));
        EventTalkLine Her((string, string, string) text) => new(me, spouse, false, Line(spouse, me, text));

        // 연의전 사건처럼 사건 장면 한 번 안에서 묻고 갈래로 잇는다(12-06 사용자 지시). 제목 띠는 원작 사건 190 「축제」.
        List<EventTalkLine> lines =
        [
            Me(("오늘 밤 시장에 축제가 열렸다지. 함께 가 보겠나?", "오늘 밤 시장에 축제가 열렸다 하오. 함께 가 봅시다.",
                "오늘 밤 시장에 축제가 열렸답니다. 함께 가 보시지요.")),
            Her(("좋아. 어서 가자.", "좋아요. 어서 가요.", "좋습니다. 어서 가시지요.")),
            Her(("저 곡, 기억하나? 우리 처음 만났을 때도 들었지.", "저 곡, 기억하시오? 우리 처음 만났을 때도 들었는데.",
                "저 곡, 기억하십니까? 저희가 처음 만났을 때도 들었지요.")),
            .. EventTalkLine.Question(me, spouse, "어떻게 하겠습니까?", "곁에 앉아 한 곡 더 듣는다",
                "손을 잡고 등불 아래를 걷는다"),
            EventTalkLine.Branch(me, spouse, EventTalkControl.FirstAnswer),
            Me(("그래, 기억하지. 한 곡 더 듣고 가세.", "물론 기억하오. 한 곡 더 듣고 갑시다.",
                "물론 기억합니다. 한 곡 더 듣고 가시지요.")),
            Her(("……이 대목, 같이 흥얼거려 볼까?", "……이 대목, 같이 흥얼거려 봐요.",
                "……이 대목, 함께 흥얼거려 보시겠습니까?")),
            EventTalkLine.Branch(me, spouse, EventTalkControl.SecondAnswer),
            Me(("등불이 곱군. 손을 이리 주게. 한 바퀴 돌아보세.",
                "등불이 곱구려. 손을 이리 주시오. 한 바퀴 돌아봅시다.",
                "등불이 곱습니다. 손을 잡아도 되겠습니까? 한 바퀴 돌아보시지요.")),
            Her(("가게들이 문을 닫을 때까지 걷자.", "가게들이 문을 닫을 때까지 걸어요.",
                "가게들이 문을 닫을 때까지 걷고 싶습니다.")),
            EventTalkLine.Branch(me, spouse, EventTalkControl.Join),
            .. EventTalkLine.Transition(me, spouse, FestivalHomePlace),
            Her(("오늘 밤은 정말 즐거웠어.", "오늘 밤은 정말 즐거웠어요.", "오늘 밤은 정말 즐거웠습니다.")),
            Me(("나도 그렇네. 내일부터 다시 힘을 내야겠군.", "나도 그렇소. 내일부터 다시 힘을 내야겠구려.",
                "저도 그렇습니다. 내일부터 다시 힘을 내겠습니다.")),
        ];
        if (EventTalk.PlayWaitingChoice(lines, FestivalEvent, FestivalPlace, FestivalMusic) is null)
            return; // 장면을 띄우지 못하면 참가 기회를 남긴다

        bool december = date.Month == 12;
        World.SaveData.Set(FestivalSaveKey, new FestivalVisit(date.Year, Quarter(date), spouse,
            (ushort)(december ? date.Year + 1 : date.Year), (byte)(december ? 1 : date.Month + 1), FestivalBonus));
        RefreshFestivalMenu();
        AddDeed($"{name}와(과) 시장 축제를 즐겼다", spouse);
        World.Notify($"{name}와(과) 축제를 즐겼습니다.\n다음 달 행동력을 {FestivalBonus} 더 회복합니다.");
    }

    private void OnFestivalMonth(MonthChangedInfo _)
    {
        if (LoadFestival() is { Remaining: > 0 } visit && World.Date is { } date && visit.BonusYear == date.Year &&
            visit.BonusMonth == date.Month)
            World.RequestPlayerReady(); // 기본 회복이 끝난 뒤 첫 플레이어 차례에 채운다
        RefreshFestivalMenu();
    }

    // 이번 달이 보상 달이면 한 번만 +20(상한까지). 보상 달이 지나면 사라진다.
    private void TopUpFestivalBonus()
    {
        if (LoadFestival() is not { Remaining: > 0 } visit || World.Date is not { } date ||
            visit.BonusYear != date.Year || visit.BonusMonth != date.Month ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var me = World.Officer(self.Id);
        int cap = SageOfficer.ActionPointCap(self.Id);
        if (cap <= 0)
            return;

        int before = me.ActionPoints;
        me.ActionPoints = Math.Min(cap, before + visit.Remaining);
        World.SaveData.Set(FestivalSaveKey, visit with { Remaining = 0 });
        ProbeSchemeBattle($"축제 보너스: 행동력 {before} → {me.ActionPoints}");
    }
}
