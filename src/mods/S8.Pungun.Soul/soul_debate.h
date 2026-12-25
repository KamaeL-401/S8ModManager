#pragma once
#include <cstdint>
#include <cstddef>

namespace s8::pungun::soul {

enum class Debate : std::uint32_t { none, won, lost, draw, unavailable, accepted, blocked };

enum class Override : std::uint32_t { none, force };
enum class GovernorDecision : std::uint8_t { none, withdraw, proceed, overrule };

template<class Draw>
GovernorDecision governor_decision(Debate result, bool original, Draw draw) {
    if (result == Debate::won)
        return draw() < 10 ? GovernorDecision::overrule : GovernorDecision::withdraw;
    if (original && result == Debate::unavailable) return GovernorDecision::withdraw;
    return GovernorDecision::proceed;
}

// 야간 도시와 같은 순서. 닫기 등 다른 응답으로는 강행하지 않는다.
enum class Advice : int { result = 0, yes = 1, no = 2 };

struct Response {
    Debate debate;
    Override choice;
};

template<class Play>
Response hear_advice(Advice answer, bool command, Play play) {
    if (command && answer == Advice::result)
        return {Debate::none, Override::force};
    if (answer == Advice::no) return {play(), Override::none};
    return {Debate::accepted, Override::none};
}

inline std::uint8_t force_cost(int opposed, int present, Debate result) {
    return static_cast<std::uint8_t>(1 + (opposed * 2 > present) + (result == Debate::lost));
}

inline bool withdrawn(Debate result, Override choice = Override::none) {
    return choice == Override::none &&
        (result == Debate::accepted || result == Debate::lost || result == Debate::draw || result == Debate::blocked);
}

// 원작 설전 장면이 끝날 때 +8에 승자 장수 주소를 돌려준다.
struct DebateResult {
    std::uint8_t finished{};
    std::uintptr_t winner{}, other{};
    std::int32_t value{};
    std::uint16_t flags{};
    std::int32_t extra{};
};

struct DebateSetup {
    DebateResult* result;
    std::uintptr_t hero, governor;
    std::uint32_t player = 1;
    int mode;
    std::uint32_t debate = 1;
    std::uint32_t options = 0x10101;
    std::uint8_t reserved[16]{};
};

static_assert(offsetof(DebateResult,winner) == 8 && sizeof(DebateResult) == 0x28);
static_assert(offsetof(DebateSetup,debate) == 0x20 && sizeof(DebateSetup) == 0x38);

inline bool proceed(Debate result) {
    return result == Debate::lost || result == Debate::draw;
}

template<class Engine>
Debate settle(Engine& engine, std::uintptr_t hero, std::uintptr_t governor) {
    if (!hero || !governor || hero == governor || !engine.ready()) return Debate::unavailable;

    DebateResult result{};
    alignas(16) DebateSetup setup{&result, hero, governor, 1, engine.mode(hero, governor)};
    if (setup.mode == 0) engine.prepare(setup);
    engine.play(setup);
    if (result.winner == hero) return Debate::won;
    if (result.winner == governor) return Debate::lost;

    return Debate::draw;
}
}
