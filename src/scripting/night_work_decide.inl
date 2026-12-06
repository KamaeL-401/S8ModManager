// Included by native_ui.cpp after council_room_ui.inl.
// 야간 평정(docs/design/Wind_Travel_Night_Facilities.md 「야간 궁성의 선행 판정」): 모드가 연 평정실 장면 안에서 원본
// 「임무명령」 창을 주인공이 태수인 도시 하나에만 띄운다. 조사: docs/research/night-work-decide.md.
// 분기 임무 단계 상태(WorkPhaseGameState)를 하나 만들어 「태수 결정(8)」부터 돌린다. 결과는 원본 반영(1726190)을 거치지
// 않고 여기서 직접 옮긴다: 1726190 은 세력 전원의 임무실적을 지우고 임명비를 다시 떼기 때문이다.

struct NightWorkDecide {
  std::byte *phase = nullptr;
  void *city = nullptr;
  bool applied = false;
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

// 창이 뜬 뒤 지금 맡은 임무(+0xF8)와 단련을 창의 명령 칸에 적고 카드에 다시 나눠 담는다. 창은 AI 제안으로 만들어지고
// 연구 모드의 대기 명령도 조립 뒤에 들어오므로, 창이 뜨고 몇 틀 뒤에 한다.
void preload_night_work_orders(void *window) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  void *force = native_field<void *>(native_field<std::byte *>(root, 0xE0), 0x18);
  for_city_officers(night_work->city, force, [](std::byte *officer, int) {
    const auto duty = native_field<std::uint8_t>(officer, 0xF8);
    native_field<std::uint8_t>(officer, 0x351) = duty >= 1 && duty <= 5 ? duty : 0;
    std::uint8_t training = 0;
    for (std::uint8_t kind = 1; kind <= 5; ++kind)
      if (native_field<std::uint32_t>(officer, 0x320) & (0x100000u << (kind - 1)))
        training = kind;
    native_field<std::uint8_t>(officer, 0x352) = native_field<std::uint8_t>(officer, 0x351) ? 0 : training;
  });
  redeal_work_orders(window);
  // 연구 모드가 나눠 담으며 자기 연구자를 기술(3)로 다시 적을 수 있다. 그 상태를 기준으로 삼아 사용자가 바꾼 것만 옮긴다.
  night_work->opened.clear();
  for_city_officers(night_work->city, force, [](std::byte *officer, int) {
    night_work->opened.emplace_back(officer, static_cast<std::uint16_t>(native_field<std::uint8_t>(officer, 0x351) |
                                                                          native_field<std::uint8_t>(officer, 0x352) << 8));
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
  if (!city || !force || native_field<void *>(city, 0x98) != me)
    return -2; // 이 도시의 태수가 아니다

  struct Tag {
    std::uint32_t kind;
    std::uint64_t zero;
  } tag{0x37, 0};
  void *heap = native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)(), 0x28);
  auto *memory = reinterpret_cast<void *(*)(void *, std::size_t, Tag *)>(native_field<std::uintptr_t *>(heap, 0)[0x28 / 8])(
      heap, 0x490, &tag);
  if (!memory)
    return -3;
  void *pair[2] = {city, force};
  night_work = NightWorkDecide{};
  night_work->city = city;
  night_work->phase = reinterpret_cast<std::byte *(*)(void *, void *)>(native_ui_module + 0x1BCDCB0)(memory, pair);
  void *app = night_app();
  auto *methods = native_field<std::uintptr_t *>(night_work->phase, 0);
  reinterpret_cast<void (*)(void *, void *, void *)>(methods[2])(night_work->phase, native_field<void *>(app, 0x190), app);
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
    } else if (id == 8 && step == 2 && ++night_work->shown_frames == 10) {
      auto *sm = native_field<std::byte *>(native_field<std::byte *>(phase, 0x488), 8);
      if (void *window = native_field<void *>(native_field<std::byte *>(sm, 0x58), 0x50))
        preload_night_work_orders(window);
    } else if (id == 8 && step >= 4 && !night_work->applied) {
      apply_night_work_orders(); // 창이 닫혔다(하위 4~6 은 원본 임명 대사). 결과를 옮기고 끝낸다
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
  log_trait(std::format(L"야간 평정: 끝, 반영 {}", applied));
  night_work.reset();
  dispatch_mod_event(Event::NightWorkClosed, applied ? 1 : 0);
}
