#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "city_music.h"
#include "mid_hook.h"
#include "travel_plans.h"

#include <MinHook.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstring>
#include <fstream>
#include <map>

namespace s8::pungun::cities {
namespace {

// 배경음 채널(관리자 +0x50)의 칸. 엔진 구조는 S8.Titles/TitleEngineSound.cs 와 같다.
constexpr std::uintptr_t MANAGER = 0x2E99738, CHANNEL = 0x50;
constexpr std::uintptr_t PLAYING_SONG = 0x0C, NEXT_SONG = 0x14, VARIANT = 0x18;
constexpr std::uintptr_t SONG_OF_CITY = 0x1545E40; // (도시) → 곡 번호
constexpr std::uintptr_t START_SONG = 0x156779F;   // 곡을 시작하기 직전: rbx 채널, ebp 소리 번호, r9b 0 이면 둘째 표
constexpr std::uintptr_t SONGS = 0x2C67484, OTHER_SONGS = 0x2C67634, SONG_STRIDE = 12;
constexpr int REGION_SONG = 3, SPECIAL_SONG = 25, CRISIS_SONG = 20; // 지역 곡은 3~7
constexpr std::uint64_t GAME_FILE = 76741720, STREAM_BASE = 0x48;
constexpr std::uint32_t TABLE_MAGIC = 0x4D543853; // "S8TM"
constexpr int FIRST_CITY = 52;
// 두 표의 소리가 서로 다른 곡들. 설정에 따라 한쪽 표만 쓰이므로 노는 쪽 소리를 빌린다.
// 소리마다 붙은 음량이 다른 13번은 뺐다.
constexpr std::array<int, 8> LENT{7, 9, 15, 16, 17, 18, 19, 21};

struct Track {
    std::uint32_t offset, size, samples, loop;
};

struct Fields { // 스트림 항목의 표본 수, 반복 시작, 위치, 크기
    std::uint32_t samples, zero, loop, mask, a, b, offset, size;
};

std::uintptr_t game = 0;
std::vector<int> music;
std::vector<Track> library;
std::uint64_t file_size = 0;
std::map<std::uint32_t, std::pair<Fields*, Fields>> borrowed; // 빌린 소리와 게임 원래 값
std::size_t next_host = 0;
int wanted = -1, wanted_song = -1, playing = -1;
int outing = -1; // 외출 지도가 떠 있는 동안 도시 곡 대신 트는 곡
std::atomic<bool> keep_city_music{};

int scenario_loads = 0;

int desired() { return outing >= 0 ? outing : wanted; }

template<typename T>
T& at(std::uintptr_t address, std::uintptr_t offset = 0) {
    return *reinterpret_cast<T*>(address + offset);
}

using SongFn = int (*)(std::uintptr_t);
SongFn original_song = nullptr;

int song_of_city(std::uintptr_t city) {
    end_travel_month_turn(); // 플레이어 도시 화면이 열렸다: 달 넘김 처리가 끝났다
    int song = original_song(city);
    int track = -1;
    const int id = city ? at<std::uint8_t>(city, 8) : 0;
    if (id >= FIRST_CITY && id < FIRST_CITY + static_cast<int>(music.size()) && song != SPECIAL_SONG)
        track = music[id - FIRST_CITY];
    if (track >= 0 && song == CRISIS_SONG)
        song = REGION_SONG;
    wanted = track;
    wanted_song = song;
    keep_city_music.store(desired() >= 0 && wanted_song >= 0, std::memory_order_release);

    // 같은 곡 번호면 게임이 이어서 튼다. 실제 곡이 다르면 변형 값을 어긋나게 해 새로 시작하게 한다.
    const auto channel = at<std::uintptr_t>(game + MANAGER) + CHANNEL;
    if (channel != CHANNEL && desired() != playing
        && (at<int>(channel, PLAYING_SONG) == song || at<int>(channel, NEXT_SONG) == song))
        at<std::uint8_t>(channel, VARIANT) = 2;
    return song;
}

std::uintptr_t find_stream(std::uintptr_t sound, std::uint32_t id) {
    auto node = at<std::uintptr_t>(sound, 0xFE8);
    while (node && at<std::uint32_t>(node, 0x30) != id)
        node = at<std::uintptr_t>(node, at<std::uint32_t>(node, 0x30) <= id ? 0x18 : 0x10);
    return node;
}

// 엔진이 게임 원래 파일 크기까지만 읽으므로 한도 두 곳을 늘린다.
bool widen_file(std::uintptr_t node) {
    const auto holder = at<std::uintptr_t>(at<std::uintptr_t>(node, 0x48), 0x88);
    const auto file = holder ? at<std::uintptr_t>(holder, 8) : 0;
    if (!file)
        return false;

    const auto handle = at<std::uint64_t>(file, 0x38);
    const auto view = static_cast<std::uintptr_t>((handle >> 3) & ~0x1FULL);
    std::array<std::uint64_t, 9> now{};
    SIZE_T read = 0;
    if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(view), now.data(), sizeof(now), &read)
        || now[1] != handle || now[7] != STREAM_BASE)
        return false;

    const auto game_size = GAME_FILE - STREAM_BASE, full = file_size - STREAM_BASE;
    auto& limit = at<std::uint64_t>(file, 0x48);
    if ((limit != game_size && limit != full) || (now[8] != game_size && now[8] != full))
        return false;

    at<std::uint64_t>(view, 0x40) = full;
    limit = full;
    return true;
}

// 노는 소리 하나가 우리 곡을 가리키게 하고 그 번호를 돌려준다. 못 하면 0.
std::uint32_t borrow(std::uintptr_t channel, const Track& track, bool second_table) {
    const auto audio = at<std::uintptr_t>(channel);
    const auto sound = audio ? at<std::uintptr_t>(audio, 0x38) : 0;
    if (!sound)
        return 0;

    // 방금 멈춘 소리는 잦아드는 동안 다시 못 쓰므로 돌아가며 쓴다.
    const int song = LENT[next_host++ % LENT.size()];
    const auto id = at<std::uint32_t>(game + (second_table ? SONGS : OTHER_SONGS) + song * SONG_STRIDE);
    const auto node = find_stream(sound, id);
    if (!node)
        return 0;

    const auto entry = at<std::uintptr_t>(node, 0x38);
    const auto info = entry + at<std::uint32_t>(entry, 4) - 0x40;
    if (at<std::uint32_t>(entry) != 0x70CBCCC5 || at<std::uint32_t>(entry, 4) < 0x70
        || at<std::uint32_t>(info) != 0x7D43D038 || at<int>(info, 0xC) != 2 || at<int>(info, 0x18) != 48000
        || !widen_file(node))
        return 0;

    auto* fields = &at<Fields>(info, 0x1C);
    borrowed.try_emplace(id, fields, *fields);
    fields->samples = track.samples;
    fields->loop = track.loop;
    fields->offset = static_cast<std::uint32_t>(GAME_FILE - STREAM_BASE) + track.offset;
    fields->size = track.size;

    return id;
}

void start_song(Registers& r) noexcept {
    // 설정이 바뀌어 게임이 빌린 소리를 틀려 하면 원래 값을 돌려준다.
    if (const auto found = borrowed.find(static_cast<std::uint32_t>(r.rbp)); found != borrowed.end()) {
        *found->second.first = found->second.second;
        borrowed.erase(found);
    }

    playing = -1;
    const int track = desired();
    if (track < 0 || at<int>(r.rbx, PLAYING_SONG) != wanted_song)
        return;

    if (const auto id = borrow(r.rbx, library[track], (r.r9 & 0xFF) == 0)) {
        r.rbp = id;
        playing = track;
    }
}

bool read_library(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file)
        return false;

    file_size = static_cast<std::uint64_t>(file.tellg());
    std::array<std::uint32_t, 2> head{};
    file.seekg(GAME_FILE);
    if (!file.read(reinterpret_cast<char*>(head.data()), sizeof(head)) || head[0] != TABLE_MAGIC || head[1] > 64)
        return false;

    library.resize(head[1]);
    if (!file.read(reinterpret_cast<char*>(library.data()),
        static_cast<std::streamsize>(library.size() * sizeof(Track))))
        return false;

    return std::all_of(library.begin(), library.end(),
        [](const Track& t) { return GAME_FILE + t.offset + t.size <= file_size; });
}

} // namespace

bool install_city_music(std::uintptr_t module, std::vector<int> tracks, const std::filesystem::path& game_directory,
    const Log& log) {
    game = module;
    music = std::move(tracks);
    if (!read_library(game_directory / L"0002" / L"data" / L"0x272c6efb.file")) {
        log("배경음 파일에 풍운 곡이 없어 더한 도시는 게임 곡을 씁니다.");
        return false;
    }

    for (int& track : music)
        if (track >= static_cast<int>(library.size()))
            track = -1;
    constexpr std::uint8_t head[] = {0x40, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8B, 0xD9};
    auto* target = reinterpret_cast<void*>(module + SONG_OF_CITY);
    MidHook start;

    if (std::memcmp(target, head, sizeof(head)) != 0
        || !prepare_mid_hook(module, START_SONG, {0x8B, 0x93, 0xC0, 0, 0, 0}, start_song, start)
        || MH_CreateHook(target, reinterpret_cast<void*>(&song_of_city),
            reinterpret_cast<void**>(&original_song)) != MH_OK
        || !write_code(start.site, start.patch.data(), start.patch.size()) || MH_EnableHook(target) != MH_OK) {
        log("도시 배경음 훅을 걸지 못했습니다.");
        return false;
    }

    log("더한 도시의 배경음을 켰습니다(곡 " + std::to_string(library.size()) + "개).");
    return true;
}

void reset_city_music() {
    outing = -1;
    keep_city_music.store(false, std::memory_order_release);
    ++scenario_loads;
}

// 외출 중에 저장을 불러왔는지 외출 모드가 알아보는 값.
extern "C" __declspec(dllexport) int S8ScenarioLoads() { return scenario_loads; }

// 통합치트의 내정 음악 요청에서만 조회한다. 추가 도시와 외출의 풍운 곡을
// 게임 음향 채널로 틀 동안 외부 내정 음악이 그 채널을 억제하지 않게 한다.
extern "C" __declspec(dllexport) int S8KeepCityMusic() {
    return keep_city_music.load(std::memory_order_acquire);
}

// 외출 지도(S8.Pungun.Travel)가 열 때 곡 번호로, 닫을 때 -1 로 부른다. 그동안 게임이 도시 곡을 다시 걸어도 이 곡이 나온다.
extern "C" __declspec(dllexport) void S8PlayOutingMusic(int track) {
    if (!original_song || track >= static_cast<int>(library.size()))
        return;

    outing = track;
    keep_city_music.store(desired() >= 0 && wanted_song >= 0, std::memory_order_release);
    const auto manager = at<std::uintptr_t>(game + MANAGER);
    if (!manager || wanted_song < 0)
        return;

    // (채널, 곡, 이어 틀기, 밝아짐 ms, 잦아듦 ms, 같은 곡이면 그대로, 변형)
    using RequestFn = int (*)(std::uintptr_t, int, int, float, float, int, std::uint8_t);
    reinterpret_cast<RequestFn>(game + 0x15678C0)(manager + CHANNEL, wanted_song, 0, 0, 500, 0, 0);
}

} // namespace s8::pungun::cities
