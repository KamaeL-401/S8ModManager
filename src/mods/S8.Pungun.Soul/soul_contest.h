#pragma once
#include "soul_address.h"
#include "soul_contest_words.h"

namespace s8::pungun::soul {

inline std::wstring contest_line(const Voice& voice, bool debate, ContestPart part,
                                 unsigned dream, int good, bool enemy, Recollection memory, bool recipient,
                                 unsigned speaker = 0) {
    const auto say = [&](const wchar_t* down, const wchar_t* up, const wchar_t* even) {
        return voice.tone == tone_down ? down : voice.tone == tone_up ? up : even;
    };

    std::wstring line = address(voice);
    const unsigned style = style_of(speaker);
    const unsigned column = voice.tone < 2 ? voice.tone : static_cast<unsigned>(tone_even);
    line += contest_words[style][(debate ? 4 : 0) + static_cast<unsigned>(part)][column];

    // 발언 순서마다 다른 문장을 골라, 화법이 같은 두 사람도 끝말을 되풀이하지 않는다.
    namespace replies = contest_replies;
    const bool answering = part == ContestPart::winner || part == ContestPart::draw_reply;
    const unsigned variant = variant_of(speaker);

    constexpr unsigned manners[][2] = {
        {1, 3}, {0, 3}, {0, 1}, {1, 2}, {2, 3}, {2, 1},
        {2, 0}, {1, 0}, {3, 1}, {0, 3}, {3, 0}, {3, 2}
    };

    const unsigned manner = speaker == 656 ? 0 : speaker == 147 ? 1 : speaker == 440 ? 2 :
        manners[style][(variant >> 1) & 1];
    const unsigned row = manner + (answering ? 4 : 0);
    const unsigned habit = (variant + manner) % 4;
    const wchar_t* reply;
    if (recipient && memory == Recollection::grudge)
        reply = replies::blood[row][column];
    else if (enemy || (recipient && memory == Recollection::betrayal))
        reply = replies::hostile[row][column];
    else if (voice.kin == Kin::spouse)
        reply = debate ? replies::couple_debate[row][column] : replies::couple_duel[row][column];
    else if (voice.kin == Kin::parent)
        reply = debate ? replies::parent_debate[row] : replies::parent_duel[row];
    else if (voice.kin == Kin::child)
        reply = debate ? replies::child_debate[row] : replies::child_duel[row];
    else if (voice.kin == Kin::sworn || voice.kin == Kin::sibling || voice.kin == Kin::clan)
        reply = replies::kin[row][column];
    else if (recipient && (memory == Recollection::rescue || memory == Recollection::release))
        reply = replies::thanks[row][column];
    else if (memory == Recollection::friend_)
        reply = replies::companion[row][column];
    else if (speaker == 656)
        reply = say(L"하하하! 한 번 더 하자구!", L"한 번만 더 상대해 주시겠수?", L"어이, 벌써 끝낼 셈이우?");
    else if (speaker == 987)
        reply = say(L"다시 이 몸을 상대할 테냐!", L"한 번만 더 겨뤄 주시지요!", L"흥, 한 번 더 덤벼 보시오!");
    else if (speaker == 565)
        reply = say(L"후훗, 이번엔 좀 놀랐지?", L"어머, 설마 지치신 건 아니죠?", L"후훗, 한 번 더 어때요?");
    else if (speaker == 521)
        reply = say(L"하하하! 자네 같은 자가 또 있을까!", L"하하, 오늘은 퍽 즐거웠습니다.",
            L"하하하! 그대 제법이구려!");
    else if (speaker == 147)
        reply = say(L"음, 제법이로구나.", L"소인, 또 한 수 청하겠습니다.", L"소인이 다시 청해도 되겠소?");
    else if (speaker == 440 && debate)
        reply = say(L"허면 이 경우는 어찌 보나?", L"허면 한 가지 더 여쭈어도 될는지요?", L"허면 한 가지만 더 묻겠소.");
    else if (answering && good >= 20)
        reply = debate ? replies::kind_debate[manner][column] : replies::kind_duel[manner][column];
    else if (answering && good <= -20)
        reply = debate ? replies::cruel_debate[manner][column] : replies::cruel_duel[manner][column];
    else if (answering)
        reply = debate ? replies::plain_debate[manner][column] : replies::plain_duel[manner][column];
    else if (good >= 20 && habit == 1)
        reply = debate
        ? say(L"네 말도 다시 생각해 보마.", L"아까 그 말씀을 더 듣고 싶습니다.", L"그런 생각은 어찌 하셨소?")
                       : say(L"어깨는 괜찮으냐?", L"혹 팔을 다치시진 않으셨는지요?", L"잠깐, 손에 피가 난 건 아니오?");
    else if (good >= 20 && habit == 2)
        reply = debate
        ? say(L"내가 언성을 너무 높였구나.", L"목이 마르실 텐데 물 좀 드릴까요?", L"이제 물 한 모금 나눕시다.")
                       : say(L"다리가 풀렸으면 내게 기대거라.", L"손을 잡으십시오. 부축해 드리지요.",
                           L"잠시 그늘에서 쉬었다 갑시다.");
    else if (good >= 20 && habit == 3)
        reply = debate
        ? say(L"끝까지 들어 주니 고맙구나.", L"제 말이 거슬렸다면 용서하십시오.", L"말이 좀 거칠었어도 이해해 주시오.")
                       : say(L"그런 솜씨를 어디서 익혔느냐?", L"제게도 그 수를 가르쳐 주십시오.",
                           L"그런 솜씨라면 누구라도 탐내겠소.");
    else if (good >= 20)
        reply = debate ? say(L"아까 그 말은 새겨 두마.", L"말씀 잘 들었습니다.", L"아까 그 말씀은 일리가 있소.")
                       : say(L"다친 데는 없느냐?", L"다치신 곳은 없으십니까?", L"몸은 괜찮으시오?");
    else if (good <= -20 && habit == 1)
        reply = debate
        ? say(L"네 그 말, 잊지 않으마.", L"밖에서도 그리 말씀하실지…", L"남들 앞에서도 큰소리쳐 보시구려.")
                       : say(L"네 약점은 똑똑히 봤다.", L"다음엔 어딜 노릴지 알겠습니다.",
                           L"흥, 허점이 하나 보이더군.");
    else if (good <= -20 && habit == 2)
        reply = debate
        ? say(L"쯧, 잔꾀 하나는 쓸 만하군.", L"참 잘도 둘러대시는군요.", L"그 좋은 머리를 어디에 쓰시려나…")
                       : say(L"등 뒤도 조심하거라.", L"등 뒤도 살피셔야 할 겁니다.",
                           L"칼에 눈이 달린 건 아니니 조심하시오.");
    else if (good <= -20 && habit == 3)
        reply = debate
        ? say(L"그 잘난 혀가 얼마나 가나 보자.", L"그 고집이 언제까지 갈지 궁금하군요.",
            L"그 고집으로 얼마나 버티시려나…")
                       : say(L"흥, 실전에서도 그리 해 보거라.", L"전장에서는 어떠실지 궁금하군요.",
                           L"다음엔 갑옷을 두르고 오시오.");
    else if (good <= -20)
        reply = debate ? say(L"흥, 다음엔 어디 두고 보자.", L"다음에도 그리 말씀하실지…", L"흥, 두고 봅시다.")
                       : say(L"다음엔 급소를 노리겠다.", L"다음에는 사양하지 않겠습니다.",
                           L"다음엔 목숨을 걸고 겨뤄 봅시다.");
    else if (habit == 1)
        reply = debate
        ? say(L"처음에 뭐라 했더라?", L"처음 하신 말을 다시 듣고 싶습니다.", L"잠깐, 아까 무슨 말부터 했더라?")
                       : say(L"그 발놀림은 기억해 두마.", L"그 발놀림에 눈을 뗄 수 없었습니다.",
                           L"발이 어찌 그리 빠르시오?");
    else if (habit == 2)
        reply = debate
        ? say(L"네 얘길 들으니 문득 떠오른 게 있다.", L"참, 한 가지 더 여쭈어도 될까요?",
            L"가만, 문득 생각나는 게 있소.")
                       : say(L"자, 땀부터 닦거라.", L"이런, 옷이 땀에 흠뻑 젖었습니다.",
                           L"후우… 물 한 모금만 마십시다.");
    else if (habit == 3)
        reply = debate
        ? say(L"나중에 다시 얘기하자꾸나.", L"또 이야기 나눌 수 있겠습니까?", L"언제 술 한잔하며 더 들어 봅시다.")
                       : say(L"훗날 꼭 다시 겨뤄 보자.", L"언제고 다시 뵙고 싶습니다.",
                           L"이 다음에 날을 잡아 또 겨룹시다.");
    else {
        switch (dream) {
        case 0: case 6:
            reply = say(L"내 곁에 자네 같은 이가 있으면…", L"언제 제 처소에도 들러 주십시오.",
                L"내 곁에 그대 같은 이가 있었으면 좋겠소.");
            break;
        case 2:
            reply = say(L"다음엔 다른 수를 보여 주마.", L"벌써 한 수 떠올랐습니다.", L"가만… 그때 이렇게 했다면?");
            break;
        case 3: case 4: case 5:
            reply = say(L"어떠냐, 한 번 더 하겠느냐?", L"다시 한번 청해도 되겠습니까?", L"어떻소, 한 번 더?");
            break;
        case 8: case 10:
            reply = say(L"잠시 쉬었다 가자꾸나.", L"오늘은 이만 물러가겠습니다.", L"잠시 쉬었다 갑시다.");
            break;
        default:
            reply = say(L"다음에도 잘 부탁하마.", L"다음에도 상대해 주십시오.", L"다음에 꼭 다시 겨뤄 봅시다.");
            break;
        }
    }
    return line + L"\n" + reply;
}
}
