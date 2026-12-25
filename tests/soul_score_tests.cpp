// 파이썬 모의 계산(tools/soul-eval/build-soul.py)이 만든 기대값과 게임용 계산이 같은지 본다.
#include "../src/mods/S8.Pungun.Soul/soul_score.h"

#include <cassert>
#include <cstdio>

using namespace s8::pungun::soul;

struct Case {
    Officer a, b;
    int distance, expected;
};

constexpr Case cases[] = {
#include "soul_cases.inc"
};

int main() {
    int failed = 0, changed = 0;
    for (const auto& c : cases) {
        const int forward = adjusted_distance(c.distance, c.a, c.b), backward = adjusted_distance(c.distance, c.b, c.a);
        if (forward != c.expected || backward != c.expected || std::abs(forward - c.distance) > 10) {
            if (++failed <= 5)
                std::printf("거리 %d 기대 %d 나온 값 %d / %d\n", c.distance, c.expected, forward, backward);
        }

        changed += forward != c.distance;
    }

    // 같은 사람끼리도 0 아래로, 극단으로 안 맞아도 75 위로 가지 않는다.
    const Officer saint{1, 100, 3, 1, 4, 2, 0, 5000, 0}, tyrant{5, -100, 2, 3, 8, 4, 0, 0, 5000};
    assert(adjusted_distance(0, saint, saint) == 0 && adjusted_distance(75, saint, tyrant) == 75);
    assert(adjusted_distance(30, saint, tyrant) == 40);

    // 값이 비어 있는 장수는 계산하지 않는다.
    assert(!valid(Officer{}) && !valid(Officer{11, 0, 1, 1}) && !valid(Officer{0, 0, 6, 1}) && valid(saint));
    std::printf("경우 %zu 실패 %d 바뀐 거리 %d\n", std::size(cases), failed, changed);
    return failed != 0;
}
