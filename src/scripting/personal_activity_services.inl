// Measured personal activity and calendar/state-transition boundaries.
// Initializers and screen teardown callbacks can run on worker threads.
ui_detail::Hook domestic_activity_hook{}, communicate_talk_hook{}, month_advance_hook{}, council_entry_hook{},
    settlement_hook{}, present_give_hook{}, present_grade_hook{};

void dispatch_personal_activity(Event event, int officer, int value, std::uint64_t epoch) {
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || game_publication.epoch != epoch)
      return;
  }

  // PlayerReady 는 모드가 창을 열라고 보내는 신호다. 메뉴 누름처럼 UI 모임을 켜 두어야 일람표가 줄 고르기·결정을 받는다
  // (안 켜면 줄을 누르는 즉시 닫히고 결과가 오지 않는다, 2026-11-28 평정 진입 전투단 창설에서 확인).
  bool opened_session = false;
  if (event == Event::PlayerReady && !native_ui_active.load(std::memory_order_acquire)) {
    std::lock_guard lock(native_ui_mutex);
    if (native_ui_publication.ready) {
      native_ui_session.source = native_ui_publication;
      native_ui_active.store(true, std::memory_order_release);
      opened_session = true;
    }
  }
  LARGE_INTEGER started{}, finished{}, frequency{};
  QueryPerformanceCounter(&started);
  const bool success = dispatch_mod_event(event, officer, value);
  if (opened_session && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false, std::memory_order_release);
  QueryPerformanceCounter(&finished);
  QueryPerformanceFrequency(&frequency);

  const auto microseconds = (finished.QuadPart - started.QuadPart) * 1000000 / frequency.QuadPart;
  char message[256];
  std::snprintf(message, sizeof(message),
                "[S8 activity] event=%d officer=%d value=%d success=%d nativeThread=%lu dispatchUs=%lld\n",
                static_cast<int>(event), officer, value, success, GetCurrentThreadId(), microseconds);
  OutputDebugStringA(message);

  if (success)
    execute_pending_march();
}

// The player's domestic actions: 개간 1, 상업 11, 성문 보수 21, 치안 31, 기술 41. Each was
// measured to finish here and return to CityStateCommandMain; AI officers' actions use
// the same execution function but never this state.

bool is_domestic_activity(int category) {
  return category == 1 || category == 11 || category == 21 || category == 31 || category == 41;
}

void add_work_research_record(void *officer, int category);
void end_work_research_run();

void domestic_activity_step(void *state) {
  void *activity = native_field<void *>(state, 0x20);
  const auto category = activity ? native_field<std::uint8_t>(activity, 0x38C) : 0;
  void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  void *officer = native_field<void *>(root, 0xE0);
  const auto officer_id = officer ? native_field<std::uint16_t>(officer, 8) : 0;
  void *city = native_field<void *>(native_field<void *>(state, 0x18), 0x130);
  void *manager = static_cast<std::byte *>(city) + 0x10;
  const bool ready = is_domestic_activity(category) && officer && ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  if (officer)
    add_work_research_record(officer, category); // before: the run reports the 임무실적 it leaves
  reinterpret_cast<void (*)(void *)>(domestic_activity_hook.original)(state);
  end_work_research_run();

  // The original can replace the old state. Inspect the surviving manager,
  // and publish only after the measured return to CityStateCommandMain.
  if (ready && native_field<std::uintptr_t>(native_field<void *>(manager, 0x30), 0) ==
                   native_ui_module + 0x2699018)
    dispatch_personal_activity(Event::DomesticActivityCompleted, officer_id, category, epoch);
}

void communicate_talk_step(void *state) {
  void *manager = native_field<void *>(state, 0x10);
  void *root = native_field<void *>(native_field<void *>(state, 0x18), 0);
  void *officer = native_field<void *>(root, 0x68);
  void *partner = native_field<void *>(root, 0x60);
  const auto officer_id = native_field<std::uint16_t>(officer, 8);
  const auto partner_id = native_field<std::uint16_t>(partner, 8);
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(communicate_talk_hook.original)(state);

  // Random talk events and their input waits belong to the original call.
  // Dispatch after it returns to CommunicateMainCommandState, not inside it.
  if (ready && native_field<std::uintptr_t>(native_field<void *>(manager, 0x30), 0) ==
                   native_ui_module + 0x2699AF0)
  {
    dispatch_personal_activity(Event::TalkCompleted, officer_id, partner_id, epoch);
    refresh_scene_backgrounds(); // a talk can change the player's role
  }
}

// 교류 「기증」: 기증 실행 0x1857F70(주인공, 상대, 명품)이 받은 것을 적어 두고, 교류 주 명령 상태 갱신
// (exchange_promise.inl 의 0x1865800 훅)이 다시 돌 때 성립했는지 본다. 기증 상태 자신은 끝나는 갱신 뒤로 다시 불리지 않는다. 일반 명품은 소유자가 상대로 바뀌었을 때,
// 금 선물 칸(종류 0x1A)은 주인공 금이 줄었을 때 성립이다. 거절(반응 등급 4·5)이면 둘 다 그대로다.
// PresentCompleted: officer = 주인공 | 상대가 술에 흥미(상대 +0x83 비트 0) << 16, value = 상대 | 명품 번호 << 16.
struct PendingPresent {
  std::uint16_t officer = 0, partner = 0, item = 0, kind = 0;
  bool likes_wine = false;
  void *item_record = nullptr, *officer_record = nullptr;
  unsigned gold = 0;
};
PendingPresent pending_present{};

// 즉석 주연이 열릴 기증(술 + 낮엔 술 흥미, 밤엔 배우자)이 받아들여지면 원본 기증 대사를 건너뛰고 바로 주연으로 간다
// (12-06 사용자 지시). 반응 등급 0x18598B0(돌아올 주소 0x185804D)이 4·5(거절)가 아니면 기증 함수 안 대사 창
// 0xB3E80(돌아올 주소 0x1858D31)만 practice_quiet.inl 의 quiet_talk 이 건너뛴다. 소유권·행동력·친밀은 원본 그대로다.
bool city_facilities_at_night(); // city_facility_sites.inl
bool present_feast_candidate = false;
std::atomic<bool> present_talk_quiet{false};

bool present_feast_site(std::uintptr_t back) {
  return present_talk_quiet.load(std::memory_order_acquire) && back == native_ui_module + 0x1858D31;
}

void present_grade(void *officer, void *partner, void *item, int *grade) {
  reinterpret_cast<void (*)(void *, void *, void *, int *)>(present_grade_hook.original)(officer, partner, item, grade);
  if (present_feast_candidate && grade &&
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x185804D)
    present_talk_quiet.store(*grade < 4, std::memory_order_release);
}

void present_give(void *officer, void *partner, void *item) {
  if (officer && partner && item) {
    pending_present.officer = native_field<std::uint16_t>(officer, 8);
    pending_present.partner = native_field<std::uint16_t>(partner, 8);
    pending_present.likes_wine = (native_field<std::uint8_t>(partner, 0x83) & 1) != 0;
    pending_present.item = native_field<std::uint16_t>(item, 8);
    pending_present.kind = native_field<std::uint16_t>(item, 0xE);
    pending_present.item_record = item;
    pending_present.officer_record = officer;
    pending_present.gold = reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x17122D0)(officer);
  }
  if (officer && partner && item) {
    const bool wine = pending_present.kind == 23 || pending_present.item == 251;
    const bool night = city_facilities_at_night();
    const bool spouse = reinterpret_cast<std::uint8_t (*)(void *, void *, void *)>(native_ui_module + 0x17B6AA0)(
                            officer, partner, nullptr) == 2;
    present_feast_candidate = wine && (night ? spouse : pending_present.likes_wine);
  }
  reinterpret_cast<void (*)(void *, void *, void *)>(present_give_hook.original)(officer, partner, item);
  present_feast_candidate = false;
  present_talk_quiet.store(false, std::memory_order_release);
}

// 교류 주 명령 상태가 다시 돌 때 부른다(기증 상태는 이미 빠졌다).
void flush_present() {
  if (!pending_present.item_record)
    return;
  const auto present = pending_present;
  pending_present = {};
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }
  void *owner = native_field<void *>(present.item_record, 0x30); // 소유 장수 객체(없으면 0)
  const bool given = present.kind == 0x1A
                         ? reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x17122D0)(present.officer_record) <
                               present.gold
                         : owner && native_field<std::uint16_t>(owner, 8) == present.partner;
  if (given)
    dispatch_personal_activity(Event::PresentCompleted, present.officer | (present.likes_wine ? 1 << 16 : 0),
                               present.partner | static_cast<int>(present.item) << 16, epoch);
}

void raise_work_order_limit(); // work_research_tab.inl

void month_advance(void *state) {
  raise_work_order_limit(); // before the month's work: the computer governors deal their orders in it
  void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  const auto previous = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(month_advance_hook.original)(state);

  const auto current = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
  if (ready && current != previous) {
    dispatch_personal_activity(Event::MonthChanged, previous, current, epoch);
    refresh_scene_backgrounds();
  }
}

extern std::atomic<bool> player_ready_requested;
// RequestPlayerReady(target 1): 플레이어 화면(도시, 평정 입장, 평정 메뉴)에서만 답한다. 전쟁 끝·교류는 이 요청을 두고
// 지나가므로, 그런 자리에서 할 일이 없는 모드(꿈 선택)의 요청이 평정 전 전쟁 단계에서 소비되지 않는다.
std::atomic<bool> screen_ready_requested{false};

// 영혼 모드의 원작 사건 처리 중에는 화면을 직접 열지 않고 안전한 시점의 통지만 요청한다.
extern "C" __declspec(dllexport) void S8RequestSoulScreenV1() {
  screen_ready_requested.store(true, std::memory_order_release);
}
// 제목 화면 덧그림(모드 2)처럼 제목에서 연 판은 제목 메뉴가 갱신될 때만 치워진다. 새 게임·불러오기로 곧장 들어오면
// 게임 안까지 남아 다음 판(꿈 선택)을 막는다(12-16, 「기존 화면이 열려 있음」). 플레이어 화면 차례에 답하기 전에 치우고,
// 빠지는 중(500ms)이면 답을 미룬다.
bool screen_free_for_ready() {
  release_stale_canvas(true);
  return !native_canvas || native_canvas->retired == std::chrono::steady_clock::time_point{};
}
bool take_screen_ready() {
  const bool any = player_ready_requested.exchange(false, std::memory_order_acq_rel);
  return screen_ready_requested.exchange(false, std::memory_order_acq_rel) || any;
}
bool player_phase_idle(std::uintptr_t top_vtable);
// PlayerReady 의 값: 어디서 답했는가(GameWorld.PlayerReadyPlace). AI 비책은 전쟁 재생 끝(War)과 평정실 입장
// 보고 뒤(CouncilEntry)에만 보여 준다. 평정 명령 메뉴(CouncilMenu)와 도시 화면(City)은 플레이어의 차례다.
// CouncilOpening: 그달 전쟁 단계가 끝나고 평정 여는 대사(사건) 전. 화면 전용 요청(RequestScreenReady)에만 답한다.
enum class PlayerReadyPlace : int { City = 0, CouncilEntry = 1, War = 2, CouncilMenu = 3, Exchange = 4, CouncilOpening = 5, SaveOpening = 6 };

// The other forces' battles of the month run in MapWarStrategyPhaseGameState; its update (0x1BD96A0) is a
// step machine at +0x478 whose step 8 ends the state. A waiting PlayerReady request is answered just
// before that step, and the step is held back until everything the mods showed has closed (this state is
// on top again with nothing queued): the game goes on to the council's entrance reports only then.
// Step 3 takes the next battle (the 0x60-byte records from 0x34C8748, the one at +0x480) and starts its
// map. BattleReplayStarting is raised once before each, and the step is held back the same way while
// what the mods showed is up. In a record [1] and [2] are the attacker's, [4] and [5] the defender's (a
// city among each pair) and the dword at +0x30 is set when the attacker won (REA 13A98C0).
int march_city_number(void *candidate);
ui_detail::Hook map_war_update_hook{};
void map_war_update(void *state) {
  static bool holding = false;
  static std::int64_t announced = -1;
  const auto original = reinterpret_cast<void (*)(void *)>(map_war_update_hook.original);
  const auto step = native_field<std::int32_t>(state, 0x478);
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  const auto count = native_field<std::size_t>(manager, 0x10);
  auto **states = native_field<void **>(manager, 0x20);
  if (step == 3) {
    const auto index = native_field<std::int64_t>(state, 0x480);
    const bool idle = count && states && states[count - 1] == state && native_field<std::size_t>(manager, 0x30) == 0;
    if (!idle)
      return announced == index ? void() : original(state);
    auto *first = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module), 0x34C8748);
    auto *last = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module), 0x34C8750);
    if (announced == index || !first || index < 0 || index >= (last - first) / 0x60 || !ensure_application())
      return original(state);
    announced = index;
    auto **record = reinterpret_cast<void **>(first + index * 0x60);
    const int attacker = std::max(march_city_number(record[1]), march_city_number(record[2]));
    const int defender = std::max(march_city_number(record[4]), march_city_number(record[5]));
    const int won = native_field<std::int32_t>(record, 0x30) != 0;
    std::uint64_t epoch;
    {
      std::lock_guard lock(native_ui_mutex);
      epoch = game_publication.epoch;
    }
    dispatch_personal_activity(Event::BattleReplayStarting, attacker | defender << 8 | won << 16,
                               static_cast<int>(index), epoch);
    return;
  }
  if (step != 8) {
    holding = false;
    if (step == 1)
      announced = -1;
    return original(state);
  }
  if (!count || !states || states[count - 1] != state || native_field<std::size_t>(manager, 0x30) != 0)
    return holding ? void() : original(state);
  // A map a mod showed leaves the war's middle map drawn once it closes. The state hides that map itself
  // in its step 7 (0x1BD97EC: the object at [+0x488]+0x1A0, when its +0x1C8 is set, through 0x1697D10);
  // the same is done here before the next presentation and before the state ends.
  if (holding)
    if (void *war = native_field<void *>(state, 0x488))
      if (void *map = native_field<void *>(war, 0x1A0); map && native_field<std::int32_t>(map, 0x1C8) != 0)
        reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1697D10)(map, 0);
  // A mod that has more to show asks again from inside the event; each request is answered only once
  // the previous presentation has closed, so two presentations never share the screen.
  if (ensure_application() && player_ready_requested.exchange(false, std::memory_order_acq_rel)) {
    std::uint64_t epoch;
    {
      std::lock_guard lock(native_ui_mutex);
      epoch = game_publication.epoch;
    }
    holding = true;
    dispatch_personal_activity(Event::PlayerReady, 0, static_cast<int>(PlayerReadyPlace::War), epoch);
    return;
  }
  holding = false;
  original(state);
}

// 모드 영상(PlayMovie): 플레이어 차례 화면(도시, 평정 입장, 평정 메뉴)에서 답하는 동안 모드가 영상 하나를 넣는다.
// 게임의 사건 영상 명령(0x1BC8130, 명령 +4 = 영상 번호)을 그대로 불러 어둡게 하기·영상 상태 넣기·일꾼 기다림이 원작
// 사건과 같다. 영상 번호는 시작 로고 번호(언어+7)를 빌리고, 경로 함수가 읽는 번호 표 칸(0x20DEED0 + 번호*0x28)의
// 이름을 우리 파일로 바꾼다(title_movie.inl 과 같은 방법). 로고 칸은 늘 .webm 을 연다. 경로는 .\0003\<이름>.webm 이라
// 이름 앞에 ..\ 를 붙여 게임 폴더 기준 상대 경로로 연다. 영상 상태가 빠진 뒤 다음 차례 답에서 이름을 되돌린다.
thread_local bool dispatching_ready_screen = false;
namespace mod_movie {
  const char **slot = nullptr;
  const char *saved = nullptr;
  std::string name;

  bool write(const char *value) {
    DWORD old = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &old))
      return false;
    *slot = value;
    VirtualProtect(slot, sizeof(*slot), old, &old);
    return true;
  }

  void restore() {
    if (!slot)
      return;
    if (!write(saved))
      log_trait(L"모드 영상 이름 칸을 되돌리지 못함");
    slot = nullptr;

    // 원작 영상 명령은 5번 영상만 배경을 다시 밝힌다(0x1BC8265). 언어별 로고 칸을 빌린
    // 영상도 다음 화면을 열기 전에 같은 처리를 한다. 꿈 화면의 전체 암전(0xF740)과 별개다.
    auto *fade = reinterpret_cast<void *(*)()>(native_ui_module + 0x127280)();
    auto &state = native_field<std::uint32_t>(fade, 8);
    const auto before = state;
    if (before == 4 || before <= 1) {
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1D0EFD0)(fade);
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1D0F2D0)(fade);
      auto *screen = native_field<std::byte *>(fade, 0);
      auto *level = reinterpret_cast<std::uint32_t *>(screen + 0x1C0);
      reinterpret_cast<void (*)(void *, unsigned, std::uint32_t *)>(native_ui_module + 0x16291F0)(screen, 0, level);
      state = *level == 0 ? 3 : 2;
    }
    log_trait(std::format(L"모드 영상 종료 후 배경 밝기 상태 {} → {}", before, state));
  }

  bool valid_path(std::string_view path) {
    if (path.empty() || path.size() > 120 || path.front() == '\\' || path.find("..") != std::string_view::npos)
      return false;
    return std::all_of(path.begin(), path.end(), [](char c) {
      return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' ||
             c == '.' || c == '\\';
    });
  }

  bool file_present(std::string_view path) {
    wchar_t module[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, module, MAX_PATH);
    if (!length || length >= MAX_PATH)
      return false;
    std::wstring file(module, length);
    file.erase(file.find_last_of(L'\\') + 1);
    file.append(path.begin(), path.end());
    file += L".webm";
    const auto attributes = GetFileAttributesW(file.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
  }

  // data = 게임 폴더 기준 경로(확장자 없음, 영문·숫자·_-.\ 만), 예: scripts\mods\s8.pungun-soul\movie\SOUL_INTRO
  std::int64_t play(const void *data, std::uint32_t bytes) {
    if (!data || !bytes)
      return static_cast<int>(Status::InvalidApi);
    const std::string_view path(static_cast<const char *>(data), bytes);
    if (!valid_path(path))
      return static_cast<int>(Status::InvalidApi);
    if (!dispatching_ready_screen || !file_present(path))
      return -8;
    auto *settings = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E99C98), 0);
    void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
    if (!settings || !manager || !native_field<void *>(manager, 0x48))
      return -8;
    const std::uint32_t language = native_field<std::uint8_t>(settings, 0x188);
    if (language >= 5)
      return -8;
    const std::int32_t id = static_cast<std::int32_t>(7 + language);
    restore();
    name = "..\\";
    name.append(path);
    slot = reinterpret_cast<const char **>(native_ui_module + 0x20DEED0 + 0x28 * static_cast<std::uintptr_t>(id));
    saved = *slot;
    if (!write(name.c_str())) {
      slot = nullptr;
      return -8;
    }
    alignas(8) std::int32_t command[4]{0, id, 0, 0};
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BC8130)(command);
    log_trait(L"모드 영상 상태를 넣음");
    return 0;
  }
} // namespace mod_movie

void dispatch_council_entry_ready(std::uint64_t epoch, PlayerReadyPlace place = PlayerReadyPlace::CouncilEntry) {
  mod_movie::restore();
  const bool screen = std::exchange(dispatching_ready_screen, true);
  const bool entry = std::exchange(dispatching_council_entry, true);
  dispatch_personal_activity(Event::PlayerReady, 0, static_cast<int>(place), epoch);
  dispatching_council_entry = entry;
  dispatching_ready_screen = screen;
}

// 평정 여는 대사(「지금부터 평정을 시작하겠소」)는 평정 상태가 아니라 UserStrategyPhaseGameState(갱신 0x1BD1660)가
// 띄운다. 단계 +0x488: 1 이 그달 전쟁(MapWarStrategyPhaseGameState)을 넣고 2 로, 2 는 전쟁이 빠져 다시 맨 위가 되면
// 여는 사건(0x1BCFAD0)을 돌린 뒤 ConferenceGameState 를 넣는다. 화면 전용 요청은 그 2 단계 앞에서 답하고(CouncilOpening),
// 모드가 띄운 것(영상, 화면)이 닫힐 때까지 단계를 붙잡는다. 모드가 안에서 다시 요청하면 닫힌 뒤 같은 자리에서 또 답한다.
ui_detail::Hook user_strategy_update_hook{};
std::uint64_t user_strategy_update(void *state, void *second, void *third, void *fourth) {
  using Update = std::uint64_t (*)(void *, void *, void *, void *);
  const auto original = reinterpret_cast<Update>(user_strategy_update_hook.original);
  static bool holding = false;
  if (native_field<std::int32_t>(state, 0x488) != 2) {
    holding = false;
    return original(state, second, third, fourth);
  }
  if (!player_phase_idle(0x26CF108)) // 전쟁 단계나 모드가 띄운 것이 위에 있다
    return holding ? 0 : original(state, second, third, fourth);
  if (ensure_application() && screen_ready_requested.load(std::memory_order_acquire)) {
    if (!screen_free_for_ready())
      return 0;
    screen_ready_requested.store(false, std::memory_order_release);
    std::uint64_t epoch;
    {
      std::lock_guard lock(native_ui_mutex);
      epoch = game_publication.epoch;
    }
    holding = true;
    dispatch_council_entry_ready(epoch, PlayerReadyPlace::CouncilOpening);
    return 0;
  }
  holding = false;
  return original(state, second, third, fourth);
}

// 게임이 사건 명령(0x1BC8130 끝부분)에서 하듯 논리 일꾼 스레드를 재운다: 일꾼에 표시를 하고 주 스레드를 깨운 뒤, 주
// 스레드가 다시 깨울 때까지 기다린다. 그 사이 주 스레드는 쌓인 상태(영상, 꿈 화면 가드)를 돌린다.
void wait_on_logic_worker() {
  void *runner = native_field<void *>(state_manager(), 0x48);
  void *worker = runner ? native_field<void *>(runner, 0x50) : nullptr;
  if (!worker)
    return;
  InterlockedExchange(reinterpret_cast<volatile LONG *>(static_cast<std::byte *>(worker) + 0x70), 1);
  SetEvent(native_field<HANDLE>(worker, 0x60));
  WaitForSingleObject(native_field<HANDLE>(native_field<void *>(worker, 8), 0x20), INFINITE);
}

// 소개 장면이 있는 새 게임은 장면 종료 직후 평정 곡을 요청하기 전에 기다린다.
// 1단계를 생략한 새 게임은 restore_game_update에서 첫 3단계 진입을 보류한다.
ui_detail::Hook opening_scene_hook{};
std::uint64_t opening_scene(void *owner, std::uint64_t scene) {
  const auto result = reinterpret_cast<std::uint64_t (*)(void *, std::uint64_t)>(opening_scene_hook.original)(owner, scene);
  if (reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module != 0x1BDCEE8 || !ensure_application())
    return result;
  // 모드가 안에서 다시 요청하면(영상 뒤 꿈 화면) 같은 자리에서 또 답한다.
  for (int round = 0; round < 8 && screen_ready_requested.load(std::memory_order_acquire); ++round) {
    screen_free_for_ready(); // 제목 덧그림 판이 남아 있으면 치운다
    screen_ready_requested.store(false, std::memory_order_release);
    std::uint64_t epoch;
    {
      std::lock_guard lock(native_ui_mutex);
      epoch = game_publication.epoch;
    }
    // 영상은 이 안에서 끝까지 돈다(0x1BC8130 이 일꾼을 재우고 영상 상태가 끝나면 깨운다). 꿈 화면의 가드에는 같은
    // 깨우기 콜백을 달아(push_council_guard), 판이 다 거둬져 가드가 빠질 때 일꾼이 깨어난다.
    opening_runner = native_field<void *>(state_manager(), 0x48);
    dispatch_council_entry_ready(epoch, PlayerReadyPlace::CouncilOpening);
    const bool waiting = council_guard != nullptr;
    opening_runner = nullptr;
    if (waiting)
      wait_on_logic_worker();
  }
  return result;
}

void council_entry_step(void *state) {
  void *manager = native_field<void *>(state, 0x10);
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  // A waiting PlayerReady request is answered here, once the game's own entrance reports have played
  // (a month with battles answers it earlier, in map_war_update): the command menu is not up yet, so a
  // map shown now is not drawn over it. As in map_war_update, the step (a one-shot move to the command
  // state, 0x197A1F0 → 0xECA90) is held back while what a mod showed is up, and a mod that asks again from
  // inside is answered here once that has closed; the command menu comes only after the last one.
  static bool holding = false;
  if (holding) {
    if (!player_phase_idle(0x269D3D0)) // ConferenceGameState under a presentation, or something queued
      return;
    if (ready && take_screen_ready()) {
      dispatch_council_entry_ready(epoch);
      return;
    }
    holding = false;
  } else if (ready && take_screen_ready()) {
    holding = true;
    dispatch_council_entry_ready(epoch);
    return;
  }

  reinterpret_cast<void (*)(void *)>(council_entry_hook.original)(state);

  // This step returns after the entrance presentation and the transition
  // to the council command state. The initialization step precedes it.
  void *current = native_field<void *>(manager, 0x30);
  if (ready && native_field<std::uintptr_t>(current, 0) == native_ui_module + 0x26A7B18 &&
      native_field<std::uint8_t>(manager, 0x38) == 0) {
    void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    const auto date = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
    dispatch_personal_activity(Event::CouncilEntered, 0, date, epoch);
    refresh_scene_backgrounds();
  }
}

// PlayerReady: a mod asks once (RequestPlayerReady) and hears back when the player can act.
// A dialog opened inside the month change is torn down by the month's later state changes;
// CityStateCommandMain's per-frame step (0x1848AD0) while UserPersonalPhaseGameState is the top
// game state with nothing queued is the measured idle city screen.
std::atomic<bool> player_ready_requested{false};
// Set by LimitMarchRelief inside MarchStarting, cleared when that march returns (battle_stat_services.inl):
// what a reinforcing unit may bring, how many units may still come, and for which sides.
struct MarchRelief {
  int soldiers = 0, units = 0, sides = 0;
};
MarchRelief march_relief;
// SetForceUnitCapacity: by force number, the percent its officers' units hold beyond the game's capacity.
std::array<std::atomic<std::uint8_t>, 256> force_unit_capacity{};
ui_detail::Hook city_command_main_hook{}, council_command_main_hook{}, council_command_update_hook{};

// The council's main command step (ConferenceMainCommandState slot 2, 0x19798F0) runs every frame on the
// game's logic thread with the event runner (manager +0x48) present, like the game's own events: a line
// shown from it waits for the player and returns. The council's entry event must not show anything: the
// room is still being built there and the UI thread then waits on our dispatch lock.
bool player_phase_idle(std::uintptr_t top_vtable) {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  const auto count = native_field<std::size_t>(manager, 0x10);
  auto **states = native_field<void **>(manager, 0x20);
  return count && states && native_field<std::size_t>(manager, 0x30) == 0 &&
         native_field<std::uintptr_t>(states[count - 1], 0) == native_ui_module + top_vtable;
}

thread_local bool dispatching_council_ready = false;
void update_officer_notices();
std::atomic<bool> unlimited_jewel_changes{false};

void raise_player_ready(std::uintptr_t top_vtable) {
  text_table_header(true);
  update_officer_notices();
  if (unlimited_jewel_changes.load(std::memory_order_relaxed)) {
    auto *world = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
    if (world && native_field<void *>(world,0xE0) && world[0x5C49] != std::byte{})
      world[0x5C49] = std::byte{};
  }
  if (!player_ready_requested.load(std::memory_order_acquire) && !screen_ready_requested.load(std::memory_order_acquire))
    return;
  const bool idle = player_phase_idle(top_vtable);
  if (!idle || !ensure_application() || !screen_free_for_ready() || !take_screen_ready())
    return;
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }
  const auto place = top_vtable == 0x269D3D0 ? PlayerReadyPlace::CouncilMenu : PlayerReadyPlace::City; // ConferenceGameState
  mod_movie::restore();
  const bool previous = std::exchange(dispatching_council_ready, place == PlayerReadyPlace::CouncilMenu);
  const bool screen = std::exchange(dispatching_ready_screen, true);
  dispatch_personal_activity(Event::PlayerReady, 0, static_cast<int>(place), epoch);
  dispatching_ready_screen = screen;
  dispatching_council_ready = previous;
}

extern "C" __declspec(dllexport) bool S8CityRestEvents(bool night) {
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready) return true;
    epoch = game_publication.epoch;
  }
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root) return true;
  auto *hero = native_field<std::byte *>(root, 0xE0);
  if (!hero) return true;
  // 도시 명령 대기 신호를 소비하지 않고 휴양 전용 처리기만 부른다.
  dispatch_personal_activity(Event::PlayerReady, 0, night ? 7 : 8, epoch);
  std::lock_guard lock(native_ui_mutex);
  if (!game_publication.ready || game_publication.epoch != epoch ||
      native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0) != root ||
      native_field<std::byte *>(root, 0xE0) != hero) return false;
  auto *role = native_field<std::byte *>(hero, 0x10);
  return role && native_field<std::uint8_t>(role, 8) != 13;
}

using CommandStep = std::uint64_t (*)(void *, void *, void *, void *);
std::uint64_t city_command_main_step(void *state, void *second, void *third, void *fourth) {
  const auto result = reinterpret_cast<CommandStep>(city_command_main_hook.original)(state, second, third, fourth);
  raise_player_ready(0x26CF258); // UserPersonalPhaseGameState
  return result;
}

// What a mod shows from PlayerReady in the council is drawn under the main command step's own parts (the
// 진행 button, the bars along the top, the turning-point orbs, the game menu). The game takes them away by
// leaving the step (ConferenceMainCommandState slot 3, 0x19797C0) and brings them back by entering it
// (slot 1, 0x1979EA0); both take the state alone. So the step is left at the first such screen and
// entered again once the mod's handler returns, which keeps the parts away between its screens too.
struct CouncilMainStep {
  void *state = nullptr;
  bool left = false;
};
CouncilMainStep council_main_step;
void enable_council_plot();

// Leaving the step keeps two parts of the strategy screen's frame (the object at 0x2E99460, built by
// 0x1D033B0): the header along the top (+0x20, CmnHeaderCaptionSet) and the system menu at the top right
// (+0x28, SystemMenu). Both are up whenever the main command step runs, so they are shown again as they were.
void show_council_frame(bool visible) {
  auto *frame = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E99460);
  if (!frame)
    return;
  const std::pair<std::size_t, std::uintptr_t> parts[] = {{0x20, 0x25FCAA0}, {0x28, 0x2601F68}};
  for (const auto &[offset, vtable] : parts)
    if (void *part = native_field<void *>(frame, offset);
        part && native_field<std::uintptr_t>(part, 0) == native_ui_module + vtable)
      reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(part, 0)[0x108 / 8])(part, visible);
}

bool leave_council_main_step() {
  auto &step = council_main_step;
  if (!step.state || native_field<std::uintptr_t>(step.state, 0) != native_ui_module + 0x26A7B18)
    return false;
  if (!std::exchange(step.left, true)) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x19797C0)(step.state);
    show_council_frame(false);
  }
  return true;
}

// The main command step last run, for a canvas that hides its 진행 button while open.
void *last_council_main_step = nullptr;
void *council_proceed_hidden = nullptr;

// The 진행 button's shortcut is the pad's B: pressed on a canvas, it ended the council once the canvas closed.
// The step's update (0x19798F0) goes to 진행 (0x19793D0) only while the button is shown and enabled
// (+0x40 low two bits), so the button alone is hidden under the canvas. It is the part the step's leave
// (0x19797C0) hides: step +0x18 -> +0 -> +0x60 -> +0x10 -> +0x1B0. Leaving and entering the whole step
// instead left every menu shut afterwards.
void leave_council_step_under_canvas(bool leave) {
  void *button = nullptr;
  if (!leave) {
    button = std::exchange(council_proceed_hidden, nullptr);
  } else if (void *state = council_room && council_room->menu_entered && council_room->command_state
                               // 야간 평정실: 명령 단계는 따로 돈다(council_menu_proceed 가 같은 길로 진행 단추를 읽는다).
                               ? council_room->command_state
                               : last_council_main_step && native_field<std::uintptr_t>(last_council_main_step, 0) ==
                                         native_ui_module + 0x26A7B18
                                     ? last_council_main_step
                                     : nullptr;
             !council_proceed_hidden && state) {
    void *owner = native_field<void *>(native_field<void *>(native_field<void *>(state, 0x18), 0), 0x60);
    void *bar = owner ? native_field<void *>(owner, 0x10) : nullptr;
    button = bar ? native_field<void *>(bar, 0x1B0) : nullptr;
    council_proceed_hidden = button;
  }
  if (!button) return;
  // +0x1F0 is the button's pressed mark. The step's update reads it whether or not the button is shown and
  // asks to end the council, so a B pressed while the step was paused under the canvas must not survive.
  if (!leave) native_field<std::uint8_t>(button, 0x1F0) = 0;
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(button, 0)[0x108 / 8])(button, !leave);
}

// 전역 연출 동안 진행 단추를 화면에서도 뺀다(12-10). 위 함수가 숨기는 +0x1B0 은 누름을 받는 단추일 뿐이라
// 밤 평정실에서 그림이 남았다. 원작이 명령 단계를 떠날 때(0x19797C0) 하는 대로 평정 화면 틀(0x2E99460)을
// 0x1D0BCC0(틀, 0)으로 내린다(명령 메뉴 +0x10 과 그 진행 그림 +0x208). 1 을 넘기면 0x1D08780 으로 되살린다.
bool council_frame_hidden_for_sequence = false;
void hide_council_proceed_for_sequence(bool hide) {
  // 정규 평정은 PlayerReady가 끝날 때까지 명령 단계 전체를 내린다.
  // 여기서 먼저 되살리면 뒤따르는 권역 지도 위에 진행과 명령줄이 다시 나타난다.
  if (council_main_step.left)
    return;
  leave_council_step_under_canvas(hide);
  void *frame = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
  // 평정 진행 단추를 찾았을 때(평정 중)만 내린다. 턴 중 선포에서는 틀을 건드리지 않는다.
  if (!frame || council_frame_hidden_for_sequence == hide || (hide && !council_proceed_hidden))
    return;
  council_frame_hidden_for_sequence = hide;
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D0BCC0)(frame, !hide);
}

std::uint64_t council_command_main_step(void *state, void *second, void *third, void *fourth) {
  last_council_main_step = state;
  const auto result = reinterpret_cast<CommandStep>(council_command_main_hook.original)(state, second, third, fourth);
  // An overlay closed in the council has no city or title layout to finish its release.
  release_stale_canvas(true);
  council_main_step = {state, false};
  raise_player_ready(0x269D3D0); // ConferenceGameState
  if (council_main_step.left) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1979EA0)(state);
    show_council_frame(true);
  }
  // Entering sets which commands can be chosen by the game's own table, which turns a mod's off. The
  // original step enters too, so the mod's buttons are turned back on after every step, not only after a mod screen.
  enable_council_plot();
  council_main_step = {};
  return result;
}

std::uint64_t council_command_main_update(void *state, void *second, void *third, void *fourth) {
  const auto result = reinterpret_cast<CommandStep>(council_command_update_hook.original)(state, second, third, fourth);
  raise_player_ready(0x269D3D0);
  // A mod may grey out or enable its command in PlayerReady (a scheme used from the map, say) while the main step
  // goes on; the step's enter is not run again, so the buttons are set again every frame of the step.
  enable_council_plot();
  return result;
}

// ShowConfirm: the game's own yes/no dialog ("CmnYesNoState"). 0x16710 builds it and then
// waits on the event runner (manager +0x48), which only exists inside the game's events, so
// this builds the same 0x68-byte setup itself and queues it with 0x11B30. The game copies
// the callable (a std::function, impl pointer at +0x38) and calls slot 2 with the result,
// whose +8 is 0x7FFFFFFD for yes and 0x7FFFFFFE for no; we answer with Event::ConfirmAnswered.
struct ConfirmCallable {
  const void *const *vtable;
  std::int32_t token;
};

void *confirm_copy(const ConfirmCallable *self, void *where) {
  return new (where) ConfirmCallable(*self);
}
void confirm_call(ConfirmCallable *self, void **result) {
  const bool yes = native_field<std::int32_t>(*result, 8) == 0x7FFFFFFD;
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }
  if (ensure_application())
    dispatch_personal_activity(Event::ConfirmAnswered, self->token, yes ? 1 : 0, epoch);
}
const void *confirm_target_type(const ConfirmCallable *) { return nullptr; }
void confirm_delete(ConfirmCallable *, bool) {} // always stored in place, nothing to free
void *confirm_get(ConfirmCallable *self) { return &self->token; }
const void *const confirm_vtable[] = {
    reinterpret_cast<const void *>(&confirm_copy), reinterpret_cast<const void *>(&confirm_copy),
    reinterpret_cast<const void *>(&confirm_call), reinterpret_cast<const void *>(&confirm_target_type),
    reinterpret_cast<const void *>(&confirm_delete), reinterpret_cast<const void *>(&confirm_get)};

// The dialog keeps pointers to its text, so the formatted lines live in a small ring.
constexpr std::size_t confirm_text_chars = 0x7D2 / sizeof(wchar_t);
wchar_t confirm_texts[4][confirm_text_chars];
std::size_t confirm_text_next = 0;

// narration: 단추 없는 게임 알림(CmnNarrationState, 0xF990 이 띄우는 것). 누르면 닫히고 token 으로 알린다.
bool show_confirm(std::int32_t token, const wchar_t *text, bool narration = false) {
  const auto module = native_ui_module;
  auto *line = confirm_texts[confirm_text_next++ % std::size(confirm_texts)];
  line[0] = L'\0';
  // Expands the game's name tags (colored officer and city names) like 0x16710 does.
  reinterpret_cast<void (*)(wchar_t *, const wchar_t *)>(module + 0x1720190)(line, text);

  // std::list<const wchar_t *> with one line: sentinel from 0x10F60, node {next, prev, text}.
  using NewNode = void **(*)(void *, void *, void *);
  void **head = reinterpret_cast<NewNode>(module + 0x10F60)(nullptr, nullptr, nullptr);
  void **node = reinterpret_cast<NewNode>(module + 0x10F60)(nullptr, head, head[1]);
  node[2] = line;
  static_cast<void **>(head[1])[0] = node;
  head[1] = node;

  std::array<std::byte, 0x68> setup{};
  auto put = [&](std::size_t offset, auto value) { std::memcpy(setup.data() + offset, &value, sizeof(value)); };
  put(0x00, head);
  put(0x08, std::size_t{1});
  if (narration) {
    // 0xF990 이 채우는 그대로: 답 글 없음, +0x28 0x1010001, +0x2C 0x101, +0x38 0x100, 나머지 0.
    put(0x28, std::uint32_t{0x01010001});
    put(0x2C, std::uint16_t{0x101});
    put(0x38, std::uint16_t{0x100});
  } else {
    put(0x10, std::int32_t{1232}); // 예
    put(0x14, std::int32_t{1196}); // 아니요
    put(0x20, std::uint8_t{1});
    put(0x24, std::int32_t{1});
    put(0x28, std::uint8_t{1});
    put(0x2A, std::uint32_t{0x01010101});
    put(0x38, std::uint16_t{0x100});
    put(0x58, std::int32_t{0x7FFFFFFF});
  }

  alignas(16) std::array<void *, 8> function{};
  auto *callable = new (function.data()) ConfirmCallable{confirm_vtable, token};
  function[7] = callable;

  void *manager = reinterpret_cast<void *(*)()>(module + 0xF0B0)();
  reinterpret_cast<void (*)(void *, const char *, void *, void *)>(module + 0x11B30)(
      manager, reinterpret_cast<const char *>(module + (narration ? 0x2575A60 : 0x2591B08)), setup.data(),
      function.data());

  // The dialog copied the list; free ours the way 0x16710 does.
  reinterpret_cast<void (*)(void *)>(module + 0x10C50)(setup.data());
  void *allocator = native_field<void *>(reinterpret_cast<void *(*)()>(module + 0x14ED0)(), 0x28);
  reinterpret_cast<void (*)(void *, void *)>(native_field<std::uintptr_t *>(allocator, 0)[0x58 / 8])(allocator, head);
  return true;
}

// ShowCityMap: the game's middle map with chosen cities highlighted, as 0x1783AA0 opens it
// after a report. Setup is 0x16630's 0xA0 bytes: +0x18 caption message, +0x30 a
// ptr_list<CityData*> (ctor 0x1C860, push 0x1A0C0, dtor 0x9F3C0), +0x98 = 1. The dialog reads
// the list when it is built, after this returns, so the list lives until the map closes.
struct MapCallable {
  const void *const *vtable;
  void *cities;
  bool council;
};

// The council's command menu (the owner 0x167F990 fills) is drawn over this map when the player opens it
// from that menu: the game itself only shows the map inside events, where the menu is already away. A
// caller that comes from the menu has it hidden (vf 0x108) until the map closes. The owner is the one seen
// at the last fill; its vtable tells a freed one apart.
struct CouncilMenu {
  std::byte *owner = nullptr;
  std::uintptr_t vtable = 0;
  bool hidden = false;
};
CouncilMenu council_menu;
bool guarded_copy(void *to, const void *from, std::size_t size);

void show_council_menu(bool visible) {
  // Inside the main command step's PlayerReady the whole step is left instead, and entered when it returns.
  if (council_main_step.left || (!visible && leave_council_main_step()))
    return;
  auto &menu = council_menu;
  std::uintptr_t vtable = 0;
  if (menu.hidden == !visible || !menu.owner || !guarded_copy(&vtable, menu.owner, sizeof(vtable)) ||
      vtable != menu.vtable)
    return;
  reinterpret_cast<void (*)(void *, bool)>(reinterpret_cast<std::uintptr_t *>(vtable)[0x108 / 8])(menu.owner, visible);
  menu.hidden = !visible;
}

// A game command such as 수송 comes back with the submenu it was chosen from shut; ours came back with it
// open. It is shut as a press on its category button does (0x1680D50(menu, button), the button's +0x88 is
// its category): that also tells the council through the menu's +0x2B8 callback, and hiding the sub-list
// alone (0x167E970) without telling it left every menu unable to open.
// Closes the open submenu and gives the pad's focus back to its category button (군사 for 기법 and 수송), as the
// game does after 수송; left alone, the focus went to the jewel panel. Slot 0x288 chooses the button and puts the
// pad cursor on it (docs/research/pad-navigation.md).
void close_council_submenu(std::byte *owner) {
  void *open = nullptr;
  for (int category = 0; category < 7; ++category) {
    void *button = native_field<void *>(owner, 0x1D8 + category * sizeof(void *));
    if (!button || native_field<int>(button, 0x88) != category ||
        !reinterpret_cast<bool (*)(void *, unsigned)>(native_ui_module + 0x167E910)(owner, category))
      continue;
    reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1680D50)(owner, button);
    open = button;
  }
  if (!open)
    return;
  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(owner, 0);
  reinterpret_cast<void (*)(void *, void *)>(native_field<std::uintptr_t *>(owner, 0)[0x288 / 8])(owner, open);
}

// The council's command menu taken away under a canvas, as the map does above, but without leaving the
// main command step: the canvas is opened from a command and the step must go on running under it.
// Hidden, the menu cannot take the pad's focus from the canvas.
void hide_council_menu_under_canvas(bool hidden) {
  auto &menu = council_menu;
  std::uintptr_t vtable = 0;
  if (menu.hidden == hidden || !menu.owner || !guarded_copy(&vtable, menu.owner, sizeof(vtable)) ||
      vtable != menu.vtable)
    return;
  reinterpret_cast<void (*)(void *, bool)>(reinterpret_cast<std::uintptr_t *>(vtable)[0x108 / 8])(menu.owner, !hidden);
  menu.hidden = hidden;
  if (!hidden)
    close_council_submenu(menu.owner);
}

// Swaps the council's 상주 command row for the 통상 one, as the game's tab switch (1636320) does after it
// has written root +7280: 167C000 sends the shown row out and 167C1F0 brings the other one in. The game
// leaves the second half to the menu's update (167BB33), but a mod's command runs with the menu hidden,
// and with 167C000 alone the row was seen to stay away, so both halves are called here. The menu
// hangs off the council state at module +2E99460 (+10), as 1D08780 reads it; +21C is the shown row's
// index (1 = 상주) and +1A0 holds the two rows, of which the fill hook saw one.
void leave_petition_row() {
  const auto &seen = council_menu;
  std::uintptr_t vtable = 0;
  std::byte *menu = nullptr, *row = nullptr;
  int shown = 0;
  auto *council = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E99460), 0);
  if (council)
    guarded_copy(&menu, council + 0x10, sizeof(menu));
  if (!menu || !seen.owner || !guarded_copy(&vtable, seen.owner, sizeof(vtable)) || vtable != seen.vtable ||
      !guarded_copy(&shown, menu + 0x21C, sizeof(shown)) || shown != 1 ||
      !guarded_copy(&row, menu + 0x1A8, sizeof(row)) || row != seen.owner)
    return;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x167C000)(menu);
  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x167C1F0)(menu, 0);
}

// 밤 도시에서 출진을 돌리는 동안 도시 화면(위 정보 띠·왼쪽 판·시설 아이콘과 메뉴)을 감춘다. 비책 연출·요격 창 위에
// 시설 아이콘이 떠 있었다(12-11). 감출 때의 표시 값을 적어 두었다가 출진을 마치면 그대로 되돌린다.
class CityScreenHidden {
public:
  void hide() {
    if (hidden_)
      return;
    hidden_ = true;
    void *in_game = council_room_in_game();
    if (!in_game)
      return;
    if (void *screen = council_city_screen(in_game)) {
      for (std::size_t i = 0; i < council_city_info_parts.size(); ++i)
        if (void *part = native_field<void *>(screen, council_city_info_parts[i]))
          info_[i] = {part, native_field<std::uint32_t>(part, 0x40)};
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x15783D0)(screen, false);
    }
    void *city_layout = native_field<void *>(in_game, 0xBB8);
    // 다시 채우기(0x1611150)는 +0x200 을 검사 없이 읽는다. 도시 화면이 아닐 때 인공지능 비책 출진 연출에서
    // 이 칸이 비어 튕겼다(이슈 39, 12-15). 그때는 감출 도시 화면도 없다.
    // 그래도 연출이 끝날 때 다시 채워야 연출 그림(소용돌이)이 도시 화면에 남지 않는다. 그때 칸이 찼으면 채운다.
    if (city_layout && !native_field<void *>(city_layout, 0x200)) {
      unfilled_layout_ = city_layout;
      city_layout = nullptr;
    }
    // 판만 숨기면 게임이 도시 화면을 다시 채울 때(0x1611150) 도로 보여 지도 위에 시설 아이콘이 남았다(12-12).
    // 게임의 「도시 화면 숨김」(0x16111E0: 주인 +0x261 을 세우고 다시 채움)으로 숨긴다.
    // 판 상태는 숨기기 전에 적어 둔다(숨긴 뒤에 적으면 되돌릴 때도 숨은 채로 남는다).
    for (std::size_t i = 0; city_layout && i < facilities_.size(); ++i)
      if (void *facility = native_field<void *>(city_layout, 0x210 + i * sizeof(void *)))
        facilities_[i] = {facility, native_field<std::uint32_t>(facility, 0x40)};
    if (city_layout) {
      layout_ = city_layout;
      layout_hidden_ = native_field<std::uint8_t>(city_layout, 0x261);
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x16111E0)(city_layout, true);
    }
    for (const auto &[facility, flags] : facilities_)
      if (facility)
        set_facility_menu_visible(facility, false);
  }
  ~CityScreenHidden() {
    for (const auto &[part, flags] : info_)
      if (part) {
        reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(part, 0)[0x108 / 8])(part, (flags & 1) != 0);
        native_field<std::uint32_t>(part, 0x40) = flags;
      }
    if (layout_)
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x16111E0)(layout_, layout_hidden_ != 0);
    else if (unfilled_layout_ && unfilled_layout_ == current_city_layout() && native_field<void *>(unfilled_layout_, 0x200))
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x16111E0)(
          unfilled_layout_, native_field<std::uint8_t>(unfilled_layout_, 0x261) != 0);
    for (const auto &[facility, flags] : facilities_)
      if (facility) {
        set_facility_menu_visible(facility, (flags & 1) != 0);
        native_field<std::uint32_t>(facility, 0x40) = flags;
      }
  }

private:
  bool hidden_ = false;
  static void *current_city_layout() {
    void *in_game = council_room_in_game();
    return in_game ? native_field<void *>(in_game, 0xBB8) : nullptr;
  }
  void *layout_ = nullptr;
  void *unfilled_layout_ = nullptr;
  std::uint8_t layout_hidden_ = 0;
  std::array<std::pair<void *, std::uint32_t>, 4> info_{};
  std::array<std::pair<void *, std::uint32_t>, 10> facilities_{};
};

// 도시 화면에서 연 지도(인공지능 전역의 진영 지도 등)는 시설 아이콘이 지도 위에 남았다(12-12).
// 지도가 닫힐 때까지 도시 화면을 감췄다가 되돌린다.
std::unique_ptr<CityScreenHidden> map_city_screen;

void *map_copy(const MapCallable *self, void *where) { return new (where) MapCallable(*self); }
void map_call(MapCallable *self, void *) {
  if (!self->cities)
    return;
  if (self->council) {
    hide_council_proceed_for_sequence(false);
    show_council_menu(true);
  } else {
    map_city_screen.reset();
  }
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x9F3C0)(self->cities);
  delete[] static_cast<std::byte *>(self->cities);
  self->cities = nullptr;
}
void map_delete(MapCallable *, bool) {}
void *map_get(MapCallable *self) { return &self->cities; }
const void *const map_vtable[] = {
    reinterpret_cast<const void *>(&map_copy), reinterpret_cast<const void *>(&map_copy),
    reinterpret_cast<const void *>(&map_call), reinterpret_cast<const void *>(&confirm_target_type),
    reinterpret_cast<const void *>(&map_delete), reinterpret_cast<const void *>(&map_get)};

bool show_city_map(const std::uint8_t *cities, std::size_t count, bool over_council_menu) {
  const auto module = native_ui_module;
  auto *root = *reinterpret_cast<std::byte **>(module + 0x2E98BC8);
  if (!root)
    return false;
  // Reports from other forces can also be delivered during the player’s council step.
  over_council_menu = over_council_menu || council_main_step.state ||
      (council_room && council_room->menu_entered && council_room->command_state);
  auto *list = new std::byte[0x10]{};
  reinterpret_cast<void (*)(void *)>(module + 0x1C860)(list);
  for (std::size_t index = 0; index < count; ++index)
    if (cities[index] >= 1 && cities[index] <= native_max_city_id())
      if (auto *city = *reinterpret_cast<void **>(root + native_city_offset() + cities[index] * sizeof(void *)))
        // 0x1A0C0 appends one element. (0xAEBC0 replaces the list with a city's neighbours instead.)
        reinterpret_cast<void (*)(void *, void **)>(module + 0x1A0C0)(list, &city);

  // With the event runner present (the game's logic thread) the game's own 0x1783AA0 shows the map and
  // waits until it is closed, so a line said after this call comes after the map. It borrows the list.
  void *manager = reinterpret_cast<void *(*)()>(module + 0xF0B0)();
  if (native_field<void *>(manager, 0x48)) {
    if (over_council_menu) {
      show_council_menu(false);
      hide_council_proceed_for_sequence(true);
    }
    {
      CityScreenHidden city_screen;
      if (!over_council_menu)
        city_screen.hide();
      const DispatchYield yield;
      reinterpret_cast<void (*)(void *)>(module + 0x1783AA0)(list);
    }
    if (over_council_menu) {
      hide_council_proceed_for_sequence(false);
      show_council_menu(true);
    }
    reinterpret_cast<void (*)(void *)>(module + 0x9F3C0)(list);
    delete[] list;
    return true;
  }

  alignas(16) std::array<std::byte, 0xA0> setup{};
  reinterpret_cast<void (*)(void *)>(module + 0x16630)(setup.data());
  setup[0] = std::byte{0};
  native_field<std::int32_t>(setup.data(), 0x18) = 0x4A6;
  native_field<void *>(setup.data(), 0x30) = list;
  native_field<std::uint64_t>(setup.data(), 0x98) = 1;

  if (over_council_menu) {
    show_council_menu(false);
    hide_council_proceed_for_sequence(true);
  } else {
    map_city_screen = std::make_unique<CityScreenHidden>();
    map_city_screen->hide();
  }
  alignas(16) std::array<void *, 8> function{};
  function[7] = new (function.data()) MapCallable{map_vtable, list, over_council_menu};

  reinterpret_cast<void (*)(void *, const char *, void *, void *)>(module + 0x32E70)(
      manager, reinterpret_cast<const char *>(module + 0x20A01A0), setup.data(), function.data());
  return true;
}

// SetHeaderCaption: our own picture for the caption at the top left of a screen (the alliance map's
// title, for one). The captions are owned by the object at module +0x350A4C0: +0 the caption shown
// (CmnCaptionLayout), whose +0x1A8 is a CmnCaptionText with the lettering on its pane 2 (a picture, 400 x
// 88) and whose +0x1B0 is the picture number it shows (000_cmn_txt_caption, numbers 0x4EE..0x569). The game
// puts a number's picture on with 0x1683320(caption, number); while a picture of ours is set it is put on
// after each of those, the way the canvas puts a picture on a pane (set_canvas_image). Taking ours away
// shows the game's number again.
// The caption is hidden on screens that have none (the council). A caller on such a screen asks for it to
// be brought up as the game does (0x1684FD0): vf 0x108 shows it and 0x1683630 plays its parts (+0x1A0 the
// band, +0x1A8 the lettering) in; it is hidden again when the picture is taken away.
// The owner's +8 is a second lettering (a CmnCaptionText itself) that shows the caption going out while the
// new one comes in: 0x1684FD0 gives it the number the caption had, which may be a stale one of the game's,
// just before it sets the caption's. Ours is put on that one as well.
struct HeaderCaption {
  std::vector<std::byte> bytes;
  void *atlas = nullptr;
  bool shown = false;
  bool raised = false;
};
HeaderCaption header_caption;
void *load_turning_point_picture(const std::vector<std::byte> &picture);
ui_detail::Hook header_caption_hook{}, header_caption_pop_hook{};

void *header_caption_layout() {
  auto *owner = *reinterpret_cast<void **>(native_ui_module + 0x350A4C0);
  return owner ? native_field<void *>(owner, 0) : nullptr;
}

void put_header_lettering(void *text) {
  const auto module = native_ui_module;
  if (!header_caption.atlas || !text || native_field<std::int32_t>(text, 0x150) <= 2)
    return;
  void *pane = native_field<void **>(text, 0x148)[2];
  void *holder = native_field<void *>(text, 0x98);
  if (!pane || !holder || native_field<std::uint8_t>(pane, 0x112) != 1)
    return;
  void *resource = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(module + 0xAADB20)(
      native_field<void *>(holder, 0x10), "s8_header_caption", static_cast<std::byte *>(header_caption.atlas) + 0x28,
      1);
  if (!resource)
    return;
  auto *table = native_field<std::uintptr_t *>(pane, 0);
  void *drawable = reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(pane, 0, 0);
  if (!drawable)
    return;
  table = native_field<std::uintptr_t *>(drawable, 0);
  reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, resource);
  // 닫을 때 되돌린 원작 번호가 0이면 원작이 글자 칸을 숨겨 둔다(+0x104 의 0x40, 12-18 재진입). 다시 보이게 한다.
  reinterpret_cast<void (*)(void *, int)>(module + 0x1D15BC0)(pane, 1);
}

void put_header_caption(void *caption) {
  if (!caption)
    return;
  put_header_lettering(native_field<void *>(caption, 0x1A8));
  if (auto *owner = *reinterpret_cast<void **>(native_ui_module + 0x350A4C0))
    put_header_lettering(native_field<void *>(owner, 8));
}

void header_caption_number(void *caption, int number) {
  reinterpret_cast<void (*)(void *, int)>(header_caption_hook.original)(caption, number);
  if (header_caption.shown && caption == header_caption_layout())
    put_header_caption(caption);
}

// 원작 창은 열 때 머리글 번호를 쌓고(0x1684FD0, 주인 +0x10~+0x18) 닫을 때 뺀다(0x16913E0). 뺀 뒤 남는 번호가 없으면
// 원작은 띠까지 퇴장 연출로 내보낸다. 우리가 올린 머리글은 쌓여 있지 않아 장수 정보 창을 닫을 때 함께 사라졌다(12-18).
// 올려 둔 동안에는 번호만 빼고 머리글은 둔다. leave 는 남는 번호가 있어도 퇴장시키라는 뜻이라 함께 끈다.
void header_caption_pop(void *owner, int leave) {
  if (header_caption.raised && native_field<void *>(owner, 0)) {
    auto &end = native_field<std::uintptr_t>(owner, 0x18);
    const auto count = (end - native_field<std::uintptr_t>(owner, 0x10)) / sizeof(std::int32_t);
    if (count <= 1) {
      end -= count * sizeof(std::int32_t);
      return;
    }
    leave = 0;
  }
  reinterpret_cast<void (*)(void *, int)>(header_caption_pop_hook.original)(owner, leave);
}

bool set_header_caption(const std::byte *picture, std::size_t bytes, bool raise) {
  void *caption = header_caption_layout();
  const auto show = [&](bool visible) {
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(caption, 0)[0x108 / 8])(caption, visible);
  };
  if (!bytes) {
    // Back to the game's own: its number is put on again by the unhooked function.
    if (std::exchange(header_caption.shown, false) && caption && header_caption_hook.original)
      reinterpret_cast<void (*)(void *, int)>(header_caption_hook.original)(
          caption, native_field<std::int32_t>(caption, 0x1B0));
    if (std::exchange(header_caption.raised, false) && caption)
      show(false);
    return true;
  }
  if (bytes < 8 || std::memcmp(picture, "GT1G", 4) != 0)
    return false;
  // A picture stays loaded once given: the pane may still show it.
  if (header_caption.bytes.size() != bytes || std::memcmp(header_caption.bytes.data(), picture, bytes) != 0) {
    header_caption.bytes.assign(picture, picture + bytes);
    header_caption.atlas = load_turning_point_picture(header_caption.bytes);
  }
  if (!header_caption.atlas)
    return false;
  header_caption.shown = true;
  if (raise && caption) {
    show(true);
    header_caption.raised = true;
  }
  put_header_caption(caption);
  if (raise && caption) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1683630)(caption);
    // 닫을 때 원작 번호를 되돌려 두므로, 다시 올릴 때 등장 연출이 그 번호의 글자를 끼운다. 그 뒤에 다시 덮는다.
    put_header_caption(caption);
  }
  return true;
}

// ChooseForceOnMap: the middle map as the council's alliance menu opens it (0x19B2570), where the player
// picks one force. Setup: word +0 = 1, +8 the caption, +0x44 = 0x50A, +0x58 a std::function called with
// the map dialog once it is built, +0x98 = 1. That one gives the picker (dialog +0x1F0 is the controller,
// its +0x1D8 the picker) the forces to choose from with 0x1692EF0 and fills the controller's callbacks,
// the five the game's plainest picker (0x1864CD0) fills: +0x210 decided, +0x250 cancelled, 0x164B0 and
// +0x398 pointed at a force, +0x2D0 pointed away. The picked force is the registry entry (table at module
// +0x34C8630) of the handle at picker +0x2B8; its number is the byte at +8. The dialog closes with vf
// 0x2B8 and the answer goes out when the state ends: Event::ConfirmAnswered, value = force number + 1,
// 0 when cancelled.
struct ForceChoice {
  std::int32_t token = 0;
  bool over_council_menu = false;
  bool open = false;
  std::vector<std::uint8_t> forces;
  void *dialog = nullptr;
  int answer = 0;
  wchar_t caption[64]{};
};
ForceChoice force_choice;

struct ForceCallable {
  const void *const *vtable;
  int kind; // 0 dialog built, 1 decided, 2 cancelled, 3 nothing to do, 4 the state ended
};
void *force_copy(const ForceCallable *self, void *where) { return new (where) ForceCallable(*self); }
void force_delete(ForceCallable *, bool) {}
void *force_get(ForceCallable *self) { return &self->kind; }
std::uintptr_t force_call(ForceCallable *self, void **argument);
const void *const force_vtable[] = {
    reinterpret_cast<const void *>(&force_copy), reinterpret_cast<const void *>(&force_copy),
    reinterpret_cast<const void *>(&force_call), reinterpret_cast<const void *>(&confirm_target_type),
    reinterpret_cast<const void *>(&force_delete), reinterpret_cast<const void *>(&force_get)};

void close_force_map() {
  if (void *dialog = std::exchange(force_choice.dialog, nullptr))
    reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(dialog, 0)[0x2B8 / 8])(dialog);
}

void fill_force_map(void *dialog) {
  const auto module = native_ui_module;
  auto &choice = force_choice;
  auto *root = *reinterpret_cast<std::byte **>(module + 0x2E98BC8);
  void *controller = dialog ? native_field<void *>(dialog, 0x1F0) : nullptr;
  void *picker = controller ? native_field<void *>(controller, 0x1D8) : nullptr;
  if (!choice.open || !root || !picker)
    return;
  choice.dialog = dialog;

  // Every force is a node {ForceData *, next} from the registry entry of the handle at root +0x30.
  alignas(16) std::byte list[0x10]{};
  reinterpret_cast<void (*)(void *)>(module + 0x1C860)(list);
  auto **heads = *reinterpret_cast<void ***>(module + 0x34C8630);
  const auto *handle = native_field<const std::uint32_t *>(root, 0x30);
  void **node = heads && handle && *handle < *reinterpret_cast<std::uint32_t *>(module + 0x34C8660)
                    ? static_cast<void **>(heads[*handle])
                    : nullptr;
  for (; node; node = static_cast<void **>(node[1]))
    if (void *force = node[0])
      if (std::ranges::find(choice.forces, native_field<std::uint8_t>(force, 8)) != choice.forces.end())
        reinterpret_cast<void (*)(void *, void **)>(module + 0x1A0C0)(list, &force);
  reinterpret_cast<void (*)(void *, void *)>(module + 0x1692EF0)(picker, list);
  reinterpret_cast<void (*)(void *)>(module + 0x9F3C0)(list);

  const auto assign = reinterpret_cast<void (*)(void *, void *)>(module + 0x10830);
  const auto callable = [](std::array<void *, 8> &function, int kind) {
    function = {};
    function[7] = new (function.data()) ForceCallable{force_vtable, kind};
    return function.data();
  };
  alignas(16) std::array<void *, 8> function;
  assign(static_cast<std::byte *>(controller) + 0x210, callable(function, 1));
  assign(static_cast<std::byte *>(controller) + 0x250, callable(function, 2));
  reinterpret_cast<void (*)(void *, void *)>(module + 0x164B0)(controller, callable(function, 3));
  assign(static_cast<std::byte *>(controller) + 0x2D0, callable(function, 3));
  assign(static_cast<std::byte *>(controller) + 0x398, callable(function, 3));
}

void end_force_choice(bool tell) {
  auto &choice = force_choice;
  if (!std::exchange(choice.open, false))
    return;
  choice.dialog = nullptr;
  if (choice.over_council_menu)
    show_council_menu(true);
  if (!tell)
    return;
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }
  if (ensure_application())
    dispatch_personal_activity(Event::ConfirmAnswered, choice.token, choice.answer, epoch);
}

std::uintptr_t force_call(ForceCallable *self, void **argument) {
  const auto module = native_ui_module;
  auto &choice = force_choice;
  switch (self->kind) {
  case 0:
    fill_force_map(argument ? *argument : nullptr);
    break;
  case 1: {
    void *controller = choice.dialog ? native_field<void *>(choice.dialog, 0x1F0) : nullptr;
    void *picker = controller ? native_field<void *>(controller, 0x1D8) : nullptr;
    const auto *handle = picker ? native_field<const std::uint32_t *>(picker, 0x2B8) : nullptr;
    auto **heads = *reinterpret_cast<void ***>(module + 0x34C8630);
    void **node = heads && handle && *handle < *reinterpret_cast<std::uint32_t *>(module + 0x34C8660)
                      ? static_cast<void **>(heads[*handle])
                      : nullptr;
    if (!node || !node[0])
      break; // nothing picked yet
    choice.answer = native_field<std::uint8_t>(node[0], 8) + 1;
    close_force_map();
    break;
  }
  case 2:
    close_force_map();
    break;
  case 4:
    end_force_choice(true);
    break;
  default:
    break;
  }
  return 0;
}

// 0 when it cannot be shown, 1 when queued (the answer comes as Event::ConfirmAnswered), 2 + the answer
// when the map has been shown and closed (inside an event).
int choose_force_on_map(std::int32_t token, bool over_council_menu, const std::uint8_t *forces, std::size_t count,
                         const wchar_t *caption) {
  const auto module = native_ui_module;
  auto &choice = force_choice;
  if (choice.open || !*reinterpret_cast<std::byte **>(module + 0x2E98BC8))
    return 0;
  choice.token = token;
  choice.over_council_menu = over_council_menu;
  choice.forces.assign(forces, forces + count);
  choice.dialog = nullptr;
  choice.answer = 0;
  wcsncpy_s(choice.caption, caption, _TRUNCATE);
  choice.open = true;

  alignas(16) std::array<std::byte, 0xA0> setup{};
  reinterpret_cast<void (*)(void *)>(module + 0x16630)(setup.data());
  native_field<std::uint16_t>(setup.data(), 0) = 1;
  native_field<const wchar_t *>(setup.data(), 8) = choice.caption;
  native_field<std::int32_t>(setup.data(), 0x44) = 0x50A;
  native_field<std::uint64_t>(setup.data(), 0x98) = 1;
  alignas(16) std::array<void *, 8> built{};
  built[7] = new (built.data()) ForceCallable{force_vtable, 0};
  reinterpret_cast<void (*)(void *, void *)>(module + 0x10830)(setup.data() + 0x58, built.data());

  if (over_council_menu)
    show_council_menu(false);
  alignas(16) std::array<void *, 8> ended{};
  void *manager = reinterpret_cast<void *(*)()>(module + 0xF0B0)();
  const auto push = reinterpret_cast<void (*)(void *, const char *, void *, void *)>(module + 0x32E70);
  const auto *name = reinterpret_cast<const char *>(module + 0x20A01A0);
  // With the event runner present (the game's logic thread) the map is waited for the way 0x19B2570 does
  // it: the state ends with the game's own callable {module +0x26A7A18, runner}, which wakes the runner's
  // waiter (runner +0x50). Returning before that lets the caller's screen be drawn over the map.
  if (void *runner = native_field<void *>(manager, 0x48)) {
    ended[0] = reinterpret_cast<void *>(module + 0x26A7A18);
    ended[1] = runner;
    ended[7] = ended.data();
    push(manager, name, setup.data(), ended.data());
    if (auto *waiter = native_field<std::byte *>(runner, 0x50)) {
      const DispatchYield yield;
      reinterpret_cast<std::atomic<std::int32_t> *>(waiter + 0x70)->exchange(1);
      (*reinterpret_cast<void (**)(void *)>(module + 0x1FC2130))(native_field<void *>(waiter, 0x60));
      (*reinterpret_cast<void (**)(void *, std::uint32_t)>(module + 0x1FC21C0))(
          native_field<void *>(native_field<void *>(waiter, 8), 0x20), 0xFFFFFFFF);
    }
    end_force_choice(false);
    return 2 + choice.answer;
  }
  ended[7] = new (ended.data()) ForceCallable{force_vtable, 4};
  push(manager, name, setup.data(), ended.data());
  // The state copied the setup's function; ours is stored in place and owns nothing.
  return 1;
}

// ShowTurningPoint: the game's turning-point (전기) activation sequence with our own text.
// 0x132CD80(TurningPointData *, int) queues "TurningPointVisualSequenceGameState" and waits on the
// event runner. The sequence reads its name and description from the message table (module
// +0x2C64390: entry size at +0xA, header size at +0x10, each entry a 32-bit offset from the end of
// the header) at record ID + 0x52D6 and + 0x5405. We lend it a copy of turning point 6's record and
// point those two entries at our strings while it runs. Offsets are unsigned, so the strings live
// in a page allocated above the table.
// Outside the game's events there is no runner to wait on, so the sequence is queued with 0xCEBB0 the way
// 0x132CD80 does it (setup = record pointer, int) and the entries are put back when it closes.
struct TurningPointLoan {
  std::uint32_t *name_entry = nullptr, *description_entry = nullptr;
  std::uint32_t old_name = 0, old_description = 0;
  // What the entries are pointed at while our sequence is on the screen (lent).
  std::uint32_t name_offset = 0, description_offset = 0;
  bool lent = false;
  // When no page can be had above the table, our description is written over the game's own instead:
  // where, what is written and what was there.
  std::byte *written = nullptr;
  std::vector<std::byte> writing, overwritten;
  int shows = 0;
  // The sequence whose screen was built last is ours (its record is turning_point_record): what is done to
  // a scheme's sequence goes by this, not by shows, which is also up while ours waits behind the game's own
  // and stays up when a sequence goes without telling.
  bool showing = false;
};
TurningPointLoan turning_point_loan;

// The sequence draws its title as four layers (lettering, white lettering, zoom blur, glowing mask). Its
// layout keeps a resource for each under a fixed name, and the game puts the turning point's pictures there
// (sprites record ID + 0x17 * layer of sheet 0x3F) through 0xAADBA0(context, name, picture, rectangle,
// replace), also later once a picture finishes loading. While our sequence shows we answer that call for
// those four names with our own pictures, each drawn to fill its whole texture.
std::vector<std::vector<std::byte>> turning_point_title;
std::vector<void *> turning_point_title_atlases;
ui_detail::Hook turning_point_layout_hook{}, turning_point_resource_hook{}, turning_point_effect_hook{},
    turning_point_effect_update_hook{};

void *load_turning_point_picture(const std::vector<std::byte> &picture) {
  const auto module = native_ui_module;
  struct { std::uintptr_t methods; const void *data; std::uint64_t size, position; } stream{
      module + 0x271FA68, picture.data(), picture.size(), 0};
  return reinterpret_cast<void *(*)(void *, void *, int, int)>(module + 0x78E8D0)(
      *reinterpret_cast<void **>(module + 0x2EA6880), &stream, 0, INT_MAX);
}

std::vector<const pungun_atlas::Item *> title_regions;
void load_turning_point_title() {
  title_regions.clear();
  pungun_atlas::Batch pages;
  for (const auto &picture : turning_point_title) {
    pungun_atlas::Scope source(pages,picture.data(),static_cast<UINT>(picture.size()));
    turning_point_title_atlases.push_back(load_turning_point_picture(picture));
    title_regions.push_back(source.applied);
  }
}

// Pictures for other panes of the sequence, by resource name (SetTurningPointPictures). A replaced set
// stays loaded: a sequence may still show it.
struct TurningPointPicture {
  std::string name;
  std::vector<std::byte> bytes;
  void *atlas;
};
std::vector<TurningPointPicture> turning_point_pictures;

// 전역 연출(12-10): 원작 「연계」 때 화면 아래에서 솟는 창병을, 모드 자산 campaign-soldiers.g1t
// (tools/scheme-title/build_campaign_soldiers.py)로 화면 전체 칸에 끼운다. 비책 그림과 섞이지 않게 따로 두고,
// 창병을 청한 연출(입구 깃발 0x400)이 도는 동안에만 쓴다. 이름은 "soldiers/" 를 떼고 칸 자원 이름으로 본다.
bool turning_point_soldiers_wanted = false;
bool turning_point_soldiers_active = false;
std::vector<TurningPointPicture> turning_point_soldier_pictures;

struct ResourcePicture {
  void *texture;
  std::uint8_t kind[3];
};
struct ResourceRectangle {
  float values[9];
  std::int32_t count;
};

void *turning_point_resource_set(void *context, const char *name, ResourcePicture *picture,
                                 ResourceRectangle *rectangle, bool replace) {
  using Set = void *(*)(void *, const char *, ResourcePicture *, ResourceRectangle *, bool);
  const auto original = reinterpret_cast<Set>(turning_point_resource_hook.original);
  // The short, long and middle title parts name their places _01, _02 and _03; which part is used follows
  // the length of the title text.
  constexpr std::string_view placeholders[] = {"045_txt_name", "045_txt_name_white", "045_txt_name_blur",
                                               "045_txt_name_mask"};
  int layer = -1;
  if (const std::string_view given = turning_point_loan.showing && name ? name : "";
      given.size() > 3 && given[given.size() - 3] == '_' && given[given.size() - 2] == '0' &&
      given.back() >= '1' && given.back() <= '3')
    for (int index = 0; index < 4; ++index)
      if (given.substr(0, given.size() - 3) == placeholders[index])
        layer = index;
  void *atlas = layer >= 0 && static_cast<std::size_t>(layer) < turning_point_title_atlases.size()
                    ? turning_point_title_atlases[static_cast<std::size_t>(layer)]
                    : nullptr;
  if (!atlas && turning_point_loan.showing && turning_point_soldiers_active && name)
    for (const auto &ours : turning_point_soldier_pictures)
      if (ours.name == name)
        atlas = ours.atlas;
  if (!atlas && turning_point_loan.showing && name)
    for (const auto &ours : turning_point_pictures)
      if (ours.name == name)
        atlas = ours.atlas;
  if (!atlas)
    return original(context, name, picture, rectangle, replace);

  ResourcePicture ours{native_field<void *>(atlas, 0x28), {0, 0, 1}};
  // The rectangle's layout is only partly known (the layout registers each name with fractions such as
  // 0.74 and 0.94 at [6] and [8]); with these values the game draws the whole texture on the pane.
  ResourceRectangle whole{{rectangle ? rectangle->values[0] : 0.0f, 0, 0, 1, 0, 0, 1, 1, 1},
                          rectangle ? rectangle->count : 1};
  if (layer>=0 && static_cast<size_t>(layer)<title_regions.size()) {
    if (auto* i=title_regions[layer];i && i->ph) {
      const auto &r=i->regions.front();
      whole.values[2]=whole.values[4]=float(r.v)/i->ph;
      whole.values[6]=whole.values[8]=float(r.v+r.h)/i->ph;
    }
  }
  return original(context, name, &ours, &whole, true);
}

// The momentum orb is effects 0x103..0x10A (the orb itself, its flare and the orbs coming in), made by
// 0x1635AC0(manager, effect, ...); a scheme has no momentum, so none of them is made while we show.
// A sequence asked to linger has the storm (effect 0x101) made again when it closes, and kept until the
// middle map opens: it goes on behind the line said in between. What the sequence passed when it made its
// own is kept for that; the owner is only a tag the effect instance carries (+0x28), so ours is a byte of
// our own. The game ends its own storm with the sequence, so there is a cut between the two.
struct TurningPointHeldStorm {
  bool wanted = false; // by the sequence showing now
  void *manager = nullptr;
  alignas(16) std::array<std::byte, 16> third{}, fourth{};
  int layer = 0;
  void *instance = nullptr;
  int updates = 0;
};
TurningPointHeldStorm turning_point_held;
std::byte turning_point_held_owner{};

void release_turning_point_held();

void *turning_point_effect_make(void *manager, int effect, void *third, void *fourth, void *owner, int layer) {
  // Only the sequence's own (its layout code, 0x131B000..0x1326000): the council's turning-point orbs make
  // the same effects (0x183F890) and must still get theirs while a sequence is up.
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  if (turning_point_loan.showing && effect >= 0x103 && effect <= 0x10A && caller >= 0x131B000 && caller < 0x1326000)
    return nullptr;
  if (turning_point_loan.showing && effect == 0x101 && owner != &turning_point_held_owner) {
    release_turning_point_held();
    turning_point_held.manager = manager;
    std::memcpy(turning_point_held.third.data(), third, 16);
    std::memcpy(turning_point_held.fourth.data(), fourth, 16);
    turning_point_held.layer = layer;
  }
  return reinterpret_cast<void *(*)(void *, int, void *, void *, void *, int)>(turning_point_effect_hook.original)(
      manager, effect, third, fourth, owner, layer);
}

// The purple storm behind the opening (and the sky in the windows) is effect 0x101,
// eff_045_00_TURNING_POINT_BACK_GROUND_00. The effect engine draws it from three grey cloud pictures of
// its own, multiplied by a purple that is part of the effect; neither goes through the picture hook above.
// For a scheme the clouds are lent pictures of ours with the red taken out, so the same purple gives a deep
// blue.
// The effect instance (+0x10 handle, +0x20 body) has a pack like the ones 0x78E8D0 loads at body +0x148
// (+0x20 count, from +0x28 pointers to 0x48-byte texture records): 24 records, six materials of four, the
// first of each the picture and the rest 1x1 fillers. The clouds are 12, 16 and 20 (2048x2048). The emitters
// copy the records as they start. Lend the three records before the first update with a valid pack.
// Never walk the particle heap looking for copies. Already emitted particles keep their original colour.
constexpr std::string_view turning_point_storm_name = "eff_045_00_TURNING_POINT_BACK_GROUND_00";
struct TurningPointStorm {
  struct Lent {
    const std::byte **place;
    const std::byte *original, *given;
  };
  std::array<Lent, 9> lent{};
  bool active = false;
  int updates = 0;
};
TurningPointStorm turning_point_storm;

// VirtualQuery is slow in this process (a third of a millisecond): only for the few fixed steps.
std::size_t readable_bytes(const void *address) {
  MEMORY_BASIC_INFORMATION information{};
  if (reinterpret_cast<std::uintptr_t>(address) < 0x10000 || (reinterpret_cast<std::uintptr_t>(address) & 7) ||
      !VirtualQuery(address, &information, sizeof(information)) || information.State != MEM_COMMIT ||
      (information.Protect & PAGE_READWRITE) == 0 || (information.Protect & PAGE_GUARD))
    return 0;
  return static_cast<std::size_t>(static_cast<const std::byte *>(information.BaseAddress) + information.RegionSize -
                                  static_cast<const std::byte *>(address));
}

// Copies memory that may not be there; false when it is not.
bool guarded_copy(void *to, const void *from, std::size_t size) {
  __try {
    std::memcpy(to, from, size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

void return_turning_point_storm() {
  if (!turning_point_storm.active) {
    turning_point_storm.updates = 0;
    return;
  }
  // Only restore fields that still hold our texture.
  for (const auto &lent : turning_point_storm.lent)
    if (const std::byte *now = nullptr; guarded_copy(&now, lent.place, sizeof(now)) && now == lent.given)
      guarded_copy(lent.place, &lent.original, sizeof(lent.original));
  turning_point_storm = {};
}

bool turning_point_held_alive() {
  auto *instance = turning_point_held.instance;
  return instance && native_field<std::int32_t>(instance, 0x1C) == 0x101 &&
         native_field<void *>(instance, 0x28) == &turning_point_held_owner &&
         (native_field<std::uint32_t>(instance, 0x70) & 1);
}

void release_turning_point_held() {
  if (!turning_point_held.instance)
    return;
  return_turning_point_storm();
  // 0x1635D30(manager, instance, 0) ends an instance at once.
  if (turning_point_held_alive())
    reinterpret_cast<void (*)(void *, void *, int)>(native_ui_module + 0x1635D30)(turning_point_held.manager,
                                                                                turning_point_held.instance, 0);
  turning_point_held.instance = nullptr;
}

void hold_turning_point_storm() {
  auto &held = turning_point_held;
  if (!std::exchange(held.wanted, false) || !held.manager || held.instance)
    return;
  held.updates = 0;
  held.instance = reinterpret_cast<void *(*)(void *, int, void *, void *, void *, int)>(
      turning_point_effect_hook.original)(held.manager, 0x101, held.third.data(), held.fourth.data(),
                                         &turning_point_held_owner, held.layer);
}

void lend_storm_clouds(void *instance) {
  auto &storm = turning_point_storm;
  if (storm.active || storm.updates >= 100)
    return;
  const int n = ++storm.updates;
  if (n > 2 && n != 5 && n != 12 && n != 25 && n != 50 && n != 100)
    return;
  // Our three clouds are named after the effect, with .a, .b and .c; which goes on which picture was
  // settled by eye, against the game's own sequence.
  constexpr int pictures[3] = {12, 16, 20};
  constexpr int order[3] = {0, 2, 1};
  void *clouds[3]{};
  for (const auto &picture : turning_point_pictures)
    if (picture.name.size() == turning_point_storm_name.size() + 2 &&
        std::string_view(picture.name).substr(0, turning_point_storm_name.size()) == turning_point_storm_name &&
        picture.name.back() >= 'a' && picture.name.back() <= 'c')
      clouds[picture.name.back() - 'a'] = picture.atlas;
  auto *handle = native_field<std::byte *>(instance, 0x10);
  if (!clouds[0] || !clouds[1] || !clouds[2] || readable_bytes(handle) < 0x28)
    return;
  auto *body = native_field<std::byte *>(handle, 0x20);
  if (readable_bytes(body) < 0x150)
    return;
  auto *pack = native_field<std::byte *>(body, 0x148);
  if (readable_bytes(pack) < 0x28 + 24 * 8 ||
      native_field<std::uintptr_t>(pack, 0) != native_field<std::uintptr_t>(clouds[0], 0) ||
      native_field<std::int32_t>(pack, 0x20) != 24)
    return;
  // Validate all three materials before lending any field.
  for (int layer = 0; layer < 3; ++layer) {
    auto *record = reinterpret_cast<std::byte **>(pack + 0x28)[pictures[layer]];
    auto *source = native_field<std::byte *>(clouds[order[layer]], 0x28);
    if (!source || readable_bytes(record) < 0x48 || native_field<std::uint32_t>(record, 0x30) != 0x08000800)
      return;
    for (int i = 0; i < 3; ++i) {
      auto **field = reinterpret_cast<const std::byte **>(record + i * 8);
      storm.lent[layer * 3 + i] = {field, *field, native_field<const std::byte *>(source, i * 8)};
    }
  }
  for (const auto &lent : storm.lent)
    if (lent.given)
      *lent.place = lent.given;
  storm.active = true;
}

void turning_point_effect_update(void *instance, void *time) {
  if (turning_point_loan.showing && instance != turning_point_held.instance &&
      native_field<std::int32_t>(instance, 0x1C) == 0x101)
    lend_storm_clouds(instance);
  reinterpret_cast<void (*)(void *, void *)>(turning_point_effect_update_hook.original)(instance, time);
  const bool held = instance == turning_point_held.instance;
  if (held) {
    // The middle map is the state named at module +0x20A01A0; a state's name is at +0x71. Three minutes
    // is for a sequence that no map follows.
    void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
    const int count = native_field<std::int32_t>(manager, 0x10);
    void *top = count > 0 ? native_field<void **>(manager, 0x20)[count - 1] : nullptr;
    if (++turning_point_held.updates > 60 * 180 ||
        (top && !std::strcmp(reinterpret_cast<const char *>(top) + 0x71,
                             reinterpret_cast<const char *>(native_ui_module + 0x20A01A0)))) {
      release_turning_point_held();
      return;
    }
  }
}

// Diagnostics: which pane is which. A pane keeps a pointer to its name somewhere in its first bytes; this
// only reads memory (guarded, so a wrong guess cannot crash) and logs every name-like string it finds.
bool pane_name_at(const void *pane, std::size_t offset, char *name, std::size_t capacity) {
  __try {
    const char *text = *reinterpret_cast<const char *const *>(static_cast<const std::byte *>(pane) + offset);
    if (reinterpret_cast<std::uintptr_t>(text) < 0x10000 || (reinterpret_cast<std::uintptr_t>(text) >> 47))
      return false;
    std::size_t length = 0;
    for (; length + 1 < capacity; ++length) {
      const char letter = text[length];
      if (!letter)
        break;
      if (letter < 0x20 || letter > 0x7E)
        return false;
      name[length] = letter;
    }
    name[length] = 0;
    return length >= 4 && text[length] == 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

alignas(8) std::array<std::byte, 0x40> turning_point_record{};

// The entries are ours only from when our sequence builds its screen until it closes or the game's own
// builds one: not while ours waits its turn, and not for good when a sequence goes without telling.
void lend_turning_point_text() {
  auto &loan = turning_point_loan;
  if (loan.lent || !loan.name_entry)
    return;
  loan.lent = true;
  loan.old_name = *loan.name_entry;
  loan.old_description = *loan.description_entry;
  *loan.name_entry = loan.name_offset;
  *loan.description_entry = loan.description_offset;
  if (loan.written) {
    loan.overwritten.assign(loan.written, loan.written + loan.writing.size());
    std::memcpy(loan.written, loan.writing.data(), loan.writing.size());
  }
}

void return_turning_point_entries() {
  auto &loan = turning_point_loan;
  if (!std::exchange(loan.lent, false))
    return;
  *loan.name_entry = loan.old_name;
  *loan.description_entry = loan.old_description;
  if (loan.written)
    std::memcpy(loan.written, loan.overwritten.data(), loan.overwritten.size());
}

// The state builds its screen with the record it was queued with as the third argument (0x132C54D).
std::uint64_t turning_point_layout_build(void *layout, void *second, void *third, void *fourth) {
  using Build = std::uint64_t (*)(void *, void *, void *, void *);
  turning_point_loan.showing = third == turning_point_record.data();
  if (turning_point_loan.showing)
    lend_turning_point_text();
  else
    return_turning_point_entries();
  if (turning_point_loan.showing)
    turning_point_soldiers_active = std::exchange(turning_point_soldiers_wanted, false);
  const auto result = reinterpret_cast<Build>(turning_point_layout_hook.original)(layout, second, third, fourth);
  if (!turning_point_loan.showing)
    return result;
  // The momentum gauge (layout +0x1D8: the frame, the bar and the orb's place) has no part in a scheme.
  if (auto *gauge = native_field<void *>(layout, 0x1D8)) {
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(gauge, 0)[0x108 / 8])(gauge, false);
    auto **panes = native_field<void **>(gauge, 0x148);
    const int count = native_field<std::int32_t>(gauge, 0x150);
    for (int index = 0; panes && index < count && index < 64; ++index)
      if (panes[index]) {
        // The opening animation shows these panes again, so they are also moved off the screen.
        reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(panes[index], false);
        reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(panes[index], 9000.0f,
                                                                                    9000.0f);
      }
  }
  // The gauge's gold frame, the orb and the storm inside it are panes of the screen itself, found by the
  // names the panes carry at +0xB0.
  constexpr std::string_view unwanted[] = {
      "Null_tenki_gauge_l",       "045_prt_tenki_gauge",   "Null_045_00_02_00_pk_offset_gauge_l",
      "045_prt_highlight_rotation", "Null_045_00_02_10_pk", "045_prt_tenki_strom_color",
      "045_tenki_strom1",         "045_tenki_strom_alpha", "000_prt_ball_0_pk",
      "000_prt_momentum_ball_view",
      // 구슬 효과를 그려 넣는 화면 밖 그림 칸. 구슬을 막으면 빈 그림이 가운데 검은 원으로 남았다(12-11).
      "eff_ofsrender_view"};
  auto **panes = native_field<void **>(layout, 0x148);
  const int count = native_field<std::int32_t>(layout, 0x150);
  int hidden = 0;
  for (int index = 0; panes && index < count && index < 160; ++index) {
    char name[64];
    if (!panes[index] || !pane_name_at(panes[index], 0xB0, name, sizeof(name)))
      continue;
    for (const auto prefix : unwanted)
      if (std::string_view(name).starts_with(prefix)) {
        reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(panes[index], false);
        reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(panes[index], 9000.0f,
                                                                                    9000.0f);
        ++hidden;
        break;
      }
  }
  return result;
}

void return_turning_point_text() {
  auto &loan = turning_point_loan;
  return_turning_point_entries();
  if (loan.shows == 0 || --loan.shows != 0)
    return;
  loan.showing = false;
  turning_point_soldiers_active = false;
  return_turning_point_storm();
  hold_turning_point_storm();
}

// The state calls this when it leaves (its vf 3, 0x132CAA0). The caller hears of it as
// Event::ConfirmAnswered with its token: what it shows next must wait for this, see the state's update below.
struct TurningPointCallable {
  const void *const *vtable;
  bool open;
  std::int32_t token;
  bool over_council_menu;
};
void *turning_point_copy(const TurningPointCallable *self, void *where) {
  return new (where) TurningPointCallable(*self);
}
// 도시 화면에서 띄운 연출(인공지능 전역 등) 위에 시설 아이콘이 남았다(12-12). 연출이 닫힐 때까지 도시 화면을 감춘다.
std::unique_ptr<CityScreenHidden> turning_point_city_screen;

void turning_point_call(TurningPointCallable *self, void *) {
  if (!std::exchange(self->open, false))
    return;
  turning_point_city_screen.reset();
  return_turning_point_text();
  hide_council_proceed_for_sequence(false);
  if (self->over_council_menu)
    show_council_menu(true);
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }
  if (ensure_application())
    dispatch_personal_activity(Event::ConfirmAnswered, self->token, 1, epoch);
}

// The sequence state ends itself by asking the manager to take the top state away (0xF150, when its step
// at +0x480 goes from 5 to 6). Inside an event it is the top state. Queued from a menu it need not be: a
// screen opened over it meanwhile is taken away instead, and the sequence stays for good, at step 6 with
// nothing to draw, a black screen once it is on top again. So one seen at step 6 and on top is asked away
// again, a little later and then once in a while (each request takes one state).
ui_detail::Hook turning_point_state_hook{};
void turning_point_state_update(void *state) {
  const bool ended = native_field<std::int32_t>(state, 0x480) == 6;
  reinterpret_cast<void (*)(void *)>(turning_point_state_hook.original)(state);
  static void *asked = nullptr;
  static int wait = 0;
  if (!ended) {
    if (asked == state)
      asked = nullptr;
    return;
  }
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  const int count = native_field<std::int32_t>(manager, 0x10);
  if (count < 1 || native_field<void **>(manager, 0x20)[count - 1] != state)
    return;
  // Not at once: the state's own request is still on its way in the frame it reaches step 6.
  if (asked != state) {
    asked = state;
    wait = 20;
    return;
  }
  if (--wait > 0)
    return;
  wait = 60;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF150)(manager);
}
void turning_point_delete(TurningPointCallable *, bool) {}
void *turning_point_get(TurningPointCallable *self) { return &self->open; }
const void *const turning_point_vtable[] = {
    reinterpret_cast<const void *>(&turning_point_copy), reinterpret_cast<const void *>(&turning_point_copy),
    reinterpret_cast<const void *>(&turning_point_call), reinterpret_cast<const void *>(&confirm_target_type),
    reinterpret_cast<const void *>(&turning_point_delete), reinterpret_cast<const void *>(&turning_point_get)};

// 1 when the sequence has been shown and closed (inside an event), 2 when it is queued: its closing is
// then told with Event::ConfirmAnswered and the token. 0 when it cannot be shown.
int show_turning_point(const wchar_t *name, std::size_t name_chars, const wchar_t *description,
                       std::size_t description_chars, std::int32_t token, bool over_council_menu) {
  const auto module = native_ui_module;
  auto *table = text_table_header();
  void *manager = reinterpret_cast<void *(*)()>(module + 0xF0B0)();
  if (!table || native_field<std::uint8_t>(table, 0xC) != 1 || native_field<std::uint8_t>(table, 0x14) != 0 ||
      native_field<std::uint16_t>(table, 0xA) != sizeof(std::uint32_t))
    return false;
  auto *strings = table + native_field<std::uint32_t>(table, 0x10);

  constexpr std::uint16_t borrowed = 6;
  auto &loan = turning_point_loan;
  auto *name_entry = &native_field<std::uint32_t>(strings, (borrowed + 0x52D6) * sizeof(std::uint32_t));
  auto *description_entry = &native_field<std::uint32_t>(strings, (borrowed + 0x5405) * sizeof(std::uint32_t));

  constexpr std::size_t page_bytes = 0x1000;
  if ((name_chars + description_chars + 2) * sizeof(wchar_t) > page_bytes)
    return false;
  static std::byte *page = nullptr;
  const auto reachable = [&](std::uintptr_t address) {
    return address > reinterpret_cast<std::uintptr_t>(strings) &&
           address - reinterpret_cast<std::uintptr_t>(strings) + page_bytes <= 0xFFFFFFFFull;
  };
  if (page && !reachable(reinterpret_cast<std::uintptr_t>(page))) {
    VirtualFree(page, 0, MEM_RELEASE);
    page = nullptr;
  }
  for (auto cursor = reinterpret_cast<std::uintptr_t>(strings); !page;) {
    MEMORY_BASIC_INFORMATION region{};
    if (!VirtualQuery(reinterpret_cast<void *>(cursor), &region, sizeof(region)))
      break;
    const auto begin = (reinterpret_cast<std::uintptr_t>(region.BaseAddress) + 0xFFFF) & ~std::uintptr_t{0xFFFF};
    const auto end = reinterpret_cast<std::uintptr_t>(region.BaseAddress) + region.RegionSize;
    // The region holding the table starts below it; only give up once we are past the 32-bit reach.
    if (begin > reinterpret_cast<std::uintptr_t>(strings) && !reachable(begin))
      break;
    if (region.State == MEM_FREE && begin + page_bytes <= end && reachable(begin))
      page = static_cast<std::byte *>(
          VirtualAlloc(reinterpret_cast<void *>(begin), page_bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    cursor = end;
  }

  std::uint32_t name_offset = 0, description_offset = 0;
  if (page) {
    auto *name_copy = reinterpret_cast<wchar_t *>(page);
    auto *description_copy = name_copy + name_chars + 1;
    std::memcpy(name_copy, name, (name_chars + 1) * sizeof(wchar_t));
    std::memcpy(description_copy, description, (description_chars + 1) * sizeof(wchar_t));
    name_offset = static_cast<std::uint32_t>(reinterpret_cast<std::byte *>(name_copy) - strings);
    description_offset = static_cast<std::uint32_t>(reinterpret_cast<std::byte *>(description_copy) - strings);
    loan.written = nullptr;
  } else {
    // Only the description is drawn as text (the name is a picture), so it alone is written over the game's.
    if (loan.shows)
      return false;
    auto *target = strings + *description_entry;
    const std::size_t bytes = (description_chars + 1) * sizeof(wchar_t);
    MEMORY_BASIC_INFORMATION region{};
    if (!VirtualQuery(target, &region, sizeof(region)) || region.Protect != PAGE_READWRITE ||
        reinterpret_cast<std::uintptr_t>(target) + bytes >
            reinterpret_cast<std::uintptr_t>(region.BaseAddress) + region.RegionSize) {
      log_background(L"연출 글자 자리 없음: 쪽 할당 실패, 원본 글자 영역 보호=" + std::to_wstring(region.Protect));
      return false;
    }
    loan.written = target;
    loan.writing.assign(reinterpret_cast<const std::byte *>(description),
                        reinterpret_cast<const std::byte *>(description) + bytes);
    name_offset = *name_entry;
    description_offset = *description_entry;
  }

  auto &record = turning_point_record;
  native_field<std::uintptr_t>(record.data(), 0) = module + 0x2687A48;
  for (std::size_t offset : {0x8, 0xA, 0xC, 0x10})
    native_field<std::uint16_t>(record.data(), offset) = borrowed;
  native_field<std::uint16_t>(record.data(), 0x12) = 0xC;
  native_field<std::uint32_t>(record.data(), 0x34) = 0x51E;

  ++loan.shows;
  loan.name_entry = name_entry;
  loan.description_entry = description_entry;
  loan.name_offset = name_offset;
  loan.description_offset = description_offset;

  if (native_field<void *>(manager, 0x48)) {
    if (over_council_menu)
      show_council_menu(false);
    hide_council_proceed_for_sequence(true); // 진행 단추가 연출 위에 남지 않게
    {
      CityScreenHidden city_screen;
      if (!over_council_menu)
        city_screen.hide();
      const DispatchYield yield;
      // The small notices (fame gained, bandits sighted...) scroll on their own while the game goes on, so
      // a sequence started now would play over them or ahead of them. 0x1D11760 is the game's own wait: when
      // notices are still to be shown it opens CCmnWaitLogDialog and returns once the last one has gone.
      // 출진 확정 중에는 설전 뒤의 알림이 평정 지도에서 진행되지 않아
      // 알림 종료 대기(0x1D11844)와 출진이 서로 기다린다. 비책 연출은 그대로 실행한다.
      if (script_callback_event != Event::MarchConfirmed)
        reinterpret_cast<void (*)(void *, void *)>(module + 0x1D11760)(nullptr, nullptr);
      else
        log_trait(L"출진 확정 중 알림 대기 생략 · 비책 연출 시작");
      reinterpret_cast<void (*)(void *, std::int32_t)>(module + 0x132CD80)(record.data(), 0);
      if (script_callback_event == Event::MarchConfirmed)
        log_trait(L"출진 확정 중 비책 연출 복귀");
    }
    hide_council_proceed_for_sequence(false);
    if (over_council_menu)
      show_council_menu(true);
    return_turning_point_text();
    return 1;
  }

  // The state keeps this address (+0x478) and reads it when it builds its screen, in a later frame: it
  // cannot be on the stack.
  struct Setup {
    void *record;
    std::int32_t value;
  };
  static Setup setup;
  setup = {record.data(), 0};
  alignas(16) std::array<void *, 8> function{};
  if (over_council_menu)
    show_council_menu(false);
  else {
    turning_point_city_screen = std::make_unique<CityScreenHidden>();
    turning_point_city_screen->hide();
  }
  hide_council_proceed_for_sequence(true); // 진행 단추가 연출 위에 남지 않게
  function[7] = new (function.data()) TurningPointCallable{turning_point_vtable, true, token, over_council_menu};
  reinterpret_cast<void (*)(void *, const char *, void *, void *)>(module + 0xCEBB0)(
      manager, reinterpret_cast<const char *>(module + 0x259DD58), &setup, function.data());
  return 2;
}

struct PendingActivation {
  std::uint16_t officer, personality;
  std::wstring speech;
};
std::mutex pending_activations_mutex;
std::vector<PendingActivation> pending_activations;

// ShowPersonality: the trait activation a battle shows (portrait, the trait's voice at
// record +30, the line), for effects outside battle. target = officer | personality << 16,
// data = the UTF-16 line with its terminator. Only while a month change is dispatched:
// that runs in the game's own state step, after the month advanced, where the
// presentation loop 0xAF530 waits on is running. The caller markers the officer holds it.
std::optional<std::int64_t> invoke_presentation_service(Operation operation, std::uint64_t target, void *data,
                                                        std::uint32_t bytes) {
  if (operation == Operation::RequestPlayerReady) {
    if (target > 1 || data || bytes)
      return static_cast<int>(Status::InvalidApi);
    (target ? screen_ready_requested : player_ready_requested).store(true, std::memory_order_release);
    return 0;
  }
  if (operation == Operation::PlayMovie)
    return target ? static_cast<int>(Status::InvalidApi) : mod_movie::play(data, bytes);
  if (operation == Operation::HoldCityEvents) {
    if (target > 1 || (data ? (!target || bytes != sizeof(int) || *static_cast<int *>(data) <= 0) : bytes != 0))
      return static_cast<int>(Status::InvalidApi);
    city_hold_until = data ? std::chrono::steady_clock::now() + std::chrono::milliseconds(*static_cast<int *>(data))
                           : std::chrono::steady_clock::time_point{};
    if (target)
      push_city_hold();
    else
      city_hold_wanted.store(false, std::memory_order_release);
    return 1;
  }
  if (operation == Operation::SetForceUnitCapacity) {
    const auto force = target & 0xFF, percent = target >> 8;
    if (percent > 100 || data || bytes)
      return static_cast<int>(Status::InvalidApi);
    for (std::size_t index = force == 255 ? 0 : force; index <= (force == 255 ? 254 : force); ++index)
      force_unit_capacity[index].store(static_cast<std::uint8_t>(percent), std::memory_order_relaxed);
    return 1;
  }
  if (operation == Operation::LimitMarchRelief) {
    const auto sides = static_cast<int>(target >> 24);
    if (!(target & 0xFFFF) || !sides || sides > 3 || data || bytes || script_callback_event != Event::MarchStarting)
      return static_cast<int>(Status::InvalidApi);
    march_relief = {static_cast<int>(target & 0xFFFF), static_cast<int>(target >> 16 & 0xFF), sides};
    return 1;
  }
  if (operation == Operation::ShowCityMap) {
    // target = 1 when the caller was opened from the council's command menu, which is then hidden meanwhile.
    if (target > 1 || !data || !bytes || bytes > static_cast<std::uint32_t>(native_max_city_id()))
      return static_cast<int>(Status::InvalidApi);
    return show_city_map(static_cast<const std::uint8_t *>(data), bytes, target == 1) ? 1 : 0;
  }
  if (operation == Operation::SetHeaderCaption) {
    if (target > 1 || (bytes && !data))
      return static_cast<int>(Status::InvalidApi);
    return set_header_caption(static_cast<const std::byte *>(data), bytes, target == 1) ? 1 : 0;
  }
  if (operation == Operation::ChooseForceOnMap) {
    const std::size_t count = (target >> 8) & 0xFF;
    if ((target & 0xFFFF00FE) || !data || !count || bytes <= count + sizeof(wchar_t) ||
        (bytes - count) % sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);
    std::wstring caption((bytes - count) / sizeof(wchar_t), L'\0');
    std::memcpy(caption.data(), static_cast<const std::byte *>(data) + count, bytes - count);
    if (caption.back() != L'\0')
      return static_cast<int>(Status::InvalidApi);
    return choose_force_on_map(static_cast<std::int32_t>(target >> 32), target & 1,
                               static_cast<const std::uint8_t *>(data), count, caption.c_str());
  }
  if (operation == Operation::ShowConfirm) {
    // target 아래 32비트는 알림 번호, 33번째 비트는 단추 없는 알림(내레이션)이다.
    if ((target >> 33) != 0 || !data || bytes < 2 * sizeof(wchar_t) || bytes > 800 || bytes % sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);
    const auto *text = static_cast<const wchar_t *>(data);
    if (wcsnlen_s(text, bytes / sizeof(wchar_t)) + 1 != bytes / sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);
    return show_confirm(static_cast<std::int32_t>(target), text, (target >> 32) != 0) ? 1 : 0;
  }
  if (operation == Operation::AskConfirm) {
    if (target || !data || bytes < 2 * sizeof(wchar_t) || bytes > 800 || bytes % sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);
    const auto *text = static_cast<const wchar_t *>(data);
    if (wcsnlen_s(text, bytes / sizeof(wchar_t)) + 1 != bytes / sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);
    if (!native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)(), 0x48))
      return 0;
    // 0x16710 is what the game itself asks with before a battle (0x18F7A10): text, the messages of the two
    // answers (1232 yes, 1196 no), and it returns whether yes was chosen.
    const DispatchYield yield;
    const auto ask = reinterpret_cast<std::uint64_t (*)(const wchar_t *, std::int32_t, std::int32_t, std::uint8_t,
                                                       std::int32_t, char)>(native_ui_module + 0x16710);
    return static_cast<int>(ask(text, 1232, 1196, 0, 0x7FFFFFFF, 0)) ? 2 : 1;
  }
  if (operation == Operation::SetTurningPointPictures) {
    const auto *cursor = static_cast<const std::byte *>(data);
    std::vector<TurningPointPicture> pictures;
    std::size_t offset = 0;
    const auto number = [&](std::uint32_t &value) {
      if (bytes - offset < sizeof(value))
        return false;
      std::memcpy(&value, cursor + offset, sizeof(value));
      offset += sizeof(value);
      return true;
    };
    for (std::size_t index = 0; index < target; ++index) {
      std::uint32_t length, size;
      if (!data || !number(length) || !length || length > 63 || length > bytes - offset)
        return static_cast<int>(Status::InvalidApi);
      std::string name(reinterpret_cast<const char *>(cursor + offset), length);
      offset += length;
      if (!number(size) || size < 56 || size > 8 * 1024 * 1024 || size > bytes - offset ||
          std::memcmp(cursor + offset, "GT1G0600", 8))
        return static_cast<int>(Status::InvalidApi);
      pictures.push_back({std::move(name), {cursor + offset, cursor + offset + size}, nullptr});
      offset += size;
    }
    if (offset != bytes)
      return static_cast<int>(Status::InvalidApi);
    constexpr std::string_view soldier_prefix = "soldiers/";
    std::vector<TurningPointPicture> effects, soldiers;
    for (auto &picture : pictures) {
      picture.atlas = load_turning_point_picture(picture.bytes);
      if (picture.name.starts_with(soldier_prefix)) {
        picture.name.erase(0, soldier_prefix.size());
        soldiers.push_back(std::move(picture));
      } else {
        effects.push_back(std::move(picture));
      }
    }
    if (!effects.empty())
      turning_point_pictures = std::move(effects);
    if (!soldiers.empty())
      turning_point_soldier_pictures = std::move(soldiers);
    return 1;
  }
  if (operation == Operation::ShowTurningPoint) {
    // target = title picture count (0..4), + 0x100 to have the storm linger until the map that follows;
    // data = that many 32-bit sizes, the G1T pictures, then the UTF-16 name, 0, description, 0.
    const auto *cursor = static_cast<const std::byte *>(data);
    // + 0x200 when the caller was opened from the council's command menu, which is then hidden meanwhile;
    // the high half is the caller's token for Event::ConfirmAnswered, raised when a queued sequence closes.
    const bool lingers = target & 0x100;
    const bool over_council_menu = target & 0x200;
    const bool soldiers = target & 0x400; // + 0x400: 연계의 창 병사 효과를 함께 띄운다(전역)
    const auto token = static_cast<std::int32_t>(target >> 32);
    target &= 0xFF;
    if (target > 4 || !data || bytes < target * sizeof(std::uint32_t))
      return static_cast<int>(Status::InvalidApi);
    std::vector<std::vector<std::byte>> title;
    std::size_t offset = target * sizeof(std::uint32_t);
    for (std::size_t index = 0; index < target; ++index) {
      std::uint32_t size;
      std::memcpy(&size, cursor + index * sizeof(size), sizeof(size));
      if (size < 56 || size > 8 * 1024 * 1024 || size > bytes - offset || std::memcmp(cursor + offset, "GT1G0600", 8))
        return static_cast<int>(Status::InvalidApi);
      title.emplace_back(cursor + offset, cursor + offset + size);
      offset += size;
    }
    const std::size_t chars = (bytes - offset) / sizeof(wchar_t);
    if ((bytes - offset) % sizeof(wchar_t) || chars < 4 || chars > 600)
      return static_cast<int>(Status::InvalidApi);
    std::wstring text(chars, L'\0');
    std::memcpy(text.data(), cursor + offset, chars * sizeof(wchar_t));
    if (text.back() != L'\0')
      return static_cast<int>(Status::InvalidApi);
    const std::size_t name_chars = wcsnlen_s(text.data(), chars);
    if (!name_chars || name_chars + 1 >= chars)
      return static_cast<int>(Status::InvalidApi);
    const auto *description = text.data() + name_chars + 1;
    const std::size_t description_chars = wcsnlen_s(description, chars - name_chars - 1);
    if (name_chars + description_chars + 2 != chars)
      return static_cast<int>(Status::InvalidApi);
    if (title != turning_point_title) {
      turning_point_title = std::move(title);
      turning_point_title_atlases.clear(); // the old pictures stay loaded: a sequence may still show them
      load_turning_point_title();
    }
    turning_point_held.wanted = lingers;
    turning_point_soldiers_wanted = soldiers;
    return show_turning_point(text.data(), name_chars, description, description_chars, token, over_council_menu);
  }
  if (operation != Operation::ShowPersonality)
    return std::nullopt;
  const auto officer = static_cast<std::uint16_t>(target & 0xFFFF);
  const auto personality = static_cast<std::uint16_t>((target >> 16) & 0xFFFF);
  if (script_callback_event != Event::MonthChanged || (target >> 32) != 0 || officer < 1 || officer > 5200 ||
      personality < 1 || personality > 254 || !data || bytes < 2 * sizeof(wchar_t) || bytes > 1024 ||
      bytes % sizeof(wchar_t))
    return static_cast<int>(Status::InvalidApi);
  const auto *speech = static_cast<const wchar_t *>(data);
  if (wcsnlen_s(speech, bytes / sizeof(wchar_t)) + 1 != bytes / sizeof(wchar_t))
    return static_cast<int>(Status::InvalidApi);
  if (!can_present_personality(personality))
    return 0;
  // Played when the month's settlement starts, after the month change's own presentation,
  // rather than in the middle of the fade that ends the month.
  std::lock_guard lock(pending_activations_mutex);
  pending_activations.push_back({officer, personality, std::wstring(speech)});
  return 0;
}

// The month's processing (0x1C7AEB0) runs the settlement after the month advanced and
// its presentation finished; activations asked for in the month change play here first.
// It returns 0 when done; the caller polls it until then.
std::uint64_t settlement_step(void *state) {
  std::vector<PendingActivation> activations;
  {
    std::lock_guard lock(pending_activations_mutex);
    activations.swap(pending_activations);
  }
  using ShowPersonality = void (*)(std::uint16_t, std::uint16_t, const wchar_t *, std::uint16_t, std::uintptr_t,
                                   std::uintptr_t, std::uintptr_t, bool);
  for (const auto &activation : activations)
    reinterpret_cast<ShowPersonality>(native_ui_module + 0xAF530)(activation.personality, activation.officer,
                                                                  activation.speech.c_str(), 0, 0, 0, 0, false);
  const bool outer = std::exchange(income_settling, true);
  const auto more = reinterpret_cast<std::uint64_t (*)(void *)>(settlement_hook.original)(state);
  income_settling = outer;
  return more;
}
