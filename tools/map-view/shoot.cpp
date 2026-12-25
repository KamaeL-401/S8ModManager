// 게임 없이 외출 지도를 같은 시점으로 그려 BMP 로 남긴다. 실행 파일 옆에 scripts\mods\s8.pungun 을 둔다.
// shoot.exe <출력 폴더> <품질 2|3> <계절 0~3> [x,y,폭,기울기,회전]...
#define NOMINMAX
#include <windows.h>
#include "map_controller.h"
#include <DirectXMath.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <bcrypt.h>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <clocale>
#include <cstdio>
#include <d3d11_2.h>
#include <deque>
#include <expected>
#include <d3dcompiler.h>
#include <dxgi1_4.h>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <psapi.h>
#include <span>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include <wrl.h>
using Microsoft::WRL::ComPtr;

namespace scripting {
  enum class Event { OutingMapRequested }; enum class Operation { ReadArchiveResource };
}

void dispatch_mod_event(scripting::Event, int, int) {}
bool game_cursor(std::int64_t &, std::int64_t &) { return false; }
bool install_title_render_hooks(ID3D11DeviceContext *) { return true; }
void log_background(std::wstring_view text) { std::fwprintf(stderr, L"%.*ls\n", int(text.size()), text.data()); }

template <class T> T &native_field(void *object, size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}

std::uintptr_t native_ui_module{};

namespace ui_detail {
struct Hook { void *target, *original; };
std::expected<Hook, int> create_hook(void *, void *) { return std::unexpected(-1); }
int enable_hook(const Hook &) { return -1; }
}

// native_ui_api.inl 의 묶음 읽기만 떼어 쓴다. S8_GAME 은 게임 폴더다.
std::int64_t script_engine_invoke(scripting::Operation operation, std::uint64_t target, std::int64_t argument,
    void *data, std::uint32_t bytes) {
  using scripting::Operation;
#include "archive_read.inl"
  return -1;
}
#include "native_map_view.inl"

static float shot[5]{142, 412, 16, .9f, 0};

static int frame(float *c, float, int, int, int, bool) noexcept {
  const auto [x, y, span, pitch, yaw] = shot;
  const float s = std::sin(pitch), k = std::cos(pitch), fx = std::sin(yaw), fy = std::cos(yaw);
  const float a = 2 / span, b = a * 16 / 9, d = 1 / 200.f;
  const float rows[3][3]{{fy * a, -fx * a, 0}, {fx * s * b, fy * s * b, k * b}, {fx * k * d, fy * k * d, -s * d}};

  for (int i = 0; i < 3; ++i) {
    std::copy_n(rows[i], 3, c + i * 4);
    c[i * 4 + 3] = (i == 2 ? .5f : 0.f) - rows[i][0] * x - rows[i][1] * y;
  }

  c[12] = c[13] = c[14] = 0;
  c[15] = 1;
  c[20] = c[21] = 0;
  c[22] = 1;
  c[23] = 10;

  return 0;
}

int wmain(int argc, wchar_t **argv) {
  if (argc < 4) return 2;

  std::setlocale(LC_ALL, ".UTF-8");
  wchar_t exe[MAX_PATH]{};
  GetModuleFileNameW(nullptr, exe, MAX_PATH);
  const auto root = std::filesystem::path(exe).parent_path() / L"scripts/mods/s8.pungun";
  const auto path = (root / L"map-test/campaign.s8map").wstring();
  ComPtr<ID3D11Device> device;
  ComPtr<ID3D11DeviceContext> context;
  if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &device,
      nullptr, &context))) return 3;

  const auto shader = [&](const char *entry, const char *profile) {
    ComPtr<ID3DBlob> code;
    if (FAILED(D3DCompileFromFile((root / L"assets/shaders/map-view.hlsl").c_str(), nullptr, nullptr, entry, profile, 0,
        0, &code, nullptr))) std::exit(4);
    auto *p = static_cast<const std::byte *>(code->GetBufferPointer());

    return std::vector<std::byte>(p, p + code->GetBufferSize());
  };

  const auto vs = shader("vertex", "vs_5_0"), ps = shader("pixel", "ps_5_0");
  ComPtr<ID3D11Texture2D> marker;
  const D3D11_TEXTURE2D_DESC td{1, 1, 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT,
      D3D11_BIND_SHADER_RESOURCE};
  ComPtr<ID3D11ShaderResourceView> view;
  if (FAILED(device->CreateTexture2D(&td, nullptr, &marker)) ||
      FAILED(device->CreateShaderResourceView(marker.Get(), nullptr, &view))) return 5;

  ID3D11ShaderResourceView *slots[]{nullptr, view.Get(), nullptr};
  const MapController controller{[](ID3D11DeviceContext *) noexcept {
    return true;
  }, frame, [](int, int) noexcept { return false; },
                                 [](bool) noexcept { return false; }, [](int, int) noexcept { return 0; },
                                 [](int, int *, int *) noexcept { return false; }};

  map_view_detail::selected_grade = static_cast<map_view_detail::Grade>(_wtoi(argv[2]));
  map_view_detail::output_size = map_view_detail::OutputSize{1920, 1080};
  SetEnvironmentVariableW(L"S8_NATIVE_WEATHER_TEST", L"0");
  std::vector<std::byte> module(0x3000000), world(0x8000);
  native_ui_module = reinterpret_cast<std::uintptr_t>(module.data());
  *reinterpret_cast<void **>(module.data() + 0x2E98BC8) = world.data();
  world[0x72D2] = static_cast<std::byte>(1 + 3 * _wtoi(argv[3]));
  starting_map = &controller;

  const int step = start_map_view(slots, path.c_str(), vs, ps);
  starting_map = nullptr;
  if (step) {
    std::fprintf(stderr, "start %d\n", step);
    return 6;
  }

  auto output = map_view_output.load();
  output->season = _wtoi(argv[3]);
  ComPtr<ID3D11Query> clock, span;
  D3D11_QUERY_DESC q{D3D11_QUERY_TIMESTAMP_DISJOINT};
  device->CreateQuery(&q, &clock);
  q.Query = D3D11_QUERY_TIMESTAMP;

  ComPtr<ID3D11Query> begin, end;
  device->CreateQuery(&q, &begin);
  device->CreateQuery(&q, &end);

  for (int i = 4; i < argc; ++i) {
    if (swscanf_s(argv[i], L"%f,%f,%f,%f,%f", shot, shot + 1, shot + 2, shot + 3, shot + 4) < 3) return 7;

    for (int n = 0; n < 12; ++n) update_map_view(context.Get(), *output);
    std::vector<double> cost;

    for (int n = 0; n < 40; ++n) {
      context->Begin(clock.Get());
      context->End(begin.Get());
      update_map_view(context.Get(), *output);
      context->End(end.Get());
      context->End(clock.Get());

      D3D11_QUERY_DATA_TIMESTAMP_DISJOINT rate{};
      UINT64 a{}, b{};
      while (context->GetData(clock.Get(), &rate, sizeof rate, 0) == S_FALSE) Sleep(0);
      while (context->GetData(begin.Get(), &a, 8, 0) == S_FALSE) Sleep(0);
      while (context->GetData(end.Get(), &b, 8, 0) == S_FALSE) Sleep(0);
      if (!rate.Disjoint) cost.push_back((b - a) * 1000. / rate.Frequency);
    }

    std::sort(cost.begin(), cost.end());
    capture_map_frame(context.Get(), *output, std::filesystem::path(argv[1]) / (std::to_wstring(i - 4) + L".bmp"));
    std::printf("%d %.2f ms\n", i - 4, cost.empty() ? 0 : cost[cost.size() / 2]);
  }

  return output->done.load() < 0 || FAILED(device->GetDeviceRemovedReason()) ? 8 : 0;
}
