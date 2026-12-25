#include "city_intel.h"

#include "force_cities.h"
#include "spy_missions.h"

#include <array>
#include <algorithm>
#include <cstring>
#include <vector>

namespace s8::pungun::cities {
namespace {

struct IntelSite {
    std::uint32_t rva;
    std::uint32_t bound;
    std::uint8_t number;
    std::uint8_t base;
    std::uint8_t overwrites;
    std::uint8_t length;
    std::array<std::uint8_t, 9> original;
};
#include "city_intel_sites.inl"

constexpr std::uint8_t LAST_ORIGINAL = 51, BOUND = 0x34;
constexpr std::uint32_t VISIT = 0x181B16C; // 남의 도시에 들어갈 때 첩보 기한을 채우는 명령
constexpr std::uint32_t MONTHLY_COUNT = 0x1C790CA; // 다달이 기한을 줄이는 반복의 끝(dword 0x34)
// 세력 번호는 120번까지다. 곁 배열의 255번 줄에 더한 도시의 기한을 둔다(저장·불러오기·초기화가 함께 된다).
constexpr std::size_t INTEL_ROW = 255 * 16;

const IntelSite* visit_site() {
    for (const IntelSite& site : INTEL_SITES)
        if (site.rva == VISIT)
            return &site;
    return nullptr;
}

// 원래 명령을 그대로 쓰되, 52번부터는 기준 레지스터만 곁 배열로 바꿔 실행한다.
std::vector<std::uint8_t> stub_of(const IntelSite& site, std::uintptr_t module, std::uintptr_t side) {
    std::vector<std::uint8_t> code;
    const auto emit = [&](std::initializer_list<std::uint8_t> bytes) { code.insert(code.end(), bytes); };

    const auto emit_u64 = [&](std::uint64_t value) {
        const auto* bytes = reinterpret_cast<const std::uint8_t*>(&value);
        code.insert(code.end(), bytes, bytes + 8);
    };

    const auto original = [&] { code.insert(code.end(), site.original.begin(), site.original.begin() + site.length); };
    const auto back = [&] {
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit_u64(module + site.rva + site.length);
    };

    const std::uint8_t high = site.base >> 3, low = site.base & 7;
    // 원래 명령이 쓰는 변위를 미리 빼 둔다. 0xFA 는 4바이트 변위라 명령이 7바이트 이상이다.
    const std::uintptr_t displacement = site.length >= 7 ? 0xFA : 0x22;
    emit({0x83, static_cast<std::uint8_t>(0xF8 | site.number), LAST_ORIGINAL});
    emit({0x77, static_cast<std::uint8_t>(site.length + 14)});
    original();
    back();
    if (!site.overwrites)
        emit({static_cast<std::uint8_t>(0x40 | high), static_cast<std::uint8_t>(0x50 | low)}); // push 기준
    emit({static_cast<std::uint8_t>(0x48 | high), static_cast<std::uint8_t>(0xB8 | low)});     // mov 기준, 곁 배열
    emit_u64(side - (LAST_ORIGINAL + 1) - displacement);
    original();
    if (!site.overwrites)
        emit({static_cast<std::uint8_t>(0x40 | high), static_cast<std::uint8_t>(0x58 | low)}); // pop 기준
    back();

    return code;
}

} // namespace

void write_city_intel(std::uintptr_t world, int city, unsigned char duration) {
    if (city < 1 || city > 67) return;
    if (city <= LAST_ORIGINAL)
        *reinterpret_cast<unsigned char*>(world + 0xFA + city) = duration;
    else {
        auto bytes = force_city_array_bytes();
        const auto index = INTEL_ROW + city - LAST_ORIGINAL - 1;
        if (index < bytes.size()) bytes[index] = duration;
    }
}

bool install_city_intel(std::uintptr_t module, int extra, const Log& log) {
    const auto matches = [&](std::uint32_t rva, const void* bytes, std::size_t size) {
        return std::memcmp(reinterpret_cast<const void*>(module + rva), bytes, size) == 0;
    };

    for (const IntelSite& site : INTEL_SITES)
        if (!matches(site.rva, site.original.data(), site.length) || !matches(site.bound, &BOUND, 1)) {
            log("첩보 기한 자리의 원래 바이트가 다릅니다: " + std::to_string(site.rva));
            return false;
        }

    constexpr std::uint32_t old_count = BOUND;
    if (!matches(MONTHLY_COUNT, &old_count, 4)) {
        log("첩보 기한을 줄이는 반복의 원래 바이트가 다릅니다.");
        return false;
    }

    const IntelSite* const visit = visit_site();
    std::array<std::uint8_t, 9> nops{};
    nops.fill(0x90);
    if (!visit || !write_code(module + VISIT, nops.data(), visit->length))
        return false;

    const auto force = force_city_array_bytes();
    const auto grant = std::find_if(std::begin(INTEL_SITES), std::end(INTEL_SITES),
        [](const auto& s) { return s.rva == 0x18ABA2F; });
    MidHook grantHook;
    if (grant == std::end(INTEL_SITES) || !prepare_mid_hook(module, grant->rva,
        {grant->original.begin(), grant->original.begin()+grant->length}, capture_spy_grant, grantHook, Replay::omit))
        return false;

    if (extra <= 0 || extra > 16 || force.empty()) {
        return write_code(grantHook.site, grantHook.patch.data(), grantHook.patch.size())
            && install_spy_missions(module, LAST_ORIGINAL);
    }

    const auto side = reinterpret_cast<std::uintptr_t>(force.data() + INTEL_ROW);
    std::uint8_t* code = allocate_near(module, 0x4000);
    if (!code) {
        log("첩보 기한 우회 자리를 받지 못했습니다.");
        return false;
    }

    std::vector<std::uint8_t*> stubs;
    for (const IntelSite& site : INTEL_SITES) {
        const auto stub = stub_of(site, module, side);
        std::memcpy(code, stub.data(), stub.size());
        stubs.push_back(code);
        code += stub.size();
    }

    const auto bound = static_cast<std::uint8_t>(BOUND + extra);
    for (std::size_t n = 0; n < stubs.size(); ++n) {
        const IntelSite& site = INTEL_SITES[n];
        if (site.rva == VISIT)
            continue;

        auto patch = nops;
        patch[0] = 0xE9;
        const auto delta = static_cast<std::int32_t>(
            reinterpret_cast<std::intptr_t>(stubs[n]) - static_cast<std::intptr_t>(module + site.rva + 5));
        std::memcpy(patch.data() + 1, &delta, 4);
        if (&site == grant)
            std::copy(grantHook.patch.begin(), grantHook.patch.end(), patch.begin());

        if (!write_code(module + site.rva, patch.data(), site.length) || !write_code(module + site.bound, &bound, 1)) {
            log("첩보 기한 우회를 쓰지 못했습니다.");
            return false;
        }
    }

    const std::uint32_t count = bound;
    write_code(module + MONTHLY_COUNT, &count, 4);
    log("방문으로는 도시 정보가 열리지 않게 하고, 첩보를 더한 도시 " + std::to_string(extra) + "곳으로 넓혔습니다.");

    return install_spy_missions(module, LAST_ORIGINAL + extra);
}

} // namespace s8::pungun::cities
