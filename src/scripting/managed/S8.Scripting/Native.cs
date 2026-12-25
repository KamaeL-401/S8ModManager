using System.Runtime.InteropServices;

namespace S8.Scripting;

public static class NativeContract
{
    public static readonly uint Version = (uint)typeof(NativeContract).Assembly.GetName().Version!.Major;
}

[Flags]
public enum NativeCapability : ulong
{
    None = 0,
    Ui = 1,
    GameData = 2,
    Memory = 4
}

public enum ConnectionStatus
{
    Ready = 0,
    InvalidApi = -1,
    ApiVersionMismatch = -2,
    UnsupportedGameBuild = -3,
    CodeMismatch = -4,
    MissingCapability = -5,
    RuntimeUnavailable = -6,
    ScriptFailure = -7,
    InvalidBinding = -8,
    MemoryAccessDenied = -9,
    StaleSession = -10
}

[StructLayout(LayoutKind.Sequential)]
public struct EngineConnection
{
    public ConnectionStatus Status;
    public uint GameBuild;
    public NativeCapability Capabilities;
}

public enum ScriptEvent
{
    Open,
    Select,
    Click,
    Closing,
    Closed,
    Resume,
    TextInput,
    NumberInput,
    Configure,
    MenuClick,
    WindowClick,
    WindowClosing,
    TreeClick,
    BattleTurnStarted,
    BattleUnitActionEnded,
    BattleTurnEnded,
    BattleSessionEnded,
    DomesticActivityCompleted,
    TalkCompleted,
    MonthChanged,
    CouncilEntered,
    CouncilRoomReady,
    TabChanged,
    OptionChanged,
    BackgroundRequested,
    CityIncomeRequested,
    BattleStatRequested,
    SchemeRequested,
    InspectionCostRequested,
    TacticReceiveRequested,
    TacticUsesRequested,
    TacticEnvironmentRequested,
    TacticAreaRequested,
    CanvasAnimationEnded,
    OfficerDetailsRequested,
    TavernMissionCompleted,
    ChronicleEventCompleted,
    ChronicleResultRequested,
    PrivateRecruitmentConfirmed,
    SliderChanged,
    TitleScreenShown,
    OfficerBasicRowRequested,
    PlayerReady,
    ConfirmAnswered,
    RowHovered,
    MarchStarting,
    MarchEnded,
    BattleReplayStarting,
    MarchConfirmed,
    UnitReturned,
    WorkResearchRequested,
    RecruitmentConfirmed,
    CouncilRecruitmentReported,
    BattleGroupPlaqueClicked,
    // 플레이어가 연의전 화면에서 모드 연의전 사건을 실행했다: owner = 칸(0~4). ChronicleEvents 를 보라.
    ChronicleEventRun,
    ChronicleSceneClosed,
    // 시설 메뉴(궁성·사당·주점·공방)에 모드 메뉴를 붙이기 직전: value = MenuSurface.
    // 여기서 SetMenuHidden·SetMenuDisabled 로 바꾼 상태가 지금 열리는 메뉴에 바로 쓰인다.
    FacilityMenuOpening,
    OutingMapRequested,
    // 교류 「기증」이 받아들여져 교류 화면으로 돌아왔다: officer = 준 장수 | 받은 장수가 술에 흥미 << 16, value = 받은 장수 | 명품 번호 << 16.
    PresentCompleted,
    // 야간 평정의 임무명령 창이 닫혔다(night_work_decide.inl). value 1 = 결과를 반영함.
    NightWorkClosed,
    ForceDetailsRequested,
    // Asked while the gate menu builds 「외출」. Call GameCanvas.SetOutingBlocked(true) to grey it out.
    OutingBlockQuery,
    CityHoldElapsed,
    SaveRestoring,
    ForceFactionsRequested
}

internal enum Operation
{
    ShowDialog,
    CloseDialog,
    SetRow,
    InputText,
    InputNumber,
    ReadInputText,
    GetPersonality,
    ReadPersonalityName,
    ReadPersonalityDescription,
    InspectMemory,
    ReadMemory,
    WriteMemory,
    GetSession,
    RegisterMenu,
    RegisterWindowRow,
    RequestOverlay,
    ReadGameState,
    SubmitGameCommand,
    SetWindowDirty,
    SetTreeNodes,
    SetTreeFooter,
    GetTreeCategory,
    GetGemCategory,
    ReadSelection,
    ReleaseUiRegistration,
    ReadBattleUnits,
    SetBattleSoldiers,
    ShowBattlePersonality,
    GetBattleContext,
    GetWorldContext,
    ResolveOfficer,
    ResolveCity,
    ShowOfficerDialogue,
    ReadEntityValue,
    SetEntityValue,
    AddEntityValue,
    AddFriendshipTokens,
    ReadOfficerAffiliation,
    ReadCityAffiliation,
    QueryOfficerActionAvailability,
    ReadCityAttackCandidates,
    RequestDomesticActivity,
    RequestCityMarch,
    ReadCityMarchResult,
    ReadWorldSaveData,
    StageWorldSaveData,
    ReadPlayerPrivilege,
    RequestPrivilegedCityMarch,
    DisableDialogRow,
    ReadCityName,
    CloseCouncilRoom,
    OpenCouncilRoom,
    RegisterUiSprite,
    FindUiSprite,
    ApplyUiSprite,
    ReadBattleSoldiers,
    SetFormButtonBounds,
    HideFormDecoration,
    SetFormButtonLabel,
    SetFormButtonIcon,
    ReadArchiveResource,
    SetJewelForceMask,
    SetTraitCatalog,
    SetDialogTabs,
    SetRowBadge,
    SetOptionsTab,
    ReadModList,
    SetModEnabled,
    NewUiId,
    SetBackground,
    SetEffectShare,
    ReadEffectShare,
    ShowPersonality,
    AddCityIncome,
    WatchCityIncome,
    WatchBattleStat,
    AddBattleStat,
    ReadBattleStatUnit,
    AddBattleMorale,
    WatchScheme,
    AddSchemeEffect,
    WatchInspectionCost,
    AddInspectionCost,
    WatchTacticReceive,
    WatchTacticUses,
    WatchTacticEnvironment,
    WatchTacticArea,
    QueueTacticActivation,
    Canvas,
    ReadOfficerName,
    RegisterOfficerDetailsTab,
    SetOfficerDetails,
    ShowRecruitmentResult,
    SetChronicleResultFame,
    OpenPrivateRecruitment,
    ShowTavernFameReward,
    RegisterTavernRequests,
    IsGameFileReplaced,
    SetMenuHidden,
    ScenarioTab,
    RegisterOfficerBasicRow,
    SetOfficerBasicRow,
    SetRaidLethalBonus,
    SetDuelCardFloor,
    SetTavernOffers,
    RequestPlayerReady,
    ShowConfirm,
    ShowCityMap,
    ShowTurningPoint,
    SetTurningPointPictures,
    ChooseForceOnMap,
    SetHeaderCaption,
    SetAiPolicy,
    SetAiParameter,
    SetAiRegionWeight,
    SetAiEventRule,
    LimitMarchRelief,
    SetForceUnitCapacity,
    AskConfirm,
    SetWorkResearchCard,
    SetWorkResearchCommand,
    SetForceSoldierTypes,
    SetForcePublicOrderBonus,
    SetForceBuildingGuard,
    WatchRecruitment,
    TakeRecruits,
    ReadOfficerTroopCapacity,
    SetOfficerPrivates,
    ReadWorkGain,
    ReadCityWorkBalance,
    ReadOfficerSalary,
    SetWorkOrder,
    ReadListOrder,
    SetCityFacilityIcon,
    SetCityFacilitySite,
    SetConstructionRun,
    SetCityDomesticBonus,
    SetWorkDutyLabel,
    SetCityMilitaryBonus,
    SetBattleGroupPlaque,
    SetChronicleEvent,
    ReadChronicleEventDone,
    RearmChronicleEvent,
    PlayEventTalk,
    PlayChronicleScene,
    ShowChronicleResult,
    HoldChronicleScreen,
    ReadWorkOrderLimit,
    ChooseOfficer,
    PlayEventTalkWaiting,
    StartPractice,
    ExchangeCommand,
    ShowTalkLines,
    PickTalent,
    SetOfficerCity,
    SageOfficer,
    OfficerItems,
    MoveItem,
    AskTalkChoice,
    NightWorkDecide,
    DutyMerit,
    WriteWindOfficers,
    SceneDuel,
    OfficerFate,
    PredictAlliance,
    SetNightPicture,
    HoldCityEvents,
    RegisterForceDetailsTab,
    SetForceDetailsPage,
    SetForceDetailsPreview,
    SetForceDetailsMap,
    ReadChronicleCompletions,
    SetOfficialScenes,
    PlayMovie,
    SetBattleObjectives,
    SceneAssassin
}

[StructLayout(LayoutKind.Sequential)]
public unsafe struct NativeApi
{
    public uint Version, Size;
    public EngineConnection Connection;
    public delegate* unmanaged[Cdecl]<int, ulong, long, void*, uint, long> Invoke;
}

public static unsafe class Native
{
    [ThreadStatic]
    private static NativeApi* api;

    public static nint Enter(NativeApi* value)
    {
        nint previous = (nint)api;

        api = value;
        return previous;
    }

    public static void Leave(nint previous) => api = (NativeApi*)previous;

    internal static long Call(Operation operation, ulong target = 0, long argument = 0, void* data = null,
        uint bytes = 0)
    {
        if (api == null)
            throw new InvalidOperationException("Engine calls require a game callback.");

        NativeCapability needed = operation switch
        {
            Operation.ShowBattlePersonality or Operation.ShowPersonality or Operation.QueueTacticActivation
                => NativeCapability.GameData | NativeCapability.Ui,
            Operation.PlayMovie or Operation.SetOfficialScenes or Operation.ShowOfficerDialogue
                or Operation.ShowRecruitmentResult or Operation.PlayEventTalk or Operation.PlayChronicleScene
                or Operation.ShowChronicleResult or Operation.HoldChronicleScreen =>
                NativeCapability.GameData | NativeCapability.Ui,
            Operation.ResolveOfficer or Operation.ResolveCity => NativeCapability.GameData,
            Operation.ReadEntityValue or Operation.SetEntityValue or Operation.AddEntityValue =>
                NativeCapability.GameData,
            Operation.AddFriendshipTokens => NativeCapability.GameData,
            Operation.PredictAlliance => NativeCapability.GameData,
            Operation.ReadOfficerAffiliation or Operation.ReadCityAffiliation => NativeCapability.GameData,
            Operation.QueryOfficerActionAvailability => NativeCapability.GameData,
            Operation.ReadCityAttackCandidates or Operation.RequestDomesticActivity => NativeCapability.GameData,
            Operation.SetAiPolicy or Operation.SetAiParameter or Operation.SetAiRegionWeight
                or Operation.SetAiEventRule or
            Operation.SetBattleObjectives => NativeCapability.GameData,
            Operation.RequestCityMarch => NativeCapability.GameData | NativeCapability.Ui,
            Operation.RequestPrivilegedCityMarch => NativeCapability.GameData | NativeCapability.Ui,
            Operation.ReadPlayerPrivilege or Operation.ReadCityName or Operation.ReadOfficerName =>
                NativeCapability.GameData,
            Operation.ReadWorldSaveData or Operation.StageWorldSaveData or Operation.ReadChronicleCompletions =>
                NativeCapability.GameData,
            Operation.ReadCityMarchResult => NativeCapability.GameData,
            Operation.ReadBattleUnits or Operation.SetBattleSoldiers or Operation.AddBattleMorale
                or Operation.ReadBattleSoldiers or Operation.GetBattleContext or Operation.GetWorldContext or
            Operation.GetPersonality or Operation.ReadPersonalityName or Operation.ReadPersonalityDescription
                => NativeCapability.GameData,
            Operation.InspectMemory or Operation.ReadMemory or Operation.WriteMemory or Operation.GetSession
                => NativeCapability.Memory,
            Operation.ReadGameState or Operation.SubmitGameCommand or Operation.GetGemCategory
                or Operation.SetJewelForceMask or
            Operation.SetTraitCatalog or Operation.SetBackground or Operation.AddCityIncome or Operation.WatchCityIncome
            or Operation.WatchScheme or Operation.AddSchemeEffect or Operation.SetRaidLethalBonus
            or Operation.SetDuelCardFloor or Operation.SetForceSoldierTypes or Operation.SetForcePublicOrderBonus
            or Operation.SetCityDomesticBonus or Operation.SetCityMilitaryBonus or Operation.SetBattleGroupPlaque
            or Operation.SetChronicleEvent or Operation.ReadChronicleEventDone or Operation.RearmChronicleEvent
            or Operation.SetForceBuildingGuard or
            Operation.WatchInspectionCost or Operation.AddInspectionCost or
            Operation.WatchRecruitment or Operation.TakeRecruits or Operation.ReadOfficerTroopCapacity or
            Operation.SetOfficerPrivates or Operation.ReadWorkGain or Operation.ReadCityWorkBalance or
            Operation.ReadOfficerSalary or Operation.SetWorkOrder or Operation.ReadWorkOrderLimit or
            Operation.WatchBattleStat or Operation.AddBattleStat or Operation.ReadBattleStatUnit or
            Operation.WatchTacticReceive or Operation.WatchTacticUses or Operation.WatchTacticEnvironment
            or Operation.WatchTacticArea or
            Operation.WriteWindOfficers or Operation.SetNightPicture or Operation.SceneAssassin
                => NativeCapability.GameData,
            // Kept by the manager itself, not the game: any mod may share trait effects.
            Operation.SetEffectShare or Operation.ReadEffectShare or Operation.NewUiId => 0,
            _ => NativeCapability.Ui
        };

        if ((api->Connection.Capabilities & needed) != needed)
            throw new EngineCallException(ConnectionStatus.MissingCapability, operation.ToString());

        long result = api->Invoke((int)operation, target, argument, data, bytes);

        if (result < 0)
            throw new EngineCallException((ConnectionStatus)result, operation.ToString());

        return result;
    }

    // Menu, window and dialog events carry these numbers without the registering mod.
    // An SDK counter would repeat across NativeAOT mods, which each have their own copy.
    internal static int NewUiId() => checked((int)Call(Operation.NewUiId));

    internal static string ReadString(Operation operation, ulong target = 0, long argument = 0)
    {
        char* buffer = stackalloc char[4096];
        int length = checked((int)Call(operation, target, argument, data: buffer, bytes: 8192));

        return new string (buffer, 0, length);
    }
}

public sealed class EngineCallException(ConnectionStatus status,
    string operation) : InvalidOperationException($"Engine operation {operation} rejected: {status}")
{
    public ConnectionStatus Status { get; } = status;
}
