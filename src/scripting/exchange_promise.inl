// 낮 교류(교류 주 명령 상태 5, 함수표 0x2699AF0) 명령띠의 모드 단추 「약속」.
// 조사: docs/research/exchange-command-button.md.
// - 명령띠 싱글톤 [0x2E99460]. 칸별 명령 번호 W 는 u16 [싱글톤+0x50+2*칸], 원본 후보는 0x8E~0x95, 빈 칸은 0xFFFF.
// - 모드 칸의 W 는 0xA4. 진입의 사용 가능 루프가 W<=0xA5 만 돌고 0x18768B0 은 W>0x9E 를 늘 사용 가능으로 본다.
// - 눌리면 원본이 [배치+0x1A8] = (W+0x72)&0xFF = 0x16 을 쓰고, 갱신 0x1865800 의 분배는 0x10 을 넘는 값을
//   기본 갈래로 보내 지우기만 한다. 그래서 원본을 부르기 전에 그 값을 읽는다.
// - 교류 상대 장수 객체는 [S+0x60](S=[[상태+0x18]]). 번호는 장수 표(뿌리+0x21BDF0)에서 같은 객체를 찾아 얻는다
//   (u16 [객체+0x2E] 는 번호가 아니었다: 뇌동이 형도영으로 나옴).
// 눌림은 모드에 PlayerReady(Exchange)로 알린다. 교류 화면에 있는 동안 모드가 RequestPlayerReady 하면 다음 갱신에서 답한다.

constexpr std::uint16_t exchange_promise_command = 0xA4;
constexpr std::uint8_t exchange_promise_pressed = (exchange_promise_command + 0x72) & 0xFF;
// 단추 바탕 설정은 원본 「대련」 그림 번호(0xA42)로 하고, 모드가 그림을 주면 그 위에 상태별 그림 여섯 장을 얹는다.
std::atomic<bool> exchange_promise_enabled{false};
// 상태별 그림(G1T). 0x1669970 은 판 [단추+0x148] 의 0x29, 0x2B … 0x33 칸에 번호 +0~+5 를 붙인다.
// 모드가 준 바이트는 받기만 하고, 불러오기는 게임 스레드(배치 훅)에서 한다.
std::mutex exchange_promise_picture_mutex;
std::vector<std::vector<std::byte>> exchange_promise_pictures;
std::vector<void *> exchange_promise_atlases;

void *load_turning_point_picture(const std::vector<std::byte> &picture);
// 이번 달에 이미 약속을 잡았으면 모드가 켠다. 켜져 있으면 단추를 원본 비활성으로 둔다(달에 한 명, 같은 장수에게 두 번 안 됨).
std::atomic<bool> exchange_promise_blocked{false};
// 교류 화면이 떠 있는 동안 깃발이 바뀌면 다음 갱신에서 단추에 다시 적용한다.
std::atomic<bool> exchange_promise_dirty{false};
std::atomic<void *> exchange_live_state{nullptr};
std::atomic<std::uint64_t> exchange_live_tick{0};
std::atomic<std::uint64_t> exchange_portraits_until{0};
bool exchange_portrait_done[2]{}; // 교류 갱신 스레드에서만 쓴다 // 사건 장면 뒤 초상 되살리기를 이 시각까지 시도

// 1D122D0 reads the current resource name from each drawable and reuses
// that name when the command bar is refilled. Leaving two promise resources
// on seven panes aliases the normal and disabled art of the next command.
struct PromisePictureBinding {
  void *drawable;
  void *original;
  void *replacement;
};

constexpr int promise_panes[]{0x29, 0x2B, 0x2D, 0x2F, 0x31, 0x33, 0x34};
std::vector<PromisePictureBinding> promise_bindings; // UI thread, both rows

void *promise_drawable(void *button, int index) {
  auto **panes = native_field<void **>(button, 0x148);
  void *pane = panes && native_field<int>(button, 0x150) > index ? panes[index] : nullptr;
  if (!pane || native_field<std::uint8_t>(pane, 0x112) != 1)
    return nullptr;

  auto *table = native_field<std::uintptr_t *>(pane, 0);
  return reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(pane, 0, 0);
}

void *promise_resource(void *drawable) {
  auto *table = native_field<std::uintptr_t *>(drawable, 0);
  return reinterpret_cast<void *(*)(void *)>(table[0])(drawable);
}

void set_promise_resource(void *drawable, void *resource) {
  auto *table = native_field<std::uintptr_t *>(drawable, 0);
  reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, resource);
}

// 제목 그림(put_header_lettering)과 같은 방식: 판의 그릴 것에 우리 그림 자원을 꽂는다. 그림은 판을 가득 채운다.
void put_exchange_promise_pictures(void *button) {
  std::lock_guard lock(exchange_promise_picture_mutex);
  if (exchange_promise_atlases.empty())
    for (const auto &picture : exchange_promise_pictures)
      exchange_promise_atlases.push_back(load_turning_point_picture(picture));
  void *holder = native_field<void *>(button, 0x98);
  auto **panes = native_field<void **>(button, 0x148);
  if (!holder || !panes)
    return;

  // 0x29~0x33 은 상태 0~5, 0x34 는 비활성 때 보이는 판이다. 이 화면의 자원 목록(문맥 +0xB8)은 23칸이 꽉 차서 빈 칸이 둘뿐이다(12-06 확인).
  // 켜짐에는 상태 0(금색)·1/2/4(빛남)만, 막힘에는 상태 3(은색)·5(어두움)만 보이므로 자원 둘을 막힘에 따라 바꿔 끼운다.
  // 0xAADB20 은 이미 있는 이름이면 그 자원의 그림 설명만 새 그림으로 바꾼다.
  const bool blocked = exchange_promise_blocked.load(std::memory_order_acquire);
  const std::size_t pictures[2]{blocked ? 3u : 0u, blocked ? 5u : 1u};
  if (exchange_promise_atlases.size() < 6)
    return;

  void *resources[2]{};
  for (std::size_t kind = 0; kind < 2; ++kind) {
    void *atlas = exchange_promise_atlases[pictures[kind]];
    if (!atlas)
      return;

    char name[32];
    std::snprintf(name, sizeof name, "s8_exchange_promise_%zu", kind);
    resources[kind] = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        native_field<void *>(holder, 0x10), name, static_cast<std::byte *>(atlas) + 0x28, 1);
    if (!resources[kind])
      return;
  }

  constexpr std::size_t kind_by_pane[]{0, 1, 1, 0, 1, 1, 1};
  for (std::size_t slot = 0; slot < std::size(promise_panes); ++slot) {
    const int index = promise_panes[slot];
    auto *drawable = promise_drawable(button, index);
    if (!drawable)
      continue;

    auto *original = promise_resource(drawable);
    if (!original)
      continue;

    auto *replacement = resources[kind_by_pane[slot]];
    auto saved = std::find_if(promise_bindings.begin(), promise_bindings.end(),
                              [drawable](const auto &entry) { return entry.drawable == drawable; });
    if (saved == promise_bindings.end())
      promise_bindings.push_back({drawable, original, replacement});
    else
      saved->replacement = replacement;
    set_promise_resource(drawable, replacement);
  }
}

std::atomic<std::uint16_t> exchange_rival{0};

std::uint16_t officer_number(void *officer) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || !officer)
    return 0;

  for (std::uint16_t id = 1; id < 0x1450; ++id)
    if (native_field<void *>(root, 0x21BDF0 + static_cast<std::size_t>(id) * 8) == officer)
      return id;
  return 0;
}

void *exchange_bar() { return *reinterpret_cast<void **>(native_ui_module + 0x2E99460); }

// 교류 후보(0x8E~0x95)가 하나라도 있는 띠만 교류 명령띠로 본다. 같은 싱글톤을 다른 화면도 쓴다.
bool exchange_bar_is_exchange(void *bar) {
  for (int column = 0; column < 7; ++column)
    if (const auto w = native_field<std::uint16_t>(bar, 0x50 + 2 * column); w >= 0x8E && w <= 0x95)
      return true;
  return false;
}

// 명령띠는 두 줄 객체([holder+0x1A0], [holder+0x1A8])를 함께 채운다(0x167B540). 같은 칸 단추를 두 줄 모두 손본다.
constexpr std::size_t exchange_rows[]{0x1A0, 0x1A8};

void *exchange_row(void *bar, std::size_t row) {
  void *holder = bar ? native_field<void *>(bar, 0x10) : nullptr;
  return holder ? native_field<void *>(holder, row) : nullptr;
}

void restore_promise_pictures() {
  if (promise_bindings.empty())
    return;

  // Resolve live panes again. Never write through a saved drawable after a layout change.
  auto *bar = exchange_bar();
  unsigned restored = 0;

  for (auto offset : exchange_rows) {
    auto *row = exchange_row(bar, offset);
    for (int column = 0; row && column < 7; ++column) {
      auto *button = native_field<void *>(row, 0x1D8 + 8 * column);
      if (!button)
        continue;

      for (int index : promise_panes) {
        auto *drawable = promise_drawable(button, index);
        if (!drawable)
          continue;

        for (const auto &saved : promise_bindings)
          if (saved.drawable == drawable && promise_resource(drawable) == saved.replacement) {
            set_promise_resource(drawable, saved.original);
            ++restored;
            break;
          }
      }
    }
  }

  log_trait(std::format(L"교류 약속 그림 복원 {}/{}", restored, promise_bindings.size()));
  promise_bindings.clear();
}

std::uint64_t native_exchange_exit(void *state, void *b, void *c, void *d) {
  restore_promise_pictures();
  return reinterpret_cast<decltype(&native_exchange_exit)>(exchange_exit_hook.original)(state, b, c, d);
}

// 사용 가능 여부(+0x110: [단추+0x40] 의 4번 비트)를 정하고 새 그림을 얹는다. 막힌 달에는 원본 비활성이다.
void apply_exchange_promise_button(void *button) {
  auto *vtable = native_field<std::uintptr_t *>(button, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button,
      !exchange_promise_blocked.load(std::memory_order_acquire));
  put_exchange_promise_pictures(button);
}

// 비활성 단추는 원본이 갱신 중에 판 그림을 원본 번호로 다시 묶는다. 막힌 동안은 갱신마다 새 그림을 다시 얹는다.
void keep_exchange_promise_pictures() {
  void *bar = exchange_bar();
  if (!bar)
    return;
  for (int column = 0; column < 7; ++column)
    if (native_field<std::uint16_t>(bar, 0x50 + 2 * column) == exchange_promise_command)
      for (const auto offset : exchange_rows)
        if (void *row = exchange_row(bar, offset))
          if (void *button = native_field<void *>(row, 0x1D8 + 8 * column))
            put_exchange_promise_pictures(button);
}

void show_exchange_promise_button() {
  void *bar = exchange_bar();
  if (!bar || !exchange_promise_enabled.load(std::memory_order_acquire) || !exchange_bar_is_exchange(bar))
    return;

  void *first = exchange_row(bar, exchange_rows[0]);
  if (!first)
    return;

  int column = -1;
  for (int c = 0; c < 7 && column < 0; ++c)
    if (native_field<std::uint16_t>(bar, 0x50 + 2 * c) == exchange_promise_command)
      column = c;

  for (int c = 0; c < 7 && column < 0; ++c) {
    void *button = native_field<void *>(first, 0x1D8 + 8 * c);
    if (button && native_field<std::uint16_t>(bar, 0x50 + 2 * c) == 0xFFFF &&
        (native_field<std::uint32_t>(button, 0x40) & 8))
      column = c;
  }

  if (column < 0) {
    log_trait(L"교류 약속 단추: 빈 칸이 없습니다");
    return;
  }

  native_field<std::uint16_t>(bar, 0x50 + 2 * column) = exchange_promise_command;
  for (std::size_t r = 0; r < std::size(exchange_rows); ++r) {
    void *row = exchange_row(bar, exchange_rows[r]);
    void *button = row ? native_field<void *>(row, 0x1D8 + 8 * column) : nullptr;
    if (!button)
      continue;

    auto *vtable = native_field<std::uintptr_t *>(button, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, true);
    native_field<std::uint32_t>(button, 0x40) &= ~8u;

    // 원본 그림 묶기(0x1669970)는 부르지 않는다. 그 호출이 잡은 그림 묶음(070_kouryu_txt) 참조는 화면을 닫아도
    // 풀리지 않아 열 때마다 12씩 쌓였고, 분기 첫 달 개인 단계가 도시 그림 묶음을 다시 부르지 않아 검은 화면에
    // 갇혔다(12-06 확인). 상태 판 그림은 put_exchange_promise_pictures 가 모두 덮는다.
    apply_exchange_promise_button(button);
  }

  // 진입은 배치 뒤에 칸마다 사용 가능 여부를 다시 적용하므로, 첫 갱신에서 한 번 더 맞춘다.
  exchange_promise_dirty.store(true, std::memory_order_release);
}

// 지금 떠 있는 「약속」 단추(두 줄)의 사용 가능 여부와 그림을 다시 맞춘다.
void apply_exchange_promise_usable() {
  void *bar = exchange_bar();
  if (!bar)
    return;
  for (int column = 0; column < 7; ++column)
    if (native_field<std::uint16_t>(bar, 0x50 + 2 * column) == exchange_promise_command)
      for (const auto offset : exchange_rows)
        if (void *row = exchange_row(bar, offset))
          if (void *button = native_field<void *>(row, 0x1D8 + 8 * column))
            apply_exchange_promise_button(button);
}



// Rebuild once after the entrance animation, when the final button states are known.
bool exchange_focus_pending = false;

void native_exchange_bar_layout(void *layout) {
  restore_promise_pictures();
  exchange_focus_pending = true;
  reinterpret_cast<void (*)(void *)>(exchange_bar_layout_hook.original)(layout);
  show_exchange_promise_button();
}

// 교류 주 상태가 방금까지 갱신되고 있었으면 그 상태(사건 장면 앞뒤로 초상을 숨기고 되살리는 데 쓴다).
void *recent_exchange_state() {
  // 즉석 주연 대사(교류 대화 창이 위에 있는 동안은 주 상태 갱신이 멈춘다)까지 기다릴 수 있게 1분을 둔다.
  // 그 사이 교류를 나갔으면 함수표(0x2699AF0)가 달라져 있다.
  void *state = exchange_live_state.load(std::memory_order_acquire);
  if (!state || GetTickCount64() - exchange_live_tick.load(std::memory_order_acquire) > 60000)
    return nullptr;

  const auto table = read_native<std::uintptr_t>(state).value_or(0);
  return table == native_ui_module + 0x2699AF0 ? state : nullptr;
}

void request_exchange_portraits() {
  exchange_portrait_done[0] = exchange_portrait_done[1] = false;
  exchange_portraits_until.store(GetTickCount64() + 3000, std::memory_order_release);
}

// 사건 장면(0x1B42700)이 교류 초상 그림을 비운다. 교류 들어옴(0x1865BC0 꼬리)처럼 그림을 다시 지정하고, 초상이
// 숨은 상태(2)가 되면 들여보낸다(왼쪽 주인공 동작 0, 오른쪽 상대 동작 2). 나가는 동작이 끝나기 전에는 들이지 못해
// 갱신마다 다시 본다.
void restore_exchange_portraits(std::byte *shared) {
  const auto until = exchange_portraits_until.load(std::memory_order_acquire);
  if (!until)
    return;

  if (GetTickCount64() > until) {
    exchange_portraits_until.store(0, std::memory_order_release);
    return;
  }

  auto *portraits = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x350A4B8), 0);
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0); // 게임 뿌리, +0xE0 주인공
  if (!portraits || !root || !shared)
    return;

  void *const people[2] = {native_field<void *>(root, 0xE0), native_field<void *>(shared, 0x60)};
  bool done = true;

  for (int side = 0; side < 2; ++side) {
    if (exchange_portrait_done[side] || !people[side])
      continue;

    done = false;
    auto *holder = native_field<std::byte *>(portraits, side * 8);
    auto *picture = holder ? native_field<std::byte *>(holder, 0x1A0) : nullptr;
    const int state = native_field<int>(portraits, 0x10 + side * 4);

    if (!picture) {
      // 장면 바꿈(제어 8)을 거치면 칸이 사라진다. 원작 장면 실행기 뒤처리(0x15751D0)처럼 칸째 다시 만든다.
      reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0x168AEC0)(portraits, side, people[side]);
      continue;
    }

    if (state == 1) // 나가거나 들어오는 동작 중
      continue;

    // 번호가 같아도 장면이 그림 자원을 내렸을 수 있어 늘 다시 지정한다.
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x168C8B0)(picture);
    reinterpret_cast<void (*)(void *, unsigned, unsigned)>(native_ui_module + 0x1693B50)(
        picture, native_field<std::uint16_t>(people[side], 0x2E), 1);
    reinterpret_cast<void (*)(void *, int, int, int, int)>(native_ui_module + 0x168CA70)(portraits, side,
        side * 2, 0, 1);
    exchange_portrait_done[side] = true;
  }

  if (done)
    exchange_portraits_until.store(0, std::memory_order_release);
}

void raise_exchange_ready() {
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  dispatch_personal_activity(Event::PlayerReady, 0, static_cast<int>(PlayerReadyPlace::Exchange), epoch);
}

// CommunicateUIMainLayout::update (187AE10) handles both Escape and RMB
// independently of the exit button. Give it the entire release frame first.
// Do not carry a press from a dialog, another character or the previous screen.
struct ExchangeCancel {
  void *owner = nullptr;
  std::uint64_t tick = 0;
  bool armed = false, down = false, released = false;

  bool missed(void *state, std::uint64_t now, bool held) {
    if (owner != state || now - tick > 250)
      *this = {state};
    tick = now;
    if (!armed) {
      armed = !held;
      return false;
    }

    const bool retry = released && !held;
    released = down && !held;
    down = held;

    return retry;
  }
};

// 167D010 rebuilds the command row's directional links (167D260, 1EE2930)
// and activates it. Preserve an existing command, but do not start on Exit
// just because the shared row had it selected on a previous screen.
void refresh_exchange_focus(void *bar, void *input, void *layout) {
  const auto index = native_field<unsigned>(bar, 0x21C);
  if (index >= std::size(exchange_rows) || native_field<std::uint8_t>(bar, 0x225) ||
      native_field<std::uint8_t>(bar, 0x227) || exchange_promise_dirty.load(std::memory_order_acquire))
    return;

  void *row = native_field<void *>(bar, exchange_rows[index]);
  if (!row || native_field<std::uintptr_t>(row, 0) != native_ui_module + 0x25FF528 ||
      (native_field<unsigned>(row, 0x40) & 3) != 3 || native_field<std::uint8_t>(row, 0x3D8))
    return;

  void *focus = native_field<void *>(input, 0x5C0);
  if (focus && focus != layout && focus != row && focus != native_field<void *>(bar, exchange_rows[1 - index]) &&
      focus != native_field<void *>(bar, 0x1B8))
    return; // SystemMenu, a child window, or a different active layout.

  void *selected = native_field<void *>(row, 0x1C0);
  void *first = nullptr;
  unsigned choices = 0;

  for (unsigned column = 0; column < 7; ++column) {
    void *button = native_field<void *>(row, 0x1D8 + 8 * column);
    if (button && (native_field<unsigned>(button, 0x40) & 0xF) == 7) {
      ++choices;
      if (!first || selected == button)
        first = button;
    }
  }

  if (!first)
    return;

  exchange_focus_pending = false;
  auto *methods = native_field<std::uintptr_t *>(row, 0);

  const auto links = [row] {
    return (native_field<std::uintptr_t>(row, 0x1B0) - native_field<std::uintptr_t>(row, 0x1A8)) / 24;
  };

  const auto before = links();
  reinterpret_cast<void (*)(void *, bool)>(methods[0x238 / 8])(row, false);
  const bool active = native_field<void *>(input, 0x5C0) == row;
  if (active && first != selected && native_field<int>(input, 0x550) == 1)
    reinterpret_cast<void (*)(void *, void *)>(methods[0x288 / 8])(row, first);
  log_trait(std::format(L"교류 명령띠: 줄 {} 사용 가능 {} 이동 {}→{} 초점 {}→{} 퇴장 선택 {}", index,
                        choices, before, links(), focus == row, active, selected == native_field<void *>(bar, 0x1B8)));
}

bool exchange_cancel_held(void *input) {
  if (back_held())
    return true;
  if (native_field<int>(input, 0x550) != 1)
    return false;

  auto *pad = reinterpret_cast<void *(*)()>(native_ui_module + 0xCFCA0)();
  const unsigned current = native_field<unsigned>(pad, 0);
  const unsigned cancel = native_field<int>(input, 0x5F8) ? 4u : 5u;

  return current < 2 && (native_field<unsigned>(pad, 8 + current * 4) & (1u << cancel));
}

bool update_exchange_input(void *state, std::byte *shared, void *layout) {
  static ExchangeCancel cancel;
  const auto reset = [] {
    cancel = {};
    return false;
  };

  // 설정창을 닫은 키를 교류의 누락된 퇴장 입력으로 재처리하지 않는다.
  if (palette_blocks_input())
    return reset();

  const bool promise = exchange_promise_enabled.load(std::memory_order_acquire);
  if ((!promise && !last_night_council_epoch) || council_room || native_canvas || !native_ui_session.frames.empty() ||
      native_ui_session.text_input_open || !layout ||
      native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x269B438 ||
      native_field<void *>(shared, 0x38) != state || native_field<std::uint8_t>(shared, 0x71) ||
      native_field<std::uint8_t>(layout, 0x1A8) != 0xFF)
    return reset();

  auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  const auto count = native_field<std::size_t>(manager, 0x10);
  auto **stack = native_field<void **>(manager, 0x20);
  auto *frame = exchange_bar();
  auto *bar = frame ? native_field<void *>(frame, 0x10) : nullptr;
  if (!count || native_field<std::size_t>(manager, 0x30) ||
      std::strcmp(static_cast<const char *>(stack[count - 1]) + 0x71, "CommunicatePhaseGameState") ||
      !bar || native_field<int>(bar, 0x218) != 0x10 || !(native_field<std::uint32_t>(bar, 0x40) & 1) ||
      (native_field<std::uint32_t>(frame, 0x4C) & 0x1BFu))
    return reset();

  DWORD pid = 0;
  GetWindowThreadProcessId(GetForegroundWindow(), &pid);
  if (pid != GetCurrentProcessId())
    return reset();

  auto *input = canvas_input();
  if (exchange_focus_pending && promise)
    refresh_exchange_focus(bar, input, layout);
  if (!cancel.missed(state, GetTickCount64(), exchange_cancel_held(input)))
    return false;

  if (!promise) {
    std::lock_guard lock(native_ui_mutex);
    if (game_publication.epoch != last_night_council_epoch)
      return reset();
  }

  auto *fade = reinterpret_cast<void *(*)()>(native_ui_module + 0xF740)();
  const auto level = native_field<unsigned>(fade, 8);
  const auto busy = native_field<unsigned>(input, 0x578);
  const auto capture = native_field<std::uint8_t>(input, 0x604);
  log_trait(std::format(L"교류 취소 보완: 화면 {} 입력 {} 캡처 {} 방식 {}", level, busy, capture,
                        native_field<int>(input, 0x550)));

  void *focus = native_field<void *>(input, 0x5C0);
  if (level <= 1 || level == 4 || busy || capture ||
      (focus && focus != layout && focus != native_field<void *>(bar, 0x1B8) &&
       focus != native_field<void *>(bar, 0x1A0) && focus != native_field<void *>(bar, 0x1A8)))
    return reset();

  // Same state 5 -> 22 and input consumption as 187AF85. This destroys state.
  cancel = {};
  exchange_live_state.store(nullptr, std::memory_order_release);
  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0xECA90)(shared + 8, 22);
  reinterpret_cast<void (*)()>(native_ui_module + 0x17EE130)();

  return true;
}

std::uint64_t native_exchange_update(void *state, void *second, void *third, void *fourth) {
  using Update = std::uint64_t (*)(void *, void *, void *, void *);
  exchange_live_state.store(state, std::memory_order_release);
  exchange_live_tick.store(GetTickCount64(), std::memory_order_release);
  bool pressed = false;
  void **holder = native_field<void **>(state, 0x18);
  auto *shared = holder ? static_cast<std::byte *>(*holder) : nullptr;

  if (shared && native_field<std::uint8_t>(shared, 0x71) == 0) {
    void *x = native_field<void *>(shared, 0x58);
    void *layout = x ? native_field<void *>(x, 0x20) : nullptr;
    if (update_exchange_input(state, shared, layout))
      return 0;

    if (layout && native_field<std::uint8_t>(layout, 0x1A8) == exchange_promise_pressed &&
        exchange_promise_enabled.load(std::memory_order_acquire) &&
        !exchange_promise_blocked.load(std::memory_order_acquire)) {
      void *rival = native_field<void *>(shared, 0x60);
      exchange_rival.store(officer_number(rival), std::memory_order_release);
      pressed = true;
    }
  }

  const auto result = reinterpret_cast<Update>(exchange_update_hook.original)(state, second, third, fourth);
  restore_exchange_portraits(shared);
  if (exchange_promise_dirty.exchange(false, std::memory_order_acq_rel))
    apply_exchange_promise_usable();
  else if (exchange_promise_blocked.load(std::memory_order_acquire) &&
    exchange_promise_enabled.load(std::memory_order_acquire))
    keep_exchange_promise_pictures();
  if (!ensure_application())
    return result;

  flush_present(); // 기증이 받아들여졌으면 PresentCompleted(personal_activity_services.inl)
  if (pressed) {
    player_ready_requested.store(false, std::memory_order_release);
    raise_exchange_ready();
  } else if (player_ready_requested.exchange(false, std::memory_order_acq_rel)) {
    // 교류 화면에 있는 동안의 요청은 교류 흐름(고르기 창을 닫은 뒤 등)의 것이다.
    raise_exchange_ready();
  }

  return result;
}

// ExchangeCommand: argument 0 은 지금 교류 상대 번호(없으면 0), 1 은 단추 켜기, 2 는 끄기,
// 3 은 말투(target = 말하는 쪽 | 듣는 쪽 << 16): 원본 대사 분기와 같은 0x1799DD0, 0 하대·1 공대·2 대등.
// 5 는 막음(target 1 막기, 0 풀기): 이번 달 약속이 이미 있으면 단추를 비활성으로.
// 4 는 단추 그림: data = {u32 크기, G1T} 여섯 개(상태 0~5).
std::int64_t exchange_command(std::uint64_t target, std::int64_t argument, const void *data, std::uint32_t bytes) {
  if (argument == 5) {
    exchange_promise_blocked.store(target != 0, std::memory_order_release);
    exchange_promise_dirty.store(true, std::memory_order_release);
    return 0;
  }

  if (argument == 4) {
    std::vector<std::vector<std::byte>> pictures;
    const auto *cursor = static_cast<const std::byte *>(data), *end = cursor + bytes;

    while (data && cursor + 4 <= end && pictures.size() < 6) {
      std::uint32_t size;
      std::memcpy(&size, cursor, 4);
      cursor += 4;
      if (size < 8 || size > static_cast<std::size_t>(end - cursor) || std::memcmp(cursor, "GT1G", 4) != 0)
        return static_cast<std::int64_t>(Status::InvalidApi);

      pictures.emplace_back(cursor, cursor + size);
      cursor += size;
    }

    if (pictures.size() != 6 || cursor != end)
      return static_cast<std::int64_t>(Status::InvalidApi);

    std::lock_guard lock(exchange_promise_picture_mutex);
    if (!exchange_promise_atlases.empty())
      return 0; // 한 번 불러온 그림은 판이 아직 쓸 수 있어 바꾸지 않는다.

    exchange_promise_pictures = std::move(pictures);
    return 0;
  }

  if (argument == 3) {
    auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    const auto speaker = target & 0xFFFF, listener = (target >> 16) & 0xFFFF;
    if (!root || !speaker || !listener || speaker >= 0x1450 || listener >= 0x1450)
      return static_cast<std::int64_t>(Status::InvalidApi);

    void *a = native_field<void *>(root, 0x21BDF0 + speaker * 8),
        *b = native_field<void *>(root, 0x21BDF0 + listener * 8);
    if (!a || !b)
      return static_cast<std::int64_t>(Status::InvalidBinding);

    return reinterpret_cast<std::uint8_t (*)(void *, void *)>(native_ui_module + 0x1799DD0)(a, b);
  }

  if (argument == 0)
    return exchange_rival.load(std::memory_order_acquire);

  if (argument == 1 || argument == 2) {
    exchange_promise_enabled.store(argument == 1, std::memory_order_release);
    return 0;
  }

  return static_cast<std::int64_t>(Status::InvalidApi);
}
