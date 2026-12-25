// Included by native_ui.cpp after council_room_ui.inl.
// 야간 평정(docs/design/Wind_Travel_Night_Facilities.md 「야간 궁성의 선행 판정」): 모드가 연 평정실 장면 안에서 원본
// 「임무명령」 창을 주인공이 태수인 도시 하나에만 띄운다. 조사: docs/research/night-work-decide.md.
// 분기 임무 단계 상태(WorkPhaseGameState)를 하나 만들어 「태수 결정(8)」부터 돌린다. 결과는 원본 반영(1726190)을 거치지
// 않고 여기서 직접 옮긴다: 1726190 은 세력 전원의 임무실적을 지우고 임명비를 다시 떼기 때문이다.

struct NightWorkDecide {
  std::byte *phase = nullptr;
  void *city = nullptr;
  void *force = nullptr;
  bool applied = false;
  bool stale = false;       // 창이 떠 있는 동안 게임 세션이 바뀌었다(시나리오 자료를 다시 읽는 등)
  std::uint64_t epoch = 0;  // 창을 열 때의 game_publication.epoch
  int last_state = -1, last_step = -1;
  int shown_frames = 0; // 창이 뜬(하위 2) 뒤 지난 틀
  std::vector<std::pair<std::byte *, std::uint16_t>> opened; // 창을 지금 임무로 채운 직후의 명령(+0x351 | +0x352 << 8)
};

std::optional<NightWorkDecide> night_work;

constexpr std::uint32_t night_training_bits = 0x1F00000; // 장수 +0x320, 단련 종류 1~5 = 비트 20~24

void *night_app() { return *reinterpret_cast<void **>(native_ui_module + 0x2E99C98); }

std::byte *night_work_machine() {
  auto *owner = native_field<std::byte *>(night_work->phase, 0x488);
  return native_field<std::byte *>(owner, 8) + 8;
}

// 도시에 머무는 같은 세력 장수. visit(장수, 장수 번호).
template <class F> void for_city_officers(void *city, void *force, F &&visit) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  for (std::size_t id = 1; id < 0x1450; ++id)
    if (auto *officer = native_field<std::byte *>(root, 0x21BDF0 + id * 8);
        officer && native_field<void *>(officer, 0x20) == city && native_field<void *>(officer, 0x18) == force)
      visit(officer, static_cast<int>(id));
}

void redeal_work_orders(void *window); // work_research_tab.inl
bool work_training_open();              // work_research_tab.inl

// 창이 뜬 뒤 지금 맡은 임무(+0xF8)와 단련을 창의 명령 칸에 적고 카드에 다시 나눠 담는다. 창은 AI 제안으로 만들어지고
// 연구 모드의 대기 명령도 조립 뒤에 들어오므로, 창이 뜨고 몇 틀 뒤에 한다.
void preload_night_work_orders(void *window) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  void *force = native_field<void *>(native_field<std::byte *>(root, 0xE0), 0x18);
  const bool trains = work_training_open(); // 닫혔으면 남은 단련 표시는 빈 명령으로 보인다(단련 카드가 없다)
  for_city_officers(night_work->city, force, [trains](std::byte *officer, int) {
    const auto duty = native_field<std::uint8_t>(officer, 0xF8);
    native_field<std::uint8_t>(officer, 0x351) = duty >= 1 && duty <= 5 ? duty : 0;
    std::uint8_t training = 0;
    for (std::uint8_t kind = 1; trains && kind <= 5; ++kind)
      if (native_field<std::uint32_t>(officer, 0x320) & (0x100000u << (kind - 1)))
        training = kind;
    native_field<std::uint8_t>(officer, 0x352) = native_field<std::uint8_t>(officer, 0x351) ? 0 : training;
  });
  redeal_work_orders(window);

  // 연구 모드가 나눠 담으며 자기 연구자를 기술(3)로 다시 적을 수 있다. 그 상태를 기준으로 삼아 사용자가 바꾼 것만 옮긴다.
  night_work->opened.clear();
  for_city_officers(night_work->city, force, [](std::byte *officer, int) {
    night_work->opened.emplace_back(officer, static_cast<std::uint16_t>(native_field<std::uint8_t>(officer, 0x351) |
                                                                          native_field<std::uint8_t>(officer,
                                                                            0x352) << 8));
  });
}

// 창의 결과(+0x351 임무, +0x352 단련) 중 창을 연 직후와 달라진 장수만 분기 임무 칸으로 옮긴다.
// 임무실적(+0xFA)·금·공적은 건드리지 않는다. 명령 칸(+0x350~0x352)은 모두 비운다.
void apply_night_work_orders() {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  void *force = native_field<void *>(native_field<std::byte *>(root, 0xE0), 0x18);
  for_city_officers(night_work->city, force, [](std::byte *officer, int id) {
    const auto duty = native_field<std::uint8_t>(officer, 0x351), training = native_field<std::uint8_t>(officer, 0x352);
    const auto now = static_cast<std::uint16_t>(duty | training << 8);
    const auto before = std::find_if(night_work->opened.begin(), night_work->opened.end(),
                                      [officer](const auto &entry) { return entry.first == officer; });
    if (before != night_work->opened.end() && before->second != now) { // 기준이 없는 장수는 건드리지 않는다
      auto &bits = native_field<std::uint32_t>(officer, 0x320);
      native_field<std::uint8_t>(officer, 0xF8) = duty >= 1 && duty <= 5 ? duty : 0;
      bits &= ~night_training_bits;
      if (!(duty >= 1 && duty <= 5) && training >= 1 && training <= 5)
        bits |= 0x100000u << (training - 1);
      log_trait(std::format(L"야간 평정: 장수 {:#x} 임무 {} 단련 {}", id, duty, training));
    }

    native_field<std::uint8_t>(officer, 0x350) = 0;
    native_field<std::uint8_t>(officer, 0x351) = 0;
    native_field<std::uint8_t>(officer, 0x352) = 0;
  });
  night_work->applied = true;
}

// 0x1C090(기계, 번호)의 본문에서 「지금 상태가 끝났는가」 검사(기계 vf[3])만 뺀 것. 그 검사 때문에 막 시작한 초기화
// 상태에서 8 로 가는 요청이 조용히 거절됐다(12-07 실게임).
void force_work_state(std::byte *machine, int id) {
  using Call = void (*)(void *);
  auto &busy = native_field<std::uint8_t>(machine, 0x38);
  busy = 1;
  if (auto *old = native_field<std::byte *>(machine, 0x30)) {
    native_field<int>(machine, 0x3C) = id;
    native_field<void *>(machine, 0x30) = nullptr;
    reinterpret_cast<Call>(native_field<std::uintptr_t *>(old, 0)[3])(old);
    reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1D8D0)(machine + 8, old);
    native_field<int>(machine, 0x3C) = 0;
  }

  void *next = reinterpret_cast<void *(*)(void *, int)>(native_field<std::uintptr_t *>(machine, 0)[2])(machine, id);
  native_field<void *>(machine, 0x30) = next;
  if (next)
    reinterpret_cast<Call>(native_field<std::uintptr_t *>(next, 0)[1])(next);
  busy = 0;
}

// 평정실 장면이 준비된 뒤 모드가 부른다. 0 성공, 음수 거절.
std::int64_t open_night_work() {
  if (night_work || !council_room_active())
    return -8;

  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  auto *me = root ? native_field<std::byte *>(root, 0xE0) : nullptr;
  auto *city = me ? native_field<std::byte *>(me, 0x20) : nullptr;
  void *force = me ? native_field<void *>(me, 0x18) : nullptr;

  // 태수 본인이거나 같은 도시의 군사(신분 4~6).
  void *governor = city ? native_field<void *>(city, 0x98) : nullptr;
  if (!city || !force || !governor)
    return -2;

  if (governor != me) {
    const auto role = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x17126C0)(me);
    if (role < 4 || role > 6)
      return -2;
  }

  struct Tag {
    std::uint32_t kind;
    std::uint64_t zero;
  } tag{0x37, 0};

  void *heap = native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)(), 0x28);
  auto *memory =
      reinterpret_cast<void *(*)(void *, std::size_t, Tag *)>(native_field<std::uintptr_t *>(heap, 0)[0x28 / 8])(
      heap, 0x490, &tag);
  if (!memory)
    return -3;

  void *pair[2] = {city, force};
  hold_council_pictures(*council_room); // also covers a scripted room without the command menu
  night_work = NightWorkDecide{};
  night_work->city = city;
  night_work->force = force;

  {
    std::lock_guard lock(native_ui_mutex);
    night_work->epoch = game_publication.epoch;
  }

  night_work->phase = reinterpret_cast<std::byte *(*)(void *, void *)>(native_ui_module + 0x1BCDCB0)(memory, pair);
  void *app = night_app();
  auto *methods = native_field<std::uintptr_t *>(night_work->phase, 0);
  reinterpret_cast<void (*)(void *, void *, void *)>(methods[2])(night_work->phase,
      native_field<void *>(app, 0x190), app);

  // 상태 1(초기화)이 시작됐지만 아직 한 번도 돌지 않았다. 곧장 태수 결정(8)으로 옮긴다.
  std::byte *machine = night_work_machine();
  force_work_state(machine, 8);
  auto *state = native_field<std::byte *>(machine, 0x30);
  log_trait(std::format(L"야간 평정: 시작 상태 {} 하위 {}", state ? native_field<int>(state, 8) : -1,
                        state ? native_field<int>(state, 0x20) : -1));

  return 0;
}

// 평정실 장면의 매 틀(council_room_update).
void tick_night_work() {
  if (!night_work)
    return;

  void *app = night_app();
  auto *phase = night_work->phase;
  auto *methods = native_field<std::uintptr_t *>(phase, 0);
  std::byte *machine = night_work_machine();

  // 갱신 전에 길을 잡는다. 홀수 상태(9 반영 포함)는 같은 갱신 안에서 바로 돌기 때문이다.
  if (auto *state = native_field<std::byte *>(machine, 0x30)) {
    const int id = native_field<int>(state, 8), step = native_field<int>(state, 0x20);
    if (id != night_work->last_state || step != night_work->last_step)
      log_trait(std::format(L"야간 평정: 상태 {} 하위 {}", id, step));
    night_work->last_state = id;
    night_work->last_step = step;

    if (id < 8) {
      force_work_state(machine, 8);
    } else if (id == 8 && step == 0) {
      native_field<int>(state, 0x20) = 1; // 하위 0 은 조건 검사다. 못 넘으면 원본은 9(반영 1726190)로 간다
    } else if (id == 8 && step == 2 && night_work->shown_frames < 10 && ++night_work->shown_frames == 10) {
      auto *sm = native_field<std::byte *>(native_field<std::byte *>(phase, 0x488), 8);
      if (void *window = native_field<void *>(native_field<std::byte *>(sm, 0x58), 0x50);
          window && same_council_world(*council_room))
        preload_night_work_orders(window);
      else
        --night_work->shown_frames;
    } else if (id == 8 && step >= 4 && !night_work->applied && !night_work->stale) {
      // 장수가 잠시 바뀌었더라도 원래 판과 주인공, 도시, 세력이 모두 같을 때만 옮긴다.
      std::uint64_t now = 0;
      {
        std::lock_guard lock(native_ui_mutex);
        now = game_publication.epoch;
      }

      if (same_council_world(*council_room) &&
          native_field<void *>(council_room->protagonist, 0x20) == night_work->city &&
          native_field<void *>(council_room->protagonist, 0x18) == night_work->force) {
        apply_night_work_orders();
      } else {
        log_trait(std::format(L"야간 평정: 판 또는 소속 변경({} → {}), 임무 반영을 건너뜀", night_work->epoch, now));
      }

      night_work->stale = now != night_work->epoch || !night_work->applied;
      force_work_state(machine, 10);
    } else if (id == 9) {
      force_work_state(machine, 10);
    }
  }

  reinterpret_cast<void (*)(void *, int, void *, void *)>(methods[6])(phase, 0, native_field<void *>(app, 0x190), app);
  if (native_field<int>(phase, 8) != 0x7FFFFFFD)
    return;

  reinterpret_cast<void (*)(void *, void *, void *)>(methods[3])(phase, native_field<void *>(app, 0x190), app);
  reinterpret_cast<void (*)(void *, int)>(methods[0])(phase, 1);
  const bool applied = night_work->applied;
  const bool stale = night_work->stale;
  log_trait(std::format(L"야간 평정: 끝, 반영 {}", applied));
  night_work.reset();

  // 세션이 바뀌면 모드 쪽 닫기 요청은 세션 검사에서 거절된다. 여기서 직접 방을 닫는다.
  if (stale)
    close_council_room();
  dispatch_mod_event(Event::NightWorkClosed, applied ? 1 : 0);
}

// 분기 임무 공적(야간 정산, docs/research/night-work-decide.md 「정산」). 원본 분기 평가(1C80A90)는 실적 합
// (+0xFA·+0xFC·+0xFE, 부호 있는 16비트 셋)으로 1759CA0(장수, 이유 0x37~0x3A, …)를 불러 공적(+0x100)을 준다.
// 밤에는 우수 가산이 없는 갈래(0x39, 성문 0x3A)로 이미 정산한 합을 넘는 몫만 준다. 분기 말에는 모드가 그만큼 뺀다.
std::byte *duty_officer(std::uint64_t id) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  return root && id >= 1 && id < 0x1450 ? native_field<std::byte *>(root, 0x21BDF0 + id * 8) : nullptr;
}

int duty_total(std::byte *officer) {
  return native_field<std::int16_t>(officer, 0xFA) + native_field<std::int16_t>(officer, 0xFC) +
         native_field<std::int16_t>(officer, 0xFE);
}

std::int64_t duty_merit(std::uint64_t id, std::int64_t argument) {
  auto *officer = duty_officer(id);
  if (!officer || argument < 0)
    return -1;

  const int mode = static_cast<int>(argument & 3);
  const auto value = static_cast<int>(std::min<std::int64_t>(argument >> 2, 0xFFFF));
  const auto duty = native_field<std::uint8_t>(officer, 0xF8);
  auto &merit = native_field<std::uint16_t>(officer, 0x100);
  if (mode == 0)
    return (std::int64_t{duty} << 16) | std::clamp(duty_total(officer), 0, 0xFFFF);

  if (mode == 2) {
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x16F6210)(officer, -value); // 0 아래는 0 으로 자른다
    return 0;
  }

  if (mode != 1)
    return -1;

  const int gain = duty_total(officer) - value;
  if (duty < 1 || duty > 5 || gain <= 0)
    return 0;

  // 늘어난 몫만 세도록 실적 칸을 잠깐 [몫, 0, 0] 으로 두고 원본 계산을 부른 뒤 되돌린다.
  std::int16_t kept[3];
  std::memcpy(kept, officer + 0xFA, sizeof(kept));
  const std::int16_t only[3]{static_cast<std::int16_t>(gain), 0, 0};
  std::memcpy(officer + 0xFA, only, sizeof(only));
  const auto before = merit;
  reinterpret_cast<void (*)(void *, int, std::uint8_t, int, std::int64_t, void *, std::uint8_t, int)>(
      native_ui_module + 0x1759CA0)(officer, duty == 5 ? 0x3A : 0x39, 0, 1, 0, nullptr, 0, 0);

  std::memcpy(officer + 0xFA, kept, sizeof(kept));
  return std::max(0, merit - before);
}

// 야간 평정실 명령 메뉴의 「진행」(docs/research/night-work-decide.md 「진행」). 원본 갱신(19798F0)은 진행 단추 P 의 눌림 표시
// (+0x1F0)를 보고 평정을 끝낼지 묻는다(「예」면 평정 상태를 통째로 끝내 임무명령 창을 열 자리가 없다). 야간에는 갱신 전에
// 눌림을 가로채 메뉴를 거두고 임무명령 창을 연다. 오른쪽 단추도 이 단추의 단축 입력이라 그대로 두면 한 번에 방이 닫혀
// 새벽이 됐다(12-09). 오른쪽 단추에서 온 눌림은 지우고 아무것도 하지 않는다.
void council_command_exit(void *state, void *b, void *c, void *d); // council_room_ui.inl
constexpr std::uint64_t council_right_button_window_ms = 500;

void leave_council_menu_for_work(void *state) {
  council_command_exit(state, nullptr, nullptr, nullptr);
  const auto opened = open_night_work();
  log_trait(std::format(L"야간 평정: 진행 → 임무명령 {}", opened));
  if (opened != 0)
    close_council_room();
}

// 출진 확정(194D3D0)은 부대에 든 장수의 +0x320 비트 1(이번 달 행동 끝)을 켠다. 주인공이 직접 나갔으면 원본 갱신이
// 이 비트를 보고(1979B77) 「진행」 없이 평정을 끝내 임무명령 창이 빠진다. 그 전에 「진행」과 같은 길로 보낸다.
// 출진한 뒤의 저장을 불러와 방을 다시 열었을 때도 같다. 태수·군사가 아니게 됐으면 open_night_work 가 거절해 방이 닫힌다.
bool protagonist_marched_from_council() {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  auto *me = root ? native_field<std::byte *>(root, 0xE0) : nullptr;
  return me && (native_field<std::uint32_t>(me, 0x320) & 2);
}

bool council_menu_proceed(void *state) {
  if (protagonist_marched_from_council()) {
    if (native_ui_session.frames.empty()) // 모드 창이 떠 있으면 닫힐 때까지 기다린다
      leave_council_menu_for_work(state);
    return true;
  }

  void *owner = native_field<void *>(native_field<void *>(native_field<void *>(state, 0x18), 0), 0x60);
  void *bar = owner ? native_field<void *>(owner, 0x10) : nullptr;
  void *button = bar ? native_field<void *>(bar, 0x1B0) : nullptr;
  if (!button || !native_field<std::uint8_t>(button, 0x1F0))
    return false;

  native_field<std::uint8_t>(button, 0x1F0) = 0;
  void *global_ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
  if (void *lines = global_ui ? native_field<void *>(global_ui, 0x10) : nullptr)
    if (void *line = native_field<void *>(lines, 0x1A0 + native_field<int>(lines, 0x21C) * 8))
      native_field<std::uint8_t>(line, 0x3D8) = 0;
  if (council_room->right_button_tick &&
      GetTickCount64() - council_room->right_button_tick < council_right_button_window_ms)
    return true; // 오른쪽 단추: 진행하지 않는다

  leave_council_menu_for_work(state);
  return true;
}

// 19D2A30(진행 단추, 명령 번호): 평정 명령은 모두 이리로 모여 하위 상태로 바뀐다. 야간 평정실에서는 출진(0x16)·
// 모의 출진(0x2F)·외교(0x1F~0x27)를 막는다. 비책·기법·건설은 모드 메뉴라 모드가 흐리게 한다.
ui_detail::Hook council_command_run_hook{};

bool council_march_blocked() {
  if (auto module = GetModuleHandleW(L"S8.Pungun.Soul.dll"))
    if (auto blocked = reinterpret_cast<int (*)()>(GetProcAddress(module, "SoulMarchBlockedV1")))
      return blocked() != 0;
  return false;
}

std::uint64_t council_command_run(void *button, std::uint32_t command, void *c, void *d) {
  const bool withdrawn = command == 0x16 && council_march_blocked();
  if (withdrawn || (council_room && council_room->command_menu &&
      (((command == 0x16 || command == 0x2F) && !council_room->sortie_allowed) ||
        (command >= 0x1F && command <= 0x27)))) {
    log_trait(withdrawn ? L"간언 수용으로 이번 평정 출진 제한" : std::format(L"야간 평정: 막은 명령 {:#x}", command));
    // 누른 쪽이 메뉴를 잠가 두고 상태가 바뀌기를 기다린다. 원본 「진행 → 아니오」처럼 줄 표시를 풀고 초점을 돌려준다.
    void *global_ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
    if (void *lines = global_ui ? native_field<void *>(global_ui, 0x10) : nullptr)
      if (void *line = native_field<void *>(lines, 0x1A0 + native_field<int>(lines, 0x21C) * 8))
        native_field<std::uint8_t>(line, 0x3D8) = 0;
    if (global_ui)
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1D082A0)(global_ui);

    return 0;
  }

  const auto result = reinterpret_cast<std::uint64_t (*)(void *, std::uint32_t, void *, void *)>(
      council_command_run_hook.original)(button, command, c, d);
  if (council_room && council_room->command_menu)
    log_trait(std::format(L"야간 평정: 명령 {:#x} 결과 {} 눌림 {}", command, result,
                          button ? native_field<std::uint8_t>(button, 0x1F0) : 255));
  return result;
}
