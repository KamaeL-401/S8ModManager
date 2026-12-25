#pragma once
#include "city_expansion.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstring>

namespace s8::pungun::cities::boards {
constexpr int first = 52, capacity = 68;
using Locations = std::array<Signboard, capacity>;

// The mini-map constructor copies 0x60 bytes per pane, then attaches each
// sign by index. Its local table only contains a background and 51 anchors.
struct Row {
    int type;
    Signboard rect;
    std::array<std::byte,76> rest;
};

static_assert(sizeof(Row)==0x60 && offsetof(Row,rect)==4);
using Layout = std::array<Row,capacity+1>;

inline int extend(Layout& dst, const Row* stock, const Locations& points, int size, bool roads) {
    if (size<=first || size>capacity || stock[0].type!=2 || stock[1].type!=0) return 0;

    std::memcpy(dst.data(),stock,first*sizeof(Row));
    for(int id=first;id<size;++id) {
        dst[id]=dst[1];
        dst[id].rect=points[id];
    }

    if(roads) dst[size]=dst[0];
    return size+int(roads);
}

// Interpolate in the live table's coordinate system. Prefer a nearby
// enclosing triangle. Along the coast allow modest extrapolation.
using Vec3 = std::array<float,3>;

struct Placement {
    std::array<int,3> ids{};
    std::array<double,3> weights{};

    Vec3 position(const std::array<Vec3,first>& anchors) const {
        Vec3 v{};
        for(int axis=0;axis<3;++axis)
            for(int j=0;j<3;++j)
                v[axis]+=static_cast<float>(weights[j]*anchors[ids[j]][axis]);
        return v;
    }
};

inline Placement placement(const Locations& points,int id) {
    auto x=[&](int i){return double(points[i][0]-points[id][0]);};
    auto y=[&](int i){return double(points[i][1]-points[id][1]);};
    auto cross=[&](int a,int b){return x(a)*y(b)-x(b)*y(a);};
    auto radius=[&](int a){return x(a)*x(a)+y(a)*y(a);};
    Placement best{};
    double score=1e30;

    for(int a=1;a<first;++a)
        for(int b=a+1;b<first;++b)
            for(int c=b+1;c<first;++c) {
                const double det=cross(a,b)+cross(b,c)+cross(c,a);
                if(std::abs(det)<64) continue;

                const double u=cross(b,c)/det,v=cross(c,a)/det,w=1-u-v;
                const double outside=std::max({0.,-u,-v,-w});
                const double value=radius(a)+radius(b)+radius(c)+50000*outside;
                if(value<score) {
                    best={{a,b,c},{u,v,w}};
                    score=value;
                }
            }

    return best;
}

struct Node {std::uintptr_t city{},next{};};
static_assert(sizeof(Node)==16);

struct Stage {
    // One dummy slot before the first extension for the native cleanup loop.
    std::array<std::uintptr_t,capacity-first+1> pieces{};
    std::array<Node,capacity> nodes{};
    std::array<Vec3,first> anchors{};
    std::array<bool,first> ready{};

    std::uintptr_t slot(int id) {
        return reinterpret_cast<std::uintptr_t>(&pieces[1+id-first]);
    }

    template<class City>
    std::uintptr_t refresh(int size,City city) {
        ready.fill(false);
        std::uintptr_t head=0;

        for(int id=size-1;id>=1;--id) {
            const auto ptr=city(id);
            if(!ptr)continue;

            nodes[id]={ptr,head};
            head=reinterpret_cast<std::uintptr_t>(&nodes[id]);
        }

        return head;
    }
};
} // namespace s8::pungun::cities::boards
