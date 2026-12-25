using S8.Scripting;

namespace S8.Titles;

// 외출 지도 화면. 삼국지 10 의 이동 화면처럼 왼쪽에 명령과 등록한 도시, 오른쪽 아래에 작은 지도를 둔다.
// 지도를 끝내는 길은 도시에 들어가는 것뿐이다(취소는 창을 닫거나 그 자리에 멈춘다).
public sealed partial class TitleMod
{
    private enum TravelQuestion { None, Move, Enter, Register, Unregister, Meet }
    // map_controller.h 의 TravelCommand
    private const int SelectCity = 0, HomeCity = 1, GateCity = 2, StopWalking = 3, EnterCity = 4, PauseMap = 5,
        HasCity = 6, Walking = 7, OpenRequests = 8, FollowHero = 10, TravellerId = 11, ChosenTraveller = 12;
    private const int EnableDistanceFare = 13, QuoteDistanceFare = 14, RushWalking = 16;
    private bool travelMetered;
    private int travelEstimate, travelFare;
    private const int TravelYes = 4, TravelNo = 5, TravelReturn = 10, TravelGo = 11, TravelRegister = 12,
        TravelRush = 17, TravelRequests = 13, TravelAtlasClose = 14, TravelPanel = 15, TravelMinimap = 16,
        TravelPlaceAction = 20, TravelRecentAction = 40, TravelCityAction = 100;
    private const int TravelPlaceCount = 5, TravelRecentCount = 4, AskPage = 1, AtlasPage = 2;
    private const int TextCenter = 0x100; // native_canvas.inl 의 centered_text
    // 관문과, 전국도(passes-map.json 의 표식)에서 그 관문이 놓인 땅의 도시. 명승지는 도시가 0 이다.
    // 순서는 view.cpp 의 spots 와 같다.
    private const int FirstSpotPlace = 200;

    private static readonly (string Name, int City)[] TravelSpots =
    [
        ("호관", 10), ("호로관", 18), ("함곡관", 18), ("동관", 19), ("무관", 20), ("양평관", 25), ("가맹관", 29),
        ("면죽관", 27),
        ("태산", 0), ("숭산", 0), ("화산", 0), ("항산", 0), ("오대산", 0), ("무당산", 0), ("형산", 0),
        ("구화산", 0), ("용호산", 0), ("청성산", 0), ("아미산", 0), ("석림", 0), ("만리장성", 0),
    ];
    private const int Moling = 44;
    private const int FirstTravellerPlace = 300, MostTravellers = 64; // entry.cpp 의 maxTravelOfficers
    private const string TravelPlacesKey = "travel-places", TravelRecentKey = "travel-recent";

    private GameCanvas? mapViewCanvas;
    private TravelQuestion travelQuestion;
    private bool travelRegistering;
    private int[] travellerNames = [];
    private int travelOrigin; // 외출을 시작한 도시(전역 지방이면 나갈 수 없다)
    private int travelCity, travelAsk, travelAtlasTitle, travelWhere, travelTarget, travelHovered;
    private List<int> travelPlaces = [], travelRecent = [];

    private (int Button, int Label)[] travelPlaceNodes = [], travelRecentNodes = [];
    private Dictionary<int, (int Node, int Plain, int Lit)> travelButtons = [];

    private string TravelMapPath => Path.Combine(Context.ModDirectory, "map-test", "campaign.s8map");

    // 지도 텍스처·버퍼를 일꾼 스레드에서 미리 만들어 둔다. 외출할 때 주 스레드에서 만들면 2초 넘게 멈췄다.
    private void PrepareTravelMap()
    {
        if (File.Exists(TravelMapPath)) GameCanvas.PrepareMapView(TravelMapPath, travelGrade);
    }

    private bool HandleMapViewEvent(ScriptEvent kind, int owner, int value)
    {
        // 전역 지방 도시에서는 성문 「외출」을 흐리게 하고 마우스를 올리면 까닭을 보인다(city_facility_sites.inl).
        if (kind == ScriptEvent.OutingBlockQuery)
        {
            if (World.SessionId != 0 && ProtagonistCity() is { } city && InCampaignRegion(city))
                GameCanvas.SetOutingBlocked(true);
            return true;
        }

        if (kind == ScriptEvent.OutingMapRequested)
        {
            var path = TravelMapPath;
            if (!File.Exists(path)) return false;

            // 성문 메뉴에서 이미 흐리게 막지만, 다른 길로 들어와도 지도는 열지 않는다(외출 모드가 있던 도시로 돌려보낸다).
            if (InCampaignRegion(owner)) return true;

            var canvas = new GameCanvas();
            canvas.OpenHidden();
            mapViewCanvas = canvas;

            try
            {
                travelOrigin = owner;
                PrepareTravelMap();
                canvas.RevealWithFade();
            }
            catch
            {
                canvas.Close();
                mapViewCanvas = null;
                throw;
            }
            return true;
        }

        if (mapViewCanvas is not { } view || view.Owner != owner) return false;

        if (kind == ScriptEvent.Click && value == -6)
        {
            var canvas = view;
            try
            {
                int marker = canvas.LoadImage(textures.Screen(Asset("wheel-body-marker.g1t")));
                canvas.Image(marker, 0, 0, 1920, 1080);
                BuildTravelScreen(canvas, travelOrigin);
                canvas.SetPage(0);

                int result = canvas.StartMapView(marker, Shader("map-view", "vertex", "vs_5_0"),
                    Shader("map-view", "pixel", "ps_5_0"), TravelMapPath);
                if (result != 0) throw new InvalidOperationException($"StartMapView {result}");

                travelMetered = canvas.TravelCall(EnableDistanceFare) == 1;
                for (int i = 0; i < travellerNames.Length; i++) // 누가 여행하는지는 지도가 열려야 안다
                    if (canvas.TravelCall(TravellerId, i) is > 0 and var id)
                    canvas.SetText(travellerNames[i], OfficerName(id));
            }
            catch
            {
                canvas.Close();
                mapViewCanvas = null;
                throw;
            }
            return true;
        }

        if (kind == ScriptEvent.Select) HighlightTravelButton(view, value);
        else if (kind == ScriptEvent.Click) ClickTravelScreen(view, value);
        else if (kind == ScriptEvent.Closing)
        {
            mapViewCanvas = null;
            PrepareTravelMap(); // 다음 외출용
        }

        return true;
    }

    private void BuildTravelScreen(GameCanvas canvas, int city)
    {
        int Load(string name) => canvas.LoadImage(textures.Screen(Asset($"travel-{name}.g1t")));
        // 글자를 칸의 한가운데에 둔다.
        int Centered(string text, int x, int y, int width, int height, int size, int page = -1) =>
            canvas.Text(text, x, y, width, height, size | TextCenter, page);

        void Button(string image, int action, int x, int y, int width, int height, int page = -1)
        {
            int plain = Load(image), lit = Load(image + "-on");
            travelButtons[action] = (canvas.Image(plain, x, y, width, height, page, action), plain, lit);
        }

        travelButtons = [];
        travelQuestion = TravelQuestion.None;
        travelHovered = -1;

        // 지도 위 표식: 도시 이름, 행선지, 주인공
        int plate = Load("label");
        Dictionary<ushort, (int Image, string Family)> flags = [];

        // 이름표와, 그 왼쪽에 도시 주인 세력의 깃발. 빈 도시와 명승지에는 깃발이 없다.
        void Sign(string name, int at, int ownerCity)
        {
            int width = name.Length * 21 + 40;
            void Follow(int node, int dx, int dy)
            {
                canvas.SetVisible(node, false);
                canvas.TrackTravelPlace(node, at, dx, dy);
            }

            Follow(canvas.Image(plate, 0, 0, width, 28), -width / 2, 34);
            Follow(Centered(name, 0, 0, width, 28, 21), -width / 2, 34);
            if (ownerCity == 0) return;
            if (World.TryGetCity((ushort)ownerCity)?.GetComponent<CityAffiliationComponent>()
                ?.Read().LordId is not { } owner) return;

            if (!flags.TryGetValue(owner, out var flag))
            {
                var lord = World.GetOfficer(owner).GetComponent<OfficerComponent>()!;
                flags[owner] = flag = (canvas.LoadImage(TravelFlag(lord)), TravelFamily(lord.Name));
            }

            Follow(canvas.Image(flag.Image, 0, 0, 32, 60), -width / 2 - 24, 18);
            Follow(Centered(flag.Family, 0, 0, 32, 30, flag.Family.Length > 1 ? 13 : 18), -width / 2 - 24, 24);
        }

        for (int i = 0; i < TravelSpots.Length; i++) Sign(TravelSpots[i].Name, FirstSpotPlace + i, TravelSpots[i].City);
        foreach (int id in TravelCities.All.Keys) Sign(TravelCityName(id), 100 + id, id);
        travellerNames = new int[MostTravellers];

        for (int i = 0; i < MostTravellers; i++)
        {
            int back = canvas.Image(plate, 0, 0, 96, 26);
            travellerNames[i] = Centered(" ", 0, 0, 96, 26, 18);

            foreach (int node in new[] { back, travellerNames[i] })
            {
                canvas.SetVisible(node, false);
                canvas.TrackTravelPlace(node, FirstTravellerPlace + i, -48, -30);
            }
        }

        int target = canvas.Image(Load("target-2"), 0, 0, 60, 32);
        canvas.SetVisible(target, false);
        canvas.TrackTravelPlace(target, 1, -30, -16);
        int arrow = Load("rider-1");
        int rider = canvas.Image(arrow, 0, 0, 132, 132, 0);
        int[] frames =
            [.. Enumerable.Range(1, 4)
                .Select(i => canvas.LoadAnimationFrame(textures.Read(Asset($"travel-rider-{i}.g1t"))))];
        canvas.AnimateImage(rider, 160, frames, loop: true);
        canvas.SetVisible(rider, false);
        canvas.TrackTravelPlace(rider, 0, -66, -100);

        if (World.Protagonist?.GetComponent<OfficerComponent>() is { } hero) BuildTravelHud(canvas, hero);
        // 판 바로 아래는 게임 원래의 「의뢰」 줄이다(entry.cpp 의 raise_requests 가 이 자리로 내린다).
        int blank = Load("blank");
        canvas.Image(blank, 34, 264, 536, 45, 0, TravelRequests);

        // 게임 원래의 상단 단추 줄이 이 위에 떠 있다. 누름이 지도까지 내려가지 않게 받아만 둔다.
        canvas.Image(blank, 1580, 0, 340, 100, 0, TravelPanel);

        (string Text, int Action)[] commands = [("이동지", TravelGo), ("등록", TravelRegister), ("생략", TravelRush)];
        for (int i = 0; i < commands.Length; i++)
        {
            Button("command", commands[i].Action, 34, 320 + i * 70, 192, 66);
            Centered(commands[i].Text, 34, 320 + i * 70, 192, 66, 27);
        }

        travelPlaces =
            [.. (World.SaveData.Get<int[]>(TravelPlacesKey) ?? []).Where(TravelCities.All.ContainsKey)
                .Take(TravelPlaceCount)];
        travelPlaceNodes = new (int, int)[TravelPlaceCount];

        for (int i = 0; i < TravelPlaceCount; i++)
        {
            Button("place", TravelPlaceAction + i, 44, 540 + i * 46, 172, 38);
            travelPlaceNodes[i] =
                (travelButtons[TravelPlaceAction + i].Node, Centered(" ", 44, 540 + i * 46, 172, 38, 21));
        }

        // 최근에 들어간 도시. 위가 가장 최근이다.
        travelRecent =
            [.. (World.SaveData.Get<int[]>(TravelRecentKey) ?? []).Where(TravelCities.All.ContainsKey)
                .Take(TravelRecentCount)];
        Centered("최근 방문", 44, 772, 172, 26, 19);
        travelRecentNodes = new (int, int)[TravelRecentCount];

        for (int i = 0; i < TravelRecentCount; i++)
        {
            Button("place", TravelRecentAction + i, 44, 800 + i * 44, 172, 38);
            travelRecentNodes[i] =
                (travelButtons[TravelRecentAction + i].Node, Centered(" ", 44, 800 + i * 44, 172, 38, 21));
        }

        canvas.Image(Load("status"), 34, 984, 336, 84);
        travelWhere = canvas.Text(" ", 60, 999, 290, 34, 23);
        travelTarget = canvas.Text(" ", 60, 1034, 290, 30, 19);

        canvas.Image(Load("minimap"), 1566, 700, 320, 320);
        canvas.Image(blank, 1566, 700, 320, 320, 0, TravelMinimap);
        int dot = canvas.Image(arrow, 0, 0, 26, 26);
        canvas.SetVisible(dot, false);
        canvas.TrackTravelPlace(dot, 2, -13, -22);

        // 조작 안내: 게임처럼 오른쪽 아래에 마우스 그림과 글을 늘어놓는다.
        int right = 1886;
        foreach (var (image, text) in new[] { ("middle", "시점 회전"), ("wheel", "확대/축소"), ("right", "정지"),
            ("left", "이동") })
        {
            int width = (int)(text.Length * 22 * 0.95f) + 8;
            right -= width;
            canvas.Text(text, right, 1043, width + 20, 34, 22); // 칸이 화면(1920)을 넘으면 거절된다
            canvas.Image(Load("mouse-" + image), right - 28, 1040, 20, 28);
            right -= 56;
        }

        // 전국 지도(행선지·등록할 지점 고르기)
        canvas.Image(Load("atlas"), 628, 50, 960, 960, AtlasPage);
        canvas.Image(Load(IsJianye() ? "atlas-jianye" : "atlas-moling"), 628 + TravelCities.MolingX,
            50 + TravelCities.MolingY, 64, 32, AtlasPage);
        travelAtlasTitle = Centered(" ", 808, 52, 600, 32, 22, AtlasPage);
        Button("no", TravelAtlasClose, 1408, 948, 150, 42, AtlasPage);
        Centered("닫기", 1408, 948, 150, 42, 23, AtlasPage);

        int ring = Load("ring");
        foreach (var (id, place) in TravelCities.All)
        {
            int x = 628 + (int)(30 + place.X * 900), y = 50 + (int)(30 + place.Y * 900);
            travelButtons[TravelCityAction + id] =
                (canvas.Image(blank, x - 16, y - 16, 32, 32, AtlasPage, TravelCityAction + id), blank, ring);
        }

        canvas.Image(Load("dialog"), 690, 440, 540, 200, AskPage);
        travelAsk = Centered(" ", 690, 476, 540, 46, 27, AskPage);
        travelEstimate = Centered(" ", 700, 520, 520, 32, 21, AskPage);
        Button("yes", TravelYes, 770, 560, 150, 42, AskPage);
        Button("no", TravelNo, 1000, 560, 150, 42, AskPage);
        Centered("예", 770, 560, 150, 42, 23, AskPage);
        Centered("아니오", 1000, 560, 150, 42, 23, AskPage);

        ShowTravelPlaces(canvas);
        ShowTravelStatus(canvas, $"{TravelCityName(city)} 성문", null);
    }

    private string OfficerName(int id) => World.GetOfficer((ushort)id).GetComponent<OfficerComponent>()!.Name;

    private string TravelCityName(int city) =>
        city == Moling && IsJianye() ? "건업" : TravelCities.All.TryGetValue(city, out var place) ? place.Name : "성문";

    // 말릉은 연의전에서 건업이 된다. 그때 게임은 도시 기록의 이름 번호(+0xA)를 44 에서 52 로 바꾼다.
    private bool IsJianye() => World.TryGetCity(Moling)?.GetComponent<CityComponent>() is { } city &&
        MemoryAccess.Read<ushort>(city.Memory.Offset(0xA)) == 52;

    // 「낙양으로」·「허창으로」·「초로」
    private static string TravelToward(string name)
    {
        int final = (name[^1] - '가') % 28;
        return name + (final is 0 or 8 ? "로" : "으로");
    }

    private void ShowTravelPlaces(GameCanvas view)
    {
        for (int i = 0; i < travelPlaceNodes.Length; i++)
        {
            bool used = i < travelPlaces.Count;
            view.SetVisible(travelPlaceNodes[i].Button, used);
            view.SetVisible(travelPlaceNodes[i].Label, used);
            if (used) view.SetText(travelPlaceNodes[i].Label, TravelCityName(travelPlaces[i]));
        }

        for (int i = 0; i < travelRecentNodes.Length; i++)
        {
            bool used = i < travelRecent.Count;
            view.SetVisible(travelRecentNodes[i].Button, used);
            view.SetVisible(travelRecentNodes[i].Label, used);
            if (used) view.SetText(travelRecentNodes[i].Label, TravelCityName(travelRecent[i]));
        }
    }

    // 들어간 도시를 최근 방문 맨 위에 둔다(같은 도시는 한 번만).
    private void RememberTravelVisit(int city)
    {
        travelRecent = [city, .. travelRecent.Where(c => c != city).Take(TravelRecentCount - 1)];
        World.SaveData.Set(TravelRecentKey, travelRecent.ToArray());
    }

    private void ShowTravelStatus(GameCanvas view, string where, string? target)
    {
        view.SetText(travelWhere, where);
        view.SetText(travelTarget, target is null ? "행선지  없음" : "행선지  " + target);
    }

    private void HighlightTravelButton(GameCanvas view, int action)
    {
        RefreshTravelHud(view);
        if (travelButtons.TryGetValue(travelHovered, out var before)) view.SetImage(before.Node, before.Plain);
        if (travelButtons.TryGetValue(action, out var now)) view.SetImage(now.Node, now.Lit);
        travelHovered = action;
    }

    private void ShowTravelPage(GameCanvas view, int page)
    {
        view.SetPage(page);
        foreach (int node in travelHudNodes) view.SetVisible(node, page != AtlasPage);
    }

    private void AskTravel(GameCanvas view, TravelQuestion question, int city, string text)
    {
        travelQuestion = question;
        travelCity = city;
        view.TravelCall(PauseMap, 1);
        string estimate = " ";

        if (travelMetered && question is (TravelQuestion.Move or TravelQuestion.Meet))
        {
            int points = World.Protagonist?.GetComponent<OfficerStatsComponent>()?.ActionPoints ?? 0;
            travelFare = view.TravelCall(QuoteDistanceFare, points) - 1;
            if (travelFare < 0 || travelFare > points)
            {
                view.AnswerMapDestination(false);
                CloseTravelPage(view);
                view.SetText(travelTarget,
                    travelFare < 0 ? "갈 수 있는 길이 없습니다" : $"행동력 부족  필요 {travelFare} · 현재 {points}");

                return;
            }

            estimate = $"예상 소모 {travelFare} · 도착 후 행동력 {points - travelFare}";
        }

        view.SetText(travelEstimate, estimate);
        view.SetText(travelAsk, text);
        ShowTravelPage(view, AskPage);
    }

    private void CloseTravelPage(GameCanvas view)
    {
        travelQuestion = TravelQuestion.None;
        view.TravelCall(PauseMap, 0);
        ShowTravelPage(view, 0);
    }

    private void OpenTravelAtlas(GameCanvas view, bool registering)
    {
        travelRegistering = registering;
        view.TravelCall(PauseMap, 1);
        view.SetText(travelAtlasTitle,
            registering ? "등록할 지점을 선택해 주십시오." : "이동할 도시를 선택해 주십시오.");
        ShowTravelPage(view, AtlasPage);
    }

    private void AskTravelMove(GameCanvas view, int city)
    {
        if (CampaignTravelBlocked(travelOrigin, city) is { } blocked)
        {
            ShowTravelStatus(view, blocked, null);
            return;
        }

        if (view.TravelCall(SelectCity, city) != 0)
            AskTravel(view, TravelQuestion.Move, city, TravelToward(TravelCityName(city)) + " 이동하겠습니까?");
    }

    private void ClickTravelScreen(GameCanvas view, int value)
    {
        if (value is -4 or -5)
        {
            RefreshTravelHud(view);
            if (value == -5) ShowTravelStatus(view, "행동력 부족으로 이동 정지", "본거지 무료 귀환 가능");
            return;
        }

        if (value == -2) // 지도가 끝났다(도시로 들어간다)
        {
            mapViewCanvas = null;
            view.Close();
            PrepareTravelMap(); // 직접 닫으면 Closing 이 오지 않으므로 다음 외출용을 여기서 부탁한다

            return;
        }

        if (value == -3) // 성문에 닿았다
        {
            int gate = view.TravelCall(GateCity);
            if (CampaignTravelBlocked(travelOrigin, gate) is { } blocked)
            {
                ShowTravelStatus(view, blocked, null);
                return;
            }

            ShowTravelStatus(view, $"{TravelCityName(gate)} 성문", null);
            AskTravel(view, TravelQuestion.Enter, gate, TravelCityName(gate) + "에 들어가겠습니까?");
            return;
        }

        if (travelQuestion != TravelQuestion.None)
        {
            if (value is TravelYes or TravelNo or (-1)) AnswerTravel(view, value == TravelYes);
            return;
        }

        if (value == -1)
        {
            if (view.TravelCall(Walking) != 0)
            {
                view.TravelCall(StopWalking);
                ShowTravelStatus(view, "이동 정지", null);
            }

            CloseTravelPage(view);
        }
        else if (value == 2) // 지도에서 지점을 골랐다
        {
            if (view.TravelCall(ChosenTraveller) is > 0 and var met)
            {
                string name = OfficerName(met);
                AskTravel(view, TravelQuestion.Meet, met,
                    name + ((name[^1] - '가') % 28 == 0 ? "를" : "을") + " 만나러 가겠습니까?");
                return;
            }

            int city = view.TravelCall(GateCity);
            AskTravel(view, TravelQuestion.Move, city,
                city > 0 ? TravelToward(TravelCityName(city)) + " 이동하겠습니까?" : "이 지점으로 이동하겠습니까?");
        }
        else if (value == TravelAtlasClose) CloseTravelPage(view);
        else if (value == TravelMinimap) view.TravelCall(FollowHero);
        else if (value == TravelRequests)
        {
            if (view.TravelCall(OpenRequests) == 0) view.SetText(travelTarget, "맡은 의뢰가 없습니다");
        }
        else if (value == TravelReturn) AskTravelReturn(view);
        else if (value is TravelGo or TravelRegister) OpenTravelAtlas(view, value == TravelRegister);
        else if (value == TravelRush)
        {
            if (view.TravelCall(RushWalking) != 0) view.SetText(travelWhere, "이동 생략 중");
            else view.SetText(travelTarget, "이동 중이 아닙니다");
        }
        else if (value >= TravelCityAction) ChooseTravelCity(view, value - TravelCityAction);
        else if (value >= TravelRecentAction && value - TravelRecentAction < travelRecent.Count)
            AskTravelMove(view, travelRecent[value - TravelRecentAction]);
        else if (value >= TravelPlaceAction && value - TravelPlaceAction < travelPlaces.Count)
            AskTravelMove(view, travelPlaces[value - TravelPlaceAction]);
    }

    private void AskTravelReturn(GameCanvas view)
    {
        int home = view.TravelCall(HomeCity);
        if (CampaignTravelBlocked(travelOrigin, home) is { } blocked)
        {
            ShowTravelStatus(view, blocked, null);
            return;
        }

        if (view.TravelCall(SelectCity, home) != 0)
            AskTravel(view, TravelQuestion.Move, home, TravelToward(TravelCityName(home)) + " 귀환하겠습니까?");
    }

    private void ChooseTravelCity(GameCanvas view, int city)
    {
        if (view.TravelCall(HasCity, city) == 0) return;
        string name = TravelCityName(city);
        if (!travelRegistering) AskTravelMove(view, city);
        else if (travelPlaces.Contains(city))
        AskTravel(view, TravelQuestion.Unregister, city, name + "의 등록을 중지하겠습니까?");
        else if (travelPlaces.Count < TravelPlaceCount)
            AskTravel(view, TravelQuestion.Register, city,
                name + ((name[^1] - '가') % 28 == 0 ? "를" : "을") + " 등록하겠습니까?");
        else view.SetText(travelAtlasTitle, "다섯 곳까지 등록할 수 있습니다.");
    }

    private void AnswerTravel(GameCanvas view, bool yes)
    {
        var question = travelQuestion;
        if (yes && travelMetered && question is (TravelQuestion.Move or TravelQuestion.Meet) &&
            travelFare > (World.Protagonist?.GetComponent<OfficerStatsComponent>()?.ActionPoints ?? 0))
        {
            view.AnswerMapDestination(false);
            CloseTravelPage(view);
            view.SetText(travelTarget, "행동력이 부족합니다");

            return;
        }

        CloseTravelPage(view);
        switch (question)
        {
            case TravelQuestion.Move:
                string target = travelCity > 0 ? TravelCityName(travelCity) : "선택한 지점";
                if (!view.AnswerMapDestination(yes)) ShowTravelStatus(view, "갈 수 있는 길이 없습니다", null);
                else if (yes) ShowTravelStatus(view, "이동 중", target);
                break;
            case TravelQuestion.Meet:
                if (!view.AnswerMapDestination(yes)) ShowTravelStatus(view, "갈 수 있는 길이 없습니다", null);
                else if (yes) ShowTravelStatus(view, "이동 중", OfficerName(travelCity));
                break;
            case TravelQuestion.Enter when yes:
                if (view.TravelCall(EnterCity) != 0) RememberTravelVisit(travelCity);
                break;
            case TravelQuestion.Register or TravelQuestion.Unregister when yes:
                travelPlaces = question == TravelQuestion.Register
                    ? [.. travelPlaces, travelCity]
                    : [.. travelPlaces.Where(city => city != travelCity)];
                World.SaveData.Set(TravelPlacesKey, travelPlaces.ToArray());
                ShowTravelPlaces(view);
                break;
        }
    }
}
