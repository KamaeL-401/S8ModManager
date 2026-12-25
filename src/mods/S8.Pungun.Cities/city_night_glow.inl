// The captured opaque and water lighting programs read different layers of the
// emissive G-buffer. Run the lamp contribution in the same invocation as the
// native light resolve so the two results always reach the same render target.
int city_lighting_layer(const void* bytes,SIZE_T n) {
    static constexpr BYTE hashes[][16]={
        {0xa9,0xef,0x6f,0x38,0xd4,0x94,0x1f,0x1f,0xde,0xff,0xa8,0x25,0xa6,0x7e,0xb2,0x5f},
        {0x98,0x7c,0x41,0xb5,0x23,0x4a,0xc8,0xe6,0xf3,0x82,0xf1,0x74,0xda,0x88,0x80,0xce},
        // Jiangnan binds a caustics map before the opaque G-buffer inputs,
        // and a transmission map before the reflection inputs.
        {0x97,0xb4,0x40,0x03,0x89,0x90,0x3a,0x90,0x57,0xd0,0xa8,0x17,0xb2,0x6e,0x83,0xa4},
        {0x1a,0xc7,0x2b,0x95,0x4b,0x41,0x3c,0x10,0x96,0x2f,0x3f,0x70,0x8a,0x0f,0xaf,0x99}
    };

    if (!bytes || n<32 || n%4) return -1;

    for(int i=0;i<std::size(hashes);++i)
        if (!memcmp(static_cast<const BYTE*>(bytes)+4,hashes[i],16)) return i;
    return -1;
}

constexpr char lamp_resolve_ps[]=R"(
Texture2DArray<float3> emission : register(EMISSION_SLOT);
Texture2D<float> depth : register(DEPTH_SLOT);
Texture2D<float4> albedo : register(ALBEDO_SLOT);
SamplerState filtered : register(FILTER_SLOT);

// The native resolve reconstructs the receiver from clip XY and its own depth layer.
cbuffer CityLight : register(b0) {
#if LAYER == 0
    row_major float4x4 projectionToWorld : packoffset(c24);
#else
    row_major float4x4 projectionToWorld : packoffset(c27);
#endif
};
float torchSignal(float3 e) {
    return e.r==0 && e.g==0 && e.b<=.00027 ? e.b*131072 : 0;
}
float2 lampEnergy(float3 e) {
    float err=abs(e.g-.25*e.r)+abs(e.b-.015625*e.r);
    return float2(max(0,e.r-12*err),max(0,torchSignal(e)-1));
}
bool atTorchMount(float2 clip,float depthValue) {
    float4 h=mul(float4(clip,depthValue,1),projectionToWorld);
    float3 world=h.xyz/h.w;
    // Source mesh coordinates of the bracket cup, in workshop/barracks pairs.
    const float3 mounts[20]={
        float3(-4622,464,516),float3(-4050,464,517),float3(5167,512,4090),float3(7148,489,4095),
        float3(-6227,381,7874),float3(-5061,381,7874),float3(13606,396,6943),float3(15014,396,6943),
        float3(-5319,262,4594),float3(-4065,262,4594),float3(4886,257,4820),float3(6074,257,4820),
        float3(-9628,388,15760),float3(-8441,387,15760),float3(14382,334,6844),float3(16010,334,6844),
        float3(-4663,352,1947),float3(-4157,352,1947),float3(6252,481,5279),float3(7946,480,5278)
    };
    float nearDist=1e20;
    [unroll] for(int i=0;i<20;++i) {
        float3 delta=(world-mounts[i])*float3(1,.60,1);
        nearDist=min(nearDist,dot(delta,delta));
    }
    return nearDist<190*190;
}
float4 main(float4 pos:SV_Position,float2 clip:TEXCOORD0):SV_Target {
    uint w,h,layers; emission.GetDimensions(w,h,layers);
    float2 texel=1/float2(w,h);
    int2 pixel=int2(pos.xy);
    float z=depth.Load(int3(pixel,0));
    float3 source=emission.Load(int4(pixel,LAYER,0));
    float2 core=lampEnergy(source);
    float2 halo=0, spill=0;
    // Each linear tap integrates adjacent texels, including small sprite lights.
    const float offset[5]={-3.5,-1.5,0,1.5,3.5};
    const float weight[5]={.12,.24,.28,.24,.12};
    float scale=clamp(h/1080.0,.65,1.75);
    [unroll] for(int y=0;y<5;y++) {
        [unroll] for(int x=0;x<5;x++) {
            float2 tap=clamp(pos.xy+float2(offset[x],offset[y])*scale,.5,float2(w,h)-.5)*texel;
            float2 e=lampEnergy(emission.SampleLevel(filtered,float3(tap,LAYER),0));
            halo+=weight[x]*weight[y]*e;
        }
    }
    const float2 ring[8]={float2(1,0),float2(-1,0),float2(0,1),float2(0,-1),
        float2(.707,.707),float2(-.707,.707),float2(.707,-.707),float2(-.707,-.707)};
    [unroll] for(int i=0;i<8;i++) {
        float2 p=clamp(pos.xy+ring[i]*7*scale,.5,float2(w,h)-.5);
        float2 e=lampEnergy(emission.SampleLevel(filtered,float3(p*texel,LAYER),0));
        float d=depth.Load(int3(int2(p),0));
        spill+=.125*e*saturate(1-abs(z-d)/max(1e-6,.025*z));
    }
    float useTorch=0;
    [branch] if (torchSignal(source)+halo.y+spill.y>0 && z>0)
        useTorch=atTorchMount(clip,z)?1:0;
    float reflectedLight=spill.x+useTorch*spill.y;
    float3 reflected=(z>0 ? reflectedLight : 0)*sqrt(saturate(albedo.Load(int3(pixel,0)).rgb))*float3(1.8,.83,.23);
    float3 light=(core.x+useTorch*core.y)*float3(2.8,1.9,.7)+(halo.x+useTorch*halo.y)*float3(.8,.38,.13)+reflected;
    float bracket=saturate(torchSignal(source))*useTorch;
    return float4(light,1-.64*bracket);
})";

std::span<const UINT> shader_program(const Words& container) {
    if(container.size()<9 || container[7]>container.size()-8) return {};
    for(UINT i=0;i<container[7];++i) {
        size_t pos=container[8+i]/4;
        if(pos+2>container.size() || container[pos+1]>(container.size()-pos-2)*4) return {};
        if(container[pos]==0x58454853 || container[pos]==0x52444853)
            return std::span(container).subspan(pos+2,container[pos+1]/4);
    }

    return {};
}

Words compile_lamp_resolve(int layer) {
    constexpr struct { const char *emission,*depth,*albedo,*sampler,*slice; } bindings[]={
        {"t7","t3","t4","s2","0"},{"t8","t4","t5","s2","1"},
        {"t8","t4","t5","s1","0"},{"t9","t5","t6","s2","1"}
    };

    if (layer<0 || layer>=std::size(bindings)) return {};

    const auto& b=bindings[layer];
    const D3D_SHADER_MACRO defs[]={
        {"EMISSION_SLOT",b.emission},{"DEPTH_SLOT",b.depth},
        {"ALBEDO_SLOT",b.albedo},{"FILTER_SLOT",b.sampler},{"LAYER",b.slice},{nullptr,nullptr}
    };

    ComPtr<ID3DBlob> blob;
    if(FAILED(D3DCompile(lamp_resolve_ps,sizeof lamp_resolve_ps-1,nullptr,defs,nullptr,"main","ps_5_0",
                         D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&blob,nullptr))) return {};

    Words code(blob->GetBufferSize()/4);
    memcpy(code.data(),blob->GetBufferPointer(),blob->GetBufferSize());
    return code;
}

// Both programs use v0.xy for SV_Position. The lamp tail only reads SRVs and
// a sampler already declared by the native shader. Its temporaries can reuse
// native registers after the final native RGB and alpha have been saved.
bool append_lamp_resolve(std::span<const UINT> native,std::span<const UINT> lamp,Words& output) {
    if(native.size()<3 || lamp.size()<3 || native.front()!=lamp.front()) return false;

    auto visit=[](std::span<const UINT> program,auto&& fn) {
        for(size_t i=2;i<program.size();) {
            const size_t n=(program[i]>>24)&127;
            if(!n || n>program.size()-i || !fn(program.subspan(i,n),i+n==program.size())) return false;
            i+=n;
        }

        return true;
    };

    UINT maxTemps=0;
    auto count=[&](std::span<const UINT> ins,bool) {
        if((ins[0]&2047)==104 && ins.size()==2) maxTemps=std::max(maxTemps,ins[1]);
        return true;
    };

    if(!visit(native,count)||!visit(lamp,count)||!maxTemps||maxTemps>4093) return false;

    output.assign(native.begin(),native.begin()+2);
    auto append=[&](std::span<const UINT> ins,bool last,bool tail) {
        UINT code=ins[0]&2047;
        if(code==62) return last && ins.size()==1;
        if(tail && (code>=88 && code<=106)) return true; // dcl_* in this ps_5_0 program

        Words copy(ins.begin(),ins.end());
        if(code==104) copy[1]=maxTemps+2;
        if(code<88 || code>106) {
            size_t operand=1;
            while(operand<copy.size() && (copy[operand-1]&0x80000000u)) ++operand;
            if(operand+1<copy.size() && (copy[operand]&0xffff000u)==0x102000 && copy[operand+1]==0) {
                copy[operand]-=0x2000;
                copy[operand+1]=maxTemps+(tail?1:0);
            }
        }

        output.insert(output.end(),copy.begin(),copy.end());
        return true;
    };

    if(!visit(native,[&](auto ins,bool last){return append(ins,last,false);}) ||
       !visit(lamp,[&](auto ins,bool last){return append(ins,last,true);})) return false;

    output.insert(output.end(),{op(50,9),0x102072,0,temp_src,maxTemps,0x100ff6,maxTemps+1,temp_src,maxTemps+1,
                                op(54,5),0x102082,0,temp_src,maxTemps,op(62,1)});
    output[1]=UINT(output.size());
    return true;
}

Words lighting_container(const Words& native,int layer) {
    static const Words programs[]={
        compile_lamp_resolve(0),compile_lamp_resolve(1),
                                  compile_lamp_resolve(2),compile_lamp_resolve(3)
    };

    if (layer<0 || layer>=std::size(programs)) return {};

    const auto lamp=shader_program(programs[layer]);
    if(lamp.empty()) return {};

    return rewrite_pixel_container(native,[&](auto code,Words& out){return append_lamp_resolve(code,lamp,out);});
}
