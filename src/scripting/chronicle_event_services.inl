#include "chronicle_slots.h"
// Mod groups 284..300, editor groups 283..244 and optional next groups 243..236.
// Never reassign a published ID. Only touch explicitly registered rows.
// - 등록: 연의전 목록을 만드는 1B16A30(목록, 1, ?, 1) 앞에서 연의전 기록 +0xC 종류, +0x48 열림, +0x58 사건 수 1,
//   +0x4A 사건 번호와 사건 기록 +0xC 유형 1, +0x10 소속 연의전을 쓴다. 목록이 사건 객체를 쥔 동안 소속이
//   비면 게임이 터지므로(140CF27) 판 동안 그대로 둔다. 지운 칸은 다음 목록 만들기 앞에서 되돌린다.
// - 실행 가능: 목록을 만든 뒤 그 사건의 상태 객체(묶음 +8 배열, 상태 +8 = 사건) +0x54 를 1(실행 가능)·2(조건 미달)로
//   둔다. 완료(사건 +0xFD)면 게임이 3 으로 맞추므로 건드리지 않는다.
// - 제목: 묶음 제목은 공용 글자 표 칸 0x46D4 + 연의전 +0xA, 하위 사건 제목은 칸 0x3D72 + 사건 +0xA 다(170D800,
//   17101F0). 그 읽는 자리에서 우리 글로 바꿔치기한다(install_chronicle_title_redirect). 걸지 못하면 예전처럼
//   빈 칸의 위치만 우리 글자로 돌린다.
// - 실행: 1B8E720(사건 번호, 0) 이 게임의 실행(확인창 「예」 뒤)이다. 각본이 없는 사건이라 원래 함수는 완료만 적고
//   돌아온다. 그 뒤 Event::ChronicleEventRun(칸)을 보내 모드가 연출을 띄우게 한다.
constexpr std::size_t mod_chronicle_romances = chronicle_slots::groups;
constexpr std::size_t mod_chronicle_stages = chronicle_slots::stages;
constexpr std::size_t mod_chronicle_slots = chronicle_slots::units;
constexpr std::uint32_t chronicle_group_title_text = 0x46D4;
constexpr std::uint32_t chronicle_event_title_text = 0x3D72;

// 0x1B147E0 copies 0x240-byte condition rows to state+0x18 and counts top-level predicates.
struct ChronicleConditionRow {
  std::uint32_t opcode{100000};
  wchar_t text[280]{};
  std::int32_t met{}, depth_delta{}, hidden{};
};

static_assert(sizeof(ChronicleConditionRow) == 0x240 && offsetof(ChronicleConditionRow, met) == 0x234);

struct ModChronicle {
  bool used = false;
  bool available = false;
  std::uint8_t kind = 0;
  std::uint32_t description = 0; // 설명 글 칸 키(그룹*20000+칸), 0 이면 없음
  std::wstring group_title, title;
  std::array<std::uint16_t, 3> officers{};
  std::uint16_t deadline_year{};
  std::uint8_t deadline_month{};
  bool details{};
  std::wstring result_preview;
  std::vector<ChronicleConditionRow> conditions;
  std::wstring summary;  // 오른쪽 사건 제목 아래 설명 줄(원작은 게임 글 키). 비면 description 키를 쓴다.
  bool dormant = false;  // 숨은 조건을 못 채웠다: 원작 혼인 연의전처럼 미발생(상태 0)으로 둔다.
};

std::mutex mod_chronicle_mutex;
std::array<ModChronicle, mod_chronicle_slots> mod_chronicles{};

struct ChronicleDetails {
  std::array<std::byte *, 3> officers{};
  std::uint16_t year{};
  std::uint8_t month{};
};

struct ChronicleBinding {
  std::byte *romance{};
  std::byte *event{};
  std::uint8_t kind{};
  std::uint64_t version{};
  std::uint8_t original_open{};
  bool details_owned{};
  std::array<bool, 3> officer_claims{};
  bool date_claim{};
  ChronicleDetails original{}, published{};
};

std::array<ChronicleBinding, mod_chronicle_slots> mod_chronicle_bindings{};
std::array<bool, mod_chronicle_slots> mod_chronicle_announced{};
std::array<bool, mod_chronicle_slots> mod_chronicle_rearm{};   // 다음 목록 만들기 앞에서 완료를 지울 칸
std::array<std::uint64_t, mod_chronicle_slots> mod_chronicle_versions{};
std::array<bool, mod_chronicle_slots> mod_chronicle_running{};

struct ChronicleWorld {
  std::byte *game{};
  std::uint32_t generation{};
  bool operator==(const ChronicleWorld &) const = default;
};

ChronicleWorld mod_chronicle_world{};

ChronicleWorld current_chronicle_world() {
  std::lock_guard lock(native_ui_mutex);
  return {native_ui_module ? *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8) : nullptr,
          world_save_generation};
}

// One line per state change. Keep the last visits across restarts so a report opened
// before the next game loads still contains the incident. Call with mod_chronicle_mutex held.
enum class ChronicleTrace { Registration, Binding, List, Count };
std::array<std::string, static_cast<size_t>(ChronicleTrace::Count)> chronicle_last_trace{};

void trace_founding(ChronicleTrace stage, const std::string &message) {
  auto &previous = chronicle_last_trace[static_cast<size_t>(stage)];
  if (message == previous)
    return;

  wchar_t exe[MAX_PATH]{};
  const auto length = GetModuleFileNameW(nullptr, exe, MAX_PATH);
  if (!length || length == MAX_PATH)
    return;

  const auto file = std::filesystem::path(exe).parent_path() / L"scripts" / L"chronicle-1100.log";
  std::error_code error;
  const auto size = std::filesystem::file_size(file, error);
  std::ofstream out(file, std::ios::binary | (!error && size > 32768 ? std::ios::trunc : std::ios::app));
  if (!out)
    return;

  SYSTEMTIME now{};
  GetLocalTime(&now);
  char stamp[32]{};
  sprintf_s(stamp, "%04u-%02u-%02u %02u:%02u:%02u ", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
      now.wSecond);
  out << stamp << "판 " << mod_chronicle_world.generation << " " << message << "\n";
  if (out)
    previous = message;
}

// Retire requests when a scenario or save changes. The existing registry rebuild
// releases any still-owned rows. Old row pointers are never dereferenced on load.
void synchronize_chronicle_world(ChronicleWorld world) {
  if (world == mod_chronicle_world)
    return;

  if (world.game != mod_chronicle_world.game)
    mod_chronicle_bindings.fill({});
  mod_chronicle_world = world;
  chronicle_last_trace.fill({});
  mod_chronicles.fill({});
  mod_chronicle_announced.fill(false);
  mod_chronicle_rearm.fill(false);
  mod_chronicle_running.fill(false);
  for (auto &version : mod_chronicle_versions)
    ++version;
}

struct ChronicleTitle {
  std::uint32_t original{}, published{};
  bool owned{};
};

std::byte *mod_chronicle_text_table{};
std::array<ChronicleTitle, mod_chronicle_slots * 2> mod_chronicle_titles{};
// Published strings stay readable for game-side consumers of the old title.
std::unordered_map<std::wstring, std::uint32_t> mod_chronicle_title_offsets;
ui_detail::Hook chronicle_register_hook{}, chronicle_run_hook{};

// 연의전 화면이 사건 설명을 찾는 키(0x41E90D + 사건 번호, 1B17B75)를 모드가 준 글 칸으로 돌린다.
constexpr std::uint32_t chronicle_description_key = 0x41E90D;

std::uint32_t mod_chronicle_message_key(std::uint32_t key) {
  const auto slot = chronicle_slots::unit(key - chronicle_description_key);
  if (slot == mod_chronicle_slots)
    return key;

  std::lock_guard lock(mod_chronicle_mutex);
  const auto &chronicle = mod_chronicles[slot];
  const auto &binding = mod_chronicle_bindings[slot];

  return chronicle.used && binding.event && binding.version == mod_chronicle_versions[slot] &&
         chronicle.description ? chronicle.description : key;
}

// 설명 줄을 모드 글로 줄 때(summary). 키가 모드 사건 설명이면 그 글을 돌려준다(native_ui.cpp 글 찾기 훅).
const wchar_t *mod_chronicle_summary(std::uint32_t key) {
  const auto slot = chronicle_slots::unit(key - chronicle_description_key);
  if (slot == mod_chronicle_slots)
    return nullptr;

  std::lock_guard lock(mod_chronicle_mutex);
  const auto &chronicle = mod_chronicles[slot];
  return chronicle.used && !chronicle.summary.empty() ? chronicle.summary.c_str() : nullptr;
}

std::byte *mod_chronicle_romance(std::byte *game, std::size_t slot) {
  return native_field<std::byte *>(game, 0x583038 + (chronicle_slots::group(slot / mod_chronicle_stages)) * 8);
}

std::byte *mod_chronicle_event(std::byte *game, std::size_t slot) {
  return native_field<std::byte *>(game, 0x554E08 + (chronicle_slots::event(slot)) * 8);
}

// 제목 바꿔치기: 글자 표 칸에 쓰지 않고, 게임이 제목을 읽는 자리에서 예약 번호일 때만 우리 글을 돌려준다.
// 다른 모드나 치트가 표 칸을 채워 두어도(이슈 22) 등록이 막히지 않는다. 묶음 제목은 읽개 170D800 말고도
// 네 함수가 같은 계산을 직접 한다. 사건 제목은 읽개 17101F0 하나뿐이다.
// 묶음 번호 244~300, 사건 번호 940~1167 을 번호 그대로 칸으로 쓴다(chronicle_slots.h). 0 이면 원래 읽기로 간다.
// mod_chronicle_title_texts 는 논리 칸 순서(묶음 제목 slot, 사건 제목 slots + slot)로 같은 값을 둔 사본이다.
constexpr std::uint32_t chronicle_title_group_low = 244, chronicle_title_group_span = 57;
constexpr std::uint32_t chronicle_title_event_low = 940, chronicle_title_event_span = 228;
static_assert(chronicle_slots::group(chronicle_slots::groups - 1) == chronicle_title_group_low &&
              chronicle_slots::event(chronicle_slots::units - chronicle_slots::stages) == chronicle_title_event_low &&
              chronicle_slots::event(chronicle_slots::legacy * chronicle_slots::stages - 1) ==
                  chronicle_title_event_low + chronicle_title_event_span - 1);

std::array<std::atomic<const wchar_t *>,
    chronicle_title_group_span + chronicle_title_event_span> mod_chronicle_title_by_id{};
std::array<std::atomic<const wchar_t *>, mod_chronicle_slots * 2> mod_chronicle_title_texts{};
std::unordered_set<std::wstring> mod_chronicle_title_strings; // 게임이 읽는 동안 바꿔도 남도록 지우지 않는다.
bool mod_chronicle_title_redirect = false;

struct ChronicleTitleSite {
  std::uint32_t address, join; // join 0 이면 읽개 함수라 ret 한다.
  std::uint8_t record;         // 기록을 든 레지스터 번호: 1 rcx, 7 rdi, 14 r14
  std::uint8_t out;            // 결과 레지스터: 0 rax, 3 rbx, 9 r9
  bool event, keep_esi;
  std::array<std::uint8_t, 10> code;
  std::uint8_t length;
};

bool install_chronicle_title_site(std::uintptr_t module, const ChronicleTitleSite &site) {
  std::vector<std::uint8_t> c;
  auto emit = [&](std::initializer_list<std::uint8_t> bytes) { c.insert(c.end(), bytes); };
  const std::uint8_t rex_b = site.record >= 8 ? 1 : 0, low = site.record & 7;
  emit({static_cast<std::uint8_t>(0x48 | rex_b * 5), 0x85, static_cast<std::uint8_t>(0xC0 | low << 3 | low)}); // test r,r

  std::vector<std::size_t> to_original;
  emit({0x74, 0});
  to_original.push_back(c.size() - 1);                                                     // jz original
  if (rex_b) emit({0x41});
  emit({0x0F, 0xB7, static_cast<std::uint8_t>(0x40 | low), 0x0A});                                         // movzx eax, word [r+0Ah]

  const std::uint32_t first = site.event ? chronicle_title_event_low : chronicle_title_group_low;
  const std::uint32_t span = site.event ? chronicle_title_event_span : chronicle_title_group_span;
  emit({0x2D});
  for (int i = 0; i < 4; ++i) c.push_back(static_cast<std::uint8_t>(first >> i * 8));         // sub eax, first
  emit({0x3D});
  for (int i = 0; i < 4; ++i) c.push_back(static_cast<std::uint8_t>(span >> i * 8));          // cmp eax, span
  emit({0x73, 0});
  to_original.push_back(c.size() - 1);                                                     // jae original
  emit({0xC1, 0xE0, 0x03, 0x48, 0x03, 0x05, 0, 0, 0, 0});                                                   // shl eax,3; add rax,[rip+table]

  const auto table_fixup = c.size() - 4;
  emit({0x48, 0x8B, 0x00, 0x48, 0x85, 0xC0, 0x74, 0});
  to_original.push_back(c.size() - 1);                 // mov rax,[rax]; test; jz original
  if (site.out == 3) emit({0x48, 0x89, 0xC3});
  if (site.out == 9) emit({0x49, 0x89, 0xC1});
  if (site.keep_esi) emit({0xBE, 0xD4, 0x46, 0x00, 0x00});                                                  // 원본이 여기서 세우는 상수

  const auto join = site.join ? module + site.join : 0;
  if (join) {
    emit({0xFF, 0x25, 0, 0, 0, 0});
    for (int i = 0; i < 8; ++i) c.push_back(static_cast<std::uint8_t>(join >> i * 8));
  }
  else emit({0xC3});

  for (const auto at : to_original)
    c[at] = static_cast<std::uint8_t>(c.size() - at - 1);
  c.insert(c.end(), site.code.begin(), site.code.begin() + site.length);                                    // 원래 명령
  const std::uint64_t back = module + site.address + site.length;
  emit({0xFF, 0x25, 0, 0, 0, 0});
  for (int i = 0; i < 8; ++i) c.push_back(static_cast<std::uint8_t>(back >> i * 8));

  const auto table_at = c.size();
  const auto table =
      reinterpret_cast<std::uint64_t>(&mod_chronicle_title_by_id[site.event ? chronicle_title_group_span : 0]);
  for (int i = 0; i < 8; ++i) c.push_back(static_cast<std::uint8_t>(table >> i * 8));
  const auto disp = static_cast<std::int32_t>(table_at - (table_fixup + 4));
  std::memcpy(c.data() + table_fixup, &disp, 4);

  const auto at = module + site.address;
  const auto stub = s8::platform::windows::allocate_code_near(at, c.size());
  if (!stub)
    return false;

  std::memcpy(reinterpret_cast<void *>(stub), c.data(), c.size());
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), c.size());
  return patch_jump(at, std::span(site.code.data(), site.length), stub);
}

void install_chronicle_title_redirect(std::uintptr_t module) {
  constexpr ChronicleTitleSite sites[]{
      {0x170D800, 0,  1, 0, false, false, {0x0F, 0xB7, 0x41, 0x0A, 0xBA, 0xD4, 0x46, 0x00, 0x00}, 9},
      {0x17101F0, 0,  1, 0, true, false, {0x0F, 0xB7, 0x41, 0x0A, 0xBA, 0x72, 0x3D, 0x00, 0x00}, 9},
      {0x141395E, 0x14139BE, 14, 9, false, true, {0x41, 0x0F, 0xB7, 0x46, 0x0A, 0xBE, 0xD4, 0x46, 0x00, 0x00}, 10},
      {0x1B7DEFA, 0x1B7DF70, 7, 3, false, false, {0x0F, 0xB7, 0x47, 0x0A, 0xB9, 0xD4, 0x46, 0x00, 0x00}, 9},
      {0x1B7E1C8, 0x1B7E23C, 7, 3, false, false, {0x0F, 0xB7, 0x47, 0x0A, 0xB9, 0xD4, 0x46, 0x00, 0x00}, 9},
      {0x1B88F2D, 0x1B88F73, 1, 3, false, false, {0x0F, 0xB7, 0x41, 0x0A, 0x66, 0x03, 0xC7}, 7},
      {0x1B892DD, 0x1B89324, 1, 3, false, false, {0x0F, 0xB7, 0x41, 0x0A, 0x66, 0x41, 0x03, 0xC0}, 8},
  };

  int failed = 0;
  for (const auto &site : sites)
    if (!install_chronicle_title_site(module, site)) {
      ++failed;
      log_trait(L"연의전 제목 바꿔치기 연결 실패: " + std::to_wstring(site.address));
    }

  // 읽개 하나라도 빠지면 그 화면만 남의 글이 나오므로, 다 걸렸을 때만 바꿔치기를 쓴다(아니면 예전 표 쓰기).
  mod_chronicle_title_redirect = failed == 0;
}

bool chronicle_titles_for_slot(std::size_t slot, const ModChronicle *definition, bool *occupied = nullptr) {
  if (mod_chronicle_title_redirect) {
    // 묶음 제목은 연의전 칸의 첫 단계만 맡는다(아래 표 쓰기와 같은 규칙).
    for (std::size_t n = slot % mod_chronicle_stages ? 1 : 0; n < 2; ++n) {
      const wchar_t *text = nullptr;
      if (definition)
        text = mod_chronicle_title_strings.insert(n == 0 ? definition->group_title : definition->title).first->c_str();
      mod_chronicle_title_texts[n * mod_chronicle_slots + slot].store(text);
      const auto id = n == 0 ? chronicle_slots::group(slot / mod_chronicle_stages) - chronicle_title_group_low
                             : chronicle_title_group_span + chronicle_slots::event(slot) - chronicle_title_event_low;
      mod_chronicle_title_by_id[id].store(text);
    }

    return true;
  }

  auto *header = text_table_header();
  if (!header)
    return false;

  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  const auto count = read_native<std::uint16_t>(header + 8).value_or(0);

  const std::array<std::size_t, 2> indices{chronicle_group_title_text + chronicle_slots::group(
      slot / mod_chronicle_stages),
                                          chronicle_event_title_text + chronicle_slots::event(slot)};

  // 묶음 제목은 연의전 칸의 첫 단계만 맡는다(같은 연의전의 다른 단계는 사건 제목만).
  const std::size_t first_title = slot % mod_chronicle_stages ? 1 : 0;
  if (!table_offset || stride < 4 || indices[0] >= count || indices[1] >= count)
    return false;

  auto *table = header + table_offset;
  if (table != mod_chronicle_text_table) {
    mod_chronicle_text_table = table;
    mod_chronicle_titles.fill({});
    mod_chronicle_title_offsets.clear();
  }

  std::array<std::uint32_t, 2> current{}, desired{};
  for (std::size_t n = first_title; n < indices.size(); ++n) {
    auto &title = mod_chronicle_titles[2 * slot + n];
    const auto offset = read_native<std::uint32_t>(table + indices[n] * stride);
    if (!offset)
      return false;

    current[n] = *offset;
    if (title.owned && current[n] != title.published)
      title = {};
    if (!definition) {
      desired[n] = title.owned ? title.original : current[n];
      continue;
    }

    // An unclaimed nonempty title belongs to the game or another provider.
    if (!title.owned && read_native<wchar_t>(table + current[n]).value_or(L'?') != L'\0') {
      if (occupied)
        *occupied = true;
      return false;
    }

    const auto &text = n == 0 ? definition->group_title : definition->title;
    auto found = mod_chronicle_title_offsets.find(text);
    if (found == mod_chronicle_title_offsets.end()) {
      const auto bytes = (text.size() + 1) * sizeof(wchar_t);
      auto *storage = soldier_type_text_storage(table, bytes);
      if (!storage)
        return false;

      std::memcpy(storage, text.c_str(), bytes);
      const auto relative = reinterpret_cast<std::uintptr_t>(storage) - reinterpret_cast<std::uintptr_t>(table);
      found = mod_chronicle_title_offsets.emplace(text, static_cast<std::uint32_t>(relative)).first;
    }

    desired[n] = found->second;
  }

  for (std::size_t n = first_title; n < indices.size(); ++n) {
    auto &title = mod_chronicle_titles[2 * slot + n];
    if (current[n] != desired[n]) {
      auto *address = table + indices[n] * stride;
      DWORD old = 0;
      if (!VirtualProtect(address, sizeof(std::uint32_t), PAGE_READWRITE, &old))
        return false;

      std::memcpy(address, &desired[n], sizeof(std::uint32_t));
      VirtualProtect(address, sizeof(std::uint32_t), old, &old);
    }

    if (definition)
      title = {title.owned ? title.original : current[n], desired[n], true};
    else
      title = {};
  }

  return true;
}

bool reserved_chronicle_records(std::byte *romance, std::byte *event, std::size_t slot) {
  return romance && event &&
         native_field<std::uint16_t>(romance, 8) == chronicle_slots::group(slot / mod_chronicle_stages) &&
         native_field<std::uint16_t>(romance, 0xA) == chronicle_slots::group(slot / mod_chronicle_stages) &&
         native_field<std::uint16_t>(event, 8) == chronicle_slots::event(slot) &&
         native_field<std::uint16_t>(event, 0xA) == chronicle_slots::event(slot);
}

// 사건 하나의 모양. 연의전 쪽(+0xC 종류, +0x4A 사건 목록, +0x58 수)은 apply_mod_chronicle_records 가 연의전 단위로 본다.
bool chronicle_record_shape(std::byte *romance, std::byte *event, std::uint8_t kind, std::size_t slot) {
  if (!kind)
    return native_field<std::uint8_t>(event, 0x0C) == 0 && native_field<std::byte *>(event, 0x10) == nullptr;

  const auto count = native_field<std::uint8_t>(romance, 0x58);
  bool listed = false;
  for (std::size_t i = 0; i < count && i < mod_chronicle_stages; ++i)
    listed = listed || native_field<std::uint16_t>(romance, 0x4A + i * 2) == chronicle_slots::event(slot);

  return native_field<std::uint8_t>(romance, 0x0C) == kind && listed &&
         native_field<std::uint8_t>(event, 0x0C) == 1 && native_field<std::byte *>(event, 0x10) == romance;
}

bool active_chronicle_binding(std::byte *game, std::size_t slot) {
  const auto &binding = mod_chronicle_bindings[slot];
  return game && binding.event && binding.version == mod_chronicle_versions[slot] &&
         mod_chronicle_event(game, slot) == binding.event && mod_chronicle_romance(game, slot) == binding.romance &&
         reserved_chronicle_records(binding.romance, binding.event, slot) &&
         chronicle_record_shape(binding.romance, binding.event, binding.kind, slot);
}

bool copy_mod_chronicle_result_preview(std::uint16_t event_id, wchar_t *buffer, std::size_t capacity) {
  const auto slot = chronicle_slots::unit(event_id);
  if (slot == mod_chronicle_slots || !buffer)
    return false;

  const auto world = current_chronicle_world();
  std::lock_guard lock(mod_chronicle_mutex);
  const auto &chronicle = mod_chronicles[slot];
  if (!world.game || world != mod_chronicle_world || !chronicle.used || chronicle.result_preview.empty() ||
      chronicle.result_preview.size() >= capacity || !active_chronicle_binding(world.game, slot))
    return false;

  std::copy_n(chronicle.result_preview.c_str(), chronicle.result_preview.size() + 1, buffer);
  return true;
}

bool resolve_chronicle_details(std::byte *game, const ModChronicle &request, ChronicleDetails &details) {
  details = {{}, request.deadline_year, request.deadline_month};
  for (std::size_t i = 0; i < request.officers.size(); ++i) {
    const auto id = request.officers[i];
    if (!id)
      continue;

    auto *person = native_field<std::byte *>(game, 0x21BDF0 + id * sizeof(void *));
    if (!person || read_native<std::uintptr_t>(person).value_or(0) != native_ui_module + 0x2688548 ||
        read_native<std::uint16_t>(person + 8).value_or(0) != id)
      return false;

    details.officers[i] = person;
  }

  return true;
}

// On a release, preserve a field if a different publisher has replaced it.
void publish_chronicle_details(ChronicleBinding &binding, const ChronicleDetails *next) {
  if (!binding.details_owned && !next)
    return;

  for (std::size_t i = 0; i < binding.published.officers.size(); ++i) {
    auto &field = native_field<std::byte *>(binding.event, 0x78 + i * sizeof(void *));
    if (!binding.details_owned) {
      binding.original.officers[i] = field;
      binding.officer_claims[i] = true;
    } else if (field != binding.published.officers[i]) {
      binding.officer_claims[i] = false;
    }

    if (binding.officer_claims[i])
      field = next ? next->officers[i] : binding.original.officers[i];
  }

  auto &year = native_field<std::uint16_t>(binding.romance, 0x6A);
  auto &month = native_field<std::uint8_t>(binding.romance, 0x6C);
  if (!binding.details_owned) {
    binding.original.year = year;
    binding.original.month = month;
    binding.date_claim = true;
  } else if (year != binding.published.year || month != binding.published.month) {
    binding.date_claim = false;
  }

  if (binding.date_claim) {
    year = next ? next->year : binding.original.year;
    month = next ? next->month : binding.original.month;
  }

  binding.details_owned = next != nullptr;
  if (next)
    binding.published = *next;
}

bool chronicle_available(const ModChronicle &chronicle, std::byte *game) {
  if (!chronicle.available || !chronicle.deadline_month)
    return chronicle.available;

  const auto year = native_field<std::uint16_t>(game, 0x72D0);
  const auto month = native_field<std::uint8_t>(game, 0x72D2);
  return year && month >= 1 && month <= 12 &&
         (year < chronicle.deadline_year || (year == chronicle.deadline_year && month <= chronicle.deadline_month));
}

// Called before rebuilding the registry. Only blank pairs may be claimed, and
// only a pair still matching this provider's publication may be cleared.
// 연의전 한 칸에 단계(사건)가 넷까지 있어, 연의전 기록(종류·열림·사건 수·사건 목록)은 칸마다 한 번에 쓴다.
std::array<std::uint8_t, mod_chronicle_romances> mod_chronicle_original_open{};

bool is_mod_chronicle_romance(std::byte *game, std::byte *romance) {
  for (std::size_t room = 0; romance && room < chronicle_slots::legacy; ++room)
    if (mod_chronicle_romance(game, room * mod_chronicle_stages) == romance)
      return true;
  return false;
}

std::byte *chronicle_list_flags() {
  return reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x5B14A0)();
}

// 등록 순서가 진행 순서다. 뒤 단계의 공개 조건이 현재 단계의 숨은 조건을 대신 열 수 없다.
bool mod_chronicle_group_dormant(std::byte *game, std::byte *romance) {
  const auto count = native_field<std::uint8_t>(romance, 0x58);
  for (std::size_t i = 0; i < count && i < mod_chronicle_stages; ++i) {
    const auto slot = chronicle_slots::unit(native_field<std::uint16_t>(romance, 0x4A + i * 2));
    if (slot >= mod_chronicle_slots || !mod_chronicles[slot].used)
      continue;

    auto *event = mod_chronicle_event(game, slot);
    if (event && native_field<std::byte *>(event, 0x10) == romance && !native_field<std::uint8_t>(event, 0xFD))
      return mod_chronicles[slot].dormant;
  }

  return false;
}

void apply_mod_chronicle_records(std::byte *game, std::byte *(*list_flags)() = chronicle_list_flags) {
  for (std::size_t room = 0; room < mod_chronicle_romances; ++room) {
    const auto base = room * mod_chronicle_stages;
    bool touched = false;

    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
      const auto slot = base + stage;
      touched = touched || mod_chronicles[slot].used || mod_chronicle_bindings[slot].event ||
                mod_chronicle_titles[slot * 2].owned || mod_chronicle_titles[slot * 2 + 1].owned ||
                mod_chronicle_title_texts[slot] || mod_chronicle_title_texts[mod_chronicle_slots + slot];
    }

    if (!touched)
      continue;

    auto *romance = mod_chronicle_romance(game, base);
    const bool romance_reserved = romance && native_field<std::uint16_t>(romance, 8) == chronicle_slots::group(room) &&
                                  native_field<std::uint16_t>(romance, 0xA) == chronicle_slots::group(room);

    // 우리가 쓴 연의전인지: 이 칸의 단위 중 하나라도 묶여 있고 그 종류가 지금 기록과 같다.
    bool romance_owned = false;
    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
      const auto &binding = mod_chronicle_bindings[base + stage];
      romance_owned = romance_owned || (romance_reserved && binding.romance == romance && binding.event &&
                                        native_field<std::uint8_t>(romance, 0x0C) == binding.kind);
    }

    const bool romance_empty = romance_reserved && native_field<std::uint8_t>(romance, 0x0C) == 0 &&
                               native_field<std::uint8_t>(romance, 0x58) == 0 &&
                               native_field<std::uint8_t>(romance, 0x48) <= 1;
    if (romance_empty && !romance_owned)
      mod_chronicle_original_open[room] = native_field<std::uint8_t>(romance, 0x48);

    std::array<bool, mod_chronicle_stages> use{};
    std::array<ChronicleDetails, mod_chronicle_stages> details{};

    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
      const auto slot = base + stage;
      auto &binding = mod_chronicle_bindings[slot];
      const auto &chronicle = mod_chronicles[slot];
      auto *event = mod_chronicle_event(game, slot);
      const bool reserved = romance_reserved && reserved_chronicle_records(romance, event, slot);
      const bool owned = reserved && binding.event == event && binding.romance == romance &&
                         native_field<std::uint8_t>(event, 0x0C) == 1 &&
                         native_field<std::byte *>(event, 0x10) == romance;
      if (!owned)
        binding = {};

      // 옛 판(칸 하나에 사건 하나)이 저장 파일에 남긴 묶음: 사건이 우리 연의전 칸(284~300) 중 하나를 가리키면 우리 것이다.
      const bool stale = room < chronicle_slots::legacy && reserved && native_field<std::uint8_t>(event, 0x0C) == 1 &&
                         is_mod_chronicle_romance(game, native_field<std::byte *>(event, 0x10));
      const bool empty = reserved && (chronicle_record_shape(romance, event, 0, slot) || stale);
      bool title_occupied = false;
      const bool records = chronicle.used && (owned || empty) && (romance_owned || romance_empty);
      const bool representatives =
          records && (!chronicle.details || resolve_chronicle_details(game, chronicle, details[stage]));
      use[stage] = representatives && chronicle_titles_for_slot(slot, &chronicle, &title_occupied);

      if (slot == 0) {
        const char *reason = !chronicle.used ? "등록 해제" : !reserved ? "예약 레코드 없음" :
            !records ? "예약 칸 사용 중" : !representatives ? "대표 무장 조회 실패" :
            title_occupied ? "제목 칸 사용 중" : !use[stage] ? "제목 등록 실패" : "연결 성공";
        trace_founding(ChronicleTrace::Binding, "묶음 " + std::to_string(chronicle_slots::group(room)) + " / 사건 " +
                                                    std::to_string(chronicle_slots::event(slot)) + ": " + reason);
      }

      if (!use[stage])
        chronicle_titles_for_slot(slot, nullptr);
      if (!use[stage] && !owned)
        continue;

      if (!owned)
        binding = {romance, event, chronicle.kind};
      publish_chronicle_details(binding, use[stage] && chronicle.details ? &details[stage] : nullptr);
      native_field<std::uint8_t>(event, 0x0C) = use[stage] ? 1 : 0;
      native_field<std::byte *>(event, 0x10) = use[stage] ? romance : nullptr;

      if (use[stage]) {
        binding.kind = chronicle.kind;
        binding.version = mod_chronicle_versions[slot];
      } else {
        binding = {};
      }

      if (use[stage] && std::exchange(mod_chronicle_rearm[slot], false)) {
        for (const auto field : {0xF8, 0xF9, 0xFA, 0xFC, 0xFD})
          native_field<std::uint8_t>(event, field) = 0;
        native_field<std::uint32_t>(event, 0x100) = 0;
        for (const auto field : {0x61, 0x64, 0x65})
          native_field<std::uint8_t>(romance, field) = 0;
        native_field<std::uint32_t>(romance, 0x6E) = 0;
      }
    }

    if (!romance_reserved || (!romance_owned && !romance_empty))
      continue;

    // 연의전 기록: 쓰는 단계를 차례대로 목록에 올린다. 종류는 첫 단계의 것을 쓴다.
    std::uint8_t count = 0, kind = 0;
    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
      if (!use[stage])
        continue;

      if (!count)
        kind = mod_chronicles[base + stage].kind;
      native_field<std::uint16_t>(romance, 0x4A + count * 2) =
          static_cast<std::uint16_t>(chronicle_slots::event(base + stage));
      ++count;
    }

    for (std::size_t i = count; i < mod_chronicle_stages; ++i)
      native_field<std::uint16_t>(romance, 0x4A + i * 2) = 0;
    // 사건끼리 잇는다: 사건 기록 +0x20 앞 사건, +0x50 다음 사건(원작 501→502→503). 비면 화면 나무가 첫 사건에서 끊긴다.
    {
      std::byte *previous = nullptr;
      for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
        if (!use[stage])
          continue;

        auto *event = mod_chronicle_event(game, base + stage);
        native_field<std::byte *>(event, 0x20) = previous;
        native_field<std::byte *>(event, 0x50) = nullptr;
        if (previous)
          native_field<std::byte *>(previous, 0x50) = event;
        previous = event;
      }
    }

    // 원작 연의전 창 목록(0x1B16A30)은 첫 사건 번호가 1151~1200(0x47F~0x4B0)이면 0x5B14A0 이 돌려준 객체 +0x510 의
    // 비트표에서 (번호 - 451) 비트가 켜져 있어야 연의전을 올린다. 실제로 등록에 성공한 사건만 처리한다.
    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage) {
      const auto id = chronicle_slots::event(base + stage);
      if (!use[stage] || id < 0x47F || id > 0x4B0)
        continue;
      if (auto *flags = list_flags()) {
        const auto bit = static_cast<std::size_t>(id - 451);
        native_field<std::uint64_t>(flags, 0x510 + bit / 64 * 8) |= std::uint64_t{1} << (bit % 64);
      }
    }

    native_field<std::uint8_t>(romance, 0x58) = count;
    native_field<std::uint8_t>(romance, 0x0C) = kind;
    auto &open = native_field<std::uint8_t>(romance, 0x48);
    if (count || open == 1)
      open = count ? (mod_chronicle_group_dormant(game, romance) ? 0 : 1) : mod_chronicle_original_open[room];
    for (std::size_t stage = 0; stage < mod_chronicle_stages; ++stage)
      if (use[stage])
        mod_chronicle_bindings[base + stage].kind = kind;
  }
}

// 만들어 둔 연의전 목록에서 모드 사건의 상태를 실행 가능·불가로 맞춘다.
bool chronicle_pointer_range(std::byte **begin, std::byte **end, std::size_t limit) {
  const auto first = reinterpret_cast<std::uintptr_t>(begin);
  const auto last = reinterpret_cast<std::uintptr_t>(end);
  return begin && end && first % alignof(std::byte *) == 0 && last >= first &&
         (last - first) % sizeof(*begin) == 0 && (last - first) / sizeof(*begin) <= limit;
}

// 목록은 둘이다. +0x10 은 연의전 창이 쓰고(0x1B16A30 이 만듦), +0x18 은 도시 화면 연의전 띠의
// 「실행가능」 숫자가 센다(0x1B17080 이 만들고 0x157B2B0 이 셈). 둘 다 맞춰야 띠와 창의 숫자가 같다.
constexpr std::size_t chronicle_window_list = 0x10, chronicle_bar_list = 0x18;

// 원작의 새 사건 목록(+38)과 실행 안내 목록(+50)은 각각 사건 번호와 묶음 번호를 담는다.
// 같은 묶음의 여러 단계가 동시에 열려도 제목은 한 번만 보낸다. +68은 기한 만료 안내다.
void queue_chronicle_notice(std::byte *registry, std::byte *event, std::byte *romance) {
  const auto enqueue = [&](std::size_t offset, std::byte *record, std::uintptr_t address) {
    auto *first = native_field<std::uint16_t *>(registry, offset);
    auto *last = native_field<std::uint16_t *>(registry, offset + 8);
    if (first != last && std::find(first, last, native_field<std::uint16_t>(record, 8)) != last)
      return;

    append_chronicle_notice(registry, record, address);
  };

  enqueue(0x38, event, 0x1B12E50);
  enqueue(0x50, romance, 0x1B12F30);
}

int apply_mod_chronicle_states(std::byte *game, bool rebuilt, std::size_t list) {
  int founding_state = -1; // no matching event in the built list
  auto *registry = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E9A920)).value_or(nullptr);
  auto *groups = registry ? native_field<std::byte *>(registry, list) : nullptr;
  if (!groups)
    return -2;

  auto **first = native_field<std::byte **>(groups, 0);
  auto **last = native_field<std::byte **>(groups, 8);
  if (!chronicle_pointer_range(first, last, 1000))
    return -2;

  // 상태 +0x10 은 원작 사건의 조건 자료(1B147E0 가 사건 조건 표에서 찾음)다. 비어 있으면 화면이 조건 미달 행의
  // 「조건 n/m」 막대를 그리지 않는다. 우리 사건은 조건 자료가 없으므로 목록의 원작 사건 하나의 것을 빌려 둔다
  // (줄과 개수는 아래에서 우리 값으로 덮는다).
  void *borrowed_conditions = nullptr;
  for (auto **group = first; group != last && !borrowed_conditions; ++group) {
    if (!*group)
      continue;

    auto **state = native_field<std::byte **>(*group, 8);
    auto **end = native_field<std::byte **>(*group, 0x10);
    if (!chronicle_pointer_range(state, end, 64))
      continue;

    for (; state != end && !borrowed_conditions; ++state)
      if (*state)
        borrowed_conditions = native_field<void *>(*state, 0x10);
  }

  for (auto **group = first; group != last; ++group) {
    if (!*group)
      continue;

    auto *romance = native_field<std::byte *>(*group, 0);
    // 「상황」은 묶음 머리를 읽고 도시 화면은 사건별 상태를 읽는다.
    std::optional<bool> group_dormant;

    for (std::size_t slot = 0; slot < mod_chronicle_slots; ++slot) {
      const auto &binding = mod_chronicle_bindings[slot];
      if (!mod_chronicles[slot].used || romance != binding.romance || !active_chronicle_binding(game, slot))
        continue;

      if (!group_dormant.has_value())
        group_dormant = mod_chronicle_group_dormant(game, romance);
      auto *event = binding.event;
      auto **state = native_field<std::byte **>(*group, 8);
      auto **end = native_field<std::byte **>(*group, 0x10);
      if (!chronicle_pointer_range(state, end, 64))
        continue;

      for (; state != end; ++state)
        if (*state && native_field<std::byte *>(*state, 8) == event) {
          const auto &definition = mod_chronicles[slot];
          if (rebuilt && binding.details_owned && definition.officers[0]) {
            for (std::size_t i = 0; i < binding.published.officers.size(); ++i)
              if (binding.officer_claims[i])
                native_field<std::byte *>(*state, 0x98 + i * sizeof(void *)) = binding.published.officers[i];
          }

          // 숨은 조건은 등록 때 이미 걸렀다. 미발생이어도 공개 조건과 달성 수는 그대로 그린다.
          if (rebuilt && !definition.conditions.empty()) {
            if (!native_field<void *>(*state, 0x10))
              native_field<void *>(*state, 0x10) = borrowed_conditions;
            const auto *first_row = definition.conditions.data();
            assign_chronicle_conditions(*state + 0x18, first_row, first_row + definition.conditions.size());
            native_field<std::uint32_t>(*state, 0x48) = static_cast<std::uint32_t>(definition.conditions.size());
            native_field<std::uint32_t>(*state, 0x50) = static_cast<std::uint32_t>(std::count_if(
                definition.conditions.begin(), definition.conditions.end(), [](const auto &row) {
                  return row.met != 0;
                }));
          }

          if (rebuilt && !definition.result_preview.empty()) {
            chronicle_preview::Row row;
            std::copy(definition.result_preview.begin(), definition.result_preview.end(), row.text);
            const chronicle_preview::Rows rows{&row, &row + 1, &row + 1};
            assign_chronicle_results(*state + 0x30, &rows);
          }

          const bool dormant = *group_dormant || definition.dormant;
          const bool done = native_field<std::uint8_t>(event, 0xFD) != 0;
          const bool ready = !done && !dormant && chronicle_available(definition, game);
          if (!done)
            native_field<std::uint32_t>(*state, 0x54) = dormant ? 0 : ready ? 1 : 2;

          // 도시 화면이 목록을 완성한 시점에만 알린다. 단계별 등록 도중에는 아직 조건이 바뀔 수 있다.
          if (rebuilt && list == chronicle_bar_list) {
            if (!ready) {
              mod_chronicle_announced[slot] = false;
              native_field<std::uint32_t>(event, 0x98) = 0;
            } else if (!mod_chronicle_announced[slot] && !mod_chronicle_running[slot] &&
                       !native_field<std::uint32_t>(registry, 0x2C) && native_field<std::uint8_t>(romance, 0x62) != 2) {
              // 1B8F2E0은 사건의 새 표시를, 157B2B0은 묶음의 열람 여부를 읽는다.
              native_field<std::uint32_t>(event, 0x98) = 1;
              native_field<std::uint8_t>(romance, 0x63) = 0;
              queue_chronicle_notice(registry, event, romance);
              mod_chronicle_announced[slot] = true;
            }
          }

          if (slot == 0)
            founding_state = native_field<std::uint32_t>(*state, 0x54);
        }
    }

    auto **head = native_field<std::byte **>(*group, 8);
    auto **head_end = native_field<std::byte **>(*group, 0x10);
    if (group_dormant.value_or(false) && chronicle_pointer_range(head, head_end, 64) && head != head_end && *head)
      native_field<std::uint32_t>(*head, 0x54) = 0;
  }

  return founding_state;
}

std::uint64_t register_chronicles(void *registry, int refresh, int which, int flag) {
  using Original = std::uint64_t (*)(void *, int, int, int);
  const auto world = current_chronicle_world();
  auto *game = world.game;
  bool any = false;

  if (game) {
    std::lock_guard lock(mod_chronicle_mutex);
    synchronize_chronicle_world(world);
    for (std::size_t slot = 0; slot < mod_chronicle_slots; ++slot)
      any = any || mod_chronicles[slot].used || mod_chronicle_bindings[slot].event ||
            mod_chronicle_titles[2 * slot].owned || mod_chronicle_titles[2 * slot + 1].owned ||
            mod_chronicle_title_texts[slot] || mod_chronicle_title_texts[mod_chronicle_slots + slot];
    if (any)
      apply_mod_chronicle_records(game);
  }

  const auto result = reinterpret_cast<Original>(chronicle_register_hook.original)(registry, refresh, which, flag);
  if (game && current_chronicle_world() == world) {
    std::lock_guard lock(mod_chronicle_mutex);
    const int state = any ? apply_mod_chronicle_states(game, true, chronicle_window_list) : -1;
    const char *reason = !mod_chronicles[0].used ? "등록 요청 없음" : state == -2 ? "목록 읽기 실패" :
        state == -1 ? "목록에 없음" : state == 1 ? "실행 가능" : state == 2 ? "조건 미달" :
        state == 3 ? "완료" : "기타 상태";
    trace_founding(ChronicleTrace::List,
        std::string("연의전 목록 생성: ") + reason + " (" + std::to_string(state) + ")");
  }

  return result;
}

ui_detail::Hook chronicle_bar_hook{};

std::uint64_t build_chronicle_bar_list(void *registry, std::uint64_t second, std::uint64_t third,
    std::uint64_t fourth) {
  using Original = std::uint64_t (*)(void *, std::uint64_t, std::uint64_t, std::uint64_t);
  const auto result = reinterpret_cast<Original>(chronicle_bar_hook.original)(registry, second, third, fourth);
  const auto world = current_chronicle_world();
  if (world.game) {
    std::lock_guard lock(mod_chronicle_mutex);
    if (world == mod_chronicle_world)
      apply_mod_chronicle_states(world.game, true, chronicle_bar_list);
  }

  return result;
}

std::uint64_t run_chronicle_event(std::uint16_t event_id, std::uint64_t flag) {
  using Original = std::uint64_t (*)(std::uint16_t, std::uint64_t);
  const auto original = reinterpret_cast<Original>(chronicle_run_hook.original);
  const auto slot = chronicle_slots::unit(event_id);
  if (slot == mod_chronicle_slots)
    return original(event_id, flag);

  const auto world = current_chronicle_world();
  std::optional<std::uint64_t> version;

  {
    std::lock_guard lock(mod_chronicle_mutex);
    synchronize_chronicle_world(world);
    const auto &binding = mod_chronicle_bindings[slot];
    if (!mod_chronicle_running[slot] && active_chronicle_binding(world.game, slot) &&
        !mod_chronicle_group_dormant(world.game, binding.romance) &&
        chronicle_available(mod_chronicles[slot], world.game) &&
        !native_field<std::uint8_t>(binding.event, 0xFD)) {
      version = mod_chronicle_versions[slot];
      mod_chronicle_running[slot] = true;
    }
  }

  const auto result = original(event_id, flag);
  if (!version)
    return result;

  // Keep registration and dispatch in the same serialized managed turn. The
  // existing UI wait must yield both this guard and the nested dispatch guard.
  std::lock_guard dispatch_guard(dispatch_lock);
  struct DispatchLevel {
    DispatchLevel() { ++dispatch_depth; }
    ~DispatchLevel() { --dispatch_depth; }
  } dispatch_level;

  if (current_chronicle_world() != world)
    return result;

  {
    std::lock_guard lock(mod_chronicle_mutex);
    if (mod_chronicle_versions[slot] != *version)
      return result;

    mod_chronicle_running[slot] = false;
    const auto &binding = mod_chronicle_bindings[slot];
    if (!active_chronicle_binding(world.game, slot) || !chronicle_available(mod_chronicles[slot], world.game) ||
        !native_field<std::uint8_t>(binding.event, 0xFD))
      return result;
  }

  // 플레이어가 화면에서 누른 실행이다. 모드가 창을 띄울 수 있게 UI 세션을 연다(명판 누름과 같다).
  const bool ui_active = native_ui_active.load(std::memory_order_acquire);
  if (!ui_active) {
    std::lock_guard lock(native_ui_mutex);
    if (native_ui_publication.ready)
      native_ui_session.source = native_ui_publication;
    native_ui_active.store(true, std::memory_order_release);
  }

  // 확인창에서 「결과」를 골랐으면 연의전 화면(0x17D41D0)이 0x2E9A58A 를 1 로 세운다. 원작 장면 실행기(0x1B96AA6)가
  // 이것을 보고 연출을 건너뛰며, 화면은 실행 함수가 돌아온 뒤 지운다(0x17D43C2). 모드 각본도 같이 건너뛰게 넘긴다.
  // 모드 각본은 이 함수 안에서 고르기 일람 같은 창을 기다릴 수 있다. 그동안 판을 불러오면 화면이 사라져 지우지 못하고,
  // 남은 1 때문에 다음 원작 사건(의뢰 등)의 대화가 건너뛰어진다. 그래서 읽은 즉시 지운다(원작 실행기는 이미 돌았다).
  auto &result_flag = native_field<std::uint8_t>(reinterpret_cast<void *>(native_ui_module + 0x2E9A58A), 0);
  const bool result_only = std::exchange(result_flag, std::uint8_t{0}) != 0;
  dispatch_mod_event(Event::ChronicleEventRun, static_cast<int>(slot), result_only ? 1 : 0);
  if (!ui_active && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false, std::memory_order_release);

  return result;
}

std::optional<std::int64_t> invoke_chronicle_event_service(Operation operation, std::uint64_t target,
                                                           std::uint64_t argument, const void *data,
                                                           std::size_t bytes) {
  if (operation != Operation::ReadChronicleEventDone && operation != Operation::RearmChronicleEvent &&
      operation != Operation::SetChronicleEvent)
    return std::nullopt;
  if (target >= mod_chronicle_slots)
    return static_cast<int>(Status::InvalidApi);

  const auto slot = static_cast<std::size_t>(target);
  const auto world = current_chronicle_world();
  std::lock_guard lock(mod_chronicle_mutex);
  synchronize_chronicle_world(world);

  if (operation == Operation::ReadChronicleEventDone) {
    auto *event = world.game ? mod_chronicle_event(world.game, slot) : nullptr;
    return event && native_field<std::uint8_t>(event, 0xFD) ? 1 : 0;
  }

  if (operation == Operation::RearmChronicleEvent) {
    // A loaded save can contain the completion bit before the managed event has
    // re-registered. Keep this request until Set in this world or an explicit Clear.
    mod_chronicle_rearm[slot] = true;
    return 0;
  }

  if (!bytes) {
    if (active_chronicle_binding(world.game, slot)) {
      mod_chronicles[slot].available = false;
      native_field<std::uint32_t>(mod_chronicle_bindings[slot].event, 0x98) = 0;
      apply_mod_chronicle_states(world.game, false, chronicle_window_list);
      apply_mod_chronicle_states(world.game, false, chronicle_bar_list);
      publish_chronicle_details(mod_chronicle_bindings[slot], nullptr);
    }

    mod_chronicles[slot] = {};
    mod_chronicle_announced[slot] = false;
    mod_chronicle_rearm[slot] = false;
    mod_chronicle_running[slot] = false;
    ++mod_chronicle_versions[slot];

    return 0;
  }

  // Bit 1 adds six u16s before the two UTF-16 titles: version, three officer IDs, year, month.
  const auto kind = static_cast<std::uint8_t>((argument >> 8) & 0xFF);
  const auto description = static_cast<std::uint32_t>(argument >> 32);
  if (!data || bytes % sizeof(wchar_t) || kind < 1 || kind > 8 || (argument & 0xFFFF00E0ULL))
    return static_cast<int>(Status::InvalidApi);

  std::array<std::uint16_t, 6> header{};
  const bool has_details = (argument & 2) != 0;
  if (has_details) {
    if (bytes <= sizeof(header))
      return static_cast<int>(Status::InvalidApi);

    std::memcpy(header.data(), data, sizeof(header));
    if (header[0] != 1 || (header[4] == 0) != (header[5] == 0) || header[5] > 12)
      return static_cast<int>(Status::InvalidApi);

    for (std::size_t i = 1; i <= 3; ++i)
      if (header[i] > 5200 || (header[i] && i > 1 &&
          (!header[i - 1] || std::find(header.begin() + 1, header.begin() + i, header[i]) != header.begin() + i)))
        return static_cast<int>(Status::InvalidApi);
  }

  const auto prefix = has_details ? sizeof(header) : 0;
  const std::wstring_view text(static_cast<const wchar_t *>(data) + prefix / sizeof(wchar_t),
                               (bytes - prefix) / sizeof(wchar_t));
  const auto split = text.find(L'\0');
  if (split == std::wstring_view::npos || split == 0 || split > 64 || split + 2 >= text.size() || text.back() != L'\0')
    return static_cast<int>(Status::InvalidApi);

  const auto title_end = text.find(L'\0', split + 1);
  const auto title = text.substr(split + 1, title_end - split - 1);
  if (title.empty() || title.size() > 64)
    return static_cast<int>(Status::InvalidApi);

  const bool has_result = (argument & 4) != 0;
  auto remaining = text.substr(title_end + 1);
  std::wstring_view result;
  if (has_result) {
    const auto end = remaining.find(L'\0');
    if (end == std::wstring_view::npos)
      return static_cast<int>(Status::InvalidApi);

    result = remaining.substr(0, end);
    remaining.remove_prefix(end + 1);
  }

  // +0x10: 설명 줄 하나가 결과 줄 뒤에 온다.
  std::wstring_view summary;
  if ((argument & 0x10) != 0) {
    const auto end = remaining.find(L'\0');
    if (end == std::wstring_view::npos || end == 0 || end > 150)
      return static_cast<int>(Status::InvalidApi);

    summary = remaining.substr(0, end);
    remaining.remove_prefix(end + 1);
  }

  std::vector<ChronicleConditionRow> conditions;
  const bool has_conditions = (argument & 8) != 0;

  while (has_conditions && !remaining.empty()) {
    const wchar_t met = remaining.front();
    remaining.remove_prefix(1);
    const auto end = remaining.find(L'\0');

    // 첫 글자: 1 채움, 2 숨김(화면에 안 나오고 못 채우면 미발생).
    if (met > 3 || end == 0 || end >= 280 || conditions.size() == 32)
      return static_cast<int>(Status::InvalidApi);

    auto &row = conditions.emplace_back();
    row.met = met & 1;
    row.hidden = met >> 1;
    if (std::any_of(remaining.begin(), remaining.begin() + end, [](wchar_t c){
      return c < 32 || (c >= 127 && c <= 159);
    }))
      return static_cast<int>(Status::InvalidApi);

    std::copy_n(remaining.begin(), end, row.text);
    remaining.remove_prefix(end + 1);
  }

  if (!remaining.empty() || has_conditions != !conditions.empty())
    return static_cast<int>(Status::InvalidApi);
  if ((has_result && result.empty()) || result.size() > 150 ||
      std::any_of(result.begin(), result.end(), [](wchar_t c) {
        return (c < 0x20 && c != L'\n') || (c >= 0x7F && c <= 0x9F);
      }))
    return static_cast<int>(Status::InvalidApi);

  const std::wstring group_title(text.substr(0, split));
  ModChronicle next{true, (argument & 1) != 0, kind, description, group_title, std::wstring(title),
                    {header[1], header[2], header[3]}, header[4], static_cast<std::uint8_t>(header[5]), has_details,
                    std::wstring(result), {}, std::wstring(summary)};

  for (auto &condition : conditions) {
    if (condition.hidden) {
      next.dormant = next.dormant || !condition.met;
      next.available = next.available && condition.met;
    } else {
      next.conditions.push_back(condition);
    }
  }

  for (const auto &condition : next.conditions)
    next.available = next.available && condition.met;
  ChronicleDetails resolved{};
  if (world.game && has_details && !resolve_chronicle_details(world.game, next, resolved)) {
    if (slot == 0)
      trace_founding(ChronicleTrace::Registration, "등록 거절: 대표 무장 " + std::to_string(next.officers[0]));
    return static_cast<int>(Status::InvalidBinding);
  }

  if (slot == 0) {
    std::string met;
    for (const auto &condition : next.conditions)
      met += condition.met ? '1' : '0';
    trace_founding(ChronicleTrace::Registration,
        std::string(group_title == L"전투단 창설" ? "창설" : "다른 사건") + " 등록: 대표 무장 " +
        std::to_string(next.officers[0]) + " 종류 " + std::to_string(kind) + " 실행 가능 " +
        std::to_string(next.available) + " 조건 " + met);
  }

  auto &chronicle = mod_chronicles[slot];
  if (chronicle.group_title != group_title || chronicle.title != title) {
    mod_chronicle_announced[slot] = false;
    if (chronicle.used)
      mod_chronicle_rearm[slot] = false;
    mod_chronicle_running[slot] = false;
    ++mod_chronicle_versions[slot];
  }

  chronicle = std::move(next);
  auto &binding = mod_chronicle_bindings[slot];
  if (active_chronicle_binding(world.game, slot))
    publish_chronicle_details(binding, has_details ? &resolved : nullptr);
  // 목록이 이미 있으면(연의전 화면이 열려 있으면) 실행 가능 여부를 바로 맞춘다.
  if (world.game && mod_chronicle_bindings[slot].event) {
    apply_mod_chronicle_states(world.game, false, chronicle_window_list);
    apply_mod_chronicle_states(world.game, false, chronicle_bar_list);
  }

  return 0;
}
