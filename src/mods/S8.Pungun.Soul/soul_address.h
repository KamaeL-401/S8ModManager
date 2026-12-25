#pragma once
#include "soul_reactions.h"
#include <string>

namespace s8::pungun::soul {
struct Voice {
    Kin kin = Kin::none;
    std::uint8_t tone = tone_even;
    bool speaker_female = false, listener_female = false, elder = false;
    bool same_force = false;
    unsigned listener_role = 0;
};

// 같은 세력 안에서 지휘 관계가 분명할 때만 원작 말투를 보정한다.
inline void hierarchy(Voice& v, unsigned role) {
    if (v.kin == Kin::parent) v.tone = tone_down;
    else if (v.kin == Kin::child) v.tone = tone_up;
    else if (v.kin == Kin::sworn || v.kin == Kin::sibling) v.tone = v.elder ? tone_down : tone_up;
    else if (v.kin == Kin::none && v.same_force) {
        const auto tier = [](unsigned r) { return r <= 3 ? r : r <= 6 ? 4u : 5u; };
        if (role && role <= 7 && v.listener_role && v.listener_role <= 7 && tier(role) != tier(v.listener_role))
            v.tone = tier(role) < tier(v.listener_role) ? tone_down : tone_up;
    }
}

inline const wchar_t* address(const Voice& v) {
    switch (v.kin) {
    case Kin::child: return v.listener_female ? L"어머님, " : L"아버님, ";
    case Kin::parent: return L"얘야, ";
    case Kin::sibling: case Kin::sworn:
        if (v.elder) return L"아우야, ";
        if (v.listener_female) return v.speaker_female ? L"언니, " : L"누님, ";

        return v.speaker_female ? L"오라버니, " : L"형님, ";
    case Kin::spouse: return v.listener_female ? L"여보, " : L"서방님, ";
    case Kin::clan: return L"";
    default:
        if (v.tone != tone_up || !v.same_force) return L"";

        switch (v.listener_role) {
        case 1: return L"주공, ";
        case 2: return L"도독, ";
        case 3: return L"태수님, ";
        case 4: case 5: case 6: return L"군사님, ";
        default: return L"";
        }
    }
}

inline std::wstring initiative(const Voice& v, int scene) {
    const auto say = [&](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return v.tone == tone_down ? down : v.tone == tone_up ? up : even;
    };

    std::wstring text = address(v);
    if (v.kin == Kin::clan) text = L"한집안의 정을 생각하니\n";

    switch (scene) {
    case 0:
        text += say(L"날 구해 준 일이 생각나 찾아왔다.", L"구해 주신 은혜를 잊지 못해 찾아뵈었습니다.",
            L"그날의 은혜가 생각나 찾아왔소.");
        break;
    case 1:
        text += say(L"무사한 네 얼굴을 보니 마음이 놓인다.", L"이렇게 찾아 주시니 제가 더 고맙습니다.",
            L"이리 건강한 모습을 보니 반갑소.");
        break;
    case 2:
        text += say(L"이번엔 내가 널 돕겠다. 힘을 내라!", L"이제 제가 은혜를 갚겠습니다. 버텨 주십시오!",
            L"그날의 빚을 갚으러 왔소. 힘을 내시오!");
        break;
    default:
        text += say(L"오늘은 그날의 원한을 갚겠다!", L"지난 원한을 오늘 풀겠습니다!",
            L"묵은 원한을 오늘 이 자리에서 풀겠소!");
    }

    return text;
}

// 가족 호칭 뒤에 '그대'나 '너'가 섞이지 않도록 가족의 기억에는 별도 문장을 쓴다.
inline std::wstring family_memory(const Voice& v, Reaction memory, unsigned speaker, Mood mood) {
    if (v.kin == Kin::none || memory.reason == Recollection::none) return {};

    const bool actor = memory.actor == speaker;
    const auto say = [&](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return v.tone == tone_down ? down : v.tone == tone_up ? up : even;
    };

    std::wstring text = address(v);
    if (mood == Mood::accept || mood == Mood::decline) {
        if (actor) return {};

        const bool accept = mood == Mood::accept;
        switch (memory.reason) {
        case Recollection::rescue:
            text += accept
                ? say(L"날 살린 은혜를 이제 갚으마.", L"목숨을 구해 주셨으니 따르겠습니다.",
                    L"이 목숨, 이제부터 함께 쓰겠소.")
                           : say(L"날 구해 준 은혜는 달리 갚으마.", L"구해 주신 은혜는 달리 갚겠습니다.",
                               L"은혜는 잊지 않았지만 따를 수 없소.");
            break;

        case Recollection::release:
            text += accept
                ? say(L"좋다! 이번엔 내가 널 도우마.", L"그날의 은혜, 이제 갚겠습니다!",
                    L"좋소! 풀어 준 빚을 갚아야지.")
                           : say(L"날 풀어 준 건 고맙지만 갈 수 없다.", L"풀어 주셨지만 따를 수는 없습니다.",
                               L"풀어 준 건 고맙지만 갈 수 없소.");
            break;

        case Recollection::betrayal:
            text += accept
                ? say(L"이번만은 다시 믿고 따라가마.", L"다시 한번 믿고 따르겠습니다.", L"이번만은 다시 믿고 따르겠소.")
                           : say(L"날 버려 놓고 이제 와 따르라니!", L"저를 버리신 분을 따를 수는 없습니다.",
                               L"한 번 버림받고 또 어찌 따르겠소?");
            break;

        case Recollection::grudge:
            if (accept) return {};

            text += say(L"내 혈육을 베고도 날 부른단 말이냐!", L"제 혈육을 베고도 절 부르십니까!",
                L"내 혈육을 벤 이를 따르라니… 싫소!");
            break;
        default: return {};
        }

        return text;
    }

    if (mood != Mood::good && mood != Mood::best && mood != Mood::plain && mood != Mood::awkward) return {};
    if (mood == Mood::awkward && memory.reason != Recollection::betrayal &&
        memory.reason != Recollection::grudge) return {};

    switch (memory.reason) {
    case Recollection::rescue:
        text += actor
            ? say(L"그날 구해 낸 보람이 있구나.", L"그날 무사하셔서 참 다행입니다.", L"그날 무사해 참 다행이오.")
                      : say(L"그날 날 구한 일을 어찌 잊겠느냐.", L"구해 주신 은혜, 잊지 않겠습니다.",
                          L"그날의 은혜는 잊지 않겠소.");
        break;

    case Recollection::betrayal:
        text += actor
            ? say(L"그래… 먼저 등을 돌린 건 나다.", L"제가 무슨 낯으로 뵙겠습니까…", L"먼저 등을 돌린 건 나였소.")
                      : say(L"그날 왜 날 버렸느냐? 어째서!", L"어찌 절 두고 가실 수가 있었습니까…",
                          L"나를 저버린 까닭이나 들어 봅시다.");
        break;

    case Recollection::promise:
        text += actor
            ? say(L"거 보아라. 내 약조를 지켰지?", L"제가 약조를 잊을 리 있겠습니까?",
                L"내가 뭐랬소? 꼭 지키겠다고 했잖소.")
                      : say(L"약속을 지켜 주니 기특하구나.", L"약속을 지켜 주셔서 고맙습니다.",
                          L"약조를 지켜 주어 고맙소.");
        break;

    case Recollection::release:
        text += actor
            ? say(L"그날 포승을 풀어 주길 잘했구나.", L"그날 풀어 드려 다행이었습니다.",
                L"그날 포승을 풀어 주길 잘했소.")
                      : say(L"날 풀어 준 그날을 잊지 않으마.", L"그날 절 풀어 주실 줄은 몰랐습니다.",
                          L"그때 날 어찌 풀어 줄 맘이 들었소?");
        break;

    case Recollection::friend_:
        text += say(L"허허, 내 말이 바로 그 말이다!", L"이런 말을 또 누구한테 하겠습니까.",
            L"허허, 이래서 만나면 밤이 짧다니까.");
        break;
    case Recollection::grudge:
        text += actor
            ? say(L"안다! 내가 베라 했다… 내가.", L"그날 베라 명한 건… 접니다.", L"내가 베라 했소. 변명은 않겠소.")
                      : say(L"내 혈육을 벤 일을 잊은 게냐!", L"제 혈육을 베고도 태연하십니까!",
                          L"내 혈육을 베던 그 칼… 잊지 않았소.");
        break;

    case Recollection::marriage:
        if (v.kin != Kin::spouse) return {};

        text += say(L"우리 혼례를 올리던 날이 생각나는구나.", L"혼례 날엔 어찌나 떨리던지…",
            L"허허, 우리 혼례 날도 꼭 이랬지요.");
        break;
    default: return {};
    }

    return text;
}
} // namespace s8::pungun::soul
