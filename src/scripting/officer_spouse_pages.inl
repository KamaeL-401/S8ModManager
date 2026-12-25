// Pages for the spouses on the officer dialog's relation tab. The game draws the first three of a man's
// spouses and a woman's first (1CC57B0), and only that function asks 6AEF70 for the list. Leaving one page
// of the list for it draws the others; the pager appears only when there are more than fit.
// The game's own tab stays as it is until a mod asks for the pages (SetSpousePages).
bool spouse_pages_enabled = false;
int spouse_pager_palette = 0;

struct SpousePages {
  void *dialog = nullptr, *layout = nullptr; // InfoBloodRelationLayout
  void *officer = nullptr, *pager = nullptr;
  int index = 0, count = 1;
  bool down = false, pressed = false;
};

std::unordered_map<void *, SpousePages> spouse_pages; // key: the relation tab
thread_local SpousePages *spouse_pages_filling = nullptr;
ui_detail::Hook relation_refresh_hook{}, relation_destroy_hook{}, spouse_list_hook{};

constexpr int spouse_pager_top = 2, spouse_pager_width = 96, spouse_pager_height = 28;

// Right of the spouse heading, which is the middle block. The English layout is taller and its columns differ.
int spouse_pager_left(void *layout) {
  return native_field<int>(layout, 0x2C) > 143 ? 416 : 388;
}

void native_spouse_list(void *unused, void *officer, void *list) {
  reinterpret_cast<void (*)(void *, void *, void *)>(spouse_list_hook.original)(unused, officer, list);
  auto *pages = spouse_pages_filling;
  const auto *handle = native_field<std::uint32_t *>(list, 8);
  if (!spouse_pages_enabled || !pages || !handle)
    return;

  std::vector<void *> spouses;
  auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
  for (void *node = heads[*handle]; node; node = native_field<void *>(node, 8))
    spouses.push_back(native_field<void *>(node, 0));

  const std::size_t shown = native_field<std::uint8_t>(officer, 0x30) == 0 ? 3 : 1;
  pages->count = std::max(1, static_cast<int>((spouses.size() + shown - 1) / shown));
  pages->index = std::min(pages->index, pages->count - 1);
  if (pages->count == 1)
    return;

  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10A20)(list); // empties it
  const auto first = pages->index * shown;
  const auto last = std::min(first + shown, spouses.size());
  for (auto i = first; i < last; ++i) {
    if (auto **slot = reinterpret_cast<void **(*)(void *, std::uint32_t, std::uint8_t)>(native_ui_module + 0x11050)(
            reinterpret_cast<void *>(native_ui_module + 0x34C8620), *handle, 1))
      *slot = spouses[i];
  }
}

void label_spouse_pager(SpousePages &pages) {
  if (pages.count > 1 && !pages.pager) {
    auto *nodes = native_field<std::byte *>(native_field<void *>(pages.layout, 0x98), 0x10) + 0x18;
    const auto *methods = native_field<std::uintptr_t *>(nodes, 0);
    const auto count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
    reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 1);
    pages.pager = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
        native_ui_module + 0x1EDAB20)(pages.layout, spouse_pager_left(pages.layout), spouse_pager_top,
                                      spouse_pager_width, spouse_pager_height, L"");
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(
        pages.pager, (std::uint64_t{20} << 25) | 0x10);
  }

  if (!pages.pager)
    return;

  const auto text = std::format(L"◀ {}/{} ▶", pages.index + 1, pages.count);
  reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(pages.pager, text.c_str());
  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(pages.pager, spouse_pager_palette);
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(pages.pager, pages.count > 1);
}

void native_relation_refresh(void *page, void *officer, void *a3, void *a4) {
  const auto original = reinterpret_cast<void (*)(void *, void *, void *, void *)>(relation_refresh_hook.original);
  if (!officer) {
    original(page, officer, a3, a4);
    return;
  }

  auto &pages = spouse_pages[page];
  pages.dialog = native_field<void *>(page, 8);
  pages.layout = native_field<void *>(page, 0x1C8);
  if (std::exchange(pages.officer, officer) != officer)
    pages.index = 0;

  pages.count = 1; // the game does not ask for the list while the spouses are still unknown
  auto *previous = std::exchange(spouse_pages_filling, &pages);
  original(page, officer, a3, a4);
  spouse_pages_filling = previous;
  label_spouse_pager(pages);
}

void *native_relation_destroy(void *page, unsigned flags) {
  spouse_pages.erase(page);
  return reinterpret_cast<void *(*)(void *, unsigned)>(relation_destroy_hook.original)(page, flags);
}

void update_spouse_pages(void *dialog) {
  if (!spouse_pages_enabled)
    return;

  const auto interactive = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1EDE760);
  for (auto &[page, pages] : spouse_pages) {
    if (pages.dialog != dialog || pages.count < 2)
      continue;

    std::int64_t x{}, y{};
    if (!interactive(pages.layout) || !game_cursor(x, y)) {
      pages.pressed = false;
      continue;
    }

    x -= static_cast<std::int64_t>(native_field<float>(pages.layout, 0x20)) + spouse_pager_left(pages.layout);
    y -= static_cast<std::int64_t>(native_field<float>(pages.layout, 0x24)) + spouse_pager_top;
    const bool inside = x >= 0 && x < spouse_pager_width && y >= 0 && y < spouse_pager_height;
    const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (down == std::exchange(pages.down, down))
      continue;
    if (down) {
      pages.pressed = inside;
      continue;
    }
    if (!std::exchange(pages.pressed, false) || !inside)
      continue;

    const int step = x < spouse_pager_width / 2 ? pages.count - 1 : 1;
    pages.index = (pages.index + step) % pages.count;
    auto *previous = std::exchange(spouse_pages_filling, &pages);
    reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1CC57B0)(pages.layout, pages.officer);
    spouse_pages_filling = previous;
    label_spouse_pager(pages);
  }
}
