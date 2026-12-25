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

// 별도 마무리 각본이 있는 대련과 자객 접전은 영혼 대화를 덧붙이지 않는다.
extern "C" __declspec(dllexport) bool S8SoulContestAllowedV1() {
  return !practice_quiet.load(std::memory_order_acquire) && !assassin_dialog_group.load(std::memory_order_acquire) &&
         !native_field<std::uint8_t>(reinterpret_cast<void *>(native_ui_module + 0x2E9A58A), 0);
}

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
    if (practice_quiet_site(reinterpret_cast<std::uintptr_t>(_ReturnAddress())) ||                                            present_feast_site(reinterpret_cast<std::uintptr_t>(_ReturnAddress())))                                       \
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
// keep 이면 마지막 줄 뒤 대화 창을 닫지 않는다(0xB3E80 셋째 인자 0, 원본 교류 질문 흐름 0x1C2E500 과 같다).
// 그 뒤 ask_talk_choice 로 질문을 얹고, 다음 줄들을 keep 없이 띄워 닫는다.
std::int64_t show_talk_lines(const void *data, std::uint32_t bytes, bool keep) {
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

  // 평정 명령창에서 시작한 대화는 선택과 후속 대사까지 한 묶음이다.
  // 명령 단계 복귀는 모든 PlayerReady 처리가 끝난 뒤 council_command_main_step에서 한 번만 한다.
  if (dispatching_council_ready)
    leave_council_main_step();

  struct List {
    void *head;
    std::size_t size;
  } list{};

  list.head = reinterpret_cast<void *(*)(void *, void *, void *)>(native_ui_module + 0xB4A00)(nullptr,
      nullptr, nullptr);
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
    reinterpret_cast<void (*)(void *, const wchar_t *, int)>(native_ui_module + 0x17204C0)(blob.get(),
        line.text.c_str(),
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
    reinterpret_cast<void (*)(void *, int, int, void *, std::uint8_t)>(native_ui_module + 0xB3E80)(&list, 0,
        keep ? 0 : 1, nullptr,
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

// 원본 질문 띠와 가로 단추(EventMenuDlg, 0x17D8A00(단추 글 배열, 수, 질문, 사건 화면 0, 0, 0, 표지 0)). 원본 교류
// 줄 흐름(0x1C2E500)이 같은 인자로 부른다. 창 상태를 쌓고 닫힐 때까지 기다린 뒤 고른 번호를 돌려준다(0부터, 없으면 -1).
// 게임 작업([0xF0B0()+0x48])이 아니면 원본이 곧바로 -1 을 돌려준다. 스택을 약 8KB 쓴다.
std::int64_t ask_talk_choice(const void *data, std::uint32_t bytes) {
  if (!data || bytes < 8 || bytes > 8192)
    return static_cast<std::int64_t>(Status::InvalidApi);

  const auto *cursor = static_cast<const std::byte *>(data), *end = cursor + bytes;
  auto take = [&](std::wstring &out) {
    std::uint16_t length;
    if (cursor + 2 > end)
      return false;

    std::memcpy(&length, cursor, 2);
    cursor += 2;
    if (length == 0 || length > 0x400 || cursor + length * 2 > end)
      return false;

    out.assign(length, L' ');
    std::memcpy(out.data(), cursor, length * 2);
    cursor += length * 2;

    return true;
  };

  std::uint16_t count;
  std::memcpy(&count, cursor, 2);
  cursor += 2;
  std::wstring question;
  if (count < 2 || count > 3 || !take(question))
    return static_cast<std::int64_t>(Status::InvalidApi);

  std::wstring labels[3];
  const wchar_t *pointers[3]{};

  for (int i = 0; i < count; ++i) {
    if (!take(labels[i]))
      return static_cast<std::int64_t>(Status::InvalidApi);
    pointers[i] = labels[i].c_str();
  }

  if (cursor != end)
    return static_cast<std::int64_t>(Status::InvalidApi);

  using Ask = int (*)(const wchar_t *const *, int, const wchar_t *, void *, void *, void *, float *);
  const DispatchYield yield;
  return reinterpret_cast<Ask>(native_ui_module + 0x17D8A00)(pointers, count, question.c_str(), nullptr,
      nullptr, nullptr,
                                                             nullptr);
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

  void *city = city_id
      ? native_field<void *>(root, native_city_offset() + static_cast<std::size_t>(city_id) * 8) : nullptr;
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
  if (!root || target == 0 || target >= 0x1450 || kind < 0 || kind > 13)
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

  if (kind == 13) // 행동력 상한(원본 가산 0x16F6290 이 자르는 값). 행동력은 +0xEE.
    return reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x16F6330)(officer);

  if (kind >= 3) {
    // 원본 621 처리(0x1BC5F60): {명령, 대상, 종류 1~5, 단계 1~3(25/50/100), 알림, 무리}. 3~7 은 100, 8~12 는 25.
    const bool quarter_step = kind >= 8;
    std::int32_t command[6]{621, static_cast<std::int32_t>(target),
        static_cast<std::int32_t>(quarter_step ? kind - 7 : kind - 2),
                            quarter_step ? 1 : 3, 0, 0};

    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BC5F60)(command);
    return 1;
  }

  void *me = native_field<void *>(root, 0xE0);
  return me && (native_field<void *>(officer, 0x48) == me || native_field<void *>(officer, 0x50) == me) ? 1 : 0;
}

// 조사: docs/design/Wind_Gyeonhui_Swap.md 2.6·2.7. 원작 장면 명령의 실행 처리에 인자 배열을 넘긴다(621 선례와 같은 모양).
// 원작 동맹 수락 예상. 인공지능 동맹 판단(0x1445931)과 같은 인자로 0x1940860 을 부른다: 상대 세력 기록, 사절, 사절,
// 예물 종류 1(금), 금액(설정 +0x39B4), 명품 없음, 결과 칸, 나머지 0. 결과 칸 첫 바이트 1 이 수락이다. 대화·실행은 하지 않는다.
std::int64_t predict_alliance(std::uint64_t envoy_id, std::int64_t lord_id) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || envoy_id == 0 || envoy_id >= 0x1450 || lord_id <= 0 || lord_id >= 0x1450)
    return static_cast<std::int64_t>(Status::InvalidApi);

  auto officer = [&](std::uint64_t id) {
    auto *found = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(id) * 8);
    return found && read_native<std::uintptr_t>(found).value_or(0) == native_ui_module + 0x2688548 ? found : nullptr;
  };

  auto *envoy = officer(envoy_id);
  auto *lord = officer(static_cast<std::uint64_t>(lord_id));
  auto *force = lord ? native_field<std::byte *>(lord, 0x18) : nullptr;
  if (!envoy || !force || !native_field<std::byte *>(envoy, 0x18))
    return static_cast<std::int64_t>(Status::InvalidBinding);

  auto *settings = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x685840)();
  const auto gold = settings ? native_field<std::int32_t>(settings, 0x39B4) : 0;

  struct alignas(8) {
    std::uint8_t accepted, reason; std::uint8_t pad[6]; void *first, *second;
  } result{0, 0x19, {}, nullptr, nullptr};

  using Predict =
      void (*)(void *, void *, void *, std::uint8_t, std::int32_t, void *, void *, std::int32_t, void *, void *,
                           std::uint8_t, std::uint8_t);
  reinterpret_cast<Predict>(native_ui_module + 0x1940860)(force, envoy, envoy, 1, gold, nullptr, &result, 0, nullptr,
                                                         nullptr, 0, 0);
  return result.accepted | (static_cast<std::int64_t>(result.reason) << 8);
}

std::int64_t officer_fate(std::uint64_t target, std::int64_t argument) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  const auto kind = static_cast<int>(argument >> 16);
  const auto value = static_cast<std::int32_t>(argument & 0xFFFF);
  if (!root || target == 0 || target >= 0x1450 || kind < 1 || kind > 4)
    return static_cast<std::int64_t>(Status::InvalidApi);

  auto *officer = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(target) * 8);
  if (!officer || read_native<std::uintptr_t>(officer).value_or(0) != native_ui_module + 0x2688548)
    return static_cast<std::int64_t>(Status::InvalidBinding);

  if (kind == 4) {
    // 도시의 장수 목록은 전체 장수 목록(뿌리 +0x38)을 장수 +0x20 으로 거른 것이다. 신분 쓰기(720)는 이 목록에 넣지 않아,
    // 원작 등장 명령(0x1BB4BB0)처럼 따로 0x16C6F30 을 불러야 한다. 이미 있으면 원작이 건너뛴다.
    const auto *role = native_field<std::byte *>(officer, 0x10);
    const auto current = role ? read_native<std::uint8_t>(role + 8).value_or(0) : 0;
    if (current < 1 || current > 11 || !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x16F8A40)(officer))
      return static_cast<std::int64_t>(Status::InvalidBinding);

    reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x16C6F30)(root, officer);
    return 1;
  }

  const auto id = static_cast<std::int32_t>(target);
  std::int32_t command[8]{};
  std::uintptr_t handler = 0;
  if (kind == 1) {
    command[0] = 750, command[1] = id, command[3] = 1, command[4] = 1;
    handler = 0x1BB8E70;
  } else if (kind == 2) {
    if (value < 0 || value > 14)
      return static_cast<std::int64_t>(Status::InvalidApi);
    // 넷째 칸(사유)이 목표 신분과 다르면 재야(10)는 「사직」 처리(0x17551D0)로 가서 죽은 칸 등은 바뀌지 않는다.
    // 같게 주면 일반 신분 쓰기(0x1758B30)로 간다.
    command[0] = 720, command[1] = id, command[2] = value, command[3] = value;
    handler = 0x1BBBED0;
  } else {
    if (value == 0 || value >= 0x1450)
      return static_cast<std::int64_t>(Status::InvalidApi);
    command[0] = 675, command[1] = id, command[2] = value, command[3] = 2;
    handler = 0x1BC0FA0;
  }

  // 신분 쓰기(0x1758B30)는 지금 신분이 12~14(미등장·사망·NPC)면 장수 +0x81 이 0xD 일 때만 바꾼다. 0xD 는 원작이 새로 태어난
  // 아이에게 붙이는 표지(0x178E2F6)다. 빈 칸 장수(4040 등)는 13 으로 읽혀 막히므로 그 동안만 붙였다가 되돌린다.
  auto &origin = native_field<std::uint8_t>(officer, 0x81);
  const auto saved = origin;
  auto *role = native_field<std::byte *>(officer, 0x10);
  const auto current = role ? read_native<std::uint8_t>(role + 8).value_or(0) : 0;
  if (kind == 2 && current >= 12 && current <= 14)
    origin = 0xD;

  if (kind == 1 && officer == native_field<std::byte *>(root, 0xE0)) {
    // 주인공 사망은 계승 일람 입력까지 기다린다. 그동안 화면 갱신과 입력 처리를 허용한다.
    const DispatchYield yield;
    reinterpret_cast<void (*)(void *)>(native_ui_module + handler)(command);
  } else {
    reinterpret_cast<void (*)(void *)>(native_ui_module + handler)(command);
    if (kind == 2 && current >= 12 && current <= 14) origin = saved;
  }

  return 1;
}

// 명품(ItemData, 가상표 0x26886E8): 전체 배열 root +0x574290 + 번호×8. +8 번호, +0xE 종류, +0x30 소유 장수.
// 장수의 소지품은 장수 +0x360 이 가리키는 u32 칸 번호로 전역 목록(모듈 +0x34C8630, 칸 수 +0x34C8660)을 따라간다
// (노드 {명품, 다음}). 이름은 공용 글자 표 9253 + 번호(술은 종류 23, 번호 199~218).
namespace item_detail {
std::byte *officer_at(std::byte *root, std::uint64_t id) {
  if (id == 0 || id >= 0x1450)
    return nullptr;
  auto *officer = native_field<std::byte *>(root, 0x21BDF0 + static_cast<std::size_t>(id) * 8);
  return officer && read_native<std::uintptr_t>(officer).value_or(0) == native_ui_module + 0x2688548
      ? officer : nullptr;
}

std::wstring item_name(std::uint16_t id) {
  auto *header = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C64390)).value_or(nullptr);
  if (!header)
    return {};

  auto *table = header + read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto width = read_native<std::uint16_t>(header + 0xA).value_or(4);
  const auto offset = read_native<std::uint32_t>(table + static_cast<std::size_t>(9253 + id) * width).value_or(0);
  std::wstring name;

  for (auto *p = reinterpret_cast<const wchar_t *>(table + offset); name.size() < 31; ++p) {
    const auto c = read_native<wchar_t>(p).value_or(L'\0');
    if (!c)
      break;
    name.push_back(c);
  }

  return name;
}
} // namespace item_detail

// target 장수가 가진 명품을 data 에 {u16 번호, u16 종류, u16 이름 글자 수, 이름} 으로 채운다. 결과는 개수.
std::int64_t officer_items(std::uint64_t target, void *data, std::uint32_t bytes) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  auto *officer = root ? item_detail::officer_at(root, target) : nullptr;
  if (!officer || !data)
    return static_cast<std::int64_t>(Status::InvalidApi);

  auto *bucket = native_field<std::uint32_t *>(officer, 0x360);
  const auto table = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x34C8630)).value_or(nullptr);
  const auto size = read_native<std::uint32_t>(reinterpret_cast<void *>(native_ui_module + 0x34C8660)).value_or(0);
  if (!bucket || !table)
    return 0;

  const auto index = read_native<std::uint32_t>(bucket).value_or(size);
  if (index >= size)
    return 0;

  auto *out = static_cast<std::byte *>(data);
  std::uint32_t used = 0;
  std::int64_t count = 0;

  for (auto *node = native_field<std::byte *>(table, static_cast<std::size_t>(index) * 8); node && count < 200;
       node = native_field<std::byte *>(node, 8)) {
    auto *item = native_field<std::byte *>(node, 0);
    if (!item || read_native<std::uintptr_t>(item).value_or(0) != native_ui_module + 0x26886E8)
      continue;

    const std::uint16_t id = native_field<std::uint16_t>(item, 8), kind = native_field<std::uint16_t>(item, 0xE);
    const auto name = item_detail::item_name(id);
    const std::uint16_t length = static_cast<std::uint16_t>(name.size());

    // 능력 효과: +0x22 능력 1~5(통솔·무력·지력·정치·매력), +0x23 수치(docs/research/book-reading.md).
    const std::uint8_t ability = native_field<std::uint8_t>(item, 0x22),
        amount = native_field<std::uint8_t>(item, 0x23);
    const std::uint32_t need = 8 + length * 2u;
    if (used + need > bytes)
      break;

    std::memcpy(out + used, &id, 2);
    std::memcpy(out + used + 2, &kind, 2);
    out[used + 4] = static_cast<std::byte>(ability);
    out[used + 5] = static_cast<std::byte>(amount);

    std::memcpy(out + used + 6, &length, 2);
    std::memcpy(out + used + 8, name.data(), length * 2u);
    used += need;
    ++count;
  }

  return count;
}

// item 명품이 owner 장수(0 이면 주인 없음)의 것이면 원본 소유자 바꾸기(0x17114E0)로 data 의 u16 장수에게 넘긴다.
// data 가 없으면 주인 없음으로 돌린다. 결과 1 옮김, 0 지금 주인이 owner 가 아님.
std::int64_t move_item(std::uint64_t item_id, std::int64_t owner, const void *data, std::uint32_t bytes) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || item_id == 0 || item_id > 1000 || owner < 0 || (data && bytes != 2) || (!data && bytes))
    return static_cast<std::int64_t>(Status::InvalidApi);

  auto *officer = owner ? item_detail::officer_at(root, static_cast<std::uint64_t>(owner)) : nullptr;
  const std::uint16_t to_id = data ? *static_cast<const std::uint16_t *>(data) : 0;
  auto *receiver = to_id ? item_detail::officer_at(root, to_id) : nullptr;
  if ((owner && !officer) || (to_id && !receiver))
    return static_cast<std::int64_t>(Status::InvalidBinding);

  auto *item = native_field<std::byte *>(root, 0x574290 + static_cast<std::size_t>(item_id) * 8);
  if (!item || read_native<std::uintptr_t>(item).value_or(0) != native_ui_module + 0x26886E8)
    return static_cast<std::int64_t>(Status::InvalidBinding);
  if (native_field<std::byte *>(item, 0x30) != officer)
    return 0;

  reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x17114E0)(item, receiver);
  return 1;
}
