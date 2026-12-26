#pragma once
#include <cstdint>

namespace s8::scripting {
  inline constexpr std::uint32_t api_version = 23;
  inline constexpr std::uint64_t ui_capability = 1, data_capability = 2, memory_capability = 4;
  enum class Status : int {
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
  };

  struct Connection {
    Status status;
    std::uint32_t game_build;
    std::uint64_t capabilities;
  };


  constexpr const wchar_t *status_message(Status status) {
    switch (status) {
    case Status::Ready:
      return L"연결 완료";

    case Status::ApiVersionMismatch:
      return L"C++ API와 C# SDK 버전이 다릅니다.";

    case Status::UnsupportedGameBuild:
      return L"지원하지 않는 게임 실행 파일입니다. C++ 바인딩 업데이트가 필요합니다.";

    case Status::CodeMismatch:
      return L"게임 내부 코드가 분석 기준과 다릅니다. 네이티브 UI 연결을 중단했습니다.";

    case Status::MissingCapability:
      return L"현재 연결은 모드가 요구하는 기능을 제공하지 않습니다.";

    case Status::RuntimeUnavailable:
      return L"C# Host 또는 .NET 10 런타임을 불러오지 못했습니다.";

    case Status::ScriptFailure:
      return L"C# 스크립트 로드 또는 실행에 실패했습니다.";

    case Status::InvalidBinding:
      return L"검증된 엔진 연결과 전달된 API 정보가 다릅니다.";

    case Status::MemoryAccessDenied:
      return L"메모리 범위 또는 접근 권한이 요청과 맞지 않습니다.";

    case Status::StaleSession:
      return L"게임 세션이 변경되어 이전 참조를 사용할 수 없습니다.";

    default:
      return L"네이티브 API 함수 테이블이 올바르지 않습니다.";
    }
  }
  // Inferred engine bindings and manager memory services; no editor commands.
  enum class Event : int {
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
    OfficerDetailsRequested, // an officer dialog mod tab opened: goes only to the mod that registered it
    TavernMissionCompleted,
    ChronicleEventCompleted,
    ChronicleResultRequested,
    PrivateRecruitmentConfirmed,
    SliderChanged, // canvas slider moved by the player: owner = canvas owner, action = slider index
    TitleScreenShown, // title menu became visible and no canvas is open: a passive canvas may open now
    OfficerBasicRowRequested, // officer dialog basic tab filled: value = officer; answer with SetOfficerBasicRow
    PlayerReady, // once after RequestPlayerReady, when the city command screen is idle under the player's phase
    ConfirmAnswered, // ShowConfirm's dialog closed: officer = the caller's token, value = 1 yes, 0 no
    RowHovered, // the mouse came over a row of a List dialog: owner = the dialog, action = the row's action
    MarchStarting, // a march is about to be carried out, before its armies are made and its battle decided:
                   // owner = the city it leaves, value = the city it goes to | its commanding officer << 8 (0 where the game gave none)
    MarchEnded, // the same march has returned (a battle the player commands is still to be fought): the two cities as MarchStarting
    BattleReplayStarting, // the month's battles are being shown and this one is next, before its map: owner =
                          // attacking city | defending city << 8 | attacker won << 16, value = its place in the month
    MarchConfirmed, // the player has settled the formation of a march that MarchStarting marked (value bit 24) and
                    // it will be carried out; the other side's army is still to be made: the two cities as MarchStarting
    UnitReturned, // a battle is being settled and one unit's soldiers have gone back to a city: owner = the city,
                 // value = soldiers left | soldiers it took out << 16 (each at most 65535)
    // The work-support screen's research tab: owner = what (0 the cards are asked for, 1 the player pressed
    // 「지원」 on a card, 2 the player chose one of the game's own works instead) | card << 8.
    // Answer with SetWorkResearchCard.
    WorkResearchRequested,
    // 징병이 확정되어 병사가 들어왔다(군주 징병은 도시 병사, 장수에게 맡긴 징병은 세력 병사; 플레이어·AI 모두):
    // owner = 징병한 무장, value = 들어온 수.
    // TakeRecruits 로 그 가운데 일부를 덜어 갈 수 있다. WatchRecruitment(1) 뒤에만 온다.
    RecruitmentConfirmed,
    // 평정에서 한 군주 징병의 결과 대사(「…명을 징병」)가 평정 기록에 올라간 뒤. 이때 띄운 대사는 그 아래에 이어진다.
    // 병사가 실제로 들어온 징병 뒤에만 온다: owner = 0, value = 징병한 무장. WatchRecruitment(1) 뒤에만 온다.
    CouncilRecruitmentReported,
    // 출진 부대 상세 화면에서 부대장 이름 아래 전투단 명판을 눌렀다: owner = 부대장 무장 번호.
    BattleGroupPlaqueClicked,
    // 플레이어가 연의전 화면에서 모드 연의전 사건(SetChronicleEvent)을 실행했다: owner = 칸(0~16). 사건은 이미 완료로
    // 적혔다. 이 안에서 창을 띄울 수 있다.
    ChronicleEventRun,
    ChronicleSceneClosed,
    // 시설 메뉴(궁성·사당·주점·공방)에 모드 메뉴를 붙이기 직전: value = MenuSurface. 여기서 SetMenuHidden 으로
    // 바꾼 상태가 지금 열리는 메뉴에 바로 쓰인다.
    FacilityMenuOpening,
    OutingMapRequested,
    // 교류 「기증」이 받아들여져 교류 화면으로 돌아왔다: officer = 준 장수 | 받은 장수가 술에 흥미 << 16, value = 받은 장수 | 명품 번호 << 16.
    PresentCompleted,
    // 야간 평정의 임무명령 창이 닫혔다(night_work_decide.inl). value 1 = 결과를 반영함.
    NightWorkClosed,
    ForceDetailsRequested,
    // 성문 메뉴의 「외출」을 만들 때 묻는다. 막아야 하면 모드가 캔버스 46 번 명령으로 알린다(전역 지방).
    OutingBlockQuery,
    CityHoldElapsed,
    // 63 and 64 are taken by the next version.
    OfficerDetailsClicked = 65, // a button on the mod's officer dialog tab: owner = button slot, value = officer
    CanvasNumberAccepted = 66,
    OfficerOverlayRequested = 67,
    OfficerOverlayClicked = 68
  };
  enum class Operation : int {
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
    SetRaidLethalBonus, // target = signed percent added to the player's raid lethal-wound chance
    SetDuelCardFloor, // target = officer ID, argument = lowest plain duel card value (0 off)
    SetTavernOffers,  // see TavernRequests below
    RequestPlayerReady, // raise Event::PlayerReady once the player can act on the city screen
    ShowConfirm, // the game's yes/no dialog: target = token, data = UTF-16 text with terminator
    // the middle map with cities highlighted: data = city IDs (bytes), queued after earlier screens;
    // target = 1 hides the council's command menu meanwhile
    ShowCityMap,
    // the turning-point activation sequence with our title pictures and text, see show_turning_point;
    // target + 0x100 keeps its storm until the map that follows, + 0x200 hides the council's command menu
    // meanwhile, high half = token; returns 1 shown and closed, 2 queued (Event::ConfirmAnswered when it closes)
    ShowTurningPoint,
    // pictures the sequence's panes take instead of the game's, by resource name: target = count, data =
    // per picture a 32-bit name length, the ASCII name, a 32-bit size and the G1T
    SetTurningPointPictures,
    // the middle map where the player picks one force, as the council's alliance menu shows it: target =
    // 1 to hide the council's command menu meanwhile, + force count << 8, high half = token; data = the
    // force numbers to choose from (bytes), then the caption as UTF-16 with terminator. The answer is
    // the force number + 1, or 0 when cancelled. Returns 1 when queued (Event::ConfirmAnswered then carries
    // the token and the answer), 2 + the answer when shown and closed (inside an event), 0 when not shown
    ChooseForceOnMap,
    // our own picture for the caption at the top left of a screen, in place of the game's (the alliance
    // map's title, for one): data = a G1T, drawn whole on the 400 x 88 caption; no data shows the game's again;
    // target = 1 also brings the caption up on a screen that has none, until the picture is taken away
    SetHeaderCaption,
    // one item of the strategic AI policy on or off: target = item (1 march decisions and refusal
    // response, 2 high-honor surrender, 3 peaceful rulers, 4 rivalry ratio check, 5 stalled forces, 6 weak points, 7 city work,
    // 8 army to fit the food, 9 support, 10 a governor carries, 11 turn order, 12 repeated defeats, 13 resupply after a
    // battle, 14 income by office, 15 main effort),
    // argument = 1 on / 0 off; returns 1 done, 0 when the item's
    // sites no longer hold the game's bytes (another mod owns them) or the write failed
    SetAiPolicy,
    // one of the game's own AI tuning values (the settings object the AI reads): target = parameter
    // (see ai_services.inl), argument = the new value, or -1000000 to put the game's value back;
    // returns the game's own value + 0x100000000, or a negative Status
    SetAiParameter,
    // how much a ruler wants a city, read by the strategic AI's historical regions (policy item 16):
    // target = the ruler's officer id | city << 16, argument = percent of an ordinary city (100 = no
    // preference, 0 = never march on it, at most 1000); target 0 forgets every weight. Returns 1.
    SetAiRegionWeight,
    // what the romance events still to come ask of the map, kept by the historical AI (policy item
    // 16): target = kind << 56 | event << 32 | the ruler's officer id << 16 | city. Kind 1: no other
    // AI force marches on the city while that ruler holds it, and he wants it while he does not;
    // 2: no AI force takes that ruler's last city; 3 (event and city 0): no other AI force marches
    // on the emperor's city while that ruler holds it. Kinds 1 and 2 last until the event has run
    // or cannot run. A city an event wants for a ruler who does not hold it is marched on by
    // him alone. 4: a truce, the ruler and the one in the argument (his officer id | the month it
    // ends, year * 12 + month, << 16) do not march on each other until the event has run or
    // cannot run, or until that month; the event or the month may be 0. 5: a war, with the
    // same argument: once the event has run and that month has come the ruler goes for every city
    // of the other one and no other AI force marches on them. 6: the event comes after another (the ruler field is that
    // event's number, or a romance's when the city field is 1; argument the month it waits for, 0 for
    // none): when those have come and the event cannot run for six months, or is marked impossible,
    // the historical AI lifts all its limits. 7: the event does not come before a month (argument; the
    // ruler and city fields 0): its conditions do not hold until then. target 0 forgets every rule.
    // Returns 1.
    SetAiEventRule,
    // only inside Event::MarchStarting: for this march the reinforcements are limited. target = soldiers a
    // unit may bring | units in all << 16 | sides << 24 (1 the defender's reinforcements, 2 the attacker's).
    // Returns 1.
    LimitMarchRelief,
    // How many more soldiers the units of a force's officers may hold, wherever the game asks a unit's
    // capacity (formation screens, auto formation): target = force (255 every force) | percent << 8
    // (0..100, 0 none). A raised capacity stops at 30000. Held until set again. Returns 1.
    SetForceUnitCapacity,
    // The game's own yes/no dialog, waited for: only where the game's event runner is present (inside
    // Event::MarchStarting, like the game's own questions there). data = UTF-16 text (terminated).
    // Returns 2 for yes, 1 for no, 0 when it cannot wait here (use ShowConfirm instead).
    AskConfirm,
    // A card of the work-support screen's research tab: target = card (0..2), argument = 1 when the player
    // has applied to it, data = WorkResearchCard. Returns 1, or 0 when the screen is not open.
    SetWorkResearchCard,
    // 공방 「연구」 명령의 연구. data = WorkResearchCommand, 없으면(bytes 0) 맡은 연구가 없다. target 1 이면 공방에
    // 「연구」 단추를 둔다(맡은 연구가 없으면 흐림). 「기술」 명령은 게임 그대로다.
    SetWorkResearchCommand,
    // 출진 편제 병종 목록에 붙일 추가 병종(17~20): target = 세력 번호(0 이면 모두 지운다), argument = 비트(병종 번호 - 1).
    SetForceSoldierTypes,
    // 내정 치안 결과에 세력 가산: target = 세력 번호(0 이면 모두 지운다), argument = 비율(%) | 상한 << 8.
    // 치안이 상한 미만일 때 오른 양에 비율만큼 더하되, 더한 몫은 상한을 넘지 않는다.
    SetForcePublicOrderBonus,
    // 수비전에서 그 세력의 방어시설이 받는 피해 감소: target = 세력 번호(0 이면 모두 지운다), argument = 감소율(0~90 %).
    SetForceBuildingGuard,
    // 징병 확정 알림(RecruitmentConfirmed)을 켜고 끈다: target 1 켬, 0 끔.
    WatchRecruitment,
    // RecruitmentConfirmed 중에만: 확정된 병사 가운데 argument 명을 병사가 들어간 칸(도시 병사 또는 세력 병사)에서
    // 덜어 간다(합이 확정된 수 이하).
    TakeRecruits,
    // 장수 하나의 부대 병사 상한: target = 무장 번호, argument = 세션. 부장 가산은 빠진다.
    ReadOfficerTroopCapacity,
    // 장수의 사병 수를 알린다: target = 무장 번호(0 이면 모두 지운다), argument = 출진 가능 사병 | 가진 사병 << 16
    // (각 0~65535). AI 는 도시 병사에 그 도시 장수들의 출진 가능 사병을 더해 견주고(징병 상한도 같다), 도시정보
    // 화면의 사병 줄은 가진 사병을 더해 보인다.
    SetOfficerPrivates,
    // 임무(1~5: 개간·상업·기술·보수·치안)를 한 번 실행할 때 그 장수가 올릴 양(게임의 17A7D30, 카드 달성예측은 분기
    // 세 번 몫을 더한다): target = 무장 번호, argument = 임무. 장수가 없으면 -1.
    ReadWorkGain,
    // 도시의 예측 수지(임무 카드 둘째 줄과 같은 계산): target = 도시 번호, argument = 종류 | 더 오를 양 << 8.
    // 종류 1 군량수지(수입 - 유지), 2 금 수입(봉록은 빼지 않는다: ReadOfficerSalary). 음수가 될 수 있어 값에
    // 2^32 를 더해 돌려준다. 도시가 없으면 0.
    ReadCityWorkBalance,
    // 장수 한 명의 봉록(170C350): target = 무장 번호. 없으면 0.
    ReadOfficerSalary,
    // 장수의 이번 분기 명령: target = 무장 번호, argument = 임무(0~5, +351) | 단련(0~5 통솔·무력·지력·정치·매력, +352) << 8.
    // 플레이어가 태수인 임무명령 창이 열리는 동안(WorkResearchRequested Describe) 쓰면 창이 그 명령으로 다시 나눈다.
    SetWorkOrder,
    // List 대화상자가 지금 보이는 줄 순서(표 머리로 정렬하면 바뀐다): data 에 줄의 action 을 위에서부터 int 로 쓴다.
    // target = 대화상자. 돌려주는 값은 줄 수.
    ReadListOrder,
    // 도시 화면 시설 아이콘 한 벌을 열쇠로 등록한다: data = CityFacilityIconData(g1t 여덟 조각). 같은 열쇠는 처음 것을 둔다.
    SetCityFacilityIcon,
    // 도시 화면 시설 한 자리: target = 도시 << 8 | 시설(1 빈 판, 2~10), data = CityFacilitySiteData. bytes 0 이면 그 자리를
    // 지운다(target 0 이면 모두). 빈 판(1)은 자리가 있을 때만 보인다.
    SetCityFacilitySite,
    // WorkResearchRequested ConstructionRun 의 답: data = WorkResearchCommand(그 실행 값), bytes 0 이면 실행하지 않는다.
    SetConstructionRun,
    SetCityDomesticBonus,
    // 임무결정·임무표창 표에서 기술(3) 임무를 맡은 장수의 이름표: target = 무장 번호(0 이면 모두 지운다),
    // argument 1 「연구」, 2 「건설」, 0 은 그 장수를 지운다. 임무 창 카드가 정한 이름표보다 앞선다.
    SetWorkDutyLabel,
    // 구주의 번영 도시 군사 가산: target = 도시 번호(0 이면 모두 지운다), argument = 종류 | 비율(%) << 8.
    // 종류 0 징병(그 도시 장수의 징병으로 들어온 병사 +비율, 사병 배분 전), 1 기병 편제금(원래 기병 5~8 의 병종 몫
    // -비율), 2 함선 편제금(함선 몫 -비율). 편제금은 부대장이 그 도시에 있을 때다.
    SetCityMilitaryBonus,
    // 출진 부대 상세 화면의 전투단 명판: target = 부대장 무장 번호(0xFFFF 는 붙인 것이 없는 부대장 모두),
    // data = u32 그림 크기, G1T, 이름(UTF-16, 끝 0). data 가 없으면 target 0xFFFFFFFF 는 모두 지우고(명판을 감춘다),
    // 무장 번호는 그 장수 것만 지운다.
    SetBattleGroupPlaque,
    // Slots 0..4 correspond to groups 284..288 and events 1100..1104. Two NUL-terminated UTF-16 titles.
    // Flags: bit 0 available; bit 1 prefixes six u16s (version=1, three officer IDs, year, month);
    // bit 2 appends one NUL-terminated result preview. Kind at bits 8..15, description GameMsg key at bits 32..63.
    // An empty payload clears the owner's slot. Native completion precedes ChronicleEventRun.
    SetChronicleEvent,
    // 모드 연의전 사건 칸(target 0~16)이 완료됐는가: 1 완료, 0 아님.
    ReadChronicleEventDone,
    // 모드 연의전 사건 칸(target 0~16)의 완료를 지워 다시 실행할 수 있게 한다. 다음에 연의전 목록을 만들 때 적용된다.
    RearmChronicleEvent,
    // ABI-compatible named-speaker modal pages: the payload is [left, right, side, speaker, face, length, text...] (u16).
    // Queue from ChronicleEventRun, Resume, or the current dialog's Closing. Returns on scheduling.
    PlayEventTalk,
    PlayChronicleScene,
    // 연의전 결과창(원작이 장면 끝에 띄우는 것). target = SDK 가 준 UI 번호, argument = 칸(0~16),
    // data = 널로 끝나는 UTF-16 줄들(1~16줄, 줄당 279자). 닫히면 ChronicleSceneClosed(owner, 1).
    ShowChronicleResult,
    // 모드 각본이 도는 동안 연의전 화면이 목록으로 돌아가지 않게 붙든다: target = 칸, argument 1 붙듦·0 놓음.
    // 붙든 채 판이 바뀌면 저절로 풀린다.
    HoldChronicleScreen,
    // 분기 임명 한도(+3B38). 통합치트 최초 적용 대기 중에는 10명, 그 외에는 최소 12명.
    ReadWorkOrderLimit,
    // 게임 장수 일람(교류의 무장 선택 창)으로 한 명을 고른다. data = OfficerChoiceSpec(owner, 기준 장수, 후보 수,
    // 후보 번호들, 위 안내 글). 닫히면 Closing(owner, 고른 장수 번호 또는 -1).
    ChooseOfficer,
    // 원작 사건 대화(0x1B42700)로 대사를 띄우고 끝날 때까지 기다린다. 게임 작업 안(PlayerReady)에서만.
    // target = 사건 번호(제목 띠), argument = 배경 | 음악 << 16, data = PlayEventTalk 와 같은 줄들(최대 10줄).
    PlayEventTalkWaiting,
    // 원본 교류 대련·토론(0x1856A00)을 주인공과 target 장수 사이에 연다. argument 1 이면 토론. 게임 작업 안에서만.
    // argument +4 는 승부 없이 원본 수락 판정만 본다(1 수락·3 거절). +16 은 원본이 신분으로 거절하는 상대(현자 등)도 받는다.
    // argument 에 2 를 더하면 열지 않고 주인공의 행동력 비용만 돌려준다. 결과 1 이김, 2 짐, 3 거절(행동력은 깎임).
    StartPractice,
    // 낮 교류 명령띠의 모드 단추 「약속」. argument 0 은 지금 교류 상대 번호(없으면 0), 1 은 단추 켜기, 2 는 끄기.
    ExchangeCommand,
    // 화자가 바뀌는 여러 줄(최대 10)을 한 대화로 띄우고 닫힐 때까지 기다린다. data 는 줄마다 {u16 화자, u16 글자 수, 글자}.
    ShowTalkLines,
    // 원본 「기라성」(932) 장면의 기재 고르기(0x1BC6F10)를 target 장수에게 연다. 닫힐 때까지 기다린다.
    // 결과 1 기재가 바뀜, 0 그대로.
    PickTalent,
    // target 장수의 머무는 도시(장수 +0x20)를 argument 도시로 바꾼다. 0 이면 도시 없음. 결과는 앞 도시 번호(없으면 0).
    // 도시 장수 목록(0x16E7390)은 이 칸만 보고 거른다. 「중원의 논객」 현자를 잠시 옮길 때 쓴다.
    SetOfficerCity,
    // 「중원의 논객」 현자 효과용 장수 칸. argument 0 은 연명 표식(장수 +0x309, 켜지면 사망 연도가 설정 +0x2D64 = 20년
    // 늦어짐) 읽기, 1 은 켜기, 2 는 주인공의 자식인지(장수 +0x48 아버지·+0x50 어머니가 주인공이면 1),
    // 3~7 은 통솔·무력·지력·정치·매력 경험치를 원본 명령 621 단계 3(100)으로 더한다(상한을 지키고, 등장 전 장수는 건너뜀).
    SageOfficer,
    // target 장수의 소지 명품을 data 에 {u16 번호, u16 종류, u16 이름 글자 수, 이름(UTF-16)} 으로 채운다. 결과는 개수.
    OfficerItems,
    // target 명품이 argument 장수(0 은 주인 없음)의 것이면 data 의 u16 장수에게 넘긴다(원본 0x17114E0).
    // data 가 없으면 주인 없음으로 돌린다. 결과 1 옮김, 0 지금 주인이 argument 가 아님.
    MoveItem,
    // 원본 질문 띠 + 가로 단추(0x17D8A00). data = {u16 단추 수 2~3, u16 질문 글자 수, 질문, (u16 글자 수, 단추 글)…}.
    // 게임 작업 안에서만. 결과는 고른 단추 번호(0부터), 고르지 않고 끝나면 -1.
    AskTalkChoice,
    // 야간 평정: 모드가 연 평정실 장면 안에서 주인공 도시의 원본 임무명령 창을 연다. 0 성공, -2 태수 아님.
    NightWorkDecide,
    // 임무 공적(야간 정산). target 장수 번호, argument 아래 2비트 동작, 위는 값:
    // 0 읽기 → (임무 << 16) | 실적 합(0~0xFFFF), 1 정산(값 = 이미 정산한 합) → 이번에 오른 공적,
    // 2 공적 빼기(값만큼) → 0.
    DutyMerit,
    // 혼인 전용 장수 4034~4040·4052~4059 의 이름·성별·얼굴·능력·생몰년을 쓴다. target 지금 연도. 결과는 쓴 장수 수.
    WriteWindOfficers,
    // 원작 장면 명령 800(0x1BB7910)으로 주인공과 target 의 단기접전을 대사 도중에 연다. 게임 작업 안에서만.
    // 결과 1 이김, 2 짐, 3 무승부, 10 이상은 못 엶(10 작업 없음, 11 장면기 없음, 12 안 열림).
    SceneDuel,
    // 원작 장면 명령으로 장수의 운명을 바꾼다. argument = 종류 << 16 | 값.
    // 종류 1 사망(750, 0x1BB8E70), 2 신분 쓰기(720, 0x1BBBED0, 값 = 신분 번호), 3 부부 관계 풀기(675, 0x1BC0FA0, 값 = 상대),
    // 4 전체 장수 목록에 올리기(0x16C6F30, 신분 1~11 만).
    // 결과 1 성공, 음수 실패. 신분 읽기는 OfficerAffiliationComponent 로.
    OfficerFate,
    // 원작 동맹 수락 예상(0x1940860, 인공지능이 동맹을 보내기 전에 부르는 판정). target 사절 장수, argument 상대 군주 장수.
    // 예물은 인공지능과 같은 금(설정 +0x39B4). 결과 = 결과 칸 첫 바이트(1 수락) | 둘째 바이트(까닭) << 8, 음수 실패.
    PredictAlliance,
    // 밤 그림 등록. target = 그림 번호(1~255) | 밤 그림의 root.rdb 키 << 8 (키 0 은 지움).
    // 도시가 밤이면 그 그림(배경 자기 그림이나 다른 모드가 고른 그림) 대신 밤 그림을 보인다.
    SetNightPicture,
    // 도시 사건 보류. target 1 = 도시 상태 위에 대기 상태를 얹어 원작 도시 사건이 끼어들지 못하게 한다
    // (모드 처리기 안, 게임 논리 스레드에서), 0 = 푼다(대기 상태가 맨 위가 될 때 빠진다).
    HoldCityEvents,
    RegisterForceDetailsTab,
    SetForceDetailsPage,
    SetForceDetailsPreview,
    SetForceDetailsMap,
    // target = world epoch. Returns completed PK stage/group pairs, after scenario start month.
    ReadChronicleCompletions,
    SetOfficialScenes,
    // 173 to 175 are taken by the next version.
    // Inside OfficerDetailsRequested: target = slot 0..3, argument bit 0 = enabled, bits 16, 32 and 48 = x, y and
    // width on the 1920x1080 screen (16 bits each, width 0 = the slot's place under the tab's sections),
    // data = UTF-16 label. A press raises OfficerDetailsClicked, then the tab is asked for its contents again.
    SetOfficerDetailsButton = 176,
    // The relation tab's spouse pages: argument 1 on, 0 off, target = the pager's text palette.
    SetSpousePages,
    DrawOfficerDetails = 178,
    RegisterOfficerOverlay = 179
  };

  // SetEffectShare / ReadEffectShare: trait effects shared across SDK copies (every
  // NativeAOT mod compiles its own). target = kind (0 effect definitions, 1 trait slot
  // bindings); argument = the publishing owner (a NewUiId number). Set replaces that
  // owner's UTF-8 blob of the kind (0 bytes removes it) and returns the new revision.
  // Read with argument 0 returns the revision; with argument 1 it returns the joined
  // blobs' length and copies them into data when they fit.

  // BackgroundRequested: owner = kind (0 talk, 1 scene, 2 picture) | alternate << 4 | month << 8
  // | background count << 16 | player's current city << 24,
  // action =
  // original background | officer << 16. SetBackground (target = background) answers it
  // and is refused outside that event.

  // CityIncomeRequested: the game computed a city's income (gold, grain, troops) with
  // its own formula and trait bonus. owner = kind (0 gold, 1 grain, 2 troops income, 3 one
  // officer's salary, 4 the troops' yearly grain) | city << 8, action = the amount. AddCityIncome (target = signed delta) adds to it and is refused
  // outside that event; deltas from every mod are summed and the result kept >= 0.
  // The event is raised only after WatchCityIncome (target 1), on whichever thread the game
  // computes on; it is skipped (the game's amount kept) while another dispatch runs.

  // SchemeRequested: a scheme is about to lower a city's value. owner = kind (0 sabotage:
  // defense, 1 incite: public order) | city << 8 | officer who carried it out << 16,
  // action = the amount lowered (> 0). AddSchemeEffect (target = signed delta) adds to that
  // amount, kept >= 0, and is refused outside the event. Raised only after WatchScheme
  // (target 1).

  // InspectionCostRequested: owner = officer ID | action ID << 16, action = cost.
  // AddInspectionCost (argument = signed delta) applies only during that event.
  // WatchInspectionCost adds a subscriber with target 1 and removes one with target 0.

  // BattleStatRequested: the game computed a battle unit's final attack (owner 0) or
  // defense (owner 1) for one exchange, action = the value; or (owner 2) it is about to find
  // where a unit can move, action = the movement budget; or (owner 3) apply burn damage,
  // action = the troop loss; or (owner 7) apply burn morale loss. For owners 3
  // and 7, AddBattleStat with argument 1 prevents the loss. ReadBattleStatUnit copies the
  // unit (BattleStatUnit: the BattleUnitRecord, then morale) into data; AddBattleStat
  // (target = signed delta) adds to the value, kept >= 0. Both are refused outside the
  // event, which is raised only after WatchBattleStat (target 1).
  // During TacticUsesRequested, AddBattleStat takes a cap delta by default.
  // With argument 1 it instead proposes an initial-count delta. The lowest
  // proposal replaces the game's count, then the lowest cap applies.
  // TacticAreaRequested: action = the game's primary area code. AddBattleStat
  // proposes an area code (3 through the target, 9 around it); first wins.
  // BattleStatRequested owner 9: successful primary tactic hit on a flammable
  // tile. A positive AddBattleStat delta ignites the tile.
  // BattleStatRequested owner 10: action = maximum tactic range in tiles.
  // AddBattleStat adds a signed tile count without changing minimum range.
  // BattleStatRequested owner 11: the target nullifies this specific tactic.
  // A positive AddBattleStat delta bypasses that immunity.
  // BattleStatRequested owner 12: siege tactic absent from the unit's list.
  // A positive AddBattleStat delta grants the tactic before uses are computed.
  // BattleStatRequested owner 13: unit damage power of a siege tactic.
  // AddBattleStat adjusts the power and permits unit targets when it becomes positive.
  // BattleStatRequested owner 14: tactic blocked by troop type (3), ship type (4)
  // or land/water deployment (6). A positive delta skips that reason only.
  // BattleStatRequested owner 15: an attack or tactic completed. The amount
  // is the stock post-action movement budget. A positive delta reopens the
  // attack command once for the unit, without refreshing its movement.
  // ReadBattleStatUnit returns 1 for an execution-scoped calculation.
  // QueueTacticActivation takes target = officer | personality << 16 and a terminated UTF-16
  // line. To append a terminated caption, pass the line's character count including its
  // terminator in argument. The execution shows applied lines once per unique trait holder.

  // AddBattleMorale: during a battle event, adds argument (signed) to the morale of the
  // unit whose token is target, any unit of the event, and returns the new morale. As the
  // game's own morale effect does: kept between the unit's floor and the game's maximum,
  // and the change shown over the unit.

  // NewUiId: a positive number unique in the process, for menu and window-row actions
  // and dialog, menu and options-tab owners. Events carry these numbers without the
  // registering mod, and every NativeAOT mod has its own copy of the SDK, so the host
  // hands them out rather than an SDK counter.

  // SetTraitCatalog: one record per trait ID 1..254 (index = ID - 1). The C# mod
  // decides every value; the native runtime only applies them to the game.
  struct TraitCatalogRecord {
    const wchar_t *name;        // null keeps the game's text
    const wchar_t *description; // null keeps the game's text
    std::uint16_t effects[18];  // (type, value, param) x 6
    std::uint8_t present;       // the effect row is defined
    std::uint8_t has_metadata;  // name/description/clone/grade fields apply
    std::uint16_t reserved;
    std::int32_t clone_source, background_trait, grade, voice; // -1 = unset
  };
  static_assert(sizeof(TraitCatalogRecord) == 72);
  inline constexpr std::uint32_t trait_catalog_count = 254;

  enum class DialogKind : int { List, Form, CompactForm, Text, MultilineText, Message, GemTree, MultiSelect, CityMap };

  struct UiRow {
    int action, height;

    const wchar_t *label;
    const wchar_t *text;
  };

  struct DialogSpec {
    int owner;

    DialogKind kind;
    int confirm_closes;
    int reserved;

    const wchar_t *title;
    const wchar_t *caption;
    const UiRow *rows;
    int count;
    int padding; // List: 1 = the card list: narrower and further right, its row text three cells with tabs between
                 // (재고, 기간, 설명); 2 = the same without 재고, two cells (기간, 설명)
    const int *selection;
    int selection_count, selection_padding;
  };

  static_assert(sizeof(DialogSpec) == 64);

  // SetDialogTabs: game tab bar on a form dialog. Each row shows only on its tab;
  // switching tabs raises Event::TabChanged with the new tab index.
  struct DialogTabs {
    const wchar_t *const *labels;
    int count, reserved;
    std::uint8_t row_tabs[64]; // indexed by row action
  };
  static_assert(sizeof(DialogTabs) == 80);

  // SetRowBadge: draw a form row's value as a game badge (pill image with the
  // row text on top). Valid before or after the dialog is built; afterwards it
  // swaps the image and text colour in place.
  struct RowBadge {
    int resource, width, height, palette;
  };
  static_assert(sizeof(RowBadge) == 16);

  // SetOptionsTab: one extra tab on the title screen's options (환경설정). Each row
  // is a game choice row (◀ value ▶); hovering it shows its description in the
  // game's description panel. A changed choice raises Event::OptionChanged with
  // owner = the registration owner and value = (row action << 16) | choice index.
  struct OptionRow {
    int action, current;
    const wchar_t *label;
    const wchar_t *description;
    const wchar_t *const *choices;
    int choice_count, reserved;
  };
  static_assert(sizeof(OptionRow) == 40);

  struct OptionsTab {
    int owner, count;
    const wchar_t *label;
    const OptionRow *rows;
  };
  static_assert(sizeof(OptionsTab) == 24);

  // RegisterTavernRequests: extra tavern requests on the game's unused request records
  // 574..600, ids ascending. Accepting one in the tavern list costs `cost` action points and
  // turns it into an ongoing request whose button appears at the facility of `command` (a
  // facility command the game uses for requests); finishing it raises
  // Event::TavernMissionCompleted. Each month `offers` of them are listed. The mod's game
  // messages must hold three lines per request (accept, on site, done) from dialog_base, in
  // registration order; `host` speaks the accept line and each request's `client` the others.
  // Accepted once until cleared: no data and no bytes clears the registration.
  // A listed request only takes an empty slot of the city's five; with flags bit 0
  // (tavern_request_may_evict) it may take a slot held by a game request instead.
  //
  // SetTavernOffers: data = registered request ids (uint16, up to `offers` of them), bytes =
  // 2 * count. They are this month's list and replace the manager's own monthly pick until
  // the month changes. No data and no bytes goes back to the manager's pick.
  constexpr std::uint8_t tavern_request_may_evict = 1;
  struct TavernRequest {
    std::uint16_t id, client;
    std::uint8_t command, flags, reserved[2];
    const wchar_t *title; // facility button label, at most 64 characters
  };
  static_assert(sizeof(TavernRequest) == 16);

  struct TavernRequests {
    const TavernRequest *requests;
    int count, offers;
    std::uint32_t dialog_base;
    std::uint16_t host, cost;
  };
  static_assert(sizeof(TavernRequests) == 24);

  // SetMenuHidden: target = a registered menu action, argument = 1 to leave it out of its
  // menu the next time the menu is built, 0 to show it again, 2 to show it but not let it be chosen
  // (the council's plot menu and facility menus). With 2, data may hold the reason (UTF-16, no
  // terminator, at most 512 characters) a facility menu shows in its hover strip.

  // IsGameFileReplaced: data = a "gameFiles" target path (UTF-16, no terminator). Returns 1
  // when an enabled mod replaced that game file in this run, otherwise 0.

  // ReadModList: every mod the manager found this run, one per line, fields split
  // by tabs: id, name, version, runtime (jit/aot), enabled in mods.json (0/1),
  // state (loaded/skipped/failed), reason, required API (0 = any), game build
  // (hex, empty = any), dependencies (id>=x.y.z, comma separated), conflicts.
  // The first line is: host API, current game build (hex).
  // SetModEnabled: data = mod id (UTF-16), argument = 0/1; written to mods.json and
  // applied on the next start.

  struct TextInput {
    const wchar_t *initial;
    int limit, multiline;
  };

  struct NumberInput {
    int initial, minimum, maximum, reserved;
  };

  struct MemoryRef {
    std::uint64_t address, session;
  };

  struct MemoryRegion {
    std::uint64_t base, size;
    std::uint32_t protection, writable;
  };

  struct Personality {
    MemoryRef memory;
    std::uint16_t id, voice;
    std::uint16_t effects[18];
  };

  enum class MenuSurface : int { TitleEdit, InGameEdit, Function, Palace, Shrine, Tavern, Workshop, CouncilPlot, CouncilMilitary,
                                 CouncilPolicy, Residence, Market, Camp, CouncilCampaign };

  struct MenuItem {
    MenuSurface surface;
    int action, template_id, insert_after;
    const wchar_t *label;
    int owner, reserved;
  };

  struct WindowRow {
    int slot, action;
    const wchar_t *label;
    const wchar_t *button;
    int owner, reserved;
  };

  struct WorkResearchCard {
    const wchar_t *target;   // what is being researched
    const wchar_t *forecast; // the 달성예측 line
    std::int32_t points, goal;
    std::uint16_t officers[4]; // 후보무장 faces, 0 = none (the card shows three)
    const wchar_t *title;      // the card's head; null keeps the title it was built with
  };

  static_assert(sizeof(WorkResearchCard) == 40);

  // The research the protagonist runs at the workshop in place of 기술: the name every 기술 text carries,
  // the title picture (g1t) of the execution window, and the numbers that window shows instead of the city's
  // 기술: points of goal, the gain of one run, what one run adds to the officer's 임무실적, and what a 연계
  // adds to the gain when it comes off.
  struct WorkResearchCommand {
    const wchar_t *label; // null terminated
    const void *picture;
    std::uint32_t picture_bytes;
    std::int32_t points, goal, gain, record, link;
  };

  static_assert(sizeof(WorkResearchCommand) == 40);

  // 시설 아이콘 조각 여덟: 글자 보통·강조·흐림, 원판 보통·강조·흐림, 빛 테두리 금빛·흰빛(g1t).
  struct CityFacilityIconData {
    const char *key; // null terminated
    const void *pieces[8];
    std::uint32_t sizes[8];
  };

  static_assert(sizeof(CityFacilityIconData) == 104);

  // icon: 등록한 아이콘 열쇠(null 이면 게임 그림). menu: 0 원래 명령, 1 「건설」, 2 「건설」 흐림(reason 이 까닭), 3 명령 없음.
  struct CityFacilitySiteData {
    const char *icon;
    const wchar_t *reason;
    std::uint8_t menu;
  };

  static_assert(sizeof(CityFacilitySiteData) == 24);

  struct TreeNode {
    std::uint16_t id;
    std::uint8_t opened, enabled;
  };

  static_assert(sizeof(TreeNode) == 4);

  struct TreeFooter {
    int action, enabled;
    const wchar_t *label;
  };

  struct EngineApi {
    std::uint32_t version, size;
    Connection connection;
    std::int64_t (*invoke)(Operation, std::uint64_t, std::int64_t, void *, std::uint32_t);
  };

  using Dispatch = int (*)(const EngineApi *, Event, int, int);
  static_assert(sizeof(EngineApi) == 32);
  static_assert(sizeof(Personality) == 56);
} // namespace s8::scripting
