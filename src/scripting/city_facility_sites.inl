// 구주의 번영: 도시 화면의 시설 아이콘·명령 목록을 모드가 바꾸고, 빈 판(시설 1)에 새 시설을 띄운다.
// 조사와 시험: docs/design/City_Facility_Extension.md (아이콘 그림 바꾸기, 빈 판 살리기, 「시설 안」 상태 빌리기).
//
// - 아이콘: 0x1603870(아이콘, 도시, 시설)이 아이콘 배치의 조각 이름(글자 세 상태 _00·_02·_03, 원판 base_0~5, 빛 테두리
//   base_*_frame)에 그 시설 그림을 묶는다. 그 뒤에 모드 그림으로 같은 이름을 다시 묶는다(0xAADB20). 아이콘마다 제 이름표라
//   다른 시설에 번지지 않는다. 모드가 지운 자리는 0x1603870 을 다시 불러 원래 그림으로 되돌린다.
// - 명령 목록: 0x1609ED0(목록, 도시, 시설)이 시설 명령을 채운 뒤, 공사 중인 시설이면 원래 명령을 모두 숨기고 첫 칸에
//   「건설」 하나만 둔다(공사 중 원래 내정 불가).
// - 빈 판: 도시 화면 채우기(0x1611150) 뒤에 주인 +0x210 의 판을 꾸며 보인다. 메뉴 여는 위치 번호(0x18219E0, 시설 1 → 9),
//   자리(0x16B04B0, 농촌·궁성 위치점의 가운데), 누르면 농촌 장면을 빌려 「시설 안」 상태로 들어간다(0x16E400, 초점 번호).
// - 「건설」 실행: 공방 「연구」와 같이 게임의 기술 실행 화면을 빌린다(work_research_tab.inl 의 실행 덮어쓰기). 모드가
//   답한 값(점수/목표치, 한 번의 증가, 연계)을 연구 값 자리에 잠시 넣고 실행이 끝나면 되돌린다.

struct CityFacilityIcon {
  std::array<std::vector<std::byte>, 8> pieces; // text-normal·hi·dim, base-normal·hi·dim, frame-gold·white
  std::array<void *, 8> atlases{};
};

// menu: 0 원래 명령, 1 「건설」(누를 수 있음), 2 「건설」(흐림, reason 이 까닭), 3 명령 없음,
// 4 「운용」(완공한 특수 시설, reason 이 설명), 5 「운용」(흐림, reason 이 까닭).
struct CityFacilitySite {
  std::string icon;
  std::uint8_t menu = 0;
  std::wstring reason;
};

std::unordered_map<std::string, CityFacilityIcon> city_facility_icons;
// 도시 << 8 | 시설. 도시 0 은 모든 도시의 기본 아이콘(그림만 쓰고 명령은 게임 그대로)이고, 그 시설 11 은 시설 9 가
// 여관인 도시의 것이다(9 는 0x17ABB60(도시) 가 참이면 자택, 거짓이면 여관).
std::unordered_map<std::uint32_t, CityFacilitySite> city_facility_sites;
constexpr int city_inn_facility = 11;
unsigned city_site_generation = 1;

ui_detail::Hook city_icon_hook{}, city_commands_hook{}, city_fill_hook{}, city_locator_hook{}, city_point_hook{},
    city_scene_hook{}, city_decide_hook{}, city_run_enter_hook{}, city_pad_links_hook{}, city_pad_focus_hook{},
    city_select_hook{}, city_pad_activate_hook{};

const CityFacilitySite *city_site(void *city, int facility) {
  const int number = work_city_number(city);
  const auto found = city_facility_sites.find(static_cast<std::uint32_t>(number << 8 | facility));
  return number && found != city_facility_sites.end() ? &found->second : nullptr;
}

// 아이콘을 꾸밀 자리: 그 도시의 자리, 없으면 모든 도시의 기본 아이콘.
const CityFacilitySite *city_icon_site(void *city, int facility) {
  if (const auto *site = city_site(city, facility); site && !site->icon.empty())
    return site;

  int number = facility;
  if (facility == 9 && !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x17ABB60)(city))
    number = city_inn_facility;
  const auto found = city_facility_sites.find(static_cast<std::uint32_t>(number));

  return found != city_facility_sites.end() ? &found->second : nullptr;
}

void *city_icon_atlas(CityFacilityIcon &icon, int piece) {
  if (!icon.atlases[piece] && !icon.pieces[piece].empty()) {
    struct { std::uintptr_t methods; const void *data; std::uint64_t size, position; } stream{
        native_ui_module + 0x271FA68, icon.pieces[piece].data(), icon.pieces[piece].size(), 0
    };

    icon.atlases[piece] = reinterpret_cast<void *(*)(void *, void *, int, int)>(native_ui_module + 0x78E8D0)(
        *reinterpret_cast<void **>(native_ui_module + 0x2EA6880), &stream, 0, INT_MAX);
  }

  return icon.atlases[piece];
}

// 0x1603870 이 묶는 조각 이름과 그 자리의 그림. 글자 조각 이름은 게임 문자열(0x219EDA0 등)을 그대로 쓴다.
constexpr int farm_facility = 3, gate_facility = 7;
bool facility_closed_at_dawn(int facility);

void dress_city_icon(void *icon, CityFacilityIcon &set, int facility) {
  const auto module = native_ui_module;
  const auto name = [module](std::uintptr_t slot) { return *reinterpret_cast<const char **>(module + slot); };

  const std::pair<const char *, int> slots[]{
      {name(0x219EDA0), 0}, {name(0x219EDA8), 1}, {name(0x219EDB0), 2},
      {"030_btn_shisetsu_base_0", 3}, {"030_btn_shisetsu_base_1", 4}, {"030_btn_shisetsu_base_2", 4},
      {"030_btn_shisetsu_base_4", 4}, {"030_btn_shisetsu_base_3", 5}, {"030_btn_shisetsu_base_5", 5},
      {"030_btn_shisetsu_base_1_frame", 6}, {"030_btn_shisetsu_base_4_frame", 6},
      {"030_btn_shisetsu_base_5_frame", 7}};

  auto *table = native_field<std::uintptr_t *>(icon, 0);
  auto *holder = reinterpret_cast<std::byte *(*)(void *)>(table[0x190 / 8])(icon);
  void *context = holder ? native_field<void *>(holder, 0x10) : nullptr;
  if (!context)
    return;

  const bool closed = (facility == farm_facility && city_facilities_at_night()) || facility_closed_at_dawn(facility);
  constexpr std::array<int, 8> disabled_pieces{2, 2, 2, 5, 5, 5, 7, 7};
  for (const auto &[slot, piece] : slots)
    if (slot)
      if (void *atlas = city_icon_atlas(set, closed ? disabled_pieces[piece] : piece))
        reinterpret_cast<void (*)(void *, const char *, void *, std::uint8_t)>(module + 0xAADB20)(
            context, slot, static_cast<std::byte *>(atlas) + 0x28, 1);

  // 궁성(2)만 세력 앞글자를 글자 부품 0x29 에 적는다. 모드 그림에는 이름이 그려져 있으므로 지운다.
  if (facility == 2)
    reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(module + 0x1D17190)(
        static_cast<std::byte *>(icon) + 0x140, 0x29, L"", 1);
}

int city_spare_dressing = 0; // 빈 판을 꾸미는 동안 그 판이 빌린 시설 번호 대신 1 로 본다

std::uintptr_t native_city_icon(void *icon, void *city, std::uintptr_t facility, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, void *, std::uintptr_t, std::uintptr_t)>(
      city_icon_hook.original)(icon, city, facility, d);
  const int number = city_spare_dressing ? 1 : static_cast<int>(facility & 0xFF);
  if (const auto *site = icon && city ? city_icon_site(city, number) : nullptr; site && !site->icon.empty())
    if (auto found = city_facility_icons.find(site->icon); found != city_facility_icons.end())
      dress_city_icon(icon, found->second, number);

  return result;
}

// 공사 중인 시설: 원래 명령은 숨기고 첫 칸에 「건설」. 누를 때 쓰려고 단추마다 도시·시설을 적어 둔다.
std::unordered_map<void *, std::uint32_t> construction_buttons;

bool city_facilities_at_night() {
  using Query = bool (*)();
  static Query query = nullptr;
  static ULONGLONG retry = 0;
  if (!query && GetTickCount64() >= retry) {
    retry = GetTickCount64() + 1000;
    if (auto cities = GetModuleHandleW(L"S8.Pungun.Cities.dll"))
      query = reinterpret_cast<Query>(GetProcAddress(cities, "S8IsCityNight"));
  }

  return query && query();
}

bool city_facilities_at_dawn() {
  using Query = bool (*)();
  static Query query = nullptr;
  static ULONGLONG retry = 0;
  if (!query && GetTickCount64() >= retry) {
    retry = GetTickCount64() + 1000;
    if (auto cities = GetModuleHandleW(L"S8.Pungun.Cities.dll"))
      query = reinterpret_cast<Query>(GetProcAddress(cities, "S8IsCityDawn"));
  }

  return query && query();
}

// 새벽에는 주점(8)과 자택(9, 휴양으로 달을 넘겨야 하므로)만 연다.
bool facility_closed_at_dawn(int facility) {
  return !facility_open_after_council(facility) && city_facilities_at_dawn();
}

// 밤에는 외출과 상업(80)·보수(81)·치안(82)·기술(83)·연구·건설·운용을 막는다. 개간(79)은 농촌째 막힌다.
const wchar_t *night_blocked_command_reason(int command) {
  if (command == city_outing_command && outing_blocked_by_campaign)
    return L"전역 지방에서는 외출할 수 없습니다.";
  if (!city_facilities_at_night())
    return nullptr;
  if (command == city_outing_command)
    return L"야간에는 외출할수 없습니다.";
  if ((command >= 80 && command <= 83) || command == work_research_button_id || command == construction_button_id)
    return L"야간에는 내정을 할 수 없습니다.";

  return nullptr;
}

void set_facility_input(void *control, bool enabled) {
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(control, 0)[0x110 / 8])(control, enabled);
}

ui_detail::Hook city_command_enabled_hook{};

// Both command-list construction and reopening call this button override. Its disabled
// branch clears the input flag and applies the game's disabled caption palette (0x35).
std::uintptr_t native_city_command_enabled(void *button, int enabled) {
  if (native_field<std::uint16_t>(button, 0x288) == city_outing_command) {
    outing_blocked_by_campaign = false;
    dispatch_mod_event(Event::OutingBlockQuery, 0);
  }

  if (enabled && night_blocked_command_reason(native_field<std::uint16_t>(button, 0x288)))
    enabled = 0;
  return reinterpret_cast<std::uintptr_t (*)(void *, int)>(city_command_enabled_hook.original)(button, enabled);
}

std::uintptr_t native_city_commands(void *menu, void *city, std::uintptr_t facility, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, void *, std::uintptr_t, std::uintptr_t)>(
      city_commands_hook.original)(menu, city, facility, d);
  const int number = city_spare_dressing ? 1 : static_cast<int>(facility & 0xFF);
  const auto *site = menu ? city_site(city, number) : nullptr;
  if (!site || site->menu == 0)
    return result;

  for (int slot = 0; slot < 8; ++slot) {
    void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *));
    if (!button)
      continue;

    if (slot == 0 && site->menu != 3) {
      const bool operate = site->menu == 4 || site->menu == 5;
      claim_facility_button(button, construction_button_id, operate ? L"운용" : L"건설",
                            site->menu == 1 || site->menu == 4);
      construction_buttons[button] = static_cast<std::uint32_t>(work_city_number(city) << 8 | number);
      continue;
    }

    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(button, 0)[0x108 / 8])(button, false);
  }

  return result;
}

// ── 빈 판(시설 1) ──
constexpr int city_spare_active = 9, city_spare_idle = 8; // 메뉴 여는 위치 번호, 열지 않는 번호
constexpr int city_spare_pair[2]{0, 6};                   // 농촌·궁성 위치점의 가운데에 둔다
bool city_quay = false;
bool city_riverside_workshop = false;
bool city_harbor_stage = false;
int city_river_selection = 0;
struct RiverSite {
  float center[3];
  float sign[3];
};
// 건조대, 자택, 사당, 시장 순서. 건업의 모형을 만들 때 함께 기록한다.
std::array<RiverSite, 4> river_sites{};
RiverSite workshop_site{};
bool city_chengdu_stage = false;
std::array<RiverSite, 3> chengdu_sites{}; // 촉금 공방, 시장, 주점
std::array<RiverSite, 3> chengdu_courts{}; // 둔영, 자택, 사당
bool city_chengdu_courts = false;

const RiverSite *chengdu_destination(int facility) {
  if (!city_chengdu_stage)
    return nullptr;
  if (facility == 4)
    return &chengdu_sites[1];
  if (city_chengdu_courts) {
    static constexpr RiverSite kiln{{-7150, 700, 100}, {-6550, 2200, 400}};
    if (facility == 6)
      return &kiln;
    if (facility == 5)
      return &chengdu_courts[0];
    if (facility == 9 || facility == 10)
      return &chengdu_courts[facility - 8];
  }
  return facility == 8 ? &chengdu_sites[2] : nullptr;
}

ui_detail::Hook city_camera_target_hook{}, city_light_target_hook{};
int city_spare_borrow = 0;
int city_borrow_slot = 2;
constexpr int city_spare_scene = 7;                       // 농촌 장면
void *city_owner = nullptr;      // 도시 화면 주인(+0x210 이 빈 판)
void *city_spare_panel = nullptr; // 모드가 꾸민 빈 판, 없으면 null
void *city_spare_clicked = nullptr;
void *city_updating = nullptr; // 0x1600E60 이 갱신 중인 판
void *city_stage = nullptr;    // 위치점 무대(+0x64 초점 번호, +8*n 위치점)
bool city_spare_entered = false;
float city_points[10][3]{};
bool city_point_seen[10]{};

void show_city_panel(void *panel, bool visible) {
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(panel, 0)[0x108 / 8])(panel, visible);
}

// entered: 빈 판의 시설 안에 들어가 있다(「건설」 실행에서 돌아온 때 등). 그때는 위치 번호를 쉬는 번호로 돌리지 않고
// 판을 보인다. 시설 안에서는 도시 화면이 숨은 것으로 쳐서(+0x261) 그 값대로 숨기면 판의 메뉴까지 사라진다.
void dress_city_spare(void *panel, void *city, bool entered = false) {
  city_spare_dressing = 1;
  if (void *icon = native_field<void *>(panel, 0x1E0))
    // 사당(10) 그림을 빌리면 사당의 파란 알림 점까지 따라와서, 장면을 빌리는 농촌(3) 그림을 바탕으로 꾸민다.
    reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1603870)(icon, city, 3);
  if (void *menu = native_field<void *>(panel, 0x1D8))
    reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1609ED0)(menu, city, 4);
  city_spare_dressing = 0;

  native_field<std::uint8_t>(panel, 0x294) = 1;
  if (entered) {
    // 「건설」 실행 창이 떠 있는 동안에는 숨긴다: 보이면 판의 아이콘과 명령이 실행 창 위에 겹쳐 남는다.
    show_city_panel(panel, !(construction_running && work_exec_open));
    return;
  }

  native_field<std::int32_t>(panel, 0x290) = city_spare_idle;
  // 도시 화면 채우기(0x1611150)가 판마다 하는 대로: 주인 +0x261(0x16111E0 이 세우는 「도시 화면 숨김」)이 0 일 때만
  // 보인다. 무조건 보이면 도시 화면이 숨을 때 남고, 나타날 때 먼저 그려진다.
  show_city_panel(panel, !city_owner || native_field<std::uint8_t>(city_owner, 0x261) == 0);
}

void *city_of_owner(void *owner) {
  void *palace = owner ? native_field<void *>(owner, 0x218) : nullptr; // 궁성 판(시설 2)
  return palace ? native_field<void *>(palace, 0x280) : nullptr;
}

// 빈 판을 모드의 자리 표대로 맞춘다: 있으면 꾸며 보이고, 없으면 숨긴다.
void sync_city_spare() {
  void *panel = city_owner ? native_field<void *>(city_owner, 0x210) : nullptr;
  void *city = city_of_owner(city_owner);
  if (!panel || !city)
    return;

  const auto *site = city_site(city, 1);
  city_harbor_stage = false;
  city_chengdu_stage = false;
  city_chengdu_courts = false;
  city_riverside_workshop = false;
  const int city_id = work_city_number(city);
  if (city_id == 44 || city_id == 27 || (city_id == 20 && site && site->icon == "unique-changan")) {
    if (auto module = GetModuleHandleW(L"S8.BigCity.dll")) {
      wchar_t path[MAX_PATH]{};
      const auto size = GetModuleFileNameW(module, path, MAX_PATH);
      if (size && size < MAX_PATH) {
        std::ifstream data(std::filesystem::path(path).parent_path() / L"files/stage.data", std::ios::binary);
        std::array<char, 8> tag{};
        if (city_id == 27) {
          // 뒤쪽의 장안과 건업 배치표는 기존 판에서도 같은 자리에서 읽는다.
          data.seekg(-static_cast<std::streamoff>(sizeof chengdu_sites + sizeof river_sites + sizeof workshop_site +
                                                  3 * tag.size()), std::ios::end);
          data.read(reinterpret_cast<char *>(chengdu_sites.data()), sizeof chengdu_sites);
          data.read(tag.data(), tag.size());
          const auto valid = [](const RiverSite &place) {
            const auto inside = [](const float *p) {
              return p[0] >= -24000 && p[0] <= 23000 && p[1] >= 0 && p[1] <= 3500 &&
                     p[2] >= -60000 && p[2] <= 11000;
            };
            return inside(place.center) && inside(place.sign);
          };
          city_chengdu_stage = data && std::string_view(tag.data(), tag.size()) == "CDLOOM01" &&
              std::all_of(chengdu_sites.begin(), chengdu_sites.end(), valid);
          if (city_chengdu_stage) {
            data.seekg(-static_cast<std::streamoff>(sizeof chengdu_courts + sizeof chengdu_sites +
                2 * tag.size()), std::ios::cur);
            data.read(reinterpret_cast<char *>(chengdu_courts.data()), sizeof chengdu_courts);
            data.read(tag.data(), tag.size());
            city_chengdu_courts = data && std::string_view(tag.data(), tag.size()) == "CDYARD01" &&
                std::all_of(chengdu_courts.begin(), chengdu_courts.end(), valid);
          }
          city_riverside_workshop = city_chengdu_stage && site && site->icon == "unique-chengdu";
          if (city_riverside_workshop)
            workshop_site = chengdu_sites[0];
        } else if (city_id == 20) {
          data.seekg(-static_cast<std::streamoff>(sizeof river_sites + sizeof workshop_site + 2 * tag.size()), std::ios::end);
          data.read(reinterpret_cast<char *>(&workshop_site), sizeof workshop_site);
          data.read(tag.data(), tag.size());
          const auto nearby = [](const float *p) {
            return p[0] >= -23500 && p[0] <= -12500 && p[1] >= 0 && p[1] <= 3500 &&
                   p[2] >= -28500 && p[2] <= -19500;
          };
          city_riverside_workshop = data && std::string_view(tag.data(), tag.size()) == "CAWORK01" &&
                             nearby(workshop_site.center) && nearby(workshop_site.sign);
        } else {
          data.seekg(-static_cast<std::streamoff>(sizeof river_sites + tag.size()), std::ios::end);
          data.read(reinterpret_cast<char *>(river_sites.data()), sizeof river_sites);
          data.read(tag.data(), tag.size());
          city_harbor_stage = data && std::string_view(tag.data(), tag.size()) == "JYQUAY03" &&
              std::all_of(river_sites.begin(), river_sites.end(), [](const RiverSite &site) {
                const auto inside = [](const float *p) {
                  return p[0] >= 2000 && p[0] <= 18500 && p[1] >= 0 && p[1] <= 3000 &&
                         p[2] >= -31000 && p[2] <= 6400;
                };
                return inside(site.center) && inside(site.sign);
              });
        }
      }
    }
  }
  city_quay = city_harbor_stage && site && site->icon == "unique-moling";
  // 주점의 명령 상태만 빌리고 확대 좌표와 조명은 건조장 것을 쓴다.
  city_spare_borrow = (city_quay || city_riverside_workshop) ? 4 : 0;
  city_borrow_slot = (city_quay || city_riverside_workshop) ? 7 : 2;
  if (site) {
    dress_city_spare(panel, city, city_spare_clicked == panel && city_spare_entered);
    city_spare_panel = panel;
  } else if (city_spare_panel == panel) {
    show_city_panel(panel, false);
    native_field<std::uint8_t>(panel, 0x294) = 0;
    city_spare_panel = nullptr;
  }
}

std::uintptr_t native_city_fill(void *owner, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_fill_hook.original)(owner, b, c, d);
  // 빈 판의 시설 안에서 내정 실행(「건설」)을 마치고 돌아오면 게임이 도시 화면을 다시 채운다. 이때 시설 안 상태를 놓으면
  // 빈 판이 위치 번호를 내주어 메뉴가 다시 뜨지 않으므로, 초점이 아직 빌린 위치점이면 상태를 이어 간다.
  const bool inside = city_spare_clicked && city_spare_entered && city_stage &&
                      native_field<std::int32_t>(city_stage, 0x64) == city_spare_borrow;
  city_owner = owner;
  city_spare_panel = nullptr;
  city_spare_clicked = nullptr;
  city_spare_entered = false;

  if (inside)
    if (void *panel = native_field<void *>(owner, 0x210)) {
      city_spare_clicked = panel;
      city_spare_entered = true;
    }

  sync_city_spare();
  if (!city_spare_panel) {
    city_spare_clicked = nullptr;
    city_spare_entered = false;
  }

  return result;
}

std::uint8_t native_city_locator(std::uint8_t facility) {
  const auto result = reinterpret_cast<std::uint8_t (*)(std::uint8_t)>(city_locator_hook.original)(facility);
  return facility == 1 && city_spare_panel ? static_cast<std::uint8_t>(city_spare_active) : result;
}

// 시설 안으로 들어갈 때에는 표지용 보정을 거치지 않고 무대의 물체 좌표를 곧바로 읽는다.
std::uintptr_t native_city_camera_target(void *object, float *out) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, float *)>(
      city_camera_target_hook.original)(object, out);
  if ((city_harbor_stage || city_chengdu_stage || city_riverside_workshop) && _ReturnAddress() == reinterpret_cast<void *>(native_ui_module + 0x184680E)) {
    if ((city_quay || city_riverside_workshop) && city_spare_clicked)
      std::copy_n(city_riverside_workshop ? workshop_site.center : river_sites[0].center, 3, out);
    else if (const auto *place = chengdu_destination(city_river_selection))
      std::copy_n(place->center, 3, out);
    else if (city_harbor_stage && (city_river_selection == 9 || city_river_selection == 10))
      std::copy_n(river_sites[city_river_selection - 8].center, 3, out);
    else if (city_harbor_stage && city_river_selection == 4)
      std::copy_n(river_sites[3].center, 3, out);
  }
  return result;
}

// 조선소 조명은 건업 전용 무대의 표시 묶음 30. 주점의 조명과 겹치지 않게 한다.
void native_city_light_target(void *state, int point) {
  reinterpret_cast<void (*)(void *, int)>(city_light_target_hook.original)(state, point);
  if (city_chengdu_courts && city_chengdu_stage) {
    // 자택과 사당은 위치점 7을 공유한다. 확대 전에는 갱신 중인 판으로 구분한다.
    bool shrine = false;
    if (native_field<int>(state, 0x78 + 8 * 4)) {
      shrine = city_river_selection == 10;
      if (city_updating)
        shrine = native_field<std::uint8_t>(city_updating, 0x294) == 10;
      // 전경에서 두 표지의 공용 위치점만 전달될 때는 위쪽 사당과 아래쪽 자택을 구분한다.
      if (!city_stage || native_field<int>(city_stage, 0x64) == -1) {
        const HWND window = GetForegroundWindow();
        POINT cursor{};
        RECT bounds{};
        if (GetCursorPos(&cursor) && ScreenToClient(window, &cursor) && GetClientRect(window, &bounds) &&
            cursor.x > bounds.right / 2 && PtInRect(&bounds, cursor))
          shrine = cursor.y < bounds.bottom / 2;
      }
    }
    native_field<int>(state, 0x78 + 30 * 4) = shrine;
    if (shrine)
      native_field<int>(state, 0x78 + 8 * 4) = 0;
  }
  if (city_harbor_stage) {
    const bool ship = city_quay && ((point == 4 && city_spare_clicked) || point == city_spare_active);
    native_field<int>(state, 0x78 + 30 * 4) = ship;
    if (ship)
      native_field<int>(state, 0x78 + 5 * 4) = 0;
  }
}

// 0x16B04B0(무대, 위치점, 좌표 3개, ?, 보정): 판 갱신(돌아올 자리 0x160106E)이 그 판의 화면 자리를 묻는다. 빈 판이면 두
// 위치점의 가운데를 준다. 다른 판의 답은 기억해 둔다. 다섯째 인자(스택)는 도시·위치점별 보정치를 더할지다: 넘기지 않으면
// 쓰레기 값이 되어 사당·자택처럼 보정이 있는 아이콘이 마우스를 올릴 때마다 제자리와 보정 없는 자리를 오간다.
std::uintptr_t native_city_point(void *stage, std::uintptr_t index, float *out, std::uintptr_t d,
    std::uintptr_t offset) {
  const auto original = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, float *, std::uintptr_t,
                                                            std::uintptr_t)>(city_point_hook.original);
  const bool update = _ReturnAddress() == reinterpret_cast<void *>(native_ui_module + 0x160106E);
  if (!update)
    return original(stage, index, out, d, offset);

  city_stage = stage;
  const bool spare = city_spare_panel && city_updating == city_spare_panel;
  const auto result = original(stage, spare ? city_spare_pair[0] : index, out, d, offset);
  const int at = static_cast<int>(index & 0xFF);

  if (!spare) {
    if ((city_harbor_stage || city_chengdu_stage) && out && city_updating) {
      const auto facility = native_field<std::uint8_t>(city_updating, 0x294);
      if (city_chengdu_stage) {
        if (const auto *place = chengdu_destination(facility))
          std::copy_n(place->sign, 3, out);
      } else if (at == 7 && (facility == 9 || facility == 10))
        std::copy_n(river_sites[facility - 8].sign, 3, out);
      else if (at == 1 && facility == 4)
        std::copy_n(river_sites[3].sign, 3, out);
    }
    if (out && at < 10) {
      std::copy_n(out, 3, city_points[at]);
      city_point_seen[at] = true;
    }

    return result;
  }

  if ((city_quay || city_riverside_workshop) && out) {
    std::copy_n(city_riverside_workshop ? workshop_site.sign : river_sites[0].sign, 3, out);
    return 1;
  }
  const int a = city_spare_pair[0], b = city_spare_pair[1];
  if (out && city_point_seen[a] && city_point_seen[b])
    for (int k = 0; k < 3; ++k)
      out[k] = (city_points[a][k] + city_points[b][k]) / 2;
  return 1;
}

// 평정 직전에 들어온 선택이나 새벽에 남은 메뉴도 원작 명령으로 넘기지 않는다.
bool city_command_blocked(void *callback) {
  if (night_council_blocks_facilities())
    return true;
  if (!city_facilities_at_dawn())
    return false;

  void *menu = native_field<void *>(callback, 8);
  void *in_game = council_room_in_game();
  void *layout = in_game ? native_field<void *>(in_game, 0xBB8) : nullptr;

  for (int i = 0; layout && i < 10; ++i) {
    void *panel = native_field<void *>(layout, 0x210 + i * sizeof(void *));
    if (panel && native_field<void *>(panel, 0x1D8) == menu)
      return !facility_open_after_council(native_field<std::uint8_t>(panel, 0x294));
  }

  return false;
}

// 0x15FF210(판, …): 판을 눌렀다.
std::uintptr_t native_city_decide(void *panel, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  if (night_council_blocks_facilities())
    return 0;
  if (panel && native_field<std::uint8_t>(panel, 0x294) == farm_facility && city_facilities_at_night())
    return 0;
  if (panel && facility_closed_at_dawn(native_field<std::uint8_t>(panel, 0x294)))
    return 0;

  city_river_selection = panel ? native_field<std::uint8_t>(panel, 0x294) : 0;
  if (city_spare_panel) {
    if (city_spare_entered && city_owner) {
      // 초점으로 열린 메뉴는 아이콘 상태가 0일 수 있다. 원작이 닫기 경로를 타도록 맞춘다.
      if (panel == city_spare_panel) {
        if (auto *icon = native_field<void *>(panel, 0x1E0))
          native_field<std::uint32_t>(icon, 0x1C8) = 1;
      } else if (auto *real = native_field<void *>(city_owner, 0x210 + city_borrow_slot * sizeof(void *))) {
        native_field<std::int32_t>(real, 0x290) = city_spare_borrow;
        native_field<std::int32_t>(city_spare_panel, 0x290) = city_spare_idle;
      }
    }
    city_spare_clicked = panel == city_spare_panel ? panel : nullptr;
    if (!city_spare_clicked)
      city_spare_entered = false;
  }

  return reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_decide_hook.original)(panel, b, c, d);
}

// 0x16E400(콜백, …): 판 결정 뒤 주인 +0x264 에 들어갈 장면을 적는다. 빈 판이면 빌린 건물의 장면으로 들어간다.
std::uintptr_t native_city_scene(void *callback, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_scene_hook.original)(callback, b, c, d);
  if (city_spare_clicked && !city_spare_entered && callback) {
    if (void *owner = native_field<void *>(callback, 8)) {
      auto &scene = native_field<std::uint32_t>(owner, 0x264);
      // 열린 시설을 다시 누르면 원작이 기록한 도시 복귀 명령을 유지한다.
      if (scene != 6)
        scene = (city_quay || city_riverside_workshop) ? 11 : city_spare_scene;
    }
  }
  return result;
}

// 메뉴 닫기: 0x15FF210 의 닫는 갈래 그대로(빈 판은 초점 경로로 열려 +0x29C 가 0 이다).
void shut_city_spare_menu(void *panel) {
  void *icon = native_field<void *>(panel, 0x1E0), *menu = native_field<void *>(panel, 0x1D8);
  if (!icon || !menu || native_field<std::uint32_t>(icon, 0x1C8) == 0)
    return;

  reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(panel, 0)[0x240 / 8])(panel);
  native_field<std::uint8_t>(panel, 0x29C) = 0;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1605C20)(menu);
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(icon, 0)[0x110 / 8])(icon, false);
  native_field<std::uint32_t>(icon, 0x1C8) = 0;
}

// 0x1600E60 의 원본 앞: 시설 안 초점이 빌린 위치점이 된 동안만 빈 판이 그 번호를 맡고 진짜 농촌 판은 쉰다.
void steer_city_spare(void *panel) {
  city_updating = panel;
  if (!city_spare_panel || !city_owner)
    return;

  const int focus = city_stage ? native_field<std::int32_t>(city_stage, 0x64) : -1;
  void *real = native_field<void *>(city_owner, 0x210 + city_borrow_slot * sizeof(void *));
  if (city_spare_clicked && real) {
    if (focus == city_spare_borrow) {
      city_spare_entered = true;
      native_field<std::int32_t>(city_spare_panel, 0x290) = city_spare_borrow;
      native_field<std::int32_t>(real, 0x290) = city_spare_idle;
    } else if (city_spare_entered && focus == -1) {
      native_field<std::int32_t>(real, 0x290) = city_spare_borrow;
      native_field<std::int32_t>(city_spare_panel, 0x290) = city_spare_idle;
      city_spare_clicked = nullptr;
      city_spare_entered = false;
    }
  }

  if (panel == city_spare_panel && !city_spare_clicked) {
    native_field<std::int32_t>(panel, 0x290) = city_spare_idle;
    if (focus == -1)
      shut_city_spare_menu(panel);
  }
}

// 모드가 자리 표를 바꾸면 보이는 판의 아이콘·명령을 다시 꾸민다(0x1600E60 뒤, 판마다 한 번).
void refresh_city_site(void *layout) {
  // 조선소의 전경 표지는 고정된 화면 좌표에 남는다. 확대 중에는 메뉴와 함께 선대로 옮긴다.
  if (city_quay && layout == city_spare_panel) {
    static void *anchor_panel = nullptr;
    static float anchor_x, anchor_y;
    static bool shifted = false;
    const float x = native_field<float>(layout, 0x20), y = native_field<float>(layout, 0x24);
    const bool inside = city_spare_clicked == layout && city_spare_entered;
    if (anchor_panel != layout || (!inside && !shifted)) {
      anchor_panel = layout;
      anchor_x = x;
      anchor_y = y;
    }
    const float target_x = anchor_x + (inside ? 130.f : 0.f);
    const float target_y = anchor_y - (inside ? 180.f : 0.f);
    if (x != target_x || y != target_y) {
      auto *table = native_field<std::uintptr_t *>(layout, 0);
      reinterpret_cast<void (*)(void *, float, float)>(table[0x88 / 8])(layout, target_x, target_y);
    }
    shifted = inside;
  }
  static std::unordered_map<void *, unsigned> seen;
  if (native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x25E5250)
    return;

  auto &generation = seen[layout];
  if (generation == city_site_generation)
    return;

  generation = city_site_generation;
  if (city_owner && layout == native_field<void *>(city_owner, 0x210)) {
    sync_city_spare();
    return;
  }

  const auto facility = native_field<std::uint8_t>(layout, 0x294);
  void *city = native_field<void *>(layout, 0x280);
  void *icon = native_field<void *>(layout, 0x1E0);
  if (facility < 2 || facility > 10 || !city || !icon)
    return;

  reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1603870)(icon, city, facility);
  ++facility_command_generation; // 명령 목록도 다시(rebuild_facility_commands)
}

void refresh_night_facility(void *panel) {
  if (native_field<std::uintptr_t>(panel, 0) != native_ui_module + 0x25E5250)
    return;

  const int facility = native_field<std::uint8_t>(panel, 0x294);
  {
    static std::unordered_map<void *, bool> dimmed_at_dawn, shown_at_dawn; // 아이콘 → 새벽이라 막아 둠·흐리게 그림
    void *icon = native_field<void *>(panel, 0x1E0);
    const bool closed_at_dawn = facility_closed_at_dawn(facility);
    if (closed_at_dawn || night_council_blocks_facilities())
      if (void *menu = native_field<void *>(panel, 0x1D8); menu && (native_field<std::uint32_t>(menu, 0x40) & 1))
        hide_city_command_menu(menu);

    const bool closed = icon && facility != farm_facility && closed_at_dawn;
    if (icon && facility != farm_facility && shown_at_dawn[icon] != closed) {
      shown_at_dawn[icon] = closed; // 농촌처럼 흐린 그림으로 다시 꾸민다(dress_city_icon)
      if (void *city = native_field<void *>(panel, 0x280))
        reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1603870)(icon, city, facility);
    }

    if (closed && (native_field<std::uint32_t>(icon, 0x40) & 4)) {
      set_facility_input(icon, false);
      dimmed_at_dawn[icon] = true;
    } else if (!closed && icon && dimmed_at_dawn.erase(icon)) {
      set_facility_input(icon, true);
    }
  }

  if (facility == gate_facility) {
    static bool previous_night = false;
    const bool night = city_facilities_at_night();
    if (night != previous_night) {
      previous_night = night;
      ++facility_command_generation;
    }
  } else if (facility == farm_facility) {
    void *icon = native_field<void *>(panel, 0x1E0);
    if (!icon)
      return;

    static void *dimmed_farm = nullptr;
    const bool night = city_facilities_at_night();
    static bool displayed_night = false;
    if (night != displayed_night) {
      displayed_night = night;
      if (void *city = native_field<void *>(panel, 0x280))
        reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1603870)(icon, city,
          farm_facility);
    }

    if (night) {
      if (native_field<std::uint32_t>(icon, 0x40) & 4) {
        set_facility_input(icon, false);
        dimmed_farm = icon;
      }
    } else if (std::exchange(dimmed_farm, nullptr) == icon) {
      set_facility_input(icon, true);
    }
  }
}

// ── 「건설」 실행 ──
bool construction_answered = false; // 모드가 이번 누름에 실행 값을 주었다
WorkResearchCommandValues construction_values;

std::optional<std::int64_t> invoke_city_facility_service(Operation operation, std::uint64_t target,
                                                         std::int64_t argument, void *data, std::uint32_t bytes) {
  switch (operation) {
  case Operation::SetCityFacilityIcon: {
    if (!data || bytes != sizeof(CityFacilityIconData))
      return -1;

    const auto &given = *static_cast<const CityFacilityIconData *>(data);
    if (!given.key || city_facility_icons.contains(given.key))
      return given.key ? 1 : -1;

    CityFacilityIcon icon;
    for (int piece = 0; piece < 8; ++piece) {
      const auto *bytes_of = static_cast<const std::byte *>(given.pieces[piece]);
      if (bytes_of && given.sizes[piece])
        icon.pieces[piece].assign(bytes_of, bytes_of + given.sizes[piece]);
    }

    city_facility_icons.emplace(given.key, std::move(icon));
    return 1;
  }

  case Operation::SetCityFacilitySite: {
    const auto key = static_cast<std::uint32_t>(target);
    if (!bytes) {
      if (key == 0)
        city_facility_sites.clear();
      else
        city_facility_sites.erase(key);
      ++city_site_generation;
      return 1;
    }

    if (!data || bytes != sizeof(CityFacilitySiteData) || (key & 0xFF) < 1 ||
        (key & 0xFF) > (key >> 8 ? 10 : city_inn_facility))
      return -1;

    const auto &given = *static_cast<const CityFacilitySiteData *>(data);
    CityFacilitySite site{given.icon ? given.icon : "", given.menu, given.reason ? given.reason : L""};
    auto &slot = city_facility_sites[key];
    if (slot.icon != site.icon || slot.menu != site.menu || slot.reason != site.reason) {
      slot = std::move(site);
      ++city_site_generation;
    }

    return 1;
  }

  case Operation::SetConstructionRun: {
    if (!bytes) {
      construction_answered = false;
      return 1;
    }

    if (!data || bytes != sizeof(WorkResearchCommand))
      return -1;

    const auto &command = *static_cast<const WorkResearchCommand *>(data);
    if (!command.label || (command.picture_bytes && !command.picture))
      return -1;

    construction_values = read_work_command(command);
    construction_answered = true;
    return 1;
  }

  default:
    return std::nullopt;
  }
}

// 단추가 맡은 자리의 메뉴 종류(위 menu), 모르면 0.
std::uint8_t construction_menu(void *button) {
  const auto found = construction_buttons.find(button);
  if (found == construction_buttons.end())
    return 0;

  const auto site = city_facility_sites.find(found->second);
  return site == city_facility_sites.end() ? 0 : site->second.menu;
}

const wchar_t *construction_reason(void *button) {
  const auto found = construction_buttons.find(button);
  if (found == construction_buttons.end())
    return nullptr;

  const auto site = city_facility_sites.find(found->second);
  return site == city_facility_sites.end() ? nullptr : site->second.reason.c_str();
}

// 「건설」 실행 창이 열리고 닫힐 때 빈 판을 숨기고 되살린다(work_research_tab.inl 이 부른다).
void sync_city_spare_for_run() { sync_city_spare(); }

// 「건설」을 눌렀다: 모드에 묻고(WorkResearchRequested 16, 카드 = 시설, 장수 자리 = 도시), 실행 값을 받으면 그 단추를
// 잠시 기술(0x53)로 바꿔 게임의 기술 실행에 들어간다. 실행 화면이 닫히면 end_work_research_launch 가 연구 값을 되돌린다.
void launch_construction_run(void *callback, void **argument, void (*original)(void *, void **)) {
  void *button = argument ? *argument : nullptr;
  const auto found = construction_buttons.find(button);
  if (!button || found == construction_buttons.end() || work_research_launch)
    return;

  construction_answered = false;
  dispatch_mod_event(Event::WorkResearchRequested,
                     16 | static_cast<int>((found->second & 0xFF) << 8) | static_cast<int>((found->second >> 8) << 16));
  if (!construction_answered)
    return;

  research_saved = current_work_command();
  apply_work_command(construction_values);
  construction_running = true;
  work_research_launch = true;

  auto &id = native_field<std::uint16_t>(button, 0x288);
  auto &flags = native_field<std::uint32_t>(button, 0x40);
  const auto saved_flags = flags;
  id = 0x53;
  flags |= 4;
  original(callback, argument);
  id = construction_button_id;
  flags = saved_flags;
}

// 0x1840E40: 실행 창 상태(CityStateDomesticAffairs)에 들어간다. 창의 +0x388 에 지금 장면 번호(문맥 +0x18 의 첫 dword)를
// 적고, 그 번호가 실행 종류를 정한다(0x15F9020: 7 개간, 8 상업, 9 보수, 10 치안, 12 기술). 궁성·주점처럼 내정 실행이 없는
// 장면에서 「건설」을 누르면 종류가 0 이라 게임이 멈춘다. 건설 실행 동안만 농촌 장면(7)으로 보이게 해 개간 실행을 빌린다.
std::uintptr_t native_city_run_enter(void *state, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const auto original = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_run_enter_hook.original);
  auto *context = construction_running && state ? native_field<std::uint32_t *>(state, 0x18) : nullptr;
  const std::uint32_t scene = context ? *context : 0;

  // 농촌 밖에서는 늘 개간 실행을 빌린다: 실행 창이 진척을 세는 정치를 강조하고(둔영 치안 실행은 무력),
  // 주점·궁성처럼 실행이 없는 장면도 같은 길로 간다.
  if (!context || scene == static_cast<std::uint32_t>(city_spare_scene))
    return original(state, b, c, d);

  *context = city_spare_scene;
  const auto result = original(state, b, c, d);
  *context = scene;

  // 창 +0x388 은 진입 안(0x15F8F90)에서 실행 종류를 정할 때와, 실행 단계(0x1840B26)가 돌아갈 장면으로 옮겨 적을 때만
  // 읽힌다. 종류가 정해졌으니 원래 장면으로 되돌려 실행 뒤 주점·궁성으로 돌아가게 한다.
  if (void *window = native_field<void *>(state, 0x20))
    native_field<std::uint32_t>(window, 0x388) = scene;
  return result;
}

// 0x1577510(배치): 도시 화면의 패드 이동 표(배치 +0x1A8, 한 칸 {출발 아이콘, 도착 아이콘, 방향, 깃발})를 도시 모형
// 종류별로 손으로 잇는다(방향 0 위, 1 오른쪽, 2 아래, 3 왼쪽. 깃발 1 은 끝에서 반대편으로 넘어가는 연결). 빈 판은 그 표에
// 없어 패드로 닿지 않는다. 빈 판은 농촌과 궁성 가운데에 서므로 그 둘 사이에 끼우고, 아래는 시장으로 잇는다.
struct CityPadLink {
  void *from, *to;
  std::uint32_t direction;
  std::uint8_t wrap;
};

static_assert(sizeof(CityPadLink) == 0x18);

std::uintptr_t native_city_pad_links(void *layout, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_pad_links_hook.original)(layout, b, c, d);
  void *owner = reinterpret_cast<void *(*)()>(native_ui_module + 0x184ED70)();
  void *city = city_of_owner(owner);
  if (!city || !city_site(city, 1))
    return result;

  const auto icon = [&](int facility) -> void * {
    void *panel = native_field<void *>(owner, 0x210 + (facility - 1) * sizeof(void *));
    return panel ? native_field<void *>(panel, 0x1E0) : nullptr;
  };

  void *spare = icon(1), *palace = icon(2), *farm = icon(3), *market = icon(4);
  if (!spare || !palace || !farm)
    return result;

  auto *&begin = native_field<CityPadLink *>(layout, 0x1A8);
  auto *&end = native_field<CityPadLink *>(layout, 0x1B0);

  const auto set = [&](void *from, std::uint32_t direction, void *to) {
    for (auto *link = begin; link != end; ++link)
      if (link->from == from && link->direction == direction) {
        link->to = to;
        link->wrap = 0;
        return;
      }

    CityPadLink link{from, to, direction, 0};
    if (end != native_field<CityPadLink *>(layout, 0x1B8))
      *end++ = link;
    else // 0x16009D0 이 하는 대로: 꽉 찼으면 게임의 늘려 넣기
      reinterpret_cast<void (*)(void *, CityPadLink *, const CityPadLink *)>(native_ui_module + 0x347A0)(
          &begin, end, &link);
  };

  if (city_quay && owner == city_owner) {
    if (void *inn = icon(8)) {
      set(inn, 2, spare);
      set(spare, 0, inn);
      set(spare, 1, inn);
      if (void *workshop = icon(6))
        set(spare, 3, workshop);
      return result;
    }
  }
  // 궁성에서 농촌 쪽으로 가는 방향: 표에 있으면 그대로, 없으면 왼쪽.
  std::uint32_t toward_farm = 3;
  for (auto *link = begin; link != end; ++link)
    if (link->from == palace && link->to == farm && !link->wrap)
      toward_farm = link->direction;
  const std::uint32_t toward_palace = (toward_farm + 2) % 4;
  set(palace, toward_farm, spare);
  set(farm, toward_palace, spare);
  set(spare, toward_farm, farm);
  set(spare, toward_palace, palace);
  if (market)
    set(spare, 2, market);

  return result;
}

// 빈 판의 시설 안은 농촌 장면을 빌리므로 게임은 그 시설을 농촌(3)으로 안다. 패드 초점 맞추기(0x1845880: 고른 시설의
// 아이콘으로 커서를 옮긴다)와 시설 고르기(0x1611390: 그 시설의 판을 고른 판으로 삼는다)가 농촌 판을 집어 빈 판의 메뉴에
// 패드가 닿지 않는다. 빈 판에 들어가 있는 동안만 주인의 판 자리에서 빈 판과 농촌 판을 바꿔 보인다.
struct CitySpareAsFarm {
  void **slots = nullptr;

  explicit CitySpareAsFarm(void *owner) {
    if (owner && owner == city_owner && city_spare_panel && city_spare_clicked) {
      slots = &native_field<void *>(owner, 0x210);
      std::swap(slots[0], slots[city_borrow_slot]);
    }
  }

  ~CitySpareAsFarm() {
    if (slots)
      std::swap(slots[0], slots[city_borrow_slot]);
  }
};

std::uintptr_t native_city_pad_focus(void *state, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const CitySpareAsFarm swapped(state ? native_field<void *>(state, 0x20) : nullptr);
  return reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_pad_focus_hook.original)(state, b, c, d);
}

std::uintptr_t native_city_select(void *owner, std::uintptr_t facility, std::uintptr_t c, std::uintptr_t d) {
  const CitySpareAsFarm swapped(owner);
  return reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_select_hook.original)(owner, facility, c, d);
}

// 0x1EDEDD0(배치, 처음부터): 배치를 활성 패드 배치(입력 관리자 +0x5C0)로 켜고 패드 커서를 그 첫 칸으로 옮긴다. 빈 판의
// 시설에 들어가면 빈 판과 농촌 판이 둘 다 메뉴를 열며 자기를 켜는데 순서가 때마다 달라서, 농촌 판이 나중이면 쉬는 판이
// 켜진 채 남아 패드 초점이 사라진다. 내정 실행(「운용」·「건설」)에서 돌아올 때는 농촌 판만 켜진다. 빈 판 안에서는
// 농촌 판 대신 빈 판을 켠다.
std::uintptr_t native_city_pad_activate(void *layout, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  if (layout && city_spare_clicked && city_spare_panel && city_owner &&
      layout == native_field<void *>(city_owner, 0x210 + city_borrow_slot * sizeof(void *)))
    layout = city_spare_panel;
  return reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      city_pad_activate_hook.original)(layout, b, c, d);
}

void install_city_facility_sites(std::uintptr_t module) {
  const std::pair<std::uintptr_t, std::pair<void *, ui_detail::Hook *>> bindings[]{
      {0x160B260, {reinterpret_cast<void *>(&native_city_command_enabled), &city_command_enabled_hook}},
      {0x1603870, {reinterpret_cast<void *>(&native_city_icon), &city_icon_hook}},
      {0x1609ED0, {reinterpret_cast<void *>(&native_city_commands), &city_commands_hook}},
      {0x1611150, {reinterpret_cast<void *>(&native_city_fill), &city_fill_hook}},
      {0x18219E0, {reinterpret_cast<void *>(&native_city_locator), &city_locator_hook}},
      {0x16B04B0, {reinterpret_cast<void *>(&native_city_point), &city_point_hook}},
      {0x8D7990, {reinterpret_cast<void *>(&native_city_camera_target), &city_camera_target_hook}},
      {0x16AE070, {reinterpret_cast<void *>(&native_city_light_target), &city_light_target_hook}},
      {0x16E400, {reinterpret_cast<void *>(&native_city_scene), &city_scene_hook}},
      {0x1840E40, {reinterpret_cast<void *>(&native_city_run_enter), &city_run_enter_hook}},
      {0x1577510, {reinterpret_cast<void *>(&native_city_pad_links), &city_pad_links_hook}},
      {0x1845880, {reinterpret_cast<void *>(&native_city_pad_focus), &city_pad_focus_hook}},
      {0x1611390, {reinterpret_cast<void *>(&native_city_select), &city_select_hook}},
      {0x1EDEDD0, {reinterpret_cast<void *>(&native_city_pad_activate), &city_pad_activate_hook}},
      {0x15FF210, {reinterpret_cast<void *>(&native_city_decide), &city_decide_hook}}};

  for (const auto &[rva, binding] : bindings)
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + rva), binding.first)) {
      *binding.second = *hook;
      if (ui_detail::enable_hook(*binding.second) != 0)
        *binding.second = {};
    }
}
