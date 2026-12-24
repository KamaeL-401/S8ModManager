#define WHEEL_ATLAS
#include "pungun-direct.hlsli"
float4 main(float4 position:SV_Position,float2 uv:TEXCOORD0):SV_Target {
    return atlasSample(uv,offset);
}
