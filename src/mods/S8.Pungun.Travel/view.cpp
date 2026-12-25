#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <d3d11.h>
#include <wrl/client.h>
#include <atomic>
#include <future>
#include <memory>
#include <mutex>
#include <map>
#include <cstdio>
#include <utility>
#include "travellers.h"
#include "../../scripting/map_controller.h"

namespace travel {
using Microsoft::WRL::ComPtr;
void log(const char*,int,int,int) noexcept;
std::atomic<bool> roadEvents{false};
std::atomic<int> roadStop{0}; // Published by frame; serviced on the outing task.
std::atomic<int> guardCity{0}; // 문지기가 기다리는 성문의 도시
std::atomic<int> talkTo{0}; // 길에서 만난 장수. entry.cpp 가 교류 화면을 열고 닫는다.
constexpr int mens=9001,womens=9002; // 공용 기수 모델
constexpr double distancePerPoint=24.;

static int fare(double carry,double length){return int((carry+length)/distancePerPoint);}
constexpr float rushFactor=24; // 건녕→낙양(321)이 약 1초
// 화면 안의 여행자를 그리는 자리. 카메라 상수를 저마다 한 벌씩 갖고 주인공의 자리만 바꿔 넣는다.
struct Extra { int model; ComPtr<ID3D11Buffer> constants; };

struct SceneGraphics {
    std::array<Extra,6> extras{{{mens},{mens},{mens},{mens},{womens},{womens}}};
    ComPtr<ID3D11DeviceContext> immediate;
};

struct Scene {
    Field field;
    std::unique_ptr<Journey> rider;
    fs::path root;
    int hero,home=0,at=0; // 집 도시, 지금 서 있는 성문의 도시
    std::array<bool,68> cities{};
    float matrix[12]{};
    bool entering=false,paused=false;
    float aspect=16.f/9;
    float minSpan=10,span=19,seconds=0,gallop=0,moving=0;
    // 휠 버튼으로 바꾸는 방향과 각도. 처음 방향(약 37도)은 성의 두 면이 함께 보인다.
    float yaw=.6435f,yawGoal=.6435f,tilt=0,pressed=0,dragged=0;
    int lastX=0,lastY=0;
    bool turning=false;
    int destination=-1;
    bool fareAvailable=false,metered=false,freeReturn=false;
    bool rush=false; // 이동 연출 생략: 남은 길을 같은 걸음으로 빨리 감는다(요금·길 위 사건·성문은 그대로).
    int points=0,hudChange=0;
    double carry=0,remaining=0,stepLength=0;
    float stepTime=0;
    std::vector<int> quotedPath;
    bool quoted=false,quotedFree=false;
    double quotedLength=0;
    std::vector<Traveller> travellers;
    std::future<std::vector<int>> route; // 길 찾기가 오래 걸려(약 20ms) 뒤에서 한 사람씩 한다.
    size_t planning=0;
    unsigned era=0; // 여행 일정이 이어지는 동안(같은 달, 같은 저장)은 같은 값이다.
    int chosen=-1,meeting=-1; // 지도에서 고른 여행자, 만나러 가는 여행자
    SceneGraphics graphics;
    int origin=0, roadCity=0;
    size_t halfway=0;
    bool sampled=false;
    std::vector<Point> border; // 다닐 수 있는 땅을 둘러싼 볼록한 윤곽(시계 반대 방향)

    // 당기면 전장처럼 낮게, 물러나면 지도처럼 높게 내려다본다.
    float closeZoom() const { return std::clamp((10-span)/5.5f,0.f,1.f); }
    float focusOffset() const { return .1f+.19f*closeZoom(); }

    float basePitch() const {
        const float closeness=std::clamp(std::log(160/span)/std::log(16.f),0.f,1.f);
        return std::lerp(1.0f,.50f,closeness)-.10f*closeZoom();
    }

    float pitch() const { return std::clamp(basePitch()+tilt,.40f,1.35f); }

    void tiltBy(float delta) {
        // 확대 중 한계에 닿아도 반대 방향 입력에 즉시 반응한다.
        const float base=basePitch();
        tilt=std::clamp(pitch()+delta,.40f,1.35f)-base;
    }

    View view() const {return {pitch(),yaw};}
    bool drawn=false;
};

constexpr int ship=9999; // 배 모델의 파일 번호(tools/wind-travel/rider.py)
static std::mutex lock;
// 입성·취소 때 그리기 참조를 놓는다. ExitProcess 직행 시 DLL 소멸자에서 D3D를 부르지 않는다(#42).
static auto& scene=*new std::unique_ptr<Scene>;

// 입성 판정과 다음 외출에는 도착지와 여행 일정이 필요하다. 그리기 참조만 떼어 잠금을 놓은 뒤 해제한다.
void release_graphics() noexcept {
    SceneGraphics retired;
    std::lock_guard guard(lock);
    if(scene)retired=std::move(scene->graphics);
}

static ComPtr<ID3D11ShaderResourceView> texture(ID3D11Device* device,UINT key,const wchar_t* kind) {
    wchar_t name[32]{};
    swprintf_s(name,L"%08x%s.bc",key,kind);
    std::ifstream input(scene->root/name,std::ios::binary);
    UINT header[4];
    read(input,header,4);

    const auto [width,height,mips,format]=header;
    const bool packed=format==71 || format==77 || format==80 || format==98;
    require((packed || format==87 || format==28) && width && height && width<=8192 && height<=8192 && mips && mips<=14);
    std::vector<std::vector<unsigned char>> bytes(mips);
    std::vector<D3D11_SUBRESOURCE_DATA> levels(mips);

    for(UINT i=0;i<mips;++i){
        UINT w=std::max(1u,width>>i),h=std::max(1u,height>>i);
        UINT pitch=packed?((w+3)/4)*(format==71 || format==80?8:16):w*4;
        bytes[i].resize(size_t(pitch)*(packed?(h+3)/4:h));
        read(input,bytes[i].data(),bytes[i].size());
        levels[i]={bytes[i].data(),pitch,0};
    }

    D3D11_TEXTURE2D_DESC desc{};
    desc.Width=width;
    desc.Height=height;
    desc.MipLevels=mips;
    desc.ArraySize=1;
    desc.Format=static_cast<DXGI_FORMAT>(format);
    desc.SampleDesc.Count=1;
    desc.Usage=D3D11_USAGE_IMMUTABLE;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;

    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> view;
    require(SUCCEEDED(device->CreateTexture2D(&desc,levels.data(),&texture)));
    require(SUCCEEDED(device->CreateShaderResourceView(texture.Get(),nullptr,&view)));

    return view;
}

// who: 이 모델로 그릴 사람마다의 카메라 상수
static void mesh(ID3D11DeviceContext* ctx,int id,const std::vector<ID3D11Buffer*>& who){
    std::ifstream file(scene->root/(std::to_string(id)+".mesh"),std::ios::binary);
    UINT header[7];
    read(file,header,7);
    const auto [signature,n,t,count,bones,running,standing]=header;
    require(signature==0x33413853 && bones && bones<4096 && running && running<1024 && standing && standing<1024 &&
        n>0&&n<500000&&t>0&&t<3000000&&t%3==0 && count && count<1024);

    struct Draw {UINT first, length, material;};
    std::vector<Draw> draws(count);
    read(file,draws.data(),draws.size());
    std::vector<std::array<float,8>> vertices(n);
    std::vector<UINT> indices(t);
    read(file,vertices.data(),vertices.size());
    read(file,indices.data(),t);

    std::vector<std::array<std::uint16_t,8>> skin(n);
    std::vector<std::array<float,12>> poses(size_t(bones)*(running+standing));
    read(file,skin.data(),n);
    read(file,poses.data(),poses.size());
    require(*std::max_element(indices.begin(),indices.end())<n);
    for(const auto& v:skin)require(std::all_of(v.begin(),v.begin()+4,[&](auto b){return b<bones;}));

    ComPtr<ID3D11Device> device;
    ctx->GetDevice(&device);

    auto buffer=[&](const void* data,UINT size,UINT bind){
        D3D11_BUFFER_DESC desc{size,D3D11_USAGE_IMMUTABLE,bind};
        D3D11_SUBRESOURCE_DATA initial{data};
        ComPtr<ID3D11Buffer> b;
        require(SUCCEEDED(device->CreateBuffer(&desc,&initial,&b)));

        return b;
    };

    auto vb=buffer(vertices.data(),n*32,D3D11_BIND_VERTEX_BUFFER);
    auto ib=buffer(indices.data(),t*4,D3D11_BIND_INDEX_BUFFER);

    auto table=[&](const void* data,UINT size,DXGI_FORMAT format,UINT texel){
        auto b=buffer(data,size,D3D11_BIND_SHADER_RESOURCE);
        D3D11_SHADER_RESOURCE_VIEW_DESC desc{};
        desc.Format=format;
        desc.ViewDimension=D3D11_SRV_DIMENSION_BUFFER;
        desc.Buffer.NumElements=size/texel;

        ComPtr<ID3D11ShaderResourceView> view;
        require(SUCCEEDED(device->CreateShaderResourceView(b.Get(),&desc,&view)));
        return view;
    };

    auto poseView=table(poses.data(),UINT(poses.size()*48),DXGI_FORMAT_R32G32B32A32_FLOAT,16);
    auto skinView=table(skin.data(),n*16,DXGI_FORMAT_R16G16B16A16_UINT,8);
    ID3D11ShaderResourceView* rig[]{poseView.Get(),skinView.Get()};
    ctx->VSSetShaderResources(5,2,rig);

    UINT stride=32,offset=0;
    ctx->IASetVertexBuffers(0,1,vb.GetAddressOf(),&stride,&offset);
    ctx->IASetIndexBuffer(ib.Get(),DXGI_FORMAT_R32_UINT,0);
    const float actorType[4]={id==ship?3.f:id?2.f:1.f,float(bones),float(running),float(standing)};
    auto kind=buffer(actorType,sizeof(actorType),D3D11_BIND_CONSTANT_BUFFER);
    ctx->VSSetConstantBuffers(2,1,kind.GetAddressOf());
    ctx->PSSetConstantBuffers(2,1,kind.GetAddressOf());

    // 색, 굴곡, 반사색과 거칠기, 그늘
    std::map<UINT,std::array<ComPtr<ID3D11ShaderResourceView>,4>> materials;
    for(const auto& draw:draws) {
        require(draw.first<=t && draw.length<=t-draw.first && draw.length%3==0);
        auto& maps=materials[draw.material];
        ID3D11ShaderResourceView* views[4];

        for(int i=0;i<4;++i){
            constexpr const wchar_t* kinds[]{L"",L"n",L"r",L"o"};
            if(!maps[i])maps[i]=texture(device.Get(),draw.material,kinds[i]);
            views[i]=maps[i].Get();
        }

        ctx->PSSetShaderResources(0,4,views);
        for(auto constants:who){
            ctx->VSSetConstantBuffers(0,1,&constants);
            ctx->DrawIndexedInstanced(draw.length,1,draw.first,0,0);
        }
    }
}

static bool record(ID3D11DeviceContext* ctx) noexcept {
    try{
        std::lock_guard guard(lock);
        // 망토와 치마는 겉감·안감이 같은 자리에 겹쳐 있어 뒷면을 빼야 얼룩지지 않는다.
        ComPtr<ID3D11Device> device;
        ctx->GetDevice(&device);
        ComPtr<ID3D11RasterizerState> before,single;
        ctx->RSGetState(&before);

        D3D11_RASTERIZER_DESC desc{D3D11_FILL_SOLID,D3D11_CULL_FRONT};
        desc.DepthClipEnable=TRUE;
        require(SUCCEEDED(device->CreateRasterizerState(&desc,&single)));
        ctx->RSSetState(single.Get());

        ComPtr<ID3D11Buffer> camera;
        ctx->VSGetConstantBuffers(0,1,&camera);

        // 모든 모델을 기록하기 전에 실패해도 장면에 부분적으로 만든 버퍼가 남지 않게 한다.
        SceneGraphics graphics;
        device->GetImmediateContext(&graphics.immediate);
        std::vector<ID3D11Buffer*> all{camera.Get()};
        std::map<int,std::vector<ID3D11Buffer*>> riders{{scene->hero,{camera.Get()}}};

        for(auto& extra:graphics.extras){
            const float nobody[32]{};
            const D3D11_BUFFER_DESC size{sizeof(nobody),D3D11_USAGE_DEFAULT,D3D11_BIND_CONSTANT_BUFFER};
            const D3D11_SUBRESOURCE_DATA initial{nobody};
            require(SUCCEEDED(device->CreateBuffer(&size,&initial,&extra.constants)));
            all.push_back(extra.constants.Get());
            riders[extra.model].push_back(extra.constants.Get());
        }

        mesh(ctx,0,all);
        for(const auto& [model,who]:riders)mesh(ctx,model,who);
        mesh(ctx,ship,all);
        ctx->VSSetConstantBuffers(0,1,camera.GetAddressOf());
        ctx->RSSetState(before.Get());
        scene->graphics=std::move(graphics);

        return true;
    }catch(...){return false;}
}

// 휠 버튼: 누른 채 끌면 방향과 각도가 돌고, 짧게 누르면 90도 돈다.
static void turn(Scene& s,bool held,int x,int y,float dt) {
    if(held && !s.turning){s.pressed=s.dragged=0;}
    else if(held){
        const int dx=x-s.lastX,dy=y-s.lastY;
        s.pressed+=dt;
        s.dragged+=std::hypot(float(dx),float(dy));
        if(s.dragged>8){
            s.yaw-=dx*.005f;
            s.yawGoal=s.yaw;
            s.tiltBy(dy*.003f); // 끝까지 기울었으면 더 쌓지 않는다.
        }
    }else if(s.turning && s.dragged<=8 && s.pressed<.4f)s.yawGoal+=1.570796f;

    s.turning=held;
    s.lastX=x;
    s.lastY=y;
    s.yaw+=(s.yawGoal-s.yaw)*(1-std::exp(-dt*9));

    const float remaining=s.yawGoal-s.yaw;
    s.yaw=std::remainder(s.yaw,6.283185307f);
    s.yawGoal=s.yaw+remaining;
}

static bool screen(const Scene& s,Point p,int* x,int* y) {
    const float* m=s.matrix;
    *x=int(960*(1+m[0]*p.x+m[1]*p.y+m[2]*p.z+m[3]));
    *y=int(540*(1-m[4]*p.x-m[5]*p.y-m[6]*p.z-m[7]));

    return *x>-100 && *x<2020 && *y>-100 && *y<1180;
}

// 성이나 그 아래 이름표를 누르면 그 도시의 성문으로 간다.
static int city_at(const Scene& s,int x,int y) {
    const float castle=std::max(34.f,2.4f*1920/s.span);
    int best=0;
    float nearest=1e9f;

    for(int i=1,cx,cy;i<int(s.cities.size());++i){
        if(!s.cities[i] || !screen(s,s.field.xyz[s.field.gates[i]],&cx,&cy))continue;

        const float away=std::hypot(float(x-cx),float(y-cy)*(16.f/9)/s.aspect);
        const bool label=std::abs(x-cx)<46 && y-cy>=30 && y-cy<66;
        if((away<castle || label) && away<nearest){
            nearest=away;
            best=i;
        }
    }

    return best;
}

static int traveller_at(const Scene& s,int x,int y) {
    int best=-1;
    float nearest=std::max(26.f,1.2f*1920/s.span);

    for(size_t i=0;i<s.travellers.size();++i){
        if(s.travellers[i].who.spyTarget)continue; // a dispatched officer is occupied

        Point p=s.travellers[i].road.actor;
        p.z+=.8f;
        int tx,ty;
        if(!s.travellers[i].shown() || !screen(s,p,&tx,&ty))continue;

        const float away=std::hypot(float(x-tx),float(y-ty)*(16.f/9)/s.aspect);
        if(away<nearest){
            nearest=away;
            best=int(i);
        }
    }

    return best;
}

static void part(Scene& s){
    for(int i:{s.chosen,s.meeting})if(i>=0)s.travellers[i].halted=false;
    s.chosen=s.meeting=-1;
}

static bool pick(int x,int y) noexcept {
    std::lock_guard guard(lock);
    auto& s=*scene;
    if(!s.drawn || s.destination>=0 || roadStop.load() || talkTo.load())return false;

    if(const int found=traveller_at(s,x,y);found>=0){
        s.chosen=found;
        s.travellers[found].halted=true; // 부르면 그 자리에서 기다린다.
        s.destination=s.travellers[found].road.at;
        log("selected-traveller",s.hero,s.at,s.travellers[found].who.id);

        return true;
    }

    if(const int city=city_at(s,x,y)){
        s.destination=s.field.gates[city];
        log("selected-city",s.hero,s.at,city);
        return true;
    }

    const auto& camera=s.rider->camera;
    const View v=s.view();
    const float across=v.across(camera)+(x-960)*s.span/1920;
    const float up=v.up(camera)+(540*(1+s.focusOffset())-y)*s.span/(1080*s.aspect);
    const int cell=s.field.square(s.field.pick(v,across,up));
    if(!s.field.open(cell))return false;

    s.destination=cell;
    log("selected",s.hero,s.rider->at,s.destination);
    return true;
}

static bool answer(bool yes) noexcept {
    try {
        std::lock_guard guard(lock);
        auto& s=*scene;
        const int dest=s.destination;
        s.destination=-1;
        if(dest<0)return false;

        const int chosen=std::exchange(s.chosen,-1);
        const bool quoted=std::exchange(s.quoted,false);
        if(!yes){
            if(chosen>=0 && chosen!=s.meeting)s.travellers[chosen].halted=false;
            log("declined",s.hero,s.rider->at,dest);
            return true;
        }

        if(s.metered && (!quoted || (!s.quotedFree && fare(s.carry,s.quotedLength)>s.points))){
            if(chosen>=0 && chosen!=s.meeting)s.travellers[chosen].halted=false;
            return false;
        }

        const bool ok=quoted || s.rider->go(dest);
        if(quoted){
            s.rider->path=std::move(s.quotedPath);
            s.freeReturn=s.quotedFree;
            s.remaining=s.quotedLength;
            s.stepTime=0;
        }

        if(chosen!=s.meeting)part(s);
        if(chosen>=0){
            s.travellers[chosen].halted=ok;
            if(ok){
                s.meeting=chosen;
                auto& path=s.rider->path; // 말 한 마리만큼 떨어져 선다.
                if(!quoted)path.erase(path.begin(),path.begin()+std::min<size_t>(path.size(),5));
            }
        }

        if(ok){
            s.rider->follow=true;
            s.at=0;
            s.rush=false;
            const int city=chosen<0?s.field.city(dest):0;
            s.roadCity=city && s.cities[city] && city!=s.origin ? city : 0;
            s.halfway=s.rider->path.size()/2;
        }

        log(ok?"move":"blocked",s.hero,s.rider->at,dest);
        return ok;
    } catch(...) {return false;}
}

// 맡은 의뢰 수와, 게임의 의뢰 목록을 열어 달라는 부탁(목록을 닫으면 entry.cpp 가 거둔다).
std::atomic<int> requests{0};
std::atomic<bool> asked{false};
std::atomic<bool> menu{false}; // 상단 단추로 연 게임 화면이 떠 있다.

void offer_distance_fare(double carry,int points){
    std::lock_guard guard(lock);
    scene->fareAvailable=carry>=0 && carry<distancePerPoint;
    scene->carry=carry;
    scene->points=points;
}

bool distance_fare_active(){
    std::lock_guard guard(lock);
    return scene && scene->metered;
}

// Elapsed time comes from rendering. Position, AP and save carry advance
// together on the game thread, including the final step before a gate/event.
void advance_distance_fare(int points,void (*settle)(int,double)){
    std::lock_guard guard(lock);
    auto& s=*scene;
    if(!s.metered)return;

    if(s.points!=points && !s.hudChange)s.hudChange=1;
    s.points=points;
    const float dt=std::exchange(s.stepTime,0.f);
    if(!dt || s.rider->path.empty() || s.destination>=0 || s.paused || asked || menu || roadStop || talkTo)return;

    if(!s.freeReturn && fare(s.carry,s.remaining)>points){
        s.rider->path.clear();
        part(s);
        s.hudChange=2;

        return;
    }

    const double walked=s.rider->tick<true>(s.rush?dt*rushFactor:dt);
    s.stepLength+=walked;
    s.remaining=std::max(0.,s.remaining-walked);
    if(s.freeReturn || walked<=0)return;

    const int cost=fare(s.carry,walked);
    s.carry=(s.carry+walked)-cost*distancePerPoint;
    settle(cost,s.carry);
    s.points-=cost;
    if(cost)s.hudChange=1;
}

static int command(int kind,int value) noexcept {
    if(kind==ReleaseGraphics){
        release_graphics();
        return 1;
    }

    std::lock_guard guard(lock);
    auto& s=*scene;
    const bool known=value>0 && value<int(s.cities.size()) && s.cities[value];
    if(kind==SetMapAspect){
        s.aspect=float(value>>16)/(value&0xffff);
        return 1;
    }

    if(kind==SetUltraZoom){
        s.minSpan=value?4.5f:10.f;
        return 1;
    }

    if(kind==EnableDistanceFare){
        s.metered=s.fareAvailable;
        return s.metered;
    }

    if(kind==FareHudChange)return std::exchange(s.hudChange,0);

    if(kind==QuoteDistanceFare){
        if(!s.metered || s.destination<0)return 0;
        try{
            s.quotedPath=s.field.route(s.rider->at,s.destination);
            s.quoted=!s.quotedPath.empty();
            if(!s.quoted)return 0;

            if(s.chosen>=0)
                s.quotedPath.erase(s.quotedPath.begin(),s.quotedPath.begin()+std::min<size_t>(5,s.quotedPath.size()));
            s.quotedLength=s.rider->route_length(s.quotedPath);
            s.quotedFree=s.chosen<0 && s.field.city(s.destination)==s.home;
            s.points=value;

            return 1+(s.quotedFree?0:fare(s.carry,s.quotedLength));
        }catch(...){
            s.quoted=false;
            return 0;
        }
    }

    if(roadStop.load() || talkTo.load())return kind==GameWindow;

    switch(kind){
    case SelectCity:
        if(known)s.destination=s.field.gates[value];
        return known;
    case HomeCity: return s.home;
    case GateCity: return s.destination>=0 ? s.field.city(s.destination) : s.at;
    case Stop:
        s.rider->path.clear();
        part(s);
        s.rush=false;
        return 1;
    case Rush:
        s.rush=!s.rider->path.empty();
        return s.rush;
    case Enter:
        s.entering=s.at>0;
        return s.entering;
    case Pause:
        s.paused=value!=0;
        return 1;
    case HasCity: return known;
    case Walking: return !s.rider->path.empty();
    case Requests:
        if(requests>0)asked=true;
        return requests;
    case GameWindow: return asked || menu;
    case Follow:
        s.rider->follow=true;
        return 1;
    case TravellerId: return value>=0 && value<int(s.travellers.size()) ? s.travellers[value].who.id : 0;
    case ChosenId: return s.chosen>=0 ? s.travellers[s.chosen].who.id : 0;
    }

    return 0;
}

// 관문 여덟 곳과 명승지가 선 자리. 순서는 TitleTravel.cs 의 TravelSpots 와 같다.
constexpr Point spots[]{{297.5f,411.2f,0.6f},{291.1f,372.9f,0.9f},{279.3f,371.2f,1.0f},{246.2f,367.4f,3.8f},
    {226.5f,357.6f,4.3f},{167.5f,346.8f,3.2f},{143.0f,333.2f,6.4f},{114.7f,302.0f,4.2f},
    {348.3f,386.0f,3.3f},{322.0f,368.5f,2.7f},{216.1f,375.0f,2.1f},{284.0f,472.0f,7.2f},{277.0f,445.0f,5.2f},
    {242.5f,331.5f,3.5f},{265.0f,230.0f,1.1f},{385.0f,258.0f,5.2f},{353.2f,204.5f,1.9f},{89.0f,296.6f,10.3f},
    {62.5f,288.0f,8.9f},{130.0f,175.0f,4.8f},{167.5f,402.3f,6.1f}};

static bool place(int what,int* x,int* y) noexcept {
    std::lock_guard guard(lock);
    const auto& s=*scene;
    if(!s.drawn)return false;

    if(what==MovingPlace){
        *x=*y=0;
        return !s.rider->path.empty();
    }

    Point p=s.rider->actor;
    if(what==RiderPlace)p.z+=1.7f; // 말 탄 장수의 머리 위
    if(what==TargetPlace){
        const int cell=s.destination>=0 ? s.destination : s.rider->path.empty() ? -1 : s.rider->path.front();
        if(cell<0)return false;
        p=s.field.xyz[cell];
    }else if(what>=FirstTravellerPlace){
        const size_t i=what-FirstTravellerPlace;
        if(i>=s.travellers.size() || !s.travellers[i].shown() || s.span>90)return false;

        p=s.travellers[i].road.actor;
        p.z+=1.7f;
    }else if(what>=FirstSpotPlace){
        if(what-FirstSpotPlace>=int(std::size(spots)))return false;
        p=spots[what-FirstSpotPlace];
    }else if(what>=100){
        if(what-100>=int(s.cities.size()) || !s.cities[what-100])return false;
        p=s.field.xyz[s.field.gates[what-100]];
    }

    if(what==MiniPlace){ // 화면 오른쪽 아래 작은 지도 안(tools/wind-travel/ui.py 의 범위, TitleTravel.cs 의 자리)
        *x=1576+int(300*(p.x-25)/450);
        *y=1010-int(300*(p.y-75)/450);
        return true;
    }

    return screen(s,p,x,y);
}

static std::vector<Point> outline(const Field& f){
    std::vector<Point> points,out;
    for(int y=0;y<f.H;++y){ // 줄마다 양끝이면 넉넉하다.
        int first=0,last=f.W-1;
        while(first<f.W && !f.open(y*f.W+first))++first;
        if(first==f.W)continue;

        while(!f.open(y*f.W+last))--last;
        points.push_back(f.xyz[y*f.W+first]);
        points.push_back(f.xyz[y*f.W+last]);
    }

    std::sort(points.begin(),points.end(),[](Point a,Point b){return a.x!=b.x?a.x<b.x:a.y<b.y;});
    const auto chain=[&](auto begin,auto end){
        const size_t start=out.size();
        for(auto p=begin;p!=end;++p){
            while(out.size()>=start+2){
                const Point a=out[out.size()-2],b=out.back();
                if((b.x-a.x)*(p->y-a.y)-(b.y-a.y)*(p->x-a.x)>0)break;
                out.pop_back();
            }

            out.push_back(*p);
        }

        out.pop_back();
    };

    chain(points.begin(),points.end());
    chain(points.rbegin(),points.rend());
    return out;
}

// 윤곽 밖이면 가장 가까운 윤곽 위의 자리로 옮긴다.
static void enclose(const std::vector<Point>& border,Point& c){
    float least=1e18f;
    bool outside=false;
    Point best=c;

    for(size_t i=0;i<border.size();++i){
        const Point a=border[i],b=border[(i+1)%border.size()];
        const float dx=b.x-a.x,dy=b.y-a.y;
        outside|=dx*(c.y-a.y)-dy*(c.x-a.x)<0;
        const float t=std::clamp(((c.x-a.x)*dx+(c.y-a.y)*dy)/(dx*dx+dy*dy),0.f,1.f);
        const float x=a.x+t*dx-c.x,y=a.y+t*dy-c.y;

        if(x*x+y*y<least){
            least=x*x+y*y;
            best.x=c.x+x;
            best.y=c.y+y;
        }
    }

    if(outside)c=best;
}

// 카메라를 다닐 수 있는 땅의 윤곽 안에 두고, 화면에 지도 밖이 비치지 않게 한다.
static void confine(Scene& s){
    constexpr float border=4;
    auto& c=s.rider->camera;
    const auto& hero=s.rider->actor;
    enclose(s.border,c);

    const View v=s.view();
    const float across=s.span/2,half=s.span/(2*s.aspect),slope=v.viewCos/v.viewSin;
    const float ahead=(1+s.focusOffset())*half/v.viewSin+std::max(0.f,c.z)*slope,
        behind=(1-s.focusOffset())*half/v.viewSin;
    const float side[]{std::abs(v.turnCos)*across,std::abs(v.turnSin)*across},front[]{v.turnSin,v.turnCos};
    const float end[]{s.field.xyz.back().x,s.field.xyz.back().y};
    float* at[]{&c.x,&c.y};

    for(int i=0;i<2;++i){
        const float a=front[i]*ahead,b=-front[i]*behind;
        const float first=border+side[i]-std::min(a,b),last=end[i]-border-side[i]-std::max(a,b);
        *at[i]=first<last?std::clamp(*at[i],first,last):(first+last)/2;
    }

    // 지도 끝에 붙은 주인공이 화면에서 벗어나면 다시 들어올 때까지 당겨 본다.
    const bool seen=
        std::abs(v.across(hero)-v.across(c))<.9f*across && std::abs(v.up(hero)-v.up(c)-s.focusOffset()*half)<.9f*half;
    if(s.rider->follow && !seen && s.span>10){
        s.span=std::max(10.f,s.span*.97f);
        c.x=hero.x;
        c.y=hero.y;
        confine(s);
    }
}

// 주인공에게 가까운 여행자부터 남녀 자리에 나눠 그린다. m 은 주인공의 카메라 상수다.
static void show_travellers(Scene& s,const float* m){
    if(!s.graphics.immediate)return;

    std::vector<std::pair<float,size_t>> nearby;
    for(size_t i=0;i<s.travellers.size();++i){
        int x,y;
        if(s.travellers[i].shown() && s.span<70 && screen(s,s.travellers[i].road.actor,&x,&y))
            nearby.push_back({std::hypot(float(x-960),float(y-540)),i});
    }

    std::sort(nearby.begin(),nearby.end());
    for(auto& extra:s.graphics.extras){
        float own[32]{};
        const auto found=std::find_if(nearby.begin(),nearby.end(),[&](const auto& n){
            return s.travellers[n.second].who.woman==(extra.model==womens);
        });
        if(found!=nearby.end()){
            const auto& t=s.travellers[found->second];
            const Point p=t.road.actor;
            std::copy_n(m,32,own);
            own[19]=s.field.river(p)?1.f:0.f;
            own[24]=p.x;
            own[25]=p.y;
            own[26]=p.z+.015f;
            own[27]=t.road.yaw;

            const float phase=float(t.who.id%40);
            own[28]=std::fmod(s.seconds*24+phase,1800.f);
            own[29]=s.seconds*15+phase;
            own[30]=t.moving;
            nearby.erase(found);
        }

        s.graphics.immediate->UpdateSubresource(extra.constants.Get(),0,nullptr,own,0,0);
    }
}

static int frame(float* m,float dt,int x,int y,int wheel,bool active) noexcept {
    try{
        std::lock_guard guard(lock);
        auto& s=*scene;
        Journey& j=*s.rider;
        dt=std::clamp(dt,0.f,.10f);
        s.seconds+=dt;
        m[23]=s.seconds;

        int event=0;
        if(s.destination<0 && !s.paused && !asked && !menu && !roadStop.load() && !talkTo.load()) {
            s.span=std::clamp(s.span*std::pow(.85f,wheel/120.f),s.minSpan,160.f);
            if(wheel)s.tiltBy(0);
            if(!active)s.turning=false;
            turn(s,active && (GetAsyncKeyState(VK_MBUTTON)&0x8000),x,y,dt);

            if(active && !s.turning){
                const auto held=[](int key){return (GetAsyncKeyState(key)&0x8000)!=0;};
                const float dx=float((held('D')||x>=1900)-(held('A')||x<20));
                const float dy=float((held('W')||y<18)-(held('S')||y>=1062));
                if(dx || dy){
                    j.follow=false;
                    const float step=dt*s.span*.85f/std::hypot(dx,dy);
                    const View v=s.view();
                    const float right=dx*step,ahead=dy*step/v.viewSin;
                    j.camera.x+=right*v.turnCos+ahead*v.turnSin;
                    j.camera.y+=ahead*v.turnCos-right*v.turnSin;
                }

                if(held(VK_SPACE))j.follow=true;
            }

            static const auto storeSpy=reinterpret_cast<void(*)(int,int,int,int)>(
                GetProcAddress(GetModuleHandleW(L"S8.Pungun.Cities.dll"),"S8SpyTravelled"));
            static const auto storePlan=reinterpret_cast<void(*)(int,int,int,int)>(
                GetProcAddress(GetModuleHandleW(L"S8.Pungun.Cities.dll"),"S8TravelPlanned"));

            for(auto& t:s.travellers){
                const int before=t.who.progress,goal=t.who.goal;
                t.tick(dt);
                if(t.who.spyTarget && storeSpy && before!=t.who.progress)
                    storeSpy(t.who.id,t.who.issued,t.who.spyTarget,t.who.progress);
                else if(!t.who.spyTarget && t.who.goal && t.who.id && storePlan && (before!=t.who.progress || goal==0))
                    storePlan(t.who.id,t.who.home,t.who.goal,t.who.progress);
            }

            if(s.route.valid() && s.route.wait_for(std::chrono::seconds(0))==std::future_status::ready)
                s.travellers[s.planning].depart(s.route.get());
            for(size_t i=0;i<s.travellers.size() && !s.route.valid();++i){
                auto& t=s.travellers[i];
                if(!t.who.id || !t.road.path.empty() || t.wait>0 || (t.who.spyTarget && t.who.progress>=2000))continue;

                s.planning=i;
                s.route=std::async(std::launch::async,[&field=s.field,from=t.road.at,to=t.destination(s.cities)]{
                    return field.route(from,to);
                });
            }

            double walked;
            if(s.metered){
                if(!j.path.empty())s.stepTime=std::min(.1f,s.stepTime+dt);
                else j.tick(dt); // stationary camera follow
                walked=std::exchange(s.stepLength,0.);
            }else{
                const Point before=j.actor;
                j.tick(s.rush?dt*rushFactor:dt);
                walked=distance(before,j.actor);
            }

            if(roadEvents.load() && !s.sampled && s.roadCity && !j.path.empty() &&
               j.path.size()<=s.halfway && walked>0){
                s.sampled=true;
                roadStop.store(s.roadCity);
            }

            if(j.path.empty())s.rush=false;
            if(s.meeting>=0 && j.path.empty()){
                j.gate=0;
                const auto& t=s.travellers[s.meeting];
                j.yaw=std::atan2(t.road.actor.x-j.actor.x,t.road.actor.y-j.actor.y);
                talkTo.store(t.who.id);
            }

            if(j.gate && j.gate==guardCity.load())roadStop.store(j.gate); // 입성을 묻기 전에 문지기가 나온다.
            else if(j.gate){
                s.at=std::exchange(j.gate,0);
                event=s.cities[s.at]?2:0;
            }

            // 일기토 달리기는 1초에 지도 8.4칸을 간다. 걸음이 너무 느리거나 빨라 보이지 않게만 맞춘다.
            const float speed=dt>0?float(walked)/dt/8.4f:0;
            if(speed>0)s.gallop+=dt*std::clamp(speed,.8f,1.6f);
            s.moving=std::clamp(s.moving+(j.path.empty() || s.field.river(j.actor)?-dt:dt)*4,0.f,1.f);
        }

        confine(s);
        auto c=j.camera;
        const View v=s.view();
        const float axes[3][3]{{v.turnCos,-v.turnSin,0},{v.viewSin*v.turnSin,v.viewSin*v.turnCos,v.viewCos},
                               {v.viewCos*v.turnSin,v.viewCos*v.turnCos,-v.viewSin}};

        // 낮게 볼수록, 멀리 물러날수록 화면 위아래 끝의 땅이 앞뒤로 멀어진다. 그만큼 그리는 깊이를 늘린다.
        const float slant=s.span*.31f*(16.f/9)/s.aspect*v.viewCos/v.viewSin;
        const float nearest=std::max(100.f,slant+20),farthest=std::max(100.f,slant*1.3f+40);
        const float scale[]{2/s.span,2/s.span*s.aspect,1/(nearest+farthest)},
            center[]{0,-s.focusOffset(),nearest/(nearest+farthest)};

        for(int i=0;i<3;++i){
            const float* a=axes[i];
            for(int k=0;k<3;++k)m[i*4+k]=a[k]*scale[i];
            m[i*4+3]=center[i]-(a[0]*c.x+a[1]*c.y+a[2]*c.z)*scale[i];
        }

        m[15]=1;
        m[19]=s.field.river(j.actor)?1.f:0.f; // 강 위에서는 배를 탄다.
        m[24]=j.actor.x;
        m[25]=j.actor.y;
        m[26]=j.actor.z+.015f;
        m[27]=j.yaw;
        m[28]=std::fmod(s.gallop,60.f)*30;
        m[29]=s.seconds*15;
        m[30]=s.moving;
        if(!s.drawn)log("canvas-frame",s.hero,j.at,0);

        std::copy_n(m,12,s.matrix);
        s.drawn=true;
        show_travellers(s,m);

        return s.entering?1:event;
    }catch(...){return -1;}
}

int reached(){
    std::lock_guard guard(lock);
    return scene?scene->at:0;
}

TravelOfficer meeting_officer(){
    std::lock_guard guard(lock);
    return scene && scene->meeting>=0 ? scene->travellers[scene->meeting].who : TravelOfficer{};
}

// 등용·전속·임무 배정 등으로 출발 조건이 달라진 장수는 현재 여정을 끝낸다.
void farewell(bool leaves){
    std::lock_guard guard(lock);
    if(scene && scene->meeting>=0){
        const int met=scene->meeting;
        part(*scene);
        if(leaves){
            scene->travellers[met].who.id=0;
            scene->travellers[met].road.path.clear();
        }
    }

    talkTo.store(0);
}

MapController prepare(const fs::path& root,int from,int hero,int home,const std::array<bool,68>& cities,
                      const std::vector<TravelOfficer>& officers,unsigned era){
    auto next=std::make_unique<Scene>();
    next->root=root;
    next->hero=hero;
    std::ifstream file(root/"roads.bin",std::ios::binary);
    next->field.load(file);
    if(auto module=GetModuleHandleW(L"S8.Pungun.Cities.dll"))
        if(auto percent=reinterpret_cast<int(*)(unsigned)>(GetProcAddress(module,"S8RoadCostPercent")))
            for(unsigned i=0;i<next->field.rate.size();++i)next->field.rate[i]=percent(i)/100.;
    next->border=outline(next->field);
    next->home=home;
    for(size_t i=1;i<cities.size();++i)next->cities[i]=cities[i] && next->field.gates[i]>=0;
    require(next->cities.at(from));
    next->origin=next->at=from;
    next->rider=std::make_unique<Journey>(next->field,from);

    std::lock_guard guard(lock);
    next->era=era;

    for(const auto& w:officers){
        if(!next->cities.at(w.home) || (w.spyTarget && !next->cities.at(w.spyTarget)))continue;

        next->travellers.emplace_back(next->field,w,era);
        if(!scene || scene->era!=era)continue;

        // 같은 달에 다시 나왔으면 가던 길을 이어 간다.
        for(const auto& old:scene->travellers)if(old.who==w && (!w.spyTarget || old.who.progress==w.progress)){
            auto& t=next->travellers.back();
            t.wait=old.wait;
            t.dice=old.dice;
            t.away=old.away;
            t.fresh=old.fresh;
            t.legLength=old.legLength;
            t.who.progress=old.who.progress;
            t.road.at=old.road.at;
            t.road.actor=old.road.actor;
            t.road.yaw=old.road.yaw;
            t.road.path=old.road.path;
        }
    }

    roadStop.store(0);
    guardCity.store(0);
    talkTo.store(0);
    scene=std::move(next);

    return {record,frame,pick,answer,command,place};
}
}
