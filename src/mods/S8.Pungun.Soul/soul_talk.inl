// 담화 0x185BC50 은 분위기 단계를 먼저 정하고 그 단계의 대사를 띄운다. 띄우기 직전에 글만 바꾸므로 판정과 어긋나지 않는다.
constexpr soul::TalkLine talk_lines[] = {
#include "soul_talk.inc"
};

// 말투 판정(말하는 장수, 듣는 장수): 0 하대 1 공대 2 대등.
constexpr std::uintptr_t SPEECH_TONE = 0x1799dd0;
// 글을 만든 뒤 띄우기 전. 앞의 둘은 담화 첫마디(상생, 의형제)이고 마지막은 담화가 쓰는 공용 띄우기 함수 0x5DB4D0 이다.
// 풍운의 장수별 담화 문장은 같은 함수 0x5DB5D1 에서 먼저 바꾸므로 그보다 뒤에 건다.
constexpr std::uintptr_t TALK_CLOSE = 0x185cc66, TALK_SWORN = 0x185cdb4, TALK_SHOW = 0x5db5d6;
constexpr unsigned CAO_CAO = 521, XIAHOU_DUN = 124;

bool talk_log = false; // 모드 폴더에 talklog 파일이 있으면 바꾼 대사를 talk.log 에 적는다.

template<typename T>
T stack_value(const Registers& regs, std::size_t offset) {
    return read<T>(reinterpret_cast<std::uintptr_t>(&regs) + sizeof(regs) + offset);
}

std::uintptr_t officer_at(unsigned id) {
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    return root ? read<std::uintptr_t>(root + ROOT_OFFICERS + id * 8) : 0;
}

// 조씨와 하후씨는 원작 자료에서 다른 가문이지만 대사에서는 한집안으로 대한다.
bool cao_and_xiahou(std::uintptr_t a, std::uintptr_t b) {
    const auto cao = officer_at(CAO_CAO), xiahou = officer_at(XIAHOU_DUN);
    if (!cao || !xiahou)
        return false;

    const auto house = [](std::uintptr_t person) { return read<std::uintptr_t>(person + 0x40); };
    const auto first = house(cao), second = house(xiahou);
    return first && second && ((house(a) == first && house(b) == second) || (house(a) == second && house(b) == first));
}

soul::Kin kin_of(std::uintptr_t speaker, std::uintptr_t listener, std::uint8_t tone) {
    std::uint8_t kind = 0, sworn = 0; // 4 부모와 자식, 3 배우자, 2 형제(의형제면 sworn), 1 같은 가문과 조손
    FamilyQuestion question{speaker, listener};
    question.kind = reinterpret_cast<std::uintptr_t>(&kind);
    question.sworn = reinterpret_cast<std::uintptr_t>(&sworn);
    if (!reinterpret_cast<bool (*)(const FamilyQuestion*)>(game_base + FAMILY)(&question))
        return cao_and_xiahou(speaker, listener) ? soul::Kin::clan : soul::Kin::none;

    switch (kind) {
    case 4: return tone == soul::tone_down ? soul::Kin::parent : soul::Kin::child;
    case 3: return soul::Kin::spouse;
    case 2: return sworn ? soul::Kin::sworn : soul::Kin::sibling;
    default: return soul::Kin::clan;
    }
}

soul::Voice voice_for(std::uintptr_t speaker, std::uintptr_t listener) {
    soul::Voice v;
    v.tone = reinterpret_cast<std::uint8_t (*)(std::uintptr_t, std::uintptr_t)>(game_base + SPEECH_TONE)(
        speaker, listener);
    v.kin = kin_of(speaker, listener, v.tone);
    v.speaker_female = read<std::uint8_t>(speaker + 0x30) != 0;
    v.listener_female = read<std::uint8_t>(listener + 0x30) != 0;

    if (v.kin == soul::Kin::parent || v.kin == soul::Kin::child ||
        v.kin == soul::Kin::sibling || v.kin == soul::Kin::sworn) {
        const auto older = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t)>(game_base + 0x1743940);
        v.elder = older(speaker, listener) == speaker;
        if (v.kin == soul::Kin::parent || v.kin == soul::Kin::child)
            v.kin = v.elder ? soul::Kin::parent : soul::Kin::child;
    }

    const auto force = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x1707410);
    const auto role = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x17126C0);
    const auto own = force(speaker);
    v.same_force = own && own == force(listener);
    v.listener_role = role(listener);

    soul::hierarchy(v, role(speaker));
    return v;
}

extern "C" __declspec(dllexport) const wchar_t* SoulInitiativeLineV1(std::uint16_t from, std::uint16_t to, int scene) {
    static thread_local std::wstring line;
    const auto a = game_base && from && from <= 5200 ? officer_at(from) : 0;
    const auto b = game_base && to && to <= 5200 ? officer_at(to) : 0;
    line = soul::visit_words(from, a && b ? voice_for(a, b) : soul::Voice{}, scene);

    return line.c_str();
}

extern "C" __declspec(dllexport) const wchar_t* SoulContestLineV1(std::uint16_t from, std::uint16_t to,
    unsigned debate, unsigned part, unsigned enemy) {
    static thread_local std::wstring line;
    Draft speaker{};
    if (!from || !to || from > 5200 || to > 5200 || from == to || part > 3 || !profile(from, speaker))
        return nullptr;

    const auto a = game_base ? officer_at(from) : 0;
    const auto b = game_base ? officer_at(to) : 0;
    const auto memory = reaction_for(from, to);
    line = soul::contest_line(a && b ? voice_for(a, b) : soul::Voice{}, debate != 0,
        static_cast<soul::ContestPart>(part), speaker.dream, speaker.good, enemy != 0, memory.reason,
        memory.other == from, from);

    return line.c_str();
}

const wchar_t* select_talk_line(std::uintptr_t speaker, std::uintptr_t listener, soul::Mood mood, unsigned turn) {
    const auto voice = voice_for(speaker, listener);
    const auto tone = voice.tone;
    const unsigned id = read<std::uint16_t>(speaker + 8);
    soul::Speaker who;
    Draft current{};
    if (profile(id, current))
        who = {true, current.dream, current.good};

    const auto kin = voice.kin;
    const unsigned other = read<std::uint16_t>(listener + 8);
    if (id && other && id != other) {
        auto memory = reaction_for(id, other);
        if (memory.reason == soul::Recollection::none && kin == soul::Kin::none)
            memory = reaction_for(id, 0);
        auto family = soul::family_memory(voice, memory, id, mood);
        const auto* line = family.empty() ? soul::memory_line(memory, id, mood, kin, tone) : family.c_str();

        if (line) {
            // 같은 상대에게 같은 일화를 연이어 꺼내지 않는다. 등용 응답에는 실제 결정을 우선한다.
            static thread_local std::wstring previous;
            static thread_local unsigned previous_speaker = 0;
            if (mood >= soul::Mood::accept || previous != line || previous_speaker != id) {
                previous.assign(line);
                previous_speaker = id;
                return previous.c_str();
            }

            previous.clear();
        }

        if (mood <= soul::Mood::awkward &&
            (memory.reason == soul::Recollection::grudge || memory.reason == soul::Recollection::betrayal))
            return tone == soul::tone_up ? L"……오늘은 이만 물러가겠습니다."
                 : tone == soul::tone_down ? L"……더 할 말이 없구나." : L"……오늘은 여기까지 합시다.";

        if (mood == soul::Mood::good || mood == soul::Mood::plain) {
            // 다른 사람의 인사나 화제 문장이 끼어도 각 화자의 전용 담화 차례가 돌아온다.
            static thread_local std::array<std::uint8_t, 5201> turns{};
            if (id < turns.size()) {
                const unsigned visit = turns[id];
                turns[id] = static_cast<std::uint8_t>((visit + 1) % 6);
                if (const auto* personal = soul::personal_line(id, other, voice, mood, memory.reason, visit))
                    return personal;

                if (id > OFFICER_COUNT && kin == soul::Kin::none && visit % 3 == 0) {
                    AdditionalOfficer extra{};
                    if (read_additional(speaker, id, extra))
                        return soul::additional_line(extra.personality, extra.stats, tone, visit);
                }
            }
        }
    }

    if (kin != soul::Kin::none) {
        static thread_local std::wstring family;
        family = soul::family_talk(voice, mood, who, turn);
        if (!family.empty()) return family.c_str();
    }

    const auto* selected = soul::choose_line(talk_lines, mood, kin, who, tone, turn);
    if (selected && mood >= soul::Mood::accept && id && id <= OFFICER_COUNT && kin == soul::Kin::none) {
        static thread_local std::wstring response;
        response = soul::event_reply(id, mood, selected);
        return response.c_str();
    }

    return selected;
}

const wchar_t* talk_line(std::uintptr_t speaker, std::uintptr_t listener, soul::Mood mood, unsigned turn) {
    const auto* line = select_talk_line(speaker, listener, mood, turn);
    if (!line || std::wstring_view(line).find(L'\n') == std::wstring_view::npos) return line;

    static thread_local std::wstring spoken;
    spoken = soul::spoken_closing(read<std::uint16_t>(speaker + 8), line);
    return spoken.c_str();
}

void talk(Registers& regs, std::uintptr_t speaker, std::uintptr_t listener, soul::Mood mood) {
    static unsigned turn = GetTickCount(); // 켤 때마다 다른 문장부터 시작한다.
    if (!regs.rax || !speaker || !listener)
        return;

    // 한국어로 하는 게임에서만 바꾼다.
    const std::wstring_view original(reinterpret_cast<const wchar_t*>(regs.rax));
    if (std::none_of(original.begin(), original.end(), [](wchar_t c) { return c >= L'가' && c <= L'힣'; }))
        return;

    const auto* line = talk_line(speaker, listener, mood, turn++);
    if (talk_log) {
        FILE* file = nullptr;
        if (_wfopen_s(&file, (folder + L"talk.log").c_str(), L"a, ccs=UTF-8") == 0 && file) {
            std::fwprintf(file, L"%u -> %u 분위기 %u\n  원래: %ls\n  바꿈: %ls\n", read<std::uint16_t>(speaker + 8),
                          read<std::uint16_t>(listener + 8), static_cast<unsigned>(mood), original.data(),
                          line ? line : L"(그대로)");
            std::fclose(file);
        }
    }

    if (line)
        regs.rax = reinterpret_cast<std::uintptr_t>(line);
}

// 교류에서는 거절 직전에 r14가 표정 번호로 바뀐다. 양쪽 모두 화면에서 권유자를 읽는다.
thread_local unsigned visit_message = 0;
thread_local unsigned council_message = 0;

void visit_prepare(Registers& regs) { visit_message = static_cast<unsigned>(regs.rdx); }
void council_prepare(Registers& regs) { council_message = static_cast<unsigned>(regs.r8); }

void reply(Registers& regs, std::uintptr_t speaker, std::uintptr_t listener, soul::Mood mood) {
    // 신무장도 막지 않는다. 꿈과 선악을 모르는 장수가 말할 때는 choose_line 이 가족 대사만 바꾼다.
    if (speaker != listener)
        talk(regs, speaker, listener, mood);
}

void recruitment_reply(Registers& regs, unsigned& pending, std::uintptr_t screen, std::uintptr_t speaker) {
    soul::Mood mood{};
    const auto message = pending;
    pending = 0;
    if (soul::recruitment(message, mood) && screen && read<std::uintptr_t>(screen + 0x4a0) == speaker)
        reply(regs, speaker, read<std::uintptr_t>(screen + 0x498), mood);
}

void visit_reply(Registers& regs) { recruitment_reply(regs, visit_message, regs.rdi, regs.rbx); }

void council_reply(Registers& regs) {
    switch (stack_value<std::uintptr_t>(regs, 0x58) - game_base) {
    case 0x16b2ce8: return council::line(regs, 0);
    case 0x16b2d8c: return council::line(regs, 1);
    case 0x16b25fb: return council::line(regs, 4);
    case 0x16b24b9: return council::line(regs, 5);
    }

    // 공용 표시 함수의 다른 호출자(원수 응답 포함)는 그대로 둔다.
    // 0x1CA1280 은 rdi 를 쌓고 0x50 을 내리므로 돌아갈 자리는 0x58 이다.
    if (stack_value<std::uintptr_t>(regs, 0x58) == game_base + 0x19bc4db)
        recruitment_reply(regs, council_message, regs.rsi, regs.rdi);
}

void talk_opening(Registers& regs) {
    talk(regs, stack_value<std::uintptr_t>(regs, 0x50), stack_value<std::uintptr_t>(regs, 0x58), soul::Mood::close);
}

void talk_show(Registers& regs) {
    // 어느 대사를 띄우려고 불렀는지는 돌아갈 자리로 안다.
    struct Caller { std::uintptr_t back; soul::Mood mood; };
    constexpr Caller callers[]{
        {0x185cebb, soul::Mood::close},    // 부부 첫마디
        {0x185d391, soul::Mood::unshared}, // 꺼낸 화제가 취향이 아님
        {0x185d3ee, soul::Mood::shared},   // 꺼낸 화제가 취향에 맞음
        {0x185dbdf, soul::Mood::best}, {0x185dbbb, soul::Mood::good}, {0x185db99, soul::Mood::plain},
        {0x185db77, soul::Mood::awkward}, {0x185db55, soul::Mood::awkward},
    };

    const auto back = stack_value<std::uintptr_t>(regs, 0x68) - game_base;
    for (const auto& caller : callers)
        if (caller.back == back)
            return talk(regs, regs.r9, stack_value<std::uintptr_t>(regs, 0x50), caller.mood);
}

// selftest 파일이 있을 때: 실제 장수로 가족 판정과 고른 문장을 적는다.
void talk_self_test() {
    constexpr unsigned pairs[][2]{{526, 521}, {521, 526}, {124, 521}, {521, 124}, {147, 952}, {952, 147}, {551, 557},
                                  {557, 551}, {440, 952}, {736, 987}, {987, 736}, {92, 521}};
    FILE* file = nullptr;
    if (_wfopen_s(&file, (folder + L"selftalk.csv").c_str(), L"w, ccs=UTF-8") || !file)
        return;

    std::fputws(L"말함,들음,말투,가족,분위기,차례,문장\n", file);
    const auto tone_of = reinterpret_cast<std::uint8_t (*)(std::uintptr_t, std::uintptr_t)>(game_base + SPEECH_TONE);

    for (const auto& [from, to] : pairs) {
        std::uintptr_t a = 0, b = 0;
        if (!officer_ready(from, a) || !officer_ready(to, b))
            continue;

        const auto tone = tone_of(a, b);
        for (unsigned mood = 0; mood <= static_cast<unsigned>(soul::Mood::deny); ++mood)
            for (unsigned turn = 0; turn < 3; ++turn) {
                const auto* line = talk_line(a, b, static_cast<soul::Mood>(mood), turn);
                std::fwprintf(file, L"%u,%u,%u,%u,%u,%u,\"%ls\"\n", from, to, tone,
                              static_cast<unsigned>(kin_of(a, b, tone)), mood, turn, line ? line : L"");
            }
    }

    std::fclose(file);
}
