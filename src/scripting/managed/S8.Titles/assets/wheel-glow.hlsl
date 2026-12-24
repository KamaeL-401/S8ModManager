#ifdef WHEEL_ATLAS
#include "pungun-direct.hlsli"
#endif
struct Fragment {
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;
};
[maxvertexcount(12)]
void Spread(triangle Fragment input[3], inout TriangleStream<Fragment> output) {
    const float2 directions[4] = {
        float2(.707,.707), float2(-.707,.707), float2(.707,-.707), float2(-.707,-.707)
    };
    for (uint direction = 0; direction < 4; ++direction) {
        for (uint vertex = 0; vertex < 3; ++vertex) {
            Fragment fragment = input[vertex];
            fragment.position.xy += directions[direction] * float2(0.0115, 0.0204) * fragment.position.w;
            output.Append(fragment);
        }
        output.RestartStrip();
    }
}
cbuffer Brightness : register(b0) { float brightness; float equipped; };
Texture2D<float4> art : register(t0);
SamplerState linearClamp : register(s0);
float4 Glow(Fragment fragment) : SV_Target {
#ifdef WHEEL_ATLAS
    float4 color = atlasSample(fragment.uv,brightOffset);
#else
    float4 color = art.Sample(linearClamp, fragment.uv);
#endif
    float gold = smoothstep(0.38, 0.83, min(color.r, color.g));
    float rim = lerp(0.50, 0.20, equipped);
    float3 glow = lerp(float3(1.0, 0.86, 0.36), float3(0.78, 0.53, 1.0), equipped);
    return float4(glow, color.a * gold * brightness * rim);
}
