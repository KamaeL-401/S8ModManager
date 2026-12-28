// Keep the game's interpolation, sprite animation, material outputs and alpha test.
// Sample a second atlas with the original albedo coordinates and sampler.
using Words = std::vector<UINT>;
constexpr UINT temp_dest=0x1000f2, temp_src=0x100e46, output_dest=0x1020f2;
constexpr UINT op(UINT code,UINT length) {return code | (length << 24);}

// City albedo textures normally contain only [0,1]. The night SRV carries
// scene-linear lamp radiance above one, through the game's ordinary t0 binding.
bool emissive_program(std::span<const UINT> input, Words& out, bool legacyEmission=true, bool foamOnly=false) {
    if(input.size()<4 || input[1]!=input.size() || (input[0]>>16)!=0) return false;

    UINT temps=0, mask=0;
    bool sampled=false;
    out.assign(input.begin(),input.begin()+2);

    for(size_t at=2;at<input.size();) {
        UINT code=input[at]&2047, length=(input[at]>>24)&127;
        if(!length || length>input.size()-at) return false;

        Words inst(input.begin()+at,input.begin()+at+length);
        size_t d=1;
        while(d<length && inst[d-1]&0x80000000u) ++d;
        if(code==104 && length==2) {
            temps=inst[1];
            inst[1]+=3;
        }

        if(code==101 && length==3 && inst[2]==3) mask=inst[1]&0xf0;
        if(!foamOnly && code < 88 && d+1<length && (inst[d]&0xffff000u)==0x102000 && inst[d+1]==3) {
            inst[d]-=0x2000;
            inst[d+1]=temps+1;
        }

        if(!foamOnly && code==62) {
            if(!sampled || !mask || at+length!=input.size()) return false;

            // Tag wall fixtures in the blue emissive lane below display intensity.
            out.insert(out.end(),{op(50,9),0x100042,temps+1,0x100ff6,temps,
                                  0x4001,0x37000000,0x100aa6,temps+1});
            out.insert(out.end(),{op(54,5),(output_dest&~0xf0u)|mask,3,temp_src,temps+1});
            out.insert(out.end(),{op(50,12),(output_dest&~0xf0u)|(mask&0x70),3,0x100006,temps,
                                  0x4002,0x3f800000,0x3e800000,0x3c800000,0,temp_src,temps+1});
        }

        if(!sampled && (code==69 || code==72 || code==73 || code==74) && d+7<length &&
           (inst[d]&0xffff000u)==0x100000 && (inst[d]&0x70)==0x70 &&
           inst[d+4]==0x107e46 && inst[d+5]==0 && temps) {
            const UINT dest=inst[d], reg=inst[d+1];
            inst[d]=temp_dest;
            inst[d+1]=temps+2;
            out.insert(out.end(),inst.begin(),inst.end());
            // 음수 알파는 건업의 빈 물결 부분에만 쓴다. 일반 재질과 야간 발광은 그대로 통과한다.
            out.insert(out.end(),{op(49,7),0x100082,temps,0x100ff6,temps+2,0x4001,0,
                                  op(13,3)|0x40000u,0x100ff6,temps});
            out.insert(out.end(),{op(54,5),dest,reg,temp_src,temps+2});
            // 대도시 단독 실행은 음수인 포말 배경만 지우고 원래 색과 출력을 유지한다.
            if (foamOnly) {
                sampled=true;
                at+=length;
                continue;
            }
            out.insert(out.end(),{op(0,7),0x100082,temps,0x100ff6,temps+2,0x4001,0xbf800000});
            out.insert(out.end(),{op(52,7),0x100082,temps,0x100ff6,temps,0x4001,0});
            if (dest&0x80) out.insert(out.end(),{op(54,5)|0x2000u,0x100082,reg,0x100ff6,temps+2});

            // max(sample.rgb - 1, 0) recovers light. Saturate the diffuse
            // channels before the original lighting calculations, keeping native alpha.
            out.insert(out.end(),{op(0,10),0x100072,temps,temp_src,reg,0x4002,
                                  0xbf800000,0xbf800000,0xbf800000,0});
            out.insert(out.end(),{op(52,7),0x100072,temps,temp_src,temps,0x4001,0});

            // Detailed window texels transfer energy from blue to opaque alpha.
            // Restore the original diffuse blue even when the face is horizontal.
            // v4 is the interpolated mesh normal from the native city VS.
            out.insert(out.end(),{op(49,7),0x100022,temps,0x100aa6,temps+2,0x4001,0,
                                  op(49,7),0x100042,temps,0x4001,0,0x100ff6,temps,
                                  op(1,7),0x100022,temps,0x100556,temps,0x100aa6,temps,
                                  op(31,3)|0x40000u,0x100556,temps,
                                  op(0,7),0x100042,reg,0x100aa6,temps+2,0x100ff6,temps,
                                  op(56,7),0x100022,temps,0x101556,4,0x101556,4,
                                  op(49,7),0x100022,temps,0x100556,temps,0x4001,0x3e800000,
                                  op(1,7),0x100012,temps,0x100556,temps,0x100ff6,temps,
                                  op(54,5),0x100082,temps,0x4001,0});
            if (!legacyEmission)
                out.insert(out.end(),{op(18,1),op(54,5),0x100092,temps,0x4001,0});
            out.push_back(op(21,1));
            out.insert(out.end(),{op(54,5)|0x2000u,0x100072,reg,temp_src,reg});
            sampled=true;
        } else out.insert(out.end(),inst.begin(),inst.end());

        at+=length;
    }

    if(!sampled || !mask) return false;

    out[1]=static_cast<UINT>(out.size());
    return true;
}

// DXBC uses the MD5 compression function with two length words bracketing
// the final block. The Windows MD5 context starts with bit count and state.
bool sign_container(Words& blob) {
    using Init = void (WINAPI*)(void*);
    using Update = void (WINAPI*)(void*, const BYTE*, UINT);
    static const HMODULE library = LoadLibraryW(L"advapi32.dll");
    static const auto init = reinterpret_cast<Init>(GetProcAddress(library,"MD5Init"));
    static const auto update = reinterpret_cast<Update>(GetProcAddress(library,"MD5Update"));
    if (!init || !update) return false;

    alignas(16) BYTE context[128]{}, tail[64]{};
    auto* bytes = reinterpret_cast<BYTE*>(blob.data());
    const UINT length = static_cast<UINT>(blob.size()*4-20), remain = length % 64;
    init(context);
    update(context, bytes+20, length-remain);

    const BYTE* last = bytes+20+length-remain;
    const UINT bits = length*8, flag = length*2+1;
    if (remain >= 56) {
        memcpy(tail,last,remain);
        tail[remain] = 0x80;
        update(context,tail,64);
        memset(tail,0,64);
    } else {
        memcpy(tail+4,last,remain);
        tail[4+remain] = 0x80;
    }

    memcpy(tail,&bits,4);
    memcpy(tail+60,&flag,4);
    update(context,tail,64);
    memcpy(bytes+4,context+8,16);

    return true;
}

template<class Rewrite>
Words rewrite_pixel_container(const Words& src, Rewrite rewrite) {
    if (src.size() < 9 || src[0] != 0x43425844 || src[6] != src.size()*4 ||
        src[7] > src.size()-8) return {};

    Words out(src.begin(), src.begin()+8+src[7]);
    bool patched = false;

    for (UINT i=0; i<src[7]; ++i) {
        size_t at = src[8+i]/4;
        if (at+2 > src.size() || src[at+1] > (src.size()-at-2)*4) return {};

        const size_t count = (src[at+1]+3)/4;
        out[8+i] = static_cast<UINT>(out.size()*4);
        if (src[at] == 0x58454853 || src[at] == 0x52444853) {
            Words code;
            if (!rewrite(std::span(src).subspan(at+2,count),code)) return {};

            out.insert(out.end(), {src[at],static_cast<UINT>(code.size()*4)});
            out.insert(out.end(),code.begin(),code.end());
            patched = true;
        } else out.insert(out.end(),src.begin()+at,src.begin()+at+2+count);
    }

    out[6] = static_cast<UINT>(out.size()*4);
    return patched && sign_container(out) ? out : Words{};
}

Words emissive_container(const Words& src, bool foamOnly=false) {
    // This cutout pass previously used the native response for the shared Shu sheet.
    constexpr BYTE cutout[]={0xe1,0x90,0xf2,0xca,0x0f,0xd8,0x9c,0x48,0xc1,0x16,0x7d,0x86,0x10,0x64,0x48,0x37};
    const bool legacy=src.size()>=5 && memcmp(src.data()+1,cutout,sizeof cutout)!=0;
    return rewrite_pixel_container(src,[&](auto code,Words& out){return emissive_program(code,out,legacy,foamOnly);});
}
