#pragma once
#include "soul_address.h"
#include "soul_style.h"

namespace s8::pungun::soul {
// 가족 호칭과 기억을 고른 뒤 마지막 발언만 다듬는다.
inline std::wstring spoken_closing(unsigned id, std::wstring_view line) {
    const auto split = line.rfind(L'\n');
    if (!id || id > 1000 || split == line.npos) return std::wstring(line);

    const auto last = line.substr(split + 1);
    const unsigned style = style_of(id);

    const auto say = [&](std::wstring_view bold, std::wstring_view calm, std::wstring_view warm) {
        auto phrase = style == 1 || style == 2 || style == 7 ? bold :
            style == 3 || style == 4 || style == 5 || style == 11 ? calm :
            style == 8 || style == 9 ? warm : (variant_of(id) & 1) ? warm : calm;
        return std::wstring(line.substr(0, split + 1)).append(phrase);
    };

    if (last == L"정작 이 성이 위태로워집니다.")
        return say(L"우리 성부터 빼앗길 판입니다!", L"이 성을 지킬 병력이 모자랍니다.",
            L"우리 성은 누가 지키겠습니까?");
    if (last == L"먼저 이곳의 수비를 굳혀야 합니다.")
        return say(L"여기부터 단단히 지켜야 합니다!", L"먼저 이곳의 방비를 갖추시지요.",
            L"이곳 수비부터 살피면 어떻겠습니까?");
    if (last == L"다음 기회를 놓치지 않도록 군비를 갖추겠습니다.")
        return say(L"다음엔 바로 나서도록 군비를 갖추겠습니다!", L"다음 기회를 위해 군비를 정비하겠습니다.",
            L"다음에 나설 채비는 제가 해 두겠습니다.");
    if (last == L"책임은 내가 지겠네. 예정대로 출진한다!")
        return say(L"내가 책임진다! 전군, 출진하라!", L"책임은 내게 있네. 계획대로 출진하게.",
            L"내가 책임질 테니 예정대로 출진하세.");
    if (last == L"부디 성을 지킬 군사만은 넉넉히 남겨 주십시오.")
        return say(L"성을 지킬 병사만은 넉넉히 떼어 주십시오!", L"다만 수비병은 충분히 남겨 주시기 바랍니다.",
            L"성을 지킬 이들만은 넉넉히 남겨 주시지요.");
    if (last == L"적이 대비하기 전에 군사를 내겠네.")
        return say(L"적이 손쓰기 전에 친다!", L"적이 방비를 갖추기 전에 출진하겠네.",
            L"저들이 채비를 마치기 전에 나서세.");
    if (last == L"그대가 염려한 바를 유념하되 출진은 예정대로 하겠네.")
        return say(L"그 말은 기억하마. 예정대로 출진한다!", L"그대의 우려는 새겨듣되 계획대로 출진하겠네.",
            L"염려는 고맙네만 출진은 예정대로 하세.");
    if (last == L"반드시 승전보를 올리겠습니다.")
        return say(L"꼭 이겨 돌아오겠습니다!", L"반드시 승리로 보답하겠습니다.", L"기어이 승전 소식을 전하겠습니다.");
    if (last == L"이제 힘을 모아 적을 무찌릅시다!")
        return say(L"자, 함께 적을 쓸어버립시다!", L"힘을 합쳐 적을 격파합시다.", L"이제 함께 적을 물리칩시다!");
    if (last == L"어디, 더 들려다오.")
        return say(L"그래서? 어서 더 해 보거라!", L"그 뒤의 이야기도 듣고 싶구나.", L"어디, 마저 얘기해 보렴.");
    if (last == L"조금만 더 들려주십시오!")
        return say(L"그 뒤는요? 마저 들려주십시오!", L"그다음 이야기도 듣고 싶습니다.",
            L"조금만 더 말씀해 주시겠어요?");
    if (last == L"무슨 말씀인지 통 모르겠습니다.")
        return say(L"아무리 들어도 모르겠습니다!", L"말씀을 미처 헤아리지 못했습니다.", L"제가 잘 알아듣지 못했어요.");
    if (last == L"전 딴 얘기가 듣고 싶은데요.")
        return say(L"전 다른 얘기나 듣고 싶습니다!", L"다른 이야기를 들려주시면 좋겠습니다.",
            L"저는 다른 얘기가 더 듣고 싶어요.");
    if (last == L"바쁜 일은 내일로 미룹시다")
        return say(L"일이야 내일 하면 그만이오!", L"급한 일도 내일로 미뤄 둡시다.", L"오늘 일은 내일로 넘기지요.");
    if (last == L"오늘은 천천히 있다 가시오")
        return say(L"오늘은 쉬이 못 보내겠소!", L"오늘은 좀 더 머물다 가시오.", L"오늘은 느긋이 쉬다 가시구려.");
    if (last == L"오늘은 천천히 있다 가게")
        return say(L"오늘은 좀 더 있다 가라!", L"오늘은 서두르지 말고 쉬어 가게.", L"오늘은 좀 더 머물다 가려무나.");
    if (last == L"오늘은 천천히 있다 가십시오")
        return say(L"오늘은 좀 더 계시다 가십시오!", L"오늘은 느긋이 머물다 가시지요.",
            L"오늘은 쉬엄쉬엄 놀다 가세요.");
    if (last == L"따르겠습니다.") return say(L"기꺼이 따르겠습니다!", L"그 뜻을 따르겠습니다.", L"그럼 저도 따르지요.");
    if (last == L"궂은일은 제게 맡겨 주십시오.")
        return say(L"궂은일이라면 제가 맡겠습니다!", L"어려운 일은 제게 맡겨 주시지요.", L"궂은일은 제가 도맡지요.");

    // 말끝의 높임과 물음 여부는 바꾸지 않는다.
    const auto ending =
        [&](std::wstring_view old, std::wstring_view bold, std::wstring_view calm, std::wstring_view warm) {
        auto result = say(bold, calm, warm);
        result.insert(split + 1, last.substr(0, last.size() - old.size()));
        return result.size() - split - 1 <= 27 ? result : std::wstring(line);
    };

    if (last == L"과반이 뜻을 모아 이번 출진을 막겠습니다.")
        return say(L"절반이 넘게 모였습니다. 출진은 안 됩니다!", L"과반의 뜻으로 이번 출진을 막겠습니다.",
            L"반 넘게 뜻을 모았으니 출진은 말리겠습니다.");
    if (last == L"내가 낸 반대 의견은 거두겠네.")
        return say(L"좋다! 반대는 거두지!", L"내 반대 의견은 철회하겠네.", L"그럼 더는 말리지 않겠네.");
    if (last == L"전군, 출진하라!")
        return say(L"전군, 당장 군사를 내라!", L"예정대로 출진하게.", L"자, 다 함께 출진하세!");
    if (last == L"이번 건의는 거두겠습니다.")
        return say(L"이번 건의는 거두겠습니다!", L"이번 건의는 철회하겠습니다.", L"그럼 이번 건의는 거두지요.");
    if (last == L"이번 출진에 힘을 보태겠습니다.")
        return say(L"저도 이번 출진을 돕겠습니다!", L"이번 출진에는 저도 힘을 보태겠습니다.",
            L"이번 출진은 저도 거들지요.");
    if (last == L"그대의 생각은 어떠한가?")
        return say(L"자네 생각을 말해 보게!", L"그대의 견해를 듣고 싶네.", L"자네라면 어찌하겠나?");
    if (last == L"다른 이가 먼저 차지하기 전에 군사를 보내려 하네.")
        return say(L"남에게 뺏기기 전에 군사를 내겠네!", L"선수를 빼앗기기 전에 군사를 보낼 생각이네.",
            L"남보다 먼저 군사를 보내 볼까 하네.");
    if (last.ends_with(L"겠습니다.")) return ending(L"겠습니다.", L"겠습니다!", L"겠사옵니다.", L"겠습니다.");
    if (last.ends_with(L"겠소.")) return ending(L"겠소.", style == 2 ? L"겠수!" : L"겠소!", L"겠소이다.", L"겠소.");
    if (last.ends_with(L"겠소?")) return ending(L"겠소?", style == 2 ? L"겠수?" : L"겠소?", L"겠습니까?", L"겠소이까?");
    if (last.ends_with(L"주십시오.")) return ending(L"주십시오.", L"주십시오!", L"주시기 바랍니다.", L"주시지요.");
    if (last.ends_with(L"겠군.")) return ending(L"겠군.", L"겠구나!", L"겠군…", L"겠구먼.");
    if (last.ends_with(L"구나.")) return ending(L"구나.", L"구나!", L"구나…", L"구먼.");

    return std::wstring(line);
}

// 문안·답례·구원·복수. 인사는 기존 가족 호칭을 그대로 앞에 둔다.
inline std::wstring visit_words(unsigned id, const Voice& v, int scene) {
    if (!id || id > 1000 || scene < 0 || scene > 3) return initiative(v, scene);

    static constexpr const wchar_t* words[][4][3] = {
        {
            {L"그날 일이 생각나 들렀다.",L"은인께 인사차 왔습니다.",L"그날의 은혜가 생각나 왔소."},
         {L"잘 왔다. 이리 앉아라.",L"와 주시니 고맙습니다.",L"반갑소. 이리 앉으시오."},
         {L"이번엔 내가 도우마!",L"제가 돕겠습니다!",L"내가 왔소. 힘을 내시오!"},
         {L"그날의 원한을 갚으마!",L"오늘 원한을 갚겠습니다!",L"원한을 갚을 때가 왔소!"}
        },
        {{L"은인 얼굴이나 보자고 왔지!",L"은인께 술 한 잔 올리러 왔습니다!",L"한 잔 대접하러 왔소. 은인인데!"},
         {L"하하! 술부터 내오마!",L"하하! 어서 드시지요!",L"하하하! 자, 한잔합시다!"},
         {L"비켜라! 내가 길을 열겠다!",L"이 길은 제가 뚫겠습니다!",L"내 뒤를 따르시오! 길을 열겠소!"},
         {L"하늘도 도왔구나! 원수를 만나다니!",L"그날의 빚을 갚으러 왔습니다!",L"드디어 만났소! 그날의 원수!"}},
        {{L"뭐야, 은인한테 좀 들르면 안 돼?",L"그날 고맙단 말도 못 했잖수!",L"목숨 빚진 인사나 하러 왔수!"},
         {L"어이쿠! 문턱이 닳겠어!",L"오셨수? 얼른 앉으시우!",L"뭘 망설이우? 얼른 들어오슈!"},
         {L"버텨! 내가 다 쓸어 버리마!",L"조금만 버티시우! 내가 왔수!",L"어이! 등 뒤는 내게 맡기슈!"},
         {L"딱 걸렸다! 그날을 잊진 않았겠지!",L"이 원한, 여기서 갚겠수!",L"그날 일을 잊었을 줄 아슈!"}},
        {{L"목숨을 빚졌지. 인사하러 왔다.",L"구명지은을 입고 찾아뵙습니다.",L"목숨을 빚진 몸이오. 잘 지냈소?"},
         {L"음. 무사하니 됐다.",L"무사하시니 다행입니다.",L"음, 무사했구려."},
         {L"물러서라. 내가 맡지.",L"물러나십시오. 제가 맡지요.",L"뒤는 내게 맡기시오."},
         {L"원수는 외나무다리에서 만난다더니.",L"묵은 원한을 갚겠습니다.",L"이날을 기다렸소. 칼을 드시오."}}
    };

    static constexpr unsigned manner[]{0,1,2,3,0,3,3,1,0,1,1,3};
    unsigned form = manner[style_of(id)];
    if (form == 2 && id != 656 && (variant_of(id) & 1)) form = 1;
    if (form == 0 && (variant_of(id) & 4)) form = 3;
    if (form == 1 && (variant_of(id) & 2) && scene < 2) return initiative(v, scene);

    std::wstring text = address(v);
    const auto* body = words[form][scene][v.tone < 2 ? v.tone : 2];
    if (text.size() + std::char_traits<wchar_t>::length(body) > 27) text += L"\n";

    return text + body;
}

// 원작의 확정된 처분과 등용 사유를 보존한다. 문안이 짧을 때만 말끝을 고친다.
inline std::wstring event_reply(unsigned id, Mood mood, const wchar_t* original) {
    std::wstring text = original;
    const unsigned kind = style_of(id);
    const unsigned variant = variant_of(id);

    const auto tail = [&](std::wstring_view old, std::wstring_view replacement) {
        if (!text.ends_with(old)) return false;

        const auto last = text.find_last_of(L'\n') + 1;
        if (text.size() - last - old.size() + replacement.size() > 27) return false;

        text.replace(text.size()-old.size(), old.size(), replacement);
        return true;
    };

    if (kind == 2 && (variant & 1 || id == 656)) {
        if (tail(L"겠소.", L"겠수!") || tail(L"겠소?", L"겠수?") ||
            tail(L"겠습니다.", L"겠수!") || tail(L"느냐?", L"냐?")) return text;
    }

    if (kind == 11 || kind == 4) {
        if (tail(L"겠습니다.", L"겠사옵니다.") || tail(L"겠소?", L"겠소이까?") ||
            tail(L"겠소.", L"겠소이다.")) return text;
    }

    if (kind == 10 && (tail(L"겠소?", L"겠어요?") || tail(L"겠소.", L"겠어요."))) return text;

    if (kind == 3 || kind == 6) {
        if (tail(L"겠느냐?", L"겠나?") || tail(L"겠구나.", L"겠군.")) return text;
    }

    const bool joining = mood == Mood::accept || mood == Mood::enlist;
    const bool refusing = mood == Mood::decline || mood == Mood::loyal || mood == Mood::free;
    if (joining && text.starts_with(L"좋소. ")) {
        static constexpr const wchar_t* starts[]{L"그럽시다. ",L"하하, 좋소! ",L"좋수다! ",L"알겠소. ",
            L"그리하지요. ",L"뜻이 맞군요. ",L"뭐, 좋소. ",L"좋소! ",L"허허, 좋소. ",L"마침 잘됐소! ",L"좋아요! ",
            L"기꺼이요. "};

        if (text.size() <= 22) text.replace(0,4,starts[kind]);
    } else if ((joining || refusing || mood == Mood::spare || mood == Mood::deny) &&
               (kind == 1 || kind == 2 || kind == 7 || kind == 10)) {
        tail(L".", L"!");
    } else if (refusing && (kind == 4 || kind == 6 || kind == 8 || variant & 4)) {
        tail(L".", L"…");
    }

    return text;
}
}
