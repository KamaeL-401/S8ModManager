// Buttons on a mod's officer dialog tab (SetOfficerDetailsButton), in rows under the sections.
constexpr int officer_button_left = 940;
constexpr int officer_button_width = 180, officer_button_pitch = 200;
constexpr int officer_button_columns = 4;
constexpr int officer_button_rows[]{812, 868, 756}; // a third row lower down would cover the dialog's 뒤로
constexpr int officer_button_min_width = 60, officer_button_height = 48;

void hide_officer_details(OfficerDetailsPage &page);
void show_officer_details(OfficerDetailsPage &page);

struct OfficerButtonPlace {
  int x, y, width;
};

// x, y and width come 16 bits each above the enabled bit. Width 0 is the slot's own place.
std::optional<OfficerButtonPlace> officer_button_place(int slot, std::int64_t argument) {
  const auto packed = static_cast<std::uint64_t>(argument);
  const OfficerButtonPlace place{static_cast<int>(packed >> 16 & 0xFFFF), static_cast<int>(packed >> 32 & 0xFFFF),
                                 static_cast<int>(packed >> 48)};
  if (!place.width)
    return OfficerButtonPlace{officer_button_left + slot % officer_button_columns * officer_button_pitch,
                              officer_button_rows[slot / officer_button_columns],
                              officer_button_width};

  if (place.width < officer_button_min_width || place.x + place.width > 1920 ||
      place.y + officer_button_height > 1080)
    return std::nullopt;
  return place;
}

void set_layout_visible(void *layout, bool visible) {
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(layout, 0)[0x108 / 8])(layout, visible);
}

// The dialog's control group has no free slots, so the buttons get a page of their own. It covers the
// dialog, so it stays hidden while no button is shown.
void *make_officer_button_page(void *dialog) {
  auto *page = static_cast<std::byte *>(allocate_widget(force_page_size));
  if (!page)
    return nullptr;

  const auto *methods = reinterpret_cast<const std::uintptr_t *>(native_ui_module + 0x26FDBF8);
  native_field<const std::uintptr_t *>(page, 0) = methods;
  reinterpret_cast<void (*)(void *, int, int, int, int, void *, int)>(native_ui_module + 0x1EDF550)(
      page, 0, 0, 1920, 1080, dialog, 0);

  std::array<NativeMenuControl, officer_page_buttons> slots{};
  for (auto &slot : slots) {
    slot.width = slot.height = 1;
    const int end = -1;
    std::memcpy(slot.properties.data() + 0x30, &end, sizeof(end));
  }

  reinterpret_cast<void (*)(void *, void *, int, void *)>(native_ui_module + 0x1D13E60)(
      page + 0x140, slots.data(), officer_page_buttons, page);
  reinterpret_cast<void (*)(void *, int, int, int, int)>(methods[0x230 / 8])(page, 0, 0, 1920, 1080);
  reinterpret_cast<void (*)(void *)>(methods[0x1B0 / 8])(page);
  native_field<std::uint32_t>(page, 0x40) = (native_field<std::uint32_t>(page, 0x40) & ~(1u << 20)) | 8;
  reinterpret_cast<void (*)(void *, int, int)>(methods[0x90 / 8])(page, 0, 0);
  set_layout_visible(page, false);
  return page;
}

void click_officer_button(void *owner, int slot) {
  auto entry = officer_details_pages.find(owner);
  void *person = native_field<void *>(owner, 0x158);
  if (entry == officer_details_pages.end() || !entry->second.visible || !person)
    return;

  const int tab = entry->second.tab;
  dispatch_mod_event(Event::OfficerDetailsClicked, tab << 8 | slot, native_field<std::uint16_t>(person, 8));

  // The mod may have closed the dialog.
  entry = officer_details_pages.find(owner);
  if (entry == officer_details_pages.end() || !entry->second.visible || entry->second.tab != tab)
    return;

  hide_officer_details(entry->second);
  show_officer_details(entry->second);
}

// Every tab has buttons of its own, because a button keeps the width it was made with.
void show_officer_button(OfficerDetailsPage &page, int slot, const std::wstring &label, OfficerButtonPlace place,
                         bool enabled) {
  if (!page.button_page)
    return;

  const auto tab = std::ranges::find(page.tabs, page.tab) - page.tabs.begin();
  const int index = static_cast<int>(tab) * officer_button_slots + slot;
  auto &button = page.buttons[index];
  if (!button)
    button = create_page_button(page.button_page, index, place.x, place.y, place.width, label.c_str(),
                                [owner = page.owner, slot](void *) { click_officer_button(owner, slot); });

  const auto *methods = native_field<std::uintptr_t *>(button, 0);
  const std::array<int, 2> position{place.x, place.y};
  reinterpret_cast<void (*)(void *, const int *)>(methods[0xA0 / 8])(button, position.data());
  reinterpret_cast<void (*)(void *, const wchar_t *)>(methods[0x298 / 8])(button, label.c_str());
  reinterpret_cast<void (*)(void *, bool)>(methods[0x110 / 8])(button, enabled);
  set_layout_visible(page.button_page, true);
  set_layout_visible(button, true);
}

// The tab strip opens only its own pages, so the button page follows the dialog here, once a frame.
void sync_officer_button_page(void *dialog) {
  for (auto &[owner, page] : officer_details_pages)
    if (page.dialog == dialog && page.button_page) {
      const bool shown = (native_field<std::uint32_t>(page.button_page, 0x40) & 1) != 0;
      set_layout_open(page.button_page, shown && is_layout_open(dialog));
    }
}

void close_officer_button_page(void *dialog) {
  for (auto &[owner, page] : officer_details_pages)
    if (page.dialog == dialog && page.button_page)
      set_layout_open(page.button_page, false);
}

void hide_officer_buttons(OfficerDetailsPage &page) {
  for (void *button : page.buttons)
    if (button)
      set_layout_visible(button, false);
  if (page.button_page)
    set_layout_visible(page.button_page, false);
}
