#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "../S8.Pungun.Cities/city_expansion.h"
#include "../S8.Pungun.Cities/mid_hook.h"
#include <bit>
#include "soul_score.h"
#include "soul_revenge.h"
#include "soul_caution.h"
#include "soul_talk.h"
#include "soul_style.h"
#include "soul_event_voice.h"
#include "soul_family.h"
#include "soul_portraits.h"
#include "soul_contest.h"
#include "soul_debate.h"
#include "../../domain/city_management.h"

#include <algorithm>
#include <atomic>
#include <random>
#include <array>
#include <cstddef>
#include <cstdio>
#include <cwchar>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {
using namespace s8::pungun::cities;
namespace soul = s8::pungun::soul;

struct Draft {
    std::uint8_t dream;
    std::int8_t good;
    std::uint8_t secondary;
};

// 장수 번호 순서. 0번은 빈 칸이고 1~1000 만 있다. 추가 장수는 명부에서 읽어 저장 자료에 덧붙인다.
constexpr Draft drafts[] = {
#include "soul.inc"
};

constexpr unsigned OFFICER_COUNT = static_cast<unsigned>(std::size(drafts)) - 1;
static_assert(sizeof(Draft) == 3 && OFFICER_COUNT == 1000);

// 저장 슬롯마다 교체한다. 게임 함수를 부를 때는 잠금을 보유하지 않는다.
SRWLOCK profile_lock = SRWLOCK_INIT;
std::array<Draft, 65536> profiles{};
bool has_session = false;

// 판정 중에는 관리 코드나 저장 자료에 접근하지 않는다. 한 쌍에 대한 결과만 읽는다.
using ReactionMap = std::unordered_map<std::uint32_t, soul::Reaction>;
ReactionMap reactions;
SRWLOCK reaction_lock = SRWLOCK_INIT;

std::uint32_t pair_key(unsigned a, unsigned b) {
    return (std::min(a, b) << 16) | std::max(a, b);
}

extern "C" __declspec(dllexport) void SoulReactionsV1(const soul::Reaction* rows, int count) {
    ReactionMap next;
    next.reserve(count);
    for (int i = 0; i < count; ++i)
        next.emplace(pair_key(rows[i].actor, rows[i].other), rows[i]);
    AcquireSRWLockExclusive(&reaction_lock);
    reactions.swap(next);
    ReleaseSRWLockExclusive(&reaction_lock);
}

soul::Reaction reaction_for(unsigned a, unsigned b) {
    AcquireSRWLockShared(&reaction_lock);
    const auto found = reactions.find(pair_key(a, b));
    const auto result = found == reactions.end() ? soul::Reaction{} : found->second;
    ReleaseSRWLockShared(&reaction_lock);

    return result;
}

extern "C" __declspec(dllexport) void SoulReactionV1(std::uint16_t a, std::uint16_t b, soul::Reaction* out) {
    *out = reaction_for(a, b);
}

bool profile(unsigned id, Draft& value) {
    if (!id || id >= UINT16_MAX)
        return false;

    AcquireSRWLockShared(&profile_lock);
    const bool found = has_session ? profiles[id].dream != 255 : id <= OFFICER_COUNT;
    if (found)
        value = has_session ? profiles[id] : drafts[id];
    ReleaseSRWLockShared(&profile_lock);

    return found;
}

extern "C" __declspec(dllexport) int SoulReadV1(unsigned id, Draft* value) {
    return value && profile(id, *value);
}

// 1~1000번은 번호순 3바이트, 별도 지정된 추가 장수만 번호 2바이트를 앞에 붙인다.
extern "C" __declspec(dllexport) int SoulDefaultsV1(Draft* data, unsigned bytes) {
    if (!data || bytes != OFFICER_COUNT * sizeof(Draft))
        return 0;
    std::memcpy(data, drafts + 1, bytes);
    return 1;
}

extern "C" __declspec(dllexport) int SoulReplaceV1(const std::uint8_t* data, unsigned bytes) {
    constexpr unsigned base = OFFICER_COUNT * sizeof(Draft);
    if (!data && !bytes) {
        AcquireSRWLockExclusive(&profile_lock);
        has_session = false;
        ReleaseSRWLockExclusive(&profile_lock);

        return 1;
    }

    if (!data || bytes < base || (bytes - base) % 5)
        return 0;

    unsigned last = OFFICER_COUNT;
    for (unsigned i = 0; i < bytes; i += 3) {
        if (i >= base) {
            const unsigned id = data[i] | (data[i + 1] << 8);
            if (id <= last || id == UINT16_MAX)
                return 0;

            last = id;
            i += 2;
        }

        if (data[i] >= soul::DREAM_COUNT || data[i + 2] >= soul::DREAM_COUNT ||
            std::abs(static_cast<int>(static_cast<std::int8_t>(data[i + 1]))) > 100)
            return 0;
    }

    AcquireSRWLockExclusive(&profile_lock);
    std::memcpy(profiles.data() + 1, data, base);
    std::fill(profiles.begin() + OFFICER_COUNT + 1, profiles.end(), Draft{255, 0, 0});
    for (unsigned i = base; i < bytes; i += 5)
        std::memcpy(&profiles[data[i] | (data[i + 1] << 8)], data + i + 2, sizeof(Draft));
    has_session = true;
    ReleaseSRWLockExclusive(&profile_lock);

    return 1;
}

// 상성 거리 함수 0x175B170(장수, 장수)의 끝. eax = 거리, rdi 와 rbx = 두 장수(둘 다 확인을 마친 자리).
constexpr std::uintptr_t DISTANCE = 0x175b170, DISTANCE_RESULT = 0x175b1ca;
constexpr std::uintptr_t ROOT_OFFICERS = 0x21bdf0;
// 특수 관계 종류(장수, 장수, 0): 1 의형제 2 배우자. 상생 기록(뿌리, 장수, 장수): +0x18 이 2 면 상생, +0x19 첫 비트는 무효.
constexpr std::uintptr_t RELATION_KIND = 0x17b6aa0, NATURE_RECORD = 0x16c4790;
// 원작 가족 판정(묶음): 부모·자식, 배우자, 형제·친척, 의형제, 같은 가문.
constexpr std::uintptr_t FAMILY = 0x178f7d0;

using soul::FamilyQuestion;

std::uintptr_t game_base;
std::wstring folder;
bool original_distance = false; // 비교할 때만 켠다. 켜면 원작 거리를 그대로 둔다.

template<typename T>
T read(std::uintptr_t address) {
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
    return value;
}

#include "soul_additional.inl"
#include "soul_jewels.inl"

bool load(std::uintptr_t person, soul::Officer& out) {
    const unsigned id = read<std::uint16_t>(person + 8);
    Draft current{};
    if (!profile(id, current))
        return false;

    out = {
        current.dream, current.good, read<std::uint8_t>(person + 0x64), read<std::uint8_t>(person + 0x82),
           read<std::uint8_t>(person + 0x83), read<std::uint8_t>(person + 0xa4), read<std::uint16_t>(person + 0x106),
           read<std::uint16_t>(person + 0x104), read<std::uint16_t>(person + 0x108)
    };

    // 풍운이 빈 칸에 만든 장수는 성격·물욕이 비어 있을 수 있다. 궁합 계산에서만 중립값을 쓴다.
    if (id > OFFICER_COUNT) {
        if (!out.personality) out.personality = 4;
        if (!out.greed) out.greed = 2;
    }

    return soul::valid(out);
}

bool family(std::uintptr_t a, std::uintptr_t b) {
    const FamilyQuestion question{a, b};
    return reinterpret_cast<bool (*)(const FamilyQuestion*)>(game_base + FAMILY)(&question);
}

std::uintptr_t nature_record(std::uintptr_t a, std::uintptr_t b) {
    return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
        game_base + NATURE_RECORD)(read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA), a, b);
}

bool active_synergy_record(std::uintptr_t record) {
    return soul::active_synergy(read<std::uint8_t>(record + 0x18), read<std::uint8_t>(record + 0x19));
}

// 배우자, 의형제, 가족, 상생인가.
bool bonded(std::uintptr_t a, std::uintptr_t b) {
    const auto kind =
        reinterpret_cast<std::uint8_t (*)(std::uintptr_t, std::uintptr_t, void*)>(game_base + RELATION_KIND)(a,
            b, nullptr);
    if (kind == 1 || kind == 2 || family(a, b))
        return true;

    const auto record = nature_record(a, b);
    return record && active_synergy_record(record);
}

void revenge(Registers& regs) {
    // 원래 호출의 인수는 피살자와 복수 후보이다. 가해자와의 기존 원수 관계 처리는 원작에 맡긴다.
    regs.rax = soul::revenge_relation(reinterpret_cast<const FamilyQuestion*>(regs.rcx),
        reinterpret_cast<bool (*)(const FamilyQuestion*)>(game_base + FAMILY),
        [](std::uintptr_t victim, std::uintptr_t candidate) {
            const auto record = nature_record(victim, candidate);
            if (!record)
                return false;

            // 원작의 앞선 상생 검사와 같은 순서로 관계 기록의 유효 여부를 확인한다.
            const auto valid = read<std::uintptr_t>(read<std::uintptr_t>(record) + 0x48);
            return reinterpret_cast<bool (*)(std::uintptr_t)>(valid)(record) && active_synergy_record(record);
        });
}

bool other_dream(std::uintptr_t person, Draft& value) {
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    return person && root && person != read<std::uintptr_t>(root + 0xe0) &&
        profile(read<std::uint16_t>(person + 8), value);
}

void invitation(Registers& regs) {
    // 일반 등용과 포로 권유의 공통 확률. 원작의 거절 사유 판정 뒤, 확정 여부 계산 전이다.
    Draft value;
    if (original_distance || !regs.rsi || regs.rsi >= 100 || !other_dream(regs.r12, value)) return;

    Draft recruiter;
    const int good = other_dream(regs.r14, recruiter) ? recruiter.good : 0;
    const auto applicant = regs.r12;
    const auto force = read<std::uintptr_t>(applicant + 0x18);
    const bool transfer = force && regs.r14 && force != read<std::uintptr_t>(regs.r14 + 0x18);
    regs.rsi = soul::recruitment_chance(static_cast<int>(regs.rsi), value.dream, good,
        {read<std::uint8_t>(applicant + 0x5e)}, transfer, read<std::uint8_t>(applicant + 0xec));
}

void decide_execution(Registers& regs) {
    // 나이·관계·게임 설정에 따른 배제 뒤, 원작의 난수와 비교할 처형 기준값만 조정한다.
    Draft ruler;
    if (!original_distance && regs.rbp > 0 && regs.rbp < 100 && other_dream(regs.rsi, ruler))
        regs.rbp = soul::execution_chance(static_cast<int>(regs.rbp), ruler.good,
            {read<std::uint8_t>(regs.rsi + 0x5e)}, ruler.dream);
}

void after_damage(Registers& regs) {
    const auto unit = regs.r14;
    const auto table = read<std::uintptr_t>(unit);
    const auto remaining = reinterpret_cast<unsigned (*)(std::uintptr_t)>(
        read<std::uintptr_t>(table + 0x30))(unit);
    regs.rax = remaining;
    if (!remaining || table != game_base + 0x2718188) return;

    const auto model = read<std::uintptr_t>(unit + 8);
    if (read<unsigned>(model + 0x6c0) & 0x10) return; // 이미 이탈 대기 중

    const auto strength = read<std::uintptr_t>(model + 0x18);
    Draft value;
    if (!strength || !other_dream(read<std::uintptr_t>(model + 0x60), value) ||
        !soul::withdraw_early(value.dream, remaining, read<unsigned>(strength))) return;
    if (!reinterpret_cast<bool (*)(std::uintptr_t)>(game_base + 0x1e3a770)(unit) ||
        reinterpret_cast<bool (*)(std::uintptr_t, bool, bool)>(game_base + 0x1e435b0)(unit, true, false) ||
        reinterpret_cast<bool (*)(std::uintptr_t)>(game_base + 0x1e41b10)(unit)) return;

    const auto root = read<std::uintptr_t>(read<std::uintptr_t>(model + 0x10));
    for (auto offset : {0x10, 0x18}) {
        const auto side = read<std::uintptr_t>(root + offset);
        const auto army = side ? read<std::uintptr_t>(side + 0x20) : 0;
        if (army && read<std::uintptr_t>(army + 0xa8) == unit) return;
    }

    // 병력은 그대로 두고 원작 이탈 처리로 보낸다. 상대 없이 유형 5로 처리해 포박 추첨을 피한다.
    regs.r15 = 0;
    regs.r13 = 10; // 0x1e42c67 분기표의 기본값
    regs.rax = 0;
}

void adjust(Registers& regs) {
    soul::Officer a, b;
    if (!original_distance && regs.rdi != regs.rbx) {
        const unsigned first = read<std::uint16_t>(regs.rdi + 8), second = read<std::uint16_t>(regs.rbx + 8);
        if (!first || !second || first == second)
            return;

        const int before = static_cast<int>(regs.rax & 0xff);
        const int base = load(regs.rdi, a) && load(regs.rbx, b) ? soul::adjusted_distance(before, a, b) : before;
        const int after = soul::remembered_distance(before, base, reaction_for(first, second).trust);

        // 맺어진 사이는 영혼이 달라도 원작보다 멀어지지 않는다.
        if (after <= before || !bonded(regs.rdi, regs.rbx))
            regs.rax = static_cast<std::uint64_t>(after);
    }
}

// 모드 폴더에 selftest 파일이 있을 때만: 자료가 올라온 뒤 게임 함수를 직접 불러 결과를 적는다.
bool officer_ready(unsigned id, std::uintptr_t& person) {
    __try {
        const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
        person = root ? read<std::uintptr_t>(root + ROOT_OFFICERS + id * 8) : 0;
        return person && read<std::uint16_t>(person + 8) == id && read<std::uint8_t>(person + 0x64) != 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

// 포로·재야 장수도 사건의 당사자가 되므로 소속이나 관직을 요구하지 않는다.
extern "C" __declspec(dllexport) int SoulHonorV1(unsigned id) {
    std::uintptr_t person;
    if (!game_base || !id || id > 5200 || !officer_ready(id, person)) return 8;
    return read<std::uint8_t>(person + 0x5e) & 15;
}

bool self_test() {
    if (GetFileAttributesW((folder + L"selftest").c_str()) == INVALID_FILE_ATTRIBUTES)
        return false;

    std::uintptr_t person = 0;
    for (unsigned i = 0; i < 600 && !(officer_ready(521, person) && officer_ready(952, person)); ++i)
        Sleep(500);
    Sleep(2000);
    FILE* file = nullptr;
    if (_wfopen_s(&file, (folder + L"selftest.csv").c_str(), L"w") || !file)
        return false;

    std::fputs("a,b,sang_a,sang_b,result,per_a,per_b,greed_a,greed_b,hob_a,hob_b,val_a,val_b,m_a,m_b,c_a,c_b,i_a,i_b\n",
        file);
    const auto distance = reinterpret_cast<std::uint8_t (*)(std::uintptr_t, std::uintptr_t)>(game_base + DISTANCE);
    constexpr unsigned lords[]{521, 952, 553, 736, 35, 1};

    for (const unsigned lord : lords) {
        for (unsigned id = 1; id <= OFFICER_COUNT; ++id) {
            std::uintptr_t a = 0, b = 0;
            if (!officer_ready(lord, a) || !officer_ready(id, b))
                continue;

            std::fprintf(file, "%u,%u,%u,%u,%u", lord, id, read<std::uint8_t>(a + 0x5d), read<std::uint8_t>(b + 0x5d),
                         distance(a, b));
            for (const unsigned at : {0x64u, 0x82u, 0x83u, 0xa4u})
                std::fprintf(file, ",%u,%u", read<std::uint8_t>(a + at), read<std::uint8_t>(b + at));
            for (const unsigned at : {0x106u, 0x104u, 0x108u})
                std::fprintf(file, ",%u,%u", read<std::uint16_t>(a + at), read<std::uint16_t>(b + at));
            std::fputc('\n', file);
        }
    }

    std::fclose(file);
    return true;
}

#include "soul_compare.inl"
#include "soul_council.inl"
#include "soul_talk.inl"
#include "soul_marches.inl"
#include "soul_events.inl"


// 원작 사건 720의 재야 전환 분기(0x1BBC008). 신분이나 소속을 직접 쓰지 않는다.
extern "C" __declspec(dllexport) int SoulResignV1(unsigned id, unsigned force, unsigned roll) {
    constexpr unsigned char entry[]{0x48,0x85,0xc9,0x0f,0x84,0x8c,0x19,0,0,0x48,0x89,0x54,0x24,0x10};
    std::uintptr_t actor;
    Draft value;
    if (!game_base || original_distance || !id || id > OFFICER_COUNT || !officer_ready(id,actor) ||
        !other_dream(actor,value) ||
        std::memcmp(reinterpret_cast<const void*>(game_base+0x17551d0),entry,sizeof(entry))) return 0;

    const auto root=read<std::uintptr_t>(game_base+CITY_WORLD_POINTER_RVA);
    if (!read<std::uintptr_t>(root+0xe0)) return 0;

    const auto faction=read<std::uintptr_t>(actor+0x18);
    if (!faction || read<std::uint8_t>(faction+8)!=force || !read<std::uintptr_t>(actor+0x20)) return 0;

    const auto lord=read<std::uintptr_t>(faction+0xc0);
    const auto role=reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base+0x17126c0);
    if (!lord || lord==actor || role(actor)!=7 || bonded(actor,lord)) return 0;

    const int chance=soul::resignation_chance(read<std::uint8_t>(actor+0xec),value.dream,
        {read<std::uint8_t>(actor+0x5e)});
    if (roll>=static_cast<unsigned>(chance) || !marches::CouncilDebate{}.ready()) return 0;

    using Resign=void (*)(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t,bool,int,bool,int);
    reinterpret_cast<Resign>(game_base+0x17551d0)(actor,0,0,0,false,0,true,0);
    return role(actor)==10 && !read<std::uintptr_t>(actor+0x18);
}

// 원작 0x142C68F의 도독·태수 거병 분기. 귀속 장수와 도시, 성패는 원작이 결정한다.
int start_uprising(unsigned hero, unsigned force, unsigned lord, bool player) {
    constexpr unsigned char entry[]{0x48,0x85,0xc9,0x0f,0x84,0xf8,0x17,0,0,0x55,0x41,0x54,0x41,0x55,0x41,0x56};
    if (!game_base || !hero || hero > OFFICER_COUNT ||
        std::memcmp(reinterpret_cast<const void*>(game_base + 0x18bf070), entry, sizeof(entry)) != 0) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto protagonist=root ? read<std::uintptr_t>(root + 0xe0) : 0;
    if (!protagonist) return 0;

    auto actor=protagonist;
    if (player) {
        if (read<std::uint16_t>(actor + 8)!=hero) return 0;
    } else if (!officer_ready(hero,actor) || actor==protagonist) return 0;

    const auto old = read<std::uintptr_t>(actor + 0x18);
    if (!old || read<std::uint8_t>(old + 8) != force) return 0;

    const auto ruler = read<std::uintptr_t>(old + 0xc0);
    if (!ruler || ruler == actor || read<std::uint16_t>(ruler + 8) != lord ||
        !read<std::uintptr_t>(actor + 0x20) || !marches::CouncilDebate{}.ready()) return 0;

    const auto role = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x17126c0)(actor);
    if (role != 2 && role != 3) return 0;

    reinterpret_cast<void (*)(std::uintptr_t)>(game_base + 0x18bf070)(actor);
    return 1;
}

extern "C" __declspec(dllexport) int SoulUprisingV1(unsigned hero,unsigned force,unsigned lord) {
    return start_uprising(hero,force,lord,true);
}

extern "C" __declspec(dllexport) int SoulFactionUprisingV1(unsigned chief,unsigned force,unsigned lord) {
    return start_uprising(chief,force,lord,false);
}

// 군주 교체(1773A70)는 호출하지 않는다. 원작이 후임 미지정 시 쓰는 선출 함수만 평정에서 조회한다.
extern "C" __declspec(dllexport) unsigned SoulExpectedHeirV1(unsigned lord) {
    std::uintptr_t person;
    if (!succession::ready.load() || !lord || lord > OFFICER_COUNT || !officer_ready(lord, person))
        return 0;

    const auto force = read<std::uintptr_t>(person + 0x18);
    if (!force || read<std::uintptr_t>(force + 0xc0) != person) return 0;

    const auto next = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(game_base + 0x1775380)(force);
    return next ? read<std::uint16_t>(next + 8) : 0;
}

struct Site {
    std::uintptr_t rva;
    std::vector<std::uint8_t> code;
    MidHandler handler;
    bool branch = false;
    Replay replay = Replay::original;
};

#include "soul_ambition.inl"

DWORD WINAPI install(void*) {
    const auto game = GetModuleHandleW(L"SAN8RPK.exe");
    if (!game)
        return 0;

    game_base = reinterpret_cast<std::uintptr_t>(game);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(game);
    const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS*>(game_base + dos->e_lfanew);
    if (pe->OptionalHeader.SizeOfImage != 0x440f000 || pe->FileHeader.TimeDateStamp != 0x69a67ed1)
        return 0;

    if (const auto host = GetModuleHandleW(L"xinput1_4.dll")) {
        events::request_screen = std::bit_cast<events::RequestScreen>(GetProcAddress(host, "S8RequestSoulScreenV1"));
        events::contest_allowed = std::bit_cast<events::ContestAllowed>(GetProcAddress(host, "S8SoulContestAllowedV1"));
    }

    const std::array sites{
        // 야망은 호출과 바로 뒤의 공통값 읽기를 함께 대체한다.
        ambition::site(0x66c3c1, 0x88, ambition::load<&Registers::rdi, &Registers::rcx, 0>),
        // 두 확률식의 인수는 세력이다. 세력의 현재 군주를 따라간다.
        ambition::site(0x1453b76, 0x88, ambition::load<&Registers::r13, &Registers::rcx, 0xc0>),
        ambition::site(0x1453de4, 0x88, ambition::load<&Registers::rsi, &Registers::rcx, 0xc0>),
        ambition::site(0x170c5c4, 0x80, ambition::load<&Registers::rcx, &Registers::rax>),
        ambition::site(0x1719bc3, 0x80, ambition::load<&Registers::r14, &Registers::rax>),
        ambition::site(0x1753ed5, 0x80, ambition::load<&Registers::rsi, &Registers::rax>),
        ambition::site(0x177463e, 0x88, ambition::load<&Registers::rdi, &Registers::r9>),
        // 직전 의리 평균과 같은 두 장수. 원본의 평균, 난수와 범위 제한은 그대로 둔다.
        ambition::site(0x178e265, 0xb8, ambition::load<&Registers::r13, &Registers::rdi, 0xe0>),
        ambition::site(0x178e271, 0x90, ambition::load<&Registers::r12, &Registers::rdx>),
        ambition::site(0x18ee06c, 0x98, ambition::load<&Registers::rbx, &Registers::rbx>),
        ambition::site(0x18ee0fd, 0x98, ambition::load<&Registers::rbx, &Registers::rbx>),
        ambition::site(0x193c45b, 0x98, ambition::load<&Registers::r12, &Registers::rbx>),
        ambition::site(0x193c4c1, 0x98, ambition::load<&Registers::r12, &Registers::rbx>),
        ambition::site(0x1b9ee84, 0x80, ambition::load<&Registers::rdx, &Registers::rax>),
        Site{0x14a5582, {0x49,0x8b,0x45,0x08,0x33,0xf6}, events::contest_finished},
        Site{0x175c732, {0x48,0x8b,0x5c,0x24,0x30}, jewels::bonus},
        Site{0x1758106, {0x41,0xb9,0x17,0xfc,0xff,0xff}, invitation},
        Site{0x1e42c5a, {0x49,0x8b,0x06,0x49,0x8b,0xce,0xff,0x50,0x30}, after_damage, false, Replay::omit},
        Site{0x59b21a, {0xe8,0xb1,0x45,0x1f,0x01}, revenge, false, Replay::omit},
        Site{0x1773b6d, {0x48,0x89,0xbe,0xc0,0,0,0}, succession::change},
        Site{0x1758e35, {0x48,0x89,0xb7,0xc0,0,0,0}, succession::script_post},
        Site{0x130e2ce, {0x48,0x8b,0x7f,0x18,0x49,0x3b,0xff}, succession::split},
        Site{0x1b8ab87, {0x44,0x0f,0xb7,0xd6,0x44,0x89,0x55,0xe8}, succession::enter_script},
        Site{0x1b8b0e7, {0x4c,0x8d,0x9c,0x24,0x80,0,0,0}, succession::leave},
        Site{0x1b8ba65, {0x45,0x33,0xed,0x44,0x89,0x6c,0x24,0x58}, succession::enter_result},
        Site{0x1b8d2a9, {0x48,0x8b,0x8d,0xe0,2,0,0}, succession::leave},
        Site{0x1441d07, {0xc6,0x44,0x24,0x20,0}, marches::decide_conscription, true},
        Site{0x1429c59, {0x44,0x0f,0xb6,0xc7,0x48,0x8b,0xce}, marches::decide_technology, true},
        Site{0x196dcdb, {0xe8,0xd0,0xa2,0xcc,0xff}, marches::remember_advice<0x70>},
        Site{0x1971cc1, {0xe8,0xea,0x62,0xcc,0xff}, marches::remember_advice<0x68>},
        Site{0x198437b, {0xe8,0x30,0x3c,0xcb,0xff}, marches::remember_advice<0x70>},
        Site{0x1990c6b, {0xe8,0x40,0x73,0xca,0xff}, marches::remember_advice<0x70>},
        Site{0x19b5f91, {0xe8,0x1a,0x20,0xc8,0xff}, marches::remember_advice<0x68>},
        Site{0x196d862, {0x4c,0x8b,0x43,0x50,0x33,0xc0}, marches::decide_plot<0x196d881>, true},
        Site{0x19718e2, {0x4c,0x8b,0x43,0x48,0x33,0xc0}, marches::decide_plot<0x1971901>, true},
        Site{0x1983f92, {0x4c,0x8b,0x43,0x50,0x33,0xc0}, marches::decide_plot<0x1983fb1>, true},
        Site{0x1990882, {0x4c,0x8b,0x43,0x50,0x33,0xc0}, marches::decide_plot<0x19908a1>, true},
        Site{0x19b5bb2, {0x4c,0x8b,0x43,0x48,0x33,0xc0}, marches::decide_plot<0x19b5bd1>, true},
        Site{0x173f730, {0x48,0x89,0x5c,0x24,0x08}, council::assistance},
        Site{0x18c5ae8, {0x40,0x32,0xed,0x89,0x44,0x24,0x30}, council::begin_offices},
        Site{0x18c5ccf, {0x85,0xf6,0x40,0x0f,0xb6,0xed}, council::office_change},
        Site{0x18c5eb8, {0xba,0xba,0xaa,0x03,0x00}, council::office_notice},
        Site{0x173f5ee, {0x48,0x8b,0x4d,0x2f,0x48,0x33,0xcc}, council::volunteer},
        Site{0x1728d52, {0x6b,0xc2,0x64,0x2b,0xc8}, council::chance},
        Site{0x16b2161, {0x8b,0x8f,0xb0,4,0,0}, [](Registers& r) { council::record(r.rdi, false); }},
        Site{0x16b06da, {0x8b,0x8b,0xb0,4,0,0}, [](Registers& r) { council::record(r.rbx, true); }},
        Site{0x16b2def, {0x4c,0x8b,0xc0,0x44,0x89,0x7c,0x24,0x38}, [](Registers& r) { council::line(r, 2); }},
        Site{0x16b2ed1, {0x4c,0x8b,0xc0,0x44,0x89,0x7c,0x24,0x38}, [](Registers& r) { council::line(r, 3); }},
        Site{0x194a449, {0x4c,0x8b,0x44,0x24,0x60}, marches::begin, true},
        Site{0x18f3b32, {0x4c,0x89,0x6d,0xb8,0x48,0x8d,0x8d,0x80,0x04,0,0}, marches::answer},
        Site{0x18f3e21, {0xe8,0xfa,0xff,0x7d,0xfe}, marches::challenge},
        Site{0x18f3e42, {0x48,0x8b,0x8d,0xd8,0,0,0}, marches::resolve},
        Site{0x18f4135, {0x48,0x8d,0x8c,0x24,0xb0,0,0,0}, marches::ask, true},
        Site{0x194a465, {0x0f,0x57,0xc0,0xf3,0x0f,0x7f,0x85,0xf0,0,0,0}, marches::allowed},
        Site{0x194a894, {0x48,0x8d,0x8d,0xb0,0x4f,0,0}, marches::after_formation, true},
        Site{0x194a953, {0x48,0x8d,0x8d,0xb0,0x4f,0,0}, marches::approved_proposal, true},
        // 편제 취소는 0x194CC59의 mov bl,1을 건너뛰고 바로 다음 명령으로 들어온다.
        Site{0x194cc5b, {0x48,0x8d,0x8d,0x78,0x01,0,0}, marches::cleanup},
        Site{0x1e52a0a, {0x44, 0x0f, 0xb7, 0xfa, 0x44, 0x03, 0xf8}, decide_execution},
        Site{0x1e54a06, {0x48, 0x8b, 0xd3, 0x48, 0x8b, 0xce}, events::autonomous_execution},
        Site{0x1e55288, {0x48, 0x89, 0x7c, 0x24, 0x50}, events::autonomous_release},
        Site{0x1e5c631, {0x49, 0x8b, 0x45, 0x08, 0x48, 0x85, 0xc0}, events::released},
        Site{0x1e5ce33, {0x48, 0x8b, 0xd7, 0x49, 0x8b, 0xcf}, events::executed},
        Site{0x1b8b0e1, {0xe8, 0x2a, 0x19, 0xc5, 0xff}, events::finished},
        Site{0x1b8bb09, {0x66, 0x89, 0x86, 0, 1, 0, 0}, events::settled},
        Site{0x175f57b, {0x42, 0x88, 0x84, 0x21, 0x86, 0xbd, 0x1e, 0}, events::tavern},
        Site{DISTANCE_RESULT, {0x48, 0x8b, 0x5c, 0x24, 0x30}, adjust},
        Site{TALK_CLOSE, {0x48, 0x8b, 0x4c, 0x24, 0x50}, talk_opening},
        Site{TALK_SWORN, {0x48, 0x8b, 0x4c, 0x24, 0x50}, talk_opening},
        Site{TALK_SHOW, {0x48, 0x8b, 0xd0, 0x41, 0x0f, 0xb7, 0x49, 0x08}, talk_show},
        Site{0x185ffaf, {0xe8, 0x0c, 0xcf, 0xeb, 0xff}, visit_prepare},
        Site{0x1860755, {0xe8, 0x66, 0xc7, 0xeb, 0xff}, visit_prepare},
        Site{0x185ffe3, {0x4c, 0x8b, 0xc0, 0x48, 0x8b, 0xd3}, visit_reply},
        Site{0x1860786, {0x4c, 0x8b, 0xc0, 0x48, 0x8b, 0xd3}, visit_reply},
        Site{0x19bc4d0, {0x49, 0x8b, 0x16, 0x49, 0x8b, 0xcf}, council_prepare},
        Site{0x1ca12ac, {0x33, 0xc9, 0x45, 0x33, 0xc9}, council_reply},
        Site{0x1e5b9f3, {0x33, 0xc9, 0x41, 0xb9, 0x96, 0x00, 0x00, 0x00}, [](Registers& r) {
            reply(r, r.rbx, r.r15, soul::Mood::enlist);
        }},
        Site{0x1e59998, {0x41, 0x0f, 0xb7, 0x56, 0x08}, [](Registers& r) {
            reply(r, r.r14, r.rbx, soul::Mood::release);
        }},
        Site{0x1e5b424, {0x33, 0xc9, 0x41, 0xb9, 0x8c, 0x00, 0x00, 0x00}, [](Registers& r) {
            reply(r, r.r14, r.r13, soul::Mood::invite);
        }},
        Site{0x1e5a080, {0x48, 0x8b, 0xd0, 0x48, 0x8d, 0x7d, 0xc0}, [](Registers& r) {
            reply(r, r.r13, r.r15, soul::Mood::spare);
        }},
        Site{0x1e5a1f0, {0x48, 0x8b, 0xd0, 0x48, 0x8d, 0x7d, 0xc0}, [](Registers& r) {
            reply(r, r.r13, r.r15, soul::Mood::deny);
        }},
    };

    // 게임 코드의 압축이 풀릴 때까지 기다린다.
    for (unsigned i = 0; i < 6000; ++i) {
        if (std::all_of(sites.begin(), sites.end(), [](const Site& site) {
                return std::memcmp(reinterpret_cast<const void*>(game_base + site.rva), site.code.data(),
                    site.code.size()) == 0 &&
                       code_unpacked(game_base + site.rva);
            }))
            break;
        Sleep(20);
    }

    talk_log = GetFileAttributesW((folder + L"talklog").c_str()) != INVALID_FILE_ATTRIBUTES;
    std::array<MidHook, sites.size()> hooks;

    for (std::size_t i = 0; i < sites.size(); ++i) {
        if (!prepare_mid_hook(game_base, sites[i].rva, sites[i].code, sites[i].handler, hooks[i],
                              sites[i].replay, sites[i].branch)) {
            OutputDebugStringW(L"[S8.Pungun.Soul] 게임 코드가 예상과 달라 훅을 걸지 않았습니다.\n");
            return 0;
        }
    }

    for (std::size_t i = 0; i < sites.size(); ++i) {
        if (!write_code(hooks[i].site, hooks[i].patch.data(), hooks[i].patch.size())) {
            while (i > 0) {
                --i;
                write_code(hooks[i].site, sites[i].code.data(), sites[i].code.size());
            }

            OutputDebugStringW(L"[S8.Pungun.Soul] 훅을 쓰지 못해 되돌렸습니다.\n");
            return 0;
        }
    }

    constexpr unsigned char select_code[]{0x40,0x55,0x53,0x56,0x57,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57};
    succession::ready.store(std::memcmp(reinterpret_cast<const void*>(game_base + 0x1775380),
                                        select_code, sizeof(select_code)) == 0);
    if (GetFileAttributesW((folder + L"ambition-test").c_str()) != INVALID_FILE_ATTRIBUTES)
        ambition::check();
    if (self_test())
        talk_self_test();
    compare();

    return 0;
}
} // namespace

BOOL WINAPI DllMain(HMODULE module, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        wchar_t path[MAX_PATH]{};
        GetModuleFileNameW(module, path, MAX_PATH);
        folder = path;
        folder.resize(folder.find_last_of(L'\\') + 1);

        const HANDLE thread = CreateThread(nullptr, 0, install, nullptr, 0, nullptr);
        if (!thread)
            return FALSE;

        CloseHandle(thread);
    }

    return TRUE;
}
