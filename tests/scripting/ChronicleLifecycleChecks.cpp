// Exercise the production chronicle handlers against local rows and a stand-in
// registry. Six optional decimal arguments select the original game's message keys.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <filesystem>
#include <fstream>
#include <limits>
#include <span>
#include <iostream>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using DWORD = unsigned long;
constexpr int MAX_PATH = 260;
DWORD GetModuleFileNameW(void *, wchar_t *, DWORD) { return 0; }

struct SYSTEMTIME { unsigned wYear, wMonth, wDay, wHour, wMinute, wSecond; };
void GetLocalTime(SYSTEMTIME *) {}
constexpr DWORD PAGE_READWRITE = 4;
bool fail_next_title_write{};

bool VirtualProtect(void *, std::size_t, DWORD, DWORD *previous) {
  *previous = PAGE_READWRITE;
  return !std::exchange(fail_next_title_write, false);
}

std::mutex native_ui_mutex;
std::recursive_mutex dispatch_lock;
thread_local int dispatch_depth{};
std::uintptr_t native_ui_module{};
std::uint32_t world_save_generation{};
std::atomic<bool> native_ui_active{};
struct Publication { bool ready{}; } native_ui_publication;
struct Session { Publication source; std::vector<int> frames; } native_ui_session;

bool council_room_active() { return false; }
enum class Event { ChronicleEventRun };
enum class Operation { ReadChronicleEventDone, RearmChronicleEvent, SetChronicleEvent };
enum class Status { InvalidApi = -1, InvalidBinding = -8 };
int deliveries{}, expected_slot{}, expected_result{};

void dispatch_mod_event(Event, int slot, int result) {
  if (slot != expected_slot || result != expected_result || dispatch_depth != 1)
    std::abort();
  ++deliveries;
}

namespace ui_detail { struct Hook { void *target{}, *original{}; }; }

template<class T> T &native_field(void *base, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(base) + offset);
}

template<class T> std::optional<T> read_native(const void *address) {
  if (!address)
    return std::nullopt;

  T value{};
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::byte *soldier_type_text_storage(std::byte *table, std::size_t bytes) {
  static std::size_t next = 0x30000;
  if (next + bytes > 0x50000)
    return nullptr;
  return table + std::exchange(next, next + bytes);
}

#include "../../src/scripting/chronicle_result_preview.h"
namespace chronicle_preview = s8::scripting::chronicle_preview;
struct ChronicleConditionRow;
void assign_chronicle_conditions(void *, const ChronicleConditionRow *, const ChronicleConditionRow *);

std::wstring displayed_result;

void assign_chronicle_results(void *, const chronicle_preview::Rows *rows) {
  displayed_result = rows->begin->text;
}

std::byte *text_table_header() {
  return native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module), 0x2C64390);
}

namespace s8::platform::windows {
std::uintptr_t allocate_code_near(std::uintptr_t, std::size_t) { return 0; }
}

void *GetCurrentProcess() { return nullptr; }
void FlushInstructionCache(void *, void *, std::size_t) {}
bool patch_jump(std::uintptr_t, std::span<const std::uint8_t>, std::uintptr_t) { return false; }
void log_trait(const std::wstring &) {}

void append_chronicle_notice(void *registry, void *record, std::uintptr_t address) {
  auto &last = native_field<std::uint16_t *>(registry, address == 0x1B12E50 ? 0x40 : 0x58);
  *last++ = native_field<std::uint16_t>(record, 8);
}
#include "../../src/scripting/chronicle_event_services.inl"

std::vector<ChronicleConditionRow> displayed_conditions;

void assign_chronicle_conditions(void *, const ChronicleConditionRow *first, const ChronicleConditionRow *last) {
  displayed_conditions.assign(first, last);
}

void check(bool result, const char *expression, int line) {
  if (!result) {
    std::cerr << "ChronicleLifecycleChecks.cpp:" << line << ": " << expression << '\n';
    std::exit(1);
  }
}
#define CHECK(expression) check(static_cast<bool>(expression), #expression, __LINE__)

std::vector<std::byte> event_row(0x110), group_row(0xC8), game(0x584000), module(0x2EA0000), text_header(0x50000);
std::vector<std::pair<std::uint16_t, std::uint64_t>> original_runs;
void (*on_original_finish)(){};

std::uint64_t original_run(std::uint16_t event, std::uint64_t flag) {
  original_runs.emplace_back(event, flag);
  if (auto callback = std::exchange(on_original_finish, nullptr))
    callback();
  if (const auto slot = chronicle_slots::unit(event); slot < chronicle_slots::units)
    if (auto *row = mod_chronicle_event(game.data(), slot))
      native_field<std::uint8_t>(row, 0xFD) = 1;

  return event + flag;
}

std::uint64_t original_registry(void *, int, int, int) { return 71; }
void refresh() { CHECK(register_chronicles(nullptr, 0, 0, 0) == 71); }
auto clear_slot() { return invoke_chronicle_event_service(Operation::SetChronicleEvent, 0, 0, nullptr, 0); }
auto rearm_slot() { return invoke_chronicle_event_service(Operation::RearmChronicleEvent, 0, 0, nullptr, 0); }

constexpr std::uint32_t custom_description = 580104;

std::int64_t set_slot(bool available) {
  constexpr wchar_t titles[] = L"group\0event";
  return invoke_chronicle_event_service(Operation::SetChronicleEvent, 0,
      (std::uint64_t(custom_description) << 32) | (4u << 8) | std::uint64_t(available), titles, sizeof(titles)).value();
}

using Header = std::array<std::uint16_t, 6>;

std::int64_t set_detailed(Header header, bool available = true) {
  constexpr wchar_t titles[] = L"group\0event";
  std::array<wchar_t, header.size() + std::size(titles)> payload{};
  static_assert(sizeof(wchar_t) == sizeof(std::uint16_t));
  std::memcpy(payload.data(), header.data(), sizeof(header));
  std::copy(std::begin(titles), std::end(titles), payload.begin() + header.size());

  return invoke_chronicle_event_service(Operation::SetChronicleEvent, 0,
      (std::uint64_t(custom_description) << 32) | (4u << 8) | 2u | std::uint64_t(available),
      payload.data(), sizeof(payload)).value();
}

std::int64_t set_result(const std::wstring &result, bool with_header) {
  std::wstring payload;
  if (with_header) {
    payload.resize(6, 0);
    payload[0] = 1;
  }

  constexpr wchar_t titles[] = L"group\0event";
  payload.append(titles, std::size(titles));
  payload.append(result);

  return invoke_chronicle_event_service(Operation::SetChronicleEvent, 0, (4u << 8) | (with_header ? 7u : 5u),
                                        payload.c_str(), (payload.size() + 1) * sizeof(wchar_t)).value();
}

#ifdef PUNGUN_NEXT_CHRONICLES
// Register every published book and all candidate rooms against the same registry.
// 256..259 must reach managed dispatch without wrapping back to the founding tale.
void check_next_rooms() {
  using namespace chronicle_slots;
  static std::array<std::byte, 0x600> flags{};
  auto publish = [] { apply_mod_chronicle_records(game.data(), [] { return flags.data(); }); };
  static std::array<std::array<std::byte, 0x110>, units> events{};
  static std::array<std::array<std::byte, 0xC8>, groups> rooms{};
  auto *table = text_header.data() + 24;

  for (std::size_t room = 0; room < groups; ++room) {
    auto *row = rooms[room].data();
    native_field<std::byte *>(game.data(), 0x583038 + group(room) * 8) = row;
    for (auto pos : {8, 10}) native_field<std::uint16_t>(row, pos) = group(room);
    native_field<std::uint32_t>(table, (0x46D4 + group(room)) * 4) = 0x20000;

    for (std::size_t i = 0; i < stages; ++i) {
      const auto slot = room * stages + i;
      auto *entry = events[slot].data();
      native_field<std::byte *>(game.data(), 0x554E08 + event(slot) * 8) = entry;
      for (auto pos : {8, 10}) native_field<std::uint16_t>(entry, pos) = event(slot);

      native_field<std::uint32_t>(table, (0x3D72 + event(slot)) * 4) = 0x20004;
      constexpr wchar_t titles[] = L"next\0stage";
      CHECK(invoke_chronicle_event_service(Operation::SetChronicleEvent, slot,
                (4u << 8) | 1u, titles, sizeof(titles)) == 0);
    }
  }

  // Foreign event and group rows must remain untouched.
  native_field<std::uint8_t>(events[228].data(), 12) = 3;
  native_field<std::uint8_t>(rooms[64].data(), 12) = 4;
  publish();
  CHECK(!mod_chronicle_bindings[228].event && !mod_chronicle_bindings[259].event);
  CHECK(native_field<std::uint8_t>(events[228].data(), 12) == 3);
  CHECK(native_field<std::uint8_t>(rooms[64].data(), 12) == 4);

  native_field<std::uint8_t>(events[228].data(), 12) = 0;
  native_field<std::uint8_t>(rooms[64].data(), 12) = 0;
  publish();

  for (std::size_t slot = 0; slot < units; ++slot) {
    CHECK(active_chronicle_binding(game.data(), slot));
    auto *room = rooms[slot / stages].data();
    CHECK(native_field<std::uint8_t>(room, 0x58) == 4);
    CHECK(native_field<std::uint16_t>(room, 0x4A + 2 * (slot % stages)) == event(slot));
    CHECK(native_field<std::byte *>(events[slot].data(), 0x10) == room);
  }

  const auto before = deliveries;
  for (int slot = int(first_extra * stages); slot < int(units); ++slot) {
    expected_slot = slot;
    expected_result = slot % 2;
    native_field<std::uint8_t>(module.data(), 0x2E9A58A) = static_cast<std::uint8_t>(expected_result);
    run_chronicle_event(event(slot), 0);
    run_chronicle_event(event(slot), 0);
    CHECK(native_field<std::uint8_t>(events[slot].data(), 0xFD) == 1);
    CHECK(invoke_chronicle_event_service(Operation::RearmChronicleEvent, slot, 0, nullptr, 0) == 0);
  }

  CHECK(deliveries == before + 32);
  publish();

  for (std::size_t slot = first_extra * stages; slot < units; ++slot) {
    CHECK(!native_field<std::uint8_t>(events[slot].data(), 0xFD));
    CHECK(invoke_chronicle_event_service(Operation::SetChronicleEvent, slot, 0, nullptr, 0) == 0);
  }

  publish();
  for (std::size_t slot = 0; slot < units; ++slot)
    CHECK(active_chronicle_binding(game.data(), slot) == (slot < first_extra * stages));
  std::cout << "260 simultaneous stages, 32 next-stage dispatch/rearm/clear checks passed\n";
}
#endif

int main(int argc, char **argv) {
  std::array<std::uint32_t, 6> stock_keys{560001, 560010, 520060, 520065, 4320002, 4320047};
  CHECK(argc == 1 || argc == 1 + stock_keys.size());
  for (int i = 1; i < argc; ++i)
    stock_keys[i - 1] = static_cast<std::uint32_t>(std::stoul(argv[i]));
  native_ui_module = reinterpret_cast<std::uintptr_t>(module.data());

  native_field<std::byte *>(module.data(), 0x2E98BC8) = game.data();
  native_field<std::byte *>(module.data(), 0x2C64390) = text_header.data();
  native_field<std::uint16_t>(text_header.data(), 8) = 22564;
  native_field<std::uint16_t>(text_header.data(), 10) = 4;
  native_field<std::uint32_t>(text_header.data(), 16) = 24;
  native_field<std::byte *>(game.data(), 0x554E08 + 1100 * 8) = event_row.data();
  native_field<std::byte *>(game.data(), 0x583038 + 284 * 8) = group_row.data();

  for (auto offset : {8u, 10u}) {
    native_field<std::uint16_t>(event_row.data(), offset) = 1100;
    native_field<std::uint16_t>(group_row.data(), offset) = 284;
  }

  auto *table = text_header.data() + 24;
  auto &group_title = native_field<std::uint32_t>(table, (0x46D4 + 284) * 4);
  auto &event_title = native_field<std::uint32_t>(table, (0x3D72 + 1100) * 4);
  group_title = 0x20000;
  event_title = 0x20004;
  chronicle_run_hook.original = reinterpret_cast<void *>(&original_run);
  chronicle_register_hook.original = reinterpret_cast<void *>(&original_registry);

  auto &done = native_field<std::uint8_t>(event_row.data(), 0xFD);

  std::array<std::byte, 0x80> registry{};
  std::array<std::byte, 0x20> groups{}, group{};
  std::array<std::byte, 0xB0> state{};
  std::array<std::byte *, 1> group_list{group.data()}, state_list{state.data()};
  native_field<std::byte *>(module.data(), 0x2E9A920) = registry.data();
  native_field<std::byte *>(registry.data(), 0x10) = groups.data();
  native_field<std::byte **>(groups.data(), 0) = group_list.data();
  native_field<std::byte **>(groups.data(), 8) = group_list.data() + group_list.size();
  native_field<std::byte *>(group.data(), 0) = group_row.data();
  native_field<std::byte **>(group.data(), 8) = state_list.data();
  native_field<std::byte **>(group.data(), 0x10) = state_list.data() + state_list.size();
  native_field<std::byte *>(state.data(), 8) = event_row.data();
  auto &list_status = native_field<std::uint32_t>(state.data(), 0x54);

  auto check_stock = [&]() {
    const auto previous_deliveries = deliveries;
    const auto previous_done = done;

    for (std::uint16_t id : {501, 546}) {
      const auto flag = std::uint64_t(id) << 32;
      const auto previous_runs = original_runs.size();
      CHECK(run_chronicle_event(id, flag) == flag + id);
      CHECK(original_runs.size() == previous_runs + 1);
      CHECK(original_runs.back().first == id && original_runs.back().second == flag);
    }

    for (auto key : stock_keys)
      CHECK(mod_chronicle_message_key(key) == key);
    CHECK(deliveries == previous_deliveries && done == previous_done);
  };

  check_stock();
  // The two predicates and result preview travel in the same Set request.
  constexpr wchar_t requested[] = L"group\0event\0reward\0\1in force\0\0unclaimed";

  const auto set_conditions = [&](const wchar_t *words, std::size_t count) {
    return invoke_chronicle_event_service(Operation::SetChronicleEvent, 0,
        (4u << 8) | 13u, words, static_cast<std::uint32_t>(count * sizeof(wchar_t))).value();
  };

  CHECK(set_conditions(requested, std::size(requested)) == 0);
  const auto &registered = mod_chronicles[0];
  CHECK(!registered.available && registered.result_preview == L"reward" && registered.conditions.size() == 2);
  CHECK(registered.conditions[0].met && std::wstring(registered.conditions[0].text) == L"in force");
  CHECK(!registered.conditions[1].met && std::wstring(registered.conditions[1].text) == L"unclaimed");

  // Bits 0 (met) and 1 (hidden) are both valid.
  constexpr wchar_t invalid_condition[] = L"group\0event\0reward\0\4text";
  CHECK(set_conditions(invalid_condition, std::size(invalid_condition)) == static_cast<int>(Status::InvalidApi));
  CHECK(registered.conditions.size() == 2);
  refresh();
  CHECK(displayed_result == L"reward" && displayed_conditions.size() == 2 && list_status == 2);
  CHECK(native_field<unsigned>(state.data(), 0x48) == 2 && native_field<unsigned>(state.data(), 0x50) == 1);

  constexpr wchar_t hidden[] = L"group\0event\0reward\0\2secret\0\1visible\0\0missing";
  CHECK(set_conditions(hidden, std::size(hidden)) == 0);
  displayed_conditions.clear();
  refresh();
  CHECK(list_status == 0 && displayed_conditions.size() == 2);
  CHECK(std::wstring(displayed_conditions.front().text) == L"visible");
  CHECK(native_field<unsigned>(state.data(), 0x48) == 2 && native_field<unsigned>(state.data(), 0x50) == 1);

  std::uint16_t notices[8]{}, titles[8]{};
  native_field<std::uint16_t *>(registry.data(), 0x38) = notices;
  native_field<std::uint16_t *>(registry.data(), 0x50) = titles;
  auto &notice_end = native_field<std::uint16_t *>(registry.data(), 0x40);
  auto &title_end = native_field<std::uint16_t *>(registry.data(), 0x58);
  notice_end = notices;
  title_end = titles;

  native_field<std::byte *>(registry.data(), 0x18) = groups.data();
  auto bar = [&] { apply_mod_chronicle_states(game.data(), true, chronicle_bar_list); };
  auto &blue = native_field<unsigned>(event_row.data(), 0x98);
  auto &read = native_field<std::uint8_t>(group_row.data(), 0x63);
  read = 1;
  bar();
  CHECK(!blue && read && notice_end == notices && title_end == titles);

  // 미발생인 기 뒤에 공개 조건만 있는 승이 있어도 상황과 도시 띠는 열리지 않는다.
  {
    std::array<std::byte, 0x110> second{};
    std::array<std::byte, 0xB0> header{}, next{};
    std::array<std::byte *, 3> stages{header.data(), state.data(), next.data()};
    auto &second_record = native_field<std::byte *>(game.data(), 0x554E08 + 1101 * 8);
    second_record = second.data();
    for (auto offset : {8u, 10u})
      native_field<std::uint16_t>(second.data(), offset) = 1101;

    native_field<std::uint32_t>(table, (0x3D72 + 1101) * 4) = 0x20008;
    native_field<std::byte *>(next.data(), 8) = second.data();
    native_field<std::byte **>(group.data(), 8) = stages.data();
    native_field<std::byte **>(group.data(), 0x10) = stages.data() + stages.size();
    constexpr wchar_t later[] = L"group\0next\0\0first complete";
    CHECK(invoke_chronicle_event_service(Operation::SetChronicleEvent, 1, (4u << 8) | 9u, later, sizeof(later)) == 0);

    auto &status = native_field<unsigned>(header.data(), 0x54);
    auto &opened = native_field<std::uint8_t>(group_row.data(), 0x48);
    status = 2;
    refresh();
    CHECK(active_chronicle_binding(game.data(), 1) && !opened && !status && !list_status);
    CHECK(native_field<unsigned>(state.data(), 0x48) == 2 && native_field<unsigned>(state.data(), 0x50) == 1);
    status = 2;
    bar();
    CHECK(!status && !native_field<unsigned>(next.data(), 0x54) && notice_end == notices && title_end == titles);
    CHECK(set_conditions(requested, std::size(requested)) == 0);
    status = 2;
    refresh();
    CHECK(opened && status == 2 && list_status == 2);
    done = 1;
    list_status = 3;
    CHECK(invoke_chronicle_event_service(Operation::SetChronicleEvent, 1, (4u << 8) | 13u, hidden,
        sizeof(hidden)) == 0);
    refresh();
    CHECK(!opened && !status && list_status == 3);
    CHECK(invoke_chronicle_event_service(Operation::SetChronicleEvent, 1, 0, nullptr, 0) == 0);
    done = 0;

    native_field<std::byte **>(group.data(), 8) = state_list.data();
    native_field<std::byte **>(group.data(), 0x10) = state_list.data() + state_list.size();
    refresh();
    second_record = nullptr;
  }

  CHECK(set_slot(true) == 0);
  refresh();
  bar();
  CHECK(blue && !read && notices[0] == 1100 && titles[0] == 284);
  blue = 0;
  read = 1;
  notice_end = notices;
  title_end = titles;
  bar();
  CHECK(!blue && read && notice_end == notices && title_end == titles);
  CHECK(set_slot(false) == 0);
  bar();
  CHECK(set_slot(true) == 0);
  bar();
  CHECK(blue && !read && notice_end == notices + 1 && title_end == titles + 1);
  queue_chronicle_notice(registry.data(), event_row.data(), group_row.data());
  CHECK(notice_end == notices + 1 && title_end == titles + 1);

  native_field<std::byte *>(registry.data(), 0x18) = nullptr;
  clear_slot();
  refresh();
  CHECK(set_slot(true) == 0);
  fail_next_title_write = true;
  refresh();
  CHECK(group_title == 0x20000 && event_title == 0x20004 && !mod_chronicle_bindings[0].event);
  refresh();
  CHECK(group_title != 0x20000 && event_title != 0x20004 && mod_chronicle_bindings[0].event);
  CHECK(mod_chronicle_message_key(chronicle_description_key + 1100) == custom_description);
  check_stock();
  CHECK(run_chronicle_event(1100, 17) == 1117 && deliveries == 1 && done);
  check_stock();
  run_chronicle_event(1100, 17);
  CHECK(deliveries == 1);
  rearm_slot();
  clear_slot();
  set_slot(true);
  refresh();
  CHECK(done);
  clear_slot();
  refresh();
  CHECK(group_title == 0x20000 && event_title == 0x20004 && !native_field<std::byte *>(event_row.data(), 0x10));
  CHECK(mod_chronicle_message_key(chronicle_description_key + 1100) == chronicle_description_key + 1100);
  rearm_slot();
  set_slot(true);
  refresh();
  CHECK(!done && list_status == 1);
  set_slot(false);
  CHECK(list_status == 2);
  run_chronicle_event(1100, 0);
  CHECK(deliveries == 1);
  clear_slot();
  refresh();

  native_field<wchar_t>(table, 0x20004) = L'X';
  set_slot(true);
  refresh();
  CHECK(group_title == 0x20000 && event_title == 0x20004 && !mod_chronicle_bindings[0].event);

  native_field<wchar_t>(table, 0x20004) = 0;
  native_field<std::uint8_t>(group_row.data(), 12) = 2;
  refresh();
  CHECK(!mod_chronicle_bindings[0].event && native_field<std::uint8_t>(group_row.data(), 12) == 2);

  native_field<std::uint8_t>(group_row.data(), 12) = 0;
  refresh();
  CHECK(mod_chronicle_bindings[0].event);
  rearm_slot();
  ++world_save_generation;
  refresh();
  CHECK(done && !mod_chronicles[0].used && !mod_chronicle_rearm[0] && group_title == 0x20000 && event_title == 0x20004);
  check_stock();
  CHECK(chronicle_pointer_range(group_list.data(), group_list.data() + 1, 1));
  CHECK(!chronicle_pointer_range(group_list.data() + 1, group_list.data(), 1));
  CHECK(!chronicle_pointer_range(group_list.data(), reinterpret_cast<std::byte **>(group.data() + 1), 64));

  constexpr std::uint16_t person_id = 952;
  std::array<std::byte, 0x30> person{}, other{};
  auto &officer = native_field<std::byte *>(event_row.data(), 0x78);
  auto &year = native_field<std::uint16_t>(group_row.data(), 0x6A);
  auto &month = native_field<std::uint8_t>(group_row.data(), 0x6C);
  auto &today_year = native_field<std::uint16_t>(game.data(), 0x72D0);
  auto &today_month = native_field<std::uint8_t>(game.data(), 0x72D2);
  native_field<std::byte *>(game.data(), 0x21BDF0 + person_id * 8) = person.data();
  native_field<std::uintptr_t>(person.data(), 0) = native_ui_module + 0x2688548;
  native_field<std::uint16_t>(person.data(), 8) = person_id;
  const Header details{1, person_id, 0, 0, 200, 6};
  officer = other.data();
  year = 198;
  month = 2;
  today_year = 200;
  today_month = 5;
  rearm_slot();
  CHECK(set_detailed(details) == 0);
  refresh();
  CHECK(officer == person.data() && year == 200 && month == 6 && list_status == 1 && !done);
  CHECK(native_field<std::byte *>(state.data(), 0x98) == person.data());
  today_month = 6;
  refresh();
  CHECK(list_status == 1);
  today_month = 7;
  refresh();
  CHECK(list_status == 2);
  today_year = 199;
  today_month = 0;
  refresh();
  CHECK(list_status == 2);
  today_year = 201;
  today_month = 1;
  run_chronicle_event(1100, 0);
  CHECK(deliveries == 1);
  for (const Header invalid : {Header{2, 0, 0, 0, 0, 0}, Header{1, 5201, 0, 0, 0, 0},
      Header{1, 0, person_id, 0, 0, 0}, Header{1, person_id, person_id, 0, 0, 0},
      Header{1, 0, 0, 0, 0, 1}, Header{1, 0, 0, 0, 200, 0}, Header{1, 0, 0, 0, 200, 13}})
    CHECK(set_detailed(invalid) == static_cast<int>(Status::InvalidApi));

  native_field<std::uint16_t>(person.data(), 8) = person_id + 1;
  CHECK(set_detailed(details) == static_cast<int>(Status::InvalidBinding));
  native_field<std::uint16_t>(person.data(), 8) = person_id;
  CHECK(officer == person.data() && year == 200 && month == 6);
  CHECK(set_slot(true) == 0);
  CHECK(officer == other.data() && year == 198 && month == 2);
  CHECK(set_detailed(details) == 0);
  CHECK(officer == person.data() && year == 200 && month == 6);
  officer = nullptr;  // Replaced by another publisher.
  refresh();
  clear_slot();
  refresh();
  CHECK(officer == nullptr && year == 198 && month == 2);
  check_stock();

  auto &open = native_field<std::uint8_t>(group_row.data(), 0x48);
  for (std::uint8_t initial_open : {0, 1}) {
    open = initial_open;
    CHECK(set_slot(true) == 0);
    refresh();
    CHECK(mod_chronicle_bindings[0].event == event_row.data() && open == 1);
    clear_slot();
    refresh();
    CHECK(!mod_chronicle_bindings[0].event && open == initial_open);
  }

  std::array<wchar_t, 151> preview{};
  for (bool with_header : {false, true}) {
    const std::wstring text = L"Line 1\nLine 2";
    CHECK(set_result(text, with_header) == 0);
    CHECK(!copy_mod_chronicle_result_preview(1100, preview.data(), preview.size()));
    refresh();
    CHECK(copy_mod_chronicle_result_preview(1100, preview.data(), preview.size()) && preview.data() == text);
    CHECK(!copy_mod_chronicle_result_preview(1100, preview.data(), text.size()));
    CHECK(!copy_mod_chronicle_result_preview(501, preview.data(), preview.size()));
    CHECK(!copy_mod_chronicle_result_preview(546, preview.data(), preview.size()));
    CHECK(set_result(std::wstring(150, L'x'), with_header) == 0);
    CHECK(copy_mod_chronicle_result_preview(1100, preview.data(), preview.size()) &&
        std::wcslen(preview.data()) == 150);
    for (const std::wstring invalid : {std::wstring{}, std::wstring(151, L'x'), std::wstring(L"a\0b", 3),
                                      std::wstring(L"a\tb"), std::wstring(L"a\x007F")})
      CHECK(set_result(invalid, with_header) == static_cast<int>(Status::InvalidApi));
    rearm_slot();
    refresh();

    const auto previous_deliveries = deliveries;
    on_original_finish = []() {
      clear_slot();
      set_slot(true);
    };

    run_chronicle_event(1100, 3);
    CHECK(deliveries == previous_deliveries && dispatch_depth == 0);
    CHECK(!copy_mod_chronicle_result_preview(1100, preview.data(), preview.size()));
    clear_slot();
    refresh();
  }

  check_stock();
#ifdef PUNGUN_NEXT_CHRONICLES
  check_next_rooms();
#endif
  std::cout << "Chronicle lifecycle checks passed\n";
}
