#include "../../src/mods/S8.Pungun.Travel/journey.h"
#include <cstdio>
int main(int argc,char** argv){
    if(argc!=2)return 2;

    using namespace travel;
    Field field;
    std::ifstream in(argv[1],std::ios::binary);
    field.load(in);

    for(int city:{49,13,14,15,19,32,57}){
        Journey j(field,city);
        require(j.go(field.gates[18]));

        for(size_t i=1;i<j.path.size();++i){
            int a=j.path[i-1],b=j.path[i];
            require(std::abs(a%field.W-b%field.W)<=1 && std::abs(a/field.W-b/field.W)<=1);
        }

        require(!j.go(-1));
        for(int i=0;i<18000&&!j.arrived;++i){
            auto old=j.actor;
            j.tick(1.f/60);
            require(distance(j.actor,old)<.14f && distance(j.camera,j.actor)<1.f);
        }

        require(j.arrived&&j.at==field.gates[18]);
        printf("%d -> 18 OK\n",city);
    }
}
