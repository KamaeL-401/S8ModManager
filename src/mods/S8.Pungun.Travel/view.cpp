#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <d3d11.h>
#include <wrl/client.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <map>
#include <cstdio>
#include <utility>
#include "journey.h"
#include "../../scripting/map_controller.h"

namespace travel {
using Microsoft::WRL::ComPtr;
void log(const char*,int,int,int) noexcept;
std::atomic<bool> roadEvents{false};
std::atomic<int> roadStop{0}; // Published by frame; serviced on the outing task.
struct Scene {
    Field field;
    std::unique_ptr<Journey> rider;
    fs::path root;
    int hero,home=0,at=0; // 집 도시, 지금 서 있는 성문의 도시
    std::array<bool,66> cities{};
    float matrix[12]{};
    bool entering=false,paused=false;
    float span=19,seconds=0,gallop=0,moving=0;
    // 휠 버튼으로 바꾸는 방향과 각도. 처음 방향(약 37도)은 성의 두 면이 함께 보인다.
    float yaw=.6435f,yawGoal=.6435f,tilt=0,pressed=0,dragged=0;
    int lastX=0,lastY=0;
    bool turning=false;
    int destination=-1;
    int origin=0, roadCity=0;
    size_t halfway=0;
    bool sampled=false;
    std::vector<Point> border; // 다닐 수 있는 땅을 둘러싼 볼록한 윤곽(시계 반대 방향)
    // 당기면 전장처럼 낮게, 물러나면 지도처럼 높게 내려다본다.
    float pitch() const {
        const float closeness=std::clamp(std::log(160/span)/std::log(16.f),0.f,1.f);
        return std::clamp(std::lerp(1.0f,.50f,closeness)+tilt,.40f,1.35f);
    }
    View view() const {return {pitch(),yaw};}
    bool drawn=false;
};
constexpr int ship=9999; // 배 모델의 파일 번호(tools/wind-travel/rider.py)
static std::mutex lock;
static std::unique_ptr<Scene> scene;
static ComPtr<ID3D11ShaderResourceView> texture(ID3D11Device* device,UINT key,const wchar_t* kind) {
    wchar_t name[32]{};
    swprintf_s(name,L"%08x%s.bc",key,kind);
    std::ifstream input(scene->root/name,std::ios::binary);
    UINT header[4];read(input,header,4);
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
    desc.Width=width;desc.Height=height;desc.MipLevels=mips;desc.ArraySize=1;
    desc.Format=static_cast<DXGI_FORMAT>(format);desc.SampleDesc.Count=1;
    desc.Usage=D3D11_USAGE_IMMUTABLE;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> view;
    require(SUCCEEDED(device->CreateTexture2D(&desc,levels.data(),&texture)));
    require(SUCCEEDED(device->CreateShaderResourceView(texture.Get(),nullptr,&view)));
    return view;
}
static void mesh(ID3D11DeviceContext* ctx,int id){
    std::ifstream file(scene->root/(std::to_string(id)+".mesh"),std::ios::binary);
    UINT header[7];read(file,header,7);
    const auto [signature,n,t,count,bones,running,standing]=header;
    require(signature==0x33413853 && bones && bones<4096 && running && running<1024 && standing && standing<1024 && n>0&&n<500000&&t>0&&t<3000000&&t%3==0 && count && count<1024);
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
    ComPtr<ID3D11Device> device;ctx->GetDevice(&device);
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
        desc.Format=format;desc.ViewDimension=D3D11_SRV_DIMENSION_BUFFER;desc.Buffer.NumElements=size/texel;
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
        ctx->DrawIndexedInstanced(draw.length,1,draw.first,0,0);
    }
}
static bool record(ID3D11DeviceContext* ctx) noexcept {
    try{
        std::lock_guard guard(lock);
        // 망토와 치마는 겉감·안감이 같은 자리에 겹쳐 있어 뒷면을 빼야 얼룩지지 않는다.
        ComPtr<ID3D11Device> device;ctx->GetDevice(&device);
        ComPtr<ID3D11RasterizerState> before,single;
        ctx->RSGetState(&before);
        D3D11_RASTERIZER_DESC desc{D3D11_FILL_SOLID,D3D11_CULL_FRONT};
        desc.DepthClipEnable=TRUE;
        require(SUCCEEDED(device->CreateRasterizerState(&desc,&single)));
        ctx->RSSetState(single.Get());
        mesh(ctx,0);mesh(ctx,scene->hero);mesh(ctx,ship);
        ctx->RSSetState(before.Get());
        return true;
    }catch(...){return false;}
}
// 휠 버튼: 누른 채 끌면 방향과 각도가 돌고, 짧게 누르면 90도 돈다.
static void turn(Scene& s,bool held,int x,int y,float dt) {
    if(held && !s.turning){s.pressed=s.dragged=0;}
    else if(held){
        const int dx=x-s.lastX,dy=y-s.lastY;
        s.pressed+=dt;s.dragged+=std::hypot(float(dx),float(dy));
        if(s.dragged>8){
            s.yaw-=dx*.005f;s.yawGoal=s.yaw;
            const float before=s.pitch(),tilt=s.tilt;
            s.tilt+=dy*.003f;
            if(s.pitch()==before)s.tilt=tilt; // 끝까지 기울었으면 더 쌓지 않는다.
        }
    }else if(s.turning && s.dragged<=8 && s.pressed<.4f)s.yawGoal+=1.570796f;
    s.turning=held;s.lastX=x;s.lastY=y;
    s.yaw+=(s.yawGoal-s.yaw)*(1-std::exp(-dt*9));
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
        const float away=std::hypot(float(x-cx),float(y-cy));
        const bool label=std::abs(x-cx)<46 && y-cy>=30 && y-cy<66;
        if((away<castle || label) && away<nearest){nearest=away;best=i;}
    }
    return best;
}
static bool pick(int x,int y) noexcept {
    std::lock_guard guard(lock);
    auto& s=*scene;
    if(!s.drawn || s.destination>=0 || roadStop.load())return false;
    if(const int city=city_at(s,x,y)){
        s.destination=s.field.gates[city];
        log("selected-city",s.hero,s.at,city);
        return true;
    }
    const auto& camera=s.rider->camera;
    const View v=s.view();
    const float across=v.across(camera)+(x-960)*s.span/1920;
    const float up=v.up(camera)+(594-y)*s.span/1920;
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
        const bool ok=!yes || s.rider->go(dest);
        if(yes && ok){
            s.rider->follow=true;s.at=0;
            const int city=s.field.city(dest);
            s.roadCity=city && s.cities[city] && city!=s.origin ? city : 0;
            s.halfway=s.rider->path.size()/2;
        }
        log(!yes?"declined":ok?"move":"blocked",s.hero,s.rider->at,dest);
        return ok;
    } catch(...) {return false;}
}
// 맡은 의뢰 수와, 게임의 의뢰 목록을 열어 달라는 부탁(목록을 닫으면 entry.cpp 가 거둔다).
std::atomic<int> requests{0};
std::atomic<bool> asked{false};
std::atomic<bool> menu{false}; // 상단 단추로 연 게임 화면이 떠 있다.
static int command(int kind,int value) noexcept {
    std::lock_guard guard(lock);
    auto& s=*scene;
    const bool known=value>0 && value<int(s.cities.size()) && s.cities[value];
    if(roadStop.load())return kind==GameWindow;
    switch(kind){
    case SelectCity: if(known)s.destination=s.field.gates[value]; return known;
    case HomeCity: return s.home;
    case GateCity: return s.destination>=0 ? s.field.city(s.destination) : s.at;
    case Stop: s.rider->path.clear(); return 1;
    case Enter: s.entering=s.at>0; return s.entering;
    case Pause: s.paused=value!=0; return 1;
    case HasCity: return known;
    case Walking: return !s.rider->path.empty();
    case Requests: if(requests>0)asked=true; return requests;
    case GameWindow: return asked || menu;
    case Follow: s.rider->follow=true; return 1;
    }
    return 0;
}
// 관문 여덟 곳과 명승지가 선 자리. 순서는 TitleTravel.cs 의 TravelSpots 와 같다.
constexpr Point spots[]{{297.5f,411.2f,0.6f},{291.1f,372.9f,0.9f},{279.3f,371.2f,1.0f},{246.2f,367.4f,3.8f},{226.5f,357.6f,4.3f},{167.5f,346.8f,3.2f},{143.0f,333.2f,6.4f},{114.7f,302.0f,4.2f},
    {348.3f,386.0f,3.3f},{322.0f,368.5f,2.7f},{216.1f,375.0f,2.1f},{284.0f,472.0f,7.2f},{277.0f,445.0f,5.2f},{242.5f,331.5f,3.5f},{265.0f,230.0f,1.1f},{385.0f,258.0f,5.2f},{353.2f,204.5f,1.9f},{89.0f,296.6f,10.3f},{62.5f,288.0f,8.9f},{130.0f,175.0f,4.8f},{167.5f,402.3f,6.1f}};
static bool place(int what,int* x,int* y) noexcept {
    std::lock_guard guard(lock);
    const auto& s=*scene;
    if(!s.drawn)return false;
    if(what==MovingPlace){*x=*y=0;return !s.rider->path.empty();}
    Point p=s.rider->actor;
    if(what==RiderPlace)p.z+=1.7f; // 말 탄 장수의 머리 위
    if(what==TargetPlace){
        const int cell=s.destination>=0 ? s.destination : s.rider->path.empty() ? -1 : s.rider->path.front();
        if(cell<0)return false;
        p=s.field.xyz[cell];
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
        points.push_back(f.xyz[y*f.W+first]);points.push_back(f.xyz[y*f.W+last]);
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
        if(x*x+y*y<least){least=x*x+y*y;best.x=c.x+x;best.y=c.y+y;}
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
    const float across=s.span/2,half=s.span*9/32,slope=v.viewCos/v.viewSin;
    const float ahead=1.1f*half/v.viewSin+std::max(0.f,c.z)*slope,behind=.9f*half/v.viewSin;
    const float side[]{std::abs(v.turnCos)*across,std::abs(v.turnSin)*across},front[]{v.turnSin,v.turnCos};
    const float end[]{s.field.xyz.back().x,s.field.xyz.back().y};
    float* at[]{&c.x,&c.y};
    for(int i=0;i<2;++i){
        const float a=front[i]*ahead,b=-front[i]*behind;
        const float first=border+side[i]-std::min(a,b),last=end[i]-border-side[i]-std::max(a,b);
        *at[i]=first<last?std::clamp(*at[i],first,last):(first+last)/2;
    }
    // 지도 끝에 붙은 주인공이 화면에서 벗어나면 다시 들어올 때까지 당겨 본다.
    const bool seen=std::abs(v.across(hero)-v.across(c))<.9f*across && std::abs(v.up(hero)-v.up(c)-.1f*half)<.9f*half;
    if(s.rider->follow && !seen && s.span>10){
        s.span=std::max(10.f,s.span*.97f); c.x=hero.x; c.y=hero.y;
        confine(s);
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
        if(s.destination<0 && !s.paused && !asked && !menu && !roadStop.load()) {
            s.span=std::clamp(s.span*std::pow(.85f,wheel/120.f),10.f,160.f);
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
            const auto from=j.actor;
            j.tick(dt);
            if(roadEvents.load() && !s.sampled && s.roadCity && !j.path.empty() &&
               j.path.size()<=s.halfway && distance(from,j.actor)>0){
                s.sampled=true;
                roadStop.store(s.roadCity);
            }
            if(j.gate){s.at=std::exchange(j.gate,0);event=s.cities[s.at]?2:0;}
            // 일기토 달리기는 1초에 지도 8.4칸을 간다. 걸음이 너무 느리거나 빨라 보이지 않게만 맞춘다.
            const float speed=dt>0?distance(from,j.actor)/dt/8.4f:0;
            if(speed>0)s.gallop+=dt*std::clamp(speed,.8f,1.6f);
            s.moving=std::clamp(s.moving+(j.path.empty() || s.field.river(j.actor)?-dt:dt)*4,0.f,1.f);
        }
        confine(s);
        auto c=j.camera;
        const View v=s.view();
        const float axes[3][3]{{v.turnCos,-v.turnSin,0},{v.viewSin*v.turnSin,v.viewSin*v.turnCos,v.viewCos},
                               {v.viewCos*v.turnSin,v.viewCos*v.turnCos,-v.viewSin}};
        // 낮게 볼수록, 멀리 물러날수록 화면 위아래 끝의 땅이 앞뒤로 멀어진다. 그만큼 그리는 깊이를 늘린다.
        const float slant=s.span*.31f*v.viewCos/v.viewSin;
        const float nearest=std::max(100.f,slant+20),farthest=std::max(100.f,slant*1.3f+40);
        const float scale[]{2/s.span,2/s.span*(16.f/9),1/(nearest+farthest)},center[]{0,-.1f,nearest/(nearest+farthest)};
        for(int i=0;i<3;++i){
            const float* a=axes[i];
            for(int k=0;k<3;++k)m[i*4+k]=a[k]*scale[i];
            m[i*4+3]=center[i]-(a[0]*c.x+a[1]*c.y+a[2]*c.z)*scale[i];
        }
        m[15]=1;
        m[19]=s.field.river(j.actor)?1.f:0.f; // 강 위에서는 배를 탄다.
        m[24]=j.actor.x;m[25]=j.actor.y;m[26]=j.actor.z+.015f;
        m[27]=j.yaw;
        m[28]=std::fmod(s.gallop,60.f)*30;m[29]=s.seconds*15;m[30]=s.moving;
        if(!s.drawn)log("canvas-frame",s.hero,j.at,0);
        std::copy_n(m,12,s.matrix);
        s.drawn=true;
        return s.entering?1:event;
    }catch(...){return -1;}
}
int reached(){std::lock_guard guard(lock);return scene?scene->at:0;}
MapController prepare(const fs::path& root,int from,int hero,int home,const std::array<bool,66>& cities){
    auto next=std::make_unique<Scene>();
    next->root=root;next->hero=hero;
    std::ifstream file(root/"roads.bin",std::ios::binary);
    next->field.load(file);
    next->border=outline(next->field);
    next->home=home;
    for(size_t i=1;i<cities.size();++i)next->cities[i]=cities[i] && next->field.gates[i]>=0;
    require(next->cities.at(from));
    next->origin=next->at=from;
    next->rider=std::make_unique<Journey>(next->field,from);
    std::lock_guard guard(lock);
    roadStop.store(0);
    scene=std::move(next);
    return {record,frame,pick,answer,command,place};
}
}
