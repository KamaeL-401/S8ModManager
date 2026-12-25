#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

// 두 장수의 영혼 궁합을 원작 상성 거리(0~75, 작을수록 잘 맞음)에 최대 10까지 더하고 뺀다.
// 식과 무게는 tools/soul-eval/simulation/soul.py 와 같다. 한쪽을 고치면 다른 쪽도 고칠 것.
namespace s8::pungun::soul {

struct Officer {
    std::uint8_t dream = 0;       // DREAMS 순서
    std::int8_t good = 0;         // 선악 -100..100
    std::uint8_t personality = 0; // 1 대담 2 저돌 3 온화 4 침착 5 나약
    std::uint8_t greed = 0;       // 1 무욕 .. 3 탐욕
    std::uint8_t hobby = 0;       // 비트: 술 무구 서적 보물
    std::uint8_t values = 0;      // 중시명성 1 무명 2 문명 4 악명 5 보지 않음 3·6 높은 쪽
    std::uint16_t martial = 0, civil = 0, infamy = 0;
};

inline constexpr std::size_t DREAM_COUNT = 11;
inline constexpr int MAX_DISTANCE = 75;
inline constexpr double MAX_SHIFT = 10;
// 아무 두 장수나 골랐을 때의 평균 궁합과, 최대로 움직이기까지의 폭.
inline constexpr double NEUTRAL_AFFINITY = 20, AFFINITY_SPAN = 40;

// 꿈마다 옛 질서, 공익, 확장, 권력욕. 순서: 왕좌 대의 재간 패권 정복 출세 할거 유지 안전 의협 은둔
inline constexpr std::array<std::array<double, 4>, DREAM_COUNT> DREAMS{{
    {1, .6, .1, -.2}, {.3, 1, 0, -.5}, {0, .1, .2, .2}, {-1, -.1, .7, .8}, {-.4, -.4, 1, .5}, {0, -.6, .2, 1},
    {-.5, -.2, -.2, .7}, {.5, .3, -.8, 0}, {.2, 0, -1, -.5}, {.1, .8, .2, -.7}, {0, .2, -.7, -1},
}};

inline constexpr std::array<std::array<double, 6>, 6> PERSONALITIES{{
    {}, {0, .6, .5, 0, .2, -.6}, {0, .5, .5, -.3, -.5, -.6}, {0, 0, -.3, .6, .5, .3},
    {0, .2, -.5, .5, .6, 0}, {0, -.6, -.6, .3, 0, .4},
}};

inline bool valid(const Officer& o) {
    return o.dream < DREAM_COUNT && o.personality >= 1 && o.personality <= 5 && o.greed >= 1 && o.greed <= 3;
}

inline double dream_match(const Officer& a, const Officer& b) {
    const auto &x = DREAMS[a.dream], &y = DREAMS[b.dream];
    double dot = 0, xx = 0, yy = 0;

    for (std::size_t i = 0; i < x.size(); ++i) {
        dot += x[i] * y[i];
        xx += x[i] * x[i];
        yy += y[i] * y[i];
    }

    return dot / std::sqrt(xx * yy);
}

// a 가 b 의 이름을 어떻게 보는가.
inline double fame_view(const Officer& a, const Officer& b) {
    if (a.values == 5)
        return 0;

    const int fame = a.values == 1 ? b.martial : a.values == 2 ? b.civil : a.values == 4 ? b.infamy
                                                                         : (std::max)(b.martial, b.civil);
    const double liked = (std::min)(1., fame / 2500.) * 1.4 - .4;
    return a.values == 4 ? liked : liked - (std::min)(1., b.infamy / 2500.) * .6;
}

inline double hobby_match(const Officer& a, const Officer& b) {
    const int either = std::popcount(static_cast<unsigned>(a.hobby | b.hobby));
    return either ? 2. * std::popcount(static_cast<unsigned>(a.hobby & b.hobby)) / either - 1 : 0;
}

inline double affinity(const Officer& a, const Officer& b) {
    const double personality =
        (PERSONALITIES[a.personality][b.personality] + PERSONALITIES[b.personality][a.personality]) / 2;
    return 32 * dream_match(a, b) + 24 * (std::max)(-1., 1 - std::abs(a.good - b.good) / 60.) +
           14 * (fame_view(a, b) + fame_view(b, a)) / 2 + 12 * personality + 9 * (1 - std::abs(a.greed - b.greed)) +
           9 * hobby_match(a, b);
}

inline int adjusted_distance(int distance, const Officer& a, const Officer& b) {
    const double shift = MAX_SHIFT * std::clamp((affinity(a, b) - NEUTRAL_AFFINITY) / AFFINITY_SPAN, -1., 1.);
    return std::clamp(static_cast<int>(std::floor(distance - shift + .5)), 0, MAX_DISTANCE);
}

} // namespace s8::pungun::soul
