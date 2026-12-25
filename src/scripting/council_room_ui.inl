// Included by native_ui.cpp. Only the scripted instance receives these vtables;
// the quarterly council keeps its original state machine and command handlers.
extern std::uint32_t world_save_generation; // save_services.inl

struct CouncilRoomView {
  std::byte *world = nullptr;
  void *protagonist = nullptr;
  std::uint32_t generation = 0;
  void *state = nullptr, *machine = nullptr;
  void *in_game = nullptr;
  std::uintptr_t *state_table = nullptr, *machine_table = nullptr;
  std::array<std::uintptr_t, 21> state_methods{};
  std::array<std::uintptr_t, 6> machine_methods{}, command_methods{};
  std::array<std::byte, 16> previous_context{};
  std::uint32_t previous_flags = 0;
  std::uint64_t epoch = 0;
  void *previous_stage = nullptr;
  int previous_scene = 0;
  int previous_game_mode = 0;
  int previous_menu_mode = 0;
  std::uint32_t previous_bar_flags = 0;
  std::uint32_t previous_advance_flags = 0;
  bool load_pending = false;
  void *picture_packs = nullptr;
  using RoomLighting = void (*)(bool);
  RoomLighting set_room_lighting = nullptr;
  bool stage_entered = false;
  bool faded_in = false;
  void *city_guide = nullptr; // 화면 밖으로 치운 도시 조작 안내와 원래 자리
  int city_guide_x = 0, city_guide_y = 0;
  std::array<void *, 4> city_info{}; // 감춘 도시 정보 부품과 그 표시 값(council_city_info_parts)
  std::array<std::uint32_t, 4> city_info_flags{};

  struct FacilityControls {
    std::array<void *, 2> parts{};
    std::array<std::uint32_t, 2> flags{};
  };

  std::array<FacilityControls, 10> facilities{};
  bool city_menu_reappeared = false;
  void *facility_screen = nullptr; // 시설(자택 등) 안에서 열었을 때의 도시 화면 하위 상태
  int facility_index = -1; // 도시를 다시 불러온 뒤에는 새 배치에서 판을 찾는다.
  bool closing = false;
  HWND window = nullptr;
  bool exit_game = false;
  // 야간 평정: 방이 불러와지면 원본 명령 메뉴(상태 3 의 원본 들어옴·갱신·나감)를 돌린다.
  bool command_menu = false, menu_entered = false, menu_exited = false;
  bool entry_saved = false;    // 들어올 때의 자동 저장을 했다
  bool sortie_allowed = false; // 전역 중인 도시: 출진·모의 출진을 막지 않는다(외교는 그대로 막음)
  std::uint64_t right_button_tick = 0;
  void *command_state = nullptr;
  std::uintptr_t original_enter = 0, original_update = 0, original_exit = 0;
};

std::shared_ptr<CouncilRoomView> council_room;
HWND city_return_exit_window = nullptr;

bool allow_night_council_sortie(); // council_plot_menu.inl
bool council_exit_requested() { return council_room && council_room->exit_game; }

void close_council_dialog_for_exit() {
  if (!native_ui_session.frames.empty() && !native_ui_session.text_input_open) {
    auto &frame = native_ui_session.frame();
    if (frame.dialog && !frame.close_requested) {
      frame.close_requested = true;
      auto *methods = native_field<std::uintptr_t *>(frame.dialog, 0);
      reinterpret_cast<void (*)(void *, int)>(methods[0x2C8 / 8])(frame.dialog, 0x7FFFFFFE);
    }
  }
}

// Track night council return separately from the optional exchange command.
std::uint64_t last_night_council_epoch = 0;

LRESULT CALLBACK council_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam,
                                     UINT_PTR id, DWORD_PTR) {
  if (message == WM_NCDESTROY) {
    RemoveWindowSubclass(window, council_window_proc, id);
    if (council_room)
      council_room->window = nullptr;
    if (city_return_exit_window == window)
      city_return_exit_window = nullptr;
  } else if (message == WM_CLOSE || (message == WM_SYSCOMMAND && (wparam & 0xFFF0) == SC_CLOSE)) {
    if (council_room) {
      council_room->exit_game = true;
      council_room->closing = true;
      close_council_dialog_for_exit();

      return 0;
    }

    if (city_return_exit_window == window)
      return 0;
  }

  return DefSubclassProc(window, message, wparam, lparam);
}


// The engine's menu-mode setter takes a third, nullable context argument.
// Engine callers pass null for plain mode changes; omitting it passes garbage.
void set_global_menu_mode(void *global_ui, int mode) {
  reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0x1D0A950)(global_ui, mode, nullptr);
}

bool council_room_active() { return council_room != nullptr; }

// 1BDC010 discards SystemMenu requests (+4C) at 1BDC119 when the top state
// isn't recognised. The game's ConferenceGameState case requires a stacked
// UserStrategyPhaseGameState. We open the room above UserPersonalPhaseGameState.
// Extend only the final fallback comparison, after the native queue and UI checks.
int council_system_menu_match(const char *top, const char *expected) {
  const int result = std::strcmp(top, expected);
  const auto *view = council_room.get();
  if (!result || !view || !view->state || top != static_cast<const char *>(view->state) + 0x71 ||
      !view->command_menu || !view->stage_entered || !view->faded_in || !view->menu_entered ||
      view->menu_exited || view->closing || !native_ui_session.frames.empty() || native_ui_session.text_input_open)
    return result;

  // Leave dispatch, temporary command-bar hiding, and return focus to InGameState.
  auto *ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
  const auto request = ui ? native_field<std::uint32_t>(ui, 0x4C) & 0x1BFu : 0u;
  if (!request)
    return result;

  log_trait(std::format(L"야간 평정 상단 메뉴 요청 {:#x}", request));
  return 0;
}

bool install_night_council_system_menu(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  // State name +0x71, DemoPlayPauseState comparison, branch to clear requests.
  constexpr auto check = game::native_hex("4883C171488D15133E4C00E82EEB350085C00F853FFEFFFF");
  const auto call = std::span(check).subspan<11, 5>();
  const auto site = module + 0x1BDC2CD;
  const auto callback = reinterpret_cast<std::uintptr_t>(&council_system_menu_match);
  if (!game::native_bytes_match(site - 11, check) || !pw::retain_callback_module(callback))
    return false;

  // Relay this one call only. The shared string comparison stays untouched.
  auto relay = game::native_hex("FF25000000000000000000000000");
  const auto address = pw::allocate_code_near(site, relay.size());
  if (!address)
    return false;

  game::put_native_pointer(relay, 6, callback);
  auto *target = reinterpret_cast<void *>(address);
  std::memcpy(target, relay.data(), relay.size());
  game::NativePatchGroup group{};
  if (FlushInstructionCache(GetCurrentProcess(), target, relay.size()) &&
      game::append_native_branch(group, site, address, call, std::byte{0xE8}) &&
      game::set_native_patch_group(group, true))
    return true;

  if (!group.uncertain)
    pw::free_code(address);
  return false;
}

// The council room replaced the city scene, so leaving reloads the city the
// same way the engine does, then lifts the fade the loader leaves black.
void *city_return_in_game = nullptr;
bool city_return_loaded = false;
int city_return_facility = -1;

bool facility_closed_at_dawn(int facility);
bool facility_open_after_council(int facility) { return facility == 8 || facility == 9; } // 주점·자택
bool city_return_overview = false;     // 복귀가 끝나면 시설 판·아이콘을 전경 표시로 켠다(전경에서 열었을 때)

void *council_city_machine(); // 아래

// 도시를 직접 다시 불러오면(0x1BE3D20) 원본이 도시 화면에 들어갈 때 하는 표시(장수 전신·우상단 메뉴)가 빠졌다.
// 그래서 개인 단계 안 상태 기계를 원본의 「도시 다시 불러오기」 상태 44 로 바꾼다. 그 상태가 불러오기를 기다린 뒤
// 스스로 도시 화면 상태 3 으로 넘어간다(공장 0x183E330, 44 들어가기 0x182AF70·갱신 0x182AEE0).
constexpr int city_reload_state = 44;

void begin_city_return(void *in_game) {
  if (void *machine = council_city_machine()) {
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x168A00)(machine, city_reload_state);
    log_trait(L"평정실 복귀: 원본 도시 다시 불러오기 상태로");
  } else {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BE3D20)(in_game);
  }

  city_return_in_game = in_game;
  city_return_loaded = false;
}

// 복귀가 끝나기 전에 다른 판이 열렸다(평정실 안에서 불러오기·타이틀로 나가기). 도시 불러오개가 켜 둔 「불러오는 중」
// 그림판(CNowLoadingLayout)은 아무도 내리지 않아 새 화면을 끝없이 덮는다(12-20). 새 판의 첫 갱신에서 내린다.
bool stale_loading_pane = false;

void drop_city_return() {
  if (!city_return_in_game)
    return;

  city_return_in_game = nullptr;
  city_return_facility = -1;
  city_return_loaded = city_return_overview = false;
  stale_loading_pane = true;
}

void hide_stale_loading_pane(void *in_game) {
  if (!std::exchange(stale_loading_pane, false))
    return;

  void *pane = native_field<void *>(in_game, 0xB78 + 8);
  if (!pane || native_field<std::uintptr_t>(pane, 0) != native_ui_module + 0x271BD88)
    return;

  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(pane, 0)[0x108 / 8])(pane, false);
  log_trait(L"평정실 복귀가 끊겨 남은 불러오기 그림판을 내림");
}

// Polled every city frame until the city scene is loaded and visible.
void continue_city_return() {
  if (!city_return_in_game)
    return;
  if (!city_return_loaded) {
    auto *loader = static_cast<std::byte *>(city_return_in_game) + 0xB78;
    if (!reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1BDB0A0)(loader))
      return;
    city_return_loaded = true;
  }

  if (reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)()) {
    void *layout = native_field<void *>(city_return_in_game, 0xBB8);
    city_return_in_game = nullptr;

    // 시설 판 누름(0x15FF210) = 아이콘을 누른 것과 같은 길로 그 시설에 다시 들어간다.
    const bool from_night = std::exchange(city_return_overview, false);
    const int slot = std::exchange(city_return_facility, -1);
    void *pressed_panel = layout && slot >= 0 ? native_field<void *>(layout, 0x210 + slot * sizeof(void *)) : nullptr;
    if (pressed_panel) {
      // 퇴임 등으로 방이 먼저 닫히면 새벽 표시가 다음 개인 차례에 켜진다. 그 전에도 궁성으로 돌아가지 않는다.
      const auto facility = native_field<std::uint8_t>(pressed_panel, 0x294);
      if (from_night ? !facility_open_after_council(facility) : facility_closed_at_dawn(facility)) {
        log_trait(std::format(L"평정실 복귀: 닫힌 시설 {} 대신 도시 전경으로", facility));
        pressed_panel = nullptr;
      }
    }

    if (pressed_panel)
      reinterpret_cast<void (*)(void *, std::uintptr_t)>(native_ui_module + 0x15FF210)(pressed_panel, 0);
    // 복귀(도시 다시 불러오기)가 시설 판·아이콘의 전경 표시와 보임을 꺼 둔다. 전경에서 열었으면 다시 켠다.
    if (from_night && layout && !pressed_panel) {
      const auto show = [](void *part) {
        if (!part)
          return;

        auto *methods = native_field<std::uintptr_t *>(part, 0);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x120 / 8])(part, true);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(part, true);
      };

      for (std::size_t index = 0; index < 10; ++index)
        if (void *facility = native_field<void *>(layout, 0x210 + index * sizeof(void *))) {
          show(facility);
          show(native_field<void *>(facility, 0x1E0));
        }
    }

    if (HWND window = std::exchange(city_return_exit_window, nullptr)) {
      RemoveWindowSubclass(window, council_window_proc, 0);
      PostMessageW(window, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
  }
}

void *council_room_in_game() {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  auto **states = native_field<void **>(manager, 0x20);
  const auto count = native_field<std::size_t>(manager, 0x10);
  for (std::size_t index = 0; index < count; ++index)
    if (std::strcmp(static_cast<const char *>(states[index]) + 0x71, "InGameState") == 0)
      return states[index];

  return nullptr;
}

void close_council_room() {
  council_room->closing = true;
}

using CouncilStep = std::uint64_t (*)(void *, void *, void *, void *);

void council_original_step(std::uintptr_t step, void *state, void *b, void *c, void *d) {
  reinterpret_cast<CouncilStep>(step)(state, b, c, d);
}

// 020_hyojo contains the technology row backgrounds, column heading and work cards.
// Unlike the quarterly phase, the scripted room has no parent holding this pack.
// Load synchronously before the first pane binds to 000_prt_image_loading.
constexpr int council_picture_pack = 7;

void hold_council_pictures(CouncilRoomView &view) {
  if (view.picture_packs)
    return;

  auto *packs = *reinterpret_cast<void **>(native_ui_module + 0x2EA6838);
  if (!packs)
    return;

  const int result = reinterpret_cast<int (*)(void *, int, bool)>(native_ui_module + 0x1EF4D40)(
      packs, council_picture_pack, true);
  view.picture_packs = packs;
  log_trait(std::format(L"야간 평정 그림 020_hyojo 확보 결과 {}", result));
}

void release_council_pictures(CouncilRoomView &view) {
  auto *packs = view.picture_packs;
  view.picture_packs = nullptr;
  if (packs && packs == *reinterpret_cast<void **>(native_ui_module + 0x2EA6838)) {
    // The engine queues the reference decrement for the next frame.
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EF4E30)(packs, council_picture_pack);
    log_trait(L"야간 평정 그림 020_hyojo 해제 예약");
  }
}

bool council_menu_proceed(void *state); // night_work_decide.inl

void council_command_enter(void *state, void *b, void *c, void *d) {
  auto &view = *council_room;
  view.command_state = state;
  if (view.command_menu && view.stage_entered) { // 하위 명령에서 돌아와 상태 3 이 새로 만들어졌다
    council_original_step(view.original_enter, state, b, c, d);
    view.menu_entered = true;
    view.menu_exited = false;

    return;
  }

  auto *in_game = static_cast<std::byte *>(view.in_game);
  void *controller = *reinterpret_cast<void **>(native_ui_module + 0x35100B8);
  view.previous_stage = native_field<void *>(controller, 0);
  auto *scene = native_field<int *>(controller, 0x80);
  const auto *scene_end = native_field<int *>(controller, 0x88);

  for (; scene != scene_end; scene += 2)
    if (scene[1] == native_field<int>(controller, 0x98)) {
      view.previous_scene = scene[0];
      break;
    }

  auto *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  native_field<int>(root, 0xD0) = 4;

  // Request the same asynchronous room load as the quarterly council.
  if (view.command_menu) {
    if (auto cities = GetModuleHandleW(L"S8.Pungun.Cities.dll"))
      view.set_room_lighting = reinterpret_cast<CouncilRoomView::RoomLighting>(
          GetProcAddress(cities, "S8SetCouncilRoomLighting"));
    if (view.set_room_lighting)
      view.set_room_lighting(true);
  }

  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1BE3470)(in_game, true);
  view.load_pending = true;
  void *transition = reinterpret_cast<void *(*)()>(native_ui_module + 0xCD3B0)();
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1633E10)(transition, false);
}

bool night_council_restored = false; // 야간 평정 중의 저장을 불러왔다(save_services.inl). 다음에 여는 방은 그 복귀다

// 야간 평정에 들어오면 원본 자동 저장을 한 번 부른다(12-20 사용자 지시). 출진 확정(194AEDD)과 같은 조건이다:
// 환경설정 자동 저장(+8 의 0x21 번)이 3(안 함)이 아닐 때, 진행 중인 저장이 없으면(173E5A0 이 검사) 쓴다.
// 저장을 불러와 돌아온 방에서는 같은 내용을 또 쓰지 않는다.
void save_night_council_entry(CouncilRoomView &view) {
  if (std::exchange(view.entry_saved, true) || std::exchange(night_council_restored, false))
    return;

  auto *options = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x17EA330)();
  if (reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x17E0250)(options) == 3)
    return;

  log_trait(L"야간 평정 입장 자동 저장");
  reinterpret_cast<void (*)()>(native_ui_module + 0x173E5A0)();
}

void council_command_update(void *state, void *b, void *c, void *d) {
  // Original entry/update also reset faction plans and consume game commands.
  auto &view = *council_room;
  view.command_state = state;

  // 게임은 오른쪽 단추를 창 메시지로 넘기지 않는다. 매 프레임 단추 상태를 보고 눌린 시각을 남긴다.
  if (GetAsyncKeyState(VK_RBUTTON) & 0x8001)
    view.right_button_tick = GetTickCount64();
  if (view.menu_entered) {
    if (!view.faded_in)
      view.faded_in = reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();
    else
      save_night_council_entry(view);
    if (!council_menu_proceed(state))
      council_original_step(view.original_update, state, b, c, d);
    return;
  }

  auto *in_game = static_cast<std::byte *>(view.in_game);
  if (!view.stage_entered) {
    if (!reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1BDB0A0)(in_game + 0x860))
      return;

    view.load_pending = false;
    void *stage = in_game + 0x4B0;
    if (!native_field<void *>(stage, 0x18)) {
      view.closing = true;
      return;
    }

    auto *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    native_field<int>(root, 0xD0) = 5;
    view.stage_entered = true;
    if (view.command_menu) {
      hold_council_pictures(view);
      view.faded_in = reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();
      council_original_step(view.original_enter, state, b, c, d);
      view.menu_entered = true;
      dispatch_mod_event(Event::CouncilRoomReady, 1);

      return;
    }

    if (!dispatch_mod_event(Event::CouncilRoomReady, 0))
      view.closing = true;
  }

  // The room loader finishes with the global fade left black; the caller
  // lifts it. Poll the original fade-in step until it reports clear.
  if (!view.faded_in)
    view.faded_in = reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1895EC0)(in_game + 0x4B0);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1897030)(in_game + 0x750);
}

void council_command_exit(void *state, void *b, void *c, void *d) {
  auto &view = *council_room;
  if (view.menu_entered && !view.menu_exited) {
    council_original_step(view.original_exit, state, b, c, d);
    view.menu_exited = true;
    view.menu_entered = false;
  }
}

void *council_room_state_factory(void *machine, int id) {
  auto &view = *council_room;
  void *state = reinterpret_cast<void *(*)(void *, int)>(view.machine_table[0x10 / 8])(machine, id);
  if (id == 3) {
    auto *table = native_field<std::uintptr_t *>(state, 0);
    std::copy_n(table - 1, view.command_methods.size(), view.command_methods.data());
    view.original_enter = table[0x08 / 8];
    view.original_update = table[0x10 / 8];
    view.original_exit = table[0x18 / 8];

    auto *methods = view.command_methods.data() + 1;
    methods[0x08 / 8] = reinterpret_cast<std::uintptr_t>(&council_command_enter);
    methods[0x10 / 8] = reinterpret_cast<std::uintptr_t>(&council_command_update);
    methods[0x18 / 8] = reinterpret_cast<std::uintptr_t>(&council_command_exit);
    native_field<std::uintptr_t *>(state, 0) = methods;
  }

  return state;
}

// 평정실에서는 조작 안내가 둘 뜬다: 평정실 배치의 것(「전기상황」)과 밑에 남은 도시 배치의 것(「휴양 | 전기상황」·「뒤로」).
// 도시 것은 평정실에 있는 동안 화면 밖으로 치운다(도시 화면이 틀마다 표시를 다시 켜서 숨김은 먹지 않았다, 12-09).
// 처음 치울 때 자리를 적어 두고 닫을 때 그 자리로 돌린다. 안내 묶음(KeyGuideSet): +0x20 x, +0x24 y(float), 함수표 0xB0 자리 옮기기.
// 뿌리 배치는 「칸 → 문맥 → +0x10」: 도시는 배경 배치 +0x200 의 칸, 그 +0x218 이 안내 묶음.
void *council_city_key_guide(void *in_game) {
  void *city_layout = in_game ? native_field<void *>(in_game, 0xBB8) : nullptr;
  void *slot = city_layout ? native_field<void *>(city_layout, 0x200) : nullptr;
  void *context = slot ? native_field<void *>(slot, 0) : nullptr;
  void *root = context ? native_field<void *>(context, 0x10) : nullptr;

  return root ? native_field<void *>(root, 0x218) : nullptr;
}

void place_key_guide(void *guide, int x, int y) {
  const auto place = static_cast<std::uint32_t>(x) | static_cast<std::uint64_t>(static_cast<std::uint32_t>(y)) << 32;
  reinterpret_cast<void (*)(void *, std::uint64_t)>(native_field<std::uintptr_t *>(guide, 0)[0xB0 / 8])(guide, place);
}

constexpr int council_hidden_guide_x = 20000;

void hide_city_key_guide(CouncilRoomView &view) {
  void *guide = council_city_key_guide(view.in_game);
  if (!guide)
    return;

  const int x = static_cast<int>(native_field<float>(guide, 0x20)),
      y = static_cast<int>(native_field<float>(guide, 0x24));
  if (x == council_hidden_guide_x)
    return;

  view.city_guide = guide;
  view.city_guide_x = x;
  view.city_guide_y = y;
  place_key_guide(guide, council_hidden_guide_x, y);
}

void tick_night_work(); // night_work_decide.inl

bool night_council_blocks_facilities() {
  return council_room && council_room->command_menu;
}

void hide_city_command_menu(void *menu) {
  // 명령 설명은 목록의 표시와 별개로 다시 켜질 수 있다.
  if (void *strip = native_field<void *>(menu, 0x1E0); strip && (native_field<std::uint32_t>(strip, 0x40) & 1))
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(strip, 0)[0x108 / 8])(strip, false);
  auto *methods = native_field<std::uintptr_t *>(menu, 0);
  reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(menu, false);
  reinterpret_cast<void (*)(void *, bool)>(methods[0x120 / 8])(menu, false);
}

void council_room_update(void *state) {
  auto &view = *council_room;
  if (view.command_menu)
    if (void *layout = native_field<void *>(view.in_game, 0xBB8))
      for (std::size_t i = 0; i < view.facilities.size(); ++i)
        if (void *panel = native_field<void *>(layout, 0x210 + i * sizeof(void *))) {
          void *menu = native_field<void *>(panel, 0x1D8);
          if (!menu || !(native_field<std::uint32_t>(menu, 0x40) & 1))
            continue;

          if (!view.city_menu_reappeared) {
            view.city_menu_reappeared = true;
            log_trait(std::format(L"야간 평정: 다시 표시된 도시 시설 메뉴 숨김, 시설 {}",
                native_field<std::uint8_t>(panel, 0x294)));
          }

          hide_city_command_menu(menu);
        }

  tick_night_work();
  hide_city_key_guide(view);
  if (view.exit_game)
    close_council_dialog_for_exit();
  if (view.closing && !view.load_pending && native_ui_session.frames.empty()) {
    if (view.menu_entered && !view.menu_exited && view.command_state) // 메뉴·카메라를 원본 나감으로 거둔다
      council_command_exit(view.command_state, nullptr, nullptr, nullptr);
    // Pop this view directly. ConferenceExitState and the quarterly result
    // application path are deliberately absent from the scripted state graph.
    native_field<int>(state, 8) = 0x7FFFFFFE;
    void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF150)(manager);

    return;
  }

  reinterpret_cast<void (*)(void *)>(view.state_table[0x30 / 8])(state);
}

// 도시 화면의 정보 줄(연의전·의뢰)·의뢰 창·조작 안내(+0x1F8·+0x200·+0x208·+0x218). 원본 교류 화면은 15783D0 으로 넷을
// 한꺼번에 켜고 끄지만, 도시에서 원래 꺼져 있던 부품(날짜 원판 사본)까지 켜면 원판이 겹쳐 보인다(12-09).
// 그래서 끌 때 부품마다 표시 값을 적어 두고 닫을 때 그 값으로 되돌린다. 화면 객체는 배경 배치 +0x200 칸의 「칸 → 문맥 → +0x10」.
constexpr std::array<std::size_t, 4> council_city_info_parts{0x1F8, 0x200, 0x208, 0x218};

void *council_city_screen(void *in_game) {
  void *city_layout = in_game ? native_field<void *>(in_game, 0xBB8) : nullptr;
  void *slot = city_layout ? native_field<void *>(city_layout, 0x200) : nullptr;
  void *context = slot ? native_field<void *>(slot, 0) : nullptr;

  return context ? native_field<void *>(context, 0x10) : nullptr;
}

// 도시 화면 하위 상태: 개인 단계 +0x478 → +0x138 → +0x40(함수표 0x2699018). +0x28 이 단계(6 전경, 자택 0xE).
// 개인 단계 안 상태 기계: [개인 단계 +0x138] + 0x10 (지금 상태 +0x30 = 도시 화면, 함수표 0x2699018).
void *council_city_machine() {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  auto **states = native_field<void **>(manager, 0x20);
  const auto count = native_field<std::size_t>(manager, 0x10);

  for (std::size_t index = 0; index < count; ++index) {
    auto *state = static_cast<std::byte *>(states[index]);
    if (std::strcmp(reinterpret_cast<const char *>(state) + 0x71, "UserPersonalPhaseGameState") != 0)
      continue;

    void *phase = native_field<void *>(state, 0x478);
    auto *holder = phase ? native_field<std::byte *>(phase, 0x138) : nullptr;
    return holder ? holder + 0x10 : nullptr;
  }

  return nullptr;
}

void *council_city_substate() {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  auto **states = native_field<void **>(manager, 0x20);
  const auto count = native_field<std::size_t>(manager, 0x10);

  for (std::size_t index = 0; index < count; ++index) {
    auto *state = static_cast<std::byte *>(states[index]);
    if (std::strcmp(reinterpret_cast<const char *>(state) + 0x71, "UserPersonalPhaseGameState") != 0)
      continue;

    void *phase = native_field<void *>(state, 0x478);
    void *machine = phase ? native_field<void *>(phase, 0x138) : nullptr;
    void *screen = machine ? native_field<void *>(machine, 0x40) : nullptr;

    return screen && native_field<std::uintptr_t>(screen, 0) == native_ui_module + 0x2699018 ? screen : nullptr;
  }

  return nullptr;
}

// 임무 창에서 주인공이 잠시 교체됐다 돌아와도 같은 판의 도시 화면으로 복귀한다.
bool same_council_world(const CouncilRoomView &view) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  return root && root == view.world && world_save_generation == view.generation &&
         view.protagonist && native_field<void *>(root, 0xE0) == view.protagonist &&
         council_room_in_game() == view.in_game;
}

void open_council_room(void *in_game, bool hide_palace_controls, bool command_menu = false,
    bool sortie_allowed = false) {
  council_room = std::make_shared<CouncilRoomView>();
  auto &view = *council_room;
  view.command_menu = command_menu;
  view.sortie_allowed = sortie_allowed;
  view.epoch = native_ui_session.source.epoch.value;
  view.in_game = in_game;
  if (HWND window = GetActiveWindow())
    if (SetWindowSubclass(window, council_window_proc, 0, 0))
      view.window = window;
  native_ui_active.store(true, std::memory_order_release);

  if (hide_palace_controls) {
    if (void *screen = council_city_screen(in_game)) {
      for (std::size_t i = 0; i < council_city_info_parts.size(); ++i)
        if (void *part = native_field<void *>(screen, council_city_info_parts[i])) {
          view.city_info[i] = part;
          view.city_info_flags[i] = native_field<std::uint32_t>(part, 0x40);
        }

      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x15783D0)(screen, false);
    }
  }

  // 복귀할 시설은 입장할 때만 정한다. 평정 도중 다시 뜬 메뉴는 복귀 대상이 아니다.
  if (hide_palace_controls)
    if (void *screen = council_city_substate(); screen && native_field<int>(screen, 0x28) > 6)
      view.facility_screen = screen;
  if (hide_palace_controls) {
    void *city_layout = native_field<void *>(in_game, 0xBB8);
    for (std::size_t index = 0; city_layout && index < view.facilities.size(); ++index) {
      void *facility = native_field<void *>(city_layout, 0x210 + index * sizeof(void *));
      void *menu = facility ? native_field<void *>(facility, 0x1D8) : nullptr;
      if (!menu || (native_field<std::uint32_t>(menu, 0x40) & 1) == 0)
        continue;

      if (view.facility_index < 0)
        view.facility_index = static_cast<int>(index);
      auto &saved = view.facilities[index];
      saved.parts = {menu, native_field<void *>(facility, 0x1E0)};
      for (std::size_t i = 0; i < saved.parts.size(); ++i)
        if (saved.parts[i])
          saved.flags[i] = native_field<std::uint32_t>(saved.parts[i], 0x40);
      hide_city_command_menu(menu);

      if (void *icon = saved.parts[1]) {
        auto *methods = native_field<std::uintptr_t *>(icon, 0);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(icon, false);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x120 / 8])(icon, false);
      }

      if (!command_menu)
        break;
    }
  }

  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  view.world = root;
  view.protagonist = native_field<void *>(root, 0xE0);
  view.generation = world_save_generation;
  view.previous_game_mode = native_field<int>(root, 0xD0);

  std::copy_n(root + 0x2169E0, view.previous_context.size(), view.previous_context.data());
  view.previous_flags = native_field<std::uint32_t>(root, 0x71E4) & 0x81u;
  native_field<std::uint32_t>(root, 0x71E4) &= ~1u;

  void *global_ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
  void *bar = native_field<void *>(global_ui, 0x10);
  view.previous_menu_mode = native_field<int>(bar, 0x218);
  view.previous_bar_flags = native_field<std::uint32_t>(bar, 0x40);
  view.previous_advance_flags = native_field<std::uint32_t>(native_field<void *>(bar, 0x1B8), 0x40);

  // The engine destroys its model after calling this completion. Keep the
  // instance vtables alive until its stored completion is itself destroyed.
  std::function<void(void *)> completed = [retained = council_room](void *state) {
    auto &finished = *retained;
    if (finished.set_room_lighting)
      finished.set_room_lighting(false);
    native_field<std::uintptr_t *>(state, 0) = finished.state_table;
    native_field<std::uintptr_t *>(static_cast<std::byte *>(finished.machine) + 0x10, 0) = finished.machine_table;
    std::uint64_t current_epoch;

    {
      std::lock_guard lock(native_ui_mutex);
      current_epoch = game_publication.epoch;
    }

    const bool same_session = finished.command_menu ? same_council_world(finished) : current_epoch == finished.epoch;
    if (same_session) {
      if (finished.stage_entered) {
        auto *stage = static_cast<std::byte *>(finished.in_game) + 0x4B0;
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1896D60)(stage);
        if (finished.previous_stage)
          reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1808E40)(finished.previous_stage, true);

        void *controller = *reinterpret_cast<void **>(native_ui_module + 0x35100B8);
        native_field<void *>(controller, 0) = finished.previous_stage;
        reinterpret_cast<void (*)(void *, bool, int)>(native_ui_module + 0x1808900)(
            controller, finished.previous_scene != 0, finished.previous_scene);
      }

      auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
      native_field<int>(root, 0xD0) = finished.previous_game_mode;
      std::copy(finished.previous_context.begin(), finished.previous_context.end(), root + 0x2169E0);
      auto &flags = native_field<std::uint32_t>(root, 0x71E4);
      flags = (flags & ~0x81u) | finished.previous_flags;

      void *global_ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
      void *bar = native_field<void *>(global_ui, 0x10);
      set_global_menu_mode(global_ui, finished.previous_menu_mode);

      // 시설 안에서 열었으면 도시를 전경으로 다시 불러온 뒤 그 시설 판을 눌러 시설 안으로 돌아간다. 시설 메뉴는 숨긴 채 두고,
      // 단계를 6 으로 돌린 뒤 시설 판을 켠다(0x1840AB0 을 부르면 단계 0 에 멈췄다)(판 함수 0x120 = +0x40 의 0x1000, 전경 0x13500F·시설 안 0x13400F).
      const bool to_overview = finished.facility_screen && finished.facility_screen == council_city_substate();
      void *city_layout = native_field<void *>(finished.in_game, 0xBB8);

      for (std::size_t i = 0; city_layout && i < finished.facilities.size(); ++i) {
        const auto &saved = finished.facilities[i];
        void *panel = native_field<void *>(city_layout, 0x210 + i * sizeof(void *));
        if (!panel || !saved.parts[0])
          continue;

        for (std::size_t j = (to_overview || finished.command_menu) ? 1 : 0; j < saved.parts.size(); ++j)
          if (saved.parts[j] && saved.parts[j] == native_field<void *>(panel, 0x1D8 + j * sizeof(void *)))
            native_field<std::uint32_t>(saved.parts[j], 0x40) = saved.flags[j];
      }

      if (to_overview) {
        native_field<int>(finished.facility_screen, 0x28) = 6;
        for (std::size_t index = 0; city_layout && index < 10; ++index)
          if (void *facility = native_field<void *>(city_layout, 0x210 + index * sizeof(void *))) {
            auto *methods = native_field<std::uintptr_t *>(facility, 0);
            reinterpret_cast<void (*)(void *, bool)>(methods[0x120 / 8])(facility, true);
          }
      }

      native_field<std::uint32_t>(bar, 0x40) = finished.previous_bar_flags;
      native_field<std::uint32_t>(native_field<void *>(bar, 0x1B8), 0x40) = finished.previous_advance_flags;
      if (finished.city_guide && finished.city_guide == council_city_key_guide(finished.in_game))
        place_key_guide(finished.city_guide, finished.city_guide_x, finished.city_guide_y);

      for (std::size_t i = 0; i < finished.city_info.size(); ++i)
        if (void *part = finished.city_info[i]) {
          auto *methods = native_field<std::uintptr_t *>(part, 0);
          reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(part, (finished.city_info_flags[i] & 1) != 0);
          native_field<std::uint32_t>(part, 0x40) = finished.city_info_flags[i];
        }

      begin_city_return(finished.in_game);
      city_return_facility = to_overview ? finished.facility_index : -1;
      if (finished.command_menu) {
        last_night_council_epoch = current_epoch;
        city_return_overview = true;
      }
    }

    if (finished.window) {
      if (finished.exit_game && same_session) {
        city_return_exit_window = finished.window;
      } else {
        RemoveWindowSubclass(finished.window, council_window_proc, 0);
        if (finished.exit_game)
          PostMessageW(finished.window, WM_SYSCOMMAND, SC_CLOSE, 0);
      }
    }

    release_council_pictures(finished);
    council_room.reset();
    dispatch_mod_event(Event::Closed, 0);
    native_ui_active.store(false, std::memory_order_release);
  };

  const std::array<std::uintptr_t, 2> config{};
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  using Enqueue = void (*)(void *, const char *, const void *, std::function<void(void *)> *);
  reinterpret_cast<Enqueue>(native_ui_module + 0x683BD0)(manager, "ConferenceGameState", config.data(), &completed);

  const auto count = native_field<std::size_t>(manager, 0x30);
  auto *queue = native_field<std::byte *>(manager, 0x40);
  view.state = native_field<void *>(queue, (count - 1) * 0x10 + 8);
  view.state_table = native_field<std::uintptr_t *>(view.state, 0);

  std::copy_n(view.state_table - 1, view.state_methods.size(), view.state_methods.data());
  auto *methods = view.state_methods.data() + 1;
  methods[0x30 / 8] = reinterpret_cast<std::uintptr_t>(&council_room_update);
  native_field<std::uintptr_t *>(view.state, 0) = methods;

  view.machine = native_field<void *>(native_field<void *>(view.state, 0x478), 8);
  void *machine_interface = static_cast<std::byte *>(view.machine) + 0x10;
  view.machine_table = native_field<std::uintptr_t *>(machine_interface, 0);
  std::copy_n(view.machine_table - 1, view.machine_methods.size(), view.machine_methods.data());
  auto *machine_methods = view.machine_methods.data() + 1;
  machine_methods[0x10 / 8] = reinterpret_cast<std::uintptr_t>(&council_room_state_factory);
  native_field<std::uintptr_t *>(machine_interface, 0) = machine_methods;
}
