#include "world_services.inl"
#include "officer_choice_services.inl"

// Public service boundary. Each POD request is checked once before native use.
std::optional<std::int64_t> invoke_ui_service(Operation operation, std::uint64_t target, std::int64_t argument,
                                              void *data, std::uint32_t bytes) {
  if (operation == Operation::ScenarioTab)
    return invoke_scenario_tab(target, argument, data, bytes);

  if (operation == Operation::ChooseOfficer) {
    if (target || (argument != 0 && argument != 1) || !data || bytes != sizeof(OfficerChoiceSpec))
      return static_cast<int>(Status::InvalidApi);
    return show_officer_choice(*static_cast<const OfficerChoiceSpec *>(data), argument == 1);
  }

  if (operation == Operation::Canvas)
    return invoke_canvas(target, argument, data, bytes);

  if (operation == Operation::ShowTavernFameReward) {
    if (script_callback_event != Event::TavernMissionCompleted ||
        target || data || bytes || argument <= 0 || argument > INT_MAX)
      return static_cast<int>(Status::InvalidApi);
    const auto message = L"위명 명성 +" + std::to_wstring(argument);
    reinterpret_cast<void (*)(const wchar_t *, int, bool)>(native_ui_module + 0xFD60)(
        message.c_str(), 0, false);
    return 0;
  }

  if (operation == Operation::RegisterTavernRequests) {
    // 자료 없이 부르면 해제: 실행 중에 모드를 껐다 켜면 다시 등록할 수 있어야 한다.
    if (!target && !argument && !data && !bytes) {
      tavern_requests.clear();
      tavern_chosen_offers.clear();
      return 0;
    }
    if (target || argument || !data || bytes != sizeof(TavernRequests) || !tavern_requests.empty())
      return -1;
    const auto &spec = *static_cast<const TavernRequests *>(data);
    constexpr auto most = tavern_request_last - tavern_request_first + 1;
    if (!spec.requests || spec.count < 1 || spec.count > most || spec.offers < 1 || spec.offers > spec.count ||
        !spec.dialog_base || !spec.host || spec.cost > 1000)
      return -1;
    std::vector<TavernRequestEntry> entries;
    for (int i = 0; i < spec.count; ++i) {
      const auto &each = spec.requests[i];
      const auto length = each.title ? wcsnlen(each.title, 65) : 0;
      if (each.id < tavern_request_first || each.id > tavern_request_last ||
          (!entries.empty() && each.id <= entries.back().id) || !each.client || length < 1 || length > 64 ||
          (each.flags & ~tavern_request_may_evict) ||
          std::ranges::find(tavern_facility_commands, each.command) == std::end(tavern_facility_commands))
        return -1;
      entries.push_back({each.id, each.command, each.client, std::wstring(each.title, length),
                         (each.flags & tavern_request_may_evict) != 0});
    }
    tavern_request_host = spec.host;
    tavern_request_cost = spec.cost;
    tavern_dialog_base = spec.dialog_base;
    tavern_request_offers = static_cast<std::size_t>(spec.offers);
    tavern_requests = std::move(entries);
    tavern_chosen_offers.clear();
    return 0;
  }

  if (operation == Operation::SetTavernOffers) {
    auto *game = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
    if (target || argument || bytes % sizeof(std::uint16_t) || !data != !bytes || tavern_requests.empty())
      return -1;
    const auto *ids = static_cast<const std::uint16_t *>(data);
    const std::vector<std::uint16_t> chosen(ids, ids + bytes / sizeof(std::uint16_t));
    if (chosen.size() > tavern_request_offers)
      return -1;
    for (auto it = chosen.begin(); it != chosen.end(); ++it)
      if (tavern_request_index(*it) < 0 || std::find(chosen.begin(), it, *it) != it)
        return -1;
    // 게임 자료가 아직 없으면 달 0 으로 적어 두어, 어느 달과도 맞지 않아 매니저 고르기로 남는다.
    tavern_chosen_offers = chosen;
    tavern_chosen_month = game ? native_field<std::uint32_t>(game, 0x72D0) & 0xFFFFFF : 0;
    return 0;
  }

  if (operation == Operation::IsGameFileReplaced) {
    if (target || argument || !data || !bytes || bytes % sizeof(wchar_t) || bytes > 1024)
      return -1;
    return is_game_file_replaced(std::wstring(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t))) ? 1 : 0;
  }

  if (operation == Operation::SetOfficialScenes)
    return set_official_scenes(target,argument,data,bytes);

  if (operation == Operation::ReadChronicleCompletions) {
    struct Completion { std::uint16_t group, stage; };
    constexpr int first = 501, last = 938;
    if (!target || argument || !data || bytes != (last - first + 1) * sizeof(Completion))
      return static_cast<int>(Status::InvalidApi);
    std::lock_guard lock(native_ui_mutex);
    if (target != game_publication.epoch)
      return static_cast<int>(Status::StaleSession);
    auto *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    if (!root || !game_publication.ready || game_publication.protagonist_id == UINT16_MAX)
      return 0;

    // Dates are a uint16 year and a byte month, not sortable packed integers.
    const auto month = [](void *object, std::size_t offset) -> int {
      const auto year = native_field<std::uint16_t>(object, offset);
      const auto m = native_field<std::uint8_t>(object, offset + 2);
      return year && m >= 1 && m <= 12 ? year * 12 + m : 0;
    };
    const int start = month(root, 0x72E6), now = month(root, 0x72D0);
    if (!start || now <= start)
      return 0;
    auto *rows = static_cast<Completion *>(data);
    int count = 0;
    for (std::uint16_t id = first; id <= last; ++id) {
      auto *stage = native_field<void *>(root, 0x554E08 + id * sizeof(void *));
      if (!stage || native_field<std::uint16_t>(stage, 8) != id ||
          native_field<std::uint8_t>(stage, 0x0C) != 1 || !native_field<std::uint8_t>(stage, 0xFD))
        continue;
      auto *group = native_field<void *>(stage, 0x10);
      if (!group || !native_field<std::uint8_t>(group, 0x61))
        continue;
      const auto kind = native_field<std::uint8_t>(group, 0x0C);
      if (kind != 3 && kind != 4 && kind != 7)
        continue;
      // Require both completion records. The starting month alone cannot
      // distinguish a player's first turn from pre-completed scenario data.
      const int completed = month(stage, 0x100);
      if (completed > start && completed <= now && completed == month(group, 0x6E))
        rows[count++] = {native_field<std::uint16_t>(group, 8), id};
    }
    return count;
  }

  if (operation == Operation::SetChronicleResultFame) {
    if (script_callback_event != Event::ChronicleResultRequested || !chronicle_result_fame ||
        target || data || bytes || argument <= 0 || argument > INT_MAX)
      return static_cast<int>(Status::InvalidApi);
    *chronicle_result_fame = static_cast<int>(argument);
    return 0;
  }

  // RegisterOfficerBasicRow: data = label (UTF-16, no terminator); no data removes it.
  // SetOfficerBasicRow: during OfficerBasicRowRequested, data = the value (empty hides the row).
  if (operation == Operation::RegisterOfficerBasicRow || operation == Operation::SetOfficerBasicRow) {
    if (target || argument || bytes % sizeof(wchar_t) || bytes > 256 || (bytes && !data))
      return -1;
    std::wstring_view text(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t));
    if (text.find(L'\0') != std::wstring_view::npos)
      return -1;
    if (operation == Operation::SetOfficerBasicRow) {
      if (!officer_basic_row_response)
        return -1;
      officer_basic_row_response->assign(text);
      return 0;
    }
    if (!text.empty() && !officer_basic_row_label.empty())
      return -1;
    officer_basic_row_label.assign(text);
    if (text.empty())
      officer_basic_rows.clear();
    return 0;
  }

  if (operation == Operation::SetForceDetailsPreview || operation == Operation::SetForceDetailsMap) {
    if (!force_details_response || !data)
      return -1;
    auto *page = force_details_response->page;
    auto &view = force_view(page);
    auto size = bytes;
    const auto *image = static_cast<const std::uint8_t *>(data);
    void **destination = nullptr;
    if (operation == Operation::SetForceDetailsMap) {
      const auto x = static_cast<int>(argument & 0xffff);
      const auto y = static_cast<int>((argument >> 16) & 0xffff);
      if (x > 960 || y > 960)
        return -1;
      if (target > 2) {
        if (target - 2 >= view.locations.size() || bytes > 64 || bytes % sizeof(wchar_t))
          return -1;
        view.locations[target - 2] = {x, y, std::wstring(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t))};
        return 0;
      }
      if (target == 2) {
        view.caption_x = x;
        view.caption_y = y;
      }
      destination = &view.map_textures[target];
      if (target < 2 && *destination)
        return 0; // The atlas and marker are constant for this dialog.
    } else {
      if (target >= force_rows_per_page || argument < 0 || argument > 255 ||
          bytes < static_cast<unsigned>(argument) ||
          force_details_response->fields.size() < 2 + (target + 1) * force_columns)
        return -1;
      size -= static_cast<unsigned>(argument);
      auto &row = view.previews[target];
      row.cities.assign(image + size, image + bytes);
      destination = &row.texture;
    }
    if (!size)
      return 0;
    if (size < 0x20 || size > 8 * 1024 * 1024 || std::memcmp(image, "GT1G0600", 8) ||
        native_field<std::uint32_t>(data, 8) != size || native_field<std::uint32_t>(data, 16) != 1)
      return -1;
    const auto key = std::hash<std::string_view>{}({reinterpret_cast<const char *>(image), size});
    auto found = view.images.find(key);
    if (found == view.images.end()) {
      auto *scene = native_field<void *>(native_field<void *>(page, 0x98), 0x10);
      char name[40];
      sprintf_s(name, "s8force_%zu", view.images.size());
      auto registered = register_detail_image(scene, image, size, name);
      if (!registered.atlas)
        return 1;
      found = view.images.emplace(key, registered).first;
    }
    *destination = found->second.resource;
    return 0;
  }

  if (operation == Operation::RegisterForceDetailsTab || operation == Operation::SetForceDetailsPage) {
    const bool registration = operation == Operation::RegisterForceDetailsTab;
    if (target || bytes % sizeof(wchar_t) || (bytes && !data) || bytes > (registration ? 128u : 16384u))
      return -1;
    std::wstring_view value(bytes ? static_cast<const wchar_t *>(data) : L"", bytes / sizeof(wchar_t));
    if (registration) {
      if (argument || value.find(L'\0') != std::wstring_view::npos || (!value.empty() && !force_details_label.empty()))
        return -1;
      force_details_label.assign(value);
    } else {
      if (!force_details_response || argument < 1 || argument > INT_MAX)
        return -1;
      std::vector<std::wstring> fields;
      for (;;) {
        const auto end = value.find(L'\0');
        fields.emplace_back(value.substr(0, end));
        if (end == value.npos)
          break;
        value.remove_prefix(end + 1);
      }
      if (fields.size() < 2 || fields.size() > 2 + force_columns * force_rows_per_page || (fields.size() - 2) % force_columns)
        return -1;
      force_details_response->fields = std::move(fields);
      force_details_response->pages = static_cast<int>(argument);
    }
    return 0;
  }

  if (operation == Operation::RegisterOfficerDetailsTab) {
    const int number = static_cast<int>(target);
    if (!argument) {
      officer_details_tabs.erase(number);
      if (officer_details_tabs.empty())
        officer_basic_pages.clear();
      return 0;
    }

    if (!data || !bytes || bytes % sizeof(wchar_t) || bytes > 128 || officer_details_tabs.contains(number) ||
        officer_details_tabs.size() >= officer_details_tab_limit)
      return -1;

    std::wstring_view label(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t));
    if (label.find(L'\0') != std::wstring_view::npos)
      return -1;

    officer_details_tabs.emplace(number, label);
    return 0;
  }

  if (operation == Operation::SetSpousePages) {
    if (target > 255)
      return -1;

    spouse_pages_enabled = argument != 0;
    spouse_pager_palette = static_cast<int>(target);
    return 0;
  }

  if (operation == Operation::RegisterOfficerOverlay) {
    if (!target || target > INT_MAX || argument < 0 || argument > 6)
      return -1;
    if (argument)
      officer_overlays[static_cast<int>(target)] = static_cast<int>(argument - 1);
    else
      officer_overlays.erase(static_cast<int>(target));
    ++officer_overlay_revision;
    return 0;
  }
  if (operation == Operation::DrawOfficerDetails)
    return draw_officer_details(target, data, bytes);
  if (operation == Operation::SetOfficerDetailsButton) {
    if (!officer_details_badge_page || target >= officer_button_slots || !data || !bytes ||
        bytes % sizeof(wchar_t) || bytes > 64)
      return -1;

    const int slot = static_cast<int>(target);
    const auto place = officer_button_place(slot, argument);
    if (!place)
      return -1;

    show_officer_button(*officer_details_badge_page, slot,
                        std::wstring(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t)), *place,
                        (argument & 1) != 0);
    return 0;
  }

  if (operation == Operation::SetOfficerDetails) {
    if (argument) {
      constexpr std::uint32_t image_header = 56;
      if (!officer_details_badge_page || argument < 1 || argument > officer_badge_count || !data ||
          target < sizeof(wchar_t) || target % sizeof(wchar_t) || target > 1024 ||
          bytes > 16 * 1024 * 1024)
        return -1;
      const auto image_offset = (target + 15) & ~std::uint64_t{15};
      const auto index = static_cast<int>(argument - 1);
      const bool title = index == officer_title_badge;
      if (bytes < image_offset + image_header)
        return -1;
      const auto *description = static_cast<const wchar_t *>(data);
      const auto length = target / sizeof(wchar_t);
      if (description[length - 1])
        return -1;
      auto *image = static_cast<std::byte *>(data) + image_offset;
      const auto image_size = static_cast<std::uint32_t>(bytes - image_offset);
      if (std::memcmp(image, "GT1G0600", 8) ||
          native_field<std::uint32_t>(image, 8) != image_size || native_field<std::uint32_t>(image, 16) != 1)
        return -1;
      auto &page = *officer_details_badge_page;
      const bool effect = index >= officer_battle_badge_count && index < officer_title_badge;
      std::wstring_view text(description, length - 1);
      const auto separator = text.find(L'\n');
      if ((effect || title) && separator == std::wstring_view::npos)
        return -1;
      const std::wstring label(effect || title ? text.substr(0, separator) : std::wstring_view{});
      const std::wstring key = effect || title
          ? L"effect:" + std::to_wstring(std::hash<std::string_view>{}(
                {reinterpret_cast<const char *>(image), image_size}))
          : std::to_wstring(page.tab) + L':' + description; // mods may describe different pictures alike
      auto &badge = page.badges[index];
      auto resource = page.badge_images.find(key);
      auto *scene = native_field<void *>(native_field<void *>(page.dialog, 0x98), 0x10);
      if (resource == page.badge_images.end()) {
        char name[40];
        sprintf_s(name, "s8ob_%zu", page.badge_images.size());
        auto registered = register_detail_image(scene, image, image_size, name);
        if (!registered.atlas)
          return 1;
        resource = page.badge_images.emplace(key, registered).first;
      }
      if (!resource->second.resource)
        return 2;
      const auto [x, y] = officer_badge_position(index);
      const int width = officer_badge_display_width(index);
      if (!badge.pane) {
        auto *nodes = static_cast<std::byte *>(scene) + 0x18;
        auto *table = native_field<std::uintptr_t *>(nodes, 0);
        const auto count = reinterpret_cast<std::size_t (*)(void *)>(table[3])(nodes);
        reinterpret_cast<void (*)(void *, std::size_t)>(table[12])(nodes, count + 1);
        badge.pane = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
            page.dialog, x, y, width, effect ? 32 : 50, 0x475);
        page.tooltip_behind_badge = page.badge_tooltips[0].text != nullptr;
      }
      if (!badge.pane)
        return 3;
      auto *methods = native_field<std::uintptr_t *>(badge.pane, 0);
      auto *drawable = reinterpret_cast<void *(*)(void *, int, int)>(methods[0x88 / 8])(badge.pane, 0, 0);
      if (!drawable)
        return 4;
      methods = native_field<std::uintptr_t *>(drawable, 0);
      reinterpret_cast<void (*)(void *, void *)>(methods[0x20 / 8])(drawable, resource->second.resource);
      const auto visibility = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
      if (effect || title) {
        if (!badge.label) {
          auto *nodes = static_cast<std::byte *>(scene) + 0x18;
          auto *table = native_field<std::uintptr_t *>(nodes, 0);
          const auto count = reinterpret_cast<std::size_t (*)(void *)>(table[3])(nodes);
          reinterpret_cast<void (*)(void *, std::size_t)>(table[12])(nodes, count + 1);
          badge.label = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
              native_ui_module + 0x1EDAB20)(page.dialog, x, y + 3, width, 27, L"");
          page.tooltip_behind_badge = page.badge_tooltips[0].text != nullptr;
          if (!badge.label)
            return 5;
          reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(
              badge.label, (static_cast<std::uint64_t>(title ? 25 : 22) << 25) | 1);
          reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(badge.label, title ? 0 : 1);
        }
        const auto left = x + std::max(0, (width - static_cast<int>(label.size()) * (title ? 25 : 22)) / 2);
        reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
            badge.label, static_cast<float>(left), static_cast<float>(y + (title ? 11 : 3)));
        reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(badge.label, label.c_str());
        visibility(badge.label, true);
      }
      badge.description = text;
      visibility(badge.pane, true);
      return 0;
    }
    if (!officer_details_response || !data || bytes % sizeof(wchar_t) || bytes > 4096)
      return -1;
    std::wstring_view text(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t));
    std::array<std::wstring, officer_details_sections> values;
    for (auto &value : values) {
      if (text.empty() && &value == &values.back())
        break;
      const auto end = text.find(L'\0');
      if (end == std::wstring_view::npos)
        return -1;
      value = text.substr(0, end);
      text.remove_prefix(end + 1);
    }
    if (!text.empty())
      return -1;
    *officer_details_response = std::move(values);
    return 0;
  }

  if (const auto result = invoke_save_service(operation, target, argument, data, bytes))
    return result;

  if (const auto result = invoke_options_service(operation, target, data, bytes))
    return result;
  if (const auto result = invoke_income_service(operation, target))
    return result;
  if (const auto result = invoke_work_research_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_city_facility_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_scheme_service(operation, target))
    return result;
  if (const auto result = invoke_raid_service(operation, target))
    return result;
  if (const auto result = invoke_duel_service(operation, target, argument))
    return result;
  if (const auto result = invoke_soldier_type_service(operation, target, argument))
    return result;
  if (const auto result = invoke_wind_officer_service(operation, target))
    return result;
  if (const auto result = invoke_domestic_gain_service(operation, target, argument))
    return result;
  if (const auto result = invoke_base_defense_service(operation, target, argument))
    return result;
  if (const auto result = invoke_recruitment_service(operation, target, argument))
    return result;
  if (const auto result = invoke_action_cost_service(operation, target, argument))
    return result;
  if (const auto result = invoke_battle_stat_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_battle_group_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_chronicle_event_service(operation, target, argument, data, bytes))
    return result;
  if (operation == Operation::OfficerItems)
    return officer_items(target, data, bytes);
  if (operation == Operation::MoveItem)
    return move_item(target, argument, data, bytes);
  if (operation == Operation::SageOfficer)
    return sage_officer(target, argument);
  if (operation == Operation::SetOfficerCity)
    return set_officer_city(target, argument);
  if (operation == Operation::PickTalent)
    return pick_talent(target);
  if (operation == Operation::DutyMerit)
    return duty_merit(target, argument);
  if (operation == Operation::NightWorkDecide)
    return open_night_work();
  if (operation == Operation::AskTalkChoice)
    return ask_talk_choice(data, bytes);
  if (operation == Operation::ShowTalkLines)
    return show_talk_lines(data, bytes, argument == 1);
  if (operation == Operation::ExchangeCommand)
    return exchange_command(target, argument, data, bytes);
  if (operation == Operation::StartPractice)
    return start_practice(target, argument);
  if (operation == Operation::OfficerFate)
    return officer_fate(target, argument);
  if (operation == Operation::PredictAlliance)
    return predict_alliance(target, argument);
  if (operation == Operation::SceneDuel)
    return scene_duel(target);
  if (operation == Operation::PlayEventTalkWaiting)
    return target && target <= UINT16_MAX ? play_event_talk_waiting(static_cast<std::uint16_t>(target), static_cast<std::uint64_t>(argument), data, bytes)
                                          : static_cast<std::int64_t>(Status::InvalidApi);
  if (operation == Operation::PlayChronicleScene)
    return play_chronicle_scene(target, argument, data, bytes);
  if (operation == Operation::ShowChronicleResult)
    return show_chronicle_result_window(target, argument, data, bytes);
  if (operation == Operation::HoldChronicleScreen)
    return hold_chronicle_screen(target, argument);
  if (const auto result = invoke_event_talk_service(operation, argument, data, bytes))
    return result;
  if (const auto result = invoke_background_service(operation, target))
    return result;
  if (const auto result = invoke_presentation_service(operation, target, data, bytes))
    return result;

  if (const auto result = invoke_march_service(operation, target, argument, data, bytes))
    return result;

  if (const auto result = invoke_ai_service(operation, target, argument, data, bytes))
    return result;

  if (const auto result = invoke_officer_action_service(operation, target, argument, data, bytes))
    return result;

  if (const auto result = invoke_political_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_entity_data_service(operation, target, argument, data, bytes))
    return result;
  if (const auto result = invoke_world_service(operation, target, argument, data, bytes))
    return result;

  if (operation == Operation::RegisterMenu) {
    if (!data || bytes != sizeof(MenuItem) ||
        (script_callback_event != Event::Configure && script_callback_event != Event::Open))
      return -1;
    const auto &item = *static_cast<const MenuItem *>(data);
    const int count = item.surface == MenuSurface::Function ? 13 : 6;
    const bool valid_placement = item.surface == MenuSurface::Palace || item.surface == MenuSurface::Shrine ||
                                 item.surface == MenuSurface::Tavern || item.surface == MenuSurface::Workshop ||
                                 item.surface == MenuSurface::Residence || item.surface == MenuSurface::Market || item.surface == MenuSurface::Camp ||
                                 item.surface >= MenuSurface::CouncilPlot
                                     ? item.template_id == 0 && item.insert_after == 0
                                     : item.template_id >= 1 && item.template_id < count && item.insert_after >= 1 &&
                                           item.insert_after < count;
    if (static_cast<int>(item.surface) < 0 || item.surface > MenuSurface::CouncilCampaign || item.action < 0 ||
        item.owner <= 0 || !valid_placement || !item.label || wcsnlen_s(item.label, 256) == 256)
      return -1;
    const auto found = std::find_if(menu_registrations.begin(), menu_registrations.end(), [&](const auto &value) {
      return value.surface == item.surface && value.action == item.action;
    });
    if (found != menu_registrations.end()) {
      found->label = item.label;
      found->owner = item.owner;
      found->template_id = item.template_id;
      found->insert_after = item.insert_after;
    } else {
      menu_registrations.push_back(
          {item.surface, item.action, item.template_id, item.insert_after, -1, item.label, item.owner});
    }
    return 0;
  }

  // A window row's button opens the game keypad straight over the edit window, as the
  // game's own value rows do (우호의 증표). The result comes back as NumberInput with
  // owner = -window id, apart from dialog owners.
  if (operation == Operation::InputNumber && native_ui_session.frames.empty() && active_window &&
      script_callback_event == Event::WindowClick && target == static_cast<std::uint64_t>(active_window->id)) {
    if (!data || bytes != sizeof(NumberInput) || argument)
      return -1;
    const auto input = *static_cast<const NumberInput *>(data);
    if (input.minimum < 0 || input.maximum < input.minimum || input.initial < input.minimum ||
        input.initial > input.maximum)
      return -1;
    const int owner = -active_window->id;
    native_ui_session.input.input_number(native_ui_module, input.initial, input.minimum, input.maximum,
                                         [owner](bool accepted, int value) {
                                           dispatch_mod_event(Event::NumberInput, owner, accepted ? value : -1);
                                         });
    return 0;
  }

  if (operation == Operation::SetMenuHidden) {
    // argument 0 or 2 may carry the text (UTF-16, no terminator) a facility menu shows on hover.
    if (argument < 0 || argument > 2 || (bytes && (argument == 1 || !data || bytes % sizeof(wchar_t) || bytes > 1024)))
      return -1;
    const std::wstring reason = bytes ? std::wstring(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t))
                                      : std::wstring();
    bool found = false, plot = false;
    for (auto &item : menu_registrations)
      if (item.action == static_cast<int>(target)) {
        // 시설 메뉴는 다시 만들 차례(facility_command_generation)가 바뀔 때만 다시 채워지므로, 열린 메뉴의 칸이
        // 숨김·흐림을 바꾸면 차례를 올린다. 바뀌지 않으면 올리지 않는다: 메뉴를 채우며 모드에 묻기 때문에 올리면 매 틀 다시 채운다.
        if (((item.surface >= MenuSurface::Palace && item.surface <= MenuSurface::Workshop) ||
             item.surface == MenuSurface::Residence || item.surface == MenuSurface::Market || item.surface == MenuSurface::Camp) &&
            (item.hidden != (argument == 1) || item.disabled != (argument == 2)))
          ++facility_command_generation;
        item.hidden = argument == 1;
        item.disabled = argument == 2;
        item.reason = reason;
        found = true;
        plot |= (item.surface >= MenuSurface::CouncilPlot && item.surface <= MenuSurface::CouncilPolicy) ||
                item.surface == MenuSurface::CouncilCampaign;
      }
    // At once only from the council's main command step (a mod's PlayerReady): elsewhere the menu may be
    // gone or another thread's, and it is filled anew with this state the next time it is built.
    if (plot && council_main_step.state)
      enable_council_plot();
    return found ? 0 : -1;
  }

  if (operation == Operation::RegisterWindowRow) {
    if (!data || bytes != sizeof(WindowRow) ||
        (script_callback_event != Event::Configure && script_callback_event != Event::Open))
      return -1;
    const auto &row = *static_cast<const WindowRow *>(data);
    if (row.slot < 4 || row.slot >= 10 || row.action < 0 || row.owner <= 0 || !row.label || !row.button ||
        wcsnlen_s(row.label, 256) == 256 || wcsnlen_s(row.button, 256) == 256)
      return -1;
    const auto found = std::find_if(window_registrations.begin(), window_registrations.end(),
                                    [&](const auto &value) { return value.slot == row.slot; });
    WindowRegistration registration{row.slot, row.action, row.label, row.button, row.owner};
    if (found == window_registrations.end())
      // Kept in slot order: rows are filled in this order (bind_native_window_row), not at the slot itself.
      window_registrations.insert(std::upper_bound(window_registrations.begin(), window_registrations.end(),
                                                   row.slot, [](int slot, const auto &value) { return slot < value.slot; }),
                                  std::move(registration));
    else
      *found = std::move(registration);
    return 0;
  }

  if (operation == Operation::ReleaseUiRegistration) {
    std::erase_if(menu_registrations, [target](const auto &item) { return item.owner == target; });
    std::erase_if(window_registrations, [target](const auto &item) { return item.owner == target; });
    return 0;
  }

  if (operation == Operation::ReadSelection) {
    auto &session = native_ui_session;
    if (session.frames.empty() || session.frame().script_owner != target ||
        session.frame().page != NativeDialogStyle::MultiSelect)
      return -8;
    {
      std::lock_guard lock(native_ui_mutex);
      if (session.source.epoch != native_ui_publication.epoch)
        return -10;
    }
    const auto &selection = session.frames.back()->selection_values;
    if (!data || bytes % sizeof(int) || bytes < selection.size() * sizeof(int))
      return -1;
    std::copy(selection.begin(), selection.end(), static_cast<int *>(data));
    return selection.size();
  }

  if (operation == Operation::ReadListOrder) {
    auto &session = native_ui_session;
    if (session.frames.empty() || session.frame().script_owner != target ||
        session.frame().page != NativeDialogStyle::List)
      return -8;
    const auto &frame = session.frame();
    const auto order = native_list_order(frame);
    if (!data || bytes % sizeof(int) || bytes < order.size() * sizeof(int))
      return -1;
    auto *out = static_cast<int *>(data);
    for (std::size_t at = 0; at < order.size(); ++at)
      out[at] = static_cast<int>(frame.visible[order[at]].action);
    return order.size();
  }

  // Restores the mod's persisted forced-effect mask; valid before a save is loaded.
  if (operation == Operation::SetJewelForceMask) {
    if (!data || bytes != sizeof(std::array<std::uint64_t, 8>))
      return -1;
    std::array<std::uint64_t, 8> mask{};
    std::memcpy(mask.data(), data, bytes);
    if (!set_jewel_force_mask(mask))
      return -9;
    std::lock_guard lock(native_ui_mutex);
    std::copy(mask.begin(), mask.end(), game_publication.mask);
    return 0;
  }

  if (operation == Operation::SetTraitCatalog)
    return set_trait_catalog(data, bytes);

  // The cheat overlay is a separate product; the mod manager has no overlay to open.
  if (operation == Operation::RequestOverlay)
    return static_cast<std::int64_t>(Status::MissingCapability);

  if (operation == Operation::ReadGameState) {
    if (!data || bytes != sizeof(UiPublication))
      return -1;
    std::lock_guard lock(native_ui_mutex);
    if (native_ui_session.source.epoch.value != game_publication.epoch)
      return -10;
    auto &output = *static_cast<UiPublication *>(data);
    output = game_publication;
    return 0;
  }

  if (operation == Operation::SubmitGameCommand) {
    if (!data || !bytes || bytes % sizeof(UiJewelCommand) || bytes > 256 * sizeof(UiJewelCommand))
      return -1;
    const auto *commands = static_cast<const UiJewelCommand *>(data);
    const auto count = bytes / sizeof(UiJewelCommand);
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || !game_publication.has_bitmap)
      return -8;
    for (std::uint32_t i = 0; i < count; ++i) {
      if (commands[i].epoch != game_publication.epoch)
        return -10;
      if (commands[i].raw_id >= 272)
        return -1;
    }
    // Script callbacks run on the game thread, so the edit is applied in place.
    for (std::uint32_t i = 0; i < count; ++i) {
      if (!apply_jewel_command(commands[i]))
        return -9;
      const auto raw_id = commands[i].raw_id;
      if (raw_id) {
        auto &byte = game_publication.bitmap[raw_id >> 3];
        const auto bit = static_cast<std::uint8_t>(1u << (raw_id & 7));
        byte = commands[i].open ? byte | bit : byte & ~bit;
      }
    }
    const auto mask = jewel_force_mask();
    std::copy(mask.begin(), mask.end(), game_publication.mask);
    return 0;
  }

  if (operation == Operation::SetWindowDirty) {
    const auto found = std::find_if(native_windows.begin(), native_windows.end(),
                                    [target](const auto &value) { return value.second.id == target; });
    if (found == native_windows.end())
      return -8;
    found->second.dirty = argument != 0;
    return 0;
  }

  if (operation >= Operation::SetTreeNodes && operation <= Operation::GetTreeCategory) {
    auto &session = native_ui_session;
    if (session.frames.empty() || session.frame().script_owner != target ||
        session.frame().page != NativeDialogStyle::GemTree)
      return -8;
    {
      std::lock_guard lock(native_ui_mutex);
      if (session.source.epoch != native_ui_publication.epoch)
        return -10;
    }
    if (script_callback_event == Event::Closing || script_callback_event == Event::Closed)
      return -8;
    if (operation == Operation::GetTreeCategory) {
      if (!native_tree_view.layout)
        return -8;
      void *tree = native_field<void *>(native_tree_view.layout, 0x288);
      return native_field<std::uint8_t>(tree, 0x1F8);
    }
    if (operation == Operation::SetTreeNodes) {
      if ((!data && bytes) || bytes % sizeof(TreeNode) || bytes > 512 * sizeof(TreeNode))
        return -1;
      const auto *nodes = static_cast<const TreeNode *>(data);
      for (std::uint32_t i = 0; i < bytes / sizeof(TreeNode); ++i)
        if (nodes[i].id >= 512 || nodes[i].opened > 1 || nodes[i].enabled > 1)
          return -1;
      native_tree_view.nodes.clear();
      for (std::uint32_t i = 0; i < bytes / sizeof(TreeNode); ++i)
        native_tree_view.nodes.emplace(nodes[i].id, nodes[i]);
      native_tree_view.refresh = true;
      return 0;
    }
    if (!data || bytes != sizeof(TreeFooter))
      return -1;
    const auto &footer = *static_cast<const TreeFooter *>(data);
    if (footer.action < 0 || footer.action > 1 || (footer.label && wcsnlen_s(footer.label, 256) == 256) ||
        (footer.action == 1 && footer.label))
      return -1;
    const auto found = std::find_if(native_tree_view.footers.begin(), native_tree_view.footers.end(),
                                    [&](const auto &item) { return item.action == footer.action; });
    TreeView::Footer item{footer.action, footer.enabled != 0, footer.label ? footer.label : L"",
                          footer.label != nullptr};
    if (found == native_tree_view.footers.end())
      native_tree_view.footers.push_back(std::move(item));
    else
      *found = std::move(item);
    return 0;
  }

  return std::nullopt;
}

// 장수 기록의 얼굴 번호(+ 0x2E). 전투맵의 부대 표시가 부대장을 이 번호로만 가진다. 판 밖이거나 없는 장수면 0xFFFF.
std::uint16_t officer_face(std::uint64_t officer) {
  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = native_ui_publication.epoch.value;
  }
  WorldEntityBinding binding{};
  const auto status =
      invoke_world_service(Operation::ResolveOfficer, officer, static_cast<std::int64_t>(epoch), &binding, sizeof(binding));
  if (!status || *status <= 0)
    return 0xFFFF;
  return native_field<std::uint16_t>(reinterpret_cast<void *>(binding.memory.address), 0x2E);
}
