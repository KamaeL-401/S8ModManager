// Standalone D3D11 regression test. Pass a deployed s8.pungun directory.
// cl /std:c++20 /EHsc /utf-8 /O2 check-map-memory.cpp user32.lib d3d11.lib d3dcompiler.lib
#define NOMINMAX
#include "../../src/scripting/map_controller.h"
#include <DirectXMath.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi1_4.h>
#include <filesystem>
#include <memory>
#include <mutex>
#include <psapi.h>
#include <span>
#include <thread>
#include <utility>
#include <vector>
#include <windows.h>
#include <wrl.h>
using Microsoft::WRL::ComPtr;

// No game process or hooks. Only substitute the callbacks and the memory pressure signal.
namespace scripting {
  enum class Event { OutingMapRequested };
}

void dispatch_mod_event(scripting::Event, int, int) {}
bool game_cursor(std::int64_t &, std::int64_t &) { return false; }
bool install_title_render_hooks(ID3D11DeviceContext *) { return true; }
void log_background(std::wstring_view text) { std::wprintf(L"%.*ls\n", int(text.size()), text.data()); }

template <class T> T native_field(void *object, size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}

static std::atomic<bool> simulate_pressure{};

static BOOL memory_status(MEMORYSTATUSEX *status) {
  const auto result = GlobalMemoryStatusEx(status);
  if (simulate_pressure) {
    status->dwMemoryLoad = 95;
    status->ullAvailPhys = 1ull << 30;
  }

  return result;
}
#define GlobalMemoryStatusEx memory_status
#include "../../src/scripting/native_map_view.inl"
#undef GlobalMemoryStatusEx

static void check(bool ok, const char *reason) {
  if (!ok) {
    std::fprintf(stderr, "%s\n", reason);
    std::exit(1);
  }
}

static void checked(HRESULT hr) {
  if (FAILED(hr)) {
    std::fprintf(stderr, "D3D11 failure %08lx\n", hr);
    std::exit(1);
  }
}

// Track the lifetime of the actual resources, including references held by recorded commands.
static std::atomic<int> live{};

struct Tracker final
    : Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>, IUnknown> {
  Tracker() { ++live; }
  ~Tracker() { --live; }
};

static void track(ID3D11DeviceChild *resource) {
  constexpr GUID key{0x5539ce21, 0x8831, 0x47a9, {0xa4, 0x31, 0xde, 0x99, 0x81, 0x01, 0x39, 0x50}};
  checked(resource->SetPrivateDataInterface(key, Microsoft::WRL::Make<Tracker>().Get()));
}

static void wait_idle() {
  std::unique_lock lock(prepared_map.lock);
  check(prepared_map.done.wait_for(lock, std::chrono::seconds(90), [] { return !prepared_map.working; }),
        "preparation never finished");
}

static void track_prepared() {
  wait_idle();
  std::scoped_lock lock(prepared_map.lock);
  check(prepared_map.ready != nullptr, "no prepared map");
  const auto &assets = *prepared_map.ready;

  for (auto &view : assets.textures) {
    ComPtr<ID3D11Resource> texture;
    view->GetResource(&texture);
    track(texture.Get());
  }

  track(assets.vertex_buffer.Get());
  track(assets.index_buffer.Get());
  track(assets.instance_buffer.Get());
  check(live == int(assets.textures.size() + 3), "missing texture or buffer");
}

int wmain(int argc, wchar_t **argv) {
  if (argc != 2)
    return 2;

  const std::filesystem::path root(argv[1]);
  const auto path = (root / L"map-test/campaign.s8map").wstring();

  const auto shader = [&](const char *entry, const char *profile) {
    ComPtr<ID3DBlob> code;
    checked(D3DCompileFromFile((root / L"assets/shaders/map-view.hlsl").c_str(), nullptr, nullptr, entry, profile, 0, 0,
                               &code, nullptr));
    auto *start = static_cast<const std::byte *>(code->GetBufferPointer());

    return std::vector<std::byte>(start, start + code->GetBufferSize());
  };

  const auto vs = shader("vertex", "vs_5_0"), ps = shader("pixel", "ps_5_0");
  HWND window =
      CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 64, 64, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
  DXGI_SWAP_CHAIN_DESC desc{};
  desc.BufferDesc.Width = desc.BufferDesc.Height = 64;
  desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  desc.SampleDesc.Count = 1;
  desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  desc.BufferCount = 2;
  desc.OutputWindow = window;
  desc.Windowed = TRUE;

  ComPtr<ID3D11Device> device;
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<IDXGISwapChain> chain;
  checked(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION,
                                        &desc, &chain, &device, nullptr, &context));

  const auto initial = map_view_detail::memory(device.Get());
  check(initial.can_prepare(), "insufficient RAM or GPU headroom for the preload test");
  auto limited = initial;
  limited.gpu = {};
  check(!limited.can_prepare(), "unknown budget must defer speculative work");
  limited.gpu.Budget = 1ull << 30;
  check(!limited.can_prepare(), "low GPU budget must defer speculative work");

  ComPtr<ID3D11Texture2D> marker;
  D3D11_TEXTURE2D_DESC td{
      1, 1, 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE};
  checked(device->CreateTexture2D(&td, nullptr, &marker));
  ComPtr<ID3D11ShaderResourceView> view;
  checked(device->CreateShaderResourceView(marker.Get(), nullptr, &view));

  ID3D11ShaderResourceView *slots[]{nullptr, view.Get(), nullptr};
  const auto prepare = [&] {
    request_map_prepare(path);
    kick_map_prepare(chain.Get());
  };

  const auto empty_cache = [&] {
    std::scoped_lock lock(prepared_map.lock);
    check(!prepared_map.pending && !prepared_map.working && !prepared_map.ready,
          "unexpected map request or second copy");
  };

  const auto drain = [&] {
    context->ClearState();
    context->Flush();

    for (int n = 0; n < 200 && live; ++n) {
      Sleep(10);
      context->Flush();
    }

    checked(device->GetDeviceRemovedReason());
    check(!live, "map resource still referenced");
    empty_cache();
  };

  simulate_pressure = true;
  prepare();
  empty_cache();
  simulate_pressure = false;
  request_map_prepare(path + L".missing");
  kick_map_prepare(chain.Get());
  wait_idle();
  empty_cache();
  prepare();
  discard_prepared_map();
  wait_idle();
  drain();
  prepare();
  track_prepared();
  simulate_pressure = true;
  check_prepared_map_memory();
  drain();
  simulate_pressure = false;
  prepare();
  track_prepared();
  discard_prepared_map();
  drain();

  for (int run = 0; run < 3; ++run) {
    if (run == 0) {
      request_map_prepare(path); // The player opens the map before the first Present.
    } else {
      prepare();
      request_map_prepare(path); // The same request while the worker is busy.
      track_prepared();
      check_prepared_map_memory();
      for (int n = 0; n < 10000; ++n)
        kick_map_prepare(chain.Get());

      std::scoped_lock lock(prepared_map.lock);
      check(prepared_map.ready && !prepared_map.working && !prepared_map.pending, "duplicate preparation");
    }

    check(start_map_view(slots, path.c_str(), vs, ps) == 0, "open failed");
    kick_map_prepare(chain.Get());
    empty_cache();
    for (int f = 0; f < 3; ++f)
      update_map_view(context.Get(), *map_view_output.load());
    map_view_output.store(nullptr);
    drain();
  }

  chain.Reset();
  DestroyWindow(window);
  std::wprintf(L"Map lifetime checks passed\n");
}
