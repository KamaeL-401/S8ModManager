#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <queue>
#include <stdexcept>
#include <vector>

namespace travel {
namespace fs = std::filesystem;
struct Point { float x,y,z; };

// 카메라 각: 내려다보는 각(pitch)과 북쪽에서 동쪽으로 돌린 각(yaw)의 사인·코사인.
struct View {
    float viewSin,viewCos,turnSin,turnCos;
    View(float pitch,float yaw):viewSin(std::sin(pitch)),viewCos(std::cos(pitch)),turnSin(std::sin(yaw)),
        turnCos(std::cos(yaw)){}
    float across(Point p) const { return turnCos*p.x-turnSin*p.y; }
    float up(Point p) const { return viewSin*(turnSin*p.x+turnCos*p.y)+viewCos*p.z; }
};

inline float distance(Point a,Point b) {
    return std::hypot(a.x-b.x,a.y-b.y,a.z-b.z);
}

inline Point mix(Point a,Point b,float t) {
    return {std::lerp(a.x,b.x,t),std::lerp(a.y,b.y,t),std::lerp(a.z,b.z,t)};
}

inline void require(bool ok){ if(!ok) throw std::runtime_error("Invalid travel data or graphics context"); }

template<class T> void read(std::istream& f,T* p,size_t n) {
    require(bool(f.read(reinterpret_cast<char*>(p),sizeof(T)*n)));
}

struct Field {
    int W{}, H{}, N{};
    std::array<int,68> gates;
    // Road class and traversability are independent. A ford still requires a boat.
    std::vector<unsigned char> kind;
    std::array<double,4> rate{1.,1.35,1.15,1.8};

    double multiplier(int i) const {return kind.empty()?1.:rate[kind[i]];}
    std::vector<Point> xyz;
    std::vector<unsigned char> cost;

    bool open(int i) const {return i>=0 && i<N && cost[i];}

    void load(std::istream& f){
        unsigned signature;
        read(f,&signature,1);
        const bool typed=signature==0x45373657; // W67E
        require(typed || signature==0x45353657);
        read(f,&W,1);
        read(f,&H,1);
        require(W>1 && H>1 && W<=4096 && H<=4096);
        N=W*H;
        gates.fill(-1);
        read(f,gates.data(),typed?gates.size():66);
        
        xyz.resize(N);
        cost.resize(N);
        std::vector<float> height(N);
        read(f,height.data(),N);
        read(f,cost.data(),N);
        kind.clear();

        if(typed){
            kind.resize(N);
            read(f,kind.data(),N);
            require(*std::max_element(kind.begin(),kind.end())<rate.size());
        }

        for(int i=0;i<N;++i) {
            require(std::isfinite(height[i]) && cost[i]<=3);
            xyz[i]={float(i%W)/3,float(i/W)/3,height[i]};
        }

        for(int i:gates) require(i==-1||open(i));
    }

    int city(int cell) const {
        for(int i=1;i<int(gates.size());++i)if(gates[i]==cell && cell!=-1)return i;
        return 0;
    }

    bool river(Point p) const {
        const int i=int(std::lround(p.y*3))*W+int(std::lround(p.x*3));
        return i>=0 && i<N && cost[i]==3;
    }

    float height(float x,float y) const {
        const int col=int(std::floor(x*3)),row=int(std::floor(y*3));
        if(col<0 || row<0 || col+1>=W || row+1>=H)return -100;

        const int i=row*W+col;
        const float z[]{xyz[i].z,xyz[i+1].z,xyz[i+W].z,xyz[i+W+1].z};
        if(*std::min_element(z,z+4)<=-90)return -100;

        return std::lerp(std::lerp(z[0],z[1],x*3-col),std::lerp(z[2],z[3],x*3-col),y*3-row);
    }

    // 화면에 그린 격자(지도 한 칸) 안에서 설 자리. 길이 지나면 길 위, 아니면 가운데에 가까운 곳이다.
    int square(int cell) const {
        if(!open(cell))return -1;

        const int col=cell%W/3*3,row=cell/W/3*3;
        int best=cell,least=99;

        for(int y=0;y<3;++y)for(int x=0;x<3;++x){
            if(col+x>=W || row+y>=H)continue;
            const int i=(row+y)*W+col+x,away=std::abs(x-1)+std::abs(y-1)+(cost[i]==1?0:9);
            if(open(i) && away<least){
                least=away;
                best=i;
            }
        }

        return best;
    }

    // 화면의 한 점(오른쪽·위쪽 자리)에 보이는 땅을 카메라 쪽에서 지평선 쪽으로 훑는다.
    int pick(const View& v,float across,float up) const {
        const float low=-10,high=60;
        for(float t=(up-high*v.viewCos)/v.viewSin,end=(up-low*v.viewCos)/v.viewSin;t<end;t+=.15f){
            const float x=across*v.turnCos+t*v.turnSin,y=t*v.turnCos-across*v.turnSin,z=height(x,y);
            if(z<=-90 || t*v.viewSin+z*v.viewCos<up)continue;

            const int cell=int(std::lround(y*3))*W+int(std::lround(x*3));
            return open(cell)?cell:-1;
        }

        return -1;
    }

    // 칸을 그대로 밟으면 꺾여 보이므로 앞뒤 칸의 평균 자리를 지난다. 마지막 칸은 제자리다.
    Point waypoint(const std::vector<int>& route,size_t k) const {
        const size_t reach=std::min<size_t>(k,3);
        Point sum{};

        for(size_t i=k-reach;i<=k;++i){
            const Point p=xyz[route[i]];
            sum.x+=p.x;
            sum.y+=p.y;
            sum.z+=p.z;
        }

        const float n=float(reach+1);
        return {sum.x/n,sum.y/n,sum.z/n};
    }

    struct TravelDistance {double length=0, fare=0;};

    TravelDistance measure(Point from,const std::vector<int>& path) const {
        TravelDistance result;
        for(size_t k=path.size();k>0;--k){
            const auto next=waypoint(path,k-1);
            const double step=std::hypot(double(next.x)-from.x,double(next.y)-from.y);
            result.length+=step;
            result.fare+=step*multiplier(path[k-1]);
            from=next;
        }

        return result;
    }

    // Keep road priority. Only reconsider a detour when the alternative is
    // materially shorter and cannot increase the quoted action point fare.
    std::vector<int> route(int start,int goal) const {
        auto main=search(start,goal,2.5f);
        if(main.empty() || start==goal)return main;

        const auto a=xyz[start],b=xyz[goal];
        const double direct=std::hypot(double(b.x)-a.x,double(b.y)-a.y);
        const auto original=measure(a,main);
        if(original.length<direct*1.20)return main;

        auto alternate=search(start,goal,1.8f);
        if(!alternate.empty()){
            const auto shorter=measure(a,alternate);
            if(shorter.length<=original.length*.90 && shorter.fare<=original.fare)
                return alternate;
        }

        return main;
    }

    std::vector<int> search(int start,int goal,float offRoad) const {
        if(!open(start)||!open(goal))return {};

        using Node=std::pair<float,int>;
        std::priority_queue<Node,std::vector<Node>,std::greater<Node>> queue;
        std::vector<float> g(N,1e9f);
        std::vector<int> prev(N,-1);
        auto h=[&](int i){return distance(xyz[i],xyz[goal]);};
        g[start]=0;
        queue.emplace(h(start),start);

        while(!queue.empty()){
            auto [score,i]=queue.top();
            queue.pop();
            if(score>g[i]+h(i))continue;

            if(i==goal){
                std::vector<int> path;
                for(int k=i;k!=-1;k=prev[k])path.push_back(k);
                return path; // next waypoint at the back
            }

            auto visit=[&](int j){
                if(!open(j))return;

                float next=g[i]+distance(xyz[i],xyz[j])*float(multiplier(j))*(cost[j]==1?1.f:cost[j]==3?1.5f:offRoad);
                if(next>=g[j])return;

                prev[j]=i;
                g[j]=next;
                queue.emplace(next+h(j),j);
            };

            for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy){
                if((!dx&&!dy)||i%W+dx<0||i%W+dx>=W)continue;
                if(dx&&dy&&(!open(i+dx)||!open(i+dy*W)))continue;
                visit(i+dx+dy*W);
            }
        }

        return {};
    }
};

struct Journey {
    const Field& field;
    int at;
    Point actor,camera;
    float yaw=3.14159f;
    std::vector<int> path;
    bool follow=true;
    int gate=0; // 막 닿은 성문의 도시

    Journey(const Field& f,int city):field(f),at(f.gates.at(city)),actor(f.xyz.at(at)),camera(actor){}

    bool go(int goal){
        auto next=field.route(at,goal);
        if(next.empty())return false;

        path=std::move(next);
        return true;
    }

    Point waypoint(const std::vector<int>& route,size_t k) const {return field.waypoint(route,k);}
    Point waypoint() const {return waypoint(path,path.size()-1);}
    static double horizontal(Point a,Point b){return std::hypot(double(a.x)-b.x,double(a.y)-b.y);}
    double route_length(const std::vector<int>& route) const {return field.measure(actor,route).fare;}

    template<bool meter=false> double tick(float dt){
        double walked=0;
        float budget=dt*16;

        while(budget>0 && !path.empty()){
            int i=path.back();
            Point goal=waypoint();
            float length=distance(actor,goal);
            if(length>.0001f){
                auto look=field.xyz[path[path.size()>4?path.size()-4:0]];
                float target=std::atan2(look.x-actor.x,look.y-actor.y);
                yaw+=std::remainder(target-yaw,6.283185f)*std::min(1.f,dt*14);
            }

            double left=0;
            if constexpr(meter)left=horizontal(actor,goal);
            if(length>budget){
                actor=mix(actor,goal,budget/length);
                if constexpr(meter)walked+=(left-horizontal(actor,goal))*field.multiplier(i);
                break;
            }

            if constexpr(meter)walked+=left*field.multiplier(i);
            budget-=length;
            actor=goal;
            at=i;
            path.pop_back();
            if(path.empty())gate=field.city(i);
        }

        if(follow)camera=mix(camera,actor,1-std::exp(-dt*10));
        return walked;
    }
};
}

