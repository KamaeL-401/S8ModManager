#pragma once

namespace s8::pungun::soul {
constexpr int invitation_chance(int chance, unsigned dream) {
    if (chance <= 0 || chance >= 100) return chance;
    const int adjusted = chance + (dream == 8 ? 15 : dream == 10 ? 5 : 0);
    return adjusted > 100 ? 100 : adjusted;
}

// 원작에서 이미 확정한 결과는 유지한다. 선한 군주는 처형을 줄이고 등용에 유리하다.
constexpr int moral_chance(int chance, int change) {
    if (chance <= 0 || chance >= 100 || !change) return chance;
    const int value = chance + change;
    return value < 1 ? 1 : value > 99 ? 99 : value;
}

struct Disposition {
    unsigned packed = 0x88;
    constexpr static int band(unsigned n) { return n <= 4 ? -1 : n >= 11 ? 1 : 0; }
    constexpr int drive() const { return band(packed >> 4); }
    constexpr int honor() const { return band(packed & 15); }
};

constexpr int execution_chance(int chance, int good, Disposition ruler = {}, unsigned dream = 0) {
    // 포로의 생사에 관한 판단은 처분자 기준이다. 대의·의협은 야망을 처형 명분으로 삼지 않는다.
    const int severity = (dream == 1 || dream == 9) && ruler.drive() > 0 ? 0 : ruler.drive();
    return moral_chance(chance, -good / 5 + 3 * severity - 5 * ruler.honor());
}

constexpr int recruitment_chance(int chance, unsigned dream, int recruiter_good,
                                 Disposition applicant = {}, bool serving = false, unsigned loyalty = 0) {
    int drive = applicant.drive();
    if ((dream == 8 || dream == 10) && drive > 0) drive = -1;

    // 재야에서는 신의를 지킬 군주가 없다. 이적은 원작의 충성·의리 판정을 거친 뒤에만 보정한다.
    int change = (dream == 5 ? 5 : 3) * drive;
    if (serving) {
        change -= 4 * applicant.honor();
        if (loyalty >= 95 && change > 0) change = 0;
    }

    return moral_chance(invitation_chance(chance, dream), recruiter_good / 10 + change);
}

constexpr int resignation_chance(unsigned loyalty, unsigned dream, Disposition officer) {
    if (loyalty >= 70) return 0;

    const int wish = dream == 10 ? 6 : dream == 8 ? 3 : dream == 0 || dream == 9 ? -3 : 0;
    const int urge = (dream == 10 ? -2 : 2) * officer.drive() - 4 * officer.honor();
    const int chance = 2 + (loyalty < 50 ? 3 : 0) + wish + urge;

    return chance < 0 ? 0 : chance > 15 ? 15 : chance;
}

constexpr bool withdraw_early(unsigned dream, unsigned remaining, unsigned maximum) {
    const unsigned threshold = dream == 8 ? 30 : dream == 10 ? 20 : 0;
    return remaining && remaining * 100 < maximum * threshold;
}
}
