// Build with check-boards.cmd. No game process or game DLL is loaded.
// Exercise the production callbacks on a synthetic scene and check their
// exact instruction boundaries against the offline, unpacked PK image.
#include "../../src/mods/S8.Pungun.Cities/city_boards.h"
#include "../../src/mods/S8.Pungun.Cities/mid_hook.h"
#include "../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"
#include <atomic>
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <string>

namespace s8::pungun::cities {
using Address=std::uintptr_t;
static Address module;

template<class T> T get(Address p){
    T v;
    std::memcpy(&v,reinterpret_cast<void*>(p),sizeof v);
    return v;
}

template<class T> void put(Address p,T v){std::memcpy(reinterpret_cast<void*>(p),&v,sizeof v);}
template<class T> Address addr(T& v){return reinterpret_cast<Address>(&v);}
static Address fn(Address rva){return module+rva;}

constexpr Address ROOT_POINTER_RVA=CITY_WORLD_POINTER_RVA, CITY_TABLE_OFFSET=EXPANDED_CITY_TABLE_OFFSET;
static Address city_object(int i){return get<Address>(get<Address>(fn(ROOT_POINTER_RVA))+CITY_TABLE_OFFSET+i*8);}

bool prepare_mid_hook(Address base,Address site,const std::vector<std::uint8_t>& bytes,MidHandler,MidHook& hook,
    Replay,bool){
    assert(base==module && bytes.size()>=5);
    assert(std::memcmp(reinterpret_cast<void*>(base+site),bytes.data(),bytes.size())==0);
    hook.site=base+site;

    return true;
}

struct State {Address module;std::filesystem::path folder;std::map<std::string,Signboard> place;};
static State* state;
static Address slot_at(Address p,int i){return get<Address>(p+i*8);}

static bool paint(Address,Address p,const std::string& s,const std::string&){
    assert(p==1234 && s=="mini-roads");
    return true;
}

static void set_visible(Address,int){assert(false);}
static void report(const std::string& s){puts(s.c_str());}
#include "../../src/mods/S8.Pungun.Cities/city_boards.inl"

struct Frame {Registers regs{};std::array<std::uint8_t,0xc0> stack{};};
struct MockCity {std::array<std::uint8_t,0x98> bytes{};};
static std::array<MockCity,68> cities;
static std::array<std::array<Address,4>,68> districts, forces;

static void change_owner(int id,int colour){
    forces[id][0]=1;
    put<std::uint8_t>(addr(forces[id])+9,static_cast<std::uint8_t>(colour));
    districts[id][2]=addr(forces[id]);
    put<Address>(addr(cities[id])+0x90,colour?addr(districts[id]):0);
}

static int owner(Address city){
    auto district=get<Address>(city+0x90);
    return district?get<std::uint8_t>(get<Address>(district+0x10)+9):0;
}

static void redraw(Address stage,int bank,int turn){
    Frame frame;
    auto& r=frame.regs;
    r.r14=stage;
    small_maps::begin_stage(r);
    int count=0;

    for(r.rbx=get<Address>(addr(frame.stack)+0x48);r.rbx;r.rbx=get<Address>(r.rbx+8)){
        Address city=get<Address>(r.rbx);
        int id=get<std::uint8_t>(city+8);
        assert(id==++count && city==city_object(id));
        BranchFrame b{};
        b.regs.rsi=id;
        b.regs.rcx=bank+id;
        b.regs.r14=stage;

        small_maps::piece_slot(b.regs);
        assert(!b.continuation && b.regs.rcx>unsigned(bank) && b.regs.rcx<=unsigned(bank+51));
        auto source=small_maps::points[b.regs.rcx-bank];
        const auto sign=small_maps::points[id];

        // Two different, tilted board planes test affine placement in all axes.
        auto point=[bank](const Signboard& s){
            return boards::Vec3{float(s[0]+s[1]+bank),float(s[0]*2-s[1]+bank),float(s[1]-s[0]*.5)};
        };

        put(addr(frame.stack)+0x60,point(source));
        small_maps::place_piece(r);
        const auto actual=get<boards::Vec3>(addr(frame.stack)+0x60),expected=point(sign);
        for(int k=0;k<3;++k)assert(std::abs(actual[k]-expected[k])<.001f);

        const Address p=stage+0xf8+b.regs.rsi*8;
        const auto expectedSlot=id<52?stage+0xf8+id*8:small_maps::stages.at(stage).slot(id);
        assert(p==expectedSlot);
        if(turn)assert(get<Address>(p)!=0);

        const int colour=owner(city);
        assert(colour==(id+turn)%5);
        put<Address>(p,100+colour);
    }

    assert(count==67 && get<Address>(stage+0x298)==0xdeadbeef);
}

static void close_stage(Address stage){
    Registers r{};
    r.r14=stage;
    r.rdi=stage+0x100;
    r.rbp=51;

    int released=0;
    do {
        assert(get<Address>(r.rdi)>=100 && get<Address>(r.rdi)<=104);
        put<Address>(r.rdi,0);
        ++released;
        small_maps::release_pieces(r);
        r.rdi+=8;
    }while(--r.rbp);

    assert(released==67 && !small_maps::stages.contains(stage));
    assert(get<Address>(stage+0x298)==0xdeadbeef);
}

int verify(const std::filesystem::path& folder,const char* image){
    std::ifstream stream(image,std::ios::binary|std::ios::ate);
    assert(stream.good());
    std::vector<char> bytes(static_cast<size_t>(stream.tellg()));
    stream.seekg(0);
    stream.read(bytes.data(),bytes.size());
    assert(stream.good());
    module=addr(bytes.front());

    State fixture{module,folder/"map",{}};
    state=&fixture;
    std::ifstream f(folder/"cities.json");
    const auto cfg=nlohmann::json::parse(f);
    std::vector<Signboard> extra;
    for(const auto& row:cfg.at("cities"))extra.push_back(row.at("signboard").get<Signboard>());

    std::vector<MidHook> hooks;
    assert(small_maps::prepare(extra,hooks) && hooks.size()==6 && small_maps::draw_roads);
    boards::Layout orig{};
    for(int i=0;i<=51;++i)orig[i].rect=small_maps::points[i];
    orig[0].type=2;

    Registers m{};
    m.r8=52;
    m.rdx=addr(orig);
    small_maps::mini_layout(m);
    assert(m.r8==69);

    const auto* rows=reinterpret_cast<boards::Row*>(m.rdx);
    assert(!std::memcmp(rows,orig.data(),52*sizeof(*rows)));
    for(int id=52;id<=67;++id)assert(rows[id].rect==extra[id-52] && rows[id].type==0);
    std::array<Address,69> panes{};
    std::array<Address,128> dialog{};
    std::array<Address,8> context{};
    panes[68]=1234;
    context[2]=1;
    m.r15=addr(dialog);
    put(m.r15+0x98,addr(context));
    put(m.r15+0x148,addr(panes));

    put<int>(m.r15+0x150,69);
    small_maps::mini_ready(m);
    std::vector<char> world(CITY_TABLE_OFFSET+68*8);
    put(fn(ROOT_POINTER_RVA),addr(world.front()));

    for(int i=1;i<=67;++i){
        cities[i].bytes[8]=static_cast<std::uint8_t>(i);
        put(addr(world.front())+CITY_TABLE_OFFSET+i*8,addr(cities[i]));
    }

    std::array<Address,96> stage1{},stage2{};
    for(auto stage:{addr(stage1),addr(stage2)})put<Address>(stage+0x298,0xdeadbeef);

    for(int round=0;round<3;++round){
        for(int turn=0;turn<5;++turn){
            for(int id=1;id<=67;++id)change_owner(id,(id+turn)%5);
            redraw(addr(stage1),0,turn);
            redraw(addr(stage2),51,turn);
        }

        close_stage(addr(stage1));
        close_stage(addr(stage2));
        assert(small_maps::stages.empty());
    }

    puts("6 PK sites, 69 mini slots, 67 cities, 2 stages x 5 ownership states x 3 lifetimes OK");
    return 0;
}
}

int main(int argc,char** argv){
    if(argc!=3)return 2;
    return s8::pungun::cities::verify(argv[1],argv[2]);
}
