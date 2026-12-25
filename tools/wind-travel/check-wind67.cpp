// Offline fixture. Use the real binding, bitmask, march handlers, hit testing
// and pathfinder. No executable or game process is loaded.
#include "../../src/mods/S8.Pungun.Cities/city_links.cpp"
#include "../../src/mods/S8.Pungun.Cities/city_bitmask.cpp"
#include "../../src/mods/S8.Pungun.Cities/city_hit_map.h"
#include "../../src/mods/S8.Pungun.Travel/journey.h"
#include <cassert>
#include <cstdio>

namespace s8::pungun::cities {
void reset_city_music() {}
void reset_force_city_array() {}
void reset_travel_distance() {}
void restore_night_month(std::uint32_t, bool) {}
void restore_spies(SpyMissions) {}

void verify(const std::filesystem::path& mod, const char* neighbours, const char* roadsFile) {
    write=[](const std::string& s){assert(s.find("못 이음")==std::string::npos);};
    // Exercise the actual file loader away from the supplied mod directory.
    const auto scratch=std::filesystem::temp_directory_path()/
        ("wind-road-settings-"+std::to_string(GetCurrentProcessId()));
    assert(std::filesystem::create_directory(scratch));
    const auto local=scratch/"cities.json", settings=scratch/"road-settings.json";
    std::filesystem::copy_file(mod/"cities.json",local);
    auto load=[&](){assert(load_city_definitions(local,write).size()==16);};
    load();
    assert(S8RoadCostPercent(1)==135 && roads.limit(5,57,10)==10);

    std::ofstream(settings)<<R"({
      "가도":{"distanceMultiplier":1.25,"maxUnits":6},
      "산길":{"distanceMultiplier":1.04,"maxUnits":9},
      "수로":{"distanceMultiplier":2.01,"maxUnits":3},
      "잔도":{"distanceMultiplier":4.00,"maxUnits":10}
    })";
    load();
    assert(S8RoadCostPercent(0)==125 && S8RoadCostPercent(1)==104 &&
           S8RoadCostPercent(2)==201 && S8RoadCostPercent(3)==400);
    assert(roads.limit(5,57,10)==6 && roads.limit(12,42,10)==6);
    assert(roads.limit(1,2,10)==6 && roads.limit(2,1,10)==6); // road + mountain
    assert(roads.limit(10,18,10)==3 && roads.limit(20,25,10)==9);
    assert(roads.limit(26,29,10)==10 && roads.limit(26,29,4)==4);

    nlohmann::json values;
    std::ifstream(settings)>>values;

    for (auto cap : {0,11}) {
        values["잔도"]["maxUnits"]=cap;
        std::ofstream(settings)<<values;
        load();
        assert(S8RoadCostPercent(0)==100 && roads.limit(26,29,10)==4);
    }

    values["잔도"]["maxUnits"]=4;
    for (double rate : {0.99,1.234,4.01}) {
        values["수로"]["distanceMultiplier"]=rate;
        std::ofstream(settings)<<values;
        load();
        assert(S8RoadCostPercent(0)==100 && roads.limit(5,57,10)==10);
    }

    std::ofstream(settings)<<"{";
    load();
    assert(S8RoadCostPercent(2)==115);
    std::filesystem::remove(settings);
    nlohmann::json legacy;
    std::ifstream(local)>>legacy;
    for(const auto* name:RoadSettings::names)
        legacy["roads"]["types"][name]={{"costPercent",123},{"maxUnits",5}};

    std::ofstream(local)<<legacy;
    load();
    assert(S8RoadCostPercent(3)==123 && roads.limit(12,42,10)==5);
    std::filesystem::remove(local);
    std::filesystem::remove(scratch);
    std::puts("Road settings: custom rates, caps, mixed roads, fallback and legacy OK");
    cities=load_city_definitions(mod/"cities.json",write);
    assert(cities.size()==16);

    std::vector<std::uint8_t> module(CITY_SET_REGISTRY_RVA+128), world(TABLE_OFFSET+68*8);
    game=reinterpret_cast<std::uintptr_t>(module.data());
    const auto root=reinterpret_cast<std::uintptr_t>(world.data());
    at<std::uintptr_t>(game,ROOT_POINTER_RVA)=root;
    at<std::uintptr_t>(root,0x10)=root+128;
    at<std::uintptr_t>(game,CITY_SET_REGISTRY_RVA+0x10)=root+144;
    std::array<std::array<std::uint64_t,84>,68> objects{};

    for(int i=1;i<=67;++i){
        at<std::uintptr_t>(root,TABLE_OFFSET+8*i)=reinterpret_cast<std::uintptr_t>(&objects[i]);
        at<std::uint8_t>(city(i),8)=static_cast<std::uint8_t>(i);
        at<std::uintptr_t>(city(i),CITY_DEFAULT_FIELD)=i;

        // The game register already contains the city.
        at<std::uintptr_t>(root,256+i*16)=city(i);
        at<std::uintptr_t>(root,256+i*16+8)=at<std::uintptr_t>(root,144);
        at<std::uintptr_t>(root,144)=root+256+i*16;
    }

    std::ifstream input(neighbours,std::ios::binary);
    for(int i=1;i<=51;++i)for(int j=0;j<6;++j){
        int id=input.get();
        assert(id>=0 && id<=51);
        if(!id)continue;

        at<std::uintptr_t>(city(i),CITY_NEIGHBOURS+8*j)=city(id);
        at<std::uintptr_t>(city(i),CITY_FIELDS+8*j)=id;
        at<std::uint8_t>(city(i),CITY_FIELD_FLAGS+j)=1;
    }

    for(bool fresh:{true,false,false}){
        restore_cities(fresh);
        const int corridors[][5] = {
            {4,54,5}, {4,54,55,6}, {5,54,55,6}, {7,56,11},
            {21,58,22}, {21,58,59,24}, {22,59,24}, {27,61,49},
            {28,67,37}, {28,67,40}, {46,63,64,65,51}
        };

        for (const auto& path : corridors) {
            int last = path[0];
            for (int i=1; i<5 && path[i]; ++i) {
                assert(slot_of(city(last), city(path[i])) >= 0);
                last = path[i];
            }

            assert(slot_of(city(path[0]),city(last)) < 0);
            assert(slot_of(city(last),city(path[0])) < 0);
        }

        for (auto [a,b] : {RoadRules::Pair{8,13}, {10,18}, {3,9}, {35,37}, {26,29}, {21,25}})
            assert(slot_of(city(a),city(b)) >= 0);
        int total=0;

        for(int i=1;i<=67;++i)for(int slot=0;slot<6;++slot){
            auto other=at<std::uintptr_t>(city(i),CITY_NEIGHBOURS+slot*8);
            if(!other)continue;

            assert(slot_of(other,city(i))>=0 && slot_of(city(i),other)==slot);
            if (!at<std::uintptr_t>(city(i),CITY_FIELDS+slot*8))
                std::fprintf(stderr,"missing field %d -> %d\n",i,at<unsigned char>(other,8));
            assert(at<std::uintptr_t>(city(i),CITY_FIELDS+slot*8));
            assert(at<std::uint8_t>(city(i),CITY_FIELD_FLAGS+slot));
            ++total;
        }

        assert(total==250);
        for (auto [a,b] : {RoadRules::Pair{5,57}, {12,42}}) {
            assert(slot_of(city(a),city(b))>=0 && slot_of(city(b),city(a))>=0);
            assert(roads.limit(a,b,10)==10 && roads.limit(b,a,10)==10);
        }

        assert(free_slot(city(42))<0 && free_slot(city(5))>=0);
    }

    // Remove only the return link of the central leg. Neither a one-way
    // chain nor a detour via another stock city can justify a removal.
    const int back=slot_of(city(64),city(63));
    const std::vector<int> coast{46,63,64,65,51};
    assert(back>=0 && has_split_road(coast) && has_split_road({28,37}));
    auto& link=at<std::uintptr_t>(city(64),CITY_NEIGHBOURS+back*8);
    link=0;
    assert(!has_split_road(coast));
    link=city(63);
    for(int i=65;i<=67;++i)set_bit(root,1,i,2);
    assert(city_bitmask_bytes()[2]==7);
    set_bit(root,0,66,2);
    assert(test_bit(root,65,2) && !test_bit(root,66,2) && test_bit(root,67,2));
    city_bitmask_bytes()[2]=1;
    assert(test_bit(root,65,2) && !test_bit(root,66,2) && !test_bit(root,67,2));

    auto json=[](const auto& name){
        std::ifstream f(name);
        return nlohmann::json::parse(f);
    };

    auto place=json(mod/"map/place.json"), markers=json(mod/"map/cities-map.json")["cities"];
    CityHitMap hit;
    std::vector<std::uint8_t> coverage(hit.ids.size());

    for(int id=1;id<=67;id++){
        auto key=std::to_string(id);
        if(!place.contains(key))continue;
        assert(hit.add(mod/"map"/("area"+key+".g1t"),id,place[key].get<std::array<int,4>>(),coverage));
    }

    for(int id:{30,37,66,67}){
        auto xy=markers[std::to_string(id)]["marker"].get<std::array<int,2>>();
        assert(hit.ids[xy[0]*hit.height+xy[1]]==id);
    }

    for(int id=52;id<=67;++id){
        const auto& marker=markers[std::to_string(id)];
        const auto xy=marker["marker"].get<std::array<int,2>>();
        const auto offset=marker.value("flagOffset",std::array<int,2>{});
        assert(hit.ids[(xy[0]+offset[0])*hit.height+xy[1]+offset[1]]==id);
    }

    travel::Field field;
    std::ifstream file(roadsFile,std::ios::binary);
    field.load(file);
    for(unsigned k=0;k<field.rate.size();++k)field.rate[k]=S8RoadCostPercent(k)/100.;

    std::array<int,11> capCounts{};
    std::array<std::uint64_t,0x5100/8> frame{};
    struct Stack {Registers r; std::uint64_t home[8];} stack{};
    auto& r=stack.r;
    r.rbp=reinterpret_cast<std::uintptr_t>(frame.data());
    r.r15=r.rbp+0x4fb0;

    int tested=0;
    for(int i=1;i<=67;++i)for(int j=1;j<=67;++j){
        if(slot_of(city(i),city(j))<0)continue;

        const int cap=roads.limit(i,j,10);
        assert(cap==roads.limit(j,i,10));
        capCounts.at(cap)++;
        at<std::uintptr_t>(r.r15,0)=city(i);
        at<std::uintptr_t>(r.r15,0x10)=city(j);
        at<int>(r.r15,0x20)=1;
        road_dialog(r);
        assert(at<int>(r.rbp,0x230)==cap);

        for(int original:{3,10}){
            stack.home[6]=original;
            road_auto(r);
            assert(stack.home[6]==std::min(cap,original));
        }

        at<int>(r.r15,0x20)=2;
        stack.home[6]=10;
        road_auto(r);
        assert(stack.home[6]==10);

        travel::Journey trip(field,i);
        assert(trip.go(field.gates[j]));
        const double quote=trip.route_length(trip.path);
        double walked=0;
        while(!trip.path.empty()) walked+=trip.tick<true>(.033f);
        assert(trip.gate==j && std::abs(quote-walked)<.001);
        if(i==5&&j==57 || i==12&&j==42 || i==21&&j==25 || i==26&&j==29 || i==28&&j==67 || i==40&&j==67 || i==16&&j==42)
            std::printf("%d -> %d cap %d weighted %.3f\n",i,j,cap,quote);
        ++tested;
    }

    assert(capCounts[10]==138 && capCounts[7]==68 && capCounts[8]==40 && capCounts[4]==4);
    assert(roads.limit(1,2,10)==7 && roads.limit(9,10,10)==10 && roads.limit(20,25,10)==4);
    assert(roads.limit(40,67,10)==8);
    assert(roads.limit(42,44,10)==8 && roads.limit(25,29,10)==7);
    assert(roads.limit(26,29,10)==4 && roads.limit(21,25,10)==7 && roads.limit(28,67,10)==8);
    std::printf("67 cities, %d directed links, 3 restores, hit map, bitmask, auto/dialog caps, route and fare OK\n",
        tested);
}
}

int main(int argc,char** argv){
    if(argc!=4)return 2;
    s8::pungun::cities::verify(argv[1],argv[2],argv[3]);
}
