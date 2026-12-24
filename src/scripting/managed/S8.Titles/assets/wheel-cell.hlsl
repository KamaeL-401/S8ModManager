#ifdef WHEEL_ATLAS
#include "pungun-direct.hlsli"
#endif
cbuffer Brightness : register(b0) { float brightness; float equipped; };
Texture2D<float4> normalArt : register(t0);
Texture2D<float4> brightArt : register(t1);
SamplerState linearClamp : register(s0);
float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
#ifdef WHEEL_ATLAS
    float4 normal = atlasSample(uv,offset);
    float4 bright = atlasSample(uv,brightOffset);
#else
    float4 normal = normalArt.Sample(linearClamp, uv);
    float4 bright = brightArt.Sample(linearClamp, uv);
#endif
    normal.rgb *= lerp(1.0, 0.86, equipped);
    float highlight = smoothstep(0.10, 0.66, min(bright.r, bright.g));
    bright.rgb = lerp(bright.rgb, float3(1.0, 0.97, 0.62), 0.32 + highlight * 0.58);
    float3 uniqueHighlight = lerp(normal.rgb, float3(0.46, 0.83, 1.0), 0.28);
    float4 color = float4(lerp(normal.rgb, lerp(uniqueHighlight, bright.rgb, bright.a), brightness), normal.a);
    float ink = smoothstep(0.20, 0.78, dot(color.rgb, float3(0.2126, 0.7152, 0.0722)));
    float3 active = lerp(float3(0.24, 0.12, 0.38), float3(1.0, 0.91, 0.78), ink);
    color.rgb = lerp(color.rgb, active, equipped);
    clip(color.a - 0.001);
    return color;
}
