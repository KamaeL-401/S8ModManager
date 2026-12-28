// 건업 부두의 마지막 배만 갱신한다. 구형 자료는 기존 포말 처리도 유지한다.
using CreateBufferFn=HRESULT(STDMETHODCALLTYPE*)(Device*,const D3D11_BUFFER_DESC*,
    const D3D11_SUBRESOURCE_DATA*,ID3D11Buffer**);
CreateBufferFn create_buffer;
#include "jianye_foam.inl"
constexpr UINT stride=48, ferryVertexCount=31384, blades=8*312;
constexpr UINT firstQuayBytes=(137604+187612)*stride, tiledBytes=(137604+248972)*stride;
struct Ferry {
    HarborFoam foam;
    ComPtr<ID3D11Buffer> buffer;
    ComPtr<Context> immediate;
    std::weak_ptr<CitySurface> quay;
    bool bound{};
    std::vector<float> rest,pose;
    UINT begin{},foamCount{};
    ULONGLONG start{};
    int lastSection=-1;
};
Ferry ferry;
std::mutex ferryMutex;
std::atomic<ULONGLONG> ferryTick{};

// 장안 민가의 마지막 정점은 회전축이다. 그 직전의 바퀴만 원래 자세에서 회전한다.
struct CanalWheel {
    ComPtr<ID3D11Buffer> buffer;
    ComPtr<Context> immediate;
    std::vector<float> rest, pose;
    UINT begin{}, animalFloats{}, wheelStart{};
    float x{}, y{};
};
CanalWheel canalWheel;
std::mutex wheelMutex;
std::atomic<ULONGLONG> wheelTick{};

void advance_wheel(Context* c) {
    const auto last=wheelTick.load(std::memory_order_relaxed);
    if (!last) return;
    const auto now=GetTickCount64()/32;
    if (now<=last) return;
    std::lock_guard lock(wheelMutex);
    auto& w=canalWheel;
    if (c!=w.immediate.Get() || now<=wheelTick.load()) return;
    wheelTick.store(now);
    const float angle=float(now%625)*(6.283185307f/625);
    const float cs=std::cos(angle), sn=std::sin(angle);
    // 낙타마다 첫 정점은 발밑 원점과 배율이다. 다리와 짐은 고정하고 목과 꼬리만 움직인다.
    for (UINT start=0;start<w.wheelStart;start+=w.animalFloats) {
        const float* root=w.rest.data()+start;
        const float scale=root[11]*100.f;
        const float phase=float(start/w.animalFloats)*2.39f;
        const float t=float(double(now)*.032*(1.+.063*(start/w.animalFloats)))+phase;
        const float dip=.5f+.5f*std::sin(.73f*t);
        const float pitch=.042f*std::sin(1.7f*t)+.34f*dip*dip*dip*dip;
        const float yaw=.14f*std::sin(.96f*t+phase);
        const float tail=.5f*std::sin(3.3f*t)*(.6f+.4f*std::sin(.86f*t));
        for (UINT k=start+12;k<start+w.animalFloats;k+=12) {
            const float x=(w.rest[k]-root[0])/scale, y=(w.rest[k+1]-root[1])/scale;
            const bool neck=x<-1.85f && y>2.7f;
            const bool brush=x>2.11f && y<3.85f;
            if (!neck && !brush) continue;
            const float weight=neck ? std::clamp((-x-1.85f)*1.28f,0.f,1.f) : 1.f;
            const float a=neck ? pitch*weight : 0.f, b=neck ? yaw*weight : tail;
            const float ca=std::cos(a), sa=std::sin(a), cb=std::cos(b), sb=std::sin(b);
            for (int off:{0,3,8}) {
                const UINT i=k+off;
                const float ox=off ? 0.f : root[0]-1.93f*scale;
                const float oy=off ? 0.f : root[1]+(neck?3.14f:3.75f)*scale;
                const float oz=off ? 0.f : root[2];
                const float dx=w.rest[i]-ox, dy=w.rest[i+1]-oy, dz=w.rest[i+2]-oz;
                const float up=dx*sa+dy*ca;
                w.pose[i]=ox+dx*ca-dy*sa;
                w.pose[i+1]=oy+up*cb-dz*sb;
                w.pose[i+2]=oz+up*sb+dz*cb;
            }
        }
    }
    for (size_t i=w.wheelStart;i<w.rest.size();i+=12) {
        for (int offset:{0,3,8}) {
            const float px=offset ? 0.f : w.x, py=offset ? 0.f : w.y;
            const auto k=i+offset;
            const float x=w.rest[k]-px, y=w.rest[k+1]-py;
            w.pose[k]=px+x*cs-y*sn;
            w.pose[k+1]=py+x*sn+y*cs;
        }
    }
    const D3D11_BOX box{w.begin,0,0,w.begin+UINT(w.pose.size()*sizeof(float)),1,1};
    c->UpdateSubresource(w.buffer.Get(),0,&box,w.pose.data(),0,0);
}

// 성도 왕복선의 뱃머리와 노, 사공을 한 번에 갱신한다.
struct ChengduFerry {
    ComPtr<ID3D11Buffer> buffer;
    ComPtr<Context> immediate;
    std::vector<float> rest, pose;
    float route[63][12]{};
    UINT begin{}, person{}, oar{};
    ULONGLONG start{};
};
ChengduFerry chengduBoat;
std::mutex chengduMutex;
std::atomic<ULONGLONG> chengduTick{};

void advance_chengdu(Context* c) {
    const auto last = chengduTick.load(std::memory_order_relaxed);
    if (!last) return;
    const auto now = GetTickCount64()/32;
    if (now <= last) return;
    std::lock_guard lock(chengduMutex);
    auto& b = chengduBoat;
    if (c != b.immediate.Get() || now <= chengduTick.load()) return;
    chengduTick.store(now);
    const float t = float((now-b.start)%5000)*.032f;
    // 시장 하류에서 출발해 나루에 들른 뒤 서쪽 수로로 들어간다.
    const float leg = t<=80 ? t : 160-t;
    const bool east = leg <= 36;
    const float u = east ? std::clamp((leg-2)/34,0.f,1.f) : std::clamp((leg-40)/38,0.f,1.f);
    const float ramp= .09f;
    const float progress = (u<ramp ? u*u/(2*ramp) :
        u>1-ramp ? 1-ramp-(1-u)*(1-u)/(2*ramp) : u-ramp*.5f)/(1-ramp);
    const float sample = east ? 62-28*progress : 34*(1-progress);
    const float turn = t<2 ? .5f+t*.25f : t<78 ? 1.f : t<82 ? 1.f+(t-78)*.25f :
        t<158 ? 2.f : 2.f+(t-158)*.25f;
    const int j = std::min(61,int(sample));
    const auto at = [&](int k) { return b.route[j][k]+(sample-j)*(b.route[j+1][k]-b.route[j][k]); };
    const float x = at(0), z = at(2), angle = at(3)+turn*3.14159265f;
    const float cs=std::cos(angle), sn=std::sin(angle);
    const float phase = t*3.14159265f;
    const float weight = std::min(1.f,std::min(u,1-u)/ramp);
    const float pull = .49f*weight*std::sin(phase);
    const float lift = .23f*weight*std::cos(phase);
    const float cp=std::cos(pull), sp=std::sin(pull), cl=std::cos(lift), sl=std::sin(lift);
    const float bob=5*std::sin(phase*.5f);
    for (size_t k=0;k<b.rest.size();k+=12) {
        for (int off : {0,3,8}) {
            const size_t i=k+off;
            float a=b.rest[i], h=b.rest[i+1], d=b.rest[i+2];
            if (k>=b.person && k<b.oar) {
                // 사공은 주민과 같은 방향으로 그려진다.
                if (!off) {
                    b.pose[i]=x-370*cs+(a+370)+pull*.34f*std::max(0.f,h+80);
                    b.pose[i+1]=h+bob;
                    b.pose[i+2]=z-370*sn+d;
                }
                continue;
            }
            if (k>=b.oar) {
                const float px=off?0.f:-370.f, py=off?0.f:62.f, pz=off?0.f:86.f;
                a-=px; h-=py; d-=pz;
                const float r=d*cl-h*sl;
                h=py+d*sl+h*cl;
                d=pz+r*cp-a*sp;
                a=px+a*cp+r*sp;
            }
            b.pose[i]=a*cs-d*sn+(off?0.f:x);
            b.pose[i+1]=h+(off?0.f:bob);
            b.pose[i+2]=a*sn+d*cs+(off?0.f:z);
        }
    }
    const D3D11_BOX box{b.begin,0,0,b.begin+UINT(b.pose.size()*sizeof(float)),1,1};
    c->UpdateSubresource(b.buffer.Get(),0,&box,b.pose.data(),0,0);
}

HRESULT STDMETHODCALLTYPE on_buffer(Device* dev,const D3D11_BUFFER_DESC* d,
    const D3D11_SUBRESOURCE_DATA* initial,ID3D11Buffer** out) {
    if (!d || d->ByteWidth<141348*stride || d->ByteWidth%stride || !(d->BindFlags&D3D11_BIND_VERTEX_BUFFER)
        || !initial || !initial->pSysMem || !out)
        return create_buffer(dev,d,initial,out);
    // 장안 확장판의 크기가 건업 부두보다 커질 수 있어 끝 정점의 수차 표지로 구별한다.
    const auto end=static_cast<const BYTE*>(initial->pSysMem)+d->ByteWidth-stride;
    float axis[12];
    memcpy(axis,end,stride);
    if (axis[0]==2400 && axis[1]==-145 && axis[2]==16200 && axis[11]==27163 &&
        axis[6]>0 && axis[6]<axis[7] && axis[7]<axis[8] && axis[8]<=32768 &&
        axis[6]==std::floor(axis[6]) && axis[7]==std::floor(axis[7]) && axis[8]==std::floor(axis[8])) {
        auto desc=*d;
        desc.Usage=D3D11_USAGE_DEFAULT;
        desc.CPUAccessFlags=0;
        const auto hr=create_buffer(dev,&desc,initial,out);
        if (FAILED(hr)) return create_buffer(dev,d,initial,out);
        ChengduFerry next;
        next.buffer=*out;
        dev->GetImmediateContext(&next.immediate);
        const UINT bytes=UINT(axis[8])*stride;
        next.begin=d->ByteWidth-64*stride-bytes;
        next.person=UINT(axis[6])*12;
        next.oar=UINT(axis[7])*12;
        memcpy(next.route,end-63*stride,sizeof next.route);
        next.rest.resize(bytes/4);
        memcpy(next.rest.data(),static_cast<const BYTE*>(initial->pSysMem)+next.begin,bytes);
        next.pose=next.rest;
        std::lock_guard lock(chengduMutex);
        next.start=GetTickCount64()/32;
        chengduBoat=std::move(next);
        chengduTick.store(chengduBoat.start);
        material_log("성도 나루 왕복선 준비");
        return hr;
    }
    if (axis[0]==-23500 && std::abs(axis[1]-615)<1 && axis[2]==-7800 &&
        axis[11]>=1 && axis[11]<=8192 && axis[11]==std::floor(axis[11])) {
        auto desc=*d;
        desc.Usage=D3D11_USAGE_DEFAULT;
        desc.CPUAccessFlags=0;
        const auto hr=create_buffer(dev,&desc,initial,out);
        if (FAILED(hr)) return create_buffer(dev,d,initial,out);
        CanalWheel next;
        next.buffer=*out;
        dev->GetImmediateContext(&next.immediate);
        next.x=axis[0];
        next.y=axis[1];
        // 옛 자료의 두 값은 0이다. 수차만 있던 판도 같은 경로를 쓴다.
        if (axis[6]>=1 && axis[6]<=32 && axis[7]>=1 && axis[7]<=8192 &&
            axis[6]==std::floor(axis[6]) && axis[7]==std::floor(axis[7]) &&
            (UINT(axis[6])*(1+UINT(axis[7]))+UINT(axis[11])+1)*stride<=d->ByteWidth) {
            next.animalFloats=(UINT(axis[7])+1)*12;
            next.wheelStart=UINT(axis[6])*next.animalFloats;
        }
        const UINT bytes=UINT(axis[11])*stride+next.wheelStart*4;
        next.begin=d->ByteWidth-stride-bytes;
        next.rest.resize(bytes/sizeof(float));
        memcpy(next.rest.data(),end-bytes,bytes);
        next.pose=next.rest;
        std::lock_guard lock(wheelMutex);
        canalWheel=std::move(next);
        wheelTick.store(GetTickCount64()/32);
        material_log("장안 관중 수리청 물레방아 준비");
        return hr;
    }
    if (d->ByteWidth<firstQuayBytes) return create_buffer(dev,d,initial,out);
    const UINT ferryBegin=d->ByteWidth-ferryVertexCount*stride;
    const auto first=static_cast<const BYTE*>(initial->pSysMem)+ferryBegin;
    // 정박선 수와 관계없이 맨 뒤의 왕복선 첫 늑골과 마지막 노 끝을 식별한다.
    float head[3],tail[3];
    memcpy(head,first,sizeof head);
    memcpy(tail,first+(ferryVertexCount-1)*stride,sizeof tail);
    if (!(std::abs(head[0]-3768)<1 && std::abs(head[2]-25941.5f)<1 &&
          std::abs(tail[0]-5901)<1 && std::abs(tail[2]-26828)<1))
        return create_buffer(dev,d,initial,out);
    auto desc=*d;
    desc.Usage=D3D11_USAGE_DEFAULT;
    desc.CPUAccessFlags=0;
    Ferry next;
    next.begin=ferryBegin;
    dev->GetImmediateContext(&next.immediate);
    // 왕복선 바로 앞에 모아 둔 포말의 끝점 좌표로 경계를 찾는다. 이전 판에는 없다.
    const auto bytes=static_cast<const BYTE*>(initial->pSysMem);
    while (next.begin>=4*stride) {
        float uv[2];
        memcpy(uv,bytes+next.begin-4*stride+6*sizeof(float),sizeof uv);
        if ((uv[0]!=302.f/1024 && uv[0]!=303.f/1024) || (uv[1]!=970.f/1024 && uv[1]!=982.f/1024 &&
            uv[1]!=994.f/1024 && uv[1]!=1006.f/1024)) break;
        next.begin-=4*stride;
    }
    next.foamCount=(ferryBegin-next.begin)/stride;
    std::vector<float> mesh;
    auto prepared=*initial;
    if (next.foamCount==784*4 && next.begin==414109*stride &&
        prepare_foam(dev,reinterpret_cast<const float*>(bytes+next.begin),next.foam)) {
        // 처음 읽을 때만 기존 띠를 비운 뒤 정박지 두 곳과 왕복 항로에 고정 면을 깐다.
        mesh.resize(d->ByteWidth/4);
        memcpy(mesh.data(),bytes,next.begin);
        memcpy(mesh.data()+ferryBegin/4,first,d->ByteWidth-ferryBegin);
        for (UINT j=137604;j<414109;++j) {
            auto* p=mesh.data()+12*j;
            if (p[1]==-3200 && p[6]<.5f && p[7]<.5f) p[7]=(462+66*p[7])/1024;
        }
        constexpr float areas[][6]={{-190,-55,204,264,0,160},{-10,170,204,264,160,320},{30,140,243,275,320,448}};
        auto* dst=mesh.data()+next.begin/4;
        for (auto& a:areas) for(int j=0;j<4;++j,dst+=12) {
            const int x=j==1||j==2,z=j>=2;
            dst[0]=100*a[x]; dst[1]=a[4]==320?-93.f:-95.f; dst[2]=100*a[2+z];
            dst[4]=1; dst[6]=.5f*x; dst[7]=a[4+z]/1024; dst[8]=dst[11]=1;
        }
        prepared.pSysMem=mesh.data();
        next.begin=ferryBegin;
        next.foamCount=0;
        material_log("건업 포말 마스크 준비, 고정 윤곽과 왕복선 분리");
    }
    auto hr=create_buffer(dev,&desc,&prepared,out);
    if (FAILED(hr)) return create_buffer(dev,d,initial,out);
    next.buffer=*out;
    next.rest.resize((d->ByteWidth-next.begin)/sizeof(float));
    memcpy(next.rest.data(),bytes+next.begin,d->ByteWidth-next.begin);
    next.pose=next.rest;
    next.start=GetTickCount64()/16;
    std::lock_guard lock(ferryMutex);
    ferry=std::move(next);
    ferryTick.store(ferry.start-1);
    material_log("건업 왕복선 준비, 포말 "+std::to_string(ferry.foamCount/4));
    return hr;
}

void advance_ferry(Context* c) {
    const auto previous=ferryTick.load(std::memory_order_relaxed);
    if (!previous) return;
    const auto tick=GetTickCount64()/16;
    if (tick==previous) return;
    std::lock_guard lock(ferryMutex);
    auto& f=ferry;
    if (c!=f.immediate.Get() || tick<=ferryTick.load()) return;
    ferryTick.store(tick);
    if (f.quay.expired()) {
        // 모형과 재질의 생성 순서는 고정되지 않는다. 같은 장치의 최신 부두를 찾는다.
        ComPtr<Device> dev;
        c->GetDevice(&dev);
        {
            std::lock_guard surfaceLock(surfaces_mutex);
            for (auto i=surfaces.rbegin();i!=surfaces.rend();++i) {
                auto s=i->lock();
                if (s && (s->atlas==28 || s->atlas==29) && s->device.Get()==dev.Get()) {
                    f.quay=s;
                    f.bound=true;
                    break;
                }
            }
        }
        if (f.quay.expired()) {
            if (f.bound || tick-f.start>1875) {
                ferryTick.store(0);
                f=Ferry{};
            }
            return;
        }
    }
    const float time=float((tick-f.start+812)%2000)*.016f;
    const float u=std::min({time/13.f,1.f,(32.f-time)/13.f});
    const float dx=6100.f*(1-u*u*(3-2*u));
    const float bob=6*std::sin(time*1.9634954f);
    const float speed=std::min(1.f,(1-u)*8.f)*std::min(1.f,u*8.f);
    // 돛마다 천과 살대, 윗줄과 장식이 있고 두 돛 사이에 앞돛대가 있다.
    constexpr UINT cloth=32*(10*4+4*24)+9*10*24, rig=cloth+5*24;
    constexpr UINT fore=ferryVertexCount-blades-rig, mainSail=fore-24-rig;
    const float wind=std::min(1.f,(1-u)*3.f);
    const float unfurl=wind*wind*(3-2*wind);
    // 잔교 끝 240에 선체 반폭 4.5와 여유 0.75를 남기고 나란히 댄다.
    const float berth=1.f-unfurl;
    if (f.foam.paint) {
        auto quay=f.quay.lock();
        if (!quay) return;
        const float state[]={time,dx*.01f,-6.75f*berth,speed};
        update(c,f.foam.clock.Get(),0,nullptr,state,0,0);
        execute_list(c,f.foam.paint.Get(),TRUE);
        for (UINT mip=0,src=1024/quay->width;mip<quay->levels && src<=32;++mip,src*=2)
            copy_region(c,quay->sheet.Get(),mip,0,0,0,f.foam.image.Get(),std::countr_zero(src),nullptr);
        if (!f.foam.reported) {
            f.foam.reported=true;
            material_log("건업 포말 재질 갱신 "+std::to_string(quay->width));
        }
    }
    const float tuck=std::min(1.f,berth*2.f);
    const float phase=time*2.9452431f;
    const float sweep=.145f*speed*std::sin(phase)*(time<16?-1.f:1.f);
    const float tilt=.115f-speed*(.115f+.055f*std::cos(phase));
    const float ct=std::cos(tilt),st=std::sin(tilt),cs=std::cos(sweep),ss=std::sin(sweep);
    const float inboard=tilt-(tilt+1.08f)*tuck;
    const float ci=std::cos(inboard),si=std::sin(inboard);
    const float wave=float((tick-f.start)%4000)*.00157079633f;
    for (UINT i=0;i<f.foamCount;i+=4) {
        const float* src=f.rest.data()+i*12;
        auto v=f.pose.data()+i*12;
        const int kind=(int(src[7]*1024)-970)/12;
        if (src[6]==302.f/1024) {
            // 거품 무리 사이에 물이 보이도록 조각별로 길이와 바깥쪽 거리를 달리한다.
            const int cell=int(src[18]*1024)-260;
            const UINT seed=(i/4)*2654435761u;
            const float scatter=float((seed^(seed>>13))&255)/255.f;
            const float flicker=.5f+.5f*std::sin(wave*31+scatter*41);
            const bool spray=scatter<.21f;
            const float gap=kind>=2?0.f:(spray?.16f+.1f*flicker:0.f);
            for (int end=0;end<2;++end) {
                const int inner=end?36:0,outer=end?24:12;
                const float x=src[inner]+(src[36-inner]-src[inner])*gap;
                const float z=src[inner+2]+(src[38-inner]-src[inner+2])*gap;
                const float phase0=x*.0061f+z*.0093f;
                const float swell=.5f+.32f*std::sin(wave*18+phase0)
                                      +.18f*std::sin(wave*29-x*.018f+z*.012f);
                const float row=992.f+25.f*std::sin((cell+end)%12*.52359878f-wave*9);
                if (kind>=2) {
                    // 양쪽 면을 선미 중앙에서 이어 한 덩어리로 번지는 항적을 만든다.
                    const float age=(std::abs(x-5300.f)-1100.f)/1500.f;
                    const float past=time-age*3.6f;
                    const float travel=std::clamp((kind==2?past:32.f-past)/13.f,0.f,1.f);
                    const float turn=std::min(1.f,(1-travel)*3.f);
                    const float motion=std::min(1.f,5*travel*(1-travel));
                    const float eddy=std::sin(age*32+wave*11)+.5f*std::sin(age*57-wave*16);
                    const float fade=motion*(1-age*age)*std::clamp(.83f+.25f*eddy,.24f,1.f);
                    const float center=26000-675*(1-turn*turn*(3-2*turn))+age*39*eddy;
                    const float radius=(172+180*age)*(1+.48f*(swell-.5f))*std::sqrt(fade);
                    for (int j : {inner,outer}) {
                        v[j]=5300+(kind==2?1310:-1310)+6100*(1-travel*travel*(3-2*travel));
                        v[j+1]=-110+fade*19;
                        v[j+2]=center+(j==inner?0.f:std::copysign(radius,z-26000));
                        v[j+6]=(j==inner?310.f-36.f*fade:316.f)/1024;
                        v[j+7]=row/1024;
                    }
                    continue;
                }
                const float cluster=std::clamp((swell+.14f*flicker-.15f)*1.85f,0.f,1.f);
                const float drift=.05f+.15f*(1-swell)+(spray?.44f+.22f*flicker:0.f);
                const float span=(spray?.31f:.71f+.29f*scatter+.18f*kind*speed)*cluster;
                for (int j : {inner,outer}) {
                    const float d=drift+(j==outer?span:0.f);
                    v[j]=x+(kind?dx:0)+(src[outer]-src[inner])*d;
                    v[j+1]=-110+13+5*swell;
                    v[j+2]=z-(kind?675.f*berth:0)+(src[outer+2]-src[inner+2])*d;
                    v[j+6]=(j==outer?312.f:289.f-18*cluster)/1024;
                    v[j+7]=row/1024;
                }
            }
            continue;
        }
        // 이전 자료의 독립된 거품 조각.
        const float phase0=wave*23+src[0]*.003f+src[2]*.005f;
        const float pulse=.5f+.32f*std::sin(phase0)+.18f*std::sin(wave*39+i*1.27f);
        float strength=1.f;
        float offsetX=kind?dx:0,offsetZ=kind?-675.f*berth:0;
        if (kind>=2) {
            // 거리별로 배가 지나간 시점의 위치와 속도를 사용한다.
            const float distance=std::abs((src[0]+src[24])*.5f-5300.f)-1100.f;
            const float age=distance/540.f;
            const float past=time-age;
            const float travel=std::clamp((kind==2?past:32.f-past)/13.f,0.f,1.f);
            const float wakeSpeed=4*travel*(1-travel);
            const float turn=std::min(1.f,(1-travel)*3.f);
            offsetX=6100*(1-travel*travel*(3-2*travel))-(kind==2?distance:-distance);
            offsetZ=-675*(1-turn*turn*(3-2*turn));
            strength=std::sqrt(wakeSpeed)*std::max(0.f,1-.13f*age*age);
        }
        // 양 끝은 진행 방향, 나머지 두 점은 물결의 폭을 결정한다.
        // 잔물결의 밝기가 변해도 흰 마루가 선체 옆에 남도록 폭을 따로 잡는다.
        const bool trail=kind>=2;
        const float scale=strength*(.68f+.52f*pulse);
        const float brightness=std::min(1.f,scale*1.23f);
        const float x=(src[0]+src[24])*.5f,z=(src[2]+src[26])*.5f;
        for (int j=0;j<4;++j,v+=12,src+=12) {
            const float spread=scale*((j&1)?(trail?3.9f:2.85f):(trail?1.48f:1.14f));
            v[0]=x+(src[0]-x)*spread+offsetX;
            v[1]=-110+21*brightness;
            v[2]=z+(src[2]-z)*spread+offsetZ;
            const float crest=278.f/1024+(src[6]-278.f/1024)*.69f;
            v[6]=crest+(305.f/1024-crest)*(1-brightness);
        }
    }
    for (UINT i=0;i<ferryVertexCount;++i) {
        float* v=f.pose.data()+(i+f.foamCount)*(stride/4);
        const float* src=f.rest.data()+(i+f.foamCount)*(stride/4);
        v[0]=src[0]+dx;
        v[1]=src[1]+bob;
        v[2]=src[2]-675.f*berth;
        if ((i>=mainSail && i<mainSail+cloth) || (i>=fore && i<fore+cloth)) {
            const float scale=i>=fore?.52f:1.f;
            const float mast=i>=fore?4300.f:4900.f;
            const float top=468.f+1400.f*scale+.25f*(src[0]-mast-60.f*scale);
            const float drop=std::clamp(top-src[1],0.f,360.f*scale);
            v[1]-=drop*2.5f*unfurl;
            // 윗살대의 기울기를 기준으로 천을 늘린 만큼 법선과 접선도 변환한다.
            if (f.begin>=tiledBytes-ferryVertexCount*stride && v[6]>.5f && v[7]<.25f) {
                const float stretch=2.5f*unfurl;
                v[4]=src[4]/(1.f+stretch);
                v[3]=src[3]+.25f*stretch*v[4];
                v[5]=src[5];
                v[8]=src[8];
                v[9]=src[9]+stretch*(src[9]-.25f*src[8]);
                v[10]=src[10];
                for (auto p : {v+3,v+8}) {
                    const float inv=1.f/std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2]);
                    for (int k=0;k<3;++k) p[k]*=inv;
                }
            }
        } else if (i>=ferryVertexCount-blades) {
            const float sign=src[2]>26000?1.f:-1.f;
            const float pivot=std::round((src[0]-4700)/400)*400+4700;
            const float x=src[0]-pivot, y=src[1]-96, z=(src[2]-26000)*sign-430;
            const float cosine=sign<0?ci:ct, sine=sign<0?si:st;
            const float arm=z*cosine-y*sine;
            v[0]=pivot+x*cs+arm*ss+dx;
            v[1]=96+y*cosine+z*sine+bob;
            v[2]=26000+sign*(430+arm*cs-x*ss)-675.f*berth;
        }
    }
    D3D11_BOX region{f.begin,0,0,f.begin+(ferryVertexCount+f.foamCount)*stride,1,1};
    update(c,f.buffer.Get(),0,&region,f.pose.data(),0,0);
    const int section=time<13?0:time<19?1:2;
    if (section!=f.lastSection) {
        if (tick-f.start<2100)
            material_log("건업 왕복선 구간 "+std::to_string(section)+" 위치 "+std::to_string(5300+dx));
        f.lastSection=section;
    }
}
