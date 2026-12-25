// Exercise the actual map and outing-task callbacks with a scripted native
// event draw. No game process, GPU, save, or random seed is needed.
#include "../../src/mods/S8.Pungun.Travel/entry.cpp"
#include <cassert>

namespace {
using namespace travel;
std::vector<unsigned char> module(0x2ea6600),worldData(0x1ed600),playerData(256),
    taskData(256),contextData(512),originData(16),targetData(16);
uintptr_t ptr(auto& data){return reinterpret_cast<uintptr_t>(data.data());}

template<class T> void put(uintptr_t addr,int offset,T value){
    memcpy(reinterpret_cast<void*>(addr+offset),&value,sizeof(value));
}

int selected,draws,clears,hidden,shown,result,screenState,brightens;
enum class Outcome {Normal,MonthChange,GameMove};
Outcome outcome;
bool closed,infoHidden;
std::vector<int> played;

void run(const fs::path& assets,int event,Outcome effect=Outcome::Normal,int afterScene=4){
    const auto world=ptr(worldData),player=ptr(playerData),task=ptr(taskData),ctx=ptr(contextData);
    selected=event;
    outcome=effect;
    closed=false;
    draws=clears=hidden=shown=result=brightens=0;
    screenState=afterScene;
    played.clear();
    base=ptr(module);
    put(base,0x2e98bc8,world);
    put(base,0x2ea65b8,ctx);
    put(world,0xe0,player);
    put(player,0x20,ptr(originData));
    put(world,0x1ed59e,static_cast<unsigned char>(0));
    put(ptr(originData),8,49);
    put(ptr(targetData),8,18);

    constexpr int table=0x1000;
    put(world,table+18*8,ptr(targetData));
    put(task,0x40,player);
    put(task,0x50,6);
    pending={};
    pending.poll=[](){return result;};

    pending.show=[](bool visible){
        if(visible)++shown;
    else ++hidden;
    };

    roadFadeState=[](){return screenState;};
    roadFade=[](bool bright){
        assert(bright && shown==1 && !infoHidden && pending.rolling && roadStop==18);
        ++brightens;
        screenState=3;
    };

    pending.stop=[](){closed=true;};
    pending.task=task;
    pending.world=world;
    pending.player=player;
    pending.from=49;
    pending.table=table;
    cityInfo=[](uintptr_t,bool visible){infoHidden=!visible;};

    clearEventContext=[](uintptr_t scene){
        assert(scene==ptr(contextData)+0x110);
        ++clears;
    };

    drawEvents=[](unsigned char timing,unsigned char mode,int arg){
        assert(timing==6 && mode==0 && arg==0);
        assert(field<unsigned char>(ptr(contextData),0x124)==18);
        ++draws;
        if(selected)road_event(static_cast<unsigned short>(selected),true);

        return int(selected!=0);
    };

    playEvent=[](unsigned short id,bool mode){
        assert(mode);
        if(pending.rolling)assert(hidden==1 && shown==0 && roadStop==18 && infoHidden);
        played.push_back(id);
        if(pending.rolling && outcome==Outcome::MonthChange)++worldData[0x72d2];
        if(pending.rolling && outcome==Outcome::GameMove)worldData[0x1ed59e]=1;
    };

    std::array<bool,68> cities{};
    cities[49]=cities[18]=true;
    auto map=prepare(assets,49,565,49,cities,{},1);
    roadEvents=true;

    float m[32]{};
    const auto go=[&](){assert(map.command(SelectCity,18) && map.answer(true));};
    go();
    for(int i=0;i<20;++i)map.frame(m,.05f,960,540,0,false);
    assert(!roadStop && map.command(Stop,0));
    go();

    bool stopped=false,guarded=false;
    Registers regs{};
    regs.rcx=task;

    for(int i=0;i<4000;++i){
        int state=map.frame(m,.05f,960,540,0,false);
        if(roadStop && stopped){ // 성문에 닿으면 입성을 묻기 전에 문지기가 한 번 나온다.
            assert(event==gateGuardEvent && !guarded && state==0 && roadStop==18 && played.empty());
            depart(regs);
            assert(!roadStop && !guardCity && draws==1 && played.size()==1 && hidden==1 && shown==1 && !infoHidden);
            guarded=true;
            continue;
        }

        if(roadStop){
            assert(!stopped && roadStop==18 && map.command(GameWindow,0));
            const float x=m[24],y=m[25];
            for(int j=0;j<4;++j)assert(map.frame(m,.1f,960,540,0,false)==0);
            assert(x==m[24] && y==m[25] && !map.command(Stop,0));
            depart(regs);

            if(outcome!=Outcome::Normal){
                assert(closed && !roadStop && !pending.poll && draws==1 && shown==0 && !brightens);
                if(outcome==Outcome::GameMove){
                    assert(field<int>(task,0x50)==3 && field(task,0x48)==ptr(targetData));
                    arrival_events(6,0,0);
                    assert(draws==1 && played.size()==1);
                }else assert(field<int>(task,0x50)==2 && !arrivalRoll.to);

                return;
            }

            assert(!roadStop && draws==1 && clears==2 && map.command(Walking,0));
            assert(location(world,player)==49 && field<int>(task,0x50)==6);
            const int roadScene=event!=0 && event!=gateGuardEvent ? 1 : 0;
            assert(played.size()==size_t(roadScene) && shown==roadScene && hidden==roadScene);
            stopped=true;
            go(); // Reconfirming the same route must not grant another draw.
        }

        if(state==2)break;
    }

    assert(guarded==(event==gateGuardEvent) && !infoHidden);
    assert(brightens==int(event!=0 && (afterScene==0 || afterScene==1 || afterScene==4)));
    assert(stopped && reached()==18 && map.command(Enter,0));
    result=1;
    depart(regs);
    assert(field<int>(task,0x50)==3 && field(task,0x48)==ptr(targetData));
    assert(arrivalRoll.to==18 && !arrivalRoll.gateGuard);
    arrival_events(6,0,0);
    assert(draws==1 && played.size()==size_t(event!=0));
    if(event)assert(played.front()==event);
    assert(!arrivalRoll.to);
    arrival_events(6,0,0); // A subsequent ordinary outing still draws normally.
    assert(draws==2);
}
}

int wmain(int argc,wchar_t** argv){
    if(argc!=2)return 2;

    for(int event:{0,38,39,52,53,133,134,135,350})run(argv[1],event);
    run(argv[1],38,Outcome::MonthChange);
    run(argv[1],38,Outcome::GameMove);
    for(int state:{0,1,2,3,5})run(argv[1],38,Outcome::Normal,state);
    puts("16 road/arrival scenarios passed (stock event selection and playback mocked)");
}
