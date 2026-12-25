#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "../S8.Pungun.Cities/city_expansion.h"
#include "../S8.Pungun.Cities/mid_hook.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>

namespace {
using namespace s8::pungun::cities;

struct Dialogue {
    unsigned short officer;
    std::array<const wchar_t*, 3> introduction;
    std::array<const wchar_t*, 3> daily;
    // Five native topic variants, each with a familiar and respectful leaf.
    std::array<const wchar_t*, 10> topic;
};

constexpr Dialogue lines[] = {
#include "greetings.inc"
};

const Dialogue* find_dialogue(unsigned short officer) {
    const auto it = std::lower_bound(std::begin(lines), std::end(lines), officer,
        [](const Dialogue& row, unsigned short id) { return row.officer < id; });
    return it != std::end(lines) && it->officer == officer ? it : nullptr;
}

using Subtitle = std::wstring_view;

const Dialogue* korean_dialogue(const Registers& regs, std::uintptr_t person) {
    if (!person || !regs.rax)
        return nullptr;

    const Subtitle original(reinterpret_cast<const wchar_t*>(regs.rax));
    if (std::none_of(original.begin(), original.end(), [](wchar_t c) { return c >= L'가' && c <= L'힣'; }))
        return nullptr;

    return find_dialogue(*reinterpret_cast<const unsigned short*>(person + 8));
}

template<typename T>
T stack_value(const Registers& regs, size_t offset) {
    T value;
    std::memcpy(&value, reinterpret_cast<const unsigned char*>(&regs) + sizeof(regs) + offset, sizeof(value));
    return value;
}

void voice(Registers& regs, bool introduction) {
    const auto* row = korean_dialogue(regs, regs.rbx);
    if (!row)
        return;

    // ExecMeet still holds the formatter's chosen GameMsg key at this instruction.
    const auto key = stack_value<unsigned>(regs, 0x40);
    const auto local = key % 20000;
    const auto first = introduction ? 821u : (local >= 791 ? 791u : 731u);
    if (local >= first && local < first + 30)
        regs.rax = reinterpret_cast<std::uintptr_t>((introduction ? row->introduction
            : row->daily)[(local - first) / 10]);
}

void introduction(Registers& regs) { voice(regs, true); }
void daily_voice(Registers& regs) { voice(regs, false); }

void welcome(Registers& regs) {
    const auto* row = korean_dialogue(regs, regs.rbx);
    if (!row)
        return;

    const Subtitle original(reinterpret_cast<const wchar_t*>(regs.rax));
    // KR 21:1 aliases several branches to the same two final messages.
    if (original.find(L"잘 와주었소") != Subtitle::npos)
        regs.rax = reinterpret_cast<std::uintptr_t>(row->daily[0]);
    else if (original.find(L"잘 오셨습니다") != Subtitle::npos)
        regs.rax = reinterpret_cast<std::uintptr_t>(row->daily[2]);
}

std::uintptr_t game_base;

void topic(Registers& regs) {
    if (stack_value<std::uintptr_t>(regs, 0x68) != game_base + 0x185dbdf ||
        regs.r9 != stack_value<std::uintptr_t>(regs, 0xc0))
        return;

    const auto* row = korean_dialogue(regs, regs.r9);
    if (!row)
        return;

    // Match stable literal fragments after native name expansion and random choice.
    constexpr std::array<Subtitle, 10> leaves{
        L"것을 봤다만", L"이야기가 있었네", L"좋아하는 이야기일세", L"지혜를 빌려주지", L"것도 재미있겠군",
        L"것을 봐서", L"이야기가 있었습니다", L"좋아하는 이야기입니다", L"지혜를 빌려주시지", L"것도 재미있을 것 같군요"
    };

    const Subtitle original(reinterpret_cast<const wchar_t*>(regs.rax));
    for (size_t i = 0; i < leaves.size(); ++i) {
        if (original.find(leaves[i]) != Subtitle::npos) {
            regs.rax = reinterpret_cast<std::uintptr_t>(row->topic[i]);
            return;
        }
    }
}

struct Site {
    std::uintptr_t rva;
    std::array<unsigned char, 5> instruction;
    MidHandler handler;
};

constexpr std::array sites{
    Site{0x1871245, {0x48,0x89,0x44,0x24,0x48}, introduction}, // first meeting, voice 0x95
    Site{0x1871560, {0x48,0x89,0x44,0x24,0x48}, welcome}, // 21:1 welcomed visit
    Site{0x18716e5, {0x48,0x89,0x44,0x24,0x48}, daily_voice}, // ordinary voice-based greeting
    Site{0x05db5d1, {0x4c,0x8d,0x44,0x24,0x40}, topic},
};

DWORD WINAPI install(void*) {
    auto game = GetModuleHandleW(L"SAN8RPK.exe");
    if (!game)
        return 0;

    game_base = reinterpret_cast<std::uintptr_t>(game);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(game);
    const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS*>(game_base + dos->e_lfanew);
    if (pe->OptionalHeader.SizeOfImage != 0x440f000 || pe->FileHeader.TimeDateStamp != 0x69a67ed1)
        return 0;

    const auto matches = [](const Site& site) {
        return std::memcmp(reinterpret_cast<const void*>(game_base + site.rva),
                           site.instruction.data(), site.instruction.size()) == 0;
    };

    for (unsigned i = 0; i < 6000; ++i) {
        if (std::all_of(sites.begin(), sites.end(), matches) && code_unpacked(game_base + sites[0].rva))
            break;
        Sleep(20);
    }

    std::array<MidHook, sites.size()> hooks;
    for (std::size_t i = 0; i < sites.size(); ++i) {
        const auto& site = sites[i];
        if (!prepare_mid_hook(game_base, site.rva, {site.instruction.begin(), site.instruction.end()},
                              site.handler, hooks[i]))
            return 0;
    }

    for (std::size_t i = 0; i < sites.size(); ++i) {
        const auto& hook = hooks[i];
        if (!matches(sites[i]) || !write_code(hook.site, hook.patch.data(), hook.patch.size())) {
            while (i > 0) {
                --i;
                write_code(hooks[i].site, sites[i].instruction.data(), sites[i].instruction.size());
            }

            return 0;
        }
    }

    return 0;
}
} // namespace

BOOL WINAPI DllMain(HMODULE, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        // 예전 따로 배포한 s8.pungun.greetings 폴더가 남아 있으면 같은 디엘엘이 두 번 올라온다.
        // 먼저 올라온 쪽만 훅을 건다. 이름표는 프로세스가 끝날 때까지 쥐고 있는다.
        const std::wstring name = L"Local\\S8.Pungun.Greetings." + std::to_wstring(GetCurrentProcessId());
        if (!CreateMutexW(nullptr, FALSE, name.c_str()) || GetLastError() == ERROR_ALREADY_EXISTS)
            return TRUE;

        HANDLE thread = CreateThread(nullptr, 0, install, nullptr, 0, nullptr);
        if (!thread)
            return FALSE;

        CloseHandle(thread);
    }

    return TRUE;
}
