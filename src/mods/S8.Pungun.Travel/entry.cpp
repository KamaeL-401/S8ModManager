#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <filesystem>
#include <cstdio>
#include <algorithm>
#include <array>
#include <atomic>
#include <functional>
#include <string>
#include <utility>
#include <vector>
#include "arrival_stub.h"
#include "travellers.h"
#include "../../scripting/map_controller.h"
#include "../S8.Pungun.Cities/mid_hook.h"
#include "../S8.Pungun.Cities/city_expansion.h"

namespace travel {
namespace fs=std::filesystem;
using namespace s8::pungun::cities;
MapController prepare(const fs::path&,int,int,int,const std::array<bool,68>&,
    const std::vector<TravelOfficer>&,unsigned);
TravelOfficer meeting_officer();
int reached();
void release_graphics() noexcept;
void offer_distance_fare(double,int);
bool distance_fare_active();
void advance_distance_fare(int,void(*)(int,double));
void farewell(bool);

extern std::atomic<int> talkTo;
extern std::atomic<int> requests;
extern std::atomic<bool> asked,menu;
extern std::atomic<bool> roadEvents;
extern std::atomic<int> roadStop,guardCity;
fs::path root;
uintptr_t base;

template<class T=uintptr_t>T field(uintptr_t ptr,int offset){
    return ptr?*reinterpret_cast<const T*>(ptr+offset):T{};
}

int city(uintptr_t ptr){return field<unsigned char>(ptr,8);}

void log(const char* event,int player=0,int from=0,int to=0) noexcept {
    if(root.empty())return;
    try{
        FILE* f=nullptr;
        if(!_wfopen_s(&f,(root/"travel.log").c_str(),L"ab")){
            fprintf(f,"%s player=%d from=%d to=%d\n",event,player,from,to);
            fclose(f);
        }
    }catch(...){}
}

int location(uintptr_t world,uintptr_t player){
    auto away=field(world,0xf0);
    return city(away?away:field(player,0x20));
}

struct Pending {
    PollControlledMap poll=nullptr;
    uintptr_t task=0,world=0,player=0;
    int from=0,hero=0,table=0;
    uintptr_t phase=0; // 외출할 때 맨 위에 있던 게임 상태

    void (*show)(bool)=nullptr;
    void (*stop)()=nullptr;
    int loads=0;
    bool covered=false;
    int sampledCity=0;
    bool rolling=false, sceneShown=false, gateGuard=false;
    unsigned sampledMonth=0;
    enum Talk {None,Darkening,Talking,Over} talk=None; // 길에서 만난 장수와의 교류

    // 이전 매니저는 종료 시 ReleaseGraphics를 보내지 않는다.
    void cancel() const {
        release_graphics();
        stop();
    }
};

static Pending pending;
constexpr int outing_music=4; // 풍운 bgm.append 의 「맹아」

template<class F> F cities(const char* name){
    auto mod=GetModuleHandleW(L"S8.Pungun.Cities.dll");
    return mod?reinterpret_cast<F>(GetProcAddress(mod,name)):nullptr;
}

void play_music(int track){if(auto play=cities<void(*)(int)>("S8PlayOutingMusic"))play(track);}

int loads(){
    auto count=cities<int(*)()>("S8ScenarioLoads");
    return count?count():0;
}

static bool arriving=false;
static std::atomic<bool> distanceCostHooked=false;
static void (*storeDistance)(double);

struct PaidArrival {uintptr_t world=0,player=0,target=0;int generation=0;};
static PaidArrival paidArrival;

void settle_distance(int cost,double carry){
    if(cost){
        reinterpret_cast<void(*)(uintptr_t,int)>(base+0x16f6290)(pending.player,-cost);
        auto& spent=*reinterpret_cast<unsigned short*>(pending.world+0x5bc4);
        spent=static_cast<unsigned short>(std::min(65535,int(spent)+cost));
    }

    storeDistance(carry);
}

void mark_paid_arrival(const Pending& trip,uintptr_t target){
    if(distance_fare_active())paidArrival={trip.world,trip.player,target,trip.loads};
}

void entry_cost(uintptr_t player,unsigned char action,unsigned char alternate,int fallback){
    const auto ticket=paidArrival;
    const auto world=field(base,0x2e98bc8);
    if(action==24 && ticket.player==player && ticket.world==world && ticket.target &&
       field(world,0xe0)==player && field(world,0xf0)==ticket.target && loads()==ticket.generation){
        paidArrival={};
        return;
    }

    reinterpret_cast<void(*)(uintptr_t,unsigned char,unsigned char,int)>(base+0x175bac0)(player,action,
        alternate,fallback);
}

struct ArrivalRoll {
    uintptr_t world=0,player=0;
    int from=0,to=0,generation=0;
    bool gateGuard=false;
    unsigned month=0;
};

static ArrivalRoll arrivalRoll;
unsigned month(uintptr_t world){return field<unsigned>(world,0x72d0)&0xffffff;}

// 「의뢰」 줄은 게임 원래 부품을 그대로 지도 위로 올린다. 올려 둔 동안은 누를 수 없게 누르는 자리를 줄인다.
struct Raised {
    uintptr_t window=0;
    int layer=0;
    std::vector<std::pair<uintptr_t,std::pair<int,int>>> sizes;
    std::vector<uintptr_t> hidden;
    uintptr_t request=0;
    float at[2]{};
};

static Raised raised;

template<class... A> void method(uintptr_t object,int offset,A... args){
    reinterpret_cast<void(*)(uintptr_t,A...)>(field(field(object,0),offset))(object,args...);
}

uintptr_t city_screen(uintptr_t task){return field(field(field(field(task,0x18),0x130),0x60),0x10);}

// 부품 종류에 따라 없는 칸일 수 있는 주소를 터지지 않게 읽는다.
template<class T=uintptr_t>T peek(uintptr_t ptr){
    T value{};
    return ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(ptr),&value,sizeof(value),nullptr)?value:T{};
}

template<class F> void each_child(uintptr_t part,F&& visit){
    const auto list=field(part,0x68),pool=field(base,0x34c8630);
    if(!list||!pool)return;

    const auto index=peek<unsigned>(list);
    if(index>=field<unsigned>(base,0x34c8660))return;

    for(auto node=field(pool,int(index*8));node;node=field(node,8))
        if(auto child=field(node,0))visit(child);
}

void shrink(uintptr_t part,int depth=0){
    auto size=reinterpret_cast<int*>(part+0x28);
    raised.sizes.push_back({part,{size[0],size[1]}});
    size[0]=size[1]=1;
    if(depth<8)each_child(part,[&](uintptr_t child){shrink(child,depth+1);});
}

// 배치의 그림 뿌리(+0xa0)를 감춘다. 이미 감춰진 것은 건드리지 않는다.
void show(uintptr_t pane,bool visible){reinterpret_cast<void(*)(uintptr_t,bool)>(base+0x1d15bc0)(pane,visible);}

void hide(uintptr_t part,int depth=0){
    const auto pane=field(part,0xa0);
    // 작은 부품은 +0xa0 이 그림 뿌리가 아니다.
    if(peek(pane)==base+0x274c6f8 && !(field<unsigned>(pane,0x104)&0x40)){
        raised.hidden.push_back(pane);
        show(pane,false);
    }

    if(depth<8)each_child(part,[&](uintptr_t child){hide(child,depth+1);});
}

void raise_requests(uintptr_t task){
    requests=0;
    const auto window=field(city_screen(task),0x1f8);
    if(!window||field(window,0)!=base+0x25de950)return;

    raised={window,field<int>(window,0x14)};
    method(window,0x50);
    if(raised.layer<3)method(window,0x80,3);
    method(window,0x48);
    shrink(window);

    // 같은 창의 윗줄 「연의전」은 감추고 「의뢰」만 남긴다.
    const auto romance=field(window,0x1a8);
    if(romance && field(romance,0)==base+0x25dee28)hide(romance);
    const auto request=field(window,0x1b0);
    if(request && field(request,0)==base+0x25df100){
        requests=field<int>(request,0x200);
        // 주인공 판(TitleTravelHud.cs) 아래로 내린다. 왼쪽 끝도 다른 칸과 맞춘다.
        raised.request=request;
        raised.at[0]=field<float>(request,0x20);
        raised.at[1]=field<float>(request,0x24);

        const float to[]{raised.at[0]-3,raised.at[1]+50};
        method(request,0x98,static_cast<const float*>(to));
    }
}

void lower_requests(){
    if(!raised.window)return;

    for(auto pane:raised.hidden)show(pane,true);
    for(auto& [part,size]:raised.sizes){
        reinterpret_cast<int*>(part+0x28)[0]=size.first;
        reinterpret_cast<int*>(part+0x28)[1]=size.second;
    }

    if(raised.request)method(raised.request,0x98,static_cast<const float*>(raised.at));
    method(raised.window,0x50);
    method(raised.window,0x80,raised.layer);
    method(raised.window,0x48);
    raised={};
}

// 게임의 의뢰 목록 창을 지도 위에 연다. 창을 닫아야 돌아온다.
// 원래 도시의 의뢰 목록 상태(0x1a)가 하는 일이라 그 상태가 쓰는 칸만 채워 넘긴다.
void open_requests(uintptr_t task,uintptr_t player){
    uintptr_t state[8]{};
    state[3]=field(task,0x18);
    state[4]=player;
    state[5]=2;
    lower_requests();
    log("requests");
    reinterpret_cast<void(*)(uintptr_t*)>(base+0x1830c00)(state);
    log("requests-closed");
    raise_requests(task);
    asked=false;
}

// 상단 단추(상관도·일람·환경설정 등)는 게임이 매 프레임 눌린 표시를 보고 연다. 그동안 지도는 멈추고,
// 화면이 다 어두워지면 지도 판을 감췄다가 돌아올 때 다시 편다.
uintptr_t phase(){
    const auto count=field(base,0x2e99220);
    return count?field(field(base,0x2e99230),int(count*8-8)):0;
}

// 화면을 어둡게 하거나 밝힌다(게임의 화면 전환과 같은 부름).
void fade(bool bright){
    const auto state=reinterpret_cast<uintptr_t(*)()>(base+0xf740)();
    reinterpret_cast<void(*)(uintptr_t)>(base+0x1d0f360)(state);
    reinterpret_cast<void(*)(uintptr_t)>(base+0x1d0f2d0)(state);
    const auto screen=field(state,0),level=screen+0x1c0;
    reinterpret_cast<void(*)(uintptr_t,int,uintptr_t)>(base+(bright?0x16291f0:0x1629440))(screen,500,level);

    const bool busy=field<int>(level,0)!=0;
    *reinterpret_cast<int*>(state+8)=bright?(busy?2:3):!busy;
}

int darkness(){return field<int>(reinterpret_cast<uintptr_t(*)()>(base+0xf740)(),8);}

// 원본 신분 표(TitleTravelHud.RoleNames). 군주·도독·태수·군사와 방랑군은 직책을 유지한다.
constexpr int regularOfficerRole=7,freeOfficerRole=10,last_officer=4000;
constexpr size_t maxTravelOfficers=64;
uintptr_t officer(uintptr_t world,int id){return field(world,0x21bdf0+id*8);}

TravelOfficer travel_officer(uintptr_t world,uintptr_t person,int id){
    if(!person || !reinterpret_cast<bool(*)(uintptr_t)>(field(field(person,0),0x48))(person))return {};

    const int role=reinterpret_cast<unsigned char(*)(uintptr_t)>(base+0x17126c0)(person);
    const auto home=field(person,0x20);
    if(!home || (role!=freeOfficerRole && role!=regularOfficerRole))return {};

    int forceId=0;
    if(role==regularOfficerRole){
        const auto force=field(person,0x18),district=field(home,0x90);
        if(!force || field(district,0x10)!=force || field(home,0x98)==person ||
           field(district,0x20)==person || field(force,0xc0)==person)return {};

        // 확정 내정·단련 명령(work_research_tab.inl)과 장수 이동 제한(ai_movable).
        if(field<unsigned char>(person,0x351) || field<unsigned char>(person,0x352) ||
           field<unsigned char>(person,0x370))return {};

        // 원본 17A81EC의 예약 장수 8자리. AI 전속 판정 전체(17A8010)를 쓰면
        // 17A55C0에서 주인공 소속 도시의 동료까지 개인 여행을 못 하게 된다.
        for(int slot=0;slot<8;++slot)
            if(field(world,0x1ecf60+slot*8)==person)return {};
        forceId=field<unsigned char>(force,8);
        if(!forceId)return {};
    }

    return {id,city(home),field<unsigned char>(person,0x81)==2,forceId};
}

std::vector<TravelOfficer> travel_roster(uintptr_t world,uintptr_t player,const std::array<bool,68>& cities,
    unsigned seed){
    std::vector<std::pair<unsigned,TravelOfficer>> found;
    const auto trip=travel::cities<int(*)(int,int*,int*,int*)>("S8SpyTrip");
    const auto plan=travel::cities<int(*)(int,int,int*,int*)>("S8TravelPlan");

    for(int id=1;id<=5200;++id){
        const auto person=officer(world,id);
        if(!person)continue;

        int origin=0,issued=0,progress=0;
        const int target=trip?trip(id,&origin,&issued,&progress):0;
        if(target>0 && target<int(cities.size()) && cities[target] && origin>0 && origin<int(cities.size()) &&
            cities[origin]){
            TravelOfficer spy{id,origin,field<unsigned char>(person,0x81)==2,
                field<unsigned char>(field(person,0x18),8),target,issued,progress};
            found.push_back({unsigned(id),spy});
            continue;
        }

        if(person==player || id>last_officer)continue;

        auto candidate=travel_officer(world,person,id);
        if(candidate.home<=0 || candidate.home>=int(cities.size()) || !cities[candidate.home])continue;

        // 이번 달 이미 떠난 여정이 있으면 이어 그리고, 명단에서도 먼저 뽑아 같은 사람이 계속 보이게 한다.
        int goal=0,walked=0;
        const bool planned=
            plan && plan(id,candidate.home,&goal,&walked) && goal>0 && goal<int(cities.size()) && cities[goal];
        if(planned){
            candidate.goal=goal;
            candidate.progress=walked;
            log("plan-resumed",id,goal,walked);
        }

        found.push_back({planned?unsigned(id):0x10000u+((unsigned(id)*2654435761u)^(seed*40503u))%0xffff0000u,
            candidate});
    }

    std::sort(found.begin(),found.end(),[](const auto& a,const auto& b){
        if(bool(a.second.spyTarget)!=bool(b.second.spyTarget))return a.second.spyTarget!=0;
        return a.first<b.first;
    });
    std::vector<TravelOfficer> chosen;
    for(size_t i=0;i<std::min(found.size(),maxTravelOfficers);++i)chosen.push_back(found[i].second);

    return chosen;
}

bool same_traveller(uintptr_t person,int id){
    const auto planned=meeting_officer();
    return planned.id==id && id>0 && travel_officer(pending.world,person,id)==planned;
}

// 도시 화면의 정보 줄·의뢰 창·조작 안내. 교류 화면에도 같은 줄이 있어 원본도 교류 동안 감춘다.
void show_city_info(uintptr_t task,bool visible){
    reinterpret_cast<void(*)(uintptr_t,bool)>(base+0x15783d0)(city_screen(task),visible);
}

// 게임의 교류 화면을 지도 위에 올린다. 어두운 화면에서 부르면 게임이 스스로 밝히고, 마치면 어둡게 하고 돌아온다.
void open_talk(){
    const int id=talkTo.load();
    const auto person=officer(pending.world,id);
    const auto personal=pending.phase;
    const bool eligible=same_traveller(person,id);

    if(!eligible || !personal || strncmp(reinterpret_cast<const char*>(personal+0x71),"UserPersonalPhaseGameState",26)){
        log("talk-unavailable",pending.hero,pending.from,talkTo.load());
        fade(true);
        pending.talk=Pending::None;
        farewell(!eligible);

        return;
    }

    lower_requests();
    show_city_info(pending.task,false);
    pending.show(false);
    pending.covered=true;
    pending.talk=Pending::Talking;
    log("talk",pending.hero,pending.from,talkTo.load());

    // 교류를 마치면 게임이 개인 활동 상태의 이 값을 바꿔 놓는다. 외출 중이던 값으로 돌린다.
    const auto mode=field(personal,0x478)+8;
    const int before=*reinterpret_cast<int*>(mode);
    struct Pair {uintptr_t partner,player;unsigned char visit;} pair{person,pending.player,0};

    std::function<void(uintptr_t)> ended=[mode,before](const uintptr_t&){
        if(pending.talk!=Pending::Talking || loads()!=pending.loads)return;
        *reinterpret_cast<int*>(mode)=before;
        pending.talk=Pending::Over;
    };

    const auto manager=reinterpret_cast<uintptr_t(*)()>(base+0xf0b0)();
    reinterpret_cast<void(*)(uintptr_t,const char*,const Pair*,std::function<void(uintptr_t)>)>(base+0x5c2770)
        (manager,"CommunicatePhaseGameState",&pair,std::move(ended));
}

void menus(Registers&) noexcept {
    if(!pending.poll)return;

    if(loads()!=pending.loads){ // 외출 중에 저장을 불러왔다. 도시 화면의 부품도 이미 없다.
        const auto a=pending;
        pending={};
        raised={};
        asked=menu=false;
        roadStop=0;
        talkTo=0;
        log("abandoned");
        a.cancel();

        return;
    }

    if(asked || pending.rolling)return;

    const auto bar=field(base,0x2e99460);
    const bool open=field<unsigned>(bar,0x4c)||field<unsigned char>(bar,0x4a)||phase()!=pending.phase||
        pending.talk==Pending::Talking;
    if(open!=menu.exchange(open))log(open?"menu":"menu-closed");
    const bool covered=open && (pending.covered || darkness()==4);
    if(covered==pending.covered)return;

    pending.covered=covered;
    log(covered?"menu-covered":"menu-uncovered");
    if(!covered && pending.talk==Pending::Over)show_city_info(pending.task,true);
    if(covered)lower_requests();
    else raise_requests(pending.task);
    pending.show(!covered);

    if(!covered && pending.talk==Pending::Over){
        pending.talk=Pending::None;
        log("talk-over",pending.hero,pending.from,talkTo.load());
        const int id=talkTo.load();
        farewell(!same_traveller(officer(pending.world,id),id));
        play_music(outing_music);
        fade(true);
    }
}

bool ready(uintptr_t world,uintptr_t player){
    return player&&player==field(world,0xe0)&&!field<unsigned char>(world,0x1ed59e);
}

using DrawEvents=int(*)(unsigned char,unsigned char,int);
using PlayEvent=void(*)(unsigned short,bool);
static DrawEvents drawEvents;
static PlayEvent playEvent;

static void (*clearEventContext)(uintptr_t);
static void (*cityInfo)(uintptr_t,bool)=show_city_info;
static int (*roadFadeState)()=darkness;
static void (*roadFade)(bool)=fade;

constexpr unsigned short gateGuardEvent=350;
// Set only around the native timing-6 candidate selection. Nested event draws
// during a scene use the original dispatcher.
static thread_local bool selectingRoad=false;

void road_scene(unsigned short id,bool mode){
    if(!pending.sceneShown){
        pending.sceneShown=true;
        lower_requests();
        cityInfo(pending.task,false);
        pending.show(false);
    }

    log("road-event",pending.hero,pending.sampledCity,id);
    playEvent(id,mode);
}

void road_event(unsigned short id,bool mode){
    if(!selectingRoad || !pending.rolling){
        playEvent(id,mode);
        return;
    }

    if(id==gateGuardEvent){
        pending.gateGuard=true;
        return;
    }

    selectingRoad=false;
    road_scene(id,mode);
    selectingRoad=pending.rolling;
}

int arrival_events(unsigned char timing,unsigned char mode,int arg){
    const auto ticket=std::exchange(arrivalRoll,ArrivalRoll{});
    const auto world=field(base,0x2e98bc8),ctx=field(base,0x2ea65b8);
    if(timing==6 && ticket.world && world==ticket.world && loads()==ticket.generation &&
       month(world)==ticket.month && field(world,0xe0)==ticket.player && location(world,ticket.player)==ticket.from &&
       field<unsigned char>(ctx,0x124)==ticket.to){
        if(ticket.gateGuard)
            playEvent(gateGuardEvent,true);
        return ticket.gateGuard;
    }

    return drawEvents(timing,mode,arg);
}

bool same_outing(const Pending& a){
    return pending.task==a.task && loads()==a.loads && field(base,0x2e98bc8)==a.world &&
        field(a.task,0x40)==a.player && field<int>(a.task,0x50)==6 &&
        field(a.world,0xe0)==a.player && location(a.world,a.player)==a.from;
}

void road_encounter(int to){
    const auto a=pending;
    const auto ctx=field(base,0x2ea65b8);
    if(!ctx || !same_outing(a) || !ready(a.world,a.player) || city(field(a.world,a.table+to*8))!=to){
        guardCity=0; // 미룬 문지기는 입성할 때 나온다.
        roadStop=0;
        return;
    }

    const bool atGate=a.gateGuard && a.sampledCity==to; // 길에서 뽑힌 문지기가 기다리는 성문에 닿았다.
    pending.rolling=true;
    pending.sceneShown=false;
    pending.sampledCity=to;
    pending.sampledMonth=month(a.world);
    clearEventContext(ctx+0x110);
    *reinterpret_cast<unsigned char*>(ctx+0x124)=static_cast<unsigned char>(to);

    if(atGate){
        pending.gateGuard=false;
        road_scene(gateGuardEvent,true);
    }else{
        selectingRoad=true;
        drawEvents(6,0,0);
        selectingRoad=false;
    }

    // A native scene can yield to the system menu or even reload the game.
    if(pending.task!=a.task)return;

    if(loads()!=a.loads || field(base,0x2e98bc8)!=a.world){
        pending={};
        raised={};
        asked=menu=false;
        roadStop=0;
        a.cancel();

        return;
    }

    if(field(base,0x2ea65b8)==ctx)clearEventContext(ctx+0x110);
    if(pending.sceneShown && phase()==a.phase)cityInfo(a.task,true);
    if(!same_outing(a) || phase()!=a.phase || month(a.world)!=pending.sampledMonth){
        if(phase()==a.phase)lower_requests();
        else raised={};
        if(field<int>(a.task,0x50)==6)*reinterpret_cast<int*>(a.task+0x50)=2;
        pending={};
        roadStop=0;
        a.cancel();
        play_music(-1);

        return;
    }

    // Some stock scenes hand the move back to the game (world +1ed59e).
    // Let its normal post-event branch resolve the target immediately.
    if(field<unsigned char>(a.world,0x1ed59e)){
        lower_requests();
        arrivalRoll={a.world,a.player,a.from,to,a.loads,pending.gateGuard,pending.sampledMonth};
        mark_paid_arrival(a,field(a.world,a.table+to*8));
        pending={};
        roadStop=0;
        a.cancel();
        play_music(-1);
        *reinterpret_cast<uintptr_t*>(a.task+0x48)=field(a.world,a.table+to*8);
        arriving=true;
        *reinterpret_cast<int*>(a.task+0x50)=3;

        return;
    }

    if(pending.sceneShown){
        raise_requests(a.task);
        a.show(true);

        // The stock scene may leave the global screen black for its caller.
        // The outing replaces that caller's city transition with this map.
        const int state=roadFadeState();
        if(state==0 || state==1 || state==4)roadFade(true);
    }

    log(atGate?"road-guard-finished":pending.gateGuard?"road-guard-deferred":"road-draw-finished",a.hero,a.from,to);
    guardCity=pending.gateGuard?to:0;
    pending.rolling=false;
    roadStop=0;
}

// 외출 상태로 들어설 때 원본은 도시 화면을 감춘다. 지도를 띄울 때는 감추지 않은 채로 덮는다.
void opening(Registers& r) noexcept {
    if(ready(field(base,0x2e98bc8),field(r.rdi,0x40)))*reinterpret_cast<unsigned char*>(r.rdi+0x56)=1;
}

// 외출 상태의 단계: 5 는 행선지 고르기, 3 은 도시로 들어감, 2 는 있던 도시로 돌아감, 6 은 외출 지도.
// 지도는 성문에 들어설 때만 끝난다. 주인공의 자리는 여기서 직접 쓰지 않는다.
void depart(Registers& r) noexcept {
    auto task=r.rcx;
    auto& state=*reinterpret_cast<int*>(task+0x50);
    if(pending.poll){
        if(pending.rolling)return;

        const int code=pending.poll();
        if(!code){
            if(storeDistance && task==pending.task && state==6 && same_outing(pending))
                advance_distance_fare(field<unsigned char>(pending.player,0xee),settle_distance);
            if(asked && task==pending.task && state==6)open_requests(task,pending.player);
            else if(const int to=roadStop.load();to && task==pending.task && state==6 && !menu && !asked)
                road_encounter(to);
            else if(talkTo.load() && task==pending.task && state==6 && !menu && !asked){
                if(pending.talk==Pending::None || darkness()==2 || darkness()==3){
                    pending.talk=Pending::Darkening;
                    fade(false);
                }
                else if(pending.talk==Pending::Darkening && darkness()==4)open_talk();
            }

            return;
        }

        auto a=pending;
        pending={};
        release_graphics();
        play_music(-1);

        if(task==a.task && state==6){
            lower_requests();
            const int to=reached();
            const auto target=to?field(a.world,a.table+to*8):0;
            const bool ok=code==1 && field(base,0x2e98bc8)==a.world && field(task,0x40)==a.player &&
                field(a.world,0xe0)==a.player && location(a.world,a.player)==a.from && city(target)==to && to;
            log(ok?"enter":"cancel",a.hero,a.from,to);

            if(ok && to!=a.from){
                mark_paid_arrival(a,target);
                if(a.sampledCity==to)
                    arrivalRoll={a.world,a.player,a.from,to,a.loads,a.gateGuard,a.sampledMonth};
                *reinterpret_cast<uintptr_t*>(task+0x48)=target;
                arriving=true;
                state=3;
            }else state=2;

            return;
        }

        raised={};
    }

    if(state!=5)return;

    paidArrival={};
    arrivalRoll={};
    const auto world=field(base,0x2e98bc8),player=field(task,0x40);
    if(!ready(world,player))return;

    *reinterpret_cast<unsigned char*>(task+0x56)=0;
    state=2;
    const int from=location(world,player),hero=field<unsigned short>(player,8),home=city(field(player,0x20));
    const int table=field<int>(base,0xcde46),end=field<int>(base,0x164ed3e);
    const auto room=int64_t(end)-table;

    if(table<=0||room<52*8||room>68*8){
        log("city-table",hero,from);
        return;
    }

    try{
        std::array<bool,68> cities{};
        for(int i=1;i*8<room;++i)cities[i]=city(field(world,table+i*8))==i;
        const int model=fs::exists(root/"travel"/(std::to_string(hero)+".mesh"))?hero:
            field<unsigned char>(player,0x81)==2?9002:9001; // 일기토 모델이 없으면 남자·여자 공용 모델
        auto manager=GetModuleHandleW(L"xinput1_4.dll");
        auto start=reinterpret_cast<StartControlledMap>(GetProcAddress(manager,"S8StartControlledMapV3"));
        auto poll=reinterpret_cast<PollControlledMap>(GetProcAddress(manager,"S8PollControlledMap"));
        auto visible=reinterpret_cast<void(*)(bool)>(GetProcAddress(manager,"S8ShowControlledMap"));
        auto stop=reinterpret_cast<void(*)()>(GetProcAddress(manager,"S8StopControlledMap"));

        if(!start||!poll||!visible||!stop){
            log("missing-map-api");
            return;
        }

        log("depart",hero,from,home);
        asked=menu=false;
        const auto roster=travel_roster(world,player,cities,month(world));
        const int serving=int(std::count_if(roster.begin(),roster.end(),[](const auto& who){return who.force!=0;}));
        log("travel-roster",hero,int(roster.size())-serving,serving);

        auto controller=prepare(root/"travel",from,model,home,cities,roster,month(world)*64u+unsigned(loads()));
        if(distanceCostHooked){
            const auto read=travel::cities<double(*)()>("S8TravelDistanceRemainder");
            storeDistance=travel::cities<void(*)(double)>("S8StoreTravelDistance");
            if(read && storeDistance)offer_distance_fare(read(),field<unsigned char>(player,0xee));
        }

        if(!start(from,hero,&controller)){
            release_graphics();
            log("canvas-failed");
            return;
        }

        pending={poll,task,world,player,from,hero,table,phase(),visible,stop,loads()};
        state=6;
        raise_requests(task);
        play_music(outing_music);
    }catch(...){log("travel-error",hero,from);}
}

void entered(Registers& r) noexcept {
    paidArrival={};
    arrivalRoll={};
    auto world=field(base,0x2e98bc8), player=field(world,0xe0);
    if(player&&field(r.rbx,0x40)==player)
        log("original-move-returned",field<unsigned short>(player,8),city(field(player,0x20)),location(world,player));
}

// Only these calls are redirected. On an unsupported site the existing
// travel map continues using the game's entrance draw.
struct Call {int site,original; uintptr_t replacement;};

template<size_t N> bool redirect_calls(const Call (&sites)[N]){
    for(const auto& call:sites){
        int offset;
        memcpy(&offset,reinterpret_cast<void*>(base+call.site+1),4);
        if(field<unsigned char>(base,call.site)!=0xe8 || call.site+5+offset!=call.original)return false;
    }

    auto stub=allocate_near(base,16*std::size(sites));
    if(!stub)return false;

    for(const auto& call:sites){
        const auto delta=reinterpret_cast<intptr_t>(stub)-intptr_t(base+call.site+5);
        if(delta!=int32_t(delta))return false;

        stub[0]=0x48;
        stub[1]=0xb8;
        memcpy(stub+2,&call.replacement,8);
        stub[10]=0xff;
        stub[11]=0xe0;
        FlushInstructionCache(GetCurrentProcess(),stub,12);

        const auto offset=int32_t(delta);
        if(!write_code(base+call.site+1,&offset,sizeof(offset)))return false;

        stub+=16;
    }

    return true;
}

bool install_road_events(){
    drawEvents=reinterpret_cast<DrawEvents>(base+0x1b8b120);
    playEvent=reinterpret_cast<PlayEvent>(base+0x1b8e720);
    clearEventContext=reinterpret_cast<void(*)(uintptr_t)>(base+0x1bcc0a0);

    return redirect_calls({
        {0x1b8b595,0x1b8e720,reinterpret_cast<uintptr_t>(&road_event)},
        {0x1b8b866,0x1b8e720,reinterpret_cast<uintptr_t>(&road_event)},
        {0x181b0d6,0x1b8b120,reinterpret_cast<uintptr_t>(&arrival_events)}
    });
}

// 성문 「외출」(명령 0x5A)은 행동 0x18 이다. 행동 자료 +0x20~+0x24 가 신분별 허용이고(0x17A8660),
// 재야(신분 10)의 칸 +0x24 만 0 이라 재야 성문에 외출 단추가 없다.
// 저장을 불러오면 자료가 새로 만들어져 0 으로 돌아가므로 계속 지켜보며 다시 켠다.
DWORD WINAPI allow_unaffiliated_outing(void*){
    constexpr int outingAction=0x18;
    for(;;){
        const auto game=*reinterpret_cast<uintptr_t*>(base+0x2e98bc8);
        if(game){
            const auto action=*reinterpret_cast<uint8_t**>(game+0x5469e0+outingAction*8);
            if(action && action[8]==outingAction && !action[0x24]){
                action[0x24]=1;
                log("unaffiliated-outing-allowed");
            }
        }

        Sleep(100);
    }
}

DWORD WINAPI install(void* self){
    try{
        wchar_t path[MAX_PATH]{};
        GetModuleFileNameW(static_cast<HMODULE>(self),path,MAX_PATH);
        root=fs::path(path).parent_path();
        auto game=GetModuleHandleW(L"SAN8RPK.exe");
        if(!game)return 0;

        // Desktop launch of the disposable copy may inherit a different working directory.
        GetModuleFileNameW(game,path,MAX_PATH);
        const auto dir=fs::path(path).parent_path();
        if(dir.parent_path().filename()==L"scheme-battle-test" &&
           !fs::exists(L"0010_PK/scenario001.bin") && fs::exists(dir/L"0010_PK/scenario001.bin"))
            SetCurrentDirectoryW(dir.c_str());
        base=reinterpret_cast<uintptr_t>(game);

        auto nt=reinterpret_cast<IMAGE_NT_HEADERS*>(base+reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
        if(nt->OptionalHeader.SizeOfImage!=0x440f000||nt->FileHeader.TimeDateStamp!=0x69a67ed1)return 0;

        constexpr unsigned char before[]={0xe8,0x6c,0xf5,0x7e,0xfe};
        // 실행 파일은 조각마다 따로 풀린다. 뒤쪽 조각의 훅 자리까지 풀려야 한다.
        constexpr unsigned char later[]{0xe8,0x6f,0xe5,0xff,0xff};

        for(int i=0;i<6000;++i){
            if(!memcmp(reinterpret_cast<void*>(base+0x182719f),before,sizeof(before)) &&
               !memcmp(reinterpret_cast<void*>(base+0x1bdda9c),later,sizeof(later)) &&
               code_unpacked(base+0x182719f))break;
            Sleep(20);
        }

        MidHook accept,after,open,system;
        if(memcmp(reinterpret_cast<void*>(base+0x182719f),before,sizeof(before))||
           !prepare_mid_hook(base,0x1827416,{0x48,0x8b,0xf9,0x8b,0x49,0x50},depart,accept)||
           !prepare_mid_hook(base,0x1bdda9c,{0xe8,0x6f,0xe5,0xff,0xff},menus,system)||
           !prepare_mid_hook(base,0x1827907,{0x48,0x8b,1,0xff,0x50,0x48},opening,open)||
           memcmp(reinterpret_cast<void*>(base+0x1576f97),"\xba\x0e\0\0\0",5)||
           memcmp(reinterpret_cast<void*>(base+0x1607891),"\x0f\x84\x2e\x01\0\0",6)||
           !prepare_mid_hook(base,0x18271cc,{0x48,0x8b,0x53,0x18,0x48,0x8b,0x82,0x30,1,0,0},entered,after)){
            log("unsupported-build");
            return 0;
        }

        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN|GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                               reinterpret_cast<LPCWSTR>(self),&pinned))return 0;

        const auto arrival=arrival_stub(base,reinterpret_cast<uintptr_t>(&arriving));
        auto stub=allocate_near(base,arrival.size());
        if(!stub)return 0;

        memcpy(stub,arrival.data(),arrival.size());
        FlushInstructionCache(GetCurrentProcess(),stub,arrival.size());
        const int jump=int(reinterpret_cast<intptr_t>(stub)-intptr_t(base+0x18271a4));
        unsigned char call[5]{0xe8};
        memcpy(call+1,&jump,4);

        // 다른 도시의 성문에는 「외출」과 「귀환」이 함께 나온다. 귀환은 외출 지도에서 하므로 단추를 만들지 않는다.
        const unsigned char skip[]{0x90,0xe9};
        // 다른 도시의 「귀환」도 외출 상태(13)로 나온다(원래는 곧바로 집으로 보내는 14).
        const unsigned char outing=13;
        bool ok=write_code(base+0x182719f,call,5)&&write_code(base+0x1576f98,&outing,1)&&
            write_code(base+0x1607891,skip,2)&&
                write_code(system.site,system.patch.data(),system.patch.size())&&
                write_code(open.site,open.patch.data(),open.patch.size())&&
                write_code(after.site,after.patch.data(),after.patch.size())&&
                write_code(accept.site,accept.patch.data(),accept.patch.size());
        if(ok){
            roadEvents=install_road_events();
            distanceCostHooked=redirect_calls({{0x181b13e,0x175bac0,reinterpret_cast<uintptr_t>(&entry_cost)}});
            log(roadEvents?"road-events-ready":"road-events-unavailable");
        }

        log(ok?"ready":"install-error");
        // 외출 행선지를 모으는 0x181FF60 은 신분 10(재야)이면 곧바로 빈 목록을 돌려준다.
        constexpr unsigned char unaffiliatedSkip[]{0x0f,0x84,0x31,0x05,0,0};
        constexpr unsigned char sixNops[]{0x66,0x0f,0x1f,0x44,0,0};
        if(ok && !memcmp(reinterpret_cast<void*>(base+0x181ffcf),unaffiliatedSkip,sizeof(unaffiliatedSkip))){
            ok=write_code(base+0x181ffcf,sixNops,sizeof(sixNops));
            log(ok?"unaffiliated-destinations-allowed":"install-error");
        }

        if(ok){
            if(auto watcher=CreateThread(nullptr,0,allow_unaffiliated_outing,nullptr,0,nullptr))CloseHandle(watcher);
        }
    }catch(...){log("install-error");}

    return 0;
}
}

BOOL WINAPI DllMain(HMODULE self,DWORD why,void*){
    if(why==DLL_PROCESS_ATTACH){
        auto worker=CreateThread(nullptr,0,travel::install,self,0,nullptr);
        if(!worker)return FALSE;
        CloseHandle(worker);
    }

    return TRUE;
}

