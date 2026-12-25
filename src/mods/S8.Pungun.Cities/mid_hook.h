#pragma once

#include <cstdint>
#include <vector>

namespace s8::pungun::cities {

// 중간 훅이 받는 레지스터. 손잡이가 값을 바꾸면 원래 코드로 돌아갈 때 그 값이 실린다.
// 순서는 훅 코드가 쌓는 순서의 거꾸로다(낮은 주소부터).
struct Registers {
    std::uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    std::uint64_t rdi, rsi, rbp, rbx, rdx, rcx, rax;
    std::uint64_t flags;
};

using MidHandler = void (*)(Registers&);

// 함수 중간의 명령 앞에 손잡이를 끼운다. stolen 은 덮어쓸 원래 명령 바이트(5바이트 이상, 명령 경계)이고,
// 원래 바이트와 다르면 false. rel32 호출(E8)은 절대 호출로, 끝의 짧은 조건 점프는 rel32 로 옮긴다. 다른 rip 상대 명령은 받지 않는다.
// 쓰기는 하지 않고 덮을 코드만 돌려준다(apply_mid_hook 로 쓴다).
struct MidHook {
    std::uintptr_t site = 0;
    std::vector<std::uint8_t> patch;
};

// Branch hooks may select another continuation after restoring all native registers.
struct BranchFrame { Registers regs; std::uintptr_t continuation; };

enum class Replay { original, omit, trailingShortJcc };
bool prepare_mid_hook(std::uintptr_t module, std::uintptr_t site, const std::vector<std::uint8_t>& stolen,
    MidHandler handler, MidHook& out, Replay replay = Replay::original, bool branch = false);

} // namespace s8::pungun::cities
