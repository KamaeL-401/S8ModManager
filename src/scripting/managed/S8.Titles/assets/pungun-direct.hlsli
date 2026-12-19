#if defined(ROAD_ATLAS)
ByteAddressBuffer roadAtlas : register(t10);
float roadPixel(uint2 xy,uint mip) {
    uint w=8192u>>mip;
    xy&=w-1;
    uint p;
    if (mip<10) {
        uint start=4063232u+(2097152u-(2097152u>>(2*mip)))/3u;
        uint addr=start+2*((xy.y>>4)*(w>>4)+(xy.x>>4));
        uint tile=(roadAtlas.Load(addr&~3u)>>((addr&2)*8))&65535;
        p=((tile>>7)*16+(xy.y&15))*2048+(tile&127)*16+(xy.x&15);
    } else {
        p=4762282u+(256u-(256u>>(2*(mip-10))))/3u+xy.y*w+xy.x;
    }
    return ((roadAtlas.Load(p&~3u)>>((p&3)*8))&255)/255.0;
}
float roadBilinear(float2 uv,uint mip){
    float2 p=frac(uv)*(8192u>>mip)-0.5;
    uint2 q=uint2(int2(floor(p)));
    float2 f=frac(p);
    return lerp(lerp(roadPixel(q,mip),roadPixel(q+uint2(1,0),mip),f.x),
                lerp(roadPixel(q+uint2(0,1),mip),roadPixel(q+1,mip),f.x),f.y);
}
float roadSample(float2 uv){
    float2 dx=ddx(uv)*8192,dy=ddy(uv)*8192;
    float level=clamp(.5*log2(max(1,max(dot(dx,dx),dot(dy,dy)))),0,13);
    uint m=uint(level);
    return lerp(roadBilinear(uv,m),roadBilinear(uv,min(m+1,13u)),frac(level));
}
#else
ByteAddressBuffer sheet : register(t0);
#if defined(WHEEL_ATLAS)
cbuffer Artwork:register(b4){uint width,height,offset,brightOffset;}
#endif
float4 unpackColor(uint c) {
    return float4((c>>16)&255,(c>>8)&255,c&255,c>>24)/255.0;
}
float4 atlasPixel(int2 pos,uint start){
#if defined(WHEEL_ATLAS)
    uint2 q=uint2(clamp(pos,0,int2(width,height)-1));
    uint addr=start+2*((q.y/8)*(width/8)+q.x/8);
    uint tile=(sheet.Load(addr&~3u)>>((addr&2)*8))&65535;
    uint index=tile*64+(q.y%8)*8+q.x%8;
#else
    if(any(pos<0)||any(pos>=1024))return 0;
    uint addr=786432+2*(pos.y*1024+pos.x);
    uint index=((sheet.Load(addr&~3u)>>((addr&2)*8))&65535)
        +65536*((pos.y>=512?1:0)+(pos.y>=768?1:0));
#endif
    return unpackColor(sheet.Load(index*4));
}
float4 atlasSample(float2 uv,uint start){
#if defined(WHEEL_ATLAS)
    float2 p=uv*float2(width,height)-.5;
#else
    float2 p=uv*1024-.5;
#endif
    int2 q=int2(floor(p));
    float2 f=frac(p);
    return lerp(lerp(atlasPixel(q,start),atlasPixel(q+int2(1,0),start),f.x),
                lerp(atlasPixel(q+int2(0,1),start),atlasPixel(q+1,start),f.x),f.y);
}
#endif
