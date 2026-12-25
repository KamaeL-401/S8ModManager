// 게임과 통합치트의 즉시 문맥은 명령 목록 실행 후 원래 상태로 돌린다.
// 화면 크기가 바뀔 수 있으므로 화면 버퍼와 출력 뷰는 한 프레임만 보유한다.
namespace palette_renderer {
using Microsoft::WRL::ComPtr;
#include "palette_jewel_art.inl"
struct Renderer {
  JewelArt jewels;
  ImGuiContext *ui = nullptr;
  ComPtr<ID3D11DeviceContext> recorder;
  ComPtr<ID3D11Device> device;
  std::chrono::steady_clock::time_point last{};
  bool ready = false;

  void reset() {
    if (ui) {
      ImGui::SetCurrentContext(ui);
      if (ImGui::GetIO().BackendRendererUserData)
        ImGui_ImplDX11_Shutdown();
      ImGui::DestroyContext(ui);
      ui = nullptr;
    }

    jewels = {};
    recorder.Reset();
    device.Reset();
    ready = false;
  }

  bool start(ID3D11Device *next) {
    reset();
    device = next;
    if (FAILED(device->CreateDeferredContext(0, &recorder)))
      return false;

    IMGUI_CHECKVERSION();
    ui = ImGui::CreateContext();
    ImGui::SetCurrentContext(ui);
    auto &io = ImGui::GetIO();
    io.IniFilename = io.LogFilename = nullptr;
    io.ConfigInputTrickleEventQueue = false;

    wchar_t windows[MAX_PATH]{};
    const auto length = GetWindowsDirectoryW(windows, MAX_PATH);
    if (!length || length >= MAX_PATH)
      return false;

    const auto path = std::filesystem::path(windows) / L"Fonts" / L"malgun.ttf";
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file)
      return false;

    const std::streamoff bytes = file.tellg();
    if (bytes <= 0 || bytes > 64 * 1024 * 1024)
      return false;

    std::vector<char> font(static_cast<size_t>(bytes));
    if (!file.seekg(0).read(font.data(), bytes))
      return false;

    // 한글 자모·완성형과 원본 옵션의 문장부호.
    static constexpr ImWchar ranges[]{0x20,0xff,0x2000,0x206f,0x2190,0x2199,0x25a0,0x25ff,
                                      0x3000,0x303f,0x3131,0x318e,0xac00,0xd7a3,0};
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.OversampleH = config.OversampleV = 1;
    if (!io.Fonts->AddFontFromMemoryTTF(font.data(), static_cast<int>(bytes), 30, &config, ranges) ||
        !ImGui_ImplDX11_Init(device.Get(), recorder.Get()) || !ImGui_ImplDX11_CreateDeviceObjects())
      return false;

    ready = true;
    return true;
  }

  bool draw(ID3D11Texture2D *back, HWND window, float wheel, auto paint) {
    struct RestoreContext {
      ImGuiContext *previous = ImGui::GetCurrentContext();
      ~RestoreContext() { ImGui::SetCurrentContext(previous); }
    } restore;

    ComPtr<ID3D11Device> next;
    back->GetDevice(&next);
    if (device.Get() != next.Get() && !start(next.Get())) {
      log_trait(L"게임 기능 확장 창 초기화 실패");
      return false;
    }

    if (!ready)
      return false;

    ComPtr<ID3D11RenderTargetView> view;
    if (FAILED(device->CreateRenderTargetView(back, nullptr, &view)))
      return false;

    ImGui::SetCurrentContext(ui);
    D3D11_TEXTURE2D_DESC size{};
    back->GetDesc(&size);
    auto &io = ImGui::GetIO();
    io.DisplaySize = {static_cast<float>(size.Width), static_cast<float>(size.Height)};

    const auto now = std::chrono::steady_clock::now();
    io.DeltaTime = std::clamp(std::chrono::duration<float>(now - last).count(), 0.001f, 0.1f);
    last = now;
    POINT cursor{};
    RECT client{};

    if (GetCursorPos(&cursor) && ScreenToClient(window, &cursor) && GetClientRect(window, &client) &&
        client.right && client.bottom) {
      io.AddMousePosEvent(cursor.x * io.DisplaySize.x / client.right, cursor.y * io.DisplaySize.y / client.bottom);
      CURSORINFO info{sizeof(CURSORINFO)};
      io.MouseDrawCursor = GetCursorInfo(&info) && !(info.flags & CURSOR_SHOWING);
    } else {
      io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
    }

    io.AddMouseButtonEvent(0, (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0);
    if (wheel != 0)
      io.AddMouseWheelEvent(0, wheel);
    ImGui_ImplDX11_NewFrame();
    ImGui::GetIO().UserData = this;
    ImGui::NewFrame();
    paint();

    ImGui::Render();
    // 게임의 sRGB 출력 뷰가 색을 한 번 더 밝히지 않도록 정점 색상만 선형으로 변환한다.
    if (size.Format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB || size.Format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB) {
      static const auto linear = [] {
        std::array<unsigned, 256> table{};
        for (unsigned i = 0; i < table.size(); ++i) {
          const float c = i / 255.f;
          const float v = c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
          table[i] = static_cast<unsigned>(v * 255 + 0.5f);
        }

        return table;
      }();
      for (auto *list : ImGui::GetDrawData()->CmdLists)
        for (auto &vertex : list->VtxBuffer) {
          const auto rgb = vertex.col;
          vertex.col = (rgb & 0xff000000u) | (linear[(rgb >> 16) & 255] << 16) |
                       (linear[(rgb >> 8) & 255] << 8) | linear[rgb & 255];
        }
    }

    recorder->OMSetRenderTargets(1, view.GetAddressOf(), nullptr);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    ComPtr<ID3D11CommandList> commands;
    if (FAILED(recorder->FinishCommandList(FALSE, &commands))) {
      reset();
      return false;
    }

    ComPtr<ID3D11DeviceContext> immediate;
    device->GetImmediateContext(&immediate);
    immediate->ExecuteCommandList(commands.Get(), TRUE);

    return true;
  }
};
} // namespace palette_renderer
