#include "city_bitmask.h"
#include "city_target_marks.h"

#include <MinHook.h>
#include <cstring>
#include <mutex>

namespace s8::pungun::cities {
namespace {
using Ptr = std::uintptr_t;
using Marks = std::int32_t*;
using Collect = Ptr (*)(Ptr, Ptr, Ptr, Ptr, Ptr, Ptr, Marks, Ptr);
using Copy = int (*)(Marks);
using Read = int (*)(unsigned);
using Row = Marks (*)(Marks, Ptr);
using Label = Ptr (*)(Ptr);
using Format = Ptr (*)(int);
Collect original_collect[2]{};
Copy original_copy{};
Read original_read{};
Row original_row[2]{};
Label original_label[2]{};
Format format_label{};
const Ptr* world{};
unsigned last_city{};
TargetDisplay display;
std::mutex display_mutex;

// 두 수집 함수 모두 일곱째 인수를 18AC320에만 전달한다. 같은 도시를 여러 번
// 판정할 때 3을 2로 덮지 않는 규칙과 원래 대상 목록, 반환값은 게임에 맡긴다.
template<unsigned Command>
Ptr collect(Ptr a, Ptr b, Ptr c, Ptr list, Ptr e, Ptr f, Marks marks, Ptr h) {
    TargetWork work(marks);
    const auto result = original_collect[Command](a, b, c, list, e, f, work.marks(), h);
    work.copy_back(marks);

    // 명령 객체의 +ED4 표 바로 다음에 +FA0 목록이 있다. 실행자를 지정하면
    // 별도 임시 표를 만들어 직접 화면에 복사하므로 명령의 캐시는 보존한다.
    const bool cached = reinterpret_cast<Ptr>(marks + TargetWork::base) == list;
    std::lock_guard guard(display_mutex);
    display.select_world(*world);
    display.collect(Command, work, cached ? marks : nullptr);

    return result;
}

int copy_cached(Marks marks) {
    const int result = original_copy(marks);
    std::lock_guard guard(display_mutex);
    display.select_world(*world);
    display.restore(marks);

    return result;
}

int extra(unsigned id) {
    std::lock_guard guard(display_mutex);
    display.select_world(*world);
    return display.read(id, last_city);
}

int read_index(unsigned index) {
    return index < TargetWork::base ? original_read(index) :
        (index < TargetWork::limit ? extra(index + 1) : 0);
}

// 두 명령은 공통 조회를 거치지 않고 행과 문구를 각각 직접 만든다.
template<unsigned Command>
Marks row(Marks out, Ptr city) {
    const auto id = *reinterpret_cast<const std::uint8_t*>(city + 8);
    auto* result = original_row[Command](out, city);
    if (id > TargetWork::base) result[1] = extra(id);

    return result;
}

template<unsigned Command>
Ptr label(Ptr city) {
    const auto id = *reinterpret_cast<const std::uint8_t*>(city + 8);
    return id > TargetWork::base ? format_label(extra(id)) : original_label[Command](city);
}
} // namespace

void reset_target_marks() {
    std::lock_guard guard(display_mutex);
    display = {};
}

bool install_target_marks(Ptr module, std::size_t count, const Log& log) {
    if (!count) return true;
    if (count > TargetWork::limit - TargetWork::base) return false;

    world = reinterpret_cast<const Ptr*>(module + CITY_WORLD_POINTER_RVA);
    last_city = TargetWork::base + static_cast<unsigned>(count);
    format_label = reinterpret_cast<Format>(module + 0x62A080);

    struct Hook {
        Ptr rva;
        void* replacement;
        void** original;
        std::array<unsigned char, 5> expected;
    };

    const auto hook = [](Ptr rva, auto replacement, auto& original, std::array<unsigned char, 5> bytes) {
        return Hook{rva, reinterpret_cast<void*>(replacement), reinterpret_cast<void**>(&original), bytes};
    };

    const Hook hooks[] = {
        hook(0x18AD640, &collect<0>, original_collect[0], {0x4C,0x89,0x4C,0x24,0x20}),
        hook(0x18AD330, &collect<1>, original_collect[1], {0x4C,0x89,0x4C,0x24,0x20}),
        hook(0x1B062E0, &copy_cached, original_copy, {0x0F,0x10,0x01,0x48,0x8B}),
        hook(0x1AFD840, &read_index, original_read, {0x48,0x8B,0x15,0x81,0xB3}),
        hook(0x1AFE620, &row<0>, original_row[0], {0x44,0x0F,0xB6,0x42,0x08}),
        hook(0x1AFE670, &label<0>, original_label[0], {0x0F,0xB6,0x51,0x08,0x48}),
        hook(0x1AFE6B0, &row<1>, original_row[1], {0x44,0x0F,0xB6,0x42,0x08}),
        hook(0x1AFE700, &label<1>, original_label[1], {0x0F,0xB6,0x51,0x08,0x48}),
    };

    const auto init = MH_Initialize();
    if (init != MH_OK && init != MH_ERROR_ALREADY_INITIALIZED) {
        log("평정 공작 초기화 실패 " + std::string(MH_StatusToString(init)));
        return false;
    }

    std::size_t created = 0;
    const auto rollback = [&] {
        while (created) {
            const auto status = MH_RemoveHook(reinterpret_cast<void*>(module + hooks[--created].rva));
            if (status != MH_OK) log("평정 공작 복원 실패 " + std::string(MH_StatusToString(status)));
        }
    };

    for (const auto& item : hooks) {
        auto* site = reinterpret_cast<void*>(module + item.rva);
        if (std::memcmp(site, item.expected.data(), item.expected.size()) != 0) {
            log("평정 공작 원본 불일치 " + std::to_string(item.rva));
            rollback();
            return false;
        }

        const auto status = MH_CreateHook(site, item.replacement, item.original);
        if (status != MH_OK) {
            log("평정 공작 설치 실패 " + std::to_string(item.rva) + " " + MH_StatusToString(status));
            rollback();
            return false;
        }

        ++created;
    }

    for (const auto& item : hooks) {
        const auto status = MH_EnableHook(reinterpret_cast<void*>(module + item.rva));
        if (status != MH_OK) {
            log("평정 공작 활성화 실패 " + std::to_string(item.rva) + " " + MH_StatusToString(status));
            rollback();
            return false;
        }
    }

    log("평정 공작 대상 표시 확장 완료 " + std::to_string(last_city) + "개 도시");
    return true;
}
} // namespace s8::pungun::cities
