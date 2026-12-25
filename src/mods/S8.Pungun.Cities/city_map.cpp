// 중간 지도 창의 더한 도시. 시험 스크립트 tools/city52-test/middle-map.js 를 도시 여럿으로 넓혀 옮겼다.
// 게임 판 1.0.1.17109 주소.
#include "city_map.h"
#include "city_hit_map.h"
#include "city_boards.h"
#include "city_links.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <intrin.h>

#include <MinHook.h>

#include <array>
#include <optional>
#include <atomic>
#include <cmath>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

#include "../../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"
#include "mid_hook.h"

namespace s8::pungun::cities {
namespace {

using Rect = std::array<int, 4>; // 왼쪽, 위, 너비, 높이(1920×1080)

constexpr int FIRST_EXTRA = 52;
constexpr int STOCK_SLOT_COUNT = 0x108;   // 중간 지도 창 칸 수
constexpr int SLOTS_PER_CITY = 5;          // 깃발 기준, 영역 묶음, 영역, 커서 묶음, 커서
constexpr int SPRITE_SOURCE = 8;
constexpr std::uintptr_t ROOT_POINTER_RVA = 0x2E98BC8;
constexpr std::uintptr_t CITY_TABLE_OFFSET = 0x3C21770; // 옮긴 도시 표(city_expansion.cpp 의 꼬리)
constexpr std::uint32_t FLAG_ARRAY = 0x500;              // 옮긴 깃발 배열(지도 창 묶음)

// 함수들
constexpr std::uintptr_t UI_ROOT = 0x14ED0;
constexpr std::uintptr_t CREATE_ATLAS = 0x78E8D0, ATLAS_OWNER = 0x2EA6880, STREAM_VTABLE = 0x271FA68;
constexpr std::uintptr_t REGISTER_PICTURE = 0xAADB20;
constexpr std::uintptr_t CREATE_IMAGE = 0x1ED5570, CREATE_PANE = 0x1ED8200, REPARENT = 0xAA9690;
constexpr std::uintptr_t POSITION = 0x1D12640, SET_PROPERTY = 0xAAB2E0, SET_VISIBLE = 0x1D15BC0;
constexpr std::uintptr_t LOCAL_POSITION = 0x1D16250;
constexpr int FLAG_HALF_WIDTH = 14, FLAG_HALF_HEIGHT = 18;
constexpr std::uintptr_t APPEND_CITY = 0x11050;
constexpr std::uintptr_t CITY_POOL = 0x34C8620, POOL_LOCK_FLAG = 0x2E9A6EC, POOL_MUTEX = 0x2E9A720;
constexpr std::uintptr_t LOCK_FN = 0x1FC2610, UNLOCK_FN = 0x1FC2618;
// 훅 자리
constexpr std::uintptr_t BUILD_MAP = 0x1656160, CLEAR_MAP = 0x1656D10, AREA_SLOT = 0x1654320, CURSOR_SLOT = 0x16541F0;
constexpr std::uintptr_t MAP_CTOR = 0x16570E0, WAR_CTOR = 0x1648B50, WAR_PHASE = 0x16479F0;
constexpr std::uintptr_t LIST_SHOW = 0x164F990, LIST_SHOW_CALLER = 0x1BD94F1;
constexpr std::uintptr_t WAR_BIND_RETURN = 0x1648D8E;
constexpr std::uintptr_t TINT = 0x164FCA0, SHOW_AREA = 0x164FC60;
constexpr std::uintptr_t OCCUPY_BEGIN = 0x1DEAC29, OCCUPY_PAINT = 0x1DEAC9B, OCCUPY_POSITION = 0x1646FB9;
// lea reg,[rip+표]: 출진 연출(16479FD, 1647C75)은 깃발 사각형 표, 영역 표(1653C2F, 1655CFA)
constexpr std::uintptr_t AREA_RECTS = 0x2C11870, WAR_RECTS = 0x2C11860;
constexpr std::uint32_t WAR_PREFIX = 0x360;
constexpr std::array<std::uintptr_t, 2> WAR_RECT_LEAS{0x16479FD, 0x1647C75};
constexpr std::array<std::uintptr_t, 3> AREA_RECT_LEAS{0x1653C2F, 0x1655CFA, 0x16563D2};

template<typename T>
T get(std::uintptr_t address) {
    T value{};
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(T));
    return value;
}

template<typename T>
void put(std::uintptr_t address, T value) {
    std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(T));
}

std::uintptr_t vfunc(std::uintptr_t object, int index) {
    return get<std::uintptr_t>(get<std::uintptr_t>(object) + index * 8);
}

struct ExtraCity {
    int id = 0;
    Rect area{};
    Rect flag{};
    bool has_road = false;
    Rect road{};
};

struct FlagLayout {
    std::array<int, 2> marker{}, portrait{}, troops{};
};

struct State {
    std::uintptr_t module = 0;
    std::filesystem::path folder;
    Log log;
    int extra = 0;
    int slot_count = 0;
    double flag_scale = 1.0;
    std::vector<FlagLayout> flag_layout;
    CityHitMap hit_map;
    std::map<std::string, Rect> place;  // place.json
    std::vector<ExtraCity> extras;
    std::vector<int> repainted;         // 그림이 바뀐 기존 도시
    std::map<std::string, std::uintptr_t> atlases;
    std::deque<std::string> labels;
    std::map<std::string, std::array<float, 8>> uvs;
    std::mutex mutex;
    std::map<std::uintptr_t, std::map<int, std::pair<std::uint32_t, int>>> pending; // 창 → 도시 → (색, 보임)
    std::map<std::uintptr_t, int> occupation;
    std::map<int, int> result_source; // 결과 창에서 빌릴 원본 영역 칸
};

State* state = nullptr;

std::uintptr_t fn(std::uintptr_t rva) { return state->module + rva; }

int anchor_slot(int city) { return STOCK_SLOT_COUNT + (city - FIRST_EXTRA) * SLOTS_PER_CITY; }

std::uintptr_t city_object(int id) {
    const auto root = get<std::uintptr_t>(fn(ROOT_POINTER_RVA));
    return root ? get<std::uintptr_t>(root + CITY_TABLE_OFFSET + id * 8) : 0;
}

void report(const std::string& line) {
    if (state && state->log)
        state->log(line);
}

// --- 그림 ---------------------------------------------------------------

std::uintptr_t atlas_of(const std::string& name) {
    if (const auto found = state->atlases.find(name); found != state->atlases.end())
        return found->second;

    std::ifstream file(state->folder / (name + ".g1t"), std::ios::binary);
    if (!file)
        return 0;

    std::vector<char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    auto* data = new std::uint8_t[bytes.size()]; // 게임이 아틀라스로 쓰는 동안 살아 있어야 한다
    std::memcpy(data, bytes.data(), bytes.size());
    auto* stream = new std::uint64_t[4]{fn(STREAM_VTABLE), reinterpret_cast<std::uint64_t>(data), bytes.size(), 0};
    using CreateFn = std::uintptr_t (*)(std::uintptr_t, void*, int, int);

    const std::uintptr_t atlas
        = reinterpret_cast<CreateFn>(fn(CREATE_ATLAS))(get<std::uintptr_t>(fn(ATLAS_OWNER)), stream, 0, 0x7FFFFFFF);
    if (atlas)
        state->atlases[name] = atlas;
    return atlas;
}

const std::array<float, 8>& uv_of(const std::string& key) {
    auto& uv = state->uvs[key];
    if (uv[2] == 0.0f) {
        const Rect& rect = state->place.at(key);
        const float u = rect[2] / std::exp2(std::ceil(std::log2(static_cast<float>(rect[2]))));
        const float v = rect[3] / std::exp2(std::ceil(std::log2(static_cast<float>(rect[3]))));
        uv = {0, 0, u, 0, 0, v, u, v};
    }

    return uv;
}

// 창 칸의 그리기 객체에 그림을 끼우고 0번 층 UV 를 그림 크기로 맞춘다.
bool paint(std::uintptr_t dialog, std::uintptr_t pane, const std::string& name, const std::string& key) {
    if (!pane || !state->place.contains(key))
        return false;

    const std::uintptr_t atlas = atlas_of(name);
    if (!atlas)
        return false;

    const std::uintptr_t context = get<std::uintptr_t>(get<std::uintptr_t>(dialog + 0x98) + 0x10);
    const std::uintptr_t list = context + 0xB8;
    const auto have = reinterpret_cast<std::uint64_t (*)(std::uintptr_t)>(vfunc(list, 3))(list);
    reinterpret_cast<void (*)(std::uintptr_t, std::uint64_t)>(vfunc(list, 12))(list, have + 1);
    state->labels.push_back("s8_cities_" + name + "_");
    using RegisterFn = std::uintptr_t (*)(std::uintptr_t, const char*, std::uintptr_t, int);

    const std::uintptr_t picture
        = reinterpret_cast<RegisterFn>(fn(REGISTER_PICTURE))(context, state->labels.back().c_str(), atlas + 0x28, 1);
    if (!picture)
        return false;

    const std::uintptr_t drawable
        = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, int, int)>(vfunc(pane, 0x88 / 8))(pane, 0, 0);
    if (!drawable)
        return false;

    reinterpret_cast<void (*)(std::uintptr_t, std::uintptr_t)>(vfunc(drawable, 0x20 / 8))(drawable, picture);
    const auto& uv = uv_of(key);
    const auto set_uv =
        reinterpret_cast<void (*)(std::uintptr_t, unsigned, unsigned, const float*)>(vfunc(pane, 0x50 / 8));
    for (unsigned vertex = 0; vertex < 4; ++vertex)
        set_uv(pane, 0, vertex, uv.data() + vertex * 2);

    return true;
}

// --- 창 부품 -------------------------------------------------------------

void reserve(std::uintptr_t dialog, std::uint64_t more) {
    const std::uintptr_t nodes = get<std::uintptr_t>(get<std::uintptr_t>(dialog + 0x98) + 0x10) + 0x18;
    const auto count = reinterpret_cast<std::uint64_t (*)(std::uintptr_t)>(vfunc(nodes, 3))(nodes);
    reinterpret_cast<void (*)(std::uintptr_t, std::uint64_t)>(vfunc(nodes, 12))(nodes, count + more);
}

std::uintptr_t create_pane(std::uintptr_t dialog, const Rect& r) {
    return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, int, int, int, int)>(fn(CREATE_PANE))(
        dialog, r[0], r[1], r[2], r[3]);
}

std::uintptr_t create_image(std::uintptr_t dialog, int x, int y, int w, int h, int sprite) {
    return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, int, int, int, int, int)>(fn(CREATE_IMAGE))(
        dialog, x, y, w, h, sprite);
}

void reparent(std::uintptr_t parent, std::uintptr_t pane, std::uint8_t keep) {
    reinterpret_cast<void (*)(std::uintptr_t, std::uintptr_t, std::uint8_t)>(fn(REPARENT))(parent, pane, keep);
}

void position(std::uintptr_t pane, float x, float y) {
    reinterpret_cast<void (*)(std::uintptr_t, float, float)>(fn(POSITION))(pane, x, y);
}

void set_visible(std::uintptr_t pane, int visible) {
    reinterpret_cast<void (*)(std::uintptr_t, int)>(fn(SET_VISIBLE))(pane, visible);
}

// 창 뿌리에 붙어 만들어진 부품을 지도 층으로 옮긴다. 옛 부모의 배율이 굳지 않게 맞짝(peer)의 기준을 따른다.
void attach_map_pane(std::uintptr_t parent, std::uintptr_t pane, std::uintptr_t peer, float x, float y) {
    reparent(parent, pane, 0);
    // AAA4E5는 부모의 이 비트가 켜져야 부모 알파(+113)를 자식에 곱한다.
    // 동적 그룹의 기본값은 꺼짐이다. 숨김 등 다른 상태는 유지하고 알파 캐시만 무효화한다.
    constexpr std::uint32_t pass_alpha = 1, alpha_cached = 0x100000;
    put<std::uint32_t>(pane + 0x104, (get<std::uint32_t>(pane + 0x104) & ~(pass_alpha | alpha_cached))
        | (get<std::uint32_t>(peer + 0x104) & pass_alpha));
    put<std::uint8_t>(pane + 0x10C, get<std::uint8_t>(peer + 0x10C));
    put<std::uint8_t>(pane + 0x10D, get<std::uint8_t>(peer + 0x10D));
    const auto set_property = reinterpret_cast<void (*)(std::uintptr_t, int, double)>(fn(SET_PROPERTY));
    set_property(pane, 6, get<float>(peer + 0xF4));
    set_property(pane, 7, get<float>(peer + 0xF8));
    position(pane, x, y);
}

std::pair<std::uintptr_t, std::uintptr_t> make_layer(std::uintptr_t dialog, std::uintptr_t peer_group,
    std::uintptr_t peer_image, int sprite, const Rect& rect, const std::string& name, const std::string& key) {
    reserve(dialog, 4);
    const std::uintptr_t group = create_pane(dialog, rect);
    if (!group)
        return {};

    attach_map_pane(get<std::uintptr_t>(peer_group + 0xD0), group, peer_group, static_cast<float>(rect[0]),
        static_cast<float>(rect[1]));
    const std::uintptr_t image = create_image(dialog, 0, 0, rect[2], rect[3], sprite);
    if (!image)
        return {};

    attach_map_pane(group, image, peer_image, 0, 0);
    set_visible(image, 0);
    paint(dialog, image, name, key);

    return {group, image};
}

void* allocate(std::uintptr_t heap, std::uint32_t tag_kind, std::size_t size) {
    struct Tag {
        std::uint32_t kind, padding;
        std::uint64_t zero;
    } tag{tag_kind, 0, 0};

    void* p = reinterpret_cast<void* (*)(std::uintptr_t, std::size_t, Tag*)>(vfunc(heap, 5))(heap, size, &tag);
    if (p)
        std::memset(p, 0, size);
    return p;
}

std::uintptr_t ui_root() { return reinterpret_cast<std::uintptr_t (*)()>(fn(UI_ROOT))(); }

void layout_free(void* p) {
    const std::uintptr_t heap = get<std::uintptr_t>(ui_root() + 0x28);
    reinterpret_cast<void (*)(std::uintptr_t, void*)>(vfunc(heap, 0x58 / 8))(heap, p);
}

// --- 훅 ----------------------------------------------------------------

using Fn2 = std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t,
    std::uintptr_t);
Fn2 original_build = nullptr, original_clear = nullptr, original_area_slot = nullptr, original_cursor_slot = nullptr;
Fn2 original_map_ctor = nullptr, original_war_ctor = nullptr, original_war_phase = nullptr,
    original_list_show = nullptr;
Fn2 original_tint = nullptr, original_show_area = nullptr;

#define FORWARD(original) original(a, b, c, d, e, f)
#define ARGS std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d, std::uintptr_t e, std::uintptr_t f

std::uintptr_t area_slot(ARGS) {
    const int id = static_cast<int>(b & 0xFF);
    if (id >= FIRST_EXTRA && id < FIRST_EXTRA + state->extra)
        return anchor_slot(id) + 2;
    return FORWARD(original_area_slot);
}

// 0x1654320·0x16541F0 은 rdx 만 쓰고 r10 은 건드리지 않는다. 시나리오 고르기 지도(0x1C22233)는 이를 믿고
// 지도 객체를 r10 에 둔 채 부르므로, C++ 훅이 r10 을 덮으면 그 뒤 0x1D174B0 에서 튕긴다(12-07).
// 디딤판이 rcx·rdx·r8~r11 을 지키고 훅을 부른다.
void* register_safe(void* hook) {
    std::uint8_t* code = allocate_near(state->module, 0x40);
    if (!code)
        return nullptr;

    const std::uint8_t head[] = {
        0x51, 0x52, 0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, // push rcx rdx r8 r9 r10 r11
        0x48, 0x83, 0xEC, 0x28,                                     // sub rsp, 0x28
        0x48, 0xB8
    };                                                // mov rax, imm64

    const std::uint8_t tail[] = {
        0xFF, 0xD0,                                                 // call rax
        0x48, 0x83, 0xC4, 0x28,                                     // add rsp, 0x28
        0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5A, 0x59, // pop r11 r10 r9 r8 rdx rcx
        0xC3
    };

    std::memcpy(code, head, sizeof(head));
    const auto target = reinterpret_cast<std::uint64_t>(hook);
    std::memcpy(code + sizeof(head), &target, sizeof(target));
    std::memcpy(code + sizeof(head) + sizeof(target), tail, sizeof(tail));

    return code;
}

std::uintptr_t cursor_slot(ARGS) {
    const int id = static_cast<int>(b & 0xFF);
    if (id >= FIRST_EXTRA && id < FIRST_EXTRA + state->extra)
        return anchor_slot(id) + 4;
    return FORWARD(original_cursor_slot);
}

// 중간 지도 창 생성자: 옮긴 깃발 배열(+0x500)을 비운다.
std::uintptr_t map_ctor(ARGS) {
    const std::uintptr_t result = FORWARD(original_map_ctor);
    std::memset(reinterpret_cast<void*>(a + FLAG_ARRAY), 0, 8 * (FIRST_EXTRA + state->extra));
    return result;
}

// 바깥 창이 소유하는 깃발을 안쪽 창이 빌린다. 두 배열의 시작과 크기가 다르다.
std::uintptr_t war_ctor(ARGS) {
    std::memset(reinterpret_cast<void*>(a + 0x378), 0, 8 * (FIRST_EXTRA + state->extra));
    return FORWARD(original_war_ctor);
}

void reserve_war_flags(Registers& r) {
    // R14는 이 창의 도시 번호다. 중첩 생성에도 다른 창의 횟수가 섞이지 않는다.
    if (r.r14 == FIRST_EXTRA)
        reserve(r.rdi, 64ull * state->extra);
}

void extend_war_binding(Registers& r) {
    // 16550B0의 RAX는 진입 시 RSP. 크기가 확인된 바깥 창의 배열에만 적용한다.
    if (get<std::uintptr_t>(r.rax) == fn(WAR_BIND_RETURN) && r.r15 == FIRST_EXTRA
        && get<int>(r.rsi + 0x150) == state->slot_count)
        r.r15 += state->extra;
}

// The game takes the anchor's top left when it binds or refreshes a window.
// Correct that source once per binding, not the pane position it will replace.
void align_flag_anchor(std::uintptr_t array, int slot, int id) noexcept {
    if (!array || id <= 0 || id >= static_cast<int>(state->flag_layout.size())) return;

    const auto& center = state->flag_layout[id].marker;
    if (!center[0] || !center[1]) return;

    const auto anchor = get<std::uintptr_t>(array + slot * sizeof(std::uintptr_t));
    if (!anchor) return;

    position(anchor, static_cast<float>(std::round(center[0] - FLAG_HALF_WIDTH * state->flag_scale)),
        static_cast<float>(std::round(center[1] - FLAG_HALF_HEIGHT * state->flag_scale)));
}

// 원본은 [RAX + (212 + 도시 번호)*8]을 읽는다. 도시 번호는 입력 처리에도 쓰이므로 유지한다.
void select_anchor(Registers& r, int id) noexcept {
    const bool extra = id >= FIRST_EXTRA && id < FIRST_EXTRA + state->extra;
    const int slot = extra ? anchor_slot(id) : 212 + id;
    align_flag_anchor(r.rax, slot, id);
    if (extra)
        r.rax += (slot - (212 + id)) * sizeof(std::uintptr_t);
}

// 1538690에서 만든 깃발 창과 두 부속 창. 같은 트리의 자식은 이미 배율을 상속한다.
void scale_flag(std::uintptr_t flag, int id) noexcept {
    if (!flag || state->flag_scale == 1.0 || get<int>(flag + 0x150) != 44)
        return;

    const auto root = [](std::uintptr_t window) -> std::uintptr_t {
        if (!window || get<int>(window + 0x150) <= 0)
            return 0;
        const auto slots = get<std::uintptr_t>(window + 0x148);
        return slots ? get<std::uintptr_t>(slots) : 0;
    };

    const auto main = root(flag);
    if (!main)
        return;

    const float scale = static_cast<float>(state->flag_scale);
    const bool binding = get<float>(main + 0xF4) != scale || get<float>(main + 0xF8) != scale;
    const auto set = reinterpret_cast<void (*)(std::uintptr_t, int, double)>(fn(SET_PROPERTY));

    const auto resize = [&](std::uintptr_t pane) {
        if (get<float>(pane + 0xF4) != scale) set(pane, 6, state->flag_scale);
        if (get<float>(pane + 0xF8) != scale) set(pane, 7, state->flag_scale);
    };

    resize(main);
    if (id <= 0 || id >= static_cast<int>(state->flag_layout.size())) return;

    const auto& layout = state->flag_layout[id];
    const auto adjust = [&](std::uintptr_t window, const std::array<int, 2>& delta) {
        const auto pane = root(window);
        if (!window || pane == main) return;

        if (pane) {
            auto parent = get<std::uintptr_t>(pane + 0xD0);
            while (parent && parent != main)
                parent = get<std::uintptr_t>(parent + 0xD0);
            if (!parent) resize(pane);
        }

        if (!binding || (!delta[0] && !delta[1])) return;

        // 1EE0A40 recomposes the pane from window coordinates (+20/+24)
        // whenever the ancestor moves. These offsets are in unscaled pixels.
        const auto move = reinterpret_cast<void (*)(std::uintptr_t, float, float)>(vfunc(window, 0x88 / 8));
        move(window, get<float>(window + 0x20) + delta[0], get<float>(window + 0x24) + delta[1]);
    };

    adjust(get<std::uintptr_t>(flag + 0x1D0), layout.portrait);
    adjust(get<std::uintptr_t>(flag + 0x1D8), layout.troops);
}

void select_war_anchor(Registers& r) noexcept {
    scale_flag(r.r9, static_cast<int>(r.rdi));
    select_anchor(r, static_cast<int>(r.rdi));
}

void select_refresh_anchor(Registers& r) noexcept { select_anchor(r, static_cast<int>(r.rsi)); }

// 재배치 두 경로는 빈 깃발을 건너뛴다. 칸 확장이 끝난 창에서만 반복 범위를 늘린다.
void extend_flag_refresh(Registers& r) noexcept {
    if (r.rbp == FIRST_EXTRA && get<int>(r.rdi + 0x150) == state->slot_count)
        r.rbp += state->extra;
}

// 입력 그룹 등록과 전체 도시 목록 작성은 빈 항목을 건너뛰지 않는다.
bool flags_ready(std::uintptr_t dialog) noexcept {
    if (get<int>(dialog + 0x150) != state->slot_count)
        return false;
    for (const auto& extra : state->extras)
        if (!get<std::uintptr_t>(dialog + FLAG_ARRAY + extra.id * 8) || !city_object(extra.id))
            return false;
    return true;
}

void extend_flag_group(Registers& r) noexcept {
    if (r.rdi == FIRST_EXTRA && flags_ready(r.r15))
        r.rdi += state->extra;
}

void extend_all_cities(Registers& r) noexcept {
    if (r.r14 == FIRST_EXTRA && flags_ready(r.r13))
        r.r14 += state->extra;
}

void select_map_anchor(Registers& r) {
    const int id = static_cast<int>(r.r13);
    scale_flag(get<std::uintptr_t>(r.r14), id);
    if (id >= FIRST_EXTRA && id < FIRST_EXTRA + state->extra)
        r.rdx = anchor_slot(id);
    align_flag_anchor(get<std::uintptr_t>(r.r15 + 0x148), static_cast<int>(r.rdx), id);
}

// 게임이 창 원점을 뺀 뒤 읽는 [게임 루트 + x*1080 + y + 0x5AD088].
// 읽을 주소만 바꿔 도시 번호 검사와 선택 가능 여부 판단은 원본에 맡긴다.
void redirect_hit(Registers& r, std::uint64_t column, std::uint64_t y) noexcept {
    static constexpr std::uint8_t outside = 0;
    const auto& ids = state->hit_map.ids;
    const auto* pixel = &outside;
    if (column < ids.size() && y < CityHitMap::height) {
        pixel = &ids[column + y];
        if (!*pixel)
            return;
    }

    r.rax = reinterpret_cast<std::uintptr_t>(pixel) - y - 0x5AD088;
}

void map_hit(Registers& r) noexcept {
    if (get<int>(r.r13 + 0x150) == state->slot_count)
        redirect_hit(r, r.rcx, r.rdx);
}

void city_hit(Registers& r) noexcept { redirect_hit(r, r.rdx, r.r8); }

// 출진 연출: 다음 시각이 1을 넘으면 바로 다음 단계로 가므로, 더한 도시가 낀 행군은 시각 1에서 한 번 더 그린다.
// 원래 도시끼리 새로 이은 길(addNative)도 원본 행군 경로가 없으므로 같이 다룬다.
std::uintptr_t war_phase(ARGS) {
    const std::uintptr_t war = a;
    const std::uintptr_t route = get<std::uintptr_t>(war + 0x368);
    bool linked = false;
    std::uint32_t phase = 0;

    if (route && get<float>(war + 0x370) < 1.0f) {
        int ends[2]{};
        for (int k = 0; const int offset : {8, 0x20}) {
            const auto city = get<std::uintptr_t>(route + offset);
            ends[k++] = city ? get<std::uint8_t>(city + 8) : 0;
            linked = linked || (city && get<std::uint8_t>(city + 8) >= FIRST_EXTRA);
        }

        linked = linked || added_native_road(ends[0], ends[1]);
        phase = get<std::uint32_t>(war + 0x364);
    }

    const std::uintptr_t result = FORWARD(original_war_phase);
    if (linked && get<float>(war + 0x370) > 1.0f && get<std::uint32_t>(war + 0x364) == 4 && phase != 4) {
        put<float>(war + 0x370, 1.0f);
        put<std::uint32_t>(war + 0x364, phase);
    }

    return result;
}

// 전쟁 개관의 표시 목록은 시나리오의 원래 도시 등록부로 만든다. 51곳이 다 든 목록이면 더한 도시를 덧붙인다.
std::uintptr_t list_show(ARGS) {
    if (reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == fn(LIST_SHOW_CALLER)) {
        const std::uintptr_t handle = b ? get<std::uintptr_t>(b + 8) : 0;
        const std::uintptr_t pool_base = fn(CITY_POOL);
        const std::uintptr_t pool = get<std::uintptr_t>(pool_base + 0x10);
        const std::uint32_t id = handle ? get<std::uint32_t>(handle) : 0xFFFFFFFF;

        if (handle && pool && id < get<std::uint32_t>(pool_base + 0x40)) {
            std::set<int> seen;
            bool clean = true;

            for (std::uintptr_t node = get<std::uintptr_t>(pool + id * 8); node && seen.size() < 80;
                 node = get<std::uintptr_t>(node + 8)) {
                const auto city = get<std::uintptr_t>(node);
                if (!city || !seen.insert(get<std::uint8_t>(city + 8)).second) {
                    clean = false;
                    break;
                }
            }

            bool stock = clean && seen.size() == 51;
            for (int n = 1; stock && n <= 51; ++n)
                stock = seen.contains(n);
            if (stock) {
                const bool lock = get<std::uint32_t>(fn(POOL_LOCK_FLAG)) != 0;
                const auto mutex = fn(POOL_MUTEX);
                if (lock)
                    reinterpret_cast<void (*)(std::uintptr_t)>(get<std::uintptr_t>(fn(LOCK_FN)))(mutex);

                for (const ExtraCity& extra : state->extras) {
                    const std::uintptr_t city = city_object(extra.id);
                    if (!city || !get<std::uintptr_t>(a + FLAG_ARRAY + extra.id * 8))
                        continue;

                    const auto entry = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, unsigned, std::uint8_t)>(
                        fn(APPEND_CITY))(pool_base, id, 1);
                    if (entry)
                        put<std::uintptr_t>(entry, city);
                }

                if (lock)
                    reinterpret_cast<void (*)(std::uintptr_t)>(get<std::uintptr_t>(fn(UNLOCK_FN)))(mutex);
                for (const ExtraCity& extra : state->extras) {
                    const auto flag = get<std::uintptr_t>(a + FLAG_ARRAY + extra.id * 8);
                    if (flag)
                        put<std::uint32_t>(flag + 0x40, get<std::uint32_t>(flag + 0x40) | 8);
                }
            }
        }
    }

    return FORWARD(original_list_show);
}

// 원래 색칠은 영역도 켠다. 창을 짓는 동안 더한 도시의 색·보임을 기억했다가 지은 뒤 다시 건다.
void remember_area(std::uintptr_t dialog, std::uintptr_t id_arg, std::uintptr_t value, bool tint) {
    const int id = static_cast<int>(id_arg & 0xFF);
    if (id < FIRST_EXTRA || id >= FIRST_EXTRA + state->extra)
        return;

    std::lock_guard guard(state->mutex);
    const auto found = state->pending.find(dialog);
    if (found == state->pending.end())
        return;

    auto& [color, visible] = found->second[id];
    if (tint)
        color = static_cast<std::uint32_t>(value);
    visible = tint || (value & 0xFF) != 0 ? 1 : 0;
}

std::uintptr_t tint(ARGS) {
    remember_area(a, b, c, true);
    return FORWARD(original_tint);
}

std::uintptr_t show_area(ARGS) {
    remember_area(a, b, c, false);
    return FORWARD(original_show_area);
}

std::uintptr_t slot_at(std::uintptr_t array, int index) { return get<std::uintptr_t>(array + index * 8); }

#include "city_boards.inl"

bool build_extra_cities(std::uintptr_t dialog) {
    const std::uintptr_t collection = dialog + 0x140;
    const auto records = get<std::uintptr_t>(collection);
    const auto array = get<std::uintptr_t>(collection + 8);
    const int count = get<std::int32_t>(collection + 0x10);
    if (count != STOCK_SLOT_COUNT || !records || !array)
        return false;

    for (const int i : {19, 20, 30, 122, 123, 133, 210, 211, 212})
        if (!slot_at(array, i)) {
            report("중간 지도 칸 " + std::to_string(i) + "이 없어 더한 도시를 그리지 않았습니다.");
            return false;
        }

    std::vector<std::uintptr_t> panes(state->slot_count, 0);
    for (const ExtraCity& extra : state->extras) {
        const std::string key = std::to_string(extra.id);
        const auto [area_group, area] = make_layer(dialog, slot_at(array, 19), slot_at(array, 20),
            0xD97 + SPRITE_SOURCE, extra.area, "area" + key, key);
        const auto [cursor_group, cursor] = make_layer(dialog, slot_at(array, 122), slot_at(array, 123),
            0xDCC + SPRITE_SOURCE, extra.area, "cursor" + key, key);
        reserve(dialog, 4);

        const std::uintptr_t anchor = create_pane(dialog, extra.flag);
        if (!anchor || !area || !cursor) {
            report(key + "번 도시 지도 칸을 만들지 못했습니다.");
            return false;
        }

        reparent(slot_at(array, 212), anchor, 1);
        position(anchor, static_cast<float>(extra.flag[0]), static_cast<float>(extra.flag[1]));
        const int base = anchor_slot(extra.id) - STOCK_SLOT_COUNT;
        panes[base] = anchor;
        panes[base + 1] = area_group;
        panes[base + 2] = area;
        panes[base + 3] = cursor_group;
        panes[base + 4] = cursor;
    }

    // 그림이 바뀐 기존 도시: 영역 칸 2*번호+4, 커서 칸 2*번호+107(1654320·16541F0 의 표).
    for (const int id : state->repainted) {
        const std::string key = std::to_string(id);
        paint(dialog, slot_at(array, 2 * id + 4), "area" + key, key);
        paint(dialog, slot_at(array, 2 * id + 107), "cursor" + key, key);
    }

    paint(dialog, slot_at(array, 210), "edge", "edge");

    // 새 길은 구역 층 끝에 둔다(원래 깃발과 깃발 부품이 위에 그려지게).
    for (const ExtraCity& extra : state->extras) {
        if (!extra.has_road)
            continue;

        reserve(dialog, 4);
        const std::string key = "road" + std::to_string(extra.id);
        const std::uintptr_t road
            = create_image(dialog, extra.road[0], extra.road[1], extra.road[2], extra.road[3], 0xD97 + SPRITE_SOURCE);
        if (!road)
            continue;

        // 구역 층(19번 칸의 부모)에 붙인다. 깃발 층(212)은 시나리오 고르기의 작은 지도에서 축척이 걸리지 않아
        // 길이 지도 밖으로 크게 그려졌다(12-07). 구역 층 끝에 붙으므로 구역 위·깃발 아래에 그려진다.
        attach_map_pane(get<std::uintptr_t>(slot_at(array, 19) + 0xD0), road, slot_at(array, 19),
            static_cast<float>(extra.road[0]), static_cast<float>(extra.road[1]));
        paint(dialog, road, key, key);
    }

    // 칸 모음을 새 크기로 바꾼다(칸 기록 0x60 바이트, 칸 포인터 8바이트).
    const std::uintptr_t heap = get<std::uintptr_t>(ui_root() + 0x28);
    auto* new_records = static_cast<std::uint8_t*>(allocate(heap, 0x37, state->slot_count * 0x60));
    auto* new_array = static_cast<std::uint8_t*>(allocate(heap, 0x37, state->slot_count * 8));
    if (!new_records || !new_array) {
        if (new_array)
            layout_free(new_array);
        if (new_records)
            layout_free(new_records);
        report("지도 칸 모음 자리를 받지 못했습니다.");

        return false;
    }

    std::memcpy(new_records, reinterpret_cast<const void*>(records), count * 0x60);
    std::memcpy(new_array, reinterpret_cast<const void*>(array), count * 8);

    for (int index = STOCK_SLOT_COUNT; index < state->slot_count; ++index) {
        put<std::uint32_t>(reinterpret_cast<std::uintptr_t>(new_records) + index * 0x60, 2);
        put<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(new_array) + index * 8, panes[index - STOCK_SLOT_COUNT]);
    }

    put<std::uintptr_t>(collection, reinterpret_cast<std::uintptr_t>(new_records));
    put<std::uintptr_t>(collection + 8, reinterpret_cast<std::uintptr_t>(new_array));
    put<std::int32_t>(collection + 0x10, state->slot_count);
    layout_free(reinterpret_cast<void*>(records));
    layout_free(reinterpret_cast<void*>(array));

    std::map<int, std::pair<std::uint32_t, int>> replay;
    {
        std::lock_guard guard(state->mutex);
        replay = std::move(state->pending[dialog]);
        state->pending.erase(dialog);
    }

    for (const auto& [id, value] : replay) {
        const std::uintptr_t area = panes[anchor_slot(id) + 2 - STOCK_SLOT_COUNT];
        if (!area)
            continue;

        const auto& [color, visible] = value;
        if (color) {
            const auto vertex_color = reinterpret_cast<void (*)(std::uintptr_t, int, unsigned)>(vfunc(area, 0x20 / 8));
            for (int vertex = 0; vertex < 4; ++vertex)
                vertex_color(area, vertex, color);
        }

        set_visible(area, visible);
    }

    static bool reported = false;
    if (!reported) {
        reported = true;
        report("중간 지도 창에 더한 도시 칸 " + std::to_string(state->slot_count - STOCK_SLOT_COUNT)
            + "개를 만들었습니다.");
    }

    return true;
}

// 자체 깃발 창은 원본 51번 등록 직후, 첫 갱신 전에 칸을 늘린다.
// 원본 루프가 생성·도시 연결·입력 번호(id-1)·이벤트 등록까지 한 번씩 수행한다.
void extend_map_flags(Registers& r) noexcept {
    if (r.rdi != FIRST_EXTRA - 1 || r.r12 != FIRST_EXTRA)
        return;
    try {
        if (build_extra_cities(r.r15)) {
            reserve(r.r15, 64ull * state->extra);
            r.r12 += state->extra;
        }
    } catch (...) {
        // 원본 반복 범위를 유지한다. build_map에서 미완료 상태를 정리한다.
    }
}

// 작은 지도(시나리오 고르기·신세력 설정·설정확인)에서는 더한 도시 간판 단추가 제자리에 놓이지 않는다(원인 미확인, 12-15).
// 원래 도시 단추는 작은 지도 간판표(134D369 가 가리키는 표)에 일정 비율로 놓이므로, 같은 지도의 1·51번 단추로 비율을 잡아
// 더한 도시 간판 자리를 단추 좌표로 바꾼다. 0x88 은 창 좌표(+0x20/+0x24)로 옮긴다(scale_flag 와 같다).
std::optional<std::array<float, 2>> signboard_point(std::uintptr_t map, int id) {
    constexpr std::uintptr_t SIGNBOARD_LEA = 0x134D369;
    constexpr int NEAR_CITY = 1, FAR_CITY = 51;
    const std::uintptr_t lea = fn(SIGNBOARD_LEA);
    const std::uintptr_t signs = lea + 7 + get<std::int32_t>(lea + 3);
    const std::uintptr_t near_button = get<std::uintptr_t>(map + FLAG_ARRAY + NEAR_CITY * 8);
    const std::uintptr_t far_button = get<std::uintptr_t>(map + FLAG_ARRAY + FAR_CITY * 8);
    if (!near_button || !far_button)
        return std::nullopt;

    const auto sign = [&](int city_id, int axis) {
        return static_cast<float>(get<std::int32_t>(signs + city_id * 16 + axis * 4));
    };

    std::array<float, 2> point{};
    for (int axis = 0; axis < 2; ++axis) {
        const float span = sign(FAR_CITY, axis) - sign(NEAR_CITY, axis);
        const float near_at = get<float>(near_button + 0x20 + axis * 4),
            far_at = get<float>(far_button + 0x20 + axis * 4);
        const float scale = span != 0 ? (far_at - near_at) / span : 1.0f;
        point[axis] = near_at + (sign(id, axis) - sign(NEAR_CITY, axis)) * scale;
    }

    return point;
}

void move_window(std::uintptr_t window, float x, float y) {
    reinterpret_cast<void (*)(std::uintptr_t, float, float)>(vfunc(window, 0x88 / 8))(window, x, y);
}

// 작은 지도 맞추기(164E760(지도), fit_small_map 훅) 뒤 더한 도시 단추를 간판 자리로 옮긴다. 이미 그 자리 가까이 있으면 두고 넘어간다.
void place_small_map_signboards(std::uintptr_t a) {
    // +0x4A8 은 원본 지도 너비(1920), +0x4B0 은 이 지도의 너비다. 큰 지도(같은 너비)는 건드리지 않는다.
    if (!a || get<std::int32_t>(a + 0x4B0) >= get<std::int32_t>(a + 0x4A8))
        return;
    constexpr float TOLERANCE = 12.0f;

    for (const ExtraCity& extra : state->extras) {
        const std::uintptr_t button = a ? get<std::uintptr_t>(a + FLAG_ARRAY + extra.id * 8) : 0;
        const auto point = button ? signboard_point(a, extra.id) : std::nullopt;
        if (!point)
            continue;

        if (std::abs(get<float>(button + 0x20) - (*point)[0]) + std::abs(
            get<float>(button + 0x24) - (*point)[1]) > TOLERANCE)
            move_window(button, (*point)[0], (*point)[1]);
    }
}

// 작은 지도 화면은 지도를 만든(1656160) 뒤 164E760 으로 틀에 맞춘다(+0x4B0 크기를 여기서 쓴다). 그 뒤에 옮긴다.
Fn2 original_fit_small_map = nullptr;

std::uintptr_t fit_small_map(ARGS) {
    const std::uintptr_t result = FORWARD(original_fit_small_map);
    place_small_map_signboards(a);
    return result;
}

std::uintptr_t build_map(ARGS) {
    {
        std::lock_guard guard(state->mutex);
        state->pending[a].clear();
    }

    const std::uintptr_t result = FORWARD(original_build);
    bool built = false;

    try {
        const bool with_flags = get<std::uint8_t>(a + 0x21B) != 0;
        built = with_flags ? get<int>(a + 0x150) == state->slot_count : build_extra_cities(a);
        if (built && with_flags) {
            // Sample after native attachment so the log includes the final window coordinates.
            for (int id : {5, 54}) {
                if (id >= FIRST_EXTRA + state->extra) continue;

                const auto flag = get<std::uintptr_t>(a + FLAG_ARRAY + id * 8);
                if (!flag || get<int>(flag + 0x150) != 44) continue;

                const auto slots = get<std::uintptr_t>(flag + 0x148);
                const auto pane = slots ? get<std::uintptr_t>(slots) : 0;
                if (!pane) continue;

                std::ostringstream line;
                line << "Map flag " << id << " scale=" << get<float>(pane + 0xF4);
                for (const auto window : {flag, get<std::uintptr_t>(flag + 0x1D0), get<std::uintptr_t>(flag + 0x1D8)})
                    if (window) line << " (" << get<float>(window + 0x20) << "," << get<float>(window + 0x24) << ")";
                report(line.str());
            }
        }
    } catch (...) {
        built = false;
    }

    if (!built) {
        std::lock_guard guard(state->mutex);
        state->pending.erase(a);
    }

    return result;
}

std::uintptr_t clear_map(ARGS) {
    for (const ExtraCity& extra : state->extras)
        put<std::uintptr_t>(a + FLAG_ARRAY + extra.id * 8, 0);
    return FORWARD(original_clear);
}

// 점령 효과: 그림이 바뀐 도시의 효과 칸 2~5 를 새 그림(5번은 윤곽)으로 칠한다.
bool repainted_city(int id) {
    if (id >= FIRST_EXTRA)
        return id < FIRST_EXTRA + state->extra;
    for (const int repainted : state->repainted)
        if (repainted == id)
            return true;
    return false;
}

void occupation_begin(Registers& r) {
    const int id = static_cast<int>(r.r14 & 0xFF);
    const bool middle = get<std::uint8_t>(r.rbx + 0x1D9) != 0;
    if (middle ? repainted_city(id) : state->result_source.contains(id)) {
        std::lock_guard guard(state->mutex);
        state->occupation[r.rbx] = id;
    }

    // 두 원본 그림 표에는 51개만 있다. r14는 윤곽 조회 직후 게임이 복원한다.
    if (id >= FIRST_EXTRA) {
        const int source = state->result_source.contains(id) ? state->result_source.at(id) : SPRITE_SOURCE;
        r.r8 = r.r8 - id + source;
        r.r14 = source;
    }
}

void occupation_paint(Registers& r) {
    int id = 0;
    {
        std::lock_guard guard(state->mutex);
        const auto found = state->occupation.find(r.rbx);
        if (found == state->occupation.end())
            return;

        id = found->second;
        state->occupation.erase(found);
    }

    const std::uintptr_t effect = r.rbx;
    const auto panes = get<std::uintptr_t>(effect + 0x148);
    const std::string prefix = get<std::uint8_t>(effect + 0x1D9) ? "" : "result-";
    const std::string key = std::to_string(id);
    for (int i = 2; i <= 5 && i < get<int>(effect + 0x150); ++i)
        paint(effect, slot_at(panes, i), prefix + (i == 5 ? "outline" : "area") + key, prefix + key);
}

// 점령 연출은 세계 좌표 벡터를 받는다. 같은 지도에서 원래 도시 둘(8·13번 영역)로 맞춰 더한 도시의 자리를 셈한다.
std::array<float, 2> pivot(const Rect& rect, std::uint8_t anchor) {
    return {rect[0] + rect[2] * (anchor >> 4) / 2.0f, rect[1] + rect[3] * (anchor & 15) / 2.0f};
}

// 200번 지도는 시나리오 도입부와 공유한다. 전투 결과 창에서만 그림을 바꾼다.
const char* picture_name(std::uintptr_t pane) {
    if (!pane)
        return "";

    const auto drawable = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, int, int)>(
        vfunc(pane, 0x88 / 8))(pane, 0, 0);
    if (!drawable || vfunc(drawable, 4) != fn(0xAAC9F0))
        return "";

    const auto picture = get<std::uintptr_t>(drawable + 0x78);
    return picture ? reinterpret_cast<const char*>(picture + 0x30) : "";
}

void result_lines(Registers& r) {
    const auto map = get<std::uintptr_t>(r.rdi + 0x40);
    if (!map || state->result_source.empty())
        return;

    const auto panes = get<std::uintptr_t>(map + 0x148);
    for (int i = 0; i < get<int>(map + 0x150); ++i) {
        const auto pane = slot_at(panes, i);
        if (std::strcmp(picture_name(pane), "200_ani_map_lineart") == 0 &&
            paint(map, pane, "result-lines", "result-lines"))
            return;
    }

    report("전투 결과 지도에서 경계 그림을 찾지 못했습니다.");
}

// 게임이 106-id 칸을 읽기 전에 영역을 준비한다. 이후 게임 자체가 이 칸의
// 세계 좌표와 크기를 효과에 복사하고 마지막 프레임에서 이 칸에 세력색을 준다.
void result_target(Registers& r) {
    const int id = static_cast<int>(r.rax);
    const auto found = state->result_source.find(id);
    if (found == state->result_source.end()) {
        if (id >= FIRST_EXTRA) {
            r.rax = SPRITE_SOURCE;
            const auto map = get<std::uintptr_t>(r.rdi + 0x40);
            const auto pane = slot_at(get<std::uintptr_t>(map + 0x148), 106 - SPRITE_SOURCE);

            // 구형 자료로 실행해도 원본 도시가 점령된 것처럼 보이지 않게 한다.
            put<std::uint32_t>(pane + 0xF0, 0);
        }

        return;
    }

    const int source = found->second;
    r.rax = source; // r14의 실제 도시 객체는 그대로 둔다.
    const auto map = get<std::uintptr_t>(r.rdi + 0x40);
    const auto pane = slot_at(get<std::uintptr_t>(map + 0x148), 106 - source);
    const std::string name = picture_name(pane);
    int previous = source;

    for (const auto& [city, stock] : state->result_source)
        if (stock == source && name == "s8_cities_result-area" + std::to_string(city) + "_") {
            if (city == id)
                return;
            previous = city;
            break;
        }

    const auto key = "result-" + std::to_string(id);
    if (!paint(map, pane, "result-area" + std::to_string(id), key)) {
        put<std::uint32_t>(pane + 0xF0, 0);
        report("전투 결과 영역 그림을 읽지 못했습니다 " + key);
        return;
    }

    const auto& from = state->place.at("result-" + std::to_string(previous));
    const auto& to = state->place.at(key);
    if (from != to) {
        // LOCAL_POSITION과 POSITION은 모두 피벗을 보정한 왼쪽 위 좌표를 쓴다.
        const auto pos = reinterpret_cast<std::uint64_t (*)(std::uintptr_t)>(fn(LOCAL_POSITION))(pane);
        const float sx = static_cast<float>(get<short>(pane + 0xF0)) / from[2];
        const float sy = static_cast<float>(get<short>(pane + 0xF2)) / from[3];
        put<short>(pane + 0xF0, static_cast<short>(std::lround(to[2] * sx)));
        put<short>(pane + 0xF2, static_cast<short>(std::lround(to[3] * sy)));
        position(pane, static_cast<std::int32_t>(pos) + (to[0]-from[0])*sx*get<float>(pane + 0xF4),
            static_cast<std::int32_t>(pos >> 32) + (to[1]-from[1])*sy*get<float>(pane + 0xF8));
    }

    report("전투 결과 지도 영역 " + std::to_string(id));
}

std::array<float, 3> project(const float* m, const std::array<float, 2>& from, const std::array<float, 2>& to) {
    const float dx = to[0] - from[0], dy = from[1] - to[1];
    return {m[12] + dx * m[0] + dy * m[4], m[13] + dx * m[1] + dy * m[5], m[14] + dx * m[2] + dy * m[6]};
}

const float* world_matrix(std::uintptr_t pane) {
    reinterpret_cast<void (*)(std::uintptr_t, int, int)>(vfunc(pane, 0x198 / 8))(pane, 0, 0);
    return reinterpret_cast<const float*>(get<std::uintptr_t>(pane + 0xE0));
}

void occupation_position(Registers& r) {
    const std::uintptr_t war = r.rbx, effect = r.rcx;
    const auto map = get<std::uintptr_t>(war + 0x1A8);
    if (!map || get<std::int32_t>(map + 0x150) != state->slot_count)
        return;

    const auto slots = get<std::uintptr_t>(map + 0x148);
    const auto target = get<std::uintptr_t>(effect + 0x1D0);
    if (!target)
        return;

    const ExtraCity* city = nullptr;
    for (const ExtraCity& extra : state->extras)
        if (slot_at(slots, anchor_slot(extra.id) + 2) == target)
            city = &extra;
    if (!city || !state->place.contains("8") || !state->place.contains("13"))
        return;

    const std::uintptr_t source = slot_at(slots, 20), control = slot_at(slots, 30);
    float m[16];
    std::memcpy(m, world_matrix(source), sizeof(m));
    const float* check = world_matrix(control);
    const auto from = pivot(state->place.at("8"), get<std::uint8_t>(source + 0x10C));
    const auto projected = project(m, from, pivot(state->place.at("13"), get<std::uint8_t>(control + 0x10C)));
    for (int i = 0; i < 3; ++i)
        if (std::fabs(projected[i] - check[12 + i]) > 0.5f)
            return;

    const auto wanted = project(m, from, pivot(city->area, get<std::uint8_t>(target + 0x10C)));
    for (int i = 0; i < 3; ++i)
        if (std::isfinite(wanted[i]))
            put<float>(r.rdx + i * 4, wanted[i]);
}

// 깃발 갱신(1537960)은 지도 창의 깃발 배열(+0x500)에서 도시 번호로 꺼낸 깃발을 받는다.
// 더한 도시 깃발이 없는 창이면 빈 값이 와서 +0x150 을 읽다 튕긴다(출진 직후). 빈 깃발이면 아무것도 하지 않는다.
Fn2 original_flag_update = nullptr;

std::uintptr_t flag_update(ARGS) {
    if (!a) {
        static std::atomic<int> reported{0};
        if (reported.fetch_add(1) < 4)
            report("빈 깃발 갱신을 건너뜁니다: 부른 곳 "
                + std::to_string(reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - state->module));
        return 0;
    }

    return FORWARD(original_flag_update);
}

// 설정확인 상세(1C0CEC0(상세, 장수, …)) 는 작은 지도(상세 +0x1B0)의 초상(+0x4A0)을 장수 도시의 간판 단추 왼쪽 4 자리에
// 놓는다. 더한 도시면 어느 경로에선가 건너뛰어 초상이 기본 자리에 남는다(원인 미확인, 12-15). 원본 뒤에 간판 자리로 옮긴다.
Fn2 original_confirm_detail = nullptr;

std::uintptr_t confirm_detail(ARGS) {
    const std::uintptr_t result = FORWARD(original_confirm_detail);
    const std::uintptr_t city = b ? get<std::uintptr_t>(b + 0x20) : 0;
    const int id = city ? get<std::uint8_t>(city + 8) : 0;
    const std::uintptr_t map = a ? get<std::uintptr_t>(a + 0x1B0) : 0;
    if (id < FIRST_EXTRA || id >= FIRST_EXTRA + state->extra || !map)
        return result;

    const std::uintptr_t face = get<std::uintptr_t>(map + 0x4A0);
    const auto point = signboard_point(map, id);
    if (!face || !point)
        return result;

    constexpr float FACE_OFFSET_X = -4.0f;
    move_window(face, (*point)[0] + FACE_OFFSET_X, (*point)[1]);
    reinterpret_cast<void (*)(std::uintptr_t, int)>(vfunc(face, 0x108 / 8))(face, 1);

    return result;
}

// 개관의 비트 연산 직후 RAX는 폐기된다. 미등록 도시의 경우 이 쓰기만
// 스레드별 임시 공간에 격리하고, 창이나 깃발 배열에는 포인터를 넣지 않는다.
void empty_flag_mark(Registers& r) noexcept {
    if (!r.rax) {
        thread_local std::uint32_t ignored[0x40 / sizeof(std::uint32_t) + 1]{};
        r.rax = reinterpret_cast<std::uintptr_t>(ignored);
    }
}

// 세력 색·칸 켜고 끄기(1691EB0)는 도시마다 1바이트 표시를 스택(rbp-0x11, 51칸)에 두고, 뒤 5바이트 너머가 쿠키다.
// 더한 도시가 5곳을 넘으면 쿠키를 덮어 0xC0000409 로 끝난다. 표시 배열을 전역(128칸)으로 옮긴다.
struct ByteSite {
    std::uintptr_t rva;
    std::vector<std::uint8_t> original;
};

bool redirect_tint_marks(std::vector<std::pair<std::uintptr_t, std::array<std::uint8_t, 8>>>& patches) {
    static const ByteSite INIT{0x1691F18, {0xC6, 0x45, 0xEF, 0x01, 0x48, 0x89, 0x45, 0xF0}};
    // (자리, 원래 6바이트, 전역 배열에 쓸 명령 5바이트)
    static const std::array<std::tuple<std::uintptr_t, std::array<std::uint8_t, 6>, std::array<std::uint8_t, 6>>, 4> SITES{{
        {0x1691F57, {0x42, 0xC6, 0x44, 0x3D, 0xEE, 0x01}, {0x42, 0xC6, 0x44, 0x38, 0xFF, 0x01}}, // [buf+r15-1]=1
        {0x16921CC, {0x42, 0xC6, 0x44, 0x3D, 0xEF, 0x00}, {0x42, 0xC6, 0x04, 0x38, 0x00, 0x90}}, // [buf+r15]=0
        {0x1692217, {0x42, 0x80, 0x7C, 0x25, 0xEF, 0x00}, {0x42, 0x80, 0x3C, 0x20, 0x00, 0x90}}, // cmp [buf+r12],0
        {0x169230E, {0x42, 0xC6, 0x44, 0x25, 0xEF, 0x00}, {0x42, 0xC6, 0x04, 0x20, 0x00, 0x90}}, // [buf+r12]=0
    }};

    if (std::memcmp(reinterpret_cast<const void*>(fn(INIT.rva)), INIT.original.data(), INIT.original.size()) != 0)
        return false;

    for (const auto& [rva, original, replacement] : SITES)
        if (std::memcmp(reinterpret_cast<const void*>(fn(rva)), original.data(), original.size()) != 0)
            return false;
    std::uint8_t* page = allocate_near(state->module, 0x1000);
    if (!page)
        return false;

    std::uint8_t* const buffer = page + 0x800;
    const auto buffer_address = reinterpret_cast<std::uint64_t>(buffer);
    std::uint8_t* code = page;

    const auto emit = [&](std::initializer_list<std::uint8_t> bytes) {
        for (const std::uint8_t value : bytes)
            *code++ = value;
    };

    const auto emit64 = [&](std::uint64_t value) {
        std::memcpy(code, &value, 8);
        code += 8;
    };

    const auto jump_back = [&](std::uintptr_t to) {
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit64(to);
    };

    const auto rel_jump = [&](std::uintptr_t from, const std::uint8_t* to) {
        std::array<std::uint8_t, 8> patch{};
        patch.fill(0x90);
        patch[0] = 0xE9;
        const auto delta =
            static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(to) - static_cast<std::intptr_t>(from + 5));
        std::memcpy(patch.data() + 1, &delta, 4);

        return patch;
    };

    // 초기화: 원래 두 명령을 하고, 전역 배열을 같은 값으로 채운다(0번 칸 1, 나머지는 rax 바이트).
    patches.push_back({fn(INIT.rva), rel_jump(fn(INIT.rva), code)});
    emit({0xC6, 0x45, 0xEF, 0x01, 0x48, 0x89, 0x45, 0xF0, 0x51, 0x48, 0xB9});
    emit64(buffer_address);
    for (std::uint8_t offset = 1; offset < 0x80; offset += 8)
        emit({0x48, 0x89, 0x41, offset}); // mov [rcx+offset], rax
    emit({0xC6, 0x01, 0x01, 0x59});         // mov byte [rcx], 1; pop rcx
    jump_back(fn(INIT.rva + 8));

    for (const auto& [rva, original, replacement] : SITES) {
        patches.push_back({fn(rva), rel_jump(fn(rva), code)});
        emit({0x50, 0x48, 0xB8}); // push rax; mov rax, buffer
        emit64(buffer_address);
        for (const std::uint8_t value : replacement)
            if (value != 0x90)
                *code++ = value;
        emit({0x58}); // pop rax (플래그는 그대로)
        jump_back(fn(rva + 6));
    }

    return true;
}

// 177D510 은 부른 쪽 스택의 도시별 정수 배열(0xCC 바이트, 51칸)을 도시 번호로 검사 없이 채운다.
// 더한 도시가 쿠키를 덮으므로 전역 128칸에 받아 원래 51칸만 돌려준다.
// 부른 쪽 넷이 그 배열을 도시 번호로 읽는 자리(CITY_COUNT_READS)는 52번부터 전역 배열을 읽게 돌린다.
constexpr std::uintptr_t CITY_COUNTS = 0x177D510;
constexpr std::size_t CITY_COUNTS_BYTES = 0xCC;
alignas(16) std::int32_t city_counts_wide[128]{};

Fn2 original_city_counts = nullptr;

std::uintptr_t city_counts(ARGS) {
    std::memset(city_counts_wide, 0, sizeof(city_counts_wide));
    const std::uintptr_t result =
        original_city_counts(a, reinterpret_cast<std::uintptr_t>(city_counts_wide), c, d, e, f);
    std::memcpy(reinterpret_cast<void*>(b), city_counts_wide, CITY_COUNTS_BYTES);

    return result;
}

// 읽는 자리: cmp dword [base + idx*4 + k], 0 (5바이트). idx 는 1부터 세는 도시 번호(rax 또는 rcx).
struct CountRead {
    std::uintptr_t rva;
    std::array<std::uint8_t, 5> original;
    std::uint8_t index; // 0 rax, 1 rcx
};

constexpr CountRead CITY_COUNT_READS[] = {
    {0x18AE5BD, {0x83, 0x7C, 0x83, 0xFC, 0x00}, 0},
    {0x18AE969, {0x83, 0x7C, 0x84, 0x3C, 0x00}, 0},
    {0x1932DF6, {0x83, 0x7C, 0x8C, 0x5C, 0x00}, 1},
    {0x1939DA8, {0x83, 0x7C, 0x8C, 0x1C, 0x00}, 1},
};

bool redirect_city_count_reads(std::vector<std::pair<std::uintptr_t, std::array<std::uint8_t, 5>>>& patches) {
    for (const CountRead& read : CITY_COUNT_READS)
        if (std::memcmp(reinterpret_cast<const void*>(fn(read.rva)), read.original.data(), 5) != 0)
            return false;
    std::uint8_t* code = allocate_near(state->module, 0x400);
    if (!code)
        return false;

    const auto emit = [&](std::initializer_list<std::uint8_t> bytes) {
        for (const std::uint8_t value : bytes)
            *code++ = value;
    };

    const auto emit64 = [&](std::uint64_t value) {
        std::memcpy(code, &value, 8);
        code += 8;
    };

    for (const CountRead& read : CITY_COUNT_READS) {
        std::array<std::uint8_t, 5> patch{0xE9};
        const auto delta =
            static_cast<std::int32_t>(
                reinterpret_cast<std::intptr_t>(code) - static_cast<std::intptr_t>(fn(read.rva) + 5));
        std::memcpy(patch.data() + 1, &delta, 4);
        patches.push_back({fn(read.rva), patch});

        const std::uintptr_t back = fn(read.rva + 5);
        emit({0x83, static_cast<std::uint8_t>(0xF8 | read.index), 0x33, 0x77, 19}); // cmp idx,51; ja 더한 도시(원래 cmp 5 + jmp 14 건너뜀)
        for (const std::uint8_t value : read.original)                                // 원래 cmp
            *code++ = value;
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit64(back);
        emit({0x41, 0x53, 0x49, 0xBB}); // push r11; mov r11, 전역 배열
        emit64(reinterpret_cast<std::uint64_t>(city_counts_wide));
        emit({0x41, 0x83, 0x7C, static_cast<std::uint8_t>(0x83 | (read.index << 3)), 0xFC, 0x00}); // cmp [r11+idx*4-4],0
        emit({0x41, 0x5B}); // pop r11 (플래그는 그대로)
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit64(back);
    }

    return true;
}

// --- 설치 ----------------------------------------------------------------

bool read_json(const std::filesystem::path& path, nlohmann::json& out) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return false;

    std::stringstream buffer;
    buffer << file.rdbuf();
    out = nlohmann::json::parse(buffer.str(), nullptr, false);

    return !out.is_discarded();
}

bool read_rect(const nlohmann::json& value, Rect& out) {
    if (!value.is_array() || value.size() != 4)
        return false;
    for (std::size_t i = 0; i < 4; ++i) {
        if (!value[i].is_number_integer())
            return false;
        out[i] = value[i].get<int>();
    }

    return out[2] > 0 && out[3] > 0 && out[2] <= 4096 && out[3] <= 4096;
}

// 출진 연출·영역 위치 표를 더한 도시까지 늘린 사본으로 바꾼다(lea 의 변위만 바꿈).
bool extend_rect_tables(std::vector<std::pair<std::uintptr_t, std::int32_t>>& lea_patches) {
    const int rows = FIRST_EXTRA + state->extra;
    auto* page = allocate_near(state->module, 0x2000);
    if (!page)
        return false;

    auto* area = page;
    auto* war = page + 0x1000;
    std::memcpy(area, reinterpret_cast<const void*>(fn(AREA_RECTS)), FIRST_EXTRA * 16);
    std::memcpy(war, reinterpret_cast<const void*>(fn(WAR_RECTS)), WAR_PREFIX + FIRST_EXTRA * 16);
    if (WAR_PREFIX + rows * 16 > 0x1000)
        return false;

    for (const ExtraCity& extra : state->extras) {
        std::memcpy(area + extra.id * 16, extra.area.data(), 16);
        std::memcpy(war + WAR_PREFIX + extra.id * 16, extra.flag.data(), 16);
    }

    const auto add = [&](std::uintptr_t rva, std::uintptr_t original, const std::uint8_t* table) {
        const std::uintptr_t at = fn(rva);
        if (get<std::uint8_t>(at + 1) != 0x8D || at + 7 + get<std::int32_t>(at + 3) != fn(original))
            return false;

        lea_patches.push_back({at + 3, static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(table)
                                                                  - static_cast<std::intptr_t>(at + 7))});
        return true;
    };

    for (const std::uintptr_t rva : WAR_RECT_LEAS)
        if (!add(rva, WAR_RECTS, war))
            return false;
    for (const std::uintptr_t rva : AREA_RECT_LEAS)
        if (!add(rva, AREA_RECTS, area))
            return false;
    return true;
}

bool load_result_map(const std::filesystem::path& folder, int extra_count) {
    nlohmann::json layout;
    if (!read_json(folder / "result-map.json", layout) || !layout.is_object() ||
        !std::filesystem::exists(folder / "result-lines.g1t"))
        return false;

    std::map<int, int> sources;
    for (int id = 1; id < FIRST_EXTRA + extra_count; ++id) {
        if (!repainted_city(id))
            continue;

        const auto key = std::to_string(id);
        const auto it = layout.find(key);
        if (it == layout.end() || !it->is_array() || it->size() != 5 || !(*it)[0].is_number_integer())
            return false;

        const int source = (*it)[0].get<int>();
        Rect rect{};
        if ((id < FIRST_EXTRA ? source != id : source >= FIRST_EXTRA || !sources.contains(source)) ||
            !read_rect(nlohmann::json(it->begin()+1, it->end()), rect) ||
            rect[0] < 0 || rect[1] < 0 || rect[0] > 1920-rect[2] || rect[1] > 1080-rect[3] ||
            !std::filesystem::exists(folder / ("result-area"+key+".g1t")) ||
            !std::filesystem::exists(folder / ("result-outline"+key+".g1t")))
            return false;

        sources[id] = source;
        state->place["result-"+key] = rect;
    }

    state->place["result-lines"] = {0, 0, 1920, 1080};
    state->result_source = std::move(sources);
    return true;
}

bool load_layout(const std::filesystem::path& folder, int extra_count) {
    nlohmann::json place, cities;
    if (!read_json(folder / "place.json", place) || !place.is_object() || !read_json(folder / "cities-map.json", cities)
        || !cities.contains("cities") || !cities["cities"].is_object())
        return false;

    if (cities.contains("flagScale")) {
        const auto& scale = cities["flagScale"];
        if (!scale.is_number() || scale < 0.6 || scale > 1.0)
            return false;
        state->flag_scale = scale.get<double>();
    }

    state->flag_layout.resize(FIRST_EXTRA + extra_count);
    for (int id = 1; id < FIRST_EXTRA + extra_count; ++id) {
        const auto it = cities["cities"].find(std::to_string(id));
        if (it == cities["cities"].end()) continue;

        auto read_delta = [&](const char* key, std::array<int, 2>& delta) {
            if (!it->contains(key)) return true;

            const auto& pair = it->at(key);
            if (!pair.is_array() || pair.size() != 2) return false;

            for (int axis = 0; axis < 2; ++axis) {
                if (!pair[axis].is_number_integer() || pair[axis] < -96 || pair[axis] > 96)
                    return false;
                delta[axis] = pair[axis].get<int>();
            }

            return true;
        };

        auto& layout = state->flag_layout[id];
        if (it->contains("marker")) {
            const auto& marker = it->at("marker");
            if (!marker.is_array() || marker.size() != 2) return false;

            for (int axis = 0; axis < 2; ++axis) {
                if (!marker[axis].is_number_integer() || marker[axis] < 1 || marker[axis] > (axis ? 1080 : 1920))
                    return false;
                layout.marker[axis] = marker[axis].get<int>();
            }
        }

        if (!read_delta("portraitOffset", layout.portrait) || !read_delta("troopOffset", layout.troops))
            return false;
    }

    for (const auto& [key, value] : place.items()) {
        Rect rect{};
        if (!read_rect(value, rect))
            return false;
        state->place[key] = rect;
    }

    for (int id = FIRST_EXTRA; id < FIRST_EXTRA + extra_count; ++id) {
        const std::string key = std::to_string(id);
        const auto& city = cities["cities"].value(key, nlohmann::json());
        if (!state->place.contains(key) || !city.is_object() || !city.contains("marker"))
            return false;

        const auto& marker = city["marker"];
        if (!marker.is_array() || marker.size() != 2 || !marker[0].is_number_integer()
            || !marker[1].is_number_integer())
            return false;

        ExtraCity extra;
        extra.id = id;
        extra.area = state->place[key];

        extra.flag = {
            marker[0].get<int>() - FLAG_HALF_WIDTH, marker[1].get<int>() - FLAG_HALF_HEIGHT,
            2 * FLAG_HALF_WIDTH, 2 * FLAG_HALF_HEIGHT
        };

        if (city.contains("flagOffset")) {
            const auto& offset = city["flagOffset"];
            if (!offset.is_array() || offset.size() != 2)
                return false;

            for (int axis = 0; axis < 2; ++axis) {
                if (!offset[axis].is_number_integer() || offset[axis] < -32 || offset[axis] > 32)
                    return false;
                extra.flag[axis] += offset[axis].get<int>();
                state->flag_layout[id].marker[axis] += offset[axis].get<int>();
            }
        }

        if (const auto road = state->place.find("road" + key); road != state->place.end()) {
            extra.has_road = true;
            extra.road = road->second;
        }

        state->extras.push_back(extra);
    }

    for (const auto& [key, rect] : state->place) {
        const int id = std::atoi(key.c_str());
        if (id >= 1 && id < FIRST_EXTRA && std::to_string(id) == key)
            state->repainted.push_back(id);
    }

    std::vector<std::uint8_t> coverage(state->hit_map.ids.size());
    for (int id = 1; id < FIRST_EXTRA + extra_count; ++id) {
        const auto key = std::to_string(id);
        if (state->place.contains(key) &&
            !state->hit_map.add(folder / ("area" + key + ".g1t"), id, state->place.at(key), coverage)) {
            report(key + "번 도시 영역 그림에서 마우스 판정표를 만들지 못했습니다.");
            return false;
        }
    }

    if (!load_result_map(folder, extra_count))
        report("전투 결과 지도 자료가 없거나 배치가 맞지 않습니다.");
    return state->place.contains("edge");
}

struct HookSpec {
    std::uintptr_t rva;
    void* detour;
    Fn2* original;
};

} // namespace

std::vector<std::pair<std::uintptr_t, std::vector<std::uint8_t>>> pending_writes;
std::vector<std::uintptr_t> pending_hooks;

bool install_city_map(std::uintptr_t module, std::span<const Signboard> signboards, const std::filesystem::path& folder,
    const Log& log) {
    const int extra_count=static_cast<int>(signboards.size());
    state = new State;
    state->module = module;
    state->folder = folder;
    state->log = log;
    state->extra = extra_count;
    state->slot_count = STOCK_SLOT_COUNT + SLOTS_PER_CITY * extra_count;

    if (!load_layout(folder, extra_count)) {
        log("지도 배치(map 폴더의 place.json·cities-map.json)를 읽지 못했거나 더한 도시와 맞지 않습니다.");
        return false;
    }

    std::vector<std::pair<std::uintptr_t, std::int32_t>> lea_patches;
    if (!extend_rect_tables(lea_patches)) {
        log("지도 위치 표를 늘리지 못했습니다.");
        return false;
    }

    std::vector<std::pair<std::uintptr_t, std::array<std::uint8_t, 8>>> tint_patches;
    if (!redirect_tint_marks(tint_patches)) {
        log("색칠 함수(1691EB0)의 원래 바이트가 다릅니다.");
        return false;
    }

    std::vector<std::pair<std::uintptr_t, std::array<std::uint8_t, 5>>> count_patches;
    if (!redirect_city_count_reads(count_patches)) {
        log("도시별 수 배열을 읽는 자리의 원래 바이트가 다릅니다.");
        return false;
    }

    std::vector<MidHook> mids(24);
    if (!prepare_mid_hook(module, OCCUPY_BEGIN, {0xE8, 0x12, 0xCA, 0xF2, 0xFF}, occupation_begin, mids[0])
        || !prepare_mid_hook(module, OCCUPY_PAINT, {0x80, 0xBD, 0xD9, 0x69, 0x21, 0x00, 0x00},
            occupation_paint, mids[1])
        || !prepare_mid_hook(module, OCCUPY_POSITION, {0xE8, 0x12, 0x39, 0x7A, 0x00}, occupation_position, mids[2])
        || !prepare_mid_hook(module, 0x1BD94C8, {0x83, 0x48, 0x40, 0x08, 0x48, 0x8B, 0x5B, 0x08},
            empty_flag_mark, mids[3])
        || !prepare_mid_hook(module, 0x1BD91CE, {0x81, 0x48, 0x40, 0x80, 0, 0, 0}, empty_flag_mark, mids[4])
        || !prepare_mid_hook(module, 0x1BD91E2, {0x81, 0x48, 0x40, 0x80, 0, 0, 0}, empty_flag_mark, mids[5])
        || !prepare_mid_hook(module, 0x1BD91FF, {0x81, 0x60, 0x40, 0x7F, 0xFF, 0xFF, 0xFF}, empty_flag_mark, mids[6])
        || !prepare_mid_hook(module, 0x1648CE1, {0x4C, 0x8B, 0xCF, 0x45, 0x33, 0xC0}, reserve_war_flags, mids[7])
        || !prepare_mid_hook(module, 0x1655101, {0x48, 0x89, 0x78, 0xE0, 0x0F, 0xB6, 0xD3}, extend_war_binding, mids[8])
        || !prepare_mid_hook(module, 0x165512E, {0x48, 0x8B, 0x8C, 0xF8, 0xA0, 0x06, 0, 0}, select_war_anchor, mids[9])
        || !prepare_mid_hook(module, 0x165661D, {0xFF, 0xC7, 0x8B, 0xF7, 0x41, 0x3B, 0xFC}, extend_map_flags, mids[10])
        || !prepare_mid_hook(module, 0x1656429, {0x49, 0x8D, 0x8F, 0x40, 1, 0, 0}, select_map_anchor, mids[11])
        || !prepare_mid_hook(module, 0x1655364, {0x48, 0x89, 0x74, 0x24, 0x20}, extend_flag_refresh, mids[12])
        || !prepare_mid_hook(module, 0x165573F, {0x48, 0x89, 0x74, 0x24, 0x30}, extend_flag_refresh, mids[13])
        || !prepare_mid_hook(module, 0x1655385, {0x48, 0x8B, 0x8C, 0xF0, 0xA0, 6, 0, 0},
            select_refresh_anchor, mids[14])
        || !prepare_mid_hook(module, 0x1655765, {0x48, 0x8B, 0x8C, 0xF0, 0xA0, 6, 0, 0},
            select_refresh_anchor, mids[15])
        || !prepare_mid_hook(module, 0x1656A7B, {0x0F, 0x1F, 0x44, 0, 0}, extend_flag_group, mids[16])
        || !prepare_mid_hook(module, 0x1655DC8, {0xB1, 1, 0x66, 0x0F, 0x1F, 0x44, 0, 0}, extend_all_cities, mids[17])
        || !prepare_mid_hook(module, 0x1654530, {0x0F, 0xB6, 0x8C, 2, 0x88, 0xD0, 0x5A, 0}, map_hit, mids[18])
        || !prepare_mid_hook(module, 0x1654C64, {0x0F, 0xB6, 0x8C, 2, 0x88, 0xD0, 0x5A, 0}, map_hit, mids[19])
        || !prepare_mid_hook(module, 0x1532038, {0x41, 0x0F, 0xB6, 0x84, 0, 0x88, 0xD0, 0x5A, 0}, city_hit, mids[20])
        || !prepare_mid_hook(module, 0x1DF7D29, {0xBA, 0x6A, 0, 0, 0}, result_target, mids[21])
        || !prepare_mid_hook(module, 0x1DF820D, {0x48, 0x8B, 0x4F, 0x40, 0x48, 0x8B, 1}, result_lines, mids[22])
        || !prepare_mid_hook(module, 0x1DF85AD, {0x48, 0x8B, 0x4F, 0x40, 0x48, 0x8B, 1}, result_lines, mids[23])) {
        log("점령, 도시 깃발 또는 도시 영역 판정 훅을 준비하지 못했습니다.");
        return false;
    }

    if (!small_maps::prepare(signboards, mids))
        log("소지도·평정실의 원본 배치 명령을 확인하지 못해 해당 화면의 확장을 생략합니다.");

    const MH_STATUS init = MH_Initialize();
    if (init != MH_OK && init != MH_ERROR_ALREADY_INITIALIZED) {
        log("MinHook 을 켜지 못했습니다.");
        return false;
    }

    void* safe_area_slot = register_safe(reinterpret_cast<void*>(&area_slot));
    void* safe_cursor_slot = register_safe(reinterpret_cast<void*>(&cursor_slot));
    if (!safe_area_slot || !safe_cursor_slot) {
        log("지도 칸 훅의 디딤판을 만들지 못했습니다.");
        return false;
    }

    const HookSpec hooks[] = {
        {BUILD_MAP, reinterpret_cast<void*>(&build_map), &original_build},
        {CLEAR_MAP, reinterpret_cast<void*>(&clear_map), &original_clear},
        {AREA_SLOT, safe_area_slot, &original_area_slot},
        {CURSOR_SLOT, safe_cursor_slot, &original_cursor_slot},
        {MAP_CTOR, reinterpret_cast<void*>(&map_ctor), &original_map_ctor},
        {WAR_CTOR, reinterpret_cast<void*>(&war_ctor), &original_war_ctor},
        {WAR_PHASE, reinterpret_cast<void*>(&war_phase), &original_war_phase},
        {LIST_SHOW, reinterpret_cast<void*>(&list_show), &original_list_show},
        {TINT, reinterpret_cast<void*>(&tint), &original_tint},
        {SHOW_AREA, reinterpret_cast<void*>(&show_area), &original_show_area},
        {CITY_COUNTS, reinterpret_cast<void*>(&city_counts), &original_city_counts},
        {0x1537960, reinterpret_cast<void*>(&flag_update), &original_flag_update},
        {0x1C0CEC0, reinterpret_cast<void*>(&confirm_detail), &original_confirm_detail},
        {0x164E760, reinterpret_cast<void*>(&fit_small_map), &original_fit_small_map},
    };

    for (const HookSpec& hook : hooks)
        if (MH_CreateHook(reinterpret_cast<void*>(module + hook.rva), hook.detour,
                reinterpret_cast<void**>(hook.original)) != MH_OK) {
            log("지도 훅을 만들지 못했습니다: " + std::to_string(hook.rva));
            return false;
        }

    // 코드 쓰기와 훅 켜기는 도시 확장이 성공한 뒤(enable_city_map)로 미룬다.
    // 확장이 꺼진 채 지도 훅만 켜지면, 늘어난 칸 수로 원래 크기 객체를 다뤄 게임이 터진다(1631224).
    std::vector<std::pair<std::uintptr_t, std::vector<std::uint8_t>>> writes;
    for (const auto& [at, value] : lea_patches) {
        const auto* bytes = reinterpret_cast<const std::uint8_t*>(&value);
        writes.push_back({at, {bytes, bytes + sizeof(value)}});
    }

    for (const MidHook& mid : mids)
        writes.push_back({mid.site, mid.patch});
    for (std::size_t i = 0; i < tint_patches.size(); ++i) // 첫 자리는 8바이트, 나머지는 6바이트 명령
        writes.push_back({tint_patches[i].first,
            {tint_patches[i].second.begin(), tint_patches[i].second.begin() + (i == 0 ? 8 : 6)}});
    for (const auto& [at, patch] : count_patches)
        writes.push_back({at, {patch.begin(), patch.end()}});
    pending_writes = std::move(writes);
    for (const HookSpec& hook : hooks)
        pending_hooks.push_back(module + hook.rva);
    log("중간 지도에 더한 도시 " + std::to_string(extra_count) + "곳, 그림을 바꾼 기존 도시 "
        + std::to_string(state->repainted.size()) + "곳을 준비했습니다.");

    return true;
}

void enable_city_map() {
    for (const auto& [at, bytes] : pending_writes)
        write_code(at, bytes.data(), bytes.size());
    for (const std::uintptr_t target : pending_hooks)
        MH_EnableHook(reinterpret_cast<void*>(target));
    pending_writes.clear();
    pending_hooks.clear();
}

} // namespace s8::pungun::cities
