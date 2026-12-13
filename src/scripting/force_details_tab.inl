// CInfoDetailForceDlg uses the same tab strip as the officer dialog. Its two
// built-in pages remain in the dialog's fixed-size array. The strip copies the
// third pointer and owns selection. The dialog owns the page as a child widget.
std::wstring force_details_label;
constexpr int force_rows_per_page = 8;
constexpr int force_columns = 5;
constexpr int force_panel_x = 532, force_panel_y = 222, force_panel_w = 1136;
constexpr int force_row_top = 330, force_row_height = 51;
struct ForceDetailsView {
  void *heading{}, *message{}, *pager{}, *previous{}, *next{}, *force{};
  void *headers[force_columns]{}, *cells[force_rows_per_page][force_columns]{}, *stripes[force_rows_per_page / 2]{};
  int index{}, count{1};
};
constexpr size_t force_page_size = 0x1B0; // CInfoDetailForceTechnology
ForceDetailsView &force_view(void *page) {
  return native_field<ForceDetailsView>(page, force_page_size);
}
struct ForceDetailsResponse {
  std::vector<std::wstring> fields;
  int pages = 1;
};
thread_local ForceDetailsResponse *force_details_response = nullptr;

void create_force_pager(void *page);
void refresh_force_details(void *page, void *force) {
  auto &view = force_view(page);
  if (std::exchange(view.force, force) != force)
    view.index = 0;
  ForceDetailsResponse response;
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
  // Keep the native RTTI prefix and lifecycle methods. The only page-specific
  // method the strip invokes is BindForce at +238, on selection and force change.
  static const auto methods = [] {
    std::array<std::uintptr_t, 1 + 0x248 / 8> result{};
    std::copy_n(reinterpret_cast<const std::uintptr_t *>(native_ui_module + 0x26FDBF8) - 1, result.size(), result.begin());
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
  constexpr int new_nodes = 1 + 3 + force_columns + force_rows_per_page * force_columns + force_rows_per_page / 2;
  reinterpret_cast<void (*)(void *, size_t)>(node_methods[12])(nodes, count + new_nodes);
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
  native_field<std::uint32_t>(page, 0x40) = (native_field<std::uint32_t>(page, 0x40) & ~(1u << 20)) | 8;
  reinterpret_cast<void (*)(void *, int, int)>(methods[1 + 0x90 / 8])(page, 0, 0);
  return page;
}

void create_force_pager(void *page) {
  auto &view = force_view(page);
  auto *group = static_cast<std::byte *>(page) + 0x140;
  for (int slot = 1; slot <= 2; ++slot) {
    const int x = slot == 1 ? 878 : 1174;
    auto *button = reinterpret_cast<void *(*)(std::size_t)>(native_ui_module + 0xEE70)(0x1E0);
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1694A10)(button);
    reinterpret_cast<void (*)(void *, int, int, int, int, void *)>(native_ui_module + 0x16945C0)(
        button, x, 763, 142, 48, page);
    reinterpret_cast<void (*)(void *, int, void *, int, int)>(native_ui_module + 0x1D16AA0)(group, slot, button, 0x14, 1);
    const auto *table = native_field<std::uintptr_t *>(button, 0);
    reinterpret_cast<void (*)(void *, const wchar_t *)>(table[0x298 / 8])(button, slot == 1 ? L"이전" : L"다음");
    native_field<int>(button, 0x88) = slot;
    native_field<int>(button, 0x8C) = 1;
    std::function<void(void *)> clicked = [page, slot](void *) {
      auto &current = force_view(page);
      current.index = std::clamp(current.index + (slot == 1 ? -1 : 1), 0, current.count - 1);
      refresh_force_details(page, current.force);
    };
    reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(button, 0x7FFFFFFE, &clicked);
    (slot == 1 ? view.previous : view.next) = button;
  }
}
