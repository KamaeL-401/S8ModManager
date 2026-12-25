#pragma once
#include "journey.h"

namespace travel {
// 출발 당시의 소재와 소속. 재야 장수는 force가 0이다.
struct TravelOfficer {
    int id{},home{};
    bool woman{};
    int force{};
    int spyTarget{},issued{},progress{}; // 0..1000 outward, 1000..2000 homeward
    int goal{}; // 자율 여행의 저장된 목적지(도시 모드 S8TravelPlan). 진척은 progress 를 같이 쓴다.

    bool tracked() const {return spyTarget || goal;}

    bool operator==(const TravelOfficer& b) const {
        return id==b.id && home==b.home && woman==b.woman && force==b.force && spyTarget==b.spyTarget &&
            issued==b.issued;
    }
};

// 이웃 도시를 다녀오는 장수. 도시에 머무는 동안은 지도에 보이지 않는다.
struct Traveller {
    static constexpr float pace=.45f; // 주인공에 견준 빠르기
    TravelOfficer who;
    Journey road;
    float wait=0,moving=0;
    unsigned dice;
    bool away=false,fresh=true,halted=false;

    size_t legLength{};

    Traveller(const Field& field,TravelOfficer w,unsigned seed):who(w),
        road(field,w.tracked() && w.progress>=1000 && w.progress<2000 ? (w.spyTarget?w.spyTarget:w.goal) : w.home),
        dice(seed*2654435761u+unsigned(w.id)*40503u){
        road.follow=false;
        away=w.progress>=1000 && (w.spyTarget || (w.goal && w.progress<2000));
    }

    unsigned roll(unsigned sides){
        dice=dice*1664525u+1013904223u;
        return (dice>>16)%sides;
    }

    bool shown() const {return !road.path.empty() && who.id;}

    // 가까운 세 도시 가운데 하나로 떠나거나, 다녀왔으면 집으로 돌아간다.
    int destination(const std::array<bool,68>& cities){
        const Field& f=road.field;
        if(who.spyTarget) return f.gates[away?who.home:who.spyTarget];

        int goal=who.home;
        if(!away && who.goal && who.progress<1000 && cities[who.goal])goal=who.goal; // 저장된 여정을 잇는다
        else if(!away){
            std::array<std::pair<float,int>,3> nearby;
            nearby.fill({1e9f,0});

            for(int i=1;i<int(cities.size());++i){
                if(!cities[i] || i==who.home)continue;
                const std::pair<float,int> next{distance(f.xyz[f.gates[i]],f.xyz[f.gates[who.home]]),i};
                if(next<nearby[2]){
                    nearby[2]=next;
                    std::sort(nearby.begin(),nearby.end());
                }
            }

            goal=nearby[roll(3)].second;
            if(goal){
                who.goal=goal;
                who.progress=0;
            }
        }
        return goal?f.gates[goal]:-1;
    }

    void depart(std::vector<int> path){
        if(path.empty()){
            wait=60;
            return;
        }

        road.path=std::move(path);
        away=!away;
        if(who.tracked())legLength=road.path.size();
        // 저장된 진척이 있으면 그만큼 간 자리에서, 처음 보는 자율 여행이면 이미 길을 가던 중으로 시작한다.
        if(who.tracked() && (who.spyTarget || (who.progress>0 && who.progress<2000))){
            if(std::exchange(fresh,false) && who.progress%1000){
                road.path.resize(std::max<size_t>(1,legLength-(legLength*(who.progress%1000))/1000));
                road.at=road.path.back();
                road.actor=road.field.xyz[road.at];
            }

            return;
        }

        if(std::exchange(fresh,false)){ // 처음 볼 때는 이미 길을 가던 중이다.
            auto& rest=road.path;
            rest.resize(rest.size()-size_t(rest.size()*(roll(90)/100.f)));
            road.at=rest.back();
            road.actor=road.field.xyz[road.at];
        }
    }

    void tick(float dt){
        const bool walking=!halted && !road.path.empty();
        moving=std::clamp(moving+(walking && !road.field.river(road.actor)?dt:-dt)*4,0.f,1.f);
        if(halted)return;

        if(road.path.empty()){
            wait-=dt;
            return;
        }

        road.tick(dt*pace);
        if(who.tracked() && legLength)
            who.progress=int((legLength-road.path.size())*1000/legLength)+(away?0:1000);
        if(road.path.empty()){
            road.gate=0;
            wait=4+float(roll(12));
        }
    }
};
}
