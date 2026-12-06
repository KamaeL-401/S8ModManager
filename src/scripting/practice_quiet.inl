// 약속 대결용 「조용한」 원본 대련·토론과 여러 줄 대사. 조사: docs/research/practice-scene-only.md.
//
// 조용한 대결: start_practice 가 quiet 로 부르는 동안만, 원본 0x1856A00 과 장면 끝 처리 0x14A5460 안의 호출 중
// 수락·마무리 대사, 경험·알림·장면 안 대사, 친밀, 행동력 차감을 원본 호출 자리(돌아올 주소)로 가려 건너뛴다.
// 같은 함수들은 범용이라 플래그만으로 막지 않고 돌아올 주소까지 본다. 승패 기록 칸은 start_practice 가 되돌린다.
//
// 여러 줄 대사: 원본 0x1856A00 이 대사 한 줄을 띄우는 방식(0x18572A1~0x18573CC)을 그대로 따라, 줄마다 0x2128 바이트
// 덩어리(0xB3D40 초기화, 0x17204C0 로 글자 펼침, +0x2008·+0x2028 화자)를 목록(0xB4A00 머리, 0xD41E0 붙이기)에 담아
// 0xB3E80 한 번으로 띄운다. 원본은 줄마다 따로 띄우지만 여기서는 줄 여러 개를 한 목록에 넣는다.

std::atomic<bool> practice_quiet{false};
// 「중원의 논객」 현자처럼 원본 거절 판정(0x179DC10)이 신분 종류 14 라서 0 을 돌려주는 상대를, 그 대결 동안만 받아 준다.
std::atomic<void *> practice_forced_rival{nullptr};
ui_detail::Hook practice_ready_hook{};
std::uint8_t practice_ready(void *officer) {
  if (officer && officer == practice_forced_rival.load(std::memory_order_acquire))
    return 1;
  return reinterpret_cast<std::uint8_t (*)(void *)>(practice_ready_hook.original)(officer);
}

bool practice_quiet_site(std::uintptr_t back) {
  static constexpr std::uintptr_t sites[]{
      // 0x1856A00 의 0xB3E80(대사) 다섯 곳
      0x18571E3, 0x18573C7, 0x1857534, 0x1857651, 0x1857881,
      // 0x1856A00 의 0x17ACE20(친밀)
      0x1857909,
      // 0x14A5460 의 경험·알림·장면 안 대사
      0x14A58CD, 0x14A5A09, 0x14A563B, 0x14A5909, 0x14A60E1, 0x14A624A};
  if (!practice_quiet.load(std::memory_order_acquire))
    return false;
  for (const auto site : sites)
    if (back == native_ui_module + site)
      return true;
  return false;
}

using QuietCall = std::uint64_t (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                                    std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
ui_detail::Hook quiet_talk_hook{}, quiet_intimacy_hook{}, quiet_experience_hook{}, quiet_notice_hook{},
    quiet_scene_line_hook{}, quiet_cost_hook{};
// 0xAF530(한 줄 대사)은 game_binding.cpp 가 첫 바이트를 확인하므로 훅을 걸지 않는다.

// 인자는 열 개까지 그대로 넘긴다(스택 인자를 받는 함수가 있다).
#define S8_QUIET_DETOUR(name, hook)                                                                                    \
  std::uint64_t name(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d, std::uint64_t e,            \
                     std::uint64_t f, std::uint64_t g, std::uint64_t h, std::uint64_t i, std::uint64_t j) {          \
    if (practice_quiet_site(reinterpret_cast<std::uintptr_t>(_ReturnAddress())))                                      \
      return 0;                                                                                                       \
    return reinterpret_cast<QuietCall>(hook.original)(a, b, c, d, e, f, g, h, i, j);                                  \
  }
S8_QUIET_DETOUR(quiet_talk, quiet_talk_hook)
S8_QUIET_DETOUR(quiet_intimacy, quiet_intimacy_hook)
S8_QUIET_DETOUR(quiet_experience, quiet_experience_hook)
S8_QUIET_DETOUR(quiet_notice, quiet_notice_hook)
S8_QUIET_DETOUR(quiet_scene_line, quiet_scene_line_hook)
#undef S8_QUIET_DETOUR

// 행동력 차감 0x1856970 은 0x1856A00 에서만 불리므로 플래그만 본다. 비용은 모드가 이행했을 때 따로 깎는다.
void quiet_cost(void *a, void *b, std::uint64_t debate) {
  if (practice_quiet.load(std::memory_order_acquire))
    return;
  reinterpret_cast<void (*)(void *, void *, std::uint64_t)>(quiet_cost_hook.original)(a, b, debate);
}

// 여러 줄 대사. data 는 줄마다 {u16 화자 번호, u16 글자 수, 글자(UTF-16, 끝 0 없음)} 을 잇댄 것. 최대 10줄.
std::int64_t show_talk_lines(const void *data, std::uint32_t bytes) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || !data || bytes < 4 || bytes > 16384)
    return static_cast<std::int64_t>(Status::InvalidApi);
  void *me = native_field<void *>(root, 0xE0);
  struct Line {
    void *speaker;
    std::wstring text;
  };
  std::vector<Line> lines;
  const auto *cursor = static_cast<const std::byte *>(data), *end = cursor + bytes;
  while (cursor + 4 <= end && lines.size() < 10) {
    std::uint16_t id, length;
    std::memcpy(&id, cursor, 2);
    std::memcpy(&length, cursor + 2, 2);
    cursor += 4;
    if (id == 0 || id >= 0x1450 || length == 0 || length > 0x400 || cursor + length * 2 > end)
      return static_cast<std::int64_t>(Status::InvalidApi);
    void *speaker = native_field<void *>(root, 0x21BDF0 + static_cast<std::size_t>(id) * 8);
    if (!speaker)
      return static_cast<std::int64_t>(Status::InvalidBinding);
    std::wstring text(length, L'\0');
    std::memcpy(text.data(), cursor, length * 2);
    cursor += length * 2;
    lines.push_back({speaker, std::move(text)});
  }
  if (lines.empty() || cursor != end)
    return static_cast<std::int64_t>(Status::InvalidApi);

  struct List {
    void *head;
    std::size_t size;
  } list{};
  list.head = reinterpret_cast<void *(*)(void *, void *, void *)>(native_ui_module + 0xB4A00)(nullptr, nullptr, nullptr);
  auto blob = std::make_unique<std::byte[]>(0x2128);
  for (const auto &line : lines) {
    void *partner = line.speaker == me ? nullptr : me;
    for (const auto &other : lines)
      if (other.speaker != line.speaker) {
        partner = other.speaker;
        break;
      }
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0xB3D40)(blob.get());
    native_field<std::uint16_t>(blob.get(), 0x2038) = 0x43; // 원본 줄 종류 값(0x1857450 의 수락 줄)
    native_field<void *>(blob.get(), 0x2040) = line.speaker;
    native_field<void *>(blob.get(), 0x2048) = partner;
    std::memset(blob.get(), 0, 0x2000);
    reinterpret_cast<void (*)(void *, const wchar_t *, int)>(native_ui_module + 0x17204C0)(blob.get(), line.text.c_str(),
                                                                                           0xFFF);
    native_field<void *>(blob.get(), 0x2008) = line.speaker;
    native_field<void *>(blob.get(), 0x2028) = line.speaker;
    void *last = native_field<void *>(list.head, 8);
    void *node = reinterpret_cast<void *(*)(void *, void *, void *, void *)>(native_ui_module + 0xD41E0)(
        &list, list.head, last, blob.get());
    ++list.size;
    native_field<void *>(list.head, 8) = node;
    *static_cast<void **>(last) = node;
  }
  {
    const DispatchYield yield;
    reinterpret_cast<void (*)(void *, int, int, void *, std::uint8_t)>(native_ui_module + 0xB3E80)(&list, 0, 1, nullptr,
                                                                                                    0);
  }
  // 원본 끝 정리(0x1857943~0x185796C): 덩어리 안 객체(+0x2060) 정리, 줄 비우기, 머리 해제.
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0xB3DE0)(blob.get() + 0x2060);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0xB4980)(&list);
  void *allocator = native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)(), 0x28);
  auto *allocator_table = native_field<std::uintptr_t *>(allocator, 0);
  reinterpret_cast<void (*)(void *, void *)>(allocator_table[0x58 / 8])(allocator, list.head);
  return static_cast<std::int64_t>(lines.size());
}

// 원본 「기라성」(932) 장면 명령 610 의 기재 고르기(0x1BC6F10)를 그대로 부른다. 인자는 장면 명령 덩어리
// {명령 번호, 장수}이고, 장수 번호는 0x1B45C10 이 그대로 돌려준다. 기재가 셋이면 바꿀 칸부터 묻고, 고른 기재를
// 장수 +0x88 + 칸×8 에 쓴 뒤 「기재 습득」 결과 줄(0x1BC6A00)을 쌓는다.
std::int64_t pick_talent(std::uint64_t target) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || target == 0 || target >= 0x1450)
    return static_cast<std::int64_t>(Status::InvalidApi);
  auto *officer = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(target) * 8);
  if (!officer || read_native<std::uintptr_t>(officer).value_or(0) != native_ui_module + 0x2688548)
    return static_cast<std::int64_t>(Status::InvalidBinding);
  std::array<void *, 3> before{};
  std::memcpy(before.data(), officer + 0x88, sizeof(before));
  std::int32_t command[2]{610, static_cast<std::int32_t>(target)};
  {
    const DispatchYield yield;
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BC6F10)(command);
  }
  return std::memcmp(before.data(), officer + 0x88, sizeof(before)) != 0 ? 1 : 0;
}

std::int64_t set_officer_city(std::uint64_t target, std::int64_t city_id) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || target == 0 || target >= 0x1450 || city_id < 0 || city_id > native_max_city_id())
    return static_cast<std::int64_t>(Status::InvalidApi);
  auto *officer = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(target) * 8);
  if (!officer || read_native<std::uintptr_t>(officer).value_or(0) != native_ui_module + 0x2688548)
    return static_cast<std::int64_t>(Status::InvalidBinding);
  void *city = city_id ? native_field<void *>(root, native_city_offset() + static_cast<std::size_t>(city_id) * 8) : nullptr;
  if (city_id && !city)
    return static_cast<std::int64_t>(Status::InvalidBinding);
  auto &slot = native_field<std::byte *>(officer, 0x20);
  const std::int64_t previous = slot ? read_native<std::uint8_t>(slot + 8).value_or(0) : 0;
  slot = static_cast<std::byte *>(city);
  return previous;
}

// 조사: docs/research/sage-effects.md. 원본 연명 명령 770(처리 0x670CB0)은 +0x309 를 1 로 켜는 것이 전부다.
std::int64_t sage_officer(std::uint64_t target, std::int64_t kind) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || target == 0 || target >= 0x1450 || kind < 0 || kind > 7)
    return static_cast<std::int64_t>(Status::InvalidApi);
  auto *officer = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(target) * 8);
  if (!officer || read_native<std::uintptr_t>(officer).value_or(0) != native_ui_module + 0x2688548 ||
      !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x16F8A40)(officer))
    return static_cast<std::int64_t>(Status::InvalidBinding);
  if (kind == 0)
    return native_field<std::uint8_t>(officer, 0x309) != 0 ? 1 : 0;
  if (kind == 1) {
    native_field<std::uint8_t>(officer, 0x309) = 1;
    return 1;
  }
  if (kind >= 3) {
    // 원본 621 처리(0x1BC5F60): {명령, 대상, 종류 1~5, 단계 1~3(25/50/100), 알림, 무리}.
    std::int32_t command[6]{621, static_cast<std::int32_t>(target), static_cast<std::int32_t>(kind - 2), 3, 0, 0};
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BC5F60)(command);
    return 1;
  }
  void *me = native_field<void *>(root, 0xE0);
  return me && (native_field<void *>(officer, 0x48) == me || native_field<void *>(officer, 0x50) == me) ? 1 : 0;
}
