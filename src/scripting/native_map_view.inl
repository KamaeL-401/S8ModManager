// 지도 렌더 시험: tools/map-view/export_map.py 가 뽑은 .s8map 을 그림 한 장(품질별 해상도)에 매 프레임 그린다.
// 캔버스의 표식 그림이 묶일 때 그려서 그 자리에 끼운다(수레바퀴·의식과 같은 길).
bool game_cursor(std::int64_t &x, std::int64_t &y);

// 지도가 떠 있는 동안 게임 창의 휠을 가로채 모은다(게임은 휠을 받지 않는다).
std::atomic<int> map_view_wheel{};

thread_local const MapController* starting_map{};
// 외출 요청이 반환되면 호출자의 지역 변수는 사라진다. 준비 화면이 끝날 때까지 함수표를 보관한다.
std::optional<MapController> loading_map;
std::atomic<ID3D11DeviceContext *> covered_city_context{};
std::atomic<ULONGLONG> city_covered_until{};
std::atomic<unsigned> skipped_city_draws{}, covered_city_frames{};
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
struct SunShadow;
namespace map_view_detail { struct GroundPages; struct MapSectors; struct VisibleForest; }
#include "season_plain.h"
#include "season_atlas.h"
#include "season_pages.h"
#include "season_grass.h"
#include "city_fog.h"
#include "city_cloud.h"
#include "city_aerial.h"
#include "city_leaves.h"
#include "city_contact.h"
#include "city_shadow.h"
#include "terrain_plain.h"
#include "terrain_atlas.h"
#include "terrain_pages.h"
#include "map_fsr.inl"
#include "map_lod.inl"
struct MapViewOutput {
  MapLod lod;
  MapFsr fsr;
  MapRain rain;
  std::shared_ptr<map_view_detail::MapSectors> sectors;
  std::vector<UINT> forestParents;
  std::shared_ptr<map_view_detail::VisibleForest> forest;
  std::array<float,16> culledMatrix{};
  bool culled{};
  std::shared_ptr<map_view_detail::GroundPages> ground;
  std::filesystem::path zoomCapture;
  UINT zoomFrame{};
  std::shared_ptr<BattleMapEnvironment> environment;
  std::shared_ptr<SunShadow> sunShadow;
  // 그림자가 따라갈 원래 그리기: 인자 자리와 원본 자리.
  struct Cast { UINT slot,source; };
  std::vector<Cast> casts;
  MapController controller{};
  UINT season{},shot{};
  enum class Weather { Clear, Cloudy, Rain, Downpour, Snow };
  Weather weather{};
  int weatherEffect{};
  void* precipitation{};
  unsigned weatherFrames{};
  std::atomic<ID3D11ShaderResourceView*> rainViews[4]{};

  bool usesRainView(ID3D11ShaderResourceView* source) const {
    if(source)for(auto& view:rainViews)if(view.load()==source)return true;
    return false;
  }

  ComPtr<ID3D11RenderTargetView> rainTarget;
  D3D11_VIEWPORT rainViewport{}, gameViewport{};
  ComPtr<ID3D11Texture2D> dryMap, wetMap;
  ComPtr<ID3D11ShaderResourceView> dryView, dryViewSrgb;
  ComPtr<ID3D11BlendState> weatherMix;
  float lastRainCenter[3]{},lastRainScale{};
  std::atomic<float> rainX{},rainY{},rainZ{};
  ComPtr<ID3D11BlendState> rainOriginal;
  ComPtr<ID3D11BlendState> rainBlend;
  bool rainBound{},rainReady{};
  std::atomic<UINT> rainDraws{},rainFrames{};

  // 북평, 낙양, 건업, 성도, 건녕, 서북 두 지점, 상용·장안 산지, 영창, 석림
  static constexpr float views[][3]{{362.82f,465.31f,.39f},{286.65f,366.12f,.88f},{401.39f,300.27f,.34f},
                                    {116.67f,284.45f,3.15f},{117.5f,204.4f,8.23f},
                                    {85.52f,431.19f,7.38f},{93.99f,402.90f,7.65f},
                                    {231.f,322.f,5.f},{204.f,359.f,4.4f},
                                    {50.f,240.f,8.4f},{130.f,183.f,5.f},
                                    // 외곽 산지와 강변, 강어귀
                                    {192.f,435.f,5.83f},{74.f,321.f,10.23f},{196.f,251.f,7.82f},
                                    {389.f,238.f,4.57f},{162.f,166.f,3.77f},{66.f,207.f,6.93f},
                                    {429.f,459.f,.38f},{393.f,302.f,.52f},{220.f,298.f,1.78f},
                                    {250.f,296.f,1.52f},{29.f,240.f,6.f},
                                    // 기존 통행 불가 산지의 수풀
                                    {105.f,137.7f,3.51f},{260.3f,115.f,.49f},{413.f,182.3f,.25f},
                                    {441.f,234.f,.49f},{217.3f,208.f,2.57f},{36.7f,330.f,6.48f},
                                    {60.3f,376.3f,5.61f},{113.f,358.f,11.2f},{185.7f,441.7f,5.98f},
                                    {111.7f,467.3f,4.87f},{261.f,491.7f,7.02f},{360.7f,506.7f,7.19f}};

  static constexpr UINT shotCount=4*std::size(views);
  std::filesystem::path treeCapture;
  bool lightCapture{};
  // 첫 네 장은 같은 위치의 아침·정오·저녁과 구름 이동, 이후 네 장씩 사계절.
  static constexpr UINT lightViews[]{5,6,23,4,0,19,8,1};
  static constexpr UINT shadowStart=4*(1+std::size(lightViews));

  bool capturing() const {
    return !treeCapture.empty() && shot<(lightCapture ? shadowStart+2 : shotCount);
  }

  UINT renderSeason() const {
    return capturing() && (!lightCapture || (shot>=4 && shot<shadowStart)) ? shot%4 : season;
  }

  UINT captureFirst{};
  std::vector<UINT> captureSeasons;
  std::atomic<int> cursor{-1};
  std::atomic<int> done{};
  std::atomic<bool> arrived{};
  std::atomic<bool> cityHidden{true};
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
  float cityLight[20]{};
  std::chrono::steady_clock::time_point previous;
  std::atomic<std::uint32_t> frame_microseconds{};
};

// 정상 종료는 S8StopControlledMap에서 처리한다. ExitProcess로 곧장 나갈 때의 전역 소멸은 피한다(#42).
auto &map_view_output = *new std::atomic<std::shared_ptr<MapViewOutput>>;

extern "C" __declspec(dllexport) bool S8StartControlledMapV3(int city,int hero,const MapController* controller) {
  if (!controller || !controller->record || !controller->frame || !controller->pick || !controller->answer ||
      !controller->command || !controller->place || starting_map || loading_map || map_view_output.load()) return false;

  map_result.store(0);
  starting_map=controller;
  dispatch_mod_event(scripting::Event::OutingMapRequested,city,hero);
  starting_map=nullptr;

  return loading_map.has_value() || map_view_output.load()!=nullptr;
}

extern "C" __declspec(dllexport) int S8PollControlledMap() {
  return map_result.load();
}

namespace map_view_detail {
bool low_map_memory(const MEMORYSTATUSEX &ram) {
  return ram.dwMemoryLoad >= 90 || ram.ullAvailPhys < (2ull << 30) || ram.ullAvailPageFile < (1ull << 30);
}

// 시험 표식: 게임 폴더의 scripts\map-low-memory 에 MiB 를 적으면 여유 RAM 이 그만큼인 것으로 본다(이슈 45 시험용).
bool read_map_memory(MEMORYSTATUSEX &ram) {
  if (!GlobalMemoryStatusEx(&ram))
    return false;

  static const auto marker = [] {
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);
    return std::filesystem::path(image).parent_path() / L"scripts" / L"map-low-memory";
  }();
  std::uint64_t free{};
  if (std::ifstream(marker) >> free)
    ram.ullAvailPhys = (std::min)(ram.ullAvailPhys, free << 20);

  return true;
}

bool stop_preparation(const std::atomic<bool> *cancelled) {
  if (!cancelled)
    return false; // 플레이어가 실제로 연 지도는 사전 준비의 제한을 받지 않는다.
  MEMORYSTATUSEX ram{sizeof(ram)};
  return cancelled->load(std::memory_order_relaxed) || !read_map_memory(ram) || low_map_memory(ram);
}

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

#include "pungun_atlas.inl"
#include "map_battle_environment.inl"
#include "map_sun_shadow.inl"

namespace map_view_detail {
#include "map_city_trees.inl"
#include "map_castles.inl"
#include "map_ground_pages.inl"
#include "map_sectors.inl"
#include "map_visible_forest.inl"
#include "map_river_bank.inl"
#include "map_river_shore.inl"
// 장치만 쓰는 무거운 준비(파일·텍스처·버퍼·전장 환경). 즉시 문맥을 안 쓰므로 일꾼 스레드에서 미리 만들 수 있다.
// 외출할 때 이것을 주 스레드에서 만들면 2초 넘게 멈췄다(ETW 측정, 12-14).
enum class Grade { Low, Medium, High, Ultra };
struct OutputSize { UINT width, height; };

OutputSize map_render_size(Grade grade,OutputSize display) {
  // 상은 세로 1080까지, 최상은 4K 화소 수까지 화면 해상도 그대로. 상의 화소 한도는 초광폭에서 너무 무거워지지 않게 한다.
  const UINT budget=grade==Grade::Ultra?3840u*2160u:2560u*1440u;
  const double pixels=double(display.width)*display.height;
  UINT height=display.height;
  if (pixels>budget)
    height=static_cast<UINT>(display.height*std::sqrt(budget/pixels));
  if (grade==Grade::High)height=(std::min)(height,1080u);
  if (height==display.height)return display;

  const UINT width=(std::max)(1u,(display.width*height+display.height/2)/display.height);
  return {(std::min)(width,budget/height),height};
}

std::atomic<Grade> selected_grade{Grade::Medium};
std::atomic<OutputSize> output_size{OutputSize{}};
UINT ground_capacity(ID3D11Device *device);

struct MapAssets {
  std::vector<MapLod::Binding> lod;
  std::vector<MapCastles::Site> cities;
  std::vector<UINT> cityKinds;
  std::vector<bool> cityDraws;
  OutputSize display{1920,1080};
  Grade grade=Grade::Medium;
  UINT width=1920,height=1080,treeCount{},rockCount{};
  std::shared_ptr<MapSectors> sectors;
  std::shared_ptr<GroundPages> ground;
  std::wstring path;
  FILETIME modified{};
  std::uint64_t file_size{};
  bool reused{};
  Header header{};
  std::vector<ComPtr<ID3D11ShaderResourceView>> textures, leaf_materials;
  std::vector<Material> materials;
  std::vector<Draw> draws;
  std::vector<std::vector<CityTrees::Batch>> forests;
  std::vector<std::array<float, 6>> bounds;
  std::vector<std::array<UINT, 6>> far_trees;
  float low[2]{FLT_MAX, FLT_MAX}, high[2]{-FLT_MAX, -FLT_MAX}, average_height{};
  ComPtr<ID3D11Buffer> vertex_buffer, index_buffer, instance_buffer;
  std::shared_ptr<BattleMapEnvironment> environment;
  std::shared_ptr<SunShadow> sunShadow;
};

// 0 이면 성공, 아니면 실패한 단계 번호(start_map_view 와 같은 번호).
int prepare_map_assets(ID3D11Device *device, const wchar_t *path, MapAssets &assets,
                       const std::atomic<bool> *cancelled = nullptr) {
  constexpr UINT instance_stride = 48;
  assets.path = path;
  auto backing = std::make_shared<MappedFile>(path);
  auto &file = *backing;
  if (file.size < sizeof(Header))
    return 1;

  assets.file_size = file.size;
  GetFileTime(file.file, nullptr, nullptr, &assets.modified);
  auto &header = assets.header;
  std::memcpy(&header, file.data, sizeof(header));
  if (std::memcmp(header.magic, "S8MP", 4) || header.version < 1 || header.version > 6 || !header.vertices ||
      !header.indices ||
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

  if (stop_preparation(cancelled))
    return 15;

  if (header.version >= 2) {
    if(header.version==6 && header.materials==83)assets.grade=selected_grade.load();
    if(assets.grade==Grade::Low) {
      assets.width=1600;
      assets.height=900;
      assets.display={1600,900};
    }

    if(assets.grade>=Grade::High) {
      const auto size=output_size.load();
      if(!size.width || !size.height)return 14;

      assets.display=size;
      const auto render=map_render_size(assets.grade,size);
      assets.width=render.width;
      assets.height=render.height;
    }

    assets.environment=std::make_shared<BattleMapEnvironment>();
    assets.environment->ultra=assets.grade>=Grade::High;
    assets.environment->reflectionsEnabled=assets.grade!=Grade::Low;
    assets.environment->renderWidth=assets.width;
    assets.environment->renderHeight=assets.height;
    if (!assets.environment->load(device,std::filesystem::path(path).parent_path())) return 14;

    if (assets.grade==Grade::Medium) {
      assets.sunShadow=std::make_shared<SunShadow>();
      // 예전 풍운에는 그림자 셰이더가 없다. 그때는 그림자 없이 그린다.
      if (!assets.sunShadow->create(device,std::filesystem::path(path).parent_path())) assets.sunShadow.reset();
    }
  }

  auto &textures = assets.textures;
  textures.resize(header.textures);
  std::vector<BattleMapEnvironment::FoliageSource> base_levels;
  base_levels.reserve(header.textures);

  // 재질표가 그림 뒤에 있으므로 파일 안의 위치만 먼저 모은다.
  struct TextureSource {
    UINT width, height, mips, format;
    std::array<D3D11_SUBRESOURCE_DATA, 15> levels;
  };

  std::vector<TextureSource> sources(header.textures);
  for (auto &source : sources) {
    if (stop_preparation(cancelled))
      return 15;

    std::uint32_t size[3];
    const auto *fields = take(sizeof(size));
    if (!fields)
      return 4;

    std::memcpy(size, fields, sizeof(size));
    const auto [texture_width, texture_height, mips] = size;
    if (!texture_width || !texture_height || texture_width > 16384 || texture_height > 16384 || !mips || mips > 15)
      return 4;

    // 판 5는 기존 크기 뒤에 DXGI 포맷(u32)과 원본 첫 밉 FNV-1a(u64)를 붙인다.
    std::uint32_t format = DXGI_FORMAT_R8G8B8A8_UNORM;
    BattleMapEnvironment::FoliageSource base{};
    if (header.version >= 5) {
      const auto *extra = take(sizeof(format) + sizeof(base.original_hash));
      if (!extra)
        return 4;

      std::memcpy(&format, extra, sizeof(format));
      std::memcpy(&base.original_hash, extra + sizeof(format), sizeof(base.original_hash));
      if (format != DXGI_FORMAT_R8G8B8A8_UNORM && format != DXGI_FORMAT_BC7_UNORM)
        return 4;
    }

    const bool bc7 = format == DXGI_FORMAT_BC7_UNORM;
    if (bc7 && ((texture_width | texture_height) & 3))
      return 4;

    source.width = texture_width;
    source.height = texture_height;
    source.mips = mips;
    source.format = format;

    auto &levels = source.levels;
    for (std::uint32_t mip = 0; mip < mips; ++mip) {
      const UINT mip_width = (std::max)(texture_width >> mip, 1u), mip_height = (std::max)(texture_height >> mip, 1u);
      // 2x2, 1x1도 최소 한 블록이다. GPU가 그대로 읽으므로 로딩 때 RGBA 복사본이 생기지 않는다.
      const UINT pitch = bc7 ? ((mip_width + 3) / 4) * 16 : mip_width * 4;
      const UINT rows = bc7 ? (mip_height + 3) / 4 : mip_height;
      levels[mip].pSysMem = take(std::uint64_t{pitch} * rows);
      levels[mip].SysMemPitch = pitch;
      if (!levels[mip].pSysMem)
        return 4;
    }

    if (!bc7)
      base.rgba = {static_cast<const std::byte *>(levels[0].pSysMem), size_t(levels[0].SysMemPitch) * texture_height};
    base_levels.push_back(base);
  }

  const auto *materials = take(std::uint64_t{header.materials} * sizeof(Material));
  const auto *draws = take(std::uint64_t{header.draws} * sizeof(Draw));

  // 판 3 은 그리기마다 구역 범위를 갖는다(tools/map-view/pack_map.py).
  const auto *bounds = header.version >= 3 ? take(std::uint64_t{header.draws} * 24) : nullptr;
  // 판 4 는 가벼운 나무를 더한다(tools/map-view/far_trees.py).
  const auto *far_trees = header.version >= 4 ? take(std::uint64_t{header.draws} * 24) : nullptr;
  const auto vertex_bytes = std::uint64_t{header.vertices} * (header.version >= 6 ? 24 : 32);
  const auto index_bytes = std::uint64_t{header.indices} * sizeof(std::uint32_t);
  const auto instance_bytes = std::uint64_t{header.instances} * instance_stride;
  const auto *vertices = take(vertex_bytes);
  const auto *indices = take(index_bytes);
  const auto *instances = take(instance_bytes);
  if (!materials || !draws || (header.version >= 3 && !bounds) ||
      (header.version >= 4 && !far_trees) || !vertices || !indices || !instances || offset != file.size ||
      vertex_bytes > UINT_MAX || index_bytes > UINT_MAX || instance_bytes > UINT_MAX)
    return 6;

  // 구역 교체를 쓰는 지도에서만 원본 파일 매핑을 유지한다.
  auto copy_table = []<class T>(std::vector<T> &out, const std::byte *data, std::size_t count) {
    if (!data)
      return;
    out.resize(count);
    std::memcpy(out.data(), data, count * sizeof(T));
  };

  copy_table(assets.materials, materials, header.materials);
  // 수풀은 보정한 잎 그림을 쓴다. 다른 재질이나 세부 무늬가 원본을 쓸 때만 함께 올린다.
  std::vector<bool> needed(header.textures);
  const bool cityMap=header.version==6 && header.materials==83 && assets.environment;

  // 두 관문 모두 처마와 난간의 빈 부분이 색상 그림의 알파에 들어 있다.
  if(cityMap)assets.materials[75].alpha=assets.materials[79].alpha=1;
  if(assets.grade>=Grade::High && sources.size()<2)return 7;

  bool has_leaves = false;
  for (const auto &material : assets.materials) {
    if (material.texture >= static_cast<int>(header.textures) || material.detail >= static_cast<int>(header.textures))
      return 7;
    if (material.texture >= 0) {
      if (assets.environment && material.blend == 6)
        has_leaves = true;
      else
        needed[material.texture] = true;
    }

    if (material.detail >= 0 && !(cityMap && material.blend==6))
      needed[material.detail] = true;
  }

  if (cityMap && assets.grade!=Grade::Low && assets.environment->directRoads && sources.size() >= 2 && needed[0] &&
      needed[1] &&
      std::all_of(sources.begin(), sources.begin()+2, [](const auto &s) {
        return s.width==8192 && s.height==8192 && s.mips==14 && s.format==DXGI_FORMAT_BC7_UNORM;
      })) {
    auto ground = std::make_shared<GroundPages>();
    ground->capacity=ground_capacity(device);
    if (ground->initialize(device)) {
      ground->source = backing;
      assets.ground = std::move(ground);
    }
  }

  for (size_t i = 0; i < sources.size(); ++i) {
    if (!needed[i])
      continue;
    if (stop_preparation(cancelled))
      return 15;

    const auto &[width, height, mips, format, levels] = sources[i];
    const auto type = format == DXGI_FORMAT_BC7_UNORM ? DXGI_FORMAT_BC7_TYPELESS : DXGI_FORMAT_R8G8B8A8_TYPELESS;
    UINT skip = assets.ground && i < 2 ? 2u : 0u;
    if(assets.grade==Grade::Low)
      while(skip+1<mips && (width>>skip)> (i<2?1024u:256u) && (height>>skip)>=8)++skip;
    for (UINT j=0; assets.ground && j<skip; ++j)
      assets.ground->levels[i][j] = static_cast<const std::byte *>(levels[j].pSysMem);

    D3D11_TEXTURE2D_DESC desc{width>>skip, height>>skip, mips-skip, 1, type, {1, 0}, D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_SHADER_RESOURCE};
    ComPtr<ID3D11Texture2D> texture;
    D3D11_SHADER_RESOURCE_VIEW_DESC baseView{};
    baseView.Format = static_cast<DXGI_FORMAT>(format);
    baseView.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    baseView.Texture2D.MipLevels = mips-skip;
    if (FAILED(device->CreateTexture2D(&desc, levels.data()+skip, &texture)) ||
        FAILED(device->CreateShaderResourceView(texture.Get(), &baseView, &textures[i])))
      return 5;
  }

  copy_table(assets.draws, draws, header.draws);
  for(const auto &draw:assets.draws)
    if(draw.material>=header.materials || draw.index>header.indices || draw.count>header.indices-draw.index ||
       draw.vertex>=header.vertices || draw.vertex>INT_MAX || draw.instance>header.instances ||
       draw.instances>header.instances-draw.instance)return 11;
  copy_table(assets.bounds, bounds, header.draws);
  copy_table(assets.far_trees, far_trees, header.draws);

  // 원래 구역 안에서만 같은 수종을 모은다. 다른 물체의 배치와 원본 파일은 그대로 둔다.
  using Transform = std::array<float,12>;
  std::vector<Transform> grouped;
  if (cityMap && has_leaves) {
    grouped.resize(header.instances);
    std::memcpy(grouped.data(),instances,instance_bytes);
    // 6판의 기본 도시 65곳과 추가 도시 2곳. 바로 앞의 관문은 같은 목재 재질을 쓴다.
    if(grouped.size()>=157143) {
      assets.cities.assign(grouped.begin()+328,grouped.begin()+393);
      assets.cities.insert(assets.cities.end(),grouped.begin()+157141,grouped.begin()+157143);
      assets.cityDraws.resize(header.draws);
      assets.cityKinds.resize(assets.cities.size(),UINT_MAX);

      for(UINT i=0;i<header.draws;++i) {
        const auto& d=assets.draws[i];
        const UINT id=d.instance;
        if(d.material<16 || d.material>39 || !((id>=328 && id<393 && d.instances<=393-id) ||
           (id>=157141 && id<157143 && d.instances<=157143-id)))continue;

        assets.cityDraws[i]=true;
        const UINT kind=d.material==16?0:d.material==24?1:d.material==35?2:d.material==32?3:UINT_MAX;
        if(kind==UINT_MAX)continue;

        for(UINT j=0;j<d.instances;++j) {
          const UINT site=(id<393?id-328:id-157141+65)+j;
          const auto& p=assets.cities[site];
          assets.cityKinds[site]=CityTrees::regionAt(p[3],p[7])==4?4:kind;
        }
      }

      if(std::find(assets.cityKinds.begin(),assets.cityKinds.end(),UINT_MAX)!=assets.cityKinds.end())
          assets.cities.clear();
    }

    assets.forests.resize(header.draws);
    for(const auto &draw:assets.draws)
      if((assets.materials[draw.material].blend==6)!=(CityTrees::species(draw.material)>=0))return 14;
    MappedFile roads((std::filesystem::path(path).parent_path().parent_path()/L"travel"/L"roads.bin").c_str());
    std::vector<RidgeSector> ridges;
    auto counts=balance_forest(grouped,assets.draws,roads.data,roads.size,
                                assets.grade>=Grade::High && (cancelled || starting_map)?&ridges:nullptr);
    std::array<std::vector<Transform>,18> groups;

    for (UINT i=0;i<header.draws;++i) {
      const auto &draw=assets.draws[i];
      const int kind=CityTrees::species(draw.material);
      if(kind<0)continue;

      UINT next=draw.instance;
      for(UINT j=0;j<counts[i];++j) {
        if(assets.grade==Grade::Low && ((next+j)*2654435761u>>29)!=0)continue;

        ++assets.treeCount;
        auto &p=grouped[next+j];
        if(draw.material>=43 && draw.material<=63) {
          // 서북 묶음은 회전과 크기가 원래 정점에 들어 있어 배치에는 위치만 남아 있다.
          const UINT seed=(next+j)*2654435761u;
          const float angle=(seed>>16)*.0000958738f;
          const float scale=(draw.material==49 || draw.material==50?1.75f:1.32f)+(seed&255)*.0016f;
          p[0]=p[5]=scale*std::cos(angle);
          p[1]=scale*std::sin(angle);
          p[4]=-p[1];
          p[10]=scale;
        }

        groups[CityTrees::tree(p[3],p[7],kind)].push_back(p);
      }

      for(UINT tree=0;tree<groups.size();++tree) {
        auto &group=groups[tree];
        if(group.empty())continue;

        const UINT count=static_cast<UINT>(group.size());
        assets.forests[i].push_back({next,count,tree});
        std::copy(group.begin(),group.end(),grouped.begin()+next);
        next+=count;
        group.clear();
      }
    }

    if(!ridges.empty()) {
      // 동관 옆의 넓은 암벽과 좁은 돌기둥은 재질 73을 공유한다.
      std::array<Draw,3> models{};
      for(const auto &d:assets.draws) {
        if(d.material==73 && d.count==17052)models[0]=d;
        if(d.material==73 && d.count==9882)models[1]=d;
        if(d.material==40)models[2]=d;
      }

      if(!models[0].count || !models[1].count || !models[2].count)return 11;

      for(const auto &sector:ridges)for(UINT kind=0;kind<3;++kind) {
        Draw draw=models[kind];
        draw.instance=static_cast<UINT>(grouped.size());
        std::vector<CityTrees::Batch> batches;
        if(kind==2) {
          for(UINT t=0;t<sector.trees.size();++t) {
            const auto &trees=sector.trees[t];
            if(trees.empty())continue;

            batches.push_back({static_cast<UINT>(grouped.size()),static_cast<UINT>(trees.size()),t});
            grouped.insert(grouped.end(),trees.begin(),trees.end());
          }
        } else {
          const auto &rocks=sector.rocks[kind];
          grouped.insert(grouped.end(),rocks.begin(),rocks.end());
        }

        draw.instances=static_cast<UINT>(grouped.size())-draw.instance;
        if(!draw.instances)continue;

        if(kind==2)assets.treeCount+=draw.instances;
        else assets.rockCount+=draw.instances;
        std::array<float,6> box{FLT_MAX,FLT_MAX,FLT_MAX,-FLT_MAX,-FLT_MAX,-FLT_MAX};

        for(UINT j=draw.instance;j<grouped.size();++j)for(int k=0;k<3;++k) {
          const float coord=grouped[j][4*k+3];
          box[k]=(std::min)(box[k],coord-2.f);
          box[k+3]=(std::max)(box[k+3],coord+3.f);
        }

        assets.bounds.push_back(box);
        assets.draws.push_back(draw);
        assets.forests.push_back(std::move(batches));
      }

      header.draws=static_cast<UINT>(assets.draws.size());
    }
  }

  double height_sum = 0;
  for (std::uint32_t i = 0; i < header.instances; ++i) {
    float rows[12];
    std::memcpy(rows, instances + std::uint64_t{i} * instance_stride, sizeof(rows));

    for (int axis = 0; axis < 2; ++axis) {
      assets.low[axis] = (std::min)(assets.low[axis], rows[axis * 4 + 3]);
      assets.high[axis] = (std::max)(assets.high[axis], rows[axis * 4 + 3]);
    }

    height_sum += rows[11];
  }

  assets.average_height = static_cast<float>(height_sum / header.instances);

  if (stop_preparation(cancelled))
    return 15;

  auto &vertex_buffer = assets.vertex_buffer, &index_buffer = assets.index_buffer,
      &instance_buffer = assets.instance_buffer;
  UINT firstVertex=0, firstIndex=0, endIndex=header.indices;
  std::vector<Transform> fixed;
  std::unordered_map<unsigned,river_shore::Corner> river_edge;

  if ((assets.ground || assets.grade!=Grade::Medium) && !assets.forests.empty() && (cancelled || starting_map)) {
    auto sectors=std::make_shared<MapSectors>();
    if(!sectors->prepare(device,assets.draws,assets.bounds,assets.forests,grouped,vertices,indices,header.vertices,
                         assets.grade==Grade::Low))
      return 8;

    if(assets.grade>=Grade::High) {
      const auto changed=
          river_bank::soften(assets.draws,assets.materials,sectors->blocks,vertices,indices,header.vertices);
      log_background(L"전국도 강둑 높이 보정 "+std::to_wstring(changed)+L"개");
      if(assets.environment->shoreCut) {
        const auto began=GetTickCount64();
        auto shore=river_shore::build(assets.draws,assets.materials,sectors->blocks,vertices,indices,header.vertices);
        if(shore.field.empty() ||
            !assets.environment->loadShore(device,shore.field.data(),river_shore::side,shore.kinds.data(),
              river_shore::lakeSide))return 14;

        log_background(L"전국도 강가 윤곽 "+std::to_wstring(GetTickCount64()-began)+L"ms, 맞춘 정점 "
            +std::to_wstring(shore.adjusted)+L"개");
        river_edge=std::move(shore.moved);
      }
    }

    firstVertex=header.vertices;
    firstIndex=header.indices;
    endIndex=0;

    for(const auto &d:assets.draws) {
      if(MapSectors::terrain(d) || assets.materials[d.material].blend==6)continue;

      firstVertex=(std::min)(firstVertex,d.vertex);
      firstIndex=(std::min)(firstIndex,d.index);
      endIndex=(std::max)(endIndex,d.index+d.count);
    }

    if(endIndex<=firstIndex)return 11;

    for(auto &d:assets.draws) {
      if(assets.materials[d.material].blend==6)continue;

      if(MapSectors::terrain(d)) {
        d.index=d.vertex=0;
      } else {
        d.vertex-=firstVertex;
        d.index-=firstIndex;
      }

      auto begin=grouped.begin()+d.instance;
      d.instance=static_cast<UINT>(fixed.size());
      fixed.insert(fixed.end(),begin,begin+d.instances);
    }

    // 원래 수풀의 거리별 인덱스는 도시 나무로 대체되어 사용하지 않는다.
    assets.far_trees.clear();
    assets.sectors=std::move(sectors);
    // 원본 전체를 읽은 준비용 매핑은 해제하고 지면 재질만 필요할 때 다시 읽는다.
    if(assets.ground) {
      auto fresh=std::make_shared<MappedFile>(path);
      if(!fresh->data)return 1;

      for(auto &layer:assets.ground->levels)
        for(auto &level:layer)level=fresh->data+(level-file.data);
      assets.ground->source=std::move(fresh);
    }
  }

  // 파일은 읽기 전용으로 열려 있어 옮긴 강 면 정점은 올리기 직전의 사본에 적는다.
  const std::byte *vertex_source=vertices+firstVertex*24ull;
  std::vector<std::byte> widened;
  if(!river_edge.empty()) {
    widened.assign(vertex_source,vertices+vertex_bytes);
    for(const auto &[index,p]:river_edge)std::memcpy(widened.data()+(index-firstVertex)*24ull,&p,sizeof p);
    vertex_source=widened.data();
  }

  const D3D11_BUFFER_DESC vertex_desc{static_cast<UINT>(vertex_bytes-firstVertex*24ull), D3D11_USAGE_IMMUTABLE,
      D3D11_BIND_VERTEX_BUFFER};
  std::vector<UINT> combined;
  const void *indexSource=indices+firstIndex*4ull;
  UINT indexCount=endIndex-firstIndex;

  if(assets.sectors) {
    combined.resize(indexCount);
    std::memcpy(combined.data(),indexSource,indexCount*4ull);

    for(UINT slot=0;slot<assets.draws.size();++slot) {
      const auto &d=assets.draws[slot];
      if(d.material!=41 && d.material!=42 && d.material!=73 && (d.material<75 || d.material>82))continue;
      if(MapSectors::terrain(d) || assets.materials[d.material].blend==6 || !d.count)continue;

      const auto match=std::find_if(assets.lod.begin(),assets.lod.end(),[&](const auto &binding) {
        const auto &other=assets.draws[binding.slot];
        return other.index==d.index && other.vertex==d.vertex && other.count==d.count;
      });
      MapLod::Levels levels;
      if(match!=assets.lod.end())levels=match->levels;
      else {
        const auto begin=combined.begin()+d.index;
        if(*std::max_element(begin,begin+d.count)>=header.vertices-firstVertex-d.vertex)return 11;
        levels=MapLod::build(vertex_source+24ull*d.vertex,d.index,d.count,combined);
      }
      assets.lod.push_back({slot,levels});
    }

    indexSource=combined.data();
    indexCount=static_cast<UINT>(combined.size());
  }

  const D3D11_BUFFER_DESC index_desc{indexCount*4, D3D11_USAGE_IMMUTABLE, D3D11_BIND_INDEX_BUFFER};
  const D3D11_BUFFER_DESC instance_desc{static_cast<UINT>(fixed.empty()?instance_bytes:fixed.size()*48),
      D3D11_USAGE_IMMUTABLE,
                                        D3D11_BIND_VERTEX_BUFFER};

  const D3D11_SUBRESOURCE_DATA vertex_data{vertex_source}, index_data{indexSource},
      instance_data{fixed.empty()?(grouped.empty()?static_cast<const void *>(instances):grouped.data()):fixed.data()};
  if (FAILED(device->CreateBuffer(&vertex_desc, &vertex_data, &vertex_buffer)) ||
      FAILED(device->CreateBuffer(&index_desc, &index_data, &index_buffer)) ||
      FAILED(device->CreateBuffer(&instance_desc, &instance_data, &instance_buffer)))
    return 8;

  if (has_leaves && !cityMap) {
    assets.leaf_materials.resize(header.materials);
    if (!BattleMapEnvironment::loadFoliage(device, std::filesystem::path(path).parent_path(),
          {materials, size_t(header.materials) * sizeof(Material)}, base_levels, assets.leaf_materials))
      return 14;
  }

  return 0;
}
} // namespace map_view_detail

// 화면별 명령 목록과 카메라는 다시 만들고 지도 한 벌만 다음 외출까지 보관한다.
struct PreparedMap {
  std::mutex lock;
  std::condition_variable done;
  std::shared_ptr<map_view_detail::MapAssets> ready;
  std::wstring wanted, building;
  bool working{};
  std::uint64_t generation{};
  std::atomic<bool> pending{}, cancelled{};
  std::atomic<ULONGLONG> next_check{};
};

// 정상 경로에서는 게임 정리 전에 비운다. 타이틀에서 바로 종료해도 DLL 분리 중에는 D3D를 부르지 않는다(#42).
PreparedMap &prepared_map = *new PreparedMap;

namespace map_view_detail {
struct Memory {
  MEMORYSTATUSEX ram{sizeof(MEMORYSTATUSEX)};
  DXGI_QUERY_VIDEO_MEMORY_INFO gpu{};

  bool can_prepare(bool compact) const {
    // 568 MiB 배포 지도는 GPU 약 840 MiB, 커밋 약 1 GiB. 큰 지도는 이전 기준 유지.
    return !under_pressure() && ram.ullAvailPhys >= ((compact ? 2560ull : 4096ull) << 20) &&
           ram.ullAvailPageFile >= (3ull << 30) && gpu.Budget > gpu.CurrentUsage &&
           gpu.Budget - gpu.CurrentUsage >= ((compact ? 1792ull : 2560ull) << 20);
  }

  bool under_pressure() const {
    return low_map_memory(ram) || (gpu.Budget && gpu.CurrentUsage >= gpu.Budget);
  }

  void log(const wchar_t *action) const {
    PROCESS_MEMORY_COUNTERS_EX own{sizeof(own)};
    K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&own), sizeof(own));
    wchar_t line[256]{};
    swprintf_s(line,
        L"외출 지도 %ls (MiB) RAM 여유 %llu, 커밋 여유 %llu, 게임 커밋 %zu, 작업 집합 %zu, GPU 로컬 사용/예산 %llu/%llu",
               action, ram.ullAvailPhys >> 20, ram.ullAvailPageFile >> 20, own.PrivateUsage >> 20,
               own.WorkingSetSize >> 20,
               gpu.CurrentUsage >> 20, gpu.Budget >> 20);
    log_background(line);
  }
};

Memory memory(ID3D11Device *device) {
  Memory value;
  read_map_memory(value.ram);
  ComPtr<IDXGIDevice> dx;
  ComPtr<IDXGIAdapter> adapter;
  ComPtr<IDXGIAdapter3> budget;
  if (SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&dx))) && SUCCEEDED(dx->GetAdapter(&adapter)) &&
      SUCCEEDED(adapter.As(&budget)))
    budget->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &value.gpu);

  return value;
}

UINT ground_capacity(ID3D11Device *device) {
  const auto gpu=memory(device).gpu;
  if(!gpu.Budget)return 56;

  const auto available=gpu.Budget-std::min(gpu.Budget,gpu.CurrentUsage);
  return available<(512ull<<20)?12:available<(1024ull<<20)?24:56;
}
} // namespace map_view_detail

// D3D Release는 드라이버에서 대기할 수 있으므로 준비 잠금 밖에서 처리한다.
void discard_prepared_map() {
  std::shared_ptr<map_view_detail::MapAssets> old;
  {
    std::scoped_lock lock(prepared_map.lock);
    prepared_map.cancelled = true;
    ++prepared_map.generation;
    prepared_map.pending = false;
    prepared_map.next_check = 0;
    prepared_map.wanted.clear();
    old = std::move(prepared_map.ready);
  }
}

// 통합 치트가 Present를 교체한 뒤에도 대기분은 회수할 수 있도록 매니저의 주기 검사에서 호출한다.
void check_prepared_map_memory() {
  const auto next = prepared_map.next_check.load(std::memory_order_relaxed);
  if (!next || GetTickCount64() < next)
    return;

  std::shared_ptr<map_view_detail::MapAssets> idle;
  {
    std::scoped_lock lock(prepared_map.lock);
    idle = prepared_map.ready;
  }

  if (!idle)
    return;

  ComPtr<ID3D11Device> device;
  idle->vertex_buffer->GetDevice(&device);
  const auto mem = map_view_detail::memory(device.Get());
  const bool trim = mem.under_pressure();

  {
    std::scoped_lock lock(prepared_map.lock);
    if (idle != prepared_map.ready)
      return; // 검사 중 외출을 시작했거나 자원이 바뀌었다.

    if (trim)
      prepared_map.ready.reset(); // 마지막 참조인 idle은 잠금 밖에서 해제
    prepared_map.next_check = trim ? 0 : GetTickCount64() + 2000;
  }

  if (trim || next == 1)
    mem.log(trim ? L"메모리 부족으로 대기 자원 정리" : L"사전 준비 완료");
}

void request_map_prepare(std::wstring path, map_view_detail::Grade grade) {
  if (map_view_detail::selected_grade.exchange(grade) != grade)
    discard_prepared_map();
  std::scoped_lock lock(prepared_map.lock);
  if (map_view_output.load() ||
      (prepared_map.ready && prepared_map.ready->path == path && prepared_map.ready->grade==grade) ||
      (prepared_map.working && !prepared_map.cancelled && prepared_map.building == path))
    return;

  prepared_map.wanted = std::move(path);
  prepared_map.pending.store(true, std::memory_order_release);
}

void finish_map_prepare(std::shared_ptr<map_view_detail::MapAssets> assets) {
  std::unique_lock lock(prepared_map.lock);
  if (assets && !prepared_map.cancelled) {
    prepared_map.ready = std::move(assets);
    prepared_map.next_check = 1;
  } else {
    lock.unlock();
    assets.reset();
    lock.lock();
  }

  prepared_map.building.clear();
  prepared_map.working = false;
  lock.unlock();
  prepared_map.done.notify_all();
}

void prepare_map_in_background(ComPtr<ID3D11Device> device, std::wstring path) {
  const auto started = GetTickCount64();
  std::shared_ptr<map_view_detail::MapAssets> assets;
  int step = 16;

  try {
    assets = std::make_shared<map_view_detail::MapAssets>();
    step = map_view_detail::prepare_map_assets(device.Get(), path.c_str(), *assets, &prepared_map.cancelled);
  } catch (const std::exception &) {
    // 메모리 부족 등으로 준비하지 못해도 대기 중인 외출 요청을 깨워야 한다.
  }

  if (step)
    assets.reset();
  const bool cancelled = prepared_map.cancelled;
  finish_map_prepare(std::move(assets));
  if (!cancelled) {
    wchar_t line[120]{};
    if (step)
      swprintf_s(line, L"외출 지도 미리 만들기 실패: 단계 %d", step);
    else
      swprintf_s(line, L"외출 지도 미리 만듦: %llums", GetTickCount64() - started);
    log_background(line);
  }
}

// Present 훅에서 부른다: 부탁이 있으면 게임 장치로 일꾼 스레드를 띄운다.
void kick_map_prepare(IDXGISwapChain *chain) {
  // 창의 테두리나 바탕 화면 크기 대신 실제 출력 버퍼의 두 축을 한 쌍으로 전달한다.
  if (map_view_detail::selected_grade.load()>=map_view_detail::Grade::High) {
    DXGI_SWAP_CHAIN_DESC desc{};
    if (SUCCEEDED(chain->GetDesc(&desc)) && desc.BufferDesc.Width && desc.BufferDesc.Height)
      map_view_detail::output_size.store({desc.BufferDesc.Width,desc.BufferDesc.Height});
  }

  if (!prepared_map.pending.load(std::memory_order_acquire))
    return;

  ComPtr<ID3D11Device> device;
  if (FAILED(chain->GetDevice(IID_PPV_ARGS(&device))))
    return;

  const auto mem = map_view_detail::memory(device.Get());
  std::wstring path;
  std::shared_ptr<map_view_detail::MapAssets> previous;

  {
    std::scoped_lock lock(prepared_map.lock);
    if (prepared_map.working || !prepared_map.pending.exchange(false))
      return;

    // 한 스레드 전용 장치면 다른 스레드에서 만들 수 없다: 외출할 때 주 스레드에서 만든다.
    if (device->GetCreationFlags() & D3D11_CREATE_DEVICE_SINGLETHREADED) {
      log_background(L"외출 지도 미리 만들기 건너뜀: 한 스레드 전용 장치");
      return;
    }

    WIN32_FILE_ATTRIBUTE_DATA info{};
    const bool compact = GetFileAttributesExW(prepared_map.wanted.c_str(), GetFileExInfoStandard, &info) &&
                         !info.nFileSizeHigh && info.nFileSizeLow <= (600u << 20);
    if (!mem.can_prepare(compact)) {
      mem.log(L"여유 부족으로 외출할 때 생성");
      return;
    }

    previous = std::move(prepared_map.ready);
    path = std::move(prepared_map.wanted);
    prepared_map.building = path;
    prepared_map.cancelled = false;
    prepared_map.working = true;
  }

  previous.reset();
  mem.log(L"사전 준비 시작");

  try {
    std::thread(prepare_map_in_background, std::move(device), std::move(path)).detach();
  } catch (const std::exception &) {
    finish_map_prepare(nullptr);
    log_background(L"외출 지도 준비 스레드를 시작하지 못함");
  }
}

// 만드는 중이면 끝날 때까지 기다린다(처음부터 다시 만드는 것보다 짧다).
std::shared_ptr<map_view_detail::MapAssets> take_prepared_map(ID3D11Device *device, const wchar_t *path,
                                                            std::uint64_t &generation) {
  std::unique_lock lock(prepared_map.lock);
  prepared_map.done.wait(lock, [] { return !prepared_map.working; });
  // 첫 Present보다 외출이 먼저면 이 요청은 여기서 동기적으로 처리한다.
  if (prepared_map.wanted == path) {
    prepared_map.pending = false;
    prepared_map.wanted.clear();
  }

  auto ready = std::move(prepared_map.ready);
  generation = prepared_map.generation;
  prepared_map.next_check = 0;
  lock.unlock();
  if (!ready || ready->path != path || ready->grade!=map_view_detail::selected_grade.load())
    return nullptr;

  if (ready->grade>=map_view_detail::Grade::High) {
    const auto size=map_view_detail::output_size.load();
    if (ready->display.width!=size.width || ready->display.height!=size.height)return nullptr;
  }

  WIN32_FILE_ATTRIBUTE_DATA info{};
  if (!GetFileAttributesExW(path, GetFileExInfoStandard, &info) ||
      CompareFileTime(&info.ftLastWriteTime, &ready->modified) != 0 ||
      ((std::uint64_t{info.nFileSizeHigh} << 32) | info.nFileSizeLow) != ready->file_size)
    return nullptr;

  ComPtr<ID3D11Device> owner;
  ready->vertex_buffer->GetDevice(&owner);
  return owner.Get() == device ? ready : nullptr;
}

// 0 이면 성공, 아니면 실패한 단계 번호.
int start_map_view(void *marker_texture, const wchar_t *path, std::span<const std::byte> vertex_code,
                   std::span<const std::byte> pixel_code) {
  using namespace map_view_detail;
  constexpr UINT instance_stride = 48;
  auto output = std::make_shared<MapViewOutput>();
  output->marker = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x08);
  output->marker_srgb = native_field<ID3D11ShaderResourceView *>(marker_texture, 0x10);
  if (!output->marker)
    return 3;

  ComPtr<ID3D11Device> device;
  output->marker->GetDevice(&device);
  device->GetImmediateContext(&output->context);
  const auto started = GetTickCount64();
  std::uint64_t generation{};
  auto assets = take_prepared_map(device.Get(), path, generation);
  if(assets && assets->sectors && !starting_map)assets.reset();

  const auto *source = assets ? (assets->reused ? L"캐시 재사용" : L"사전 준비분 사용") : L"즉시 생성";
  if (!assets) {
    assets = std::make_shared<MapAssets>();
    if (const int step = prepare_map_assets(device.Get(), path, *assets))
      return step;
  }

  const auto &header = assets->header;
  const UINT width=assets->width,height=assets->height;
  log_background(L"전국도 품질 "+std::to_wstring(width)+L"×"+std::to_wstring(height)+L" 나무 "+
                 std::to_wstring(assets->treeCount)+L" 추가 암석 "+std::to_wstring(assets->rockCount));
  output->environment = assets->environment;
  output->ground = assets->ground;
  output->sectors = assets->sectors;

  if(output->sectors) {
    D3D11_BUFFER_DESC desc{};
    UINT total=output->sectors->capacity;

    for(auto buffer:{assets->vertex_buffer.Get(),assets->index_buffer.Get(),assets->instance_buffer.Get()}) {
      buffer->GetDesc(&desc);
      total+=desc.ByteWidth;
    }

    log_background(L"전국도 지형·수풀 구역 공간 "+std::to_wstring(output->sectors->capacity)+
                   L"바이트, 고정 자료 포함 "+std::to_wstring(total)+L"바이트");
  }

  if (output->ground) {
    log_background(L"전국도 지면 구역 적재 · 256구역 중 최대 "+std::to_wstring(assets->ground->capacity)+L"구역");
  }

  {
    wchar_t folder[MAX_PATH]{};
    const DWORD length=GetEnvironmentVariableW(L"S8_GROUND_CAPTURE",folder,MAX_PATH);
    if(length && length<MAX_PATH) {
      output->zoomCapture=folder;
      SetEnvironmentVariableW(L"S8_GROUND_CAPTURE",nullptr);
    }
  }

  const auto &textures = assets->textures;
  const auto &leaf_materials = assets->leaf_materials;
  const auto &vertex_buffer = assets->vertex_buffer, &index_buffer = assets->index_buffer,
             &instance_buffer = assets->instance_buffer;
  const D3D11_BUFFER_DESC camera_desc{52*sizeof(float), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER,
      D3D11_CPU_ACCESS_WRITE};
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
    const auto &material = assets->materials[i];
    MaterialConstants constants{};
    std::memcpy(constants.color, material.color, sizeof(float) * 12);
    constants.mix[3] = static_cast<float>(material.blend);
    constants.flags[0] = material.texture >= 0 ? 1.0f : 0.0f;
    if (assets->ground && material.blend==5 && (material.texture==0 || material.texture==1))
      constants.flags[0]=2.f+material.texture;
    constants.flags[1] = material.detail >= 0 ? 1.0f : 0.0f;
    constants.flags[2] = material.alpha != 0 ? 1.0f : 0.0f;

    // 추가 산등성이도 쓰는 원본 암벽 재질에만 입체 투영을 적용한다.
    constants.flags[3] = assets->grade>=Grade::High ? (i==73 ? 4.f : 2.f) : output->environment ? 1.f : 0.f;
    states[i].coast = output->environment && material.blend == 8;
    states[i].water = output->environment && (material.blend == 7 || material.blend == 8);
    if (material.texture >= 0)
      states[i].views[0] = textures[material.texture].Get();
    if (material.detail >= 0)
      states[i].views[1] = textures[material.detail].Get();

    if (output->environment && assets->forests.empty() && material.blend == 6 && material.texture >= 0) {
      states[i].leafBase = leaf_materials[i];
      if (!states[i].leafBase) return 14;
    }

    const D3D11_BUFFER_DESC desc{static_cast<UINT>(sizeof(constants)), D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_CONSTANT_BUFFER};
    const D3D11_SUBRESOURCE_DATA data{&constants};
    if (FAILED(device->CreateBuffer(&desc, &data, &states[i].constants)))
      return 7;
  }


  ComPtr<ID3D11VertexShader> vertex_shader;
  ComPtr<ID3D11PixelShader> pixel_shader;
  if(header.version==6 && header.materials==83 && output->environment) {
    const bool detailedTerrain=output->environment->terrainMaterials!=nullptr;
    const auto choose=[detailedTerrain](std::span<const BYTE> detailed,std::span<const BYTE> standard) {
      return detailedTerrain?detailed:standard;
    };

    const auto code=output->ground?choose(terrainPages,seasonPages):
      output->environment->directRoads?choose(terrainAtlas,seasonAtlas):choose(terrainPlain,seasonPlain);
    if(FAILED(device->CreatePixelShader(code.data(),code.size(),nullptr,&pixel_shader)))return 9;

    if(detailedTerrain)log_background(L"전국도 사계절 지형 적용 · 바탕색 12장·법선 12장·10단계");
    log_background(L"전국도 서북 사막·남방 열대 계절 보정 적용");
  }

  ComPtr<ID3D11InputLayout> layout;
  const bool packed = header.version >= 6;

  D3D11_INPUT_ELEMENT_DESC elements[]{
      {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"NORMAL", 0, packed ? DXGI_FORMAT_R8G8B8A8_SNORM : DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
        D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, packed ? 16u : 24u, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
      {"WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
      {"WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1}};

  if (FAILED(device->CreateVertexShader(vertex_code.data(), vertex_code.size(), nullptr, &vertex_shader)) ||
      (!pixel_shader && (output->environment && output->environment->directRoads
         ? !pungun_atlas::pixelShader(device.Get(),"map-view.cso",pixel_shader)
         : FAILED(device->CreatePixelShader(pixel_code.data(), pixel_code.size(), nullptr, &pixel_shader)))) ||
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
  dsv.Format=DXGI_FORMAT_D32_FLOAT;
  dsv.ViewDimension=D3D11_DSV_DIMENSION_TEXTURE2D;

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
  auto depth_srv=image_desc;
  depth_srv.Format=DXGI_FORMAT_R32_FLOAT;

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
  const UINT strides[]{packed ? 24u : 32u, instance_stride}, offsets[]{0, 0};

  if (output->environment) {
    recording->RSSetState(raster.Get());
    output->environment->renderCloud(recording.Get(),sampler.Get());
    recording->PSSetShaderResources(4,1,output->environment->cloudMap.read.GetAddressOf());
    ID3D11ShaderResourceView* roads[]{output->environment->roadDistance.Get(),output->environment->roadGround.Get(),
        output->environment->roadGrid.Get()};
    recording->PSSetShaderResources(7,3,roads);
    if (output->environment->directRoads)
      recording->PSSetShaderResources(10,1,output->environment->directRoads.GetAddressOf());

    if (output->ground) {
      ID3D11ShaderResourceView *pages[]{output->ground->views[0].Get(),output->ground->views[1].Get()};
      recording->PSSetShaderResources(11,2,pages);
    }
  }

  // 대기 합성 전까지 비어 있는 부동소수점 버퍼에 지형과 건물을 먼저 그린다.
  auto* scene_view = output->environment ? output->environment->atmosphereScene.write[0].Get() : color_view.Get();
  recording->ClearRenderTargetView(scene_view, sea);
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
  recording->OMSetRenderTargets(1, &scene_view, depth_view.Get());

  // 간접 인자의 자리까지 함께 기억한다.
  struct Queued { UINT material, arguments; };
  std::vector<Queued> water,leaves,cityLeaves;
  std::array<CityTrees,4> trees;
  bool useCityTrees=false;

  if (starting_map && output->environment) {
    auto *world=native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8),0);
    const unsigned month=native_field<std::uint8_t>(world,0x72D2);
    output->season=((month+11)%12)/3; // 1~3월 봄, 10~12월 겨울
  }

  if (!assets->forests.empty()) {
    if(!starting_map)output->season=1;
    const unsigned season=output->season;
    const bool low=assets->grade==Grade::Low;
    useCityTrees=trees[0].geometry(device.Get()) && trees[season].loadColors(device.Get(),season,low);

    constexpr const wchar_t *labels[]{L"봄",L"여름",L"가을",L"겨울"};
    if(useCityTrees) {
      log_background(std::wstring(low?L"전국도 5개 지역 나무 경량 재질 적용 · "
          :L"전국도 5개 지역 나무 적용 · ")+labels[season]);
      wchar_t folder[MAX_PATH]{};
      const DWORD length=GetEnvironmentVariableW(L"S8_TREE_CAPTURE",folder,MAX_PATH);
      if(length && length<MAX_PATH) {
        for(UINT s=0;s<4;++s)
          if(s!=season && !trees[s].loadColors(device.Get(),s,low))return 14;
        output->treeCapture=folder;
        output->lightCapture=GetEnvironmentVariableW(L"S8_LIGHT_CAPTURE",nullptr,0)!=0;
        SetEnvironmentVariableW(L"S8_TREE_CAPTURE",nullptr);
      }
    } else {
      log_background(L"전국도 도시 나무 원본 적재 실패");
      return 14;
    }
  }

  output->captureFirst=header.draws;
  output->arguments.resize(header.draws);
  output->lod.grade=static_cast<UINT>(assets->grade);
  output->lod.width=width;
  output->lod.draws=assets->lod;
  output->bounds = assets->bounds;

  if(useCityTrees && output->sectors && output->treeCapture.empty() && assets->treeCount) {
    output->forest=std::make_shared<VisibleForest>();
    if(!output->forest->prepare(device.Get(),assets->forests,output->bounds,
                                assets->grade==Grade::Low,width,height,*output->sectors))return 11;
  }

  output->far_trees = assets->far_trees;
  if (!output->far_trees.empty()) {
    for (const auto &tree : output->far_trees)
      for (int level = 0; level < 6; level += 3)
        if (tree[level + 1] > header.indices || tree[level] > header.indices - tree[level + 1] ||
          tree[level + 2] >= header.vertices)
          return 11;
  }

  for (std::uint32_t i = 0; i < header.draws; ++i) {
    const auto &draw = assets->draws[i];
    output->arguments[i] = {draw.count, draw.instances, draw.index, draw.vertex, draw.instance};
    if (!useCityTrees || output->forest || assets->forests[i].empty())continue;

    // 한 구역에 서로 다른 지역의 나무가 공존할 수 있다. 줄기와 잎은 같은 배치를 쓴다.
    for(UINT s=0;s<4;++s) {
      if(s!=output->season && output->treeCapture.empty())continue;
      for(auto batch:assets->forests[i]) {
        const UINT end=batch.tree+(batch.tree<6?1:2);
        for(UINT k=batch.tree;k<end;++k) {
          const auto [first,count]=trees[0].parts[k];
          const UINT slot=static_cast<UINT>(output->arguments.size());
          cityLeaves.push_back({s*18+k,slot*20});
          if(output->sectors)output->forestParents.push_back(i);
          output->lod.draws.push_back({static_cast<UINT>(output->arguments.size()),trees[0].lod[k]});
          output->arguments.push_back({count,batch.count,first,0,
              output->sectors?batch.instance-draw.instance:batch.instance});

          auto box=assets->bounds[i];
          if(draw.material>=43 && draw.material<=63) {
            box[0]-=1.5f;
            box[1]-=1.5f;
            box[3]+=1.5f;
            box[4]+=1.5f;
            box[5]+=2.5f;
          }

          output->bounds.push_back(box);
          if(!output->treeCapture.empty())output->captureSeasons.push_back(s);
        }
      }
    }
  }

  if(output->forest) {
    output->forest->first=static_cast<UINT>(output->arguments.size());
    for(UINT k=0;k<18u;++k) {
      const auto [first,count]=trees[0].parts[k];
      cityLeaves.push_back({output->season*18+k,static_cast<UINT>(output->arguments.size()*20)});
      output->lod.draws.push_back({static_cast<UINT>(output->arguments.size()),trees[0].lod[k]});
      output->arguments.push_back({count,0,first,0,0});
      output->bounds.push_back({});
    }
  }

  if(starting_map)output->sunShadow=assets->sunShadow;
  // 그림자는 화면의 나무와 같은 배치를 쓰되 언제나 70삼각형 안팎의 나무 여섯 종으로 그린다.
  struct Caster { UINT leaf,arguments; };
  std::vector<Caster> forestCasters,gardenCasters,castleCasters;
  MapCastles castles;
  ComPtr<ID3D11Buffer> gardenBuffer;
  std::vector<Queued> gardenLeaves;
  struct Building { UINT texture,arguments; bool cutout; };
  std::vector<Building> buildings;

  if(starting_map && !assets->cities.empty()) {
    if(castles.load(device.Get(),assets->cities,assets->grade==Grade::Low,output->sunShadow!=nullptr)) {
      std::vector<MapCastles::Site> gardens;
      for(UINT j=0;j<assets->cities.size();++j) {
        const auto& p=assets->cities[j];
        const auto& local=castles.gardens[assets->cityKinds[j]];
        const UINT firstTree=static_cast<UINT>(gardens.size());

        for(auto tree:local) {
          tree[3]+=p[3];
          tree[7]+=p[7];
          tree[11]+=p[11];
          gardens.push_back(tree);
        }

        const UINT tree=CityTrees::tree(p[3],p[7],j%3);
        for(UINT s=0;s<4;++s) {
          if(s!=output->season && output->treeCapture.empty())continue;
          for(UINT k=tree;k<tree+(tree<6?1u:2u);++k) {
            const auto [first,count]=trees[0].parts[k];
            gardenLeaves.push_back({s*18+k,static_cast<UINT>(output->arguments.size()*20)});
            output->lod.draws.push_back({static_cast<UINT>(output->arguments.size()),trees[0].lod[k]});
            output->arguments.push_back({count,static_cast<UINT>(local.size()),first,0,firstTree});
            output->bounds.push_back({p[3]-2,p[7]-2,p[11]-.2f,p[3]+2,p[7]+2,p[11]+.7f});
            if(!output->treeCapture.empty())output->captureSeasons.push_back(s);
          }
        }
      }

      const D3D11_BUFFER_DESC gardenDesc{static_cast<UINT>(gardens.size()*sizeof(gardens[0])),D3D11_USAGE_IMMUTABLE,
          D3D11_BIND_VERTEX_BUFFER};
      const D3D11_SUBRESOURCE_DATA gardenData{gardens.data()};
      if(FAILED(device->CreateBuffer(&gardenDesc,&gardenData,&gardenBuffer)))return 7;

      for(const auto& part:castles.parts) {
        for(UINT j=0;j<assets->cities.size();++j) {
          if(assets->cityKinds[j]!=part.region)continue;

          const auto& p=assets->cities[j];
          buildings.push_back({part.texture,static_cast<UINT>(output->arguments.size()*20),part.cutout});
          output->lod.draws.push_back({static_cast<UINT>(output->arguments.size()),
              castles.lod[&part-castles.parts.data()]});
          output->arguments.push_back({part.count,1,part.first,part.vertex,j});
          output->bounds.push_back({p[3]-2.5f,p[7]-2.5f,p[11]-1,p[3]+2.5f,p[7]+2.5f,p[11]+1.5f});
        }
      }

      log_background(L"전국도 전장 성 5종 적용 · 67개 도시");
    } else log_background(L"전국도 전장 성 적재 실패 · 기존 성 유지");
  }

  if(output->sunShadow) {
    auto cast=[&](UINT source,UINT leaf,UINT first,UINT count,std::vector<Caster> &list) {
      const UINT slot=static_cast<UINT>(output->arguments.size());
      const auto original=output->arguments[source];
      list.push_back({leaf,slot*20});
      output->arguments.push_back({count,original[1],first,0,original[4]});

      auto box=output->bounds[source];
      // 숲은 구역을 올린 자리를 따라가야 한다. 성은 화면 밖에서도 그림자가 닿는 만큼 더 그린다.
      if(&list==&forestCasters)output->casts.push_back({slot,source});
      else {
        box[0]-=1.5f;
        box[1]-=.5f;
      }

      output->bounds.push_back(box);
    };

    auto trunks=[&](const std::vector<Queued> &from,std::vector<Caster> &to) {
      for(const auto &draw:from) {
        const UINT season=draw.material/18,k=draw.material%18;
        if(season!=output->season || (k>=6 && k%2))continue; // 줄기와 잎은 한 번만

        const UINT light=k<6?k:k/2%3;
        cast(draw.arguments/20,light,trees[0].parts[light].index,trees[0].parts[light].count,to);
      }
    };

    trunks(cityLeaves,forestCasters);
    trunks(gardenLeaves,gardenCasters);

    for(size_t k=0;k<buildings.size();++k) {
      const UINT source=buildings[k].arguments/20,city=output->arguments[source][4];
      if(std::any_of(buildings.begin(),buildings.begin()+k,[&](const auto &b){
        return output->arguments[b.arguments/20][4]==city;
      }))continue;

      const auto [first,count]=castles.shadows[assets->cityKinds[city]];
      cast(source,0,first,count,castleCasters);
    }
  }

  const UINT argument_bytes=static_cast<UINT>(output->arguments.size()*20);
  const D3D11_BUFFER_DESC argument_desc{argument_bytes, D3D11_USAGE_DEFAULT, 0, 0,
      D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS};
  const D3D11_SUBRESOURCE_DATA argument_data{output->arguments.data()};
  if (FAILED(device->CreateBuffer(&argument_desc, &argument_data, &output->draw_arguments)))
    return 8;

  if(output->sunShadow) {
    const auto &sun=*output->sunShadow;
    constexpr D3D11_VIEWPORT area{0,0,float(SunShadow::side),float(SunShadow::side),0,1};
    recording->ClearDepthStencilView(sun.write.Get(),D3D11_CLEAR_DEPTH,1,0);
    recording->OMSetRenderTargets(0,nullptr,sun.write.Get());
    recording->RSSetViewports(1,&area);
    recording->RSSetState(sun.raster.Get());
    recording->VSSetShader(sun.vertex.Get(),nullptr,0);
    recording->VSSetConstantBuffers(4,1,sun.constants.GetAddressOf());
    recording->PSSetShader(sun.leaf.Get(),nullptr,0);
    recording->IASetVertexBuffers(0,1,trees[0].vertices.GetAddressOf(),strides,offsets);
    recording->IASetIndexBuffer(trees[0].indices.Get(),DXGI_FORMAT_R16_UINT,0);

    auto draw=[&](const std::vector<Caster> &list) {
      for(const auto &item:list) {
        recording->PSSetShaderResources(0,1,trees[output->season].colors[item.leaf].GetAddressOf());
        recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),item.arguments);
      }
    };

    if(output->sectors)
        recording->IASetVertexBuffers(1,1,
          output->forest?output->forest->buffer.GetAddressOf():output->sectors->pool.GetAddressOf(),strides+1,offsets);
    draw(forestCasters);
    if(gardenBuffer) {
      recording->IASetVertexBuffers(1,1,gardenBuffer.GetAddressOf(),strides+1,offsets);
      draw(gardenCasters);
    }

    if(!castleCasters.empty()) {
      ID3D11Buffer *const meshes[]{castles.shadowVertices.Get(),castles.sites.Get()};
      recording->PSSetShader(nullptr,nullptr,0);
      recording->IASetVertexBuffers(0,2,meshes,strides,offsets);
      recording->IASetIndexBuffer(castles.shadowIndices.Get(),DXGI_FORMAT_R32_UINT,0);
      for(const auto &item:castleCasters)
        recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),item.arguments);
    }

    recording->IASetVertexBuffers(0,2,buffers,strides,offsets);
    recording->IASetIndexBuffer(index_buffer.Get(),DXGI_FORMAT_R32_UINT,0);
    recording->VSSetShader(vertex_shader.Get(),nullptr,0);
    recording->PSSetShader(pixel_shader.Get(),nullptr,0);
    recording->RSSetViewports(1,&viewport);
    recording->RSSetState(raster.Get());
    recording->OMSetRenderTargets(1,&scene_view,depth_view.Get());
  }

  if(output->environment && output->environment->terrainMaterials)
    recording->PSSetShaderResources(13,1,output->environment->terrainMaterials.GetAddressOf());
  std::uint32_t bound_material = UINT_MAX;
  bool streamed=false;

  auto bindGeometry=[&](bool sector) {
    if(sector==streamed)return;

    streamed=sector;
    recording->IASetVertexBuffers(0,1,sector?output->sectors->pool.GetAddressOf():buffers,strides,offsets);
    recording->IASetIndexBuffer(sector?output->sectors->pool.Get():index_buffer.Get(),
                                sector?DXGI_FORMAT_R16_UINT:DXGI_FORMAT_R32_UINT,0);
  };

  for (std::uint32_t i = 0; i < header.draws; ++i) {
    const auto &draw = assets->draws[i];
    const auto &state = states[draw.material];
    if(useCityTrees && assets->materials[draw.material].blend==6)continue;
    if(!buildings.empty() && i<assets->cityDraws.size() && assets->cityDraws[i])continue;
    if(assets->grade==Grade::Low && draw.material==41)continue;

    if (state.leafBase) {
      leaves.push_back({draw.material,i*20});
      continue;
    }

    if (state.water) {
      water.push_back({draw.material,i*20});
      continue;
    }

    bindGeometry(output->sectors && MapSectors::terrain(draw));
    if (bound_material != draw.material) {
      recording->PSSetConstantBuffers(1, 1, state.constants.GetAddressOf());
      recording->PSSetShaderResources(0, 2, state.views.data());
      bound_material = draw.material;
    }

    recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(), i * 20);
  }

  bindGeometry(false);
  if(output->environment && output->environment->grassPatch) {
    auto& env=*output->environment;
    // 전장 기본 풀 1번의 첫 단계. 원본의 네 정점씩 이어지는 잎 여덟 장.
    struct GrassShape { float p[32][4],uv[32][4],options[4],cities[67][4]; } shape{};
    std::array<std::byte,9856> mesh;
    std::vector<std::byte> image(174808);

    auto readGrass=[](UINT archive,UINT offset,auto& data) {
      return script_engine_invoke(scripting::Operation::ReadArchiveResource,archive,offset,data.data(),
          static_cast<UINT>(data.size()))==static_cast<int>(data.size());
    };

    ComPtr<ID3D11ShaderResourceView> grass;
    if(!readGrass(0x25c0f86b,5566560,mesh) || std::memcmp(mesh.data(),"_M1G9300",8) ||
       !readGrass(0x19287892,81226944,image) || std::memcmp(image.data(),"GT1G0600",8) ||
       !BattleMapEnvironment::compressed(device.Get(),grass,std::span<const std::byte>(image).subspan(56),
         DXGI_FORMAT_BC7_UNORM,512,1,7,false,256))return 14;

    for(UINT j=0;j<32;++j) {
      const auto* v=mesh.data()+2216+j*108;
      std::memcpy(shape.p[j],v,12);
      std::memcpy(shape.uv[j],v+84,8);
    }

    shape.options[0]=env.directRoads?1.f:0.f;
    shape.options[1]=output->ground?1.f:0.f;
    const size_t cityCount=(std::min)(assets->cities.size(),std::size(shape.cities));
    shape.options[2]=static_cast<float>(cityCount);

    for(size_t j=0;j<cityCount;++j) {
      shape.cities[j][0]=assets->cities[j][3];
      shape.cities[j][1]=assets->cities[j][7];
    }

    ComPtr<ID3D11Buffer> shapeBuffer;
    const D3D11_BUFFER_DESC shapeDesc{sizeof(shape),D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
    const D3D11_SUBRESOURCE_DATA shapeData{&shape};
    if(FAILED(device->CreateBuffer(&shapeDesc,&shapeData,&shapeBuffer)))return 7;

    recording->GSSetShader(env.grassPatch.Get(),nullptr,0);
    recording->GSSetConstantBuffers(0,1,output->camera.GetAddressOf());
    recording->GSSetConstantBuffers(3,1,shapeBuffer.GetAddressOf());
    recording->GSSetSamplers(0,1,sampler.GetAddressOf());

    ID3D11ShaderResourceView* maps[13]{};
    maps[0]=textures[0].Get();
    maps[4]=env.cloudMap.read.Get();
    maps[7]=env.roadDistance.Get();
    maps[10]=env.directRoads.Get();

    if(output->ground) {
      maps[11]=output->ground->views[0].Get();
      maps[12]=output->ground->views[1].Get();
    }

    recording->GSSetShaderResources(0,13,maps);
    recording->PSSetShader(env.grassColor.Get(),nullptr,0);
    recording->PSSetShaderResources(0,1,grass.GetAddressOf());
    bindGeometry(output->sectors!=nullptr);
    for(UINT i=0;i<header.draws;++i)
      if(assets->draws[i].material==0)recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),i*20);
    bindGeometry(false);
    recording->GSSetShader(nullptr,nullptr,0);

    ID3D11ShaderResourceView* clear[13]{};
    recording->GSSetShaderResources(0,13,clear);
    recording->PSSetShader(pixel_shader.Get(),nullptr,0);
  }

  if(!buildings.empty()) {
    ComPtr<ID3D11Buffer> castleMaterials[2];
    for(UINT i=0;i<2;++i) {
      MaterialConstants material{};
      material.flags[0]=1;
      material.flags[2]=static_cast<float>(i);
      material.flags[3]=3; // 전장 성 전용 조명

      const D3D11_BUFFER_DESC desc{sizeof(material),D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
      const D3D11_SUBRESOURCE_DATA data{&material};
      if(FAILED(device->CreateBuffer(&desc,&data,&castleMaterials[i])))return 7;
    }

    ID3D11Buffer* castleBuffers[]{castles.vertices.Get(),castles.sites.Get()};
    recording->IASetVertexBuffers(0,2,castleBuffers,strides,offsets);
    recording->IASetIndexBuffer(castles.indices.Get(),DXGI_FORMAT_R32_UINT,0);
    UINT current=UINT_MAX;

    for(auto draw:buildings) {
      if(current!=draw.texture) {
        current=draw.texture;
        recording->PSSetConstantBuffers(1,1,castleMaterials[draw.cutout].GetAddressOf());
        recording->PSSetShaderResources(0,1,castles.colors[current].GetAddressOf());
      }

      recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
    }

    recording->IASetVertexBuffers(0,2,buffers,strides,offsets);
    recording->IASetIndexBuffer(index_buffer.Get(),DXGI_FORMAT_R32_UINT,0);
  }

  if (starting_map) {
    output->controller=*starting_map;
    int slot=-1;
    if (auto cities=GetModuleHandleW(L"S8.Pungun.Cities.dll"))
      if (auto sample=reinterpret_cast<int(*)(float*)>(GetProcAddress(cities,"S8CityMapLight")))
        slot=sample(output->cityLight);
    log_background(slot<0 ? L"외출 도시 조명 없음 · 지도 기본광 사용" :
      L"외출 도시 조명 번호 "+std::to_wstring(slot)+L" 주광 "+
      std::to_wstring(output->cityLight[8])+L" "+std::to_wstring(output->cityLight[9])+L" "
      +std::to_wstring(output->cityLight[10]));

    if (output->controller.command) {
      output->controller.command(SetUltraZoom, assets->grade>=Grade::High);
      output->controller.command(SetMapAspect, int((assets->display.width<<16)|assets->display.height));
    }

    // 장수·말·배는 지도 압축 여부와 관계없이 32바이트 정점을 쓴다.
    ComPtr<ID3D11InputLayout> actor_layout;
    if (packed) {
      elements[1].Format = DXGI_FORMAT_R32G32B32_FLOAT;
      elements[2].AlignedByteOffset = 24;
      if (FAILED(device->CreateInputLayout(elements, 6, vertex_code.data(), vertex_code.size(), &actor_layout)))
        return 9;

      recording->IASetInputLayout(actor_layout.Get());
    }

    if (!output->controller.record(recording.Get())) return 13;

    if (packed)
      recording->IASetInputLayout(layout.Get());
    recording->IASetVertexBuffers(0,2,buffers,strides,offsets);
    recording->IASetIndexBuffer(index_buffer.Get(),DXGI_FORMAT_R32_UINT,0);
  }

  if (output->environment) output->environment->beginHdr(recording.Get());
  if (!leaves.empty() || !cityLeaves.empty() || !gardenLeaves.empty()) {
    auto& env=*output->environment;
    env.beginLeaves(recording.Get(),depth_view.Get(),sampler.Get());

    for(const auto& draw:leaves) {
      const auto& state=states[draw.material];
      env.leafMaterial(recording.Get(),state.leafBase.Get(),state.views[1]);
      recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
    }

    if (!cityLeaves.empty() || !gardenLeaves.empty()) {
      if(output->sectors)
          recording->IASetVertexBuffers(1,1,
            output->forest?output->forest->buffer.GetAddressOf():output->sectors->pool.GetAddressOf(),
            strides+1,offsets);
      recording->IASetVertexBuffers(0,1,trees[0].vertices.GetAddressOf(),strides,offsets);
      recording->IASetIndexBuffer(trees[0].indices.Get(),DXGI_FORMAT_R16_UINT,0);
      recording->PSSetConstantBuffers(0,1,env.cityLeafCB.GetAddressOf());

      for (const auto &draw : cityLeaves) {
        env.leafMaterial(recording.Get(),trees[draw.material/18].colors[draw.material%18].Get(),nullptr);
        recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
      }

      if(gardenBuffer) {
        recording->IASetVertexBuffers(1,1,gardenBuffer.GetAddressOf(),strides+1,offsets);
        for(const auto& draw:gardenLeaves) {
          env.leafMaterial(recording.Get(),trees[draw.material/18].colors[draw.material%18].Get(),nullptr);
          recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
        }
      }

      recording->IASetVertexBuffers(0,2,buffers,strides,offsets);
      recording->IASetIndexBuffer(index_buffer.Get(),DXGI_FORMAT_R32_UINT,0);
    }

    env.finishLeaves(recording.Get(),env.hdrScene.write[0].Get(),depth_read.Get(),sampler.Get(),output->camera.Get());
  }

  if (!water.empty()) {
    auto& env=*output->environment;
    env.beginRiver(recording.Get(),depth_view.Get(),depth_read.Get(),output->camera.Get(),sampler.Get());

    for (const auto& draw:water) {
      bindGeometry(output->sectors && (draw.material==0 || draw.material==1));
      recording->VSSetShader(states[draw.material].coast?env.coastVertex.Get():env.riverVertex.Get(),nullptr,0);
      recording->DrawIndexedInstancedIndirect(output->draw_arguments.Get(),draw.arguments);
    }

    env.finishRiver(recording.Get(),env.hdrScene.write[0].Get(),depth_read.Get(),env.roadDistance.Get(),sampler.Get(),
                    assets->grade>=Grade::High?textures[0].Get():nullptr,
                    assets->grade>=Grade::High?textures[1].Get():nullptr);
  }

  if (output->environment) {
    auto& env=*output->environment;
    if(output->sunShadow) {
      const auto &sun=*output->sunShadow;
      recording->PSSetConstantBuffers(4,1,sun.constants.GetAddressOf());
      recording->PSSetSamplers(2,1,sun.compare.GetAddressOf());
    }

    env.renderAtmosphere(recording.Get(),depth_read.Get(),sampler.Get(),output->camera.Get(),!water.empty(),
                         output->sunShadow?output->sunShadow->fog.Get():nullptr,
                         output->sunShadow?output->sunShadow->read.Get():nullptr);
    env.renderAerial(recording.Get(),output->camera.Get(),env.atmosphereScene.write[0].Get(),depth_read.Get(),
        sampler.Get());
    env.finishHdr(recording.Get(),display_srgb.Get(),depth_read.Get());
  }

  if (FAILED(recording->FinishCommandList(FALSE, &output->commands)) ||
      !install_title_render_hooks(output->context.Get()))
    return 12;

  std::memcpy(output->view_projection, header.view_projection, sizeof(float) * 24);
  // 지도 범위는 인스턴스(나무·도시·명산)가 놓인 자리로 잡는다. 처음에는 지도 전체가 들어오게 물러난다.
  const auto &low = assets->low, &high = assets->high;

  for (int axis = 0; axis < 2; ++axis) {
    output->low[axis] = low[axis];
    output->high[axis] = high[axis];
    output->target[axis] = (low[axis] + high[axis]) / 2;
  }

  output->target[2] = assets->average_height;
  output->reach = (std::max)((high[0] - low[0]) * 9 / 16, high[1] - low[1]) * 1.9f;
  output->distance = output->reach * 0.6f;

  // 메뉴를 막 누른 참이라 앞 창이 게임 창이다. 그 창의 스레드에서 휠을 받는다.
  DWORD process{};
  const DWORD thread = GetWindowThreadProcessId(GetForegroundWindow(), &process);
  map_view_wheel = 0;
  if (thread && process == GetCurrentProcessId())
    output->wheel_hook = SetWindowsHookExW(WH_GETMESSAGE, map_view_message, nullptr, thread);

  wchar_t timing[96]{};
  swprintf_s(timing, L"%ls (진입 %llums)", source, GetTickCount64() - started);
  map_view_detail::memory(device.Get()).log(timing);

  {
    std::scoped_lock lock(prepared_map.lock);
    if (generation == prepared_map.generation && !prepared_map.working && !prepared_map.ready) {
      assets->reused = true;
      prepared_map.ready = assets;
      prepared_map.next_check = GetTickCount64() + 2000;
    }
  }

  if(starting_map && assets->grade>=Grade::High) {
    // 외출 한 번에 한 번만 선택한다. 전장 효과표의 비, 폭우, 눈을 그대로 사용한다.
    using Weather=MapViewOutput::Weather;
    static std::optional<Weather> previous;
    const bool winter=output->season==3;
    const Weather choices[]{Weather::Clear,Weather::Clear,Weather::Cloudy,
                            winter?Weather::Snow:Weather::Rain,winter?Weather::Snow:Weather::Downpour};
    Weather candidates[std::size(choices)];
    unsigned count=0;
    for(auto weather:choices)if(weather!=previous)candidates[count++]=weather;

    LARGE_INTEGER tick;
    QueryPerformanceCounter(&tick);
    const auto weather=candidates[tick.LowPart%count];
    output->weather=weather;

    constexpr int effects[]{0,0,0x46,0x2a,0x4b};
    constexpr const wchar_t* labels[]{L"맑음",L"흐림",L"비",L"폭우",L"눈"};
    const int effect=output->weatherEffect=effects[unsigned(weather)];
    log_background(std::wstring(L"전국도 날씨 · ")+labels[unsigned(weather)]);

    if(effect) {
      // 도시 원본을 보관한 채 이번 외출의 사본만 보정한다. 보조광 방향의 빈 성분에
      // 구름이 가린 비율을 기록해 두 그림자 경로에도 같은 감쇠를 적용한다.
      auto& light=output->cityLight;
      if(light[3]) {
        const bool snow=weather==Weather::Snow;
        const float transmission=weather==Weather::Downpour?.24f:snow?.32f:.42f;
        light[7]=1.f-transmission;
        const float sky=.2126f*light[8]+.7152f*light[9]+.0722f*light[10];

        for(int channel=0;channel<3;++channel) {
          float& sun=light[8+channel];
          float& ambient=light[16+channel];

          // 눈은 지면 반사광을 더 남기고 폭우는 직사광과 보조광을 가장 많이 줄인다.
          ambient=ambient*(1.f-.55f*light[7])+light[7]*(weather==Weather::Rain?.135f:snow?.115f:.085f)*sky;
          sun=(sun+(sky-sun)*light[7])*transmission;
          light[12+channel]*=transmission;
        }

        log_background(L"전국도 강수 조명 · 직사광 "+std::to_wstring(transmission)+
                       L" 주변광 "+std::to_wstring(light[16])+L" "+std::to_wstring(light[17])+L" "
                       +std::to_wstring(light[18]));
      }

      output->rainTarget=color_view;
      output->wetMap=target;
      D3D11_BLEND_DESC fade{};
      auto& mix=fade.RenderTarget[0];
      mix.BlendEnable=TRUE;
      mix.SrcBlend=D3D11_BLEND_BLEND_FACTOR;
      mix.DestBlend=D3D11_BLEND_INV_BLEND_FACTOR;
      mix.SrcBlendAlpha=D3D11_BLEND_ZERO;
      mix.DestBlendAlpha=D3D11_BLEND_ONE;
      mix.BlendOp=mix.BlendOpAlpha=D3D11_BLEND_OP_ADD;
      mix.RenderTargetWriteMask=7;
      target_desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
      if(FAILED(device->CreateTexture2D(&target_desc,nullptr,&output->dryMap)) ||
         FAILED(device->CreateShaderResourceView(output->dryMap.Get(),&image_desc,&output->dryView)) ||
         FAILED(device->CreateShaderResourceView(output->dryMap.Get(),&image_srgb_desc,&output->dryViewSrgb)) ||
         FAILED(device->CreateBlendState(&fade,&output->weatherMix)))return 10;

      if(assets->grade==Grade::Ultra && (weather==Weather::Rain || weather==Weather::Downpour)) {
        MapRain rain;
        if(rain.create(device.Get(),output->image.Get(),output->dryView.Get(),target_desc))
          output->rain=std::move(rain);
        else log_background(L"전국도 빗줄기 굴절 준비 실패 · 기본 혼합 사용");
      }

      D3D11_TEXTURE2D_DESC surface{};
      target->GetDesc(&surface);
      output->rainViewport={0,0,float(surface.Width),float(surface.Height),0,1};
      auto* manager=reinterpret_cast<void *(*)()>(native_ui_module+0xCD3B0)();

      // 게임의 단일 효과 준비 함수와 전장의 초기 위치·방향. 외출 화면용 층으로 요청한다.
      if(!native_field<void*>(manager,0x10+8*effect))
        reinterpret_cast<void (*)(void*,int)>(native_ui_module+0x1636010)(manager,effect);
      output->precipitation=reinterpret_cast<void *(*)(void*,int,const void*,const void*,void*,int)>(
          native_ui_module+0x1635AC0)(manager,effect,reinterpret_cast<const void*>(native_ui_module+0x21A3710),
          reinterpret_cast<const void*>(native_ui_module+0x279F3E0),output.get(),3);
      log_background(L"전국도 원본 날씨 요청 "+std::to_wstring(effect)+
                     (output->precipitation?L" · 생성 요청 접수":L" · 생성 실패"));
    }

    previous=weather;
  }

  const auto display=assets->display;
  if (display.width>width || display.height>height) {
    const float dryWeight=output->weather==MapViewOutput::Weather::Snow?.45f:
                          output->weather==MapViewOutput::Weather::Downpour?.70f:.80f;
    MapLod lod;
  MapFsr fsr;
    if (fsr.create(device.Get(),output->image.Get(),output->dryView.Get(),width,height,
                   display.width,display.height,dryWeight,output->rain.image.Get())) {
      output->fsr=std::move(fsr);
      log_background(L"전국도 FSR 1.0 출력 "+std::to_wstring(display.width)+L"×"+std::to_wstring(display.height));
    } else log_background(L"전국도 FSR 1.0 준비 실패 · 기본 확대 사용");
  }

  output->previous = std::chrono::steady_clock::now();
  map_view_output.store(std::move(output));
  return 0;
}

// 화면 밖 구역은 인스턴스 수를 0 으로 올려 건너뛴다.
void cull_map_view(ID3D11DeviceContext *context, MapViewOutput &output, const float *m) {
  if(output.ground)output.ground->update(context,m);
  if (output.bounds.empty())
    return;
  if(output.forest && output.culled && !std::memcmp(output.culledMatrix.data(),m,16*sizeof(float)))return;

  auto visible = output.arguments;
  if (!output.captureSeasons.empty()) {
    const UINT season=output.renderSeason();
    const size_t first=output.captureFirst;
    for(size_t i=0;i<output.captureSeasons.size();++i)
      if(output.captureSeasons[i]!=season)visible[first+i][1]=0;
  }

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

  if(output.sectors && !output.sectors->update(context,visible,output.forestParents)) {
    log_background(L"전국도 구역 공간 초과");
    output.done.store(-1);
    return;
  }

  if(output.forest) {
    if(!output.forest->update(context,*output.sectors,visible,m)) {
      output.done.store(-1);
      return;
    }

    std::copy_n(m,16,output.culledMatrix.begin());
    output.culled=true;
  }

  output.lod.select(std::hypot(m[0],m[1],m[2]),visible);
  for(const auto &cast:output.casts) {
    visible[cast.slot][1]=visible[cast.source][1];
    visible[cast.slot][4]=visible[cast.source][4];
  }

  context->UpdateSubresource(output.draw_arguments.Get(), 0, nullptr, visible.data(), 0, 0);
}

// 시험 실행에서만 사용한다. 전국도 합성 직후의 색 버퍼를 기록하고 원래 시점과 계절로 돌아간다.
void capture_map_frame(ID3D11DeviceContext *ctx,MapViewOutput &output,const std::filesystem::path &path) {
  ComPtr<ID3D11Resource> source;
  output.image->GetResource(&source);
  ComPtr<ID3D11Device> device;
  ctx->GetDevice(&device);

  const UINT w=output.environment?output.environment->renderWidth:1920;
  const UINT h=output.environment?output.environment->renderHeight:1080;
  D3D11_TEXTURE2D_DESC desc{w,h,1,1,DXGI_FORMAT_R8G8B8A8_TYPELESS,{1,0},D3D11_USAGE_STAGING,0,D3D11_CPU_ACCESS_READ};
  ComPtr<ID3D11Texture2D> copy;
  if(FAILED(device->CreateTexture2D(&desc,nullptr,&copy)))return;

  ctx->CopyResource(copy.Get(),source.Get());
  D3D11_MAPPED_SUBRESOURCE data{};
  if(FAILED(ctx->Map(copy.Get(),0,D3D11_MAP_READ,0,&data)))return;

  std::vector<UINT> pixels(w*h);
  for(UINT y=0;y<h;++y) {
    auto row=reinterpret_cast<const UINT *>(static_cast<const std::byte *>(data.pData)+y*data.RowPitch);
    for(UINT x=0;x<w;++x) {
      const UINT c=row[x];
      pixels[y*w+x]=0xff000000|((c&255)<<16)|(c&0xff00)|((c>>16)&255);
    }
  }

  ctx->Unmap(copy.Get(),0);
  constexpr DWORD offset=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER);
  BITMAPFILEHEADER file{0x4D42,offset+w*h*4,0,0,offset};
  BITMAPINFOHEADER info{sizeof(BITMAPINFOHEADER),static_cast<LONG>(w),-static_cast<LONG>(h),1,32,BI_RGB,w*h*4};
  std::ofstream stream(path,std::ios::binary);
  if(!stream.write(reinterpret_cast<const char*>(&file),sizeof file)
            .write(reinterpret_cast<const char*>(&info),sizeof info)
            .write(reinterpret_cast<const char*>(pixels.data()),w*h*4))
    log_background(L"전국도 계절 촬영 기록 실패");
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
  const float aspect =
      output.environment ? float(output.environment->renderWidth)/output.environment->renderHeight : 16.f/9;
  std::int64_t x{}, y{};
  const int wheel = map_view_wheel.exchange(0, std::memory_order_relaxed);

  if(output.controller.frame){
    float constants[52]{};
    std::copy_n(output.sun,4,constants+16);
    constants[22]=1.f;
    DWORD pid{};
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);

    const int cursor = output.cursor.load();
    const bool active = pid == GetCurrentProcessId() && cursor >= 0;
    x = cursor & 0xffff;
    y = cursor >> 16;

    const bool capture=output.capturing();
    constexpr UINT last=3+std::size(output.views);
    const UINT step=output.zoomFrame/16;

    constexpr float hills[][3]{{226.47f,357.56f,4.3f},{231.f,322.f,5.f},{204.f,359.f,4.4f},{50.f,240.f,8.4f},
        {130.f,183.f,5.f},
      {264.49f,320.83f,.69f},{367.35f,463.51f,.33f},{398.73f,303.9f,.43f},
      {116.21f,289.21f,3.61f},{49.96f,230.6f,8.24f},{167.55f,346.82f,3.23f},
      {135.557f,387.453f,7.414f},{317.921f,304.634f,.408f},{257.142f,196.277f,2.219f},
      {165.333f,321.f,1.923f},{166.307f,123.782f,.645f},{167.55f,346.82f,3.23f},
      {54.1f,231.f,8.24f},{260.7f,196.3f,2.22f},{167.55f,346.82f,3.23f}};

    const bool zoomTest=!capture && !output.zoomCapture.empty() && step<=last+1+std::size(hills);
    // 실제 배율로 여행자와 지형을 함께 갱신한다. 원거리 지역 촬영 후 초기 폭 19칸으로 돌아간다.
    int delta=active?wheel:0;
    if(zoomTest) {
      delta=0;
      if(output.zoomFrame%16==0) {
        if(step==0 || step==last)delta=3600;
        else if(step==1)delta=-1320;
        else if(step==2)delta=-3600;
        else if(step==last+13)delta=3600;
        else if(step==last+19)delta=600;
        else if(step==last+21)delta=-600;
        else if(step==last+1 || step==last+18)delta=output.environment && output.environment->ultra?-1064:-474;
      }
    }

    int done=output.controller.frame(constants,static_cast<float>(interval)*1e-6f,
                                     int(x),int(y),delta,active && !zoomTest);
    if(zoomTest && step>=3 && (step<last || step>last+1)) {
        // 최대 확대 촬영은 성벽 정면에서 실제 카메라 배율을 유지한다.
        if(step>=last+13 && step<last+18) {
          for(int i=0;i<3;++i) {
            auto row=constants+i*4;
            row[i?1:0]=std::hypot(row[0],row[1]);
            row[i?0:1]=0;
          }
        }

        const auto &p=step<last?output.views[step-3]:hills[step-last-2];
        for(int i=0;i<3;++i) {
          auto row=constants+i*4;
          float center=i==2?.5f:-.06f;
          if(step>=last+13 && step<last+18 && i<2)center=i==1?-.29f:0.f;
          row[3]=center-row[0]*p[0]-row[1]*p[1]-row[2]*p[2];
        }
    }

    const bool lightTest=capture && output.lightCapture;
    const bool shadowTest=lightTest && output.shot>=output.shadowStart;
    if(lightTest)constants[23]=output.shot==3 || (shadowTest && output.shot%2) ? 20.f : 0.f;
    // 마지막 두 장은 정오의 같은 평지에서 20초 간격으로 그늘을 비교한다.
    if(shadowTest) {
      for(int i=0;i<8;++i)constants[i]*=.42f;
    } else if(capture && (!lightTest || output.shot>=4)) {
      const auto &p=output.views[lightTest ? output.lightViews[output.shot/4-1] : output.shot/4];
      for(int i=0;i<3;++i) {
        auto row=constants+i*4;
        row[3]=(i==2?.5f:-.06f)-row[0]*p[0]-row[1]*p[1]-row[2]*p[2];
      }
    }

    const UINT season=output.renderSeason();
    constants[31]=output.environment?1.f+season:0.f;
    if(output.precipitation) {
      // 외출 지도는 평행 투영이고 효과층은 시점 중심 좌표를 쓴다.
      // 직전 화면 중앙의 지면을 현재 좌우·상하 축에 다시 투영해 상대 이동을 구한다.
      const float *right=constants,*up=constants+4;
      const float scale=std::hypot(right[0],right[1]);
      auto& center=output.lastRainCenter;
      if(output.lastRainScale>0) {
        const auto offset=[&](const float* row) {
          return row[0]*center[0]+row[1]*center[1]+row[2]*center[2]+row[3];
        };

        // 효과층의 세로 투영 배율과 현재 지도의 종횡비로 화면 변위를 환산한다.
        const float extent=100.4f/7.595754f;
        output.rainX.store(std::clamp(offset(right),-.25f,
            .25f)*extent*output.rainViewport.Width/output.rainViewport.Height);
        output.rainY.store(std::clamp(offset(up),-.25f,.25f)*extent);
        output.rainZ.store(std::clamp((output.lastRainScale/scale-1.f)*100.4f,-12.f,12.f));
      }

      const float det=right[0]*up[1]-right[1]*up[0];
      const float h=-up[3]-up[2]*constants[26];
      center[0]=(-right[3]*up[1]-right[1]*h)/det;
      center[1]=(right[0]*h+right[3]*up[0])/det;
      center[2]=constants[26];
      output.lastRainScale=scale;
    }

    auto *world=native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8),0);
    auto *hero=native_field<std::byte *>(world,0xE0);
    constexpr int hours[]{200,100,40};
    const int ap=lightTest ? (output.shot<3 ? hours[output.shot] : 100) : native_field<std::uint8_t>(hero,0xEE);

    // 행동력 200 → 100 → 40. 정오의 도시 조명에서 양쪽으로 부드럽게 보간한다.
    const float t=std::clamp((ap-100)/(ap>100 ? 100.f : 60.f),-1.f,1.f);
    const float phase=t*std::abs(t)*(3-2*std::abs(t));
    auto *light=constants+32;
    std::copy_n(output.cityLight,20,light);
    light[19]=phase;

    if(light[3]) {
      const float morning=std::max(0.f,phase), dusk=std::max(0.f,-phase);
      // 도시의 광선은 Y축이 위이고 지도는 Z축이 위다.
      light[0]=light[0]*(1-std::abs(phase))+.78f*phase;
      light[1]=light[1]*(1-std::abs(phase))-.53f*morning-.40f*dusk;
      light[2]=light[2]*(1-std::abs(phase))-.34f*morning-.46f*dusk;

      const float norm=std::hypot(light[0],light[1],light[2]);
      for(int i=0;i<3;++i)light[i]/=norm;
      constants[16]=-light[0];
      constants[17]=-light[2];
      constants[18]=-light[1];

      const float warmth=1-light[7];
      light[8]*=1+warmth*(.14f*morning+.25f*dusk);
      light[9]*=1-warmth*(.06f*morning+.30f*dusk);
      light[10]*=1-warmth*(.24f*morning+.53f*dusk);
      light[16]*=1+.12f*dusk;
      light[17]*=1-.20f*dusk;
      light[18]*=1+.18f*morning;
    }

    if(done==2)output.arrived.store(true);
    else if(done)output.done.store(done);
    D3D11_MAPPED_SUBRESOURCE mapped{};
    if(SUCCEEDED(context->Map(output.camera.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped))){
      std::memcpy(mapped.pData,constants,sizeof(constants));
      context->Unmap(output.camera.Get(),0);
      if (output.environment && !output.environment->update(context,constants,season,unsigned(output.weather),light)) {
        output.done.store(-1);
        return;
      }

      if (output.sunShadow && !output.sunShadow->update(context,constants)) {
        output.done.store(-1);
        return;
      }

      cull_map_view(context,output,constants);
      context->ExecuteCommandList(output.commands.Get(),TRUE);
      if(zoomTest && ++output.zoomFrame%16==0)
        capture_map_frame(context,output,output.zoomCapture/(std::to_wstring(output.zoomFrame/16)+L".bmp"));
      if(capture) {
        capture_map_frame(context,output,
            output.treeCapture/(std::to_wstring(output.shot/4)+L"-"+std::to_wstring(output.shot%4)+L".bmp"));
        ++output.shot;
      }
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
    float view_projection[16], sun[4], view[4], actor[4]{}, motion[4]{}, cityLight[20]{};
  } constants{
    {
      r[0] * across_scale, r[1] * across_scale, r[2] * across_scale, -dot(r, eye) * across_scale,
               u[0] * up_scale, u[1] * up_scale, u[2] * up_scale, -dot(u, eye) * up_scale,
               d[0] * depth, d[1] * depth, d[2] * depth, -dot(d, eye) * depth - near_plane * depth,
               d[0], d[1], d[2], -dot(d, eye)
    },
              {output.sun[0], output.sun[1], output.sun[2], 0},
              {0, 0, 1, 0}
  };

  D3D11_MAPPED_SUBRESOURCE mapped{};
  if (FAILED(context->Map(output.camera.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
    return;

  constants.motion[3]=output.environment?2.f:0.f;
  std::memcpy(mapped.pData, &constants, sizeof(constants));
  context->Unmap(output.camera.Get(), 0);
  if (output.environment && !output.environment->update(context,constants.view_projection,1)) return;

  cull_map_view(context, output, constants.view_projection);
  context->ExecuteCommandList(output.commands.Get(), TRUE);
}
