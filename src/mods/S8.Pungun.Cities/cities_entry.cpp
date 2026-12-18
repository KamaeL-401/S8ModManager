// 풍운 도시 확장(s8.pungun.cities) 네이티브 모드의 진입점.
// 계획: docs/research/city52-native-port.md
//
// 게임 코드의 압축이 풀리는 순간을 잡아 뿌리 객체가 할당되기 전에 크기를 늘리고(측정한 틈 약 1.15초,
// 그래서 감시는 1ms 주기), 뿌리가 생기면 도시 표를 꼬리로 옮겨 더한 도시 칸을 연다.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "city_expansion.h"
#include "city_intel.h"
#include "city_night_lighting.h"
#include "city_links.h"
#include "city_bitmask.h"
#include "city_map.h"
#include "city_music.h"
#include "city_save.h"
#include "force_cities.h"
#include "transport_trace.h"

namespace cities = s8::pungun::cities;

namespace {

// 게임 판 1.0.1.17109(언팩 사본 기준) 주소.
// mov edx, 0x3C21770: 뿌리 할당(16A6FD6), 소멸자의 해제(584649), 예외 정리의 해제(1F8658B).
constexpr std::array<std::uintptr_t, 3> ROOT_SIZE_COMMANDS{0x16A6FD6, 0x584649, 0x1F8658B};
constexpr std::array<std::uint8_t, 5> ROOT_ALLOC_BYTES{0xBA, 0x70, 0x17, 0xC2, 0x03};

constexpr DWORD WATCH_INTERVAL_MS = 1;
constexpr ULONGLONG WATCH_TIMEOUT_MS = 120000;

std::filesystem::path log_path;

void write_log(const std::string& line) {
    if (log_path.empty())
        return;
    FILE* file = nullptr;
    if (_wfopen_s(&file, log_path.c_str(), L"ab") != 0 || !file)
        return;
    SYSTEMTIME now{};
    GetLocalTime(&now);
    std::fprintf(file, "%02u:%02u:%02u.%03u %s\r\n", now.wHour, now.wMinute, now.wSecond, now.wMilliseconds,
        line.c_str());
    std::fclose(file);
}

bool bytes_equal(std::uintptr_t address, const std::uint8_t* expected, std::size_t size) {
    std::array<std::uint8_t, 16> current{};
    SIZE_T copied = 0;
    return size <= current.size()
        && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address), current.data(), size,
               &copied)
        && copied == size && std::memcmp(current.data(), expected, size) == 0;
}

DWORD WINAPI prepare_city_materials(void*) {
    cities::install_night_materials(write_log);
    return 0;
}

DWORD WINAPI watch_game(void*) {
    const auto module = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const ULONGLONG started = GetTickCount64();

    // 실행 파일은 조각마다 따로 풀리므로, 뿌리 크기를 쓰는 세 자리가 모두 풀리고 잠길 때까지 기다린다.
    const auto ready_now = [&] {
        for (const std::uintptr_t rva : ROOT_SIZE_COMMANDS)
            if (!bytes_equal(module + rva, ROOT_ALLOC_BYTES.data(), ROOT_ALLOC_BYTES.size())
                || !cities::code_unpacked(module + rva))
                return false;
        return true;
    };
    while (!ready_now()) {
        if (GetTickCount64() - started > WATCH_TIMEOUT_MS) {
            write_log("게임 코드가 준비되지 않았거나 판이 달라 도시 확장을 켜지 않았습니다.");
            return 0;
        }
        Sleep(WATCH_INTERVAL_MS);
    }

    const ULONGLONG ready = GetTickCount64() - started;
    const auto root_now = [&] { return *reinterpret_cast<void* const*>(module + cities::CITY_WORLD_POINTER_RVA); };
    if (root_now()) {
        write_log("게임 코드 준비 " + std::to_string(ready) + "ms: 뿌리 객체가 이미 있어 도시 확장을 켜지 않았습니다.");
        return 0;
    }
    if (!cities::enlarge_root(module, write_log))
        return 0;
    char base_text[32];
    std::snprintf(base_text, sizeof(base_text), "%llX", static_cast<unsigned long long>(module));
    write_log("게임 코드 준비 " + std::to_string(ready) + "ms: 뿌리 크기를 늘렸습니다(모듈 " + base_text + ").");

    // 뿌리 주소는 생성자가 끝난 뒤에 전역에 실린다(16A6FF4).
    while (!root_now()) {
        if (GetTickCount64() - started > WATCH_TIMEOUT_MS) {
            write_log("뿌리 객체가 생기지 않아 도시 확장을 멈췄습니다.");
            return 0;
        }
        Sleep(WATCH_INTERVAL_MS);
    }
    auto definitions = cities::load_city_definitions(log_path.parent_path() / L"cities.json", write_log);
    std::vector<cities::Signboard> signboards;
    std::vector<int> music;
    for (const auto& definition : definitions) {
        signboards.push_back(definition.signboard);
        music.push_back(definition.music);
    }
    if (!signboards.empty() && !cities::install_target_marks(module, signboards.size(), write_log)) {
        write_log("평정 공작 대상 표시를 보호할 수 없어 추가 도시를 열지 않습니다.");
        return 0;
    }
    const bool with_map = cities::install_city_map(
        module, signboards, log_path.parent_path() / L"map", write_log);
    if (cities::install_force_city_array(module, write_log))
        cities::allow_force_extra();
    std::error_code mode_error;
    const auto scripts = log_path.parent_path().parent_path().parent_path();
    const bool trace_transport = std::filesystem::is_regular_file(scripts / L"developer_mode", mode_error);
    const auto trace_hooks = trace_transport
        ? cities::prepare_transport_trace(module, 52 + static_cast<int>(signboards.size()), write_log)
        : std::vector<cities::MidHook>{};
    if (!cities::open_extra_cities(module, signboards, with_map, write_log, trace_hooks))
        return 0;
    if (with_map)
        cities::enable_city_map();
    cities::install_city_intel(module, static_cast<int>(signboards.size()), write_log);
    cities::install_city_save(module, write_log);
    // 함수 첫머리 훅(16E91A0)이 경계 자리(16E91A4)를 덮으므로 경계를 고친 뒤에 건다.
    if (signboards.size() >= 14 && !cities::install_city_bitmask(module, write_log))
        write_log("65~67번 도시는 비트 묶음(뿌리+0x1E4A10)에서 빠집니다.");
    if (cities::install_city_links(module, std::move(definitions), write_log))
        write_log("시나리오를 열거나 불러온 뒤 더한 도시를 잇습니다.");
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);
    cities::install_city_music(module, std::move(music), std::filesystem::path(image).parent_path(), write_log);
    return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;
    DisableThreadLibraryCalls(module);

    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);
    const wchar_t* name = wcsrchr(image, L'\\');
    if (_wcsicmp(name ? name + 1 : image, L"SAN8RPK.exe") != 0)
        return TRUE;

    wchar_t self[MAX_PATH]{};
    GetModuleFileNameW(module, self, MAX_PATH);
    log_path = std::filesystem::path(self).parent_path() / L"cities.log";

    if (const HANDLE renderer = CreateThread(nullptr, 0, &prepare_city_materials, nullptr, 0, nullptr))
        CloseHandle(renderer);
    if (const HANDLE thread = CreateThread(nullptr, 0, &watch_game, nullptr, 0, nullptr))
        CloseHandle(thread);
    return TRUE;
}
