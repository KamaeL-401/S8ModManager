// 평정 「계략」 소분류 끝에 모드 칸 하나(난세의 암류 「비책」)를 붙인다.
// 소분류 줄(CmnCommandSubButtonListLayout)은 단추 9칸을 미리 만들어 두고(+0x1D0), 보이는 수는
// +0x264 다. 0x167F990 이 대분류마다 명령 표를 돌며 칸을 채운다. 칸의 명령 번호는 공용 표
// *(모듈+0x2E99460) 의 (대분류+6+7*방식)*9+칸 자리에 적히고, 단추를 누르면 0x621220 이 그 번호를
// 꺼내 0x19D2A30 으로 실행한다. 우리 칸의 번호는 0xFFFF 로 두고 누름 콜백에서 가로챈다.
//
// 「방침」 빌리기(구주의 번영 「건설」): 대분류는 0x1680810 이 종류 [1 인사, 2 군사, 4 계략, 3 외교, 0 방침, 5 첩보,
// 0x2E 보주] 를 차례로 돌며 권한 검사 0x1D09D70(계급, 종류, 방식)을 통과한 것만 앞에서부터 빈칸 없이 단추 칸
// (+0x1D8 + 칸*8)에 놓고, 공용 표 +0x50 + (방식*7+칸)*2 에 종류를 적는다. 0x167F990 도 같은 순서로 소분류를 채운다.
// 권한 검사를 부르는 곳은 이 둘뿐이라, 방침(종류 0)에 「건설」이 등록되어 있으면 종류 0 검사를 참으로 돌려
// 계급 없는 태수에게도 방침 단추가 생기게 한다. 그 소분류에는 원래 방침 명령 다섯(6~10)을 권한대로 켜고 끈 채 다시
// 놓고 끝에 「건설」을 붙인다. 권한 없는 명령은 꺼 두고, 눌림이 와도 실행하지 않는다.
struct CouncilCommand {
  std::atomic<int> category;
  MenuSurface surface;
  std::atomic<int> slot{-1};
  std::atomic<void *> list{nullptr};
};

CouncilCommand council_commands[]{
    {2, MenuSurface::CouncilPlot}, {1, MenuSurface::CouncilMilitary}, {-1, MenuSurface::CouncilPolicy},
    {1, MenuSurface::CouncilCampaign}};

CouncilCommand &council_policy = council_commands[2];
// council_commands[3]: 「군사」 소분류의 두 번째 모드 칸(바람이 가는 길 「전역」). 기법 다음에 붙는다.
// 외교 소분류는 원본 명령 9칸이 꽉 차 붙일 수 없다(12-09 게임에서 확인).
constexpr std::uint16_t council_policy_kind = 0;
constexpr std::uint16_t council_policy_works[]{6, 7, 8, 9, 10};
// 방침 소분류 칸마다 원래 권한이 있었는지(칸 번호 < 5).
std::atomic<std::uint32_t> council_policy_allowed{0};
ui_detail::Hook council_fill_hook{}, council_decide_hook{}, council_permit_hook{}, council_describe_hook{};

MenuRegistration *council_registration(MenuSurface surface) {
  const auto found = std::find_if(menu_registrations.begin(), menu_registrations.end(), [surface](const auto &item) {
    return item.surface == surface && !item.hidden;
  });
  return found == menu_registrations.end() ? nullptr : &*found;
}

void release_council_button(std::size_t index);

void append_council_command(std::byte *owner, CouncilCommand &command) {
  command.slot.store(-1, std::memory_order_release);
  // 칸을 새로 채우면 그 단추에 원본 명령이 들어갈 수 있으므로 잠금 사본을 먼저 뗀다.
  release_council_button(&command - council_commands);
  const int category = command.category.load(std::memory_order_acquire);
  if (category < 0)
    return;

  for (auto &item : menu_registrations)
    if (item.surface == command.surface)
      item.native_id = -1;
  auto *item = council_registration(command.surface);
  if (!item || !owner)
    return;

  auto *list = native_field<std::byte *>(owner, 0x210 + category * sizeof(void *));
  if (!list)
    return;

  const int count = native_field<int>(list, 0x264);
  if (count < 1 || count >= 9)
    return;

  void *button = native_field<void *>(list, 0x1D0 + count * sizeof(void *));
  if (!button)
    return;

  auto *vtable = native_field<std::uintptr_t *>(button, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, true);
  native_field<std::uint32_t>(button, 0x40) &= ~8u;
  reinterpret_cast<void (*)(void *, const wchar_t *)>(vtable[0x298 / 8])(button, item->label.c_str());
  if (const int mode = native_field<int>(owner, 0x3D4); mode >= 0 && mode < 2)
    if (auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460))
      table[(category + 6 + 7 * mode) * 9 + count] = 0xFFFF;

  // 원본 0x167E130 은 단추를 켜지(vf 0x110) 않는다. 원본 칸은 다른 곳에서 켜지므로 우리 칸만 직접 켠다.
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, !item->disabled);
  native_field<int>(list, 0x264) = count + 1;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1679860)(list);
  native_field<bool>(owner, 0x3C1 + category) = true;
  item->native_id = count;
  command.list.store(list, std::memory_order_release);
  command.slot.store(count, std::memory_order_release);
}

// 원본은 우리가 매 프레임 끈 뒤에도 같은 프레임 안에서 칸을 다시 켠다(vf 0x110). 그래서 잠긴 칸의 단추에는
// 함수표 사본을 물려, 그 칸이 잠긴 동안에는 누가 켜려 해도 꺼진 채로 둔다.
struct CouncilButtonLock {
  void *button{};
  const std::uintptr_t *original{};
  std::array<std::uintptr_t, 0x80> methods{};
  bool disabled{};
};

std::array<CouncilButtonLock, std::size(council_commands)> council_button_locks{};
// 야간 평정실에서 흐리게 둘 원본 칸(외교 대분류, 출진·모의 출진 소분류). 막는 일은 19D2A30 훅이 한다.
std::array<CouncilButtonLock, 15> night_button_locks{};

// 꿈과 영혼의 CouncilKind.Conscription부터 순서대로 한 비트씩 쓴다.
constexpr unsigned council_issue(unsigned command) {
  if (command == 24) return 1u;
  if (command == 25) return 2u;
  return command >= 40 && command <= 44 ? 8u << (command - 40) : 0u;
}

constexpr unsigned council_issue(MenuSurface surface) {
  return surface == MenuSurface::CouncilMilitary ? 4u : surface == MenuSurface::CouncilPlot ? 256u : 0u;
}

unsigned soul_commands(unsigned request = 0) {
  if (auto module = GetModuleHandleW(L"S8.Pungun.Soul.dll"))
    if (auto query = reinterpret_cast<unsigned (*)(unsigned)>(GetProcAddress(module, "SoulCommandsV1")))
      return query(request);
  return 0;
}

void set_council_button_enabled(void *button, bool enabled) {
  for (const auto *locks : {council_button_locks.data(), night_button_locks.data()})
    for (std::size_t index = 0; index < (locks == council_button_locks.data() ? council_button_locks.size()
                                                                              : night_button_locks.size());
         ++index)
      if (const auto &lock = locks[index]; lock.button == button) {
        reinterpret_cast<void (*)(void *, bool)>(lock.original[0x110 / 8])(button, enabled && !lock.disabled);
        return;
      }
}

void release_button_lock(CouncilButtonLock &lock) {
  // 평정을 나가면 단추가 풀려 있을 수 있다. 아직 우리 사본을 물고 있을 때만 되돌린다.
  std::uintptr_t current = 0;
  if (lock.button && guarded_copy(&current, lock.button, sizeof(current)) &&
      current == reinterpret_cast<std::uintptr_t>(lock.methods.data()))
    native_field<const std::uintptr_t *>(lock.button, 0) = lock.original;
  lock.button = nullptr;
}

void release_council_button(std::size_t index) { release_button_lock(council_button_locks[index]); }

void lock_button(CouncilButtonLock &lock, void *button, bool disabled) {
  if (lock.button != button ||
      native_field<const std::uintptr_t *>(button, 0) != lock.methods.data()) {
    release_button_lock(lock);
    // 잠글 칸이 줄면 같은 단추가 앞자리로 온다. 다른 자리의 사본을 원본으로 알면 켜기가 자신을 끝없이 부른다.
    for (auto &other : night_button_locks)
      if (other.button == button)
        release_button_lock(other);
    lock.button = button;
    lock.original = native_field<const std::uintptr_t *>(button, 0);

    std::memcpy(lock.methods.data(), lock.original, sizeof(lock.methods));
    lock.methods[0x110 / 8] = reinterpret_cast<std::uintptr_t>(&set_council_button_enabled);
    native_field<const std::uintptr_t *>(button, 0) = lock.methods.data();
  }

  lock.disabled = disabled;
}

void lock_council_button(std::size_t index, void *button, bool disabled) {
  lock_button(council_button_locks[index], button, disabled);
}

// 야간 평정의 제한과 간언으로 철회한 실제 출진(0x16)의 제한을 한 번에 적용한다.
void enable_night_council_locks(unsigned withheld) {
  std::size_t used = 0;
  auto *owner = council_menu.owner;
  std::uintptr_t vtable = 0;
  auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460);
  const bool night = council_room && council_room->command_menu;
  const bool withdrawn = council_march_blocked();

  if ((night || withdrawn || withheld) && owner && table &&
      guarded_copy(&vtable, owner, sizeof(vtable)) && vtable == council_menu.vtable) {
    const int mode = native_field<int>(owner, 0x3D4);
    auto lock = [&](void *button) {
      if (button && used < night_button_locks.size()) {
        lock_button(night_button_locks[used++], button, true);
        reinterpret_cast<void (*)(void *, bool)>(night_button_locks[used - 1].original[0x110 / 8])(button, false);
      }
    };

    for (int category = 0; mode >= 0 && mode < 2 && category < 7; ++category) {
      if (night && table[0x50 / 2 + mode * 7 + category] == 3)
        lock(native_field<void *>(owner, 0x1D8 + category * sizeof(void *)));
      auto *list = native_field<std::byte *>(owner, 0x210 + category * sizeof(void *));
      const int count = list ? native_field<int>(list, 0x264) : 0;
      for (int slot = 0; slot < count && slot < 9; ++slot)
        if (const auto command = table[(category + 6 + 7 * mode) * 9 + slot];
            (withdrawn && command == 0x16) || (withheld & council_issue(command)) ||
            (night && !council_room->sortie_allowed && (command == 0x16 || command == 0x2F)))
          lock(native_field<void *>(list, 0x1D0 + slot * sizeof(void *)));
    }
  }

  for (std::size_t index = used; index < night_button_locks.size(); ++index)
    release_button_lock(night_button_locks[index]);
}

void enable_council_command(const CouncilCommand &command, unsigned withheld) {
  auto *list = command.list.load(std::memory_order_acquire);
  const int slot = command.slot.load(std::memory_order_acquire);
  std::uintptr_t vtable = 0;
  const auto *item = council_registration(command.surface);
  if (!item || !list || slot < 0 || !council_menu.owner || !guarded_copy(&vtable, council_menu.owner, sizeof(vtable)) ||
      vtable != council_menu.vtable)
    return;

  if (void *button = native_field<void *>(list, 0x1D0 + slot * sizeof(void *))) {
    const bool disabled = item->disabled || (withheld & council_issue(command.surface));
    lock_council_button(&command - council_commands, button, disabled);
    set_council_button_enabled(button, !disabled);
  }
}

// 방침 소분류의 원래 명령 칸을 원래 권한대로 켜고 끈다(원본이 다른 곳에서 모두 켤 수 있어 칸을 켤 때마다 다시 한다).
void enable_council_policy_works() {
  auto *list = council_policy.list.load(std::memory_order_acquire);
  if (!list || council_policy.slot.load(std::memory_order_acquire) < 0)
    return;

  const auto allowed = council_policy_allowed.load(std::memory_order_acquire);
  for (std::size_t index = 0; index < std::size(council_policy_works); ++index)
    if (void *button = native_field<void *>(list, 0x1D0 + index * sizeof(void *)))
      reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(button, 0)[0x110 / 8])(
          button, (allowed >> index & 1) != 0);
}

void enable_council_plot() {
  const unsigned withheld = soul_commands() >> 16;
  for (const auto &command : council_commands)
    enable_council_command(command, withheld);
  enable_council_policy_works();
  enable_night_council_locks(withheld);
}

// 열려 있는 야간 평정실에서 전역을 선포했다: 출진·모의 출진을 그 자리에서 푼다. 원본은 칸을 다시 켜 주지 않으므로
// 우리가 흐리게 한 칸을 모두 켠 뒤, 남겨야 할 잠금(외교·간언 철회)을 다시 건다.
bool allow_night_council_sortie() {
  if (!council_room || !council_room->command_menu)
    return false;

  council_room->sortie_allowed = true;
  for (const auto &lock : night_button_locks) {
    std::uintptr_t current = 0;
    if (lock.button && guarded_copy(&current, lock.button, sizeof(current)) &&
        current == reinterpret_cast<std::uintptr_t>(lock.methods.data()))
      reinterpret_cast<void (*)(void *, bool)>(lock.original[0x110 / 8])(lock.button, true);
  }

  enable_council_plot();
  return true;
}

// 방침이 놓인 대분류 칸. 0x1680810 이 적은 공용 표에서 찾는다. 없으면 -1.
int council_policy_category(std::byte *owner) {
  const int mode = native_field<int>(owner, 0x3D4);
  auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460);
  if (mode < 0 || mode >= 2 || !table)
    return -1;

  for (int category = 0; category < 7; ++category)
    if (native_field<void *>(owner, 0x1D8 + category * sizeof(void *)) &&
        table[0x50 / 2 + mode * 7 + category] == council_policy_kind)
      return category;
  return -1;
}

// 방침 소분류를 원래 명령 다섯으로 다시 채운다. 원본이 권한 있는 것만 넣었으므로 그 칸들로 권한을 읽는다.
void refill_council_policy(std::byte *owner, int category) {
  auto *list = native_field<std::byte *>(owner, 0x210 + category * sizeof(void *));
  const int mode = native_field<int>(owner, 0x3D4);
  auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460);
  if (!list || !table)
    return;

  const int had = native_field<int>(list, 0x264);
  std::uint32_t allowed = 0;
  for (int slot = 0; slot < had && slot < 9; ++slot)
    for (std::size_t index = 0; index < std::size(council_policy_works); ++index)
      if (table[(category + 6 + 7 * mode) * 9 + slot] == council_policy_works[index])
        allowed |= 1u << index;
  for (std::size_t index = 0; index < std::size(council_policy_works); ++index)
    reinterpret_cast<void (*)(void *, unsigned, unsigned, std::uint16_t, unsigned)>(native_ui_module + 0x167E130)(
        owner, static_cast<unsigned>(category), static_cast<unsigned>(index), council_policy_works[index],
        static_cast<unsigned>(mode));

  native_field<int>(list, 0x264) = static_cast<int>(std::size(council_policy_works));
  council_policy_allowed.store(allowed, std::memory_order_release);
}

void native_council_fill(void *owner) {
  reinterpret_cast<void (*)(void *)>(council_fill_hook.original)(owner);
  council_menu = {static_cast<std::byte *>(owner), owner ? native_field<std::uintptr_t>(owner, 0) : 0, false};
  auto *layout = static_cast<std::byte *>(owner);
  council_policy.category.store(-1, std::memory_order_release);

  // 방침과 추가 명령은 한 번 갱신한 등록 목록을 공유한다. 실패해도 이전 단추 잠금은 정리한다.
  if (layout && std::any_of(std::begin(council_commands), std::end(council_commands),
                            [](const auto &command) { return council_registration(command.surface) != nullptr; }) &&
      !ensure_application(true))
    layout = nullptr;
  if (layout && council_registration(MenuSurface::CouncilPolicy))
    if (const int category = council_policy_category(layout); category >= 0) {
      refill_council_policy(layout, category);
      council_policy.category.store(category, std::memory_order_release);
    }

  for (auto &command : council_commands)
    append_council_command(layout, command);
  enable_council_policy_works();
}

// 권한 검사. 「건설」이 등록되어 있으면 방침 대분류(종류 0)를 누구에게나 연다. 명령(6 이상)은 원래대로.
bool native_council_permit(char rank, std::uint16_t kind, int mode) {
  if (kind == council_policy_kind && council_registration(MenuSurface::CouncilPolicy))
    return true;
  return reinterpret_cast<bool (*)(char, std::uint16_t, int)>(council_permit_hook.original)(rank, kind, mode);
}

thread_local bool dispatching_council_command = false;

void *current_council_command_layout() {
  if (dispatching_council_command)
    return council_menu.owner;

  std::uintptr_t vtable = 0;
  if (dispatching_council_ready && council_menu.owner &&
      guarded_copy(&vtable, council_menu.owner, sizeof(vtable)) && vtable == council_menu.vtable)
    return council_menu.owner;

  return nullptr;
}

void native_council_decide(void *functor, unsigned *slot, unsigned *mode) {
  // 입력 콜백에서는 압축한 명령 번호만 넘긴다. 장면을 기다리거나 단추 주소를 보관하지 않는다.
  const int category = native_field<int>(functor, 0x10);
  auto *state = native_field<std::byte *>(functor, 8);
  if (slot && *slot < 9 && mode && *mode < 2 && category >= 0 && category < 7 &&
      state && !native_field<std::uint8_t>(state, 0x1F0) && council_menu.owner &&
      !(council_room && council_room->command_menu)) {
    const auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460);
    const auto id = table ? table[(category + 6 + 7 * *mode) * 9 + *slot] : 0;
    unsigned bit = council_issue(id);
    if (id == 0xFFFF)
      for (const auto &command : council_commands)
        if (command.category.load() == category && command.slot.load() == static_cast<int>(*slot))
          if (auto *item = council_registration(command.surface); item && !item->disabled)
            bit = council_issue(command.surface);

    // 원작 명령은 간언 여부와 관계없이 승인 후 실행 직전에만 표결한다.
    bool deferred = false;
    if (bit && id != 0xFFFF && !(soul_commands() & (bit << 16))) {
      if (auto module = GetModuleHandleW(L"S8.Pungun.Soul.dll"))
        if (auto prepare =
          reinterpret_cast<void (*)(unsigned, void (*)())>(GetProcAddress(module, "SoulPrepareOrderV2"))) {
          prepare(bit, [] {
            std::uint64_t epoch;
            {
              std::lock_guard lock(native_ui_mutex);
              epoch = game_publication.epoch;
            }

            const bool screen = std::exchange(dispatching_ready_screen, true);
            dispatch_personal_activity(Event::PlayerReady, 0, static_cast<int>(PlayerReadyPlace::CouncilMenu), epoch);
            dispatching_ready_screen = screen;
          });
          deferred = true;
        }
    }

    if (bit && !deferred && (soul_commands(bit) & (bit | (bit << 16)))) {
      if (auto *list = native_field<void *>(council_menu.owner, 0x210 + category * sizeof(void *))) {
        reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(list, 0)[0x120 / 8])(list, true);
        native_field<std::uint8_t>(list, 0x1C8) = 1;
      }

      screen_ready_requested.store(true, std::memory_order_release);
      return;
    }
  }

  // 권한 없는 방침 명령은 꺼 두었지만, 눌림이 와도 실행하지 않는다.
  if (const int policy = council_policy.category.load(std::memory_order_acquire);
      policy >= 0 && slot && *slot < std::size(council_policy_works) && native_field<int>(functor, 0x10) == policy &&
      !(council_policy_allowed.load(std::memory_order_acquire) >> *slot & 1))
    return;

  for (const auto &command : council_commands) {
    const int ours = command.slot.load(std::memory_order_acquire);
    if (ours >= 0 && slot && static_cast<int>(*slot) == ours && state && !native_field<std::uint8_t>(state, 0x1F0) &&
        native_field<int>(functor, 0x10) == command.category.load(std::memory_order_acquire)) {
      dispatching_council_command = true;
      bool handled = false;
      if (command.surface == MenuSurface::CouncilMilitary || command.surface == MenuSurface::CouncilPolicy ||
          command.surface == MenuSurface::CouncilCampaign) {
        // 기법·건설은 평정 화면에 직접 열린다. 목록 대화창의 준비 상태에 의존하지 않는다.
        if (const auto *item = council_registration(command.surface); item && !item->disabled) {
          dispatch_mod_event(Event::MenuClick, 0, item->action);
          handled = true;
        }
      } else {
        handled = dispatch_menu_action(command.surface, ours);
      }

      dispatching_council_command = false;
      if (!handled)
        break;

      // 단추를 누르면 원본이 줄을 닫는다(입력 받기 vf 0x120 끔, +0x1C8 열림 표시 0). 원래 명령은 화면이
      // 넘어갔다 돌아오며 다시 열리지만 우리 칸은 화면을 넘기지 않으므로, 대분류를 열 때(0x167D010)처럼 직접 연다.
      if (auto *list = static_cast<std::byte *>(command.list.load(std::memory_order_acquire))) {
        reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(list, 0)[0x120 / 8])(list, true);
        native_field<std::uint8_t>(list, 0x1C8) = 1;
      }

      return;
    }
  }

  reinterpret_cast<void (*)(void *, unsigned *, unsigned *)>(council_decide_hook.original)(functor, slot, mode);
}

// 소분류 칸에 마우스를 올리거나 패드로 고르면 단추 아래 말풍선의 글을 0x61FB70(평정 메뉴 +0x3B8 콜백의 호출
// 함수)이 만든다. (대분류, 칸, 방식)으로 공용 표에서 명령 번호를 꺼내 0x19D1930 으로 설명 글을 받는다. 우리 칸은
// 번호가 0xFFFF 라 빈 글이 와 말풍선이 뜨지 않으므로, 우리 칸이면 모드가 준 설명(SetMenuDisabled 의 reason)을 돌려준다.
const wchar_t *native_council_describe(void *functor, const int *category, const int *slot, const int *mode,
                                        void *button) {
  if (category && slot && mode && *category >= 0 && *category < 7 && *slot >= 0 && *slot < 9 &&
      *mode >= 0 && *mode < 2 && council_march_blocked()) {
    const auto *table = *reinterpret_cast<std::uint16_t **>(native_ui_module + 0x2E99460);
    if (table && table[(*category + 6 + 7 * *mode) * 9 + *slot] == 0x16)
      return L"이번 평정에서는 장수들의 간언을 받아들여 출진을 보류했습니다.";
  }

  for (const auto &command : council_commands) {
    const auto *item = council_registration(command.surface);
    if (category && slot && command.list.load(std::memory_order_acquire) &&
        *category == command.category.load(std::memory_order_acquire) &&
        *slot == command.slot.load(std::memory_order_acquire) && item && !item->reason.empty())
      return item->reason.c_str();
  }

  return reinterpret_cast<const wchar_t *(*)(void *, const int *, const int *, const int *, void *)>(
      council_describe_hook.original)(functor, category, slot, mode, button);
}

void install_council_plot_menu(std::uintptr_t module) {
  const std::pair<std::uintptr_t, std::pair<void *, ui_detail::Hook *>> bindings[]{
      {0x167F990, {reinterpret_cast<void *>(&native_council_fill), &council_fill_hook}},
      {0x621220, {reinterpret_cast<void *>(&native_council_decide), &council_decide_hook}},
      {0x1D09D70, {reinterpret_cast<void *>(&native_council_permit), &council_permit_hook}},
      {0x61FB70, {reinterpret_cast<void *>(&native_council_describe), &council_describe_hook}}};

  for (const auto &[rva, binding] : bindings)
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + rva), binding.first)) {
      *binding.second = *hook;
      if (ui_detail::enable_hook(*binding.second) != 0)
        *binding.second = {};
    }
}
