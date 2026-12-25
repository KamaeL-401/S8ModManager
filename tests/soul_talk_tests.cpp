// 담화 문장이 가족, 선악, 꿈, 말투, 분위기에 맞게 골라지는지 본다.
#include "../src/mods/S8.Pungun.Soul/soul_talk.h"
#include "../src/mods/S8.Pungun.Soul/soul_family.h"
#include "../src/mods/S8.Pungun.Soul/soul_event_voice.h"
#include "../src/mods/S8.Pungun.Soul/soul_portraits.h"

#include <algorithm>
#include <cstdio>
#include <iterator>
#include <utility>
#include <string_view>

using namespace s8::pungun::soul;

constexpr TalkLine lines[] = {
#include "soul_talk.inc"
};

int failed = 0;

void check(bool ok, const char* what) {
    if (!ok) {
        ++failed;
        std::printf("실패: %s\n", what);
    }
}

// 고른 문장이 어느 줄인지 되찾는다.
const TalkLine* source(const wchar_t* text) {
    const auto it = std::find_if(std::begin(lines), std::end(lines), [&](const TalkLine& line) {
        return std::find(line.text.begin(), line.text.end(), text) != line.text.end();
    });
    return it == std::end(lines) ? nullptr : it;
}

void check_family() {
    using R = Recollection;
    const auto fits = [](std::wstring_view s) {
        const auto split = s.find(L'\n');
        return split == s.npos ? s.size() <= 27 :
            split <= 27 && s.size() - split - 1 <= 27 && s.find(L'\n', split + 1) == s.npos;
    };

    for (auto kin : {Kin::parent, Kin::child, Kin::sibling, Kin::clan, Kin::spouse, Kin::sworn})
        for (auto tone : {tone_down, tone_up, tone_even})
            for (unsigned flags = 0; flags < 8; ++flags) {
                Voice v{kin, tone, bool(flags & 1), bool(flags & 2), bool(flags & 4)};
                hierarchy(v, 7);

                const auto valid = [&](const std::wstring& line) {
                    return !line.empty() && line.starts_with(address(v)) && fits(line);
                };

                const auto match = family_talk(v, Mood::shared, {}, 0);
                const auto miss = family_talk(v, Mood::unshared, {}, 0);
                check(valid(match) && valid(miss) && match != miss, "가족 화제 성패와 호칭");
                for (std::uint8_t dream = 0; dream < DREAM_COUNT; ++dream)
                    check(valid(family_talk(v, Mood::best, {true, dream, 0}, 0)), "가족에게 밝히는 포부");
                check(family_talk(v, Mood::best, {}, 0).empty() &&
                    family_talk(v, Mood::best, {true, 1, 0}, 1).empty(), "꿈 미등록과 기존 대사 차례 보존");

                if (kin == Kin::spouse || kin == Kin::sworn)
                    for (auto mood : {Mood::plain, Mood::awkward}) {
                        auto good = family_talk(v, mood, {true, 0, 20}, 0);
                        auto evil = family_talk(v, mood, {true, 0, -20}, 0);
                        auto neutral = family_talk(v, mood, {}, 0);
                        check(valid(good) && valid(evil) && valid(neutral) && good != evil && evil != neutral &&
                            neutral != good, "배우자와 의형제의 선악별 담화");
                    }

                for (auto reason : {R::rescue, R::release, R::betrayal, R::grudge, R::friend_, R::marriage}) {
                    Reaction pair{1, 2, reason, 0};
                    for (auto id : {1u, 2u}) {
                        auto line = family_memory(v, pair, id, Mood::plain);
                        check(reason == R::marriage && kin != Kin::spouse ? line.empty() : valid(line),
                            "가족 기억과 혼인 제한");

                        for (auto mood : {Mood::accept, Mood::decline, Mood::loyal, Mood::free}) {
                            auto reply = family_memory(v, pair, id, mood);
                            bool used = id == 2 && (mood == Mood::accept || mood == Mood::decline) &&
                                (reason == R::rescue || reason == R::release || reason == R::betrayal ||
                                 (reason == R::grudge && mood == Mood::decline));
                            check(used ? valid(reply) : reply.empty(), "가족 등용 결과와 기억 방향");
                        }
                    }
                }

                for (unsigned i = unsigned(Mood::accept); i <= unsigned(Mood::deny); ++i)
                    check(choose_line(lines, Mood(i), kin, {}, v.tone, 0) !=
                          choose_line(lines, Mood(i), kin, {}, v.tone, 1), "가족 응답 두 가지");
            }
}

int main() {
    const auto warning = L"군사를 나누면\n정작 이 성이 위태로워집니다.";
    check(spoken_closing(656,warning) != spoken_closing(440,warning) &&
          spoken_closing(1001,warning) == warning, "출진 간언 뒷말과 명부 밖 발언 보존");
    check_family();

    for (unsigned id=1; id<=1000; ++id) {
        for (const auto tone : {tone_down, tone_up, tone_even}) {
            for (int scene=0; scene<4; ++scene) {
                Voice v{Kin::none,tone};
                auto line = visit_words(id,v,scene);
                check(!line.empty() && line.size() <= 27, "방문·구원·복수 화법");
            }

            for (unsigned i=unsigned(Mood::accept); i<=unsigned(Mood::deny); ++i) {
                const auto mood = static_cast<Mood>(i);
                const auto* selected = choose_line(lines,mood,Kin::none,{true,0,0},tone,1);
                auto response = event_reply(id,mood,selected);
                const auto split = response.find(L'\n');
                check(!response.empty() && (split == response.npos ? response.size() <= 27 :
                    split <= 27 && response.size()-split-1 <= 27), "등용·처분 화법과 줄 길이");
            }
        }
    }

    check(visit_words(656, {Kin::sworn,tone_up}, 0).starts_with(L"형님") &&
          visit_words(1001, {}, 2) == initiative({},2), "호칭과 명부 밖 장수 보존");
    for (unsigned id = 1; id <= 1000; ++id) {
        for (auto tone : {tone_down, tone_up, tone_even}) {
            Voice speaker{Kin::none, tone};
            for (auto mood : {Mood::good, Mood::plain}) {
                auto line = personal_line(id, 0, speaker, mood, Recollection::none, 3);
                check(line == officer_lines[id - 1][tone] && *line && std::wstring_view(line).size() <= 27,
                      "명부 장수별 말투와 길이");
                check(!personal_line(id, 0, speaker, mood, Recollection::none, 4) &&
                      !personal_line(id, 0, speaker, mood, Recollection::grudge, 3) &&
                      !personal_line(id, 0, {Kin::child,tone}, mood, Recollection::none, 3),
                      "일반 담화 차례와 원한·혈연 우선");
            }
        }
    }

    for (auto tone : {tone_down, tone_up, tone_even}) {
        std::uint8_t stats[5]{};
        for (unsigned k = 0; k < 5; ++k) {
            stats[k] = 90;
            auto first = additional_line(k+1,stats,tone,0);
            auto next = additional_line(k+1,stats,tone,3);
            check(std::wstring_view(first) != next && std::wstring_view(first).size() <= 27 &&
                  std::wstring_view(next).size() <= 27 && next == additional_line(0,stats,tone,0),
                  "추가 장수 성격과 높은 능력에 따른 화제 교대");
            stats[k] = 0;
        }
    }

    std::puts("기본 장수 1000명 세 말투와 추가 장수 담화 검사 완료");
    for (unsigned id : {95,124,147,344,379,393,440,459,521,526,553,565,596,640,656,952,987})
        for (auto tone : {tone_down, tone_up, tone_even}) {
            Voice speaker{Kin::none, tone};
            const auto* personal = personal_line(id, 1, speaker, Mood::good, Recollection::none, 0);
            check(personal && std::wstring_view(personal).size() <= 27 &&
                  std::wstring_view(personal) != officer_lines[id - 1][tone], "기존 고정 화자의 두 담화 교대");
            check(!personal_line(id, 1, speaker, Mood::plain, Recollection::betrayal, 0) &&
                  !personal_line(id, 1, speaker, Mood::good, Recollection::grudge, 0) &&
                  !personal_line(id, 1, speaker, Mood::good, Recollection::none, 1) &&
                  !personal_line(id, 1, speaker, Mood::decline, Recollection::none, 0),
                  "배신·원한·일반 담화 순번과 거절 보존");
        }

    check(!personal_line(9051, 1, {}, Mood::plain, Recollection::none, 0), "가변 배역 번호 제외");
    for (auto [speaker, listener] : {std::pair{565,952}, {952,565}, {640,987}, {987,640}, {526,459}, {459,526},
                                    {656,952}, {147,952}}) {
        Voice relative{speaker == 656 || speaker == 147 ? Kin::sworn : Kin::spouse};
        const auto* line = personal_line(speaker, listener, relative, Mood::plain, Recollection::none, 0);
        check(line && std::wstring_view(line).find(L'\n') <= 27 &&
              std::wstring_view(line).substr(std::wstring_view(line).find(L'\n') + 1).size() <= 27 &&
              !personal_line(speaker, 1, relative, Mood::plain, Recollection::none, 0),
              "특정 배우자와 의형제만 쓰는 대사");
    }

    check(std::wstring_view(plot_advice(L"달리 할 일은 없습니까?")) ==
        L"이 계책은 접고\n다른 방책을 강구하심이 좋겠습니다.", "계략 재고 권유");
    constexpr auto other = L"단념해주십시오.\n분명 실패할 겁니다";
    check(plot_advice(other) == other && !plot_advice(nullptr), "다른 판단과 빈 말풍선 유지");
    using R = Recollection;

    const Reaction rescue{959, 147, R::rescue, 6}, betrayal{987, 694, R::betrayal, -8};
    Voice voice{};
    voice.same_force = true;
    voice.listener_role = 1;
    hierarchy(voice, 7);
    check(voice.tone == tone_up && initiative(voice, 2).starts_with(L"주공"), "군주에게 올리는 구원 대사");
    voice.listener_role = 7;
    hierarchy(voice, 3);
    check(voice.tone == tone_down && initiative(voice, 0).ends_with(L"찾아왔다."), "태수의 방문 말투");
    voice.kin = Kin::child;
    voice.listener_female = true;
    hierarchy(voice, 1);
    check(voice.tone == tone_up && initiative(voice, 0).starts_with(L"어머님") &&
          family_memory(voice, rescue, 147, Mood::good).starts_with(L"어머님"), "자녀가 군주여도 부모를 높임");
    voice.kin = Kin::sworn;
    voice.listener_female = false;
    hierarchy(voice, 1);
    check(initiative(voice, 2).starts_with(L"형님"), "의형제 연장자");
    voice.elder = true;
    hierarchy(voice, 7);
    check(initiative(voice, 1).starts_with(L"아우야"), "의형제 아우");

    for (auto kin : {Kin::none, Kin::parent, Kin::child, Kin::sibling, Kin::sworn, Kin::spouse, Kin::clan})
        for (auto tone : {tone_down, tone_up, tone_even})
            for (int scene = 0; scene < 4; ++scene) {
                auto text = initiative({kin, tone}, scene);
                check(!text.empty() && text.size() <= 55, "독립 행동 대사 길이");
            }

    check(remembered_distance(30, 30, rescue.trust) == 24 && remembered_distance(30, 30, betrayal.trust) == 38,
          "구조와 배신은 실제 상성 판정에 반대로 작용");
    for (int original = 0; original <= MAX_DISTANCE; ++original)
        for (int trust = -8; trust <= 6; ++trust)
            for (int shift = -10; shift <= 10; ++shift) {
                const int base = std::clamp(original + shift, 0, MAX_DISTANCE);
                const int after = remembered_distance(original, base, trust);
                check(after >= 0 && after <= MAX_DISTANCE && std::abs(after - original) <= 10 &&
                    (trust > 0 ? after <= base : trust < 0 ? after >= base : after == base), "거리와 보정 한도");
            }

    for (const auto tone : {tone_down, tone_up, tone_even}) {
        const auto reply = [tone](Reaction pair, unsigned speaker, Mood mood, Kin kin = Kin::none) {
            return memory_line(pair, speaker, mood, kin, tone);
        };

        check(reply(rescue, 959, Mood::good) != reply(rescue, 147, Mood::good), "구조자와 수혜자의 말 구분");
        check(reply(betrayal, 987, Mood::awkward) != reply(betrayal, 694, Mood::awkward), "배신 방향");

        for (auto pair : {rescue, betrayal}) {
            const auto yes = reply(pair, pair.other, Mood::accept), no = reply(pair, pair.other, Mood::decline);
            check(yes && no && yes != no && !reply(pair, pair.actor, Mood::accept), "등용 승낙과 거절 방향");
            check(!reply(pair, pair.other, Mood::shared) && !reply(pair, pair.other, Mood::loyal)
                && !reply(pair, pair.other, Mood::best, Kin::parent), "화제·충절·가족 대사 유지");
        }

        for (unsigned reason = 1; reason <= static_cast<unsigned>(R::recovery); ++reason)
            for (unsigned mood = 0; mood <= static_cast<unsigned>(Mood::deny); ++mood)
                for (unsigned speaker : {1u, 2u}) {
                    const auto kind = static_cast<R>(reason);
                    const auto* line = reply({1, 2, kind, 0}, speaker, static_cast<Mood>(mood),
                                             kind == R::marriage ? Kin::spouse : Kin::none);
                    if (line) check(std::wstring_view(line).size() <= 27, "기억 대사 한 줄 길이");
                }
    }

    const Speaker saint{true, 1, 60}, plain{true, 2, 0}, tyrant{true, 3, -60}, stranger{};
    check(moral({true, 0, 20}) == 0 && moral({true, 0, 19}) == 1 && moral({true, 0, -20}) == 2, "선악 경계");

    constexpr Mood moods[]{Mood::close, Mood::best, Mood::good, Mood::plain, Mood::awkward, Mood::shared,
        Mood::unshared};
    for (const auto mood : moods) {
        for (unsigned kin = 0; kin <= static_cast<unsigned>(Kin::sworn); ++kin) {
            for (const auto& who : {saint, plain, tyrant}) {
                unsigned kept = 0;
                for (unsigned turn = 0; turn < 12; ++turn) {
                    for (const std::uint8_t tone : {std::uint8_t{0}, std::uint8_t{1}, std::uint8_t{2},
                        std::uint8_t{0xff}}) {
                        const auto* text = choose_line(lines, mood, static_cast<Kin>(kin), who, tone, turn);
                        if (!text) {
                            kept += tone == 0;
                            continue;
                        }

                        const auto* line = source(text);
                        if (!line) {
                            check(false, "문장표에 있는 문장");
                            continue;
                        }

                        check(line->tag == (line->topic == Topic::dream ? who.dream : moral(who)), "선악과 꿈 갈래");
                        check(std::wstring_view(line->text[tone < 2 ? tone : 2]) == text, "말투");
                        const bool unkind = mood == Mood::awkward;
                        const bool awkward = line->topic == Topic::awkward || line->topic == Topic::parent_awkward ||
                            line->topic == Topic::child_awkward || line->topic == Topic::sibling_awkward ||
                            line->topic == Topic::clan_awkward;
                        check(awkward == unkind, "분위기와 대사");
                    }
                }

                const bool pair = kin >= static_cast<unsigned>(Kin::spouse), favorable = mood < Mood::plain;
                const unsigned expected = pair && favorable ? 6 : kin == 0 && mood == Mood::best ? 4 : 0;
                check(kept == expected, "원래 대사를 남기는 횟수");
            }
        }
    }

    Mood result{};
    check(recruitment(0x4e210, result) && result == Mood::accept, "평정 승낙");
    check(recruitment(0x66902, result) && result == Mood::decline, "교류 거절");
    check(recruitment(0x4e216, result) && result == Mood::loyal, "충절");
    check(recruitment(0x6690a, result) && result == Mood::free, "자유");
    for (auto id : {0, 0x4e20e, 0x4e20f, 0x4e212, 0x4e213, 0x4e214, 0x4e215, 0x4288cf, 0x668f7})
        check(!recruitment(id, result), "특수 사유 원문 보존");

    for (int i = 0; i < 9; ++i) {
        auto mood = static_cast<Mood>(static_cast<int>(Mood::accept) + i);
        check(!choose_line(lines, mood, Kin::none, stranger, 0, 0), "미등록 장수");

        for (unsigned char tone = 0; tone < 3; ++tone)
            for (unsigned char dream = 0; dream < 11; ++dream)
                for (auto who : {saint, plain, tyrant})
                    for (unsigned turn : {0u, 1u}) {
                        who.dream = dream;
                        for (int k = 0; k <= 6; ++k) {
                            auto text = choose_line(lines, mood, static_cast<Kin>(k), who, tone, turn);
                            const bool ambition = i == 0 && !turn;
                            const auto topic = k ? Topic::kin_reply : ambition ? Topic::ambition :
                                static_cast<Topic>(static_cast<int>(Topic::accept) + i);
                            const int tag = k ? i : ambition ? dream : moral(who);
                            check(text && *text &&
                                std::any_of(std::begin(lines), std::end(lines), [&](const TalkLine& l) {
                                return l.topic == topic && l.tag == tag && l.text[tone] == text;
                            }), "응답 상황 및 말투");
                        }
                    }
    }

    // 같은 자리에서 가족 관계와 선악이 다르면 문장도 다르다.
    const auto at = [&](Kin kin, const Speaker& who) { return choose_line(lines, Mood::plain, kin, who, tone_up, 0); };
    check(at(Kin::none, saint) != at(Kin::child, saint) && at(Kin::child, saint) != at(Kin::clan, saint),
        "가족 관계에 따른 차이");
    check(at(Kin::none, saint) != at(Kin::none, tyrant) && at(Kin::child, saint) != at(Kin::child, tyrant),
        "선악에 따른 차이");

    // 꿈과 선악을 모르는 장수는 가족 대사만 바꾼다.
    check(!at(Kin::none, stranger) && at(Kin::child, stranger), "신무장");
    // 이어서 말할 때 같은 문장이 바로 되풀이되지 않는다.
    for (unsigned turn = 0; turn < 12; ++turn)
        for (const auto mood : {Mood::best, Mood::good, Mood::plain, Mood::awkward})
            check(choose_line(lines, mood, Kin::none, saint, 0, turn)
                != choose_line(lines, mood, Kin::none, saint, 0, turn + 1), "되풀이");
    std::printf("담화 문장 %zu줄, 실패 %d\n", std::size(lines), failed);

    return failed != 0;
}
