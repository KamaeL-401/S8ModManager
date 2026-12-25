// 풀린 게임 이미지의 원본 코드로, 더한 도시의 주인이 바뀔 때 옆 포인터가 망가지는지 본다.
// 실행: check-owner-count.exe <메모리 배치로 펼친 이미지 파일>
#include "../../src/mods/S8.Pungun.Cities/force_cities.h"
#include <Windows.h>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

static bool valid(void*) { return true; }

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;

    std::ifstream file(argv[1], std::ios::binary);
    const std::vector<char> image((std::istreambuf_iterator<char>(file)), {});
    auto* module = static_cast<std::uint8_t*>(
        VirtualAlloc(nullptr, image.size(), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (image.empty() || !module) return 2;

    std::memcpy(module, image.data(), image.size());
    const auto base = reinterpret_cast<std::uintptr_t>(module);

    void* vtable[10]{};
    vtable[9] = reinterpret_cast<void*>(&valid); // +0x48
    static std::uint8_t object[0x200], root[0x1EBE10];
    *reinterpret_cast<void**>(root + 0x1EBE00) = object;
    *reinterpret_cast<void**>(module + 0x2E98BC8) = root;

    struct City { void* vtable; std::uint8_t id; } city{vtable, 0};
    // 두 함수 모두 원본 그대로 부른다. 횟수는 1 까지만 올려 소문을 내는 쪽(2)은 부르지 않는다.
    const auto direct = reinterpret_cast<void (*)(void*, void*)>(base + 0x13336B0);
    const auto changed = reinterpret_cast<void (*)(void*, int, int)>(base + 0x1335000);

    const auto spoiled = [&] {
        int bad = 0;
        for (int id = 1; id <= 65; ++id)
            for (int way = 0; way < 2; ++way) {
                std::memset(object, 0, sizeof(object));
                city.id = static_cast<std::uint8_t>(id);
                if (way) changed(&city, 1, 2);
                else direct(object, &city);
                for (int i = 0; i < static_cast<int>(sizeof(object)); ++i)
                    bad += object[i] != (id <= 51 && i == 0x8F + id ? 1 : 0);
            }

        return bad;
    };

    const int before = spoiled();
    const bool installed = s8::pungun::cities::install_force_city_array(base, [](const std::string& s) {
        puts(s.c_str());
    });
    const int after = spoiled();
    printf("before=%d installed=%d after=%d\n", before, installed, after);

    return before == 28 && installed && after == 0 ? 0 : 1;
}
