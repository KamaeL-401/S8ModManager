// 명령 팔레트 (docs/design/Command_Palette.md 5·6장).
// 그리기: IDXGISwapChain::Present 에 훅을 걸어 게임 화면 안에 그린다. 종합 치트(hid.dll)도 MinHook 으로 같은 입구를
// 고치므로, 치트가 있으면 입구가 E9 로 바뀔 때까지 기다렸다가 그 위에 건다. 우리 것을 먼저 그리고 원래 함수(치트 쪽)를
// 부르므로 치트 창이 우리 위에 그려진다.
// 입력: 컨트롤+F·Esc 는 매 프레임 키 상태로 읽고, 글자는 게임 창 처리 함수에서 받는다(치트가 바꾼 뒤에 바꿔서 우리가 먼저
// 받는다). 열린 동안 게임 입력은 두 길에서 막는다: 창 메시지는 게임 스레드의 WH_GETMESSAGE 훅으로 WM_NULL 로 바꾸고,
// DirectInput 이 읽는 원시 입력은 GetRawInputData 결과를 비운다.
// 글자(P3): 게임 창 스레드가 받은 글자·IME 조합을 모아 두고, 그리기 스레드가 DirectWrite 로 DIB 에 그려
// 백버퍼로 복사한다(CopySubresourceRegion 이라 게임 파이프라인 상태를 건드리지 않는다).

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
  std::wstring query, composition;
  unsigned text_version = 1;
  bool ime_enabled = false, ime_had_context = false; // 게임 창 스레드만
} palette;

// P4: 팔레트 줄은 환경설정 탭에 올린 줄(native_options.inl)을 그대로 쓴다. 게임 틱이 그 등록을 베껴 두고(아래 줄 목록),
// 게임 창 스레드가 고르기·값 바꾸기를 하면 바꿀 값을 쌓아 두었다가 다음 틱이 환경설정에서 바꾼 것과 같은 알림으로 모드에
// 보낸다. 모드 알림은 게임 스레드에서만 보낸다.
struct PaletteItem {
  int owner = 0, action = 0, current = 0;
  int draft = -1; // ←→ 로 고른 값(-1 은 없음). Enter/Space 를 눌러야 적용한다
  std::wstring name, source, description;
  std::vector<std::wstring> choices;
  std::wstring key, initials; // 찾기용: 띄어쓰기를 뺀 이름·출처·설명, 이름 초성
  std::uint64_t changed_at = 0; // 팔레트에서 바꾼 순서(빈 검색칸에서 최근 것이 위로)
  // 줄 순서에 쓰는 값. 열 때와 검색이 바뀔 때만 changed_at 을 옮긴다: 열린 채 적용한 줄이 위로 뛰면 고른 자리가
  // 다른 줄을 가리켜 잘못 바꾸게 된다.
  std::uint64_t shown_at = 0;
};

struct PaletteChange {
  int owner = 0, action = 0, value = 0;
};

struct PaletteList {
  std::vector<PaletteItem> items; // 아래 모두 palette.text_lock 으로 지킨다
  std::vector<PaletteChange> pending;
  int selected = 0, scroll = 0;
  std::uint64_t change_count = 0;
} palette_list;

constexpr int palette_visible_rows = 8;

// TitleSettings.TravelQuality는 시작 화면에서만 바꾼다.
bool title_only_option(const OptionsTabState &tab, const OptionRowState &row) {
  return tab.label == L"풍운" && row.action == 0x7FFF;
}

std::wstring palette_fold(std::wstring_view text) {
  std::wstring folded;
  for (const wchar_t ch : text)
    if (!std::iswspace(ch))
      folded.push_back(static_cast<wchar_t>(std::towlower(ch)));
  return folded;
}

// 한글 음절의 첫소리(ㄱ~ㅎ, 호환 자모). 음절이 아니면 그 글자 그대로.
std::wstring palette_initials(std::wstring_view text) {
  static constexpr std::array<wchar_t, 19> leads{L'ㄱ', L'ㄲ', L'ㄴ', L'ㄷ', L'ㄸ', L'ㄹ', L'ㅁ', L'ㅂ', L'ㅃ', L'ㅅ',
                                                 L'ㅆ', L'ㅇ', L'ㅈ', L'ㅉ', L'ㅊ', L'ㅋ', L'ㅌ', L'ㅍ', L'ㅎ'};
  std::wstring result;
  for (const wchar_t ch : palette_fold(text))
    result.push_back(ch >= 0xAC00 && ch <= 0xD7A3 ? leads[(ch - 0xAC00) / 588] : ch);
  return result;
}

bool palette_is_initial(wchar_t ch) { return ch >= 0x3131 && ch <= 0x314E; }

bool palette_matches(const PaletteItem &item, const std::wstring &query) {
  if (query.empty())
    return true;
  if (item.key.find(query) != std::wstring::npos)
    return true;
  return std::ranges::all_of(query, palette_is_initial) && item.initials.find(query) != std::wstring::npos;
}

// 걸러진 줄 번호. 검색칸이 비면 팔레트에서 최근에 바꾼 줄이 위, 나머지는 등록 순서. text_lock 안에서 부른다.
std::vector<int> palette_filtered() {
  const std::wstring query = palette_fold(palette.query + palette.composition);
  std::vector<int> found;
  for (int i = 0; i < static_cast<int>(palette_list.items.size()); ++i)
    if (palette_matches(palette_list.items[static_cast<std::size_t>(i)], query))
      found.push_back(i);
  if (query.empty())
    std::ranges::stable_sort(found, std::greater{}, [](int i) {
      return palette_list.items[static_cast<std::size_t>(i)].shown_at;
    });
  return found;
}

// 고른 줄. text_lock 안에서 부른다.
PaletteItem *selected_palette_item() {
  const auto found = palette_filtered();
  if (palette_list.selected < 0 || palette_list.selected >= static_cast<int>(found.size()))
    return nullptr;
  return &palette_list.items[static_cast<std::size_t>(found[static_cast<std::size_t>(palette_list.selected)])];
}

void drop_palette_drafts() {
  for (auto &item : palette_list.items)
    item.draft = -1;
}

// ←→: 고른 줄의 값을 고르기만 한다(적용은 Enter/Space). 게임 창 스레드에서 부른다.
void pick_palette_value(int step) {
  std::lock_guard guard(palette.text_lock);
  auto *item = selected_palette_item();
  if (!item || item->choices.size() < 2)
    return;
  const int from = item->draft >= 0 ? item->draft : item->current;
  const int value = std::clamp(from + step, 0, static_cast<int>(item->choices.size()) - 1);
  item->draft = value == item->current ? -1 : value;
  ++palette.text_version;
}

void close_palette();

// Enter/Space confirms a setting or opens the selected editor.
void commit_palette_value() {
  std::lock_guard guard(palette.text_lock);
  auto *item = selected_palette_item();
  if (!item)
    return;
  if (item->owner == cheat_palette::editor_owner) {
    close_palette(); // Give the editor the next input after the launch key is released.
  } else {
    if (item->draft < 0 || item->draft == item->current)
      return;
    item->current = item->draft;
    item->draft = -1;
  }
  item->changed_at = ++palette_list.change_count;
  palette_list.pending.push_back({item->owner, item->action, item->current});
  ++palette.text_version;
}

void move_palette_selection(int step) {
  std::lock_guard guard(palette.text_lock);
  const int count = static_cast<int>(palette_filtered().size());
  if (count == 0)
    return;
  auto &selected = palette_list.selected;
  const int moved = std::clamp(selected + step, 0, count - 1);
  if (moved != selected)
    drop_palette_drafts(); // 다른 줄로 가면 적용하지 않은 값은 버린다
  selected = moved;
  palette_list.scroll = std::clamp(palette_list.scroll, std::max(0, selected - palette_visible_rows + 1), selected);
  ++palette.text_version;
}

// 게임 틱: 쌓인 값 바꾸기를 모드에 알리고, 탭 등록을 다시 베낀다.
void apply_palette_changes() {
  std::vector<PaletteChange> pending;
  {
    std::lock_guard guard(palette.text_lock);
    pending.swap(palette_list.pending);
  }
  for (const auto &change : pending) {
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
  for (const auto *tab : option_tab_order)
    for (const auto &row : tab->rows) {
      if (title_only_option(*tab, row)) continue;
      PaletteItem item;
      item.owner = tab->owner;
      item.action = row.action;
      item.current = row.current;
      item.name = row.label;
      item.source = tab->label;
      item.description = row.description.substr(0, row.description.find(L'\n')); // 한 줄만 보인다
      item.choices = row.choices;
      item.key = palette_fold(item.name + item.source + row.description);
      item.initials = palette_initials(item.name);
      items.push_back(std::move(item));
    }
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
    for (const auto &old : palette_list.items)
      if (old.owner == item.owner && old.action == item.action)
      {
        item.changed_at = old.changed_at;
        item.shown_at = old.shown_at;
      }
  palette_list.items = std::move(items);
  palette_list.selected = std::min(palette_list.selected, std::max(0, static_cast<int>(palette_list.items.size()) - 1));
  ++palette.text_version;
}

void tick_palette_list(std::uint64_t now) {
  static std::uint64_t last_refresh = 0;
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
  if (message.message == WM_KEYDOWN) {
    TranslateMessage(&message);
    switch (message.wParam) {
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
      pick_palette_value(-1);
      break;
    case VK_RIGHT:
      pick_palette_value(1);
      break;
    case VK_RETURN:
    case VK_SPACE:
      commit_palette_value();
      break;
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
  palette.releasing.store(true, std::memory_order_release);
  palette.open.store(false, std::memory_order_release);
}

LRESULT CALLBACK palette_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
  const bool open = palette.open.load(std::memory_order_acquire);
  if (message == WM_KEYDOWN && wparam == 'F' && (GetKeyState(VK_CONTROL) & 0x8000)) {
    if (!open)
      palette.open.store(true, std::memory_order_release);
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
      close_palette();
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
    const bool was_open = palette.open.exchange(true, std::memory_order_acq_rel);
    edit_palette_text([was_open](std::wstring &query, std::wstring &composition) {
      if (was_open) {
        query.clear();
        composition.clear();
      }
    });
  }
  if (escape_down && !escape_was_down && palette.open.load(std::memory_order_acquire))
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

std::wstring palette_value_text(const PaletteItem &item) {
  if (item.owner == cheat_palette::editor_owner)
    return L"실행";
  const auto &value = item.choices[static_cast<std::size_t>(item.draft >= 0 ? item.draft : item.current)];
  return item.choices.size() == 2 ? L"[ " + value + L" ]" : L"◀ " + value + L" ▶";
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
    palette_text(note, canvas.note_format.Get(), D2D1::RectF(pad, top, width - pad, top + line), dim.Get());
    top += line;
  }
  canvas.target->DrawLine(D2D1::Point2F(0, top), D2D1::Point2F(width, top), frame.Get());
  const bool launch = !rows.empty() && rows[static_cast<std::size_t>(selected)].owner == cheat_palette::editor_owner;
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
  if (palette.open.load(std::memory_order_acquire))
    draw_palette(chain);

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
