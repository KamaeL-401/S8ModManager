#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

// 담화에서 장수가 할 말을 고른다. 문장은 docs/design/Pungun_Soul_Talk_Lines_KR.csv,
// 상황 순서는 tools/soul-eval/build-soul.py 의 TOPICS 와 같다.
namespace s8::pungun::soul {

inline const wchar_t* plot_advice(const wchar_t* text) {
    if (text && std::wstring_view(text) == L"달리 할 일은 없습니까?")
        return L"이 계책은 접고\n다른 방책을 강구하심이 좋겠습니다.";
    return text;
}

enum class Topic : std::uint8_t {
    close, good, plain, awkward, shared, unshared, dream,
    parent_good, parent_plain, parent_awkward, child_good, child_plain, child_awkward,
    sibling_good, sibling_plain, sibling_awkward, clan_good, clan_plain, clan_awkward, spouse, sworn,
    accept, decline, loyal, free, enlist, release, invite, spare, deny, kin_reply, ambition
};

// 게임이 정한 분위기. best 는 풍운의 장수별 담화 문장이 나오는 가장 좋은 단계다.
enum class Mood : std::uint8_t { close, best, good, plain, awkward, shared, unshared, accept, decline, loyal, free,
    enlist, release, invite, spare, deny };
enum class Kin : std::uint8_t { none, parent, child, sibling, clan, spouse, sworn };
enum Tone : std::uint8_t { tone_down, tone_up, tone_even }; // 게임 말투 판정과 같은 번호: 하대, 공대, 대등

struct TalkLine {
    Topic topic;
    std::uint8_t tag; // 꿈이면 꿈 번호, 나머지는 0 선 1 중 2 악
    std::array<const wchar_t*, 3> text; // Tone 순서
};

struct Speaker {
    bool known = false; // 꿈과 선악을 정해 둔 장수인가
    std::uint8_t dream = 0;
    std::int8_t good = 0;
};

inline constexpr int GOOD_LINE = 20;

inline std::uint8_t moral(const Speaker& who) {
    return !who.known ? 1 : who.good >= GOOD_LINE ? 0 : who.good <= -GOOD_LINE ? 2 : 1;
}

inline const wchar_t* line_at(std::span<const TalkLine> lines, Topic topic, std::uint8_t tag, std::uint8_t tone,
    unsigned turn) {
    unsigned count = 0;
    for (const auto& line : lines)
        count += line.topic == topic && line.tag == tag;
    if (count == 0)
        return nullptr;

    turn %= count;
    for (const auto& line : lines)
        if (line.topic == topic && line.tag == tag && turn-- == 0)
            return line.text[tone < 2 ? tone : tone_even];
    return nullptr;
}

// 조건부 승낙, 원수, 상극 등 구체적인 사유가 있는 문장은 원문을 유지한다.
inline bool recruitment(unsigned message, Mood& mood) {
    switch (message) {
    case 0x66901: case 0x668c2: case 0x668c4: case 0x4e210: case 0x428833:
        mood = Mood::accept;
        return true;
    case 0x66902:
        mood = Mood::decline;
        return true;
    case 0x668c7: case 0x4e211: case 0x4e216:
        mood = Mood::loyal;
        return true;
    case 0x668c6: case 0x6690a:
        mood = Mood::free;
        return true;
    default: return false;
    }
}

// 돌려준 값이 비어 있으면 원래 대사를 그대로 쓴다. 가족을 먼저 보고, 그다음 선악과 꿈을 본다.
inline const wchar_t* choose_line(std::span<const TalkLine> lines, Mood mood, Kin kin, const Speaker& who,
                                  std::uint8_t tone, unsigned turn) {
    const auto morals = moral(who);
    if (mood >= Mood::accept) {
        const auto index = static_cast<unsigned>(mood) - static_cast<unsigned>(Mood::accept);
        if (kin != Kin::none)
            return line_at(lines, Topic::kin_reply, static_cast<std::uint8_t>(index), tone, turn);
        if (!who.known)
            return nullptr;
        if (mood == Mood::accept && turn % 2 == 0)
            return line_at(lines, Topic::ambition, who.dream, tone, turn / 2);

        return line_at(lines, static_cast<Topic>(static_cast<unsigned>(Topic::accept) + index), morals, tone, turn);
    }

    const bool favorable = mood == Mood::close || mood == Mood::best || mood == Mood::good;
    if (favorable && (kin == Kin::spouse || kin == Kin::sworn)) // 원작에도 부부와 의형제 대사가 있어 번갈아 쓴다.
        return turn % 2 ? nullptr
        : line_at(lines, kin == Kin::spouse ? Topic::spouse : Topic::sworn, morals, tone, turn / 2);

    if (kin >= Kin::parent && kin <= Kin::clan && mood < Mood::shared) {
        const int step = favorable ? 0 : mood == Mood::plain ? 1 : 2;
        const int first =
            static_cast<int>(Topic::parent_good) + (static_cast<int>(kin) - static_cast<int>(Kin::parent)) * 3;
        return line_at(lines, static_cast<Topic>(first + step), morals, tone, turn);
    }

    if (!who.known)
        return nullptr;

    switch (mood) {
    case Mood::best: // 꿈, 선악, 장수별 문장이 돌아가며 나온다.
        return turn % 3 == 2 ? nullptr
               : turn % 3 == 0 ? line_at(lines, Topic::dream, who.dream, tone, turn / 3)
                               : line_at(lines, Topic::good, morals, tone, turn / 3);
    case Mood::good:
        return turn % 2 ? line_at(lines, Topic::good, morals, tone, turn / 2)
                        : line_at(lines, Topic::dream, who.dream, tone, turn / 2);
    case Mood::close: return line_at(lines, Topic::close, morals, tone, turn);
    case Mood::plain: return line_at(lines, Topic::plain, morals, tone, turn);
    case Mood::awkward: return line_at(lines, Topic::awkward, morals, tone, turn);
    case Mood::shared: return line_at(lines, Topic::shared, morals, tone, turn);
    case Mood::unshared: return line_at(lines, Topic::unshared, morals, tone, turn);
    default: return nullptr;
    }
}

} // namespace s8::pungun::soul
