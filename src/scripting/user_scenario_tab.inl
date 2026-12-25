// 시나리오 선택 화면의 10번째 탭 「유저 시나리오」. 분석은 docs/design/Scenario_Tabs.md.
// 시나리오 생성기의 s8r.usertab 모드가 올라와 있으면 그쪽에 맡기고 아무것도 고치지 않는다.
namespace user_tab {
  constexpr int first_file = 300, last_file = 470;
  constexpr int tab_index = 9, tab_number = tab_index + 1, tab_slot = 12;
  constexpr int button_height = 76, button_step = 80;
  constexpr std::uintptr_t button_vtable = 0x26D6B50, hidden_vtable = 0x26D6430;

  template <class T> T &field(void *object, std::size_t offset) {
    return *reinterpret_cast<T *>(static_cast<std::uint8_t *>(object) + offset);
  }

  template <class F> F call(std::uintptr_t rva) { return reinterpret_cast<F>(native_ui_module + rva); }

  template <class F> F method(void *object, std::size_t offset) {
    return reinterpret_cast<F>((*static_cast<void ***>(object))[offset / sizeof(void *)]);
  }

  // MSVC std::function. +0x38 이 자기 주소여야 눌림이 전달되고, 등록 함수가 복사한 뒤 원본을 비운다.
  struct Callback {
    void *vtable = nullptr, *widget = nullptr;
    std::uint8_t unused[0x28]{};
    void *self = nullptr;
  };

  static_assert(sizeof(Callback) == 0x40);

  ui_detail::Hook build_hook{}, filter_hook{};
  Callback press, hover;
  void *widget = nullptr, *button = nullptr; // 지금 화면의 탭 위젯과 새 버튼
  std::array<float, 9> balloon_shift{};

  struct Balloon {
    void *part = nullptr;
    std::array<float, 3> moved{};
  };

  std::array<Balloon, 9> balloons;
  constexpr std::array<std::size_t, 3> balloon_offsets{0x134, 0x214, 0x254};

  void *create_button(void *owner, int width, int height) {
    const auto manager = call<void *(*)()>(0x14ED0)();
    const auto allocator = manager ? field<void *>(manager, 0x118) : nullptr;
    if (!allocator)
      return nullptr;

    struct {
      std::uint64_t tag = 0x35;
      void *context = nullptr;
    } request;

    const auto made = method<void *(*)(void *, std::size_t, void *)>(allocator, 0x28)(allocator, 0x1D0, &request);
    if (!made)
      return nullptr;

    call<void (*)(void *)>(0x1EDE250)(made);
    field<std::uintptr_t>(made, 0) = native_ui_module + 0x25F0140;
    call<void (*)(void *)>(0x1ED7040)(made);
    for (const std::size_t offset : {0xA0, 0x90, 0x110, 0x1A8, 0x1B0, 0x1C0})
      field<void *>(made, offset) = nullptr;

    field<int>(made, 0x134) = field<int>(made, 0x1A0) = field<int>(made, 0x1C4) = 0;
    field<int>(made, 0x1B8) = -1;
    field<int>(made, 0x1BC) = 1;
    field<std::uintptr_t>(made, 0) = native_ui_module + button_vtable;

    // 번호 9(「가상」)로 꾸며야 한 줄 글 칸이 생긴다. 10 은 그 뒤에 붙인다.
    field<std::uint64_t>(made, 0x1C8) = tab_number - 1;
    call<void (*)(void *, void *, void *, int, int, void *)>(0x1C29BF0)(made, nullptr, nullptr, width, height, owner);
    field<std::uint8_t>(made, 0x1C8) = tab_number;
    call<void (*)(void *, int, const wchar_t *, int)>(0x1D17190)(&field<std::uint8_t>(made, 0x140), 0x1A,
                                                              L"유저 시나리오", 1);
    call<void (*)(void *, int, void *, int, int)>(0x1D16AA0)(&field<std::uint8_t>(owner, 0x140), tab_slot,
        made, 0xA, 1);
    press = {.vtable = reinterpret_cast<void *>(native_ui_module + 0x26D0DF8), .widget = owner, .self = &press};
    hover = {.vtable = reinterpret_cast<void *>(native_ui_module + 0x26D0CE0), .widget = owner, .self = &hover};

    const auto listen = call<void (*)(void *, int, void *)>(0xEF40);
    listen(made, 0x7FFFFFFE, &press);
    listen(made, 0x7FFFFFFB, &hover);

    return made;
  }

  // 그림은 줄이고 글 칸은 원래 크기로 둔다. 한 줄 이름은 줄어든 버튼의 세로 가운데로 올린다.
  void shrink(void *target) {
    if (!field<void *>(target, 0xA0) || !field<void *>(target, 0x1A8))
      return;

    const auto parts = field<void **>(target, 0x148);
    const auto part = [&](int slot) { return parts && field<int>(target, 0x150) > slot ? parts[slot] : nullptr; };
    const auto lines = part(0x19), name = part(0x1A);
    const auto lines_size = lines ? field<std::uint32_t>(lines, 0xF0) : 0;
    const auto name_size = name ? field<std::uint32_t>(name, 0xF0) : 0;
    method<void (*)(void *, int, int, std::uint8_t)>(target, 0x2D0)(target, field<int>(target, 0x28), button_height, 0);
    if (lines)
      field<std::uint32_t>(lines, 0xF0) = lines_size;
    if (!name)
      return;

    const int lost = static_cast<std::int16_t>(name_size >> 16) - field<std::int16_t>(name, 0xF2);
    const bool movable = field<void *>(name, 0xE8) && lost > 0;
    const auto corner = movable ? call<std::uint64_t (*)(void *)>(0x1D16250)(name) : 0;
    field<std::uint32_t>(name, 0xF0) = name_size;
    if (movable)
      call<void (*)(void *, float, float)>(0x1D12640)(name, static_cast<float>(static_cast<std::int32_t>(corner)),
                                                     static_cast<std::int32_t>(corner >> 32) - lost * 0.5f);
  }

  const wchar_t *add(void *owner) {
    std::array<void *, 10> buttons{};
    for (int index = 0; index < 8; ++index)
      buttons[index] = field<void *>(owner, 0x1E8 + index * sizeof(void *));
    buttons[8] = field<void *>(owner, 0x230);
    for (int index = 0; index < 9; ++index)
      if (!buttons[index] || field<std::uintptr_t>(buttons[index], 0) != native_ui_module + button_vtable)
        return L"탭 버튼이 예상과 다름";
    if (call<void *(*)(void *, int)>(0x1D15440)(&field<std::uint8_t>(owner, 0x140), tab_slot))
      return L"배치 칸 12가 이미 쓰임";

    const float x = field<float>(buttons[0], 0x20), top = field<float>(buttons[0], 0x24);
    const int width = field<int>(buttons[8], 0x28), height = field<int>(buttons[8], 0x2C);
    std::array<float, 9> offsets{};
    for (int index = 0; index < 9; ++index)
      offsets[index] = field<float>(buttons[index], 0x24) - top;
    if (offsets[1] <= button_step || height <= button_height || width <= 0)
      return L"탭 버튼 크기나 간격이 예상과 다름";

    buttons[9] = create_button(owner, width, height);
    if (!buttons[9])
      return L"버튼을 만들지 못함";

    for (int index = 0; index < 10; ++index) {
      shrink(buttons[index]);
      const int position[2]{static_cast<int>(std::lround(x)), static_cast<int>(std::lround(top)) + button_step * index};
      method<void (*)(void *, const int *)>(buttons[index], 0xA0)(buttons[index], position);
    }

    for (int index = 0; index < 9; ++index)
      balloon_shift[index] = offsets[index] - button_step * index + (height - button_height) * 0.5f;
    widget = owner;
    button = buttons[9];

    return nullptr;
  }

  void *build(void *owner, void *second, void *third, void *fourth) {
    const auto result = reinterpret_cast<void *(*)(void *, void *, void *, void *)>(build_hook.original)(owner, second,
                                                                                                       third, fourth);
    widget = button = nullptr;
    const auto problem = owner ? add(owner) : L"탭 위젯이 없음";
    static bool reported = false;
    if (!std::exchange(reported, true))
      log_trait(problem ? std::wstring(L"유저 시나리오 탭을 만들지 못함: ") + problem
        : std::wstring(L"유저 시나리오 탭 만듦"));

    return result;
  }

  // 화면을 막 만든 첫 호출에는 좌표가 0 이라 건너뛴다. 한 번 옮긴 조각은 기억한 값으로만 되돌린다.
  void place_balloons(void *panel) {
    const auto parts = field<void **>(panel, 0x148);
    if (!parts || field<int>(panel, 0x150) < 10)
      return;

    for (std::size_t index = 0; index < balloons.size(); ++index) {
      const auto part = parts[index + 1];
      if (!part || std::ranges::any_of(balloon_offsets, [&](auto offset) { return field<float>(part, offset) == 0; }))
        continue;

      auto &balloon = balloons[index];
      for (std::size_t axis = 0; axis < balloon_offsets.size(); ++axis) {
        auto &value = field<float>(part, balloon_offsets[axis]);
        if (balloon.part != part)
          balloon.moved[axis] = value + balloon_shift[index];
        value = balloon.moved[axis];
      }

      balloon.part = part;
    }
  }

  void *filter(void *panel, unsigned tab, void *third, void *fourth) {
    const auto original = reinterpret_cast<void *(*)(void *, unsigned, void *, void *)>(filter_hook.original);
    // [판+8] 은 화면, 화면 +0x210 은 탭 위젯이다. 다른 화면의 판이면 손대지 않는다.
    const auto screen = panel && button ? field<void *>(panel, 8) : nullptr;
    if (!screen || field<void *>(screen, 0x210) != widget)
      return original(panel, tab, third, fourth);

    if (const auto list = field<void ***>(panel, 0x1D0); list && *list)
      for (auto node = static_cast<void **>(**list); node && node != *list; node = static_cast<void **>(*node))
        if (const int file = field<std::uint16_t>(node, 0x2C); file >= first_file && file <= last_file)
          field<std::uint8_t>(node, 0x22) = tab_number;
    place_balloons(panel);
    const auto result = original(panel, tab, third, fourth);
    const bool selected = field<int>(panel, 0x298) == tab_index;
    field<int>(button, 0x1C4) = selected;
    if (!selected)
      return result;

    field<void *>(widget, 0x1C0) = button;
    const auto parts = field<void **>(panel, 0x148);
    if (const auto part = parts && field<int>(panel, 0x150) >= 10 ? parts[9] : nullptr;
        part && balloons[8].part == part) {
      for (const auto offset : balloon_offsets)
        field<float>(part, offset) -= button_step;
      method<void (*)(void *, int, int)>(part, 0x88)(part, 1, 0);
      field<std::uint32_t>(part, 0x104) &= ~0x40u;
    }

    return result;
  }
} // namespace user_tab

void install_user_scenario_tab(std::uintptr_t module) {
  if (GetModuleHandleW(L"s8r_usertab.dll")) {
    log_trait(L"유저 시나리오 탭: s8r.usertab 모드가 있어 그쪽에 맡김");
    return;
  }

  // 앞의 둘만 고친다. 나머지는 예전 생성기 DLL 이 고치는 자리로, 다르면 이미 다른 탭 구현이 들어와 있다.
  constexpr auto limit = game::native_hex("3C08");
  constexpr auto hidden = game::native_hex("418D5102");
  constexpr auto more = game::native_hex("3C09");
  constexpr auto away = game::native_hex("418D517F");
  constexpr auto press = game::native_hex("0FB6C2FFC88983A8010000");
  constexpr auto count = game::native_hex("440FB6402241FFC8");
  constexpr auto fill = game::native_hex("0FB64822FFC9413B8F98020000");
  constexpr auto loop = game::native_hex("83FE09");
  constexpr auto imagined = game::native_hex("0FB6502880EA02");
  constexpr auto imagined_fill = game::native_hex("0FB6482880F902");
  constexpr auto build = game::native_hex("405556574154415541564157488D6C24D9");
  constexpr auto filter = game::native_hex("488BC4574154415541564157");

  const std::pair<std::uintptr_t, std::span<const std::byte>> sites[]{
      {0x1C21395, limit},    {0x1C28ED2, hidden}, {0x1C2139D, press},         {0x1C23900, count}, {0x1C23A30, fill},
      {0x1C238D2, imagined}, {0x1C239C2, imagined_fill}, {0x1C240A3, loop}, {0x1C28CF0, build}, {0x1C23850, filter}};

  for (const auto &[rva, bytes] : sites)
    if (!game::native_bytes_match(module + rva, bytes)) {
      log_trait(L"유저 시나리오 탭: 다른 프로그램이 이미 고쳤거나 게임 판이 달라 쓰지 않음");
      return;
    }

  const auto built = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1C28CF0),
                                            reinterpret_cast<void *>(&user_tab::build));
  const auto filtered = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1C23850),
                                               reinterpret_cast<void *>(&user_tab::filter));

  // 탭 번호 상한을 10 으로 올리고, 쓰임새 없는 숨은 버튼을 없는 칸으로 보내 칸 12 를 비운다.
  static game::NativePatchGroup patches;
  if (!built || !filtered || !game::append_native_patch(patches, module + 0x1C21395, limit, more) ||
      !game::append_native_patch(patches, module + 0x1C28ED2, hidden, away) ||
      !game::set_native_patch_group(patches, true)) {
    log_trait(L"유저 시나리오 탭 연결 실패. 원래 화면 유지");
    return;
  }

  user_tab::build_hook = *built;
  user_tab::filter_hook = *filtered;
  ui_detail::enable_hook(user_tab::build_hook);
  ui_detail::enable_hook(user_tab::filter_hook);
}
