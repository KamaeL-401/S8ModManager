// 게임을 열지 않고 실제 그리기 경로를 소프트웨어 장치로 검사한다.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cwctype>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <vector>
#include "../third_party/imgui/imgui.h"
#include "../third_party/imgui/backends/imgui_impl_dx11.h"

namespace cheat_palette { constexpr int editor_owner = -10014; }
struct OptionsTabState { std::wstring label; };
struct OptionRowState { int action; };
struct {
  bool expanded = true, open = true;
  std::mutex text_lock;
  std::wstring query, composition, group;
  unsigned text_version = 1;
} palette;
void log_trait(const wchar_t *message) { fwprintf(stderr, L"%ls\n", message); }
void close_palette() { palette.open = false; }
#include "../src/scripting/palette_model.inl"
static long long read_archive_resource(unsigned,unsigned,void*,unsigned) { return -1; }
#include "../src/scripting/palette_renderer.inl"
#include "../src/scripting/palette_workbench.inl"

int main() {
  using Microsoft::WRL::ComPtr;
  ComPtr<ID3D11Device> device;
  ComPtr<ID3D11DeviceContext> context;
  if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0,
                              D3D11_SDK_VERSION, &device, nullptr, &context)))
    return 1;
  PaletteItem convenience;
  convenience.source = L"게임 편의";
  convenience.name = L"주점 청부 개수";
  convenience.choices = {L"기본",L"3건",L"4건",L"5건",L"6건",L"8건",L"10건"};
  palette_list.items.push_back(convenience);
  palette.group = quick_group;
  pick_palette_locked(6);
  commit_palette_locked();
  if (palette_list.pending.size() != 1 || palette_list.pending.front().value != 6) return 24;
  palette_list = {};
  palette.group.clear();
  if (!quick_setting(convenience) || palette_group(convenience) != L"내정과 생활") return 21;
  convenience.name = L"주점 청부 갱신";
  convenience.choices = {L"월별 고정",L"매번 변경"};
  if (!quick_setting(convenience) || palette_group(convenience) != L"내정과 생활") return 25;
  convenience.name = L"낚시꾼 발언 생략";
  if (quick_setting(convenience) || palette_group(convenience) != L"연출 생략") return 22;
  convenience.name = L"재야 장수 등장 알림";
  if (palette_group(convenience) != L"표시와 음악") return 23;
  convenience.owner = tavern_pin_owner;
  convenience.name = L"상인 경호";
  convenience.initials = palette_initials(convenience.name);
  convenience.choices = {L"자동",L"고정"};
  convenience.action = 580;
  palette_list.items.push_back(convenience);
  if (!palette_filtered().empty()) return 26;
  palette.group = tavern_pin_group;
  palette.query = L"ㅅㅇㄱㅎ";
  if (palette_filtered().size() != 1) return 27;
  pick_palette_locked(1);
  commit_palette_locked();
  only_tavern_pins = true;
  if (palette_filtered().size()!=1 || palette_list.pending.front().action!=580) return 28;
  pick_palette_locked(-1);
  commit_palette_locked();
  if (!palette_filtered().empty()) return 29;
  palette_list = {};
  palette.group.clear();
  palette.query.clear();
  only_tavern_pins = false;
  int id = 0;
  for (auto name : {L"원군 도착 즉시 행동", L"수비 원군 배치", L"전선 도시 무장 집중", L"주공 집중",
                    L"세력 처리 순서 순환", L"태수 등용 허용", L"보주 편집", L"병종 상성", L"무장 등급 표시", L"도시 관리"}) {
    PaletteItem item;
    item.action = ++id;
    item.owner = id == 10 ? cheat_palette::editor_owner : id > 7 ? -10013 : 1;
    item.name = name;
    item.source = id > 7 ? L"통합치트" : id == 7 ? L"모드" : L"인공지능";
    item.description = L"도착한 원군이 해당 턴부터 행동할 수 있습니다.\n공격측과 수비측 모두 적용됩니다.";
    item.initials = palette_initials(name);
    item.key = palette_fold(name);
    if (id != 10)
      item.choices = {L"꺼짐",L"켜짐"};
    palette_list.items.push_back(item);
  }
  PaletteItem launcher;
  launcher.owner = workbench_owner;
  launcher.name = L"게임 기능 확장";
  launcher.initials = palette_initials(launcher.name);
  launcher.key = palette_fold(launcher.name);
  palette_list.items.push_back(launcher);
  switch_palette_locked(false);
  palette.query = L"게임기능";
  if (palette_filtered().size() != 1 || palette_value_text(*selected_palette_item()) != L"실행") return 14;
  commit_palette_locked();
  if (!palette.expanded || !palette_list.pending.empty() || palette.group != quick_group ||
      !palette_filtered().empty()) return 15;
  palette.group = L"모드 관리";
  if (palette_filtered() != std::vector<int>{6}) return 16;
  palette.query = L"ㅇㄱㄷㅊ";
  if (palette_filtered().size() != 1) return 2;
  pick_palette_locked(1);
  if (palette_list.items.front().current != 0 || !palette_list.pending.empty()) return 3;
  palette.query.clear();
  palette.group.clear();
  palette_list.items[5].shown_at = 2;
  if (palette_filtered().size() != 10 || palette_filtered().front() != 0) return 17;
  palette.group = recent_group;
  if (palette_filtered() != std::vector<int>{5}) return 18;
  palette.group.clear();
  auto *other = ImGui::CreateContext();
  palette_renderer::Renderer renderer;
  const auto original_items = palette_list.items;
  for (UINT width : {1280u, 960u, 1600u, 3840u}) {
    palette_list.items = original_items;
    palette.group.clear();
    if (width!=1280) {
      palette.group=editor_pages[1];
      auto row=[](int action,std::wstring name,std::vector<std::wstring> choices) {
        PaletteItem item;
        item.owner=standalone_editor;
        item.source=editor_pages[1];
        item.action=action;
        item.name=name;
        item.choices=choices;
        item.description=L"기재 효과 설명";
        palette_list.items.push_back(item);
      };
      row(2,L"기재 · 저장 전",{L"다시 읽기"});
      row(4,L"대덕",{L"저장"});
      row(7,L"등급",{L"고유",L"범용",L"제약"});
      row(8,L"기본",{L"기본"});
      row(10,L"임시 저장",{L"0",L"임시"});
      row(18,L"추가 기재 활성화",{L"끔",L"켬"});
      row(19,L"목록 설명",{L"끔",L"켬"});
      palette_list.items.back().current = width==960;
      row(23,L"추가 기재 설명",{L"끔",L"켬"});
      row(1001,L"대덕",{L"선택"});
      for (int i=0;i<6;++i) row(100+i,L"효과 선택",{L"0",L"0",L"101",std::to_wstring(i)});
      if (width==1600) {
        row(13,L"기재 묶음",{L"닫기"});
        row(500,L"1   대덕 → 대덕",{L"적용"});
      }
    }
    palette.expanded = true;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = width;
    desc.Height = width * 9 / 16;
    desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
    desc.Format = width == 3840 ? DXGI_FORMAT_B8G8R8A8_UNORM_SRGB : DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> target, readback;
    if (FAILED(device->CreateTexture2D(&desc,nullptr,&target))) return 4;
    ComPtr<ID3D11RenderTargetView> view;
    if (FAILED(device->CreateRenderTargetView(target.Get(),nullptr,&view))) return 5;
    const float bg[]{0.05f,0.05f,0.05f,1};
    context->ClearRenderTargetView(view.Get(),bg);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
    for (int i = 0; i < 3; ++i)
      if (!renderer.draw(target.Get(),nullptr,0,palette_workbench::paint) ||
          ImGui::GetCurrentContext() != other) return 6;
    D3D11_PRIMITIVE_TOPOLOGY topology{};
    context->IAGetPrimitiveTopology(&topology);
    if (topology != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) return 7;
    desc.BindFlags = 0;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if (FAILED(device->CreateTexture2D(&desc,nullptr,&readback))) return 8;
    context->CopyResource(readback.Get(),target.Get());
    D3D11_MAPPED_SUBRESOURCE pixels{};
    if (FAILED(context->Map(readback.Get(),0,D3D11_MAP_READ,0,&pixels))) return 9;
    BITMAPFILEHEADER header{};
    header.bfType = 0x4d42;
    header.bfOffBits = sizeof(header) + sizeof(BITMAPINFOHEADER);
    header.bfSize = header.bfOffBits + width * desc.Height * 4;
    BITMAPINFOHEADER image{sizeof(BITMAPINFOHEADER), LONG(width), -LONG(desc.Height), 1, 32};
    std::ofstream output("palette-" + std::to_string(width) + ".bmp",std::ios::binary);
    output.write(reinterpret_cast<char*>(&header),sizeof(header));
    output.write(reinterpret_cast<char*>(&image),sizeof(image));
    int lit = 0;
    for (UINT y = 0; y < desc.Height; ++y) {
      auto *line = static_cast<char*>(pixels.pData) + pixels.RowPitch*y;
      for (UINT x = 0; x < width; ++x)
        if (static_cast<unsigned char>(line[4*x+1]) > 160) ++lit;
      output.write(line,width*4);
    }
    context->Unmap(readback.Get(),0);
    if (lit < 1000 || !output) return 10;
  }
  renderer.reset();
  palette.group.clear();
  palette_list.items = original_items;
  ImGui::SetCurrentContext(other);
  ImGui::DestroyContext(other);
  commit_palette_locked();
  if (palette_list.pending.size() != 1 || palette_list.pending.front().value != 1) return 11;
  palette.group = L"편집기";
  if (palette_filtered().size() != 1) return 12;
  commit_palette_locked();
  if (palette.open || palette_list.pending.back().owner != cheat_palette::editor_owner) return 13;
  PaletteItem action;
  action.owner = standalone_editor;
  action.action = 4;
  action.name = L"변경 적용";
  action.source = editor_pages[2];
  action.choices = {L"적용"};
  palette_list.items.push_back(action);
  palette.group = editor_pages[2];
  palette_list.selected = 0;
  if (palette_filtered().size() != 1) return 14;
  commit_palette_locked();
  if (palette_list.pending.back().owner != standalone_editor || palette_list.pending.back().action != 4) return 15;
  palette.group = editor_pages[0];
  palette_list.items.back().source = palette.group;
  if (!palette_filtered().empty()) return 16;
  puts("OK");
}
