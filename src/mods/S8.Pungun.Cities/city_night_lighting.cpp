#include "city_night_lighting.h"

#include <algorithm>
#include <mutex>
#include <cmath>
#include <atomic>
#include <cstring>
#include <span>
#include <string>
#include <string_view>

namespace s8::pungun::cities {
namespace {
using Bytes = std::span<std::uint8_t>;
using u32 = std::uint32_t;
std::atomic<bool> enabled{};
Log lighting_log;

constexpr u32 key(std::string_view name) {
    u32 result = 0, factor = 31;
    // KIDS names include UTF-8 fullwidth brackets, hashed as signed bytes.
    for (signed char ch : name) {
        result += ch * factor;
        factor *= 31;
    }

    return result;
}

template<class T> T read(const void* p) {
    T value;
    std::memcpy(&value, p, sizeof value);
    return value;
}

template<class T> void put(void* p, T value) { std::memcpy(p, &value, sizeof value); }

// Only private copies in the game's scene database loader are changed.
struct Scene { u32 id, count, bytes, extra; };

constexpr Scene scenes[] = {
    {0x96e30920, 8, 2028, 1000}, {0xc61e8075, 8, 2028, 1000},
    {0x1848bd01, 9, 2080, 1000}, {0xb6c0b98f, 8, 2080, 1052},
    {0xe57ee2c6, 8, 2028, 1000},
};

struct Patron { u32 source; std::array<float, 3> offset; };
struct Population { Scene scene; std::span<const u32> farms; std::span<const Patron> patrons; };
#include "city_night_population.inl"

const Population* population_for(u32 id) {
    for (const auto& p : populations) if (p.scene.id == id) return &p;
    return nullptr;
}

const Scene* lookup(u32 id) {
    if (const auto* p = population_for(id)) return &p->scene;
    for (const auto& scene : scenes) if (scene.id == id) return &scene;
    return nullptr;
}

u32 city_environment(u32 id, unsigned& season_index) {
    static const auto ids = [] {
        std::array<std::pair<u32,u32>, 40> keys{};
        size_t i = 0;

        for (unsigned region = 0; region < 5; ++region)
            for (const char* season : {"SPRING", "SUMMER", "AUTMUN", "WINTER"})
                for (const char* quality : {"", "-LOW"})
                {
                    const auto name = "CITY00" + std::to_string(region) + "_" + season + quality;
                    keys[i++] = {
                        key("Envs_" + name + ".motor.kidsscndb.name"),
                                 key("KIDSGlobalLight［Env_" + name + "_Main］［NIGHT］")
                    };
                }

        return keys;
    }();
    for (size_t i=0; i<ids.size(); ++i) if (ids[i].first == id) {
        season_index = unsigned(i / 2) % 4;
        return ids[i].second;
    }

    return 0;
}

struct CouncilNode { u32 original, night; };

struct CouncilEnvironment {
    u32 database, character_light;
    std::array<CouncilNode, 4> backdrop;
};

const CouncilEnvironment* council_environment(u32 id) {
    static const auto presets = [] {
        std::array<CouncilEnvironment, 40> result{};
        size_t i = 0;

        for (unsigned region = 0; region < 5; ++region)
            for (const char* season : {"SPRING", "SUMMER", "AUTMUN", "WINTER"})
                for (const char* quality : {"", "-LOW"}) {
                    const auto name = "GMT00" + std::to_string(region) + "_" + season + quality;
                    auto& room = result[i++];
                    room.database = key("Envs_" + name + ".motor.kidsscndb.name");

                    const auto pair = [](const std::string& base) {
                        return CouncilNode{key(base), key(base + "［NIGHT］")};
                    };

                    room.backdrop[0] = pair("KIDSGlobalCamera［基本］");
                    size_t slot = 1;
                    for (const char* group : {"Stage", "Terrain", "Main"})
                        room.backdrop[slot++] = pair("KIDSGlobalLight［Env_" + name + "_" + group + "］");
                    room.character_light = pair("KIDSGlobalLight［Env_" + name + "_Character］").night;
                }

        return result;
    }();
    const auto it = std::find_if(presets.begin(), presets.end(), [id](auto p) { return p.database == id; });
    return it == presets.end() ? nullptr : &*it;
}

template<class F> bool records(Bytes bytes, F visit) {
    while (!bytes.empty()) {
        if (bytes.size() < 24) return false;

        const auto size = read<u32>(bytes.data() + 8);
        if (size < 24 || size > bytes.size()) return false;

        const size_t aligned = (size_t(size) + 3) & ~size_t(3);
        if (aligned > bytes.size() || !visit(bytes.first(size))) return false;

        bytes = bytes.subspan(aligned);
    }

    return true;
}

template<class F> bool fields(Bytes record, F visit) {
    const bool inherited = std::memcmp(record.data(), "RDOK0000", 8) == 0;
    if (!inherited && std::memcmp(record.data(), "IDOK0000", 8)) return false;

    const size_t header = inherited ? 28 : 24;
    if (record.size() < header) return false;

    const auto count = read<u32>(record.data() + header - 4);
    if (count > (record.size() - header) / 12) return false;

    auto values = record.subspan(header + count * 12);
    for (size_t i = 0; i < count; ++i) {
        const auto* field = record.data() + header + 12 * i;
        const auto type = read<u32>(field), n = read<u32>(field + 4);
        size_t width;

        switch (type) {
        case 0: case 1: width = 1; break;
        case 4: case 5: case 8: width = 4; break;
        case 10: width = 16; break;
        default: return false;
        }

        if (n > values.size() / width) return false;

        visit(read<u32>(field + 8), type, n, values.first(width * n));
        values = values.subspan(width * n);
    }

    return values.empty();
}

// 원작 주광 목록의 실제 순서를 유지한다. 카메라와 무대 조명도 같은 형식의 목록을 쓴다.
using CityLights = std::array<std::array<float,20>,22>;
CityLights city_lights{};
std::mutex city_light_mutex;

// 원작의 임시 적재 버퍼는 반환 뒤 사라진다. 현재 도시의 환경 원문 한 벌만 소유한다.
struct CityLightSource {
    unsigned city{};
    unsigned season{};
    u32 main{};
    bool dawn{};
    std::vector<std::uint8_t> payload;
};

CityLightSource light_source;

CityLights read_city_lights(Bytes bytes, u32 main) {
    std::array<u32,22> nodes{};
    CityLights result{};
    const bool found = records(bytes,[&](Bytes r) {
        if (read<u32>(r.data()+16)!=0x2eb79141) return true;
        return fields(r,[&](u32 k,u32 type,u32 n,Bytes v) {
            if (k==key("NodeObjectNameHashArray") && type==5 && n==nodes.size() &&
                read<u32>(v.data()+12*4)==main) std::memcpy(nodes.data(),v.data(),sizeof nodes);
        });
    });
    if (found && nodes[12] && !records(bytes,[&](Bytes r) {
        const u32 id=read<u32>(r.data()+12);
        if (std::find(nodes.begin(),nodes.end(),id)==nodes.end()) return true;

        std::array<float,20> data{};
        unsigned mask=0;
        if (!fields(r,[&](u32 k,u32 type,u32 n,Bytes v) {
            if (type!=8) return;

            if (n==4 && (k==0xf52ea910 || k==0xb65c0542)) {
                // 원작 회전의 앞축을 따라 진행하는 광선. 도시 좌표계는 세로축이 Y이다.
                float q[4];
                std::memcpy(q,v.data(),sizeof q);
                auto [x,y,z,w]=q;
                const int i=k==0xf52ea910?0:1;
                float* d=data.data()+4*i;
                d[0]=2*(x*z+w*y);
                d[1]=2*(y*z-w*x);
                d[2]=1-2*(x*x+y*y);
                if (std::abs(std::hypot(d[0],d[1],d[2])-1.f)<.001f) mask|=1u<<i;
            }

            const int i=k==key("LightColor")?2:k==key("LightColor2")?3:k==key("AmbientColor")?4:0;
            if (i && n==3) {
                std::memcpy(data.data()+4*i,v.data(),12);
                mask|=1u<<i;
            }
        })) return false;

        if (mask==31 && std::all_of(data.begin(),data.end(),[](float x){return std::isfinite(x);})) {
            data[3]=1;
            for (size_t i=0;i<nodes.size();++i) if (nodes[i]==id) result[i]=data;
        }

        return true;
    })) result={};

    return result;
}

struct EnvironmentPair { Bytes original, target; };

bool copy_environment_values(std::span<const EnvironmentPair> pairs) {
    constexpr auto list_container = key("ListContainerObjectNameHash");
    for (const auto& [original, night] : pairs) {
        if (original.empty() || original.size() != night.size() ||
            std::memcmp(original.data(), "IDOK0000", 8) || std::memcmp(night.data(), "IDOK0000", 8))
            return false;

        const auto count = read<u32>(original.data()+20);
        if (count > (original.size()-24)/12 ||
            std::memcmp(original.data()+16, night.data()+16, 8+12*size_t(count))) return false;

        // Validate the entire set before changing any records.
        unsigned links = 0;
        if (!fields(original, [&](u32 id, u32 type, u32 n, Bytes) {
            if (id == list_container && type == 5 && n == 1) ++links;
        }) || links != 1) return false;
    }

    // Keep each destination's link. A parent container can point back at the destination.
    for (const auto& [original, night] : pairs) {
        if (!fields(original, [&](u32 id, u32, u32, Bytes value) {
            if (id == list_container || value.empty()) return;
            const auto offset = value.data() - original.data();
            std::memcpy(night.data() + offset, value.data(), value.size());
        })) return false;
    }

    return true;
}

bool restore_council_backdrop(Bytes bytes, const CouncilEnvironment& room) {
    std::array<EnvironmentPair, std::tuple_size_v<decltype(room.backdrop)>> pairs{};
    if (!records(bytes, [&](Bytes record) {
        const auto id = read<u32>(record.data() + 12);
        for (size_t i = 0; i < pairs.size(); ++i) {
            if (id == room.backdrop[i].original) pairs[i].original = record;
            if (id == room.backdrop[i].night) pairs[i].target = record;
        }

        return true;
    })) return false;
    return copy_environment_values(pairs);
}

// The city normally selects 4, 6, 8 or 10. Use the unused NIGHT_Bad_WX slot
// for a separate dawn so reducing its haze never changes normal monthly play.
constexpr unsigned dawn_slot = 14;
std::atomic<bool> dawn_ready{};

using Tint = std::array<float, 3>;

void tint_rgb(Bytes v, const Tint& gain) {
    for (size_t i = 0; i < 3; ++i) {
        auto* p = v.data() + i * sizeof(float);
        put(p, read<float>(p) * gain[i]);
    }
}

bool prepare_city_dawn(Bytes bytes) {
    constexpr unsigned sunrise = 8;
    std::array<std::array<u32, 2>, 6> ids{};
    size_t count = 0;
    if (!records(bytes, [&](Bytes r) {
        if (read<u32>(r.data()+16) != 0x2eb79141) return true;
        return fields(r, [&](u32 k, u32 type, u32 n, Bytes v) {
            if (k == key("NodeObjectNameHashArray") && type == 5 && n > dawn_slot && count < ids.size())
                ids[count++] = {read<u32>(v.data()+4*sunrise), read<u32>(v.data()+4*dawn_slot)};
        });
    }) || count != ids.size()) return false;

    std::array<EnvironmentPair, 6> pairs{};
    if (!records(bytes, [&](Bytes r) {
        const auto id = read<u32>(r.data()+12);
        for (size_t i=0; i<ids.size(); ++i) {
            if (id == ids[i][0]) pairs[i].original = r;
            if (id == ids[i][1]) pairs[i].target = r;
        }

        return true;
    }) || !copy_environment_values(pairs)) return false;

    for (const auto& pair : pairs) {
        if (!fields(pair.target, [](u32 k, u32 type, u32 n, Bytes v) {
            if (type != 8) return;

            if (n == 1) {
                if (k == key("LensFlareWeight")) put(v.data(), 0.f);
                if (k == key("Sky2ExposureScale")) put(v.data(), .42f);
                if (k == key("LensSimulationBloomScale")) put(v.data(), .22f);
                if (k == key("LensSimulationExposureDial")) put(v.data(), -.55f);
                if (k == key("Exposure")) put(v.data(), .76f);
            }

            if (n < 3) return;

            if (k == key("HeightFogLayer0Color") || k == key("HeightFogLayer1Color") ||
                k == key("HeightFogLayer2Color")) tint_rgb(v, {.13f,.19f,.32f});
            else if (k == key("ColorScale")) tint_rgb(v, {.80f,.82f,.88f});
            else if (k == key("LightColor") || k == key("LightColor2") ||
                     k == key("AmbientColor")) tint_rgb(v, {.44f,.49f,.60f});
        })) return false;
    }

    return true;
}

bool darken_environment(Bytes bytes, const CouncilEnvironment* council = nullptr) {
    // Each container identifies the region-specific light or camera by its NIGHT node.
    std::array<u32, 6> night{};
    size_t count = 0;
    if (!records(bytes, [&](Bytes r) {
        if (read<u32>(r.data()+16) != 0x2eb79141) return true; // EE1Container
        return fields(r, [&](u32 id, u32 type, u32 n, Bytes v) {
            if (id == key("NodeObjectNameHashArray") && type == 5 && n > 12 && count < night.size())
                night[count++] = read<u32>(v.data() + 12 * 4);
        });
    }) || count != night.size()) return false;
    if (council && !restore_council_backdrop(bytes, *council)) return false;

    return records(bytes, [&](Bytes r) {
        const auto id = read<u32>(r.data()+12);
        if (std::find(night.begin(), night.end(), id) == night.end()) return true;

        const bool face_light = council && id == council->character_light;
        const bool stage = council && id == council->backdrop[1].night;
        return fields(r, [&](u32 field, u32 type, u32 n, Bytes value) {
            if (type != 8) return;

            if (n == 1 && field == key("Sky2ExposureScale")) {
                put(value.data(), read<float>(value.data()) * (council ? .055f : .28f));
                return;
            }

            if (council && n == 1) {
                if (field == key("LensSimulationExposureDial")) put(value.data(), -.65f);
                if (field == key("Exposure")) put(value.data(), .68f);
                if (field == key("LensSimulationBloomScale")) put(value.data(), .16f);
                if (field == key("LensFlareWeight") || field == key("LensSimulationLightShaft2BlendScale") ||
                    field == key("LensSimulationDramaticHdrLutIntensity0")) put(value.data(), 0.f);
            }

            if (n < 3) return;

            const bool fog = field == key("HeightFogLayer0Color") || field == key("HeightFogLayer1Color")
                          || field == key("HeightFogLayer2Color");
            const bool light = field == key("LightColor") || field == key("LightColor2")
                            || field == key("LightColor3") || field == key("LightColor4")
                            || field == key("AmbientColor") || field == key("HemiSkyLightColor")
                            || field == key("HemiGroundLightColor");
            if (fog) tint_rgb(value, {.09f,.13f,.20f});
            else if (!council) {
                if (light) tint_rgb(value, {.17f,.22f,.32f});
            } else if (field == key("LightShaftColor")) tint_rgb(value, {0.f,0.f,0.f});
            else if (field == key("ColorScale")) tint_rgb(value, {.42f,.57f,.82f});
            else if (field == key("CloudColor") || field == key("CloudParticleColor") ||
                     field == key("EffectColorScaler")) tint_rgb(value, {.11f,.20f,.38f});
            else if (light && face_light) tint_rgb(value, {.80f,.63f,.49f});
            else if (light && stage) tint_rgb(value, {.035f,.065f,.14f});
            else if (light) tint_rgb(value, {.11f,.17f,.29f});
            else if (stage && (field == key("LightMapDiffuseScaler1") || field == key("LightMapDiffuseScaler3") ||
                               field == key("LightMapSpecularScaler1") ||
                               field == key("IDLScalerOfAmbientDiffuseMapColorRGB") ||
                               field == key("ISLScalerOfAmbientSpecularMapColorRGB")))
                tint_rgb(value, {.14f,.24f,.43f});
        });
    });
}

bool add_lamps(Bytes original, Bytes extra) {
    // Native city visibility sets 2, 3, 5, 6 are market, gate, tavern and workshop.
    // Keep the full-strength originals for selection. Set 31 owns the smaller warm pools.
    constexpr std::array<u32, 4> sets{2, 3, 5, 6};
    std::array<Bytes, sets.size()> selected{};
    if (!records(original, [&](Bytes r) {
        if (std::memcmp(r.data(), "RDOK0000", 8) || read<u32>(r.data()+12) >= 0xffff5100u) return false;
        return fields(r, [&](u32 field, u32 type, u32 n, Bytes value) {
            if (field != key("PreviewVisibilitySet") || type != 4 || n != 1) return;
            const auto it = std::find(sets.begin(), sets.end(), read<u32>(value.data()));
            if (it != sets.end()) selected[it-sets.begin()] = r;
        });
    })) return false;

    for (size_t i = 0; i < selected.size(); ++i) {
        auto source = selected[i];
        const size_t aligned = (source.size()+3) & ~size_t(3);
        if (source.empty() || aligned > extra.size()) return false;

        auto lamp = extra.first(source.size());
        std::memset(extra.data(), 0, aligned);
        std::memcpy(lamp.data(), source.data(), source.size());
        put(lamp.data()+12, 0xffff5100u+static_cast<u32>(i));

        unsigned changed = 0;
        if (!fields(lamp, [&](u32 field, u32 type, u32 n, Bytes value) {
            if (field == key("PreviewVisibilitySet") && type == 4 && n == 1) {
                put(value.data(), 31u);
                ++changed;
            } else if (field == key("LightColor") && type == 8 && n == 3) {
                constexpr std::array rgb{1.70f, .79f, .31f};
                std::memcpy(value.data(), rgb.data(), sizeof rgb);
                ++changed;
            } else if (field == key("AngleSpread") && type == 8 && n == 2) {
                for (size_t j : {0, 4}) put(value.data()+j, read<float>(value.data()+j) * .70f);
                ++changed;
            }
        }) || changed != 3) return false;

        extra = extra.subspan(aligned);
    }

    return extra.empty();
}

// Validate every source before changing the live buffer. Prosperity still selects
// which farm models the game displays during the day.
bool populate_market(const Population& p, Bytes original, Bytes extra) {
    std::array<Bytes, 4> patrons{};
    std::vector<Bytes> farm_sets;
    if (!records(original, [&](Bytes r) {
        const auto id = read<u32>(r.data()+12);
        if (id >= 0xffff6100u) return false;

        for (size_t i = 0; i < patrons.size(); ++i)
            if (p.patrons[i].source == id) patrons[i] = r;
        if (std::find(p.farms.begin(), p.farms.end(), id) == p.farms.end()) return true;

        return fields(r, [&](u32 k, u32 type, u32 n, Bytes v) {
            if (k == key("PreviewVisibilitySet") && type == 4 && n == 1 &&
                read<u32>(v.data()) >= 17 && read<u32>(v.data()) <= 19) farm_sets.push_back(v);
        });
    }) || farm_sets.size() != p.farms.size()) return false;

    for (size_t i = 0; i < patrons.size(); ++i) {
        auto r = patrons[i];
        const auto size = (r.size()+3) & ~size_t(3);
        if (r.empty() || size > extra.size()) return false;

        std::memset(extra.data(), 0, size);
        std::memcpy(extra.data(), r.data(), r.size());
        auto clone = extra.first(r.size());
        put(clone.data()+12, 0xffff6100u + static_cast<u32>(i));

        bool positioned = false, grouped = false;
        if (!fields(clone, [&](u32 k, u32 type, u32 n, Bytes v) {
            if (k == key("WorldPosition") && type == 8 && n == 3) {
                for (size_t ch = 0; ch < 3; ++ch)
                    put(v.data()+ch*4, read<float>(v.data()+ch*4) + p.patrons[i].offset[ch]);
                positioned = true;
            }

            if (k == key("PreviewVisibilitySet") && type == 4 && n == 1) {
                put(v.data(), 31u);
                grouped = true;
            }
        }) || !positioned || !grouped) return false;

        extra = extra.subspan(size);
    }

    if (!extra.empty()) return false;

    for (auto field : farm_sets) put(field.data(), read<u32>(field.data()) + 10);
    return true;
}

// Native loader keeps its validated working header at rbp-59h. The stream read
// retains its original length. Only the allocation and the in-memory index grow.
std::uint8_t* header(Registers& r) { return reinterpret_cast<std::uint8_t*>(r.rbp - 0x59); }

void reserve_index(Registers& r) {
    if (!enabled.load()) return;

    auto* h = header(r);
    const auto* s = lookup(read<u32>(h+20));
    if (!s || r.rbx != s->count || r.r8 != s->bytes || r.rdx != 28 || std::memcmp(h,"_DOK0000",8)) return;

    r.rbx += 4;
    put(h+16, s->count+4);
    put(h+24, s->bytes+s->extra);
}

void reserve_payload(Registers& r) {
    auto* h = header(r);
    const auto* s = lookup(read<u32>(h+20));
    if (s && read<u32>(h+16) == s->count+4 && read<u32>(h+24) == s->bytes+s->extra &&
        r.r11 == s->bytes-28) r.rdx += s->extra;
}

void fill_payload(Registers& r) {
    if (!enabled.load()) return;

    auto* h = header(r);
    const auto id = read<u32>(h+20);
    Bytes bytes(reinterpret_cast<std::uint8_t*>(r.r12), r.rax);
    unsigned season{};

    if (const auto main=city_environment(id, season)) {
        std::lock_guard lock(city_light_mutex);
        const auto city = current_light_city();
        const bool ready = prepare_city_dawn(bytes);
        dawn_ready.store(ready);
        if (!ready) lighting_log("도시 새벽 환경을 만들 수 없어 기본 흐린 새벽을 사용합니다.");
        if (darken_environment(bytes)) lighting_log("City NIGHT environment loaded: " + std::to_string(id));

        // 주인공 소재지보다 새 장면이 먼저 준비되면 다음 세션 통지 때 연결한다.
        light_source = {city, season, main, ready, {bytes.begin(), bytes.end()}};
        if (!city || (city & 0xff) != season) {
            city_lights = {};
            light_source.city = 0;
            return;
        }

        city_lights = read_city_lights(bytes, main);
        return;
    }

    if (const auto* council = council_environment(id)) {
        // 정규 평정에서 읽은 지역·계절 환경을 야간 평정이 그대로 재사용한다.
        // 첫 로드 때 NIGHT 6개만 준비하고, 실제 선택은 select_council_environment에서 한다.
        // copy_environment_values는 순환을 만드는 낮의 ListContainerObjectNameHash를 옮기지 않는다.
        if (darken_environment(bytes, council))
            lighting_log("Council NIGHT environment prepared: " + std::to_string(id) + " moonlight");
        else
            lighting_log("Council NIGHT environment preparation failed: " + std::to_string(id));
        return;
    }

    const auto* s = lookup(id);
    if (!s || bytes.size() != s->bytes-28 || read<u32>(h+16) != s->count+4 ||
        read<u32>(h+24) != s->bytes+s->extra) return;

    const auto* population = population_for(id);
    Bytes extra(bytes.data()+bytes.size(), s->extra);
    if (!(population ? populate_market(*population, bytes, extra) : add_lamps(bytes, extra))) {
        put(h+16, s->count);
        put(h+24, s->bytes);
    } else if (population)
    lighting_log("City night market loaded: " + std::to_string(population->farms.size())
        + " farm groups, 4 market groups.");
    else lighting_log("City lamp set loaded: market, gate, tavern, workshop.");
}

void night_visibility(Registers& r) {
    if (!enabled.load()) return;

    auto* flags = reinterpret_cast<u32*>(r.rcx + 0x78);
    const bool night = is_city_night();
    for (size_t i = 0; i < 3; ++i) flags[27+i] = night ? 0 : flags[17+i];
    flags[31] = night && !is_city_dawn() ? 1 : 0;
}
}

// 시나리오 교체 직전에는 원문도 폐기한다. 새 도시 적재가 세션 통지보다
// 빠르면 새 원문에서 22칸을 다시 읽고, 늦으면 fill_payload가 채울 때까지 비워 둔다.
extern "C" __declspec(dllexport) void S8RefreshCityLights(bool replacing) {
    if (!enabled.load()) return;

    std::lock_guard lock(city_light_mutex);
    city_lights = {};
    dawn_ready.store(false);
    const auto city = replacing ? 0u : current_light_city();
    if (replacing || (light_source.city && city != light_source.city)) light_source = {};

    if (!city || light_source.payload.empty() || (city & 0xff) != light_source.season) {
        if (!replacing) lighting_log("세션 변경 · 이전 조명표 폐기, 도시 환경 대기");
        return;
    }

    light_source.city = city;
    city_lights = read_city_lights(light_source.payload, light_source.main);
    dawn_ready.store(light_source.dawn);
    lighting_log("세션 변경 · 도시 " + std::to_string(city >> 8) + " 환경 자료에서 조명표 재구성");
}

extern "C" __declspec(dllexport) int S8CityMapLight(float* values) {
    if (!enabled.load()) return -1;

    std::lock_guard lock(city_light_mutex);
    if (!light_source.city || light_source.city != current_light_city()) return -1;

    const auto slot=current_city_environment();
    if (slot>=city_lights.size() || !city_lights[slot][3]) return -1;

    std::copy_n(city_lights[slot].data(),20,values);
    return int(slot);
}

unsigned city_dawn_environment() { return dawn_ready.load() ? dawn_slot : 10u; }

bool prepare_night_lighting(std::uintptr_t module, const Log& log, std::array<MidHook, 4>& h) {
    lighting_log = log;
    return prepare_mid_hook(module, 0x1e0071, {0x41,0x81,0xf8,0,0,0,0x80}, reserve_index, h[0])
        && prepare_mid_hook(module, 0x1e010f, {0x49,0x03,0xd3,0x49,0x8b,0x06}, reserve_payload, h[1])
        && prepare_mid_hook(module, 0x1e0199, {0x48,0x89,0x5d,0x9f,0x48,0x8b,0x45,0xc7}, fill_payload, h[2])
        && prepare_mid_hook(module, 0x16ae106, {0x4c,0x8d,0x41,0x7c,0x48,0x89,0x5c,0x24,0x10},
                            night_visibility, h[3]);
}

void enable_night_lighting() { enabled.store(true); }
}
