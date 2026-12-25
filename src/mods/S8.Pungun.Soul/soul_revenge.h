#pragma once

#include <cstdint>

namespace s8::pungun::soul {

struct FamilyQuestion {
    std::uintptr_t a, b;
    std::uint8_t any_force = 1;    // 0 이면 세력이 다른 가족은 빠진다.
    std::uint8_t grandparents = 1; // 조부모와 손주도 본다.
    std::uintptr_t kind = 0, sworn = 0;
};

static_assert(sizeof(FamilyQuestion) == 0x28);

constexpr bool active_synergy(std::uint8_t kind, std::uint8_t flags) {
    return kind == 2 && !(flags & 1);
}

// 복수 후보 선별에서만 사용한다. 원작이 친밀도와 가해자 쪽 제외 조건을 먼저 검사한다.
inline bool revenge_relation(const FamilyQuestion* question, auto family, auto synergy) {
    return family(question) || synergy(question->a, question->b);
}

} // namespace s8::pungun::soul
