#include "city_expansion.h"
#include "mid_hook.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <TlHelp32.h>

#include <array>
#include <atomic>
#include <cstring>
#include <string>
#include <vector>

namespace s8::pungun::cities {

bool code_unpacked(std::uintptr_t address) {
    constexpr DWORD EXECUTABLE = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    MEMORY_BASIC_INFORMATION page{};
    return VirtualQuery(reinterpret_cast<const void*>(address), &page, sizeof(page)) && (page.Protect & EXECUTABLE);
}

bool write_code(std::uintptr_t address, const void* bytes, std::size_t size) {
    // 이 함수는 풍운의 DLL 마다 따로 들어 있고 설치 스레드도 따로다. 둘이 같은 쪽을 동시에 고치면 먼저 끝난 쪽이
    // 쓰기 허용을 거둔 자리에 다른 쪽이 쓰다 튕긴다. 프로세스 안에서 이름이 같은 잠금으로 한 번에 하나만 쓴다.
    static const HANDLE turn = CreateMutexW(nullptr, FALSE,
        (L"Local\\S8.Pungun.CodeWrite." + std::to_wstring(GetCurrentProcessId())).c_str());
    WaitForSingleObject(turn, INFINITE);
    DWORD old = 0;
    auto* target = reinterpret_cast<void*>(address);
    const bool writable = VirtualProtect(target, size, PAGE_EXECUTE_READWRITE, &old) != FALSE;

    if (writable) {
        std::memcpy(target, bytes, size);
        DWORD ignored = 0;
        VirtualProtect(target, size, old, &ignored);
        FlushInstructionCache(GetCurrentProcess(), target, size);
    }

    ReleaseMutex(turn);
    return writable;
}

// 게임 모듈에서 ±2GB 안의 실행 가능한 쪽을 받는다(rel32 점프로 닿아야 한다).
std::uint8_t* allocate_near(std::uintptr_t module, std::size_t size) {
    // 매니저의 모듈 감시가 이 쪽의 주인을 이 모듈 자료에 남은 주소로 찾는다(읽는 코드는 없다).
    static volatile std::uintptr_t made[256];
    static std::atomic<std::size_t> made_count{0};
    constexpr std::uintptr_t STEP = 0x10000;

    for (std::uintptr_t offset = STEP; offset < 0x7FF00000; offset += STEP) {
        if (module <= offset)
            break;
        if (void* page = VirtualAlloc(reinterpret_cast<void*>(module - offset), size, MEM_RESERVE | MEM_COMMIT,
                PAGE_EXECUTE_READWRITE)) {
            made[made_count++ % std::size(made)] = reinterpret_cast<std::uintptr_t>(page);
            return static_cast<std::uint8_t*>(page);
        }
    }

    return nullptr;
}

namespace {

enum class TableKind { Slot, End };

struct TableSite {
    std::uint32_t rva;
    std::uint32_t original;
    TableKind kind;
};

struct BoundSite {
    std::uint32_t rva;
    std::uint8_t original;
};

enum class SiteGroup { Map, Force, Minimap };

struct ValueSite {
    std::uint32_t rva;
    std::uint8_t size;
    std::uint32_t original;
    std::uint32_t one_extra; // 도시를 하나 더할 때 값
    std::uint8_t step;       // 도시가 하나 늘 때마다 더하는 값(0: 고정 변위)
    SiteGroup group;
};

#include "city_tables.inl"

// 게임 판 1.0.1.17109 주소.
constexpr std::uint32_t ROOT_SIZE = EXPANDED_CITY_TABLE_OFFSET;
// mov edx, 0x3C21770 의 즉값 자리: 할당(16A6FD6), 소멸자의 해제(584649), 예외 정리의 해제(1F8658B).
constexpr std::array<std::uintptr_t, 3> ROOT_SIZE_SITES{0x16A6FD7, 0x58464A, 0x1F8658C};

// 늘린 꼬리: 새 도시 표(TABLE_CAPACITY 칸)를 둔다.
constexpr std::uint32_t TAIL_OFFSET = ROOT_SIZE;
constexpr std::uint32_t TAIL_SIZE = 0x1000;
constexpr int TABLE_CAPACITY = 96;
constexpr std::uint32_t OLD_TABLE_OFFSET = 0x546808;
constexpr int ORIGINAL_SLOTS = 52; // 0번 칸 포함, 1~51번 도시

// The editor owns the entire 50-byte city selection block, including its bounds
// and table displacement. Keep it intact so enabling/disabling the editor works.
constexpr std::uintptr_t SELECT_CITY = 0x1980F70, SELECT_CITY_DONE = 0x1980FA2;

constexpr std::array<std::uint8_t, SELECT_CITY_DONE - SELECT_CITY> SELECT_CITY_BYTES{
    0x0F,0xB6,0x4F,0x08,0x48,0x8B,0x15,0x4D,0x7C,0x51,0x01,0x84,0xC9,0x74,0x1A,0x8D,
    0x41,0xFF,0x3C,0x32,0x77,0x13,0x0F,0xB6,0xC1,0x48,0x83,0xF8,0x34,0x73,0x2F,0x48,
    0x8B,0x84,0xC2,0x08,0x68,0x54,0x00,0xEB,0x02,0x33,0xC0,0x48,0x89,0x82,0xE0,0x69,0x21,0x00};

std::uintptr_t selection_module = 0;
int selection_slots = 0;

void select_expanded_city(Registers& regs) {
    if (std::memcmp(reinterpret_cast<const void*>(selection_module + SELECT_CITY),
            SELECT_CITY_BYTES.data(), SELECT_CITY_BYTES.size()) != 0)
        return; // The editor supplies its own selection. Replay the original call into it.

    auto city = reinterpret_cast<void*>(regs.rdi);
    using IsValid = bool (*)(void*);
    const auto vtable = *reinterpret_cast<const std::uintptr_t*>(city);
    if ((*reinterpret_cast<const IsValid*>(vtable + 0x48))(city)) {
        const auto id = *reinterpret_cast<const std::uint8_t*>(regs.rdi + 8);
        const auto world = *reinterpret_cast<const std::uintptr_t*>(selection_module + CITY_WORLD_POINTER_RVA);
        const auto table = reinterpret_cast<void* const*>(world + TAIL_OFFSET);
        *reinterpret_cast<void**>(world + 0x2169E0) = id && id < selection_slots ? table[id] : nullptr;
    }

    reinterpret_cast<BranchFrame&>(regs).continuation = selection_module + SELECT_CITY_DONE;
}

constexpr std::uintptr_t VALIDITY_BOUND_RVA = 0x1704947; // cmp al, 0x32 (CityData 유효 검사)
// 등록무장 배치: 짝(0x34) 없이 홀로 있는 「번호-1 <= 50」 검사라 생성 표에서 빠졌다.
// 1C5A3D3: 고른 도시로 장수를 옮기는 부분(1C5A300). 1C61498: 배치된 장수 세기(1C61370).
// 1C5E9D6(다시 열 때 고른 도시 강조)은 그 뒤 1654320 의 52칸 스택 표를 읽으므로 넓히지 않는다.
constexpr std::array<std::uintptr_t, 2> PLACEMENT_BOUND_RVAS{0x1C5A3D3, 0x1C61498};
constexpr std::uintptr_t SAVE_WRITE_COUNT_RVA = 0x16CDB03; // mov dword [rsp+0x20], 0x34 의 즉값
constexpr std::uintptr_t SAVE_READ_COUNT_RVA = 0x16D0E33;  // mov dword [rbp+0x28], 0x34 의 즉값

constexpr std::uintptr_t ALLOCATOR_OWNER_RVA = 0x14ED0; // 반환값 +0x28 이 뿌리를 받은 할당기
constexpr std::uintptr_t CITY_CONSTRUCTOR_RVA = 0x170D470;
constexpr std::size_t CITY_SIZE = 0x2A0;
constexpr std::uint32_t ALLOCATION_TAG = 0x37;

template<typename T>
T read(std::uintptr_t address) {
    T value{};
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(T));
    return value;
}

// 다른 스레드를 모두 멈춘다. 멈춘 스레드는 명령 경계에 서 있으므로, 즉값·변위만 바꾸는 고치기는
// 다시 돌 때 새 명령으로 읽힌다.
class OtherThreadsPaused {
public:
    OtherThreadsPaused() {
        const DWORD self = GetCurrentThreadId();
        const DWORD process = GetCurrentProcessId();
        const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
            return;

        THREADENTRY32 entry{sizeof(entry)};
        for (BOOL more = Thread32First(snapshot, &entry); more; more = Thread32Next(snapshot, &entry)) {
            if (entry.th32OwnerProcessID != process || entry.th32ThreadID == self)
                continue;

            const HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, entry.th32ThreadID);
            if (!thread)
                continue;

            if (SuspendThread(thread) == static_cast<DWORD>(-1)) {
                CloseHandle(thread);
                continue;
            }

            threads_.push_back(thread);
        }

        CloseHandle(snapshot);
    }

    ~OtherThreadsPaused() {
        for (const HANDLE thread : threads_) {
            ResumeThread(thread);
            CloseHandle(thread);
        }
    }

    OtherThreadsPaused(const OtherThreadsPaused&) = delete;
    OtherThreadsPaused& operator=(const OtherThreadsPaused&) = delete;

    std::size_t count() const { return threads_.size(); }

private:
    std::vector<HANDLE> threads_;
};

void* allocate_game_memory(std::uintptr_t module, std::size_t size) {
    struct Tag {
        std::uint32_t kind;
        std::uint32_t padding;
        std::uint64_t zero;
    };

    using OwnerFn = std::uintptr_t (*)();
    using AllocateFn = void* (*)(void*, std::size_t, Tag*);
    const std::uintptr_t owner = reinterpret_cast<OwnerFn>(module + ALLOCATOR_OWNER_RVA)();
    void* allocator = read<void*>(owner + 0x28);
    const auto table = read<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(allocator));
    Tag tag{ALLOCATION_TAG, 0, 0};

    return reinterpret_cast<AllocateFn>(read<std::uintptr_t>(table + 0x28))(allocator, size, &tag);
}

class CodeWriter {
public:
    explicit CodeWriter(std::uint8_t* at) : at_(at) {}

    CodeWriter& bytes(std::initializer_list<std::uint8_t> list) {
        for (const std::uint8_t value : list)
            *at_++ = value;
        return *this;
    }

    CodeWriter& u32(std::uint32_t value) {
        std::memcpy(at_, &value, 4);
        at_ += 4;
        return *this;
    }

    CodeWriter& u64(std::uint64_t value) {
        std::memcpy(at_, &value, 8);
        at_ += 8;
        return *this;
    }

    // call [rip+2]; jmp +8; dq target — 레지스터를 건드리지 않는 절대 호출.
    CodeWriter& call(std::uintptr_t target) { return bytes({0xFF, 0x15, 2, 0, 0, 0, 0xEB, 8}).u64(target); }

    // jmp [rip+0]; dq target
    CodeWriter& jump(std::uintptr_t target) { return bytes({0xFF, 0x25, 0, 0, 0, 0}).u64(target); }

private:
    std::uint8_t* at_;
};

std::array<std::uint8_t, 5> rel32_jump(std::uintptr_t from, std::uintptr_t to) {
    const auto delta = static_cast<std::int32_t>(static_cast<std::intptr_t>(to) - static_cast<std::intptr_t>(from + 5));
    std::array<std::uint8_t, 5> code{0xE9};
    std::memcpy(code.data() + 1, &delta, 4);

    return code;
}

// 달 처리 1BD3EC0 의 스택 표(51행×120칸 u16, rbp+0x20)를 17471A0 이 도시 번호로 검사 없이 채운다.
// 더한 도시의 행이 표 끝의 스택 쿠키를 덮어 0xC0000409 로 끝났다. 표를 전역 버퍼로 옮긴다.
constexpr std::uintptr_t PAIR_FILL_RVA = 0x1BD41BA;   // memset + 17471A0 호출(26바이트)
constexpr std::uintptr_t PAIR_FILL_BACK_RVA = 0x1BD41D4;
constexpr std::uintptr_t PAIR_READ_RVA = 0x1BD42F4;   // movzx esi, word [rsp+rcx*2+0x2E] (유일한 읽기)
constexpr std::uintptr_t PAIR_READ_BACK_RVA = 0x1BD42F9;
constexpr std::uintptr_t MEMSET_RVA = 0x124E4C0;
constexpr std::uintptr_t PAIR_BUILD_RVA = 0x17471A0;
constexpr std::array<std::uint8_t, 26> PAIR_FILL_BYTES{0x33, 0xD2, 0x41, 0xB8, 0xD0, 0x2F, 0x00, 0x00, 0x48, 0x8D,
    0x4D, 0x20, 0xE8, 0xF5, 0xA2, 0x67, 0xFF, 0x48, 0x8D, 0x4D, 0x20, 0xE8, 0xCC, 0x2F, 0xB7, 0xFF};
constexpr std::array<std::uint8_t, 5> PAIR_READ_BYTES{0x0F, 0xB7, 0x74, 0x4C, 0x2E};
constexpr std::uint32_t PAIR_ROW_BYTES = 120 * 2;
constexpr std::uint32_t PAIR_READ_BIAS = 0xF2; // 원래 [rsp+0x2E] 와 표 시작 [rbp+0x20] 의 차

bool pair_table_matches(std::uintptr_t module) {
    return std::memcmp(reinterpret_cast<const void*>(module + PAIR_FILL_RVA), PAIR_FILL_BYTES.data(),
               PAIR_FILL_BYTES.size()) == 0
        && std::memcmp(reinterpret_cast<const void*>(module + PAIR_READ_RVA), PAIR_READ_BYTES.data(),
               PAIR_READ_BYTES.size()) == 0;
}

// 우회 코드를 만들어 둔다(아직 잇지 않는다). 실패하면 nullptr.
std::uint8_t* prepare_pair_table(std::uintptr_t module, int rows) {
    const std::uint32_t size = static_cast<std::uint32_t>(rows) * PAIR_ROW_BYTES;
    std::uint8_t* page = allocate_near(module, 0x1000 + size);
    if (!page)
        return nullptr;

    const auto buffer = reinterpret_cast<std::uintptr_t>(page + 0x1000);
    CodeWriter fill(page);
    fill.bytes({0x31, 0xD2})                       // xor edx, edx
        .bytes({0x41, 0xB8}).u32(size)             // mov r8d, size
        .bytes({0x48, 0xB9}).u64(buffer)           // mov rcx, buffer
        .call(module + MEMSET_RVA)
        .bytes({0x48, 0xB9}).u64(buffer)           // mov rcx, buffer
        .call(module + PAIR_BUILD_RVA)
        .jump(module + PAIR_FILL_BACK_RVA);
    CodeWriter read(page + 0x80);
    read.bytes({0x48, 0xB8}).u64(buffer - PAIR_READ_BIAS) // mov rax, buffer - 0xF2 (rax 는 여기서 죽은 값)
        .bytes({0x0F, 0xB7, 0x34, 0x48})                  // movzx esi, word [rax+rcx*2]
        .jump(module + PAIR_READ_BACK_RVA);

    return page;
}

bool hook_pair_table(std::uintptr_t module, std::uint8_t* page) {
    std::array<std::uint8_t, 26> fill{};
    fill.fill(0x90);
    const auto to_fill = rel32_jump(module + PAIR_FILL_RVA, reinterpret_cast<std::uintptr_t>(page));
    std::memcpy(fill.data(), to_fill.data(), to_fill.size());
    const auto to_read = rel32_jump(module + PAIR_READ_RVA, reinterpret_cast<std::uintptr_t>(page + 0x80));

    return write_code(module + PAIR_FILL_RVA, fill.data(), fill.size())
        && write_code(module + PAIR_READ_RVA, to_read.data(), to_read.size());
}

std::uint32_t read_value(std::uintptr_t address, std::uint8_t size) {
    return size == 1 ? read<std::uint8_t>(address) : read<std::uint32_t>(address);
}

bool write_value(std::uintptr_t address, std::uint8_t size, std::uint32_t value) {
    return write_code(address, &value, size); // 작은 끝 순서라 앞 size 바이트가 그 값이다
}

// AI 수송 목적지 고르기(1458B10)와 1450A90 은 도시별 정수 52칸을 스택에 두고 번호를 검사하지 않는다.
// 53·54번은 쿠키를, 63번은 부른 쪽의 r14(수송 출발 도시)를 덮었다. 배열 위에는 쿠키뿐이라 스택 틀을 넓힌다.
// 매니저가 1458B10 의 첫 16바이트를 견주므로 변위의 아래 바이트가 그대로 남는 0x100 만큼만 넓힌다.
constexpr std::int32_t STACK_GROWTH = 0x100;
constexpr std::int32_t MAP_STATE_SIZE = 0x790;  // 중간 지도 상태의 원래 크기
constexpr std::int32_t MAP_STOCK_BYTES = 68 * 4; // 옮긴 배열 하나(0~67번 도시)

struct StackSite {
    std::uint32_t rva;
    std::uint8_t size; // 4 는 명령의 변위·즉값과 쿠키 자리, 2 는 되감기 정보(.xdata), 1 은 칸 수
    std::int32_t original;
    std::int32_t growth;
};

constexpr StackSite STACK_SITES[] = {
    {0x1458B1F, 4, -0x158, -STACK_GROWTH}, // lea rbp, [rax-0x158]
    {0x1458B26, 4, 0x230, STACK_GROWTH},   // sub rsp, 0x230
    {0x1458B4F, 4, 0x110, STACK_GROWTH},   // 쿠키 쓰기
    {0x145937A, 4, 0x110, STACK_GROWTH},   // 쿠키 읽기
    {0x145938A, 4, 0x230, STACK_GROWTH},   // lea r11, [rsp+0x230]
    {0x2B0736E, 2, 0x22, STACK_GROWTH / 16}, // xmm6
    {0x2B07372, 2, 0x4F, STACK_GROWTH / 8},  // rdi
    {0x2B07376, 2, 0x4E, STACK_GROWTH / 8},  // rsi
    {0x2B0737A, 2, 0x4D, STACK_GROWTH / 8},  // rbx
    {0x2B0737E, 2, 0x46, STACK_GROWTH / 8},  // 틀 크기
    {0x2B07394, 4, 0x212, STACK_GROWTH},     // 쿠키 자리

    {0x1450A9F, 4, -0x108, -STACK_GROWTH},
    {0x1450AA6, 4, 0x1E0, STACK_GROWTH},
    {0x1450ACB, 4, 0xD0, STACK_GROWTH},
    {0x1451515, 4, 0xD0, STACK_GROWTH},
    {0x1451525, 4, 0x1E0, STACK_GROWTH},
    {0x2B066C6, 2, 0x45, STACK_GROWTH / 8},
    {0x2B066CA, 2, 0x44, STACK_GROWTH / 8},
    {0x2B066CE, 2, 0x42, STACK_GROWTH / 8},
    {0x2B066D2, 2, 0x3C, STACK_GROWTH / 8},
    {0x2B066E8, 4, 0x1D2, STACK_GROWTH},

    // 177E620 은 조건에 맞는 도시를 52곳까지만 담고, 넘으면 예외를 던져 달 처리가 끝났다.
    {0x177E630, 4, 0x1C0, STACK_GROWTH},
    {0x177E6F7, 4, 0x1F0, STACK_GROWTH},
    {0x177E76F, 4, 0x218, STACK_GROWTH},
    {0x177E776, 4, 0x210, STACK_GROWTH},
    {0x177E8C3, 4, 0x1F0, STACK_GROWTH},
    {0x177E8CB, 4, 0x1F8, STACK_GROWTH},
    {0x177E8D2, 4, 0x1C0, STACK_GROWTH},
    {0x177E739, 1, 0x34, STACK_GROWTH / 8}, // 칸 수 검사
    {0x177E7FF, 1, 0x34, STACK_GROWTH / 8},
    {0x177E80E, 1, 0x34, STACK_GROWTH / 8},
    {0x177E818, 1, 0x34, STACK_GROWTH / 8},
    {0x177E82C, 1, 0x34, STACK_GROWTH / 8},
    {0x177E854, 1, 0x34, STACK_GROWTH / 8},
    {0x2B475EA, 2, 0x3E, STACK_GROWTH / 8},
    {0x2B475EE, 2, 0x3F, STACK_GROWTH / 8},
    {0x2B475F2, 2, 0x38, STACK_GROWTH / 8},
    // 월 처리의 51비트 도시 묶음: 받는 쪽(13197E0)은 1~51번 도시만 보므로, 그 밖의 도시는 예외 대신 건너뛴다.
    {0x1C74D82, 4, 0x1352, 0x1C - 0x1352},
    {0x1C75142, 4, 0xF98, 0x1C - 0xF98},
    {0x1C753D4, 4, 0xCFA, 0x1C - 0xCFA},
    {0x1C74133, 4, 0x2EE, 0x18 - 0x2EE},
    {0x1C74234, 4, 0x1E7, 0x18 - 0x1E7},
    {0x13356F8, 1, 0x32, 0x19 - 0x32},
    // 1309090 의 도시→세력 51칸 표: 52번 이후 도시에 있는 세력은 표에 넣지 않는다(읽는 쪽은 city_bitmask.cpp 가 막는다).
    {0x13091AA, 4, 0x36A, 0x28 - 0x36A},

    // 1653AA0 은 지도 간판의 도시를 한 번씩만 모으려고 도시별 정수 51칸을 스택에 두고 번호를 검사하지 않는다.
    // 연합 지도는 세력마다 군주가 있는 도시를 모으므로, 군주가 64번 도시에 있으면 부른 쪽 rbp 가 깨져 튕겼다(이슈 48·49).
    {0x1653AAB, 4, 0x110, STACK_GROWTH}, // sub rsp, 0x110
    {0x1653ABD, 4, 0x100, STACK_GROWTH}, // 쿠키 쓰기
    {0x1653AD9, 4, 0xCC, STACK_GROWTH},  // 배열 지우기 크기
    {0x1653B11, 4, 0x150, STACK_GROWTH}, // rdi 저장
    {0x1653BC6, 4, 0x150, STACK_GROWTH}, // rdi 되읽기
    {0x1653BCE, 4, 0x100, STACK_GROWTH}, // 쿠키 읽기
    {0x1653BDD, 4, 0x110, STACK_GROWTH}, // add rsp, 0x110
    {0x2B2CB9A, 2, 0x22, STACK_GROWTH / 8}, // 되감기: 틀 크기
    {0x2B2CBAC, 4, 0x100, STACK_GROWTH},    // 쿠키 자리
    {0x2B2CBB6, 2, 0x2A, STACK_GROWTH / 8}, // rdi

    // 1C3BC10 은 도시마다 태수(+0x98)를 다시 정하며 16바이트 52칸 배열 둘(rsp+0x60, rbp+0x2A0)을 도시 번호로 읽는다.
    // 58번 도시가 칸 밖 스택 값을 주소로 읽어 튕겼다(이슈 39, 12-15). 두 배열을 68칸으로 넓힌다:
    // 틀을 0x200 키우고 rbp 는 rsp+0x100 그대로, 둘째 배열은 0x100, 쿠키는 0x200 위로 옮긴다.
    {0x1C3BC1F, 4, -0x618, -0x200}, // lea rbp, [rax-0x618]
    {0x1C3BC26, 4, 0x6F0, 0x200},   // sub rsp, 0x6F0
    {0x1C3BC4C, 4, 0x5E0, 0x200},   // 쿠키 쓰기
    {0x1C3BCD0, 1, 0x24, 0x10},     // 첫째 배열 생성 칸 수(lea r8d, [rdx+0x24])
    {0x1C3BCD4, 4, 0x2A0, 0x100},   // 둘째 배열 생성 자리
    {0x1C3BCF2, 1, 0x24, 0x10},
    {0x1C3BE14, 4, 0x298, 0x100},   // 둘째 배열 읽기
    {0x1C3BF5B, 4, 0x298, 0x100},
    {0x1C3C02E, 4, 0x298, 0x100},
    {0x1C3C0BD, 1, 0x24, 0x10},     // 배열 지우기 칸 수
    {0x1C3C0D8, 1, 0x24, 0x10},
    {0x1C3C0DC, 4, 0x2A0, 0x100},
    {0x1C3C0E8, 4, 0x5E0, 0x200},   // 쿠키 읽기
    {0x1C3C0F8, 4, 0x6F0, 0x200},   // lea r11, [rsp+0x6F0]
    {0x2BB7482, 2, 0xE6, 0x200 / 8}, // 되감기: rdi
    {0x2BB7486, 2, 0xE5, 0x200 / 8}, // rsi
    {0x2BB748A, 2, 0xE4, 0x200 / 8}, // rbx
    {0x2BB748E, 2, 0xDE, 0x200 / 8}, // 틀 크기
    {0x1F9D7E1, 1, 0x34, 0x10},     // 예외 때 둘째 배열 지우는 조각: 칸 수
    {0x1F9D7ED, 4, 0x3A0, 0x100},   // 그 자리(rsp 기준)
    {0x1F9D80E, 1, 0x34, 0x10},     // 첫째 배열 지우는 조각: 칸 수

    // 중간 지도 상태(MiddleMapInfoState, 0x790 바이트)는 신무장 세력(번호 101 이상)이 가진 도시의 금·군량·병사를
    // 객체 끝의 51칸 배열 셋에 적어 두고, 지도를 닫을 때 되돌린다. 53번 도시부터 객체 뒤 힙을 덮어 튕겼다(이슈 67).
    // 객체를 늘려 배열을 68칸(MAP_STOCK_BYTES)씩 뒤로 옮긴다. +0x524 는 켬 표시로도 쓰여 그 읽기·쓰기는 두어야 한다.
    {0x32EC5, 4, MAP_STATE_SIZE, 3 * MAP_STOCK_BYTES},  // 할당 크기
    {0x744340, 4, MAP_STATE_SIZE, 3 * MAP_STOCK_BYTES}, // 소멸자의 해제 크기
    {0x32F67, 4, 0x34, 0x10},                           // 0 채우기: 도시 번호 끝
    {0x32FA6, 1, 0x33, MAP_STOCK_BYTES / 4 - 0x33},     // 0 채우기: 배열 사이 칸 수
    {0x32FAE, 4, 0x524, MAP_STATE_SIZE - 0x524},        // 0 채우기: 첫 배열 자리
    {0x1D0176B, 4, 0x524, MAP_STATE_SIZE - 0x524},      // 적기: 금
    {0x1D0177D, 4, 0x5F0, MAP_STATE_SIZE + MAP_STOCK_BYTES - 0x5F0},     // 적기: 군량
    {0x1D0178F, 4, 0x6BC, MAP_STATE_SIZE + 2 * MAP_STOCK_BYTES - 0x6BC}, // 적기: 병사
    {0x1D014CA, 4, 0x524, MAP_STATE_SIZE - 0x524},      // 되돌리기: 금
    {0x1D014DF, 4, 0x5F0, MAP_STATE_SIZE + MAP_STOCK_BYTES - 0x5F0},     // 되돌리기: 군량
    {0x1D014F4, 4, 0x6BC, MAP_STATE_SIZE + 2 * MAP_STOCK_BYTES - 0x6BC}, // 되돌리기: 병사
};

// 세력(ForceData)의 도시별 배열 둘. +0x214 배열은 52번 자리(+0x248)부터 다른 칸이 쓰므로,
// 그 배열을 읽는 1C79829 를 우회해 더한 도시면 건너뛴다(+0x24E 배열은 +0x284 앞 빈틈까지 두 칸 여유).
constexpr std::uintptr_t FORCE_ARRAY_READ_RVA = 0x1C79829;  // cmp byte [r12+r14+0x214], 0 (r12 = 도시 번호)
constexpr std::uintptr_t FORCE_ARRAY_BACK_RVA = 0x1C79832;  // je 1C798FE
constexpr std::uintptr_t FORCE_ARRAY_SKIP_RVA = 0x1C798FE;
constexpr std::array<std::uint8_t, 9> FORCE_ARRAY_BYTES{0x43, 0x80, 0xBC, 0x34, 0x14, 0x02, 0x00, 0x00, 0x00};
constexpr int FORCE_ARRAY_EXTRA_LIMIT = 44; // 세력 배열은 경계를 막아(capped) 넘는 도시를 뺀다

// 작은 지도 간판 좌표표(2C113B0, 칸마다 x·y·너비·높이 int32)를 읽는 lea rcx,[rip+…] 의 변위 자리.
constexpr std::uintptr_t SIGNBOARD_TABLE_LEA_RVA = 0x134D369;
constexpr std::uintptr_t SIGNBOARD_TABLE_RVA = 0x2C113B0;
constexpr int SIGNBOARD_TABLE_ROWS = 54; // 시험에서 옮긴 줄 수(52번 줄은 덮어씀)
// 간판 부품 생성자의 꼬리(mov rax,rbx; add rsp,0x20; pop rbx; ret). 옮긴 배열(+0x378)의 더한 칸을 비운다.
constexpr std::uintptr_t SIGNBOARD_CTOR_TAIL_RVA = 0x134B384;
constexpr std::array<std::uint8_t, 9> SIGNBOARD_CTOR_TAIL_BYTES{0x48, 0x8B, 0xC3, 0x48, 0x83, 0xC4, 0x20, 0x5B, 0xC3};
constexpr std::uint32_t SIGNBOARD_ARRAY_OFFSET = 0x378;

std::string hex(std::uintptr_t value) {
    char text[24]{};
    std::snprintf(text, sizeof(text), "%llX", static_cast<unsigned long long>(value));
    return text;
}

bool bytes_match(std::uintptr_t address, const std::uint8_t* expected, std::size_t size) {
    return std::memcmp(reinterpret_cast<const void*>(address), expected, size) == 0;
}

// 세력 배열 우회와 작은 지도 간판(좌표표·생성자 꼬리)을 쪽 하나에 만들어 둔다(아직 잇지 않는다).
struct SidePage {
    std::uint8_t* force_cave = nullptr;
    std::uint8_t* signboard_table = nullptr;
    std::uint8_t* signboard_tail = nullptr;
};

SidePage prepare_side_page(std::uintptr_t module, const std::vector<Signboard>& signboards) {
    const int extra = static_cast<int>(signboards.size());
    const int rows = (std::max)(SIGNBOARD_TABLE_ROWS, ORIGINAL_SLOTS + extra);
    std::uint8_t* page = allocate_near(module, 0x1000);
    if (!page)
        return {};

    SidePage side{page, page + 0x100, page + 0x100 + rows * 16};

    CodeWriter force(side.force_cave);
    force.bytes({0x49, 0x83, 0xFC, static_cast<std::uint8_t>(ORIGINAL_SLOTS)}) // cmp r12, 52
        .bytes({0x73, static_cast<std::uint8_t>(FORCE_ARRAY_BYTES.size() + 14)}); // jae 건너뛰기
    std::memcpy(side.force_cave + 6, FORCE_ARRAY_BYTES.data(), FORCE_ARRAY_BYTES.size());
    CodeWriter(side.force_cave + 6 + FORCE_ARRAY_BYTES.size())
        .jump(module + FORCE_ARRAY_BACK_RVA)  // 비교 결과(플래그)를 그대로 들고 원래 je 로
        .jump(module + FORCE_ARRAY_SKIP_RVA);

    std::memcpy(side.signboard_table, reinterpret_cast<const void*>(module + SIGNBOARD_TABLE_RVA),
        SIGNBOARD_TABLE_ROWS * 16);
    for (int index = 0; index < extra; ++index)
        std::memcpy(side.signboard_table + (ORIGINAL_SLOTS + index) * 16, signboards[index].data(), 16);

    CodeWriter tail(side.signboard_tail);
    for (int index = 0; index < extra; ++index) // mov qword [rbx+칸], 0
        tail.bytes({0x48, 0xC7, 0x83}).u32(SIGNBOARD_ARRAY_OFFSET + (ORIGINAL_SLOTS + index) * 8).u32(0);
    tail.bytes({0x48, 0x8B, 0xC3, 0x48, 0x83, 0xC4, 0x20, 0x5B, 0xC3});

    return side;
}

bool jump_with_padding(std::uintptr_t from, std::uintptr_t to, std::size_t length) {
    std::array<std::uint8_t, 16> code{};
    code.fill(0x90);
    const auto jump = rel32_jump(from, to);
    std::memcpy(code.data(), jump.data(), jump.size());

    return write_code(from, code.data(), length);
}

#include "city_facilities.inl"

bool hook_side_page(std::uintptr_t module, const SidePage& side) {
    const std::uintptr_t lea = module + SIGNBOARD_TABLE_LEA_RVA;
    const auto displacement = static_cast<std::int32_t>(
        reinterpret_cast<std::intptr_t>(side.signboard_table) - static_cast<std::intptr_t>(lea + 7));
    return jump_with_padding(module + FORCE_ARRAY_READ_RVA, reinterpret_cast<std::uintptr_t>(side.force_cave),
               FORCE_ARRAY_BYTES.size())
        && jump_with_padding(module + SIGNBOARD_CTOR_TAIL_RVA, reinterpret_cast<std::uintptr_t>(side.signboard_tail),
            SIGNBOARD_CTOR_TAIL_BYTES.size())
        && write_code(lea + 3, &displacement, sizeof(displacement));
}

bool side_sites_match(std::uintptr_t module) {
    const std::uintptr_t lea = module + SIGNBOARD_TABLE_LEA_RVA;
    return bytes_match(module + FORCE_ARRAY_READ_RVA, FORCE_ARRAY_BYTES.data(), FORCE_ARRAY_BYTES.size())
        && bytes_match(module + SIGNBOARD_CTOR_TAIL_RVA, SIGNBOARD_CTOR_TAIL_BYTES.data(),
            SIGNBOARD_CTOR_TAIL_BYTES.size())
        && read<std::uint8_t>(lea) == 0x48 && read<std::uint16_t>(lea + 1) == 0x0D8D
        && lea + 7 + read<std::int32_t>(lea + 3) == module + SIGNBOARD_TABLE_RVA;
}

// 더한 도시를 다 받을 자리가 없는 저장소는 경계를 여기까지만 넓힌다(넘는 도시는 그 저장소에서 빠진다).
// 비트 묶음(뿌리+0x1E4A10, u64): 번호-1 <= 63 → 64번까지. 1~5칸 낱말 하나뿐이라 65번은 1번 비트와 겹친다.
constexpr std::array<std::uint32_t, 7> BITMASK_BOUNDS{0x16E9159, 0x16E91A4, 0x1C762C4, 0x1C77225, 0x1C814A5, 0x1C8207D,
    0x1C820AE};
constexpr std::uint32_t BITMASK_LIMIT = 0x3F;
// 시나리오 소개 기록의 도시별 바이트(+0x1E~+0x51) 뒤 빈틈 두 칸.
constexpr std::uint32_t SCENARIO_RECORD_BOUND = 0x1C22324;
// 세력 +0x24E 바이트 배열: +0x284 앞 빈틈 두 칸까지만(SiteGroup::Force 의 경계는 원래 값 + 2 까지).
constexpr std::uint32_t GAP_SLOTS = 2;

bool force_side_ready = false; // 세력 곁 배열(force_cities)이 걸렸으면 세력 경계를 끝까지 넓힌다

std::uint32_t capped(std::uint32_t rva, std::uint32_t original, std::uint32_t value, bool force_group) {
    if (force_group && force_side_ready)
        return value;

    for (const std::uint32_t site : BITMASK_BOUNDS)
        if (site == rva)
            return (std::min)(value, BITMASK_LIMIT);
    if (force_group || rva == SCENARIO_RECORD_BOUND)
        return (std::min)(value, original + GAP_SLOTS);

    return value;
}

bool map_enabled = false; // 지도 창 묶음은 지도 칸(city_map)이 걸렸을 때만 켠다

bool applies(SiteGroup group) {
    return group != SiteGroup::Map || map_enabled;
}

} // namespace

bool enlarge_root(std::uintptr_t module, const Log& log) {
    for (const std::uintptr_t site : ROOT_SIZE_SITES) {
        if (read<std::uint8_t>(module + site - 1) != 0xBA || read<std::uint32_t>(module + site) != ROOT_SIZE) {
            log("뿌리 크기 명령이 다릅니다: " + hex(site - 1));
            return false;
        }
    }

    const std::uint32_t enlarged = ROOT_SIZE + TAIL_SIZE;
    for (const std::uintptr_t site : ROOT_SIZE_SITES) {
        if (!write_code(module + site, &enlarged, sizeof(enlarged))) {
            log("뿌리 크기를 쓰지 못했습니다: " + hex(site - 1));
            return false;
        }
    }

    return true;
}

bool open_extra_cities(std::uintptr_t module, const std::vector<Signboard>& signboards, bool with_map,
    const Log& log, std::span<const MidHook> trace_hooks) {
    map_enabled = with_map;
    const int extra_count = static_cast<int>(signboards.size());
    const int count = ORIGINAL_SLOTS + extra_count; // 표 칸 수(0번 포함)
    if (extra_count < 1 || count > TABLE_CAPACITY || extra_count > FORCE_ARRAY_EXTRA_LIMIT) {
        log("더할 도시 수가 범위를 벗어났습니다: " + std::to_string(extra_count));
        return false;
    }

    const auto root = read<std::uintptr_t>(module + CITY_WORLD_POINTER_RVA);
    if (!root)
        return false;

    // 원래 바이트를 모두 먼저 본다. 반쯤 넓힌 상태가 가장 위험하므로 하나라도 다르면 그만둔다.
    int mismatched = 0;
    // 평정 등용 등에서 만드는 장수 목록은 세력 121칸 뒤에 도시별 52칸씩 두 벌이 붙는다.
    // 추가 도시는 다음 목록이나 객체 뒤를 침범하므로 세력별 등록(176C0D9)으로 바로 간다.
    constexpr std::uintptr_t roster_site = 0x176C06E;

    constexpr std::uint8_t roster_original[] = {
        0x80,0xF9,0x01,0x76,0x06,0x48,0x83,0xC6,0x79,0xEB,0x07,0x48,0x81,0xC6,0xAD,0,0,0
    };

    constexpr std::uint8_t roster_patch[] = {
        0x83,0xFE,ORIGINAL_SLOTS, 0x73,0x66, // 도시 번호가 52 이상이면 176C0D9
        0x48,0x83,0xC6,0x79,                 // 첫 목록은 121번부터
        0x80,0xF9,0x01, 0x77,0x04,           // 신분 8·9만 두 번째 목록
        0x48,0x83,0xC6,ORIGINAL_SLOTS
    };

    static_assert(sizeof(roster_patch) == sizeof(roster_original));
    mismatched += !bytes_match(module + roster_site, roster_original, sizeof(roster_original));
    for (const TableSite& site : TABLE_SITES)
        mismatched += read<std::uint32_t>(module + site.rva) != site.original;
    for (const BoundSite& site : BOUND_SITES)
        mismatched += read<std::uint8_t>(module + site.rva) != site.original;
    mismatched += read<std::uint8_t>(module + VALIDITY_BOUND_RVA) != 0x32;
    for (const std::uintptr_t rva : PLACEMENT_BOUND_RVAS)
        mismatched += read<std::uint8_t>(module + rva) != 0x32;
    mismatched += read<std::uint32_t>(module + SAVE_WRITE_COUNT_RVA) != ORIGINAL_SLOTS;
    mismatched += read<std::uint32_t>(module + SAVE_READ_COUNT_RVA) != ORIGINAL_SLOTS;
    mismatched += !pair_table_matches(module);
    for (const StackSite& site : STACK_SITES)
        mismatched += !bytes_match(module + site.rva, reinterpret_cast<const std::uint8_t*>(&site.original), site.size);
    mismatched += !side_sites_match(module);
    for (const ValueSite& site : VALUE_SITES)
        mismatched += applies(site.group) && read_value(module + site.rva, site.size) != site.original;

    if (mismatched) {
        log("원래 바이트가 다른 자리 " + std::to_string(mismatched) + "곳: 도시 확장을 켜지 않았습니다.");
        return false;
    }

    MidHook selection_hook;
    if (!prepare_mid_hook(module, 0x1980F63, {0x48,0x8B,0x07,0x48,0x8B,0xCF},
            select_expanded_city, selection_hook, Replay::original, true)) {
        log("도시 선택 경로가 달라 도시 확장을 켜지 않았습니다.");
        return false;
    }

    // 더할 도시 객체: 게임의 CityData 생성자로 만들고 번호만 넣는다. 세력·장수·이웃은 비운다.
    using ConstructFn = void* (*)(void*);
    std::vector<void*> extras;

    for (int index = 0; index < extra_count; ++index) {
        void* city = allocate_game_memory(module, CITY_SIZE);
        if (!city) {
            log("도시 객체 자리를 받지 못했습니다.");
            return false;
        }

        reinterpret_cast<ConstructFn>(module + CITY_CONSTRUCTOR_RVA)(city);
        *reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(city) + 8)
            = static_cast<std::uint8_t>(ORIGINAL_SLOTS + index);
        extras.push_back(city);
    }

    std::uint8_t* pair_page = prepare_pair_table(module, count);
    if (!pair_page) {
        log("달 처리 표 우회 자리를 받지 못했습니다.");
        return false;
    }

    const SidePage side = prepare_side_page(module, signboards);
    if (!side.force_cave) {
        log("세력 배열·작은 지도 우회 자리를 받지 못했습니다.");
        return false;
    }

    auto* facilities = prepare_facilities(module, log);
    bool facilities_ready = false;
    const std::uintptr_t table = root + TAIL_OFFSET;
    std::size_t trace_installed = 0;
    const std::uint8_t validity = static_cast<std::uint8_t>(count - 2);
    const std::uint32_t save_count = static_cast<std::uint32_t>(count);
    bool written = true;
    std::size_t paused = 0;

    {
        OtherThreadsPaused pause;
        paused = pause.count();
        if (!write_code(module + roster_site, roster_patch, sizeof(roster_patch))) {
            log("평정 장수 목록 경계 적용 실패로 도시 확장을 켜지 않았습니다.");
            return false;
        }

        selection_module = module;
        selection_slots = count;

        std::memset(reinterpret_cast<void*>(table), 0, TAIL_SIZE);
        std::memcpy(reinterpret_cast<void*>(table), reinterpret_cast<const void*>(root + OLD_TABLE_OFFSET),
            ORIGINAL_SLOTS * sizeof(void*));
        for (int index = 0; index < extra_count; ++index)
            reinterpret_cast<void**>(table)[ORIGINAL_SLOTS + index] = extras[index];

        for (const TableSite& site : TABLE_SITES) {
            const std::int32_t value = site.kind == TableKind::End
                ? static_cast<std::int32_t>(TAIL_OFFSET + count * sizeof(void*))
                : static_cast<std::int32_t>(TAIL_OFFSET + (site.original - OLD_TABLE_OFFSET));
            written = write_code(module + site.rva, &value, sizeof(value)) && written;
        }

        for (const BoundSite& site : BOUND_SITES) {
            const auto value = static_cast<std::uint8_t>(
                capped(site.rva, site.original, site.original == 0x32 ? count - 2 : count, false));
            written = write_code(module + site.rva, &value, sizeof(value)) && written;
        }

        written = write_code(module + VALIDITY_BOUND_RVA, &validity, sizeof(validity)) && written;
        for (const std::uintptr_t rva : PLACEMENT_BOUND_RVAS)
            written = write_code(module + rva, &validity, sizeof(validity)) && written;
        written = write_code(module + SAVE_WRITE_COUNT_RVA, &save_count, sizeof(save_count)) && written;
        written = write_code(module + SAVE_READ_COUNT_RVA, &save_count, sizeof(save_count)) && written;
        written = hook_pair_table(module, pair_page) && written;

        for (const StackSite& site : STACK_SITES) {
            const std::int32_t value = site.original + site.growth;
            written = write_code(module + site.rva, &value, site.size) && written;
        }

        for (const ValueSite& site : VALUE_SITES) {
            if (!applies(site.group))
                continue;
            const std::uint32_t value = capped(site.rva, site.original,
                site.one_extra + site.step * static_cast<std::uint32_t>(extra_count - 1),
                site.group == SiteGroup::Force);
            written = write_value(module + site.rva, site.size, value) && written;
        }

        written = hook_side_page(module, side) && written;
        if (written && facilities)
            facilities_ready = install_facilities(module, facilities, static_cast<std::uint8_t>(count - 1));
        written = write_code(selection_hook.site, selection_hook.patch.data(), selection_hook.patch.size()) && written;
        if (written)
            for (const auto& hook : trace_hooks)
                trace_installed += write_code(hook.site, hook.patch.data(), hook.patch.size());
    }

    log(facilities_ready ? "신규 도시 시설 민심과 활성 상태 확장 완료" : "신규 도시 시설 민심 확장 실패");
    if (!trace_hooks.empty())
        log("AI 수송 추적 설치 " + std::to_string(trace_installed) + "/" + std::to_string(trace_hooks.size()));
    log("도시 표를 뿌리+" + hex(TAIL_OFFSET) + " 로 옮겼습니다: 칸 " + std::to_string(count) + ", 변위 "
        + std::to_string(std::size(TABLE_SITES)) + "곳, 경계 " + std::to_string(std::size(BOUND_SITES))
        + "곳, 멈춘 스레드 " + std::to_string(paused) + (written ? "" : ", 쓰기 실패 있음"));

    return written;
}

void allow_force_extra() {
    force_side_ready = true;
}

} // namespace s8::pungun::cities
