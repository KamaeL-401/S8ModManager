// 지도 렌더 시험: tools/map-view/export_map.py 가 뽑은 .s8map 을 그림 한 장(1920x1080)에 매 프레임 그린다.
// 캔버스의 표식 그림이 묶일 때 그려서 그 자리에 끼운다(수레바퀴·의식과 같은 길).
bool game_cursor(std::int64_t &x, std::int64_t &y);

// 지도가 떠 있는 동안 게임 창의 휠을 가로채 모은다(게임은 휠을 받지 않는다).
std::atomic<int> map_view_wheel{};

thread_local const MapController* starting_map{};
std::atomic<int> map_result{};
LRESULT CALLBACK map_view_message(int code, WPARAM wparam, LPARAM lparam) {
  auto *message = reinterpret_cast<MSG *>(lparam);
  if (code == HC_ACTION && wparam == PM_REMOVE && message->message == WM_MOUSEWHEEL) {
    map_view_wheel.fetch_add(GET_WHEEL_DELTA_WPARAM(message->wParam), std::memory_order_relaxed);
    message->message = WM_NULL;
  }
  return CallNextHookEx(nullptr, code, wparam, lparam);
}

struct BattleMapEnvironment;
struct MapViewOutput {
  std::shared_ptr<BattleMapEnvironment> environment;
  MapController controller{};
  std::atomic<int> cursor{-1};
  std::atomic<int> done{};
  std::atomic<bool> arrived{};
  // 카메라(그리는 스레드만 쓴다): 땅 위의 한 점(target)을 yaw·pitch·distance 로 둘러본다. Z 가 위, +Y 가 북쪽.
  float target[3]{}, yaw{}, pitch{1.08f}, distance{1};
  float low[2]{}, high[2]{}, reach{1}; // 지도 범위와 가장 멀리 물러날 거리
  float grabbed[2]{};
  bool panning{}, turning{};
  HHOOK wheel_hook{};
  ~MapViewOutput() {
    if (wheel_hook)
      UnhookWindowsHookEx(wheel_hook);
  }
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<ID3D11ShaderResourceView> marker, marker_srgb, image, image_srgb;
  ComPtr<ID3D11Buffer> camera;
  // 화면에 걸린 구역만 그린다: 그리기마다 간접 인자 다섯 개와 구역 범위(최소·최대 xyz).
  ComPtr<ID3D11Buffer> draw_arguments;
  std::vector<std::array<UINT, 5>> arguments;
  std::vector<std::array<float, 6>> bounds;
  // 판 4: 그리기마다 멀리서 쓸 가벼운 나무 두 단계(인덱스 수, 인덱스 자리, 꼭짓점 자리).
  std::vector<std::array<UINT, 6>> far_trees;
  ComPtr<ID3D11CommandList> commands;
  float view_projection[16]{}, sun[4]{}, focus[4]{};
  std::chrono::steady_clock::time_point previous;
  std::atomic<std::uint32_t> frame_microseconds{};
};

std::atomic<std::shared_ptr<MapViewOutput>> map_view_output;

extern "C" __declspec(dllexport) bool S8StartControlledMapV3(int city,int hero,const MapController* controller) {
  if (!controller || !controller->record || !controller->frame || !controller->pick || !controller->answer || !controller->command || !controller->place || starting_map || map_view_output.load()) return false;
  map_result.store(0);
  starting_map=controller;
  dispatch_mod_event(scripting::Event::OutingMapRequested,city,hero);
  starting_map=nullptr;
  return map_view_output.load()!=nullptr;
}
extern "C" __declspec(dllexport) int S8PollControlledMap() {
  return map_result.load();
}
namespace map_view_detail {
struct Header {
  char magic[4];
  std::uint32_t version, vertices, indices, instances, draws, materials, textures;
  float view_projection[16], sun[4], focus[4];
};
struct Material {
  std::int32_t texture, detail, alpha, blend;
  float color[4], other[4], mix[4];
};
struct Draw {
  std::uint32_t index, count, vertex, instance, instances, material;
};
struct MappedFile {
  HANDLE file{INVALID_HANDLE_VALUE}, mapping{};
  const std::byte *data{};
  std::uint64_t size{};
  explicit MappedFile(const wchar_t *path) {
    file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    LARGE_INTEGER length{};
    if (file == INVALID_HANDLE_VALUE || !GetFileSizeEx(file, &length))
      return;
    mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
    if (!mapping)
      return;
    data = static_cast<const std::byte *>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0));
    size = data ? static_cast<std::uint64_t>(length.QuadPart) : 0;
  }
  ~MappedFile() {
    if (data)
      UnmapViewOfFile(data);
    if (mapping)
      CloseHandle(mapping);
    if (file != INVALID_HANDLE_VALUE)
      CloseHandle(file);
  }
  MappedFile(const MappedFile &) = delete;
  MappedFile &operator=(const MappedFile &) = delete;
};
} // namespace map_view_detail

#include "map_battle_environment.inl"

namespace map_view_detail {
// 장치만 쓰는 무거운 준비(파일·텍스처·버퍼·전장 환경). 즉시 문맥을 안 쓰므로 일꾼 스레드에서 미리 만들 수 있다.
// 외출할 때 이것을 주 스레드에서 만들면 2초 넘게 멈췄다(ETW 측정, 12-14).
struct MapAssets {
  std::wstring path;
  std::unique_ptr<MappedFile> file;
  Header header{};
  std::vector<ComPtr<ID3D11ShaderResourceView>> textures, leaf_materials;
  const std::byte *materials{}, *draws{}, *bounds{}, *far_trees{}, *instances{};
  ComPtr<ID3D11Buffer> vertex_buffer, index_buffer, instance_buffer;
  std::shared_ptr<BattleMapEnvironment> environment;
};

// 0 이면 성공, 아니면 실패한 단계 번호(start_map_view 와 같은 번호).
int prepare_map_assets(ID3D11Device *device, const wchar_t *path, MapAssets &assets) {
  constexpr UINT vertex_stride = 32, instance_stride = 48;
  assets.path = path;
  assets.file = std::make_unique<MappedFile>(path);
  const auto &file = *assets.file;
  if (file.size < sizeof(Header))
    return 1;
  auto &header = assets.header;
  std::memcpy(&header, file.data, sizeof(header));
  if (std::memcmp(header.magic, "S8MP", 4) || header.version < 1 || header.version > 4 || !header.vertices || !header.indices ||
      !header.instances || !header.draws || !header.materials || header.textures > 4096)
    return 2;
  std::uint64_t offset = sizeof(Header);
  const auto take = [&](std::uint64_t bytes) -> const std::byte * {
    if (bytes > file.size - offset)
      return nullptr;
    const auto *at = file.data + offset;
    offset += bytes;
    return at;
  };

  if (header.version >= 2) {
    assets.environment=std::make_shared<BattleMapEnvironment>();
    if (!assets.environment->load(device,std::filesystem::path(path).parent_path())) return 14;
  }

  auto &textures = assets.textures;
  textures.resize(header.textures);
  std::vector<std::span<const std::byte>> base_levels;
  base_levels.reserve(header.textures);
  for (auto &view : textures) {
    std::uint32_t size[3];
    const auto *fields = take(sizeof(size));
    if (!fields)
      return 4;
    std::memcpy(size, fields, sizeof(size));
    const auto [texture_width, texture_height, mips] = size;
    if (!texture_width || !texture_height || texture_width > 16384 || texture_height > 16384 || !mips || mips > 15)
      return 4;
    std::array<D3D11_SUBRESOURCE_DATA, 15> levels{};
    for (std::uint32_t mip = 0; mip < mips; ++mip) {
      const UINT mip_width = (std::max)(texture_width >> mip, 1u), mip_height = (std::max)(texture_height >> mip, 1u);
      levels[mip].pSysMem = take(std::uint64_t{mip_width} * mip_height * 4);
      levels[mip].SysMemPitch = mip_width * 4;
      if (!levels[mip].pSysMem)
        return 4;
    }
    D3D11_TEXTURE2D_DESC desc{};
    base_levels.emplace_back(static_cast<const std::byte*>(levels[0].pSysMem),size_t(levels[0].SysMemPitch)*texture_height);
    desc.Width = texture_width;
    desc.Height = texture_height;
    desc.MipLevels = mips;
    desc.ArraySize = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> texture;
    D3D11_SHADER_RESOURCE_VIEW_DESC baseView{};
    baseView.Format=DXGI_FORMAT_R8G8B8A8_UNORM;baseView.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;
    baseView.Texture2D.MipLevels=mips;
    if (FAILED(device->CreateTexture2D(&desc, levels.data(), &texture)) ||
        FAILED(device->CreateShaderResourceView(texture.Get(), &baseView, &view)))
      return 5;
  }

  assets.materials = take(std::uint64_t{header.materials} * sizeof(Material));
  assets.draws = take(std::uint64_t{header.draws} * sizeof(Draw));
  // 판 3 은 그리기마다 구역 범위를 갖는다(tools/map-view/pack_map.py).
  assets.bounds = header.version >= 3 ? take(std::uint64_t{header.draws} * 24) : nullptr;
  // 판 4 는 가벼운 나무를 더한다(tools/map-view/far_trees.py).
  assets.far_trees = header.version == 4 ? take(std::uint64_t{header.draws} * 24) : nullptr;
  const auto vertex_bytes = std::uint64_t{header.vertices} * vertex_stride;
  const auto index_bytes = std::uint64_t{header.indices} * sizeof(std::uint32_t);
  const auto instance_bytes = std::uint64_t{header.instances} * instance_stride;
  const auto *vertices = take(vertex_bytes);
  const auto *indices = take(index_bytes);
  const auto *instances = take(instance_bytes);
  const auto *materials = assets.materials;
  if (!materials || !assets.draws || (header.version >= 3 && !assets.bounds) ||
      (header.version == 4 && !assets.far_trees) || !vertices || !indices || !instances || offset != file.size ||
      vertex_bytes > UINT_MAX || index_bytes > UINT_MAX || instance_bytes > UINT_MAX)
    return 6;
  assets.instances = instances;

  auto &vertex_buffer = assets.vertex_buffer, &index_buffer = assets.index_buffer, &instance_buffer = assets.instance_buffer;
  const D3D11_BUFFER_DESC vertex_desc{static_cast<UINT>(vertex_bytes), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER};
  const D3D11_BUFFER_DESC index_desc{static_cast<UINT>(index_bytes), D3D11_USAGE_IMMUTABLE, D3D11_BIND_INDEX_BUFFER};
  const D3D11_BUFFER_DESC instance_desc{static_cast<UINT>(instance_bytes), D3D11_USAGE_IMMUTABLE,
                                        D3D11_BIND_VERTEX_BUFFER};
  const D3D11_SUBRESOURCE_DATA vertex_data{vertices}, index_data{indices}, instance_data{instances};
  if (FAILED(device->CreateBuffer(&vertex_desc, &vertex_data, &vertex_buffer)) ||
      FAILED(device->CreateBuffer(&index_desc, &index_data, &index_buffer)) ||
      FAILED(device->CreateBuffer(&instance_desc, &instance_data, &instance_buffer)))
    return 8;
  // 잎 재질: 판 2 이상에서 blend 6 이고 그림이 있는 재질이 하나라도 있으면 읽는다.
  if (assets.environment) {
    assets.leaf_materials.resize(header.materials);
    for (std::uint32_t i = 0; i < header.materials; ++i) {
      Material material;
      std::memcpy(&material, materials + i * sizeof(Material), sizeof(material));
      if (material.blend != 6 || material.texture < 0 || material.texture >= static_cast<int>(header.textures))
        continue;
      if (!BattleMapEnvironment::loadFoliage(device,std::filesystem::path(path).parent_path(),
            {materials,size_t(header.materials)*sizeof(Material)},base_levels,assets.leaf_materials)) return 14;
      break;
    }
  }
  return 0;
}
} // namespace map_view_detail

// 미리 만든 지도 자원 한 벌. 한 번 쓰면 비우고, 다음 외출용은 모드가 다시 부탁한다.
struct PreparedMap {
  std::mutex lock;
  std::condition_variable done;
  std::shared_ptr<map_view_detail::MapAssets> ready;
  std::wstring wanted;
  bool working{};
  std::atomic<bool> pending{};
};
// 프로세스가 끝날 때 전역 소멸자로 이 자원을 놓으면, 이미 정리된 그래픽 드라이버 안에서 터져 게임이 안 꺼진다
// (이슈 42, atidxx64.dll). 일부러 놓지 않고 운영체제가 거두게 둔다.
PreparedMap &prepared_map = *new PreparedMap;

void request_map_prepare(std::wstring path) {
  std::scoped_lock lock(prepared_map.lock);
  if (prepared_map.ready && prepared_map.ready->path == path)
    return;
  prepared_map.wanted = std::move(path);
  prepared_map.pending.store(true, std::memory_order_release);
}

// Present 훅에서 부른다: 부탁이 있으면 게임 장치로 일꾼 스레드를 띄운다.
void kick_map_prepare(IDXGISwapChain *chain) {
  if (!prepared_map.pending.load(std::memory_order_acquire))
    return;
  ComPtr<ID3D11Device> device;
  if (FAILED(chain->GetDevice(IID_PPV_ARGS(&device))))
    return;
  std::wstring path;
  {
    std::scoped_lock lock(prepared_map.lock);
    if (prepared_map.working)
      return;
    prepared_map.pending.store(false, std::memory_order_relaxed);
    // 한 스레드 전용 장치면 다른 스레드에서 만들 수 없다: 외출할 때 주 스레드에서 만든다.
    if (device->GetCreationFlags() & D3D11_CREATE_DEVICE_SINGLETHREADED) {
      log_background(L"외출 지도 미리 만들기 건너뜀: 한 스레드 전용 장치");
      return;
    }
    path = std::move(prepared_map.wanted);
    prepared_map.working = true;
  }
  std::thread([device, path = std::move(path)] {
    const auto started = std::chrono::steady_clock::now();
    auto assets = std::make_shared<map_view_detail::MapAssets>();
    const int step = map_view_detail::prepare_map_assets(device.Get(), path.c_str(), *assets);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started).count();
    {
      std::scoped_lock lock(prepared_map.lock);
      prepared_map.working = false;
      if (!step)
        prepared_map.ready = std::move(assets);
    }
    prepared_map.done.notify_all();
    log_background(step ? L"외출 지도 미리 만들기 실패: 단계 " + std::to_wstring(step)
                        : L"외출 지도 미리 만듦: " + std::to_wstring(ms) + L"ms");
  }).detach();
}

// 만드는 중이면 끝날 때까지 기다린다(처음부터 다시 만드는 것보다 짧다).
std::shared_ptr<map_view_detail::MapAssets> take_prepared_map(const wchar_t *path) {
  std::unique_lock lock(prepared_map.lock);
  prepared_map.done.wait(lock, [] { return !prepared_map.working; });
  if (!prepared_map.ready || prepared_map.ready->path != path)
    return nullptr;
  return std::exchange(prepared_map.ready, nullptr);
}

// 0 이면 성공, 아니면 실패한 단계 번호.
int start_map_view(void *marker_texture, const wchar_t *path, std::span<const std::byte> vertex_code,
                   std::span<const std::byte> pixel_code) {
  using namespace map_view_detail;
  constexpr UINT width = 1920, height = 1080, vertex_stride = 32, instance_stride = 48;
  auto output = std::make_shared<MapViewOutput>();
  output->marker = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x08);
  output->marker_srgb = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x10);
  if (!output->marker)
    return 3;
  ComPtr<ID3D11Device> device;
  output->marker->GetDevice(&device);
  device->GetImmediateContext(&output->context);
  auto assets = take_prepared_map(path);
  if (!assets) {
    assets = std::make_shared<MapAssets>();
    if (const int step = prepare_map_assets(device.Get(), path, *assets))
      return step;
  }
  const auto &header = assets->header;
  output->environment = assets->environment;
  const auto &textures = assets->textures;
  const auto &leaf_materials = assets->leaf_materials;
  const auto *materials = assets->materials, *draws = assets->draws, *bounds = assets->bounds,
             *far_trees = assets->far_trees, *instances = assets->instances;
  const auto &vertex_buffer = assets->vertex_buffer, &index_buffer = assets->index_buffer,
             &instance_buffer = assets->instance_buffer;
  const D3D11_BUFFER_DESC camera_desc{128, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE};
  if (FAILED(device->CreateBuffer(&camera_desc, nullptr, &output->camera)))
    return 8;
  struct MaterialConstants {
    float color[4], other[4], mix[4], flags[4];
  };
  struct MaterialState {
    ComPtr<ID3D11Buffer> constants;
    std::array<ID3D11ShaderResourceView *, 2> views{};
    bool water{};
    bool coast{};
    ComPtr<ID3D11ShaderResourceView> leafBase;
  };
  std::vector<MaterialState> states(header.materials);
  for (std::uint32_t i = 0; i < header.materials; ++i) {
    Material material;
    std::memcpy(&material, materials + i * sizeof(Material), sizeof(material));
    if (material.texture >= static_cast<int>(header.textures) || material.detail >= static_cast<int>(header.textures))
      return 7;
    MaterialConstants constants{};
    std::memcpy(constants.color, material.color, sizeof(float) * 12);
    constants.mix[3] = static_cast<float>(material.blend);
    constants.flags[0] = material.texture >= 0 ? 1.0f : 0.0f;
    constants.flags[1] = material.detail >= 0 ? 1.0f : 0.0f;
    constants.flags[2] = material.alpha != 0 ? 1.0f : 0.0f;
    constants.flags[3] = output->environment ? 1.f : 0.f;
    states[i].coast = output->environment && material.blend == 8;
    states[i].water = output->environment && (material.blend == 7 || material.blend == 8);
    if (material.texture >= 0)
      states[i].views[0] = textures[material.texture].Get();
    if (material.detail >= 0)
      states[i].views[1] = textures[material.detail].Get();
    if(output->environment && material.blend==6 && states[i].views[0]) {
      states[i].leafBase=i<leaf_materials.size()?leaf_materials[i]:nullptr;
      if (!states[i].leafBase) return 14;
    }
    const D3D11_BUFFER_DESC desc{static_cast<UINT>(sizeof(constants)), D3D11_USAGE_IMMUTABLE, D3D11_BIND_CONSTANT_BUFFER};
    const D3D11_SUBRESOURCE_DATA data{&constants};
    if (FAILED(device->CreateBuffer(&desc, &data, &states[i].constants)))
      return 7;
  }


  ComPtr<ID3D11VertexShader> vertex_shader;
  ComPtr<ID3D11PixelShader> pixel_shader;
  ComPtr<ID3D11InputLayout> layout;
  const D3D11_INPUT_ELEMENT_DESC elements[]{
      {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
      {"WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
      {"WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1}};
  if (FAILED(device->CreateVertexShader(vertex_code.data(), vertex_code.size(), nullptr, &vertex_shader)) ||
      FAILED(device->CreatePixelShader(pixel_code.data(), pixel_code.size(), nullptr, &pixel_shader)) ||
      FAILED(device->CreateInputLayout(elements, 6, vertex_code.data(), vertex_code.size(), &layout)))
    return 9;

  D3D11_TEXTURE2D_DESC target_desc{};
  target_desc.Width = width;
  target_desc.Height = height;
  target_desc.MipLevels = target_desc.ArraySize = target_desc.SampleDesc.Count = 1;
  target_desc.Format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
  target_desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
  auto depth_desc = target_desc;
  depth_desc.Format = DXGI_FORMAT_R32_TYPELESS;
  depth_desc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
  D3D11_DEPTH_STENCIL_VIEW_DESC dsv{};
  dsv.Format=DXGI_FORMAT_D32_FLOAT;dsv.ViewDimension=D3D11_DSV_DIMENSION_TEXTURE2D;
  D3D11_RENDER_TARGET_VIEW_DESC color_desc{};
  color_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  color_desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
  D3D11_SHADER_RESOURCE_VIEW_DESC image_desc{};
  image_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  image_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  image_desc.Texture2D.MipLevels = 1;
  auto image_srgb_desc = image_desc;
  image_srgb_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
  D3D11_RASTERIZER_DESC raster_desc{};
  raster_desc.FillMode = D3D11_FILL_SOLID;
  raster_desc.CullMode = D3D11_CULL_NONE;
  raster_desc.DepthClipEnable = TRUE;
  D3D11_SAMPLER_DESC sampler_desc{};
  sampler_desc.Filter = D3D11_FILTER_ANISOTROPIC;
  sampler_desc.MaxAnisotropy = 8;
  sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
  sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
  sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
  ComPtr<ID3D11Texture2D> target, depth;
  ComPtr<ID3D11RenderTargetView> color_view;
  ComPtr<ID3D11RenderTargetView> display_srgb;
  ComPtr<ID3D11DepthStencilView> depth_view;
  ComPtr<ID3D11ShaderResourceView> depth_read;
  auto depth_srv=image_desc;depth_srv.Format=DXGI_FORMAT_R32_FLOAT;
  ComPtr<ID3D11RasterizerState> raster;
  ComPtr<ID3D11SamplerState> sampler;
  ComPtr<ID3D11DeviceContext> recording;
  if (FAILED(device->CreateTexture2D(&target_desc, nullptr, &target)) ||
      FAILED(device->CreateRenderTargetView(target.Get(), &color_desc, &color_view)) ||
      FAILED(device->CreateShaderResourceView(target.Get(), &image_desc, &output->image)) ||
      FAILED(device->CreateShaderResourceView(target.Get(), &image_srgb_desc, &output->image_srgb)) ||
      FAILED(device->CreateTexture2D(&depth_desc, nullptr, &depth)) ||
      FAILED(device->CreateDepthStencilView(depth.Get(), &dsv, &depth_view)) ||
      FAILED(device->CreateShaderResourceView(depth.Get(), &depth_srv, &depth_read)) ||
      FAILED(device->CreateRasterizerState(&raster_desc, &raster)) ||
      FAILED(device->CreateSamplerState(&sampler_desc, &sampler)) ||
      FAILED(device->CreateDeferredContext(0, &recording)))
    return 10;

  if (output->environment) {
    auto display_desc=color_desc;
    display_desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    if (FAILED(device->CreateRenderTargetView(target.Get(),&display_desc,&display_srgb))) return 10;
  }
  constexpr FLOAT sea[4]{0.035f, 0.07f, 0.09f, 1.0f};
  const D3D11_VIEWPORT viewport{0, 0, static_cast<FLOAT>(width), static_cast<FLOAT>(height), 0, 1};
  ID3D11Buffer *const buffers[]{vertex_buffer.Get(), instance_buffer.Get()};
  constexpr UINT strides[]{vertex_stride, instance_stride}, offsets[]{0, 0};
  if (output->environment) {
    recording->RSSetState(raster.Get());
    output->environment->renderCloud(recording.Get(),sampler.Get());
    recording->PSSetShaderResources(4,1,output->environment->cloudMap.read.GetAddressOf());
    ID3D11ShaderResourceView* roads[]{output->environment->roadDistance.Get(),output->environment->roadGround.Get(),output->environment->roadGrid.Get()};
    recording->PSSetShaderResources(7,3,roads);
  }
  recording->ClearRenderTargetView(color_view.Get(), sea);
  recording->ClearDepthStencilView(depth_view.Get(), D3D11_CLEAR_DEPTH, 1, 0);
  recording->IASetVertexBuffers(0, 2, buffers, strides, offsets);
  recording->IASetIndexBuffer(index_buffer.Get(), DXGI_FORMAT_R32_UINT, 0);
  recording->IASetInputLayout(layout.Get());
  recording->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  recording->VSSetShader(vertex_shader.Get(), nullptr, 0);
  recording->VSSetConstantBuffers(0, 1, output->camera.GetAddressOf());
  recording->PSSetShader(pixel_shader.Get(), nullptr, 0);
  recording->PSSetConstantBuffers(0, 1, output->camera.GetAddressOf());
  recording->PSSetSamplers(0, 1, sampler.GetAddressOf());
  recording->RSSetViewports(1, &viewport);
  recording->RSSetState(raster.Get());
  recording->OMSetRenderTargets(1, color_view.GetAddressOf(), depth_view.Get());
  // 간접 인자의 자리까지 함께 기억한다.
  struct Queued { UINT material, arguments; };
  std::vector<Queued> water,leaves;
  output->arguments.resize(header.draws);
  if (bounds) {
    output->bounds.resize(header.draws);
    std::memcpy(output->bounds.data(), bounds, std::size_t{header.draws} * 24);
  }
  if (far_trees) {
    output->far_trees.resize(header.draws);
    std::memcpy(output->far_trees.data(), far_trees, std::size_t{header.draws} * 24);
    for (const auto &tree : output->far_trees)
      for (int level = 0; level < 6; level += 3)
        if (tree[level + 1] > header.indices || tree[level] > header.indices - tree[level + 1] || tree[level + 2] >= header.vertices)
          return 11;
  }
  for (std::uint32_t i = 0; i < header.draws; ++i) {
    Draw draw;
    std::memcpy(&draw, draws + i * sizeof(Draw), sizeof(draw));
    output->arguments[i] = {draw.count, draw.instances, draw.index, draw.vertex, draw.instance};
  }
  const UINT argument_bytes = header.draws * 20;
  const D3D11_BUFFER_DESC argument_desc{argument_bytes, D3D11_USAGE_DEFAULT, 0, 0, D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS};
  const D3D11_SUBRESOURCE_DATA argument_data{output->arguments.data()};
  if (FAILED(device->CreateBuffer(&argument_desc, &argument_data, &output->draw_arguments)))
    return 8;
  std::uint32_t bound_material = UINT_MAX;
  for (std::uint32_t i = 0; i < header.draws; ++i) {
    Draw draw;
    std::memcpy(&draw, draws + i * sizeof(Draw), sizeof(draw));
    if (draw.material >= header.materials || draw.index > header.indices ||
        draw.count > header.indices - draw.index || draw.vertex >= header.vertices || draw.vertex > INT_MAX ||
        draw.instance > header.instances || draw.instances > header.instances - draw.instance)
      return 11;
    const auto &state = states[draw.material];
    if(state.leafBase){leaves.push_back({draw.material,i*20});continue;}
    if (state.water) {
      water.push_back({draw.material,i*20});continue;
    }
    if (bound_material != draw.material) {
      recording->PSSetConstantBuffers(1, 1, state.constants.GetAddressOf());
      recording->PSSetShaderResources(0, 2, state.views.data());
      bound_material = draw.material;
    }
    recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(), i * 20);
  }
  if (starting_map) {
    output->controller=*starting_map;
    if (!output->controller.record(recording.Get())) return 13;
    recording->IASetVertexBuffers(0,2,buffers,strides,offsets);
    recording->IASetIndexBuffer(index_buffer.Get(),DXGI_FORMAT_R32_UINT,0);
  }
  if (output->environment) output->environment->beginHdr(recording.Get(),output->image.Get());
  if (!leaves.empty()) {
    auto& env=*output->environment;
    env.beginLeaves(recording.Get(),depth_view.Get(),sampler.Get());
    for(const auto& draw:leaves) {
      const auto& state=states[draw.material];
      env.leafMaterial(recording.Get(),state.leafBase.Get(),state.views[1]);
      recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
    }
    env.finishLeaves(recording.Get(),env.hdrScene.write[0].Get(),depth_read.Get(),sampler.Get());
  }
  if (!water.empty()) {
    auto& env=*output->environment;
    env.beginRiver(recording.Get(),depth_view.Get(),depth_read.Get(),output->camera.Get(),sampler.Get());
    for (const auto& draw:water) {
      recording->VSSetShader(states[draw.material].coast?env.coastVertex.Get():env.riverVertex.Get(),nullptr,0);
      recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
    }
    env.finishRiver(recording.Get(),env.hdrScene.write[0].Get(),depth_read.Get(),env.roadDistance.Get(),sampler.Get());
  }
  if (output->environment) {
    auto& env=*output->environment;
    env.renderAtmosphere(recording.Get(),depth_read.Get(),sampler.Get(),output->camera.Get(),!water.empty());
    env.renderAerial(recording.Get(),env.atmosphereScene.write[0].Get(),depth_read.Get(),sampler.Get());
    env.finishHdr(recording.Get(),display_srgb.Get(),depth_read.Get());
  }
  if (FAILED(recording->FinishCommandList(FALSE, &output->commands)) ||
      !install_title_render_hooks(output->context.Get()))
    return 12;

  std::memcpy(output->view_projection, header.view_projection, sizeof(float) * 24);
  // 지도 범위는 인스턴스(나무·도시·명산)가 놓인 자리로 잡는다. 처음에는 지도 전체가 들어오게 물러난다.
  float low[3]{FLT_MAX, FLT_MAX, FLT_MAX}, high[3]{-FLT_MAX, -FLT_MAX, -FLT_MAX};
  double height_sum = 0;
  for (std::uint32_t i = 0; i < header.instances; ++i) {
    float rows[12];
    std::memcpy(rows, instances + std::uint64_t{i} * instance_stride, sizeof(rows));
    for (int axis = 0; axis < 3; ++axis) {
      low[axis] = (std::min)(low[axis], rows[axis * 4 + 3]);
      high[axis] = (std::max)(high[axis], rows[axis * 4 + 3]);
    }
    height_sum += rows[11];
  }
  for (int axis = 0; axis < 2; ++axis) {
    output->low[axis] = low[axis];
    output->high[axis] = high[axis];
    output->target[axis] = (low[axis] + high[axis]) / 2;
  }
  output->target[2] = static_cast<float>(height_sum / header.instances);
  output->reach = (std::max)((high[0] - low[0]) * 9 / 16, high[1] - low[1]) * 1.9f;
  output->distance = output->reach * 0.6f;
  // 메뉴를 막 누른 참이라 앞 창이 게임 창이다. 그 창의 스레드에서 휠을 받는다.
  DWORD process{};
  const DWORD thread = GetWindowThreadProcessId(GetForegroundWindow(), &process);
  map_view_wheel = 0;
  if (thread && process == GetCurrentProcessId())
    output->wheel_hook = SetWindowsHookExW(WH_GETMESSAGE, map_view_message, nullptr, thread);
  output->previous = std::chrono::steady_clock::now();
  map_view_output.store(std::move(output));
  return 0;
}

// 화면 밖 구역은 인스턴스 수를 0 으로 올려 건너뛴다.
void cull_map_view(ID3D11DeviceContext *context, MapViewOutput &output, const float *m) {
  if (output.bounds.empty())
    return;
  auto visible = output.arguments;
  // 지도 한 칸이 화면에서 이보다 작아지면 한 단계씩 가벼운 나무를 쓴다.
  constexpr float far_tree_pixels[]{62, 17};
  const float pixels = 960 * std::hypot(m[0], m[1], m[2]);
  const int level = pixels < far_tree_pixels[1] ? 3 : pixels < far_tree_pixels[0] ? 0 : -1;
  if (level >= 0)
    for (std::size_t i = 0; i < output.far_trees.size(); ++i) {
      const auto &tree = output.far_trees[i];
      visible[i][0] = tree[level];
      visible[i][2] = tree[level + 1];
      visible[i][3] = tree[level + 2];
    }
  for (std::size_t i = 0; i < visible.size(); ++i) {
    const auto &box = output.bounds[i];
    unsigned outside = 63;
    for (int corner = 0; corner < 8 && outside; ++corner) {
      const float x = box[corner & 1 ? 3 : 0], y = box[corner & 2 ? 4 : 1], z = box[corner & 4 ? 5 : 2];
      const auto row = [&](int k) { return m[k * 4] * x + m[k * 4 + 1] * y + m[k * 4 + 2] * z + m[k * 4 + 3]; };
      const float px = row(0), py = row(1), pz = row(2), w = row(3);
      outside &= (px < -w ? 1u : 0u) | (px > w ? 2u : 0u) | (py < -w ? 4u : 0u) | (py > w ? 8u : 0u) |
                 (pz < 0 ? 16u : 0u) | (pz > w ? 32u : 0u);
    }
    if (outside)
      visible[i][1] = 0;
  }
  context->UpdateSubresource(output.draw_arguments.Get(), 0, nullptr, visible.data(), 0, 0);
}

void update_map_view(ID3D11DeviceContext *context, MapViewOutput &output) {
  const auto now = std::chrono::steady_clock::now();
  const auto interval = std::chrono::duration_cast<std::chrono::microseconds>(now - output.previous).count();
  output.previous = now;
  // 프레임 간격의 느린 평균. 닫을 때 모드가 읽어 기록한다.
  const auto average = output.frame_microseconds.load(std::memory_order_relaxed);
  output.frame_microseconds.store(
      average ? static_cast<std::uint32_t>((average * 15ull + static_cast<std::uint64_t>(interval)) / 16)
              : static_cast<std::uint32_t>(interval),
      std::memory_order_relaxed);

  // 왼쪽 끌기 = 이동, 가운데 끌기 또는 Q·E(돌리기)·R·F(기울이기) = 회전, 휠 = 다가가기.
  constexpr float tangent = 0.3153f; // 세로 시야 35도의 절반
  constexpr float aspect = 16.0f / 9.0f;
  std::int64_t x{}, y{};
  const int wheel = map_view_wheel.exchange(0, std::memory_order_relaxed);
  if(output.controller.frame){
    float constants[32]{};
    std::copy_n(output.sun,4,constants+16);
    constants[22]=1.f;
    DWORD pid{};
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    const int cursor = output.cursor.load();
    const bool active = pid == GetCurrentProcessId() && cursor >= 0;
    x = cursor & 0xffff;
    y = cursor >> 16;
    int done=output.controller.frame(constants,static_cast<float>(interval)*1e-6f,
                                     int(x),int(y),active ? wheel : 0,active);
    constants[31]=output.environment?1.f:0.f;
    if(done==2)output.arrived.store(true);
    else if(done)output.done.store(done);
    D3D11_MAPPED_SUBRESOURCE mapped{};
    if(SUCCEEDED(context->Map(output.camera.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped))){
      std::memcpy(mapped.pData,constants,sizeof(constants));
      context->Unmap(output.camera.Get(),0);
      if (output.environment && !output.environment->update(context,constants)) {output.done.store(-1);return;}
      cull_map_view(context,output,constants);
      context->ExecuteCommandList(output.commands.Get(),TRUE);
    }else output.done.store(-1);
    return;
  }
  if (game_cursor(x, y)) {
    const auto held = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
    const float cursor[2]{static_cast<float>(x) / 960.0f - 1.0f, 1.0f - static_cast<float>(y) / 540.0f};
    const float moved[2]{cursor[0] - output.grabbed[0], cursor[1] - output.grabbed[1]};
    const float seconds = (std::min)(static_cast<float>(interval) / 1e6f, 0.1f);
    output.distance *= std::pow(0.85f, wheel / 120.0f);
    const bool pan = held(VK_LBUTTON), turn = held(VK_MBUTTON);
    if (turn && output.turning) {
      output.yaw -= moved[0] * 2.4f;
      output.pitch -= moved[1] * 1.2f;
    }
    output.yaw += ((held('E') ? 1.0f : 0.0f) - (held('Q') ? 1.0f : 0.0f)) * seconds * 1.2f;
    output.pitch += ((held('R') ? 1.0f : 0.0f) - (held('F') ? 1.0f : 0.0f)) * seconds * 0.8f;
    output.pitch = (std::clamp)(output.pitch, 0.2f, 1.54f);
    if (pan && output.panning) {
      // 화면에서 끈 만큼 땅 위의 점이 따라오게 한다.
      const float across = -moved[0] * output.distance * tangent * aspect;
      const float along = -moved[1] * output.distance * tangent / std::sin(output.pitch);
      output.target[0] += across * std::cos(output.yaw) + along * std::sin(output.yaw);
      output.target[1] += -across * std::sin(output.yaw) + along * std::cos(output.yaw);
    }
    output.panning = pan;
    output.turning = turn;
    std::memcpy(output.grabbed, cursor, sizeof(cursor));
  } else {
    output.panning = output.turning = false;
  }
  output.distance = (std::clamp)(output.distance, output.reach * 0.004f, output.reach);
  for (int axis = 0; axis < 2; ++axis)
    output.target[axis] = (std::clamp)(output.target[axis], output.low[axis], output.high[axis]);

  // 보는 방향 d, 오른쪽 r, 위 u. 행렬은 행 우선이고 clip = M * 점.
  const float sine = std::sin(output.pitch), cosine = std::cos(output.pitch);
  const float forward[2]{std::sin(output.yaw), std::cos(output.yaw)};
  const float eye[3]{output.target[0] - forward[0] * output.distance * cosine,
                     output.target[1] - forward[1] * output.distance * cosine,
                     output.target[2] + output.distance * sine};
  const float d[3]{forward[0] * cosine, forward[1] * cosine, -sine};
  const float r[3]{forward[1], -forward[0], 0};
  const float u[3]{r[1] * d[2] - r[2] * d[1], r[2] * d[0] - r[0] * d[2], r[0] * d[1] - r[1] * d[0]};
  const auto dot = [](const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
  const float near_plane = (std::max)(output.distance * 0.02f, 0.02f), far_plane = output.distance + output.reach * 3;
  const float depth = far_plane / (far_plane - near_plane);
  const float across_scale = 1.0f / (tangent * aspect), up_scale = 1.0f / tangent;
  struct {
    float view_projection[16], sun[4], view[4], actor[4]{}, motion[4]{};
  } constants{{r[0] * across_scale, r[1] * across_scale, r[2] * across_scale, -dot(r, eye) * across_scale,
               u[0] * up_scale, u[1] * up_scale, u[2] * up_scale, -dot(u, eye) * up_scale,
               d[0] * depth, d[1] * depth, d[2] * depth, -dot(d, eye) * depth - near_plane * depth,
               d[0], d[1], d[2], -dot(d, eye)},
              {output.sun[0], output.sun[1], output.sun[2], 0},
              {0, 0, 1, 0}};
  D3D11_MAPPED_SUBRESOURCE mapped{};
  if (FAILED(context->Map(output.camera.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
    return;
  constants.motion[3]=output.environment?1.f:0.f;
  std::memcpy(mapped.pData, &constants, sizeof(constants));
  context->Unmap(output.camera.Get(), 0);
  if (output.environment && !output.environment->update(context,constants.view_projection)) return;
  cull_map_view(context, output, constants.view_projection);
  context->ExecuteCommandList(output.commands.Get(), TRUE);
}
