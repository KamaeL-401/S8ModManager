// 같은 프레임의 원작 강수 전후 차이에서 빗줄기의 경계와 굴절 방향을 얻는다.
Texture2D<float4> wet : register(t0);
Texture2D<float4> dry : register(t1);
SamplerState edge : register(s0);
RWTexture2D<float4> result : register(u0);

float coverage(int2 p) {
    float3 delta = abs(wet.Load(int3(p,0)).rgb - dry.Load(int3(p,0)).rgb);
    return saturate(max(delta.r,max(delta.g,delta.b))*3.0);
}

[numthreads(8,8,1)]
void main(uint3 id : SV_DispatchThreadID) {
    uint w,h;
    result.GetDimensions(w,h);
    if (id.x>=w || id.y>=h) return;
    int2 p=id.xy;
    float4 bg=dry.Load(int3(p,0));
    float mask=coverage(p);
    [branch] if (mask>0) {
        int2 dx=int2(1,0), dy=int2(0,1), last=int2(w,h)-1;
        float2 gradient=float2(coverage(min(p+dx,last))-coverage(max(p-dx,0)),
                               coverage(min(p+dy,last))-coverage(max(p-dy,0)));
        float2 bend=(gradient+float2(0.08,0.18)*mask)*(h/1080.0);
        float3 through=dry.SampleLevel(edge,(p+0.5+1.65*bend)/float2(w,h),0).rgb;
        float rim=dot(gradient,float2(-0.6,0.8));
        float3 reflected=through*(1+0.10*rim)+(1-through)*(0.045+0.14*saturate(rim));
        bg.rgb=lerp(bg.rgb,reflected,mask);
    }
    result[p]=bg;
}
