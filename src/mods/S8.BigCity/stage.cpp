// 대도시 지역 풍경: 여덟 도시와 북평을 저마다의 전용 무대로 열고, 하늘과 빛은 그 도시가 있는 지역 것을 쓴다.
// 무대 자료는 tools/pack_bigcity_stage.py 가 만들어 게임의 무대 목록에 더한다. 대상 도시를 익주 무대 번호로 열어 카메라·빛·
// 건물 자리를 익주 것으로 쓰고, 싣는 자료의 이름만 도시 것으로 바꾼다. 북평은 본래의 북방 무대 번호 그대로다. 새 번호를 주면 번호마다 따로 있는 표를 모두 고쳐야 한다.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "../S8.Pungun.Cities/city_expansion.h"
#include "../S8.Pungun.Cities/city_night_lighting.h"
#include "../S8.Pungun.Cities/mid_hook.h"
#include "stage_data.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace {
using namespace s8::pungun::cities;

constexpr std::uint16_t NORTH_STAGE = 101, SHU_STAGE = 104, LAST_CITY_STAGE = 105;
constexpr std::uint32_t NORTH_NAME = 0x36C5D692, SHU_NAME = 0xA0B6F0F3;

// 게임의 무대 표(세계 +0x584260)에 있는 기록의 모양. 싣는 쪽은 +0xC 의 이름만 읽는다.
struct StageRecord {
    std::array<std::uint32_t, 3> unused{};
    std::uint32_t name = 0;
};

// 이름과 꾸러미 열쇠는 tools/pack_bigcity_stage.py 가 정한 값이다.
enum Region : std::uint8_t { north, central, south, shu };
struct City {
    std::uint16_t number;
    StageRecord record;
    Region region;
    std::uint16_t stage = SHU_STAGE;
};
constexpr std::array cities{
    City{2, {{}, 0x98E27718}, north, NORTH_STAGE},  // 북평
    City{5, {{}, 0x0686E2BB}, north},       // 업
    City{11, {{}, 0xBB05C655}, central},    // 하비
    City{15, {{}, 0xBC68024C}, central},    // 허창
    City{18, {{}, 0xC2D97EF1}, central},    // 낙양
    City{20, {{}, 0xE72FA500}, north},      // 장안
    City{27, {{}, 0x794B30A3}, shu},        // 성도
    City{34, {{}, 0xF9595058}, south},      // 양양
    City{44, {{}, 0xB618C69F}, south},      // 건업
};
// 대상이 아닌 익주 무대의 도시들이 쓰는 무대. 계단 그림만 다르다.
constexpr StageRecord SHU_RECORD{{}, 0xF1178AC4};
constexpr StageRecord NORTH_RECORD{{}, NORTH_NAME};
constexpr std::uint32_t LAST_PACKAGE = 0x0BBABB35;  // 북평의 꾸러미. 자료가 게임에 들어 있는지 볼 때 쓴다

// 하늘·빛 자료의 이름. 지역과 계절(봄 여름 가을 겨울) 순서이며 마지막 줄은 게임이 고른 익주 것이다.
constexpr std::array<std::array<std::uint32_t, 4>, 4> skies{{
    {0xB4B80D67, 0xFBAEBCB8, 0x209E8541, 0x80191ADF},
    {0x02051E9B, 0x8FF32BB9, 0xB4E2F442, 0xE7FA47BE},
    {0x96498D9C, 0x24379ABA, 0x49276343, 0x4FDB749D},
    {0xEC5B9404, 0x54086B26, 0x1328ED7D, 0xB7BCA17C},
}};

std::filesystem::path log_path;

void write_log(const std::string& line) {
    std::ofstream(log_path, std::ios::binary | std::ios::trunc) << line << "\r\n";
}

// 주인공이 있는 도시의 무대. 대상 도시가 아니면 비어 있다.
std::atomic<const City*> current;

// 전용 무대가 있는 두 번호(북방 101, 익주 104)에서 실어야 할 무대.
const StageRecord& wanted_record(std::uint16_t stage) {
    const City* city = current;
    if (city && city->stage == stage)
        return city->record;
    return stage == NORTH_STAGE ? NORTH_RECORD : SHU_RECORD;
}

// 외출은 떠날 때와 닿을 때의 무대 번호가 같으면 무대를 다시 열지 않는다. 그 번호는 서로 견주는 데만 쓰이므로,
// 외출 코드가 물을 때만 대상 도시마다 따로 정한 번호(이 값 + 도시 번호)를 준다. 아래는 외출 코드가 16ADDC0 을 부르고 돌아오는 자리다.
constexpr std::uint16_t TRAVEL_MARK = 1000;
constexpr std::array<std::uintptr_t, 9> travel_returns{
    0x182737f, 0x182752f, 0x1827898, 0x182e1ff, 0x182e41f, 0x182e5e8, 0x182f76f, 0x182f91f,
    0x182fc78,
};

bool is_travel(std::uintptr_t caller) {
    return std::ranges::find(travel_returns, caller) != travel_returns.end();
}

void install_scenery() {
    static std::once_flag scenery;
    std::call_once(scenery, [] {
        if (!GetModuleHandleW(L"S8.Pungun.Cities.dll"))
            install_city_materials([](const std::string& line) {
                std::ofstream(log_path.parent_path() / L"scenery.log", std::ios::app) << line << '\n';
            }, nullptr);
    });
}

// 16ADDC0 의 끝. rbx = 주인공이 있는 도시, rax = 그 지역의 무대 번호, 스택 여섯째 칸 = 돌아갈 자리.
void choose_stage(Registers& regs) {
    const auto number = *reinterpret_cast<const std::uint16_t*>(regs.rbx + 8);
    const auto city = std::ranges::find(cities, number, &City::number);
    current = city == cities.end() ? nullptr : &*city;
    if (city == cities.end())
        return;

    install_scenery();

    const auto game = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto stack = reinterpret_cast<const std::uintptr_t*>(&regs + 1);
    regs.rax = is_travel(stack[5] - game) ? TRAVEL_MARK + number : city->stage;
}

// 게임은 실은 무대를 여러 개 띄워 둔다. +0x10 은 자물쇠, +0x50~+0x58 은 실은 무대의 목록이다.
constexpr std::uintptr_t STAGE_MANAGER = 0x35100B8;
constexpr std::uintptr_t UNLOAD_STAGE = 0x1806990;
struct LoadedStage {
    std::uint16_t number;
    std::uint32_t name;
    std::uint32_t season;
};
static_assert(sizeof(LoadedStage) == 12);

// 같은 무대를 본뜬 도시 장면은 물체 번호가 같다. 둘이 함께 실리면 게임이 번호가 겹친다며 멈춘다.
// 내리기와 싣기는 같은 줄에서 차례로 처리되므로, 싣기 전에 나머지를 내리라고 해 두면 된다.
void unload_others(std::uint16_t number, std::uint32_t wanted) {
    const auto game = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto manager = *reinterpret_cast<const std::uintptr_t*>(game + STAGE_MANAGER);
    if (!manager)
        return;

    const auto lock = reinterpret_cast<CRITICAL_SECTION*>(manager + 0x10);
    const auto unload = reinterpret_cast<void (*)(std::uintptr_t, std::uint32_t, std::uint16_t)>(game + UNLOAD_STAGE);
    EnterCriticalSection(lock);
    const std::vector<LoadedStage> loaded(*reinterpret_cast<const LoadedStage* const*>(manager + 0x50),
                                          *reinterpret_cast<const LoadedStage* const*>(manager + 0x58));
    for (const auto& stage : loaded) {
        const bool ours = stage.name == SHU_NAME || stage.name == SHU_RECORD.name ||
            (stage.name == NORTH_NAME && number == NORTH_STAGE) ||
            std::ranges::any_of(cities, [&](const City& city) { return city.record.name == stage.name; });
        if (ours && stage.name != wanted)
            unload(manager, stage.name, 0);
    }
    LeaveCriticalSection(lock);
}

// 1808630 이 무대를 싣기 직전. rdi = 무대 번호, rdx = 무대 표의 기록.
void find_record(Registers& regs) {
    const auto number = static_cast<std::uint16_t>(regs.rdi);
    if (number < NORTH_STAGE || number > LAST_CITY_STAGE)
        return;

    // 다른 지역의 무대는 대상 도시와 같은 하늘 자료를 쓰므로 그때도 우리 무대를 먼저 내린다.
    if (number != SHU_STAGE && number != NORTH_STAGE) {
        unload_others(number, 0);
        return;
    }
    const StageRecord& wanted = wanted_record(number);
    unload_others(number, wanted.name);
    if (wanted.name != NORTH_NAME)  // 원래 북방 무대는 게임의 기록 그대로 싣는다
        regs.rdx = reinterpret_cast<std::uintptr_t>(&wanted);
}

// 16AD7C0 의 끝. rdi = 무대 번호, rax = 그 무대와 계절의 하늘 자료 이름. 도시가 있는 지역의 같은 계절 것으로 바꾼다.
// 그래픽 설정이 낮을 때의 이름은 표에 없어 익주 것이 그대로 쓰인다. 원래 모드도 그렇다.
void choose_sky(Registers& regs) {
    const City* city = current;
    if (!city || static_cast<std::uint16_t>(regs.rdi) != SHU_STAGE)
        return;

    const auto season = std::ranges::find(skies[shu], static_cast<std::uint32_t>(regs.rax));
    if (season != skies[shu].end())
        regs.rax = skies[city->region][season - skies[shu].begin()];
}

// 1BDAFF0 은 이미 실은 무대의 번호와 계절이 같으면 다시 싣지 않는다. 대상 도시는 익주나 북방의 다른 도시와 번호가 같으므로 이름도 견준다.
// rbx = 실은 무대(+0x30 번호, +0x34 이름, +0x38 계절), rsi = 바라는 번호, rax = 바라는 계절.
void compare_stage(Registers& regs) {
    const auto loaded_name = *reinterpret_cast<const std::uint32_t*>(regs.rbx + 0x34);
    const auto stage = static_cast<std::uint16_t>(regs.rsi);
    if ((stage == NORTH_STAGE || stage == SHU_STAGE) && loaded_name != wanted_record(stage).name)
        regs.rax = *reinterpret_cast<const std::uint32_t*>(regs.rbx + 0x38) + 1u;  // 계절이 다른 것으로 보이게 한다
}

struct Site {
    std::uintptr_t rva;
    std::vector<std::uint8_t> code;
    MidHandler handler;
    Replay replay = Replay::original;
};

const std::array sites{
    Site{0x1808685, {0x48,0x85,0xd2,0x74,0x19}, find_record, Replay::trailingShortJcc},
    Site{0x1bdb02d, {0x39,0x43,0x38,0x75,0x3b}, compare_stage, Replay::trailingShortJcc},
    Site{0x16ade18, {0x48,0x8b,0x5c,0x24,0x30}, choose_stage},
    Site{0x16ad82d, {0x48,0x8b,0x5c,0x24,0x40}, choose_sky},
};

// 무대 자료가 게임에 들어 있지 않은데 번호만 바꾸면 도시가 비어 버린다.
bool stage_installed(const std::filesystem::path& game) {
    std::ifstream file(game / L"0002" / L"root.rdb", std::ios::binary);
    const std::string index{std::istreambuf_iterator<char>(file), {}};
    std::string key(sizeof(LAST_PACKAGE), '\0');
    std::memcpy(key.data(), &LAST_PACKAGE, key.size());
    return index.find(key) != std::string::npos;
}

bool matches(std::uintptr_t game, const Site& site) {
    return std::memcmp(reinterpret_cast<const void*>(game + site.rva), site.code.data(), site.code.size()) == 0;
}

bool game_ready(std::uintptr_t game) {
    for (int tries = 0; tries < 6000; ++tries) {
        if (std::ranges::all_of(sites, [&](const Site& site) {
                return matches(game, site) && code_unpacked(game + site.rva);
            }))
            return true;
        Sleep(20);
    }
    return false;
}

DWORD WINAPI install(void*) {
    const auto game = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);

    // 도시를 고르기 전에 만든 표면 셰이더에도 포말 처리가 필요하다.
    // 풍운을 뒤에 불러올 수 있으면 첫 도시 진입 때 실제 모듈을 보고 결정한다.
    const auto scripts = std::filesystem::path(image).parent_path() / L"scripts";
    std::ifstream file(scripts / L"mods.json");
    const auto list = nlohmann::json::parse(file, nullptr, false);
    if (!std::filesystem::exists(scripts / L"mods/s8.pungun/mod.json") ||
        (list.contains("mods") && std::ranges::any_of(list["mods"], [](const auto& mod) {
            return mod.contains("id") && mod["id"] == "s8.pungun" &&
                   mod.contains("enabled") && mod["enabled"] == false;
        })))
        install_scenery();

    if (!stage_installed(std::filesystem::path(image).parent_path())) {
        write_log("무대 자료가 게임에 없어 켜지 않았습니다.");
        return 0;
    }
    if (!game_ready(game)) {
        write_log("게임 판이 달라 켜지 않았습니다.");
        return 0;
    }

    if (!open_stage_data(log_path.parent_path() / L"files" / L"stage.data", std::filesystem::path(image).parent_path())) {
        write_log("도시 자료 files\\stage.data 가 없거나 게임과 맞지 않아 켜지 않았습니다.");
        return 0;
    }

    std::array<MidHook, sites.size()> hooks;
    for (std::size_t i = 0; i < sites.size(); ++i) {
        if (!prepare_mid_hook(game, sites[i].rva, sites[i].code, sites[i].handler, hooks[i], sites[i].replay)) {
            write_log("게임 코드가 달라 켜지 않았습니다.");
            return 0;
        }
    }

    if (!serve_stage_data(game)) {
        write_log("게임의 파일 열기에 끼어들지 못해 켜지 않았습니다.");
        return 0;
    }

    for (const auto& hook : hooks) {
        if (!write_code(hook.site, hook.patch.data(), hook.patch.size())) {
            write_log("게임 코드를 고치지 못했습니다. 도시는 원래 풍경으로 나옵니다.");
            return 0;
        }
    }

    write_log("여덟 도시와 북평의 무대와 하늘을 켰습니다.");
    return 0;
}
} // namespace

BOOL WINAPI DllMain(HMODULE module, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;

    DisableThreadLibraryCalls(module);
    wchar_t self[MAX_PATH]{};
    GetModuleFileNameW(module, self, MAX_PATH);
    log_path = std::filesystem::path(self).parent_path() / L"stage.log";
    if (const HANDLE thread = CreateThread(nullptr, 0, install, nullptr, 0, nullptr))
        CloseHandle(thread);
    return TRUE;
}
