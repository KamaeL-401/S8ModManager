// Run against the installed roads.bin. Compare production A* to reverse
// Dijkstra, paying the entry cost of the forward destination in both cases.
#include "../../src/mods/S8.Pungun.Travel/journey.h"
#include <cstdio>
#include <functional>
#include <limits>
using namespace travel;

static double weight(const Field& f,int cell,double offRoad){
    return f.multiplier(cell)*(f.cost[cell]==1?1.:f.cost[cell]==3?1.5:offRoad);
}

static std::vector<double> dijkstra(const Field& f,int goal,double offRoad){
    std::vector<double> d(f.N,std::numeric_limits<double>::infinity());
    using Entry=std::pair<double,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> queue;
    d[goal]=0;
    queue.emplace(0,goal);

    while(!queue.empty()){
        const auto [paid,k]=queue.top();
        queue.pop();
        if(paid!=d[k])continue;

        const double w=weight(f,k,offRoad);
        for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x){
            const int i=k+x+y*f.W;
            if(!f.open(i)||k==i||std::abs(i%f.W-k%f.W)>1)continue;
            if(x&&y&&(!f.open(k+x)||!f.open(k+y*f.W)))continue;

            const double next=
                paid+(offRoad==0 ? Journey::horizontal(f.xyz[i],f.xyz[k]) : w*distance(f.xyz[i],f.xyz[k]));
            if(next<d[i]){
                d[i]=next;
                queue.emplace(next,i);
            }
        }
    }

    return d;
}

int main(int argc,char** argv){
    if(argc!=3)return 2;

    std::ifstream in(argv[1],std::ios::binary);
    Field f;
    f.load(in);
    std::ofstream out(argv[2]);
    require(out.good() && !f.kind.empty());
    out.precision(10);

    double worst=0;
    for(int to:{66,67,5,57,12,42}){
        int goal=f.gates[to];
        require(f.open(goal));
        const auto optimum=dijkstra(f,goal,2.5);
        const auto alternate=dijkstra(f,goal,1.8);
        const auto shortest=dijkstra(f,goal,0);

        for(int from=1;from<=67;++from){
            if(from==to)continue;

            Journey trip(f,from);
            require(trip.go(goal));
            const auto& path=trip.path;
            const auto original=f.search(trip.at,goal,2.5f);
            const bool changed=path!=original;

            if(changed){
                const auto before=f.measure(trip.actor,original);
                const auto after=f.measure(trip.actor,path);
                require(after.length<=before.length*.90 && after.fare<=before.fare);
            }

            require(path.front()==goal && path.back()==trip.at);
            double score=0,length=0,gridLength=0;
            auto p=trip.actor;

            for(size_t k=path.size();k>0;--k){
                int i=path[k-1];
                auto q=trip.waypoint(path,k-1);
                length+=Journey::horizontal(p,q);
                p=q;
                if(k==path.size())continue;

                int prev=path[k];
                int dx=i%f.W-prev%f.W,dy=i/f.W-prev/f.W;
                require(f.open(i)&&std::abs(dx)<=1&&std::abs(dy)<=1);
                if(dx&&dy)require(f.open(prev+dx)&&f.open(prev+dy*f.W));
                gridLength+=Journey::horizontal(f.xyz[prev],f.xyz[i]);
                score+=weight(f,i,changed?1.8:2.5)*distance(f.xyz[prev],f.xyz[i]);
            }

            const auto best=(changed?alternate:optimum)[trip.at];
            require(best>0 && std::isfinite(best));
            worst=std::max(worst,std::abs(score-best)/best);
            const double quote=trip.route_length(path);
            if(from==40 && to==66)require(length<120 && quote<125);
            if(from==28 && to==67)require(length<23);
            if(to==66 && (from==25 || from==28 || from==29 || from==30))
                require(gridLength<shortest[trip.at]*1.05);

            out<<from<<' '<<to<<' '<<Journey::horizontal(trip.actor,f.xyz[goal])<<' '<<length<<' '<<quote<<' '<<score
                <<' '<<best<<' '<<gridLength<<' '<<shortest[trip.at];
            for(auto it=path.rbegin();it!=path.rend();++it)out<<' '<<*it;
            out<<std::endl;
            double paid=0;
            while(!trip.path.empty())paid+=trip.tick<true>(1.f/60);
            require(trip.gate==to && trip.at==goal && std::abs(quote-paid)<.001);
        }

        std::printf("Gate %d checked from 66 origins. Max relative error %.9g\n",to,worst);
    }

    require(out.good() && worst<.00001);
}
