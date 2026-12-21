#ifdef ROAD_ATLAS
#include "pungun-direct.hlsli"
#endif
cbuffer Camera : register(b0) {
    row_major float4x4 viewProjection;
    float4 sun, view, actor, motion;
    float4 cityRay, cityFillRay, citySun, cityFill, cityAmbient;
};

struct Mesh {
    float3 p : POSITION;
    float3 n : NORMAL;
    float2 uv : TEXCOORD0;
    float4 w0 : WORLD0;
    float4 w1 : WORLD1;
    float4 w2 : WORLD2;
};

// Link the campaign geometry to the original SRIVERPB2 pixel input signature.
struct RiverVertex {
    float4 pos : SV_Position;
    float4 clipNow : TEXCOORD0;
    float4 world : TEXCOORD1;
    float4 waves : TEXCOORD2;
    float3 clipPrevious : TEXCOORD3;
    float3 tangent : TEXCOORD4;
    float3 normal : TEXCOORD5;
};

// map-view.hlsl의 배와 탑승자도 같은 폭으로 올린다. 길찾기 높이는 유지한다.
static const float waterRise = .018;
RiverVertex river(Mesh i) {
    RiverVertex o;
    float4 p = float4(i.p, 1);
    float3 w = float3(dot(i.w0,p),dot(i.w1,p),dot(i.w2,p));
    w.z += waterRise;
    o.pos = mul(viewProjection,float4(w,1));
    o.pos.xy = (o.pos.xy-view.xy)*view.z;
    o.clipNow = o.pos;
    o.clipPrevious = o.pos.xyw;
    // One duel-model unit is 0.0034 campaign units. The battle material uses XZ.
    o.world = float4(w.xzy/0.0034,1);
    float2 xz = o.world.xz;
    o.waves = float4(xz / 7500, xz * float2(1.0/720,1.0/2880) + float2(-view.w*0.042,0));
    o.tangent = float3(1,0,0);
    o.normal = float3(0,1,0);
    return o;
}

struct CoastVertex {
    RiverVertex surface;
    float coast : SV_ClipDistance0;
};

CoastVertex coast(Mesh i) {
    CoastVertex o;
    o.surface=river(i);
    const float seaLevel=-.2 + waterRise;
    float3 w=o.surface.world.xzy*.0034;
    o.coast=seaLevel-w.z;
    w.z=seaLevel;
    o.surface.world=float4(w.xzy/.0034,1);
    o.surface.pos=mul(viewProjection,float4(w,1));
    o.surface.pos.xy=(o.surface.pos.xy-view.xy)*view.z;
    o.surface.clipNow=o.surface.pos;
    o.surface.clipPrevious=o.surface.pos.xyw;
    return o;
}

struct CloudVertex {
    float4 distances : SV_ClipDistance0;
    float4 pos : SV_Position;
    float4 uv : TEXCOORD0;
    float4 origin : TEXCOORD1;
    float3 direction : TEXCOORD2;
};

CloudVertex cloud(uint id : SV_VertexID) {
    CloudVertex o;
    float2 uv=float2((id>>1)*2,id%2*2);
    o.distances=1;
    o.pos=float4(uv*float2(2,-2)+float2(-1,1),0,1);
    o.uv=float4(uv,0,1);
    o.origin=float4(uv.x*600,0,uv.y*600,1);
    o.direction=float3(0,-1,0);
    return o;
}

Texture2D<float4> riverLighting : register(t0);
struct LeafVertex {
    float4 pos : SV_Position;
    float4 current : TEXCOORD0;
    float4 previous : TEXCOORD1;
    float3 bitangent : TEXCOORD2;
    float3 normal : TEXCOORD3;
    float2 uv : TEXCOORD4;
    float3 world : TEXCOORD5;
};

// 바람: 지도를 가로질러 부는 돌풍에 나무가 눕고, 잎은 저마다 잘게 떤다. 밑동은 움직이지 않는다.
float3 wind(float3 w, float3 root) {
    const float2 direction=normalize(float2(1,.35));
    float height=max(w.z-root.z,0), along=dot(root.xy,direction), time=view.w;
    float gust=.55+.45*sin(along*.22-time*.9+sin(dot(root.xy,float2(-.13,.19))+time*.23));
    float sway=gust*(.6+.4*sin(time*1.9-along*.9+dot(root.xy,float2(1.7,2.3))));
    float bend=.045*height*height/(height+.5);
    w.xy+=direction*bend*sway*2.8;
    w+=.011*saturate(height*1.5)*gust*sin(time*float3(3.7,4.3,5.1)+dot(w,float3(9.1,7.3,8.7)));
    return w;
}

LeafVertex foliage(Mesh i) {
    LeafVertex o;
    float4 p=float4(i.p,1);
    float3 w=float3(dot(i.w0,p),dot(i.w1,p),dot(i.w2,p));
    float3 a=cross(i.w1.xyz,i.w2.xyz), b=cross(i.w2.xyz,i.w0.xyz), c=cross(i.w0.xyz,i.w1.xyz);
    float3 n=normalize(float3(dot(a,i.n),dot(b,i.n),dot(c,i.n))*sign(dot(i.w0.xyz,a)));
    w=wind(w,float3(i.w0.w,i.w1.w,i.w2.w));
    o.world=w.xzy;
    o.normal=n.xzy;
    float3 axis=abs(o.normal.y)<.9 ? float3(0,1,0) : float3(0,0,1);
    o.bitangent=normalize(cross(o.normal,axis));
    o.pos=mul(viewProjection,float4(w,1));
    o.pos.xy=(o.pos.xy-view.xy)*view.z;
    o.current=o.pos;
    o.previous=float4(o.pos.xyw,1);
    o.uv=i.uv;
    return o;
}

// Imported meshes carrying an actual tangent-space atlas need a UV-aligned frame.
[maxvertexcount(3)]
void leafTangents(triangle LeafVertex v[3], inout TriangleStream<LeafVertex> stream) {
    float3 p=v[1].world-v[0].world,q=v[2].world-v[0].world;
    float2 s=v[1].uv-v[0].uv,t=v[2].uv-v[0].uv;
    float det=s.x*t.y-s.y*t.x;
    float3 b=(q*s.x-p*t.x)*sign(det), tangent=(p*t.y-q*s.y)*sign(det);
    [unroll] for (uint k=0;k<3;k++) {
        LeafVertex o=v[k];
        float3 projected=b-o.normal*dot(b,o.normal);
        if(dot(projected,projected)>1e-14 && abs(det)>1e-12) {
            o.bitangent=normalize(projected);
            o.previous.w=dot(cross(o.bitangent,o.normal),tangent)<0 ? -1:1;
        }
        stream.Append(o);
    }
}
Texture2D<float4> riverMaterial : register(t1);
Texture2D<float> roadDistance : register(t3); // 길 중심까지의 거리(1 = 0.9칸)
Texture2D<float4> clouds : register(t4);
Texture2D<float> sceneDepth : register(t5);
SamplerState surfaceSampler : register(s0);
cbuffer Resolve : register(b1) {
    row_major float4x4 clipToCampaign;
    float4 exposure; // 노출, 시간, 계절(봄 0~겨울 3), 시간대(아침 1~저녁 -1)
};

struct Screen { float4 pos : SV_Position; float4 clip : TEXCOORD0; };
float3 sceneLinear(float3 srgb) {
    return lerp(srgb/12.92,pow(max(0,(srgb+.055)/1.055),2.4),step(.04045,srgb));
}
// 구름이 햇빛을 거의 다 통과시켜 그림자가 안 보인다. 전장처럼 얼룩진 그늘이 지게 대비를 키운다.
float cloudShade(float transmission) { return lerp(.58, 1, smoothstep(.87, .95, transmission)); }

float4 leafComposite(Screen i) : SV_Target {
    int3 pixel=int3(i.pos.xy,0);
    float4 leaf=riverMaterial.Load(pixel);
    clip(leaf.a-.001);
    float4 w=mul(clipToCampaign,float4(i.clip.xy,sceneDepth.Load(pixel),1));
    float direct=cloudShade(clouds.SampleLevel(surfaceSampler,w.xy/(600*w.w),0).r);
    // 이 지도에는 나무끼리 드리우는 그늘이 없다. 전장 숲의 밝기에 맞춰 낮춘다.
    float3 lit=max(0,riverLighting.Load(pixel).rgb)*direct*.45;
    if (cityRay.w) {
        // 전장 잎은 선형 광량으로 들어온다. 같은 구름 아래 수평 지면에 비친 빛을
        // 잎의 반사율과 곱해 기준을 잡고, 그보다 밝은 부분만 부드럽게 압축한다.
        float3 sky=sqrt((cityAmbient.rgb+cityFill.rgb*saturate(-cityFillRay.y))/128);
        float3 ground=.45*sky+.75*saturate(sun.z)*direct*citySun.rgb/1024;
        // 맑음과 흐림에서는 지형과 같은 강광 감쇠를 적용한다.
        if (!cityFillRay.w) ground=min(ground,sqrt(max(0,ground)));
        float3 reference=leaf.rgb*sceneLinear(ground)/exposure.x;
        const float3 weights=float3(.2126,.7152,.0722);
        float limit=max(dot(reference,weights),.0001);
        float ratio=dot(lit,weights)/limit;
        float compression=cityFillRay.w>0 ? .65 : .56;
        lit/=1+compression*max(0,ratio-1);
        // 가을의 어두운 잎만 산란광을 보충한다. 밝은 단풍과 나머지 계절은 유지한다.
        if (exposure.z==2) {
            float shade=1-smoothstep(.012,.10,dot(lit,weights)*exposure.x);
            lit*=1+shade*float3(.86,.69,.49);
        }
        // 강수 시 잎의 휘도를 유지하면서 연두색과 청록색의 채도를 낮춘다.
        lit=lerp(lit,dot(lit,weights).xxx,.38*cityFillRay.w);
    }
    return float4(lit,1);
}
// DS2 gathers opaque depth and inverts it to measure the water column in battle units.
// The travel camera uses orthographic device Z, whereas the battle camera uses reciprocal Z.
float opaqueReciprocalDepth(Screen i) : SV_Target {
    float z=sceneDepth.Load(int3(i.pos.xy,0));
    float3 farMinusNear=float3(clipToCampaign[0][2],clipToCampaign[1][2],clipToCampaign[2][2]);
    return rcp(max(1,z*length(farMinusNear)/0.0034));
}
cbuffer BattlePost : register(b2) { float4 postParams[27]; };
float postDepth(Screen i) : SV_Target {
    // The original dramatic LUT reconstructs negative view Z as B / (deviceZ + A).
    return saturate(-postParams[14].y*opaqueReciprocalDepth(i)-postParams[14].x);
}
float waterPostDepth(Screen i) : SV_Target {
    int3 pixel=int3(i.pos.xy,0);
    return riverMaterial.Load(pixel).a<.5 ? 0 : postDepth(i);
}

Texture2D<float4> waterNormal : register(t2);
SamplerState clampSurface : register(s1);
struct ReflectionHit { float4 radiance : SV_Target0; float distance : SV_Target1; };
ReflectionHit screenReflection(Screen i) {
    ReflectionHit result=(ReflectionHit)0;
    uint fullWidth,fullHeight;
    sceneDepth.GetDimensions(fullWidth,fullHeight);
    int3 pixel=int3(min(i.pos.xy*2,float2(fullWidth,fullHeight)-1),0);
    if (riverMaterial.Load(pixel).a<.5) return result;
    float2 oct=waterNormal.Load(pixel).xy*2-1;
    float3 n=float3(oct,1-abs(oct.x)-abs(oct.y));
    if(n.z<0) n.xy=(1-abs(n.yx))*sign(n.xy);
    float3 farMinusNear=float3(clipToCampaign[0][2],clipToCampaign[1][2],clipToCampaign[2][2]);
    float3 right=normalize(float3(clipToCampaign[0][0],clipToCampaign[1][0],clipToCampaign[2][0]));
    float3 up=normalize(float3(clipToCampaign[0][1],clipToCampaign[1][1],clipToCampaign[2][1]));
    n=normalize(right*n.x+up*n.y-normalize(farMinusNear)*n.z);
    float3 ray=reflect(normalize(farMinusNear),n);
    float4 w=mul(clipToCampaign,float4(i.clip.xy,sceneDepth.Load(pixel),1));
    float3 origin=w.xyz/w.w;
    float maxDistance=length(float3(clipToCampaign[0][0],clipToCampaign[1][0],clipToCampaign[2][0]));
    float previousGap=0;
    [loop] for(uint stepIndex=1;stepIndex<=32;++stepIndex) {
        float fraction=stepIndex/32.;
        float4 projected=mul(viewProjection,float4(origin+ray*(maxDistance*fraction*fraction),1));
        float2 uv=(projected.xy/projected.w-view.xy)*view.z*float2(.5,-.5)+.5;
        if(any(uv<=0) || any(uv>=1)) break;
        uint depthWidth,depthHeight;
        roadDistance.GetDimensions(depthWidth,depthHeight);
        float invDepth=roadDistance.Load(int3(int2(uv*float2(depthWidth,depthHeight)),0));
        float terrainZ=.0034/(max(invDepth,1e-10)*length(farMinusNear));
        float gap=projected.z/projected.w-terrainZ;
        if(stepIndex>1 && previousGap<0 && gap>=0) {
            result.radiance=float4(riverLighting.SampleLevel(clampSurface,uv,0).rgb,1);
            result.distance=fraction;
            break;
        }
        previousGap=gap;
    }
    return result;
}

Texture2D<float4> heightFogMask : register(t6);
Texture3D<float4> opticalProfile : register(t7);
cbuffer FogParameters : register(b3) { float4 fogParams[74]; };
#ifdef MAP_SUN
cbuffer Sun : register(b4) { float4 sunRows[3]; float4 sunTexel; }; // 한 점의 크기, 깊이 여유
Texture2D<float> sunMap : register(t8);
SamplerComparisonState sunCompare : register(s2);
#endif
// 바람에 밀려도 지도 가장자리에서 무늬가 끊기지 않도록 격자 번호를 순환한다.
float cloudCorner(float2 p,float period) {
    float3 q=frac((p.xyx-period*floor(p.xyx/period))*float3(.1031,.1030,.0973));
    q+=dot(q,q.yzx+33.33);
    return frac((q.x+q.y)*q.z);
}
float cloudNoise(float2 uv,float period) {
    float2 p=uv*period, c=floor(p), f=frac(p);
    f=f*f*(3-2*f);
    return lerp(lerp(cloudCorner(c,period),cloudCorner(c+float2(1,0),period),f.x),
                lerp(cloudCorner(c+float2(0,1),period),cloudCorner(c+1,period),f.x),f.y);
}
static const float2 cloudWind=float2(.00062,.00023);
float cloudDensity(float2 uv) {
    return .50*cloudNoise(uv,42)+.29*cloudNoise(uv+.37,91)+.16*cloudNoise(uv+.61,187)
           +.05*roadDistance.SampleLevel(surfaceSampler,uv*4,0);
}
float campaignCloud(float4 pos:SV_Position) : SV_Target {
    float2 uv=frac(pos.xy/512-exposure.y*cloudWind);
    float large=cloudDensity(uv);
    float small=cloudDensity(frac(uv*3+.39));
    // 두 크기의 구름이 겹쳐도 그늘을 두 번 곱하지 않는다.
    float cover=max(smoothstep(.48,.65,large),.82*smoothstep(.48,.68,small));
    return .97-.115*cover;
}
float4 heightFog(Screen i) : SV_Target {
    int3 pixel=int3(i.pos.xy,0);
    float4 w=mul(clipToCampaign,float4(i.clip.xy,sceneDepth.Load(pixel),1));
    float3 world=w.xzy/(w.w*.0034);
    float reciprocal=opaqueReciprocalDepth(i);
    float cameraDistance=rcp(reciprocal);
    float3 color=riverLighting.Load(pixel).rgb;
#ifdef MAP_SHADOWS
    // 정사영에서 빛 방향의 거리를 화면 좌표와 깊이로 한 번에 변환한다.
    float depth=sceneDepth.Load(pixel);
    float3 toward=mul(viewProjection,float4(cityRay.w ? sun.xyz : normalize(float3(.78,.22,.62)),0)).xyz;
    uint width,height;
    sceneDepth.GetDimensions(width,height);
    float2 pixels=toward.xy*float2(width,-float(height))*.5;
    float footprint=1/max(1,length(pixels));
    float bias=max(.004,.75*footprint);
    float jitter=frac(52.982*frac(dot(i.pos.xy,float2(.06711,.00584))));
    float shadow=0;
    [loop] for(int k=0;k<24;k++) {
        float t=(k+.45+jitter*.55)/24;
        float distance=footprint+1.65*t*t;
        int2 q=int2(i.pos.xy+pixels*distance);
        if(any(q<0)||any(q>=int2(width,height)))break;
        float gap=(depth+toward.z*distance-sceneDepth.Load(int3(q,0)))*length(clipToCampaign._m02_m12_m22);
        if(gap>bias && gap<1.6) {
            shadow=max(shadow,(1-smoothstep(.85,1.65,distance))*smoothstep(bias,bias*2.2,gap));
            if(shadow>.7)break;
        }
    }
    color*=1-shadow*(1-cityFillRay.w)*float3(.49,.46,.41);
#endif
#ifdef MAP_SUN
    float4 place=float4(w.xyz/w.w,1);
    float3 cast=float3(dot(sunRows[0],place),dot(sunRows[1],place),dot(sunRows[2],place)-sunTexel.y);
    float2 spot=cast.xy*float2(.5,-.5)+.5;
    float lit=0;
    [unroll] for(int k=0;k<4;k++)
        lit+=.25*sunMap.SampleCmpLevelZero(sunCompare,spot+sunTexel.x*(float2(k&1,k>>1)*1.5-.75),cast.z);
    color*=1-(1-lit)*(1-cityFillRay.w)*float3(.49,.46,.41);
#endif
    float2 groundUV=w.xy/(600*w.w);
    float wet=cityFillRay.w;
    float dawn=max(exposure.w,0), sunset=max(-exposure.w,0);
    float3 sunlight=1+(1-wet)*(dawn*float3(.16,.015,-.10)+sunset*float3(.21,-.09,-.23));
    float3 haze=lerp(float3(1.12,.98,.78),float3(.90,.96,1),wet)*sunlight;
    float shadeCloud=1-smoothstep(.86,.965,clouds.SampleLevel(surfaceSampler,groundUV,0).r);
    color*=lerp(float3(1.02,.88,.80),1,wet)*sunlight*(1-float3(.48,.44,.36)*shadeCloud*(1-wet));
    float mask=heightFogMask.SampleLevel(surfaceSampler,world.xz*fogParams[66].xy+fogParams[66].zw,0).r;
    [unroll] for(uint layer=0;layer<3;++layer) {
        float height=world.y;
        [unroll] for(uint k=0;k<4;++k) {
            uint idx=6+layer*20+k*5;
            height+=fogParams[idx].x*(cos(6.283185*(world.x*fogParams[idx+1].x+fogParams[idx+2].x))+
                                      cos(6.283185*(world.z*fogParams[idx+3].x+fogParams[idx+4].x)));
        }
        float4 p=fogParams[3+layer];
        float h=saturate(height*p.x+p.y);
        float amount=(1-exp(-h*h))*saturate(fogParams[layer].a)*saturate(cameraDistance*p.z+p.w);
        if(asuint(fogParams[67].x)&(1u<<layer)) amount*=mask;
        float3 fogLight=cityRay.w ? lerp(sqrt(cityAmbient.rgb/128),citySun.rgb/1024,.5) : 1;
        color=lerp(color,fogParams[layer].rgb*fogLight*haze,amount*.80);
    }
    float nativeZ=saturate(-fogParams[69].y*reciprocal-fogParams[69].x);
    float z=log(-fogParams[68].x/(nativeZ+fogParams[68].y))/log(fogParams[68].z);
    float4 optical=opticalProfile.SampleLevel(clampSurface,float3(.5,.5,z),0);
    color=lerp(color,color*optical.a+optical.rgb*haze,fogParams[68].w*.73);
    return float4(color,1);
}
float hash(float2 p) { return frac(sin(dot(p,float2(127.1,311.7)))*43758.5453); }
// 가는 물마루: 부드러운 잡음의 가운데 값이 지나는 선을 밝게 낸다.
float ripple(float2 p) {
    float2 c=floor(p),f=p-c;
    f=f*f*(3-2*f);
    float n=lerp(lerp(hash(c),hash(c+float2(1,0)),f.x),lerp(hash(c+float2(0,1)),hash(c+1),f.x),f.y);
    return 1-abs(2*n-1);
}
#ifdef MAP_REFRACTION
Texture2D<float4> submergedScene : register(t8);
Texture2D<float4> riverPaint : register(t9);
Texture2D<float4> coastPaint : register(t11);
Texture2D<float> bottomDepth : register(t12);
#endif
// 강가 윤곽(map_river_shore.inl): 음수가 물, 양수가 땅. 칸이 성겨도 꺾이지 않게 3차 곡선으로 읽는다.
Texture2D<float> shoreField : register(t13);
Texture2D<float2> waterKinds : register(t14); // 호수, 바다와 가까운 정도
float shoreAt(float2 world) {
    float2 p=world*(4096./600)-.5,c=floor(p),f=p-c,g=1-f;
    float2 w0=g*g*g/6,w1=(4-6*f*f+3*f*f*f)/6,w3=f*f*f/6,w2=1-w0-w1-w3;
    float2 a=w0+w1,b=w2+w3,p0=(c-.5+w1/a)/4096,p1=(c+1.5+w3/b)/4096;
    return a.y*(a.x*shoreField.SampleLevel(clampSurface,p0,0)+b.x*shoreField.SampleLevel(clampSurface,float2(p1.x,p0.y),0))+
           b.y*(a.x*shoreField.SampleLevel(clampSurface,float2(p0.x,p1.y),0)+b.x*shoreField.SampleLevel(clampSurface,p1,0));
}
struct DryLand { float4 target[6] : SV_Target0; };
DryLand shoreCut(Screen i) {
    float4 w=mul(clipToCampaign,float4(i.clip.xy,sceneDepth.Load(int3(i.pos.xy,0)),1));
    clip(shoreAt(w.xy/w.w));
    return (DryLand)0;
}
float4 composite(Screen i) : SV_Target {
    int2 pixel=int2(i.pos.xy);
    clip(riverMaterial.Load(int3(pixel,0)).a-0.5);
    float depth=sceneDepth.Load(int3(pixel,0));
    float4 w=mul(clipToCampaign,float4(i.clip.xy,depth,1));
    float2 world=w.xy/w.w;
    float2 uv=float2(world.x,570-world.y)/600;
    float direct=cloudShade(clouds.SampleLevel(surfaceSampler,world/600,0).r);
    float3 light=max(0,riverLighting.Load(int3(pixel,0)).rgb)*direct;
#ifdef MAP_REFRACTION
    // 수면을 그리기 전에 보존한 바닥 깊이와 현재 수면의 간격을 지도 단위로 구한다.
    uint width,height;
    sceneDepth.GetDimensions(width,height);
    float2 size=float2(width,height);
    float2 screen=i.pos.xy/size;
    float range=length(float3(clipToCampaign[0][2],clipToCampaign[1][2],clipToCampaign[2][2]));
    float surfaceZ=depth*range;
    float thickness=max(0,.0034/max(1e-8,bottomDepth.Load(int3(pixel,0)))-surfaceZ);
    float bank=shoreAt(world);
    float inland=smoothstep(-1,-.95,bank);
    // 바닥이 또렷이 비치면 얼룩져 보여 물빛을 먼저 칠한다. 강은 본래의 남색, 호수는 청록, 바다는 푸른색으로 칠하고 어귀에서 서서히 잇는다.
    float2 kind=waterKinds.SampleLevel(clampSurface,world/600,0);
    float lake=smoothstep(.25,.75,kind.x)*(1-inland);
    float ocean=max(smoothstep(0,.9,kind.y),(1-inland)*(1-lake));
    float3 tint=sceneLinear(lerp(float3(.13,.40,.42),float3(.17,.38,.52),ocean))*direct/exposure.x;
    light=lerp(light,tint,.6*max(lake,ocean));
    // 바닥은 흐린 단계로 옅게만 비춘다. 강은 윤곽까지의 간격, 호수와 바다는 깊이에 따라 물가에서 더 비친다.
    float near=lerp(exp(-thickness*3),smoothstep(-.85,0,bank),inland);
    float3 bed=lerp(submergedScene.SampleLevel(clampSurface,screen,2).rgb,
                    submergedScene.SampleLevel(clampSurface,screen,6).rgb,.7);
    light=lerp(light,bed,.07+.17*near);
    // 수면과 지면이 닿을수록 젖은 흙색을 드러내고 깊은 곳은 기존 물색을 유지한다.
    float edge=(1-smoothstep(0,.04,thickness))*.78*(1-max(inland,lake));
    // 강에서는 깊이 대신 윤곽까지의 간격으로 섞는다. 멀리서는 화소 폭만큼 넓혀 계단을 없앤다.
    float soft=max(.16,8*length(float3(clipToCampaign[0][0],clipToCampaign[1][0],clipToCampaign[2][0]))/width);
    edge=max(edge,1-smoothstep(0,soft,-bank));
    light=lerp(light,submergedScene.SampleLevel(clampSurface,screen,0).rgb,edge);
#endif
    // 길이 강과 만나는 자리는 배가 다니는 물길이다. 잔물결로만 옅게 드러낸다.
#ifdef ROAD_ATLAS
    float lane=1-smoothstep(.12,.42,roadSample(uv)*.9);
#else
    float lane=1-smoothstep(.12,.42,roadDistance.Sample(surfaceSampler,uv)*.9);
#endif
    float2 drift=exposure.y*float2(.10,.05);
    float ridge=ripple(world*float2(2.6,7)+drift*4)*.6+ripple(world*float2(6,15)-drift*7)*.4;
    float crest=smoothstep(.80,.97,ridge)*saturate(1-fwidth(world.x)*14);
    return float4(light+lane*(.055*crest+.010)*float3(.6,.78,.95)/exposure.x,1);
}

float4 sceneRadiance(Screen i) : SV_Target {
    float3 srgb=riverLighting.Load(int3(i.pos.xy,0)).rgb;
    return float4(sceneLinear(srgb)/exposure.x,1);
}
float4 downsampleRadiance(Screen i) : SV_Target {
    uint w,h;
    riverLighting.GetDimensions(w,h);
    return riverLighting.SampleLevel(surfaceSampler,min(i.pos.xy*2,float2(w,h)-.5)/float2(w,h),0);
}

float noise(float2 p) {
    float2 cell=floor(p), f=p-cell; f=f*f*(3-2*f);
    float4 h=frac(sin(float4(0,1,57,58)+dot(cell,float2(1,57)))*43758.5453);
    return lerp(lerp(h.x,h.y,f.x),lerp(h.z,h.w,f.x),f.y);
}

TextureCube<float4> battleSky : register(t6);
Texture2D<float4> border : register(t7); // tools/wind-travel/roads.py: 윤곽 밖 거리(y), 땅 높이(z)

float vapor(float2 p) {
    float sum=0, weight=.5;
    [unroll] for (uint k=0;k<5;++k) { sum+=weight*noise(p); p=float2(.8*p.x-.6*p.y,.6*p.x+.8*p.y)*2.03+11.3; weight*=.5; }
    return sum;
}
float away(float2 at) {
    // 윤곽을 흐트러뜨려 반듯한 가장자리가 안 보이게 한다.
    at+=26*(float2(noise(at*.045+2.7),noise(at*.045+9.1))-.5)+9*(float2(noise(at*.16+5.3),noise(at*.16+1.9))-.5);
    return border.SampleLevel(surfaceSampler,clamp(at/600,.001,.999),0).y*85-21.33;
}
// 운해: 높이가 다른 얇은 구름 층을 겹친다. 단단한 겉면이 없어 산처럼 보이지 않는다.
float4 borderClouds(Screen i, float3 ground) {
    float3 ahead=normalize(float3(clipToCampaign[0][2],clipToCampaign[1][2],clipToCampaign[2][2]));
    float2 lean=ahead.xy/ahead.z;
    float outside=away(ground.xy);
    float2 highest=ground.xy+lean*(15-ground.z);
    if (max(outside,away(highest))<-14) return 0;
    float3 color=0;
    float clear=1;
    [loop] for (int k=5;k>=0;--k) {
        float z=4+k*2.2;
        float2 at=ground.xy+lean*(z-ground.z);
        float2 drift=exposure.y*float2(.10,.04)*(1+.3*k);
        float2 q=(at+drift)*(.030+.004*k)+k*5.7;
        q+=1.6*float2(noise(q*1.3+3.1),noise(q*1.3+8.7)); // 결을 휘어 뭉치지 않게 한다.
        float n=vapor(q);
        float cover=smoothstep(-13,24,away(at));
        float amount=smoothstep(.78-.75*cover,1.12-.75*cover,n)*lerp(.75,.45,k/5.)*saturate((z-ground.z)*.4+.3);
        color+=clear*amount*lerp(float3(.20,.27,.36),float3(.60,.63,.66),saturate(n*2.6-.80+k*.03));
        clear*=1-amount;
    }
    // 맨 아래에 고른 안개를 깔아 멀리 나간 땅은 완전히 가린다.
    float mist=smoothstep(0,24,outside+8*noise(ground.xy*.06));
    color+=clear*mist*float3(.34,.40,.47);
    clear*=1-mist;
    return float4(color/max(1-clear,1e-4)/exposure.x,1-clear);
}

// 지도 바깥의 운해와 먼 곳의 안개만 합성한다.
float4 aerial(Screen i) : SV_Target {
    float4 w=mul(clipToCampaign,float4(i.clip.xy,sceneDepth.Load(int3(i.pos.xy,0)),1));
    float4 wall=borderClouds(i,w.xyz/w.w);
    float edge=smoothstep(.3,1.1,i.clip.y);
    float4 center=mul(clipToCampaign,float4(0,0,.5,1));
    float2 p=i.clip.xy*float2(1.3,2.1)+center.xy/center.w*.025+float2(exposure.y*.03,0);
    float wisp=0, weight=.5;
    [unroll] for (uint k=0;k<5;++k) { wisp+=weight*noise(p); p=p*2.03+17.3; weight*=.5; }
    // 위쪽의 옅은 구름과 지도 가장자리의 운해에 같은 하늘빛을 쓴다.
    float north=smoothstep(205,375,center.y/center.w);
    float3 tint=float3(.96,.98,1.01);
    float haze=.035, density=.16;
    if (exposure.z==0) {
        tint=float3(1.14,1.07,.96);
        haze=.06; density=.18;
    } else if (exposure.z==2) {
        tint=float3(1.16,1,.80);
        haze=.045; density=.14;
    } else if (exposure.z==3) {
        tint=lerp(float3(.89,1,1.08),float3(.85,.95,1.12),north);
        haze=.07+.04*north; density=.22;
    }
    float thin=(haze+smoothstep(.42,.85,wisp)*density)*edge*(1-wall.a);
    float3 skyRadiance=battleSky.SampleLevel(surfaceSampler,float3(0,1,0),5).rgb;
    float wet=cityFillRay.w;
    float3 light=1+(1-wet)*(max(exposure.w,0)*float3(.15,.01,-.12)+max(-exposure.w,0)*float3(.31,-.16,-.38));
    float3 ambient=tint*(wall.rgb*wall.a+skyRadiance*thin);
    float alpha=wall.a+thin;
    return float4(light*ambient/max(alpha,1e-4),alpha);
}
