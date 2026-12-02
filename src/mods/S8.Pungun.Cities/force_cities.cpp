#include "force_cities.h"

#include <Windows.h>

#include <array>
#include <cstring>

namespace s8::pungun::cities {
namespace {

constexpr std::size_t FORCE_LIMIT = 256; // 세력 번호는 바이트(+8). 배열 자리와 같다(0x998 간격으로 확인)
constexpr std::uint8_t LAST_ORIGINAL = 51;
constexpr std::uintptr_t FORCE_ID = 8;

enum Reg : std::uint8_t { RAX, RCX, RDX, RBX, RSP, RBP, RSI, RDI, R8, R9, R10, R11, R12, R13, R14, R15 };

// 원래 명령 [base + index + 0x24E]. load 면 movzx dst32, byte; 아니면 mov byte, src8.
struct Access {
    std::uintptr_t rva;
    std::array<std::uint8_t, 9> original;
    std::uint8_t length;
    Reg base;
    Reg index;
    bool load;
    Reg value;
};
constexpr Access ACCESSES[] = {
    {0x13B1E4D, {0x0F, 0xB6, 0xBC, 0x38, 0x4E, 0x02, 0, 0}, 8, RAX, RDI, true, RDI},   // 번호 rax
    {0x13C5771, {0x0F, 0xB6, 0x9C, 0x18, 0x4E, 0x02, 0, 0}, 8, RAX, RBX, true, RBX},   // 번호 rax
    {0x13F6FA3, {0x46, 0x0F, 0xB6, 0xB4, 0x30, 0x4E, 0x02, 0, 0}, 9, RAX, R14, true, R14},
    {0x1776F03, {0x0F, 0xB6, 0x94, 0x19, 0x4E, 0x02, 0, 0}, 8, RCX, RBX, true, RDX},   // 번호 rcx
    {0x1776F16, {0x88, 0x94, 0x39, 0x4E, 0x02, 0, 0}, 7, RCX, RDI, false, RDX},
    {0x17B4E2F, {0x42, 0x0F, 0xB6, 0x84, 0x30, 0x4E, 0x02, 0, 0}, 9, RAX, R14, true, RAX},
    {0x17B56FF, {0x88, 0x9C, 0x30, 0x4E, 0x02, 0, 0}, 7, RAX, RSI, false, RBX},
    {0x17B915B, {0x0F, 0xB6, 0x84, 0x08, 0x4E, 0x02, 0, 0}, 8, RAX, RCX, true, RAX},
    {0x17B93D5, {0x41, 0x0F, 0xB6, 0x94, 0x0F, 0x4E, 0x02, 0, 0}, 9, RCX, R15, true, RDX}, // 번호 rcx
    {0x17B93E5, {0x41, 0x88, 0x84, 0x0F, 0x4E, 0x02, 0, 0}, 8, RCX, R15, false, RAX},
    {0x16FCC9C, {0x88, 0x94, 0x08, 0x4E, 0x02, 0, 0}, 7, RAX, RCX, false, RDX},
    {0x170DDDD, {0x0F, 0xB6, 0x84, 0x08, 0x4E, 0x02, 0, 0}, 8, RAX, RCX, true, RAX},
};
// 위 표의 base 는 "도시 번호가 든 레지스터", index 는 세력 객체가 든 레지스터다(덧셈이라 순서는 상관없다).

constexpr std::size_t SIDE_STRIDE = 16; // 세력마다 52~67번 자리
constexpr std::int32_t SIDE_BIAS = -52;  // 곁 배열 칸 = 도시 번호 - 52

std::uint8_t* side = nullptr; // FORCE_LIMIT * SIDE_STRIDE

std::uint8_t rex_b(Reg r) { return r >= R8 ? 1 : 0; }

} // namespace

bool install_force_city_array(std::uintptr_t module, const Log& log) {
    for (const Access& access : ACCESSES)
        if (std::memcmp(reinterpret_cast<const void*>(module + access.rva), access.original.data(), access.length) != 0) {
            log("세력 도시 배열 자리의 원래 바이트가 다릅니다: " + std::to_string(access.rva));
            return false;
        }
    side = static_cast<std::uint8_t*>(
        VirtualAlloc(nullptr, FORCE_LIMIT * SIDE_STRIDE, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    std::uint8_t* code = allocate_near(module, 0x800);
    if (!side || !code) {
        log("세력 곁 배열 자리를 받지 못했습니다.");
        return false;
    }
    // 곁 배열 주소를 우회 코드 쪽 끝에 두고 rip 상대로 읽는다.
    auto* const side_slot = reinterpret_cast<std::uint64_t*>(code + 0x7F8);
    *side_slot = reinterpret_cast<std::uint64_t>(side);
    std::array<std::uint8_t*, std::size(ACCESSES)> stubs{};
    for (std::size_t n = 0; n < std::size(ACCESSES); ++n) {
        const Access& access = ACCESSES[n];
        stubs[n] = code;
        const auto emit = [&](std::initializer_list<std::uint8_t> bytes) {
            for (const std::uint8_t value : bytes)
                *code++ = value;
        };
        const auto emit_u64 = [&](std::uint64_t value) {
            std::memcpy(code, &value, 8);
            code += 8;
        };
        const std::uintptr_t back = module + access.rva + access.length;
        const Reg number = access.base;
        // cmp number32, 51; ja 곁 배열 (원래 명령 + jmp 14 를 건너뜀)
        emit({0x83, static_cast<std::uint8_t>(0xF8 | number), LAST_ORIGINAL, 0x77,
            static_cast<std::uint8_t>(access.length + 14)});
        std::memcpy(code, access.original.data(), access.length);
        code += access.length;
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit_u64(back);
        // pushfq; push r11; movzx r11d, byte [force+8]; shl r11, 4; add r11, number; add r11, [side]
        const Reg force = access.index;
        emit({0x9C, 0x41, 0x53, static_cast<std::uint8_t>(0x44 | rex_b(force)), 0x0F, 0xB6,
            static_cast<std::uint8_t>(0x58 | (force & 7)), static_cast<std::uint8_t>(FORCE_ID)});
        emit({0x49, 0xC1, 0xE3, 0x04});
        emit({static_cast<std::uint8_t>(0x49 | (rex_b(number) << 2)), 0x01, static_cast<std::uint8_t>(0xC3 | ((number & 7) << 3))});
        emit({0x4C, 0x03, 0x1D});
        const auto to_slot = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(side_slot) - reinterpret_cast<std::intptr_t>(code + 4));
        std::memcpy(code, &to_slot, 4);
        code += 4;
        // 같은 명령을 [r11 + 0x24E] 로
        const std::uint8_t rex = static_cast<std::uint8_t>(0x41 | (rex_b(access.value) << 2));
        const auto modrm = static_cast<std::uint8_t>(0x83 | ((access.value & 7) << 3));
        if (access.load)
            emit({rex, 0x0F, 0xB6, modrm});
        else
            emit({rex, 0x88, modrm}); // REX 가 있으면 sil·dil 등도 바른 8비트 레지스터
        std::memcpy(code, &SIDE_BIAS, 4);
        code += 4;
        emit({0x41, 0x5B, 0x9D}); // pop r11; popfq
        emit({0xFF, 0x25, 0, 0, 0, 0});
        emit_u64(back);
    }
    // 우회 잇기는 코드가 다 만들어진 뒤 한꺼번에(jmp rel32 + 남는 자리는 nop).
    for (std::size_t n = 0; n < std::size(ACCESSES); ++n) {
        const std::uintptr_t at = module + ACCESSES[n].rva;
        std::array<std::uint8_t, 9> patch{};
        patch.fill(0x90);
        patch[0] = 0xE9;
        const auto delta = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(stubs[n]) - static_cast<std::intptr_t>(at + 5));
        std::memcpy(patch.data() + 1, &delta, 4);
        if (!write_code(at, patch.data(), ACCESSES[n].length)) {
            log("세력 도시 배열 우회를 쓰지 못했습니다.");
            return false;
        }
    }
    return true;
}

std::span<std::uint8_t> force_city_array_bytes() {
    return side ? std::span<std::uint8_t>(side, FORCE_LIMIT * SIDE_STRIDE) : std::span<std::uint8_t>();
}

void reset_force_city_array() {
    if (side)
        std::memset(side, 0, FORCE_LIMIT * SIDE_STRIDE);
}

} // namespace s8::pungun::cities
