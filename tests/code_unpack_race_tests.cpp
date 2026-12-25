// 게임 보호 껍데기처럼 코드를 쓰기 가능한 상태에서 풀고 잠깐 뒤 잠그는 동안 모드가 코드를 고쳐도
// 튕기지 않고, 고친 쪽이 실행 가능한 상태로 남는지 본다.
#include "../src/mods/S8.Pungun.Cities/city_expansion.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <thread>

namespace {
constexpr unsigned char ORIGINAL[]{0xba, 0x70, 0x17, 0xc2, 0x03}, CHANGED[]{0x70, 0x27, 0xc2, 0x03};
constexpr int ROUNDS = 3000;

// 한 번 흉내 낸다. 0 정상, 1 접근 위반, 2 실행할 수 없는 상태로 남음, 3 값이 안 바뀜.
int run(unsigned char* page, bool check_lock) {
    __try {
        const auto address = reinterpret_cast<std::uintptr_t>(page);
        while (std::memcmp(page, ORIGINAL, sizeof(ORIGINAL)) != 0 ||
               (check_lock && !s8::pungun::cities::code_unpacked(address)))
            YieldProcessor();
        for (int i = 0; i < 50; ++i)
            s8::pungun::cities::write_code(address + 1, CHANGED, sizeof(CHANGED));

        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 1;
    }
}

int round(bool check_lock, int delay) {
    auto* page = static_cast<unsigned char*>(VirtualAlloc(nullptr, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    std::thread shell([&] {
        std::memcpy(page, ORIGINAL, sizeof(ORIGINAL));
        for (int i = 0; i < delay; ++i)
            YieldProcessor();
        DWORD old = 0;
        VirtualProtect(page, 4096, PAGE_EXECUTE_READ, &old);
    });
    int result = run(page, check_lock);
    shell.join();

    MEMORY_BASIC_INFORMATION info{};
    VirtualQuery(page, &info, sizeof(info));
    if (result == 0 && info.Protect != PAGE_EXECUTE_READ)
        result = 2;
    if (result == 0 && std::memcmp(page + 1, CHANGED, sizeof(CHANGED)) != 0)
        result = 3;
    VirtualFree(page, 0, MEM_RELEASE);

    return result;
}
} // namespace

int main() {
    int counts[2][4]{};
    for (int check_lock = 0; check_lock < 2; ++check_lock)
        for (int i = 0; i < ROUNDS; ++i)
            ++counts[check_lock][round(check_lock != 0, i * 10)];
    for (int i = 0; i < 2; ++i)
        std::printf("%s: 정상 %d, 접근 위반 %d, 실행 불가로 남음 %d, 안 바뀜 %d\n",
            i ? "잠금까지 확인" : "바이트만 확인",
                    counts[i][0], counts[i][1], counts[i][2], counts[i][3]);
    if (counts[0][0] == ROUNDS)
        std::puts("이번에는 바이트만 볼 때의 문제가 재현되지 않았습니다(시간에 따라 다름).");

    return counts[1][0] == ROUNDS ? 0 : 1;
}
