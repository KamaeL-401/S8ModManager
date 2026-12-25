#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <random>
#include "../src/mods/S8.Pungun.Soul/soul_reactions.h"
#include "../src/mods/S8.Pungun.Soul/soul_revenge.h"
#include "../src/mods/S8.Pungun.Soul/soul_caution.h"
#include <vector>
#include "../src/mods/S8.Pungun.Cities/mid_hook.h"
using s8::pungun::cities::Registers;

template<typename T> T read(std::uintptr_t address) {
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(T));
    return value;
}

std::uintptr_t game_base;
constexpr unsigned CITY_WORLD_POINTER_RVA = 0, ROOT_OFFICERS = 0;
namespace soul = s8::pungun::soul;
constexpr unsigned OFFICER_COUNT = 1000;
bool family_link = false;

bool family(std::uintptr_t victim, std::uintptr_t person) {
    return read<std::uint16_t>(victim + 8) == 35 && read<std::uint16_t>(person + 8) != 9;
}

bool bonded(std::uintptr_t, std::uintptr_t) { return family_link; }
soul::Reaction remembered{};
soul::Reaction reaction_for(unsigned, unsigned) { return remembered; }
#include "../src/mods/S8.Pungun.Soul/soul_additional.inl"
#include "../src/mods/S8.Pungun.Soul/soul_jewels.inl"
#include "../src/mods/S8.Pungun.Soul/soul_council.inl"
#include "../src/mods/S8.Pungun.Soul/soul_contest.h"
namespace marches { std::atomic<std::uintptr_t> council_result{}; }
#include "../src/mods/S8.Pungun.Soul/soul_events.inl"
#include "../src/mods/S8.Pungun.Soul/soul_debate.h"

struct TestCouncil {
    bool available = true;
    int type = 0, prepared = 0, played = 0;
    std::uintptr_t winner = 11;

    bool ready() const { return available; }

    int mode(std::uintptr_t hero, std::uintptr_t governor) const {
        assert(hero == 11 && governor == 23);
        return type;
    }

    void prepare(soul::DebateSetup copy) {
        assert(copy.mode == 0);
        ++prepared;
    }

    void play(soul::DebateSetup& setup) {
        assert(setup.hero == 11 && setup.governor == 23 && setup.player == 1);
        assert(setup.mode == type && setup.debate == 1 && setup.options == 0x10101);
        assert(setup.result->winner == 0);
        setup.result->winner = winner;
        ++played;
    }
};

int main() {
    {
        using namespace events;
        std::uintptr_t first[]{0,521}, second[]{0,5021};
        std::uintptr_t context[6]{}, result[5]{}, world[30]{};
        auto root = reinterpret_cast<std::uintptr_t>(world);
        game_base = reinterpret_cast<std::uintptr_t>(&root);
        context[1] = reinterpret_cast<std::uintptr_t>(result);
        context[4] = reinterpret_cast<std::uintptr_t>(first);
        context[5] = reinterpret_cast<std::uintptr_t>(second);

        Registers regs{};
        regs.r13 = reinterpret_cast<std::uintptr_t>(context);
        contest_allowed = [] { return true; };

        for (unsigned side : {4u,5u}) {
            world[0xe0/8] = context[side];
            SoulPlayerV1(side == 4 ? 521 : 5021, 1);

            for (unsigned debate : {0u,1u}) {
                reinterpret_cast<unsigned char*>(context)[0x13] = static_cast<unsigned char>(debate);
                for (unsigned outcome : {0u,1u,2u}) {
                    result[1] = outcome == 2 ? 0 : context[outcome == 0 ? side : 9 - side];
                    contest_finished(regs);
                    Entry item{};
                    assert(SoulEventsV1(&item,1) == 1 && item.officer == player);
                    assert(item.number == (side == 4 ? 5021 : 521));
                    assert(static_cast<unsigned>(item.kind) == static_cast<unsigned>(Kind::duelWon)+debate*3+outcome);
                    SoulEventsV1(nullptr,1);
                }
            }
        }

        marches::council_result = context[1];
        contest_finished(regs);
        marches::council_result = 0;
        result[1] = root;
        contest_finished(regs);
        result[1] = 0;
        contest_allowed = [] { return false; };
        contest_finished(regs);
        contest_allowed = [] { return true; };
        world[0xe0/8] = root;
        contest_finished(regs);
        assert(count == 0);
        contest_allowed = nullptr;
        game_base = 0;
        SoulPlayerV1(0,1);

        soul::Voice voice{};
        voice.kin = soul::Kin::child;
        voice.tone = soul::tone_up;
        auto line = soul::contest_line(voice,true,soul::ContestPart::loser,0,0,false,soul::Recollection::none,false);
        assert(line.starts_with(L"아버님") && line.find(L"가르쳐") != std::wstring::npos);
        voice.kin = soul::Kin::none;

        for (bool debate : {false,true})
            for (unsigned part = 0; part < 4; ++part)
                for (unsigned tone = 0; tone < 3; ++tone)
                    for (unsigned dream = 0; dream < 11; ++dream) {
                        voice.tone = static_cast<std::uint8_t>(tone);
                        auto text = soul::contest_line(voice,debate,static_cast<soul::ContestPart>(part),dream,0,
                            false,soul::Recollection::none,false);
                        assert(text.find(L'\n') != std::wstring::npos && text.size() < 70);
                    }

        for (unsigned speaker = 1; speaker <= 1000; ++speaker) {
            for (auto tone : {soul::tone_down, soul::tone_up, soul::tone_even}) {
                // 호칭이 긴 경우까지 한 줄에 들어가야 한다.
                soul::Voice family{soul::Kin::sibling, tone, true, false, tone == soul::tone_down};
                for (bool debate : {false, true}) {
                    std::array<std::wstring, 4> openings;
                    for (unsigned part = 0; part < openings.size(); ++part) {
                        auto contestPart = static_cast<soul::ContestPart>(part);
                        auto familyLine = soul::contest_line(family, debate, contestPart, 0, 0, false,
                                                             soul::Recollection::none, false, speaker);
                        auto split = familyLine.find(L'\n');
                        assert(familyLine.starts_with(soul::address(family)) && split <= 27 &&
                            familyLine.size() - split - 1 <= 27);
                        openings[part] = familyLine.substr(0, split);

                        const auto* expected =
                            soul::contest_words[soul::style_of(speaker)][(debate ? 4 : 0) + part][tone];
                        assert(openings[part] == std::wstring(soul::address(family)) + expected);

                        for (auto good : {-20, 0, 20}) {
                            auto normal =
                                soul::contest_line({soul::Kin::none, tone}, debate, contestPart, speaker % 11, good,
                                                             false, soul::Recollection::none, false, speaker);
                            const auto next = normal.find(L'\n');
                            assert(next <= 27 && normal.size() - next - 1 <= 27 && normal.size() > next + 1);
                        }

                        assert(std::find(openings.begin(), openings.begin() + part, openings[part])
                            == openings.begin() + part);
                        auto hostile = soul::contest_line(family, debate, contestPart, 0, 0, true,
                                                          soul::Recollection::betrayal, true, speaker);
                        assert(hostile.find(L"원한") != std::wstring::npos);
                    }
                }
            }
        }

        for (auto speaker : {147, 440, 521, 565, 656, 987})
            for (auto tone : {soul::tone_down, soul::tone_up, soul::tone_even}) {
                voice.tone = tone;
                auto named = soul::contest_line(voice,true,soul::ContestPart::winner,0,0,false,soul::Recollection::none,
                    false,speaker);
                auto hostile =
                    soul::contest_line(voice,true,soul::ContestPart::winner,0,0,true,soul::Recollection::none,
                        false,speaker);
                assert(named != hostile && hostile.find(L"원한") != std::wstring::npos);
                assert(named.find(L'\n') <= 27 && named.substr(named.find(L'\n')+1).size() <= 27);
            }

        std::puts("단기접전·설전 장수 1000명 화법·승패·무승부·선악·가족 호칭 검사 통과");
    }

    {
        std::vector<std::uintptr_t> roster(5201);
        auto root = reinterpret_cast<std::uintptr_t>(roster.data());
        game_base = reinterpret_cast<std::uintptr_t>(&root);
        std::uintptr_t active[]{0, 7}, dead[]{0, 13};
        std::uintptr_t persons[6][3]{};
        unsigned k = 0;

        for (unsigned id : { 35u, 521u, 147u, 9u, 11u, 5021u }) {
            auto& person = persons[k++];
            person[0] = game_base + 0x2688548;
            person[1] = id;
            person[2] = reinterpret_cast<std::uintptr_t>(id == 11 ? dead : active);
            roster[id] = reinterpret_cast<std::uintptr_t>(person);
        }

        std::uint16_t relatives[4]{};
        assert(SoulExecutionKinV1(35, 521, relatives, 4) == 2);
        assert(relatives[0] == 147 && relatives[1] == 5021);
        assert(SoulExecutionKinV1(35, 521, relatives, 1) == 1);
        game_base = 0;
        using R = soul::Recollection;
        assert(soul::memory_line({521,147,R::grudge,-10},147,soul::Mood::decline,soul::Kin::none,soul::tone_up));
        assert(!soul::memory_line({521,147,R::grudge,-10},521,soul::Mood::decline,soul::Kin::none,soul::tone_up));
        assert(soul::memory_line({521,9,R::release,4},9,soul::Mood::accept,soul::Kin::none,soul::tone_even));
        std::puts("처형 친족 선별과 처분 대사 검사 통과");
    }

    for (int chance = 0; chance <= 100; ++chance) {
        for (int good = -100; good <= 100; ++good) {
            const int kill = soul::execution_chance(chance, good);
            const int recruit = soul::recruitment_chance(chance, 3, good);
            assert(0 <= kill && kill <= 100 && 0 <= recruit && recruit <= 100);
            if (chance == 0 || chance == 100 || good == 0)
                assert(kill == chance && recruit == chance);

            if (good < 100) {
                assert(kill >= soul::execution_chance(chance, good + 1));
                assert(recruit <= soul::recruitment_chance(chance, 3, good + 1));
            }
        }
    }

    assert(soul::execution_chance(50, 100) == 30 && soul::execution_chance(50, -100) == 70);
    assert(soul::recruitment_chance(50, 8, 100) == 75 && soul::recruitment_chance(50, 10, -100) == 45);
    std::puts("선악에 따른 처형과 등용 확률 검사 통과");

    for (unsigned packed=0; packed<256; ++packed) {
        const soul::Disposition officer{packed};
        for (unsigned dream=0; dream<11; ++dream) {
            for (int chance=0; chance<=100; ++chance) {
                const int hired=soul::recruitment_chance(chance,dream,0,officer);
                const int moved=soul::recruitment_chance(chance,dream,0,officer,true,65);
                const int killed=soul::execution_chance(chance,0,officer,dream);
                assert(hired>=0 && hired<=100 && moved>=0 && moved<=100 && killed>=0 && killed<=100);
                if (!chance || chance==100) assert(hired==chance && moved==chance && killed==chance);
                if (packed==0x88)
                    assert(hired==soul::invitation_chance(chance,dream) && moved==hired && killed==chance);

                const int leave=soul::resignation_chance(chance,dream,officer);
                assert(leave>=0 && leave<=15 && (chance<70 || !leave));
            }
        }
    }

    assert(soul::recruitment_chance(50,5,0,{0xf0})==55);
    assert(soul::recruitment_chance(50,5,0,{0xf0},true,65)==59);
    assert(soul::recruitment_chance(50,5,0,{0xf0},true,95)==50);
    assert(soul::recruitment_chance(50,5,0,{0x0f},true,65)==41);
    assert(soul::execution_chance(50,0,{0xf0},4)==58 && soul::execution_chance(50,0,{0x0f},4)==42);
    assert(soul::execution_chance(50,0,{0xff},9)==45);
    assert(soul::resignation_chance(69,5,{0xf0})==8 && soul::resignation_chance(69,5,{0x0f})==0);
    assert(soul::resignation_chance(0,10,{0x00})==15 && soul::resignation_chance(70,10,{0x00})==0);

    std::puts("야망과 의리 256조합·꿈 11종의 등용·이적·사직·포로 처형 검사 통과");
    {
        std::vector<std::uint64_t> root(0x7300 / 8);
        auto world = reinterpret_cast<std::uintptr_t>(root.data());
        game_base = reinterpret_cast<std::uintptr_t>(&world);
        std::uint64_t actor[]{0, 5200};
        root[0xe0 / 8] = reinterpret_cast<std::uintptr_t>(actor);

        std::uint8_t earned[34]{};
        earned[67 / 8] = 8;
        earned[255 / 8] = 128;
        auto* opened = reinterpret_cast<std::uint8_t*>(world + 0x71e0);
        opened[8] = 4;
        assert(!jewels::SoulOpenJewelsV1(521, earned, 34) && opened[8] == 4);
        assert(jewels::SoulOpenJewelsV1(5200, earned, 34));
        assert(jewels::SoulOpenJewelsV1(5200, earned, 34));
        assert(opened[8] == 12 && opened[31] == 128);

        jewels::SoulJewelBonusV1(5200, 0x0504030201ull);
        Registers r{};
        r.rbx = root[0xe0 / 8];

        for (unsigned i = 1; i <= 5; ++i) {
            r.rdi = i;
            jewels::bonus(r);
            assert(r.rax == i);
        }

        actor[1] = 521;
        jewels::bonus(r);
        assert(r.rax == 0);
        actor[1] = 5200;

        jewels::SoulJewelBonusV1(0, 0);
        jewels::bonus(r);
        assert(r.rax == 0);
        game_base = 0;
        std::puts("보주 가산 분리와 주인공 개방 기록 합산 검사 통과");
    }

    {
        std::vector<std::uintptr_t> table(5201);
        auto root = reinterpret_cast<std::uintptr_t>(table.data());
        game_base = reinterpret_cast<std::uintptr_t>(&root);
        std::array<std::array<unsigned char, 256>, 7> people{};
        unsigned i = 0;

        for (unsigned id : {1000, 1001, 1002, 1003, 2008, 4059, 5200}) {
            auto* row = people[i++].data();
            table[id] = reinterpret_cast<std::uintptr_t>(row);
            const auto vtable = game_base + 0x2688548;
            std::memcpy(row, &vtable, sizeof(vtable));
            std::memcpy(row + 8, &id, 2);
            if (id != 1002) row[0x28] = 1;
            if (id != 1003) row[id == 4059 ? 0xaa : 0x39] = 85;
            row[0x64] = 3;
            row[0x82] = 1;
            row[0xa4] = 2;
        }

        table[0xe0 / 8] = table[2008];
        table[5000] = table[1001];
        std::vector<AdditionalOfficer> rows(4200);
        AdditionalOfficer heir{};
        assert(!SoulAdditionalHeroV1(4059, &heir));
        assert(SoulAdditionalHeroV1(2008, &heir) && heir.id == 2008 && heir.stats[0] == 85);
        assert(SoulAdditionalV1(rows.data(), 4200) == 3);
        assert(rows[0].id == 1001 && rows[1].id == 4059 && rows[2].id == 5200);
        assert(rows[1].stats[0] == 85 && rows[0].personality == 3 && rows[0].greed == 1 && rows[0].values == 2);
        game_base = 0;
        std::puts("추가 장수 명부와 주인공·빈칸 제외 검사 통과");
    }

    for (unsigned dream = 0; dream < 11; ++dream) {
        for (int odds = 0; odds <= 100; ++odds) {
            const int bonus = dream == 8 ? 15 : dream == 10 ? 5 : 0;
            const int expected = !odds ? 0 : odds + bonus > 100 ? 100 : odds + bonus;
            assert(soul::invitation_chance(odds, dream) == expected);
        }

        for (unsigned troops = 0; troops <= 10000; ++troops) {
            const unsigned limit = dream == 8 ? 3000 : dream == 10 ? 2000 : 0;
            assert(soul::withdraw_early(dream, troops, 10000) == (troops > 0 && troops < limit));
        }
    }

    std::puts("등용 확률과 이른 퇴각 경계 검사 통과");
    {
        const soul::FamilyQuestion pair{521, 124};
        int checks = 0;

        for (bool kin : {false, true})
            for (unsigned kind = 0; kind < 4; ++kind)
                for (unsigned flags = 0; flags < 256; ++flags) {
                    int family_calls = 0, nature_calls = 0;
                    const bool eligible = soul::revenge_relation(&pair,
                        [&](const soul::FamilyQuestion* original) {
                            ++family_calls;
                            assert(original == &pair);
                            return kin;
                        },
                        [&](std::uintptr_t victim, std::uintptr_t candidate) {
                            ++nature_calls;
                            assert(victim == 521 && candidate == 124);
                            return soul::active_synergy(static_cast<std::uint8_t>(kind),
                                static_cast<std::uint8_t>(flags));
                        });
                    assert(eligible == (kin || (kind == 2 && flags % 2 == 0)));
                    assert(family_calls == 1 && nature_calls == (kin ? 0 : 1));
                    ++checks;
                }

        std::printf("복수 관계 검사 %d건 통과\n", checks);
    }

    {
        using namespace succession;
        std::array<std::uintptr_t, 32> force{}, branch{}, old{}, next{}, stage{}, frame{};
        auto ptr = [](auto& data) { return reinterpret_cast<std::uintptr_t>(data.data()); };
        old[1] = 35;
        next[1] = 34;
        force[1] = 3;
        force[24] = ptr(old);
        branch[24] = ptr(next);
        stage[1] = 625ull | (1ull << 32);
        frame[0] = ptr(stage);

        Registers r{};
        r.rbp = ptr(frame)+16;
        r.rsi = ptr(force);
        r.rdi = ptr(next);
        r.r15 = 13;
        change(r);
        r.r15 = 1;
        enter_script(r);
        change(r);
        leave(r);
        r.rsi = ptr(stage);
        enter_result(r);
        r.rsi = ptr(force);
        change(r);
        leave(r);
        change(r);
        r.r15 = ptr(force);
        next[3] = ptr(force);
        split(r);
        next[3] = ptr(branch);
        split(r);

        Notice rows[8]{};
        assert(SoulSuccessionV1(rows,8)==5 && rows[0].cause==Cause::abdication);
        assert(rows[1].story==625 && rows[1].cause==Cause::chronicle && rows[2].story==625);
        assert(rows[3].cause==Cause::automatic && rows[3].story==0);
        assert(rows[4].cause==Cause::split && rows[4].force==3 && rows[4].successor==34 && rows[4].former==35);
        assert(force[24]==ptr(old) && branch[24]==ptr(next));
        assert(SoulSuccessionV1(nullptr,2)==2 && SoulSuccessionV1(rows,8)==3);
        SoulPlayerV1(0,1);
        assert(SoulSuccessionV1(rows,8)==0);
    }

    {
        std::array<unsigned char, 0x7400> root{};
        std::array<std::uintptr_t, 160> state{}, actor{}, helper{}, other{}, city{}, force{};
        auto address = [](auto& data) { return reinterpret_cast<std::uintptr_t>(data.data()); };
        auto ptr = address(root);
        game_base = reinterpret_cast<std::uintptr_t>(&ptr);
        root[0x72d0] = 211;
        root[0x72d2] = 4;

        auto player = address(actor);
        std::memcpy(root.data()+0xe0, &player, 8);
        actor[1]=565;
        helper[1]=107;
        other[1]=323;
        city[1]=37;
        force[1]=2;
        actor[3]=helper[3]=other[3]=address(force);
        actor[4]=address(city);
        state[0x498/8]=address(helper);
        state[0x4a0/8]=address(other);

        council::Entry row{};
        for (int pick=0; pick<=3; ++pick) {
            state[0x4b0/8]=pick;
            for (bool petition : {false,true}) {
                council::record(address(state), petition);
                assert(SoulCouncilV1(&row,0)==(pick<3));
                if (pick==3) continue;

                assert(row.hero==565 && row.first==107 && row.second==(petition ? 0 : 323));
                assert(row.choice==pick && row.kind==(petition ? 2 : 1) && row.city==37 && row.force==2);
                SoulCouncilV1(nullptr,1);
            }
        }

        Registers r{};
        r.r13=address(force);
        council::begin_offices(r);
        r.rdi=address(other);
        r.rsi=static_cast<unsigned>(-2);

        council::office_change(r);
        assert(!SoulCouncilV1(&row,0));
        council::begin_offices(r);
        r.rsi=1;

        council::office_change(r);
        r.rsi=0;
        council::office_change(r);
        r.rdi=address(helper);
        r.rsi=static_cast<unsigned>(-1);

        council::office_change(r);
        r.rdi=player;
        council::office_change(r);
        assert(!SoulCouncilV1(&row,0));

        council::office_notice(r);
        for (auto id : {107,565}) {
            assert(SoulCouncilV1(&row,0) && row.reserved==1 && row.hero==565 && row.first==id &&
                   row.force==2 && row.date==211*12+4);
            SoulCouncilV1(nullptr,1);
        }

        council::office_notice(r);
        assert(!SoulCouncilV1(&row,0));
        r.rcx=address(state);
        state[1]=player;
        state[6]=address(helper);

        std::array<std::uint16_t, OFFICER_COUNT+1> rates{};
        rates[107]=(2<<8)|100;
        SoulCooperationV1(rates.data());
        r.rdi=address(state);

        std::uintptr_t caller{};
        r.rbp=reinterpret_cast<std::uintptr_t>(&caller)-0x5f;

        for (auto site : {0x17a95df,0x18263a4}) {
            caller=game_base+site;
            r.rax=1;
            council::volunteer(r);
            assert(!r.rax);
            r.rax=1;
            family_link=true;

            council::volunteer(r);
            assert(r.rax);
            family_link=false;
            remembered.reason=soul::Recollection::rescue;

            council::volunteer(r);
            assert(r.rax);
            remembered={};
            state[5]=1;

            council::volunteer(r);
            assert(r.rax);
            state[5]=0;
            force[1]=3;

            council::volunteer(r);
            assert(r.rax);
            force[1]=2;
        }

        caller=game_base+0x17678ec;
        council::volunteer(r);
        assert(r.rax);
        rates.fill(0);
        SoulCooperationV1(rates.data());
        caller=game_base+0x18263a4;

        council::volunteer(r);
        assert(r.rax);

        for (auto key : {340076,4360394,4360396,4360398}) {
            r.rdx=key;
            council::assistance(r);
            if (key==4360396) assert(!SoulCouncilV1(&row,0));
            else {
                assert(SoulCouncilV1(&row,0) && row.first==107 && row.kind==(key==4360394 ? 4 : 3));
                SoulCouncilV1(nullptr,1);
            }
        }

        state[1]=address(other);
        council::assistance(r);
        assert(!SoulCouncilV1(&row,0));

        for (int rate=5; rate<=30; rate+=5) for (int event=1;event<=3;++event) {
            SoulCouncilRateV1(rate);
            state[1]=event;
            r.rdi=address(state);
            int hits=0;

            for (int roll=0;roll<100;++roll) {
                council::clear();
                r.rcx=1700+roll;
                r.rdx=17;
                council::chance(r);
                hits+=r.rcx-100*r.rdx<=9;
                if (event!=3)
                    assert(SoulCouncilDrawV1(211*12+4,99-roll)==(roll<rate));
            }

            assert(hits==(event==3 ? 10 : rate));
        }

        council::clear();
        state[0x4b0/8]=1;
        council::record(address(state),true);
        assert(!SoulCouncilDrawV1(211*12+4,0));
        assert(SoulCouncilDrawV1(211*12+7,0));

        council::clear();
        game_base=0;
    }

    using G = soul::GovernorDecision;
    for (bool original : {false, true}) {
        int calls = 0, forced = 0;
        auto draw100 = [&] { return calls++; };

        for (int roll = 0; roll < 100; ++roll) {
            const auto action = soul::governor_decision(soul::Debate::won, original, draw100);
            assert(action == (roll < 10 ? G::overrule : G::withdraw));
            forced += action == G::overrule;
        }

        assert(soul::governor_decision(soul::Debate::lost, original, draw100) == G::proceed);
        assert(soul::governor_decision(soul::Debate::draw, original, draw100) == G::proceed);
        assert(soul::governor_decision(soul::Debate::unavailable, original, draw100) ==
               (original ? G::withdraw : G::proceed));
        assert(forced == 10 && calls == 100);
    }

    TestCouncil council;
    using soul::Debate;
    using soul::Advice;
    int plays = 0;

    auto play = [&] {
        ++plays;
        return Debate::lost;
    };

    auto accept = soul::hear_advice(Advice::yes, true, play);
    assert(accept.debate == Debate::accepted && accept.choice == soul::Override::none);
    auto force = soul::hear_advice(Advice::result, true, play);
    assert(force.choice == soul::Override::force && force.debate == Debate::none);

    auto denied = soul::hear_advice(Advice::result, false, play);
    assert(denied.choice == soul::Override::none && soul::withdrawn(denied.debate));
    assert(soul::hear_advice(static_cast<Advice>(-1), true, play).choice == soul::Override::none);
    assert(plays == 0);

    auto debate = soul::hear_advice(Advice::no, false, play);
    assert(plays == 1 && debate.debate == Debate::lost && debate.choice == soul::Override::none);
    assert(soul::withdrawn(debate.debate, debate.choice));
    auto draw = soul::hear_advice(Advice::no, false, [] { return Debate::draw; });
    assert(soul::withdrawn(draw.debate, draw.choice));

    auto won = soul::hear_advice(Advice::no, false, [] { return Debate::won; });
    assert(!soul::withdrawn(won.debate, won.choice) && won.choice == soul::Override::none);
    assert(soul::force_cost(2,4,Debate::accepted) == 1);
    assert(soul::force_cost(3,4,Debate::draw) == 2);
    assert(soul::force_cost(1,4,Debate::lost) == 2);
    assert(soul::force_cost(3,4,Debate::lost) == 3);

    for (auto result : {Debate::none, Debate::lost, Debate::draw}) {
        assert(!soul::withdrawn(result,soul::Override::force));
    }

    assert(soul::withdrawn(Debate::accepted));
    assert(soul::withdrawn(Debate::blocked));
    assert(!soul::withdrawn(Debate::won));
    assert(soul::withdrawn(Debate::lost));
    assert(soul::withdrawn(Debate::draw));
    assert(!soul::withdrawn(Debate::unavailable) && !soul::withdrawn(Debate::none));
    assert(soul::settle(council,11,23) == Debate::won && !soul::proceed(Debate::won));
    council.winner = 23;
    assert(soul::settle(council,11,23) == Debate::lost && soul::proceed(Debate::lost));
    council.type = 1;
    council.winner = 0;
    assert(soul::settle(council,11,23) == Debate::draw && soul::proceed(Debate::draw));
    assert(soul::settle(council,11,11) == Debate::unavailable);
    council.available = false;
    assert(soul::settle(council,11,23) == Debate::unavailable);
    assert(council.played == 3 && council.prepared == 2);
    using namespace events;

    std::array<unsigned char, 0x110> stage{}, frame{};
    Registers r{};
    r.rbp = reinterpret_cast<std::uintptr_t>(frame.data() + 0x80);
    const auto ptr = reinterpret_cast<std::uintptr_t>(stage.data());
    std::memcpy(frame.data() + 0x70, &ptr, sizeof(ptr));
    stage[8] = 40;
    stage[12] = 2;
    r.rsi = 40;

    static int wakeups = 0;
    request_screen = [] { ++wakeups; };
    finished(r);
    assert(count == 0 && wakeups == 0);
    SoulPlayerV1(521, 1);

    succession::scripts = {501, 0};
    finished(r);
    succession::scripts.clear();
    std::uint8_t skip_general = 1;
    game_base = reinterpret_cast<std::uintptr_t>(&skip_general) - 0x2e9a58a;
    finished(r);
    game_base = 0;

    Entry nested[2]{};
    assert(SoulEventsV1(nested, 2) == 2 && nested[0].kind == Kind::eventQuiet &&
           nested[1].kind == Kind::eventQuiet && wakeups == 0);
    SoulEventsV1(nullptr, 2);
    finished(r);
    assert(wakeups == 1);
    request_screen = nullptr;
    stage[12] = 0;
    finished(r);
    stage[12] = 1;
    stage[8] = 0xf5;
    stage[9] = 1;
    finished(r); // 불일치
    r.rsi = 501;
    finished(r);
    r.rsi = ptr;
    settled(r); // 미완료
    stage[0xfd] = 1;
    frame[0x10] = 1;
    settled(r); // 시나리오 처리
    frame[0x10] = 0;
    settled(r);

    std::uint8_t skip_story = 1;
    game_base = reinterpret_cast<std::uintptr_t>(&skip_story) - 0x2e9a58a;
    settled(r);
    game_base = 0;

    Entry quiet[4]{};
    assert(SoulEventsV1(quiet, 4) == 4 && quiet[3].kind == Kind::chronicleQuiet && quiet[3].number == 501);
    SoulPlayerV1(124, 0);
    r.rcx = 74;
    r.rdx = 7;
    tavern(r);
    tavern(r);
    r.rcx = 75;
    tavern(r);

    Entry batch[6]{};
    assert(SoulEventsV1(batch, 6) == 6 && count == 6);
    assert(batch[0].officer == 521 && batch[0].kind == Kind::event && batch[0].number == 40);
    assert(batch[1].kind == Kind::chronicleRun && batch[1].number == 501);
    assert(batch[2].kind == Kind::chronicleDone && batch[2].number == 501);
    assert(SoulEventsV1(nullptr, 4) == 4);
    assert(SoulEventsV1(batch, 6) == 2);
    assert(batch[0].officer == 124 && batch[0].number == 600 && batch[1].number == 600);
    assert(SoulEventsV1(batch, 6) == 2);
    SoulPlayerV1(0, 1);
    assert(SoulEventsV1(batch, 6) == 0);

    {
        std::uintptr_t hero[]{0, 521}, first[]{0, 5021}, second[]{0, 147};
        std::uintptr_t next[]{reinterpret_cast<std::uintptr_t>(second), 0};
        std::uintptr_t node[]{reinterpret_cast<std::uintptr_t>(first), reinterpret_cast<std::uintptr_t>(next)};
        std::uintptr_t heads[]{reinterpret_cast<std::uintptr_t>(node)};
        std::uintptr_t globals[7]{reinterpret_cast<std::uintptr_t>(heads)};
        globals[6] = 1;
        game_base = reinterpret_cast<std::uintptr_t>(globals) - 0x34c8630;

        unsigned index = 1;
        std::uintptr_t list[]{0, reinterpret_cast<std::uintptr_t>(&index)};
        std::uintptr_t actor = reinterpret_cast<std::uintptr_t>(hero);
        r.rbp = reinterpret_cast<std::uintptr_t>(&actor) + 0x28;
        r.r13 = reinterpret_cast<std::uintptr_t>(list);
        r.rdi = reinterpret_cast<std::uintptr_t>(second);
        SoulPlayerV1(124, 1);
        executed(r);
        assert(count == 0);
        SoulPlayerV1(521, 1);
        released(r);
        assert(count == 0);
        index = 0;
        released(r);
        executed(r);
        assert(SoulEventsV1(batch, 6) == 3);
        assert(batch[0].kind == Kind::release && batch[0].number == 5021);
        assert(batch[1].kind == Kind::release && batch[1].number == 147);
        assert(batch[2].kind == Kind::execution && batch[2].number == 147 && batch[2].officer == 521);

        std::uintptr_t ruler[]{0, 987};
        std::uintptr_t local[18]{};
        local[0] = reinterpret_cast<std::uintptr_t>(ruler);
        local[17] = list[1];
        r.rbp = reinterpret_cast<std::uintptr_t>(&local[16]);
        r.rsi = local[0];
        r.rbx = reinterpret_cast<std::uintptr_t>(second);
        SoulPlayerV1(521, 1);
        autonomous_execution(r);
        autonomous_release(r);
        assert(SoulEventsV1(batch, 6) == 3);
        assert(batch[0].officer == 987 && batch[0].kind == Kind::execution && batch[0].number == 147);
        assert(batch[1].officer == 987 && batch[1].kind == Kind::release && batch[1].number == 5021);
        assert(batch[2].officer == 987 && batch[2].kind == Kind::release && batch[2].number == 147);
        SoulEventsV1(nullptr, 3);
        ruler[1] = 147;
        autonomous_execution(r);
        local[0] = 0;
        autonomous_release(r);
        ruler[1] = 5201;
        autonomous_execution(r);
        assert(count == 0);
        SoulPlayerV1(0, 1);
        ruler[1] = 987;
        autonomous_execution(r);
        assert(count == 0);
    }

    std::puts("Soul event capture and acknowledgement passed");
}
