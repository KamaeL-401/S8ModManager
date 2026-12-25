#pragma once
#include "soul_address.h"

namespace s8::pungun::soul {
// 기억을 먼저 들은 뒤의 담화. 빈 문장은 기존 선악별 대사와 원작의 차례를 유지한다.
inline std::wstring family_talk(const Voice& v, Mood mood, const Speaker& who, unsigned turn) {
    const auto say = [&](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return v.tone == tone_down ? down : v.tone == tone_up ? up : even;
    };

    std::wstring text = address(v);
    if (mood == Mood::shared || mood == Mood::unshared) {
        const bool match = mood == Mood::shared;
        switch (v.kin) {
        case Kin::parent:
            text += match ? L"호오, 그런 것까지 아느냐?\n어디, 더 들려다오." : L"허허, 이젠 내가 못 따라가겠구나.";
            break;
        case Kin::child:
            text += match ? L"그다음엔 어찌 됐습니까?\n조금만 더 들려주십시오!"
                : L"저… 죄송합니다만\n무슨 말씀인지 통 모르겠습니다.";
            break;
        case Kin::sibling:
            text += v.elder ? (match ? L"하하, 너도 그걸 좋아했더냐?" : L"넌 대체 그게 뭐가 재미있느냐?")
                            : (match ? L"저도 그 얘길 하려던 참인데요!"
                                : L"또 그 얘기십니까…\n전 딴 얘기가 듣고 싶은데요.");
            break;
        case Kin::sworn:
            text += v.elder
                ? (match ? L"하하하! 이래서 너와 잔을 나누면\n밤 가는 줄 모른다니까!"
                    : L"어허, 그것만은 나와 안 맞는구나.")
                            : (match ? L"아, 그 얘기라면 저도 한마디\n거들어도 되겠습니까?"
                                : L"그게 그리 재미있으십니까?\n전 영…");
            break;

        case Kin::spouse:
            text += match
                ? say(L"잠깐, 이리 좀 가까이 와 보아라.\n그래서 어찌 됐느냐?",
                    L"어머, 그게 정말이에요?\n어서 뒷얘기도 해 주세요.", L"허허, 그 얘기라면 밤새 들어도 좋겠소.")
                          : say(L"그 얘긴 이쯤 해 두자꾸나.", L"아직도 그 얘기를 하실 참이세요?",
                              L"그만, 그만! 귀에 못이 박히겠소.");
            break;

        case Kin::clan:
            text += match
                ? say(L"허허, 우리 집안에 말이 통하는 이가\n또 있었구나!",
                    L"그 얘기라면 저도 좀 압니다!\n집안 어른께 들은 게 있어서요.",
                    L"우리 집안에 이런 얘기를 나눌 이가\n또 있을 줄이야!")
                          : say(L"집안 어른들이나 좋아하실 얘기로구나.", L"글쎄요… 저는 영 흥이 안 납니다만.",
                              L"다들 그 얘기에 귀를 기울이던데\n나는 영 모르겠구려.");
            break;

        default: return {};
        }

        return text;
    }

    if (mood == Mood::best && who.known && turn % 4 == 0) {
        // 포부는 화자의 꿈, 속내를 털어놓는 말투는 두 사람의 관계로 정한다.
        constexpr const wchar_t* hopes[][3] = {
            {
                L"남한테는 비밀이다만…\n나도 한번 옥좌에 앉아 보고 싶구나.",
                    L"웃지 마십시오.\n저도 언젠가 옥좌에 오를 겁니다.",
                    L"이건 우리끼리 하는 말이오만…\n저 옥좌에 내가 앉으면 어떻겠소?"
            },
            {L"굶는 백성을 그냥 두고서야\n내 어찌 밥이 넘어가겠느냐.",
                L"백성들이 저리 굶주리는데\n제가 어찌 가만있겠습니까?",
                L"백성들이 굶어 죽는다는데\n나 혼자 배불러서야 쓰겠소?"},
            {L"내 솜씨를 다 보여 주려면\n아직 멀었다. 두고 보거라.",
                L"두고 보십시오.\n제 솜씨를 꼭 세상에 보이고 말겠습니다.",
                L"아직 내 솜씨의 반도 못 보였소.\n언제쯤 실컷 펼쳐 보려나…"},
            {L"두고 봐라. 내 앞에 제후들이\n줄지어 머리를 조아릴 날이 올 게다.",
                L"제후들이 제 눈치를 살필 날이 옵니다.\n꼭 그리 만들겠습니다.",
                L"천하의 제후들이 내 눈치를 살핀다…\n허허, 생각만 해도 좋구려."},
            {L"내 기어이 천하의 성마다\n우리 깃발을 꽂고 말겠다!",
                L"천하의 성마다 우리 깃발을 꽂는 날까지\n전 멈출 수 없습니다.",
                L"두고 보시오. 천하의 성마다\n우리 깃발을 꽂고야 말 테니!"},
            {L"내가 높은 벼슬에 오르면\n우리 집안도 좀 달라지겠지?",
                L"꼭 높은 벼슬에 오르겠습니다.\n집안 어른들께 자랑도 좀 하셔야지요.",
                L"내가 높은 벼슬에 오르면\n우리 집 대문도 좀 넓혀야겠구려."},
            {L"작아도 좋다. 고을 하나쯤은\n내 손으로 다스려 보고 싶구나.",
                L"작은 고을 하나라도 좋으니\n제 손으로 다스려 보고 싶습니다.",
                L"남의 눈치 볼 것 없이\n고을 하나만 내 뜻대로 다스려 봤으면…"},
            {L"하나라도 더 얻겠다고\n물려받은 땅을 잃을 순 없지.", L"물려받은 이 땅만은\n어떻게든 지켜 내겠습니다.",
                L"더 바랄 게 뭐 있소?\n물려받은 땅만 잘 지켜도 족하오."},
            {L"온 식구가 발 뻗고 잘 수 있다면\n난 그걸로 족하다.",
                L"다들 무사히 한자리에 모여\n밥 한 끼 먹을 수 있으면 좋겠습니다.",
                L"온 식구가 무사하면 그만이지,\n더 바랄 게 뭐 있겠소."},
            {L"벗이 위험에 빠졌다는데\n뒤늦게 달려가서야 무슨 소용이냐.",
                L"벗이 위태로우면 제가 먼저\n달려가야 하지 않겠습니까?",
                L"벗이 위급할 때 맨 먼저 달려가는 이가\n나였으면 좋겠소."},
            {L"산자락에 밭 한 뙈기만 생기면\n다 그만두고 거기서 살고 싶구나.",
                L"사실 전 산속에 묻혀\n밭이나 일구며 살고 싶습니다.",
                L"산자락에다 조그만 집 한 채 짓고\n밭이나 일구며 살면 어떻겠소?"}
        };

        static_assert(std::size(hopes) == DREAM_COUNT);
        const auto& hope = hopes[who.dream];
        text += say(hope[0], hope[1], hope[2]);

        return text;
    }

    if (mood != Mood::plain && mood != Mood::awkward) return {};

    const bool plain = mood == Mood::plain;
    if (v.kin == Kin::spouse) {
        if (moral(who) == 0)
            text += plain
            ? say(L"오늘은 내가 등불을 끄마.\n먼저 쉬거라.", L"오늘은 제가 등불을 끄겠습니다.\n먼저 쉬십시오.",
                L"오늘은 내가 등불을 끄겠소.\n먼저 쉬시오.")
                          : say(L"내 말이 모질었구나. 미안하다.", L"아… 제가 괜한 말을 했나 봐요.",
                              L"내 말이 너무 모질었나 보오.");
        else if (moral(who) == 2)
            text += plain
            ? say(L"우리 몫은 따로 챙겨 두었느냐?", L"우리 몫은 따로 챙겨 두셨습니까?", L"우리 몫은 따로 챙겨 두었소?")
                          : say(L"집안일까지 남에게 알리지 마라.", L"설마 남한테도 말씀하셨나요?",
                              L"쉿! 누가 들으면 어쩌려고 그러시오?");
        else
            text += plain
            ? say(L"오랜만에 둘이 밥상을 마주하자.", L"오늘 저녁은 함께 드시겠습니까?",
                L"오늘은 둘이 밥상을 마주합시다.")
                          : say(L"오늘은 이만하자. 말이 길어지겠구나.", L"그만하세요. 저도 화가 난단 말이에요.",
                              L"오늘은 이만합시다. 다툼이 될까 싶소.");
    } else if (v.kin == Kin::sworn) {
        if (moral(who) == 0)
            text += plain ? (v.elder ? L"혼자 끙끙 앓지 말고 내게 털어놔라." : L"또 혼자서 다 떠맡으실 셈입니까?")
                          : (v.elder ? L"됐다, 됐어. 내가 너무 다그쳤구나." : L"…이 아우가 잘못했습니다.");
        else if (moral(who) == 2)
            text += plain ? (v.elder ? L"우리가 손에 쥔 걸 남에게 내주지 마라." : L"그걸 왜 남에게 내주십니까!")
                          : (v.elder ? L"그날의 맹세는 다 잊었더냐!" : L"맹세까지 하고도 저를 의심하십니까?");
        else
            text += plain ? (v.elder ? L"처음 잔을 나누던 날이 생각나는구나." : L"처음 잔을 나누던 날, 기억나십니까?")
                          : (v.elder ? L"마음이 풀리면 그때 다시 잔을 나누자." : L"그만 물러가겠습니다… 화 푸십시오.");
    } else return {};

    return text;
}
} // namespace s8::pungun::soul
