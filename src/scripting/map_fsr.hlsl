// AMD FidelityFX FSR 1.0, 32비트 경로. 지도 합성 결과의 비선형 색을 그대로 읽는다.
#define A_GPU 1
#define A_HLSL 1
#include "../../third_party/fsr1/ffx_a.h"
Texture2D<float4> sourceMap : register(t0);
Texture2D<float4> dryMap : register(t1);
SamplerState edgeSampler : register(s0);
RWTexture2D<float4> result : register(u0);
cbuffer Size : register(b0) {
    uint2 inputSize, outputSize;
    float dryWeight;
};
#ifdef UPSCALE
#define FSR_EASU_F 1
#define CHANNEL(name,method) \
float4 name(float2 uv) { \
    float4 c=sourceMap.method(edgeSampler,uv); \
    [branch] if(dryWeight>0)c=lerp(c,dryMap.method(edgeSampler,uv),dryWeight); \
    return c; \
}
CHANNEL(FsrEasuRF,GatherRed)
CHANNEL(FsrEasuGF,GatherGreen)
CHANNEL(FsrEasuBF,GatherBlue)
#else
#define FSR_RCAS_F 1
float4 FsrRcasLoadF(int2 p) {
    return sourceMap.Load(int3(clamp(p,int2(0,0),int2(outputSize)-1),0));
}
void FsrRcasInputF(inout float r,inout float g,inout float b) {}
#endif
#include "../../third_party/fsr1/ffx_fsr1.h"

[numthreads(8,8,1)]
void main(uint3 id : SV_DispatchThreadID) {
    if(any(id.xy>=outputSize))return;
    uint4 c0;
    float3 rgb;
#ifdef UPSCALE
    uint4 c1,c2,c3;
    FsrEasuCon(c0,c1,c2,c3,inputSize.x,inputSize.y,inputSize.x,inputSize.y,outputSize.x,outputSize.y);
    FsrEasuF(rgb,id.xy,c0,c1,c2,c3);
#else
    FsrRcasCon(c0,.5);
    FsrRcasF(rgb.r,rgb.g,rgb.b,id.xy,c0);
#endif
    result[id.xy]=float4(rgb,1);
}

