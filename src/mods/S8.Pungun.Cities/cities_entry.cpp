// 풍운 도시 확장(s8.pungun.cities) 네이티브 모드의 진입점.
// 계획: docs/research/city52-native-port.md
//
// 게임 코드의 압축이 풀리는 순간을 잡아 뿌리 객체가 할당되기 전에 크기를 늘리고(측정한 틈 약 1.15초,
// 그래서 감시는 1ms 주기), 뿌리가 생기면 도시 표를 꼬리로 옮겨 더한 도시 칸을 연다.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <MinHook.h>
#include <atomic>
#include <mutex>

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
#include "transport_record.h"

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

namespace transport = cities::transport;
using transport::Address;
using transport::Record;
using transport::read;
using TransportTarget = std::int32_t (*)(Address, Address, Address, Address);
using TransportLookup = Record* (*)(Address, Address, Address);
using ForceFingerprint = std::uint64_t (*)(Address, Address);
TransportTarget original_transport_target = nullptr;
TransportLookup original_lookup = nullptr;
ForceFingerprint force_fingerprint = nullptr;
std::array<Record, 16> extra_records{};
unsigned last_city = 51;
std::atomic_bool transport_ready{false};

Record* transport_record(Address context, Address game, Address city) {
    const unsigned id = city ? read<std::uint8_t>(city, 8) : 0;
    if (id <= 51 || id > last_city)
        return original_lookup(context, game, city);

    auto& row = extra_records[id - 52];
    const auto world = read<Address>(game, cities::CITY_WORLD_POINTER_RVA);
    const auto district = read<Address>(city, 0x90);
    const auto force = district ? read<Address>(district, 0x10) : 0;
    const auto generation = read<unsigned>(context, 0x1450);
    const unsigned month = world ? read<std::uint16_t>(world, 0x72D0) * 12u + read<std::uint8_t>(world, 0x72D2) : 0;

    if (row.city != city || row.world != world || row.force != force
        || row.generation != generation || month < row.month) {
        row = {};
        row.marker = 0x1CC;
        row.city = city;
        row.world = world;
        row.force = force;
        row.generation = generation;
    }

    row.month = month;
    if (world && force)
        transport::collect(row, game, force_fingerprint(game, force));
    return &row;
}

std::int32_t city_transport_target(Address context, Address game, Address city, Address details) {
    const unsigned id = city ? read<std::uint8_t>(city, 8) : 0;
    if (id <= 51)
        return original_transport_target(context, game, city, details);

    // 연결 실패나 지원 범위 밖의 도시에는 1.1.32의 보호 동작을 유지한다.
    if (!transport_ready || id > last_city)
        return 0;

    const auto result = original_transport_target(context, game, city, details);
    static std::array<std::once_flag, 16> first;
    std::call_once(first[id - 52], [id, result] {
        const auto& row = extra_records[id - 52];
        write_log("추가 도시 금 수송 계산: 도시 " + std::to_string(id) + " 장수 " + std::to_string(row.count)
            + " 상태 " + std::to_string(row.status) + " 목표량 " + std::to_string(result));
    });

    return result;
}

void install_transport_guard(std::uintptr_t module, unsigned count) {
    // 수송 목표량 호출부, 함수 입구, 도시 조회와 번호 제한이 모두 일치할 때만 연결한다.
    constexpr std::uint8_t caller[]{0xe8,0xad,0x0c,0,0,0x4c,0x8b,0xc6,0x89,0x84,0x24,0x98,0,0,0};
    constexpr std::uint8_t entry[]{0x48,0x89,0x5c,0x24,0x10,0x55,0x56,0x57,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57};
    constexpr std::uint8_t lookup[]{0x4c,0x8b,0xc6,0x49,0x8b,0xd4,0x48,0x8b,0xcd,0xe8,0x3a,0xdf,0xff,0xff};
    constexpr std::uint8_t limit[]{0x41,0x8a,0x40,0x08,0xfe,0xc8,0x3c,0x32,0x0f,0x87,0xec,0,0,0};
    const auto started = GetTickCount64();

    do {
        for (const auto offset : {0x17A7577, 0x1458751, 0x17A6190, 0x17A728B, 0x17AF1B3}) {
            const auto* site = reinterpret_cast<const std::uint8_t*>(module + offset);
            if (*site != 0xe8 && *site != 0xe9)
                continue;

            std::int32_t relative;
            std::memcpy(&relative, site + 1, sizeof(relative));
            MEMORY_BASIC_INFORMATION page{};
            if (!VirtualQuery(reinterpret_cast<void*>(module + offset + 5 + relative), &page, sizeof(page))
                || page.Type != MEM_PRIVATE)
                continue;

            const auto base = reinterpret_cast<std::uintptr_t>(page.AllocationBase);
            constexpr auto target_offset = 0x1235F0;
            if (!bytes_equal(base + 0x12293E, caller, sizeof(caller))
                || !bytes_equal(base + target_offset, entry, sizeof(entry))
                || !bytes_equal(base + 0x123644, lookup, sizeof(lookup))
                || !bytes_equal(base + 0x1215A0, limit, sizeof(limit)))
                continue;

            auto* target = reinterpret_cast<void*>(base + target_offset);
            const auto init = MH_Initialize();
            if ((init != MH_OK && init != MH_ERROR_ALREADY_INITIALIZED)
                || MH_CreateHook(target, reinterpret_cast<void*>(&city_transport_target),
                    reinterpret_cast<void**>(&original_transport_target)) != MH_OK
                || MH_EnableHook(target) != MH_OK) {
                write_log("통합치트 수송 목표량 보호 연결 실패");
                return;
            }

            constexpr std::uint8_t record_entry[]{0x48,0x89,0x5c,0x24,0x08,0x4d,0x8b,0xd0,0x4c,0x8b,0xc9,
                0x4d,0x85,0xc0};
            constexpr std::uint8_t hash_entry[]{0x40,0x53,0x56,0x57,0x4c,0x8b,0x91,0xc8,0x8b,0xe9,0x02,0x4c,0x8b,0xda};
            constexpr auto record_offset = 0x12158C;
            constexpr auto hash_offset = 0x120970;

            if (count > extra_records.size()
                || !bytes_equal(base + record_offset, record_entry, sizeof(record_entry))
                || !bytes_equal(base + hash_offset, hash_entry, sizeof(hash_entry))) {
                write_log("통합치트 수송 자료 형식 불일치. 추가 도시 보호만 유지합니다.");
                return;
            }

            last_city = 51 + count;
            force_fingerprint = reinterpret_cast<ForceFingerprint>(base + hash_offset);
            auto* record_site = reinterpret_cast<void*>(base + record_offset);
            if (MH_CreateHook(record_site, reinterpret_cast<void*>(&transport_record),
                    reinterpret_cast<void**>(&original_lookup)) != MH_OK || MH_EnableHook(record_site) != MH_OK) {
                write_log("통합치트 수송 자료 연결 실패. 추가 도시 보호만 유지합니다.");
                return;
            }

            transport_ready = true;
            write_log("통합치트 추가 도시 금 수송 계산 연결 완료");
            return;
        }

        Sleep(250);
    } while (GetTickCount64() - started < 60000);

    write_log("통합치트 수송 연결을 찾지 못했습니다. 옵션이 꺼져 있거나 지원하지 않는 판입니다.");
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
    if (!signboards.empty() && std::filesystem::is_regular_file(
            std::filesystem::path(image).parent_path() / L"HID.dll", mode_error))
        install_transport_guard(module, static_cast<unsigned>(signboards.size()));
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
