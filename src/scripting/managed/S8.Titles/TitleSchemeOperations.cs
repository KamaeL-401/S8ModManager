using S8.Scripting;

namespace S8.Titles;

// 난세의 암류 2단계: 평정 「계략」 하위 「비책」에서 여는 비책 일람과, AI 세력의 비책 운용(기획서 v0.3).
// 규칙은 SchemeOperations·SchemeAi 에 있고, 여기서는 도시권·장수를 읽어 넘기고 비용과 충성 감점을 적용한다.
// 이간을 당한 세력은 내부 단속 재고가 있으면 대응한다. 플레이어가 결정권자면 한 달에 한 번 대응 창으로 묻는다.
public sealed partial class TitleMod
{
    private const string SchemeOpsKey = "s8.pungun.schemeOps.v2";
    private const string SchemeMonthKey = "s8.pungun.schemeMonth.v1";
    private const string SchemeAiMonthKey = "ai";

    private int schemeListMenu;
    private bool counterAsking;

    // 월초 처리 안에서 띄운 창은 뒤이은 월초 화면 전환이 닫아 버린다. 대응을 물을 이간은 여기 모아 두고,
    // 타 세력 전투가 끝난 직후(전투가 없는 달은 평정실 입장 보고 뒤), 평정이 없는 달은 도시 화면이 한가해질 때 PlayerReady 로 하나씩 보여 준다.
    private readonly Queue<System.Action> pendingCounters = new();
    // AI 세력의 비책(이간·기간 비책)은 AI 차례에만 보여 준다: 타 세력 전투 재생이 끝날 때, 전투가 없는 달은 평정실
    // 입장 보고 뒤. 평정 명령 메뉴와 도시 화면은 플레이어의 차례라 쓰지 않고, 남은 것은 다음 달에 버린다.
    private readonly Queue<System.Action> aiSchemeUses = new();

    private void RegisterSchemeOperations()
    {
        if (Directory.Exists(Path.Combine(Context.ModDirectory, "reform-bloom")))
        {
            reformCouncilMenu = AddMenu(MenuSurface.CouncilMilitary, "기법", OpenCouncilReforms, templateId: 0, insertAfter: 0);
            RefreshReformCouncilMenu();
        }
        schemeListMenu = AddMenu(MenuSurface.CouncilPlot, "비책", OpenSchemeList, templateId: 0, insertAfter: 0);
        RegisterConstruction();
        RefreshSchemeListMenu();
        World.MonthChanged += OnSchemeMonth;
        World.PlayerReady += AskPendingCounter;
        RegisterSchemeBattle();
        RegisterWounded();
    }

    private void UnregisterSchemeOperations()
    {
        World.MonthChanged -= OnSchemeMonth;
        World.PlayerReady -= AskPendingCounter;
        UnregisterSchemeBattle();
        UnregisterWounded();
        pendingCounters.Clear();
        aiSchemeUses.Clear();
        counterAsking = false;
    }

    private SchemeOpsState LoadSchemeOps() => World.SaveData.Get<SchemeOpsState>(SchemeOpsKey) ?? SchemeOpsState.Empty;

    // 월이 바뀔 때 받은 달을 저장해 둔다. 저장을 불러온 첫 달(새 게임 첫 달 포함)에는 아직 받은 달이 없어
    // 게임 날짜를 읽는다. 이때 0 을 쓰면 그달에 건 기간 비책의 만료가 0 에서 세어져 다음 달에 바로 지워진다.
    private int SchemeMonth() => World.SaveData.Get<int?>(SchemeMonthKey) ??
        (World.Date is { } date ? SchemeOperations.MonthIndex(date.Year, date.Month) : 0);

    private int reformCouncilMenu;

    // 평정 설명띠에 뜨는 글(마우스를 올리거나 패드로 골랐을 때).
    private void RefreshReformCouncilMenu()
    {
        if (reformCouncilMenu != 0)
            SetMenuDisabled(reformCouncilMenu, false, "기법 개방서로 세력의 기법을 엽니다.\n연 기법은 세력의 모든 도시와 부대에 효과를 냅니다.");
    }

    // 비책은 한 달에 한 번이다. 이번 달에 이미 썼으면 「비책」 칸을 꺼 둔다(다음 달에 다시 켜진다).
    // 글은 평정 설명띠에 뜬다(마우스를 올리거나 패드로 골랐을 때).
    private void RefreshSchemeListMenu()
    {
        bool used = PlayerForce() is { } force &&
            LoadSchemeOps().LastUse.TryGetValue(force.ToString(), out int month) && month == SchemeMonth();
        SetMenuDisabled(schemeListMenu, used, used
            ? "이번 달에는 이미 비책을 썼습니다.\n비책은 한 달에 한 번, 다음 달에 다시 쓸 수 있습니다."
            : "공방에서 준비한 비책과 공작을 씁니다.\n비책은 세력마다 한 달에 한 번 쓸 수 있습니다.");
    }

    // 작업 진행(AdvanceSchemeWork)이 먼저 등록돼 있으므로, 여기서는 그 뒤에 AI 판단을 한다.
    private void OnSchemeMonth(MonthChangedInfo month)
    {
        // 받은 달이 아직 없으면(불러온 첫 달) 막 끝난 달을 적어 둔다. 날짜는 이미 새 달이라 읽으면 한 달 밀린다.
        if (World.SaveData.Get<int?>(SchemeMonthKey) is null)
            World.SaveData.Set<int?>(SchemeMonthKey, SchemeOperations.MonthIndex(month.Previous.Year, month.Previous.Month));
        // 달이 바뀔 때의 회복은 막 끝난 달의 몫이다. 그 달에 걸려 있던 효과로 셈하도록 달을 넘기기 전에 한다.
        RecoverWounded();
        int index = SchemeOperations.MonthIndex(month.Current.Year, month.Current.Month);
        // 분기 정산도 막 끝난 달까지의 몫이고 이 처리 뒤에 돈다. 끝난 효과를 지우기 전의 것을 남겨 둔다.
        settlingEffects = SchemeEffects.ForSettlement(activeEffects, index, settling: true);
        World.SaveData.Set<int?>(SchemeMonthKey, index);
        RefreshSchemeEffects();
        RunSchemeAi(index);
        RefreshSchemeListMenu();
    }

    private byte? CityForce(ushort city) =>
        World.TryGetCity(city)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId;

    private CityAffiliation CityAffiliationOf(ushort city) =>
        World.GetCity(city).GetComponent<CityAffiliationComponent>()!.Read();

    private List<ushort> CitiesOf(byte force) =>
        Enumerable.Range(1, 255).Select(id => (ushort)id).Where(id => CityForce(id) == force).ToList();

    private byte? PlayerForce() =>
        World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId;

    // 비책을 발동한 도시와 지도로 바로 이어진 대상 세력 도시들. 그 너머 도시로는 넓히지 않는다.
    private List<ushort> RegionOf(ushort launchCity, byte force) =>
        [.. World.City(launchCity).AdjacentCityIds.Where(id => CityForce(id) == force).Distinct().Order()];

    // 세력별·도시별 현역 장수(군주 제외), 번호 순. 장수 전체를 한 번만 돈다.
    private Dictionary<byte, Dictionary<ushort, List<ushort>>> OfficersByForce()
    {
        var map = new Dictionary<byte, Dictionary<ushort, List<ushort>>>();
        for (ushort id = 1; id <= 5200; ++id)
        {
            if (World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is not
                { ForceId: { } force, CityId: { } city, RoleId: not 0 } affiliation || affiliation.LordId == id)
                continue;
            if (!map.TryGetValue(force, out var cities))
                map[force] = cities = [];
            if (!cities.TryGetValue(city, out var list))
                cities[city] = list = [];
            list.Add(id);
        }
        return map;
    }

    private List<RegionCity> AlienationRegion(ushort launchCity, byte targetForce,
        IReadOnlyDictionary<ushort, List<ushort>> officers) =>
        RegionOf(launchCity, targetForce).Select(city =>
        {
            int defender = CityAffiliationOf(city).GovernorId is { } id
                ? World.Officer(id).Intelligence
                : SchemeOperations.DefaultDefenderIntelligence;
            return new RegionCity(city, officers.GetValueOrDefault(city) ?? [], defender);
        }).ToList();

    // 발동 도시마다, 그 도시와 지도로 이어진 적 세력별로 이간을 쓸 수 있는지 검사한다.
    private List<AlienationCandidate> AlienationCandidates(WorkContext context, IEnumerable<ushort> launchCities,
        Dictionary<byte, Dictionary<ushort, List<ushort>>> officers)
    {
        var schemes = LoadSchemes();
        var ops = LoadSchemeOps();
        int month = SchemeMonth();
        return launchCities.Order().SelectMany(launchCity => World.City(launchCity).AdjacentCityIds
            .Select(CityForce).OfType<byte>().Where(force => force != context.Force).Distinct().Order()
            .Select(force =>
            {
                var region = AlienationRegion(launchCity, force, officers.GetValueOrDefault(force) ?? []);
                return new AlienationCandidate(launchCity, force, region, SchemeOperations.CheckAlienation(schemes, ops,
                    context.Force, MayCommand(context), CommandPoints(context), force, region, month),
                    Hostility: HostilityToward(launchCity, context.Force, force));
            })).ToList();
    }

    // 우호도 표에서 읽히는 칸은 세력 번호 1~51 뿐이다. 새로 세운 세력(101부터)이 상대면 같은 값을 상대 쪽 표에서
    // 읽는다(우호도는 두 세력 표에 같이 적힌다). 둘 다 그 밖이면 중간으로 본다.
    private int HostilityToward(ushort launchCity, byte own, byte target)
    {
        const byte lastTabledForce = 51;
        if (target <= lastTabledForce)
            return 100 - World.City(launchCity).ForceFriendship(target);
        return own <= lastTabledForce && CitiesOf(target).FirstOrDefault() is > 0 and var theirs
            ? 100 - World.City(theirs).ForceFriendship(own)
            : 50;
    }

    // 그 도시들과 길로 이어진 다른 세력들.
    private List<byte> NeighbourForces(byte own, IEnumerable<ushort> cities) =>
        cities.SelectMany(city => World.City(city).AdjacentCityIds).Select(CityForce).OfType<byte>()
            .Where(force => force != own).Distinct().Order().ToList();

    private string CityName(ushort city) =>
        World.TryGetCity(city)?.GetComponent<CityComponent>()?.Name ?? $"도시 {city}";

    private string OfficerName(ushort officer) =>
        World.TryGetOfficer(officer)?.GetComponent<OfficerComponent>()?.Name ?? $"{officer}";

    // 12PK 비책 일람처럼 연구한 비책을 줄마다 보여 준다. 방책은 쓰는 메뉴가 아니라 당할 때 대응하는 것이라 싣지 않는다.
    private void OpenSchemeList()
    {
        if (SchemeContext() is not { } context)
        {
            if (World.Protagonist?.GetComponent<OfficerComponent>() is { } officer)
                EventEffects.Say(World, officer.Id, "세력에 속한 도시에서만 비책을 쓸 수 있습니다.");
            return;
        }

        // 준비해 둔(재고가 있는) 비책만 올린다. 줄 번호 = entries 의 차례.
        var schemes = LoadSchemes();
        const string alienationSummary = "인접한 적 도시권 장수들의 충성을 낮춘다";
        // 표의 칸: 재고, 기간, 설명. 탭으로 나눈다(카드 일람의 열).
        string Line(string id, int months, string summary) =>
            $"{SchemeWorkshop.StockOf(schemes, context.Force, id)}\t" +
            $"{(months > 0 ? $"{months}개월" : "즉시")}\t{summary.Replace('\n', ' ')}";
        // 이웃한 적에게 거는 비책은 걸 상대가 이웃에 있을 때만 올린다. 걸 데가 없는 비책은 목록에 나오지 않는다.
        bool cityHasEnemy = NeighbourForces(context.Force, [context.City]).Count > 0;
        bool forceHasEnemy = cityHasEnemy || NeighbourForces(context.Force, CitiesOf(context.Force)).Count > 0;
        bool Reachable(TimedScheme scheme) => scheme.Target switch
        {
            TimedTarget.Self => true,
            TimedTarget.EnemyForce => forceHasEnemy,
            _ => cityHasEnemy,
        };
        var entries = new List<(string Name, string Text, SchemeCard Card, System.Action Use)>();
        if (cityHasEnemy && SchemeWorkshop.StockOf(schemes, context.Force, SchemeOperations.Alienation) >= 1)
            entries.Add(("이간지책", Line(SchemeOperations.Alienation, 0, alienationSummary),
                new SchemeCard(SchemeOperations.Alienation),
                () => ChooseAlienationTarget(context)));
        foreach (var scheme in SchemeEffects.All)
            if (Reachable(scheme) && SchemeWorkshop.StockOf(schemes, context.Force, scheme.Id) >= 1)
                entries.Add((scheme.Name, Line(scheme.Id, scheme.Months, scheme.Summary),
                    new SchemeCard(scheme.Title),
                    () => ChooseTimedTarget(context, scheme)));
        if (entries.Count == 0)
        {
            RefuseFromMenu("지금 쓸 수 있는 비책이 없습니다. 공방에서 준비해 두었는지, 걸 상대가 이웃에 있는지 살펴야 합니다.");
            return;
        }

        schemeScene?.Dispose();
        CloseSchemeCards();
        schemeScene = new UiScene();
        var list = schemeScene.Create("SchemeList");
        var deck = entries.Select(entry => entry.Card).ToArray();
        // 줄을 누르면 고르기만 한다(카드가 그 비책으로 바뀐다). 고른 줄을 다시 누르거나 결정을 누르면 넘어간다.
        int chosen = -1;
        list.Hovered = index =>
        {
            if (index >= 0 && index < entries.Count)
                ShowSchemeCard(deck, index, ShownOrder(list));
        };
        list.Selected = index =>
        {
            if (index < 0 || index >= entries.Count)
                return;
            if (index != chosen)
            {
                chosen = index;
                ShowSchemeCard(deck, index, ShownOrder(list));
                return;
            }
            HideSchemeCards();
            entries[index].Use();
        };
        list.Resumed = () =>
        {
            if (chosen >= 0)
                ShowSchemeCard(deck, chosen, ShownOrder(list));
        };
        // 결정을 누르면 고른 비책으로 넘어간다(고른 줄을 다시 누른 것과 같다).
        list.Closing = (accepted, _) =>
        {
            closeSchemeList = null;
            ShowSchemeCaption(false);
            CloseSchemeCards();
            schemeScene?.Dispose();
            schemeScene = null;
            if (accepted && chosen >= 0 && chosen < entries.Count)
                entries[chosen].Use();
        };
        closeSchemeList = () => list.Close(false);
        ShowSchemeCaption(true, raise: true);
        list.Show(DialogKind.List, "비책 발동",
            entries.Select((entry, index) => new UiRow(index, entry.Name, entry.Text)).ToArray(), false,
            caption: "쓸 비책을 고르고 결정을 눌러 주십시오", cardColumns: true);
    }

    // 주인공이 있는 도시가 발동 도시다. 그 도시와 이어진 적 세력마다 권역을 후보로 보여 준다.
    private void ChooseAlienationTarget(WorkContext context)
    {
        var choices = AlienationCandidates(context, [context.City], OfficersByForce());
        if (choices.Count == 0)
        {
            RefuseFromMenu("이웃한 적 도시가 없습니다.");
            return;
        }

        UseOnNeighbour(context, "이간지책", choices.Select(choice => (choice.TargetForce, choice.Reason)).ToList(),
            always: false, (current, target) => UseAlienation(current, current.City, target));
    }

    // 비책 일람에서 고른 비책은 창 안에서 바로 띄우지 않는다. 일람 창을 닫고, 평정 명령 화면이 한가해질 때
    // (PlayerReady: 게임 이벤트처럼 연출이 끝날 때까지 기다려 주는 자리) 실행한다. 창이 떠 있는 채로 띄우면
    // 연출이 창 밑에 깔리고, 연출이 끝날 때 다른 화면이 대신 닫힌다.
    // 떠 있는 비책 일람 창을 닫는다. 일람이 닫혀야 평정 화면이 한가해진다(RunFromMenu 가 기다리는 때).
    private System.Action? closeSchemeList;

    // 화면 왼쪽 위 제목을 비책 그림으로 바꾼다(끄면 게임 것으로 돌아간다). 일람과 대상 지도에서 쓴다.
    // 평정 화면에는 제목이 없으므로 일람에서는 제목 칸을 올려 달라고 한다(raise). 지도는 게임이 올린다.
    private void ShowSchemeCaption(bool shown, bool raise = false)
    {
        string picture = Asset("scheme-caption.g1t");
        World.SetHeaderCaption(shown && textures.Exists(picture) ? textures.Read(picture) : null, raise);
    }

    // 일람에서 고른 비책을 쓸 수 없는 까닭을 말한다. 일람이 닫히는 도중에 띄운 대사는 화면에 나오지 않으므로
    // 다른 발동과 같은 길(RunFromMenu)로 평정 화면이 한가해진 뒤에 띄운다.
    private void RefuseFromMenu(string reason) =>
        RunFromMenu(current =>
        {
            EventEffects.Say(World, current.Officer, reason);
            AskPendingCounter();
        });

    private void RunFromMenu(System.Action<WorkContext> use)
    {
        closeSchemeList = null;
        ShowSchemeCaption(false);
        CloseSchemeCards();
        schemeScene?.Dispose();
        schemeScene = null;
        pendingCounters.Enqueue(() =>
        {
            if (SchemeContext() is { } current)
                use(current);
            else
                AskPendingCounter();
            RefreshSchemeListMenu();
        });
        World.RequestPlayerReady();
    }

    // 플레이어와 AI 가 함께 쓰는 이간 실행. 누가 누구에게 걸었는지에 따라 보여 주는 차례가 다르다.
    //   플레이어가 발동: 바로 판정하고 발동 장수 대사 → 지도 → 전령 결과.
    //   AI 가 플레이어에게: 전령 급보 → 방책 발동 여부 → 적 장수 대사 → 지도 → 전령 결과.
    //   AI 가 다른 AI 에게: 바로 판정하고 적 장수 대사 → 지도 → 전령 결과.
    // AI 의 것은 평정실 차례에 불리므로(UseAiAlienation), 끝나면 줄 선 다음 것을 부른다.
    private void UseAlienation(WorkContext context, ushort launchCity, byte targetForce)
    {
        var region = AlienationRegion(launchCity, targetForce, OfficersByForce().GetValueOrDefault(targetForce) ?? []);
        byte? player = PlayerForce();
        if (SchemeOperations.CheckAlienation(LoadSchemes(), LoadSchemeOps(), context.Force, MayCommand(context),
                CommandPoints(context), targetForce, region, SchemeMonth()) is { } reason)
        {
            if (context.Force == player)
                EventEffects.Say(World, context.Officer, reason);
            else
                AskPendingCounter();
            return;
        }

        // 권역의 첫 도시를 기준 도시로 삼는다. 대응 장수는 그 도시 태수, 없으면 군주.
        ushort baseCity = region[0].City;
        var baseAffiliation = CityAffiliationOf(baseCity);
        ushort? responder = baseAffiliation.GovernorId ?? baseAffiliation.LordId;
        int counterIntelligence = responder is { } r
            ? World.Officer(r).Intelligence
            : SchemeOperations.DefaultDefenderIntelligence;

        if (context.Force == player)
        {
            if (ResolveAlienation(context, baseCity, targetForce, region, counter: true, counterIntelligence) is { } outcome)
            {
                CouncilOrders.Report(CouncilOrder.Scheme);
                PresentOutcome(context, targetForce, region, outcome);
            }
            RequestNextPending();
            return;
        }
        if (targetForce != player)
        {
            FinishIncoming(context, baseCity, targetForce, region, counter: true, counterIntelligence);
            return;
        }
        PresentAlienation(context, baseCity, targetForce, region, counterIntelligence);
    }

    // 전령이 적의 비책 발동을 알린다. 결정권자 플레이어에게는 한 달에 한 번만 방책 발동 여부를 묻고,
    // 묻지 않을 때는 자동으로 대응한다.
    private void PresentAlienation(WorkContext context, ushort baseCity, byte targetForce,
        IReadOnlyList<RegionCity> region, int counterIntelligence)
    {
        if (ShowSchemeReport(context.Force, targetForce))
            EventEffects.Say(World, MessengerOfficer,
                $"큰일입니다! {ForceName(context.Force)}의 {OfficerName(context.Officer)}이(가) " +
            $"{CityName(baseCity)} 일대에 이간지책을 걸어 왔습니다.");

        int month = SchemeMonth();
        var ops = LoadSchemeOps();
        if (SchemeOperations.CanCounter(LoadSchemes(), targetForce) && PlayerDecidesCounter(targetForce, region) &&
            SchemeOperations.MayAsk(ops, targetForce, month))
        {
            World.SaveData.Set(SchemeOpsKey, SchemeOperations.MarkAsked(ops, targetForce, month));
            AskCounter(context, baseCity, targetForce, region, counterIntelligence);
            return;
        }
        FinishIncoming(context, baseCity, targetForce, region, counter: true, counterIntelligence);
    }

    // 창이 하나 닫히면 다음 것을 보여 준다(각 항목이 끝날 때 다시 부름).
    private void AskPendingCounter()
    {
        if (counterAsking)
            return;
        if (pendingCounters.TryDequeue(out var ask))
            ask();
        else if (World.PlayerReadyPlace is PlayerReadyPlace.War or PlayerReadyPlace.CouncilEntry &&
                 aiSchemeUses.TryDequeue(out var use))
            use();
    }

    // 연출이 다 닫힌 뒤 줄 선 다음 것을 부른다. AI 비책만 남았으면 AI 차례에 답할 때만 쓰인다.
    private void RequestNextPending()
    {
        if (pendingCounters.Count > 0 || aiSchemeUses.Count > 0)
            World.RequestPlayerReady();
    }

    // 플레이어가 군주이거나, 이간당한 권역 도시의 태수 또는 그 도시가 속한 군단의 군단장일 때 플레이어가 대응을 정한다.
    private bool PlayerDecidesCounter(byte targetForce, IReadOnlyList<RegionCity> region) =>
        PlayerDecidesCounter(targetForce, region.Select(city => city.City).ToList());

    private bool PlayerDecidesCounter(byte targetForce, IReadOnlyList<ushort> cities)
    {
        if (PlayerForce() != targetForce || World.Protagonist?.GetComponent<OfficerComponent>()?.Id is not { } player)
            return false;
        return CityAffiliationOf(cities[0]).LordId == player ||
               cities.Any(city => CityAffiliationOf(city) is var affiliation &&
                                  (affiliation.GovernorId == player || affiliation.DistrictLeaderId == player));
    }

    // 원본 분기 보고의 「전령」 인물 번호(떠 있는 전령 대사에서 읽음).
    private const ushort MessengerOfficer = 5012;

    // 연출 제목 「이간지책」의 네 겹: 글씨, 흰 글씨, 번짐, 가림 (tools/scheme-title 이 그린다).
    private byte[][]? alienationTitle;

    private byte[][] AlienationTitle() => alienationTitle ??= new[] { "name", "white", "blur", "mask" }
        .Select(layer => textures.Read(Asset($"scheme-title-alienation-{layer}.g1t"))).ToArray();

    // 대응할 수 있는 방책과 막을 확률을 보여 주고 원본 「예 / 아니요」 창으로 발동 여부를 묻는다.
    private void AskCounter(WorkContext context, ushort baseCity, byte targetForce, IReadOnlyList<RegionCity> region,
        int counterIntelligence)
    {
        int chance = SchemeOperations.CounterChance(counterIntelligence, World.Officer(context.Officer).Intelligence);
        int stock = SchemeWorkshop.StockOf(LoadSchemes(), targetForce, SchemeOperations.InternalWatch);
        void Answer(bool counter)
        {
            counterAsking = false;
            FinishIncoming(context, baseCity, targetForce, region, counter, counterIntelligence);
        }
        counterAsking = World.Confirm(
            $"{ForceName(context.Force)}의 이간지책에 대응해 「내부 단속」을 발동하시겠습니까?\n(막을 확률 {chance}%, 재고 {stock}→{stock - 1})", Answer);
        if (!counterAsking)
            Answer(true);
    }

    private void FinishIncoming(WorkContext context, ushort baseCity, byte targetForce,
        IReadOnlyList<RegionCity> region, bool counter, int counterIntelligence)
    {
        if (ResolveAlienation(context, baseCity, targetForce, region, counter, counterIntelligence) is not { } outcome)
        {
            AskPendingCounter();
            return;
        }
        PresentOutcome(context, targetForce, region, outcome);
        // 다음 것은 이 연출이 다 닫힌 뒤에 보여 준다. 바로 이어 부르면 앞 연출의 지도 위에 겹쳐 뜬다.
        RequestNextPending();
    }

    // 연출의 번개와 섬광을 원본 전기 연출(보라)과 구분되게 짙은 파랑으로 칠한 그림
    // (tools/scheme-title/build_effects.py 가 만든다). 파일 이름의 뒷부분이 연출 칸의 자원 이름이다.
    private const string EffectPrefix = "scheme-effect-";
    private bool effectsSet;

    private void SetSchemeEffects()
    {
        if (effectsSet)
            return;
        effectsSet = true;
        string folder = Path.GetDirectoryName(Asset(EffectPrefix + "x.g1t")) ?? "";
        World.SetActivationPictures(textures.Find(folder, EffectPrefix).ToDictionary(
            file => Path.GetFileNameWithoutExtension(file)[EffectPrefix.Length..], textures.Read));
    }

    // 원본 전기 발동 연출(비책 이름과 설명) → 발동한 장수의 대사 → 효과가 미치는 권역 지도 → 전령의 결과 보고.
    private void PresentOutcome(WorkContext context, byte targetForce, IReadOnlyList<RegionCity> region,
        (AlienationResult Result, List<string> Lowered) outcome)
    {
        bool fromMenu = context.Force == PlayerForce();
        if (!ShowSchemeReport(context.Force, targetForce, fromMenu: fromMenu))
            return;
        SetSchemeEffects();
        // 내부 단속에 막히면 폭풍은 연출과 함께 걷히고, 막히지 않으면 지도가 뜰 때까지 이어진다.
        // 플레이어가 건 것은 평정 「계략」 메뉴에서 연 것이라, 연출과 지도 위에 그 메뉴가 겹치지 않게 숨긴다.
        // 뒤의 대사와 지도는 연출이 닫힌 다음에 띄운다. 먼저 띄우면 연출이 끝날 때 그쪽이 대신 닫힌다.
        if (!World.ShowActivation(AlienationTitle(), "이간지책", "이웃한 적 도시 장수들의\n충성을 흔든다",
                lingers: outcome.Result.Counter is not { Countered: true }, closed: After, overCouncilMenu: fromMenu))
            After();
        void After()
        {
            EventEffects.Say(World, context.Officer, "때가 왔다. 지금 이간지책을 시행하라!");
            World.ShowCityMap(region.Select(city => city.City).ToArray(), overCouncilMenu: fromMenu);
            EventEffects.Say(World, MessengerOfficer, OutcomeReport(context, targetForce, outcome.Result, outcome.Lowered));
        }
    }

    // 결정 순간 다시 읽어 확인한다. 쓸 수 없게 됐으면 아무것도 치르지 않고 null 을 돌려준다.
    private (AlienationResult Result, List<string> Lowered)? ResolveAlienation(WorkContext context, ushort baseCity,
        byte targetForce, IReadOnlyList<RegionCity> region, bool counter, int counterIntelligence)
    {
        var schemes = LoadSchemes();
        var ops = LoadSchemeOps();
        int month = SchemeMonth();
        var executor = World.Officer(context.Officer);
        int points = CommandPoints(context);
        if (SchemeOperations.CheckAlienation(schemes, ops, context.Force, MayCommand(context), points,
                targetForce, region, month) is not null)
            return null;

        SpendCommand(context, points);

        int seed = HashCode.Combine(month, context.Force, baseCity, schemes.NextJobId);
        var result = SchemeOperations.ResolveAlienation(schemes, ops, context.Force, executor.Intelligence, targetForce,
            region, month, seed, counter, counterIntelligence);
        SaveSchemes(result.Schemes);
        World.SaveData.Set(SchemeOpsKey, result.Ops);
        NoteSchemeUse(context.Officer, 2); // 바람 판 혼인 비책 편: 건의·직접 사용 1건당 2점
        RefreshSchemeListMenu(); // 지도에서 고른 뒤라 일람을 닫을 때의 새로 고침보다 늦다.

        var penalties = World.SaveData.Get<Dictionary<ushort, int>>(LoyaltyPenaltyKey) ?? [];
        var sources = World.SaveData.Get<Dictionary<ushort, List<LoyaltyLossSource>>>(LoyaltySourcesKey) ?? [];
        var lowered = new List<string>();
        foreach (var attempt in result.Attempts.Where(attempt => attempt.Success))
        {
            int before = penalties.GetValueOrDefault(attempt.Officer);
            int after = Math.Min(100, before + SchemeOperations.LoyaltyLoss);
            if (after > before)
            {
                var losses = SchemeOperations.OutstandingLosses(sources.GetValueOrDefault(attempt.Officer), before);
                losses.Add(new(context.Force, after - before));
                sources[attempt.Officer] = losses;
            }
            penalties[attempt.Officer] = after;
            World.Officer(attempt.Officer).LoyaltyPenalty = penalties[attempt.Officer];
            lowered.Add(OfficerName(attempt.Officer));
        }
        World.SaveData.Set(LoyaltyPenaltyKey, penalties);
        if (lowered.Count > 0)
            World.SaveData.Set(LoyaltySourcesKey, sources);

        System.Diagnostics.Trace.WriteLine($"[풍운] 이간: 세력 {context.Force} → {targetForce} 기준 {baseCity}, " +
            $"대응 {result.Counter?.Countered.ToString() ?? "없음"}, 성공 {lowered.Count}명");
        return (result, lowered);
    }

    private string ForceName(byte force) =>
        CitiesOf(force).Select(city => CityAffiliationOf(city).LordId).OfType<ushort>().FirstOrDefault() is > 0 and var lord
            ? $"{OfficerName(lord)}군"
            : $"세력 {force}";

    // 전령이 읽는 결과. 우리가 건 것, 우리가 당한 것, 남의 세력끼리의 일을 구분해 말한다.
    private string OutcomeReport(WorkContext context, byte targetForce, AlienationResult result, List<string> lowered)
    {
        byte? player = PlayerForce();
        string names = string.Join(", ", lowered);
        string counter = result.Counter is { } outcome
            ? $"(내부 단속 {(outcome.Countered ? "성공" : "실패")}, 막을 확률 {outcome.Chance}%)"
            : "";
        string target = ForceName(targetForce);
        if (context.Force == player)
            return result.Counter is { Countered: true }
                ? $"보고드립니다. {target}이(가) 내부 단속으로 이간지책을 막아 냈습니다{counter}."
                : lowered.Count > 0
                    ? $"보고드립니다. 이간지책이 통했습니다{counter}. {names}의 충성이 {SchemeOperations.LoyaltyLoss} 떨어졌습니다."
                    : $"보고드립니다. 이간지책이 하나도 통하지 않았습니다{counter}.";
        string user = ForceName(context.Force);
        if (targetForce == player)
            return result.Counter is { Countered: true }
                ? $"보고드립니다. 내부 단속으로 {user}의 이간지책을 막아 냈습니다{counter}."
                : lowered.Count > 0
                    ? $"보고드립니다. {user}의 이간지책으로 {names}의 충성이 {SchemeOperations.LoyaltyLoss} 떨어졌습니다{counter}."
                    : $"보고드립니다. {user}의 이간지책은 통하지 않았습니다{counter}.";
        return result.Counter is { Countered: true }
            ? $"보고드립니다. {user}이(가) {target}에 이간지책을 걸었으나 내부 단속에 막혔습니다."
            : lowered.Count > 0
                ? $"보고드립니다. {user}의 이간지책으로 {target} 장수 {lowered.Count}명의 충성이 흔들리고 있습니다."
                : $"보고드립니다. {user}이(가) {target}에 이간지책을 걸었으나 통하지 않았습니다.";
    }

    // AI 세력마다 공방 작업 하나, 쓸 수 있으면 비책 한 번(이간 먼저, 못 쓰면 기간 비책). 같은 달에 두 번 돌지 않는다.
    // 이간은 여기서 정하지 않고 평정실 차례로 미룬다. 달이 바뀐 뒤 전투로 도시 주인이 바뀔 수 있어서,
    // 대상 고르기·판정·적용을 모두 연출 직전의 지도로 한다.
    // 플레이어 세력은 플레이어가 직접 정하므로 건너뛴다.
    private void RunSchemeAi(int month)
    {
        var ops = LoadSchemeOps();
        if (ops.LastUse.TryGetValue(SchemeAiMonthKey, out int done) && done == month)
            return;
        World.SaveData.Set(SchemeOpsKey,
            ops with { LastUse = new Dictionary<string, int>(ops.LastUse) { [SchemeAiMonthKey] = month } });

        aiSchemeUses.Clear();
        byte? player = PlayerForce();
        var forces = Enumerable.Range(1, 255).Select(id => CityForce((ushort)id))
            .OfType<byte>().Where(force => force != player).Distinct().Order().ToList();
        foreach (byte force in forces)
        {
            var cities = CitiesOf(force);
            StartAiWork(force, cities);
            if (!HasSchemeStock(force))
                continue;
            aiSchemeUses.Enqueue(() => UseAiAlienation(force));
            World.RequestPlayerReady();
        }
    }

    // 평정실 차례에, 그 순간의 지도와 형편으로 이간·기간 비책 가운데 하나를 골라 쓴다(UseAiPurposeful).
    // 쓸 것이 없으면 다음 것으로 넘어간다.
    private void UseAiAlienation(byte force)
    {
        if (force != PlayerForce() && UseAiPurposeful(force))
            return;
        AskPendingCounter();
    }

    // 태수가 있는 도시만 공방 작업을 맡긴다. 비용은 플레이어와 같다. 빈 자리(JobsPerForce)가 있는 만큼
    // 한 달에 여러 작업을 시작한다. 재고를 만드는 도시는 준비 연구와 합쳐 MaxProducingCities 까지다.
    private void StartAiWork(byte force, List<ushort> cities)
    {
        var (order, goals) = AiSupplyPlan(force, cities);
        var research = LoadResearch().Projects;
        var learning = research.Where(p => p.Force == force && !p.Prepare && p.Track != ResearchTrack.Technique)
            .Select(p => p.Target).ToHashSet();
        var available = order.Where(scheme => !learning.Contains(scheme.Id)).ToArray();
        var busy = research.SelectMany(p => p.Officers).ToHashSet();
        for (int slot = 0; slot < SchemeWorkshop.JobsPerForce; slot++)
        {
            var contexts = cities.Select(city => (city, governor: CityAffiliationOf(city).GovernorId))
                .Where(pair => pair.governor is { } governor && !busy.Contains(governor))
                .Select(pair =>
                {
                    var city = World.City(pair.city);
                    return new WorkContext(force, pair.city, pair.governor!.Value, true, city.Technology, city.Gold,
                        World.Officer(pair.governor.Value).ActionPoints, SchemeStockBonus(force));
                }).ToList();
            var state = LoadSchemes();
            if (SchemeAi.PlanWork(state, available, contexts, SchemeWorkshop.ProducingCities(state, research, force),
                    scheme => SchemeAi.ReservedWithResearch(state, research, force, scheme),
                    scheme => goals[scheme.Id]) is not { } plan ||
                !PayWork(plan.Scheme, plan.Kind, plan.Context))
                return;
            SaveSchemes(SchemeWorkshop.Start(state, plan.Scheme, plan.Kind, plan.Context));
            System.Diagnostics.Trace.WriteLine(
                $"[풍운] AI 비책 작업 시작: 세력 {force} {plan.Scheme.Id} {plan.Kind} 도시 {plan.Context.City}");
        }
    }
}
