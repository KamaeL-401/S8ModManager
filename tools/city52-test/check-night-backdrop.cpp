// Build with cl /std:c++latest /utf-8 /EHsc /O2 and run with the directory
// containing the 40 extracted Envs_GMT*.kidsobjrt databases as argument.
// Optionally pass the Envs_CITY*.kidsscndb directory second (default ../night-check).
#include "../../src/mods/S8.Pungun.Cities/city_night_lighting.cpp"
#include "../../src/mods/S8.Pungun.Cities/city_night.cpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>

namespace s8::pungun::cities {
bool write_code(std::uintptr_t, const void*, size_t) { return false; }
bool prepare_mid_hook(std::uintptr_t, std::uintptr_t, const std::vector<std::uint8_t>&,
                      MidHandler, MidHook&, Replay, bool) { return false; }

static Bytes field(Bytes record, u32 id) {
    Bytes result;
    assert(fields(record, [&](u32 name, u32, u32, Bytes v) {
        if (name == id) result = v;
    }));
    assert(!result.empty());

    return result;
}

static float scalar(Bytes record, u32 name, size_t ch=0) {
    auto b=field(record, name);
    assert(b.size() >= (ch+1)*sizeof(float));
    return read<float>(b.data() + ch*sizeof(float));
}

static void load_scene(std::vector<std::uint8_t>& data) {
    Registers r{};
    r.rbp = reinterpret_cast<std::uintptr_t>(data.data()) + 0x59;
    r.r12 = reinterpret_cast<std::uintptr_t>(data.data()+28);
    r.rax = data.size()-28;
    fill_payload(r);
}

static void check_room(std::vector<std::uint8_t>& data) {
    assert(data.size() >= 28);
    const auto* room = council_environment(read<u32>(data.data() + 20));
    assert(room);
    const auto before = data;
    auto payload = Bytes(data).subspan(28);
    std::map<u32, Bytes> nodes;
    assert(records(payload, [&](Bytes r) {
        nodes[read<u32>(r.data() + 12)] = r;
        return true;
    }));

    constexpr auto link = key("ListContainerObjectNameHash");
    assert(restore_council_backdrop(payload, *room));

    for (const auto& pair : room->backdrop) {
        const auto day = nodes.at(pair.original), night = nodes.at(pair.night);
        auto owner = read<u32>(field(day, link).data());
        auto list = field(nodes.at(owner), key("NodeObjectNameHashArray"));
        assert(list.size() >= 13 * sizeof(u32));
        assert(read<u32>(list.data() + 12 * sizeof(u32)) == pair.night);
        assert(read<u32>(field(night, link).data()) == 0);
        assert(fields(night, [&](u32 id, u32, u32, Bytes value) {
            const auto* expected = id == link
                ? before.data() + (value.data() - data.data())
                : day.data() + (value.data() - night.data());
            assert(std::equal(value.begin(), value.end(), expected));
        }));
    }

    assert(darken_environment(payload,room));
    auto camera = nodes.at(room->backdrop[0].night);
    assert(scalar(camera,key("LensFlareWeight")) == 0.f);
    assert(scalar(camera,key("LensSimulationExposureDial")) < 0.f);
    assert(scalar(camera,key("LensSimulationBloomScale")) < .2f);
    assert(scalar(camera,key("Sky2ExposureScale")) < .06f);
    assert(scalar(camera,key("LightShaftColor")) == 0.f);
    assert(scalar(camera,key("ColorScale"),2) > scalar(camera,key("ColorScale"),0));
    assert(read<u32>(field(camera,key("SkyDomeDisplaysetFactory")).data()) != 0);

    auto stage = nodes.at(room->backdrop[1].night);
    auto day = nodes.at(room->backdrop[1].original);
    assert(scalar(stage,key("LightColor")) <= scalar(day,key("LightColor"))*.04f);
    assert(scalar(stage,key("LightMapDiffuseScaler1")) <= scalar(day,key("LightMapDiffuseScaler1"))*.15f);

    std::set<u32> targets;
    for (auto [id,r] : nodes) {
        if (read<u32>(r.data()+16) != 0x2eb79141) continue;
        auto list=field(r,key("NodeObjectNameHashArray"));
        if (list.size() >= 13*4) targets.insert(read<u32>(list.data()+12*4));
    }

    assert(targets.size()==6);
    for (auto [id,r] : nodes) {
        bool same = !std::memcmp(r.data(),before.data()+(r.data()-data.data()),r.size());
        assert(same == !targets.contains(id));
    }

    // 평정 종류와 관계없이 적재 때 야간 항목 여섯 개를 준비하고 카메라 선택 때 구분한다.
    auto actual = before;
    S8SetCouncilRoomLighting(false);
    load_scene(actual);
    assert(actual == data);
    actual = before;
    S8SetCouncilRoomLighting(true);
    load_scene(actual);
    assert(actual == data);
    S8SetCouncilRoomLighting(false);
}

static void check_dawn(std::vector<std::uint8_t>& data) {
    const auto before=data;
    unsigned season{};
    assert(city_environment(read<u32>(data.data()+20),season));
    auto payload = Bytes(data).subspan(28);
    assert(prepare_city_dawn(payload));

    std::map<u32,Bytes> nodes;
    std::set<u32> targets;
    assert(records(payload,[&](Bytes r) {
        nodes.emplace(read<u32>(r.data()+12),r);
        if (read<u32>(r.data()+16)==0x2eb79141) {
            auto list=field(r,key("NodeObjectNameHashArray"));
            if (list.size() >= 15*4) targets.insert(read<u32>(list.data()+14*4));
        }

        return true;
    }));
    assert(targets.size()==6);

    unsigned cameras=0;
    for (auto [id,r]:nodes) {
        if (!targets.contains(id)) {
            assert(!std::memcmp(r.data(),before.data()+(r.data()-data.data()),r.size()));
            continue;
        }

        assert(read<u32>(field(r,key("ListContainerObjectNameHash")).data())==0);
        assert(id!=key("KIDSGlobalCamera［基本］［SUNRISE］"));
        if (id!=key("KIDSGlobalCamera［基本］［NIGHT_Bad_WX］")) continue;

        ++cameras;
        auto base=nodes.at(key("KIDSGlobalCamera［基本］［SUNRISE］"));
        assert(read<u32>(field(r,key("SkyDomeDisplaysetFactory")).data())!=0);
        assert(scalar(r,key("LensFlareWeight"))==0.f);
        assert(scalar(r,key("Exposure")) < 1.f);
        assert(scalar(r,key("HeightFogLayer0Color")) <= scalar(base,key("HeightFogLayer0Color"))*.14f);
    }

    assert(cameras==1);
    assert(darken_environment(payload));
    auto actual = before;
    dawn_ready.store(false);
    load_scene(actual);
    assert(actual == data && city_dawn_environment()==14);
}

static void check_city_return() {
    alignas(8) std::array<std::uint8_t, 0x7300> world{};
    auto root = reinterpret_cast<std::uintptr_t>(world.data());
    image = reinterpret_cast<std::uintptr_t>(&root) - world_pointer;
    put(world.data() + 0xe0, std::uintptr_t{1});
    put(world.data() + 0x72d0, std::uint16_t{194});
    world[0x72d2] = 8;
    installed.store(true);

    const auto date = player_month();
    dawn_ready.store(false);
    assert(city_dawn_environment()==10);
    dawn_ready.store(true);

    constexpr unsigned keep = 0xffffffffu;
    auto reload = [](unsigned value) {
        Registers r{};
        r.rdx = value;
        submit_return_environment(r);

        return r.rdx;
    };

    auto room = [] {
        unsigned preset = 4;
        Registers r{};
        r.rbp = reinterpret_cast<std::uintptr_t>(&preset) - 0xb;
        select_council_environment(r);

        return preset;
    };

    for (bool dawn_first : {false, true}) {
        restore_night_month(date);
        assert(reload(keep) == keep);
        S8SetCouncilRoomLighting(true);
        assert(room() == 12 && city_night_camera_active());
        if (dawn_first) S8SetCityDawn(true);
        else S8SetCouncilRoomLighting(false);
        assert(room() == 4 && !city_night_camera_active());
        if (dawn_first) S8SetCouncilRoomLighting(false);
        else S8SetCityDawn(true);
        assert(reload(6) == 6 && reload(keep) == 14 && reload(keep) == keep);

        Registers r{};
        select_environment(r);
        assert(r.rax == 14 && !city_night_camera_active() && is_city_dawn());
        S8SetCouncilRoomLighting(true);
        assert(room() == 4);
        S8SetCouncilRoomLighting(false);
        assert(reload(keep) == keep);
    }

    restore_night_month(date);
    S8SetCouncilRoomLighting(true);
    S8SetCouncilRoomLighting(false);
    world[0x72d2] = 9;
    assert(reload(keep) == keep);
    world[0x72d2] = 8;
    S8SetCouncilRoomLighting(true);
    S8SetCouncilRoomLighting(false);
    restore_night_month(date, true);
    assert(reload(keep) == keep);
    std::cout << "City return: both close orders, one-shot dawn, regular council, month and save reload OK\n";
}
} // namespace s8::pungun::cities

int main(int argc, char** argv) {
    if (argc != 2 && argc != 3) return 2;

    using namespace s8::pungun::cities;
    alignas(8) std::array<std::uint8_t, 0x7300> world{};
    auto root = reinterpret_cast<std::uintptr_t>(world.data());
    image = reinterpret_cast<std::uintptr_t>(&root) - world_pointer;
    put(world.data() + 0xe0, std::uintptr_t{1});
    put(world.data() + 0x72d0, std::uint16_t{194});
    world[0x72d2] = 8;
    installed.store(true);
    restore_night_month(player_month());
    lighting_log=[](const std::string&){};
    enable_night_lighting();

    std::array<std::uint8_t, 0x28> player{};
    std::array<std::uint8_t, 0x10> place{};
    put(world.data()+0xe0, reinterpret_cast<std::uintptr_t>(player.data()));
    put(player.data()+0x20, reinterpret_cast<std::uintptr_t>(place.data()));

    auto cities = argc==3 ? std::filesystem::path(argv[2]) : std::filesystem::path(argv[1]).parent_path()/"night-check";
    for (const auto& directory : {std::filesystem::path(argv[1]),cities}) {
      const bool room = directory != cities;
      unsigned count = 0;

      for (const auto& file : std::filesystem::directory_iterator(directory)) {
        const auto& path = file.path();
        if (!path.filename().string().starts_with(room?"Envs_GMT":"Envs_CITY") ||
            path.extension() != (room?".kidsobjrt":".kidsscndb")) continue;

        std::ifstream input(path, std::ios::binary | std::ios::ate);
        assert(input && input.tellg() > 0);
        std::vector<std::uint8_t> data(static_cast<size_t>(input.tellg()));
        input.seekg(0);
        input.read(reinterpret_cast<char*>(data.data()), data.size());
        assert(input);

        if (room) s8::pungun::cities::check_room(data);
        else {
            unsigned season{};
            assert(city_environment(read<u32>(data.data()+20),season));
            world[0x72d2] = std::uint8_t(1 + season*3);
            put(place.data()+8, std::uint16_t{4});
            restore_night_month(player_month());

            std::array<float,20> light{};
            S8RefreshCityLights(true);
            S8RefreshCityLights(false);
            assert(S8CityMapLight(light.data()) == -1);

            auto early = data;
            put(place.data()+8, std::uint16_t{0});
            load_scene(early);
            assert(S8CityMapLight(light.data()) == -1);
            put(place.data()+8, std::uint16_t{4});
            S8RefreshCityLights(false);
            assert(S8CityMapLight(light.data()) == 12);

            const auto early_values = city_lights;
            S8RefreshCityLights(true);
            S8RefreshCityLights(false);
            assert(city_lights == CityLights{} && S8CityMapLight(light.data()) == -1);
            check_dawn(data);
            assert(S8CityMapLight(light.data()) == 12);

            const auto expected = city_lights;
            assert(expected == early_values);
            city_lights = {};
            S8RefreshCityLights(false);
            assert(city_lights == expected && city_dawn_environment()==14);
            assert(S8CityMapLight(light.data()) == 12 && light == expected[12]);
            put(place.data()+8, std::uint16_t{25});
            S8RefreshCityLights(false);
            assert(city_lights == CityLights{} && S8CityMapLight(light.data()) == -1);
            assert(city_dawn_environment()==10);
            load_scene(data);
            assert(S8CityMapLight(light.data()) == 12);
            world[0x72d2] = std::uint8_t(1 + (season+1)%4*3);
            S8RefreshCityLights(false);
            assert(city_lights == CityLights{} && S8CityMapLight(light.data()) == -1);
        }

        ++count;
      }

      assert(count == 40);
      std::cout << count << (room ? " night council environments OK\n" : " city dawn environments OK\n");
    }

    s8::pungun::cities::check_city_return();
}
