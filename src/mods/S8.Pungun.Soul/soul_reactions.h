#pragma once
#include "soul_score.h"
#include "soul_talk.h"

namespace s8::pungun::soul {
enum class Recollection : std::uint8_t {
    none, rescue, betrayal, promise, friend_, marriage, promotion, demotion, fall, recovery, release, grudge
};

struct Reaction {
    std::uint16_t actor, other;
    Recollection reason;
    std::int8_t trust;
};

static_assert(sizeof(Reaction) == 6);

inline int remembered_distance(int original, int base, int trust) {
    if (!trust || original > MAX_DISTANCE) return base;
    constexpr int limit = static_cast<int>(MAX_SHIFT);
    return std::clamp(base - trust, std::max(0, original - limit), std::min(MAX_DISTANCE, original + limit));
}

// 담화와 등용의 결과가 확정된 뒤에만 사용한다. 특수한 거절 사유와 화제의 성패는 원래 문장에 맡긴다.
inline const wchar_t* memory_line(Reaction memory, unsigned speaker, Mood mood, Kin kin, std::uint8_t tone) {
    using R = Recollection;
    const bool actor = speaker == memory.actor;

    const auto say = [tone](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return tone == tone_down ? down : tone == tone_up ? up : even;
    };

    if (memory.reason == R::none || (kin != Kin::none && !(kin == Kin::spouse && memory.reason == R::marriage)))
        return nullptr;
    if (memory.reason == R::grudge && !actor && (mood == Mood::decline || mood == Mood::awkward))
        return say(L"내 혈육을 벤 네놈을 믿으라고!", L"제 혈육을 베고도 그런 말씀이 나오십니까!",
            L"내 혈육을 벤 일을 벌써 잊었소?");
    if (memory.reason == R::release && !actor && mood == Mood::accept)
        return say(L"좋다! 날 풀어 준 보람이 있을 게다.", L"그날 풀어 주신 은혜, 이제 갚겠습니다!",
            L"함께 갑시다. 날 풀어 준 빚도 있으니.");
    if (memory.reason == R::release && !actor && mood == Mood::decline)
        return say(L"날 풀어 준 은혜는 달리 갚으마.", L"풀어 주신 은혜는 다른 길로 갚겠습니다.",
            L"그 은혜는 잊지 않았으나 따를 수는 없소.");

    if (mood == Mood::accept) {
        if (memory.reason == R::rescue && !actor)
            return say(L"날 살려 준 너라면 기꺼이 따르마!", L"살려 주신 이 목숨, 기꺼이 바치겠습니다!",
                L"좋소! 그대가 살려 준 목숨 아니오?");
        if (memory.reason == R::promise && !actor)
            return say(L"약속을 지킨 너를 믿고 따르마.", L"약조를 지키신 분이니 따르겠습니다.",
                L"약조를 지킨 그대를 믿고 따르겠소.");
        if (memory.reason == R::friend_)
            return say(L"벗이 부르는데 어찌 마다하랴.", L"친구 좋다는 게 뭡니까! 저도 가겠습니다.",
                L"벗이여, 그 말을 기다렸소!");
        if (memory.reason == R::betrayal && !actor)
            return say(L"다시 믿어 보마. 이번엔 저버리지 마라.", L"이번에는 저를 저버리지 않으시리라 믿겠습니다.",
                L"이번만은 그대를 다시 믿어 보겠소.");

        return nullptr;
    }

    if (mood == Mood::decline) {
        if (memory.reason == R::betrayal && !actor)
            return say(L"한 번 등을 돌린 널 어찌 믿겠느냐.", L"저를 버리신 그날을 잊지 못합니다.",
                L"한 번 나를 저버린 이를 어찌 따르겠소.");
        if (memory.reason == R::rescue && !actor)
            return say(L"살려 준 은혜는 다른 길로 갚으마.", L"구해 주신 은혜는 다른 길로 갚겠습니다.",
                L"은혜는 잊지 않았소만, 따를 수는 없소.");
        return nullptr;
    }

    if (mood == Mood::awkward) {
        if (memory.reason == R::betrayal)
            return actor ? say(L"그때는 나도… 아니다, 됐다.", L"그날 일은… 면목이 없습니다.",
                L"허나 그때는… 아니, 변명은 않겠소.")
                         : say(L"그날 날 버릴 때는 언제고!", L"그리 쉽게 절 버리시더니…",
                             L"나를 저버린 그대가 할 말이오?");
        if (memory.reason == R::rescue && !actor)
            return say(L"날 구해 줬어도 그 말엔 동의 못 한다.", L"은인께도 이 말씀만은 드려야겠습니다.",
                L"은인이라 해도 이 일은 뜻이 다르오.");
        return nullptr;
    }

    if (mood != Mood::best && mood != Mood::good && mood != Mood::plain)
        return nullptr;

    switch (memory.reason) {
    case R::release:
        return actor ? say(L"널 풀어 주길 잘했구나.", L"그날 무사히 돌아가셔서 다행입니다.",
            L"그대를 풀어 주길 잘했소.")
                     : say(L"그때 날 풀어 준 건 뜻밖이었다.", L"그때는 영락없이 목이 달아날 줄 알았습니다.",
                         L"그때 어찌 날 풀어 줄 생각을 다 했소?");
    case R::grudge:
        return actor ? say(L"네 혈육을 벤 나를 원망하겠지…", L"제가 그리 명했으니… 절 원망하십시오.",
            L"그대의 혈육을 벤 건 나요. 원망도 달게 받겠소.")
                     : say(L"네 얼굴만 봐도 죽은 내 식구가 떠오른다!", L"제 혈육은… 꼭 베셔야만 했습니까?",
                         L"내 식구를 죽인 이와 마주 앉게 될 줄이야…");
    case R::rescue:
        return actor ? say(L"그날 널 구한 보람이 있구나.", L"그날 무사히 빠져나오셔서 다행입니다.",
            L"그날 그대를 구하길 잘했소.")
                     : say(L"날 구해 준 일은 잊지 않았다.", L"그날 구해 주신 은혜를 어찌 잊겠습니까.",
                         L"그날 내민 손을 아직도 기억하오.");
    case R::betrayal:
        return actor ? say(L"널 저버린 내가 이리 마주 앉다니.", L"한때 등을 돌린 저와도 말씀을 나눠 주시는군요.",
            L"그대를 저버린 뒤로 이런 자리는 오랜만이오.")
                     : say(L"지난 일은 잠시 접고 네 말을 들어 보마.", L"오늘은 지난 일을 접고 말씀을 듣겠습니다.",
                         L"지난 일은 잠시 접어 두고 이야기합시다.");
    case R::promise:
        return actor ? say(L"너와 한 약속인데 어찌 잊겠느냐.", L"약속을 지킬 수 있어 기뻤습니다.",
            L"그대와의 약조를 지켜 다행이오.")
                     : say(L"정말 약속을 지켰구나! 장하다.", L"그 약속을 잊지 않으셨군요. 고맙습니다.",
                         L"허허, 역시 그대는 약속을 어기는 법이 없소.");
    case R::friend_:
        return say(L"허허, 너 같은 벗을 또 어디서 얻겠느냐.", L"제가 참 좋은 벗을 뒀지 뭡니까.",
            L"벗이여, 오늘은 좀 오래 있다 가시오.");
    case R::marriage:
        if (kin != Kin::spouse) return nullptr;

        return say(L"혼례를 올리던 날도 네가 이리 웃었지.", L"혼례를 올리던 날이 생각납니다.",
            L"우리 혼례를 올리던 날이 떠오르는구려.");
    case R::promotion:
        return say(L"벼슬이 오르니 잠잘 틈도 없구나.", L"벼슬이 오르면 한가해질 줄 알았습니다만…",
            L"벼슬이 오르니 잠만 줄었소. 허허…");
    case R::demotion:
        return say(L"벼슬이 낮아지니 찾아오는 이도 뜸하구나.", L"제가 밀려나니 다들 발길을 끊더군요…",
            L"자리가 낮아지니 문간이 다 한산하오.");
    case R::fall:
        return say(L"흩어진 옛 동료들은 무사할까.", L"옛 동료들이 어디서 지내는지 궁금합니다.",
            L"함께하던 이들이 흩어지니 적적하오.");
    case R::recovery:
        return say(L"다시 일어서기까지 참으로 길었구나.", L"다시 일어선 지금도 그 시절을 잊지 않습니다.",
            L"다시 일어서니 옛 고생이 떠오르오.");
    default: return nullptr;
    }
}
} // namespace s8::pungun::soul
