// 게임 장수 일람(교류·연회의 무장 선택 창, CDataSelectState<PersonData>)으로 장수 한 명을 고르게 한다.
// 설정은 교류(CityStateSelectCommunicatePerson, 182CD40 이 2FDC0 에 넘기는 것)와 같게 채운다. 2FDC0 은 창이 닫힐
// 때까지 기다리므로 쓰지 않고, 그 안의 띄우기(5C420)를 완료 콜백과 함께 바로 부른다.
//
// 설정(생성 1B790, 소멸 179F0): +0 후보 목록, +8 탭(교류 것 186360()+0x1214F8),
// +0x18 칸 정의 표(0x2C6F4B0),
// +0x20 1(한 명 고르기), +0x24 1, +0x30 미리 고른 목록, +0x40 후보 목록, +0x90 고른 결과 목록, +0x98 1,
// +0x130 위 안내 글, +0x214C 친밀·관계 칸의 기준 장수, +0x257E 1.
// 목록은 {함수표 0x2578A30, 손잡이} 이고 10D10 이 손잡이를 받는다. 30340 이 노드 사슬을 붙인다.
// 결과 읽기(182D0C7): 손잡이가 가리키는 번호로 개수 표(*0x34C8648)와 노드 표(*0x34C8630, 상한 *0x34C8660)를 찾고,
// 노드의 첫 칸이 고른 장수 기록이다.
struct OfficerChoiceSpec {
  std::int32_t owner;
  std::uint16_t viewer, count;
  const std::uint16_t *ids;
  const wchar_t *caption;
};

struct PendingOfficerChoice {
  int owner = 0;
  std::array<std::uintptr_t, 2> rows{}, chosen{};
  // 설정 +0x30 이 가리키는 것은 목록 뒤에 화면 상태가 붙은 묶음이다(교류는 자기 +0x38). 목록 +0, 스크롤 +0x10(실수),
  // +0x14, +0x18, 고른 줄 +0x1C(처음 -1), +0x20 바이트. 목록 하나만 두면 게임이 뒤칸을 쓰며 옆 칸을 덮는다.
  struct Preset {
    std::array<std::uintptr_t, 2> list{};
    float scroll = 0;
    std::int32_t unknown = 0, value = 0, row = -1;
    std::uint8_t flag = 0;
  } preset{};
  struct Node {
    void *officer;
    Node *next;
  };
  std::vector<Node> nodes;
  std::wstring caption;
  // 창이 닫힐 때까지 게임이 이 설정을 읽고 고른 결과를 +0x90 으로 쓴다. 띄운 뒤 바로 버리면 결과가 버린 자리에 써져 터진다.
  alignas(16) std::array<std::byte, 0x2600> config{};
  bool config_ready = false;
  // 만든 그대로의 목록(함수표·손잡이)만 지운다. 창이 닫히면 게임이 미리 고른 묶음의 목록 칸을 다른 값으로 덮어
  // 쓴다(12-09 확인: {함수표, 손잡이} → {0, 0x100000000}, 때로는 함수표는 남고 손잡이만 0x100000004). 덮인 값을
  // 목록으로 지우면 0x10A20 이 그 손잡이를 읽다가 터졌다(혼인 중개 일람을 닫을 때).
  std::array<std::uintptr_t, 3> created{};
  ~PendingOfficerChoice() {
    const std::array<std::array<std::uintptr_t, 2> *, 3> lists{&rows, &preset.list, &chosen};
    for (std::size_t i = 0; i < lists.size(); ++i) {
      auto &list = *lists[i];
      if (list[0] == native_ui_module + 0x2578A30 && list[1] && list[1] == created[i])
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10A20)(list.data());
    }
    if (config_ready)
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x179F0)(config.data());
  }
};

std::unique_ptr<PendingOfficerChoice> pending_officer_choice;
// 닫힘 콜백이 불릴 때 게임은 아직 그 창의 설정과 목록을 쥐고 있다. 다음 창이 닫힐 때 정리한다.
std::unique_ptr<PendingOfficerChoice> retired_officer_choice;

void init_game_list(std::array<std::uintptr_t, 2> &list) {
  list = {native_ui_module + 0x2578A30, 0};
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10D10)(list.data());
}

int chosen_officer(const std::array<std::uintptr_t, 2> &list) {
  const auto *handle = reinterpret_cast<const std::uint32_t *>(list[1]);
  if (!handle)
    return -1;
  const auto index = *handle;
  auto *counts = native_field<std::uint64_t *>(reinterpret_cast<void *>(native_ui_module + 0x34C8648), 0);
  auto **nodes = native_field<void **>(reinterpret_cast<void *>(native_ui_module + 0x34C8630), 0);
  const auto bound = native_field<std::uint32_t>(reinterpret_cast<void *>(native_ui_module + 0x34C8660), 0);
  if (!counts || !nodes || index >= bound || !counts[index] || !nodes[index])
    return -1;
  void *officer = native_field<void *>(nodes[index], 0);
  return officer ? native_field<std::uint16_t>(officer, 8) : -1;
}

void finish_officer_choice(void *) {
  auto pending = std::move(pending_officer_choice);
  if (!pending)
    return;
  const int chosen = chosen_officer(pending->chosen);
  const int owner = pending->owner;
  // 이 콜백 안에서는 게임이 아직 방금 닫힌 창의 설정과 목록을 쥐고 있다. 그 앞 창 것만 여기서 정리한다.
  retired_officer_choice = std::move(pending);
  // 「닫힘」 알림 안에서는 새 창을 띄울 수 없다(native_ui_api). 고른 결과는 「고름」으로 먼저 보내 모드가 그 안에서
  // 다음 창을 띄우게 하고, 「닫힘」은 모드 쪽 창 정리만 한다. 고르지 않고 닫으면 -1 이다.
  dispatch_mod_event(Event::Select, owner, chosen);
  dispatch_mod_event(Event::Closing, owner, chosen);
}



// wait: 게임 작업(로직 스레드, 관리자 +0x48) 안에서 교류처럼 2FDC0 으로 띄우고 닫힐 때까지 기다린다. 이때는 고른
// 장수 번호 + 1 을 돌려준다(0 은 고르지 않음). 그 뒤의 대사·확인창도 같은 작업 안에서 기다리며 띄울 수 있다.
std::int64_t show_officer_choice(const OfficerChoiceSpec &spec, bool wait) {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  if (wait && !native_field<void *>(manager, 0x48))
    return static_cast<int>(Status::InvalidBinding);
  if (pending_officer_choice || (!wait && spec.owner <= 0) || !spec.ids || spec.count == 0 || spec.count > 1000 || !spec.caption)
    return static_cast<int>(Status::InvalidApi);
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root)
    return static_cast<int>(Status::InvalidBinding);

  auto pending = std::make_unique<PendingOfficerChoice>();
  pending->owner = spec.owner;
  pending->caption = spec.caption;
  for (std::uint16_t i = 0; i < spec.count; ++i) {
    const auto id = spec.ids[i];
    void *officer = id && id < 0x1450 ? native_field<void *>(root, 0x21BDF0 + std::size_t{id} * 8) : nullptr;
    if (!officer)
      continue;
    pending->nodes.push_back({officer, nullptr});
  }
  if (pending->nodes.empty())
    return static_cast<int>(Status::InvalidApi);
  for (std::size_t i = 0; i + 1 < pending->nodes.size(); ++i)
    pending->nodes[i].next = &pending->nodes[i + 1];

  init_game_list(pending->rows);
  init_game_list(pending->preset.list);
  init_game_list(pending->chosen);
  auto *first = pending->nodes.data();
  PendingOfficerChoice::Node *end = nullptr;
  reinterpret_cast<void (*)(void *, void *, void *)>(native_ui_module + 0x30340)(pending->rows.data(), &first, &end);
  pending->created = {pending->rows[1], pending->preset.list[1], pending->chosen[1]};

  auto &config = pending->config;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1B790)(config.data());
  pending->config_ready = true;
  // 교류 탭 그대로(182D013): 고친 탭·연회 탭·임무 배정 탭은 모두 게임이 터졌다.
  auto *tabs = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x186360)() + 0x1214F8;
  native_field<void *>(config.data(), 0) = pending->rows.data();
  native_field<void *>(config.data(), 8) = tabs;
  native_field<std::uintptr_t>(config.data(), 0x18) = native_ui_module + 0x2C6F4B0;
  native_field<int>(config.data(), 0x20) = 1;
  native_field<int>(config.data(), 0x24) = 1;
  native_field<int>(config.data(), 0x28) = 0;
  native_field<void *>(config.data(), 0x30) = &pending->preset;
  native_field<void *>(config.data(), 0x40) = pending->rows.data();
  native_field<void *>(config.data(), 0x90) = pending->chosen.data();
  native_field<int>(config.data(), 0x98) = 1;
  // 교류(182D07A~182D0AA)가 채우는 나머지: +0x118 0x526, +0x124 고른 줄(처음 -1), +0x2140 기본 글.
  native_field<int>(config.data(), 0x118) = 0x526;
  native_field<int>(config.data(), 0x124) = -1;
  native_field<void *>(config.data(), 0x2140) = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2C0A268), 0);
  native_field<const wchar_t *>(config.data(), 0x130) = pending->caption.c_str();
  native_field<int>(config.data(), 0x214C) = spec.viewer;
  native_field<std::uint8_t>(config.data(), 0x257E) = 1;

  if (wait) {
    // 2FDC0 은 설정을 베껴 띄우고(+0x257E 는 둘째 인자로 정함) 창이 닫히면 돌아온다. 베낀 것은 스스로 지운다.
    {
      const DispatchYield yield;
      reinterpret_cast<int (*)(void *, int)>(native_ui_module + 0x2FDC0)(config.data(), 1);
    }
    return chosen_officer(pending->chosen) + 1;
  }
  pending_officer_choice = std::move(pending);
  std::function<void(void *)> completed = finish_officer_choice;
  reinterpret_cast<void (*)(void *, const char *, void *, std::function<void(void *)> *)>(native_ui_module + 0x5C420)(
      manager, "CDataSelectState<PersonData>", config.data(), &completed);
  return 0;
}
