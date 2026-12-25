#include "transport_trace.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <array>
#include <cstdio>

namespace s8::pungun::cities {
namespace {

Log trace_log;
std::uintptr_t root_slot;
int city_slots;

bool read_memory(std::uintptr_t at, void* value, std::size_t length) {
    SIZE_T copied = 0;
    return at && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(at), value, length, &copied)
        && copied == length;
}

void record(const char* stage, std::uintptr_t frame, std::uintptr_t source, std::uintptr_t target,
    std::uintptr_t officer) {
    // Match the raw addresses against the live table even if a CityData header is already corrupt.
    std::array<std::uintptr_t, 96> cities{};
    std::uintptr_t root = 0;
    const bool have_table = read_memory(root_slot, &root, sizeof(root)) && root
        && read_memory(root + EXPANDED_CITY_TABLE_OFFSET, cities.data(), city_slots * sizeof(cities[0]));

    const auto city_id = [&](std::uintptr_t city) {
        if (have_table && city)
            for (int i = 1; i < city_slots; ++i)
                if (cities[i] == city)
                    return i;
        return -1;
    };

    std::uintptr_t vtable = 0;
    const bool readable = read_memory(source, &vtable, sizeof(vtable));
    char line[320];
    std::snprintf(line, sizeof(line),
        "AI 수송 %s tid=%lu frame=%llX table=%s source=%d@%llX vtable=%s%llX target=%d@%llX actor=%llX",
        stage, GetCurrentThreadId(), frame, have_table ? "ok" : "unreadable", city_id(source), source,
        readable ? "0x" : "unreadable/", vtable, city_id(target), target, officer);
    trace_log(line);
}

// The planner has finished allocating its stack frame at all three sites. The stack pointer
// and thread identify the same invocation even when another planner is entered recursively.
void plan(Registers& r) {
    record("계획 진입", reinterpret_cast<std::uintptr_t>(&r + 1), r.rdx, 0, 0);
}

void select_target(Registers& r) {
    record("목적지 선택", reinterpret_cast<std::uintptr_t>(&r + 1), r.r14, r.rbx, r.rdi);
}

void issue(Registers& r) {
    record("명령 호출 직전", reinterpret_cast<std::uintptr_t>(&r + 1), r.r14, r.rbx, r.rcx);
}

void enter_command(Registers& r) {
    // At +194F8B5 the command saved five registers and allocated 0x180 bytes.
    const auto rsp = reinterpret_cast<std::uintptr_t>(&r + 1);
    record("원본 명령 진입", rsp + 0x180 + 5 * sizeof(void*) + sizeof(void*), r.rdx, r.r8, r.rcx);
}

} // namespace

std::vector<MidHook> prepare_transport_trace(std::uintptr_t module, int slots, const Log& log) {
    if (slots < 1 || slots > 96)
        return {};

    const struct Site {
        std::uintptr_t rva; std::vector<std::uint8_t> bytes; MidHandler handler;
    } sites[] = {
        {0x14583C2, {0x4D,0x8B,0xE1,0x4C,0x89,0x4D,0x88}, plan},
        {0x145876E, {0x48,0x8D,0x54,0x24,0x78}, select_target},
        // Leave the call at +1458862 in place for other mods that observe it.
        {0x145885C, {0x4C,0x8B,0xC3,0x49,0x8B,0xD6}, issue},
        {0x194F8B5, {0x45,0x8B,0xE1,0x49,0x8B,0xF0}, enter_command}
    };

    std::vector<MidHook> hooks;
    for (const auto& site : sites) {
        if (!prepare_mid_hook(module, site.rva, site.bytes, site.handler, hooks.emplace_back())) {
            char message[96];
            std::snprintf(message, sizeof(message), "AI 수송 추적 준비 실패 RVA=%llX", site.rva);
            log(message);

            return {};
        }
    }

    root_slot = module + CITY_WORLD_POINTER_RVA;
    city_slots = slots;
    trace_log = log;

    return hooks;
}

}
