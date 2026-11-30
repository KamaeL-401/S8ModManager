// Native resource row binding and retained-window lifecycle; no edit draft lives here.
struct WindowRegistration {
  int slot, action;
  std::wstring label, button;
  int owner;
};

struct WindowBinding {
  int id = 0;
  void *window = nullptr, *state = nullptr;
  bool dirty = false, pending = true, settled = false;
  std::vector<void *> rows;
  std::vector<int> slots;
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

void bind_native_window_row(void *window, WindowBinding &binding, const WindowRegistration &registration) {
  // Reuse the managed registration's spare native row slot and cursor hierarchy.
  void *list = native_field<void *>(native_field<void *>(window, 0x238), 0x1A0);
  void *handle = native_field<void *>(list, 0x68);

  if (!handle)
    return;

  const auto index = native_field<std::uint32_t>(handle, 0);
  auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
  void *row = nullptr;

  for (void *node = heads[index]; node; node = native_field<void *>(node, 8)) {
    void *child = native_field<void *>(node, 0);

    if (native_field<std::uintptr_t>(child, 0) != native_ui_module + 0x258E050)
      continue;

    // Ours take the first spare rows in slot order, with no gap. Rows another module already shows
    // (the cheat's 편집기 확장 fills spare rows itself) and rows we took are skipped, so ours go below theirs.
    // Visibility is bit 0 of +0x40, the bit the row's set-visible (vtable +0x108, 1EDE560) writes.
    if ((native_field<std::uint32_t>(child, 0x40) & 1) ||
        std::find(binding.rows.begin(), binding.rows.end(), child) != binding.rows.end())
      continue;
    row = child;
    break;
  }

  if (!row)
    return;

  binding.rows.push_back(row);
  binding.slots.push_back(registration.slot);
  // +0x218 is the row's game item (kind at +0x18: 0 금, 1, 2, 3 친밀). The cheat's 편집기 확장 leaves its
  // item there when it is turned off, so the window's redraw (vtable +0x2C0, 12CAC10) would make our row
  // a 「금」 row reading the freed item, and a click on it (vtable +0x2A0) follows it and crashes.
  native_field<void *>(row, 0x218) = nullptr;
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

  std::function<void(void *)> clicked = [window, action = registration.action](void *) {
    if (native_ui_active.load(std::memory_order_acquire))
      return;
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

  // The list's pad cursor stops at +0x1D8 rows, set when the window was built; count ours in.
  std::int32_t shown = 0;
  for (void *node = heads[index]; node; node = native_field<void *>(node, 8)) {
    void *child = native_field<void *>(node, 0);
    if (native_field<std::uintptr_t>(child, 0) == native_ui_module + 0x258E050 &&
        (native_field<std::uint32_t>(child, 0x40) & 1))
      ++shown;
  }
  auto &cursor_rows = *reinterpret_cast<std::int32_t *>(static_cast<std::byte *>(list) + 0x1D8);
  cursor_rows = std::max(cursor_rows, shown);
}

void update_native_window(void *window, void *event) {
  if (window == native_tree_view.parent_window)
    return;
  reinterpret_cast<void (*)(void *, void *)>(window_update_hook.original)(window, event);
  const auto found = native_windows.find(window);
  if (found == native_windows.end())
    return;
  auto &binding = found->second;
  if (!binding.state)
    binding.state = native_field<void *>(native_field<void *>(window, 0x288), 8);

  for (void *row : binding.rows) {
    auto *vtable = native_field<std::uintptr_t *>(row, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(row, true);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(row, true);
  }
  if (!binding.pending)
    return;
  // Bind on the second update: the cheat's rows are shown by then, so the free rows are known.
  if (!binding.settled) {
    binding.settled = true;
    return;
  }
  for (const auto &registration : window_registrations)
    if (std::find(binding.slots.begin(), binding.slots.end(), registration.slot) == binding.slots.end())
      bind_native_window_row(window, binding, registration);
  binding.pending = binding.rows.size() != window_registrations.size();
}

bool native_window_dirty(void *window) {
  const bool changed = reinterpret_cast<bool (*)(void *)>(window_dirty_hook.original)(window);
  const auto found = native_windows.find(window);
  return changed || (found != native_windows.end() && found->second.dirty);
}

void native_window_exit(void *state) {
  const auto found = std::find_if(native_windows.begin(), native_windows.end(),
                                  [state](const auto &item) { return item.second.state == state; });
  int window_id = 0;
  bool accepted = false;
  if (found != native_windows.end()) {
    window_id = found->second.id;
    void *context = *native_field<void **>(state, 0x18);
    accepted = native_field<bool>(context, 0x80);
    if (active_window == &found->second)
      active_window = nullptr;
    native_windows.erase(found);
  }

  reinterpret_cast<void (*)(void *)>(window_exit_hook.original)(state);
  if (window_id)
    dispatch_mod_event(Event::WindowClosing, window_id, accepted ? 1 : 0);
}

void suspend_native_window() {
  if (!active_window)
    return;
  native_tree_view.parent_window = active_window->window;
  auto *vtable = native_field<std::uintptr_t *>(active_window->window, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(active_window->window, false);
}
