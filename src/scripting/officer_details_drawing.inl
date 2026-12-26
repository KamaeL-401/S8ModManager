struct OfficerDetailsDrawing { int x, y, width, height, action, font, palette, align; };
std::map<int, int> officer_overlays;
unsigned officer_overlay_revision{};
thread_local int officer_overlay_owner{};

void make_texture_room(void *scene) {
  for (const auto offset : {0xB8, 0xF0}) {
    auto *list = static_cast<std::byte *>(scene) + offset;
    const auto *table = native_field<std::uintptr_t *>(list, 0);
    const auto count = reinterpret_cast<std::size_t (*)(void *)>(table[3])(list);
    const auto capacity = reinterpret_cast<std::size_t (*)(void *)>(table[4])(list);
    if (count == capacity)
      reinterpret_cast<void (*)(void *, std::size_t)>(table[12])(list, count + 1);
  }
}

// Free drawing on a mod's officer dialog tab (DrawOfficerDetails). The mod draws everything again each time the
// tab asks, so the panes are kept in layers and reused in order. A pane is drawn over the ones made before it:
// all are made at once, bottom layer first, or a pane made later would cover the layers above its own.
void hide_officer_details(OfficerDetailsPage &page);
void show_officer_details(OfficerDetailsPage &page);
void click_officer_button(void *owner, int action);

constexpr std::array<std::size_t, OfficerDrawing::layers> officer_drawing_capacity{24, 24, 48, 64};
constexpr std::uint64_t officer_drawing_area = OfficerDrawing::layers;
constexpr int officer_own_picture = 0x475, officer_game_pictures = 0xE70;

// Puts one of the game's pictures on a pane that is already there, with the arguments 1ED5570 makes a new one with.
// Without room in the texture list it leaves the pane as it was.
void set_officer_picture(void *dialog, void *pane, int sprite) {
  make_texture_room(native_field<void *>(native_field<void *>(dialog, 0x98), 0x10));
  reinterpret_cast<void (*)(void *, int, void *, int, int, int, bool)>(native_ui_module + 0x1D122D0)(
      pane, sprite, dialog, 0, 1, 0, true);
}

void make_officer_drawing(OfficerDetailsPage &page) {
  auto *nodes = native_field<std::byte *>(native_field<void *>(page.dialog, 0x98), 0x10) + 0x18;
  const auto *methods = native_field<std::uintptr_t *>(nodes, 0);
  const auto count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
  const auto added = std::accumulate(officer_drawing_capacity.begin(), officer_drawing_capacity.end(), std::size_t{});
  reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + added);

  const auto image = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570);
  const auto text = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
      native_ui_module + 0x1EDAB20);
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  constexpr int sprites[]{0x452, 0x42, officer_own_picture}; // section background, heading band, a mod's own picture
  for (std::size_t layer = 0; layer < officer_drawing_capacity.size(); ++layer)
    for (std::size_t i = 0; i < officer_drawing_capacity[layer]; ++i) {
      void *pane = layer == OfficerDrawing::text ? text(page.dialog, 0, 0, 100, 40, L"")
                                                 : image(page.dialog, 0, 0, 100, 40, sprites[layer]);
      if (!pane)
        break;
      visible(pane, false);
      page.drawing.panes[layer].push_back(pane);
      if (layer == OfficerDrawing::picture)
        page.drawing.sprites.push_back(officer_own_picture);
    }

  page.tooltip_behind_badge = page.badge_tooltips[0].text != nullptr;
}

void hide_officer_drawing(OfficerDetailsPage &page) {
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  auto &drawing = page.drawing;
  for (std::size_t layer = 0; layer < drawing.panes.size(); ++layer)
    for (void *pane : std::span(drawing.panes[layer]).first(std::exchange(drawing.used[layer], 0)))
      visible(pane, false);
  drawing.areas.clear();
  page.area_owners.clear();
  drawing.pressed = -1;
}

// 0 drawn, 1 the picture could not be loaded, 2 the layer is full; -1 a request that is not valid.
std::int64_t draw_officer_details(std::uint64_t layer, const void *data, std::uint32_t bytes) {
  if (!officer_details_badge_page || !data || bytes < sizeof(OfficerDetailsDrawing) || layer > officer_drawing_area)
    return -1;

  const auto spec = *static_cast<const OfficerDetailsDrawing *>(data);
  const auto *payload = static_cast<const std::byte *>(data) + sizeof(spec);
  const auto size = bytes - static_cast<std::uint32_t>(sizeof(spec));
  if (spec.x < 0 || spec.y < 0 || spec.width < 1 || spec.height < 1 || spec.width > 1920 - spec.x ||
      spec.height > 1080 - spec.y || spec.action < -1 || spec.action > 0xFF)
    return -1;

  auto &page = *officer_details_badge_page;
  auto &drawing = page.drawing;
  const auto add_area = [&] {
    if (spec.action >= 0) {
      const auto area = static_cast<int>(page.area_owners.size());
      page.area_owners.push_back(officer_overlay_owner);
      drawing.areas.push_back({spec.x, spec.y, spec.width, spec.height, (area << 8) | spec.action});
    }
  };

  if (layer == officer_drawing_area) {
    if (size || spec.action < 0)
      return -1;
    add_area();
    return 0;
  }

  const bool text = layer == OfficerDrawing::text, picture = layer == OfficerDrawing::picture;
  if (text && (size % sizeof(wchar_t) || size < sizeof(wchar_t) || size > 4096 || spec.font < 8 || spec.font > 100 ||
               spec.palette < 0 || spec.palette > 255 || !std::has_single_bit(static_cast<unsigned>(spec.align)) ||
               spec.align > 0x100 || reinterpret_cast<const wchar_t *>(payload)[size / sizeof(wchar_t) - 1]))
    return -1;
  const bool game_picture = picture && size == sizeof(int);
  int sprite = officer_own_picture;
  if (game_picture)
    std::memcpy(&sprite, payload, sizeof(sprite));
  if (sprite < 1 || sprite >= officer_game_pictures)
    return -1;
  if (picture && !game_picture && (size < 0x20 || size > 16 * 1024 * 1024 || std::memcmp(payload, "GT1G0600", 8) ||
                  native_field<std::uint32_t>(const_cast<std::byte *>(payload), 8) != size ||
                  native_field<std::uint32_t>(const_cast<std::byte *>(payload), 16) != 1))
    return -1;
  if (!text && !picture && size)
    return -1;

  if (drawing.panes[0].empty())
    make_officer_drawing(page);
  auto &used = drawing.used[layer];
  if (used >= drawing.panes[layer].size())
    return 2;

  void *pane = drawing.panes[layer][used];
  // A game picture leaves the part of the sheet it lies on behind, so the pane is set back for the mod's own.
  if (picture && std::exchange(drawing.sprites[used], sprite) != sprite)
    set_officer_picture(page.dialog, pane, sprite);
  if (picture && !game_picture) {
    const auto key = L"draw:" + std::to_wstring(std::hash<std::string_view>{}(
                                    {reinterpret_cast<const char *>(payload), size}));
    auto resource = page.badge_images.find(key);
    if (resource == page.badge_images.end()) {
      char name[40];
      sprintf_s(name, "s8ob_%zu", page.badge_images.size());
      const auto registered = register_detail_image(
          native_field<void *>(native_field<void *>(page.dialog, 0x98), 0x10), payload, size, name);
      if (!registered.atlas)
        return 1;
      resource = page.badge_images.emplace(key, registered).first;
    }

    if (!bind_force_image(pane, resource->second.resource))
      return 1;
  }

  // The size is two words that the next move lays the pane out with (see MoveNode in native_canvas.inl).
  native_field<std::uint16_t>(pane, 0xF0) = static_cast<std::uint16_t>(spec.width);
  native_field<std::uint16_t>(pane, 0xF2) = static_cast<std::uint16_t>(spec.height);
  if (text) {
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(
        pane, (static_cast<std::uint64_t>(spec.font) << 25) | static_cast<std::uint64_t>(spec.align));
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(pane, spec.palette);
    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(
        pane, reinterpret_cast<const wchar_t *>(payload));
  }

  reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
      pane, static_cast<float>(spec.x), static_cast<float>(spec.y));
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(pane, true);
  ++used;
  add_area();
  return 0;
}

// Once a frame: a press that starts and ends on the same area is a click. The area added last lies on top.
void update_officer_drawing(void *dialog) {
  for (auto &[owner, page] : officer_details_pages) {
    auto &drawing = page.drawing;
    if (page.dialog != dialog)
      continue;
    if (!page.visible) {
      void *person = native_field<void *>(owner, 0x158);
      const int officer = person ? native_field<std::uint16_t>(person, 8) : -1;
      const int tab = static_cast<std::size_t>(page.selected_tab) < page.original_tabs.size()
                          ? page.original_tabs[page.selected_tab] : -1;
      if (page.drawn_tab != tab || page.drawn_officer != officer || page.revision != officer_overlay_revision) {
        hide_officer_drawing(page);
        page.drawn_tab = tab;
        page.drawn_officer = officer;
        page.revision = officer_overlay_revision;
        if (officer < 0 || tab < 0)
          continue;
        std::vector<int> listeners;
        for (const auto &[id, target] : officer_overlays)
          if (target == tab)
            listeners.push_back(id);
        for (int id : listeners) {
          auto *previous = std::exchange(officer_details_badge_page, &page);
          int prior = std::exchange(officer_overlay_owner, id);
          dispatch_mod_event(Event::OfficerOverlayRequested, id, officer);
          officer_overlay_owner = prior;
          officer_details_badge_page = previous;
          if (!officer_details_pages.contains(owner))
            return;
        }
      }
    }
    if (drawing.areas.empty())
      continue;

    const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    const bool changed = down != std::exchange(drawing.down, down);
    std::int64_t x{}, y{};
    if (!reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1EDE760)(dialog) || !game_cursor(x, y)) {
      drawing.pressed = -1;
      continue;
    }

    if (!changed)
      continue;

    const int over = officer_area_at(drawing.areas, x, y);
    if (down) {
      drawing.pressed = over;
      continue;
    }

    if (std::exchange(drawing.pressed, -1) != over || over < 0)
      continue;
    const int id = page.area_owners[over >> 8];
    if (id) {
      page.drawn_tab = -1;
      if (officer_overlays.contains(id))
        dispatch_mod_event(Event::OfficerOverlayClicked, id, ((over & 255) << 16) | page.drawn_officer);
    } else
      click_officer_button(owner, over & 255);
    return; // the click may have closed the dialog and dropped its page
  }
}
