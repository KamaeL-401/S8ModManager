using S8.Scripting;

namespace S8.Titles;

// 난세의 암류: 임무지원 「고급 연구」 탭. 규칙은 SchemeResearch 에 있고, 여기서는 게임 값을 읽어 넘기고
// 카드를 채우고 상태를 저장한다. 카드 0·1·2 가 비책·방책·기법 갈래다.
public sealed partial class TitleMod
{
    private const string ResearchSaveKey = "s8.pungun.research.v1";
    // 실제로 평정에 들어간 마지막 달(연*12+월). hid.dll 의 「매월 평정」을 켜면 달마다 평정이 열리므로,
    // 평정에 묶인 정산(군주의 개방서 사용)은 달력의 분기 첫 달과 함께 이것으로도 판정한다.
    private const string CouncilMonthSaveKey = "s8.pungun.council-month.v1";
    private const byte InventionSkill = 5; // 게임 특기 번호(SkillNames 의 순서)

    private void RegisterSchemeResearch()
    {
        World.WorkResearchRequested += OnWorkResearch;
        World.MonthChanged += AdvanceResearch;
        World.CouncilEntered += RememberCouncilMonth;
        World.SessionStarted += DetachLoadedResearchers;
        World.MonthChanged += RedetachResearchers;
        World.DomesticActivityCompleted += OnResearchExecuted;
        World.SceneEntered += OnResearchScene;
        RegisterTechniques();
    }

    private void UnregisterSchemeResearch()
    {
        World.WorkResearchRequested -= OnWorkResearch;
        World.MonthChanged -= AdvanceResearch;
        World.CouncilEntered -= RememberCouncilMonth;
        World.SessionStarted -= DetachLoadedResearchers;
        World.MonthChanged -= RedetachResearchers;
        World.DomesticActivityCompleted -= OnResearchExecuted;
        World.SceneEntered -= OnResearchScene;
        World.SetWorkResearchCommand(null);
        UnregisterTechniques();
    }

    private static string TrackName(ResearchTrack track) => track switch
    {
        ResearchTrack.Scheme => "비책연구",
        ResearchTrack.Guard => "방책연구",
        ResearchTrack.SchemeStock => "비책준비",
        ResearchTrack.GuardStock => "방책준비",
        _ => "기법연구",
    };

    private static string TrackCaption(ResearchTrack track) => track switch
    {
        ResearchTrack.Scheme => "research-scheme-caption.g1t",
        ResearchTrack.Guard => "research-guard-caption.g1t",
        ResearchTrack.SchemeStock => "research-scheme-stock-caption.g1t",
        ResearchTrack.GuardStock => "research-guard-stock-caption.g1t",
        _ => "research-technique-caption.g1t",
    };

    // 태수가 연구 카드의 「선택」으로 여는 장수 목록(게임의 기술 목록)의 제목.
    private static string TrackListCaption(ResearchTrack track) => track.Base() switch
    {
        ResearchTrack.Scheme => "scheme-caption.g1t",
        ResearchTrack.Guard => "guard-caption.g1t",
        _ => "technique-caption.g1t",
    };

    // 공방의 「연구」 명령: 주인공이 이번 분기에 연구를 맡았으면 켜지고, 누르면 게임의 기술 실행 화면이 그 연구로
    // 열린다(실행 창은 기술 수치 대신 점수/목표와 한 번 실행의 점수를 보인다). 맡지 않았으면 흐리다.
    private void UpdateResearchCommand(ResearchState state)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id is not { } self ||
            SchemeResearch.ProjectOf(state, self) is not { } project || ResearcherOf(self) is not { } researcher)
        {
            World.SetWorkResearchCommand(null, button: true);
            return;
        }
        string picture = Asset(TrackCaption(project.Track));
        World.SetWorkResearchCommand(new(TrackName(project.Track),
            textures.Exists(picture) ? textures.Read(picture) : null, project.Points, project.Goal,
            SchemeResearch.Execution(researcher), SchemeResearch.ExecutionRecord(researcher),
            SchemeResearch.LinkBonus(researcher)), button: true);
    }

    private void OnResearchScene(GameScene scene) => UpdateResearchCommand(LoadResearch());

    // 공방 「연구」로 한 번 실행했다(게임에는 기술 실행이다). 「기술」로 한 실행은 연구가 아니다.
    private void OnResearchExecuted(DomesticActivityInfo activity)
    {
        bool ran = researchRan, linked = researchLinked;
        researchRan = researchLinked = false;
        if (!ran || activity.Kind != DomesticActivityKind.Technology ||
            activity.Officer.GetComponent<OfficerComponent>() is not { } officer ||
            ResearcherOf(officer.Id) is not { } researcher)
            return;
        var state = LoadResearch();
        var executed = SchemeResearch.Execute(state, researcher, linked, TechniqueResearchPercent);
        if (ReferenceEquals(executed, state))
            return;
        SaveResearch(executed);
        UpdateResearchCommand(executed);
        if (SchemeResearch.ProjectOf(executed, officer.Id) is { } project)
            ProbeSchemeBattle($"연구 실행: {project.Track} {project.Target} {project.Points}/{project.Goal}");
    }

    // 방금 끝난 실행에서 연계가 터졌다, 그 실행이 「연구」였다(실행 완료 알림이 바로 뒤따른다).
    private bool researchLinked, researchRan;

    private ResearchState LoadResearch() =>
        ResearchTracks.Migrated(World.SaveData.Get<ResearchState>(ResearchSaveKey) ?? ResearchState.Empty);

    private void SaveResearch(ResearchState state)
    {
        World.SaveData.Set(ResearchSaveKey, state);
        RefreshTechniqueBonuses(state);
    }

    private static bool IsGuard(SchemeDefinition scheme) =>
        scheme.Id == SchemeOperations.InternalWatch || scheme.Name.EndsWith("방책");

    // 화면에 적는 이름. 비책은 원작 표기대로 「…지책」이고, 방책은 정의의 이름 그대로다.
    private static string TargetName(SchemeDefinition scheme) =>
        IsGuard(scheme) ? scheme.Name
        : SchemeEffects.All.FirstOrDefault(timed => timed.Id == scheme.Id)?.Name ?? scheme.Name + "지책";

    // 기법은 아직 목록이 없다. 준비 갈래는 그 연구 갈래의 목록이다.
    private static IEnumerable<SchemeDefinition> TrackSchemes(ResearchTrack track) => track.Base() switch
    {
        ResearchTrack.Scheme => Schemes.Where(scheme => !IsGuard(scheme)),
        ResearchTrack.Guard => Schemes.Where(IsGuard),
        _ => [],
    };

    private Researcher? ResearcherOf(ushort id)
    {
        if (World.TryGetOfficer(id) is not { } entity)
            return null;
        bool inventor = entity.GetComponent<OfficerTrainingComponent>()?.GetSkill(InventionSkill) is { } level &&
                        level != TrainingLevel.Unlearned;
        return new(id, World.Officer(id).Intelligence, inventor);
    }

    private int CityCount(byte force)
    {
        int count = 0;
        for (ushort id = 1; id <= World.MaxCityId; ++id)
            if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId == force)
                ++count;
        return count;
    }

    // 플레이어 세력이면 주인공이 있는 도시(재고 만드는 자리 하나를 늘 비워 둔다). 다른 세력이면 null.
    private ushort? ReservedProducingCity(byte force) =>
        World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read() is { ForceId: { } own, CityId: { } city } &&
        own == force ? city : null;

    // 연구 갈래는 아직 모르는 것만, 준비 갈래는 아는 것만 후보다. 재고를 만드는 도시가 이미 꽉 찼고 이 도시가
    // 그 안에 없으면 준비 갈래에는 후보가 없다.
    private ResearchCandidate[] Candidates(ResearchTrack track, SchemeState known, byte force, ushort city,
        ResearchState research)
    {
        bool stock = track.IsStock();
        if (stock && SchemeWorkshop.CheckProducingCity(SchemeWorkshop.ProducingCities(known,
                research.Projects.Where(project => !(project.Force == force && project.City == city && project.Track == track)),
                force), city, ReservedProducingCity(force)) is not null)
            return [];
        return [.. TrackSchemes(track).Where(scheme => SchemeWorkshop.Knows(known, force, scheme.Id) == stock)
            .Select(scheme => new ResearchCandidate(scheme.Id, stock, SchemeWorkshop.ReservedStock(known, force, scheme.Id),
                SchemeStockLimit(force, scheme)))];
    }

    // 목표가 없는 갈래는 SchemeResearch.NextTarget 의 순서로 연구할 비책이나 준비할 비책을 목표로 삼는다. 주인공이
    // 태수이면 임무명령 창의 「목표 선택」으로 바꿀 수 있다(OpenTargetList).
    private ResearchState WithTargets(ResearchState state, WorkContext context)
    {
        var known = LoadSchemes();
        int cities = CityCount(context.Force);
        foreach (var track in Enum.GetValues<ResearchTrack>())
        {
            if (SchemeResearch.Find(state, context.Force, context.City, track) is not null)
                continue;
            if (track == ResearchTrack.Technique)
            {
                int points = state.Techniques.GetValueOrDefault(context.Force)?.Points ?? 0;
                state = state with { Projects = [.. state.Projects, new(context.Force, context.City, track,
                    "기법 개방서", SchemeResearch.BookPoints, points, [])] };
                continue;
            }
            if (SchemeResearch.NextTarget(Candidates(track, known, context.Force, context.City, state)) is not { } next)
                continue;
            var target = Schemes.First(scheme => scheme.Id == next.Scheme);
            state = SchemeResearch.SetTarget(state, context.Force, context.City, track, target.Id,
                (next.Prepare ? target.Prepare : target.Research).Months, cities, next.Prepare,
                PrepareGoalPercent(state, context.Force, next.Prepare));
        }
        return state;
    }

    // 화면을 열 때의 연구. 태수가 목표를 돌려 보다가 원래 목표로 돌아오면 쌓인 점수를 되살린다.
    private IReadOnlyList<ResearchProject> researchOpened = [];

    // 태수가 카드의 「선택」으로 연 장수 목록에서 이 장수에게 연구를 명했다. 맡길 수 없으면 그대로 둔다(그러면
    // 게임 쪽에서 그 장수의 임명이 풀린다).
    private ResearchState AssignResearch(ResearchState state, WorkContext context, ResearchTrack track, ushort officer)
    {
        if (SpyAssigned(officer)) return state;
        // 플레이어 장수는 정원에 세지 않는다(스스로 지원할 때와 같다). 빠뜨리면 플레이어가 든 카드에 한 명밖에 못 넣는다.
        if (SchemeResearch.CheckApply(state, context.Force, context.City, track, officer, context.CityTechnology,
                player: context.Officer) is not { } reason)
            return SchemeResearch.Apply(state, context.Force, context.City, track, officer);
        System.Diagnostics.Trace.WriteLine($"[풍운] 연구 임명 거절: {reason}");
        ProbeSchemeBattle($"연구 임명 거절: {track} {officer} {reason}");
        return state;
    }

    // 태수가 카드의 「목표 선택」을 눌렀다: 그 갈래에서 고를 수 있는 목표를 목록으로 보인다. 비책 일람처럼 고른 줄의
    // 카드가 표 왼쪽에 뜬다(그림이 없는 목표는 카드 없이). 줄을 누르면 고르기만 하고 결정을 눌러야 바뀐다.
    private UiScene? researchScene;

    private void OpenTargetList(WorkContext context, ResearchTrack track)
    {
        var known = LoadSchemes();
        var choices = SchemeResearch.Choices(Candidates(track, known, context.Force, context.City, LoadResearch()));
        if (choices.Count == 0)
            return;
        bool stock = track.IsStock();
        UiRow Row((string Scheme, bool Prepare) choice, int index)
        {
            var scheme = Schemes.First(each => each.Id == choice.Scheme);
            int months = (choice.Prepare ? scheme.Prepare : scheme.Research).Months;
            // 표의 칸은 비책 일람의 것이다. 준비 갈래는 재고(예약 포함/상한)·기간·설명, 연구 갈래는 재고 없이 기간·설명.
            string line = $"{months}개월\t{scheme.Description.Replace('\n', ' ')}";
            return new(index, TargetName(scheme), stock
                ? $"{SchemeWorkshop.ReservedStock(known, context.Force, scheme.Id)}/{SchemeStockLimit(context.Force, scheme)}\t{line}"
                : line);
        }

        researchScene?.Dispose();
        CloseSchemeCards();
        researchScene = new UiScene();
        var list = researchScene.Create("ResearchTargets");
        var deck = choices.Select(choice => new SchemeCard(CardArt(choice.Scheme))).ToArray();
        int chosen = -1;
        list.Hovered = index =>
        {
            if (index >= 0 && index < choices.Count)
                ShowSchemeCard(deck, index, ShownOrder(list));
        };
        list.Selected = index =>
        {
            if (index < 0 || index >= choices.Count)
                return;
            chosen = index;
            ShowSchemeCard(deck, index, ShownOrder(list));
        };
        list.Resumed = () =>
        {
            if (chosen >= 0)
                ShowSchemeCard(deck, chosen, ShownOrder(list));
        };
        list.Closing = (accepted, _) =>
        {
            CloseSchemeCards();
            researchScene?.Dispose();
            researchScene = null;
            if (accepted && chosen >= 0 && chosen < choices.Count)
                SetResearchTarget(track, choices[chosen]);
        };
        list.Show(DialogKind.List, TrackName(track), choices.Select(Row).ToArray(), false,
            caption: stock ? "재고를 만들 목표를 고르고 결정을 눌러 주십시오" : "연구할 목표를 고르고 결정을 눌러 주십시오",
            cardColumns: true, stockColumn: stock);
    }

    // 카드 그림의 이름(scheme-card-<이름>.g1t). 비책은 발동 연출의 이름, 방책은 guard-<막는 비책>이다.
    private static string CardArt(string scheme) => scheme switch
    {
        SchemeOperations.InternalWatch => "guard-watch",
        SchemeEffects.SealGuard => "guard-seal",
        SchemeEffects.PlunderGuard => "guard-plunder",
        SchemeEffects.RabbleGuard => "guard-rabble",
        SchemeEffects.CutoffGuard => "guard-cutoff",
        SchemeEffects.PoisonGuard => "guard-poison",
        _ => SchemeEffects.All.FirstOrDefault(each => each.Id == scheme)?.Title ?? scheme,
    };

    private void SetResearchTarget(ResearchTrack track, (string Scheme, bool Prepare) choice)
    {
        if (SchemeContext() is not { } context)
            return;
        var before = LoadResearch();
        var target = Schemes.First(scheme => scheme.Id == choice.Scheme);
        var state = SchemeResearch.Retarget(before, context.Force, context.City, track, target.Id,
            (choice.Prepare ? target.Prepare : target.Research).Months, CityCount(context.Force), choice.Prepare,
            researchOpened.FirstOrDefault(project =>
                project.Force == context.Force && project.City == context.City && project.Track == track),
            PrepareGoalPercent(before, context.Force, choice.Prepare));
        if (!ReferenceEquals(state, before))
            SaveResearch(state);
        for (int card = 0; card < GameWorld.WorkResearchCards; ++card)
            World.SetWorkResearchCard(card, DescribeResearch(state, context, (ResearchTrack)card));
        UpdateResearchCommand(state);
    }

    private void OnWorkResearch(WorkResearchRequest request)
    {
        if (request.Action >= WorkResearchAction.ConstructionRun)
        {
            OnConstructionRun(request);
            return;
        }
        if (request.Action == WorkResearchAction.Govern)
        {
            PlanGovernedWork(request.Officer);
            return;
        }
        if (request.Action == WorkResearchAction.Linked)
        {
            researchLinked = true;
            return;
        }
        if (request.Action == WorkResearchAction.Ran)
        {
            researchRan = true;
            return;
        }
        if (request.Action is WorkResearchAction.Committed or WorkResearchAction.Evaluating
            or WorkResearchAction.Evaluated or WorkResearchAction.Run or WorkResearchAction.RunEnded)
        {
            OnResearchDuty(request);
            return;
        }
        if (request.Action is WorkResearchAction.ListOpened or WorkResearchAction.ListClosed)
        {
            string picture = Asset(request.Card >= ConstructionDuties.FirstCard
                ? "construction-caption.g1t" : TrackListCaption((ResearchTrack)request.Card));
            World.SetHeaderCaption(request.Action == WorkResearchAction.ListOpened && textures.Exists(picture)
                ? textures.Read(picture) : null);
            return;
        }
        if (SchemeContext() is not { } context)
            return;
        if (IsConstructionCard(request))
        {
            OnConstructionDuty(request, context);
            return;
        }
        if (request.Action == WorkResearchAction.Describe)
            PrepareConstructionDuty();
        if (request.Action == WorkResearchAction.Choose)
        {
            OpenTargetList(context, (ResearchTrack)request.Card);
            return;
        }
        var before = LoadResearch();
        var state = request.Action switch
        {
            WorkResearchAction.Describe => PrepareResearch(before, context),
            WorkResearchAction.Apply => ToggleResearch(before, context, (ResearchTrack)request.Card),
            WorkResearchAction.Assign => AssignResearch(before, context, (ResearchTrack)request.Card, request.Officer),
            WorkResearchAction.Unassign => SchemeResearch.Withdraw(before, request.Officer),
            _ => SchemeResearch.Withdraw(before, context.Officer),
        };
        if (request.Action == WorkResearchAction.Describe)
            researchOpened = state.Projects;
        if (!ReferenceEquals(state, before))
            SaveResearch(state);
        // 연구에 지원했거나 임무에서 빠진 장수는 건설 지원도 거둔다.
        if (request.Action == WorkResearchAction.Apply && SchemeResearch.ProjectOf(state, context.Officer) is not null)
            WithdrawConstruction(context.Officer);
        else if (request.Action == WorkResearchAction.Unassign)
            WithdrawConstruction(request.Officer);
        else if (request.Action == WorkResearchAction.Withdraw)
            WithdrawConstruction(context.Officer);
        for (int card = 0; card < GameWorld.WorkResearchCards; ++card)
            World.SetWorkResearchCard(card, DescribeResearch(state, context, (ResearchTrack)card));
        UpdateResearchCommand(state);
        DescribeConstructionCards(context);
    }

    private void RefreshResearchCards(WorkContext context)
    {
        var state = LoadResearch();
        for (int card = 0; card < GameWorld.WorkResearchCards; ++card)
            World.SetWorkResearchCard(card, DescribeResearch(state, context, (ResearchTrack)card));
        UpdateResearchCommand(state);
    }

    // 화면이 열릴 때: 지난 분기의 지원을 비우고 목표를 채운다. 이번 분기에 아직 아무도 지원하지 않았으면 도시
    // 장수들의 임무를 풍운의 우선순위로 나눈다(TitleWorkPlan: 연구 몫은 갈래마다 고르게).
    private ResearchState PrepareResearch(ResearchState state, WorkContext context)
    {
        if (World.Date is { } date)
            state = SchemeResearch.StartPeriod(state, date.Year * 12 + date.Month);
        state = WithTargets(state, context);
        if (state.Projects.Any(project => project.City == context.City && project.Officers.Length > 0) ||
            HasConstructionDuty(context.City))
            return state;
        return PlanWindowWork(state, context);
    }

    // 「지원」을 다시 누르면 거둔다. 다른 카드에 지원해 둔 것은 옮긴다. 지원할 수 없으면 그대로 둔다(이 화면 위로는
    // 대사가 뜨지 않아, 이유는 카드의 목표 줄에 미리 적어 둔다).
    private ResearchState ToggleResearch(ResearchState state, WorkContext context, ResearchTrack track)
    {
        bool applied = SchemeResearch.Find(state, context.Force, context.City, track)?.Officers
            .Contains(context.Officer) == true;
        var withdrawn = SchemeResearch.Withdraw(state, context.Officer);
        if (applied)
            return withdrawn;
        if (SpyAssigned(context.Officer)) return state;
        if (SchemeResearch.CheckApply(withdrawn, context.Force, context.City, track, context.Officer,
                context.CityTechnology, player: context.Officer) is not { } reason)
            return SchemeResearch.Apply(withdrawn, context.Force, context.City, track, context.Officer);
        System.Diagnostics.Trace.WriteLine($"[풍운] 연구 지원 거절: {reason}");
        return state;
    }

    private WorkResearchCard DescribeResearch(ResearchState state, WorkContext context, ResearchTrack track)
    {
        if (SchemeResearch.Find(state, context.Force, context.City, track) is not { } project)
            return new(NoTargetReason(state, context, track), "", 0, 1, false, []);
        string name = Schemes.FirstOrDefault(scheme => scheme.Id == project.Target) is { } target
            ? TargetName(target) : project.Target;
        if (project.Prepare)
            name += " 준비";
        int forecast = SchemeResearch.PeriodForecast(project,
            project.Officers.Select(ResearcherOf).OfType<Researcher>());
        bool applied = project.Officers.Contains(context.Officer);
        string line = context.CityTechnology < SchemeWorkshop.RequiredTechnology
            ? $"기술 {SchemeWorkshop.RequiredTechnology} 필요"
            : name; // 점수와 목표치는 카드 머리에 나온다
        return new(line, $"{forecast}(+{forecast - project.Points})", project.Points, project.Goal, applied,
            project.Officers);
    }

    // 목표가 없는 까닭(카드의 목표 줄). 준비 갈래: 재고 만들 도시 자리가 없거나, 연구를 마친 것이 없거나, 재고가
    // 모두 찼다. 연구 갈래: 모두 연구했다.
    private string NoTargetReason(ResearchState state, WorkContext context, ResearchTrack track)
    {
        var known = LoadSchemes();
        string kind = track.Base() == ResearchTrack.Guard ? "방책" : "비책";
        if (!track.IsStock())
            return TrackSchemes(track).All(scheme => SchemeWorkshop.Knows(known, context.Force, scheme.Id))
                ? $"모든 {kind} 연구함" : "목표 없음";
        if (Candidates(track, known, context.Force, context.City, state).Length > 0)
            return "재고가 모두 찼음";
        if (!TrackSchemes(track).Any(scheme => SchemeWorkshop.Knows(known, context.Force, scheme.Id)))
            return $"연구를 마친 {kind} 없음";
        return "재고 만들 도시 자리 없음";
    }

    // 장수 기록 +FA 부터 낱말 셋이 분기의 달마다 하나인 임무실적이다(칸 = (월-1)%3). 분기 평가가 그 합을 공적으로 바꾼다.
    // 지난달 칸에 쓴다: 게임은 달이 바뀔 때 새 달의 칸을 제 값으로 덮어쓰고, 분기 평가는 이 뒤에 온다.
    private const int WorkRecordOffset = 0xFA, WorkRecordLimit = 30000;

    private void AddWorkRecord(ushort officer, int month, int amount)
    {
        var slot = World.GetOfficer(officer).GetComponent<OfficerComponent>()!.Memory
            .Offset((uint)(WorkRecordOffset + (month - 1) % 3 * sizeof(short)));
        MemoryAccess.Write(slot, (short)Math.Min(MemoryAccess.Read<short>(slot) + amount, WorkRecordLimit));
    }

    // AI 세력은 임무지원 화면이 없으니 달마다 기법 연구 지원을 짠다. 연구 도시는 기술 2000 이상인 도시 가운데 군주가
    // 있는 도시를 먼저, 그다음 기술이 높은 차례로 세력당 세 곳까지다(SchemeResearch.MaxTechniqueCities).
    private Dictionary<(byte Force, ushort City), List<Researcher>> AiResearchCandidates()
    {
        byte? player = PlayerForce();
        ushort? self = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        var researchers = new Dictionary<(byte Force, ushort City), List<Researcher>>();
        for (ushort id = 1; id <= 5200; ++id)
            if (id != self &&
                World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                    { ForceId: { } force, CityId: { } city } && force != player && !SpyAssigned(id) && ResearcherOf(id) is { } researcher)
            {
                if (!researchers.TryGetValue((force, city), out var list))
                    researchers[(force, city)] = list = [];
                list.Add(researcher);
            }
        // 컴퓨터 태수는 월간 연구 장수를 먼저 확정한다. 분기 임무를 나눌 때 내정에 쓸 장수를 남겨 둔다.
        var busy = LoadConstructionDuty().Duties.SelectMany(duty => duty.Officers).ToHashSet();
        busy.UnionWith(LoadSchemes().Jobs.Select(job => job.Officer));
        foreach (var ((force, city), candidates) in researchers)
        {
            if (CityForce(city) != force || World.City(city).Technology < SchemeWorkshop.RequiredTechnology)
                continue;
            candidates.RemoveAll(each => busy.Contains(each.Officer));
            var needs = CityReserveNeeds(city);
            if (needs.Count == 0)
                continue;
            ushort? governor = CityAffiliationOf(city).GovernorId;
            foreach (var work in needs)
            {
                var best = candidates.Where(each => each.Officer != governor)
                    .Select(each => (Researcher: each, Gain: World.ReadWorkGain(each.Officer, work)))
                    .Where(each => each.Gain > 0).OrderByDescending(each => each.Gain)
                    .ThenBy(each => each.Researcher.Officer).FirstOrDefault();
                if (best.Gain > 0)
                {
                    candidates.Remove(best.Researcher);
                    break;
                }
            }
        }
        return researchers;
    }

    private ResearchState WithAiTechniqueResearch(ResearchState state,
        Dictionary<(byte Force, ushort City), List<Researcher>> researchers)
    {
        byte? player = PlayerForce();
        var cities = new Dictionary<byte, List<(ushort City, long Technology)>>();
        for (ushort id = 1; id <= World.MaxCityId; ++id)
            if (World.TryGetCity(id)?.GetComponent<CityAffiliationComponent>()?.Read().ForceId is { } force &&
                force != player && World.City(id).Technology is var technology &&
                technology >= SchemeWorkshop.RequiredTechnology)
            {
                if (!cities.TryGetValue(force, out var list))
                    cities[force] = list = [];
                list.Add((id, technology));
            }
        var rulers = CurrentRulers();
        var forces = rulers.Keys.Where(force => force != player)
            .Concat(state.Projects.Where(project => project.Track == ResearchTrack.Technique && project.Force != player)
                .Select(project => project.Force))
            .Distinct();
        foreach (byte force in forces)
        {
            var chosen = new List<(ushort City, IReadOnlyList<Researcher> Candidates)>();
            if (cities.TryGetValue(force, out var owned))
            {
                ushort? lordCity = rulers.TryGetValue(force, out ushort lord)
                    ? World.TryGetOfficer(lord)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId
                    : null;
                chosen.AddRange(owned.OrderByDescending(each => each.City == lordCity)
                    .ThenByDescending(each => each.Technology).ThenBy(each => each.City)
                    .Take(SchemeResearch.MaxTechniqueCities)
                    .Select(each => (each.City,
                        (IReadOnlyList<Researcher>)(researchers.GetValueOrDefault((force, each.City)) ?? []))));
            }
            state = SchemeResearch.AutoTechnique(state, force, chosen);
        }
        return state;
    }

    private void RememberCouncilMonth(CouncilEnteredInfo council) =>
        World.SaveData.Set(CouncilMonthSaveKey, council.Date.Year * 12 + council.Date.Month);

    private void AdvanceResearch(MonthChangedInfo month)
    {
        var before = LoadResearch();
        var candidates = AiResearchCandidates();
        var state = WithAiSchemeResearch(WithAiTechniqueResearch(before, candidates), candidates);
        // 끝난 달에 평정이 있었는가: 실제로 들어간 평정이거나, 재야처럼 평정에 들 수 없을 때를 위해 분기 첫 달.
        bool councilMonth = month.Previous.Month % 3 == 1 ||
            World.SaveData.Get<int>(CouncilMonthSaveKey) == month.Previous.Year * 12 + month.Previous.Month;
        if (state.Projects.Count == 0 && (!councilMonth || state.Techniques.Count == 0))
        {
            if (!ReferenceEquals(before, state))
                SaveResearch(state);
            return;
        }
        // 주인공은 공방에서 직접 실행해 점수를 올리므로 달마다 저절로 쌓이지 않는다.
        ushort? self = World.Protagonist?.GetComponent<OfficerComponent>()?.Id;
        var result = SchemeResearch.Advance(state, id => id == self ? null : ResearcherOf(id), TechniqueResearchPercent,
            ResearchFacilityPercent);
        foreach (ushort id in state.Projects.SelectMany(project => project.Officers).Where(id => id != self))
            if (ResearcherOf(id) is { } researcher)
                AddWorkRecord(id, month.Previous.Month, SchemeResearch.MonthlyRecord(researcher));
        var advanced = result.State;
        if (councilMonth && state.Techniques.Values.Any(stock => stock.Books > 0)
            && File.Exists(Path.Combine(Context.ModDirectory, "reform-bloom", "nodes.json")))
        {
            // 군주는 평정 때 남겨 둔 책을 쓴다. 월말 정산으로 새로 발급한 책은 다음 평정에 건의할 수 있다.
            var player = World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read();
            foreach (var (force, stock) in state.Techniques)
            {
                if (stock.Books == 0 || (player?.ForceId == force && self.HasValue && player.Value.LordId == self))
                    continue;
                // 계통 세력은 대표 기법 자리가 고유 기법으로 바뀐 나무를 본다. 고유 기법과 그 선행 길을 먼저 열고,
                // 그 밖에는 세력의 형편(전쟁·위협·금·군량·치안)에 맞는 기법을 고른다(TechniqueAi).
                // 고르면 나무가 바뀌므로 책마다 다시 본다.
                var cities = CitiesOf(force);
                var outlook = OutlookOf(force, cities);
                int averageOrder = cities.Count == 0 ? 100 : (int)cities.Average(city => World.City(city).PublicOrder);
                for (int book = 0; book < stock.Books; book++)
                {
                    var current = advanced.Techniques.GetValueOrDefault(force) ?? stock;
                    var opened = (current.Opened ?? []).ToHashSet();
                    var nodes = ReformNodesFor(current);
                    string? unique = techniqueBalance.UniquesFor(current).Select(entry => entry.Key)
                        .FirstOrDefault(key => nodes.Any(node => node.Key == key));
                    string? key = TechniqueAi.Choose([.. nodes.Select(node => new TechniqueAi.Node(node.Key, node.Requires))],
                        opened, unique, each => TechniqueAi.Score(techniqueBalance.Techniques.GetValueOrDefault(each),
                            outlook, averageOrder));
                    var choice = nodes.FirstOrDefault(node => node.Key == key);
                    if (choice is null)
                        break;
                    advanced = SchemeResearch.UnlockTechnique(advanced, force, choice.Key, choice.Requires,
                        techniqueBalance.Techniques.GetValueOrDefault(choice.Key)?.Lineage, techniqueBalance.RivalsOf(choice.Key));
                    ProbeSchemeBattle($"군주 기법 개방: 세력 {force} {choice.Name} (고유 {unique ?? "없음"} " +
                        $"위협 {outlook.Threatened} 금부족 {outlook.GoldShort} 군량부족 {outlook.GrainShort} 치안 {averageOrder})");
                }
            }
        }
        SaveResearch(advanced);
        foreach (var project in result.State.Projects.Concat(result.Completed))
            ProbeSchemeBattle($"연구: 세력 {project.Force} 도시 {project.City} {project.Track} {project.Target} {project.Points}/{project.Goal} " +
                              $"지원 {string.Join(",", project.Officers)}");
        if (result.Completed.Count == 0)
            return;
        var schemes = LoadSchemes();
        foreach (var project in result.Completed)
        {
            schemes = project.Prepare
                ? SchemeWorkshop.AddStock(schemes, project.Force, project.Target,
                    Schemes.FirstOrDefault(scheme => scheme.Id == project.Target) is { } prepared
                        ? SchemeStockLimit(project.Force, prepared) : 0)
                : SchemeWorkshop.Learn(schemes, project.Force, project.Target);
            System.Diagnostics.Trace.WriteLine(
                $"[풍운] {(project.Prepare ? "준비" : "연구")} 완료: 세력 {project.Force} {project.Target}");
            ProbeSchemeBattle($"{(project.Prepare ? "준비" : "연구")} 완료: {project.Target} 재고 " +
                              $"{SchemeWorkshop.StockOf(schemes, project.Force, project.Target)}");
        }
        SaveSchemes(schemes);
    }
}
