using System.IO.Compression;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Text.Json;
using S8.Scripting;
using static S8.Titles.TitleLineages;

namespace S8.Titles;

public sealed partial class TitleMod : ScriptMod
{
    public sealed record OfficerTitle(int Points, string? Title, string[]? Unlocked = null, string? UniqueTitle = null,
        string[]? CompletedStories = null)
    {
        // 사용자 연의전 완료와 같은 저장 연산에 확정한 선택지만 남긴다. 1=A, 2=B.
        [System.Text.Json.Serialization.JsonIgnore(Condition =
            System.Text.Json.Serialization.JsonIgnoreCondition.WhenWritingNull)]
        public Dictionary<string, byte>? StoryChoices { get; init; }

        // 위명을 처음 얻으며 실제로 깎은 명성의 누계(바람 판 혼인 위명 편 조건). 이 칸이 생기기 전 저장은 0 부터 센다.
        public int SpentPoints { get; init; }
        public ushort PrivateSoldiers { get; init; }
        public byte PrivateTraining { get; init; }
        public ushort PrivateSoldiersAssigned { get; init; }
        public PrivateTroopDeployment? DeployedPrivateTroops { get; init; }
        // 마지막으로 사병을 얻은 달(연*12+월)과 방식. 같은 달에 개인 모집과 징병 배분을 함께 받지 못하게 한다(기획서 7.2).
        public int PrivateMonth { get; init; }
        public PrivateSource PrivateSource { get; init; }

        internal bool HasAcquired(string title) => Title == title || Unlocked?.Contains(title) == true;
    }

    // Skills 는 특기 번호(1..24)로 색인하는 레벨 배열이다. 0번 칸은 쓰지 않는다.
    private readonly record struct Eligibility(bool InService, int MartialFame, int CivilFame, int Infamy, long Gold,
        byte[]? Skills = null, int Jewels = 0, int DuelWins = 0, byte[]? OpenedJewels = null)
    {
        internal int SkillTotal => Skills?.Sum(level => level) ?? 0;
    }

    private const string SaveKey = "s8.titles.officers.v1";
    private const int LineagePageStart = 10;
    private const int FramesPerLineage = 20;
    private const int WheelFrameMilliseconds = 17;
    private const int RimRotationMilliseconds = 18_000;
    private const double LayoutScale = 0.94;
    private const int EffectRowCount = 6;
    private const int CeremonyFrameCount = 144;
    private const int CeremonyPortraitFrame = 98;
    private const int CeremonyTitleFrame = 109;
    private const int CeremonyFrameMilliseconds = 33;
    private const int CeremonyBackgroundHoldMilliseconds = 550;
    // 통솔·무력·지력·정치 중 하나가 이 값 이상이면 유명 장수로 본다.
    private const int FamousStat = 90;
    // 몰년에서 이만큼 앞선 해부터 전성기를 지난 것으로 본다.
    private const int PastPrimeYears = 5;
    // 장수 기록 안의 몰년(16비트) 위치.
    private const int DeathYearOffset = 0x36;
    // 번호가 이 값 이상인 고대·추가 장수는 몰년이 지어낸 값이라, 시나리오 시작에서 몇 해 뒤를 기준으로 삼는다.
    private const ushort LateOfficerFirstId = 2001;
    private const int LateOfficerPrimeYears = 3;
    private const string StartYearKey = "s8.titles.startYear.v1";

    private enum Page { Candidates, ConfirmTitle, Wheel, Ceremony }
    private enum Action { Candidates, Close, Confirm, Cancel, PreviousLineage, NextLineage, EnterLineage,
        AdvanceCeremony, CandidateFirst }

    private GameCanvas? canvas;
    private TitleBalance balance = null!;
    private Dictionary<string, TitleCondition> conditions = null!;
    private ushort[] jewelBits = [];

    private Dictionary<ushort, (ushort Raw, string Name)> jewelDefinitions = [];
    private Dictionary<string, JewelBoost> jewelEffects = [];
    private ushort officer;
    private Page page;
    private Title? selected;
    private int lineageIndex;
    private int wheelNode, wheelTitleNode, wheelPointsNode;
    private int wheelAcquiredNode, wheelEquippedNode;
    private WheelHighlights wheelHighlights = null!;
    private bool wheelProjection;
    private Dictionary<string, string[]> referenceEffects = null!;
    private Dictionary<string, byte> referenceEffectHighlights = null!;
    private Dictionary<string, OriginalBattleInfo> referenceBattle = null!;
    private Dictionary<string, string[]> referenceDescriptions = null!;
    private int wheelDescriptionFirst, wheelDescriptionSecond;
    private int wheelOrdersPanel, wheelOrderLabel, wheelTacticsLabel, wheelOrder;
    private int wheelBodyImage, wheelOrdersImage;
    private int wheelEffectRow, wheelEffectRowBright;
    private readonly int[] wheelTactics = new int[3];
    private const int BattleBadgeAction = 100;
    private readonly string?[] wheelBattleNames = new string?[4];
    private readonly Dictionary<string, int> wheelBattleImages = new(StringComparer.Ordinal);
    private Dictionary<string, string> battleDescriptions = null!;
    private int battleTooltip, battleTooltipTitle, battleTooltipBody;

    private readonly (int Plate, int Text, int Star)[] wheelEffectRows = new (int, int, int)[EffectRowCount];
    private int wheelSummaryImage;
    private readonly int[] wheelSummaryNodes = new int[All.Length];
    private readonly int[] wheelSummaryImages = new int[All.Length];
    private readonly int[] wheelImages = new int[All.Length * FramesPerLineage];
    private int confirmationText, confirmationCost;
    private int closeButton;
    private TitleMusic? music;
    private IDisposable? ceremonySound;
    private int ceremonyAssembly, ceremonyModel, ceremonyMarker, ceremonyRim, ceremonyCenter, ceremonyBoard;
    private int ceremonyPortrait, ceremonyFlash, ceremonyTitle, ceremonyPanel, ceremonyMessage, ceremonyDetail,
        ceremonyNext;
    private int ceremonyClosingLine, ceremonyCaption;
    private int[]? ceremonyCaptionImages;
    private readonly int[] ceremonyNameParts = new int[3];
    private readonly int[] ceremonyGlyphs = new int[8];
    private int ceremonyGlyphCount;
    private int[]? ceremonyFrames;
    private int[] ceremonyBoardExit = [];
    private int[] ceremonyPortraitExit = [];
    private readonly int[][] ceremonyGlyphExit = new int[8][];
    private byte[] ceremonyPortraitImage = [];
    private int ceremonyPortraitTexture;
    private readonly int[] ceremonyFlashFrames = new int[CeremonyFrameCount];
    private int ceremonyPhase;

    private (string Heading, string Detail)[] ceremonyMessages = [];
    private int ceremonyStep;
    private readonly bool[][] acquiredEffectBound = All.Select(lineage => new bool[lineage.Titles.Length]).ToArray();
    private readonly int[][] acquiredEffectPanels = All.Select(lineage => new int[lineage.Titles.Length]).ToArray();
    private readonly int[][] candidateCosts = All.Select(lineage => new int[lineage.Titles.Length]).ToArray();
    private readonly Dictionary<int, int> costImages = new();
    private readonly int[][] lineageLinks =
        All.Select(lineage => new int[lineage.Titles.Length]).ToArray();
    private int hiddenLink;
    private readonly int[] lineagePointsNodes = new int[All.Length];
    private readonly int[][] candidateOrbs = All.Select(lineage => new int[lineage.Titles.Length]).ToArray();
    private readonly int[] orbProgress = new int[17];
    private readonly int[] orbActive = new int[8];
    private int orbReady, orbOwned;
    private static readonly int[] HoverTextOffsets = [12, 43, 67, 103];
    private readonly int[] hoverNodes = new int[HoverTextOffsets.Length + 1];
    private const int HoverWidth = 280;
    // 조건 칸은 소속·선행 위명·표의 조건 최대 8개·명성 점수까지 들어가도록 잡는다.
    private const int HoverConditionSlots = 11;
    private const int HoverHeight = HoverConditionTop + HoverConditionSlots * HoverConditionStep + 8;
    private const int HoverInset = 17;
    private const int HoverBarWidth = HoverWidth - 2 * HoverInset;
    private const int HoverConditionTop = 145;
    private const int HoverConditionStep = 64;
    private const int HoverConditionStatusOffset = 108;
    private const int HoverBadgeWidth = 42;

    private readonly (int Header, int Status, int Caption, int Track, int Fill, int Badge)[] hoverConditions =
        new (int, int, int, int, int, int)[HoverConditionSlots];
    private int conditionMet, conditionUnmet;

#if PUNGUN_NEXT_ESTATE
    public override bool CanReload => canvas is null && estateCanvas is null;
#else
    public override bool CanReload => canvas is null;
#endif

    private TitleTextures textures = null!;

    // 판 시작 처리기들은 첫 판에서만 450ms 쯤 걸리고 두 번째 판부터는 16ms 였다(2026-11-30 측정): 거의 처음
    // 컴파일하는 값이다. 게임은 모드를 올린 뒤에도 로고 영상까지 20초쯤 제 준비를 하므로, 그동안 뒤쪽에서
    // 이 모드와 공용 SDK 의 메서드를 미리 컴파일해 둔다. 제네릭·추상 메서드는 따로 컴파일할 수 없어 건너뛴다.
    // World.SaveData.Get/Set 으로 다루는 형식. 새 저장 형식을 더하면 여기에도 넣는다(빠져도 처음 읽을 때 느릴 뿐이다).
    private static readonly Type[] SavedTypes =
    [
        typeof(BattleGroupState), typeof(ConstructionDutyState), typeof(Dictionary<ushort, ConstructionSlot[]>),
        typeof(Dictionary<ushort, int>), typeof(Dictionary<ushort, OfficerTitle>), typeof(int), typeof(int?),
        typeof(List<ushort>), typeof(ResearchState), typeof(SchemeEffectsState), typeof(SchemeOpsState),
        typeof(SchemeState), typeof(WoundedState), typeof(CampaignState),
    ];

    private static void PrecompileCode() => Task.Run(() =>
    {
        const BindingFlags all = BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance |
                                 BindingFlags.Static | BindingFlags.DeclaredOnly;
        foreach (var assembly in new[] { typeof(TitleMod).Assembly, typeof(GameWorld).Assembly })
            foreach (var type in assembly.GetTypes())
            {
                if (type.ContainsGenericParameters)
                    continue;
                foreach (var method in type.GetMethods(all).Cast<MethodBase>().Concat(type.GetConstructors(all)))
                {
                    if (method.IsAbstract || method.ContainsGenericParameters ||
                        method.MethodImplementationFlags.HasFlag(MethodImplAttributes.InternalCall))
                        continue;
                    try
                    {
                        RuntimeHelpers.PrepareMethod(method.MethodHandle);
                    }
                    catch (Exception error) when (error is ArgumentException or NotSupportedException
                        or BadImageFormatException or TypeLoadException)
                    {
                        // 이 메서드만 미리 못 했다. 처음 부를 때 평소처럼 컴파일된다.
                    }
                }
            }

        // 저장 자료는 기본 JSON 설정으로 읽고 쓴다(WorldSaveData). 형식마다 처음 한 번 만드는 메타데이터를 미리 채운다.
        foreach (var saved in SavedTypes)
            JsonSerializerOptions.Default.GetTypeInfo(saved);
    });

    protected override void OnLoad()
    {
        PrecompileCode();
        textures = new TitleTextures(Context.ModDirectory);

        travelGrade = (File.Exists(GradePath) ? File.ReadAllText(GradePath).Trim() : "") switch
        {
            "0" => 0, "2" => 2, "3" => 3, _ => 1
        };

        PrepareTravelMap();
        LoadUserSettings();
        LoadSettingFiles();
        RegisterSettingsTab();
        LoadIdealOverrides();
        RegisterTitleRequests();
        conditions = TitleCondition.Load(Asset("title-conditions.csv"));

        // 개방 비트맵에는 보주가 아닌 비트도 섞여 있어, 보주 정의의 원본 번호 칸만 센다.
        using (var jewels = JsonDocument.Parse(File.ReadAllBytes(Asset("jewel_definitions.json"))))
            jewelDefinitions = jewels.RootElement.EnumerateArray().ToDictionary(
                item => item.GetProperty("id").GetUInt16(),
                item => (Raw: item.GetProperty("rawId").GetUInt16(),
                    Name: item.GetProperty("name").GetString()!.TrimStart('◆', '◎')));
        jewelBits = jewelDefinitions.Values.Select(jewel => jewel.Raw).ToArray();
        var unknownJewel =
            conditions.FirstOrDefault(entry => entry.Value.RequiredJewels.Any(id => !jewelDefinitions.ContainsKey(id)));
        if (unknownJewel.Key is not null)
            throw new InvalidDataException(
                $"title-conditions.csv: '{unknownJewel.Key}'의 필수보주에 없는 보주 번호가 있습니다.");

        tacticEffects = TacticBoost.Load(Asset("title-tactic-effects.csv"));
        jewelEffects = JewelBoost.Load(Asset("title-jewel-effects.csv"), jewelDefinitions.Keys.ToHashSet());
        referenceEffects = JsonSerializer.Deserialize<Dictionary<string, string[]>>(
            File.ReadAllBytes(Asset("reference-effects.json"))) ??
            throw new InvalidDataException("위명 효과 목록을 읽을 수 없습니다.");
        referenceEffectHighlights = JsonSerializer.Deserialize<Dictionary<string, byte>>(
            File.ReadAllBytes(Asset("reference-effect-highlights.json"))) ??
            throw new InvalidDataException("위명 효과 강조 목록을 읽을 수 없습니다.");
        referenceBattle = JsonSerializer.Deserialize<Dictionary<string, OriginalBattleInfo>>(
            File.ReadAllBytes(Asset("reference-battle.json"))) ??
            throw new InvalidDataException("위명 군령과 전술 목록을 읽을 수 없습니다.");
        referenceDescriptions = JsonSerializer.Deserialize<Dictionary<string, string[]>>(
            File.ReadAllBytes(Asset("reference-descriptions.json"))) ??
            throw new InvalidDataException("위명 설명을 읽을 수 없습니다.");

        foreach (var title in All.SelectMany(lineage => lineage.Titles))
        {
            if (!referenceEffects.TryGetValue(title.Name, out var rows) ||
                rows is null || rows.Length == 0 || rows.Length > wheelEffectRows.Length ||
                rows.Any(row => string.IsNullOrWhiteSpace(row) || row == "*"))
                throw new InvalidDataException($"위명 효과 목록이 올바르지 않습니다. {title.Name}");
            if (!referenceEffectHighlights.TryGetValue(title.Name, out byte highlights) ||
                (highlights >> rows.Length) != 0)
                throw new InvalidDataException($"위명 효과 강조 목록이 올바르지 않습니다. {title.Name}");
            if (!referenceDescriptions.TryGetValue(title.Name, out var lines) ||
                lines is not { Length: 2 } || lines.Any(string.IsNullOrWhiteSpace))
                throw new InvalidDataException($"위명 설명이 올바르지 않습니다. {title.Name}");
            if (!referenceBattle.TryGetValue(title.Name, out var battle) ||
                battle?.Tactics is not { Length: > 0 } tactics || tactics.Length > wheelTactics.Length ||
                tactics.Any(string.IsNullOrWhiteSpace))
                throw new InvalidDataException($"위명 군령과 전술 목록이 올바르지 않습니다. {title.Name}");
        }

        AddMenu(MenuSurface.Shrine, "위명", Open, templateId: 0, insertAfter: 0);
        battleDescriptions = JsonSerializer.Deserialize<Dictionary<string, string>>(
            File.ReadAllBytes(Asset("reference-battle-descriptions.json")))!;
        var battleNames = referenceBattle.Values.SelectMany(info => info.Order is null
            ? info.Tactics : [info.Order, .. info.Tactics]).ToHashSet(StringComparer.Ordinal);
        using var badgeArchive = ZipFile.OpenRead(Asset("lineage-battle-badges.zip"));
        if (!battleNames.SetEquals(battleDescriptions.Keys) || badgeArchive.Entries.Count != battleNames.Count ||
            referenceBattle.Values.Any(info =>
                (info.Order is { } order && badgeArchive.GetEntry($"order/{order}.g1t") is null) ||
                info.Tactics.Any(tactic => badgeArchive.GetEntry($"tactic/{tactic}.g1t") is null)))
            throw new InvalidDataException("군령·전술 배지나 설명이 누락됐습니다.");

        recruitmentMenu =
            AddMenu(MenuSurface.Tavern, "사병 모집", OpenPrivateRecruitment, templateId: 0, insertAfter: 0);
        trainingMenu = AddMenu(MenuSurface.Tavern, "사병 훈련", OpenPrivateTraining, templateId: 0, insertAfter: 0);
        RegisterMatchmaking();
        RegisterDuelPromise();
        RegisterFeastPromise();
        RegisterReadingPromise();
        RegisterSpouseEpilogue();
        RegisterMarketFestival();
        RegisterCampDrill();
        RegisterNightCouncil();
        RegisterNightCall();
        RegisterDawnTavern();
        RegisterExtraCityRefresh();
        RegisterSpouseChronicles();
        RegisterUserChronicles();
        RegisterRumors();
#if PUNGUN_NEXT_ESTATE
        RegisterEstate();
#endif
        RegisterCentralDebater();
        RegisterLedgerAudit();
        RegisterLedgerAppraisal();
        RegisterLedgerMediation();
        RegisterCampaign();
        fundingMenu = AddMenu(MenuSurface.Palace, "도시 자금 지원", OpenPrivateFunding, templateId: 0, insertAfter: 0);
        RefreshTitleMenus(null);
        ForceDetailsTab.Register("비책");
        OfficerDetailsTab.Register("위명");
        OfficerDetailsTab.RegisterBasicRow("극위");
        RegisterFameEdit();
        RegisterSchemeWorkshop();
        RegisterSchemeResearch();
        RegisterSchemeOperations();
        RegisterNightBackgrounds();
        AddMenu(MenuSurface.TitleEdit, "이상위명 편집", OpenIdealEditor);
        World.MonthChanged += RefreshOtherOfficerTitles;
        World.MonthChanged += RequestSpyReport;
        World.CouncilEntered += OnSpyCouncil;
        World.PlayerReady += OnSpyReady;
        World.PlayerReady += RunMatchmaking;
        World.PlayerReady += RunTavernDuel;
        World.PlayerReady += RunTavernFeast;
        World.PlayerReady += RunShrineReading;
        World.PlayerReady += RunSpouseEpilogue;
        World.PlayerReady += RunMarketFestival;
        World.PlayerReady += RunCampDrill;
        World.PlayerReady += RunRumor;
        World.PlayerReady += TopUpFestivalBonus;
        World.MonthChanged += OnFestivalMonth;
        World.PlayerReady += RunPresentFeast;
        World.PresentCompleted += OnPresentCompleted;
        World.PlayerReady += RunSageDebate;
        World.PlayerReady += RunLedgerAudit;
        World.PlayerReady += RunLedgerAppraisal;
        World.PlayerReady += RunLedgerMediation;
        World.MonthChanged += RollSageOnMonth;
        World.MonthChanged += OpenStatLimitsOnMonth;
        World.PlayerReady += RunExchangePromise;
        World.SessionStarted += RefreshExchangePromiseOnSession;
        World.MonthChanged += RefreshExchangePromiseOnMonth;
        World.MonthChanged += PublishDeployablePrivatesOnMonthChange;
        World.MonthChanged += ApplySeasonalDefenseOnMonthChange;
        World.CouncilEntered += ApplySeasonalDefenseOnCouncilEntry;
        World.MonthChanged += ApplyJewelBoostOnMonthChange;
        World.CouncilEntered += ApplyJewelBoostOnCouncilEntry;
        World.DomesticActivityCompleted += AwardSeasonalDomesticActivity;
        World.DomesticActivityCompleted += ApplyTitleDomesticBonus;
        World.SessionStarted += OnTitleSessionStarted;
        World.SessionStarted += ForgetLoadedNightCouncil; // TitleNightCouncil.cs
        World.SessionEnded += OnTitleSessionEnded;
        World.MonthChanged += ReconcileChronicleFameOnMonthChange;
        World.MonthChanged += PickTitleRequestsOnMonthChange;
        World.SessionStarted += PickTitleRequestsOnSessionStart;
        World.BattleStatRequested += ApplyTitleBattleTraits;
        World.BattleStatRequested += ApplyTitleTacticBoost;
        World.TacticAreaRequested += ApplyTitleTacticArea;
        Effects.UnitActionEnded += ApplyActionMorale;
        World.InspectionCostRequested += ApplyTitleInspectionCost;
        World.SchemeRequested += ApplyTitleScheme;
        World.CityIncomeAdjusting += ApplyTitleIncome;
        World.BattleStatRequested += ApplyPrivateTroops;
        World.RecruitmentConfirmed += SharePrivateRecruits;

        if (World.SessionId != 0)
        {
            OnTitleSessionStarted(World.SessionId);
            PickTitleRequests();
        }
    }

    // 배포 폴더의 assets 는 종류별 하위 폴더로 나뉜다(S8.Titles.csproj 의 Link 규칙과 같다).
    private string Asset(string name)
    {
        string folder = Path.GetExtension(name) switch
        {
            ".csv" or ".json" => "data",
            ".mesh" => "models",
            ".zip" when name is "unique-title-art.zip" or "lineage-battle-badges.zip" => "textures",
            ".zip" => "models",
            ".hlsl" or ".cso" => "shaders",
            ".wav" => "sounds",
            _ => "textures"
        };

        return Path.Combine(Context.AssetDirectory, folder, name);
    }

    protected override void OnUnload()
    {
#if PUNGUN_NEXT_ESTATE
        UnregisterEstate();
#endif
        fundingCanvas?.Close();
        startLogoCanvas?.Close();
        reformMusic?.Dispose();
        reformMusic = null;

        reformIcons?.Dispose();
        reformIcons = null;
        constructionMusic?.Dispose();
        constructionMusic = null;
        UnregisterConstructionSites();
        UnregisterBattleGroups();
        UnregisterCampaign();
        UnregisterDawnTavern();
        UnregisterExtraCityRefresh();
        UnregisterSpouseChronicles();
        UnregisterUserChronicles();
        ForceDetailsTab.Unregister();
        OfficerDetailsTab.Unregister();
        OfficerDetailsTab.UnregisterBasicRow();
        TavernRequests.Unregister();
        World.MonthChanged -= RefreshOtherOfficerTitles;
        World.MonthChanged -= RequestSpyReport;
        World.CouncilEntered -= OnSpyCouncil;
        World.PlayerReady -= OnSpyReady;
        World.PlayerReady -= RunMatchmaking;
        World.PlayerReady -= RunTavernDuel;
        World.PlayerReady -= RunTavernFeast;
        World.PlayerReady -= RunShrineReading;
        World.PlayerReady -= RunSpouseEpilogue;
        World.PlayerReady -= RunMarketFestival;
        World.PlayerReady -= RunCampDrill;
        World.PlayerReady -= RunRumor;
        World.PlayerReady -= TopUpFestivalBonus;
        World.MonthChanged -= OnFestivalMonth;
        World.PlayerReady -= RunPresentFeast;
        World.PresentCompleted -= OnPresentCompleted;
        World.PlayerReady -= RunSageDebate;
        World.PlayerReady -= RunLedgerAudit;
        World.PlayerReady -= RunLedgerAppraisal;
        World.PlayerReady -= RunLedgerMediation;
        World.MonthChanged -= RollSageOnMonth;
        World.MonthChanged -= OpenStatLimitsOnMonth;
        World.PlayerReady -= RunExchangePromise;
        World.SessionStarted -= RefreshExchangePromiseOnSession;
        World.MonthChanged -= RefreshExchangePromiseOnMonth;
        World.MonthChanged -= PublishDeployablePrivatesOnMonthChange;
        World.MonthChanged -= ApplySeasonalDefenseOnMonthChange;
        World.CouncilEntered -= ApplySeasonalDefenseOnCouncilEntry;
        World.MonthChanged -= ApplyJewelBoostOnMonthChange;
        World.CouncilEntered -= ApplyJewelBoostOnCouncilEntry;
        RestoreJewelBoost();
        World.DomesticActivityCompleted -= AwardSeasonalDomesticActivity;
        World.DomesticActivityCompleted -= ApplyTitleDomesticBonus;
        World.SessionStarted -= OnTitleSessionStarted;
        World.SessionStarted -= ForgetLoadedNightCouncil;
        World.SessionEnded -= OnTitleSessionEnded;
        World.MonthChanged -= ReconcileChronicleFameOnMonthChange;
        World.MonthChanged -= PickTitleRequestsOnMonthChange;
        UnregisterSchemeWorkshop();
        UnregisterSchemeResearch();
        UnregisterSchemeOperations();
        World.SessionStarted -= PickTitleRequestsOnSessionStart;
        World.BattleStatRequested -= ApplyTitleBattleTraits;
        World.BattleStatRequested -= ApplyTitleTacticBoost;
        World.TacticAreaRequested -= ApplyTitleTacticArea;
        Effects.UnitActionEnded -= ApplyActionMorale;
        World.InspectionCostRequested -= ApplyTitleInspectionCost;
        World.SchemeRequested -= ApplyTitleScheme;
        World.CityIncomeAdjusting -= ApplyTitleIncome;
        World.BattleStatRequested -= ApplyPrivateTroops;
        World.RecruitmentConfirmed -= SharePrivateRecruits;
        titleBattleTraits.Clear();
        Close();
        textures.Dispose();
    }

    private static readonly Dictionary<string, (Lineage Lineage, Title Title)> AutoTitles =
        All.SelectMany(lineage => lineage.Titles.Select(title => (Lineage: lineage, Title: title)))
            .ToDictionary(pair => pair.Title.Name, StringComparer.Ordinal);

    private (JsonElement Source, Dictionary<ushort, OfficerTitle>? Titles) monthlyTitles;

    private Dictionary<ushort, OfficerTitle>? ReadMonthlyTitles()
    {
        var source = World.SaveData.GetElement(SaveKey);
        if (source.ValueKind is JsonValueKind.Undefined or JsonValueKind.Null)
            return null;
        return source.Equals(monthlyTitles.Source) ? monthlyTitles.Titles
            : source.Deserialize<Dictionary<ushort, OfficerTitle>>();
    }

    private void RefreshOtherOfficerTitles(MonthChangedInfo month)
    {
        monthlyTitles = default;
        var protagonist = World.Protagonist?.GetComponent<OfficerComponent>();
        if (protagonist is null)
            return;

        var save = World.SaveData;
        var source = save.GetElement(SaveKey);
        var state = source.ValueKind is JsonValueKind.Undefined or JsonValueKind.Null
            ? new Dictionary<ushort, OfficerTitle>()
            : source.Deserialize<Dictionary<ushort, OfficerTitle>>()!;

        // 시나리오 시작 연도는 이 저장에서 처음 본 연도로 삼아 저장해 둔다.
        int startYear = save.Get<int>(StartYearKey);
        bool firstMonth = startYear == 0;
        if (firstMonth) startYear = month.Previous.Year;
        bool changed = false;
        var stats = new int[5];
        var single = new Lineage[1];

        for (ushort id = 1; id <= 5200; id++)
        {
            if (id == protagonist.Id || World.TryGetOfficer(id) is not { } character)
                continue;

            var affiliation = character.GetComponent<OfficerAffiliationComponent>()!.Read();
            if (affiliation.RoleId == 0 || affiliation.CityId is null)
                continue;

            Lineage lineage;
            var historical = balance.HistoricalTitles.GetValueOrDefault(id);
            string? unique = null;
            Title title;

            if (historical is not null && month.Current.Year >= historical.AfterYear)
            {
                (lineage, title) = AutoTitles[historical.BaseTitle];
                unique = historical.Name;
            }
            else
            {
                // 이상위명이 있으면 정해진 비율의 장수는 그 계통 안에서만 고른다. 재야 장수는 재야 계통일 때만 따른다.
                var ideal = balance.IdealTitles.GetValueOrDefault(id);
                var (idealLineage, idealTitle) = ideal is null ? default : AutoTitles[ideal.BaseTitle];
                bool inService = affiliation.ForceId.HasValue;
                bool followsIdeal = idealLineage is not null && (inService || !idealLineage.RequiresService);
                var abilities = character.GetComponent<OfficerStatsComponent>()!;
                stats[0] = abilities.Get(OfficerStat.Leadership);
                stats[1] = abilities.Get(OfficerStat.Strength);
                stats[2] = abilities.Get(OfficerStat.Intelligence);
                stats[3] = abilities.Get(OfficerStat.Politics);

                int best = Math.Max(Math.Max(stats[0], stats[1]), Math.Max(stats[2], stats[3]));
                // 고유위명이 없는 유명 장수도 전성기를 지나면 4티어 이상위명에 오른다.
                if (followsIdeal && idealTitle!.Rank == 3 && best >= FamousStat &&
                    month.Current.Year >= (id >= LateOfficerFirstId ? startYear + LateOfficerPrimeYears
                        : MemoryAccess.Read<ushort>(
                            character.GetComponent<OfficerComponent>()!.Memory.Offset(
                                DeathYearOffset)) - PastPrimeYears))
                {
                    lineage = idealLineage!;
                    title = idealTitle;
                }
                else
                {
                    int rank = best >= 85 ? 2 : 1;
                    var fame = character.GetComponent<OfficerFameComponent>()!;
                    int martial = fame.Get(OfficerFame.Martial), civil = fame.Get(OfficerFame.Civil);
                    int infamy = fame.Get(OfficerFame.Infamy);
                    stats[4] = abilities.Get(OfficerStat.Charm);

                    var pool = All;
                    if (followsIdeal && TitleAffinity.PrefersIdealLineage(id))
                    {
                        single[0] = idealLineage!;
                        pool = single;
                    }
                    else if (!inService)
                    {
                        single[0] = All[civil > Math.Max(martial, infamy) &&
                            abilities.Gold >= MerchantGold(rank) ? 5 : 4];
                        pool = single;
                    }
                    (lineage, title) = TitleAffinity.Choose(pool, stats, infamy > Math.Max(martial, civil), rank, id);
                }

                if (title.Name == ideal?.BaseTitle)
                    unique = ideal.OriginalId == 0 ? ideal.UniqueName : balance.OriginalTitle(ideal.OriginalId).Name;
            }

            var current = state.GetValueOrDefault(id);
            var unlocked = current?.Unlocked ?? [];
            List<string>? missing = null;

            for (var ancestor = title; ; ancestor = lineage.Titles[ancestor.Parent])
            {
                if (Array.IndexOf(unlocked, ancestor.Name) < 0)
                    (missing ??= []).Add(ancestor.Name);
                if (ancestor.Parent < 0)
                    break;
            }

            if (current?.Title == title.Name && current.UniqueTitle == unique && missing is null)
                continue;

            var unlockedTitles = missing is null ? unlocked : [.. unlocked, .. missing];
            state[id] = current is null
                ? new OfficerTitle(balance.StartingPoints, title.Name, unlockedTitles, unique)
                : current with
            {
                Title = title.Name,
                Unlocked = unlockedTitles,
                UniqueTitle = unique
            };

            changed = true;
        }

        if (changed)
        {
            if (firstMonth) save.SetPair(StartYearKey, startYear, SaveKey, state);
            else save.Set(SaveKey, state);
            source = save.GetElement(SaveKey);
            RefreshTitleBattleTraits(state);
        }
        else if (firstMonth) save.Set(StartYearKey, startYear);

        monthlyTitles = (source, state);
    }

    private TitleBalance.HistoricalTitle? displayedHistoricalTitle;

    private string? UniqueName(string? title)
    {
        if (balance.IdealTitles.GetValueOrDefault(officer) is { } ideal && ideal.BaseTitle == title &&
            (ideal.OriginalId != 0 || ideal.UniqueName is not null))
            return ideal.OriginalId == 0 ? ideal.UniqueName : balance.OriginalTitle(ideal.OriginalId).Name;
        return displayedHistoricalTitle?.BaseTitle == title ? displayedHistoricalTitle?.Name : null;
    }

    private void Open()
    {
        if (canvas is not null || World.Protagonist?.GetComponent<OfficerComponent>() is not { } protagonist)
            return;

        ReconcileChronicleFame();
        var view = new GameCanvas();
        officer = protagonist.Id;
        displayedHistoricalTitle = balance.HistoricalTitles.GetValueOrDefault(protagonist.Id);

        var ideal = balance.IdealTitles.GetValueOrDefault(officer);
        if (ideal is not null && (ideal.BaseTitle != displayedHistoricalTitle?.BaseTitle ||
            ideal.UniqueName is not null || ideal.OriginalId != 0))
            displayedHistoricalTitle = null;
        ceremonyFrames = null;
        ceremonyPortraitExit = [];
        page = Page.Wheel;

        bool initialized = false;
        string openingStep = "화면 등록";

        try
        {
            int originalId =
                ideal is { OriginalId: not 0 } ? ideal.OriginalId : displayedHistoricalTitle?.OriginalId ?? 0;
            string? originalBase =
                ideal is { OriginalId: not 0 } ? ideal.BaseTitle : displayedHistoricalTitle?.BaseTitle;
            using var uniqueArt = originalId == 0 ? null :
                ZipFile.OpenRead(Asset("unique-title-art.zip"));
            int uniqueBranch = originalId == 0 ? -1 :
                Array.FindIndex(All, branch => branch.Titles.Any(title => title.Name == originalBase));
            view.OpenHidden();
            canvas = view;

            int backgroundImage = Load("lineage-background");
            int decide = Load("lineage-button-decide");
            int close = Load("lineage-button-close");
            int all = Load("lineage-button-all");
            int[] headings = Enumerable.Range(0, All.Length).Select(i => Load($"lineage-heading-{i}")).ToArray();
            for (int i = 0; i < wheelSummaryImages.Length; i++)
                wheelSummaryImages[i] = Load($"lineage-summary-{i}", animationFrame: true);

            int arrowLeft = Load("lineage-arrow-left");
            int arrowRight = Load("lineage-arrow-right");
            int fameLabel = Load("lineage-fame-label");
            int wheelHeader = Load("lineage-wheel-header");
            wheelEffectRow = Load("lineage-wheel-effect-row");
            wheelEffectRowBright = Load("lineage-wheel-effect-row-bright");

            int effectStar = Load("lineage-effect-star");
            int portraitFooter = Load("lineage-portrait-footer");
            conditionMet = Load("lineage-condition-met");
            conditionUnmet = Load("lineage-condition-unmet");

            int conditionPartial = Load("lineage-condition-partial");
            Array.Fill(orbProgress, -1);
            orbProgress[0] = Load("lineage-orb-progress-0");
            for (int i = 0; i < orbActive.Length; i++)
                orbActive[i] = Load($"lineage-orb-active-{i}", animationFrame: true);
            orbReady = Load("lineage-orb-ready");
            orbOwned = Load("lineage-orb-owned");
            costImages.Clear();
            byte[] costTemplate = textures.Read(Asset("lineage-orb-ready.g1t"));
            byte[][] digits = Enumerable.Range(0, 10).Select(i =>
                File.ReadAllBytes(Asset($"lineage-cost-digit-{i}.bin"))).ToArray();

            foreach (int cost in All.SelectMany(lineage => lineage.Titles).Select(BaseCost).Where(cost => cost > 0)
                .Distinct())
            {
                string number = cost.ToString(System.Globalization.CultureInfo.InvariantCulture);
                byte[] picture = new byte[56 + 128 * 128 * 4];
                costTemplate.AsSpan(0, 56).CopyTo(picture);
                int advance = Math.Min(29, 128 / number.Length);
                int left = (128 - advance * number.Length) / 2;

                for (int i = 0; i < number.Length; i++)
                    for (int y = 0; y < 128; y++)
                        for (int x = 0; x < advance; x++)
                        {
                            byte alpha = digits[number[i] - '0'][y * 128 + 24 + x * 80 / advance];
                            int pixel = 56 + (y * 128 + left + i * advance + x) * 4;
                            picture[pixel] = 199;
                            picture[pixel + 1] = 233;
                            picture[pixel + 2] = 255;
                            picture[pixel + 3] = alpha;
                        }

                Outline(picture, 128, 128, 3);
                costImages.Add(cost, view.LoadImage(picture));
            }

            string officerName = protagonist.Name;
            const int wheelPage = (int)Page.Wheel;
            view.Image(backgroundImage, 0, 0, 1920, 1080);
            int particleMarker = Load("title-particle-layer");
            hiddenLink = Load("lineage-path-hidden");
            view.Image(particleMarker, 0, 0, 1920, 1080);

            int rimTexture = Load("lineage-rim-source");
            bool rotatingRim =
                view.PlayRotatingProjection(rimTexture, RimRotationMilliseconds, Shader("wheel-rim", "main", "cs_5_0"));
            Image(rotatingRim ? rimTexture : Load("lineage-rim-000"), 0, 0, 1920, 1080, wheelPage);
            int wheelMarker = Load("wheel-body-marker");
            Span<int> materials = stackalloc int[originalId == 0 ? 37 : 39];
            materials[0] = uniqueArt is null ? Load("wheel-material-01-0", animationFrame: true)
                : view.LoadAnimationFrame(UniqueArt("body"));

            if (uniqueArt is not null)
            {
                materials[37] = view.LoadAnimationFrame(UniqueArt("0"));
                materials[38] = view.LoadAnimationFrame(UniqueArt("1"));
            }

            for (int i = 0; i < All.Length; i++)
            {
                materials[1 + 2 * i] = Load($"wheel-material-{12 + i:00}-0", animationFrame: true);
                materials[2 + 2 * i] = Load($"wheel-material-{12 + i:00}-1", animationFrame: true);
            }

            for (int atlas = 81; atlas <= 92; atlas++)
                for (int variant = 0; variant < 2; variant++)
                    materials[13 + (atlas - 81) * 2 + variant] =
                        Load($"wheel-material-{atlas}-{variant}", animationFrame: true);
            openingStep = "전계통 원판 렌더러";
            wheelProjection = view.LoadMeshProjection(wheelMarker, materials,
                uniqueArt is null ? File.ReadAllBytes(Asset("wheel-body-raised.mesh"))
                    : UniqueArt("mesh"),
                File.ReadAllBytes(Asset("wheel-body.vs.cso")),
                File.ReadAllBytes(Asset("wheel-body.ps.cso")),
                Shader("wheel-cell", "main", "ps_5_0"),
                Shader("wheel-glow", "Spread", "gs_5_0"),
                Shader("wheel-glow", "Glow", "ps_5_0"));
            if (!wheelProjection)
                throw new IOException("위명 원반을 표시할 수 없습니다.");

            Array.Fill(wheelImages, wheelMarker);
            wheelNode = Image(wheelImages[0], 0, 0, 1920, 1080, wheelPage);
            wheelAcquiredNode = view.Image(hiddenLink, 0, 0, 1920, 1080, wheelPage);
            wheelEquippedNode = view.Image(hiddenLink, 0, 0, 1920, 1080, wheelPage);
            wheelHighlights =
                new WheelHighlights(view, textures, Path.Combine(Context.AssetDirectory, "textures"),
                    Asset("wheel-cell-masks.zip"), wheelImages.Length,
                All.Sum(lineage => lineage.Titles.Length));

            int selectionImage = Load("lineage-wheel-selection");
            openingStep = "전계통 및 탭 배치";
            Image(selectionImage, 0, 0, 1920, 1080, wheelPage);
            byte[] portrait =
                TitlePortrait.Read(Context.GameDirectory, MemoryAccess.Read<ushort>(protagonist.Memory.Offset(0x2e)));

            int portraitImage = portrait.Length == 0 ? -1 : view.LoadImage(portrait);
            ceremonyPortraitImage = portrait;
            ceremonyPortraitTexture = portraitImage;
            if (portraitImage >= 0)
                Image(portraitImage, 710, 123, 500, 500, wheelPage);
            closeButton = Image(close, 970, 1020, 114, 36, action: (int)Action.Close);

            Image(arrowLeft, 445, 908, 68, 86, wheelPage, (int)Action.PreviousLineage);
            Image(arrowRight, 1409, 908, 68, 86, wheelPage, (int)Action.NextLineage);
            wheelSummaryImage = Image(hiddenLink, 636, 933, 648, 42, wheelPage);
            ReadOnlySpan<int> countLeft = [1192, 1195, 1182, 1182, 1178, 1181];
            for (int i = 0; i < wheelSummaryNodes.Length; i++)
                wheelSummaryNodes[i] = Text("", countLeft[i], 942, 88, 40, 20, wheelPage);
            Image(decide, 838, 1020, 114, 36, wheelPage, (int)Action.EnterLineage);
            view.Image(wheelHeader, 8, 4, 267, 56, wheelPage);
            view.Text(officerName, 71, 9, 150, 27, 22, wheelPage);
            view.Image(fameLabel, 81, 36, 42, 20, wheelPage);
            wheelPointsNode = view.Text("", 193, 35, 42, 27, 21, wheelPage);
            wheelBodyImage = Load("lineage-wheel-body", animationFrame: true);
            wheelOrdersImage = Load("lineage-wheel-body-orders", animationFrame: true);
            wheelOrdersPanel = view.Image(hiddenLink, 8, 64, 238, 360, wheelPage);
            wheelTitleNode = view.Text("", 18, 73, 199, 30, 25, wheelPage, palette: 36);
            wheelDescriptionFirst = view.Text("", 18, 104, 218, 23, 17, wheelPage);
            wheelDescriptionSecond = view.Text("", 18, 126, 218, 23, 17, wheelPage);

            for (int i = 0; i < wheelEffectRows.Length; i++)
            {
                int y = 149 + i * 24;
                wheelEffectRows[i] = (view.Image(wheelEffectRow, 34, y, 166, 23, wheelPage, WheelEffectAction + i),
                    view.Text("", 48, y + 2, 143, 22, 18, wheelPage, palette: 70),
                    view.Image(effectStar, 203, y + 4, 15, 15, wheelPage));
            }

            wheelOrderLabel = view.Image(Load("lineage-order-label"), 14, 302, 44, 25, wheelPage);
            wheelBattleImages.Clear();
            wheelOrder = view.Image(hiddenLink, 122, 303, 108, 25, wheelPage, BattleBadgeAction);
            wheelTacticsLabel = view.Image(Load("lineage-tactics-label"), 14, 334, 44, 25, wheelPage);
            for (int i = 0; i < wheelTactics.Length; i++)
                wheelTactics[i] = view.Image(hiddenLink, 122, 333 + i * 28, 108, 25, wheelPage,
                    BattleBadgeAction + i + 1);

            int originalDialogPanel = Load("lineage-original-dialog-panel");
            battleTooltip = view.Image(originalDialogPanel, 252, 296, 390, 126, wheelPage);
            battleTooltipTitle = view.Text("", 270, 309, 352, 28, 22, wheelPage, palette: 36);
            battleTooltipBody = view.Text("", 270, 343, 352, 49, 17, wheelPage);

            var highlightImages = new Dictionary<(int Width, int Rise), int>();
            for (int branch = 0; branch < All.Length; branch++)
            {
                var lineage = All[branch];
                int lineagePage = LineagePageStart + branch;
                view.Image(headings[branch], 70, 10, Scale(215), Scale(84), lineagePage);
                view.Image(arrowLeft, 14, 22, Scale(38), Scale(55), lineagePage, (int)Action.PreviousLineage);
                view.Image(arrowRight, 294, 22, Scale(38), Scale(55), lineagePage, (int)Action.NextLineage);
                Image(all, 838, 1020, 114, 36, lineagePage, (int)Action.Candidates);

                int branches = branch == uniqueBranch ? view.LoadImage(UniqueArt("tree"))
                    : Load($"lineage-branches-{branch}");
                openingStep = $"{lineage.Name} 계보 배치";
                Image(branches, 0, 0, 1920, 1080, lineagePage);

                for (int i = 1; i < lineage.Titles.Length; i++)
                {
                    var title = lineage.Titles[i];
                    var parent = lineage.Titles[title.Parent];
                    int startY = 255 + (int)(parent.Row * 133);
                    int endY = 255 + (int)(title.Row * 133);
                    int startInset = startY == endY ? 44 : 0;
                    int startX = 420 + parent.Rank * 332 + startInset;
                    int span = (title.Rank - parent.Rank) * 332 - 44 - startInset;
                    var shape = (Width: span, Rise: endY - startY);

                    if (!highlightImages.TryGetValue(shape, out int highlight))
                    {
                        highlight = Load($"lineage-path-{shape.Width}-{shape.Rise}");
                        highlightImages.Add(shape, highlight);
                    }

                    int node = Image(highlight, startX - 4, Math.Min(startY, endY) - 4,
                        span + 8, Math.Abs(endY - startY) + 8, lineagePage);
                    lineageLinks[branch][i] = node;
                    view.SetVisible(node, false);
                }

                if (portraitImage >= 0)
                {
                    int size = Scale(345);
                    view.Image(portraitImage, 0, 1080 - size, size, size, lineagePage);
                }

                view.Image(portraitFooter, 17, 1029, 270, 39, lineagePage);
                view.Text(officerName, 34, 1037, 115, 35, 23, lineagePage);
                view.Image(fameLabel, 148, 1040, 43, 22, lineagePage);
                lineagePointsNodes[branch] = view.Text("", 216, 1037, 62, 35, 23, lineagePage);

                for (int i = 0; i < lineage.Titles.Length; i++)
                {
                    var title = lineage.Titles[i];
                    int x = 420 + title.Rank * 332;
                    int y = 255 + (int)(title.Row * 133);
                    int rowHeight = branch == 4 ? 21 : 24;
                    int effectHeight = referenceEffects[title.Name].Length * rowHeight;
                    acquiredEffectBound[branch][i] = false;
                    acquiredEffectPanels[branch][i] = Image(hiddenLink, x + 49, y - effectHeight / 2,
                        145, effectHeight, lineagePage);

                    int action = (int)Action.CandidateFirst + i;
                    candidateOrbs[branch][i] = Image(orbProgress[0], x - 50, y - 50, 100, 100, lineagePage, action);

                    for (int effect = 0; effect < referenceEffects[title.Name].Length; effect++)
                    {
                        var (rowX, rowTop, rowSize) = LineageEffectRow(branch, i, effect);
                        Image(hiddenLink, rowX, rowTop, 145, rowSize, lineagePage,
                            LineageEffectAction + i * LineageEffectSlots + effect);
                    }

                    int cost = BaseCost(title);
                    candidateCosts[branch][i] = cost > 0
                        ? Image(costImages[cost], x - 32, y - 55, 64, 24, lineagePage) : -1;
                }
            }

            const int confirmationPage = (int)Page.ConfirmTitle;
            view.Image(Load("lineage-confirm-shade"), 0, 0, 1920, 1080, confirmationPage);
            Image(originalDialogPanel, 714, 436, 492, 198, confirmationPage);
            confirmationText = Text("", 744, 459, 438, 34, 23, confirmationPage);
            confirmationCost = Text("", 744, 495, 438, 30, 20, confirmationPage);
            Image(Load("lineage-button-yes"), 817, 576, 120, 38, confirmationPage, (int)Action.Confirm);
            Image(Load("lineage-button-no"), 961, 576, 120, 38, confirmationPage, (int)Action.Cancel);

            const int ceremonyPage = (int)Page.Ceremony;
            ceremonyMarker = Load("wheel-body-marker");
            ceremonyRim = rimTexture;
            ceremonyCenter = Load("lineage-ceremony-yin", animationFrame: true);
            ceremonyBoard = Load("lineage-ceremony-board", animationFrame: true);
            ceremonyModel = view.Image(ceremonyMarker, 0, 0, 1920, 1080, ceremonyPage);
            ceremonyAssembly = view.Image(hiddenLink, 0, 0, 1920, 1080, ceremonyPage);
            ceremonyPortrait = portraitImage >= 0 ? view.Image(portraitImage, 550, 120, 820, 820, ceremonyPage) : -1;
            ceremonyFlash = view.Image(hiddenLink, 0, 0, 1920, 1080, ceremonyPage);
            ceremonyTitle = view.Text("", 640, 745, 640, 98, 70, ceremonyPage, palette: 36);
            for (int i = 0; i < ceremonyGlyphs.Length; i++)
                ceremonyGlyphs[i] = view.Image(hiddenLink, 912, 741, 96, 96, ceremonyPage);
            ceremonyPanel = view.Image(Load("lineage-ceremony-message-strip"), 665, 868, 660, 110, ceremonyPage);
            ceremonyMessage = view.Text("", 720, 881, 520, 30, 24, ceremonyPage);
            ceremonyDetail = view.Text("", 720, 910, 520, 30, 24, ceremonyPage, palette: 36);
            ceremonyClosingLine = view.Text("", 720, 939, 520, 30, 24, ceremonyPage);
            ceremonyNameParts[0] = view.Text("", 720, 881, 240, 30, 24, ceremonyPage, palette: 7);
            ceremonyNameParts[1] = view.Text("새 위명", 720, 910, 200, 30, 24, ceremonyPage);
            ceremonyNameParts[2] = view.Text("", 820, 910, 400, 30, 24, ceremonyPage, palette: 10);
            ceremonyCaption = view.Image(hiddenLink, 720, 879, 520, 96, ceremonyPage);
            view.SetImage(ceremonyCaption, Load("lineage-path-hidden", animationFrame: true), independent: true);
            ceremonyNext = view.Image(Load("lineage-ceremony-next"), 1260, 939, 32, 32, ceremonyPage,
                (int)Action.AdvanceCeremony);

            // The canvas reports clicks only on nodes with an action, so an invisible
            // full-screen node lets a click anywhere advance the dialog. Added after the
            // other ceremony nodes: the first matching node wins.
            view.Image(hiddenLink, 0, 0, 1920, 1080, ceremonyPage, (int)Action.AdvanceCeremony);
            const int hoverPage = 100;
            hoverNodes[0] = view.Image(originalDialogPanel, 1492, 180, HoverWidth, HoverHeight, hoverPage);
            for (int i = 1; i < hoverNodes.Length; i++)
                hoverNodes[i] =
                view.Text("", 1492 + HoverInset, 180 + HoverTextOffsets[i - 1], HoverBarWidth, 30, i == 1 ? 24 : 19,
                    hoverPage, palette: i == 1 ? 36 : 0);
            CreateEffectTooltip(view, originalDialogPanel, hoverPage);

            int achieved = Load("lineage-condition-achieved");
            for (int i = 0; i < hoverConditions.Length; i++)
            {
                int x = 1492 + HoverInset;
                int y = 180 + HoverConditionTop + i * HoverConditionStep;
                hoverConditions[i] =
                    (view.Text($"획득조건{i + 1}", x, y, HoverConditionStatusOffset - 4, 29, 19, hoverPage,
                        palette: 36),
                    view.Text("", x + HoverConditionStatusOffset, y, HoverBarWidth - HoverConditionStatusOffset, 29,
                        15, hoverPage),
                    view.Text("", x, y + 34, HoverBarWidth, 28, 19, hoverPage),
                    view.Image(conditionUnmet, x, y + 31, HoverBarWidth, 4, hoverPage),
                    view.Image(conditionPartial, x, y + 31, HoverBarWidth, 4, hoverPage),
                    view.Image(achieved, x + HoverBarWidth - HoverBadgeWidth, y, HoverBadgeWidth, 29, hoverPage));
            }

            openingStep = "첫 위명 화면 표시";
            Show(Page.Wheel);
            openingStep = "타이틀 효과 재생";
            view.PlayParticleEffect(particleMarker, Load("title-particle-spark", animationFrame: true),
                Load("title-particle-glow", animationFrame: true));
            view.RevealWithFade();
            music = TitleMusic.Start(Asset("lineage-music.wav"));
            initialized = true;

            byte[] UniqueArt(string name)
            {
                using var input = uniqueArt!.GetEntry($"{originalId}/{name}")!.Open();
                using var output = new MemoryStream();
                input.CopyTo(output);

                return output.ToArray();
            }

            int Load(string name, bool animationFrame = false)
            {
                openingStep = name + ".g1t 불러오기";
                byte[] picture = textures.Read(Asset(name + ".g1t"));
                return animationFrame ? view.LoadAnimationFrame(picture) : view.LoadImage(picture);
            }

            int Image(int image, int x, int y, int width, int height, int page = -1, int action = -1) =>
                view.Image(image, 960 + Scale(x - 960), 540 + Scale(y - 540), Scale(width), Scale(height),
                    page, action);

            int Text(string text, int x, int y, int width, int height, int font, int page) =>
                view.Text(text, 960 + Scale(x - 960), 540 + Scale(y - 540), Scale(width), Scale(height),
                    Scale(font), page);

            static int Scale(int value) => (int)Math.Round(value * LayoutScale);

        }
        catch (Exception error) when (error is IOException or EngineCallException)
        {
            File.WriteAllText(Path.Combine(Context.ModDirectory, "open-error.log"),
                $"{openingStep}{Environment.NewLine}{error}");
            throw;
        }
        finally
        {
            if (!initialized)
                Close();
        }
    }

    private byte[] Shader(string name, string entryPoint, string profile) =>
        ShaderBytecode.Load(Asset(name + ".hlsl"), entryPoint, profile,
            Path.Combine(Context.ModDirectory, "shader-cache"));

    private static void ShowOfficerTitle(string title, string effects, string order, string tactics, string troops) =>
        OfficerDetailsTab.Show($"현재 위명\n{title}", $"활성화 효과\n{effects}", $"군령\n{order}",
            $"전술\n{tactics}", troops);

    protected override void OnUiClosed()
    {
        EndNightCouncilIfRoomClosed();
        if (privateRecruitmentResult is not { } recruitment)
            return;

        privateRecruitmentResult = null;
        if (World.SessionId != recruitment.Session ||
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id != recruitment.Officer)
            return;

        if (recruitment.Message is { } message)
            EventEffects.Say(World, recruitment.Officer, message);
        else if (!EventEffects.ShowRecruitmentResult(World, recruitment.Count))
            EventEffects.Say(World, recruitment.Officer, $"사병 {recruitment.Count:N0}명을 모집했습니다.");
    }

    // 효과 종류 번호별 이름. title-jewel-effects.csv 의 효과종류 열이 쓰는 번호만 둔다.
    private static readonly Dictionary<byte, string> JewelEffectKinds = new()
    {
        [1] = "능력치", [2] = "명성 향진", [3] = "활력", [6] = "명성 권위", [9] = "수양", [15] = "경영수완",
        [18] = "명품 저가매입", [19] = "명품 고가매각", [32] = "위용", [37] = "현지조달", [46] = "내정능수",
        [51] = "평정능수", [87] = "구심력", [108] = "도시고양"
    };

    // 전법 강화와 보주 강화를 함께 가진 효과는 두 설명을 잇는다.
    private string? GrowthEffectDescription(string name) =>
        string.Join(" ",
            new[] { TacticEffectDescription(name),
                JewelEffectDescription(name) }.OfType<string>()) is { Length: > 0 } text
            ? text : null;

    private string? JewelEffectDescription(string name) =>
        jewelEffects.TryGetValue(name, out var boost) && jewelDefinitions.TryGetValue(boost.Jewel, out var jewel)
            ? $"보주 「{jewel.Name}」 계통의 {(boost.Kind == 0 ? "수치형 보주" : JewelEffectKinds.GetValueOrDefault(boost.Kind, "해당 보주"))} 효과가 {boost.Percent}% 커집니다."
            : null;

    private string? ActiveEffectDescription(string name) => name switch
    {
        "습격" or "습격+" => $"습격의 치명상 확률이 {RaidBaseLethalChance + RaidLethalBonuses[name]}%가 됩니다.",
        "암살" => "습격이 성공하면 반드시 치명상을 입힙니다.",
        "용자" => $"부대 공격 +{BraveAttack}",
        "용자+" => $"부대 공격 +{ImprovedBraveAttack}",
        "기지" => $"부대 방어 +{ResourcefulDefense}",
        "기백" => $"부대 선제력 +{SpiritedInitiative}",
        "일기당천" => $"병력이 더 많은 적 부대를 상대할 때 부대 공격 보너스가 최소 +{OutnumberedAttack}가 됩니다.",
        "요충조사" => $"도시 시찰의 행동력 소모가 {SurveyInspectionDiscount} 감소합니다.",
        "요충시찰" => $"도시 시찰의 행동력 소모가 {PatrolInspectionDiscount} 감소합니다.",
        "개수" => $"성문 보수를 완료하면 도시 방어 +{GateRepairBonus}",
        "개수+" or "건축+" => $"성문 보수를 완료하면 도시 방어 +{ImprovedGateRepairBonus}",
        "개수++" => $"성문 보수를 완료하면 도시 방어 +{AdvancedGateRepairBonus}",
        "축성" => $"성문 보수를 완료하면 도시 방어 +{FortificationBonus}",
        "치수" => $"개간을 완료하면 도시 개발 +{WaterManagementBonus}",
        "증축" => $"상업을 완료하면 도시 상업 +{ShopExpansionBonus}",
        "증축+" or "점포개수" => $"상업을 완료하면 도시 상업 +{ImprovedShopExpansionBonus}",
        "장사" => $"상업을 완료하면 소지금 +{TradeGoldBonus}",
        "장사+" => $"상업을 완료하면 소지금 +{ImprovedTradeGoldBonus}",
        "국고납입" => "궁성의 도시 자금 지원에서 소지금을 도시 금으로 옮깁니다.",
        "사재조달" => "궁성의 도시 자금 지원에서 금 1당 병량 1 또는 금 2당 병사 1명을 보충합니다.",
        "사재조달+" => "궁성의 도시 자금 지원에서 금 1당 병량 2 또는 병사 1명을 보충합니다.",
        "책모" => $"파괴에 성공하면 적 도시의 방어 감소량이 {PlotSabotagePercent}% 증가합니다.",
        "책모+" or "조략" => $"파괴에 성공하면 적 도시의 방어 감소량이 {SchemeBonusPercent}% 증가합니다.",
        "유언비어" or "풍설유포" => $"선동에 성공하면 적 도시의 치안 감소량이 {SchemeBonusPercent}% 증가합니다.",
        "국고정사" => $"다스리는 도시의 금 수입 +{TreasuryIncomePercent}%",
        "국고정사+" => $"다스리는 도시의 금 수입 +{ImprovedTreasuryIncomePercent}%",
        "세제관리" => $"다스리는 도시의 봉록 지출 -{TaxAdministrationPercent}%",
        "진법" => $"수비 진영에서 부대 방어 +{FormationDefense}",
        "파죽" => $"공격 진영에서 부대 선공 +{MomentumInitiative}",
        "만용" => $"전의가 더 높은 적 부대를 상대할 때 부대 공격 +{RecklessAttackBonus}",
        "사병훈련" =>
            $"주점에서 사병을 훈련합니다. 사병 편성 부대는 훈련도에 비례해 공격과 방어가 각각 최대 +{PrivateTrainingMaximumBonus} 오릅니다.",
        "모병" or "징병" =>
            $"주점에서 한 번에 사병을 최대 {balance.PrivateRecruitment.Standard:N0}명 모집할 수 있습니다.",
        "모병+" or "대량모병" or "대량모병+" or "징병+" or "징집" or "의용병모집" =>
            $"주점에서 한 번에 사병을 최대 {balance.PrivateRecruitment.Improved:N0}명 모집할 수 있습니다.",
        "사병훈련+" => "주점에서 사병 모집 인원과 훈련 성과가 늘어납니다.",
        "교련" => $"주점에서 사병을 훈련하면 훈련도 +{DrillTrainingBonus}",
        "교련+" or "공개 교련" => $"주점에서 사병을 훈련하면 훈련도 +{ImprovedDrillTrainingBonus}",
        "대교련" => $"주점에서 사병을 훈련하면 훈련도 +{GrandDrillTrainingBonus}",
        "집단훈련" => "주점에서 사병을 훈련해 훈련도를 10 올립니다.",
        "집단훈련+" or "집단연병" => "주점에서 사병을 훈련해 훈련도를 20 올립니다.",
        "사병연병" =>
            $"주점에서 한 번에 사병을 최대 {balance.PrivateRecruitment.Improved:N0}명 모집하고 강화 훈련을 할 수 있습니다.",
        "친위대" => $"사병을 데리고 출진하면 부대 방어 +{BodyguardDefense}",
        "정예사병" => $"사병을 데리고 출진하면 부대 공격 +{ElitePrivateAttack}",
        "대영지" => $"사병 보유 한도가 {balance.PrivateRecruitment.Capacity:N0}명에서 {Math.Min(ushort.MaxValue, balance.PrivateRecruitment.Capacity + LargeEstateCapacityBonus):N0}명으로 늘어납니다.",
        _ => null
    };

    // 렉 찾기: 오래 걸린 새로 고침을 scripts\mod_timing.log 에 적는다(ModDispatch 의 시간 기록과 같은 파일).
    private static void Timed(string what, System.Action action)
    {
        long started = System.Diagnostics.Stopwatch.GetTimestamp();
        action();
        double ms = System.Diagnostics.Stopwatch.GetElapsedTime(started).TotalMilliseconds;
        if (ms < 3)
            return;

        try
        {
            File.AppendAllText(Path.Combine(AppContext.BaseDirectory, "scripts", "mod_timing.log"),
                $"{DateTime.Now:HH:mm:ss.fff} {ms,8:F1}ms   └ {what}{Environment.NewLine}");
        }
        catch (IOException) { }
    }

    protected override void OnEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.CityHoldElapsed && resultQueue.Count > 0)
        {
            AdvanceCampaignResult();
            return;
        }

        // owner is a chronicle group, never a canvas or dialog identifier.
        if (kind is ScriptEvent.ChronicleResultRequested or ScriptEvent.ChronicleEventCompleted)
        {
            HandleChronicleFame(kind, owner, value);
            return;
        }

        if (kind == ScriptEvent.Configure)
            RegisterSettingsTab();
#if PUNGUN_NEXT_ESTATE
        if (HandleEstateEvent(kind, owner, value))
            return;
#endif
        if (HandleNightCouncilEvent(kind, owner) || HandleStartLogoEvent(kind, owner, value) ||
            HandleMapViewEvent(kind, owner, value))
            return;

        if (kind == ScriptEvent.BattleGroupPlaqueClicked)
        {
            OpenBattleGroupChoice((ushort)owner);
            return;
        }

        if (fundingCanvas?.Owner == owner)
        {
            if (kind == ScriptEvent.Closing)
            {
                fundingCanvas = null;
                fundingInput = null;
            }
            else
                fundingInput?.Invoke(kind, value);

            return;
        }

        if (kind == ScriptEvent.BattleSessionEnded)
        {
            openingMoraleApplied.Clear();
            moraleBattleSession = 0;
            usedStatusGuard.Clear();
            usedWoundedRelief.Clear();
            usedOpeningRange.Clear();
            completedNormalAttacks.Clear();
            ClearWaitingState();
            usedWoundedDefense.Clear();
            committedAttackTactics.Clear();
            pendingTacticRally.Clear();
            usedTacticRally.Clear();
            committedTacticFamilies.Clear();
            withoutBowTactics.Clear();
            recoveryStartingSoldiers.Clear();
            usedNeighborRecovery.Clear();
            neighborRecoveryStartingSoldiers.Clear();

            return;
        }

        if (kind == ScriptEvent.BattleTurnEnded)
        {
            ambushPanickedTargets.Clear();
            var traits = titleBattleTraits;
            if (!traits.Values.Any(trait => trait.RecoverNeighbors))
                return;

            var battle = Effects.Battle;
            battle.Refresh();

            try
            {
                var wounded = battle.EventUnits.Select(gameObject => gameObject.GetComponent<BattleUnitComponent>()!)
                    .Where(unit => unit.Soldiers > 0 && unit.Soldiers < unit.Capacity).ToArray();
                var sources = wounded.Where(unit => unit.Officers.Count != 0 &&
                    traits.GetValueOrDefault(unit.Officers[0].Id)?.RecoverNeighbors == true &&
                    neighborRecoveryStartingSoldiers.TryGetValue(unit.Id, out uint starting) &&
                    unit.Soldiers < starting &&
                    usedNeighborRecovery.Add(unit.Id)).ToArray();
                foreach (var unit in wounded)
                    if (sources.Any(source => source.Defending == unit.Defending &&
                        (source.Id == unit.Id || source.DistanceTo(unit) == 1)))
                        unit.RestoreSoldiers(Math.Clamp(unit.Capacity / 10, 1u, (uint)ushort.MaxValue));
            }
            finally
            {
                battle.EndEvent();
            }

            return;
        }

        if (kind == ScriptEvent.BattleTurnStarted)
        {
            var moraleOrders = firstDayMoraleOrders;
            var battleTraits = titleBattleTraits;

            // 1일째 차례 시작은 네이티브가 첫 부대 고르기에서 보낸다(battle_services.inl battle_select_unit).
            // 2일째에 도착한 원군은 받지 않는다. 부대마다 한 번만 주는 것은 openingMoraleApplied 가 지킨다.
            bool openingDay = value == 1;
            var drilled = drillOpeningMorale;
            if (!(openingDay && (moraleOrders.Count != 0 || drilled.Count != 0)) &&
                !battleTraits.Values.Any(trait =>
                    (openingDay && trait.OpeningRecovery != 0) || trait.RecoverNeighbors ||
                    trait.WoundedRelief || trait.DesperateRecovery || trait.RestRecovery || trait.WoundedDefense))
                return;

            var battle = Effects.Battle;
            battle.Refresh();

            try
            {
                if (moraleBattleSession != battle.SessionId)
                {
                    moraleBattleSession = battle.SessionId;
                    openingMoraleApplied.Clear();
                }

                var living = battle.EventUnits.Select(gameObject => gameObject.GetComponent<BattleUnitComponent>()!)
                    .Where(unit => unit.Soldiers > 0 && unit.Officers.Count != 0).ToArray();
                HashSet<ulong> rallied = [];
                List<(BattleUnitComponent Unit, int Morale)> opening = [];

                foreach (var unit in living)
                {
                    if (battleTraits.GetValueOrDefault(unit.Officers[0].Id)?.RecoverNeighbors == true)
                        neighborRecoveryStartingSoldiers.TryAdd(unit.Id, unit.Soldiers);
                    if (battleTraits.GetValueOrDefault(unit.Officers[0].Id) is
                        { WoundedRelief: true } or { DesperateRecovery: true } or { RestRecovery: true }
                        or { WoundedDefense: true })
                        recoveryStartingSoldiers.TryAdd(unit.Officers[0].Id, unit.Soldiers);
                    if (!openingDay || !openingMoraleApplied.Add(unit.Id))
                        continue;

                    ushort leader = unit.Officers[0].Id;
                    int morale = 0;
                    if (battleTraits.TryGetValue(leader, out var traits))
                    {
                        morale = traits.OpeningRecovery;
                        if (traits.RallyLowMorale && unit.Morale < 50 ||
                            traits.RallyLowTroops && unit.Soldiers <= unit.Capacity / 2)
                            morale += 5;
                        if (traits.RallyNeighbors)
                            foreach (var ally in living)
                                if (ally.Defending == unit.Defending && unit.DistanceTo(ally) == 1)
                                    rallied.Add(ally.Id);
                    }

                    if ((moraleOrders.Count != 0 || drilled.Count != 0) &&
                        World.TryGetOfficer(leader)?.GetComponent<OfficerAffiliationComponent>()?.Read() is
                            { ForceId: not null } affiliation)
                    {
                        if (affiliation.LordId is { } lord)
                            morale += moraleOrders.GetValueOrDefault(lord);
                        if (affiliation.CityId is { } city)
                            morale += drilled.GetValueOrDefault(city);
                    }

                    opening.Add((unit, morale));
                }

                foreach (var (unit, morale) in opening)
                {
                    int recovery = morale + (rallied.Contains(unit.Id) ? 5 : 0);
                    int before = unit.Morale;
                    if (recovery != 0)
                        unit.AddMorale(recovery);
                    ProbeSchemeBattle(
                        $"첫날 전의: 부대장 {unit.Officers[0].Id} 가산 {recovery} 전의 {before}→{unit.Morale} 연병장 도시 {string.Join(",", drilled.Keys)}");
                }
            }
            finally
            {
                battle.EndEvent();
            }

            return;
        }

        if (kind == ScriptEvent.CouncilRecruitmentReported)
        {
            var line = councilShareLine;
            councilShareLine = null;
            if (line is not null)
                EventEffects.Say(World, (ushort)value, line);

            return;
        }

        // 행동력은 수시로 바뀌므로 주점 메뉴가 열릴 때마다 사병 모집·훈련의 흐림을 다시 정한다.
        if (kind == ScriptEvent.FacilityMenuOpening)
        {
            Timed("ResumeNightCouncil", () => ResumeNightCouncil()); // TitleNightCouncil.cs
            Timed("RollNightCall", () => RollNightCall()); // TitleNightCall.cs
            if (World.SessionId != 0)
            {
                Timed("RunCampaignNightSorties", () => RunCampaignNightSorties()); // TitleCampaign.cs
                Timed("RequestCampaignNotices", () => RequestCampaignNotices()); // TitleCampaign.cs
            }

            // 판을 불러오는 도중에도 메뉴가 열릴 수 있다(이슈 6). 그때는 저장 자료가 없다.
            if (value == (int)MenuSurface.Tavern && World.SessionId != 0)
                Timed("RefreshTitleMenus",
                    () => RefreshTitleMenus(World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)));
            if (value == (int)MenuSurface.Tavern)
            {
                Timed("RefreshMatchmakingMenu", () => RefreshMatchmakingMenu());
                Timed("RefreshSpouseChronicles", () => RefreshSpouseChronicles());
                Timed("RefreshTavernDuelMenu", () => RefreshTavernDuelMenu());
                Timed("RefreshTavernFeastMenu", () => RefreshTavernFeastMenu());
                Timed("RefreshSageMenu", () => RefreshSageMenu());
                Timed("RefreshRumorMenu", () => RefreshRumorMenu());
                Timed("RefreshMediationMenus", () => RefreshMediationMenus());
            }

            if (value == (int)MenuSurface.Market && World.SessionId != 0)
            {
                Timed("RefreshFestivalMenu", () => RefreshFestivalMenu());
                Timed("RefreshLedgerMenus", () => RefreshLedgerMenus());
                Timed("RefreshAppraisalMenus", () => RefreshAppraisalMenus());
                Timed("RefreshMediationMenus", () => RefreshMediationMenus());
            }

            if (value == (int)MenuSurface.Shrine && World.SessionId != 0)
                Timed("RefreshShrineReadingMenu", () => RefreshShrineReadingMenu());
            if (value == (int)MenuSurface.Residence && World.SessionId != 0)
                Timed("RefreshEpilogueMenu", () => RefreshEpilogueMenu());
            if (value == (int)MenuSurface.Palace && World.SessionId != 0)
                Timed("RefreshNightCouncilMenu", () => RefreshNightCouncilMenu());
            if (value == (int)MenuSurface.Camp && World.SessionId != 0)
                Timed("RefreshCampDrillMenu", () => RefreshCampDrillMenu());
            if (value == (int)MenuSurface.Workshop && World.SessionId != 0)
                Timed("RefreshAppraisalMenus", () => RefreshAppraisalMenus());
            if (World.SessionId != 0) // 교류는 시설에서 연다. 밤이 되면 「약속」을 끄도록 시설마다 다시 맞춘다.
                Timed("RefreshExchangePromiseButton", () => RefreshExchangePromiseButton());

            return;
        }

        if (kind == ScriptEvent.PrivateRecruitmentConfirmed)
        {
            var confirm = confirmPrivateRecruitment;
            confirmPrivateRecruitment = null;
            if (value == 0)
            {
                confirm?.Invoke();
                OnUiClosed();
            }

            return;
        }

        if (kind == ScriptEvent.TavernMissionCompleted && value is >= 574 and <= 600 &&
            CompleteTitleRequest(value) is { } completedStory)
        {
            if (AwardStoryFame(completedStory))
                EventEffects.ShowTavernFameReward(completedStory.Reward);
            return;
        }

        if (kind == ScriptEvent.OfficerBasicRowRequested)
        {
            // hid.dll 의 무장 등급 표시가 같은 칸에 그려지므로, 켜져 있으면 빈 값으로 줄을 숨긴다.
            OfficerDetailsTab.SetBasicRow(HidOptionEnabled(Context.GameDirectory, "bOfficerGradeDisplay")
                ? ""
                : balance.IdealTitles.GetValueOrDefault((ushort)value)?.BaseTitle ?? "-");
            return;
        }

        if (kind == ScriptEvent.ForceDetailsRequested)
        {
            ShowForceSchemes((byte)value, owner);
            return;
        }

        if (kind == ScriptEvent.OfficerDetailsRequested)
        {
            ushort officerId = (ushort)value;
            var equipped = World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)
                ?.GetValueOrDefault(officerId);
            string titleName = equipped?.Title is { } equippedTitle
                ? equipped.UniqueTitle ?? DisplayName(equippedTitle)
                : "미선택";
            string troops = "";
            if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id == officerId && equipped is not null &&
                (equipped.PrivateSoldiers > 0 || equipped.Title is { } activeTitle &&
                    CanFieldPrivateTroops(referenceEffects[activeTitle])))
                troops = $"사병\n보유 {equipped.PrivateSoldiers:N0}명     편성 {equipped.PrivateSoldiersAssigned:N0}명     훈련도 {equipped.PrivateTraining}";

            if (equipped?.Title is not { } title)
            {
                ShowOfficerTitle(titleName, "없음", "없음", "없음", troops);
                return;
            }

            var battle = referenceBattle[title];
            var effects = referenceEffects[title];
            var effectLabels = effects.Select(effect => effect.EndsWith('*') ? $"{effect[..^1]} ★" : effect).ToArray();
            using var badges = ZipFile.OpenRead(Asset("lineage-battle-badges.zip"));

            List<string> badgeFailures = [];
            string orderText = battle.Order is { } order
                ? ShowBadge(0, order, "order") ? "" : order
                : "없음";
            List<string> missingTactics = [];
            for (int i = 0; i < battle.Tactics.Length; i++)
                if (!ShowBadge(i + 1, battle.Tactics[i], "tactic"))
                    missingTactics.Add(battle.Tactics[i]);
            byte[] normalPlate = textures.Read(Asset("lineage-wheel-effect-row.g1t"));
            byte[] featuredPlate = textures.Read(Asset("lineage-wheel-effect-row-bright.g1t"));
            byte[] titlePlate = textures.Read(Asset("officer-title-badge.g1t"));

            int titleBadge =
                OfficerDetailsTab.ShowBadge(10, $"{titleName}\n{string.Join(" ", referenceDescriptions[title])}",
                    titlePlate);
            if (titleBadge != 0)
                badgeFailures.Add($"{titleName}: {titleBadge}");
            int highlights = referenceEffectHighlights[title];
            List<string> missingEffects = [];

            for (int i = 0; i < effects.Length; i++)
            {
                string name = effects[i].TrimEnd('*');
                bool featured = (highlights & (1 << i)) != 0;
                string label = effectLabels[i];
                string description =
                    ActiveEffectDescription(name) ?? GrowthEffectDescription(name) ?? "게임 적용 준비 중";
                if (i == DuelEffectIndex(effects) && DuelCardFloorDescription(title) is { Length: > 0 } duel)
                    description += " " + duel;

                int status = OfficerDetailsTab.ShowBadge(4 + i, $"{label}\n{description}",
                    featured ? featuredPlate : normalPlate);
                if (status != 0)
                {
                    missingEffects.Add(label);
                    badgeFailures.Add($"{label}: {status}");
                }
            }

            ShowOfficerTitle(titleBadge == 0 ? "" : titleName,
                effects.Length == 0 ? "없음" : string.Join("   ", missingEffects),
                orderText, battle.Tactics.Length == 0 ? "없음" : string.Join("   ", missingTactics), troops);
            if (badgeFailures.Count > 0)
                File.WriteAllLines(Path.Combine(Context.ModDirectory, "officer-details-error.log"), badgeFailures);
            return;

            bool ShowBadge(int slot, string name, string group)
            {
                var entry = badges.GetEntry($"{group}/{name}.g1t")!;
                using var input = entry.Open();
                var image = new byte[checked((int)entry.Length)];
                input.ReadExactly(image);

                int status = OfficerDetailsTab.ShowBadge(slot, $"{name}\n{battleDescriptions[name]}", image);
                if (status != 0)
                    badgeFailures.Add($"{name}: {status}");
                return status == 0;
            }
        }

        if (canvas?.Owner != owner)
            return;

        if (page == Page.Wheel && !wheelProjection &&
            kind == ScriptEvent.CanvasAnimationEnded && value == wheelNode)
        {
            Show(Page.Wheel);
            return;
        }

        if (page == Page.Ceremony && kind == ScriptEvent.CanvasAnimationEnded && value == ceremonyAssembly)
        {
            switch (++ceremonyPhase)
            {
                case 1:
                    if (ceremonyPortrait >= 0)
                    {
                        canvas.SetImage(ceremonyPortrait, ceremonyPortraitTexture, independent: true);
                        canvas.SetVisible(ceremonyPortrait, true);
                    }

                    canvas.AnimateImage(ceremonyAssembly, CeremonyFrameMilliseconds,
                        ceremonyFrames.AsSpan(CeremonyPortraitFrame, CeremonyTitleFrame - CeremonyPortraitFrame + 1));
                    canvas.SyncAnimation(ceremonyFlash,
                        ceremonyFlashFrames.AsSpan(CeremonyPortraitFrame,
                            CeremonyTitleFrame - CeremonyPortraitFrame + 1));
                    canvas.SetVisible(ceremonyFlash, true);
                    break;

                case 2:
                    canvas.SetVisible(ceremonyTitle, ceremonyGlyphCount == 0);
                    for (int i = 0; i < ceremonyGlyphCount; i++)
                        canvas.SetVisible(ceremonyGlyphs[i], true);
                    canvas.AnimateImage(ceremonyAssembly, CeremonyFrameMilliseconds,
                        ceremonyFrames.AsSpan(CeremonyTitleFrame));
                    canvas.SyncAnimation(ceremonyFlash, ceremonyFlashFrames.AsSpan(CeremonyTitleFrame));
                    break;

                case 3:
                    canvas.SetVisible(ceremonyPanel, true);
                    ShowCeremonyCaption();
                    foreach (int part in ceremonyNameParts)
                        canvas.SetVisible(part, ceremonyCaptionImages is null);
                    canvas.SetVisible(ceremonyClosingLine, ceremonyCaptionImages is null);
                    canvas.SetVisible(ceremonyNext, true);
                    break;

                case 5:
                    if (ceremonyPortrait >= 0)
                        canvas.SetVisible(ceremonyPortrait, false);
                    canvas.SetVisible(ceremonyTitle, false);
                    foreach (int glyph in ceremonyGlyphs)
                        canvas.SetVisible(glyph, false);
                    canvas.AnimateImage(ceremonyAssembly, CeremonyBackgroundHoldMilliseconds, [hiddenLink, hiddenLink]);
                    break;

                case 6:
                    try
                    {
                        Show(Page.Candidates);
                    }
                    catch (EngineCallException error)
                    {
                        File.WriteAllText(Path.Combine(Context.ModDirectory, "ceremony-error.log"),
                            $"확정 후 계통도 갱신{Environment.NewLine}{error}");
                        throw;
                    }
                    finally
                    {
                        ceremonySound?.Dispose();
                        ceremonySound = null;
                        music?.Resume();
                    }

                    break;
            }

            return;
        }

        if (kind == ScriptEvent.Closing)
        {
            canvas = null;
            Close();
            return;
        }

        if (kind == ScriptEvent.Select)
            UpdateEffectTooltip(canvas, value);
        if (IsEffectAction(value) && kind != ScriptEvent.Select)
            return;

        if (page == Page.Wheel && kind == ScriptEvent.Select)
        {
            int index = value - BattleBadgeAction;
            string? name = (uint)index < wheelBattleNames.Length ? wheelBattleNames[index] : null;
            if (name is not null)
            {
                canvas.SetText(battleTooltipTitle, name);
                var description = battleDescriptions[name];
                int split = description.Length > 23 ? description.LastIndexOf(' ', 23) : -1;
                canvas.SetText(battleTooltipBody, split > 0
                    ? description[..split] + "\n" + description[(split + 1)..] : description);
            }

            SetBattleTooltipVisible(canvas, name is not null);
            return;
        }

        if ((uint)(value - BattleBadgeAction) < wheelBattleNames.Length)
            return;

        int candidateIndex = value - (int)Action.CandidateFirst;
        var lineage = All[lineageIndex];
        if (kind == ScriptEvent.Select)
        {
            bool show = page == Page.Candidates && (uint)candidateIndex < lineage.Titles.Length;
            if (show)
            {
                var title = lineage.Titles[candidateIndex];
                int nodeX = 960 + (int)Math.Round((420 + title.Rank * 332 - 960) * LayoutScale);
                int nodeY = 540 + (int)Math.Round((255 + (int)(title.Row * 133) - 540) * LayoutScale);
                int panelX = nodeX + 58 + HoverWidth <= 1900 ? nodeX + 58 : nodeX - 58 - HoverWidth;
                int panelY = Math.Clamp(nodeY - HoverHeight / 2, 96, 1060 - HoverHeight);
                canvas.SetPosition(hoverNodes[0], panelX, panelY);
                for (int i = 1; i < hoverNodes.Length; i++)
                    canvas.SetPosition(hoverNodes[i], panelX + HoverInset, panelY + HoverTextOffsets[i - 1]);

                for (int i = 0; i < hoverConditions.Length; i++)
                {
                    var (header, status, caption, track, fill, badge) = hoverConditions[i];
                    int x = panelX + HoverInset;
                    int y = panelY + HoverConditionTop + i * HoverConditionStep;
                    canvas.SetPosition(header, x, y);
                    canvas.SetPosition(status, x + HoverConditionStatusOffset, y);
                    canvas.SetPosition(caption, x, y + 34);
                    canvas.SetPosition(track, x, y + 31);
                    canvas.SetPosition(fill, x, y + 31);
                    canvas.SetPosition(badge, x + HoverBarWidth - HoverBadgeWidth, y);
                }

                var state = World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
                var current = state.GetValueOrDefault(officer) ?? new OfficerTitle(balance.StartingPoints, null);
                var eligibility = ReadEligibility();
                canvas.SetText(hoverNodes[1], UniqueName(title.Name) ?? DisplayName(title.Name));

                var description = referenceDescriptions[title.Name];
                canvas.SetText(hoverNodes[2], description[0]);
                canvas.SetText(hoverNodes[3], description[1]);
                bool alreadyAcquired = current.HasAcquired(title.Name);
                int cost = Cost(current, title);
                string? parent = !alreadyAcquired && title.Parent >= 0 ? lineage.Titles[title.Parent].Name : null;
                bool serviceMet = lineage.RequiresService == eligibility.InService;
                canvas.SetText(hoverNodes[4], current.Title == title.Name ? "현재 위명" :
                    SelectionBlock(current, lineage, title, eligibility) ??
                    (alreadyAcquired ? "변경 가능" : "획득 가능"));

                string service = lineage.RequiresService ? "세력 소속" : "세력 미소속";
                int condition = 0;
                DrawCondition(condition++, service, serviceMet ? 1 : 0, 1, "미달성");
                if (parent is not null)
                {
                    DrawCondition(condition++, $"{UniqueName(parent) ?? DisplayName(parent)} 개방",
                        current.HasAcquired(parent) ? 1 : 0, 1, "미개방");
                }

                if (!alreadyAcquired)
                    foreach (var (label, actual, required) in Requirements(title, eligibility))
                    {
                        // 명성 점수 칸 하나는 남겨 둔다.
                        if (condition >= hoverConditions.Length - 1)
                            break;
                        bool jewel = label.StartsWith("보주 ", StringComparison.Ordinal);
                        DrawCondition(condition++, jewel ? $"{label} 개방" : $"{label} {required:N0} 이상",
                            actual, required,
                            actual >= required ? "" : jewel ? "미개방" : $"{required - actual:N0} 남음");
                    }

                if (!alreadyAcquired && cost > 0)
                    DrawCondition(condition++, $"명성 {current.Points:N0} / {cost:N0}", current.Points, cost,
                        current.Points < cost ? $"{cost - current.Points:N0} 남음" : "");
                for (; condition < hoverConditions.Length; condition++)
                    DrawCondition(condition, "", 0, 0);
            }
            else
                for (int i = 0; i < hoverConditions.Length; i++)
                    DrawCondition(i, "", 0, 0);

            foreach (int node in hoverNodes)
                canvas.SetVisible(node, show);
            return;

            void DrawCondition(int index, string caption, long actual, int required, string remaining = "")
            {
                var (header, status, label, track, fill, badge) = hoverConditions[index];
                bool visible = caption.Length > 0;
                bool met = actual >= required;
                if (visible)
                {
                    canvas.SetText(label, caption);
                    if (!met)
                        canvas.SetText(status, remaining);
                    int width = met ? HoverBarWidth :
                        (int)Math.Max(0, actual * (double)HoverBarWidth / required);
                    canvas.SetImageWidth(fill, width);
                    canvas.SetImage(track, met ? conditionMet : conditionUnmet);
                    canvas.SetVisible(fill, width > 0 && width < HoverBarWidth);
                }
                else
                    canvas.SetVisible(fill, false);

                canvas.SetVisible(header, visible);
                canvas.SetVisible(status, visible && !met);
                canvas.SetVisible(label, visible);
                canvas.SetVisible(track, visible);
                canvas.SetVisible(badge, visible && met);
            }
        }

        if (kind != ScriptEvent.Click)
            return;

        if (page == Page.Ceremony)
        {
            if ((value == (int)Action.AdvanceCeremony || value == -1) && ceremonyPhase == 3)
            {
                if (++ceremonyStep == ceremonyMessages.Length)
                {
                    ceremonyPhase = 4;
                    canvas.SetVisible(ceremonyPanel, false);
                    canvas.SetVisible(ceremonyCaption, false);
                    canvas.SetVisible(ceremonyMessage, false);
                    canvas.SetVisible(ceremonyDetail, false);
                    canvas.SetVisible(ceremonyClosingLine, false);
                    canvas.SetVisible(ceremonyNext, false);
                    foreach (int part in ceremonyNameParts)
                        canvas.SetVisible(part, false);
                    canvas.FadeCeremony();
                    canvas.AnimateImage(ceremonyAssembly, TitleDissolve.FrameMilliseconds, ceremonyBoardExit);
                    if (ceremonyPortraitExit.Length > 0)
                        canvas.SyncAnimation(ceremonyPortrait, ceremonyPortraitExit);
                    for (int i = 0; i < ceremonyGlyphCount; i++)
                        canvas.SyncAnimation(ceremonyGlyphs[i], ceremonyGlyphExit[i]);
                }
                else
                {
                    var (heading, detail) = ceremonyMessages[ceremonyStep];
                    canvas.SetText(ceremonyMessage, heading);
                    canvas.SetPosition(ceremonyMessage, 720, 881);
                    canvas.SetText(ceremonyDetail, detail);
                    ShowCeremonyCaption();
                    canvas.SetVisible(ceremonyDetail, ceremonyCaptionImages is null);
                    foreach (int part in ceremonyNameParts)
                        canvas.SetVisible(part, false);
                    canvas.SetVisible(ceremonyClosingLine, false);
                }
            }

            return;
        }

        if (page == Page.Candidates && (value == (int)Action.Candidates || value == -1))
        {
            try
            {
                Show(Page.Wheel);
            }
            catch (Exception error)
            {
                File.WriteAllText(Path.Combine(Context.ModDirectory, "open-error.log"),
                    $"전계통 복귀{Environment.NewLine}{error}");
                throw;
            }

            return;
        }

        if (page == Page.Candidates && (uint)candidateIndex < lineage.Titles.Length)
        {
            var candidate = lineage.Titles[candidateIndex];
            var state = World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
            var current = state.GetValueOrDefault(officer) ?? new OfficerTitle(balance.StartingPoints, null);
            if (CanSelect(current, lineage, candidate, ReadEligibility()))
            {
                selected = candidate;
                page = Page.ConfirmTitle;
                canvas.SetOverlayPage(LineagePageStart + lineageIndex, (int)Page.ConfirmTitle);
                string name = UniqueName(candidate.Name) ?? DisplayName(candidate.Name);
                bool acquired = current.HasAcquired(candidate.Name);
                canvas.SetText(confirmationText, acquired ? $"{name} 위명으로 변경하시겠습니까?"
                    : $"{name} 위명을 획득하시겠습니까?");
                canvas.SetText(confirmationCost, $"필요 명성 {Cost(current, candidate)}   보유 명성 {current.Points}");
                foreach (int node in hoverNodes)
                    canvas.SetVisible(node, false);

                foreach (var (header, status, caption, track, fill, badge) in hoverConditions)
                {
                    canvas.SetVisible(header, false);
                    canvas.SetVisible(status, false);
                    canvas.SetVisible(caption, false);
                    canvas.SetVisible(track, false);
                    canvas.SetVisible(fill, false);
                    canvas.SetVisible(badge, false);
                }
            }

            return;
        }

        switch ((Action)value)
        {
            case Action.EnterLineage when page == Page.Wheel && !canvas.IsAnimating:
                Show(Page.Candidates);
                break;
            case Action.Confirm when page == Page.ConfirmTitle && selected is { } candidate:
                var save = World.SaveData;
                var state = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
                var current = state.GetValueOrDefault(officer) ?? new OfficerTitle(balance.StartingPoints, null);
                if (CanSelect(current, lineage, candidate, ReadEligibility()))
                {
                    string ceremonyStepName = "확정 연출 그림 준비";
                    try
                    {
                        if (ceremonyFrames is null)
                        {
                            using var archive = ZipFile.OpenRead(Asset("lineage-ceremony-flash.zip"));
                            var frames = new int[CeremonyFrameCount];
                            Array.Fill(frames, hiddenLink);
                            ceremonyBoardExit = Enumerable.Repeat(hiddenLink, 11).ToArray();
                            Array.Fill(ceremonyFlashFrames, hiddenLink);

                            for (int i = 91; i <= 131; i++)
                            {
                                var entry = archive.GetEntry(i.ToString())!;
                                using var stream = entry.Open();
                                using var buffer = new MemoryStream();
                                stream.CopyTo(buffer);
                                ceremonyFlashFrames[i] =
                                    canvas.LoadAnimationFrame(buffer.GetBuffer().AsSpan(0, (int)buffer.Length));
                            }

                            ceremonyFrames = frames;
                            ceremonyPortraitExit =
                                TitleDissolve.Load(canvas, ceremonyPortraitImage, ceremonyPortraitTexture, hiddenLink);
                        }

                        ceremonyStepName = "위명 글자 그림 준비";
                        string? uniqueName = UniqueName(candidate.Name);
                        string titleName = uniqueName ?? DisplayName(candidate.Name);
                        ceremonyGlyphCount = 0;

                        if (titleName.Length <= ceremonyGlyphs.Length)
                        {
                            using var glyphArchive = ZipFile.OpenRead(Asset("lineage-ceremony-glyphs.zip"));
                            var glyphs = titleName.Select(character =>
                                glyphArchive.GetEntry(((int)character).ToString())).ToArray();
                            if (glyphs.All(entry => entry is not null))
                            {
                                try
                                {
                                    int x = 960 - (96 + (glyphs.Length - 1) * 86) / 2;
                                    for (int i = 0; i < glyphs.Length; i++)
                                    {
                                        using var stream = glyphs[i]!.Open();
                                        using var buffer = new MemoryStream();
                                        stream.CopyTo(buffer);
                                        var picture = buffer.GetBuffer().AsSpan(0, (int)buffer.Length);
                                        int image = canvas.LoadAnimationFrame(picture);
                                        ceremonyGlyphExit[i] = TitleDissolve.Load(canvas, picture, image, hiddenLink);
                                        canvas.SetImage(ceremonyGlyphs[i], image, independent: true);
                                        canvas.SetPosition(ceremonyGlyphs[i], x + i * 86, 741);
                                    }

                                    ceremonyGlyphCount = glyphs.Length;
                                }
                                catch (EngineCallException error)
                                {
                                    File.WriteAllText(Path.Combine(Context.ModDirectory, "ceremony-glyph-error.log"),
                                        error.ToString());
                                }
                            }
                        }

                        string[] effects = referenceEffects[candidate.Name];
                        int highlights = referenceEffectHighlights[candidate.Name];
                        var applied =
                            effects.Select(effect =>
                                (ActiveEffectDescription(effect.TrimEnd('*')) ??
                                    GrowthEffectDescription(effect.TrimEnd('*'))) is not null).ToArray();
                        for (int i = 0; i < effects.Length; i++)
                            if (effects[i].AsSpan().TrimEnd('*') is "개수" or "개수+" or "개수++")
                                highlights |= 1 << i;

                        string name = World.Protagonist?.GetComponent<OfficerComponent>()?.Name ?? "";
                        bool switching = current.HasAcquired(candidate.Name);
                        ceremonyMessages = new (string Heading, string Detail)[]
                        {
                            ("의 업적이 쌓여", ""),
                            ("실행할 수 있는 행동",
                                string.Join(", ", effects.Where((_, i) => applied[i] && (highlights & (1 << i)) == 0)
                                .Select(effect => effect.TrimEnd('*')))),
                            (switching ? "적용되는 특성" : "획득한 특성",
                                string.Join(", ", effects.Where((_, i) => applied[i] && (highlights & (1 << i)) != 0)
                                .Select(effect => effect.TrimEnd('*'))))
                        }.Where((message, index) => index == 0 || message.Detail.Length > 0).ToArray();
                        string titleLabel = switching ? "변경 위명" : "새 위명";
                        string closingLine = switching ? "위명을 변경했습니다" : "새 칭호를 얻었습니다";
                        string[][] captions = ceremonyMessages.Select((message, index) => index == 0
                            ? new[] { name + message.Heading, titleLabel + "  " + titleName, closingLine }
                            : new[] { message.Heading, message.Detail }).ToArray();
                        ceremonyStepName = "확정 설명 그림 준비";
                        using var captionFont = ZipFile.OpenRead(Asset("lineage-ceremony-caption.zip"));

                        var letters = new Dictionary<char, byte[]>();
                        foreach (char letter in captions.SelectMany(lines => lines).SelectMany(line => line).Distinct())
                        {
                            if (captionFont.GetEntry(((int)letter).ToString()) is not { } entry)
                                continue;

                            using var stream = entry.Open();
                            var mask = new byte[28 * 28];
                            stream.ReadExactly(mask);
                            letters.Add(letter, mask);
                        }

                        ceremonyCaptionImages = captions.All(lines => lines.All(line => line.Length <= 64 &&
                            line.All(letter => letters.ContainsKey(letter))))
                            ? captions.Select(lines => DrawCeremonyCaption(canvas, lines, letters)).ToArray() : null;
                        var unlocked = new HashSet<string>(current.Unlocked ?? []);
                        if (current.Title is { } equipped)
                            unlocked.Add(equipped);
                        unlocked.Add(candidate.Name);

                        state[officer] = current with
                        {
                            Points = current.Points - Cost(current, candidate),
                            SpentPoints = current.SpentPoints + Cost(current, candidate),
                            Title = candidate.Name,
                            Unlocked = unlocked.ToArray(),
                            UniqueTitle = uniqueName
                        };

                        ceremonyStep = 0;
                        ceremonyPhase = 0;
                        ceremonyStepName = "대사와 위명 글자 표시";
                        canvas.SetText(ceremonyTitle, titleName);
                        canvas.SetPosition(ceremonyTitle, Math.Max(320, 960 - titleName.Length * 34), 745);
                        canvas.SetText(ceremonyMessage, ceremonyMessages[0].Heading);
                        canvas.SetPosition(ceremonyMessage, 720 + 24 * name.Length, 881);
                        canvas.SetText(ceremonyNameParts[0], name);
                        canvas.SetText(ceremonyNameParts[1], titleLabel);
                        canvas.SetText(ceremonyNameParts[2], titleName);
                        canvas.SetPosition(ceremonyNameParts[2], switching ? 844 : 820, 910);
                        canvas.SetText(ceremonyClosingLine, closingLine);
                        ceremonyStepName = "칭호 화면 표시";
                        canvas.SetPage((int)Page.Ceremony);
                        canvas.SetVisible(closeButton, false);
                        if (ceremonyPortrait >= 0)
                            canvas.SetVisible(ceremonyPortrait, false);
                        canvas.SetVisible(ceremonyTitle, false);
                        foreach (int glyph in ceremonyGlyphs)
                            canvas.SetVisible(glyph, false);
                        canvas.SetVisible(ceremonyPanel, false);
                        canvas.SetVisible(ceremonyCaption, false);
                        canvas.SetVisible(ceremonyMessage, false);
                        canvas.SetVisible(ceremonyDetail, false);
                        foreach (int part in ceremonyNameParts)
                            canvas.SetVisible(part, false);
                        canvas.SetVisible(ceremonyClosingLine, false);
                        canvas.SetVisible(ceremonyNext, false);
                        canvas.SetVisible(ceremonyFlash, false);
                        ceremonyStepName = "팔괘 연출 시작";
                        if (!canvas.StartCeremony(ceremonyMarker, ceremonyRim, ceremonyCenter, ceremonyBoard,
                                File.ReadAllBytes(Asset("lineage-ceremony-board.mesh")),
                                Shader("ceremony-mesh", "vertex", "vs_5_0"),
                                Shader("ceremony-mesh", "pixel", "ps_5_0")))
                            throw new IOException("위명 확정 연출을 표시할 수 없습니다.");

                        canvas.SetVisible(ceremonyModel, true);
                        canvas.AnimateImage(ceremonyAssembly, CeremonyFrameMilliseconds,
                            ceremonyFrames.AsSpan(0, CeremonyPortraitFrame + 1));
                        canvas.SyncAnimation(ceremonyFlash, ceremonyFlashFrames.AsSpan(0, CeremonyPortraitFrame + 1));
                        canvas.SetVisible(ceremonyFlash, true);
                        ceremonyStepName = "연출 중 공통 메뉴 숨김";
                        canvas.SetGlobalBarHidden(true);
                        ceremonyStepName = "위명과 명성 저장";
                        save.Set(SaveKey, state);
                        RefreshTitleBattleTraits(state);
                        ApplyJewelBoost();
                        page = Page.Ceremony;
                    }
                    catch (Exception error) when (error is IOException or EngineCallException)
                    {
                        canvas.SetGlobalBarHidden(false);
                        Show(Page.Candidates);
                        File.WriteAllText(Path.Combine(Context.ModDirectory, "ceremony-error.log"),
                            $"{ceremonyStepName}{Environment.NewLine}{error}");
                    }

                    if (page == Page.Ceremony)
                    {
                        music?.Pause();
                        ceremonySound = TitleMusic.PlayCeremony(
                            Asset("title-acquisition.wav"), music);
                        if (ceremonySound is null)
                            music?.Resume();
                    }
                }

                break;

            case Action.PreviousLineage:
                MoveLineage(-1);
                break;
            case Action.NextLineage:
                MoveLineage(1);
                break;
            case Action.Cancel:
                Show(Page.Candidates);
                break;
            case Action.Close:
                Close();
                break;
            default:
                if (value == -1)
                {
                    if (page == Page.ConfirmTitle) Show(Page.Candidates);
                    else Close();
                }

                break;
        }
    }

    private void MoveLineage(int direction)
    {
        var view = canvas!;
        bool wheel = page == Page.Wheel;
        if (wheel && view.IsAnimating)
            return;

        int previous = lineageIndex;
        int step = -direction;
        lineageIndex = (previous + step + All.Length) % All.Length;
        Show(page, keepWheelAngle: wheel);
        if (!wheel)
            return;

        Span<int> frames = stackalloc int[FramesPerLineage + 1];
        Span<int> acquiredFrames = stackalloc int[frames.Length];
        Span<int> equippedFrames = stackalloc int[frames.Length];
        int first = previous * FramesPerLineage;

        for (int i = 0; i < frames.Length; i++)
        {
            int frame = (first + i * step + wheelImages.Length) % wheelImages.Length;
            frames[i] = wheelImages[frame];
            if (!wheelProjection && wheelHighlights.HasAcquired)
                acquiredFrames[i] = wheelHighlights.Image(frame, pulse: false);
            if (!wheelProjection && wheelHighlights.HasEquipped)
                equippedFrames[i] = wheelHighlights.Image(frame, pulse: true);
        }

        view.AnimateImage(wheelNode, WheelFrameMilliseconds, frames);
        if (wheelProjection)
            view.SetWheelMotion(previous * 60_000, step * 60_000, FramesPerLineage * WheelFrameMilliseconds);
        if (!wheelProjection && wheelHighlights.HasAcquired)
            view.SyncAnimation(wheelAcquiredNode, acquiredFrames);
        if (!wheelProjection && wheelHighlights.HasEquipped)
            view.SyncAnimation(wheelEquippedNode, equippedFrames);
    }

    private void Show(Page next, bool keepWheelAngle = false)
    {
        var view = canvas!;
        if (page == Page.Ceremony)
            view.SetGlobalBarHidden(false);
        view.SetVisible(closeButton, true);
        var state = World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
        var current = state.GetValueOrDefault(officer) ?? new OfficerTitle(balance.StartingPoints, null);
        if (next == Page.Wheel && !keepWheelAngle)
            lineageIndex =
            Math.Max(0, Array.FindIndex(All, branch => branch.Titles.Any(title => title.Name == current.Title)));

        var lineage = All[lineageIndex];
        var equipped = All.SelectMany(branch => branch.Titles).FirstOrDefault(title => title.Name == current.Title);
        view.SetPage(next == Page.Candidates ? LineagePageStart + lineageIndex : (int)next);

        switch (next)
        {
            case Page.Wheel:
                var wheelEligibility = ReadEligibility();
                int available = lineage.Titles.Count(title => !current.HasAcquired(title.Name) &&
                    CanSelect(current, lineage, title, wheelEligibility));
                int frame = lineageIndex * FramesPerLineage;
                if (!wheelProjection && !keepWheelAngle)
                    view.SetImage(wheelNode, wheelImages[frame]);
                else if (wheelProjection && !keepWheelAngle)
                    view.SetWheelMotion(lineageIndex * 60_000);

                ulong acquired = 0;
                int equippedCell = 0, cell = 0;

                foreach (var branch in All)
                foreach (var title in branch.Titles)
                {
                    cell++;
                    if (title == equipped)
                        equippedCell = cell;
                    if (current.HasAcquired(title.Name))
                        acquired |= 1UL << cell;
                }

                if (wheelProjection)
                    view.SetWheelHighlights(acquired >> 1, equippedCell - 1);
                else if (!keepWheelAngle)
                {
                    wheelHighlights.SetTitles(equippedCell == 0 ? acquired : acquired & ~(1UL << equippedCell),
                        equippedCell);
                    view.SetImage(wheelAcquiredNode,
                        wheelHighlights.HasAcquired ? wheelHighlights.Image(frame, pulse: false) : hiddenLink,
                        independent: true);
                    view.SetImage(wheelEquippedNode,
                        wheelHighlights.HasEquipped ? wheelHighlights.Image(frame, pulse: true) : hiddenLink,
                        independent: true);
                    view.Blink(wheelHighlights.HasEquipped ? wheelEquippedNode : -1, 420);
                }

                view.SetText(wheelTitleNode,
                    UniqueName(current.Title) ?? current.UniqueTitle ?? DisplayName(current.Title));
                view.SetText(wheelPointsNode, current.Points.ToString());
                view.SetImage(wheelSummaryImage, wheelSummaryImages[lineageIndex], independent: true);
                for (int i = 0; i < wheelSummaryNodes.Length; i++)
                    view.SetText(wheelSummaryNodes[i], i == lineageIndex ? $"{available}/{lineage.Titles.Length}" : "");
                break;

            case Page.Candidates:
                view.SetText(lineagePointsNodes[lineageIndex], current.Points.ToString());
                var eligibility = ReadEligibility();

                for (int i = 0; i < lineage.Titles.Length; i++)
                {
                    var candidate = lineage.Titles[i];
                    bool canSelect = CanSelect(current, lineage, candidate, eligibility);
                    bool unlocked = current.HasAcquired(candidate.Name);
                    int effectPanel = acquiredEffectPanels[lineageIndex][i];

                    if (unlocked && !acquiredEffectBound[lineageIndex][i])
                    {
                        try
                        {
                            var picture = textures.Read(Asset($"lineage-acquired-{lineageIndex}-{i}.g1t"));
                            view.SetImage(effectPanel, view.LoadAnimationFrame(picture), independent: true);
                            acquiredEffectBound[lineageIndex][i] = true;
                        }
                        catch (EngineCallException error)
                        {
                            File.WriteAllText(Path.Combine(Context.ModDirectory, "candidate-effect-error.log"),
                                error.ToString());
                        }
                    }

                    view.SetVisible(effectPanel, unlocked && acquiredEffectBound[lineageIndex][i]);
                    bool serviceMet = lineage.RequiresService == eligibility.InService;
                    bool parentUnlocked = true;
                    if (candidate.Parent >= 0)
                    {
                        string parent = lineage.Titles[candidate.Parent].Name;
                        parentUnlocked = current.HasAcquired(parent);
                        view.SetVisible(lineageLinks[lineageIndex][i], unlocked && parentUnlocked);
                    }

                    int cost = Cost(current, candidate);
                    double progress = serviceMet ? 1 : 0;
                    if (!unlocked)
                    {
                        foreach (var (_, metricValue, metricThreshold) in Requirements(candidate, eligibility))
                            progress = Math.Min(progress, Ratio(metricValue, metricThreshold));
                        progress = Math.Min(progress, Ratio(current.Points, cost));
                    }

                    bool equippedHere = current.Title == candidate.Name;
                    int costNode = candidateCosts[lineageIndex][i];
                    if (costNode >= 0)
                        view.SetVisible(costNode, !equippedHere && cost > 0);
                    int progressFrame = (int)(progress * (orbProgress.Length - 1));
                    if (!parentUnlocked && !canSelect)
                        progressFrame = Math.Min(progressFrame, (orbProgress.Length - 1) * 3 / 4);
                    else if (!canSelect)
                        progressFrame = Math.Min(progressFrame, orbProgress.Length - 2);

                    int orb = candidateOrbs[lineageIndex][i];
                    if (equippedHere)
                        view.AnimateImage(orb, 85, orbActive, loop: true);
                    else if (canSelect)
                        view.SetImage(orb, unlocked ? orbOwned : orbReady, independent: true);
                    else
                    {
                        if (orbProgress[progressFrame] < 0)
                        {
                            var picture = textures.Read(Asset($"lineage-orb-progress-{progressFrame}.g1t"));
                            orbProgress[progressFrame] = view.LoadImage(picture);
                        }

                        view.SetImage(orb, orbProgress[progressFrame], independent: true);
                    }
                }

                break;
        }

        page = next;
        if (page == Page.Wheel)
        {
            var originalBattle = equipped is null ? null : referenceBattle[equipped.Name];
            view.SetVisible(wheelDescriptionFirst, equipped is not null);
            view.SetVisible(wheelDescriptionSecond, equipped is not null);
            if (equipped is not null)
            {
                var lines = referenceDescriptions[equipped.Name];
                view.SetText(wheelDescriptionFirst, lines[0]);
                view.SetText(wheelDescriptionSecond, lines[1]);
            }

            wheelEffectTitle = equipped;
            DrawEffects(view, wheelEffectRows, equipped, centerOnWheel: true);
            string? order = originalBattle?.Order;
            view.SetImage(wheelOrdersPanel, order is null ? wheelBodyImage : wheelOrdersImage, independent: true);
            view.SetVisible(wheelOrdersPanel, originalBattle is not null);
            view.SetVisible(wheelOrderLabel, order is not null);
            view.SetVisible(wheelOrder, order is not null);
            view.SetVisible(wheelTacticsLabel, originalBattle is not null);
            SetBattleTooltipVisible(view, false);
            using var badges = ZipFile.OpenRead(Asset("lineage-battle-badges.zip"));
            SetBadge(0, wheelOrder, order, "order");
            for (int i = 0; i < wheelTactics.Length; i++)
                SetBadge(i + 1, wheelTactics[i],
                    originalBattle?.Tactics is { } tactics && i < tactics.Length ? tactics[i] : null, "tactic");

            void SetBadge(int index, int node, string? name, string group)
            {
                wheelBattleNames[index] = name;
                if (name is not null)
                {
                    if (!wheelBattleImages.TryGetValue(name, out int image))
                    {
                        var entry = badges.GetEntry($"{group}/{name}.g1t")!;
                        using var input = entry.Open();
                        var bytes = new byte[checked((int)entry.Length)];
                        input.ReadExactly(bytes);
                        image = view.LoadImage(bytes);
                        wheelBattleImages.Add(name, image);
                    }

                    view.SetImage(node, image, independent: true);
                }

                view.SetVisible(node, name is not null);
            }
        }
    }

    private void SetBattleTooltipVisible(GameCanvas view, bool visible)
    {
        view.SetVisible(battleTooltip, visible);
        view.SetVisible(battleTooltipTitle, visible);
        view.SetVisible(battleTooltipBody, visible);
    }

    private void DrawEffects(GameCanvas view, (int Plate, int Text, int Star)[] nodes, Title? title,
        bool centerOnWheel = false)
    {
        string[] effects = title is null ? [] : referenceEffects[title.Name];
        int highlights = centerOnWheel && title is not null ? referenceEffectHighlights[title.Name] : 0;

        for (int i = 0; i < nodes.Length; i++)
        {
            var (plate, text, star) = nodes[i];
            bool visible = i < effects.Length;
            bool major = visible && effects[i].EndsWith('*');
            view.SetVisible(plate, visible);
            view.SetVisible(text, visible);
            view.SetVisible(star, major);

            if (visible)
            {
                string label = major ? effects[i][..^1] : effects[i];
                if (centerOnWheel)
                {
                    view.SetImage(plate, (highlights & (1 << i)) != 0 ? wheelEffectRowBright : wheelEffectRow,
                        independent: true);
                    int width = label.Sum(character => character is ' ' or '+' ? 9 : 18);
                    view.SetPosition(text, 34 + (166 - width) / 2, 151 + i * 24);
                }

                view.SetText(text, label);
            }
        }
    }

    private Eligibility ReadEligibility()
    {
        var character = World.GetOfficer(officer);
        var person = World.Officer(officer);
        var affiliation = character.GetComponent<OfficerAffiliationComponent>()!.Read();
        var training = character.GetComponent<OfficerTrainingComponent>()!;
        var skills = new byte[TitleCondition.SkillCount + 1];
        for (byte id = 1; id <= TitleCondition.SkillCount; id++)
            skills[id] = (byte)training.GetSkill(id);

        // 보주는 주인공에게만 있다.
        var opened = World.GetPlayer().Jewels.Read().Opened;
        int jewels = jewelBits.Count(raw => (opened[raw >> 3] & (1 << (raw & 7))) != 0);
        return new(affiliation.ForceId.HasValue, person.MartialFame, person.CivilFame, person.Infamy, person.Gold,
            skills, jewels, ReadDuelWins(), opened);
    }

    // 주인공의 단기접전 승리 횟수. 보주 개방조건 "단기접전 N회 승리"가 읽는 값이다.
    // 대련 승리도 들어간다. 게임 자료 뿌리(모듈+0x2E98BC8가 가리키는 곳)의 +0x5C8A, 16비트.
    private const int GameRootPointer = 0x2E98BC8;
    private const int DuelWinsOffset = 0x5C8A;

    private static int ReadDuelWins()
    {
        nint root = (nint)BitConverter.ToInt64(GameCode.Read(GameCode.ModuleBase + GameRootPointer, sizeof(long)));
        return root == 0 ? 0 : BitConverter.ToUInt16(GameCode.Read(root + DuelWinsOffset, sizeof(ushort)));
    }

    // 조용한 대련(Practice quiet)은 원본 승패 기록을 건너뛰므로, 승수에 넣을 곳에서 직접 하나 올린다.
    private static void AddDuelWin()
    {
        nint root = (nint)BitConverter.ToInt64(GameCode.Read(GameCode.ModuleBase + GameRootPointer, sizeof(long)));
        if (root != 0)
            GameCode.Write(root + DuelWinsOffset,
                BitConverter.GetBytes((ushort)Math.Min(ushort.MaxValue, ReadDuelWins() + 1)));
    }

    private void ShowCeremonyCaption()
    {
        var view = canvas!;
        if (ceremonyCaptionImages is { } images)
        {
            try
            {
                view.SetImage(ceremonyCaption, images[ceremonyStep], independent: true);
            }
            catch (EngineCallException error)
            {
                ceremonyCaptionImages = null;
                File.WriteAllText(Path.Combine(Context.ModDirectory, "ceremony-caption-error.log"), error.ToString());
            }
        }

        view.SetVisible(ceremonyCaption, ceremonyCaptionImages is not null);
        view.SetVisible(ceremonyMessage, ceremonyCaptionImages is null);
    }

    private int DrawCeremonyCaption(GameCanvas view, string[] lines, Dictionary<char, byte[]> letters)
    {
        const int width = 512, height = 128, glyph = 28;
        var picture = new byte[56 + width * height * 4];
        using var archive = ZipFile.OpenRead(Asset("lineage-ceremony-glyphs.zip"));
        using var template = archive.Entries[0].Open();
        template.ReadExactly(picture.AsSpan(0, 56));
        System.Buffers.Binary.BinaryPrimitives.WriteInt32LittleEndian(picture.AsSpan(8), picture.Length);
        picture[38] = 0x79;

        for (int row = 0; row < lines.Length; row++)
        {
            string line = lines[row];
            int advance = Math.Min(23, (width - 10) / Math.Max(1, line.Length));
            int left = 4;

            for (int col = 0; col < line.Length; col++)
            {
                char letter = line[col];
                if (letter == ' ')
                {
                    left += Math.Max(1, advance / 2);
                    continue;
                }

                byte[] mask = letters[letter];
                int side = Math.Min(glyph, advance + 3);

                for (int y = 0; y < glyph; y++)
                for (int x = 0; x < side; x++)
                {
                    int at = 56 + ((4 + row * 39 + y) * width + left + x) * 4;
                    byte alpha = mask[y * glyph + x * glyph / side];
                    if (alpha <= picture[at + 3])
                        continue;

                    picture[at] = (byte)(row == 1 ? 145 : 193);
                    picture[at + 1] = (byte)(row == 1 ? 201 : 221);
                    picture[at + 2] = 248;
                    picture[at + 3] = alpha;
                }

                left += advance;
            }
        }

        Outline(picture, width, height, 2);
        return view.LoadAnimationFrame(picture);
    }

    private static void Outline(byte[] picture, int width, int height, int radius)
    {
        byte[] original = (byte[])picture.Clone();
        for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
        {
            int at = 56 + (y * width + x) * 4;
            int fill = original[at + 3];
            if (fill == 255)
                continue;

            int edge = fill;
            for (int dy = Math.Max(-radius, -y); dy <= Math.Min(radius, height - 1 - y); dy++)
            for (int dx = Math.Max(-radius, -x); dx <= Math.Min(radius, width - 1 - x); dx++)
                if (dx * dx + dy * dy <= radius * radius)
                    edge = Math.Max(edge, original[at + (dy * width + dx) * 4 + 3]);
            int border = edge * (255 - fill) / 255;
            if (border == 0)
                continue;

            int alpha = fill + border;
            picture[at] = (byte)((original[at] * fill + 15 * border) / alpha);
            picture[at + 1] = (byte)((original[at + 1] * fill + 22 * border) / alpha);
            picture[at + 2] = (byte)((original[at + 2] * fill + 31 * border) / alpha);
            picture[at + 3] = (byte)alpha;
        }
    }

    private int BaseCost(Title candidate) => conditions[candidate.Name].Points;

    private int Cost(OfficerTitle current, Title candidate) =>
        current.HasAcquired(candidate.Name) ? 0 : BaseCost(candidate);

    // 재야 장수를 상인 계통에 넣을지 정할 때 쓰는 소지금 기준. 같은 단계의 상인 위명 조건을 따른다.
    private int MerchantGold(int rank) =>
        conditions[All[5].Titles.First(title => title.Rank == rank).Name].Gold;

    private static double Ratio(long value, int threshold) =>
        threshold <= 0 ? 1 : Math.Clamp((double)value / threshold, 0, 1);

    // 표에서 0 이 아닌 조건만 늘어놓는다. 명성 점수는 비용이라 따로 다룬다.
    private IEnumerable<(string Label, long Value, int Threshold)> Requirements(Title candidate,
        Eligibility eligibility)
    {
        var condition = conditions[candidate.Name];
        if (condition.MartialFame > 0)
            yield return ("무명", eligibility.MartialFame, condition.MartialFame);
        if (condition.CivilFame > 0)
            yield return ("문명", eligibility.CivilFame, condition.CivilFame);
        if (condition.Infamy > 0)
            yield return ("악명", eligibility.Infamy, condition.Infamy);
        if (condition.Gold > 0)
            yield return ("소지금", eligibility.Gold, condition.Gold);
        if (condition.SkillTotal > 0)
            yield return ("특기 합계", eligibility.SkillTotal, condition.SkillTotal);
        if (condition.SkillId > 0)
            yield return ($"특기 {SkillName(condition.SkillId)}", eligibility.Skills?[condition.SkillId] ?? 0,
                condition.SkillLevel);
        if (condition.Jewels > 0)
            yield return ("개방 보주", eligibility.Jewels, condition.Jewels);
        if (condition.DuelWins > 0)
            yield return ("단기접전 승리", eligibility.DuelWins, condition.DuelWins);

        foreach (ushort id in condition.RequiredJewels)
        {
            var (raw, name) = jewelDefinitions[id];
            bool opened = eligibility.OpenedJewels is { } bits && (bits[raw >> 3] & (1 << (raw & 7))) != 0;
            yield return ($"보주 {name}", opened ? 1 : 0, 1);
        }
    }

    // 게임 특기 번호 1~24는 무장정보 기능 탭의 순서(임무·지모·병과·군사 줄, 왼쪽부터)와 같다.
    private static readonly string[] SkillNames = Wind.Stories.StoryRule.Skills;

    private static string SkillName(byte id) =>
        id is >= 1 && id <= SkillNames.Length ? SkillNames[id - 1] : $"{id}번";

    private bool CanSelect(OfficerTitle current, Lineage lineage, Title candidate, Eligibility eligibility) =>
        current.Title != candidate.Name && SelectionBlock(current, lineage, candidate, eligibility) is null;

    // 모드 폴더에 이 파일이 있으면 소속·선행 위명·능력·명성 조건을 모두 건너뛴다(게임 안 시험용).
    private const string TestConditionsFile = "title_test_conditions";

    private string? SelectionBlock(OfficerTitle current, Lineage lineage, Title candidate, Eligibility eligibility)
    {
        if (File.Exists(Path.Combine(Context.ModDirectory, TestConditionsFile)))
            return null;
        if (lineage.RequiresService != eligibility.InService)
            return "소속 조건 미달";
        if (current.HasAcquired(candidate.Name))
            return null;

        if (candidate.Parent >= 0)
        {
            string requiredTitle = lineage.Titles[candidate.Parent].Name;
            if (!current.HasAcquired(requiredTitle))
                return "선행 위명 미개방";
        }

        foreach (var (label, value, threshold) in Requirements(candidate, eligibility))
            if (value < threshold)
                return label.StartsWith("보주 ", StringComparison.Ordinal) ? $"{label} 미개방" : $"{label} 부족";
        return current.Points < BaseCost(candidate) ? "명성 점수 부족" : null;
    }

    private void Close()
    {
        ceremonySound?.Dispose();
        ceremonySound = null;
        music?.Dispose();
        music = null;

        canvas?.Close();
        canvas = null;
        wheelHighlights?.Dispose();
        wheelHighlights = null!;
        selected = null;
    }
}
