#include "city_links.h"
#include "city_expansion.h"
#include "road_rules.h"
#include "city_music.h"
#include "city_save.h"
#include "city_night.h"
#include "spy_missions.h"

#include "city_bitmask.h"
#include "force_cities.h"
#include "mid_hook.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <MinHook.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstring>
#include <fstream>
#include <sstream>

#include "../../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"

namespace s8::pungun::cities {
namespace {

// 게임 판 1.0.1.17109 주소.
constexpr std::uintptr_t ROOT_POINTER_RVA = 0x2E98BC8;
constexpr std::uintptr_t TABLE_OFFSET = 0x3C21770; // city_expansion 이 옮긴 도시 표
constexpr int FIRST_EXTRA = 52;
constexpr int MAX_EXTRA = 44; // 옮긴 도시 표 96칸 - 52

constexpr std::uintptr_t NEW_SCENARIO_RVA = 0x16C84F0;
constexpr std::uintptr_t LOAD_SCENARIO_RVA = 0x16C8BD0;
constexpr std::uintptr_t PERSON_SETTING_ENTER_RVA = 0x1C60BB0; // 등록무장 배치 화면 들어옴(함수표 칸 2)
constexpr std::uintptr_t CITY_RECORDS_END = 0x16CDB66;
constexpr std::uintptr_t RESET_CITY = 0x1704720; // CityData 생성자도 호출하는 초기화 함수

// CityData 칸
constexpr std::uintptr_t CITY_DISPLAY = 0x0A;     // u16 표시 번호(번호+1)
constexpr std::uintptr_t CITY_KIND = 0x10;        // 규모 정의
constexpr std::uintptr_t CITY_PROVINCE = 0x18;    // 주
constexpr std::uintptr_t CITY_NEIGHBOURS = 0x20;  // 이웃 6칸
constexpr std::uintptr_t CITY_FIELD_FLAGS = 0x50; // 이웃별 전장 있음 6칸(u8)
constexpr std::uintptr_t CITY_FIELDS = 0x58;      // 이웃별 전장 6칸
constexpr std::uintptr_t CITY_DEFAULT_FIELD = 0x88;
constexpr std::uintptr_t CITY_CORPS = 0x90;
constexpr std::uintptr_t CITY_STATS = 0xC8;
constexpr std::size_t CITY_STATS_SIZE = 0x20;
constexpr int NEIGHBOUR_SLOTS = 6;

// 도시 이름 글자: 공용 글자 표(2C64390) 머리 +0x10 시작, +0xA 칸 너비. 표시 번호 53 의 이름 칸이 9079.
constexpr std::uintptr_t TEXT_TABLE_RVA = 0x2C64390;
constexpr std::uint32_t CITY_NAME_TEXT_BASE = 9079 - 53;
constexpr std::uintptr_t UI_OWNER_RVA = 0x14ED0; // 반환값 +0x118 이 UI 할당기
constexpr std::uint32_t UI_TEXT_TAG = 0x35;

// 도시 집합 등록부와 칸 받기 함수(11050(등록부, 집합 번호, 1)).
constexpr std::uintptr_t CITY_SET_REGISTRY_RVA = 0x34C8620;
constexpr std::uintptr_t CITY_SET_SLOT_RVA = 0x11050;

using ScenarioFn = std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t);

std::uintptr_t game = 0;
std::vector<CityDefinition> cities;
std::array<std::atomic<int>, MAX_EXTRA> region_sources{};
std::vector<wchar_t*> name_texts;
Log write;
ScenarioFn original_new = nullptr;
ScenarioFn original_load = nullptr;
ScenarioFn original_person_setting_enter = nullptr;

template<typename T>
T& at(std::uintptr_t address, std::uintptr_t offset = 0) {
    return *reinterpret_cast<T*>(address + offset);
}

std::uintptr_t city(int id) {
    const auto root = at<std::uintptr_t>(game + ROOT_POINTER_RVA);
    return root ? at<std::uintptr_t>(root + TABLE_OFFSET + id * sizeof(void*)) : 0;
}

void seed_stats(std::uintptr_t extra, const CityDefinition& definition) {
    if (definition.stats_from <= 0 || definition.stats_from >= FIRST_EXTRA)
        return;
    if (const auto donor = city(definition.stats_from))
        std::memcpy(reinterpret_cast<void*>(extra + CITY_STATS), reinterpret_cast<const void*>(donor + CITY_STATS),
            CITY_STATS_SIZE);
}

// 내정 넷은 +0xCE 부터 (현재 u16, 최대 u16) 짝이다(+0xCC 는 늘 1 인 다른 칸). 새 판을 짜면 최대는 남고 현재만 0 이 되므로 현재값만 본다.
bool stats_empty(std::uintptr_t extra) {
    constexpr std::uintptr_t DOMESTIC_PAIRS = 0xCE;
    for (std::size_t pair = 0; pair < 4; ++pair)
        if (at<std::uint16_t>(extra, DOMESTIC_PAIRS + pair * 4) != 0)
            return false;
    return true;
}

// 시나리오 파일의 도시 기록. 사실 시나리오는 도시마다 정해진 줄 범위에서 시작 날짜 이전의 마지막 줄을 쓴다.
// 원작 도시가 쓰지 않는 1740번부터가 더한 도시의 자리이며, 풍운 편집기도 같은 자리에 적는다.
constexpr std::uintptr_t CITY_ROW_FIRST = 0x288, CITY_ROW_LAST = 0x28A; // s16
constexpr std::int16_t EXTRA_ROW_FIRST = 1740, EXTRA_ROW_LAST = 1999;
constexpr std::uintptr_t SCENARIO_CITY_ROWS = 0x58B4C0, SCENARIO_TYPE = 0x72F0, SCENARIO_YEAR = 0x72D0, SCENARIO_MONTH = 0x72D2;
constexpr std::uintptr_t ROW_CITY = 8, ROW_DATE = 0x10, CITY_ID = 8;

bool has_scenario_row(int id) {
    const auto root = at<std::uintptr_t>(game + ROOT_POINTER_RVA);
    const bool history = at<std::uint8_t>(root, SCENARIO_TYPE) == 1;
    const int start = at<std::uint16_t>(root, SCENARIO_YEAR) << 8 | at<std::uint8_t>(root, SCENARIO_MONTH);
    for (int index = history ? EXTRA_ROW_FIRST : id - 1; index <= (history ? EXTRA_ROW_LAST : id - 1); ++index) {
        const auto row = at<std::uintptr_t>(root + SCENARIO_CITY_ROWS, index * sizeof(void*));
        const auto owner = row ? at<std::uintptr_t>(row, ROW_CITY) : 0;
        if (!owner || at<std::uint8_t>(owner, CITY_ID) != id)
            continue;
        if ((at<std::uint16_t>(row, ROW_DATE) << 8 | at<std::uint8_t>(row, ROW_DATE + 2)) <= start)
            return true;
    }
    return false;
}

// 이름·규모·주·이웃·전장만 보존한다. 군단부터는 모두 지난 판의 상태다.
void reset_state(std::uintptr_t extra) {
    std::array<std::uint8_t, CITY_CORPS - CITY_DISPLAY> layout;
    auto* start = reinterpret_cast<void*>(extra + CITY_DISPLAY);
    std::memcpy(layout.data(), start, layout.size());
    reinterpret_cast<void (*)(std::uintptr_t)>(game + RESET_CITY)(extra);
    std::memcpy(start, layout.data(), layout.size());
}

// 저장의 도시 기록을 읽고 나면 RDI는 마지막으로 읽은 칸 바로 다음을 가리킨다.
// 0번도 기록하므로 51도시 저장의 첫 누락 번호는 52다.
void clear_missing_cities(Registers& r) noexcept {
    if (at<int>(r.rbx, 0x20) != 1 || at<int>(r.rbx, 0x50) != 0)
        return; // 쓰기 또는 읽기 오류
    const auto root = at<std::uintptr_t>(game + ROOT_POINTER_RVA);
    const auto table = root + TABLE_OFFSET;
    if (!root || r.rdi < table || (r.rdi - table) % sizeof(void*) != 0)
        return;
    const auto first = (r.rdi - table) / sizeof(void*);
    if (first < FIRST_EXTRA)
        return;
    // 저장에서 읽은 더한 도시 중 내정 값이 통째로 0 인 곳(시나리오 고르기로 시작해 한 번도 채우지 않고 저장한 판)을 채운다.
    for (std::size_t index = 0; index < cities.size() && FIRST_EXTRA + index < first; ++index)
        if (const auto extra = city(FIRST_EXTRA + static_cast<int>(index)); extra && stats_empty(extra))
            seed_stats(extra, cities[index]);
    if (first >= FIRST_EXTRA + cities.size())
        return;
    for (std::size_t index = first - FIRST_EXTRA; index < cities.size(); ++index) {
        const auto extra = city(FIRST_EXTRA + static_cast<int>(index));
        if (!extra)
            continue;
        reset_state(extra);
        seed_stats(extra, cities[index]);
    }
}

int slot_of(std::uintptr_t owner, std::uintptr_t other) {
    for (int slot = 0; slot < NEIGHBOUR_SLOTS; ++slot)
        if (at<std::uintptr_t>(owner, CITY_NEIGHBOURS + slot * 8) == other)
            return slot;
    return -1;
}

int free_slot(std::uintptr_t owner) { return slot_of(owner, 0); }

RoadRules roads;

// The army stores origin and target at +0 and +0x10. Only the attacking
// main army (side 1) uses this limit. Relief groups have their own budgets.
int road_limit(std::uintptr_t army, int original) {
    if (!army || at<int>(army, 0x20) != 1) return original;
    const auto from = at<std::uintptr_t>(army, 0), to = at<std::uintptr_t>(army, 0x10);
    if (!from || !to) return original;
    int a = 0, b = 0;
    for (int id = 1; id < FIRST_EXTRA + static_cast<int>(cities.size()); ++id) {
        const auto ptr = city(id);
        if (ptr == from) a = id;
        if (ptr == to) b = id;
    }
    return a && b && slot_of(from, to) >= 0 ? roads.limit(a, b, original) : original;
}

// 1462FDC follows the game's default/explicit maximum selection, before
// officers are picked. The original stack starts after the saved registers.
void road_auto(Registers& r) {
    const auto stack = reinterpret_cast<std::uintptr_t>(&r) + sizeof(r);
    auto& cap = at<int>(stack, 0x30);
    if (cap > 0) cap = road_limit(r.r15, cap);
}

// 194A658 sets the dialog argument (+0x40) to ten on both entry and retry.
void road_dialog(Registers& r) {
    at<int>(r.rbp, 0x230) = road_limit(r.rbp + 0x4FB0, 10);
}

// A different detour (e.g. via Yuzhang) cannot stand in for a missing leg.
bool has_split_road(const std::vector<int>& path) {
    const auto joined = [](std::uintptr_t x, std::uintptr_t y) {
        return x && y && slot_of(x, y) >= 0 && slot_of(y, x) >= 0;
    };
    if (path.size() == 2) {
        // Older configurations only recorded the two endpoints of a single split.
        for (int i = 0; i < static_cast<int>(cities.size()); ++i) {
            const auto mid = city(FIRST_EXTRA + i);
            if (joined(city(path.front()), mid) && joined(mid, city(path.back()))) return true;
        }
        return false;
    }
    for (std::size_t i = 1; i < path.size(); ++i)
        if (!joined(city(path[i - 1]), city(path[i]))) return false;
    return true;
}

void change_native_roads(std::string& linked, std::string& failed) {
    auto assign = [](std::uintptr_t owner, int slot, std::uintptr_t target,
                     std::uintptr_t field, std::uint8_t flag) {
        at<std::uintptr_t>(owner, CITY_NEIGHBOURS + slot * 8) = target;
        at<std::uintptr_t>(owner, CITY_FIELDS + slot * 8) = field;
        at<std::uint8_t>(owner, CITY_FIELD_FLAGS + slot) = flag;
    };
    // Borrow fields before removing a shortcut. Keep each native row packed.
    for (const auto& path : roads.remove) {
        const int a = path.front(), b = path.back();
        const auto x = city(a), y = city(b);
        if (!x || !y || !has_split_road(path)) {
            failed += " split " + std::to_string(a) + "-" + std::to_string(b);
            continue;
        }
        for (auto owner : {x, y}) {
            const int slot = slot_of(owner, owner == x ? y : x);
            if (slot < 0) continue;
            int last = NEIGHBOUR_SLOTS - 1;
            while (last > slot && !at<std::uintptr_t>(owner, CITY_NEIGHBOURS + last * 8)) --last;
            if (last != slot)
                assign(owner, slot, at<std::uintptr_t>(owner, CITY_NEIGHBOURS + last * 8),
                    at<std::uintptr_t>(owner, CITY_FIELDS + last * 8), at<std::uint8_t>(owner, CITY_FIELD_FLAGS + last));
            assign(owner, last, 0, 0, 0);
        }
    }
    for (auto [a,b] : roads.add) {
        const auto x = city(a), y = city(b);
        const auto label = " " + std::to_string(a) + "-" + std::to_string(b);
        if (!x || !y) { failed += label; continue; }
        const int xy = slot_of(x, y), yx = slot_of(y, x);
        const int i = xy < 0 ? free_slot(x) : xy, j = yx < 0 ? free_slot(y) : yx;
        const auto fx = at<std::uintptr_t>(x, CITY_DEFAULT_FIELD), fy = at<std::uintptr_t>(y, CITY_DEFAULT_FIELD);
        if (i < 0 || j < 0 || (!fx && !fy)) { failed += label; continue; }
        if (xy < 0) assign(x, i, y, fy ? fy : fx, 1);
        if (yx < 0) assign(y, j, x, fx ? fx : fy, 1);
        linked += label;
    }
}

// UI 할당기에서 글자 표 시작보다 뒤(32비트 거리 안)의 자리를 받아 이름을 쓴다.
// 저장을 불러오면 표가 새 자리로 옮겨지므로(매니저가 옮겨 싣기도 한다) 받아 둔 글자가 새 표에서 범위를
// 벗어날 수 있다. 그때 거리가 잘려 엉뚱한 주소를 가리켜 게임이 튕겼다(12-14). 범위 밖이면 다시 받는다.
wchar_t* name_text(std::size_t index, std::uintptr_t start) {
    const auto in_range = [start](const void* text) {
        const auto address = reinterpret_cast<std::uintptr_t>(text);
        return address > start && address - start < 0xFFFFFFF0;
    };
    if (name_texts.size() > index && name_texts[index] && in_range(name_texts[index]))
        return name_texts[index];
    struct Tag {
        std::uint32_t kind;
        std::uint32_t padding;
        std::uint64_t zero;
    };
    using OwnerFn = std::uintptr_t (*)();
    using AllocateFn = void* (*)(void*, std::size_t, Tag*);
    void* allocator = at<void*>(reinterpret_cast<OwnerFn>(game + UI_OWNER_RVA)(), 0x118);
    const auto allocate
        = reinterpret_cast<AllocateFn>(at<std::uintptr_t>(at<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(allocator)), 0x28));
    Tag tag{UI_TEXT_TAG, 0, 0};
    wchar_t* text = nullptr;
    for (int attempt = 0; attempt < 64 && !text; ++attempt) {
        auto* candidate = static_cast<wchar_t*>(allocate(allocator, 64, &tag));
        if (candidate && in_range(candidate))
            text = candidate;
    }
    if (!text)
        return nullptr;
    wcsncpy_s(text, 32, cities[index].name.c_str(), _TRUNCATE);
    name_texts.resize(std::max(name_texts.size(), index + 1));
    name_texts[index] = text;
    return text;
}

void write_name(std::size_t index, std::uintptr_t extra) {
    const auto head = at<std::uintptr_t>(game + TEXT_TABLE_RVA);
    if (!head)
        return;
    const std::uintptr_t start = head + at<std::uint32_t>(head, 0x10);
    const std::uint16_t width = at<std::uint16_t>(head, 0xA);
    wchar_t* text = name_text(index, start);
    if (!text) {
        write("이름 글자 자리를 받지 못했습니다: " + std::to_string(FIRST_EXTRA + index));
        return;
    }
    const auto display = static_cast<std::uint16_t>(FIRST_EXTRA + index + 1);
    at<std::uint32_t>(start, (CITY_NAME_TEXT_BASE + display) * width)
        = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text) - start);
    at<std::uint16_t>(extra, CITY_DISPLAY) = display;
}

// 이동·도시방침 후보는 도시 집합에서 나온다. 집합에는 1~51번만 있으므로 넣는다.
void register_city(std::uintptr_t extra) {
    const std::uintptr_t registry = game + CITY_SET_REGISTRY_RVA;
    const auto root = at<std::uintptr_t>(game + ROOT_POINTER_RVA);
    const std::uint32_t key = at<std::uint32_t>(at<std::uintptr_t>(root, 0x10));
    for (auto node = at<std::uintptr_t>(at<std::uintptr_t>(registry, 0x10), key * 8); node; node = at<std::uintptr_t>(node, 8))
        if (at<std::uintptr_t>(node) == extra)
            return;
    using SlotFn = std::uintptr_t* (*)(std::uintptr_t, std::uint32_t, std::uint8_t);
    if (std::uintptr_t* slot = reinterpret_cast<SlotFn>(game + CITY_SET_SLOT_RVA)(registry, key, 1))
        *slot = extra;
}

// 앞의 두 이웃 a·b 사이의 전장을 빌린다: 더한 도시의 a 쪽 칸에는 b 가 a 로 가는 전장을,
// b 쪽 칸에는 a 가 b 로 가는 전장을 둔다. a·b 의 더한 도시 쪽 칸에는 각자의 전장을 둔다.
void borrow_fields(std::uintptr_t extra, std::uintptr_t a, std::uintptr_t b) {
    const int a_to_b = slot_of(a, b), b_to_a = slot_of(b, a);
    const int extra_a = slot_of(extra, a), extra_b = slot_of(extra, b);
    const int a_extra = slot_of(a, extra), b_extra = slot_of(b, extra);
    if (a_to_b < 0 || b_to_a < 0 || extra_a < 0 || extra_b < 0 || a_extra < 0 || b_extra < 0)
        return;
    const auto field_a = at<std::uintptr_t>(a, CITY_FIELDS + a_to_b * 8);
    const auto field_b = at<std::uintptr_t>(b, CITY_FIELDS + b_to_a * 8);
    at<std::uintptr_t>(extra, CITY_FIELDS + extra_a * 8) = field_b;
    at<std::uint8_t>(extra, CITY_FIELD_FLAGS + extra_a) = 1;
    at<std::uintptr_t>(extra, CITY_FIELDS + extra_b * 8) = field_a;
    at<std::uint8_t>(extra, CITY_FIELD_FLAGS + extra_b) = 1;
    at<std::uintptr_t>(extra, CITY_DEFAULT_FIELD) = field_b;
    at<std::uintptr_t>(a, CITY_FIELDS + a_extra * 8) = field_a;
    at<std::uint8_t>(a, CITY_FIELD_FLAGS + a_extra) = 1;
    at<std::uintptr_t>(b, CITY_FIELDS + b_extra * 8) = field_b;
    at<std::uint8_t>(b, CITY_FIELD_FLAGS + b_extra) = 1;
}

bool is_extra(int id) { return id >= FIRST_EXTRA && id < FIRST_EXTRA + static_cast<int>(cities.size()); }

// 전장을 빌릴 원래 도시 둘: 이웃 가운데 서로 이웃인 첫 짝.
std::pair<int, int> field_pair(const CityDefinition& definition) {
    for (std::size_t i = 0; i < definition.neighbours.size(); ++i)
        for (std::size_t j = i + 1; j < definition.neighbours.size(); ++j) {
            const int a = definition.neighbours[i], b = definition.neighbours[j];
            if (is_extra(a) || is_extra(b) || !city(a) || !city(b))
                continue;
            if (slot_of(city(a), city(b)) >= 0 && slot_of(city(b), city(a)) >= 0)
                return {a, b};
        }
    return {0, 0};
}

void restore_cities(bool new_game) {
    reset_city_music();
    std::string linked, failed;
    // Ye's six slots fill before the old Nanpi and Pingyuan shortcuts are
    // removed. Retry blocked pairs only after the replacement roads exist.
    std::vector<RoadRules::Pair> deferred;
    auto connect = [&](int self, int id) {
        const auto extra = city(self), other = city(id);
        if (!extra || !other) return false;
        const int forward = slot_of(extra, other), reverse = slot_of(other, extra);
        const int mine = forward < 0 ? free_slot(extra) : forward;
        const int theirs = reverse < 0 ? free_slot(other) : reverse;
        if (mine < 0 || theirs < 0) return false;
        at<std::uintptr_t>(extra, CITY_NEIGHBOURS + mine * 8) = other;
        at<std::uintptr_t>(other, CITY_NEIGHBOURS + theirs * 8) = extra;
        linked += " " + std::to_string(self) + "-" + std::to_string(id);
        return true;
    };
    // 도시 객체는 프로세스 내내 같으므로, 지난 판의 이웃·전장을 먼저 모두 비운다(더한 도시끼리 잇기 전에).
    for (std::size_t index = 0; index < cities.size(); ++index) {
        const std::uintptr_t extra = city(FIRST_EXTRA + static_cast<int>(index));
        if (!extra)
            continue;
        std::memset(reinterpret_cast<void*>(extra + CITY_NEIGHBOURS), 0, NEIGHBOUR_SLOTS * 8);
        std::memset(reinterpret_cast<void*>(extra + CITY_FIELD_FLAGS), 0, NEIGHBOUR_SLOTS);
        std::memset(reinterpret_cast<void*>(extra + CITY_FIELDS), 0, NEIGHBOUR_SLOTS * 8);
        at<std::uintptr_t>(extra, CITY_DEFAULT_FIELD) = 0;
    }
    for (std::size_t index = 0; index < cities.size(); ++index) {
        const CityDefinition& definition = cities[index];
        const int self = FIRST_EXTRA + static_cast<int>(index);
        const std::uintptr_t extra = city(self);
        if (!extra)
            continue;
        for (const int id : definition.neighbours)
            if (!connect(self, id))
                deferred.push_back({self, id});
        if (const auto [a, b] = field_pair(definition); a)
            borrow_fields(extra, city(a), city(b));
        if (const std::uintptr_t kind = city(definition.kind_from)) {
            // A city linked only to other added cities may have no adjacent
            // native pair to borrow. Its regional donor still has a battlefield.
            if (!at<std::uintptr_t>(extra, CITY_DEFAULT_FIELD))
                at<std::uintptr_t>(extra, CITY_DEFAULT_FIELD) = at<std::uintptr_t>(kind, CITY_DEFAULT_FIELD);
            at<std::uintptr_t>(extra, CITY_KIND) = at<std::uintptr_t>(kind, CITY_KIND);
            at<std::uintptr_t>(extra, CITY_PROVINCE) = at<std::uintptr_t>(kind, CITY_PROVINCE);
        }
        // 시나리오 고르기에서 시작한 새 판은 16C84F0 이 아니라 16C8BD0 을 탄다(12-07). 내정 값이 통째로 0 이면
        // 아직 한 번도 채우지 않은 것이므로 채운다. 값이 0 이면 도시 화면에 궁성 모델도 나오지 않는다.
        // 시나리오에 이 도시의 기록이 있으면 게임이 적용한 시작값을 둔다.
        if (stats_empty(extra) || (new_game && !has_scenario_row(self)))
            seed_stats(extra, definition);
        at<std::int16_t>(extra, CITY_ROW_FIRST) = EXTRA_ROW_FIRST;
        at<std::int16_t>(extra, CITY_ROW_LAST) = EXTRA_ROW_LAST;
        write_name(index, extra);
        register_city(extra);
    }
    change_native_roads(linked, failed);
    for (auto [self, id] : deferred)
        if (!connect(self, id))
            failed += " " + std::to_string(self) + "-" + std::to_string(id);
    // 전장이 없는 이음(더한 도시끼리, 또는 짝을 못 찾은 쪽)은 그 도시의 기본 전장을 양쪽에 둔다.
    for (std::size_t index = 0; index < cities.size(); ++index) {
        const std::uintptr_t extra = city(FIRST_EXTRA + static_cast<int>(index));
        if (!extra)
            continue;
        for (int slot = 0; slot < NEIGHBOUR_SLOTS; ++slot) {
            const auto other = at<std::uintptr_t>(extra, CITY_NEIGHBOURS + slot * 8);
            if (!other || at<std::uintptr_t>(extra, CITY_FIELDS + slot * 8))
                continue;
            std::uintptr_t field = at<std::uintptr_t>(extra, CITY_DEFAULT_FIELD);
            if (!field)
                field = at<std::uintptr_t>(other, CITY_DEFAULT_FIELD);
            if (!field)
                continue;
            at<std::uintptr_t>(extra, CITY_FIELDS + slot * 8) = field;
            at<std::uint8_t>(extra, CITY_FIELD_FLAGS + slot) = 1;
            if (const int back = slot_of(other, extra); back >= 0 && !at<std::uintptr_t>(other, CITY_FIELDS + back * 8)) {
                at<std::uintptr_t>(other, CITY_FIELDS + back * 8) = field;
                at<std::uint8_t>(other, CITY_FIELD_FLAGS + back) = 1;
            }
        }
    }
    // 저장을 다시 읽을 때 같은 뿌리 주소가 재사용되어도 직전 평정 표시를 남기지 않는다.
    reset_target_marks();
    if (new_game) {
        reset_travel_distance();
        const auto world = at<std::uintptr_t>(game + ROOT_POINTER_RVA);
        reinterpret_cast<FacilityRows*>(world + FACILITY_OFFSET)->fill(0);
        restore_night_month(0);
        restore_spies({});
        reset_force_city_array();
        reset_city_bitmask();
    }
    write(std::string(new_game ? "새 시나리오(16C84F0)" : "시나리오 자료 읽기(16C8BD0)") + " 뒤 더한 도시를 이었습니다:"
        + linked + (failed.empty() ? "" : " / 빈 이웃 칸이 없어 못 이음:" + failed));
}

std::uintptr_t after_new(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
    const std::uintptr_t result = original_new(a, b, c, d);
    restore_cities(true);
    return result;
}

std::uintptr_t after_load(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
    const std::uintptr_t result = original_load(a, b, c, d);
    // 원작은 시나리오를 읽기 전(16CAFF0)에 도시 상태를 비우지만 1~51번뿐이라, 더한 도시에는 지난 판의 주인과 자원이
    // 남아 새 판의 다른 세력 땅이 된다. 진행 중에도 불리는 restore_cities 가 아니라 여기서만 비운다.
    // 시나리오나 저장에 기록이 있으면 이 뒤에 게임이 채우고, 없으면 S8RefreshExtraCities 가 내정 값을 채운다.
    for (std::size_t index = 0; index < cities.size(); ++index)
        if (const std::uintptr_t extra = city(FIRST_EXTRA + static_cast<int>(index)))
            reset_state(extra);
    restore_cities(false);
    return result;
}

// 등록무장 배치 화면(EditPersonSettingGameState)은 들어올 때(1C60BB0) 뿌리+0x10 도시 집합을 후보로 복사한다.
// 이때 집합은 시나리오 자료를 읽기 전이라 1~51번뿐이므로, 복사 앞에 더한 도시를 넣는다.
std::uintptr_t person_setting_enter(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
    for (std::size_t index = 0; index < cities.size(); ++index)
        if (const std::uintptr_t extra = city(FIRST_EXTRA + static_cast<int>(index)))
            register_city(extra);
    return original_person_setting_enter(a, b, c, d);
}

std::wstring widen(const std::string& text) {
    const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(static_cast<std::size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), size);
    return wide;
}

} // namespace

std::vector<CityDefinition> load_city_definitions(const std::filesystem::path& file, const Log& log) {
    std::ifstream stream(file, std::ios::binary);
    std::stringstream buffer;
    buffer << stream.rdbuf();
    const auto root = nlohmann::json::parse(buffer.str(), nullptr, false);
    std::vector<CityDefinition> result;
    if (!root.is_object() || !root.contains("cities") || !root["cities"].is_array()) {
        log("cities.json 을 읽지 못했습니다.");
        return result;
    }
    try {
        RoadRules config;
        std::ifstream settings(file.parent_path() / "road-settings.json", std::ios::binary);
        if (settings) {
            const auto values = nlohmann::json::parse(settings, nullptr, false);
            if (!config.settings.read(values))
                log("road-settings.json 형식 또는 범위 오류. 거리 배율 1.00~4.00(소수 두 자리), 최대 부대 1~10. 기본값을 사용합니다.");
        } else if (root.contains("roads") && root.at("roads").contains("types") &&
                   config.settings.read(root.at("roads").at("types"), true)) {
            log("road-settings.json이 없어 기존 cities.json의 roads.types를 사용합니다.");
        } else {
            log("road-settings.json을 읽지 못해 도로 기본값을 사용합니다.");
        }
        if (!config.read(root, 51 + static_cast<int>(root["cities"].size()))) {
            log("도시 수 또는 도로 설정이 잘못되었습니다.");
            return {};
        }
        roads = std::move(config);
    } catch (const nlohmann::json::exception& error) {
        log(std::string("도로 설정 오류 ") + error.what());
        return {};
    }
    for (const auto& item : root["cities"]) {
        CityDefinition definition;
        if (!item.is_object() || !item.contains("name") || !item["name"].is_string()) {
            log("cities.json 에 이름 없는 도시가 있어 그만두었습니다.");
            return {};
        }
        definition.name = widen(item["name"].get<std::string>());
        if (item.contains("neighbours") && item["neighbours"].is_array())
            for (const auto& id : item["neighbours"])
                if (id.is_number_integer() && id.get<int>() >= 1 && id.get<int>() < FIRST_EXTRA + MAX_EXTRA)
                    definition.neighbours.push_back(id.get<int>());
        definition.kind_from = item.value("kindFrom", 0);
        definition.stats_from = item.value("statsFrom", 0);
        definition.music = item.value("music", -1);
        const auto& signboard = item.contains("signboard") ? item["signboard"] : nlohmann::json();
        if (!signboard.is_array() || signboard.size() != 4) {
            log("cities.json 의 도시에 작은 지도 간판 자리(signboard: x, y, 너비, 높이)가 없어 그만두었습니다.");
            return {};
        }
        for (std::size_t index = 0; index < 4; ++index)
            definition.signboard[index] = signboard[index].is_number_integer() ? signboard[index].get<int>() : 0;
        result.push_back(std::move(definition));
    }
    return result;
}

bool install_city_links(std::uintptr_t module, std::vector<CityDefinition> definitions, const Log& log) {
    game = module;
    cities = std::move(definitions);
    for (std::size_t i = 0; i < cities.size() && i < region_sources.size(); ++i) {
        const auto donor = cities[i].kind_from; // Also supplies this city's province.
        region_sources[i].store(donor > 0 && donor < FIRST_EXTRA ? donor : 0);
    }
    write = log;
    const MH_STATUS initialized = MH_Initialize();
    if (initialized != MH_OK && initialized != MH_ERROR_ALREADY_INITIALIZED)
        return false;
    if (roads.enabled) {
        MidHook auto_limit, dialog_limit;
        if (!prepare_mid_hook(module, 0x1462FE3, {0x48,0x89,0x44,0x24,0x40}, road_auto, auto_limit)
            || !prepare_mid_hook(module, 0x194A658, {0xC7,0x85,0x30,0x02,0,0,0x0A,0,0,0},
                                 road_dialog, dialog_limit, Replay::omit)
            || !write_code(auto_limit.site, auto_limit.patch.data(), auto_limit.patch.size())
            || !write_code(dialog_limit.site, dialog_limit.patch.data(), dialog_limit.patch.size()))
            log("도로별 출진 편성 상한을 모두 적용하지 못했습니다.");
        else log("도로별 출진 편성 상한을 자동 편성과 편성 창에 적용했습니다.");
    }
    auto* new_target = reinterpret_cast<void*>(module + NEW_SCENARIO_RVA);
    auto* load_target = reinterpret_cast<void*>(module + LOAD_SCENARIO_RVA);
    auto* person_setting_target = reinterpret_cast<void*>(module + PERSON_SETTING_ENTER_RVA);
    constexpr std::uint8_t person_setting_head[] = {0x48, 0x8B, 0xC4, 0x56, 0x57, 0x41, 0x56, 0x48, 0x81, 0xEC, 0x80, 0, 0, 0};
    MidHook records_end;
    constexpr std::uint8_t reset_head[] = {0x48, 0x89, 0x7C, 0x24, 8, 0x45, 0x33, 0xC0, 0x48, 0x8D, 0x79, 0x50};
    if (std::memcmp(reinterpret_cast<const void*>(module + RESET_CITY), reset_head, sizeof(reset_head)) != 0
        || !prepare_mid_hook(module, CITY_RECORDS_END, {0xC7, 0x44, 0x24, 0x20, 4, 0, 0, 0},
            clear_missing_cities, records_end)) {
        log("저장에 없는 도시의 초기화 훅을 준비하지 못했습니다.");
        return false;
    }
    if (MH_CreateHook(new_target, reinterpret_cast<void*>(&after_new), reinterpret_cast<void**>(&original_new)) != MH_OK
        || MH_CreateHook(load_target, reinterpret_cast<void*>(&after_load), reinterpret_cast<void**>(&original_load)) != MH_OK
        || std::memcmp(person_setting_target, person_setting_head, sizeof(person_setting_head)) != 0
        || MH_CreateHook(person_setting_target, reinterpret_cast<void*>(&person_setting_enter),
               reinterpret_cast<void**>(&original_person_setting_enter)) != MH_OK
        || MH_EnableHook(MH_ALL_HOOKS) != MH_OK) {
        log("시나리오 훅을 걸지 못했습니다.");
        return false;
    }
    if (!write_code(records_end.site, records_end.patch.data(), records_end.patch.size())) {
        log("저장에 없는 도시의 초기화 훅을 적용하지 못했습니다.");
        return false;
    }
    return true;
}

bool added_native_road(int a, int b) {
    for (auto [x, y] : roads.add)
        if ((x == a && y == b) || (x == b && y == a)) return true;
    return false;
}

extern "C" __declspec(dllexport) int S8RoadCostPercent(unsigned kind) {
    return kind < roads.settings.percent.size() ? roads.settings.percent[kind] : 100;
}

extern "C" __declspec(dllexport) int S8CityRegionSource(int id) {
    return id >= FIRST_EXTRA && id < FIRST_EXTRA + MAX_EXTRA ? region_sources[id - FIRST_EXTRA].load() : 0;
}

// 시나리오 고르기로 시작한 새 판은 16C8BD0 에서 더한 도시를 이은 뒤 판을 열면서 그 등록이 빠진다(12-07).
// 그대로면 이주 지도에서 더한 도시가 회색이 된다. 불러온 판은 판을 연 뒤 이으므로 멀쩡하다.
// 세션이 열릴 때 한 번 더 잇는다(이미 이은 판에서는 같은 결과).
extern "C" __declspec(dllexport) void S8RefreshExtraCities() { restore_cities(false); }

} // namespace s8::pungun::cities
