// 명령 팔레트 (docs/design/Command_Palette.md 5·6장).
// 그리기: IDXGISwapChain::Present 에 훅을 걸어 게임 화면 안에 그린다. 종합 치트(hid.dll)도 MinHook 으로 같은 입구를
// 고치므로, 치트가 있으면 입구가 E9 로 바뀔 때까지 기다렸다가 그 위에 건다. 우리 것을 먼저 그리고 원래 함수(치트 쪽)를
// 부르므로 치트 창이 우리 위에 그려진다.
// 입력: 컨트롤+F·Esc 는 매 프레임 키 상태로 읽고, 글자는 게임 창 처리 함수에서 받는다(치트가 바꾼 뒤에 바꿔서 우리가 먼저
// 받는다). 열린 동안 게임 입력은 두 길에서 막는다: 창 메시지는 게임 스레드의 WH_GETMESSAGE 훅으로 WM_NULL 로 바꾸고,
// DirectInput 이 읽는 원시 입력은 GetRawInputData 결과를 비운다.
// 명령 팔레트는 기존 DirectWrite 화면을 유지한다. 별도 설정창만 독립 그래픽 문맥을 사용한다.

constexpr std::uint64_t palette_cheat_wait_ms = 15000; // 치트가 Present·창 처리 함수를 바꾸지 않는 판이면 이만큼 기다린다
constexpr std::uint64_t palette_retry_ms = 2000;

struct PaletteOverlay {
  void *present = nullptr; // dxgi.dll 의 Present 입구
  ui_detail::Hook hook{};
  bool installed = false, failed = false, wait_logged = false, lost_logged = false;
  bool window_wait_logged = false;
  HHOOK message_hook = nullptr;
  bool input_hooked = false;
  std::array<std::uint8_t, 5> placed{}; // 건 직후 입구 다섯 바이트: 달라지면 누가 덮어쓴 것
  std::uint64_t first_tick = 0, last_try = 0;
  std::atomic<HWND> window = nullptr; // Present 가 알려 준 게임 창
  HWND subclassed = nullptr;
  WNDPROC previous = nullptr;
  std::atomic<bool> open = false;
  std::atomic<bool> releasing = false; // 닫은 뒤 누르던 키를 뗄 때까지 게임에 넘기지 않는다
  std::mutex text_lock; // 아래 셋: 게임 창 스레드가 쓰고 그리기 스레드가 읽는다
  std::wstring query, composition, group;
  std::atomic<bool> expanded = false;
  std::atomic<int> wheel = 0;
  std::atomic<bool> escape_pressed = false;
  unsigned text_version = 1;
  bool ime_enabled = false, ime_had_context = false; // 게임 창 스레드만
} palette;

// P4: 팔레트 줄은 환경설정 탭에 올린 줄(native_options.inl)을 그대로 쓴다. 게임 틱이 그 등록을 베껴 두고(아래 줄 목록),
// 게임 창 스레드가 고르기·값 바꾸기를 하면 바꿀 값을 쌓아 두었다가 다음 틱이 환경설정에서 바꾼 것과 같은 알림으로 모드에
// 보낸다. 모드 알림은 게임 스레드에서만 보낸다.
#include "palette_model.inl"
#include "trait_list_help.inl"
#include "game_convenience.inl"

// 게임 틱: 쌓인 값 바꾸기를 모드에 알리고, 탭 등록을 다시 베낀다.
void apply_palette_changes() {
  std::vector<PaletteChange> pending;
  {
    std::lock_guard guard(palette.text_lock);
    pending.swap(palette_list.pending);
  }
  for (const auto &change : pending) {
    if (change.owner == standalone_editor) {
      if (editor_rows && game_convenience::standalone && !overlay_cheat())
        dispatch_mod_event(Event::OptionChanged,editor_rows->owner,(change.action<<16)|change.value);
      continue;
    }
    if (change.owner == tavern_pin_owner) {
      game_convenience::set_pin(static_cast<std::uint16_t>(change.action),change.value != 0);
      continue;
    }
    if (change.owner == game_convenience::owner) {
      if (change.action == game_convenience::count_action)
        game_convenience::set_count(change.value,true);
      else if (change.action == game_convenience::intelligence_action)
        game_convenience::set_intelligence_months(change.value,true);
      else
        game_convenience::apply(game_convenience::rules[change.action],change.value != 0,true);
      continue;
    }
    if (change.owner == cheat_palette::editor_owner) {
      cheat_palette::request_editor(change.action);
      continue;
    }
    if (change.owner == cheat_palette::owner) {
      cheat_palette::request(change.action, change.value);
      continue;
    }
    const auto tab = std::ranges::find_if(option_tab_order, [&](const auto *t) { return t->owner == change.owner; });
    if (tab == option_tab_order.end())
      continue;
    auto &rows = (*tab)->rows;
    const auto row = std::ranges::find_if(rows, [&](const auto &r) { return r.action == change.action; });
    if (row == rows.end() || title_only_option(**tab, *row) || change.value >= static_cast<int>(row->choices.size()) || change.value == row->current)
      continue;
    row->current = change.value; // 환경설정 화면에도 이 값으로 보인다
    dispatch_mod_event(Event::OptionChanged, change.owner, (change.action << 16) | change.value);
    if (take_mod_selection_change())
      dispatch_mod_event(Event::Configure, 0);
  }
}

void refresh_palette_items() {
  std::vector<PaletteItem> items;
  game_convenience::append(items);
  if (editor_rows && game_convenience::standalone) {
    for (auto page : editor_pages) {
      PaletteItem link;
      link.owner = standalone_editor;
      link.source = page;
      items.push_back(std::move(link));
    }
    const int page = editor_rows->rows.front().action;
    if (page>=1 && page<=3) {
      for (const auto &row : editor_rows->rows) {
        PaletteItem item;
        item.owner = standalone_editor;
        item.source = editor_pages[page-1];
        item.action = row.action;
        item.current = row.current;
        item.name = row.label;
        item.description = row.description;
        item.choices = row.choices;
        item.key = palette_fold(item.name + item.description);
        item.initials = palette_initials(item.name);
        items.push_back(std::move(item));
      }
    }
  }
  for (const auto *tab : option_tab_order)
    for (const auto &row : tab->rows) {
      if (title_only_option(*tab, row)) continue;
      PaletteItem item;
      item.owner = tab->owner;
      item.action = row.action;
      item.current = row.current;
      item.name = row.label;
      item.source = tab->label;
      item.description = row.description;
      item.choices = row.choices;
      item.key = palette_fold(item.name + item.source + row.description);
      item.initials = palette_initials(item.name);
      items.push_back(std::move(item));
    }
  PaletteItem launcher;
  launcher.owner = workbench_owner;
  launcher.name = L"게임 기능 확장";
  launcher.source = L"모드";
  launcher.description = L"별도 설정과 편집 창 열기 (Ctrl+Shift+F)";
  launcher.key = palette_fold(launcher.name + launcher.source + launcher.description);
  launcher.initials = palette_initials(launcher.name);
  items.push_back(std::move(launcher));
  if (cheat_palette::bound.load(std::memory_order_acquire)) {
    cheat_palette::Values values;
    cheat_palette::EditorFlags editors;
    {
      std::lock_guard lock(cheat_palette::state_lock);
      values = cheat_palette::latest;
      editors = cheat_palette::available_editors;
    }
    for (size_t i = 0; i < values.size(); ++i) {
      if (values[i] < 0)
        continue;
      PaletteItem item;
      item.owner = cheat_palette::owner;
      item.action = static_cast<int>(i);
      item.current = values[i];
      item.name = cheat_palette::settings[i].name;
      item.source = cheat_palette::source_name;
      item.choices = {L"꺼짐", L"켜짐"};
      item.key = palette_fold(item.name + item.source) + L"종합치트hid.dll";
      item.initials = palette_initials(item.name);
      items.push_back(std::move(item));
    }
    const auto *editor_table = cheat_palette::known_module()->layout->editor_table;
    for (size_t i = 0; i < editors.size(); ++i) {
      if (!editors[i])
        continue;
      PaletteItem item;
      item.owner = cheat_palette::editor_owner;
      item.action = static_cast<int>(i);
      item.name = editor_table[i].name;
      item.source = cheat_palette::source_name;
      item.key = palette_fold(item.name + item.source) + L"실행편집창열기종합치트hid.dll";
      item.initials = palette_initials(item.name);
      items.push_back(std::move(item));
    }
  }
  std::lock_guard guard(palette.text_lock);
  if (!palette_list.pending.empty())
    return; // 아직 알리지 않은 바꾸기가 있으면 다음 틱에 베낀다
  const auto same = [](const PaletteItem &a, const PaletteItem &b) {
    return a.owner == b.owner && a.action == b.action && a.current == b.current && a.name == b.name &&
           a.source == b.source && a.choices == b.choices && a.description == b.description;
  };
  if (std::ranges::equal(items, palette_list.items, same))
    return;
  for (auto &item : items) // 바꾼 순서는 이어 간다
    if (item.owner != standalone_editor)
    for (const auto &old : palette_list.items)
      if (old.owner == item.owner && old.action == item.action)
      {
        item.changed_at = old.changed_at;
        item.shown_at = old.shown_at;
        if (old.current == item.current && old.choices == item.choices)
          item.draft = old.draft;
      }
  palette_list.items = std::move(items);
  palette_list.selected = std::min(palette_list.selected, std::max(0, static_cast<int>(palette_list.items.size()) - 1));
  ++palette.text_version;
}

void tick_palette_list(std::uint64_t now) {
  static std::uint64_t last_refresh = 0;
  static std::once_flag initialized;
  std::call_once(initialized, game_convenience::initialize);
  apply_palette_changes();
  if (!palette.open.load(std::memory_order_acquire) && !palette_list.items.empty() && now - last_refresh < 2000)
    return;
  if (now - last_refresh < 300)
    return;
  last_refresh = now;
  refresh_palette_items();
}

void edit_palette_text(const auto &change) {
  std::lock_guard guard(palette.text_lock);
  change(palette.query, palette.composition);
  palette_list.selected = palette_list.scroll = 0; // 검색이 바뀌면 맨 윗줄부터
  drop_palette_drafts();
  for (auto &item : palette_list.items)
    item.shown_at = item.changed_at;
  ++palette.text_version;
}

using PresentFunction = HRESULT(STDMETHODCALLTYPE *)(IDXGISwapChain *, UINT, UINT);

// 팔레트를 닫을 때 누르고 있던 키(Esc, F, 컨트롤, 마우스 단추)가 게임에 늦게 들어가지 않게, 다 뗄 때까지 막는다.
bool palette_keys_released() {
  for (const int key : std::array<int, 6>{VK_ESCAPE, 'F', VK_CONTROL, VK_LBUTTON, VK_RBUTTON, VK_RETURN})
    if (GetAsyncKeyState(key) & 0x8000)
      return false;
  return true;
}

bool palette_blocks_input() {
  if (palette.open.load(std::memory_order_acquire))
    return true;
  if (!palette.releasing.load(std::memory_order_acquire))
    return false;
  if (!palette_keys_released())
    return true;
  palette.releasing.store(false, std::memory_order_release);
  return false;
}

bool palette_input_message(UINT message) {
  return (message >= WM_KEYFIRST && message <= WM_KEYLAST) || (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) ||
         (message >= WM_NCMOUSEMOVE && message <= WM_NCXBUTTONDBLCLK) ||
         (message >= WM_IME_STARTCOMPOSITION && message <= WM_IME_KEYLAST) || message == WM_IME_CHAR;
}

// 게임 마우스·키는 DirectInput 이 속에서 원시 입력(GetRawInputData)으로 읽는다(11-29 호출 수·부르는 모듈로 확인,
// DirectInput 장치 함수를 비워서는 막히지 않았다). 열린 동안 결과에서 단추·휠·키를 비운다. 움직임은 남겨 커서가 멈추지 않게 한다.
ui_detail::Hook palette_raw_input_hook{};

UINT WINAPI palette_raw_input_data(HRAWINPUT input, UINT command, LPVOID data, PUINT size, UINT header) {
  const UINT result = reinterpret_cast<decltype(&GetRawInputData)>(palette_raw_input_hook.original)(
      input, command, data, size, header);
  if (command == RID_INPUT && data && result != static_cast<UINT>(-1) && result >= sizeof(RAWINPUTHEADER) &&
      palette_blocks_input()) {
    auto *raw = static_cast<RAWINPUT *>(data);
    if (raw->header.dwType == RIM_TYPEMOUSE) {
      raw->data.mouse.usButtonFlags = 0;
      raw->data.mouse.usButtonData = 0;
    } else if (raw->header.dwType == RIM_TYPEKEYBOARD) {
      raw->data.keyboard.VKey = 0xFF;
      raw->data.keyboard.MakeCode = 0;
      raw->data.keyboard.Message = WM_NULL;
    }
  }
  return result;
}

// 열린 동안 IME 를 켜고, 닫히면 원래대로 둔다(게임이 IME 를 꺼 두었을 수 있다). 게임 창 스레드에서만 부른다.
void sync_palette_ime(HWND window) {
  if (!window)
    return;
  const bool open = palette.open.load(std::memory_order_acquire);
  if (open && !palette.ime_enabled) {
    const HIMC context = ImmGetContext(window);
    palette.ime_had_context = context != nullptr;
    if (context)
      ImmReleaseContext(window, context);
    ImmAssociateContextEx(window, nullptr, IACE_DEFAULT);
    palette.ime_enabled = true;
  } else if (!open && palette.ime_enabled) {
    if (!palette.ime_had_context)
      ImmAssociateContextEx(window, nullptr, 0);
    palette.ime_enabled = false;
    edit_palette_text([](std::wstring &, std::wstring &composition) { composition.clear(); });
  }
}

// 큐에서 꺼낸 키 메시지를 팔레트 글자로 쓴다. 게임에는 WM_NULL 로 바뀌어 가므로, 글자(WM_CHAR)와 IME 처리가 생기도록
// TranslateMessage 를 우리가 부른다.
void take_palette_composition(HWND window, LPARAM flags);

void take_palette_key(const MSG &message) {
  if (message.message == WM_MOUSEWHEEL && palette.expanded.load())
    palette.wheel.fetch_add(GET_WHEEL_DELTA_WPARAM(message.wParam), std::memory_order_relaxed);
  if (message.message == WM_KEYDOWN) {
    TranslateMessage(&message);
    switch (message.wParam) {
    case VK_ESCAPE:
      palette.escape_pressed.store(true);
      break;
    case VK_BACK:
      edit_palette_text([](std::wstring &query, std::wstring &composition) {
        if (composition.empty() && !query.empty())
          query.pop_back();
      });
      break;
    case VK_UP:
      move_palette_selection(-1);
      break;
    case VK_DOWN:
      move_palette_selection(1);
      break;
    case VK_PRIOR:
      move_palette_selection(-palette_visible_rows);
      break;
    case VK_NEXT:
      move_palette_selection(palette_visible_rows);
      break;
    case VK_LEFT:
    case VK_RIGHT: {
      std::lock_guard guard(palette.text_lock);
      pick_palette_locked(message.wParam == VK_LEFT ? -1 : 1);
      break;
    }
    case VK_RETURN:
    case VK_SPACE: {
      if (message.lParam & (1L << 30))
        break;
      std::lock_guard guard(palette.text_lock);
      commit_palette_locked();
      break;
    }
    default:
      break;
    }
  } else if (message.message == WM_IME_COMPOSITION) {
    // 다음 글자를 시작할 때 오는 확정 글자는 큐로 온다(창으로 보내지는 것만 받으면 앞 글자가 사라졌다, 11-29 녹화).
    take_palette_composition(message.hwnd, message.lParam);
  } else if (message.message == WM_IME_ENDCOMPOSITION) {
    edit_palette_text([](std::wstring &, std::wstring &composition) { composition.clear(); });
  } else if (message.message == WM_CHAR) {
    const auto ch = static_cast<wchar_t>(message.wParam);
    if (ch > 0x20 && ch != 0x7F && !(GetKeyState(VK_CONTROL) & 0x8000)) // 띄어쓰기는 Space 가 값 바꾸기라 넣지 않는다
      edit_palette_text([ch](std::wstring &query, std::wstring &) { query.push_back(ch); });
  }
}

std::wstring palette_ime_string(HIMC context, DWORD kind) {
  const LONG bytes = ImmGetCompositionStringW(context, kind, nullptr, 0);
  if (bytes <= 0)
    return {};
  std::wstring text(static_cast<std::size_t>(bytes) / sizeof(wchar_t), L'\0');
  ImmGetCompositionStringW(context, kind, text.data(), static_cast<DWORD>(bytes));
  return text;
}

// IME 조합 메시지(창으로 보내진다). 확정 글자는 검색칸에, 조합 중 글자는 밑줄로 보인다.
void take_palette_composition(HWND window, LPARAM flags) {
  const HIMC context = ImmGetContext(window);
  if (!context)
    return;
  const std::wstring result = flags & GCS_RESULTSTR ? palette_ime_string(context, GCS_RESULTSTR) : std::wstring();
  const std::wstring composing = flags & GCS_COMPSTR ? palette_ime_string(context, GCS_COMPSTR) : std::wstring();
  ImmReleaseContext(window, context);
  edit_palette_text([&](std::wstring &query, std::wstring &composition) {
    query += result;
    composition = composing;
  });
}

// 게임 스레드가 큐에서 메시지를 꺼낼 때(PM_REMOVE) 열려 있으면 키·마우스를 없앤다.
LRESULT CALLBACK palette_message_hook(int code, WPARAM wparam, LPARAM lparam) {
  if (code == HC_ACTION && wparam == PM_REMOVE) {
    auto *message = reinterpret_cast<MSG *>(lparam);
    sync_palette_ime(message->hwnd ? message->hwnd : palette.window.load());
    if (palette.open.load(std::memory_order_acquire))
      take_palette_key(*message);
    if (palette_input_message(message->message) && palette_blocks_input())
      message->message = WM_NULL;
  }
  return CallNextHookEx(nullptr, code, wparam, lparam);
}

void hook_raw_input() {
  palette.input_hooked = true;
  const HMODULE user32 = GetModuleHandleW(L"user32.dll");
  void *const target = user32 ? reinterpret_cast<void *>(GetProcAddress(user32, "GetRawInputData")) : nullptr;
  if (!target) {
    log_trait(L"명령 팔레트: GetRawInputData 없음");
    return;
  }
  const auto hook = ui_detail::create_hook(target, reinterpret_cast<void *>(&palette_raw_input_data));
  if (hook)
    palette_raw_input_hook = *hook; // 켜기 전에 원래 주소를 저장한다
  const int status = hook ? ui_detail::enable_hook(palette_raw_input_hook) : hook.error();
  if (status != 0)
    log_trait(L"명령 팔레트: 원시 입력 훅 실패 " + std::to_wstring(status));
}

void close_palette() {
  palette.escape_pressed.store(false);
  palette.wheel.store(0);
  palette.releasing.store(true, std::memory_order_release);
  palette.open.store(false, std::memory_order_release);
}

LRESULT CALLBACK palette_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
  const bool open = palette.open.load(std::memory_order_acquire);
  if (message == WM_KEYDOWN && wparam == 'F' && (GetKeyState(VK_CONTROL) & 0x8000)) {
    if (!open) {
      std::lock_guard guard(palette.text_lock);
      switch_palette_locked((GetKeyState(VK_SHIFT) & 0x8000) != 0);
      palette.open.store(true, std::memory_order_release);
    }
    return 0;
  }
  sync_palette_ime(window);
  if (open) {
    if (message == WM_IME_SETCONTEXT)
      lparam &= ~ISC_SHOWUICOMPOSITIONWINDOW; // 조합 글자는 우리가 그린다
    if (message == WM_IME_COMPOSITION) {
      take_palette_composition(window, lparam);
      return 0;
    }
    if (message == WM_IME_ENDCOMPOSITION)
      edit_palette_text([](std::wstring &, std::wstring &composition) { composition.clear(); });
    if (message == WM_KEYDOWN && wparam == VK_ESCAPE) {
      palette.escape_pressed.store(true);
      return 0;
    }
    if (message == WM_KILLFOCUS || (message == WM_ACTIVATEAPP && !wparam))
      close_palette(); // 다른 창으로 가면 닫고, 메시지는 게임에도 넘긴다
    else if (palette_input_message(message))
      return 0; // 열린 동안 키·마우스·글자는 우리 것이다(치트 단축키도 잠시 막힌다)
  }
  return CallWindowProcW(palette.previous, window, message, wparam, lparam);
}

// 열렸다는 표시: 화면 위쪽 가운데 네모. ClearView 는 파이프라인 상태를 건드리지 않아 게임·치트 그리기에 영향이 없다.
void draw_palette_box(IDXGISwapChain *chain) {
  Microsoft::WRL::ComPtr<ID3D11Texture2D> back;
  if (FAILED(chain->GetBuffer(0, IID_PPV_ARGS(&back))))
    return;
  Microsoft::WRL::ComPtr<ID3D11Device> device;
  back->GetDevice(&device);
  Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
  device->GetImmediateContext(&context);
  Microsoft::WRL::ComPtr<ID3D11DeviceContext1> context1;
  if (FAILED(context.As(&context1)))
    return;
  Microsoft::WRL::ComPtr<ID3D11RenderTargetView> view;
  if (FAILED(device->CreateRenderTargetView(back.Get(), nullptr, &view)))
    return;
  D3D11_TEXTURE2D_DESC desc{};
  back->GetDesc(&desc);
  const LONG width = static_cast<LONG>(desc.Width), height = static_cast<LONG>(desc.Height);
  const D3D11_RECT box{width * 3 / 10, height / 10, width * 7 / 10, height / 10 + height / 12};
  constexpr float color[4]{0.08f, 0.08f, 0.10f, 1.0f};
  context1->ClearView(view.Get(), color, &box, 1);
}

// 컨트롤+F·Esc 는 매 프레임 키 상태로도 읽는다. 게임이 막 떴을 때는 창이 맨 앞인데도 키보드 초점이 없어 창 메시지가
// 오지 않는다(알트탭으로 초점을 되찾아야 온다). 게임 창이 맨 앞일 때만 본다.
void poll_palette_keys() {
  static bool f_was_down = false, escape_was_down = false;
  DWORD owner = 0;
  GetWindowThreadProcessId(GetForegroundWindow(), &owner);
  if (owner != GetCurrentProcessId()) {
    f_was_down = escape_was_down = false;
    return;
  }
  const bool f_down = (GetAsyncKeyState('F') & 0x8000) && (GetAsyncKeyState(VK_CONTROL) & 0x8000);
  const bool escape_down = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
  if (f_down && !f_was_down) {
    // 이미 열려 있으면 검색칸을 비운다. 새로 열 때도 같은 길로 줄 순서를 최근 바꾼 것 위로 다시 맞춘다.
    std::lock_guard guard(palette.text_lock);
    switch_palette_locked((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
    for (auto &item : palette_list.items)
      item.shown_at = item.changed_at;
    palette.open.store(true, std::memory_order_release);
  }
  // 교류 화면에서 닫기 키가 퇴장으로 이어지지 않도록 키를 뗀 프레임까지 입력을 받는다.
  if (escape_down && !escape_was_down && palette.open.load(std::memory_order_acquire))
    palette.escape_pressed.store(true);
  if (!escape_down && palette.escape_pressed.exchange(false))
    close_palette();
  f_was_down = f_down;
  escape_was_down = escape_down;
}

// 검색칸 그리기 자원. 그리기 스레드만 쓴다.
struct PaletteCanvas {
  Microsoft::WRL::ComPtr<ID2D1Factory> d2d;
  Microsoft::WRL::ComPtr<IDWriteFactory> write;
  Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> target;
  Microsoft::WRL::ComPtr<IDWriteTextFormat> format, note_format; // small 은 윈도우 머리 파일의 매크로
  Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
  ID3D11Device *device = nullptr; // 바뀌었는지 비교만 한다
  HDC dc = nullptr;
  HBITMAP bitmap = nullptr;
  std::uint32_t *pixels = nullptr;
  LONG width = 0, height = 0, line = 0, used_height = 0; // height: 가장 긴 모양(줄 11개), used_height: 이번에 그린 만큼
  DXGI_FORMAT pixel_format = DXGI_FORMAT_UNKNOWN;
  unsigned drawn_version = 0;
  bool broken = false;
} palette_canvas;

bool palette_copyable_format(DXGI_FORMAT format) {
  return format == DXGI_FORMAT_B8G8R8A8_UNORM || format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB ||
         format == DXGI_FORMAT_R8G8B8A8_UNORM || format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
}

void release_palette_bitmap() {
  auto &canvas = palette_canvas;
  canvas.texture.Reset();
  canvas.format.Reset();
  canvas.note_format.Reset();
  if (canvas.bitmap)
    DeleteObject(canvas.bitmap);
  canvas.bitmap = nullptr;
  canvas.pixels = nullptr;
}

// 크기·형식·장치가 바뀌면 DIB 와 텍스처를 다시 만든다.
constexpr int palette_max_lines = 3 + palette_visible_rows; // 검색칸·줄 8·설명·안내

bool prepare_palette_canvas(ID3D11Device *device, LONG width, LONG line, DXGI_FORMAT format) {
  const LONG height = line * palette_max_lines;
  auto &canvas = palette_canvas;
  if (!canvas.d2d) {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, canvas.d2d.GetAddressOf())) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown **>(canvas.write.GetAddressOf()))))
      return false;
    const auto properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
    if (FAILED(canvas.d2d->CreateDCRenderTarget(&properties, canvas.target.GetAddressOf())))
      return false;
    canvas.dc = CreateCompatibleDC(nullptr);
  }
  if (canvas.texture && canvas.device == device && canvas.width == width && canvas.line == line &&
      canvas.pixel_format == format)
    return true;
  release_palette_bitmap();
  BITMAPINFO info{};
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = width;
  info.bmiHeader.biHeight = -height; // 위에서 아래로
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;
  void *bits = nullptr;
  canvas.bitmap = CreateDIBSection(canvas.dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
  if (!canvas.bitmap)
    return false;
  SelectObject(canvas.dc, canvas.bitmap);
  canvas.pixels = static_cast<std::uint32_t *>(bits);
  D3D11_TEXTURE2D_DESC desc{};
  desc.Width = static_cast<UINT>(width);
  desc.Height = static_cast<UINT>(height);
  desc.MipLevels = 1;
  desc.ArraySize = 1;
  desc.Format = format;
  desc.SampleDesc.Count = 1;
  desc.Usage = D3D11_USAGE_DEFAULT;
  if (FAILED(device->CreateTexture2D(&desc, nullptr, canvas.texture.GetAddressOf())) ||
      FAILED(canvas.write->CreateTextFormat(L"Malgun Gothic", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                            static_cast<float>(line) * 0.48f, L"ko-kr",
                                            canvas.format.GetAddressOf())) ||
      FAILED(canvas.write->CreateTextFormat(L"Malgun Gothic", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                            static_cast<float>(line) * 0.38f, L"ko-kr",
                                            canvas.note_format.GetAddressOf()))) {
    release_palette_bitmap();
    return false;
  }
  for (auto *format : {canvas.format.Get(), canvas.note_format.Get()}) {
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
  }
  canvas.device = device;
  canvas.width = width;
  canvas.height = height;
  canvas.line = line;
  canvas.pixel_format = format;
  canvas.drawn_version = 0;
  return true;
}

// 한 줄 글. align 은 칸 안 가로 맞춤.
void palette_text(std::wstring_view text, IDWriteTextFormat *format, D2D1_RECT_F box, ID2D1Brush *ink,
                  DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
  auto &canvas = palette_canvas;
  Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
  canvas.write->CreateTextLayout(text.data(), static_cast<UINT32>(text.size()), format, box.right - box.left,
                                 box.bottom - box.top, layout.GetAddressOf());
  if (!layout)
    return;
  layout->SetTextAlignment(align);
  DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
  layout->SetTrimming(&trimming, nullptr);
  canvas.target->DrawTextLayout(D2D1::Point2F(box.left, box.top), layout.Get(), ink);
}

// 검색칸(확정 글자 + 밑줄 친 조합 글자 + 커서), 걸러진 줄(최대 8), 고른 줄 설명, 조작 안내. 바뀔 때만 다시 그린다.
void paint_palette_text(ID3D11DeviceContext *context) {
  auto &canvas = palette_canvas;
  std::wstring query, composition;
  std::vector<PaletteItem> rows;
  int selected = 0, total = 0;
  unsigned version = 0;
  {
    std::lock_guard guard(palette.text_lock);
    version = palette.text_version;
    if (version == canvas.drawn_version)
      return;
    query = palette.query;
    composition = palette.composition;
    const auto found = palette_filtered();
    total = static_cast<int>(found.size());
    auto &list = palette_list;
    list.selected = std::clamp(list.selected, 0, std::max(0, total - 1));
    list.scroll = std::clamp(list.scroll, std::max(0, list.selected - palette_visible_rows + 1), list.selected);
    selected = list.selected - list.scroll;
    for (int i = list.scroll; i < total && i < list.scroll + palette_visible_rows; ++i)
      rows.push_back(list.items[static_cast<std::size_t>(found[static_cast<std::size_t>(i)])]);
  }
  const float line = static_cast<float>(canvas.line), width = static_cast<float>(canvas.width);
  const float pad = line * 0.3f;
  const RECT bounds{0, 0, canvas.width, canvas.height};
  if (FAILED(canvas.target->BindDC(canvas.dc, &bounds)))
    return;
  Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> ink, dim, frame, mark, pick;
  canvas.target->BeginDraw();
  canvas.target->Clear(D2D1::ColorF(0.08f, 0.08f, 0.10f));
  canvas.target->CreateSolidColorBrush(D2D1::ColorF(0.95f, 0.95f, 0.95f), ink.GetAddressOf());
  canvas.target->CreateSolidColorBrush(D2D1::ColorF(0.55f, 0.55f, 0.6f), dim.GetAddressOf());
  canvas.target->CreateSolidColorBrush(D2D1::ColorF(0.35f, 0.35f, 0.42f), frame.GetAddressOf());
  canvas.target->CreateSolidColorBrush(D2D1::ColorF(0.20f, 0.24f, 0.34f), mark.GetAddressOf());
  canvas.target->CreateSolidColorBrush(D2D1::ColorF(0.98f, 0.80f, 0.35f), pick.GetAddressOf());

  // 검색칸
  const bool empty = query.empty() && composition.empty();
  const std::wstring text = empty ? std::wstring(L"기능 이름으로 찾기") : query + composition;
  Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
  canvas.write->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), canvas.format.Get(), width - pad * 2,
                                 line, layout.GetAddressOf());
  if (layout) {
    if (!empty && !composition.empty())
      layout->SetUnderline(TRUE, {static_cast<UINT32>(query.size()), static_cast<UINT32>(composition.size())});
    canvas.target->DrawTextLayout(D2D1::Point2F(pad, 0), layout.Get(), empty ? dim.Get() : ink.Get());
    if (!empty) { // 커서: 글 끝
      float x = 0, y = 0;
      DWRITE_HIT_TEST_METRICS hit{};
      layout->HitTestTextPosition(static_cast<UINT32>(text.size()), FALSE, &x, &y, &hit);
      canvas.target->DrawLine(D2D1::Point2F(pad + x + 1, hit.top), D2D1::Point2F(pad + x + 1, hit.top + hit.height),
                              ink.Get());
    }
  }
  canvas.target->DrawLine(D2D1::Point2F(0, line), D2D1::Point2F(width, line), frame.Get());

  // 줄: 이름 · 출처 · 값
  float top = line;
  if (rows.empty())
    palette_text(L"찾는 기능이 없습니다", canvas.format.Get(), D2D1::RectF(pad, top, width - pad, top + line), dim.Get());
  for (int i = 0; i < static_cast<int>(rows.size()); ++i, top += line) {
    const auto &row = rows[static_cast<std::size_t>(i)];
    if (i == selected)
      canvas.target->FillRectangle(D2D1::RectF(1, top, width - 1, top + line), mark.Get());
    palette_text(row.name, canvas.format.Get(), D2D1::RectF(pad, top, width * 0.5f, top + line), ink.Get());
    palette_text(row.source, canvas.note_format.Get(), D2D1::RectF(width * 0.5f, top, width * 0.7f, top + line), dim.Get());
    palette_text(palette_value_text(row), canvas.format.Get(), D2D1::RectF(width * 0.7f, top, width - pad, top + line),
                 row.draft >= 0 ? pick.Get() : ink.Get(), DWRITE_TEXT_ALIGNMENT_TRAILING); // 고르기만 한 값은 노랗게
  }
  if (rows.empty())
    top += line;
  else if (const auto &note = rows[static_cast<std::size_t>(selected)].description; !note.empty()) {
    palette_text(note.substr(0, note.find(L'\n')), canvas.note_format.Get(), D2D1::RectF(pad, top, width - pad, top + line), dim.Get());
    top += line;
  }
  canvas.target->DrawLine(D2D1::Point2F(0, top), D2D1::Point2F(width, top), frame.Get());
  const bool launch = !rows.empty() && (rows[static_cast<std::size_t>(selected)].owner == cheat_palette::editor_owner ||
                                        rows[static_cast<std::size_t>(selected)].owner == workbench_owner);
  const std::wstring hint = std::wstring(launch ? L"↑↓ 줄 · Enter/Space 편집창 열기 · Esc 닫기" :
                                                 L"↑↓ 줄 · ←→ 값 고르기 · Enter/Space 적용 · Esc 닫기") +
                            (total > palette_visible_rows ? L"   (" + std::to_wstring(total) + L"개)" : std::wstring());
  palette_text(hint, canvas.note_format.Get(), D2D1::RectF(pad, top, width - pad, top + line), dim.Get());
  canvas.used_height = static_cast<LONG>(top + line);
  canvas.target->DrawRectangle(D2D1::RectF(0.5f, 0.5f, width - 0.5f, top + line - 0.5f), frame.Get());
  if (FAILED(canvas.target->EndDraw()))
    return;
  GdiFlush();
  const std::size_t count = static_cast<std::size_t>(canvas.width) * canvas.height;
  const bool swap = canvas.pixel_format == DXGI_FORMAT_R8G8B8A8_UNORM ||
                    canvas.pixel_format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
  for (std::size_t i = 0; i < count; ++i) {
    const std::uint32_t pixel = canvas.pixels[i];
    canvas.pixels[i] = 0xFF000000u | (swap ? ((pixel & 0xFF) << 16) | (pixel & 0xFF00) | ((pixel >> 16) & 0xFF)
                                           : (pixel & 0xFFFFFF));
  }
  context->UpdateSubresource(canvas.texture.Get(), 0, nullptr, canvas.pixels, static_cast<UINT>(canvas.width) * 4, 0);
  canvas.drawn_version = version;
}

void draw_palette(IDXGISwapChain *chain) {
  auto &canvas = palette_canvas;
  Microsoft::WRL::ComPtr<ID3D11Texture2D> back;
  if (canvas.broken || FAILED(chain->GetBuffer(0, IID_PPV_ARGS(&back)))) {
    draw_palette_box(chain);
    return;
  }
  D3D11_TEXTURE2D_DESC desc{};
  back->GetDesc(&desc);
  Microsoft::WRL::ComPtr<ID3D11Device> device;
  back->GetDevice(&device);
  Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
  device->GetImmediateContext(&context);
  const LONG width = static_cast<LONG>(desc.Width) * 4 / 10;
  const LONG line = std::max<LONG>(static_cast<LONG>(desc.Height) / 24, 28);
  if (desc.SampleDesc.Count != 1 || !palette_copyable_format(desc.Format) ||
      line * palette_max_lines + static_cast<LONG>(desc.Height) / 10 > static_cast<LONG>(desc.Height) ||
      !prepare_palette_canvas(device.Get(), width, line, desc.Format)) {
    canvas.broken = true;
    log_trait(L"명령 팔레트: 글자 그리기를 못 해 네모로 대신함 (형식 " + std::to_wstring(desc.Format) + L")");
    draw_palette_box(chain);
    return;
  }
  paint_palette_text(context.Get());
  const D3D11_BOX used{0, 0, 0, static_cast<UINT>(canvas.width), static_cast<UINT>(canvas.used_height), 1};
  context->CopySubresourceRegion(back.Get(), 0, desc.Width * 3 / 10, desc.Height / 10, 0, canvas.texture.Get(), 0,
                                 &used);
}

#include "palette_renderer.inl"
#include "palette_workbench.inl"

void paint_workbench_and_notices() {
  if (palette.open.load() && palette.expanded.load()) {
    palette_workbench::paint();
  } else {
    ImGui::GetIO().MouseDrawCursor = false;
    const auto size = ImGui::GetIO().DisplaySize;
    palette_workbench::theme(std::clamp(std::min(size.x/1280.f,size.y/800.f),.65f,2.45f));
  }
  if (!palette.open.load() && trait_help::until.load()>GetTickCount64()) {
    std::lock_guard lock(trait_help::guard);
    if (!trait_help::description.empty()) {
      const auto size=ImGui::GetIO().DisplaySize;
      auto p=trait_help::position;
      ImGui::SetNextWindowPos({p.x*size.x+12,p.y*size.y+(p.y>.7f ? -12 : 24)},ImGuiCond_Always,
                              {p.x>.65f ? 1.f : 0.f,p.y>.7f ? 1.f : 0.f});
      if (ImGui::Begin("##trait-help",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoInputs|
                       ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoFocusOnAppearing)) {
        ImGui::TextColored(palette_workbench::cyan,"%s",palette_workbench::label(trait_help::caption).c_str());
        ImGui::PushTextWrapPos(size.x*.32f);
        ImGui::TextUnformatted(palette_workbench::label(trait_help::description).c_str());
        ImGui::PopTextWrapPos();
      }
      ImGui::End();
    }
  }
  if (!officer_notice_visible.load()) return;
  const auto now = GetTickCount64();
  std::vector<std::wstring> lines;
  {
    std::lock_guard lock(officer_notice_lock);
    std::erase_if(officer_notices,[&](const OfficerNotice &notice) {
      return notice.until <= now || !(notice.ronin ? watch_ronin : watch_officers).load();
    });
    if (officer_notices.empty()) {
      officer_notice_visible.store(false);
      return;
    }
    for (const auto &notice : officer_notices) {
      if (lines.size() == 5) {
        lines.push_back(std::format(L"외 {}명",officer_notices.size()-5));
        break;
      }
      lines.push_back(notice.text);
    }
  }
  const auto size = ImGui::GetIO().DisplaySize;
  ImGui::SetNextWindowPos({size.x*.98f,size.y*.16f},ImGuiCond_Always,{1,0});
  ImGui::SetNextWindowBgAlpha(.92f);
  if (ImGui::Begin("##officer-notices",nullptr,ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoDecoration |
                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_AlwaysAutoResize))
    for (const auto &line : lines)
      ImGui::TextUnformatted(palette_workbench::label(line).c_str());
  ImGui::End();
}

HRESULT STDMETHODCALLTYPE palette_present(IDXGISwapChain *chain, UINT interval, UINT flags) {
  poll_palette_keys();
  static std::atomic<bool> was_open = false;
  const bool open = palette.open.load(std::memory_order_acquire);
  if (!was_open.exchange(open) && open)
    cheat_palette::scan();
  if (!palette.window.load(std::memory_order_acquire)) {
    DXGI_SWAP_CHAIN_DESC desc{};
    if (SUCCEEDED(chain->GetDesc(&desc)))
      palette.window.store(desc.OutputWindow, std::memory_order_release);
  }
  if ((open || officer_notice_visible.load() || trait_help::until.load()>GetTickCount64()) && !(flags & DXGI_PRESENT_TEST)) {
    static palette_renderer::Renderer renderer;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> back;
    if (open && !palette.expanded.load()) {
      draw_palette(chain);
    } else if (FAILED(chain->GetBuffer(0, IID_PPV_ARGS(&back))) ||
               !renderer.draw(back.Get(), palette.window.load(), palette.wheel.exchange(0) / float(WHEEL_DELTA),
                              paint_workbench_and_notices)) {
      if (open) close_palette();
    }
  }
  pungun_atlas::present(chain);
  kick_map_prepare(chain);
  auto *previous_chain = std::exchange(cheat_palette::present_chain, chain);
  const auto result = reinterpret_cast<PresentFunction>(palette.hook.original)(chain, interval, flags);
  cheat_palette::present_chain = previous_chain;
  return result;
}

// 치트와 같은 방법: 숨은 창에 가짜 장치를 만들어 스왑체인 표의 8번(Present)을 읽는다.
void *find_present() {
  const HMODULE d3d11 = LoadLibraryW(L"d3d11.dll");
  const auto create = d3d11 ? reinterpret_cast<decltype(&D3D11CreateDeviceAndSwapChain)>(
                                  GetProcAddress(d3d11, "D3D11CreateDeviceAndSwapChain"))
                            : nullptr;
  if (!create)
    return nullptr;
  const HWND window = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 8, 8, nullptr, nullptr, nullptr, nullptr);
  if (!window)
    return nullptr;
  DXGI_SWAP_CHAIN_DESC desc{};
  desc.BufferDesc = {8, 8, {0, 1}, DXGI_FORMAT_R8G8B8A8_UNORM};
  desc.SampleDesc.Count = 1;
  desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  desc.BufferCount = 1;
  desc.OutputWindow = window;
  desc.Windowed = TRUE;
  Microsoft::WRL::ComPtr<IDXGISwapChain> chain;
  Microsoft::WRL::ComPtr<ID3D11Device> device;
  void *present = nullptr;
  if (SUCCEEDED(create(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &desc, &chain,
                       &device, nullptr, nullptr)))
    present = (*reinterpret_cast<void ***>(chain.Get()))[8];
  chain.Reset();
  device.Reset();
  DestroyWindow(window);
  return present;
}

// 게임 창 처리 함수를 바꾼다. 치트가 있으면 치트가 먼저 바꿀 때까지 기다린다(우리가 메시지를 먼저 받도록).
void subclass_palette_window(std::uint64_t now) {
  const HWND window = palette.window.load(std::memory_order_acquire);
  if (!window || palette.subclassed == window)
    return;
  const auto current = reinterpret_cast<void *>(GetWindowLongPtrW(window, GWLP_WNDPROC));
  HMODULE owner = nullptr;
  GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                     static_cast<LPCWSTR>(current), &owner);
  const HMODULE cheat = overlay_cheat();
  if ((!cheat || owner != cheat) && now - palette.first_tick < palette_cheat_wait_ms && overlay_cheat_present()) {
    if (!palette.window_wait_logged)
      log_trait(L"명령 팔레트: 통합 치트가 창 처리 함수를 먼저 바꾸도록 기다림");
    palette.window_wait_logged = true;
    return;
  }
  // 이전 처리 함수를 바꾸기 전에 둔다: 바꾸는 순간 메시지가 우리 함수로 올 수 있다.
  palette.previous = reinterpret_cast<WNDPROC>(current);
  SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&palette_window_proc));
  palette.subclassed = window;
  if (!palette.message_hook)
    palette.message_hook = SetWindowsHookExW(WH_GETMESSAGE, &palette_message_hook, nullptr,
                                             GetWindowThreadProcessId(window, nullptr));
  if (!palette.message_hook)
    log_trait(L"명령 팔레트: 메시지 훅 연결 실패");
  log_trait(cheat && owner == cheat ? L"명령 팔레트: 통합 치트 창 처리 함수 앞에 연결" : L"명령 팔레트: 창 처리 함수 연결");
}

void tick_palette_overlay() {
  if (palette.failed)
    return;
  const auto now = GetTickCount64();
  if (palette.installed) {
    // 치트가 자기 훅을 떼면 원래 바이트가 우리 점프를 덮는다. 다시 걸면 MinHook 이 치트 바이트를 되쓰므로 알리기만 한다.
    if (!palette.lost_logged && std::memcmp(palette.present, palette.placed.data(), palette.placed.size()) != 0) {
      palette.lost_logged = true;
      log_trait(L"명령 팔레트: Present 훅이 덮어써짐");
    }
    if (!palette.input_hooked)
      hook_raw_input();
    tick_palette_list(now);
    subclass_palette_window(now);
    return;
  }
  if (now - palette.last_try < palette_retry_ms)
    return;
  palette.last_try = now;
  if (!palette.first_tick)
    palette.first_tick = now;
  if (!palette.present && !(palette.present = find_present())) {
    palette.failed = true;
    log_trait(L"명령 팔레트: Present 주소를 얻지 못함");
    return;
  }
  const auto head = static_cast<const std::uint8_t *>(palette.present);
  const bool cheat = overlay_cheat() != nullptr;
  const bool on_cheat = cheat && head[0] == 0xE9;
  if (!on_cheat && now - palette.first_tick < palette_cheat_wait_ms && overlay_cheat_present()) {
    if (!palette.wait_logged)
      log_trait(L"명령 팔레트: 통합 치트가 Present 를 먼저 걸도록 기다림");
    palette.wait_logged = true;
    return;
  }
  palette.installed = true;
  // 원래 함수 주소를 켜기 전에 둔다: 켜는 순간 그리기 스레드가 우리 함수를 부를 수 있다.
  const auto hook = ui_detail::create_hook(palette.present, reinterpret_cast<void *>(&palette_present));
  if (hook)
    palette.hook = *hook;
  if (!hook || ui_detail::enable_hook(palette.hook) != 0) {
    palette.failed = true;
    log_trait(L"명령 팔레트: Present 연결 실패");
    return;
  }
  std::memcpy(palette.placed.data(), palette.present, palette.placed.size());
  log_trait(on_cheat ? L"명령 팔레트: 통합 치트 Present 위에 얹음" : L"명령 팔레트: Present 연결");
}
