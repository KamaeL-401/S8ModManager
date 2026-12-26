// Engine menu resources and callbacks. Managed registrations supply all added items.
struct MenuRegistration {
  MenuSurface surface;
  int action, template_id, insert_after, native_id = -1;
  std::wstring label;
  int owner;
  bool hidden = false; // SetMenuHidden: 등록은 두고 메뉴에서만 뺀다.
  bool disabled = false; // SetMenuHidden 2: 메뉴에 두되 고를 수 없게 한다(평정 「계략」 칸과 시설 메뉴).
  std::wstring reason;    // 고를 수 없는 까닭. 시설 메뉴는 마우스를 올리면 설명 띠에 보인다.
};

std::vector<MenuRegistration> menu_registrations;
std::atomic<bool> application_ready{false};

#include "native_window.inl"

struct NativeMenuControl {
  std::int32_t type, x, y, width, height, padding;
  std::uint64_t text_id;
  const wchar_t *text;
  std::array<std::byte, 0x38> properties;
};

static_assert(sizeof(NativeMenuControl) == 0x60);
ui_detail::Hook title_menu_hook{}, edit_menu_hook{}, function_menu_hook{}, navigation_hook{};
ui_detail::Hook palace_menu_hook{}, shrine_menu_hook{}, tavern_menu_hook{}, workshop_menu_hook{}, residence_menu_hook{}, market_menu_hook{}, camp_menu_hook{}, exchange_bar_layout_hook{}, exchange_update_hook{}, city_command_click_hook{},
    facility_pad_links_hook{}, facility_pad_first_hook{}, facility_pad_panes_hook{};
ui_detail::Hook city_command_hover_hook{};
ui_detail::Hook city_command_update_hook{};
ui_detail::Hook title_layout_update_hook{}, title_layout_hide_hook{};
bool title_screen_announced = false;
ui_detail::Hook recruitment_update_hook{}, recruitment_close_hook{};
ui_detail::Hook sortie_detail_layout_hook{};
thread_local void *tavern_click_context = nullptr;
thread_local bool opening_private_recruitment = false;
void *private_recruitment_scene = nullptr;

void update_sortie_private_troops(void *scene);
void update_sortie_battle_group(void *scene);

void native_sortie_detail_layout(void *scene, void *argument) {
  reinterpret_cast<void (*)(void *, void *)>(sortie_detail_layout_hook.original)(scene, argument);
  if (native_field<int>(scene, 0x150) != 229)
    return;

  const auto panes = native_field<void **>(scene, 0x148);
  if (!panes || !panes[110] || !panes[111] || !panes[112] || !panes[113] || !panes[114] ||
      !panes[115] || !panes[116] || !panes[117] ||
      std::none_of(menu_registrations.begin(), menu_registrations.end(), [](const MenuRegistration &menu) {
        return menu.surface == MenuSurface::Tavern && menu.label == L"사병 모집";
      }))
    return;

  const auto move = reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640);
  const auto scale = reinterpret_cast<void (*)(void *, int, double)>(native_ui_module + 0xAAB2E0);
  if (native_field<float>(panes[110], 0xF4) == 1.0f) {
    constexpr double section_scale = 171.0 / 520.0;
    scale(panes[114], 6, section_scale);
    move(panes[114], 283.0f, 722.0f);
    scale(panes[110], 6, section_scale);
    move(panes[110], 632.0f, 722.0f);
    constexpr float ship_button_left = 467.0f;
    constexpr float equipment_button_top = 730.0f;
    move(panes[111], ship_button_left, equipment_button_top);
    // The sortie scene keeps input buttons separately from its rendered panes.
    struct ButtonBinding {
      void *button;
      std::array<std::byte, 16> navigation;
    };
    const auto *buttons = native_field<ButtonBinding *>(scene, 0x1A8);
    const auto *end = native_field<ButtonBinding *>(scene, 0x1B0);
    for (; buttons != end; ++buttons) {
      auto *button = buttons->button;
      if (button && native_field<std::uintptr_t>(button, 0) == native_ui_module + 0x25FA310 &&
          native_field<float>(button, 0x20) == 114.0f && native_field<float>(button, 0x24) == 802.0f &&
          native_field<int>(button, 0x28) == 152 && native_field<int>(button, 0x2C) == 48) {
        native_field<float>(button, 0x20) = ship_button_left;
        native_field<float>(button, 0x24) = equipment_button_top;
      }
    }
    move(panes[112], 657.0f, 736.0f);
    move(panes[113], 691.0f, 738.0f);
    move(panes[115], 114.0f, equipment_button_top);
    move(panes[116], 308.0f, 736.0f);
    move(panes[117], 342.0f, 738.0f);
  }
  update_sortie_private_troops(scene);
  update_sortie_battle_group(scene);
}

void native_recruitment_update(void *scene) {
  if (scene == private_recruitment_scene && native_field<int>(scene, 0x30) == 3) {
    native_field<int>(scene, 0x30) = 4;
    dispatch_mod_event(Event::PrivateRecruitmentConfirmed, 0);
    return;
  }
  reinterpret_cast<void (*)(void *)>(recruitment_update_hook.original)(scene);
}

void native_recruitment_close(void *scene) {
  if (scene == private_recruitment_scene) {
    private_recruitment_scene = nullptr;
    dispatch_mod_event(Event::PrivateRecruitmentConfirmed, 0, -1);
  }
  reinterpret_cast<void (*)(void *)>(recruitment_close_hook.original)(scene);
}
ui_detail::Hook officer_tabs_hook{}, officer_tab_changed_hook{}, officer_info_destroy_hook{}, officer_info_close_hook{},
    officer_info_update_hook{};
extern std::atomic<bool> privileged_march_pending;

constexpr int officer_details_tab_index = 2; // the first mod tab; the others follow it
constexpr std::size_t officer_details_tab_limit = 4;
constexpr int officer_button_slots = 12;
constexpr int officer_page_buttons = static_cast<int>(officer_details_tab_limit) * officer_button_slots;
constexpr int officer_badge_left = 964;
constexpr int officer_badge_pitch = 236;
constexpr int officer_badge_width = 216;
constexpr int officer_battle_badge_count = 4;
constexpr int officer_title_badge = 10;
constexpr int officer_badge_count = officer_title_badge + 1;
constexpr int officer_details_sections = 5;
constexpr int officer_tooltip_width = 408;
// Pane height for each tooltip size; the description area grows with it. Long effect
// descriptions use the tall one so a fourth or fifth line is not cut off.
constexpr std::array<int, 2> officer_tooltip_heights{126, 178};
constexpr int officer_tooltip_text_margin = 52;
// A description line holds about this many characters at the tooltip font.
constexpr std::size_t officer_tooltip_line_chars = 23;
constexpr std::size_t officer_tooltip_short_lines = 3;
constexpr int officer_section_header_height = 40;
constexpr int officer_section_content_top = 50;
constexpr int officer_effect_row_pitch = 58;
constexpr int officer_effect_columns = 2;
constexpr int officer_effect_rows =
    (officer_title_badge - officer_battle_badge_count + officer_effect_columns - 1) / officer_effect_columns;
constexpr int officer_section_bounds[officer_details_sections][4]{
    {940, 232, 368, 128},
    {1320, 232, 400, 273},
    {940, 377, 368, 128},
    {940, 522, 780, 128},
    {940, 667, 780, 88}};
static_assert(officer_section_content_top + (officer_effect_rows - 1) * officer_effect_row_pitch + 32
              <= officer_section_bounds[1][3]);

POINT officer_badge_position(int slot) {
  if (slot == officer_title_badge)
    return {officer_badge_left, officer_section_bounds[0][1] + officer_section_content_top};
  if (slot == 0)
    return {officer_badge_left, officer_section_bounds[2][1] + officer_section_content_top};
  if (slot < officer_battle_badge_count)
    return {officer_badge_left + (slot - 1) * officer_badge_pitch,
            officer_section_bounds[3][1] + officer_section_content_top};
  const int effect = slot - officer_battle_badge_count;
  return {officer_section_bounds[1][0] + 24 + (effect % officer_effect_columns) * 186,
          officer_section_bounds[1][1] + officer_section_content_top +
              (effect / officer_effect_columns) * officer_effect_row_pitch};
}

int officer_badge_display_width(int slot) {
  return slot >= officer_battle_badge_count && slot < officer_title_badge ? 174 : officer_badge_width;
}
struct OfficerDrawing {
  enum Layer : std::size_t { background, band, picture, text, layers };
  std::array<std::vector<void *>, layers> panes;
  std::array<std::size_t, layers> used{};
  std::vector<int> sprites; // the game picture each picture pane was last set to
  std::vector<OfficerArea> areas;
  int pressed = -1;
  bool down = false;
};

struct OfficerDetailsPage {
  struct Badge {
    void *pane = nullptr;
    void *label = nullptr;
    std::wstring description;
  };
  void *owner; // the tab strip
  void *dialog;
  void *basic_page;
  std::vector<int> tabs; // tab numbers in strip order, as they were when the dialog opened
  void *button_page = nullptr;
  int tab = 0; // the number of the mod tab on screen
  std::array<void *, officer_page_buttons> buttons{}; // by tab, then slot
  std::array<void *, 4> basic_sections{};
  std::array<bool, 4> basic_sections_visible{};
  std::array<void *, officer_details_sections> backgrounds{};
  std::array<void *, officer_details_sections> header_bands{};
  std::array<void *, officer_details_sections> headings{};
  std::array<void *, officer_details_sections> values{};
  std::array<Badge, officer_badge_count> badges{};
  std::unordered_map<std::wstring, NativeCanvas::Image> badge_images;
  // The tooltip panel image is translucent, so it is stacked to hide the sections beneath it.
  struct Tooltip {
    std::array<void *, 3> backgrounds{};
    void *heading = nullptr;
    void *text = nullptr;
  };
  std::array<Tooltip, officer_tooltip_heights.size()> badge_tooltips{};
  int hovered_badge = -1;
  // A badge created after the tooltip is drawn over it, so the tooltip is rebuilt last.
  OfficerDrawing drawing;
  std::vector<int> original_tabs;
  int selected_tab = 0, drawn_tab = -1, drawn_officer = -1;
  unsigned revision = 0;
  std::vector<int> area_owners;
  bool tooltip_behind_badge = false;
  bool visible = false;
};

std::map<int, std::wstring> officer_details_tabs; // by tab number (script_host.cpp)
std::unordered_set<void *> officer_basic_pages;
std::unordered_map<void *, OfficerDetailsPage> officer_details_pages;
thread_local std::array<std::wstring, officer_details_sections> *officer_details_response = nullptr;
thread_local OfficerDetailsPage *officer_details_badge_page = nullptr;

// One extra row under 지휘 on the officer dialog's basic tab (RegisterOfficerBasicRow).
// Two text panes copy the 지휘 pair's format (section 1, panes 28 and 29); the value comes
// from the mod through OfficerBasicRowRequested each time the game fills the basic tab.
std::wstring officer_basic_row_label;
struct OfficerBasicRow {
  void *dialog = nullptr, *basic_page = nullptr, *label = nullptr, *value = nullptr;
};
std::unordered_map<void *, OfficerBasicRow> officer_basic_rows; // key: the tab group
thread_local std::wstring *officer_basic_row_response = nullptr;
ui_detail::Hook officer_basic_refresh_hook{};
// Section-local coordinates: 지휘 is at (260,124) with its value ending at 466; rows are 39 apart.
constexpr int officer_basic_row_top = 163, officer_basic_row_height = 28;
constexpr int officer_basic_label_left = 260, officer_basic_value_right = 466;

void fill_officer_basic_row(OfficerBasicRow &row, void *person) {
  const auto set_visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  const auto set_text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
  auto *section = native_field<std::byte *>(row.basic_page, 0x1B8);
  if (!section || native_field<int>(section, 0x150) < 30)
    return;
  auto **panes = native_field<std::byte **>(section, 0x148);
  if (!row.label) {
    const auto create_text = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
        native_ui_module + 0x1EDAB20);
    void **made[]{&row.label, &row.value};
    for (int i = 0; i < 2; ++i) {
      auto *source = panes[28 + i];
      // The 지휘 boxes fit two letters; the row label and title need about twice that.
      const int width = native_field<std::uint16_t>(source, 0xF0) * 2;
      // Made inside the section like the 지휘 panes: the section draws as its own layer over the
      // dialog, so a dialog-level pane ends up behind it once the section redraws.
      auto *pane = static_cast<std::byte *>(create_text(
          section, i == 0 ? officer_basic_label_left : officer_basic_value_right - width, officer_basic_row_top,
          width, officer_basic_row_height, L""));
      // Colours, font scale and alignment of the 지휘 pane (its text format block).
      std::memcpy(pane + 0x1B8, source + 0x1B8, 0x264 - 0x1B8);
      *made[i] = pane;
    }
  }
  std::wstring value;
  if (person) {
    auto *previous = std::exchange(officer_basic_row_response, &value);
    dispatch_mod_event(Event::OfficerBasicRowRequested, 0, native_field<std::uint16_t>(person, 8));
    officer_basic_row_response = previous;
  }
  set_text(row.label, officer_basic_row_label.c_str());
  set_text(row.value, value.c_str());
  set_visible(row.label, !value.empty());
  set_visible(row.value, !value.empty());
}

void native_officer_basic_refresh(void *basic_page, void *person, void *a3, void *a4) {
  reinterpret_cast<void (*)(void *, void *, void *, void *)>(officer_basic_refresh_hook.original)(
      basic_page, person, a3, a4);
  for (auto &[owner, row] : officer_basic_rows)
    if (row.basic_page == basic_page)
      fill_officer_basic_row(row, person);
}

#include "force_details_tab.inl"
#include "officer_details_buttons.inl"
#include "officer_details_drawing.inl"
#include "officer_spouse_pages.inl"

void native_officer_tabs(void *owner, int x, int y, void *dialog, const wchar_t **labels,
                         void **pages, int count, int flags, void *action) {
  const auto original = reinterpret_cast<void (*)(void *, int, int, void *, const wchar_t **, void **, int, int,
                                                   void *)>(officer_tabs_hook.original);
  if (!force_details_label.empty() && count == 2 && dialog && pages && labels &&
      native_field<std::uintptr_t>(dialog, 0) == native_ui_module + 0x27008A0 &&
      pages == reinterpret_cast<void **>(static_cast<std::byte *>(dialog) + 0x618)) {
    if (void *extra = make_force_details_page(dialog)) {
      const wchar_t *names[]{labels[0], labels[1], force_details_label.c_str()};
      void *contents[]{pages[0], pages[1], extra};
      original(owner, x, y, dialog, names, contents, 3, flags, action);
      return;
    }
  }
  if ((officer_details_tabs.empty() && officer_basic_row_label.empty() && officer_overlays.empty()) ||
      count < 4 || count > 6 || !labels || !pages || !dialog ||
      native_field<std::uintptr_t>(dialog, 0) != native_ui_module + 0x25AA848) {
    original(owner, x, y, dialog, labels, pages, count, flags, action);
    return;
  }
  const auto basic = officer_basic_pages.extract(pages[0]);
  if (basic.empty() && officer_overlays.empty()) {
    original(owner, x, y, dialog, labels, pages, count, flags, action);
    return;
  }
  if (!basic.empty() && !officer_basic_row_label.empty()) {
    auto &row = officer_basic_rows.insert_or_assign(owner, OfficerBasicRow{dialog, basic.value()}).first->second;
    fill_officer_basic_row(row, native_field<void *>(owner, 0x158));
  }
  OfficerDetailsPage page{owner, dialog, pages[0]};
  constexpr std::wstring_view names[]{L"기본", L"기능", L"위명", L"가족정보", L"관계", L"열전"};
  for (int i = 0; i < count; ++i) {
    const std::wstring_view label = labels[i] ? labels[i] : L"";
    auto found = std::ranges::find(names, label);
    page.original_tabs.push_back(found != std::end(names) ? static_cast<int>(found - names) :
                                 count == 6 ? i : count == 4 ? std::array{0, 2, 4, 5}[i] : -1);
  }
  if (officer_details_tabs.empty() || basic.empty() || count != 4) {
    if (!officer_overlays.empty())
      officer_details_pages.insert_or_assign(owner, std::move(page));
    original(owner, x, y, dialog, labels, pages, count, flags, action);
    return;
  }
  std::vector<const wchar_t *> tab_labels(labels, labels + count);
  std::vector<void *> tab_pages(pages, pages + count);
  for (const auto &[number, label] : officer_details_tabs) {
    const auto place = officer_details_tab_index + static_cast<int>(page.tabs.size());
    tab_labels.insert(tab_labels.begin() + place, label.c_str());
    tab_pages.insert(tab_pages.begin() + place, pages[0]);
    page.tabs.push_back(number);
  }

  page.button_page = make_officer_button_page(dialog);
  original(owner, x, y, dialog, tab_labels.data(), tab_pages.data(), static_cast<int>(tab_labels.size()), flags,
           action);

  // The native button group retains every tab. The officer dialog still owns four pages.
  std::copy_n(pages, count, native_field<void **>(owner, 0x148));
  native_field<int>(owner, 0x150) = count;
  officer_details_pages.insert_or_assign(owner, std::move(page));
}

void hide_officer_details(OfficerDetailsPage &page);
void show_officer_details(OfficerDetailsPage &page);

void native_officer_tab_changed(void *closure, void **source) {
  const auto original = reinterpret_cast<void (*)(void *, void **)>(officer_tab_changed_hook.original);
  void *owner = native_field<void *>(closure, 8);
  if (const auto row = officer_basic_rows.find(owner); row != officer_basic_rows.end() && row->second.label) {
    // The row belongs to the basic tab only; refilling it on return also restores its visibility.
    const auto set_visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
    set_visible(row->second.label, false);
    set_visible(row->second.value, false);
    if (native_field<int>(source[0], 0x88) == 0)
      fill_officer_basic_row(row->second, native_field<void *>(owner, 0x158));
  }

  const auto entry = officer_details_pages.find(owner);
  if (entry == officer_details_pages.end()) {
    original(closure, source);
    return;
  }

  auto &page = entry->second;
  auto &index = native_field<int>(source[0], 0x88);
  const int selected = index;
  const int mod_tab = selected - officer_details_tab_index;
  const int mod_tabs = static_cast<int>(page.tabs.size());
  const bool shows_mod_tab = mod_tab >= 0 && mod_tab < mod_tabs;
  hide_officer_drawing(page);
  page.drawn_tab = -1;
  hide_officer_details(page);

  index = shows_mod_tab ? 0 : mod_tab < 0 ? selected : selected - mod_tabs;
  page.selected_tab = shows_mod_tab ? -1 : index;
  original(closure, source);
  index = selected;
  if (!shows_mod_tab)
    return;

  page.tab = page.tabs[mod_tab];
  show_officer_details(page);
}

void set_section_visible(void *section, bool visible) {
  const auto *methods = native_field<std::uintptr_t *>(section, 0);
  reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(section, visible);
}

void hide_officer_details(OfficerDetailsPage &page) {
  const auto set_visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  if (page.visible) {
    for (std::size_t i = 0; i < page.basic_sections.size(); ++i) {
      if (void *section = page.basic_sections[i])
        set_section_visible(section, page.basic_sections_visible[i]);
    }

    for (void *pane : page.backgrounds)
      set_visible(pane, false);
    for (void *pane : page.header_bands)
      set_visible(pane, false);
    for (void *pane : page.headings)
      set_visible(pane, false);
    for (void *pane : page.values)
      set_visible(pane, false);

    for (auto &badge : page.badges)
      if (badge.pane) {
        set_visible(badge.pane, false);
        if (badge.label)
          set_visible(badge.label, false);
        badge.description.clear();
      }

    for (auto &tooltip : page.badge_tooltips) {
      for (void *pane : tooltip.backgrounds)
        set_visible(pane, false);
      set_visible(tooltip.heading, false);
      set_visible(tooltip.text, false);
    }

    hide_officer_drawing(page);
    hide_officer_buttons(page);
    page.hovered_badge = -1;
    page.visible = false;
  }
}

void show_officer_details(OfficerDetailsPage &page) {
  void *owner = page.owner, *dialog = page.dialog;
  const auto set_visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  if (!page.values[0]) {
    void *resource = native_field<void *>(dialog, 0x98);
    void *scene = native_field<void *>(resource, 0x10);
    void *nodes = static_cast<std::byte *>(scene) + 0x18;
    const auto *vtable = native_field<std::uintptr_t *>(nodes, 0);

    const auto reserve_node = [&] {
      const auto count = reinterpret_cast<std::size_t (*)(void *)>(vtable[3])(nodes);
      reinterpret_cast<void (*)(void *, std::size_t)>(vtable[12])(nodes, count + 1);
    };

    const auto create_image = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(
        native_ui_module + 0x1ED5570);
    const auto create_text = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
        native_ui_module + 0x1EDAB20);
    const auto style = reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550);
    const auto palette = reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0);
    constexpr int offsets[]{0x1B0, 0x1B8, 0x1C0, 0x1C8};
    for (std::size_t i = 0; i < page.basic_sections.size(); ++i)
      page.basic_sections[i] = native_field<void *>(page.basic_page, offsets[i]);

    for (std::size_t i = 0; i < page.values.size(); ++i) {
      const auto &[left, top, width, height] = officer_section_bounds[i];
      reserve_node();
      page.backgrounds[i] = create_image(dialog, left, top + officer_section_header_height,
                                         width, height - officer_section_header_height, 0x452);
      reserve_node();
      page.header_bands[i] = create_image(dialog, left, top, width, officer_section_header_height, 0x42);
      reserve_node();
      page.headings[i] = create_text(dialog, left + 44, top + 7, width - 60, 28, L"");
      style(page.headings[i], 0x38000001);
      palette(page.headings[i], 0);
      reserve_node();

      void *pane = create_text(dialog, left + 24, top + officer_section_content_top,
                               width - 48, height - officer_section_content_top, L"");
      page.values[i] = pane;
      style(pane, (std::uint64_t{26} << 25) | 1);
      palette(pane, 1);
    }
  }

  std::array<std::wstring, officer_details_sections> values{};
  void *person = native_field<void *>(owner, 0x158);
  if (person) {
    auto *previous = std::exchange(officer_details_response, &values);
    auto *previous_badge_page = std::exchange(officer_details_badge_page, &page);
    dispatch_mod_event(Event::OfficerDetailsRequested, page.tab << 8,
                       native_field<std::uint16_t>(person, 8));
    officer_details_badge_page = previous_badge_page;
    officer_details_response = previous;
  }

  if (!page.badge_tooltips[0].text || page.tooltip_behind_badge) {
    page.tooltip_behind_badge = false;
    auto *scene = native_field<std::byte *>(native_field<void *>(dialog, 0x98), 0x10);
    auto *nodes = scene + 0x18;
    const auto *methods = native_field<std::uintptr_t *>(nodes, 0);

    const auto reserve_node = [&] {
      const auto count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
      reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 1);
    };

    const auto create_text = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
        native_ui_module + 0x1EDAB20);
    const auto style = reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550);
    const auto palette = reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0);

    for (std::size_t size = 0; size < page.badge_tooltips.size(); ++size) {
      auto &tooltip = page.badge_tooltips[size];
      const int height = officer_tooltip_heights[size];

      for (void *&pane : tooltip.backgrounds) {
        reserve_node();
        pane = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(
            native_ui_module + 0x1ED5570)(dialog, 0, 0, officer_tooltip_width, height, 0x452);
      }

      reserve_node();
      tooltip.heading = create_text(dialog, 0, 0, officer_tooltip_width - 32, 30, L"");
      style(tooltip.heading, (std::uint64_t{25} << 25) | 1);
      palette(tooltip.heading, 1);
      reserve_node();
      tooltip.text = create_text(dialog, 0, 0, officer_tooltip_width - 32, height - officer_tooltip_text_margin, L"");
      style(tooltip.text, (std::uint64_t{20} << 25) | 1);
      palette(tooltip.text, 1);
    }

    for (auto &tooltip : page.badge_tooltips) {
      for (void *pane : tooltip.backgrounds)
        set_visible(pane, false);
      set_visible(tooltip.heading, false);
      set_visible(tooltip.text, false);
    }
  }

  const auto set_text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
  for (std::size_t i = 0; i < page.basic_sections.size(); ++i) {
    if (void *section = page.basic_sections[i]) {
      page.basic_sections_visible[i] = (native_field<std::uint32_t>(section, 0x40) & 1) != 0;
      set_section_visible(section, false);
    }
  }

  for (std::size_t i = 0; i < page.values.size(); ++i) {
    const auto line = values[i].find(L'\n');
    set_text(page.headings[i], values[i].substr(0, line).c_str());
    set_text(page.values[i], line == std::wstring::npos ? L"" : values[i].c_str() + line + 1);
    const bool visible = !values[i].empty();
    set_visible(page.backgrounds[i], visible);
    set_visible(page.header_bands[i], visible);
    set_visible(page.headings[i], visible);
    set_visible(page.values[i], visible);
  }

  page.visible = true;
}

void update_officer_badge_tooltips() {
  for (auto &[owner, page] : officer_details_pages) {
    if (!page.visible)
      continue;
    int hovered = -1;
    std::int64_t x = 0, y = 0;
    if (game_cursor(x, y)) {
      for (int i = 0; i < officer_badge_count; ++i) {
        const auto &badge = page.badges[i];
        const auto [left, top] = officer_badge_position(i);
        const int height = i < officer_battle_badge_count || i == officer_title_badge ? 50 : 32;
        if (!badge.description.empty() &&
            x >= left && x < left + officer_badge_display_width(i) && y >= top && y < top + height) {
          hovered = i;
          break;
        }
      }
    }
    if (hovered == std::exchange(page.hovered_badge, hovered))
      continue;
    std::size_t shown_size = page.badge_tooltips.size();
    if (hovered >= 0) {
      const auto &description = page.badges[hovered].description;
      const auto split = description.find(L'\n');
      const std::wstring_view body = split == std::wstring::npos ? std::wstring_view{} : std::wstring_view{description}.substr(split + 1);
      const std::size_t lines = (body.size() + officer_tooltip_line_chars - 1) / officer_tooltip_line_chars;
      shown_size = lines > officer_tooltip_short_lines ? 1 : 0;
      const auto &tooltip = page.badge_tooltips[shown_size];
      const auto [left, top] = officer_badge_position(hovered);
      const int height = hovered < officer_battle_badge_count || hovered == officer_title_badge ? 50 : 32;
      const auto center = left + officer_badge_display_width(hovered) / 2;
      // The portrait is drawn above this page, so the tooltip stays right of it.
      const long sections_left = officer_section_bounds[0][0];
      const int x = static_cast<int>(std::clamp(center - officer_tooltip_width / 2, sections_left,
                                              1920L - officer_tooltip_width - 12));
      const int y = top + height + 8;
      const auto move = reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640);
      for (void *pane : tooltip.backgrounds)
        move(pane, static_cast<float>(x), static_cast<float>(y));
      move(tooltip.heading, static_cast<float>(x + 16), static_cast<float>(y + 12));
      move(tooltip.text, static_cast<float>(x + 16), static_cast<float>(y + 48));
      const auto set_text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
      set_text(tooltip.heading, description.substr(0, split).c_str());
      set_text(tooltip.text, std::wstring{body}.c_str());
    }
    const auto show = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
    for (std::size_t size = 0; size < page.badge_tooltips.size(); ++size) {
      const auto &tooltip = page.badge_tooltips[size];
      const bool visible = size == shown_size;
      for (void *pane : tooltip.backgrounds)
        show(pane, visible);
      show(tooltip.heading, visible);
      show(tooltip.text, visible);
    }
  }
}

// The officer info dialog's per-frame update (vtable slot 1). The tooltips must follow the
// cursor wherever the dialog is open, not only over the city screen.
void native_officer_info_updated(void *dialog, void *argument) {
  reinterpret_cast<void (*)(void *, void *)>(officer_info_update_hook.original)(dialog, argument);
  update_officer_badge_tooltips();
  update_spouse_pages(dialog);
  sync_officer_button_page(dialog);
  update_officer_drawing(dialog);
}

void native_officer_info_closed(void *dialog) {
  close_officer_button_page(dialog);
  reinterpret_cast<void (*)(void *)>(officer_info_close_hook.original)(dialog);
}

void *native_officer_info_destroy(void *dialog, unsigned flags) {
  close_officer_button_page(dialog);
  auto *result = reinterpret_cast<void *(*)(void *, unsigned)>(officer_info_destroy_hook.original)(dialog, flags);
  std::erase_if(officer_basic_rows, [dialog](const auto &entry) { return entry.second.dialog == dialog; });
  std::erase_if(officer_details_pages, [dialog](const auto &entry) {
    if (entry.second.dialog != dialog)
      return false;
    for (const auto &entry_image : entry.second.badge_images) {
      auto *atlas = entry_image.second.atlas;
      if (--native_field<std::uint32_t>(atlas, 8) == 0) {
        const auto *methods = native_field<std::uintptr_t *>(atlas, 0);
        reinterpret_cast<void (*)(void *)>(methods[3])(atlas);
      }
    }
    return true;
  });
  return result;
}

bool ensure_application(bool refresh = false) {
  if (!application_ready || (refresh && !native_ui_active.load(std::memory_order_acquire))) {
    {
      std::lock_guard lock(native_ui_mutex);
      native_ui_session.source = native_ui_publication;
    }
    application_ready = dispatch_mod_event(Event::Configure, 0, refresh ? 1 : 0);
  }
  return application_ready;
}

void work_window_slots(void *pane, const void *slots, void *owner);
bool work_card_slot_list(void *group, const NativeMenuControl *controls, void *owner);
void refresh_work_research_command(void *layout);
extern bool work_research_button;
constexpr std::uint16_t work_research_button_id = 0xFF20; // 공방 「연구」, outside the mod menus' 0xFF00~0xFF1F
bool work_research_assigned();
void label_work_research_button(void *button);
void launch_work_research(void *callback, void (*original)(void *, void **));
void work_command_pressed();
// 구주의 번영 공사 중인 시설의 「건설」과 빈 판(city_facility_sites.inl).
constexpr std::uint16_t construction_button_id = 0xFF21;
void launch_construction_run(void *callback, void **argument, void (*original)(void *, void **));
const wchar_t *construction_reason(void *button);
std::uint8_t construction_menu(void *button);
void steer_city_spare(void *panel);
void refresh_city_site(void *layout);
void refresh_night_facility(void *layout);
// City gate command 0x5A dispatches to the personal outing state (13).
constexpr std::uint16_t city_outing_command = 0x5A;
bool city_facilities_at_night();
const wchar_t *night_blocked_command_reason(int command);
extern void *city_updating;

// 도시정보 「기본」 쪽(칸 표 2700508, 50칸). 2026-11-26 칸 표 기록으로 본 배치(쪽 좌표, 줄 간격 40):
//   24 금 칸(금·계절수입·계절지출·계절수지), 12 군량 칸(y 570, 높이 182): 13·14 군량, 16·17 연수입, 18 구분선,
//   19·20 연지출, 21 구분선, 22·23 연수지. 1 병사 칸(y 762, 높이 142): 2~5 병사 값(5 정규군, 4 「/」, 3 상한),
//   6 머리 구분선, 7·8 병역인구, 9 구분선, 10·11 계절수입.
// 연지출 줄을 빼고 연수지를 그 자리로 올려 군량 칸을 한 줄 줄이고, 병사 칸을 그만큼 올려 한 줄 늘린 뒤 맨 아래에
// 사병 줄을 둔다. 게임은 값을 칸 번호로 써넣으므로 순서는 그대로 둔다. 칸 표 끝에 칸을 덧붙이면 만들어지지 않아
// (2026-11-26 확인), 빠지는 연지출의 이름·값·구분선(19·20·21)을 사병 줄 자리로 옮겨 쓰고, 게임이 그 두 칸에
// 연지출 글자를 쓸 때 사병 글자로 바꿔 쓴다(city_private_text).
constexpr std::uintptr_t city_basic_page = 0x2700508;
constexpr int city_basic_count = 50, city_basic_row = 40;
constexpr int city_spent_label = 19, city_spent_value = 20, city_spent_rule = 21;
struct CityPrivateRow {
  void *page = nullptr, *label = nullptr, *value = nullptr;
};
CityPrivateRow city_private_row; // 도시정보는 한 번에 하나만 열린다
void *ai_world();
bool ai_is_city(void *world, void *candidate);
std::int64_t ai_city_held_privates(void *city);

template <class T> std::optional<T> menu_read(const void *address) {
  T value{};
  SIZE_T copied = 0;
  if (!address || !s8::platform::windows::read_self(address, &value, sizeof(value), &copied) ||
      copied != sizeof(value))
    return std::nullopt;
  return value;
}

void city_basic_controls(void *group, const NativeMenuControl *controls, int count, void *parent) {
  std::array<NativeMenuControl, city_basic_count> laid;
  std::copy_n(controls, laid.size(), laid.begin());
  laid[12].height -= city_basic_row;
  for (const int moved : {22, 23})
    laid[moved].y -= city_basic_row;
  laid[1].height += city_basic_row;
  for (int i = 1; i <= 11; ++i)
    laid[i].y -= city_basic_row;
  // 계절수입 줄(9 구분선, 10·11) 아래 같은 모양 자리로. 연지출 칸들은 계절수입 칸들과 크기가 같다.
  laid[city_spent_rule].y = laid[9].y + city_basic_row;
  laid[city_spent_label].y = laid[10].y + city_basic_row;
  laid[city_spent_value].y = laid[11].y + city_basic_row;
  s8_build_menu_controls(group, laid.data(), count, parent);

  // 칸 묶음(1D13E60): +0 칸 표 사본, +8 만든 칸 목록, +0x10 칸 수. 칸 목록은 원본 안에서 다 채워진다.
  city_private_row = {};
  if (native_field<int>(group, 0x10) != count) {
    log_trait(L"도시정보 사병 줄: 칸 수가 달라 붙이지 않음 " + std::to_wstring(native_field<int>(group, 0x10)));
    return;
  }
  auto **panes = native_field<void **>(group, 0x8);
  city_private_row = {parent, panes[city_spent_label], panes[city_spent_value]};
}

// 게임이 연지출 이름·값 칸에 글자를 쓰려 할 때 대신 쓸 사병 글자. 도시는 쪽 객체 안에서 찾는다.
thread_local std::wstring city_private_written;
// 첩보가 없는 도시면 게임이 값 칸에 「?」를 쓰므로 그대로 둔다(다른 줄과 같이 가린다).
const wchar_t *city_private_text(void *pane, const wchar_t *text) {
  const auto row = city_private_row;
  if (!pane || (pane != row.label && pane != row.value) ||
      menu_read<std::uintptr_t>(row.page).value_or(0) != native_ui_module + city_basic_page)
    return nullptr;
  if (pane == row.label)
    return L"사병";
  if (text && std::wcschr(text, L'?'))
    return nullptr;
  void *world = ai_world(), *city = nullptr;
  for (std::size_t offset = 8; offset < 0x400 && !city; offset += 8)
    if (auto *candidate = menu_read<void *>(static_cast<std::byte *>(row.page) + offset).value_or(nullptr);
        ai_is_city(world, candidate))
      city = candidate;
  if (!city) {
    log_trait(L"도시정보 사병 줄: 쪽 객체에서 도시를 찾지 못함");
    return L"";
  }
  city_private_written = std::to_wstring(ai_city_held_privates(city));
  return city_private_written.c_str();
}

void native_menu_controls(void *group, const NativeMenuControl *controls, int count, void *parent) {
  const auto original = &s8_build_menu_controls;
  if (!parent) {
    original(group, controls, count, parent);
    return;
  }
  // Load mods with the first game menu (the title menu), before "resume" can load
  // a save: the trait mod must publish its custom traits before the save is read.
  const auto type = native_field<std::uintptr_t>(parent, 0) - native_ui_module;
  if (type == city_basic_page && count == city_basic_count) {
    city_basic_controls(group, controls, count, parent);
    return;
  }
  // The work-support window and the governor's work-order window get slots for their research cards.
  if ((type == 0x271AAD8 || type == 0x271B040) && count == 0x1F) {
    work_window_slots(group, controls, parent);
    return;
  }
  // A research card of the work-order window gets a slot for its 「목표 선택」 button.
  if (type == 0x271AE00 && count == 0x27 && work_card_slot_list(group, controls, parent))
    return;
  if (opening_private_recruitment && type == 0x25E9878 && count == 18) {
    std::array<NativeMenuControl, 18> expanded;
    std::copy_n(controls, expanded.size(), expanded.begin());
    for (const int slot : {12, 14}) {
      auto &amount = expanded[slot];
      amount.x -= 100 - amount.width;
      amount.width = 100;
    }
    original(group, expanded.data(), count, parent);
    return;
  }
  if ((!officer_details_tabs.empty() || !officer_basic_row_label.empty() || !officer_overlays.empty()) && type == 0x26F9768 && count == 5) {
    original(group, controls, count, parent);
    officer_basic_pages.insert(parent);
    return;
  }
  if (type == 0x2590970 && count == 8) {
    EditWindowTrace trace("원본 편집창 생성", parent);
    log_trait(L"주인공 편집: 창 생성 시작");
    const bool ready = ensure_application(true);
    original(group, controls, count, parent);
    if (ready)
      bind_native_window(parent);
    log_trait(ready ? L"주인공 편집: 창 등록 완료" : L"주인공 편집: 원본 창 생성 완료, 모드 미등록");
    return;
  }

  // The 1.15 title editor inserts its marriage-officer button at index 4,
  // shifting both item editors. Mod registrations refer to the original indices.
  const bool marriage_editor = type == 0x271EB28 && count == 7 &&
                               controls[4].text_id % 0x10000 == 0xFFFF && controls[4].text &&
                               std::wstring_view(controls[4].text) == L"범용무장편집";
  const bool title_edit = type == 0x271EB28 && (count == 6 || marriage_editor);
  const bool game_edit = type == 0x271EDC0 && count == 6;
  if (!title_edit && !game_edit && !(type == 0x2701888 && count == 13)) {
    ensure_application();
    original(group, controls, count, parent);
    return;
  }
  const auto surface = title_edit ? MenuSurface::TitleEdit : game_edit ? MenuSurface::InGameEdit : MenuSurface::Function;
  const auto layout_index = [marriage_editor](int index) { return index + (marriage_editor && index >= 4); };
  if (!ensure_application(true)) {
    original(group, controls, count, parent);
    return;
  }

  std::vector<MenuRegistration *> additions;
  for (auto &item : menu_registrations)
    if (item.surface == surface) {
      item.native_id = -1;
      if (!item.hidden)
        additions.push_back(&item);
    }

  std::vector<NativeMenuControl> extended(controls, controls + count);
  const int spacing = surface == MenuSurface::Function ? controls[6].y - controls[5].y : controls[5].y - controls[4].y;
  extended[0].height += spacing * static_cast<int>(additions.size());
  for (int i = 1; i < count; ++i)
    for (const auto *item : additions)
      if (i > layout_index(item->insert_after))
        extended[i].y += spacing;

  for (std::size_t i = 0; i < additions.size(); ++i) {
    auto &item = *additions[i];
    auto control = controls[layout_index(item.template_id)];
    control.x = controls[1].x;
    control.y = controls[layout_index(item.insert_after)].y + spacing;
    for (std::size_t earlier = 0; earlier < i; ++earlier)
      if (additions[earlier]->insert_after <= item.insert_after)
        control.y += spacing;
    control.text = item.label.c_str();
    item.native_id = static_cast<int>(extended.size());
    extended.push_back(control);
  }
  original(group, extended.data(), static_cast<int>(extended.size()), parent);
}

bool dispatch_menu_action(MenuSurface surface, int id) {
  const auto matches = [=](const auto &item) { return item.surface == surface && item.native_id == id; };
  if (std::none_of(menu_registrations.begin(), menu_registrations.end(), matches))
    return false;
  if (native_ui_active.load(std::memory_order_acquire))
    return true;
  const auto found = std::find_if(menu_registrations.begin(), menu_registrations.end(), matches);
  {
    std::lock_guard lock(native_ui_mutex);
    if (!native_ui_publication.ready)
      return true;
    native_ui_session.source = native_ui_publication;
  }
  native_ui_active.store(true, std::memory_order_release);
  dispatch_mod_event(Event::MenuClick, 0, found->action);
  if (native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false, std::memory_order_release);
  return true;
}

bool dispatch_menu_click(MenuSurface surface, void **argument) {
  return *argument && dispatch_menu_action(surface, native_field<int>(*argument, 0x88));
}

// 게임(0x160BD9D, 0x1603CBC)이 부품을 숨기는 방식 그대로다. 부품의 숨김 호출만으로는 부족하고
// 그리기 요소의 숨김 비트(+0x104의 0x40)도 세워야 한다. 빼면 의뢰 표시가 남는다.
void hide_ui_part(std::byte *group, int id) {
  auto *element = native_field<int>(group, 0x10) > id
                      ? native_field<void *>(native_field<std::byte *>(group, 8), id * sizeof(void *))
                      : nullptr;
  if (element) {
    auto *vtable = native_field<std::uintptr_t *>(element, 0);
    void *node = reinterpret_cast<void *(*)(void *, int, int)>(vtable[0x88 / 8])(element, 0, 0);
    if (native_field<std::uint8_t>(element, 0x112) != 1 ||
        reinterpret_cast<void *(*)(void *)>(native_field<std::uintptr_t *>(node, 0)[0])(node))
      native_field<std::uint32_t>(element, 0x104) |= 0x40;
  }
  if (void *part = reinterpret_cast<void *(*)(void *, int)>(native_ui_module + 0x1D15440)(group, id)) {
    auto *vtable = native_field<std::uintptr_t *>(part, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(part, false);
  }
}

// Puts a mod command on a free CityUILayoutCommandListBtn: its id, its label, nothing of another facility's.
void claim_facility_button(void *button, int id, const wchar_t *label, bool enabled) {
  // Reserved command IDs stay outside the engine's action/cost/availability tables.
  native_field<std::uint16_t>(button, 0x288) = static_cast<std::uint16_t>(id);
  native_field<int>(button, 0x298) = 0;
  auto *group = static_cast<std::byte *>(button) + 0x140;
  reinterpret_cast<void (*)(void *, int, const wchar_t *, bool)>(native_ui_module + 0x1D17190)(group, 0x17, label,
                                                                                                 true);
  const auto lookup = reinterpret_cast<void *(*)(void *, int)>(native_ui_module + 0x1D15440);
  void *caption = lookup(group, 0x17);
  if (caption)
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(caption, 0x32);

  // A reused slot may still contain costs or a condition badge from another facility.
  for (const int part : {0x18, 0x19, 0x1A})
    hide_ui_part(group, part);
  if (void *badge = native_field<void *>(button, 0x290)) {
    auto *vtable = native_field<std::uintptr_t *>(badge, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(badge, false);
  }

  auto *vtable = native_field<std::uintptr_t *>(button, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, enabled);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, true);
}

// The next free button at or after slot (the facility builder's own commands are below 0xA6), or 8.
int free_facility_slot(void *layout, int slot, void **button) {
  for (; slot < 8; ++slot) {
    *button = native_field<void *>(layout, 0x1A0 + slot * sizeof(void *));
    if (*button && native_field<std::uint16_t>(*button, 0x288) >= 0xA6)
      break;
  }
  return slot;
}

// Returns the slot after the last one it claimed.
int append_facility_commands(void *layout, MenuSurface surface, int first_id) {
  // 새로 고침(모든 모드에 Configure 다시 보내기)은 하지 않는다. 도시 화면은 시설마다 이 함수를 불러, 명령 하나에
  // 모드 전체 설정 다시 읽기가 여러 번 돌아 렉이 났다(12-09 성능 기록: 바쁜 구간의 절반 넘게). 설정이 바뀌면 설정
  // 화면이 새로 고치고, 수시로 바뀌는 흐림·숨김은 아래 FacilityMenuOpening 이 맡는다.
  if (!ensure_application())
    return 0;

  // 행동력처럼 수시로 바뀌는 값으로 메뉴를 흐리게 할 수 있게, 붙이기 전에 모드에 알린다.
  dispatch_mod_event(Event::FacilityMenuOpening, 0, static_cast<int>(surface));

  // CityUILayoutCommandList owns eight pre-created CityUILayoutCommandListBtn objects.
  // The facility builder has filled the original commands; only unused slots are claimed.
  int slot = 0;
  for (auto &item : menu_registrations) {
    if (item.surface != surface)
      continue;

    item.native_id = -1;
    if (item.hidden)
      continue;
    void *button = nullptr;
    slot = free_facility_slot(layout, slot, &button);
    if (slot == 8)
      continue;

    item.native_id = first_id + slot++;
    claim_facility_button(button, item.native_id, item.label.c_str(), !item.disabled);
  }
  return slot;
}

void native_palace_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(palace_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Palace, 0xFF00);
}

std::uint16_t pending_shrine_command{};
std::chrono::steady_clock::time_point pending_shrine_until{};

void native_shrine_commands(void *layout, void *city) {
  pending_shrine_command = 0;
  reinterpret_cast<void (*)(void *, void *)>(shrine_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Shrine, 0xFF08);
}

void native_tavern_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(tavern_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Tavern, 0xFF10);
}

// 자택·여관(시설 9, 0x1606070). 본거지면 자택, 타지면 여관이다. 모드 메뉴는 0xFF28~0xFF2F.
constexpr int residence_first_id = 0xFF28;
void native_residence_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(residence_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Residence, residence_first_id);
}

// 시장(시설 4, 0x16085C0). 모드 메뉴는 0xFF30~0xFF37.
constexpr int market_first_id = 0xFF30;
void native_market_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(market_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Market, market_first_id);
}

// 둔영(시설 5, 0x16080B0). 모드 메뉴는 0xFF38~0xFF3F.
constexpr int camp_first_id = 0xFF38;
void native_camp_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(camp_menu_hook.original)(layout, city);
  append_facility_commands(layout, MenuSurface::Camp, camp_first_id);
}

// 공방(시설 6). Scripted_World_Events.md 의 시설 번호표 참조.
void native_workshop_commands(void *layout, void *city) {
  reinterpret_cast<void (*)(void *, void *)>(workshop_menu_hook.original)(layout, city);
  const int slot = append_facility_commands(layout, MenuSurface::Workshop, 0xFF18);
  // 풍운의 「연구」: 맡은 연구에 따라 그 연구를 실행한다(work_research_tab.inl).
  void *button = nullptr;
  if (work_research_button && free_facility_slot(layout, slot, &button) < 8) {
    claim_facility_button(button, work_research_button_id, L"연구", work_research_assigned());
    label_work_research_button(button);
  }
}

// 시설 명령 단추에 번호와 이름을 넣는 게임 함수. 모드 의뢰의 단추는 장면 이름 대신 의뢰 제목을 쓴다.
ui_detail::Hook facility_command_label_hook{};
void *workshop_label_context = nullptr; // what the workshop's builder hands its 기술 button (rdx), kept for 「연구」
void native_facility_command_label(void *button, void *unused, std::uint16_t id, const wchar_t *text,
                                   std::uint8_t command) {
  if (id == 0x53)
    workshop_label_context = unused;
  const TavernRequestEntry *request = nullptr;
  if (title_request_slot(id, &request) >= 0)
    text = request->title.c_str();
  reinterpret_cast<void (*)(void *, void *, std::uint16_t, const wchar_t *, std::uint8_t)>(
      facility_command_label_hook.original)(button, unused, id, text, command);
}

// 의뢰 명령 단추(0x79~0x8D)는 번호마다 게임의 연의전 장면에 묶여 있다. 모드 의뢰가
// 만든 단추면 그 장면 대신 게임의 완료 함수를 불러 대사·'의뢰 달성'·모드 사건으로 끝낸다.
// 완료 함수의 대사는 게임 논리 스레드에서만 기다린다. 단추 눌림은 화면 스레드에서 오므로
// 번호만 적어 두고, 시설 화면의 상태 단계(0x1846C40, 논리 스레드에서 매 프레임)에서 실행한다.
std::atomic<std::uint16_t> pending_title_request{0};
ui_detail::Hook city_facility_step_hook{};
// A game request finishes inside a story scene that covers the facility menu; a mod request
// finishes over the facility, so the menu is hidden while its dialogue plays.
// The menu is hidden from the button press and shown again when the request-complete banner
// appears. The facility's per-frame update turns it back on, so it is hidden again each frame;
// that update stops while the panel is hidden, so the panel is shown from the completion side.
// Every facility icon on the city map is a layout of the same class, so only the panel whose
// command menu was clicked is held.
std::atomic<void *> facility_menu_held{nullptr};  // the clicked command menu
std::atomic<void *> facility_menu_panel{nullptr}; // its facility panel, once seen

// The facility layout overrides set-visible (vtable +0x108) to keep its own state; the generic
// node setter leaves the menu drawn.
void set_facility_menu_visible(void *layout, bool visible) {
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(layout, 0)[0x108 / 8])(layout, visible);
}

// The command menu's show (+0x48) and hide (+0x50) also carry its hovered-command description
// line (+0x1E0), which the panel's visibility does not cover.
void set_command_menu_shown(void *menu, bool shown) {
  reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(menu, 0)[(shown ? 0x48 : 0x50) / 8])(menu);
}

void complete_title_request_command(std::uint16_t button_id) {
  const int found = title_request_slot(button_id);
  if (found < 0)
    return;
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  auto *mission = native_field<std::byte *>(root, 0x5960 + found * 0x30);
  auto *client = native_field<void *>(root, 0x5960 + found * 0x30 + 0x10);
  reinterpret_cast<void (*)(int, bool)>(native_ui_module + 0x1761B90)(found, true);
  // 완료 함수는 종류 9(주점 청부)만 처리한다. 부르는 동안만 9로 두고, 끝나면 목록에서 숨긴다.
  native_field<std::uint8_t>(mission, 0x18) = 9;
  // '의뢰 달성' 알림은 지금 도시의 청부 칸(도시 +0x178, 다섯 칸)에서 이 청부를 찾아 제목을 얻는다
  // (0x175FD50). 수락 때 칸에서 뺐으므로, 부르는 동안만 첫 칸에 넣었다가 되돌린다.
  auto *city = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x179B430)();
  std::byte saved[0x28];
  if (city) {
    std::memcpy(saved, city + 0x178, sizeof(saved));
    std::memset(city + 0x178, 0, sizeof(saved));
    native_field<void *>(city, 0x178) = mission;
    native_field<void *>(city, 0x180) = client;
    native_field<void *>(city, 0x188) = city;
  }
  title_request_completing = true;
  reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x175F0F0)(mission, client);
  title_request_completing = false;
  if (void *menu = facility_menu_held.exchange(nullptr, std::memory_order_acq_rel)) {
    set_command_menu_shown(menu, true);
    if (void *panel = facility_menu_panel.exchange(nullptr, std::memory_order_acq_rel))
      set_facility_menu_visible(panel, true);
  }
  if (city)
    std::memcpy(city + 0x178, saved, sizeof(saved));
  native_field<std::uint8_t>(mission, 0x18) = 0;
  ++facility_command_generation;
}

void raise_player_ready(std::uintptr_t top_vtable);

// 시설(주점 등)이 열린 동안은 도시 명령 단계(1848AD0)가 돌지 않는다. 이 단계는 게임 작업 안에서 돌므로 모드가
// 시설 메뉴에서 청한 PlayerReady 도 여기서 답한다(만남 주선의 대사·확인·맺기 연출).
std::uintptr_t native_city_facility_step(std::uintptr_t state, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  raise_player_ready(0x26CF258); // UserPersonalPhaseGameState
  restore_active_tavern_requests(*reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8));
  if (const auto id = pending_title_request.exchange(0))
    complete_title_request_command(id);
  return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_facility_step_hook.original)(state, b, c, d);
}

// 시설 명령 목록의 마우스 올림(16E830). 원본은 올린 버튼의 명령 번호를 목록 +0x2A8 의 글 함수에 넘겨 받은 글을
// 설명 띠(목록 +0x1E0)에 쓰고 보이며, 글이 없으면 띠를 숨긴다. 모드 메뉴 번호(0xFF00~)는 글이 없어 숨겨지므로,
// 모드 메뉴에 설명 글(고를 수 없을 때는 그 까닭)이 있으면 원본 뒤에 그 글을 띠에 쓰고 보인다. 목록이 열리거나 닫히는
// 중(+0xA8 상태 이름이 둘 중 하나)이면 원본처럼 건드리지 않는다.
bool city_command_blocked(void *callback);
void native_city_command_hovered(void *callback, void **argument) {
  if (city_command_blocked(callback))
    return;
  reinterpret_cast<void (*)(void *, void **)>(city_command_hover_hook.original)(callback, argument);
  void *button = argument ? *argument : nullptr;
  auto *list = native_field<void *>(callback, 8);
  void *strip = list ? native_field<void *>(list, 0x1E0) : nullptr;
  if (!button || !strip)
    return;
  const auto same_state = reinterpret_cast<int (*)(void *, void *)>(native_ui_module + 0x1ED1040);
  auto *state = static_cast<std::byte *>(list) + 0xA8;
  if (same_state(state, native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2115B10), 0)) ||
      same_state(state, native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2115B08), 0)))
    return;
  bool listed = false;
  for (int slot = 0; slot < 8 && !listed; ++slot)
    listed = native_field<void *>(list, 0x1A0 + slot * sizeof(void *)) == button;
  if (!listed)
    return;
  const int command = native_field<std::uint16_t>(button, 0x288);
  if (const wchar_t *reason = night_blocked_command_reason(command)) {
    auto *vtable = native_field<std::uintptr_t *>(strip, 0);
    reinterpret_cast<void (*)(void *, const wchar_t *)>(vtable[0x240 / 8])(strip, reason);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(strip, true);
    return;
  }
  if (command == construction_button_id) {
    const bool enabled = (native_field<std::uint32_t>(button, 0x40) & 4) != 0;
    const wchar_t *reason = construction_reason(button);
    auto *vtable = native_field<std::uintptr_t *>(strip, 0);
    reinterpret_cast<void (*)(void *, const wchar_t *)>(vtable[0x240 / 8])(
        strip, reason && *reason && (!enabled || construction_menu(button) == 4)
                   ? reason
                   : L"이 시설의 공사를 진행합니다. 정치가 높을수록 많이 나아갑니다.");
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(strip, true);
    return;
  }
  if (command == work_research_button_id) {
    auto *vtable = native_field<std::uintptr_t *>(strip, 0);
    reinterpret_cast<void (*)(void *, const wchar_t *)>(vtable[0x240 / 8])(
        strip, work_research_assigned() ? L"이번 분기에 맡은 연구를 실행합니다."
                                        : L"이번 분기에 맡은 연구가 없습니다. 임무지원의 고급 연구에 지원하십시오.");
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(strip, true);
    return;
  }
  for (const auto &item : menu_registrations)
    if (item.native_id == command && !item.reason.empty()) {
      auto *vtable = native_field<std::uintptr_t *>(strip, 0);
      reinterpret_cast<void (*)(void *, const wchar_t *)>(vtable[0x240 / 8])(strip, item.reason.c_str());
      reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(strip, true);
      return;
    }
}

void native_city_command_clicked(void *callback, void **argument) {
  if (city_command_blocked(callback))
    return;
  void *button = *argument;
  if (!button) {
    reinterpret_cast<void (*)(void *, void **)>(city_command_click_hook.original)(callback, argument);
    return;
  }
  const auto id = native_field<std::uint16_t>(button, 0x288);
  if (night_blocked_command_reason(id))
    return;
  work_command_pressed();
  if (id == construction_button_id) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0)
      launch_construction_run(callback, argument,
                              reinterpret_cast<void (*)(void *, void **)>(city_command_click_hook.original));
    return;
  }
  if (id == work_research_button_id) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0)
      launch_work_research(callback, reinterpret_cast<void (*)(void *, void **)>(city_command_click_hook.original));
    return;
  }
  if (title_request_slot(id) >= 0) {
    void *menu = native_field<void *>(callback, 8);
    facility_menu_held.store(menu, std::memory_order_release);
    set_command_menu_shown(menu, false);
    pending_title_request = id;
    return;
  }
  if (id >= residence_first_id && id < residence_first_id + 8) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0)
      dispatch_menu_action(MenuSurface::Residence, id);
    return;
  }
  if (id >= market_first_id && id < market_first_id + 8) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0)
      dispatch_menu_action(MenuSurface::Market, id);
    return;
  }
  if (id >= camp_first_id && id < camp_first_id + 8) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0)
      dispatch_menu_action(MenuSurface::Camp, id);
    return;
  }
  if (id >= 0xFF00 && id < 0xFF20) {
    if ((native_field<std::uint32_t>(button, 0x40) & 4) != 0) {
      if (id >= 0xFF18) {
        dispatch_menu_action(MenuSurface::Workshop, id);
        return;
      }
      if (id >= 0xFF10) {
        auto *layout = native_field<void *>(callback, 8);
        auto *handler = native_field<void *>(layout, 0x268);
        tavern_click_context = handler ? native_field<void *>(handler, 8) : nullptr;
        dispatch_menu_action(MenuSurface::Tavern, id);
        tavern_click_context = nullptr;
        return;
      }
      if (id >= 0xFF08) {
        pending_shrine_command = id;
        pending_shrine_until = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
        return;
      }
      dispatch_menu_action(MenuSurface::Palace, id);
    }
    return;
  }
  reinterpret_cast<void (*)(void *, void **)>(city_command_click_hook.original)(callback, argument);
}

void rebuild_facility_commands(void *layout) {
  static unsigned seen[11]{};
  if (native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x25E5250)
    return;
  const auto facility = native_field<std::uint8_t>(layout, 0x294);
  if (facility < 2 || facility > 10 || seen[facility] == facility_command_generation)
    return;
  seen[facility] = facility_command_generation;
  auto *menu = native_field<void *>(layout, 0x1D8);
  auto *city = native_field<void *>(layout, 0x280);
  if (!menu || !city)
    return;
  reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1609ED0)(menu, city, facility);

  // 시설 아이콘 위의 의뢰 표시는 게임이 수락 때 한 번 켜고(0x1603560) 화면을 새로 만들 때만 끈다.
  // 이 시설을 가리키는 진행 중 의뢰가 없으면 게임의 끄기 함수(0x16034B0)를 부른다.
  auto *icon = native_field<void *>(layout, 0x1E0);
  if (!icon)
    return;
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  for (int slot = 0; slot < 10; ++slot) {
    auto *mission = native_field<std::byte *>(root, 0x5960 + slot * 0x30);
    if (!mission)
      continue;
    const auto state = native_field<std::uint8_t>(mission, 0x39);
    if ((state == 2 || state == 5) &&
        reinterpret_cast<std::uint8_t (*)(std::uint8_t)>(native_ui_module + 0x18217E0)(
            native_field<std::uint8_t>(mission, 0x3A)) == facility)
      return;
  }
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x16034B0)(icon);
  hide_ui_part(static_cast<std::byte *>(icon) + 0x140, 0x2A); // 아이콘 위의 두루마리
}

// 시설 화면의 패드 칸 연결(0x16009D0, 시설 배치). 원본은 명령 단추 8개 중 번호가 0xA5 이하인 것만 위아래로 잇고
// 0xA6 이상은 빈 칸으로 보고 건너뛴다. 모드 칸(0xFF00~0xFF21: 모드 메뉴·공방 「연구」·「건설」)도 그래서 패드로 갈 수
// 없으므로, 원본이 도는 동안만 그 번호를 0xA5 로 바꿔 두었다가 되돌린다. 원본은 이 동안 번호를 읽기만 한다.
// 판의 패드 함수 셋(연결 0x16009D0, 첫 칸 0x1600910, 칸 모으기 0x1600BE0)은 번호 0xA5 이하인 단추만 친다. 모드 단추
// (0xFF00~)를 부르는 동안만 0xA5 로 보이게 한다. 빈 판처럼 모드 단추뿐인 메뉴는 첫 칸이 없어 패드가 들어가지 못한다.
std::uintptr_t call_with_mod_pad_buttons(const ui_detail::Hook &hook, void *layout, void *second, void *third,
                                         void *fourth) {
  auto *menu = native_field<void *>(layout, 0x1D8);
  std::array<std::uint16_t, 8> saved{};
  for (int slot = 0; menu && slot < 8; ++slot)
    if (void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *))) {
      auto &id = native_field<std::uint16_t>(button, 0x288);
      saved[slot] = id;
      if ((id >= 0xFF00 && id <= construction_button_id) || (id >= residence_first_id && id < residence_first_id + 8) ||
          (id >= market_first_id && id < market_first_id + 8) || (id >= camp_first_id && id < camp_first_id + 8))
        id = 0xA5;
    }
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, void *, void *, void *)>(hook.original)(
      layout, second, third, fourth);
  for (int slot = 0; menu && slot < 8; ++slot)
    if (void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *)))
      native_field<std::uint16_t>(button, 0x288) = saved[slot];
  return result;
}

void native_facility_pad_links(void *layout, void *second, void *third, void *fourth) {
  call_with_mod_pad_buttons(facility_pad_links_hook, layout, second, third, fourth);
}

std::uintptr_t native_facility_pad_first(void *layout, void *second, void *third, void *fourth) {
  return call_with_mod_pad_buttons(facility_pad_first_hook, layout, second, third, fourth);
}

std::uintptr_t native_facility_pad_panes(void *layout, void *second, void *third, void *fourth) {
  return call_with_mod_pad_buttons(facility_pad_panes_hook, layout, second, third, fourth);
}

// 시작 화면 메뉴 배치: 매 프레임 갱신(가상 함수 표 +0x20)과 숨김(+0x50).
void native_title_layout_updated(void *layout) {
  reinterpret_cast<void (*)(void *)>(title_layout_update_hook.original)(layout);
  if (native_field<std::uintptr_t>(layout, 0) == native_ui_module + title_menu_layout_class)
    S8StopControlledMap();
  update_native_canvas(layout);
  // 하위 메뉴(환경설정의 모드 켜기 포함)로 초점이 떠나면 다시 알릴 수 있게 한다.
  // 덧그림이 남아 있으면 초점이 돌아올 때 다시 보이기만 하므로 알림은 덧그림이 없을 때만 간다.
  const bool focused = native_field<void *>(canvas_input(), 0x5C0) == layout;
  if (!focused)
    title_screen_announced = false;
  if (!title_screen_announced && !native_canvas && focused &&
      native_field<std::uintptr_t>(layout, 0) == native_ui_module + title_menu_layout_class) {
    title_screen_announced = true;
    dispatch_mod_event(scripting::Event::TitleScreenShown, 0, 0);
  }
}

void native_title_layout_hidden(void *layout) {
  title_screen_announced = false;
  if (native_canvas && native_canvas->passive && native_canvas->shrine == layout &&
      native_canvas->retired == std::chrono::steady_clock::time_point{}) {
    const int owner = native_canvas->owner;
    retire_native_canvas();
    dispatch_mod_event(scripting::Event::Closing, owner, -1);
  }
  reinterpret_cast<void (*)(void *)>(title_layout_hide_hook.original)(layout);
}

// 시설 명령 목록은 아이콘 아래로 쌓이고 게임은 화면 안으로 당기지 않는다. 모드 단추가 붙어 칸이 늘면 아이콘이
// 화면 아래쪽인 도시(한중 자택 등)에서 끝 칸이 화면 밖으로 삐져나온다. 원본이 판을 놓은 뒤, 넘친 만큼 판을 올린다.
// 배치 좌표는 1920x1080 기준(0x1600E60 이 그 크기로 맞춘다), +0x20/+0x24 가 부모 기준 자리, +0x2C 가 높이, +0x40 의 1 비트가 보임.
void keep_facility_menu_on_screen(void *layout) {
  if (native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x25E5250)
    return;
  auto *menu = native_field<void *>(layout, 0x1D8);
  if (!menu || !(native_field<std::uint32_t>(menu, 0x40) & 1))
    return;
  float bottom = 0;
  for (int slot = 0; slot < 8; ++slot) {
    void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *));
    if (button && (native_field<std::uint32_t>(button, 0x40) & 1))
      bottom = (std::max)(bottom, native_field<float>(button, 0x24) + native_field<int>(button, 0x2C));
  }
  // 자리는 부모 기준이다: 단추는 목록 안, 목록은 판 안.
  bottom += native_field<float>(layout, 0x24) + native_field<float>(menu, 0x24);
  constexpr float screen_bottom = 1080.0f - 8.0f;
  const float over = bottom - screen_bottom;
  if (over <= 0)
    return;
  auto *vtable = native_field<std::uintptr_t *>(layout, 0);
  reinterpret_cast<void (*)(void *, float, float)>(vtable[0x88 / 8])(layout, native_field<float>(layout, 0x20),
                                                                     native_field<float>(layout, 0x24) - over);
}

void native_city_command_updated(void *layout) {
  steer_city_spare(layout);
  reinterpret_cast<void (*)(void *)>(city_command_update_hook.original)(layout);
  keep_facility_menu_on_screen(layout);
  city_updating = nullptr;
  refresh_city_site(layout);
  refresh_night_facility(layout);
  void *held = facility_menu_held.load(std::memory_order_acquire);
  if (held && native_field<void *>(layout, 0x1D8) == held &&
      native_field<std::uintptr_t>(layout, 0) == native_ui_module + 0x25E5250) {
    facility_menu_panel.store(layout, std::memory_order_release);
    if (native_field<std::uint32_t>(layout, 0x40) & 1)
      set_facility_menu_visible(layout, false);
  }
  rebuild_facility_commands(layout);
  refresh_work_research_command(layout);
  update_native_canvas(layout);
  update_officer_badge_tooltips();
  continue_city_return();
  if (pending_shrine_command && std::chrono::steady_clock::now() >= pending_shrine_until)
    pending_shrine_command = 0;
  if (pending_shrine_command && !native_canvas &&
      native_field<std::uintptr_t>(layout, 0) == native_ui_module + 0x25E5250 &&
      reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)()) {
    auto *input = canvas_input();
    auto *focused = native_field<void *>(input, 0x5C0);
    // The map can return to the visible shrine with SystemMenu still focused.
    if (focused && native_field<std::uintptr_t>(focused, 0) == native_ui_module + 0x2601F68)
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(layout, 0);
    if (native_field<void *>(input, 0x5C0) == layout) {
      const auto id = std::exchange(pending_shrine_command, std::uint16_t{});
      dispatch_menu_action(MenuSurface::Shrine, id);
    }
  }
  // A privileged player request is explicit work, not an AI evaluation tick.
  // Wait until its confirmation dialog has fully left the native popup stack.
  if (privileged_march_pending.load(std::memory_order_acquire) &&
      !native_ui_active.load(std::memory_order_acquire) && native_ui_session.frames.empty())
    execute_pending_march(true);
}

void native_title_menu_clicked(void *callback, void **argument) {
  if (!dispatch_menu_click(MenuSurface::TitleEdit, argument))
    reinterpret_cast<void (*)(void *, void **)>(title_menu_hook.original)(callback, argument);
}

void native_edit_menu_clicked(void *callback, void **argument) {
  if (!dispatch_menu_click(MenuSurface::InGameEdit, argument))
    reinterpret_cast<void (*)(void *, void **)>(edit_menu_hook.original)(callback, argument);
}

void native_function_menu_clicked(void *callback, void **argument) {
  if (!dispatch_menu_click(MenuSurface::Function, argument))
    reinterpret_cast<void (*)(void *, void **)>(function_menu_hook.original)(callback, argument);
}

void native_menu_navigation(void *layout, void *output) {
  reinterpret_cast<void (*)(void *, void *)>(navigation_hook.original)(layout, output);
  if (native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x2701888)
    return;
  const auto lookup = reinterpret_cast<void *(*)(void *, int)>(native_ui_module + 0x1D15440);

  struct Controls {
    void **begin, **end, **capacity;
  };

  auto &items = *static_cast<Controls *>(output);
  for (const auto &registration : menu_registrations) {
    if (registration.surface != MenuSurface::Function || registration.native_id < 0)
      continue;
    void *button = lookup(static_cast<std::byte *>(layout) + 0x140, registration.native_id);
    void *anchor = lookup(static_cast<std::byte *>(layout) + 0x140, registration.insert_after);
    const auto insertion = std::find(items.begin, items.end, anchor);
    if (!button || insertion == items.end || std::find(items.begin, items.end, button) != items.end)
      continue;
    const auto index = insertion - items.begin + 1;
    if (items.end == items.capacity)
      reinterpret_cast<void (*)(void *, void **, void **)>(native_ui_module + 0x33F50)(output, items.end, &button);
    else
      *items.end++ = button;
    std::rotate(items.begin + index, items.end - 1, items.end);
  }
}

// exchange_promise.inl(뒤에 포함)의 교류 명령띠 훅.
ui_detail::Hook exchange_exit_hook{};
std::uint64_t native_exchange_exit(void *, void *, void *, void *);
void native_exchange_bar_layout(void *layout);
std::uint64_t native_exchange_update(void *state, void *second, void *third, void *fourth);
// practice_quiet.inl 의 조용한 대결 훅.
extern ui_detail::Hook quiet_talk_hook, quiet_intimacy_hook, quiet_experience_hook, quiet_notice_hook,
    quiet_scene_line_hook, quiet_cost_hook, practice_ready_hook;
std::uint8_t practice_ready(void *);
std::uint64_t quiet_talk(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                         std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
std::uint64_t quiet_intimacy(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                             std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
std::uint64_t quiet_experience(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                               std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
std::uint64_t quiet_notice(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                           std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
std::uint64_t quiet_scene_line(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                               std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
void quiet_cost(void *, void *, std::uint64_t);

bool install_native_menu_hooks() {
  struct Binding {
    std::uintptr_t rva;
    void *callback;
    ui_detail::Hook *hook;
  };

  // V1.15 changes the first five bytes for grade editing and the next five for display.
  // Both paths rejoin with the same four registers saved. Bind once at that continuation
  // so the cheat can install or restore either option while the manager is active.
  constexpr std::uintptr_t after_cheat = 0x1D13E6A;
  constexpr std::uint8_t saved_registers[]{0x41, 0x55, 0x41, 0x56, 0x41, 0x57}; // push r13, r14, r15
  if (std::memcmp(reinterpret_cast<const void *>(native_ui_module + after_cheat), saved_registers,
                  sizeof(saved_registers)) != 0) {
    log_trait(L"메뉴 생성 함수 연결 실패: 통합치트 뒤의 게임 코드가 다릅니다");
    return false;
  }
  const Binding bindings[]{{after_cheat, reinterpret_cast<void *>(&s8_menu_factory_after_cheat), &s8_menu_factory_hook},
                           {0x76EC40, reinterpret_cast<void *>(&native_title_menu_clicked), &title_menu_hook},
                           {0x76E930, reinterpret_cast<void *>(&native_edit_menu_clicked), &edit_menu_hook},
                           {0x744990, reinterpret_cast<void *>(&native_function_menu_clicked), &function_menu_hook},
                           {0x16094B0, reinterpret_cast<void *>(&native_palace_commands), &palace_menu_hook},
                           {0x1605E20, reinterpret_cast<void *>(&native_shrine_commands), &shrine_menu_hook},
                           {0x16066D0, reinterpret_cast<void *>(&native_tavern_commands), &tavern_menu_hook},
                           {0x1606070, reinterpret_cast<void *>(&native_residence_commands), &residence_menu_hook},
                           {0x16085C0, reinterpret_cast<void *>(&native_market_commands), &market_menu_hook},
                           {0x16080B0, reinterpret_cast<void *>(&native_camp_commands), &camp_menu_hook},
                           {0x187A250, reinterpret_cast<void *>(&native_exchange_bar_layout), &exchange_bar_layout_hook},
                           {0x1865800, reinterpret_cast<void *>(&native_exchange_update), &exchange_update_hook},
                           {0x18655A0, reinterpret_cast<void *>(&native_exchange_exit), &exchange_exit_hook},
                           {0xB3E80, reinterpret_cast<void *>(&quiet_talk), &quiet_talk_hook},
                           {0x17ACE20, reinterpret_cast<void *>(&quiet_intimacy), &quiet_intimacy_hook},
                           {0x17B2F20, reinterpret_cast<void *>(&quiet_experience), &quiet_experience_hook},
                           {0x1565F40, reinterpret_cast<void *>(&quiet_notice), &quiet_notice_hook},
                           {0xFD60, reinterpret_cast<void *>(&quiet_scene_line), &quiet_scene_line_hook},
                           {0x1856970, reinterpret_cast<void *>(&quiet_cost), &quiet_cost_hook},
                           {0x179DC10, reinterpret_cast<void *>(&practice_ready), &practice_ready_hook},
                           {0x1607BA0, reinterpret_cast<void *>(&native_workshop_commands), &workshop_menu_hook},
                           {0x182FF30, reinterpret_cast<void *>(&native_recruitment_update), &recruitment_update_hook},
                           {0x1830470, reinterpret_cast<void *>(&native_recruitment_close), &recruitment_close_hook},
                           {0x19EEA70, reinterpret_cast<void *>(&native_sortie_detail_layout), &sortie_detail_layout_hook},
                           {0x16E7A0, reinterpret_cast<void *>(&native_city_command_clicked), &city_command_click_hook},
                           {0x16E830, reinterpret_cast<void *>(&native_city_command_hovered), &city_command_hover_hook},
                           {0x16009D0, reinterpret_cast<void *>(&native_facility_pad_links), &facility_pad_links_hook},
                           {0x1600910, reinterpret_cast<void *>(&native_facility_pad_first), &facility_pad_first_hook},
                           {0x1600BE0, reinterpret_cast<void *>(&native_facility_pad_panes), &facility_pad_panes_hook},
                           {0x1600E60, reinterpret_cast<void *>(&native_city_command_updated), &city_command_update_hook},
                           {0x1B3EB30, reinterpret_cast<void *>(&native_title_layout_updated), &title_layout_update_hook},
                           {0x1B3EBF0, reinterpret_cast<void *>(&native_title_layout_hidden), &title_layout_hide_hook},
                           {0x160B490, reinterpret_cast<void *>(&native_facility_command_label),
                            &facility_command_label_hook},
                           {0x1D04F90, reinterpret_cast<void *>(&native_menu_navigation), &navigation_hook},
                           {0x1614780, reinterpret_cast<void *>(&native_officer_tabs), &officer_tabs_hook},
                           {0x173A10, reinterpret_cast<void *>(&native_officer_tab_changed), &officer_tab_changed_hook},
                           {0xDA5A0, reinterpret_cast<void *>(&native_officer_info_closed), &officer_info_close_hook},
                           {0xD9D50, reinterpret_cast<void *>(&native_officer_info_destroy), &officer_info_destroy_hook},
                           {0xDB600, reinterpret_cast<void *>(&native_officer_info_updated), &officer_info_update_hook},
                           {0x1CC3200, reinterpret_cast<void *>(&native_officer_basic_refresh),
                            &officer_basic_refresh_hook},
                           {0x1CBF840, reinterpret_cast<void *>(&native_relation_refresh), &relation_refresh_hook},
                           {0x6AFBF0, reinterpret_cast<void *>(&native_relation_destroy), &relation_destroy_hook},
                           {0x6AEF70, reinterpret_cast<void *>(&native_spouse_list), &spouse_list_hook}};
  std::size_t enabled = 0;
  for (const auto &binding : bindings) {
    const auto hook =
        ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + binding.rva), binding.callback);
    if (hook)
      *binding.hook = *hook;
    if (!hook || ui_detail::enable_hook(*binding.hook) != 0) {
      for (std::size_t i = 0; i < enabled; ++i)
        ui_detail::disable_hook(*bindings[i].hook);
      return false;
    }
    ++enabled;
  }
  return true;
}
