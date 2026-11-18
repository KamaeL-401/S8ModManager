// 평정 「계략」 소분류 끝에 모드 칸 하나(난세의 암류 「비책」)를 붙인다.
// 소분류 줄(CmnCommandSubButtonListLayout)은 단추 9칸을 미리 만들어 두고(+0x1D0), 보이는 수는
// +0x264 다. 0x167F990 이 대분류마다 명령 표를 돌며 칸을 채운다. 칸의 명령 번호는 공용 표
// *(모듈+0x2E99460) 의 (대분류+6+7*방식)*9+칸 자리에 적히고, 단추를 누르면 0x621220 이 그 번호를
// 꺼내 0x19D2A30 으로 실행한다. 우리 칸의 번호는 0xFFFF 로 두고 누름 콜백에서 가로챈다.
constexpr int council_plot_category = 2;
std::atomic<int> council_plot_slot{-1};
std::atomic<void *> council_plot_list{nullptr};
ui_detail::Hook council_fill_hook{}, council_decide_hook{};

MenuRegistration *council_plot_registration() {
  const auto found = std::find_if(menu_registrations.begin(), menu_registrations.end(), [](const auto &item) {
    return item.surface == MenuSurface::CouncilPlot && !item.hidden;
  });
  return found == menu_registrations.end() ? nullptr : &*found;
}

void append_council_plot(std::byte *owner) {
  council_plot_slot.store(-1, std::memory_order_release);
  for (auto &item : menu_registrations)
    if (item.surface == MenuSurface::CouncilPlot)
      item.native_id = -1;
  auto *item = council_plot_registration();
  if (!item || !owner || !ensure_application(true))
    return;
  auto *list = native_field<std::byte *>(owner, 0x210 + council_plot_category * sizeof(void *));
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
      table[(council_plot_category + 6 + 7 * mode) * 9 + count] = 0xFFFF;
  // 원본 0x167E130 은 단추를 켜지(vf 0x110) 않는다. 원본 칸은 다른 곳에서 켜지므로 우리 칸만 직접 켠다.
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, !item->disabled);
  native_field<int>(list, 0x264) = count + 1;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1679860)(list);
  item->native_id = count;
  council_plot_list.store(list, std::memory_order_release);
  council_plot_slot.store(count, std::memory_order_release);
}

void enable_council_plot() {
  auto *list = council_plot_list.load(std::memory_order_acquire);
  const int slot = council_plot_slot.load(std::memory_order_acquire);
  std::uintptr_t vtable = 0;
  const auto *item = council_plot_registration();
  if (!item || !list || slot < 0 || !council_menu.owner || !guarded_copy(&vtable, council_menu.owner, sizeof(vtable)) ||
      vtable != council_menu.vtable)
    return;
  if (void *button = native_field<void *>(list, 0x1D0 + slot * sizeof(void *)))
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(button, 0)[0x110 / 8])(button,
                                                                                                  !item->disabled);
}

void native_council_fill(void *owner) {
  reinterpret_cast<void (*)(void *)>(council_fill_hook.original)(owner);
  council_menu = {static_cast<std::byte *>(owner), owner ? native_field<std::uintptr_t>(owner, 0) : 0, false};
  append_council_plot(static_cast<std::byte *>(owner));
}

void native_council_decide(void *functor, unsigned *slot, unsigned *mode) {
  const int ours = council_plot_slot.load(std::memory_order_acquire);
  auto *state = native_field<std::byte *>(functor, 8);
  if (ours >= 0 && slot && static_cast<int>(*slot) == ours && state && !native_field<std::uint8_t>(state, 0x1F0) &&
      native_field<unsigned>(functor, 0x10) == council_plot_category &&
      dispatch_menu_action(MenuSurface::CouncilPlot, ours)) {
    // 단추를 누르면 원본이 줄을 닫는다(입력 받기 vf 0x120 끔, +0x1C8 열림 표시 0). 원래 명령은 화면이
    // 넘어갔다 돌아오며 다시 열리지만 우리 칸은 화면을 넘기지 않으므로, 대분류를 열 때(0x167D010)처럼 직접 연다.
    if (auto *list = static_cast<std::byte *>(council_plot_list.load(std::memory_order_acquire))) {
      reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(list, 0)[0x120 / 8])(list, true);
      native_field<std::uint8_t>(list, 0x1C8) = 1;
    }
    return;
  }
  reinterpret_cast<void (*)(void *, unsigned *, unsigned *)>(council_decide_hook.original)(functor, slot, mode);
}

void install_council_plot_menu(std::uintptr_t module) {
  const std::pair<std::uintptr_t, std::pair<void *, ui_detail::Hook *>> bindings[]{
      {0x167F990, {reinterpret_cast<void *>(&native_council_fill), &council_fill_hook}},
      {0x621220, {reinterpret_cast<void *>(&native_council_decide), &council_decide_hook}}};
  for (const auto &[rva, binding] : bindings)
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + rva), binding.first)) {
      *binding.second = *hook;
      if (ui_detail::enable_hook(*binding.second) != 0)
        *binding.second = {};
    }
}
