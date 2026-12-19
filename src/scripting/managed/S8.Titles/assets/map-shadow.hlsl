// 외출 지도 「중」의 그림자 깊이. 정점 배치는 map-view.hlsl 과 같다.
cbuffer Sun : register(b4) { float4 sunRows[3]; float4 sunTexel; };
Texture2D leafColor : register(t0);
SamplerState leafSampler : register(s0);

struct Caster
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
    float4 world0 : WORLD0;
    float4 world1 : WORLD1;
    float4 world2 : WORLD2;
};
struct Cast { float4 position : SV_Position; float2 uv : TEXCOORD0; };

Cast sunDepth(Caster input)
{
    float4 local = float4(input.position, 1);
    float4 world = float4(dot(input.world0, local), dot(input.world1, local), dot(input.world2, local), 1);
    Cast output;
    output.position = float4(dot(sunRows[0], world), dot(sunRows[1], world), dot(sunRows[2], world), 1);
    output.uv = input.uv;
    return output;
}

void sunLeaf(Cast input) { clip(leafColor.Sample(leafSampler, input.uv).a - .35); }
