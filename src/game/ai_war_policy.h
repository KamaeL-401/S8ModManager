#pragma once

#include "native_patch.h"

namespace s8::game {

// Provenance: WOOSEOK99/S8RPKCheats@068ca1d881edf870f7cf06f935cf50e286004af8
// (War/Roadblock.cpp, AIRefusalWarFix.cpp, AIHighHonorSurrenderFix.cpp).
enum class AiWarItem {
    // The four march decisions and the refusal-to-attack policy: the attack cave
    // at +144D248 replaces the older +144D24C branch, so these stay one item.
    Decisions = 1,
    // A ruler of high honor seldom accepts a surrender demand.
    HonorSurrender = 2,
    // Our own, no cave. REA 145BD60 names eleven rulers who never march on a vacant
    // city (145BB1B) and take a penalty on the attack roll (145B6FA); the item makes
    // it answer "no" for every ruler.
    PeacefulRulers = 3,
    // REA 145B161: a march the two-tigers scheme set up skips the strength ratio
    // check; the item makes it take the check like any other march.
    RivalryCheck = 4,
    // REA 1458380, a city's transport: it stops at 1458434 when the pool of free
    // officers is empty, though 1461060 right after would add the city's governor
    // (city + 98) to the candidates. The item lets it go on to that choice; with no
    // governor free to act, 1461060 answers none and nothing is carried.
    GovernorCarries = 5,
};

struct AiWarPolicy {
    NativePatchGroup decisions{};
    NativePatchGroup surrender{};
    NativePatchGroup rulers{};
    NativePatchGroup rivalry{};
    NativePatchGroup governor{};
    std::uintptr_t module_base = 0;
    std::uintptr_t cave = 0;
    bool decisions_linked = false;
    bool surrender_linked = false;
    bool rulers_linked = false;
    bool rivalry_linked = false;
    bool governor_linked = false;
};

// False when the item's sites no longer hold the game's bytes (another mod owns
// them) or the write failed; the group's last_result tells which.
bool set_ai_war_policy(AiWarPolicy& state, std::uintptr_t module_base, AiWarItem item, bool enabled);

// 새 세계에서 과거 권고 실패 기록과 계수를 사용하지 않는다. 설치된 코드는 유지한다.
bool reset_ai_war_history(AiWarPolicy& state);

} // namespace s8::game
