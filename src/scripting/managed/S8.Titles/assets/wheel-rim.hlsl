#ifdef RIM_ATLAS
#include "pungun-direct.hlsli"
#endif
Texture2D<float4> art : register(t0);
SamplerState linearBorder : register(s0);
RWTexture2D<float4> image : register(u0);
cbuffer Parameters : register(b0) { float sine; float cosine; };
[numthreads(16, 16, 1)]
void main(uint3 thread : SV_DispatchThreadID) {
  uint2 pixel = thread.xy;
  if (pixel.y >= 1080) return;
  float2 ndc = (float2(pixel) + 0.5) / float2(1920, 1080) * float2(2, -2) + float2(-1, 1);
  float z = (6.72069645 - ndc.y * 49.94641876) / (1.84819031 - ndc.y * 0.77137327);
  float x = ndc.x * (49.94641876 - z * 0.77137327) / 1.63361871;
  float2 uv = float2(x * cosine - z * sine, x * sine + z * cosine) / 47.45438385 + 0.5;
#ifdef RIM_ATLAS
    image[pixel] = atlasSample(uv,0);
#else
  image[pixel] = art.SampleLevel(linearBorder, uv, 0);
#endif
}
