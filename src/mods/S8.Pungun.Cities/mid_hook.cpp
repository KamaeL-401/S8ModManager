#include "mid_hook.h"

#include "city_expansion.h"

#include <cstring>
#include <Windows.h>

namespace s8::pungun::cities {
namespace {

constexpr std::size_t STUB_SIZE = 0x100;

class Emitter {
public:
    explicit Emitter(std::uint8_t* at) : at_(at) {}

    Emitter& bytes(std::initializer_list<std::uint8_t> list) {
        for (const std::uint8_t value : list)
            *at_++ = value;
        return *this;
    }

    Emitter& raw(const std::uint8_t* data, std::size_t size) {
        std::memcpy(at_, data, size);
        at_ += size;
        return *this;
    }

    Emitter& u64(std::uint64_t value) {
        std::memcpy(at_, &value, 8);
        at_ += 8;
        return *this;
    }

    Emitter& u32(std::uint32_t value) {
        std::memcpy(at_, &value, 4);
        at_ += 4;
        return *this;
    }

    std::uint8_t* here() const { return at_; }

private:
    std::uint8_t* at_;
};

} // namespace

bool prepare_mid_hook(std::uintptr_t module, std::uintptr_t site, const std::vector<std::uint8_t>& stolen,
    MidHandler handler, MidHook& out, Replay replay, bool branch) {
    const std::uintptr_t at = module + site;
    if (stolen.size() < 5 || std::memcmp(reinterpret_cast<const void*>(at), stolen.data(), stolen.size()) != 0)
        return false;

    // Only sites with a verified instruction boundary request branch relocation.
    // In "movzx esi, byte ptr [rdx+16h]", 72h is a ModRM byte, not a jump.
    const bool short_jcc = replay == Replay::trailingShortJcc;
    if (short_jcc && (stolen[stolen.size()-2] & 0xf0) != 0x70)
        return false;

    std::uint8_t* stub = allocate_near(module, STUB_SIZE);
    if (!stub)
        return false;

    Emitter code(stub);
    std::uint8_t* continuation = nullptr;
    if (branch) {
        code.bytes({0xff,0x35,2,0,0,0,0xeb,8}); // push [rip+2], jump over address
        continuation = code.here();
        code.u64(0);
    }

    // 레지스터 쌓기: pushfq, rax, rcx, rdx, rbx, rbp, rsi, rdi, r8..r15 (Registers 의 거꾸로)
    code.bytes({0x9C, 0x50, 0x51, 0x52, 0x53, 0x55, 0x56, 0x57})
        .bytes({0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57})
        .bytes({0x48, 0x89, 0xE1})                    // mov rcx, rsp (Registers*)
        .bytes({0x48, 0x83, 0xEC, 0x60});             // sub rsp, 0x60 (xmm0~5 자리)
    for (std::uint8_t index = 0; index < 6; ++index) // movdqu [rsp+index*16], xmmN
        code.bytes({0xF3, 0x0F, 0x7F, static_cast<std::uint8_t>(0x44 | (index << 3)), 0x24,
            static_cast<std::uint8_t>(index * 16)});
    code.bytes({0x48, 0x89, 0xE5})                    // mov rbp, rsp
        .bytes({0x48, 0x83, 0xE4, 0xF0})              // and rsp, -16
        .bytes({0x48, 0x83, 0xEC, 0x20})              // sub rsp, 0x20
        .bytes({0x48, 0xB8}).u64(reinterpret_cast<std::uint64_t>(handler)) // mov rax, handler
        .bytes({0xFF, 0xD0})                          // call rax
        .bytes({0x48, 0x89, 0xEC});                   // mov rsp, rbp
    for (std::uint8_t index = 0; index < 6; ++index) // movdqu xmmN, [rsp+index*16]
        code.bytes({0xF3, 0x0F, 0x6F, static_cast<std::uint8_t>(0x44 | (index << 3)), 0x24,
            static_cast<std::uint8_t>(index * 16)});
    code.bytes({0x48, 0x83, 0xC4, 0x60})
        .bytes({0x41, 0x5F, 0x41, 0x5E, 0x41, 0x5D, 0x41, 0x5C, 0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58})
        .bytes({0x5F, 0x5E, 0x5D, 0x5B, 0x5A, 0x59, 0x58, 0x9D});

    // 덮은 원래 명령: rel32 호출은 절대 호출로, 나머지는 그대로(rip 상대 명령은 고르지 않는다).
    if (branch) {
        code.bytes({0x48,0x8d,0x64,0x24,8,0xff,0x64,0x24,0xf8}); // discard slot, jump [rsp-8]
        const auto fallthrough = reinterpret_cast<std::uintptr_t>(code.here());
        std::memcpy(continuation, &fallthrough, sizeof(fallthrough));
    }

    std::size_t offset = 0;
    if (replay != Replay::omit && stolen[0] == 0xE8) {
        std::int32_t relative = 0;
        std::memcpy(&relative, stolen.data() + 1, 4);
        const std::uint64_t target = at + 5 + relative;
        code.bytes({0xFF, 0x15, 2, 0, 0, 0, 0xEB, 8}).u64(target);
        offset = 5;
    }

    // 끝이 짧은 조건 점프(7x rel8)면 rel32 조건 점프로 옮긴다(훅 쪽은 모듈 ±2GB 안).
    std::size_t tail = stolen.size();
    if (short_jcc)
        tail -= 2;
    if (replay != Replay::omit) code.raw(stolen.data() + offset, tail - offset);
    if (short_jcc) {
        const std::uint64_t target = at + stolen.size() + static_cast<std::int8_t>(stolen.back());
        code.bytes({0x0F, static_cast<std::uint8_t>(stolen[tail] + 0x10)});
        code.u32(static_cast<std::uint32_t>(static_cast<std::int32_t>(
            static_cast<std::int64_t>(target) - static_cast<std::int64_t>(
                reinterpret_cast<std::uintptr_t>(code.here()) + 4))));
    }

    code.bytes({0xFF, 0x25, 0, 0, 0, 0}).u64(at + stolen.size()); // jmp 돌아갈 자리

    out.site = at;
    FlushInstructionCache(GetCurrentProcess(), stub, code.here()-stub);
    out.patch.assign(stolen.size(), 0x90);
    const auto delta =
        static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(at + 5));
    out.patch[0] = 0xE9;

    std::memcpy(out.patch.data() + 1, &delta, 4);
    return true;
}

} // namespace s8::pungun::cities
