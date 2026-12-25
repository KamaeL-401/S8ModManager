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

// 의견 탭 일람: 장수마다 입장·사유 글(후보 차례와 같은 차례). 글은 띄울 때 베낀다.
struct OfficerOpinionSpec {
  OfficerChoiceSpec choice;
  const wchar_t *const *stances;
  const wchar_t *const *reasons;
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
// 탭 묶음 기록은 0x18 바이트 칸 30개(0x2D0)다: {탭 정의, 이름 글(처음 쓸 때 채움), 글 번호(둘째 글자 표)}, 탭 정의가 0 인
// 칸이 끝. 교류 것은 관련·명성·관계·능력·개인·… 11개이고, 바로 뒤 기록도 같은 차례의 짝이다. 게임은 넘겨준 기록 뒤까지
// 쓴다(12-18: 0x2D0 만 베끼자 뒤에 붙은 명령 팔레트 목록이 덮여 터짐). 그래서 뒤쪽까지 넉넉히 베끼고, 앞의 두 기록에서
// 탭 하나만 남긴다. 창이 닫힐 때까지 읽으므로 정적으로 둔다.
// 탭 정의는 칸 번호(int) 150개, -1 이 끝이다. 칸 번호는 칸 정의 표(설정 +0x18, 0x58 바이트 칸)의 차례다:
// +0x10 폭, +0x18 글 함수(장수 → 글), +0x28 정렬 함수(값 칸, 장수), +0x48 머리글 글 번호(둘째 글자 표, 게임이 시작할 때 채움).
enum class OfficerTabs { All, Ability, Opinion, Recruit, Trust };
constexpr std::size_t tab_entry_bytes = 0x18, tab_record_bytes = 0x2D0,
    tab_entries = tab_record_bytes / tab_entry_bytes;
constexpr std::size_t ability_tab_index = 3, tab_copy_bytes = 0x1000;

alignas(16) std::array<std::byte, tab_copy_bytes> custom_tab_record{};

bool keep_one_tab(std::byte *record, void *definition, int label) {
  std::size_t end = ability_tab_index + 1;
  while (end < tab_entries && native_field<void *>(record, end * tab_entry_bytes))
    ++end;
  if (end >= tab_entries)
    return false;

  std::memcpy(record, record + ability_tab_index * tab_entry_bytes, tab_entry_bytes);
  for (std::size_t i = 1; i < tab_entries; ++i)
    std::memcpy(record + i * tab_entry_bytes, record + end * tab_entry_bytes, tab_entry_bytes);
  if (definition) {
    native_field<void *>(record, 0) = definition;
    native_field<void *>(record, 8) = nullptr; // 이름 글은 게임이 글 번호로 다시 채운다
    native_field<std::uint16_t>(record, 0x10) = static_cast<std::uint16_t>(label);
  }

  return true;
}

std::byte *one_tab(const std::byte *tabs, void *definition = nullptr, int label = 0) {
  std::memcpy(custom_tab_record.data(), tabs, tab_copy_bytes);
  if (!keep_one_tab(custom_tab_record.data(), definition, label))
    return nullptr;

  keep_one_tab(custom_tab_record.data() + tab_record_bytes, definition, label);
  return custom_tab_record.data();
}

// ── 의견 탭 ──
// 머리글·탭 이름은 둘째 글자 표([2C643A0], 공용 글자 표와 같은 모양)의 번호로 읽는다. 1575~2000 은 빈 글자라 그중 아홉에
// 우리 글을 건다. 칸 값이 표 시작에서의 u32 거리라 글은 표 뒤 4GB 안에 둔다. 게임이 표를 다시 읽으면 새 표에 다시 건다.
// 입장·사유 칸은 기재1·기재2(115·116) 칸 정의를 베낀 표에서 글 함수만 우리 것으로 바꾼 것이다.
constexpr int opinion_tab_text = 1990, opinion_stance_text = 1991, opinion_reason_text = 1992;
constexpr int recruit_tab_text = 1993, recruit_bloc_text = 1994, recruit_kind_text = 1995;
constexpr int trust_tab_text = 1996, trust_level_text = 1997, trust_office_text = 1998;
constexpr int opinion_stance_column = 115, opinion_reason_column = 116, opinion_name_column = 0xCE;
constexpr std::size_t column_kinds = 246, column_bytes = 0x58;

alignas(16) std::array<std::byte, column_kinds * column_bytes> opinion_columns{};
std::array<std::int32_t, 150> opinion_tab_definition{};
std::unordered_map<std::uint16_t, std::pair<std::wstring, std::wstring>> opinion_texts;
std::unordered_map<std::uint16_t, int> opinion_ranks;

const wchar_t *opinion_cell(void *officer, bool reason) {
  const auto id = officer ? native_field<std::uint16_t>(officer, 8) : 0;
  const auto found = opinion_texts.find(id);
  if (found == opinion_texts.end())
    return L"";

  return reason ? found->second.second.c_str() : found->second.first.c_str();
}

const wchar_t *opinion_stance_cell(void *officer) { return opinion_cell(officer, false); }
const wchar_t *opinion_reason_cell(void *officer) { return opinion_cell(officer, true); }

// 정렬 값 칸(통솔 칸 1AE2D00 과 같은 모양): +0 종류 0, +4 값, +8 기본 글, +0x10 0x7FFFFFFF, +0x18 0, +0x20 0.
void *opinion_sort(void *out, void *officer) {
  const auto id = officer ? native_field<std::uint16_t>(officer, 8) : 0;
  const auto found = opinion_ranks.find(id);
  auto *bytes = static_cast<std::byte *>(out);
  native_field<int>(bytes, 0) = 0;
  native_field<int>(bytes, 4) = found == opinion_ranks.end() ? 0x7FFFFFFF : found->second;
  native_field<void *>(bytes, 8) = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2C0A268), 0);
  native_field<int>(bytes, 0x10) = 0x7FFFFFFF;
  native_field<void *>(bytes, 0x18) = nullptr;
  native_field<int>(bytes, 0x20) = 0;

  return out;
}

bool put_opinion_labels() {
  auto *header = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C643A0)).value_or(nullptr);
  if (!header)
    return false;

  const auto count = read_native<std::uint16_t>(header + 8).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  if (count <= trust_office_text || stride < 4 || !table_offset)
    return false;

  std::byte *table = header + table_offset;
  static std::byte *labelled{};
  if (labelled == table)
    return true;

  static constexpr std::array<const wchar_t *, 9> words{L"의견", L"입장", L"사유", L"소속", L"소속 파벌", L"권유 구분",
                                                       L"일파", L"신뢰", L"직책"};
  std::wstring texts;
  std::array<std::size_t, words.size()> starts{};

  for (std::size_t i = 0; i < words.size(); ++i) {
    starts[i] = texts.size();
    texts.append(words[i]).push_back(L'\0');
  }

  auto *memory = soldier_type_text_storage(table, texts.size() * sizeof(wchar_t));
  if (!memory)
    return false;

  std::memcpy(memory, texts.data(), texts.size() * sizeof(wchar_t));
  for (std::size_t i = 0; i < words.size(); ++i) {
    const auto offset = static_cast<std::uint32_t>(memory + starts[i] * sizeof(wchar_t) - table);
    std::memcpy(table + std::size_t(opinion_tab_text + int(i)) * stride, &offset, sizeof(offset));
  }

  labelled = table;
  return true;
}

void *opinion_column_table(OfficerTabs shown) {
  const bool recruit = shown == OfficerTabs::Recruit, trust = shown == OfficerTabs::Trust;
  std::memcpy(opinion_columns.data(), reinterpret_cast<void *>(native_ui_module + 0x2C6F4B0), opinion_columns.size());

  const auto set = [](int column, const void *text, int label, int width) {
    auto *entry = opinion_columns.data() + std::size_t(column) * column_bytes;
    native_field<int>(entry, 0x10) = width;
    native_field<const void *>(entry, 0x18) = text;
    native_field<const void *>(entry, 0x28) = reinterpret_cast<const void *>(&opinion_sort);
    native_field<int>(entry, 0x48) = label;
  };

  set(opinion_stance_column, reinterpret_cast<const void *>(&opinion_stance_cell),
      trust ? trust_level_text : recruit ? recruit_bloc_text : opinion_stance_text, recruit || trust ? 0x1C0 : 0x90);
  set(opinion_reason_column, reinterpret_cast<const void *>(&opinion_reason_cell),
      trust ? trust_office_text : recruit ? recruit_kind_text : opinion_reason_text, recruit || trust ? 0x190 : 0x2C0);
  opinion_tab_definition.fill(-1);
  opinion_tab_definition[0] = opinion_name_column;
  opinion_tab_definition[1] = opinion_stance_column;
  opinion_tab_definition[2] = opinion_reason_column;

  return opinion_columns.data();
}

std::int64_t show_officer_choice(const OfficerChoiceSpec &spec, bool wait, OfficerTabs shown = OfficerTabs::All) {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  if (wait && !native_field<void *>(manager, 0x48))
    return static_cast<int>(Status::InvalidBinding);
  if (pending_officer_choice || (!wait && spec.owner <= 0) || !spec.ids || spec.count == 0 || spec.count > 1000 ||
      !spec.caption)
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
  void *columns = reinterpret_cast<void *>(native_ui_module + 0x2C6F4B0);
  if (shown == OfficerTabs::Ability) {
    if (auto *only = one_tab(tabs))
      tabs = only;
  } else if (shown != OfficerTabs::All) {
    if (!put_opinion_labels())
      return static_cast<int>(Status::InvalidBinding);

    const int label = shown == OfficerTabs::Trust ? trust_tab_text : shown == OfficerTabs::Recruit ? recruit_tab_text
        : opinion_tab_text;
    columns = opinion_column_table(shown);
    if (auto *only = one_tab(tabs, opinion_tab_definition.data(), label))
      tabs = only;
    else
      return static_cast<int>(Status::InvalidBinding);
  }

  native_field<void *>(config.data(), 0) = pending->rows.data();
  native_field<void *>(config.data(), 8) = tabs;
  native_field<void *>(config.data(), 0x18) = columns;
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
  native_field<void *>(config.data(), 0x2140) =
      native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2C0A268), 0);
  // +0x2140 은 위쪽 기준 장수 칸의 이름 글이다. 비우면 칸을 만들지 않는다(0x2637D). 탭 하나만 보일 때는 이 칸이 필요 없다.
  // +0x118 은 창이 열릴 때 머리글에 올릴 그림 번호다(0x526 교류). 번호가 있으면 게임이 머리글을 바꾸는 연출(0x1684FD0)을
  // 거는데, 파벌도가 올려 둔 머리글에서는 그 연출이 끝나지 않아 머리글이 안 보였다(12-18). 0 이면 머리글을 건드리지 않는다.
  if (shown != OfficerTabs::All) {
    native_field<void *>(config.data(), 0x2140) = nullptr;
    native_field<int>(config.data(), 0x118) = 0;
  }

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

std::int64_t show_officer_opinions(const OfficerOpinionSpec &spec, OfficerTabs shown) {
  const auto &choice = spec.choice;
  if (!spec.stances || !spec.reasons || !choice.ids || choice.count == 0 || choice.count > 1000)
    return static_cast<int>(Status::InvalidApi);

  // 앞 의견 일람이 아직 열려 있으면 그 글을 지우지 않는다(게임이 그리는 중).
  if (pending_officer_choice)
    return static_cast<int>(Status::InvalidApi);

  opinion_texts.clear();
  opinion_ranks.clear();
  std::vector<std::wstring> stance_order;

  for (std::uint16_t i = 0; i < choice.count; ++i) {
    std::wstring stance = spec.stances[i] ? spec.stances[i] : L"";
    std::wstring reason = spec.reasons[i] ? spec.reasons[i] : L"";
    auto rank = std::find(stance_order.begin(), stance_order.end(), stance);
    if (rank == stance_order.end())
      rank = stance_order.insert(stance_order.end(), stance);
    opinion_ranks[choice.ids[i]] = static_cast<int>(rank - stance_order.begin());
    opinion_texts[choice.ids[i]] = {std::move(stance), std::move(reason)};
  }

  return show_officer_choice(choice, false, shown);
}
