// CInfoDetailForceDlg uses the same tab strip as the officer dialog. Its two
// built-in pages remain in the dialog's fixed-size array. The strip copies the
// third pointer and owns selection. The dialog owns the page as a child widget.
std::wstring force_details_label;
constexpr int force_rows_per_page = 8;
constexpr int force_columns = 5;
constexpr int force_panel_x = 532, force_panel_y = 222, force_panel_w = 1136;
constexpr int force_row_top = 330, force_row_height = 51;
NativeCanvas::Image register_detail_image(void *scene, const void *image, std::size_t image_size, const char *name) {
  struct { std::uintptr_t methods; const void *data; std::uint64_t size, position; } stream{
      native_ui_module + 0x271FA68, image, image_size, 0};
  auto *atlas = reinterpret_cast<void *(*)(void *, void *, int, int)>(native_ui_module + 0x78E8D0)(
      *reinterpret_cast<void **>(native_ui_module + 0x2EA6880), &stream, 0, INT_MAX);
  if (!atlas)
    return {};
  // The game checks the texture list capacity before inserting a named texture.
  for (const auto offset : {0xB8, 0xF0}) {
    auto *list = static_cast<std::byte *>(scene) + offset;
    const auto *table = native_field<std::uintptr_t *>(list, 0);
    const auto count = reinterpret_cast<std::size_t (*)(void *)>(table[3])(list);
    const auto capacity = reinterpret_cast<std::size_t (*)(void *)>(table[4])(list);
    if (count == capacity)
      reinterpret_cast<void (*)(void *, std::size_t)>(table[12])(list, count + 1);
  }
  auto *texture = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
      scene, name, static_cast<std::byte *>(atlas) + 0x28, 1);
  return {atlas, texture};
}

struct ForceRowPreview {
  void *texture{};
  std::vector<std::uint8_t> cities;
};
struct ForceDetailsView {
  std::unordered_map<std::size_t, NativeCanvas::Image> images;
  std::array<ForceRowPreview, force_rows_per_page> previews;
  void *card{}, *hint{};
  struct Location { int x{}, y{}; std::wstring name; };
  std::array<Location, 256> locations{};
  std::array<void *, 3> map_textures{};
  void *atlas{}, *caption{}, *summary{}, *close{};
  std::array<void *, 12> names{};
  std::array<void *, 67> markers{};
  std::array<std::wstring, force_rows_per_page> titles{};
  int caption_x{}, caption_y{}, rows{};
  bool map_open{};
  int hovered{-1}, pressed{-1};
  bool down{};
  void *heading{}, *message{}, *pager{}, *previous{}, *next{}, *force{};
  void *headers[force_columns]{}, *cells[force_rows_per_page][force_columns]{}, *stripes[force_rows_per_page / 2]{};
  int index{}, count{1};
};
constexpr size_t force_page_size = 0x1B0; // CInfoDetailForceTechnology
ForceDetailsView &force_view(void *page) {
  return native_field<ForceDetailsView>(page, force_page_size);
}
struct ForceDetailsResponse {
  void *page{};
  std::vector<std::wstring> fields;
  int pages = 1;
};
thread_local ForceDetailsResponse *force_details_response = nullptr;

bool bind_force_image(void *pane, void *texture) {
  if (!pane || !texture)
    return false;
  const auto *methods = native_field<std::uintptr_t *>(pane, 0);
  auto *drawable = reinterpret_cast<void *(*)(void *, int, int)>(methods[0x88 / 8])(pane, 0, 0);
  if (!drawable)
    return false;
  methods = native_field<std::uintptr_t *>(drawable, 0);
  reinterpret_cast<void (*)(void *, void *)>(methods[0x20 / 8])(drawable, texture);
  return true;
}

// A preview belongs to the tab. Never push a second map state over the info dialog.
constexpr int force_map_x = 544, force_map_y = 282, force_map_size = 528;
void set_force_map(ForceDetailsView &view, int index) {
  const bool open = index >= 0;
  if (open == view.map_open)
    return;
  view.map_open = open;
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  const auto text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
  const auto move = reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640);
  for (auto *header : view.headers)
    visible(header, !open && view.rows > 0);
  for (int row = 0; row < force_rows_per_page; ++row) {
    if (row % 2 == 0)
      visible(view.stripes[row / 2], !open && row < view.rows);
    for (auto *cell : view.cells[row])
      visible(cell, !open);
  }
  visible(view.hint, !open);
  visible(view.pager, !open);
  if (view.previous)
    for (auto *button : {view.previous, view.next})
      reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(button, 0)[0x108 / 8])(
          button, !open && view.count > 1);
  visible(view.summary, open);
  visible(view.close, open);
  visible(view.atlas, open && bind_force_image(view.atlas, view.map_textures[0]));
  visible(view.caption, open && bind_force_image(view.caption, view.map_textures[2]));
  auto scaled = [](int value) { return float(value) * force_map_size / 960.f; };
  if (open)
    move(view.caption, force_map_x + scaled(view.caption_x), force_map_y + scaled(view.caption_y));

  std::size_t count = 0;
  std::array<std::wstring, 12> lines{};
  if (open) {
    const auto &cities = view.previews[index].cities;
    text(view.summary, (view.titles[index] + L"  ·  적용 도시 " + std::to_wstring(cities.size()) + L"곳").c_str());
    for (const auto id : cities) {
      if (count >= view.markers.size())
        break;
      const auto &place = view.locations[id];
      auto &line = lines[count / 6];
      if (!line.empty())
        line += L"   ";
      line += place.name.empty() ? L"#" + std::to_wstring(id) : place.name;
      auto *marker = view.markers[count++];
      if (!place.name.empty() && bind_force_image(marker, view.map_textures[1])) {
        move(marker, force_map_x + scaled(place.x) - 10, force_map_y + scaled(place.y) - 10);
        visible(marker, true);
      } else
        visible(marker, false);
    }
  }
  for (; count < view.markers.size(); ++count)
    visible(view.markers[count], false);
  for (size_t i = 0; i < lines.size(); ++i)
    text(view.names[i], lines[i].c_str());
}

void hover_force_row(ForceDetailsView &view, int index) {
  if (view.hovered == index)
    return;
  const auto color = reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0);
  if (view.hovered >= 0)
    color(view.cells[view.hovered][1], 1);
  view.hovered = index;
  bool shown = false;
  std::wstring hint;
  if (index >= 0) {
    color(view.cells[index][1], 2);
    const auto &row = view.previews[index];
    hint = row.cities.empty() ? L"표시할 도시가 없습니다" :
        L"지도에서 보기  ·  " + std::to_wstring(row.cities.size()) + L"개 도시";
    shown = bind_force_image(view.card, row.texture);
  }
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(view.card, shown);
  reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(view.hint, hint.c_str());
}

void reset_force_preview(ForceDetailsView &view) {
  hover_force_row(view, -1);
  view.pressed = -1;
  view.down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
}

std::uint64_t update_force_details(void *page, void *second, void *third, void *fourth) {
  const auto original = *reinterpret_cast<std::uintptr_t *>(native_ui_module + 0x26FDBF8 + 0x08);
  const auto result = reinterpret_cast<std::uint64_t (*)(void *, void *, void *, void *)>(original)(page, second, third, fourth);
  auto &view = force_view(page);
  std::int64_t x{}, y{};
  // The native predicate also checks disabled or hidden ancestors (another dialog above us).
  const auto interactive = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1EDE760);
  if (!view.force || !interactive(page) || !game_cursor(x, y)) {
    if (view.hovered >= 0 || view.pressed >= 0)
      reset_force_preview(view);
    return result;
  }
  if (view.map_open) {
    const bool inside = x >= force_panel_x && x < force_panel_x + force_panel_w &&
                        y >= force_map_y && y < force_panel_y + 604;
    const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (down != std::exchange(view.down, down)) {
      if (down)
        view.pressed = inside ? 0 : -1;
      else if (std::exchange(view.pressed, -1) == 0 && inside)
        set_force_map(view, -1);
    }
    return result;
  }
  int index = -1;
  if (x >= force_panel_x && x < force_panel_x + force_panel_w &&
      y >= force_row_top && y < force_row_top + force_rows_per_page * force_row_height) {
    const int candidate = static_cast<int>((y - force_row_top) / force_row_height);
    const auto &row = view.previews[candidate];
    if (row.texture || !row.cities.empty())
      index = candidate;
  }
  hover_force_row(view, index);
  const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  if (down != std::exchange(view.down, down)) {
    if (down)
      view.pressed = index;
    else if (std::exchange(view.pressed, -1) == index && index >= 0) {
      const auto &cities = view.previews[index].cities;
      if (!cities.empty()) {
        reset_force_preview(view);
        set_force_map(view, index);
      }
    }
  }
  return result;
}

void *destroy_force_details(void *page, unsigned flags) {
  auto &view = force_view(page);
  auto images = std::move(view.images);
  view.~ForceDetailsView();
  const auto original = *reinterpret_cast<std::uintptr_t *>(native_ui_module + 0x26FDBF8);
  auto *result = reinterpret_cast<void *(*)(void *, unsigned)>(original)(page, flags);
  for (const auto &entry : images) {
    auto *atlas = entry.second.atlas;
    if (--native_field<std::uint32_t>(atlas, 8) == 0)
      reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(atlas, 0)[3])(atlas);
  }
  return result;
}

void create_force_pager(void *page);
void refresh_force_details(void *page, void *force) {
  auto &view = force_view(page);
  if (std::exchange(view.force, force) != force)
    view.index = 0;
  reset_force_preview(view);
  set_force_map(view, -1);
  view.previews = {};
  ForceDetailsResponse response;
  response.page = page;
  if (force && !force_details_label.empty()) {
    auto *previous = std::exchange(force_details_response, &response);
    dispatch_mod_event(Event::ForceDetailsRequested, view.index, native_field<std::uint8_t>(force, 8));
    force_details_response = previous;
  }
  view.count = response.pages;
  view.index = std::clamp(view.index, 0, view.count - 1);
  const auto text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  auto &fields = response.fields;
  text(view.heading, fields.empty() ? L"" : fields[0].c_str());
  text(view.message, fields.size() < 2 ? L"" : fields[1].c_str());
  const size_t rows = fields.size() >= 2 ? (fields.size() - 2) / force_columns : 0;
  view.rows = static_cast<int>(rows);
  for (size_t i = 0; i < rows; ++i)
    view.titles[i] = fields[3 + i * force_columns];
  for (auto *header : view.headers)
    visible(header, rows != 0);
  for (int row = 0; row < force_rows_per_page; ++row) {
    if (row % 2 == 0)
      visible(view.stripes[row / 2], static_cast<size_t>(row) < rows);
    for (int column = 0; column < force_columns; ++column)
      text(view.cells[row][column], static_cast<size_t>(row) < rows ? fields[2 + row * force_columns + column].c_str() : L"");
  }
  std::wstring counter;
  if (view.count > 1) {
    counter = std::to_wstring(view.index + 1) + L" / " + std::to_wstring(view.count);
    if (!view.previous)
      create_force_pager(page);
  }
  text(view.pager, counter.c_str());
  if (view.previous) {
    for (const auto &[button, enabled] : {std::pair{view.previous, view.index > 0}, std::pair{view.next, view.index + 1 < view.count}}) {
      const auto *methods = native_field<std::uintptr_t *>(button, 0);
      reinterpret_cast<void (*)(void *, bool)>(methods[0x110 / 8])(button, enabled);
      reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(button, view.count > 1);
    }
  }
}

void *make_force_details_page(void *dialog) {
  auto *page = static_cast<std::byte *>(allocate_widget(force_page_size + sizeof(ForceDetailsView)));
  if (!page)
    return nullptr;
  // Inherit the original RTTI and delegate the update and deleting destructor to the native page.
  static const auto methods = [] {
    std::array<std::uintptr_t, 1 + 0x248 / 8> result{};
    std::copy_n(reinterpret_cast<const std::uintptr_t *>(native_ui_module + 0x26FDBF8) - 1, result.size(), result.begin());
    result[1] = reinterpret_cast<std::uintptr_t>(&destroy_force_details);
    result[1 + 0x08 / 8] = reinterpret_cast<std::uintptr_t>(&update_force_details);
    result[1 + 0x238 / 8] = reinterpret_cast<std::uintptr_t>(&refresh_force_details);
    return result;
  }();
  native_field<const std::uintptr_t *>(page, 0) = methods.data() + 1;
  auto &view = *new (page + force_page_size) ForceDetailsView{};
  reinterpret_cast<void (*)(void *, int, int, int, int, void *, int)>(native_ui_module + 0x1EDF550)(
      page, 0, 0, 1920, 1080, dialog, 0);
  // The force list is shared by all tabs (x 248..506). Only the right detail pane belongs to this page.
  NativeMenuControl parts[]{{7, force_panel_x, force_panel_y, force_panel_w, 604, 0, 0x452},
                            {0, 0, 0, 1, 1}, {0, 0, 0, 1, 1}};
  for (auto &part : parts) {
    const int end = -1;
    std::memcpy(part.properties.data() + 0x30, &end, sizeof(end));
  }
  auto *group = page + 0x140;
  reinterpret_cast<void (*)(void *, void *, int, void *)>(native_ui_module + 0x1D13E60)(group, parts, 3, page);
  reinterpret_cast<void (*)(void *, int, int, int, int)>(methods[1 + 0x230 / 8])(page, 0, 0, 1920, 1080);
  reinterpret_cast<void (*)(void *)>(methods[1 + 0x1B0 / 8])(page);

  auto *scene = native_field<std::byte *>(native_field<void *>(page, 0x98), 0x10);
  auto *nodes = scene + 0x18;
  const auto *node_methods = native_field<std::uintptr_t *>(nodes, 0);
  const auto count = reinterpret_cast<size_t (*)(void *)>(node_methods[3])(nodes);
  constexpr int new_nodes = 1 + 5 + force_columns + force_rows_per_page * force_columns + force_rows_per_page / 2;
  reinterpret_cast<void (*)(void *, size_t)>(node_methods[12])(nodes, count + new_nodes + 4 + view.names.size() + view.markers.size());
  const auto image = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570);
  const auto label = [&](int x, int y, int width, int height, const wchar_t *value, int size, int align, int color) {
    auto *node = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(native_ui_module + 0x1EDAB20)(
        page, x, y, width, height, value);
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(node, (std::uint64_t(size) << 25) | align);
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(node, color);
    return node;
  };
  image(page, force_panel_x, force_panel_y, force_panel_w, 48, 0x42);
  view.heading = label(force_panel_x + 44, force_panel_y + 7, force_panel_w - 80, 34, L"", 28, 1, 0);
  view.message = label(force_panel_x + 20, 426, force_panel_w - 40, 70, L"", 24, 0x10, 1);
  view.pager = label(1026, 763, 140, 48, L"", 22, 0x10, 1);
  constexpr struct { int x, width; const wchar_t *name; } columns[]{
      {548, 105, L"구분"}, {658, 190, L"비책"}, {855, 190, L"사용 세력"}, {1052, 452, L"효과"}, {1512, 145, L"남은 기간"}};
  for (int col = 0; col < force_columns; ++col)
    view.headers[col] = label(columns[col].x, 282, columns[col].width, 40, columns[col].name, 22, 8, 1);
  for (int row = 0; row < force_rows_per_page; ++row) {
    const int top = force_row_top + row * force_row_height;
    if (row % 2 == 0)
      view.stripes[row / 2] = image(page, force_panel_x + 8, top, force_panel_w - 16, force_row_height, 0x452);
    for (int col = 0; col < force_columns; ++col)
      view.cells[row][col] = label(columns[col].x, top, columns[col].width, force_row_height, L"", 22, 8, 1);
  }
  view.hint = label(550, 763, 320, 48, L"", 21, 8, 1);
  view.card = image(page, 258, 327, 260, 390, 0x475);
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(view.card, false);
  const auto hide = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  view.atlas = image(page, force_map_x, force_map_y, force_map_size, force_map_size, 0x475);
  view.caption = image(page, 0, 0, 35, 18, 0x475);
  view.summary = label(1100, 288, 552, 40, L"", 25, 8, 1);
  view.close = label(1100, 753, 552, 48, L"지도를 클릭하면 목록으로 돌아갑니다", 21, 8, 1);
  for (auto *pane : {view.atlas, view.caption, view.summary, view.close})
    hide(pane, false);
  for (int i = 0; i < static_cast<int>(view.names.size()); ++i)
    view.names[i] = label(1100, 340 + 33 * i, 552, 33, L"", 21, 8, 1);
  for (auto &marker : view.markers) {
    marker = image(page, 0, 0, 20, 20, 0x475);
    hide(marker, false);
  }
  native_field<std::uint32_t>(page, 0x40) = (native_field<std::uint32_t>(page, 0x40) & ~(1u << 20)) | 8;
  reinterpret_cast<void (*)(void *, int, int)>(methods[1 + 0x90 / 8])(page, 0, 0);
  return page;
}

// The game draws and updates only the layouts in its screen list. Opening a layout (+0x48) adds it with the
// controls it has by then; closing (+0x50) takes them out.
bool is_layout_open(void *layout) {
  void *screens = reinterpret_cast<void *(*)()>(native_ui_module + 0xF410)();
  return reinterpret_cast<int (*)(void *, void *)>(native_ui_module + 0x1EC1F90)(screens, layout) != 0;
}

void set_layout_open(void *layout, bool open) {
  if (is_layout_open(layout) != open)
    reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(layout, 0)[(open ? 0x48 : 0x50) / 8])(layout);
}

// A game text button in an empty slot of the page's own control group.
void *create_page_button(void *page, int slot, int x, int y, int width, const wchar_t *label,
                         std::function<void(void *)> clicked) {
  auto *group = static_cast<std::byte *>(page) + 0x140;
  auto *button = reinterpret_cast<void *(*)(std::size_t)>(native_ui_module + 0xEE70)(0x1E0);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1694A10)(button);
  reinterpret_cast<void (*)(void *, int, int, int, int, void *)>(native_ui_module + 0x16945C0)(
      button, x, y, width, 48, page);
  reinterpret_cast<void (*)(void *, int, void *, int, int)>(native_ui_module + 0x1D16AA0)(group, slot,
      button, 0x14, 1);

  // Attaching moves the button to its slot's own position.
  const auto *table = native_field<std::uintptr_t *>(button, 0);
  const std::array<int, 2> position{x, y};
  reinterpret_cast<void (*)(void *, const int *)>(table[0xA0 / 8])(button, position.data());
  reinterpret_cast<void (*)(void *, const wchar_t *)>(table[0x298 / 8])(button, label);
  native_field<int>(button, 0x88) = slot;
  native_field<int>(button, 0x8C) = 1;
  reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(button, 0x7FFFFFFE, &clicked);
  if (is_layout_open(page))
    set_layout_open(button, true);
  return button;
}

void create_force_pager(void *page) {
  auto &view = force_view(page);

  for (int slot = 1; slot <= 2; ++slot) {
    auto *button = create_page_button(page, slot, slot == 1 ? 878 : 1174, 763, 142, slot == 1 ? L"이전" : L"다음",
        [page, slot](void *) {
          auto &current = force_view(page);
          current.index = std::clamp(current.index + (slot == 1 ? -1 : 1), 0, current.count - 1);
          refresh_force_details(page, current.force);
        });
    (slot == 1 ? view.previous : view.next) = button;
  }
}
