#pragma once
#include "soul_address.h"

namespace s8::pungun::soul {
// 첫 칸은 1번 장수. 열 순서는 원작의 하대·공대·대등이다.
inline constexpr const wchar_t* officer_lines[][3] = {
#include "soul_portraits.inc"
};

static_assert(std::size(officer_lines) == 1000);

// 추가 장수는 고정 배역이 없으므로 현재 성격과 장점에 따라 화제를 고른다.
inline const wchar_t* additional_line(unsigned personality, const std::uint8_t (&stats)[5], unsigned tone,
    unsigned turn) {
    constexpr static const wchar_t* openings[][3] = {
        {L"한번 해 보자꾸나!", L"제가 먼저 나서겠습니다!", L"일단 부딪쳐 봅시다!"},
        {L"아직도 기다리라고?", L"이러다 날이 새겠습니다!", L"에잇, 내가 먼저 가겠소!"},
        {L"앉거라. 차가 식겠다.", L"따뜻할 때 한 잔 드세요.", L"이리 앉아 차나 한 잔 드시오."},
        {L"잠깐, 앞뒤가 맞질 않네.", L"잠시만요. 한 가지가 걸립니다.", L"가만… 처음부터 짚어 봅시다."},
        {L"설마 들은 사람은 없겠지?", L"이, 이만하면 되지 않을까요?", L"아무래도 마음이 놓이질 않소."}
    };

    constexpr static const wchar_t* interests[][3] = {
        {L"북소리만 듣고 진을 바꿔 보자.", L"진을 둘로 나눠 보시겠습니까?", L"선두의 깃발부터 바꿔 봅시다."},
        {L"자, 내 활을 한번 당겨 봐라.", L"한번 활을 겨뤄 보시겠습니까?", L"오랜만에 활이나 쏩시다."},
        {L"저 돌 하나만 물려 주겠나?", L"그 수까진 미처 못 읽었습니다.", L"허, 그 한 수에 다 잡혔구려."},
        {L"장에 나가 곡식값 좀 묻고 오게.", L"올해 보리 값은 좀 내렸습니까?", L"요즘 비단 값이 제법 나갑디다."},
        {L"자네 얘길 좀 더 듣고 싶네.", L"그분을 저도 뵐 수 있을까요?", L"우리 사이에 무슨 사양이오?"}
    };

    const unsigned column = tone < 2 ? tone : static_cast<unsigned>(tone_even);
    if (turn % 6 == 0 && personality >= 1 && personality <= std::size(openings))
        return openings[personality - 1][column];

    const auto best = std::max_element(std::begin(stats), std::end(stats));
    return interests[best - stats][column];
}

inline const wchar_t* personal_line(unsigned id, unsigned listener, const Voice& v, Mood mood,
                                    Recollection memory, unsigned turn) {
    if ((mood != Mood::good && mood != Mood::plain) || memory == Recollection::grudge ||
        memory == Recollection::betrayal || turn % 3 != 0) return nullptr;

    if (v.kin == Kin::spouse) {
        if (id == 565 && listener == 952) return L"어머, 또 문밖에 서 계세요?\n오늘은 시녀들도 다 물렸는걸요.";
        if (id == 952 && listener == 565)
            return L"내, 내가 언제 활을 무서워했다고…\n그런데 그 화살은 좀 내려놓지 않겠소?";
        if (id == 640 && listener == 987) return L"또 갑옷을 입은 채 주무시려고요?\n잠깐만요. 제가 풀어 드릴게요.";
        if (id == 987 && listener == 640) return L"하하하! 오늘은 어디로 가고 싶소?\n내 말을 내오라 하리다!";
        if (id == 526 && listener == 459) return L"방금 지은 시가 한 수 있소.\n그대가 먼저 들어 보겠소?";
        if (id == 459 && listener == 526) return L"또 밤새 붓을 잡고 계셨습니까?\n제게도 보여 주시겠어요?";

        return nullptr;
    }

    if (v.kin == Kin::sworn && listener == 952) {
        if (id == 656) return L"형님, 또 혼자 끙끙 앓고 계슈?\n이 아우한테도 좀 털어놓으시구려!";
        if (id == 147) return L"형님, 무슨 걱정이라도 있으십니까?\n이 아우에게도 일러 주십시오.";
    }

    if (v.kin != Kin::none) return nullptr;

    const auto say = [&](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return v.tone == tone_down ? down : v.tone == tone_up ? up : even;
    };

    if (!id || id > std::size(officer_lines)) return nullptr;

    const auto* line = officer_lines[id - 1][v.tone < 2 ? v.tone : static_cast<unsigned>(tone_even)];
    if (turn % 6 != 0) return line;

    switch (id) {
    case 95: return say(L"하하, 자네도 눈치챘나?", L"하하하, 제 짐작이 맞았군요.", L"하하, 나도 그 생각을 했소!");
    case 124:
        return say(L"이리 앉게. 내 술을 따르지.", L"오늘은 제가 한 잔 올리겠습니다.",
            L"자, 한 잔 받으시오. 사양 말고!");
    case 147: return say(L"음, 자네라면 말이 통하겠군.", L"소인도 같은 생각이옵니다.", L"음… 소인도 그리 생각하오.");
    case 344: return say(L"흠… 자네 눈에도 그리 보이나?", L"글쎄요… 과연 그럴까요?", L"허어, 그건 미처 몰랐구려…");
    case 379:
        return say(L"후후, 제법인걸. 더 해 보게.", L"후후, 저도 한 말씀 올려도 될는지요?",
            L"후후, 내 귀가 번쩍 뜨이는구려.");
    case 393:
        return say(L"잠깐, 붓을 좀 빌려주겠나?", L"한 가지 여쭈어도 되겠사옵니까?",
            L"잠시만… 그 말씀을 적어 두고 싶소.");
    case 440:
        return say(L"그런가. 허면 한 가지 더 묻겠네.", L"허면 한 가지만 더 여쭙겠습니다.",
            L"그렇다면… 한 가지 더 물어도 되겠소?");
    case 459: return say(L"어머, 그런 일도 있었느냐?", L"맙소사… 정말이시옵니까?", L"어머나… 처음 듣는 이야기예요.");
    case 521:
        return say(L"하하하! 자네, 날 웃기는 재주가 있군.", L"하하, 제가 한발 늦었군요.",
            L"하하하! 그대와는 밤을 새워도 좋겠소.");
    case 526:
        return say(L"흠… 한 수 읊어 볼까?", L"그 말씀을 들으니 시 한 수가 떠오릅니다.",
            L"가만… 그 말은 꼭 시구 같구려.");
    case 553: return say(L"그래, 자네라면 어찌하겠나?", L"그래서요? 그 뒤가 궁금합니다.", L"그래서 그 뒤엔 어찌 됐소?");
    case 565:
        return say(L"어머, 왜 거기서 말을 끊어?", L"후훗, 설마 그걸로 끝은 아니겠죠?",
            L"어머, 벌써 끝이에요? 더 해 봐요.");
    case 596:
        return say(L"오, 그건 나도 한번 해 볼까.", L"과연… 이 조운, 한 수 배웠습니다.", L"그 말씀, 내 잊지 않으리다.");
    case 640:
        return say(L"그래, 이리 가까이 오너라.", L"어머… 제 이야기도 들어주시겠어요?", L"후후, 이제 제 차례인가요?");
    case 656: return say(L"뭐야, 벌써 가려구? 한잔하고 가!", L"하하하, 술 한잔 올리겠수!", L"좋았어! 자, 한잔하자구!");
    case 952:
        return say(L"이거 참, 자네를 붙들고 말이 길었군.", L"허허, 제가 또 말이 길어졌군요.",
            L"이런, 내 얘기만 늘어놓았구려.");
    case 987:
        return say(L"으하하하! 제법 배짱이 있구나!", L"하하! 그거야 제가 잘 알지요!",
            L"으하하! 그대, 꽤 재미있는 사람이군!");
    default: return line;
    }
}
}
