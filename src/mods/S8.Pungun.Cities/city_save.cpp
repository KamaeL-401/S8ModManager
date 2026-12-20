#include "city_save.h"
#include "city_codec.h"
#include "city_expansion.h"
#include "city_night.h"
#include "spy_missions.h"
#include "travel_plans.h"

#include "city_bitmask.h"
#include "force_cities.h"

#include <Windows.h>

#include <MinHook.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <mutex>
#include <unordered_map>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace s8::pungun::cities {
namespace {

constexpr std::uintptr_t COMPLETE_SAVE = 0x16D04C0;
constexpr std::uintptr_t STAGE_SAVE = 0x16D0270;
constexpr std::uintptr_t LOAD_SAVE = 0x16CCC70;
constexpr std::uintptr_t SAVE_PATH_OF_SLOT = 0x1791110;
constexpr int WAIT_STEP_MS = 200;
constexpr int WAIT_LIMIT_MS = 120000;
constexpr std::array<char, 8> MAGIC{'S', '8', 'C', 'I', 'T', 'Y', '0', '1'};

std::uintptr_t module_base = 0;
Log write_log;
// Snapshot the remainder at the same boundary as the game's action points.
// File completion can occur after the rider has already moved again.
std::atomic<double> travel_distance{};
std::atomic<bool> distance_save_ready{};
std::mutex distance_mutex;
FacilityRows& facility_rows() {
    const auto root = *reinterpret_cast<const std::uintptr_t*>(module_base + CITY_WORLD_POINTER_RVA);
    return *reinterpret_cast<FacilityRows*>(root + FACILITY_OFFSET);
}
struct SaveSnapshot {
    double remainder;
    SpyMissions spies;
    std::array<unsigned char,16> intel{};
    std::uint32_t night{};
    bool dawn{};
    TravelPlans plans;
    FacilityRows facilities{};
};
std::unordered_map<std::uintptr_t,SaveSnapshot> distance_snapshots;

std::filesystem::path utf8_path(std::string_view text) {
    return std::filesystem::path(std::u8string(text.begin(), text.end()));
}

// 저장 객체의 경로 문자열(std::string: +0x58 자리, +0x68 길이, +0x70 용량).
std::filesystem::path archive_path(std::uintptr_t archive) {
    const auto length = *reinterpret_cast<const std::size_t*>(archive + 0x68);
    const auto capacity = *reinterpret_cast<const std::size_t*>(archive + 0x70);
    const char* text = capacity > 15 ? *reinterpret_cast<const char* const*>(archive + 0x58)
                                     : reinterpret_cast<const char*>(archive + 0x58);
    if (length == 0 || length > 32767)
        return {};
    return utf8_path(std::string_view(text, length));
}

std::size_t nonzero(std::span<std::uint8_t> bytes) {
    return static_cast<std::size_t>(std::count_if(bytes.begin(), bytes.end(), [](std::uint8_t b) { return b != 0; }));
}

std::filesystem::path sidecar_of(std::filesystem::path game) {
    game += L".cities.bin";
    return game;
}

void write_sidecar(const std::filesystem::path& game,const SaveSnapshot& snapshot) {
    const auto force = force_city_array_bytes();
    const auto bits = city_bitmask_bytes();
    const auto path = sidecar_of(game);
    auto temporary = path;
    temporary += L".tmp";
    {
        std::ostringstream file;
        const auto force_size = static_cast<std::uint32_t>(force.size());
        const auto bits_size = static_cast<std::uint32_t>(bits.size());
        file.write(MAGIC.data(), MAGIC.size());
        file.write(reinterpret_cast<const char*>(&force_size), 4);
        file.write(reinterpret_cast<const char*>(&bits_size), 4);
        // Stage the extra cities' timers at the same instant as the pending missions.
        std::vector<unsigned char> forceCopy(force.begin(),force.end());
        if (forceCopy.size() >= 255*16+16)
            std::copy(snapshot.intel.begin(),snapshot.intel.end(),forceCopy.begin()+255*16);
        file.write(reinterpret_cast<const char*>(forceCopy.data()), forceCopy.size());
        file.write(reinterpret_cast<const char*>(bits.data()), bits.size());
        file.write(reinterpret_cast<const char*>(&snapshot.remainder), sizeof(snapshot.remainder));
        write_spies(file, snapshot.spies);
        file.write("NGT1", 4);
        file.write(reinterpret_cast<const char*>(&snapshot.night), sizeof(snapshot.night));
        write_travel_plans(file, snapshot.plans);
        if (snapshot.dawn) file.write("DWN1", 4);
        file.write("MND1", 4);
        file.write(snapshot.facilities.data(), snapshot.facilities.size());
        if (!file) {
            write_log("도시 저장 자료를 구성하지 못했습니다.");
            return;
        }
        const auto data = codec::pack(std::move(file).str());
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.write(data.data(), data.size());
        output.close();
        if (!output) {
            write_log("더한 도시 곁 파일을 쓰지 못했습니다: " + path.filename().string());
            return;
        }
    }
    std::error_code error;
    std::filesystem::rename(temporary, path, error);
    if (error) {
        write_log("더한 도시 곁 파일을 바꾸지 못했습니다: " + error.message());
        return;
    }
    write_log("더한 도시 곁 파일을 썼습니다(세력 곁 배열 값 " + std::to_string(nonzero(force)) + "개, 65~67번 비트 "
        + std::to_string(nonzero(bits)) + "개): " + path.filename().string());
}

// 읽은 크기가 지금 배열과 같을 때만 채운다. 아니면 둘 다 비운다.
void read_sidecar(const std::filesystem::path& game) {
    facility_rows().fill(0);
    restore_night_month(0);
    travel_distance=0;
    restore_spies({});
    restore_travel_plans({});
    const auto force = force_city_array_bytes();
    const auto bits = city_bitmask_bytes();
    std::ifstream input(sidecar_of(game), std::ios::binary);
    std::istringstream file(codec::read(input));
    std::array<char, 8> magic{};
    std::uint32_t force_size = 0, bits_size = 0;
    if (file && file.read(magic.data(), magic.size()) && magic == MAGIC
        && file.read(reinterpret_cast<char*>(&force_size), 4) && file.read(reinterpret_cast<char*>(&bits_size), 4)
        && force_size == force.size() && bits_size == bits.size()) {
        std::vector<char> data(force_size + bits_size);
        if (file.read(data.data(), static_cast<std::streamsize>(data.size()))) {
            std::memcpy(force.data(), data.data(), force_size);
            std::memcpy(bits.data(), data.data() + force_size, bits_size);
            double remainder=0;
            if(file.read(reinterpret_cast<char*>(&remainder),sizeof(remainder)) && std::isfinite(remainder) && remainder>=0 && remainder<24)
                travel_distance=remainder;
            read_spies(file);
            std::array<char, 4> tag{};
            std::uint32_t date{};
            const bool has_night = file.read(tag.data(), tag.size()) && tag == std::array{'N', 'G', 'T', '1'} &&
                file.read(reinterpret_cast<char*>(&date), sizeof(date)) && (date >> 16) <= 12;
            read_travel_plans(file);
            if (has_night) {
                const bool dawn = file.read(tag.data(), tag.size()) && tag == std::array{'D', 'W', 'N', '1'};
                restore_night_month(date, dawn);
                if (dawn) file.read(tag.data(), tag.size());
                FacilityRows rows;
                if (tag == std::array{'M', 'N', 'D', '1'} && file.read(rows.data(), rows.size()))
                    facility_rows() = rows;
            }
            write_log("더한 도시 곁 파일을 읽었습니다(세력 곁 배열 값 " + std::to_string(nonzero(force)) + "개, 65~67번 비트 "
                + std::to_string(nonzero(bits)) + "개).");
            return;
        }
    }
    std::fill(force.begin(), force.end(), std::uint8_t{0});
    std::fill(bits.begin(), bits.end(), std::uint8_t{0});
    write_log("더한 도시 곁 파일이 없거나 형식이 달라 비웠습니다.");
}

using CompleteFn = void (*)(std::uintptr_t);
using StageFn = std::uint32_t (*)(std::uintptr_t,std::uintptr_t,const char*,int,int,std::uintptr_t);
StageFn original_stage=nullptr;
std::uint32_t stage_save(std::uintptr_t archive,std::uintptr_t second,const char* path,int automatic,int deferred,std::uintptr_t sixth){
    {
        std::lock_guard lock(distance_mutex);
        auto& snapshot=distance_snapshots[archive];
        snapshot.remainder=travel_distance.load();
        snapshot.night=night_month();
        snapshot.dawn=is_city_dawn();
        snapshot.spies=spy_snapshot(&snapshot.intel);
        snapshot.plans=travel_plan_snapshot();
        snapshot.facilities=facility_rows();
    }
    const auto result=original_stage(archive,second,path,automatic,deferred,sixth);
    if(result){std::lock_guard lock(distance_mutex);distance_snapshots.erase(archive);}
    return result;
}
CompleteFn original_complete = nullptr;
void complete_save(std::uintptr_t archive) {
    original_complete(archive);
    SaveSnapshot saved{};
    saved.remainder=travel_distance.load();
    saved.night=night_month();
    saved.dawn=is_city_dawn();
    saved.spies=spy_snapshot(&saved.intel);
    saved.facilities=facility_rows();
    {
        std::lock_guard lock(distance_mutex);
        auto snapshot=distance_snapshots.extract(archive);
        if(!snapshot.empty())saved=std::move(snapshot.mapped());
    }
    if (*reinterpret_cast<const std::uint32_t*>(archive + 8) != 0) // 저장 실패
        return;
    if (const auto path = archive_path(archive); !path.empty())
        write_sidecar(path,saved);
}

using LoadFn = std::uint32_t (*)(std::uintptr_t, int, const char*, int);
LoadFn original_load = nullptr;
std::uint32_t load_save(std::uintptr_t archive, int slot, const char* path, int automatic) {
    const char* resolved = path && *path ? path
        : reinterpret_cast<const char* (*)(int, const char*, int)>(module_base + SAVE_PATH_OF_SLOT)(slot, nullptr, automatic);
    const auto game = resolved ? utf8_path(resolved) : std::filesystem::path();
    const std::uint32_t result = original_load(archive, slot, path, automatic);
    if (result == 0 && !game.empty())
        read_sidecar(game);
    return result;
}

// 매니저가 세 함수를 한꺼번에 켠 뒤 그 점프 위에 연결한다. 단독 실행 때는 대기 후 직접 연결한다.
DWORD WINAPI install_later(void*) {
    auto* stage = reinterpret_cast<std::uint8_t*>(module_base + STAGE_SAVE);
    const auto* complete = reinterpret_cast<const std::uint8_t*>(module_base + COMPLETE_SAVE);
    const auto* load = reinterpret_cast<const std::uint8_t*>(module_base + LOAD_SAVE);
    int waited = 0;
    for (; waited < WAIT_LIMIT_MS && !(*stage == 0xE9 && *complete == 0xE9 && *load == 0xE9); waited += WAIT_STEP_MS)
        Sleep(WAIT_STEP_MS);
    write_log("저장 연결 전 점프 시작 " + std::to_string(*stage == 0xE9) + " 확정 " +
              std::to_string(*complete == 0xE9) + " 불러오기 " + std::to_string(*load == 0xE9) +
              " 대기 " + std::to_string(waited) + "밀리초");
    const MH_STATUS init = MH_Initialize();
    if ((init != MH_OK && init != MH_ERROR_ALREADY_INITIALIZED)
        || MH_CreateHook(reinterpret_cast<void*>(module_base + COMPLETE_SAVE), reinterpret_cast<void*>(&complete_save),
               reinterpret_cast<void**>(&original_complete)) != MH_OK
        || MH_CreateHook(reinterpret_cast<void*>(module_base + LOAD_SAVE), reinterpret_cast<void*>(&load_save),
               reinterpret_cast<void**>(&original_load)) != MH_OK) {
        write_log("더한 도시 곁 파일 훅을 만들지 못했습니다.");
        return 0;
    }
    const auto complete_status=MH_EnableHook(reinterpret_cast<void*>(module_base + COMPLETE_SAVE));
    const auto load_status=MH_EnableHook(reinterpret_cast<void*>(module_base + LOAD_SAVE));
    if (complete_status != MH_OK || load_status != MH_OK) {
        write_log("저장 연결 실패 확정 " + std::to_string(complete_status) + " 불러오기 " + std::to_string(load_status));
        return 0;
    }
    auto stage_status = MH_CreateHook(stage, reinterpret_cast<void*>(&stage_save), reinterpret_cast<void**>(&original_stage));
    if (stage_status == MH_OK)
        stage_status = MH_EnableHook(stage);
    if (stage_status != MH_OK) {
        write_log("저장 시작 연결 실패 " + std::to_string(stage_status));
        return 0;
    }
    distance_save_ready = true;
    write_log("더한 도시 저장 세 곳 연결 완료.");
    write_log(install_city_night(module_base, write_log) ? "야간 도시 준비 완료." : "야간 도시 호출 위치가 일치하지 않습니다.");
    return 0;
}

} // namespace

void reset_travel_distance(){travel_distance=0;}
bool travel_save_ready(){return distance_save_ready.load();}
extern "C" __declspec(dllexport) double S8TravelDistanceRemainder(){return distance_save_ready?travel_distance.load():-1.;}
extern "C" __declspec(dllexport) void S8StoreTravelDistance(double value){travel_distance=value;}

bool install_city_save(std::uintptr_t module, const Log& log) {
    module_base = module;
    write_log = log;
    const HANDLE thread = CreateThread(nullptr, 0, install_later, nullptr, 0, nullptr);
    if (!thread) {
        log("더한 도시 곁 파일 훅 스레드를 띄우지 못했습니다.");
        return false;
    }
    CloseHandle(thread);
    return true;
}

} // namespace s8::pungun::cities
