// Native resource row binding and retained-window lifecycle; no edit draft lives here.
struct WindowRegistration {
  int slot, action;
  std::wstring label, button;
  int owner;
};

struct WindowBinding {
  int id = 0;
  void *window = nullptr, *state = nullptr;
  bool dirty = false, settled = false;
  std::array<void *, 6> rows{}; // Registered slots 4..9.
};

std::vector<WindowRegistration> window_registrations;
std::unordered_map<void *, WindowBinding> native_windows;
int next_window_id = 0;
WindowBinding *active_window = nullptr;

void bind_native_window(void *window) {
  auto &binding = native_windows[window];
  if (binding.id) {
    dispatch_mod_event(Event::WindowClosing, binding.id, 0);
    if (active_window == &binding)
      active_window = nullptr;
  }

  binding = {++next_window_id, window};
}

// The native row handles kinds 0..3 and reads an optional edit context at +0x20.
// Mod actions live in the button callback. Keep their descriptors alive across list rebuilds.
struct WindowRowItem {
  std::byte prefix[0x18]{};
  std::int32_t kind = -1;
  void *context = nullptr;
};

static_assert(offsetof(WindowRowItem, kind) == 0x18 && offsetof(WindowRowItem, context) == 0x20);
std::array<WindowRowItem, 6> mod_window_items; // RegisterWindowRow accepts slots 4..9.

void *ensure_native_window_item(void *list, int slot, void *bound_row) {
  auto &items = native_field<void **>(list, 0x1D0);
  auto &count = native_field<int>(list, 0x1D8);
  auto **rows = native_field<void **>(list, 0x1E0);
  const int capacity = native_field<int>(list, 0x1F4);
  if (!rows || count < 0 || count > capacity || (count && !items))
    return nullptr;

  auto *item = &mod_window_items[slot - 4];
  int index = 0;
  while (index < count && items[index] != item)
    ++index;
  if (index >= capacity)
    return nullptr;

  // The editor binds its rows before scrolling. Only claim the physical row that the
  // native redraw (1EE3D30) will actually associate with this data index.
  const int top = native_field<int>(list, 0x200);
  if (top < 0 || index < top || native_field<int>(list, 0x1FC) <= 0)
    return nullptr;

  auto **methods = *static_cast<void ***>(list);
  const int first = reinterpret_cast<int (*)(void *)>(methods[0x2B8 / 8])(list);
  if (first < 0 || first >= capacity)
    return nullptr;

  void *row = rows[(static_cast<std::size_t>(first) + index - top) % capacity];
  if (!row || native_field<std::uintptr_t>(row, 0) != native_ui_module + 0x258E050)
    return nullptr;

  if (index == count) {
    if (row != bound_row && (native_field<std::uint32_t>(row, 0x40) & 1))
      return nullptr;

    // Match the game's pointer-table allocation (205CD) and destructor (1EE3716).
    void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)();
    void *heap = native_field<void *>(manager, 0x28);
    auto **heap_methods = *static_cast<void ***>(heap);
    const std::array<std::uint64_t, 2> tag{0x37, 0};
    auto **extended = reinterpret_cast<void **(*)(void *, std::size_t, const void *)>(
        heap_methods[0x28 / 8])(heap, (static_cast<std::size_t>(count) + 1) * sizeof(void *), tag.data());
    if (!extended)
      return nullptr;

    void **previous = items;
    if (count)
      std::copy_n(previous, count, extended);
    extended[count] = item;
    items = extended;
    ++count;
    if (previous)
      reinterpret_cast<void (*)(void *, void *)>(heap_methods[0x58 / 8])(heap, previous);
  }

  native_field<void *>(row, 0x218) = item;
  return row;
}

void bind_native_window_row(void *window, void *row, const WindowRegistration &registration) {
  EditWindowTrace trace("행 및 버튼 연결", window, registration.slot);
  trace.row = row;
  auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
  void *button = native_field<void *>(row, 0x1B8);

  // The spare row has the game's value-edit callback but no backing value.
  // Keep its hover cursor and replace that callback with ours (bound below).
  void *row_events = native_field<void *>(row, 0x80);

  if (row_events) {
    const auto event_index = native_field<std::uint32_t>(row_events, 0);

    for (void *node = heads[event_index]; node; node = native_field<void *>(node, 8)) {
      void *entry = native_field<void *>(node, 0);

      if (native_field<int>(entry, 0) == 0x7FFFFFFE)
        *reinterpret_cast<std::function<void(void *)> *>(static_cast<std::byte *>(entry) + 8) = nullptr;
    }
  }

  void *row_handle = native_field<void *>(row, 0x68);

  const auto row_index = native_field<std::uint32_t>(row_handle, 0);

  for (void *node = heads[row_index]; node; node = native_field<void *>(node, 8)) {
    void *child = native_field<void *>(node, 0);

    if (child == button || child == native_field<void *>(row, 0x1A0))
      continue;

    auto *vtable = native_field<std::uintptr_t *>(child, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(child, false);
  }

  auto **panes = native_field<void **>(row, 0x148);
  const auto pane_count = native_field<int>(row, 0x150);

  for (int id = 0; id < pane_count; ++id)
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(panes[id], id == 0 || id == 14 || id == 9);
  reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(native_ui_module + 0x1D17190)(
      static_cast<std::byte *>(row) + 0x140, 14, registration.label.c_str(), 0);

  // A row the game never bound does not hand the pad's focus to its button, so the pad's decide
  // reaches nothing. These are the values the game's and the cheat's bound rows carry.
  native_field<std::int32_t>(row, 0x164) = 2;
  native_field<std::int32_t>(row, 0x190) = 1;
  native_field<std::int32_t>(row, 0x208) = 1;

  auto *row_vtable = native_field<std::uintptr_t *>(row, 0);
  reinterpret_cast<void (*)(void *, bool)>(row_vtable[0x108 / 8])(row, true);
  reinterpret_cast<void (*)(void *, bool)>(row_vtable[0x120 / 8])(row, true);

  auto *button_vtable = native_field<std::uintptr_t *>(button, 0);
  reinterpret_cast<void (*)(void *, bool)>(button_vtable[0x108 / 8])(button, true);
  reinterpret_cast<void (*)(void *, bool)>(button_vtable[0x110 / 8])(button, true);
  reinterpret_cast<void (*)(void *, const wchar_t *)>(button_vtable[0x298 / 8])(button, registration.button.c_str());

  std::function<void(void *)> clicked = [window, slot = registration.slot, action = registration.action](void *) {
    if (native_ui_active.load(std::memory_order_acquire))
      return;

    EditWindowTrace click_trace("행 클릭", window, slot);
    log_trait(L"주인공 편집: 클릭 슬롯 " + std::to_wstring(slot));
    auto &binding = native_windows.at(window);

    {
      std::lock_guard lock(native_ui_mutex);
      if (!native_ui_publication.ready)
        return;
      native_ui_session.source = native_ui_publication;
    }

    binding.state = native_field<void *>(native_field<void *>(window, 0x288), 8);
    active_window = &binding;
    native_ui_active.store(true, std::memory_order_release);
    dispatch_mod_event(Event::WindowClick, binding.id, action);
    active_window = nullptr;
    if (native_ui_session.frames.empty())
      native_ui_active.store(false, std::memory_order_release);
  };

  void *event_handle = native_field<void *>(button, 0x80);

  if (event_handle) {
    const auto event_index = native_field<std::uint32_t>(event_handle, 0);

    for (void *node = heads[event_index]; node; node = native_field<void *>(node, 8)) {
      void *entry = native_field<void *>(node, 0);

      if (native_field<int>(entry, 0) != 0x7FFFFFFE)
        continue;

      *reinterpret_cast<std::function<void(void *)> *>(static_cast<std::byte *>(entry) + 8) = nullptr;
      break;
    }
  }

  reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(button, 0x7FFFFFFE, &clicked);
  // The pad's decide activates the focused row, not its button. A mouse click that reaches both
  // opens only once: the second call finds native_ui_active already set. Rows the game never bound
  // have no event list (+0x80 null); registering creates it.
  reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(row, 0x7FFFFFFE, &clicked);

  log_trait(L"주인공 편집: 행 연결 완료 " + registration.label + L" 슬롯 " + std::to_wstring(registration.slot));
}

void update_native_window(void *window, void *event) {
  if (window == native_tree_view.parent_window)
    return;

  EditWindowTrace trace("원본 창 갱신", window);
  reinterpret_cast<void (*)(void *, void *)>(window_update_hook.original)(window, event);
  const auto found = native_windows.find(window);
  if (found == native_windows.end())
    return;

  auto &binding = found->second;
  if (!binding.state) {
    trace.stage = "창 상태 조회";
    binding.state = native_field<void *>(native_field<void *>(window, 0x288), 8);
  }

  // Bind on the second update: the cheat's rows are shown by then, so the free rows are known.
  if (!binding.settled) {
    binding.settled = true;
    log_trait(L"주인공 편집: 첫 갱신 완료");
    return;
  }

  void *list = native_field<void *>(native_field<void *>(window, 0x238), 0x1A0);
  if (!list)
    return;

  trace.stage = "기존 행 갱신";
  for (const auto &registration : window_registrations) {
    auto &previous = binding.rows[registration.slot - 4];
    trace.slot = registration.slot;
    void *row = ensure_native_window_item(list, registration.slot, previous);
    trace.row = row;
    if (!row)
      continue;

    if (row != previous) {
      bind_native_window_row(window, row, registration);
      previous = row;
    }

    auto *vtable = native_field<std::uintptr_t *>(row, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(row, true);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(row, true);
  }
}

bool native_window_dirty(void *window) {
  EditWindowTrace trace("변경 여부 확인", window);
  const bool changed = reinterpret_cast<bool (*)(void *)>(window_dirty_hook.original)(window);
  const auto found = native_windows.find(window);

  return changed || (found != native_windows.end() && found->second.dirty);
}

void native_window_exit(void *state) {
  const auto found = std::find_if(native_windows.begin(), native_windows.end(),
                                  [state](const auto &item) { return item.second.state == state; });
  int window_id = 0;
  bool accepted = false;
  EditWindowTrace trace("닫기 결과 조회", found != native_windows.end() ? found->first : nullptr);

  if (found != native_windows.end()) {
    window_id = found->second.id;
    void *context = *native_field<void **>(state, 0x18);
    accepted = native_field<bool>(context, 0x80);
    if (active_window == &found->second)
      active_window = nullptr;
    native_windows.erase(found);
  }

  trace.stage = "원본 창 닫기";
  reinterpret_cast<void (*)(void *)>(window_exit_hook.original)(state);
  if (window_id) {
    trace.stage = accepted ? "결정 콜백" : "취소 콜백";
    dispatch_mod_event(Event::WindowClosing, window_id, accepted ? 1 : 0);
    log_trait(accepted ? L"주인공 편집: 결정 완료" : L"주인공 편집: 취소 완료");
  }
}

void suspend_native_window() {
  if (!active_window)
    return;

  native_tree_view.parent_window = active_window->window;
  auto *vtable = native_field<std::uintptr_t *>(active_window->window, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(active_window->window, false);
}
