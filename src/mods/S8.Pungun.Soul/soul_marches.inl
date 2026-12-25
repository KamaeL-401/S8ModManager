// 출진 안건은 원작 질문 직전에 복사하고, 반대 설전은 같은 게임 작업에서 끝낸다.
namespace marches {
struct CouncilPost {
    std::uint8_t force, role, grade, office_grade;
    std::uint16_t year, merit, civil, martial;
};

static_assert(sizeof(CouncilPost) == 12);

// 원작 사관 처리(0x17558c0, 0x19313b8)는 연도만 기록한다.
// 본인 품계와 관직 자료의 임명 요구 품계는 별개다.
struct CouncilPostV2 {
    CouncilPost post;
    std::uint16_t temperament;
};

static_assert(sizeof(CouncilPostV2) == 14);

static int read_council_post(unsigned id, CouncilPost* out, std::uint16_t* temperament) {
    std::uintptr_t person;
    if (!game_base || !out || !id || id > OFFICER_COUNT || !officer_ready(id, person)) return 0;

    const auto role = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x17126c0)(person);
    if (!role || role > 7) return 0;

    const auto force = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x1707410)(person);
    if (!force) return 0;

    const auto office = read<std::uintptr_t>(person + 0x330);
    const auto grade = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x1711890)(person);

    *out = {
        read<std::uint8_t>(force + 8), role, grade,
            office ? read<std::uint8_t>(office + 11) : std::uint8_t{},
            read<std::uint16_t>(person + 0xa8), read<std::uint16_t>(person + 0x100),
            read<std::uint16_t>(person + 0x104), read<std::uint16_t>(person + 0x106)
    };

    if (temperament) *temperament = 0x100u | read<std::uint8_t>(person + 0x5e);
    return 1;
}

extern "C" __declspec(dllexport) int SoulCouncilPostV1(unsigned id, CouncilPost* out) {
    return read_council_post(id, out, nullptr);
}

extern "C" __declspec(dllexport) int SoulCouncilPostV2(unsigned id, CouncilPostV2* out) {
    return out && read_council_post(id, &out->post, &out->temperament);
}

// 공용 출진 처리에서 원작을 호출하기 직전에 보낸 정보다. 사병·전략 인공지능을
// 거치므로 원작 함수 안의 반환 주소로는 주인공의 출진을 식별할 수 없다.
struct Route {
    std::uint8_t origin, target;
    std::uint16_t commander;
    bool player;

    void (*confirm)(int, int) = nullptr;
};

thread_local std::vector<Route> routes;

extern "C" __declspec(dllexport) void SoulBindProposalV1(void (*confirm)(int, int)) {
    if (!routes.empty() && routes.back().player) routes.back().confirm = confirm;
}

extern "C" __declspec(dllexport) void SoulMarchStartV1(std::uint8_t origin, std::uint8_t target,
        std::uint16_t commander, int player) {
    routes.push_back({origin, target, commander, player != 0});
    if (player && game_base) {
        FILE* file = nullptr;
        if (!_wfopen_s(&file, (folder + L"march-council.log").c_str(), L"a, ccs=UTF-8")) {
            SYSTEMTIME now{};
            GetLocalTime(&now);
            std::fwprintf(file, L"%02u:%02u:%02u.%03u 공용 출진 접수 %u→%u 총대장 %u\n",
                now.wHour, now.wMinute, now.wSecond, now.wMilliseconds, origin, target, commander);
            std::fclose(file);
        }
    }
}

extern "C" __declspec(dllexport) void SoulMarchEndV1(std::uint8_t origin, std::uint8_t target) {
    if (routes.empty()) return;
    if (routes.back().origin == origin && routes.back().target == target) routes.pop_back();
    else routes.clear();
}

// 0 다른 출진, 1 직접 명령, 2 출진 건의. 공용 알림에 총대장이 비어 있어도 원작의 제안자를 대조한다.
extern "C" __declspec(dllexport) int SoulTakeMarchV1(std::uint8_t origin, std::uint8_t target,
        std::uint16_t proposer, std::uint16_t hero, std::uint16_t governor, std::uint8_t role) {
    if (routes.empty()) return 0;

    auto& route = routes.back();
    if (!route.player || origin != route.origin || target != route.target ||
        proposer != hero || (route.commander && route.commander != hero)) return 0;

    route.player = false;
    return governor == hero || role == 1 || role == 3 ? 1 : 2;
}

struct Member {
    std::uint16_t id;
    std::uint8_t nature, distance, close, role;
};

struct Agenda {
    std::uint16_t year, proposer, hero, count;
    std::uint8_t month, force, origin, target;
    std::int32_t home, away;
    std::int8_t vote; // 0 질문 없음, 1 직접 제안 또는 찬성, -1 반대
    std::uint8_t direct;
    std::uint16_t governor;
    soul::Debate result;
    std::uint16_t speaker;
    std::uint8_t polled, command;
    soul::Override choice;
    std::uint16_t opposed;
    std::uint8_t penalty;
    soul::GovernorDecision decision;
    Member members[OFFICER_COUNT];
    std::uint8_t ballots[OFFICER_COUNT * 8];
};

static_assert(sizeof(Member) == 6 && offsetof(Agenda, members) == 40 && sizeof(Agenda) == 14040);
using Poll = void (*)(Agenda*, wchar_t*);
SRWLOCK poll_lock = SRWLOCK_INIT;
Poll poll = nullptr;

extern "C" __declspec(dllexport) void SoulBindPollV1(Poll handler) {
    AcquireSRWLockExclusive(&poll_lock);
    poll = handler;
    ReleaseSRWLockExclusive(&poll_lock);
}

extern "C" __declspec(dllexport) int SoulPollMarchV1(Agenda* a, wchar_t* reason) {
    AcquireSRWLockShared(&poll_lock);
    if (poll) poll(a, reason);
    ReleaseSRWLockShared(&poll_lock);

    return a->polled;
}

thread_local Agenda draft{};
thread_local std::uintptr_t frame = 0;
thread_local bool reviewed = false;
std::atomic<bool> blocked{false};

extern "C" __declspec(dllexport) void SoulSetMarchBlockV1(int value) { blocked.store(value != 0); }
extern "C" __declspec(dllexport) int SoulMarchBlockedV1() { return blocked.load(); }
SRWLOCK lock = SRWLOCK_INIT;
std::vector<Agenda> pending;
using Decision = soul::GovernorDecision;

struct Withdrawal {
    int date, force, origin, target;
    bool operator==(const Withdrawal&) const = default;
};

std::vector<Withdrawal> withdrawals;

extern "C" __declspec(dllexport) int SoulGovernorWithdrawnV1(int date, int force, int origin, int target, int record) {
    const Withdrawal route{date, force, origin, target};
    AcquireSRWLockExclusive(&lock);
    if (record) std::erase_if(withdrawals, [date](const auto& item) { return item.date != date; });
    const bool found = std::find(withdrawals.begin(), withdrawals.end(), route) != withdrawals.end();
    if (record && !found) withdrawals.push_back(route);
    ReleaseSRWLockExclusive(&lock);

    return found;
}

thread_local std::uintptr_t question = 0;
thread_local bool eligible = false;
thread_local bool challenged = false;

void begin(Registers& r) {
    frame = 0;
    reviewed = false;
    question = 0;
    challenged = eligible = false;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto hero = read<std::uintptr_t>(root + 0xe0);
    const auto from = read<std::uintptr_t>(r.r15 + 0x18);
    const auto to = read<std::uintptr_t>(r.r15 + 8);
    if (!hero || !from || !to || from == to) return;

    const auto force = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x1707410);
    const auto own = force(hero);
    if (!own || force(r.rdi) != own ||
        reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x17121d0)(from) != own) return;

    const auto governor = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x1713f00)(from);
    const auto role = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x17126c0);
    const auto distance = reinterpret_cast<std::uint8_t (*)(std::uintptr_t,std::uintptr_t)>(game_base + DISTANCE);
    auto& a = draft;
    a.year = read<std::uint16_t>(root + 0x72d0);
    a.month = read<std::uint8_t>(root + 0x72d2);
    a.proposer = read<std::uint16_t>(r.rdi + 8);
    a.hero = read<std::uint16_t>(hero + 8);
    a.governor = governor ? read<std::uint16_t>(governor + 8) : 0;
    a.force = read<std::uint8_t>(own + 8);
    a.origin = read<std::uint8_t>(from + 8);
    a.target = read<std::uint8_t>(to + 8);

    const auto hero_role = role(hero);
    const int route = SoulTakeMarchV1(a.origin, a.target, a.proposer, a.hero, a.governor, hero_role);
    const bool direct = route != 0;
    if (!direct && (r.rdi != governor || governor == hero)) return;

    a.home = read<int>(from + 0xc4);
    a.away = read<int>(to + 0xc4);
    a.vote = a.direct = direct;
    a.result = soul::Debate::none;
    a.speaker = a.polled = 0;
    a.choice = soul::Override::none;
    a.opposed = a.penalty = 0;
    a.command = route == 1;
    a.decision = Decision::none;

    // 전략 인공지능을 거치지 않은 원작 재시도도 찬반 질문 전에 종료한다.
    if (!direct && SoulGovernorWithdrawnV1(a.year * 12 + a.month, a.force, a.origin, a.target, 0)) {
        reinterpret_cast<BranchFrame&>(r).continuation = game_base + 0x194cc59;
        return;
    }

    if (!direct && read<std::uintptr_t>(hero + 0x20) == from) {
        eligible = hero_role >= 1 && hero_role <= 7;
    }

    a.count = 0;
    for (std::uint16_t id = 1; id <= OFFICER_COUNT; ++id) {
        std::uintptr_t person = 0;
        if (id == a.proposer || id == a.hero || !officer_ready(id,person) ||
            read<std::uintptr_t>(person + 0x20) != from || force(person) != own) continue;

        const auto rank = role(person);
        if (!rank || rank > 7) continue;

        a.members[a.count++] = {
            id,read<std::uint8_t>(person + 0x64),distance(person,r.rdi),
                                static_cast<std::uint8_t>(bonded(person,r.rdi)),rank
        };
    }

    frame = r.rbp;
}

void answer(Registers& r) {
    if (frame && !draft.direct && read<std::uint16_t>(r.r12 + 8) == draft.proposer) {
        draft.vote = r.r14 & 1 ? 1 : -1;
        if (eligible && draft.vote < 0) question = r.rbp;
    }
}

// 원작 설전 명령 0x1BB7460의 장면 구성과 종료 대기. 각본의 분기 번호와
// 공용 승패 자료를 빌리지 않고 평정의 호출 스택에 결과를 둔다.
std::atomic<std::uintptr_t> council_result{};

struct CouncilDebate {
    std::uintptr_t manager = reinterpret_cast<std::uintptr_t (*)()>(game_base + 0xf0b0)();
    std::uintptr_t task = manager ? read<std::uintptr_t>(manager + 0x48) : 0;

    bool ready() const {
        return task && read<std::uintptr_t>(task + 0x50) &&
            !reinterpret_cast<bool (*)()>(game_base + 0x1c67f90)();
    }

    int mode(std::uintptr_t hero, std::uintptr_t governor) const {
        std::uintptr_t scratch = 0;
        using Mode = int (*)(std::uintptr_t,std::uintptr_t,bool,bool,std::uintptr_t*);
        return reinterpret_cast<Mode>(game_base + 0x14a4820)(hero,governor,true,true,&scratch);
    }

    void prepare(soul::DebateSetup copy) const {
        reinterpret_cast<void (*)(soul::DebateSetup*,std::uintptr_t)>(game_base + 0x1be3f50)(&copy,task);
    }

    void play(soul::DebateSetup& setup) const {
        // 0x1BB7611의 완료 통지 객체. 복사된 객체가 현재 작업을 깨울 때까지 기다린다.
        alignas(16) std::uintptr_t callback[8]{game_base + 0x26ce818, task};
        callback[7] = reinterpret_cast<std::uintptr_t>(callback);
        using Push = void (*)(std::uintptr_t,const char*,soul::DebateSetup*,std::uintptr_t*);
        council_result.store(reinterpret_cast<std::uintptr_t>(setup.result));
        reinterpret_cast<Push>(game_base + 0x5839f0)(manager,"DuelPhaseGameState",&setup,callback);
        reinterpret_cast<void (*)(std::uintptr_t)>(game_base + 0x1be4fd0)(task);
        council_result.store(0);
    }
};

// 하위 16비트는 간언 대기, 상위 16비트는 이번 평정에서 철회한 명령.
std::atomic<unsigned> command_mask{}, pending_command{};

extern "C" __declspec(dllexport) void SoulSetCommandsV1(unsigned mask) {
    command_mask.store(mask);
    if (!mask) pending_command.store(0);
}

extern "C" __declspec(dllexport) unsigned SoulCommandsV1(unsigned bit) {
    const auto mask = command_mask.load();
    if (bit && (mask & bit)) {
        unsigned empty = 0;
        pending_command.compare_exchange_strong(empty, bit);
    }

    return mask;
}

extern "C" __declspec(dllexport) unsigned SoulTakeCommandV1() {
    return pending_command.exchange(0);
}

struct PlotReview {
    unsigned bit{};
    void (*review)(){};
    std::uintptr_t state{};
    unsigned advisor{};
    std::wstring text;
};

PlotReview plot;

extern "C" __declspec(dllexport) void SoulPrepareOrderV2(unsigned bit, void (*review)()) {
    plot = {};
    plot.bit = bit;
    plot.review = review;
}

// 오른쪽 말풍선 호출 직전에만 바꾼다. 간언을 쉬는 평정에도 같은 표현을 쓴다.
template<unsigned Offset>
void remember_advice(Registers& r) {
    const auto person = read<std::uintptr_t>(r.rbx + Offset);
    if (!person || person == read<std::uintptr_t>(r.rbx + Offset - 8)) return;

    const auto line = soul::plot_advice(reinterpret_cast<const wchar_t*>(r.rdx));
    r.rdx = reinterpret_cast<std::uintptr_t>(line);
    if (!plot.review) return;

    plot.state = r.rbx;
    plot.advisor = read<std::uint16_t>(person + 8);
    plot.text = line ? line : L"";
}

const PlotReview* speaking_plot{};

extern "C" __declspec(dllexport) const wchar_t* SoulPlotAdviceV1(unsigned* advisor) {
    if (!speaking_plot || !speaking_plot->advisor || speaking_plot->text.empty()) return nullptr;
    *advisor = speaking_plot->advisor;
    return speaking_plot->text.c_str();
}

// 상주가 허가되고 결정창이 닫힌 뒤, 원작 실행 함수와 비용 차감 직전에 한 번만 개입한다.
bool review_order(unsigned bit, std::uintptr_t state) {
    if (!plot.review || plot.bit != bit) return false;

    auto current = std::move(plot);
    plot = {};
    pending_command.store(bit);
    if (current.state == state) speaking_plot = &current;
    current.review();
    speaking_plot = nullptr;
    pending_command.store(0);

    return (command_mask.load() & (bit << 16)) != 0;
}

template<unsigned End>
void decide_plot(Registers& r) {
    const auto command = read<unsigned>(r.rbx + 8);
    if (command >= 40 && command <= 44 && review_order(8u << (command - 40), r.rbx))
        reinterpret_cast<BranchFrame&>(r).continuation = game_base + End;
}

void decide_conscription(Registers& r) {
    if (!review_order(1, r.rdi)) return;
    // 병력 증가 호출을 건너뛰고 원작의 창 닫기 단계로 보낸다.
    *reinterpret_cast<int*>(r.rdi + 0x20) = 7;
    reinterpret_cast<BranchFrame&>(r).continuation = game_base + 0x1441d18;
}

void decide_technology(Registers& r) {
    if (review_order(2, r.rbx))
        reinterpret_cast<BranchFrame&>(r).continuation = game_base + 0x1429c65;
}

extern "C" __declspec(dllexport) soul::Debate SoulCommandDebateV1(unsigned hero, unsigned speaker) {
    CouncilDebate engine;
    return soul::settle(engine, officer_at(hero), officer_at(speaker));
}

// 출진을 묻는 태수와 출진을 명하는 주인공은 서로 다른 화자다.
struct CouncilVoice {
    const wchar_t* challenge;
    const wchar_t* proceed;
    const wchar_t* withdraw;
};

constexpr CouncilVoice council_voices[] = {
    {
        L"그대는 지금이 때가 아니라고 보는가?\n그렇다면 어째서 출진을 말리는지 들어 보겠네.", L"좋다. 출진을 준비하게!",
            L"내가 잘못 짚었군. 출진은 거두겠네."
    },
    {L"허허! 자네가 날 말리다니!\n어디, 그 까닭이나 들어 보세.", L"좋았어! 전군, 진군하라!",
        L"하하! 자네 말이 옳다. 출진은 거두겠다!"},
    {L"뭐야, 왜 말리는 거야?\n꾸물대지 말고 어서 말해 봐!", L"뭣들 하느냐! 당장 군사를 내라!",
        L"에잇, 알았다구! 이번엔 안 나간다!"},
    {L"음. 반대하는가?\n까닭을 말하게.", L"때가 왔다. 출진하라.", L"음. 출진은 거두겠네."},
    {L"가만, 내가 놓친 게 있나?\n그대의 말을 더 듣고 싶네.", L"준비를 마치는 대로 군사를 내게.",
        L"일단 군사를 멈추세. 서둘러선 안 되겠군."},
    {L"허면 무슨 방도가 있나?\n그대의 계책을 들어 보세.", L"적이 손쓸 틈을 주지 말게. 출진하라!",
        L"그렇다면 계책을 바꿔야겠군. 출진은 취소하네."},
    {L"호오… 출진을 말리겠다?\n어디, 무슨 까닭인지 말해 보게.", L"저들이 눈치채기 전에 출진하게.",
        L"허어… 그 수를 몰랐군. 출진은 거두겠네."},
    {L"그대가 감히 내 명을 거스르겠다?\n좋다. 무슨 말인지 들어나 보자.", L"전군은 내 명을 받들라. 출진한다!",
        L"내 명을 거둔다. 전군은 대기하라!"},
    {L"이거 참… 그대가 말리는 데는\n그만한 사정이 있겠지. 말해 보게.", L"자, 다들 몸조심하게. 출진하세!",
        L"내가 성급했구려. 출진은 그만둡시다."},
    {L"이런, 자네가 말릴 줄이야!\n내 귀가 솔깃하군. 어서 말해 보게.", L"하하! 이럴 때일수록 서둘러 출진하세!",
        L"하하, 자네한테 졌네. 출진은 미루세."},
    {L"어머, 왜 안 된다는 거죠?\n저도 한번 들어 보겠어요.", L"다들 뭘 기다려요? 자, 출진해요!",
        L"좋아요. 오늘은 군사를 내지 않겠어요."},
    {L"제가 미처 헤아리지 못한 일이 있습니까?\n부디 말씀해 주십시오.", L"이제 출진합니다. 잘 부탁드립니다!",
        L"말씀 감사합니다. 출진 명령을 거두겠습니다."}
};

const CouncilVoice& council_voice(unsigned id) {
    return council_voices[soul::style_of(id)];
}

void challenge(Registers& r) {
    if (!question || question != r.rbp || challenged || !CouncilDebate{}.ready()) return;

    // 원작의 두 번째 줄(철회 확답)을 같은 화자의 설전 제의로 교체한다.
    const auto* reply = council_voice(draft.governor).challenge;
    // 기존 문장의 끝을 넘어 쓰지 않는다. 짧은 원문에는 한 줄 제의를 쓴다.
    auto* buffer = reinterpret_cast<wchar_t*>(r.r8);
    const auto available = std::wcslen(buffer);
    if (std::wcslen(reply) > available) reply = L"그대의 생각을 들어 보세.";
    if (std::wcslen(reply) > available) return;

    std::memcpy(buffer, reply, (std::wcslen(reply)+1) * sizeof(wchar_t));
    challenged = true;
}

void speak(std::uintptr_t actor, std::uintptr_t partner, const wchar_t* text, bool last = true) {
    const auto spoken = soul::spoken_closing(read<std::uint16_t>(actor + 8), text);
    text = spoken.c_str();

    // 출진 대사 목록은 0x194A413에서 만들고 0x194CC62에서 해제한다.
    const auto lines = frame + 0x178;
    alignas(16) std::array<std::byte, 0x2128> line{};
    auto* data = line.data();
    using Init = void (*)(void*);
    reinterpret_cast<Init>(game_base + 0xb3d40)(data);

    const std::uint16_t kind = 0x43;
    std::memcpy(data + 0x2038, &kind, sizeof(kind));
    std::memcpy(data + 0x2040, &actor, sizeof(actor));
    std::memcpy(data + 0x2048, &partner, sizeof(partner));
    reinterpret_cast<void (*)(void*, const wchar_t*, int)>(game_base + 0x17204c0)(data, text, 0xfff);

    std::memcpy(data + 0x2008, &actor, sizeof(actor));
    std::memcpy(data + 0x2028, &actor, sizeof(actor));
    auto* list = reinterpret_cast<void*>(lines);
    reinterpret_cast<void (*)(void*, void*, void*)>(game_base + 0xd3e20)(list, read<void*>(lines), data);
    if (last)
        reinterpret_cast<void (*)(void*, int, int, void*, std::uint8_t)>(game_base + 0xb3e80)(list, 0, 1, nullptr, 0);
    reinterpret_cast<Init>(game_base + 0xb3de0)(data + 0x2060);
    if (last) reinterpret_cast<Init>(game_base + 0xb4980)(list);
}

void contest(bool originalQuestion) {
    CouncilDebate engine;
    const auto hero = officer_at(draft.hero), chief = officer_at(draft.governor);
    const auto voice = voice_for(hero, chief);
    const auto objection = std::wstring(soul::address(voice)) + (draft.away == 0
        ? L"빈 성을 얻기는 쉽습니다. 허나 그곳까지 군사를 나누면\n정작 이 성이 위태로워집니다."
        : L"지금 군사를 내면 적이 우리의 빈틈을 노릴 것입니다.\n먼저 이곳의 수비를 굳혀야 합니다.");
    speak(hero, chief, objection.c_str(), originalQuestion);
    if (!originalQuestion)
        speak(chief, hero, council_voice(draft.governor).challenge);
    draft.result = soul::settle(engine, hero, chief);
    draft.decision = soul::governor_decision(draft.result, originalQuestion, [] {
        return reinterpret_cast<int (*)(int,int,int)>(game_base + 0x125aa0)(100, 0, 0);
    });

    switch (draft.decision) {
    case Decision::withdraw:
        speak(chief, hero, council_voice(draft.governor).withdraw, false);
        speak(hero, chief, L"뜻을 헤아려 주셔서 감사합니다.\n다음 기회를 놓치지 않도록 군비를 갖추겠습니다.");
        break;
    case Decision::overrule:
        speak(chief, hero,
            L"말로는 그대를 당할 수 없군. 허나 결단은 내 몫일세.\n책임은 내가 지겠네. 예정대로 출진한다!", false);
        speak(hero, chief, L"……명을 받들겠습니다.\n부디 성을 지킬 군사만은 넉넉히 남겨 주십시오.");
        break;
    default:
        speak(chief, hero, draft.result == soul::Debate::lost
            ? L"수비할 군사는 이미 남겨 두었네.\n적이 대비하기 전에 군사를 내겠네."
            : L"더는 결단을 미룰 수 없네.\n그대가 염려한 바를 유념하되 출진은 예정대로 하겠네.", false);
        speak(hero, chief, L"알겠습니다. 부디 무사히 뜻을 이루십시오.");
        break;
    }
}

void resolve(Registers& r) {
    if (!question || question != r.rbp) return;

    question = 0;
    if (!challenged) return;

    contest(true);
    // 주인공의 실제 표는 반대 그대로 둔다. 원작이 반환할 진행 여부만 바꾼다.
    if (draft.decision != Decision::withdraw) r.r14 |= 1;
}

void player_objection(bool automatic) {
    wchar_t reason[128]{};
    SoulPollMarchV1(&draft, reason);
    FILE* file = nullptr;
    if (!_wfopen_s(&file, (folder + L"march-council.log").c_str(), L"a, ccs=UTF-8")) {
        std::fwprintf(file, L"%ls %u년 %u월 %ls 주인공 %u 도시 %u→%u 참석 %u 판단 %u 반대 대표 %u\n",
            automatic ? L"원작 승인 및 자동 편성 후" : L"편제 확정 후",
            draft.year, draft.month, draft.command ? L"명령" : L"건의", draft.hero, draft.origin,
            draft.target, draft.count, draft.polled, draft.speaker);
        std::fclose(file);
    }

    if (!draft.speaker) return;

    const auto speaker = officer_at(draft.speaker);
    if (draft.result == soul::Debate::blocked) {
        if (speaker) speak(speaker, officer_at(draft.hero),
            L"저희가 다툴 때마다 외면하신 분을 따를 수는 없습니다.\n과반이 뜻을 모아 이번 출진을 막겠습니다.");
        return;
    }

    CouncilDebate engine;
    if (!speaker || !engine.ready()) {
        draft.result = soul::Debate::unavailable;
        return;
    }

    const auto hero = officer_at(draft.hero);
    const std::wstring advice = std::wstring(soul::address(voice_for(speaker, hero))) + reason;
    speak(speaker, hero, advice.c_str());

    using Confirm = bool (*)(const wchar_t*,int,int,bool,int,bool);
    const auto confirm = reinterpret_cast<Confirm>(game_base + 0x16710);
    soul::Advice answer;
    if (draft.command) {
        const auto cost = soul::force_cost(draft.opposed, draft.count, soul::Debate::none);
        std::wstring prompt = L"간언을 받아들여 출진을 철회하시겠습니까?\n「아니요」 설전   「결과」 ";
        prompt += L"즉시 강행\n반대 " + std::to_wstring(draft.opposed) + L"명 · 강행 시 지지 점수 −" +
            std::to_wstring(cost) + (cost == 1 ? L" (3개월)" : L" (3개월 뒤 1점 완화, 6개월 뒤 해소)");
        using Choose = soul::Advice (*)(const wchar_t*, int, int, int, int, bool, int, int, const void*, bool, bool);
        answer = reinterpret_cast<Choose>(game_base + 0x12cf40)(
            prompt.c_str(), 0x4c4, 0x4d0, 0x4ac, 0, true, 0, 0, nullptr, false, true);
    } else {
        answer = confirm(
            L"간언을 받아들여 건의를 거두시겠습니까?\n「아니요」를 고르면 설전을 벌입니다.\n설전에서 이겨야 출진할 수 있습니다.",
                         1232,1196,false,INT32_MAX,false) ? soul::Advice::yes : soul::Advice::no;
    }

    const auto response = soul::hear_advice(answer, draft.command != 0,
        [&] { return soul::settle(engine, hero, speaker); });
    draft.result = response.debate;
    draft.choice = response.choice;
    if (draft.command && (draft.result == soul::Debate::lost || draft.result == soul::Debate::draw)) {
        std::wstring decision =
            draft.result == soul::Debate::lost ? L"설전에서 패했습니다.\n" : L"승부를 가리지 못했습니다.\n";
        const auto penalty = soul::force_cost(draft.opposed, draft.count, draft.result);
        decision += L"그래도 출진을 강행하시겠습니까?\n반대 " + std::to_wstring(draft.opposed) +
            L"명 · 지지 점수 −" + std::to_wstring(penalty) +
            (penalty == 1 ? L" (3개월)" : L" (3개월 뒤 1점 완화, 6개월 뒤 해소)");
        if (confirm(decision.c_str(),1232,1196,false,INT32_MAX,false))
            draft.choice = soul::Override::force;
    }

    if (draft.choice == soul::Override::force)
        draft.penalty = soul::force_cost(draft.opposed, draft.count, draft.result);
    if (draft.result == soul::Debate::unavailable) return;

    if (!draft.command && draft.result == soul::Debate::won) {
        // 연달아 말하는 세 사람을 한 목록에 넣어 화자가 바뀔 때 대화창이 닫히지 않게 한다.
        const auto voice = voice_for(speaker, hero);
        speak(speaker, hero, voice.tone == soul::tone_down
            ? L"그대의 말을 듣고 보니 일리가 있군.\n내가 낸 반대 의견은 거두겠네."
            : L"그만한 계책이 있었다면 저도 더는 말리지 않겠습니다.\n이번 출진에 힘을 보태겠습니다.", false);
        auto approver = draft.governor;
        if (!approver) {
            for (unsigned i = 0; i < draft.count; ++i)
                if (draft.members[i].role == 1) {
                    approver = draft.members[i].id;
                    break;
                }
        }

        const auto chief = approver ? officer_at(approver) : 0;
        if (chief && chief != speaker && chief != hero) {
            speak(chief, hero, council_voice(approver).proceed, false);
            speak(hero, chief, L"명을 받들겠습니다!\n반드시 승전보를 올리겠습니다.");
        } else {
            speak(hero, speaker, L"뜻을 함께해 주시니 든든합니다.\n이제 힘을 모아 적을 무찌릅시다!");
        }

        return;
    }

    const wchar_t* reply;
    if (draft.choice == soul::Override::force)
        reply = L"염려하는 바는 잘 알겠네. 허나 지금 이 기회를 놓칠 수는 없네.\n전군, 출진하라!";
    else if (draft.result == soul::Debate::won)
        reply = council_voice(draft.hero).proceed;
    else
        reply = draft.command ? council_voice(draft.hero).withdraw
        : L"제가 미처 헤아리지 못했습니다.\n이번 건의는 거두겠습니다.";
    speak(hero, speaker, reply);
}

void ask(Registers& r) {
    // 원작이 고견을 묻지 않은 경우. 같은 도시의 재직 장수에게만 개입 기회를 준다.
    if (!frame || !eligible || draft.vote || r.rdi != officer_at(draft.governor) ||
        !CouncilDebate{}.ready()) return;

    wchar_t city[32]{};
    if (draft.target && draft.target <= s8::domain::CITY_NAMES.size()) {
        const auto name = s8::domain::CITY_NAMES[draft.target - 1];
        MultiByteToWideChar(CP_UTF8,0,name.data(),static_cast<int>(name.size()),city,31);
    } else if (draft.target >= 52) {
        // 공용 ReadCityName과 같은 확장 도시 지명표. 표시 번호 52는 건업이 사용한다.
        const auto header = read<std::uintptr_t>(game_base + 0x2c64390);
        if (header) {
            const unsigned index = 9079u + draft.target - 52u;
            const auto stride = read<std::uint16_t>(header + 10);
            const auto start = read<std::uint32_t>(header + 16);
            if (index < read<std::uint16_t>(header + 8) && stride >= 4 && start) {
                const auto table = header + start;
                const auto offset = read<std::uint32_t>(table + index * stride);
                if (offset) wcsncpy_s(city, reinterpret_cast<const wchar_t*>(table + offset), _TRUNCATE);
            }
        }
    }

    const auto hero = officer_at(draft.hero);
    const auto plan = draft.away == 0
        ? (city[0] ? std::wstring(city) + L"에 주인이 없다 하네." : std::wstring(L"인근에 빈 성이 있다 하네.")) +
            L"\n다른 이가 먼저 차지하기 전에 군사를 보내려 하네."
        : (city[0] ? std::wstring(city) + L" 방면으로 " : std::wstring(L"적진으로 ")) +
            L"군사를 내고자 하네.\n그대의 생각은 어떠한가?";
    speak(r.rdi, hero, plan.c_str());
    using Confirm = bool (*)(const wchar_t*,int,int,bool,int,bool);
    if (!reinterpret_cast<Confirm>(game_base + 0x16710)(L"출진에 반대하고 설전을 벌이시겠습니까?",1232,1196,false,
        INT32_MAX,false)) return;

    draft.vote = -1;
    contest(false);
    if (draft.result == soul::Debate::unavailable) return;

    // 0x18F3F80 안에서 원작의 찬성·반대 분기로 복귀한다. 비용 정산은 원작에 맡긴다.
    reinterpret_cast<BranchFrame&>(r).continuation = game_base +
        (draft.decision == Decision::withdraw ? 0x18f411e : 0x18f410c);
}

void publish() {
    frame = 0;
    if (!draft.direct && draft.vote < 0) {
        if (draft.decision == Decision::withdraw)
            SoulGovernorWithdrawnV1(draft.year * 12 + draft.month, draft.force, draft.origin, draft.target, 1);
        FILE* file = nullptr;
        if (!_wfopen_s(&file, (folder + L"march-council.log").c_str(), L"a, ccs=UTF-8")) {
            std::fwprintf(file, L"%u년 %u월 태수 %u · %u→%u · 주인공 %u 반대 · %ls\n",
                draft.year, draft.month, draft.governor, draft.origin, draft.target, draft.hero,
                draft.decision == Decision::withdraw ? L"철회 및 재출진 금지" :
                draft.decision == Decision::overrule ? L"태수 설전 패배 후 강행" : L"출진 진행");
            std::fclose(file);
        }
    }

    if (draft.direct) {
        FILE* file = nullptr;
        if (!_wfopen_s(&file, (folder + L"march-council.log").c_str(), L"a, ccs=UTF-8")) {
            const wchar_t* choice = draft.choice == soul::Override::force ? L"강행" :
                draft.result == soul::Debate::lost ? L"설전 패배" :
                draft.result == soul::Debate::draw ? L"설전 무승부" :
                draft.result == soul::Debate::won ? L"설전 승리 대화 완료" :
                draft.result == soul::Debate::blocked ? L"방관 보복으로 강제 취소" :
                draft.result == soul::Debate::accepted ? L"간언 수용" : L"일반";
            std::fwprintf(file,L"%ls · %ls · 반대 %u명 · 지지 감점 %u\n",
                choice, soul::withdrawn(draft.result, draft.choice) ? L"출진 철회" : L"출진 절차 진행", draft.opposed,
                draft.penalty);
            std::fclose(file);
        }
    }

    AcquireSRWLockExclusive(&lock);
    pending.push_back(draft);
    ReleaseSRWLockExclusive(&lock);
}

void allowed(Registers& r) {
    if (frame == r.rbp && !draft.direct) publish();
}

// 편제 확인을 마친 공용 처리에서 상대 비책 통지보다 먼저 부른다.
extern "C" __declspec(dllexport) int SoulReviewMarchV1(int origin, int target) {
    if (!frame || !draft.direct || draft.origin != origin || draft.target != target) return 0;
    if (!reviewed) {
        reviewed = true;
        player_objection(false);
    }

    return soul::withdrawn(draft.result, draft.choice);
}

void after_formation(Registers& r) {
    if (frame != r.rbp || !reviewed) return;
    if (soul::withdrawn(draft.result, draft.choice)) {
        blocked.store(true);
        // 취소를 확정한 경로에서 bl=1로 명령을 끝내고 편제 자료를 정리한다.
        reinterpret_cast<BranchFrame&>(r).continuation = game_base + 0x194a774;
    }

    publish();
}

// 원작이 거절하면 0x194A45F에서 정리 경로로 간다. 승인 후 자동으로 편성한
// 건의만 0x194A557에서 이곳으로 오며 수동 편제의 임시 자료는 만들지 않았다.
void approved_proposal(Registers& r) {
    if (frame != r.rbp || !draft.direct || draft.command || reviewed) return;

    reviewed = true;
    player_objection(true);
    const bool cancel = soul::withdrawn(draft.result, draft.choice);
    if (cancel) {
        blocked.store(true);
        reinterpret_cast<BranchFrame&>(r).continuation = game_base + 0x194cc59;
    }

    publish();
    if (!cancel && !routes.empty() && routes.back().confirm)
        routes.back().confirm(draft.origin, draft.target);
}

void cleanup(Registers& r) {
    if (frame != r.rbp) return;

    if (!draft.direct) {
        if (draft.vote < 0 && draft.decision == Decision::none) draft.decision = Decision::withdraw;
        publish();
        return;
    }

    // 원작에서 거절하거나 편제를 취소한 안건은 표와 감점을 남기지 않는다.
    FILE* file = nullptr;
    if (!_wfopen_s(&file, (folder + L"march-council.log").c_str(), L"a, ccs=UTF-8")) {
        std::fwprintf(file, L"%ls %u→%u · 심의 전 종료\n",
            draft.command ? L"출진 명령" : L"출진 건의", draft.origin, draft.target);
        std::fclose(file);
    }

    frame = 0;
}
} // namespace marches

extern "C" __declspec(dllexport) int SoulMarchV3(marches::Agenda* row, int mode) {
    using namespace marches;
    AcquireSRWLockExclusive(&lock);
    if (mode == 2) {
        pending.clear();
        withdrawals.clear();
        routes.clear();
        blocked.store(false);
        reviewed = false;
        frame = question = 0;
        challenged = eligible = false;
    }
    else if (mode == 1 && !pending.empty()) pending.erase(pending.begin());
    else if (row && !pending.empty()) *row = pending.front();

    const bool more = !pending.empty();
    ReleaseSRWLockExclusive(&lock);
    return more;
}
