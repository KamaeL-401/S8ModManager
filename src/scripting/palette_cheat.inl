namespace cheat_palette {
// Labels passed to the supported builds' Checkbox. Keep the ImGui suffix for identity, but show the player-facing name.
struct Setting {
  std::string_view label;
  std::wstring_view name;
};
#define S8_CHEAT_CHECK(label) Setting{label, L##label}
constexpr Setting tactics_setting = S8_CHEAT_CHECK("기재로 열린 전법을 ‘사용 가능’ 탭에 표시");
constexpr Setting settings[]{
    S8_CHEAT_CHECK("시나리오 수정"), S8_CHEAT_CHECK("군주 전용 관직"), S8_CHEAT_CHECK("교지 <-> 건녕 도로 차단"),
    S8_CHEAT_CHECK("교지 <-> 회계 도로 차단"), S8_CHEAT_CHECK("조조 하후돈 가문 통합"), S8_CHEAT_CHECK("주인공 시작 교류치 수정"),
    S8_CHEAT_CHECK("중지성성, 주인공 성장 없음 설정"), S8_CHEAT_CHECK("사망장수 및 등용장수 알림"), S8_CHEAT_CHECK("재야 장수 등장 알림"),
    S8_CHEAT_CHECK("상성 인게임 표시"), S8_CHEAT_CHECK("도시명 변경"), S8_CHEAT_CHECK("행동력 무제한"), S8_CHEAT_CHECK("견문 시 민심 최대"),
    S8_CHEAT_CHECK("청부 무제한 (주점)"), S8_CHEAT_CHECK("명품 자동 배분 (평정 끝날 때)"), S8_CHEAT_CHECK("임무 미지원시 배정 제외"),
    S8_CHEAT_CHECK("등록명품 상점 등장"), S8_CHEAT_CHECK("내정 배율 적용"), S8_CHEAT_CHECK("특정 군주 관작 이벤트 막힘 조건 해제"),
    {"0 고정", L"악명 0 고정"}, S8_CHEAT_CHECK("목록 기재 설명 표시"), S8_CHEAT_CHECK("기재 3슬롯 활성화"),
    S8_CHEAT_CHECK("AI 무장 자동성장"), S8_CHEAT_CHECK("고수치 통솔 선공 밀림 버그 수정"), S8_CHEAT_CHECK("복병 공황 확률 버그 수정"),
    S8_CHEAT_CHECK("게임 중 시나리오 설정 편집"), S8_CHEAT_CHECK("만병 습득 조건 해제"), S8_CHEAT_CHECK("상병 습득 조건 해제"),
    S8_CHEAT_CHECK("유목기병 습득 조건 해제"), S8_CHEAT_CHECK("단절 영토 무장 이동 제한"), S8_CHEAT_CHECK("능력치 한계돌파"),
    S8_CHEAT_CHECK("도시 이동 후 평정 지속"), S8_CHEAT_CHECK("무장 능력 제한"), S8_CHEAT_CHECK("세력 도시 재야 무장 처단"),
    S8_CHEAT_CHECK("부하의 군주 이동 제안"), S8_CHEAT_CHECK("즉시 경애 맺기"), S8_CHEAT_CHECK("혐오/상극 무시 경애"),
    S8_CHEAT_CHECK("무조건 공명 발생"), S8_CHEAT_CHECK("무장 충성도 100"), S8_CHEAT_CHECK("도시 이벤트 생략"),
    S8_CHEAT_CHECK("AI 친밀도 상승"), S8_CHEAT_CHECK("군주 상성 등용 제한"), S8_CHEAT_CHECK("보주 필승 소양 획득"),
    S8_CHEAT_CHECK("AI 포로 처형 조건 변경"), S8_CHEAT_CHECK("부장도 함께 포로"), S8_CHEAT_CHECK("고립 도시 무조건 포로"),
    S8_CHEAT_CHECK("도독 포로 직접 처분"), S8_CHEAT_CHECK("원군 도착 즉시 행동"), S8_CHEAT_CHECK("수비측 원군 위치 변경"),
    S8_CHEAT_CHECK("공방 계산 오리지널화"), S8_CHEAT_CHECK("포탑 공격 강화"), S8_CHEAT_CHECK("단기접전 대기일수 변경"),
    S8_CHEAT_CHECK("단기접전 패배시 명마 보유자도 포박됨"), S8_CHEAT_CHECK("방어측 최소 무력 조건 해제"), S8_CHEAT_CHECK("공격측 무력 비교 조건 해제"),
    {"주인공##FOOTER_WIDGET", L"주인공 위젯"}, {"모든무장##FOOTER_WIDGET", L"모든무장 위젯"}, {"알림확인##FOOTER_WIDGET", L"알림확인 위젯"},
    S8_CHEAT_CHECK("파일 로그 출력"), {"배속", L"게임 속도 배속"}, S8_CHEAT_CHECK("시작 시 치트창 표시"),
    S8_CHEAT_CHECK("매월 평정 실시"), S8_CHEAT_CHECK("매 계절 첫 달에만 충전"),
    tactics_setting};
#undef S8_CHEAT_CHECK

using Values = std::array<std::int8_t, std::size(settings)>;
constexpr Values empty_values() {
  Values values{};
  values.fill(-1);
  return values;
}
constexpr int owner = -10013;
constexpr wchar_t source_name[] = L"통합치트";

// RVAs in each release image. ImGui 1.91.0 structure offsets are shared by these two builds.
struct Layout {
  const wchar_t *version;
  std::array<unsigned char, 32> digest;
  unsigned timestamp, image_size;
  unsigned checkbox, visible, render, begin, find_window, monthly_apply;
  unsigned visible_return, main_begin_a, main_begin_b, council_begin;
  unsigned engine, context, expand, collapsed, council_open;
  std::array<std::uint8_t, 8> visible_head;
  unsigned tactics_widget, end_window; // V1.14's standalone tactics display setting
  // Checks a game head against the bytes the cheat expects and keeps them before it patches
  // (list, address, expected bytes, game base); a mismatch is its 「기재 코드 불일치」.
  unsigned save_original = 0;
};
constexpr Layout layouts[]{
    {L"V1.13",
     {0xbf,0x69,0xd7,0xd0,0xd8,0xe2,0xc4,0x05,0xd0,0x9b,0x6f,0xcb,0xd2,0xb6,0xb8,0x1a,
      0x86,0xf8,0x28,0xbf,0x9b,0xae,0xb3,0x77,0x70,0x99,0x44,0xb0,0x23,0x35,0x86,0xda},
     0x6b0973b4, 0x600000,
     0x10eab0, 0x12b170, 0x126370, 0xdd6f0, 0xda790, 0x145330,
     0xc4f3a, 0x127a1d, 0x127b13, 0x146f84,
     0x527d88, 0x529358, 0x52946e, 0x52946d, 0x5294c8,
     {0x0f,0xb6,0x05,0xb5,0xdc,0x42,0x00,0x84}, 0, 0, 0x173ee0},
    {L"V1.14",
     {0x0a,0xc2,0xc6,0x4f,0x07,0x9d,0x04,0x4c,0x72,0x67,0x05,0x9b,0x19,0x89,0xaa,0x66,
      0x60,0xbd,0x11,0xad,0x34,0xcf,0xe7,0x97,0x2f,0x35,0x31,0x17,0x0f,0xf0,0xec,0xd7},
     0x6b0bffaa, 0x604000,
     0x10efc0, 0x12b6e0, 0x126880, 0xddc00, 0xdaca0, 0x1458d0,
     0xc541a, 0x127fa1, 0x127d25, 0x147524,
     0x52bde0, 0x52d3e8, 0x52d4fd, 0x52d4fe, 0x52d506,
     {0x0f,0xb6,0x05,0xd7,0x18,0x43,0x00,0x84}, 0x194c50, 0xe0290, 0x174510}
};

struct Module {
  std::uint8_t *base;
  const Layout *layout;
};
const Module *known_module() {
  static const Module result = []() -> Module {
    const auto module = overlay_cheat();
    if (!module)
      return {};
    wchar_t path[32768];
    const auto length = GetModuleFileNameW(module, path, static_cast<DWORD>(std::size(path)));
    if (!length || length >= std::size(path))
      return {};
    std::ifstream input(std::filesystem::path(path), std::ios::binary);
    std::array<unsigned char, 32> hash{};
    if (!input || !hash_save_bytes(input, hash))
      return {};
    const auto layout = std::ranges::find(layouts, hash, &Layout::digest);
    if (layout == std::end(layouts))
      return {};
    auto *base = reinterpret_cast<std::uint8_t *>(module);
    const auto *nt = reinterpret_cast<const IMAGE_NT_HEADERS64 *>(base + reinterpret_cast<const IMAGE_DOS_HEADER *>(base)->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != layout->timestamp || nt->OptionalHeader.SizeOfImage != layout->image_size)
      return {};
    HMODULE held{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(base), &held) || held != module)
      return {};
    return {base, layout}; // Keep the exact image resident for the lifetime of its callbacks.
  }();
  return result.layout ? &result : nullptr;
}

struct Frame {
  Values observed = empty_values();
  Values requested = empty_values();
  bool applied = false, saw_tactics = false;
  bool mirror_main = false, mirror_council = false;
  std::uint8_t *main_window = nullptr, *council_window = nullptr;
};
thread_local Frame *current_frame = nullptr;
std::mutex state_lock;
Values latest = empty_values(), requested = empty_values();
std::atomic<unsigned> scans{};
std::atomic<bool> bound{};
ui_detail::Hook checkbox_hook{}, visible_hook{}, render_hook{}, begin_hook{};

void scan() {
  if (bound.load(std::memory_order_acquire))
    scans.store(2, std::memory_order_release); // First appearance can skip contents for one frame.
}
void request(int id, int value) {
  if (!bound.load(std::memory_order_acquire) || id < 0 || static_cast<size_t>(id) >= std::size(settings) || (value != 0 && value != 1))
    return;
  std::lock_guard lock(state_lock);
  if (latest[id] >= 0) {
    requested[id] = static_cast<std::int8_t>(value);
    scan();
  }
}

bool checkbox(const char *label, bool *value) {
  const bool pressed = reinterpret_cast<bool (*)(const char *, bool *)>(checkbox_hook.original)(label, value);
  if (!current_frame || !label || !value)
    return pressed;
  auto entry = std::ranges::find(settings, std::string_view(label), &Setting::label);
  if (entry == std::end(settings))
    return pressed;
  if (entry->label == tactics_setting.label)
    current_frame->saw_tactics = true;
  const auto id = entry - settings;
  // ItemAdd publishes this item's flags, including BeginDisabled and SetNextItemFlag.
  const auto &module = *known_module();
  const auto context = *reinterpret_cast<std::uint8_t **>(module.base + module.layout->context);
  const auto window = context ? *reinterpret_cast<std::uint8_t **>(context + 0x4078) : nullptr;
  if (!window || window[0xcf] || (*reinterpret_cast<const int *>(context + 0x4a04) & 4) ||
      (*reinterpret_cast<const int *>(context + 0x4a3c) & 4))
    return pressed;
  current_frame->observed[id] = *value;
  const auto want = std::exchange(current_frame->requested[id], std::int8_t{-1});
  if (want < 0 || *value == (want != 0))
    return pressed;
  *value = want != 0;
  current_frame->applied = true;
  return true; // The original caller performs its apply, rollback, notification and save.
}

constexpr int no_settings_input_or_focus = (1 << 8) | (1 << 9) | (1 << 12) | (1 << 13) | (3 << 16);

bool begin_window(const char *title, bool *open, int flags) {
  const auto original = reinterpret_cast<bool (*)(const char *, bool *, int)>(begin_hook.original);
  if (!current_frame)
    return original(title, open, flags);
  const auto &module = *known_module();
  auto *base = module.base;
  const auto &layout = *module.layout;
  const auto caller = _ReturnAddress();
  const bool main = current_frame->mirror_main && (caller == base + layout.main_begin_a || caller == base + layout.main_begin_b);
  const bool council = current_frame->mirror_council && caller == base + layout.council_begin;
  if (!main && !council)
    return original(title, open, flags);
  // Separate ImGui IDs preserve the real windows' focus, collapse and saved layout.
  const bool submit = original(main ? "###S8PaletteCheatMain" : "###S8PaletteCheatCouncil", nullptr,
                               flags | no_settings_input_or_focus);
  auto *context = *reinterpret_cast<std::uint8_t **>(base + layout.context);
  (main ? current_frame->main_window : current_frame->council_window) =
      *reinterpret_cast<std::uint8_t **>(context + 0x4078);
  return submit;
}

bool menu_visible() {
  const bool visible = reinterpret_cast<bool (*)()>(visible_hook.original)();
  const auto *module = known_module();
  return visible || (module && bound.load(std::memory_order_acquire) && scans.load(std::memory_order_acquire) &&
                     _ReturnAddress() == module->base + module->layout->visible_return);
}

void render() {
  auto original = reinterpret_cast<void (*)()>(render_hook.original);
  unsigned remaining = scans.load(std::memory_order_acquire);
  if (!bound.load(std::memory_order_acquire) || !remaining ||
      !scans.compare_exchange_strong(remaining, remaining - 1)) {
    original();
    return;
  }
  const auto &module = *known_module();
  auto *base = module.base;
  const auto &layout = *module.layout;
  auto *engine = *reinterpret_cast<std::uint8_t **>(base + layout.engine);
  if (!engine || !*reinterpret_cast<void **>(base + layout.context)) {
    {
      std::lock_guard lock(state_lock);
      latest = requested = empty_values();
    }
    original();
    return;
  }
  Frame frame;
  {
    std::lock_guard lock(state_lock);
    frame.requested = requested;
    requested.fill(-1);
  }
  // Sample in the cheat's own ImGui frame. Draft checkbox pointers may point to the
  // caller's stack and must never be retained. Window state is restored in this frame.
  const auto find_window = reinterpret_cast<std::uint8_t *(*)(unsigned)>(base + layout.find_window);
  auto *main = find_window(0x8cd1db8a); // ImHashStr("###SAM8_CHEAT")
  auto *council = find_window(0x5aa9980e); // ImHashStr("###MonthlyCouncilSettings")
  auto &expanded_request = base[layout.expand];
  auto &collapsed_flag = base[layout.collapsed];
  const auto was_collapsed = main ? main[0xcd] : collapsed_flag;
  const auto was_shown = engine[8];
  const auto old_expand = expanded_request;
  const auto old_collapsed = collapsed_flag;
  const auto council_was_shown = base[layout.council_open];
  frame.mirror_main = !was_shown || (was_collapsed && !old_expand);
  frame.mirror_council = !council_was_shown || (council && council[0xcd]);
  if (frame.mirror_main) {
    engine[8] = 1;
    expanded_request = 1;
  }
  if (frame.mirror_council)
    base[layout.council_open] = 1;
  current_frame = &frame;
  original();
  if (layout.tactics_widget && !frame.saw_tactics) {
    // The trait editor has its own checkbox renderer. Run it once even with the editor closed.
    const auto begin = reinterpret_cast<bool (*)(const char *, bool *, int)>(begin_hook.original);
    const bool submit = begin("###S8PaletteCheatTactics", nullptr, no_settings_input_or_focus);
    auto *context = *reinterpret_cast<std::uint8_t **>(base + layout.context);
    auto *window = *reinterpret_cast<std::uint8_t **>(context + 0x4078);
    if (submit)
      reinterpret_cast<void (*)()>(base + layout.tactics_widget)();
    reinterpret_cast<void (*)()>(base + layout.end_window)();
    window[0xd2] = 1;
  }
  current_frame = nullptr;
  if (frame.mirror_main) {
    engine[8] = was_shown;
    expanded_request = old_expand;
    collapsed_flag = old_collapsed;
  }
  if (frame.mirror_council)
    base[layout.council_open] = council_was_shown;
  // ImGuiWindow::Hidden, set after layout and before ImGui::Render collects draw lists.
  for (auto *window : {frame.main_window, frame.council_window})
    if (window)
      window[0xd2] = 1;
  std::lock_guard lock(state_lock);
  if (remaining == 1 && !frame.applied)
    latest = frame.observed;
  if (frame.applied)
    scan(); // Re-read the caller's committed state, including any rollback.
  // A newly appearing window may not submit its widgets on the first pass.
  if (remaining > 1)
    for (size_t i = 0; i < requested.size(); ++i)
      if (requested[i] < 0)
        requested[i] = frame.requested[i];
}

void initialize() {
  static std::atomic_flag attempted{};
  if (attempted.test_and_set())
    return;
  const auto *module = known_module();
  if (!module)
    return;
  // 「통합치트 연결」 끔: the manager leaves scripts\cheat_link_off. Read once, so it takes effect on the next start.
  std::array<wchar_t, MAX_PATH> exe{};
  const DWORD exe_length = GetModuleFileNameW(nullptr, exe.data(), MAX_PATH);
  if (exe_length && exe_length < MAX_PATH &&
      std::filesystem::exists(std::filesystem::path(exe.data(), exe.data() + exe_length).parent_path() / L"scripts" /
                              L"cheat_link_off")) {
    log_trait(L"명령 팔레트: 통합치트 연결을 꺼 두어 걸지 않음");
    return;
  }
  auto *base = module->base;
  const auto &layout = *module->layout;
  struct Binding { unsigned rva; void *callback; ui_detail::Hook *hook; std::span<const std::uint8_t> head; };
  static constexpr std::uint8_t checkbox_head[]{0x48,0x8b,0xc4,0x48,0x89,0x58,0x18,0x55};
  static constexpr std::uint8_t render_head[]{0x40,0x53,0x48,0x81,0xec,0xa0,0x00,0x00};
  static constexpr std::uint8_t begin_head[]{0x4c,0x8b,0xdc,0x55,0x56,0x57,0x49,0x8d};
  const Binding bindings[]{{layout.checkbox, reinterpret_cast<void *>(&checkbox), &checkbox_hook, checkbox_head},
                           {layout.visible, reinterpret_cast<void *>(&menu_visible), &visible_hook, layout.visible_head},
                           {layout.render, reinterpret_cast<void *>(&render), &render_hook, render_head},
                           {layout.begin, reinterpret_cast<void *>(&begin_window), &begin_hook, begin_head}};
  for (const auto &b : bindings)
    if (!std::ranges::equal(b.head, std::span(base + b.rva, b.head.size())))
      return;
  for (const auto &b : bindings) {
    const auto created = ui_detail::create_hook(base + b.rva, b.callback);
    if (!created) {
      for (const auto &previous : bindings)
        if (previous.hook->target)
          ui_detail::remove_hook(*previous.hook);
      return;
    }
    *b.hook = *created;
  }
  for (size_t i = 0; i < std::size(bindings); ++i) {
    if (ui_detail::enable_hook(*bindings[i].hook) != 0) {
      // Keep previously enabled trampolines alive for callers already in flight.
      for (size_t j = 0; j < i; ++j)
        ui_detail::disable_hook(*bindings[j].hook);
      for (size_t j = i; j < std::size(bindings); ++j)
        ui_detail::remove_hook(*bindings[j].hook);
      return;
    }
  }
  bound.store(true, std::memory_order_release);
  log_trait(std::wstring(L"명령 팔레트: 통합치트 ") + layout.version + L" 체크박스 연결");
}
} // namespace cheat_palette
