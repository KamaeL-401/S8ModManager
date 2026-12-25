#include "city_bitmask.h"

#include "mid_hook.h"

#include <MinHook.h>

#include <array>

namespace s8::pungun::cities {
namespace {

constexpr std::uint8_t FIRST_BIT = 65, MAX_CITY = 67;

// 기존 곁 파일의 칸마다 하위 3비트만 사용한다. 65도시 저장의 0/1은 그대로 유지된다.
constexpr std::uint8_t city_mask(unsigned id) {
    return id >= FIRST_BIT && id <= MAX_CITY ? static_cast<std::uint8_t>(1u << (id - FIRST_BIT)) : 0;
}

std::array<std::uint8_t, 6> bits{}; // 칸 1~5

void assign_bit(std::uint64_t slot, std::uint8_t city, bool on) {
    const auto mask = city_mask(city);
    bits[slot] = static_cast<std::uint8_t>(on ? bits[slot] | mask : bits[slot] & ~mask);
}

constexpr std::uintptr_t CITY_ID = 8;

bool valid_slot(std::uint64_t slot) { return slot >= 1 && slot <= 5; }
std::uint8_t id_at(std::uint64_t object) { return *reinterpret_cast<const std::uint8_t*>(object + CITY_ID); }

// 16E9150(뿌리, 켬, 도시, 칸)
using SetFn = void (*)(std::uintptr_t, std::uint8_t, std::uint8_t, std::uint8_t);
SetFn original_set = nullptr;

void set_bit(std::uintptr_t root, std::uint8_t on, std::uint8_t city, std::uint8_t slot) {
    if (city_mask(city) && valid_slot(slot)) {
        assign_bit(slot, city, on != 0);
        return;
    }

    original_set(root, on, city, slot);
}

// 16E91A0(뿌리, 도시, 칸) → 켜짐
using TestFn = bool (*)(std::uintptr_t, std::uint8_t, std::uint8_t);
TestFn original_test = nullptr;

bool test_bit(std::uintptr_t root, std::uint8_t city, std::uint8_t slot) {
    if (city_mask(city) && valid_slot(slot))
        return (bits[slot] & city_mask(city)) != 0;
    return original_test(root, city, slot);
}

// 1C762BC·1C7721D: 도시 rdi, 칸 r8 에 켜기(경계에서 65~67번은 건너뛰므로 여기서 켠다).
void inline_set(Registers& r) {
    if (city_mask(id_at(r.rdi)) && valid_slot(r.r8 & 0xFF))
        assign_bit(r.r8 & 0xFF, id_at(r.rdi), true);
}

// 1C814D1: 도시 r15, 칸 r8, 결과 dil.
void inline_test(Registers& r) {
    if (city_mask(id_at(r.r15)) && valid_slot(r.r8 & 0xFF))
        r.rdi = (r.rdi & ~0xFFull) | ((bits[r.r8 & 0xFF] & city_mask(id_at(r.r15))) != 0);
}

// 1C82070: 도시 rdi, 칸 [r9] 에서 끄기.
void inline_clear(Registers& r) {
    const std::uint8_t slot = *reinterpret_cast<const std::uint8_t*>(r.r9);
    if (city_mask(id_at(r.rdi)) && valid_slot(slot))
        assign_bit(slot, id_at(r.rdi), false);
}

// 130A0FD: 바로 앞에서 도시 r14 의 세력을 1309090 의 51칸 표에서 cl 로 읽었다. 52번 이후 도시는 표 밖이라 0(세력 없음)으로 둔다.
constexpr std::uint8_t FORCE_TABLE_CITIES = 51;

void force_table_read(Registers& r) {
    if (id_at(r.r14) > FORCE_TABLE_CITIES)
        r.rcx = 0;
}


// 화면 쪽 함수 셋은 도시 번호로 스택의 51~52칸 배열을 쓴다. 더한 도시는 그 칸을 넘어 쿠키나 옆 변수를 덮으므로,
// 칸 밖 도시의 쓰기·읽기만 아래 보관 칸으로 돌린다(원래 명령의 주소 계산은 그대로 두고 번호 레지스터만 바꾼다).

alignas(16) std::uint8_t spill_bytes[2][32]{};
alignas(16) std::uint8_t spill_words[0x200]{};

// 18AD950: 4바이트 52칸 배열 둘(rbp+0x6c+4*도시, rbp-0x64+4*도시)을 rbp 대신 가상 바탕 V 기준으로 옮긴다.
// 두 배열을 같은 rcx 로 읽으므로 둘을 같은 간격 그대로 보관 칸에 놓는다. V-rbp 는 4의 배수여야 한다.
constexpr std::uint8_t WORD_TABLE_CITIES = 52;

std::int64_t word_shift(std::uint64_t rbp) {
    const auto base = reinterpret_cast<std::uint64_t>(spill_words) - 0x70 + (rbp & 3);
    return static_cast<std::int64_t>(base - rbp) / 4;
}

bool beyond_words(std::uint64_t city) { return city > WORD_TABLE_CITIES && city <= MAX_CITY; }

void word_store_a(Registers& r) { // 18ADAF5: mov [rbp+rdi*4+0x6c], eax
    if (beyond_words(r.rdi)) r.rdi += word_shift(r.rbp);
}

void word_store_b(Registers& r) { // 18ADB03: lea rdi, [rbp+rax*4-0x64]
    if (beyond_words(r.rax)) r.rax += word_shift(r.rbp);
}

void word_read(Registers& r) { // 18ADBD2: lea rcx, [rax*4-4] 뒤 [rbp+rcx-0x60], [rbp+rcx+0x70]
    if (beyond_words(r.rax)) r.rax += word_shift(r.rbp);
}

// 130ABC0(rbp-0x5a+도시)·1C43CD0(rsp+0x67+도시): 1바이트 51칸. 칸 밖 도시는 보관 칸에 써서 버린다(읽는 쪽은 51번까지만 본다).
constexpr std::uint8_t BYTE_TABLE_CITIES = 51;

std::uint64_t spill_index(std::uint64_t city, std::uint64_t frame, std::int64_t disp, int which) {
    if (city <= BYTE_TABLE_CITIES || city > MAX_CITY)
        return city;
    return reinterpret_cast<std::uint64_t>(spill_bytes[which]) + (city - BYTE_TABLE_CITIES) - frame - disp;
}

// 훅은 원래 rsp 바로 아래에 레지스터 묶음을 쌓는다(점프로 들어오므로 돌아갈 주소는 없다).
std::uint64_t original_rsp(const Registers& r) { return reinterpret_cast<std::uint64_t>(&r) + sizeof(Registers); }
void byte_store_130(Registers& r) { r.rax = spill_index(r.rax, r.rbp, -0x5a, 0); } // 130AE54
void byte_store_1c4_rcx(Registers& r) { r.rcx = spill_index(r.rcx, original_rsp(r), 0x67, 1); } // 1C43DE5
void byte_store_1c4_rax(Registers& r) { r.rax = spill_index(r.rax, original_rsp(r), 0x67, 1); } // 1C43EE4

} // namespace

bool install_city_bitmask(std::uintptr_t module, const Log& log) {
    std::array<MidHook, 11> mids;
    if (!prepare_mid_hook(module, 0x1C762BC, {0x0F, 0xB6, 0x4F, 0x08, 0x8D, 0x41, 0xFF}, inline_set, mids[0])
        || !prepare_mid_hook(module, 0x1C7721D, {0x0F, 0xB6, 0x4F, 0x08, 0x8D, 0x41, 0xFF}, inline_set, mids[1])
        || !prepare_mid_hook(module, 0x1C814D1, {0x41, 0x80, 0xF9, 0x05, 0x75, 0x0D}, inline_test, mids[2],
            Replay::trailingShortJcc)
        || !prepare_mid_hook(module, 0x1C82070, {0x0F, 0xB6, 0x4F, 0x08, 0x45, 0x0F, 0xB6, 0x11}, inline_clear, mids[3])
        || !prepare_mid_hook(module, 0x130A0FD, {0x8D, 0x41, 0xFF, 0x3C, 0x77}, force_table_read, mids[4])
        || !prepare_mid_hook(module, 0x18ADAF5, {0x89, 0x44, 0xBD, 0x6C, 0x49, 0x8B, 0xD6}, word_store_a, mids[5])
        || !prepare_mid_hook(module, 0x18ADB03, {0x48, 0x8D, 0x7C, 0x85, 0x9C}, word_store_b, mids[6])
        || !prepare_mid_hook(module, 0x18ADBD2, {0x48, 0x8D, 0x0C, 0x85, 0xFC, 0xFF, 0xFF, 0xFF}, word_read, mids[7])
        || !prepare_mid_hook(module, 0x130AE54, {0x88, 0x4C, 0x05, 0xA6, 0x48, 0x8B, 0x5B, 0x08},
            byte_store_130, mids[8])
        || !prepare_mid_hook(module, 0x1C43DE5, {0x88, 0x44, 0x0C, 0x67, 0x45, 0x33, 0xC9}, byte_store_1c4_rcx, mids[9])
        || !prepare_mid_hook(module, 0x1C43EE4, {0x44, 0x88, 0x4C, 0x04, 0x67}, byte_store_1c4_rax, mids[10])) {
        log("65~67번 비트 묶음 자리의 원래 바이트가 다릅니다.");
        return false;
    }

    const MH_STATUS init = MH_Initialize();
    if ((init != MH_OK && init != MH_ERROR_ALREADY_INITIALIZED)
        || MH_CreateHook(reinterpret_cast<void*>(module + 0x16E9150), reinterpret_cast<void*>(&set_bit),
               reinterpret_cast<void**>(&original_set)) != MH_OK
        || MH_CreateHook(reinterpret_cast<void*>(module + 0x16E91A0), reinterpret_cast<void*>(&test_bit),
               reinterpret_cast<void**>(&original_test)) != MH_OK) {
        log("65~67번 비트 묶음 훅을 만들지 못했습니다.");
        return false;
    }

    for (const MidHook& mid : mids)
        write_code(mid.site, mid.patch.data(), mid.patch.size());
    if (MH_EnableHook(reinterpret_cast<void*>(module + 0x16E9150)) != MH_OK
        || MH_EnableHook(reinterpret_cast<void*>(module + 0x16E91A0)) != MH_OK) {
        log("65~67번 도시 비트 묶음 훅 활성화 실패");
        return false;
    }

    return true;
}

std::span<std::uint8_t> city_bitmask_bytes() {
    return bits;
}

void reset_city_bitmask() {
    bits.fill(0);
}

} // namespace s8::pungun::cities
