#pragma once
#include "journey.h"

namespace travel {
// 여행할 수 있는 재야 장수(entry.cpp 가 고른다).
struct Wanderer { int id,home; bool woman; };

// 이웃 도시를 다녀오는 장수. 도시에 머무는 동안은 지도에 보이지 않는다.
struct Traveller {
    static constexpr float pace=.45f; // 주인공에 견준 빠르기
    Wanderer who;
    Journey road;
    float wait=0,moving=0;
    unsigned dice;
    bool away=false,fresh=true,halted=false;

    Traveller(const Field& field,Wanderer w,unsigned seed):who(w),road(field,w.home),dice(seed*2654435761u+unsigned(w.id)*40503u){road.follow=false;}
    unsigned roll(unsigned sides){dice=dice*1664525u+1013904223u;return (dice>>16)%sides;}
    bool shown() const {return !road.path.empty() && who.id;}
    // 가까운 세 도시 가운데 하나로 떠나거나, 다녀왔으면 집으로 돌아간다.
    int destination(const std::array<bool,66>& cities){
        const Field& f=road.field;
        int goal=who.home;
        if(!away){
            std::array<std::pair<float,int>,3> nearby;
            nearby.fill({1e9f,0});
            for(int i=1;i<int(cities.size());++i){
                if(!cities[i] || i==who.home)continue;
                const std::pair<float,int> next{distance(f.xyz[f.gates[i]],f.xyz[f.gates[who.home]]),i};
                if(next<nearby[2]){nearby[2]=next;std::sort(nearby.begin(),nearby.end());}
            }
            goal=nearby[roll(3)].second;
        }
        return goal?f.gates[goal]:-1;
    }
    void depart(std::vector<int> path){
        if(path.empty()){wait=60;return;}
        road.path=std::move(path);
        away=!away;
        if(std::exchange(fresh,false)){ // 처음 볼 때는 이미 길을 가던 중이다.
            auto& rest=road.path;
            rest.resize(rest.size()-size_t(rest.size()*(roll(90)/100.f)));
            road.at=rest.back();road.actor=road.field.xyz[road.at];
        }
    }
    void tick(float dt){
        const bool walking=!halted && !road.path.empty();
        moving=std::clamp(moving+(walking && !road.field.river(road.actor)?dt:-dt)*4,0.f,1.f);
        if(halted)return;
        if(road.path.empty()){wait-=dt;return;}
        road.tick(dt*pace);
        if(road.path.empty()){road.gate=0;wait=4+float(roll(12));}
    }
};
}
