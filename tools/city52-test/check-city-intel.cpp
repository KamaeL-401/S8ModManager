// 첩보 기한을 읽고 쓰는 자리 128곳을 풀린 게임 이미지에서 하나씩 실제로 실행해 본다.
// 실행: check-city-intel.exe <메모리 배치로 펼친 이미지 파일>
#include "../../src/mods/S8.Pungun.Cities/force_cities.h"
#include "../../src/mods/S8.Pungun.Cities/city_intel.cpp"
#include <Windows.h>
#include <cstdio>
#include <fstream>

using namespace s8::pungun::cities;

struct Result { std::uint64_t r[16]; }; // r[4](rsp) 자리에는 플래그를 둔다

// 레지스터를 채우고 자리의 명령 하나만 실행한 뒤 레지스터와 플래그를 받는다.
static Result execute(std::uint8_t* thunk, std::uintptr_t at, const std::uint64_t (&in)[16]) {
    static Result out;
    std::uint8_t* p = thunk;

    const auto emit = [&](std::initializer_list<int> bytes) {
        for (int b : bytes) *p++ = static_cast<std::uint8_t>(b);
    };

    const auto imm = [&](std::uint64_t value) {
        std::memcpy(p, &value, 8);
        p += 8;
    };

    for (int r : {3, 5, 6, 7, 12, 13, 14, 15}) emit({0x40 | r >> 3, 0x50 | (r & 7)});
    emit({0x48, 0x83, 0xEC, 0x28});

    for (int r = 0; r < 16; ++r)
        if (r != 4) {
            emit({0x48 | r >> 3, 0xB8 | (r & 7)});
            imm(in[r]);
        }

    emit({0xFF, 0x15, 2, 0, 0, 0, 0xEB, 8});
    imm(at);
    emit({0x9C, 0x50, 0x48, 0xB8});
    imm(reinterpret_cast<std::uint64_t>(&out));
    emit({0x8F, 0x00, 0x8F, 0x40, 32}); // pop out.r[0]; pop out.r[4]
    for (int r = 1; r < 16; ++r)
        if (r != 4) emit({0x48 | (r >> 3) << 2, 0x89, 0x40 | (r & 7) << 3, r * 8});
    emit({0x48, 0x83, 0xC4, 0x28});
    for (int r : {15, 14, 13, 12, 7, 6, 5, 3}) emit({0x40 | r >> 3, 0x58 | (r & 7)});
    emit({0xC3});
    reinterpret_cast<void (*)()>(thunk)();

    return out;
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;

    std::ifstream file(argv[1], std::ios::binary);
    const std::vector<char> image((std::istreambuf_iterator<char>(file)), {});
    auto* module =
        static_cast<std::uint8_t*>(VirtualAlloc(nullptr, image.size() + 0x1000, MEM_COMMIT | MEM_RESERVE,
            PAGE_EXECUTE_READWRITE));
    if (image.empty() || !module) return 2;

    std::memcpy(module, image.data(), image.size());
    const auto base = reinterpret_cast<std::uintptr_t>(module);
    const Log log = [](const std::string& s) { puts(s.c_str()); };
    if (!install_force_city_array(base, log) || !install_city_intel(base, 14, log)) return 1;

    std::uint8_t* const side = force_city_array_bytes().data() + INTEL_ROW;
    auto* const thunk = module + image.size();
    static std::uint8_t world[0x400];
    int bad = 0, runs = 0;

    for (const IntelSite& site : INTEL_SITES) {
        const auto at = base + site.rva;
        module[site.rva + site.length] = 0xC3; // 명령 하나 뒤에 돌아온다
        if (site.rva == VISIT) {
            std::memset(world, 0, sizeof(world));
            std::uint64_t in[16]{};
            in[site.number] = 8;
            in[site.base] = reinterpret_cast<std::uint64_t>(world);
            in[0] = 5;
            execute(thunk, at, in);
            bad += world[0xFA + 8] != 0;
            ++runs;
            continue;
        }

        const int displacement = site.length >= 7 ? 0xFA : 0x22;
        const int rex = (site.original[0] & 0xF0) == 0x40, op = site.original[rex];
        const int reg =
            ((site.original[rex + (op == 0x0F ? 2 : 1)] >> 3) & 7) | (rex ? (site.original[0] & 4) << 1 : 0);

        for (int city : {1, 51, 52, 61, 65})
            for (int value : {0, 7}) {
                std::memset(world, 0x55, sizeof(world));
                std::memset(side, 0x55, 16);
                std::uint8_t& cell = city > 51 ? side[city - 52] : world[displacement + city];
                cell = static_cast<std::uint8_t>(value);

                std::uint64_t in[16]{};
                const bool stores = op == 0x88 || op == 0xC6;
                if (stores && op == 0x88) in[reg] = 9;
                in[site.number] = city;
                in[site.base] = reinterpret_cast<std::uint64_t>(world);

                const Result out = execute(thunk, at, in);
                ++runs;
                bool ok;
                if (stores) {
                    ok = cell == (op == 0x88 ? 9 : 0);
                    cell = 0x55;
                } else {
                    ok = op == 0x0F ? (out.r[reg] & 0xFFFFFFFF) == static_cast<unsigned>(value)
                        : !!(out.r[4] & 0x40) == (value == 0);
                    cell = 0x55;
                }

                for (auto b : world) ok &= b == 0x55;
                for (int i = 0; i < 16; ++i) ok &= side[i] == 0x55;
                if (!(op == 0x0F && reg == site.base)) ok &= out.r[site.base] == in[site.base];
                if (!ok) {
                    ++bad;
                    printf("실패 %X 도시 %d 값 %d\n", site.rva, city, value);
                }
            }
    }

    printf("runs=%d bad=%d\n", runs, bad);
    return bad != 0;
}
