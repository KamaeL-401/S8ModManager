// 처형 확정분을 저장할 때만 조회한다. 상생 관계는 원작 복수 판정에서만 다룬다.
extern "C" __declspec(dllexport) unsigned SoulExecutionKinV1(unsigned victim, unsigned executor,
                                                           std::uint16_t* ids, unsigned capacity) {
    if (!game_base || !victim || victim > 5200 || !ids) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root) return 0;

    const auto roster = root + ROOT_OFFICERS;
    const auto deceased = read<std::uintptr_t>(roster + victim * 8);
    if (!deceased || read<std::uintptr_t>(deceased) != game_base + 0x2688548 ||
        read<std::uint16_t>(deceased + 8) != victim) return 0;

    unsigned count = 0;
    for (unsigned id = 1; id <= 5200 && count < capacity; ++id) {
        if (id == victim || id == executor) continue;

        const auto person = read<std::uintptr_t>(roster + id * 8);
        if (!person || read<std::uintptr_t>(person) != game_base + 0x2688548 ||
            read<std::uint16_t>(person + 8) != id) continue;

        const auto role = read<std::uintptr_t>(person + 0x10);
        if (!role) continue;

        const auto status = read<std::uint8_t>(role + 8);
        if (status >= 1 && status <= 10 && family(deceased, person))
            ids[count++] = static_cast<std::uint16_t>(id);
    }

    return count;
}

// 게임의 실행 순서 그대로 모은다. 저장 버퍼 반영이 성공한 분량만 제거한다.
namespace succession {
thread_local std::vector<std::uint16_t> scripts;
}

namespace events {
using RequestScreen = void (*)();
RequestScreen request_screen = nullptr;

enum class Kind : std::uint16_t { event = 1, chronicleRun, chronicleDone, tavern, execution, release,
    chronicleQuiet, eventQuiet,
    duelWon, duelLost, duelDraw, debateWon, debateLost, debateDraw };

struct Entry { std::uint16_t officer; Kind kind; std::uint16_t number; };
static_assert(sizeof(Entry) == 6);
SRWLOCK lock = SRWLOCK_INIT;
std::array<Entry, 8192> pending{};
unsigned head = 0, count = 0;
std::uint16_t player = 0;

bool record(Kind kind, unsigned number, unsigned actor = 0, bool autonomous = false) {
    const bool prisoner = kind == Kind::execution || kind == Kind::release;
    const bool contest = kind >= Kind::duelWon;
    if (!number || number > (prisoner || contest ? 5200u : kind == Kind::tavern ? 600u : 1200u))
        return false;
    if ((prisoner || contest) && (!actor || actor > 5200 || actor == number)) return false;

    bool queued = false;
    AcquireSRWLockExclusive(&lock);
    if (player && player != UINT16_MAX && ((!prisoner && !contest) || autonomous || actor == player)) {
        if (count < pending.size()) {
            pending[(head + count) % pending.size()] = {
                static_cast<std::uint16_t>(prisoner ? actor : player), kind, static_cast<std::uint16_t>(number)
            };

            ++count;
            queued = true;
        } else {
            OutputDebugStringW(L"[S8.Soul] 사건 기록 대기열이 가득 찼습니다.\n");
        }
    }

    ReleaseSRWLockExclusive(&lock);
    return queued;
}

using ContestAllowed = bool (*)();
ContestAllowed contest_allowed = nullptr;

// 원작 장면 종료 처리. 참가자 순서와 승자 순서를 따로 읽어 주인공 기준으로 바꾼다.
void contest_finished(Registers& r) {
    if (!contest_allowed || !contest_allowed()) return;

    const auto result = read<std::uintptr_t>(r.r13 + 8);
    if (!result || result == marches::council_result.load()) return;

    const auto first = read<std::uintptr_t>(r.r13 + 0x20);
    const auto second = read<std::uintptr_t>(r.r13 + 0x28);
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root || !first || !second || first == second) return;

    const auto hero = read<std::uintptr_t>(root + 0xe0);
    if (hero != first && hero != second) return;

    const auto rival = hero == first ? second : first;
    const auto winner = read<std::uintptr_t>(result + 8);
    if (winner && winner != hero && winner != rival) return;

    const bool debate = read<std::uint8_t>(r.r13 + 0x13) != 0;
    const Kind kind = !winner ? (debate ? Kind::debateDraw : Kind::duelDraw)
        : winner == hero ? (debate ? Kind::debateWon : Kind::duelWon)
                         : (debate ? Kind::debateLost : Kind::duelLost);
    if (record(kind, read<std::uint16_t>(rival + 8), read<std::uint16_t>(hero + 8)) && request_screen)
        request_screen();
}

// 전투 후 직접 처분 확정 경로다. 처형은 한 명씩, 일괄 석방은 명단을 비우기 전에 받는다.
void executed(Registers& r) {
    const auto hero = read<std::uintptr_t>(r.rbp - 0x28);
    if (hero && r.rdi)
        record(Kind::execution, read<std::uint16_t>(r.rdi + 8), read<std::uint16_t>(hero + 8));
}

// 자율 처형 명단의 각 포로와 게임이 처분자로 넘기는 승리 세력 군주.
void autonomous_execution(Registers& r) {
    if (r.rsi && r.rbx)
        record(Kind::execution, read<std::uint16_t>(r.rbx + 8), read<std::uint16_t>(r.rsi + 8), true);
}

void release_list(std::uintptr_t ruler, std::uintptr_t list, bool autonomous) {
    const auto handle = read<std::uintptr_t>(list + 8);
    const auto heads = read<std::uintptr_t>(game_base + 0x34c8630);
    if (!ruler || !handle || !heads) return;

    const auto index = read<unsigned>(handle);
    if (index >= read<unsigned>(game_base + 0x34c8660)) return;

    const auto actor = read<std::uint16_t>(ruler + 8);
    auto node = read<std::uintptr_t>(heads + index * sizeof(std::uintptr_t));

    for (unsigned i = 0; node && i < 5200; ++i) {
        const auto officer = read<std::uintptr_t>(node);
        if (officer) record(Kind::release, read<std::uint16_t>(officer + 8), actor, autonomous);
        node = read<std::uintptr_t>(node + 8);
    }
}

void released(Registers& r) {
    release_list(read<std::uintptr_t>(r.rbp - 0x28), r.r13, false);
}

void autonomous_release(Registers& r) {
    // 처형 때와 같은 군주를 사용한다. 석방 명단은 현재 함수의 지역 변수다.
    release_list(read<std::uintptr_t>(r.rbp - 0x80), r.rbp, true);
}

// 각본을 찾지 못한 조기 반환과 확인창 취소는 이 지점을 지나지 않는다.
void finished(Registers& r) {
    const auto stage = read<std::uintptr_t>(r.rbp - 0x10);
    const auto id = static_cast<std::uint16_t>(r.rsi);
    if (!stage || read<std::uint16_t>(stage + 8) != id)
        return;

    const auto kind = read<std::uint8_t>(stage + 0xc);
    if (kind == 1) {
        record(Kind::chronicleRun, id);
    } else if (kind == 2) {
        // 연의전 안의 보조 각본이나 결과만 보기에서도 행동 기록과 선악은 유지한다.
        const bool quiet = succession::scripts.size() > 1 ||
            (game_base && read<std::uint8_t>(game_base + 0x2e9a58a) != 0);
        if (record(quiet ? Kind::eventQuiet : Kind::event, id) && !quiet && request_screen)
            request_screen();
    }
}

// 완료 연월이 쓰이는 시점. 모드 0의 연의전만 받는다.
void settled(Registers& r) {
    if (r.rsi && read<int>(r.rbp - 0x70) == 0 && read<std::uint8_t>(r.rsi + 0xc) == 1 &&
        read<std::uint8_t>(r.rsi + 0xfd))
    {
        // 연의전 화면이 실행기에서 돌아온 뒤 지우는 결과만 보기 표시를 완료 시점에 읽는다.
        const bool quiet = game_base && read<std::uint8_t>(game_base + 0x2e9a58a) != 0;
        record(quiet ? Kind::chronicleQuiet : Kind::chronicleDone, read<std::uint16_t>(r.rsi + 8));
    }
}

// 의뢰 완료 비트를 기록하는 지점. 이미 비트가 선 의뢰의 반복 완료도 포함한다.
void tavern(Registers& r) {
    if (r.rcx < 75 && r.rdx < 8)
        record(Kind::tavern, static_cast<unsigned>(r.rcx * 8 + r.rdx + 1));
}
}

namespace succession {
enum class Cause : std::uint8_t { unknown, automatic, abdication, chronicle, split };

struct Notice {
    std::uint16_t former, successor, story;
    std::uint8_t force;
    Cause cause;
};

static_assert(sizeof(Notice) == 8);
std::array<Notice, 512> pending{};
unsigned count = 0;
std::atomic_bool ready{false};

// 연의전 실행과 결과 적용의 호출 범위만 추적한다. 같은 달의 일반 사건은 포함하지 않는다.
void enter_script(Registers& r) {
    const auto stage = read<std::uintptr_t>(r.rbp - 0x10);
    scripts.push_back(stage && read<std::uint8_t>(stage + 12) == 1 ? read<std::uint16_t>(stage + 8) : 0);
}

void enter_result(Registers& r) {
    scripts.push_back(!static_cast<unsigned>(r.r8) && read<std::uint8_t>(r.rsi + 12) == 1
        ? read<std::uint16_t>(r.rsi + 8) : 0);
}

void leave(Registers&) {
    if (!scripts.empty()) scripts.pop_back();
}

std::uint16_t active_story() {
    if (!scripts.empty()) return scripts.back();
    // 연출을 기다리는 각본은 실행 함수가 돌아온 뒤에도 현재 명령 묶음의 +2C에 사건 번호를 보관한다.
    if (!ready.load()) return 0;

    const auto commands = read<std::uintptr_t>(game_base + 0x2e9c960);
    if (!commands) return 0;

    const auto id = read<std::uint16_t>(commands + 0x2c);
    if (!id || id > 1200) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto stage = root ? read<std::uintptr_t>(root + 0x554e08 + id * 8) : 0;
    return stage && read<std::uint8_t>(stage + 12) == 1 ? id : 0;
}

void record(std::uintptr_t force, std::uintptr_t next, Cause cause, std::uint16_t story = 0) {
    const auto former = read<std::uintptr_t>(force + 0xc0);
    if (!former || !next || former == next) return;

    Notice row{read<std::uint16_t>(former + 8), read<std::uint16_t>(next + 8), story,
               read<std::uint8_t>(force + 8), story ? Cause::chronicle : cause};
    AcquireSRWLockExclusive(&events::lock);
    if (count < pending.size()) pending[count++] = row;
    else OutputDebugStringW(L"[S8.Soul] 군주 계승 대기열이 가득 찼습니다.\n");
    ReleaseSRWLockExclusive(&events::lock);
}

void change(Registers& r) {
    // 세력의 군주 포인터를 교체하는 명령 직전. 평정 양위는 사유 13을 전달한다.
    if (r.r15 == 13) record(r.rsi, r.rdi, Cause::abdication);
    else record(r.rsi, r.rdi, Cause::automatic, active_story());
}

void script_post(Registers& r) {
    if (const auto story = active_story()) record(r.rdi, r.rsi, Cause::chronicle, story);
}

void split(Registers& r) {
    // 후계 분열 처리 뒤 독립한 장수가 실제로 다른 세력의 군주가 된 경우만 기록한다.
    const auto branch = read<std::uintptr_t>(r.rdi + 0x18);
    if (branch && branch != r.r15 && read<std::uintptr_t>(branch + 0xc0) == r.rdi)
        record(r.r15, r.rdi, Cause::split);
}
}

extern "C" __declspec(dllexport) unsigned SoulSuccessionV1(succession::Notice* rows, unsigned size) {
    AcquireSRWLockExclusive(&events::lock);
    const unsigned n = std::min(size, succession::count);
    if (rows) std::copy_n(succession::pending.data(), n, rows);
    else {
        succession::count -= n;
        std::memmove(succession::pending.data(), succession::pending.data()+n,
                     succession::count * sizeof(succession::Notice));
    }

    ReleaseSRWLockExclusive(&events::lock);
    return n;
}

extern "C" __declspec(dllexport) void SoulPlayerV1(std::uint16_t id, int reset) {
    if (reset) council::clear();
    AcquireSRWLockExclusive(&events::lock);
    if (reset) {
        events::head = events::count = 0;
        succession::count = 0;
    }

    events::player = id;
    ReleaseSRWLockExclusive(&events::lock);
}

extern "C" __declspec(dllexport) unsigned SoulEventsV1(events::Entry* rows, unsigned size) {
    using namespace events;
    AcquireSRWLockExclusive(&lock);
    const unsigned n = (std::min)(size, count);
    if (rows) {
        for (unsigned i = 0; i < n; ++i)
            rows[i] = pending[(head + i) % pending.size()];
    } else {
        head = (head + n) % static_cast<unsigned>(pending.size());
        count -= n;
    }

    ReleaseSRWLockExclusive(&lock);
    return n;
}
