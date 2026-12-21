// 전국도 상·최상 품질. 지면 삼각형에 전장 풀 한 포기의 원본 여덟 면을 펼친다.
#include "map-view.hlsl"
cbuffer GrassShape : register(b3) {
    float4 blade[32];
    float4 leafUV[32];
    float4 options;
    float4 cities[67];
};
struct GrassPoint {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
    float3 tint : COLOR0;
};
[maxvertexcount(32)]
void grassPatch(triangle VertexOutput tri[3], inout TriangleStream<GrassPoint> strip) {
    float density=smoothstep(26,85,1920*length(viewProjection[0].xyz));
    float3 center=(tri[0].world+tri[1].world+tri[2].world)/3;
    float4 clipPos=mul(viewProjection,float4(center,1));
    if(density==0 || any(abs(clipPos.xy)>1.18))return;
    uint2 cell=(uint2)round(center.xy*64);
    uint3 h=(cell.x*1664525u+cell.y*1013904223u)^uint3(0x239b961bu,0xab0e9789u,0x38b34ae5u);
    h^=h>>16;
    h*=0x7feb352du;
    h^=h>>15;
    h*=0x846ca68bu;
    h^=h>>16;
    float3 rnd=(h&0x00ffffffu)/16777216.0;
    if(rnd.z>density)return;
    float3 root=lerp(tri[0].world,lerp(tri[1].world,tri[2].world,rnd.x),sqrt(rnd.y));
    float2 uv=float2(root.x,570-root.y)/600;
    float3 groundColor=baseMap.SampleLevel(mapSampler,uv,0).rgb;
    if(options.y>0) {
        float2 tile=frac(uv)*16;
        uint slot=groundSlots.Load(int3(uint2(tile),0));
        if(slot)groundColor=groundPages.SampleLevel(mapSampler,float3((frac(tile)*512+16)/544,(slot-1)*2),0).rgb;
    }
    float green=groundColor.g-groundColor.r;
    if(groundColor.g<max(.14,groundColor.b*1.14) || green<-.045)return;
    float road=options.x>0?roadBilinear(uv,0):roadDistance.SampleLevel(mapSampler,uv,0);
    float tropical=tropicalWeight(root.xy);
    if(road*.9<.47)return;
    float patch=habitat(root.xy);
    float growth=smoothstep(-.27,.17,patch+.24*tropical+green*4+.044);
    float coverage=growth*lerp(.24,1,smoothstep(-.01,.032,green));
    if(motion.w==4) {
        float region=snowCover(root.y,0,0)*(1-tropical);
        float depth=winterDepth(root,region,patch);
        coverage*=lerp(.45*(1-smoothstep(.42,.70,depth)),1,tropical);
    }
    if(float(h.x>>24)>=256*coverage)return;
    [loop] for(uint city=0;city<(uint)options.z;++city)
        if(all(abs(root.xy-cities[city].xy)<2.03))return;
    float sn,cs;
    sincos(rnd.z*47+root.y,sn,cs);
    float vigor=smoothstep(-.055,.36,patch+.24*tropical+green*5+.22*(rnd.y-.5));
    if(motion.w==4)vigor*=tropical;
    float scale=(.00074+.00085*frac(rnd.x*23))*smoothstep(0,.28,density)*lerp(.69,1,vigor);
    float shade=cloudShade(cloudTransmission.SampleLevel(mapSampler,root.xy/600,0).r);
    const float3 meadowTints[4]={float3(104,127,69),float3(77,107,57),float3(137,106,57),float3(110,102,84)};
    float3 meadow=lerp(meadowTints[(uint)motion.w-1],meadowTints[1],tropical);
    float tone=dot(groundColor,float3(.213,.715,.072));
    float3 foliage=lerp(float3(151,126,75),meadow,vigor);
    float3 tint=lerp(groundColor,foliage*(tone/128),lerp(.86,.42,tropical))*(.85+.45*shade);
    [loop] for(uint i=0;i<32;i++) {
        uint j=(i&~3u)+((i&3)==2?3:(i&3)==3?2:(i&3));
        float3 p=blade[j].xyz;
        float height=p.y*lerp(.62,1,vigor);
        float3 world=root+float3(cs*p.x-sn*p.z,sn*p.x+cs*p.z,height-5)*scale;
        world.x+=.009*sin(view.w*2+root.x*4+root.y)*saturate(p.y/80);
        GrassPoint o;
        o.pos=mul(viewProjection,float4(world,1));
        o.uv=leafUV[j].xy;
        o.tint=tint*(cityRay.w ? .45*skylight(float3(0,0,1))+.75*saturate(sun.z)*sunlight() : 1)*(.63+.67*saturate(p.y/80));
        strip.Append(o);
        if((i&3)==3)strip.RestartStrip();
    }
}
float4 grassColor(GrassPoint i) : SV_Target {
    float4 sampleColor=baseMap.Sample(mapSampler,i.uv);
    clip(sampleColor.a-.52);
    return float4(i.tint*(.48+sampleColor.rgb*1.35),1);
}

