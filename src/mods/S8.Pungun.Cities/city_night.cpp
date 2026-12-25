#include "city_night.h"
#include "city_night_lighting.h"
#include "mid_hook.h"

#include <Windows.h>
#include <array>
#include <atomic>
#include <cstring>

namespace s8::pungun::cities {
namespace {

constexpr std::uintptr_t world_pointer = 0x2e98bc8;
constexpr std::uintptr_t action_point_environment = 0x184ea80;
constexpr std::uintptr_t refresh_city_environment = 0x1bd1c60;
constexpr std::uintptr_t yes_no_dialog = 0x16710;
constexpr std::uintptr_t three_button_dialog = 0x12cf40;
// The chronicle confirmation at 0x17d4156 uses these three native button images.
constexpr int result_button = 0x4c4;
enum class RestChoice : int { result = 0, yes = 1, no = 2 };
// NodeObjectNameHashArray[12] = Main / NIGHT in all 40 Envs_CITY motor databases.
constexpr unsigned night_environment = 12;

std::uintptr_t image;
std::atomic<std::uint32_t> saved_month{};
std::atomic<std::uint32_t> dawn_month{};
std::atomic<bool> installed{};

std::atomic<bool> night_camera_active{};
std::atomic<bool> night_council_active{};
std::atomic<bool> council_camera_logged{};
std::atomic<std::uint32_t> council_return_month{};
Log report;

std::uint32_t player_month() {
    const auto world = *reinterpret_cast<const std::uintptr_t*>(image + world_pointer);
    if (!world || !*reinterpret_cast<const std::uintptr_t*>(world + 0xe0))
        return 0;

    const auto year = *reinterpret_cast<const std::uint16_t*>(world + 0x72d0);
    const auto month = *reinterpret_cast<const std::uint8_t*>(world + 0x72d2);
    return month >= 1 && month <= 12 ? (std::uint32_t(month) << 16) | year : 0;
}

void select_environment(Registers& registers) {
    const auto slot = current_city_environment();
    night_camera_active.store(slot == night_environment && is_city_night(), std::memory_order_release);
    registers.rax = slot;
}

void end_council_lighting() {
    if (!night_council_active.exchange(false)) return;
    night_camera_active.store(false, std::memory_order_release);
    council_return_month.store(saved_month.load());
}

void submit_return_environment(Registers& registers) {
    // City reload initializes its camera, then normally submits -1 (keep the
    // previous environment). The previous camera here belonged to the council.
    // Supply the city's preset on this first submission, before the fade lifts.
    if (static_cast<unsigned>(registers.rdx) != 0xffffffffu) return;

    const auto date = council_return_month.exchange(0);
    if (!date || date != saved_month.load() || !is_city_night()) return;

    registers.rdx = city_dawn_environment();
    night_camera_active.store(false, std::memory_order_release);
    if (report) report("야간 평정 종료 후 도시 카메라 새벽 환경 " + std::to_string(registers.rdx));
}

void select_council_environment(Registers& registers) {
    // Council camera submission uses the same motor preset field as the city
    // camera. Its descriptor begins at rbp-0x49 and the index is at +0x54.
    if (council_room_night()) {
        *reinterpret_cast<unsigned*>(registers.rbp + 0x0b) = night_environment;
        if (!council_camera_logged.exchange(true) && report)
            report("야간 평정실 카메라 환경 12 적용");
    }
}

// 휴양을 확정한 뒤, 원작이 월말 처리를 시작하기 전에 도시 사건을 마친다.
bool rest_events(bool night) {
    auto manager = GetModuleHandleW(L"xinput1_4.dll");
    auto notify = manager ? reinterpret_cast<bool (*)(bool)>(GetProcAddress(manager, "S8CityRestEvents")) : nullptr;
    return !notify || notify(night);
}

void confirm_rest(Registers& registers) {
    using Ask = int (*)(const wchar_t*, int, int, std::uint8_t, int, char);
    const auto ask = reinterpret_cast<Ask>(image + yes_no_dialog);
    const auto date = player_month();
    const bool enter_night = installed.load() && date && date != saved_month.load();

    if (!enter_night) {
        // CityStateRest supplies these stack arguments for its original confirmation.
        registers.rax = ask(reinterpret_cast<const wchar_t*>(registers.rcx),
                            static_cast<int>(registers.rdx), static_cast<int>(registers.r8),
                            static_cast<std::uint8_t>(registers.r9), 0x7fffffff, 0);
        if (registers.rax == 1 && date && player_month() == date && !rest_events(false))
            registers.rax = 0;
        return;
    }

    using Choose = RestChoice (*)(const wchar_t*, int, int, int, int, bool, int, int,
                                  const void*, bool, bool);
    const auto choose = reinterpret_cast<Choose>(image + three_button_dialog);
    const auto answer = choose(L"야간에 활동하시겠습니까?\n「결과」를 누르면 바로 다음 달로 넘어갑니다.",
                               result_button, static_cast<int>(registers.rdx),
                               static_cast<int>(registers.r8), 0, true, 0, 0, nullptr, false, true);

    // The rest caller only understands yes/no. Only Result may start its normal month end.
    registers.rax = 0;
    if (player_month() != date)
        return;

    if (answer == RestChoice::result) {
        if (!rest_events(false)) return;

        registers.rax = 1;
        report("주간 휴양에서 야간을 건너뛰고 다음 달로 진행합니다.");
        return;
    }

    if (answer != RestChoice::yes)
        return;

    saved_month.store(date);
    night_camera_active.store(true, std::memory_order_release);

    // Reapply to the active city camera. This routine checks the current stage itself.
    reinterpret_cast<void (*)()>(image + refresh_city_environment)();
    report("휴양 후 야간 도시로 전환했습니다.");
    rest_events(true);
}

bool prepare_call(std::uintptr_t site, std::uintptr_t original, MidHandler handler, MidHook& hook) {
    const auto displacement = static_cast<std::int32_t>(original) - static_cast<std::int32_t>(site + 5);
    std::vector<std::uint8_t> call{0xe8, 0, 0, 0, 0};
    std::memcpy(call.data() + 1, &displacement, sizeof(displacement));

    return prepare_mid_hook(image, site, call, handler, hook, Replay::omit);
}

} // namespace

// 환경 자료를 읽는 동안에도 주인공과 소재지가 교체될 수 있다.
unsigned current_light_city() {
    const auto read_value = [](std::uintptr_t address, auto& value) {
        return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address),
                                 &value, sizeof(value), nullptr);
    };

    std::uintptr_t world{}, player{}, place{};
    std::uint16_t city{};
    std::uint8_t month{};
    if (!read_value(image + world_pointer, world) || !world ||
        !read_value(world + 0xe0, player) || !player ||
        !read_value(player + 0x20, place) || !place ||
        !read_value(place + 8, city) || !city ||
        !read_value(world + 0x72d2, month) || month < 1 || month > 12) return 0;

    return (unsigned(city) << 8) | ((month - 1u) / 3u);
}

// 불러오기 직후에는 도시 카메라가 아직 환경을 선택하지 않았을 수 있다.
unsigned current_city_environment() {
    const auto date = saved_month.load();
    if (installed.load() && date && date == player_month())
        return dawn_month.load() == date || council_return_month.load() == date
            ? city_dawn_environment() : night_environment;
    return reinterpret_cast<unsigned (*)()>(image + action_point_environment)();
}

std::uint32_t night_month() { return saved_month.load(); }

bool is_city_night() {
    const auto date = saved_month.load();
    return installed.load() && date && date == player_month();
}

extern "C" __declspec(dllexport) bool S8IsCityNight() { return is_city_night(); }

// 새벽: 야간 평정을 마친 그 밤. 위명 모드가 정하고, 달이 바뀌면 저절로 풀린다.
extern "C" __declspec(dllexport) void S8SetCityDawn(bool dawn) {
    const auto date = dawn ? saved_month.load() : 0;
    // The command menu can finish before the conference scene is destroyed.
    if (dawn) end_council_lighting();
    if (dawn_month.exchange(date) != date)
        night_camera_active.store(!dawn && is_city_night(), std::memory_order_release);
}

bool is_city_dawn() {
    const auto month = dawn_month.load();
    return month && month == saved_month.load() && is_city_night();
}

extern "C" __declspec(dllexport) bool S8IsCityDawn() { return is_city_dawn(); }
bool city_night_camera_active() { return night_camera_active.load(std::memory_order_acquire); }

extern "C" __declspec(dllexport) void S8SetCouncilRoomLighting(bool entering) {
    if (!entering) {
        end_council_lighting();
        return;
    }

    const bool night = is_city_night() && !is_city_dawn();
    council_camera_logged.store(false);
    if (night) council_return_month.store(0);
    night_council_active.store(night);
}

bool council_room_night() { return night_council_active.load() && is_city_night() && !is_city_dawn(); }

void restore_night_month(std::uint32_t date, bool dawn) {
    night_council_active.store(false);
    council_return_month.store(0);
    dawn_month.store(dawn ? date : 0);
    saved_month.store(date);
    night_camera_active.store(!dawn && installed.load() && date && date == player_month(), std::memory_order_release);
}

bool install_city_night(std::uintptr_t module, const Log& log) {
    image = module;
    report = log;

    // Only the four city camera callers use the override. UI and event eligibility
    // still receive the original action-point calculation.
    constexpr std::array<std::uintptr_t, 4> cameras{0x1bd1cc5, 0x1bda8dd, 0x1b97205, 0x1bdf9a8};
    std::array<MidHook, cameras.size() + 3> hooks;
    for (std::size_t i = 0; i < cameras.size(); ++i)
        if (!prepare_call(cameras[i], action_point_environment, select_environment, hooks[i]))
            return false;
    if (!prepare_call(0x182e8f9, yes_no_dialog, confirm_rest, hooks[cameras.size()]) ||
        !prepare_mid_hook(module, 0x1bdaa86, {0xe8,0x45,0x4f,0xad,0xff},
                          submit_return_environment, hooks[cameras.size()+1]) ||
        !prepare_mid_hook(module, 0x1897149, {0x48,0x8b,0x03,0x48,0x8d,0x4d,0xb7},
                          select_council_environment, hooks.back()))
        return false;

    std::array<MidHook, 4> lighting;
    if (!prepare_night_lighting(module, log, lighting))
        return false;

    for (const auto& hook : lighting)
        if (!write_code(hook.site, hook.patch.data(), hook.patch.size()))
            return false;
    for (const auto& hook : hooks)
        if (!write_code(hook.site, hook.patch.data(), hook.patch.size()))
            return false;
    installed.store(true);
    enable_night_lighting();

    return true;
}

} // namespace s8::pungun::cities
