using S8.Scripting;

namespace S8.Titles;

// 야간 궁성의 일반 장수 호출(docs/design/Wind_Travel_Night_Facilities.md 「누가 평정실에 들어가는가」).
// 밤 도시에서 처음 시설 메뉴가 지어질 때 현지 일반 장수 주인공에게 태수의 부름을 한 번 추첨한다(확률은 「풍운」 탭).
// 응하면 태수 길과 같은 야간 평정실을 연다. 원작 평정처럼 일반 장수가 낸 명령은 태수가 승인 여부를 정한다.
// 정산창·임무명령 창은 태수·군사만 쓰므로 「진행」을 누르면 방이 닫히고 같은 밤 도시(새벽)로 돌아간다.
// 같은 밤의 추첨과 응답을 저장해 시설 재방문·불러오기로 다시 뽑지 않는다. 「결과」로 건너뛴 밤은 밤이 되지 않으므로 뽑지 않는다.
public sealed record NightCall(int Year, byte Month, ushort City, bool Called, bool Answered);

public sealed partial class TitleMod
{
    private const string NightCallSaveKey = "s8.pungun.night-call.v1";
    private const ushort NightCallEvent = 198, NightCallPlace = 53, NightCallMusic = 23; // 원작 교류 사건의 밤 방·곡
    private const string NightCallTitle = "태수의 부름"; // 원작 198 의 제목 띠 대신
    private bool nightCallPending;
    private bool nightCallCouncilPending; // 부름에 응했다: 연출이 끝나 도시가 다시 조작 가능해지면 평정실을 연다

    private void RegisterNightCall() => World.PlayerReady += RunNightCall;

    // 부를 태수. 주인공이 이 도시의 세력 소속 일반 장수가 아니면 null.
    private ushort? NightCallGovernor()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
            World.Protagonist.GetComponent<OfficerAffiliationComponent>()
            ?.Read() is not { ForceId: not null, CityId: { } city } me ||
            me.RoleId is 0 or (>= 11 and <= 14) || IsStrategistRole(me.RoleId))
            return null;
        if (World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().GovernorId is not { } governor ||
            governor == self.Id)
            return null;
        if (ProtagonistActionDone() || World.Date is not { } date || BeforeCouncilMonth(date))
            return null;

        return governor;
    }

    // FacilityMenuOpening 마다 부른다. 이번 밤에 아직 뽑지 않았으면 한 번 뽑는다.
    private void RollNightCall()
    {
        if (World.SessionId == 0 || nightCouncilOpen || !IsCityNight() || World.Date is not { } date ||
            ProtagonistCity() is not { } city || StayingAway() || CheatMonthlyCouncil())
            return;

        // 매월 평정 중에는 추첨 기록을 남기지 않아 같은 밤에 끄면 첫 추첨이 가능하다.
        if (World.SaveData.Get<NightCall>(NightCallSaveKey) is { } night && night.Year == date.Year &&
            night.Month == date.Month && night.City == city)
        {
            // 부름을 받고 답하기 전에 불러왔으면 다시 묻는다.
            if (night is { Called: true, Answered: false } && !nightCallPending)
                AskNightCall();
            return;
        }

        bool eligible = NightCallGovernor() is not null;
        bool called = eligible && (Random.Shared.Next(100) < PungunRules.Current.NightOrDefault.CallPercent);
        World.SaveData.Set(NightCallSaveKey, new NightCall(date.Year, (byte)date.Month, city, called, false));
        ProbeSchemeBattle($"야간 호출 추첨: 대상 {eligible} 호출 {called}");
        if (called)
            AskNightCall();
    }

    private void AskNightCall()
    {
        nightCallPending = true;
        World.RequestPlayerReady();
    }

    private void RunNightCall()
    {
        if (nightCallCouncilPending)
        {
            nightCallCouncilPending = false;
            OpenNightCallCouncil();
            return;
        }

        if (!nightCallPending)
            return;

        nightCallPending = false;
        if (!IsCityNight() || StayingAway() || CheatMonthlyCouncil() ||
            World.SaveData.Get<NightCall>(NightCallSaveKey) is not { Called: true, Answered: false } night)
            return;

        World.SaveData.Set(NightCallSaveKey, night with { Answered = true });
        // 부름을 받은 뒤 신분·도시·태수가 바뀌었으면 부름은 끝난다.
        if (NightCallGovernor() is not { } governor || ProtagonistCity() != night.City)
            return;

        // 태수의 뜻을 전하러 온 문관: 같은 도시 장수 가운데 정치가 가장 높은 사람(주인공·태수 제외), 없으면 태수 본인.
        ushort me = World.Protagonist!.GetComponent<OfficerComponent>()!.Id;
        ushort envoy = NightCityOfficers().Where(id => id != me && id != governor)
            .OrderByDescending(id => World.Officer(id).Politics).Select(id => (ushort?)id).FirstOrDefault() ?? governor;
        string name = OfficerName(World.Officer(governor));

        // 원작 교류 사건처럼 밤 방(53)에서 문관과 마주한 채 묻는다. 한 장면 안의 질문이라 두 얼굴이 남는다.
        EventTalkLine Me(string text) => new(me, envoy, true, text);
        EventTalkLine Envoy(string text) => new(me, envoy, false, text);
        List<EventTalkLine> lines =
        [
            Envoy("밤늦게 실례하오. 태수께서 보내셨소."),
            Envoy($"{name} 태수께서 오늘 밤 평정실에서\n도시 일을 의논하고자 하시오."),
            Envoy("그대의 생각도 듣고 싶다 하시오."),
            // 질문 칸은 한 줄만 보인다(두 줄이면 선택지 위로 잘린다).
            .. EventTalkLine.Question(me, envoy, "함께 평정실로 가 주겠소?", "함께 간다", "오늘은 사양한다"),
            EventTalkLine.Branch(me, envoy, EventTalkControl.FirstAnswer),
            Me("알겠소. 곧 따라가겠소."),
            EventTalkLine.Branch(me, envoy, EventTalkControl.SecondAnswer),
            Me("오늘은 사양하겠소.\n태수께 송구하다고 전해 주시오."),
            Envoy("알겠소. 그리 전하리다."),
            EventTalkLine.Branch(me, envoy, EventTalkControl.Join),
        ];
        int? choice;

        try
        {
            choice = EventTalk.PlayWaitingChoice(lines, NightCallEvent, NightCallPlace, NightCallMusic, NightCallTitle);
        }
        catch (EngineCallException) { choice = null; }

        if (choice is null)
        {
            // 게임이 장면을 받지 않았다(장면 글자 자리를 못 얻는 등). 부름은 남겨 두고 다음 시설 메뉴에서 다시 묻는다.
            World.SaveData.Set(NightCallSaveKey, night with { Answered = false });
            ProbeSchemeBattle("야간 호출: 장면을 띄우지 못해 다음 메뉴에서 다시 묻는다");
            return;
        }

        if (choice != 0)
        {
            ProbeSchemeBattle($"야간 호출: 사양({choice})");
            return;
        }

        ProbeSchemeBattle($"야간 호출: 태수 {governor} 의 부름에 응함");
        // 연출 안에서 바로 열면 원본의 연출 끝 처리(도시 화면 부품·우상단 메뉴 되살리기)가 돌지 않아
        // 돌아온 전경에 전신 그림과 메뉴가 빠졌다(12-09). 연출이 끝난 뒤의 PlayerReady 에서 연다.
        nightCallCouncilPending = true;
        World.RequestPlayerReady();
    }

    private void OpenNightCallCouncil()
    {
        // 응한 뒤 연출이 끝나기 전에 행동 끝 비트가 켜졌으면 열지 않는다(열면 원본이 바로 닫고 새벽이 된다, 이슈 38).
        if (!IsCityNight() || nightCouncilOpen || StayingAway() || ProtagonistActionDone() || CheatMonthlyCouncil())
            return;
        Guard("야간 호출", () =>
        {
            nightCouncilOpening = true;
            nightCouncilOpen = true;
            LockNightCouncilMenus(true);
            CouncilRoomScene.OpenWithCommands();
            MarkNightCouncil(true);
        });
    }
}
