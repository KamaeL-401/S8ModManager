using Microsoft::WRL::ComPtr;
bool install_title_render_hooks(ID3D11DeviceContext *context);
#include "native_map_view.inl"
#include "native_title_wheel.inl"
#include "native_title_ceremony.inl"

enum class TitleParticleMaterial { Other, Spark, Glow };

struct TitleParticleOutput {
  ComPtr<ID3D11Device> device;
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<ID3D11RenderTargetView> scene_target, target;
  ComPtr<ID3D11ShaderResourceView> texture, marker_linear, marker_srgb;
  ComPtr<ID3D11ShaderResourceView> spark_view, glow_view;
  ComPtr<ID3D11BlendState> additive;

  struct Source {
    ComPtr<ID3D11ShaderResourceView> view;
    ComPtr<ID3D11Texture2D> readback;
    UINT width{};
    TitleParticleMaterial material{TitleParticleMaterial::Other};
  };

  std::unordered_map<ID3D11ShaderResourceView *, Source> sources;
  ID3D11ShaderResourceView *slot_zero{};
  bool marker_pending{}, clear_pending{true};
};

std::atomic<std::shared_ptr<TitleParticleOutput>> title_particle_output;
using ParticleBind = void (STDMETHODCALLTYPE *)(ID3D11DeviceContext *, UINT, UINT,
                                               ID3D11ShaderResourceView *const *);
using ParticleDraw = void (STDMETHODCALLTYPE *)(ID3D11DeviceContext *, UINT, UINT, INT);
ParticleBind original_particle_bind{};
ParticleDraw original_particle_draw{};

struct TitleRimOutput {
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<ID3D11ShaderResourceView> source, source_srgb, image;
  pungun_atlas::View palette;
  // Dispatched directly on the immediate context each frame. A recorded command list that read
  // the per-frame angle buffer sometimes saw it empty, drawing the rim as one flat colour.
  ComPtr<ID3D11ComputeShader> shader;
  ComPtr<ID3D11UnorderedAccessView> target;
  ComPtr<ID3D11SamplerState> sampler;
  ComPtr<ID3D11Buffer> parameters;
  std::chrono::steady_clock::time_point started;
  float seconds{};
  ComPtr<ID3D11ShaderResourceView> flow;
  UINT width{1920}, height{1080};
  // A canvas shader layer (RevealInk) also carries the caller's constants after the 16-byte header and the
  // code it was made from, so a restart on the same picture keeps the compiled shader and output texture.
  // hold: keep running after `seconds` (ink that keeps flowing); otherwise the picture's own texture
  // comes back once the time is up.
  std::vector<std::byte> constants, code;
  bool hold{};
};

std::atomic<std::shared_ptr<TitleRimOutput>> title_rim_output;
// Canvas shader layers, one per source picture. Both views of the picture (linear and sRGB) are keys.
std::mutex reform_ink_mutex;
std::unordered_map<ID3D11ShaderResourceView *, std::shared_ptr<TitleRimOutput>> reform_ink_outputs;
std::atomic<bool> reform_ink_active{};

void clear_reform_ink() {
  std::scoped_lock lock(reform_ink_mutex);
  reform_ink_outputs.clear();
  reform_ink_active = false;
}

// 화면이 검게 덮인 동안 시작한 먹은 밝아질 때 처음부터 번지게 한다.
void restart_reform_ink_clock() {
  std::scoped_lock lock(reform_ink_mutex);
  const auto now = std::chrono::steady_clock::now();
  for (auto &[view, ink] : reform_ink_outputs)
    ink->started = now;
}

std::shared_ptr<TitleRimOutput> find_reform_ink(ID3D11ShaderResourceView *view) {
  if (!reform_ink_active.load(std::memory_order_relaxed))
    return {};

  std::scoped_lock lock(reform_ink_mutex);
  const auto found = reform_ink_outputs.find(view);
  if (found == reform_ink_outputs.end())
    return {};

  auto ink = found->second;
  if (!ink->hold &&
      std::chrono::duration<float>(std::chrono::steady_clock::now() - ink->started).count() >= ink->seconds) {
    reform_ink_outputs.erase(ink->source.Get());
    if (ink->source_srgb)
      reform_ink_outputs.erase(ink->source_srgb.Get());
    reform_ink_active = !reform_ink_outputs.empty();

    return {};
  }

  return ink;
}

void update_title_rim(ID3D11DeviceContext *context, const TitleRimOutput &rim) {
  const auto elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - rim.started).count();
  const double angle = std::fmod(elapsed, rim.seconds) / rim.seconds * 6.283185307179586;

  // Header: sine and cosine of the turn, progress (elapsed / seconds, not clamped) and elapsed seconds.
  const float parameters[4]{static_cast<float>(std::sin(angle)), static_cast<float>(std::cos(angle)),
                            static_cast<float>(elapsed / rim.seconds), static_cast<float>(elapsed)};
  D3D11_MAPPED_SUBRESOURCE mapped{};
  if (FAILED(context->Map(rim.parameters.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
    return;

  std::memcpy(mapped.pData, parameters, sizeof(parameters));
  if (!rim.constants.empty())
    std::memcpy(static_cast<std::byte *>(mapped.pData) + sizeof(parameters), rim.constants.data(),
                rim.constants.size());
  context->Unmap(rim.parameters.Get(), 0);
  ID3D11ShaderResourceView *empty = nullptr;
  original_particle_bind(context, 0, 1, &empty);

  ComPtr<ID3D11ComputeShader> shader;
  ID3D11ClassInstance *instances[256]{};
  UINT instance_count = 256;
  ComPtr<ID3D11ShaderResourceView> view, previous_flow;
  ComPtr<ID3D11UnorderedAccessView> target;
  ComPtr<ID3D11SamplerState> sampler;
  ComPtr<ID3D11Buffer> buffer;
  context->CSGetShader(&shader, instances, &instance_count);
  context->CSGetShaderResources(0, 1, &view);
  if (rim.flow) context->CSGetShaderResources(1, 1, &previous_flow);
  context->CSGetUnorderedAccessViews(0, 1, &target);
  context->CSGetSamplers(0, 1, &sampler);
  context->CSGetConstantBuffers(0, 1, &buffer);

  context->CSSetShader(rim.shader.Get(), nullptr, 0);
  auto *art = rim.palette ? rim.palette.Get() : rim.source.Get();
  context->CSSetShaderResources(0, 1, &art);
  context->CSSetUnorderedAccessViews(0, 1, rim.target.GetAddressOf(), nullptr);
  context->CSSetSamplers(0, 1, rim.sampler.GetAddressOf());
  context->CSSetConstantBuffers(0, 1, rim.parameters.GetAddressOf());
  if (rim.flow) context->CSSetShaderResources(1, 1, rim.flow.GetAddressOf());
  context->Dispatch((rim.width + 15) / 16, (rim.height + 15) / 16, 1);
  if (rim.flow) context->CSSetShaderResources(1, 1, previous_flow.GetAddressOf());

  // Unbind the output before restoring so it can be read by the draw that follows.
  ID3D11UnorderedAccessView *no_target = nullptr;
  context->CSSetUnorderedAccessViews(0, 1, &no_target, nullptr);
  context->CSSetShader(shader.Get(), instances, instance_count);
  for (UINT i = 0; i < instance_count; ++i)
    if (instances[i])
      instances[i]->Release();
  context->CSSetShaderResources(0, 1, view.GetAddressOf());
  if (target.Get() != rim.target.Get())
    context->CSSetUnorderedAccessViews(0, 1, target.GetAddressOf(), nullptr);
  context->CSSetSamplers(0, 1, sampler.GetAddressOf());
  context->CSSetConstantBuffers(0, 1, buffer.GetAddressOf());
}

TitleParticleMaterial title_particle_material(TitleParticleOutput &output, ID3D11ShaderResourceView *view) {
  if (!view)
    return TitleParticleMaterial::Other;

  auto [entry, inserted] = output.sources.try_emplace(view);
  auto &source = entry->second;
  if (inserted) {
    source.view = view;
    ComPtr<ID3D11Resource> resource;
    ComPtr<ID3D11Texture2D> texture;
    view->GetResource(&resource);
    if (FAILED(resource.As(&texture)))
      return source.material;

    D3D11_TEXTURE2D_DESC desc{};
    texture->GetDesc(&desc);
    if (desc.Width != desc.Height || (desc.Width != 256 && desc.Width != 512) ||
        desc.Format != DXGI_FORMAT_BC7_TYPELESS || desc.SampleDesc.Count != 1 || desc.ArraySize != 1)
      return source.material;

    source.width = desc.Width;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = desc.MiscFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MipLevels = 1;
    if (SUCCEEDED(output.device->CreateTexture2D(&desc, nullptr, &source.readback)))
      output.context->CopySubresourceRegion(source.readback.Get(), 0, 0, 0, 0, texture.Get(), 0, nullptr);

    return source.material;
  }

  if (!source.readback)
    return source.material;

  D3D11_MAPPED_SUBRESOURCE pixels{};
  const auto mapped = output.context->Map(source.readback.Get(), 0, D3D11_MAP_READ,
                                          D3D11_MAP_FLAG_DO_NOT_WAIT, &pixels);
  if (mapped == DXGI_ERROR_WAS_STILL_DRAWING)
    return source.material;

  if (FAILED(mapped)) {
    source.readback.Reset();
    return source.material;
  }

  const auto row_bytes = source.width * 4;
  std::vector<UCHAR> blocks(static_cast<std::size_t>(source.width) * source.width);
  for (UINT row = 0; row < source.width / 4; ++row)
    std::memcpy(blocks.data() + row * row_bytes,
                static_cast<const std::byte *>(pixels.pData) + row * pixels.RowPitch, row_bytes);
  output.context->Unmap(source.readback.Get(), 0);
  source.readback.Reset();

  BCRYPT_ALG_HANDLE sha{};
  if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&sha, BCRYPT_SHA256_ALGORITHM, nullptr, 0)))
    return source.material;

  std::array<UCHAR, 32> digest{};
  const auto status = BCryptHash(sha, nullptr, 0, blocks.data(), static_cast<ULONG>(blocks.size()),
                                 digest.data(), static_cast<ULONG>(digest.size()));
  BCryptCloseAlgorithmProvider(sha, 0);
  if (!BCRYPT_SUCCESS(status))
    return source.material;

  constexpr std::array<UCHAR, 32> spark{
      0x88,0x10,0xf8,0x28,0x8a,0x11,0x16,0xe4,0xe4,0xc3,0xb7,0xed,0x4b,0x9a,0x0a,0x76,
      0x58,0x7e,0xfd,0x87,0xd2,0x1b,0xa0,0x8d,0xe8,0x48,0xac,0xb9,0xd8,0xdc,0x37,0x37};

  constexpr std::array<UCHAR, 32> glow{
      0x05,0x51,0x90,0xc1,0x9b,0xd0,0x33,0x42,0x99,0x68,0xdb,0xff,0x5f,0x9a,0x04,0x9d,
      0xd4,0x55,0xe3,0x99,0xf6,0x1d,0xfd,0x8a,0x54,0xab,0x43,0xf6,0x9f,0x77,0x1a,0x71};

  if (digest == spark)
    source.material = TitleParticleMaterial::Spark;
  else if (digest == glow)
    source.material = TitleParticleMaterial::Glow;
  return source.material;
}

void STDMETHODCALLTYPE bind_title_particle_texture(ID3D11DeviceContext *context, UINT start, UINT count,
                                                   ID3D11ShaderResourceView *const *views) {
  pungun_atlas::flush(context);
  const auto ceremony = title_ceremony_output.load();
  if (ceremony && context == ceremony->context.Get() && start == 0 && count != 0 &&
      count <= D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT && views && views[0] &&
      (views[0] == ceremony->marker.Get() || views[0] == ceremony->marker_srgb.Get())) {
    ID3D11ShaderResourceView *empty = nullptr;
    original_particle_bind(context, 0, 1, &empty);
    update_title_ceremony(context, *ceremony);
    std::array<ID3D11ShaderResourceView *, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> replacement{};
    std::copy_n(views, count, replacement.begin());
    replacement[0] = ceremony->image.Get();
    original_particle_bind(context, start, count, replacement.data());

    return;
  }

  const auto map = map_view_output.load();
  if(map && map->rainTarget && context==map->context.Get() && !start && count) {
    map->rainBound=views && map->usesRainView(views[0]);
  }

  if (map && context == map->context.Get() && start == 0 && count != 0 &&
      count <= D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT && views && views[0] &&
      (views[0] == map->marker.Get() || views[0] == map->marker_srgb.Get())) {
    ID3D11ShaderResourceView *empty = nullptr;
    original_particle_bind(context, 0, 1, &empty);
    if(map->rainTarget) {
      UINT countViews=1;
      context->RSGetViewports(&countViews,&map->gameViewport);
    }

    if(!map->rainReady)update_map_view(context,*map);
    if (map->controller.frame && !map->done.load() && map->cityHidden.load()) {
      city_covered_until.store(GetTickCount64() + 100, std::memory_order_relaxed);
      covered_city_context.store(context);
      covered_city_frames.fetch_add(1, std::memory_order_relaxed);
    }

    std::array<ID3D11ShaderResourceView *, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> replacement{};
    std::copy_n(views, count, replacement.begin());
    const bool srgb=views[0]==map->marker_srgb.Get();
    const bool glass=map->rainReady && map->rain.refract;
    if(glass)context->ExecuteCommandList(map->rain.refract.Get(),TRUE);

    if (map->fsr.normal) {
      // 강수 전후의 색을 확대 단계에서 한 번만 합성한다. 글자와 조작판은 이후 원작이 그린다.
      context->ExecuteCommandList(map->rainReady?map->fsr.weather.Get():map->fsr.normal.Get(),TRUE);
      replacement[0]=srgb?map->fsr.srgb.Get():map->fsr.image.Get();
      if (map->rainReady) {
        map->rainReady=false;
        ++map->rainFrames;
      }
    } else if(glass) {
      replacement[0]=srgb?map->rain.srgb.Get():map->rain.image.Get();
      map->rainReady=false;
      ++map->rainFrames;
    } else replacement[0]=srgb?map->image_srgb.Get():map->image.Get();

    original_particle_bind(context, start, count, replacement.data());
    return;
  }

  const auto wheel = title_wheel_output.load();
  if (wheel && context == wheel->context.Get() && start == 0 && count != 0 &&
      count <= D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT && views && views[0] &&
      (views[0] == wheel->marker.Get() || views[0] == wheel->marker_srgb.Get())) {
    ID3D11ShaderResourceView *empty = nullptr;
    original_particle_bind(context, 0, 1, &empty);
    update_title_wheel(context, *wheel);
    std::array<ID3D11ShaderResourceView *, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> replacement{};
    std::copy_n(views, count, replacement.begin());
    replacement[0] = views[0] == wheel->marker_srgb.Get() ? wheel->image_srgb.Get() : wheel->image.Get();
    original_particle_bind(context, start, count, replacement.data());

    return;
  }

  const auto output = title_particle_output.load();
  auto rim = title_rim_output.load();
  if (start == 0 && count && views && views[0])
    if (auto ink = find_reform_ink(views[0]))
      rim = std::move(ink);
  if (rim && context == rim->context.Get() && start == 0 && count != 0 &&
      count <= D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT && views && views[0] &&
      (views[0] == rim->source.Get() || views[0] == rim->source_srgb.Get())) {
    if (output)
      output->slot_zero = views[0];
    update_title_rim(context, *rim);
    std::array<ID3D11ShaderResourceView *, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> replacement{};
    std::copy_n(views, count, replacement.begin());
    replacement[0] = rim->image.Get();
    original_particle_bind(context, start, count, replacement.data());

    return;
  }

  if (output && context == output->context.Get() && start == 0 && count != 0 &&
      count <= D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT && views) {
    output->slot_zero = views[0];
    if (views[0] && (views[0] == output->marker_linear.Get() || views[0] == output->marker_srgb.Get())) {
      if (output->clear_pending) {
        constexpr FLOAT transparent[4]{};
        context->ClearRenderTargetView(output->target.Get(), transparent);
        output->clear_pending = false;
      }

      std::array<ID3D11ShaderResourceView *, D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> replacement{};
      std::copy_n(views, count, replacement.begin());
      replacement[0] = output->texture.Get();
      output->marker_pending = true;
      original_particle_bind(context, start, count, replacement.data());

      return;
    }
  }

  original_particle_bind(context, start, count, views);
}

void STDMETHODCALLTYPE draw_title_particles(ID3D11DeviceContext *context, UINT count, UINT index, INT base_vertex) {
  // 원본 입자의 색과 혼합 방식을 유지하고 지도 자체의 불투명도만 보존한다.
  if(auto map=map_view_output.load();
      map && context==map->context.Get() && (map->rainBound || (count==6 && map->rainReady))) {
    ComPtr<ID3D11ShaderResourceView> source;
    context->PSGetShaderResources(0,1,&source);
    if(map->rainReady && count==6 && (source.Get()==map->image.Get() || source.Get()==map->image_srgb.Get())) {
      original_particle_draw(context,count,index,base_vertex);
      ComPtr<ID3D11BlendState> previous;
      FLOAT factor[4]{};
      UINT mask{};
      context->OMGetBlendState(&previous,factor,&mask);

      // 같은 장면의 강수 전후를 섞어 빗줄기가 배경을 덮는 정도를 제한한다.
      const float weight=map->weather==MapViewOutput::Weather::Snow?.45f:
                         map->weather==MapViewOutput::Weather::Downpour?.70f:.80f;
      const float dry[]{weight,weight,weight,1.f};
      context->OMSetBlendState(map->weatherMix.Get(),dry,mask);
      auto* view=source.Get()==map->image.Get()?map->dryView.Get():map->dryViewSrgb.Get();
      original_particle_bind(context,0,1,&view);
      original_particle_draw(context,count,index,base_vertex);
      original_particle_bind(context,0,1,source.GetAddressOf());
      context->OMSetBlendState(previous.Get(),factor,mask);
      map->rainReady=false;
      ++map->rainFrames;

      return;
    }

    if(map->usesRainView(source.Get())) {
      if(!map->rainReady) {
        if(!map->rainDraws.load()) {
          UINT countViews=1;
          context->RSGetViewports(&countViews,&map->gameViewport);
        }

        update_map_view(context,*map);
        context->CopyResource(map->dryMap.Get(),map->wetMap.Get());
        map->rainReady=true;
      }

      ComPtr<ID3D11BlendState> blend;
      FLOAT factors[4]{};
      UINT mask{};
      context->OMGetBlendState(&blend,factors,&mask);

      if(blend && blend.Get()!=map->rainOriginal.Get()) {
        D3D11_BLEND_DESC desc{};
        blend->GetDesc(&desc);
        auto& layer=desc.RenderTarget[0];
        layer.RenderTargetWriteMask &= 7;
        if(!map->rainDraws.load())
          log_background(L"전국도 강수 영역 "+std::to_wstring(UINT(map->rainViewport.Width))+L"×"+
                         std::to_wstring(UINT(map->rainViewport.Height))+L" · 효과층 "+
                         std::to_wstring(UINT(map->gameViewport.Width))+L"×"+
                         std::to_wstring(UINT(map->gameViewport.Height))+L" · 혼합 "
                         +std::to_wstring(layer.BlendEnable)+L" · "+
                         std::to_wstring(layer.SrcBlend)+L" · "+std::to_wstring(layer.DestBlend));

        ComPtr<ID3D11Device> device;
        context->GetDevice(&device);
        ComPtr<ID3D11BlendState> replacement;
        if(FAILED(device->CreateBlendState(&desc,&replacement)))return;

        map->rainBlend=std::move(replacement);
        map->rainOriginal=blend;
      }

      ID3D11RenderTargetView* targets[D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT]{};
      ComPtr<ID3D11DepthStencilView> depth;
      context->OMGetRenderTargets(std::size(targets),targets,&depth);
      D3D11_VIEWPORT ports[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE]{};
      UINT n=std::size(ports);
      context->RSGetViewports(&n,ports);

      D3D11_RECT clips[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE]{};
      UINT clipCount=std::size(clips);
      context->RSGetScissorRects(&clipCount,clips);
      D3D11_RECT full{0,0,LONG(map->rainViewport.Width),LONG(map->rainViewport.Height)};
      context->RSSetScissorRects(1,&full);
      context->RSSetViewports(1,&map->rainViewport);
      context->OMSetRenderTargets(1,map->rainTarget.GetAddressOf(),nullptr);
      if(blend)context->OMSetBlendState(map->rainBlend.Get(),factors,mask);
      original_particle_draw(context,count,index,base_vertex);
      if(blend)context->OMSetBlendState(blend.Get(),factors,mask);
      context->OMSetRenderTargets(std::size(targets),targets,depth.Get());
      for(auto* target:targets)if(target)target->Release();
      context->RSSetScissorRects(clipCount,clips);
      context->RSSetViewports(n,ports);
      ++map->rainDraws;

      return;
    }
  }

  // 전국도가 화면을 덮을 때만 원작 도시의 수풀과 건물 묶음을 생략한다.
  // 지도 자체의 간접 그리기와 창·글자(32/44바이트)는 여기에 해당하지 않는다.
  if (count >= 72 && covered_city_context.load(std::memory_order_relaxed) == context &&
      GetTickCount64() < city_covered_until.load(std::memory_order_relaxed) &&
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x79C6C2) {
    UINT stride{}, offset{};
    ComPtr<ID3D11Buffer> vertex;
    context->IAGetVertexBuffers(0, 1, &vertex, &stride, &offset);
    if (stride == 108 || stride == 48 || stride == 52 || stride == 60) {
      skipped_city_draws.fetch_add(1, std::memory_order_relaxed);
      return;
    }
  }

  const auto output = title_particle_output.load();
  if (!output || context != output->context.Get() ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x79C6C2) {
    original_particle_draw(context, count, index, base_vertex);
    return;
  }

  const auto material = count == 4 ? title_particle_material(*output, output->slot_zero)
                                   : TitleParticleMaterial::Other;
  if (material != TitleParticleMaterial::Other) {
    ComPtr<ID3D11RenderTargetView> previous;
    ComPtr<ID3D11DepthStencilView> depth;
    context->OMGetRenderTargets(1, &previous, &depth);
    if (previous.Get() == output->scene_target.Get()) {
      auto *original_view = output->slot_zero;
      auto *smaller_view = material == TitleParticleMaterial::Spark
                               ? output->spark_view.Get() : output->glow_view.Get();
      auto *target = output->target.Get();
      if (output->clear_pending) {
        constexpr FLOAT transparent[4]{};
        context->ClearRenderTargetView(target, transparent);
        output->clear_pending = false;
      }

      context->OMSetRenderTargets(1, &target, depth.Get());
      original_particle_bind(context, 0, 1, &smaller_view);
      original_particle_draw(context, count, index, base_vertex);
      original_particle_bind(context, 0, 1, &original_view);

      auto *scene = previous.Get();
      context->OMSetRenderTargets(1, &scene, depth.Get());
      return;
    }
  }

  // Only the marker's own draw becomes the particle layer. When the marker is skipped for a
  // frame, the next six-vertex draw is the rotating rim, which must keep its normal blending.
  const bool marker_bound = output->slot_zero && (output->slot_zero == output->marker_linear.Get() ||
                                                  output->slot_zero == output->marker_srgb.Get());
  if (count == 6 && marker_bound && std::exchange(output->marker_pending, false)) {
    ComPtr<ID3D11BlendState> previous;
    FLOAT factor[4]{};
    UINT sample_mask{};
    context->OMGetBlendState(&previous, factor, &sample_mask);

    constexpr FLOAT particle_factor[4]{0.18f, 0.10f, 0.035f, 1.0f};
    context->OMSetBlendState(output->additive.Get(), particle_factor, sample_mask);
    original_particle_draw(context, count, index, base_vertex);
    context->OMSetBlendState(previous.Get(), factor, sample_mask);
    output->clear_pending = true;

    return;
  }

  original_particle_draw(context, count, index, base_vertex);
}

bool install_title_render_hooks(ID3D11DeviceContext *context) {
  static bool attempted{}, installed{};
  if (attempted)
    return installed;

  attempted = true;
  auto **methods = native_field<void **>(context, 0);
  const auto bind = ui_detail::create_hook(methods[8], reinterpret_cast<void *>(bind_title_particle_texture));
  const auto draw = ui_detail::create_hook(methods[12], reinterpret_cast<void *>(draw_title_particles));
  if (!bind || !draw)
    return false;

  original_particle_bind = reinterpret_cast<ParticleBind>(bind->original);
  original_particle_draw = reinterpret_cast<ParticleDraw>(draw->original);
  if (ui_detail::enable_hook(*bind) != 0 || ui_detail::enable_hook(*draw) != 0) {
    ui_detail::disable_hook(*bind);
    ui_detail::disable_hook(*draw);
    return false;
  }

  installed = true;
  return true;
}

bool start_title_rim(void *texture, int milliseconds, std::span<const std::byte> code, void *flow_texture = nullptr,
                     std::span<const std::byte> constants = {}, bool hold = false) {
  auto rim = std::make_shared<TitleRimOutput>();
  rim->source = native_field<ID3D11ShaderResourceView *>(texture, 0x08);
  rim->source_srgb = native_field<ID3D11ShaderResourceView *>(texture, 0x10);
  if (!rim->source)
    return false;

  rim->seconds = milliseconds / 1000.0f;
  rim->hold = hold;
  rim->constants.assign(constants.begin(), constants.end());
  rim->code.assign(code.begin(), code.end());

  const auto buffer_size = static_cast<UINT>((16 + constants.size() + 15) / 16 * 16);
  ComPtr<ID3D11Device> device;
  rim->source->GetDevice(&device);
  device->GetImmediateContext(&rim->context);

  if (flow_texture) {
    rim->flow = native_field<ID3D11ShaderResourceView *>(flow_texture, 0x08);
    if (!rim->flow)
      return false;

    // The same picture started again with the same shader keeps its shader and output texture.
    std::shared_ptr<TitleRimOutput> previous;
    {
      std::scoped_lock lock(reform_ink_mutex);
      if (const auto found = reform_ink_outputs.find(rim->source.Get()); found != reform_ink_outputs.end())
        previous = found->second;
    }

    if (previous && previous->code == rim->code) {
      rim->shader = previous->shader;
      rim->image = previous->image;
      rim->target = previous->target;
      rim->sampler = previous->sampler;
      rim->width = previous->width;
      rim->height = previous->height;

      D3D11_BUFFER_DESC existing{};
      previous->parameters->GetDesc(&existing);
      if (existing.ByteWidth == buffer_size)
        rim->parameters = previous->parameters;
    }
  }

  pungun_atlas::Address address{};
  if (!flow_texture && (rim->palette = pungun_atlas::lookup(rim->source.Get(), address))) {
    pungun_atlas::File direct((pungun_atlas::folder/"wheel-rim.cso").c_str());
    if (!direct.size || FAILED(device->CreateComputeShader(direct.data,direct.size,nullptr,&rim->shader)))return false;
  }

  if (!rim->shader && FAILED(device->CreateComputeShader(code.data(), code.size(), nullptr, &rim->shader)))
    return false;

  D3D11_TEXTURE2D_DESC desc{};
  if (flow_texture && !rim->image) {
    ComPtr<ID3D11Resource> resource;
    ComPtr<ID3D11Texture2D> image;
    rim->source->GetResource(&resource);
    if (FAILED(resource.As(&image)))
      return false;

    image->GetDesc(&desc);
    rim->width = desc.Width;
    rim->height = desc.Height;
    desc = {};
  }

  desc.Width = rim->width;
  desc.Height = rim->height;
  desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
  desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;

  D3D11_SAMPLER_DESC sampler{};
  sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
  sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
  sampler.ComparisonFunc = D3D11_COMPARISON_NEVER;

  D3D11_BUFFER_DESC buffer{};
  buffer.ByteWidth = buffer_size;
  buffer.Usage = D3D11_USAGE_DYNAMIC;
  buffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
  buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

  if (!rim->image) {
    ComPtr<ID3D11Texture2D> projected;
    if (FAILED(device->CreateTexture2D(&desc, nullptr, &projected)) ||
        FAILED(device->CreateShaderResourceView(projected.Get(), nullptr, &rim->image)) ||
        FAILED(device->CreateUnorderedAccessView(projected.Get(), nullptr, &rim->target)) ||
        FAILED(device->CreateSamplerState(&sampler, &rim->sampler)))
      return false;
  }

  if ((!rim->parameters && FAILED(device->CreateBuffer(&buffer, nullptr, &rim->parameters))) ||
      !install_title_render_hooks(rim->context.Get()))
    return false;

  rim->started = std::chrono::steady_clock::now();
  if (!flow_texture) {
    title_rim_output.store(std::move(rim));
    return true;
  }

  std::scoped_lock lock(reform_ink_mutex);
  if (rim->source_srgb)
    reform_ink_outputs[rim->source_srgb.Get()] = rim;
  reform_ink_outputs[rim->source.Get()] = std::move(rim);
  reform_ink_active = true;

  return true;
}

bool start_title_particle_output(void *marker_texture, void *spark_texture, void *glow_texture) {
  auto *owner = *reinterpret_cast<void **>(native_ui_module + 0x2EA6838);
  for (const std::size_t offset : {0x28u, 0xA8u, 0xA8u, 0x08u}) {
    if (!owner)
      return false;
    owner = native_field<void *>(owner, offset);
  }

  if (!owner || !marker_texture || !spark_texture || !glow_texture)
    return false;

  auto *source_target = native_field<ID3D11RenderTargetView *>(owner, 0xA8);
  if (!source_target)
    return false;

  auto output = std::make_shared<TitleParticleOutput>();
  output->scene_target = source_target;
  output->marker_linear = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x08);
  output->marker_srgb = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x10);
  output->spark_view = native_field<ID3D11ShaderResourceView *>(spark_texture, 0x08);
  output->glow_view = native_field<ID3D11ShaderResourceView *>(glow_texture, 0x08);
  if (!output->spark_view || !output->glow_view)
    return false;

  source_target->GetDevice(&output->device);
  output->device->GetImmediateContext(&output->context);
  ComPtr<ID3D11Resource> source;
  ComPtr<ID3D11Texture2D> scene_texture;
  source_target->GetResource(&source);
  if (!source || FAILED(source.As(&scene_texture)))
    return false;

  D3D11_TEXTURE2D_DESC desc{};
  scene_texture->GetDesc(&desc);
  if (desc.Format != DXGI_FORMAT_R16G16B16A16_TYPELESS || desc.SampleDesc.Count != 1)
    return false;

  desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
  desc.CPUAccessFlags = desc.MiscFlags = 0;
  ComPtr<ID3D11Texture2D> texture;
  if (FAILED(output->device->CreateTexture2D(&desc, nullptr, &texture)))
    return false;

  D3D11_RENDER_TARGET_VIEW_DESC target_desc{};
  source_target->GetDesc(&target_desc);
  D3D11_SHADER_RESOURCE_VIEW_DESC view_desc{};
  view_desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
  view_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  view_desc.Texture2D.MipLevels = 1;

  D3D11_BLEND_DESC blend{};
  auto &layer = blend.RenderTarget[0];
  layer.BlendEnable = TRUE;
  layer.SrcBlend = D3D11_BLEND_BLEND_FACTOR;
  layer.DestBlend = layer.DestBlendAlpha = D3D11_BLEND_ONE;
  layer.SrcBlendAlpha = D3D11_BLEND_ZERO;
  layer.BlendOp = layer.BlendOpAlpha = D3D11_BLEND_OP_ADD;
  layer.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN |
                                D3D11_COLOR_WRITE_ENABLE_BLUE;
  if (FAILED(output->device->CreateRenderTargetView(texture.Get(), &target_desc, &output->target)) ||
      FAILED(output->device->CreateShaderResourceView(texture.Get(), &view_desc, &output->texture)) ||
      FAILED(output->device->CreateBlendState(&blend, &output->additive)))
    return false;

  if (!install_title_render_hooks(output->context.Get()))
    return false;

  title_particle_output.store(std::move(output));
  return true;
}
