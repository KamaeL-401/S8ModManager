#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <wrl/implements.h>
#include <memory>
#include <mutex>
#include <MinHook.h>
#include "city_night_lighting.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <span>
#include <vector>
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"d3dcompiler.lib")

namespace s8::pungun::cities {
namespace {
using Microsoft::WRL::ComPtr;
using Device=ID3D11Device;
using Context=ID3D11DeviceContext;
using Resource=ID3D11Resource;
using View=ID3D11ShaderResourceView;
using Shader=ID3D11PixelShader;
#include "city_night_shader.inl"
#include "city_night_masks.inl"

bool (*night_active)() = nullptr;
const GUID atlas_key{0x3abc85b7,0x29ef,0x4a1e,{0xb2,0x08,0xfb,0xe0,0x7d,0x11,0x12,0xce}};
const GUID night_view_key{0x2cc05eb0,0xa491,0x49f8,{0x93,0x40,0xea,0xf1,0x87,0xa1,0x22,0x00}};
Log material_log;
std::atomic<unsigned long long> seen_atlases{};


using CreateTexture=
    HRESULT(STDMETHODCALLTYPE*)(Device*,const D3D11_TEXTURE2D_DESC*,const D3D11_SUBRESOURCE_DATA*,ID3D11Texture2D**);
using CreateShader=HRESULT(STDMETHODCALLTYPE*)(Device*,const void*,SIZE_T,ID3D11ClassLinkage*,Shader**);
using Update=void(STDMETHODCALLTYPE*)(Context*,Resource*,UINT,const D3D11_BOX*,const void*,UINT,UINT);
using Map=HRESULT(STDMETHODCALLTYPE*)(Context*,Resource*,UINT,D3D11_MAP,UINT,D3D11_MAPPED_SUBRESOURCE*);
using Unmap=void(STDMETHODCALLTYPE*)(Context*,Resource*,UINT);
using CreateView=HRESULT(STDMETHODCALLTYPE*)(Device*,Resource*,const D3D11_SHADER_RESOURCE_VIEW_DESC*,View**);
using Execute=void(STDMETHODCALLTYPE*)(Context*,ID3D11CommandList*,BOOL);
CreateView create_view;
Execute execute_list;
using Draw=void(STDMETHODCALLTYPE*)(Context*,UINT,UINT);
using DrawIndexed=void(STDMETHODCALLTYPE*)(Context*,UINT,UINT,INT);
using DrawInstanced=void(STDMETHODCALLTYPE*)(Context*,UINT,UINT,UINT,UINT);
using DrawIndexedInstanced=void(STDMETHODCALLTYPE*)(Context*,UINT,UINT,UINT,INT,UINT);
using Copy=void(STDMETHODCALLTYPE*)(Context*,Resource*,Resource*);
using CopyRegion=void(STDMETHODCALLTYPE*)(Context*,Resource*,UINT,UINT,UINT,UINT,Resource*,UINT,const D3D11_BOX*);
CreateTexture create_texture;
CreateShader create_shader;
Update update;
Map map_resource;
Unmap unmap_resource;
Copy copy_resource;
CopyRegion copy_region;
Draw draw;
DrawIndexed draw_indexed;
DrawInstanced draw_instanced;
DrawIndexedInstanced draw_indexed_instanced;

bool scenery_sheet(int atlas) {
    return (atlas>=9 && atlas<=11) || (atlas>=28 && atlas<=32);
}

void identify_texture(Resource* texture,int atlas) {
    if (atlas<0 || (!night_active && !scenery_sheet(atlas))) {
        if (seen_atlases.load(std::memory_order_relaxed))
            texture->SetPrivateData(atlas_key,0,nullptr);
        return;
    }
    if (FAILED(texture->SetPrivateData(atlas_key,sizeof atlas,&atlas))) return;
    const auto flag=1ull<<atlas;
    if (!(seen_atlases.fetch_or(flag) & flag))
        material_log("도시 재질 번호 "+std::to_string(atlas));
}

HRESULT STDMETHODCALLTYPE on_texture(Device* dev,const D3D11_TEXTURE2D_DESC* d,
        const D3D11_SUBRESOURCE_DATA* initial,ID3D11Texture2D** out) {
    auto hr=create_texture(dev,d,initial,out);
    if (SUCCEEDED(hr) && out && *out && d && initial)
        identify_texture(*out,identify(*d,initial->pSysMem,initial->SysMemPitch));
    return hr;
}

void STDMETHODCALLTYPE on_update(Context* c,Resource* dest,UINT sub,const D3D11_BOX* box,const void* data,UINT pitch,
    UINT slice) {
    update(c,dest,sub,box,data,pitch,slice);
    if (sub || !dest || !pitch || (box && (box->left || box->top))) return;

    D3D11_RESOURCE_DIMENSION dim{};
    dest->GetType(&dim);
    if (dim!=D3D11_RESOURCE_DIMENSION_TEXTURE2D) return;

    D3D11_TEXTURE2D_DESC d{};
    static_cast<ID3D11Texture2D*>(dest)->GetDesc(&d);
    if (box && (box->right!=d.Width || box->bottom!=d.Height)) return;
    identify_texture(dest,identify(d,data,pitch));
}

// Some drivers receive BC data through a mapped staging texture and a later GPU copy.
const GUID mapping_key{0x4b49c4e2,0xee60,0x4e13,{0xa6,0x78,0x76,0xb5,0xaa,0xf6,0x96,0x04}};

HRESULT STDMETHODCALLTYPE on_map(Context* c,Resource* r,UINT sub,D3D11_MAP mode,UINT flags,
    D3D11_MAPPED_SUBRESOURCE* mapped) {
    const auto hr=map_resource(c,r,sub,mode,flags,mapped);
    if (FAILED(hr) || sub || !mapped || mode==D3D11_MAP_READ) return hr;

    D3D11_RESOURCE_DIMENSION dim{};
    r->GetType(&dim);
    if (dim!=D3D11_RESOURCE_DIMENSION_TEXTURE2D) return hr;

    D3D11_TEXTURE2D_DESC desc{};
    static_cast<ID3D11Texture2D*>(r)->GetDesc(&desc);
    if (desc.Format>=DXGI_FORMAT_BC7_TYPELESS && desc.Format<=DXGI_FORMAT_BC7_UNORM_SRGB)
        r->SetPrivateData(mapping_key,sizeof *mapped,mapped);

    return hr;
}

void STDMETHODCALLTYPE on_unmap(Context* c,Resource* r,UINT sub) {
    if (!sub) {
        D3D11_RESOURCE_DIMENSION dim{};
        r->GetType(&dim);
        D3D11_MAPPED_SUBRESOURCE mapped{};
        UINT size=sizeof mapped;

        if (dim==D3D11_RESOURCE_DIMENSION_TEXTURE2D && SUCCEEDED(r->GetPrivateData(mapping_key,&size,&mapped))) {
            D3D11_TEXTURE2D_DESC desc{};
            static_cast<ID3D11Texture2D*>(r)->GetDesc(&desc);

            // Mapped upload bytes are only accessible until the original Unmap.
            identify_texture(r,identify(desc,mapped.pData,mapped.RowPitch));

            r->SetPrivateData(mapping_key,0,nullptr);
        }
    }

    unmap_resource(c,r,sub);
}

void propagate(Resource* dest,Resource* src) {
    if (!src || !dest || !seen_atlases.load(std::memory_order_relaxed)) return;
    UINT atlas{},size=sizeof atlas;
    if (SUCCEEDED(src->GetPrivateData(atlas_key,&size,&atlas)))
        dest->SetPrivateData(atlas_key,sizeof atlas,&atlas);
    else dest->SetPrivateData(atlas_key,0,nullptr);
}

void STDMETHODCALLTYPE on_copy(Context* c,Resource* dest,Resource* src) {
    copy_resource(c,dest,src);
    propagate(dest,src);
}

void STDMETHODCALLTYPE on_region(Context* c,Resource* dest,UINT dsub,UINT x,UINT y,UINT z,Resource* src,UINT sub,
    const D3D11_BOX* box) {
    copy_region(c,dest,dsub,x,y,z,src,sub,box);
    if (!dsub && !sub && !x && !y && !z && !box) propagate(dest,src);
}
#include "city_night_glow.inl"

bool city_surface_shader(const void* bytes,SIZE_T n) {
    // Signatures of the opaque, cutout and facility G-buffer passes in the
    // captured native city frame. Depth-only passes consume the new alpha as-is.
    static constexpr std::array<std::array<BYTE,16>,4> signatures{{
        {0x6a,0xd4,0x97,0x73,0x86,0xac,0x03,0x17,0xed,0xc1,0xf2,0x94,0x09,0x66,0x65,0x14},
        {0x87,0x0f,0x89,0xd5,0x4e,0x96,0x9c,0x2b,0x61,0x1c,0x20,0xf5,0xdb,0x6c,0x45,0x35},
        {0x61,0x77,0xd1,0xb3,0xe1,0xd5,0x68,0xfe,0x01,0x23,0xdb,0xe4,0x81,0x21,0xb2,0x41},
        {0xe1,0x90,0xf2,0xca,0x0f,0xd8,0x9c,0x48,0xc1,0x16,0x7d,0x86,0x10,0x64,0x48,0x37}
    }};

    if (!bytes || n<32 || n%4) return false;

    for(auto& id:signatures)
        if (!memcmp(static_cast<const BYTE*>(bytes)+4,id.data(),16)) return true;
    return false;
}

HRESULT STDMETHODCALLTYPE on_shader(Device* dev,const void* bytes,SIZE_T n,ID3D11ClassLinkage* linkage,Shader** out) {
    if (!linkage && city_surface_shader(bytes,n)) {
        Words src(n/4);
        memcpy(src.data(),bytes,n);
        auto patched=emissive_container(src,!night_active);
        if(!patched.empty() && SUCCEEDED(create_shader(dev,patched.data(),patched.size()*4,nullptr,out))) {
            material_log(std::string(night_active ? "도시 표면과 발광 적용 " : "건업 포말 투명도 적용 ")+std::to_string(n));
            return S_OK;
        }
    }

    if (night_active && !linkage && out) {
        const int layer=city_lighting_layer(bytes,n);
        if (layer>=0) {
            Words original(n/sizeof(UINT));
            memcpy(original.data(),bytes,n);
            auto patched=lighting_container(original,layer);
            if (!patched.empty() && SUCCEEDED(create_shader(dev,patched.data(),patched.size()*4,nullptr,out))) {
                material_log("City lamp lighting shader installed: layer="+std::to_string(layer));
                return S_OK;
            }
        }
    }

    return create_shader(dev,bytes,n,linkage,out);
}

constexpr char prepare_texture_cs[] = R"(
Texture2D<float4> albedo : register(t0);
Texture2D<float4> lamp : register(t1);
RWTexture2D<float4> result : register(u0);
SamplerState linearClamp : register(s0);
[numthreads(8,8,1)]
void main(uint2 pos:SV_DispatchThreadID) {
    uint w,h; result.GetDimensions(w,h);
    if(pos.x>=w || pos.y>=h) return;
    float2 uv=(float2(pos)+0.5)/float2(w,h);
    float4 surface=albedo.SampleLevel(linearClamp,uv,0);
    uint mw,mh; lamp.GetDimensions(mw,mh);
    float lod=log2(max(1.0,float(mw)/float(w)));
    float4 mask=lamp.SampleLevel(linearClamp,uv,lod);
    if (mask.r>0 && mask.b==0 && mask.a==0) {
        // The mask selects a window recess. Sample the actual seasonal glazing
        // and joinery at this mip; each atlas has its own lattice and shutters.
        float style=mask.g/max(mask.r,1e-6);
        if (style<.19) {
            // These masks already contain calibrated transmission, averaged at
            // full strength before mip generation. Do not attenuate it again.
            float energy=surface.a>.99 ? 60*mask.r : 0;
            result[pos]=surface+float4(0,0,-energy,energy);
            return;
        }
        float3 color=surface.rgb;
        // BC7 views can be sRGB or linear. Ratios to local luminance keep the
        // wood/paper contrast in both views, including dark canal houses.
        float3 weights=float3(.28,.57,.15);
        float value=dot(color,weights);
        // Compare across a wooden divider even on full-size seasonal textures.
        float2 stepUV=max(2.0/float2(w,h),1.35/768.0);
        float avg=.25*dot(weights,
            albedo.SampleLevel(linearClamp,uv+float2(stepUV.x,0),0).rgb+
            albedo.SampleLevel(linearClamp,uv-float2(stepUV.x,0),0).rgb+
            albedo.SampleLevel(linearClamp,uv+float2(0,stepUV.y),0).rgb+
            albedo.SampleLevel(linearClamp,uv-float2(0,stepUV.y),0).rgb);
        float contrast=(value-avg)/max(.003,avg);
        float transmission;
        if(style<.42) { // Blue-black openings in a warm timber lattice
            transmission=smoothstep(.67,.96,(color.b+.001)/(color.r+.001))*
                         (1-smoothstep(-.09,.23,contrast));
        } else if(style<.79) { // Pale paper behind darker wooden dividers
            transmission=smoothstep(-.12,.26,contrast)*
                         smoothstep(.28,.72,(color.b+.001)/(color.r+.001));

        } else if(style<.92) { // Baked central facades, with red posts and pale shutters
            float redPost=smoothstep(.24,.63,(color.r-color.g)/max(.003,color.r));
            transmission=(.44+.56*smoothstep(-.22,.23,contrast))*(1-.74*redPost);
        } else { // Carved screens and recessed shutters
            transmission=(1-smoothstep(-.20,.14,contrast))*
                         (1-smoothstep(.20,.58,(color.r-color.g)/max(.003,color.r)));

        }
        // Averaged albedo at a distance has little local contrast. Its pane still
        // transmits light; keep narrow clerestories visible at the lower mips.
        float unresolved=saturate((lod-.5)/2.5);
        float glazing=lerp(.08+.92*transmission,.61,unresolved*.8);
        float energy=surface.a>.99 ? 60*mask.r*glazing : 0;
        result[pos]=surface+float4(0,0,-energy,energy);
        return;
    }
    // Preserve native RGB on shared facades. The lighting resolve uses depth to
    // restrict this coverage and heat to the actual workshop and barracks mounts.
    if (mask.b>0 && mask.a==0 && surface.a>.98) {
        result[pos]=float4(surface.rgb,1+mask.b+32*mask.r);
        return;
    }
    float glow=mask.r;
    float pigment=mask.g/max(mask.b,1e-5);
    float3 bronze=lerp(float3(.038,.017,.009),float3(.64,.32,.095),pigment);
    float3 base=lerp(surface.rgb,bronze,mask.b);
    float3 paper=lerp(base,float3(.90,.28,.016),saturate(3*glow));
    // Store radiance in red only. Saturating three encoded channels would
    // turn the paper white under the city's blue ambient illumination.
    if (glow>0) paper.r=1+32*glow;
    result[pos]=float4(paper,max(surface.a,mask.a));
})";

struct MaterialBaker {
    ComPtr<ID3D11ComputeShader> shader;
    ComPtr<ID3D11SamplerState> sampler;

    bool prepare(Device* dev) {
        if(shader && sampler) return true;

        ComPtr<ID3DBlob> blob;
        if(FAILED(D3DCompile(prepare_texture_cs,sizeof prepare_texture_cs-1,nullptr,nullptr,nullptr,"main",
                             "cs_5_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&blob,nullptr))) return false;

        D3D11_SAMPLER_DESC sd{};
        sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.MaxLOD=D3D11_FLOAT32_MAX;
        sd.AddressU=sd.AddressV=sd.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.MaxAnisotropy=1;
        sd.ComparisonFunc=D3D11_COMPARISON_NEVER;

        return SUCCEEDED(dev->CreateComputeShader(blob->GetBufferPointer(),blob->GetBufferSize(),nullptr,&shader))
            && SUCCEEDED(dev->CreateSamplerState(&sd,&sampler));
    }
};

// The game retains these immutable atlas views across frames. Give the engine
// one stable SRV and update its pixels only when the scene changes phase.
struct CitySurface {
    ComPtr<Device> device;
    ComPtr<ID3D11CommandList> day,night;
    ComPtr<ID3D11Texture2D> sheet;
    UINT width{},levels{};
    int applied_phase=-1;
    UINT atlas{};
};

struct SurfaceLifetime final : Microsoft::WRL::RuntimeClass<
    Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,IUnknown> {
    std::shared_ptr<CitySurface> surface;
};

std::mutex surfaces_mutex;
std::vector<std::weak_ptr<CitySurface>> surfaces;
std::atomic<uint64_t> surface_revision{};

bool record_phase(Context* commands, Device* dev, Resource* source, View* mask,
                  ID3D11Texture2D* target, D3D11_SHADER_RESOURCE_VIEW_DESC sd,
                  const D3D11_TEXTURE2D_DESC& td, MaterialBaker& baker,
                  ID3D11CommandList** output) {
    commands->CSSetShader(baker.shader.Get(),nullptr,0);
    commands->CSSetSamplers(0,1,baker.sampler.GetAddressOf());
    commands->CSSetShaderResources(1,1,&mask);
    sd.Texture2D.MipLevels=1;

    for (UINT level=0;level<td.MipLevels;++level,++sd.Texture2D.MostDetailedMip) {
        ComPtr<View> input;
        ComPtr<ID3D11UnorderedAccessView> uav;
        D3D11_UNORDERED_ACCESS_VIEW_DESC ud{};
        ud.Format=td.Format;
        ud.ViewDimension=D3D11_UAV_DIMENSION_TEXTURE2D;
        ud.Texture2D.MipSlice=level;
        if (FAILED(create_view(dev,source,&sd,&input)) ||
            FAILED(dev->CreateUnorderedAccessView(target,&ud,&uav))) return false;

        commands->CSSetShaderResources(0,1,input.GetAddressOf());
        commands->CSSetUnorderedAccessViews(0,1,uav.GetAddressOf(),nullptr);
        commands->Dispatch((std::max(1u,td.Width>>level)+7)/8,
                           (std::max(1u,td.Height>>level)+7)/8,1);
    }

    return SUCCEEDED(commands->FinishCommandList(FALSE,output));
}

HRESULT STDMETHODCALLTYPE on_view(Device* dev,Resource* resource,
        const D3D11_SHADER_RESOURCE_VIEW_DESC* requested,View** out) {
    const auto hr=create_view(dev,resource,requested,out);
    if (FAILED(hr) || !out || !*out || !seen_atlases.load(std::memory_order_relaxed)) return hr;

    UINT atlas{},size=sizeof atlas;
    if (FAILED(resource->GetPrivateData(atlas_key,&size,&atlas))) return hr;

    D3D11_SHADER_RESOURCE_VIEW_DESC sd{};
    (*out)->GetDesc(&sd);
    if (sd.ViewDimension!=D3D11_SRV_DIMENSION_TEXTURE2D ||
        (sd.Format!=DXGI_FORMAT_BC7_UNORM && sd.Format!=DXGI_FORMAT_BC7_UNORM_SRGB)) return hr;

    D3D11_TEXTURE2D_DESC td{};
    static_cast<ID3D11Texture2D*>(resource)->GetDesc(&td);
    if (td.Usage!=D3D11_USAGE_IMMUTABLE) return hr;

    const UINT base=sd.Texture2D.MostDetailedMip;
    td.MipLevels=std::min(td.MipLevels-base,sd.Texture2D.MipLevels);
    td.Width=std::max(1u,td.Width>>base);
    td.Height=std::max(1u,td.Height>>base);
    td.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;
    td.Usage=D3D11_USAGE_DEFAULT;
    td.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_UNORDERED_ACCESS;
    td.CPUAccessFlags=td.MiscFlags=0;

    ComPtr<ID3D11Texture2D> target;
    ComPtr<View> display;
    ComPtr<Context> commands;
    MaterialBaker baker;
    auto state=std::make_shared<CitySurface>();
    state->atlas=atlas;
    ComPtr<View> mask;
    if (night_active) {
        mask=make_mask(dev,atlas);
        if (!mask) return hr;
    }
    if (FAILED(dev->CreateTexture2D(&td,nullptr,&target)) ||
        FAILED(create_view(dev,target.Get(),nullptr,&display)) ||
        FAILED(dev->CreateDeferredContext(0,&commands)) || !baker.prepare(dev) ||
        !record_phase(commands.Get(),dev,resource,nullptr,target.Get(),sd,td,baker,&state->day) ||
        (night_active && !record_phase(commands.Get(),dev,resource,mask.Get(),target.Get(),sd,td,baker,&state->night))) return hr;

    state->device=dev;
    if (scenery_sheet(atlas)) {
        state->sheet=target;
        state->width=td.Width;
        state->levels=td.MipLevels;
    }
    auto lifetime=Microsoft::WRL::Make<SurfaceLifetime>();
    if (!lifetime) return hr;

    lifetime->surface=state;
    if (FAILED(display->SetPrivateDataInterface(night_view_key,lifetime.Get()))) return hr;

    {
        std::lock_guard lock(surfaces_mutex);
        std::erase_if(surfaces,[](const auto& entry){return entry.expired();});
        surfaces.emplace_back(state);
        surface_revision.fetch_add(1,std::memory_order_release);
    }
    (*out)->Release();

    *out=display.Detach();
    return hr;
}

#include "jianye_ferry.inl"

void apply_city_phase(Context* context) {
    advance_wheel(context);
    advance_chengdu(context);
    advance_ferry(context);
    const auto revision=surface_revision.load(std::memory_order_acquire);
    if (!revision || context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE) return;

    const int phase=night_active && night_active()?1:0;
    thread_local struct {Context* context{};uint64_t revision{};int phase=-1;} last;
    if (last.context==context && last.revision==revision && last.phase==phase) return;

    ComPtr<Device> dev;
    context->GetDevice(&dev);
    std::lock_guard lock(surfaces_mutex);

    std::array<std::shared_ptr<CitySurface>,4> residents{};
    std::vector<std::shared_ptr<CitySurface>> quays;
    for (auto& entry:surfaces) {
        auto surface=entry.lock();
        if (!surface || surface->device.Get()!=dev.Get()) continue;
        if (surface->atlas==28 || surface->atlas==29 || (surface->atlas==31 || surface->atlas==32)) quays.push_back(surface);
        if (surface->atlas>=9 && surface->atlas<=11) residents[surface->atlas-9]=surface;
        if (surface->atlas==30) residents[3]=surface;
        if (surface->applied_phase==phase) continue;

        execute_list(context,phase ? surface->night.Get() : surface->day.Get(),TRUE);
        surface->applied_phase=phase;
        material_log("City atlas phase applied: atlas="+std::to_string(surface->atlas)+
                     " night="+std::to_string(phase));
    }

    // 실행 중인 도시의 주민 재질을 참조한다. 배포 자료에는 주민 그림을 넣지 않는다.
    for (auto& quay:quays) {
        const UINT slots=(quay->atlas==31 || quay->atlas==32) ? 3u : 4u;
        for (UINT i=0;i<slots;++i) {
            auto& src=residents[i];
            if (!src || src->width*(i==3?2:4)!=quay->width) continue;
            for (UINT mip=0;mip<std::min(src->levels,quay->levels);++mip) {
                UINT size=(quay->width/16)>>mip;
                if (!size) break;
                // 원본 창병의 첫 자세는 512×256 재질의 (16,52)에서 시작한다.
                UINT x=i==3?size/4:0, y=i==3?size*13/16:0;
                D3D11_BOX frame{x,y,0,x+size,y+size,1};
                copy_region(context,quay->sheet.Get(),mip,i*size,15*size,0,src->sheet.Get(),mip,&frame);
            }
        }
    }
    last={context,revision,phase};
}

void STDMETHODCALLTYPE on_execute(Context* c,ID3D11CommandList* list,BOOL restore) {
    apply_city_phase(c);
    execute_list(c,list,restore);
}

template<class F,class... Args>
void draw_city_material(Context* c,F original,Args... args) {
    apply_city_phase(c);
    original(c,args...);
}

void STDMETHODCALLTYPE on_draw(Context* c,UINT n,UINT start) {
    draw_city_material(c,draw,n,start);
}



void STDMETHODCALLTYPE on_draw_indexed(Context* c,UINT n,UINT start,INT base) {
    draw_city_material(c,draw_indexed,n,start,base);
}

void STDMETHODCALLTYPE on_draw_instanced(Context* c,UINT n,UINT instances,UINT start,UINT first) {
    draw_city_material(c,draw_instanced,n,instances,start,first);
}

void STDMETHODCALLTYPE on_draw_indexed_instanced(Context* c,UINT n,UINT instances,UINT start,INT base,UINT first) {
    draw_city_material(c,draw_indexed_instanced,n,instances,start,base,first);
}

template<class F> bool hook(void* site,F callback,F& original,std::vector<void*>& sites) {
    if (MH_CreateHook(site,reinterpret_cast<void*>(callback),reinterpret_cast<void**>(&original))!=MH_OK) return false;
    sites.push_back(site);
    return true;
}
} // namespace

void install_city_materials(const Log& log,bool (*night_camera)()) {
    night_active=night_camera;
    material_log=log;
    ComPtr<Device> dev;
    ComPtr<Context> ctx;
    if (FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&dev,
        nullptr,&ctx))) {
        log("도시 연출용 그래픽 장치 생성 실패");
        return;
    }

    auto status=MH_Initialize();
    if (status!=MH_OK && status!=MH_ERROR_ALREADY_INITIALIZED) return;

    auto d=*reinterpret_cast<void***>(dev.Get()), c=*reinterpret_cast<void***>(ctx.Get());
    std::vector<void*> sites;
    const bool ok=hook(d[3],on_buffer,create_buffer,sites) && hook(d[5],on_texture,create_texture,sites)
       && hook(d[15],on_shader,create_shader,sites)
       && hook(d[7],on_view,create_view,sites) && hook(c[58],on_execute,execute_list,sites)
       && hook(c[12],on_draw_indexed,draw_indexed,sites) && hook(c[13],on_draw,draw,sites)
       && hook(c[20],on_draw_indexed_instanced,draw_indexed_instanced,sites) &&
       hook(c[21],on_draw_instanced,draw_instanced,sites)
       && hook(c[14],on_map,map_resource,sites) && hook(c[15],on_unmap,unmap_resource,sites)
       && hook(c[46],on_region,copy_region,sites) && hook(c[47],on_copy,copy_resource,sites) &&
       hook(c[48],on_update,update,sites);
    if (ok) {
        for (void* site : sites) MH_QueueEnableHook(site);
        if (MH_ApplyQueued()==MH_OK) {
            log(night_active ? "도시 연출과 야간 조명 준비 완료" : "대도시 단독 연출 준비 완료");
            return;
        }
    }

    for (void* site : sites) MH_RemoveHook(site);
    log("도시 연출 초기화 실패");
}
}
