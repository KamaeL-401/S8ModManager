// 전투단 명판(docs/design/Battle_Group.md): 출진 부대 상세 화면(배치 229)의 부대장 이름 아래에 그림 한 장과 이름 글자를
// 얹는다. 그림·이름은 관리 쪽이 부대장마다(없으면 기본 하나) SetBattleGroupPlaque 로 준다. 누르면
// Event::BattleGroupPlaqueClicked(부대장)를 보낸다. 칸을 만들고 그림을 얹는 방식은 사병 막대(update_sortie_private_troops)와
// 화면 제목 그림(put_header_lettering)을 따른다.
struct BattleGroupPlaque {
  std::shared_ptr<std::vector<std::byte>> picture;
  void *atlas = nullptr; // 화면 스레드에서 처음 쓸 때 읽는다
  std::wstring name;
  std::uint16_t face = 0xFFFF; // 전투맵 표시만: 그 부대장의 얼굴 번호(부대 표시 + 0x200 과 맞춘다)
  void *right_atlas = nullptr;
};

std::mutex battle_group_plaque_mutex;
std::unordered_map<std::uint32_t, BattleGroupPlaque> battle_group_plaques; // 부대장 → 명판, battle_group_default_plaque 는 기본
constexpr std::uint32_t battle_group_default_plaque = 0xFFFF;

// 명판 자리(화면 좌표, 부대장 이름 칸 안). 그림은 512 x 256 을 줄여 그린다.
constexpr int plaque_x = 310, plaque_y = 178, plaque_width = 156, plaque_height = 78;
// 그림의 타원 글자 창(512 x 256 에서 x 75..437, y 100..166)에 그대로 맞춘 이름 칸. 글자는 칸의 가로·세로 한가운데에 둔다.
// 양식 값(1D13550)의 아래 아홉 비트는 3 x 3 정렬이다: 1 왼쪽 위, 2 가운데 위, 4 오른쪽 위, 8 왼쪽 가운데, 0x10 한가운데 …
constexpr std::uint64_t plaque_font = 15, plaque_text_middle = 0x10;
constexpr int plaque_text_x = plaque_x + 23, plaque_text_y = plaque_y + 30, plaque_text_width = 110,
              plaque_text_height = 21;

void update_sortie_battle_group(void *scene) {
  static void *active_scene = nullptr;
  static void *image_pane = nullptr;
  static void *text_pane = nullptr;
  static void *shown_atlas = nullptr;
  static std::wstring shown_name;
  static std::uint32_t shown_officer = battle_group_default_plaque;
  static bool parts_failed = false;
  static bool left_down = false;

  // 칸을 만든 뒤의 칸 수. 부장을 바꾸거나 부대를 빼면 게임이 같은 화면 안에서 칸 목록을 새로 짜서 칸 수가
  // 이보다 줄어든다(사병 막대가 229 로 알아채는 것과 같은 일). 그때 옛 칸은 지워졌으니 다시 만든다.
  static std::size_t built_count = 0;

  const int index = native_field<int>(scene, 0x250);
  if (index < 0 || index >= 10)
    return;

  auto *unit = static_cast<std::byte *>(scene) + 0x288 + index * 0x48;
  auto *leader = native_field<void *>(unit, 0);
  const std::uint32_t officer = leader ? native_field<std::uint16_t>(leader, 8) : battle_group_default_plaque;

  BattleGroupPlaque plaque;
  {
    std::lock_guard lock(battle_group_plaque_mutex);
    if (battle_group_plaques.empty())
      return; // 전투단을 쓰는 모드가 없다

    auto found = battle_group_plaques.find(officer);
    if (found == battle_group_plaques.end())
      found = battle_group_plaques.find(battle_group_default_plaque);
    if (found == battle_group_plaques.end())
      return;

    if (!found->second.atlas && found->second.picture)
      found->second.atlas = load_turning_point_picture(*found->second.picture);
    plaque = found->second;
  }

  if (!plaque.atlas)
    return;

  auto *resource = native_field<void *>(scene, 0x98);
  auto *nodes = resource ? static_cast<std::byte *>(native_field<void *>(resource, 0x10)) + 0x18 : nullptr;
  const auto *methods = nodes ? native_field<std::uintptr_t *>(nodes, 0) : nullptr;
  const auto count = methods ? reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes) : 0;

  if (active_scene != scene || (image_pane && count < built_count)) {
    active_scene = scene;
    image_pane = text_pane = shown_atlas = nullptr;
    shown_name.clear();
    shown_officer = battle_group_default_plaque;
    parts_failed = false;
    left_down = false;
  }

  if (!image_pane) {
    if (parts_failed || !resource)
      return;

    reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 2);
    // 게임 그림 번호(0x93, 숫자판)로 그림 칸을 만들고, 그 위에 우리 그림을 얹는다.
    image_pane = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
        scene, plaque_x, plaque_y, plaque_width, plaque_height, 0x93);
    text_pane = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(native_ui_module + 0x1EDAB20)(
        scene, plaque_text_x, plaque_text_y, plaque_text_width, plaque_text_height, L"");
    if (!image_pane || !text_pane) {
      parts_failed = true;
      image_pane = text_pane = nullptr;
      return;
    }

    constexpr std::uint64_t font = plaque_font, centred = plaque_text_middle;
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(text_pane, font << 25 | centred);
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(text_pane, 0);
    built_count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
  }

  if (shown_atlas != plaque.atlas) {
    void *picture = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        native_field<void *>(resource, 0x10), "s8_battle_group_plaque",
        static_cast<std::byte *>(plaque.atlas) + 0x28, 1);
    auto *table = native_field<std::uintptr_t *>(image_pane, 0);
    void *drawable =
        picture ? reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(image_pane, 0, 0) : nullptr;
    if (drawable) {
      table = native_field<std::uintptr_t *>(drawable, 0);
      reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, picture);
      shown_atlas = plaque.atlas;
    }
  }

  if (shown_name != plaque.name) {
    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(text_pane, plaque.name.c_str());
    // 같은 부대장의 전투단이 바뀌었으면 「능력」 패널을 다시 채운다(게임은 부대를 고르거나 병사 수를 바꿀 때만 채운다).
    // 1A1A160 이 부르는 그대로: 패널(+ 0x598), 부대 칸, + 0x558.
    const bool changed = !shown_name.empty() && shown_officer == officer;
    shown_name = plaque.name;
    auto *panel = native_field<void *>(scene, 0x598);
    if (changed && panel)
      reinterpret_cast<void (*)(void *, void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
          native_ui_module + 0x1DECB40)(panel, unit, native_field<std::uintptr_t>(scene, 0x558), 0, 0);
  }

  shown_officer = officer;
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  visible(image_pane, true);
  visible(text_pane, true);

  const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  const bool clicked = !down && left_down;
  left_down = down;
  std::int64_t x{}, y{};
  if (!clicked || !leader || native_field<void *>(canvas_input(), 0x5C0) != scene || !game_cursor(x, y) ||
      x < plaque_x || x >= plaque_x + plaque_width || y < plaque_y || y >= plaque_y + plaque_height)
    return;

  // 관리 쪽이 여는 일람표가 우리 대화창으로 이어지게(줄 고르기 사건이 오게) 캔버스 누름처럼 UI 모임을 켜고 보낸다.
  const bool ui_active = native_ui_active.load(std::memory_order_acquire);
  if (!ui_active) {
    std::lock_guard lock(native_ui_mutex);
    if (native_ui_publication.ready)
      native_ui_session.source = native_ui_publication;
    native_ui_active.store(true, std::memory_order_release);
  }

  dispatch_mod_event(Event::BattleGroupPlaqueClicked, static_cast<int>(officer));
  if (!ui_active && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false, std::memory_order_release);
}

std::uint16_t officer_face(std::uint64_t officer); // native_ui_services.inl

// 전투맵 표시: 인자 1 은 지도 위 부대 번호표의 테두리, 2 는 양쪽 부대 정보판의 용 장식.
std::unordered_map<std::uint32_t, BattleGroupPlaque> battle_group_marks[2];

std::optional<std::int64_t> invoke_battle_group_service(Operation operation, std::uint64_t target,
    std::int64_t argument,
                                                        const void *data, std::size_t bytes) {
  if (operation != Operation::SetBattleGroupPlaque)
    return std::nullopt;
  if (argument < 0 || argument > 2)
    return static_cast<int>(Status::InvalidApi);

  // 전투맵의 부대 표시는 부대장을 얼굴 번호(장수 기록 + 0x2E)로만 안다. 표시를 받을 때 그 번호를 같이 적어 둔다.
  unsigned face = 0xFFFF;
  if (argument == 1 && bytes) {
    face = officer_face(target);
    if (face == 0xFFFF)
      return static_cast<int>(Status::InvalidBinding);
  }

  std::lock_guard lock(battle_group_plaque_mutex);
  auto &plaques = argument ? battle_group_marks[argument - 1] : battle_group_plaques;
  if (!bytes) {
    if (target == 0xFFFFFFFFu) {
      plaques.clear();
      if (!argument) {
        battle_group_marks[0].clear();
        battle_group_marks[1].clear();
      }
    } else if (target <= battle_group_default_plaque)
      plaques.erase(static_cast<std::uint32_t>(target));
    else
      return static_cast<int>(Status::InvalidApi);

    return 0;
  }

  if (!data || target > battle_group_default_plaque || bytes < 4)
    return static_cast<int>(Status::InvalidApi);

  const auto *raw = static_cast<const std::byte *>(data);
  std::uint32_t size{};
  std::memcpy(&size, raw, 4);
  const std::size_t rest = bytes - 4;
  if (size < 8 || size > rest || (rest - size) % sizeof(wchar_t) || rest - size < sizeof(wchar_t) ||
      std::memcmp(raw + 4, "GT1G", 4) != 0)
    return static_cast<int>(Status::InvalidApi);

  std::wstring name((rest - size) / sizeof(wchar_t), L'\0');
  std::memcpy(name.data(), raw + 4 + size, rest - size);
  if (name.back() != L'\0')
    return static_cast<int>(Status::InvalidApi);

  name.pop_back();
  // 같은 그림은 한 번만 읽는다(부대장마다 같은 명판을 쓰는 일이 많다).
  std::shared_ptr<std::vector<std::byte>> picture;
  void *atlas = nullptr;
  void *right_atlas = nullptr;

  for (const auto &[_, each] : plaques)
    if (each.picture && each.picture->size() == size && std::memcmp(each.picture->data(), raw + 4, size) == 0) {
      picture = each.picture;
      atlas = each.atlas;
      right_atlas = each.right_atlas;
      break;
    }

  if (!picture)
    picture = std::make_shared<std::vector<std::byte>>(raw + 4, raw + 4 + size);
  auto &entry = plaques[static_cast<std::uint32_t>(target)] = {picture, atlas, std::move(name)};
  entry.face = static_cast<std::uint16_t>(face);
  entry.right_atlas = right_atlas;

  return 0;
}

// 출진 부대 상세 화면 오른쪽 「능력」 패널. 1DECB40(패널, 부대 칸 0x48, …) 이 줄마다 755F70(패널, 줄, 값, 비교 값)을
// 부른다. 1번 줄이 공격(1E3CE30 종류 7), 2번 줄이 방어(종류 8)이고 비교 값이 음수면 비교하지 않는다. 패널을 채우는
// 동안 부대 칸을 적어 두고 그 두 줄의 값에 관리 쪽 가산(UnitPanelAttack 45, UnitPanelDefense 46)을 더한다. 요청에는
// 부대장·병종·병사 수만 있다(상대·지형 없음).
ui_detail::Hook unit_panel_fill_hook{}, unit_panel_row_hook{};
thread_local std::byte *unit_panel_entry = nullptr;

void fill_unit_panel(void *panel, std::byte *entry, std::uintptr_t a3, std::uintptr_t a4, std::uintptr_t a5) {
  const auto previous = std::exchange(unit_panel_entry, entry);
  reinterpret_cast<decltype(&fill_unit_panel)>(unit_panel_fill_hook.original)(panel, entry, a3, a4, a5);
  unit_panel_entry = previous;
}

void set_unit_panel_row(void *panel, int row, int value, int compare) {
  auto *entry = unit_panel_entry;
  if (entry && (row == 1 || row == 2) && battle_stat_watched.load(std::memory_order_relaxed) &&
      !battle_stat_dispatching) {
    if (auto *leader = native_field<void *>(entry, 0)) {
      BattleStatUnit request{};
      request.self.record.officers[0] = native_field<std::uint16_t>(leader, 8);
      request.self.record.officers[1] = request.self.record.officers[2] = 0xFFFF;
      request.self.record.soldiers = native_field<std::uint32_t>(entry, 0x28);
      if (auto *troop = native_field<void *>(entry, 0x18))
        request.self.troop = native_field<std::uint8_t>(troop, 8);
      request.self.present = 1;

      const int kind = row == 1 ? 45 : 46;
      std::unique_lock guard(dispatch_lock, std::try_to_lock);

      const auto adjust = [&](int amount) {
        if (amount < 0)
          return amount;
        return static_cast<int>(std::clamp<std::int64_t>(amount + dispatch_battle_stat(kind, amount, request), 0,
            INT32_MAX));
      };

      if (guard) {
        value = adjust(value);
        compare = adjust(compare);
      }
    }
  }

  reinterpret_cast<decltype(&set_unit_panel_row)>(unit_panel_row_hook.original)(panel, row, value, compare);
}

// 전투맵의 전투단 표시(tools/scheme-title/battle-group-hud/README.md). 지도 위 부대 표시는 ui::war::UnitLayout(크기 106 x 94,
// 화면 뿌리 WarUIRootLayout + 0x1C8 의 UnitRootLayout 이 40 개를 가진다)이고 매 프레임 1D947C0 으로 갱신된다. 표시는
// 부대장을 얼굴 번호(+ 0x200, 장수 기록 + 0x2E 와 같은 값)로만 가진다.
ui_detail::Hook war_unit_layout_hook{}, war_unit_root_hook{}, war_root_layout_hook{};
ui_detail::Hook war_active_panel_hook{}, war_right_panel_hook{};

struct WarMarkPane {
  void *pane = nullptr;
  void *atlas = nullptr;
  bool failed = false;
};

std::unordered_map<void *, WarMarkPane> war_mark_panes; // 화면 스레드에서만 만진다

struct WarPanelOwner {
  void *panel = nullptr;
  std::uint16_t leader = battle_group_default_plaque;
};

WarPanelOwner war_left_owner, war_right_owner;

constexpr int war_number_x = -3, war_number_y = 18, war_number_width = 37, war_number_height = 41;
enum class WarMark { number, left, right };

void *war_mark_atlas(WarMark kind, std::uint16_t id) {
  if (id == battle_group_default_plaque)
    return nullptr;

  std::lock_guard lock(battle_group_plaque_mutex);
  if (kind == WarMark::number) {
    for (auto &[officer, mark] : battle_group_marks[0])
      if (mark.face == id) {
        if (!mark.atlas && mark.picture)
          mark.atlas = load_turning_point_picture(*mark.picture);
        return mark.atlas;
      }

    return nullptr;
  }

  auto found = battle_group_marks[1].find(id);
  if (found == battle_group_marks[1].end())
    return nullptr;

  auto &mark = found->second;
  const bool right = kind == WarMark::right;
  auto &atlas = right ? mark.right_atlas : mark.atlas;
  if (!atlas && mark.picture)
    atlas = load_turning_point_picture(battle_group_panel::texture(*mark.picture, right));

  return atlas;
}

void show_war_mark(void *layout, WarMark kind, std::uint16_t id, int x, int y, int width, int height) {
  void *atlas = war_mark_atlas(kind, id);
  if (!atlas && !war_mark_panes.contains(layout))
    return;

  auto &state = war_mark_panes[layout];
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  if (!atlas) {
    if (state.pane)
      visible(state.pane, false);
    return;
  }

  auto *resource = native_field<void *>(layout, 0x98);
  if (!state.pane) {
    if (state.failed || !resource)
      return;

    auto *nodes = static_cast<std::byte *>(native_field<void *>(resource, 0x10)) + 0x18;
    const auto *methods = native_field<std::uintptr_t *>(nodes, 0);
    const auto count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
    reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 1);
    state.pane = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
        layout, x, y, width, height, 0x93);

    wchar_t line[160];
    swprintf_s(line, L"war_mark kind=%d layout=%p id=%u pane=%p nodes=%zu", static_cast<int>(kind), layout,
               static_cast<unsigned>(id), state.pane, count);
    log_background(line);
    if (!state.pane) {
      state.failed = true;
      return;
    }
  }

  if (state.atlas != atlas) {
    const auto *name = kind == WarMark::number ? "s8_battle_group_number" :
                       kind == WarMark::right  ? "s8_battle_group_right" : "s8_battle_group_panel";
    void *picture = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        native_field<void *>(resource, 0x10), name, static_cast<std::byte *>(atlas) + 0x28, 1);
    auto *table = native_field<std::uintptr_t *>(state.pane, 0);
    void *drawable =
        picture ? reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(state.pane, 0, 0) : nullptr;

    if (drawable) {
      table = native_field<std::uintptr_t *>(drawable, 0);
      reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, picture);
      state.atlas = atlas;
    }
  }

  visible(state.pane, state.atlas == atlas);
}

void war_unit_root_init(void *root, void *a2, void *a3, void *a4) {
  war_mark_panes.clear(); // 새 전투 화면: 앞 전투의 표시 객체는 모두 사라졌다
  war_left_owner = war_right_owner = {};
  reinterpret_cast<decltype(&war_unit_root_init)>(war_unit_root_hook.original)(root, a2, a3, a4);
}

void war_unit_layout_update(void *layout, void *argument) {
  reinterpret_cast<decltype(&war_unit_layout_update)>(war_unit_layout_hook.original)(layout, argument);
  show_war_mark(layout, WarMark::number, native_field<std::uint16_t>(layout, 0x200), war_number_x, war_number_y,
      war_number_width,
                war_number_height);
}

// 두 정보판 모두 이름을 채울 때 세 번째 인자의 가상 함수 +0x20(1E3A900)이 돌려준 첫 장수를 쓴다.
// 부대 포인터는 보관하지 않는다. 같은 부대가 다시 그려지기 전에 AI 전투단이 배정될 수도 있어 그림은 매 프레임 찾는다.
std::uint16_t war_panel_leader(void *unit) {
  if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188)
    return battle_group_default_plaque;

  auto *model = native_field<void *>(unit, 8);
  auto *leader = model ? native_field<void *>(model, 0x60) : nullptr;
  return leader ? native_field<std::uint16_t>(leader, 8) : battle_group_default_plaque;
}

bool fill_war_active_panel(void *context, void *panel, void *unit, std::uintptr_t arg4, std::uintptr_t check) {
  const bool filled = reinterpret_cast<decltype(&fill_war_active_panel)>(war_active_panel_hook.original)(
      context, panel, unit, arg4, check);
  war_left_owner = {panel, war_panel_leader(filled ? unit : nullptr)};
  return filled;
}

bool fill_war_right_panel(void *context, void *panel, void *unit) {
  const bool filled =
      reinterpret_cast<decltype(&fill_war_right_panel)>(war_right_panel_hook.original)(context, panel, unit);
  war_right_owner = {panel, war_panel_leader(filled ? unit : nullptr)};
  return filled;
}

void war_root_layout_update(void *layout, void *argument) {
  reinterpret_cast<decltype(&war_root_layout_update)>(war_root_layout_hook.original)(layout, argument);
  using namespace battle_group_panel;

  const auto draw = [&](const WarPanelOwner &owner, int offset, std::uintptr_t table, WarMark kind, int x) {
    auto *group = native_field<void *>(layout, offset);
    auto *panel = group ? native_field<void *>(group, 0x1B8) : nullptr;
    if (panel && native_field<std::uintptr_t>(panel, 0) == native_ui_module + table)
      show_war_mark(panel, kind, panel == owner.panel ? owner.leader : battle_group_default_plaque, x, top, size, size);
  };

  draw(war_left_owner, 0x1B8, 0x2713480, WarMark::left, left_x);
  draw(war_right_owner, 0x1C0, 0x270DF30, WarMark::right, right_x);
}

// 전투맵 「부대정보」 창(CInfoDetailUnitDlg, 함수표 26F8288)의 기본 탭 초상 왼쪽 위에 출진 화면과 같은 전투단 명판을 얹는다.
// 창이 입력 관리자의 활성 배치(+0x5C0)이고, 기본 탭(창 + 0x618)의 초상(+ 0x370, FaceStillAnimeLayout)일 때만 그린다.
// 초상은 부대장을 얼굴 번호(+ 0x1D4)로만 가진다. 명판은 부대장 번호로 받았으니 얼굴 번호를 맞춰 찾는다.
// 초상 갱신 16620E0 은 다른 화면의 초상도 부르므로 창을 먼저 가른다.
// 명판은 초상 칸이 아니라 기본 탭의 공통 배치(+ 0x1D0, 화면 전체 0,0 1920 x 1080)에 화면 좌표로 붙인다. 부대를 바꾸면
// 초상 칸이 아래에서 올라오는 연출로 자기 안의 그림을 모두 옮기고 줄여서, 초상 칸에 붙인 명판은 작아지고 이름이 사라졌다.
ui_detail::Hook unit_info_face_hook{};
constexpr int unit_info_plaque_x = 546 + 8, unit_info_plaque_y = 231 + 8;

void unit_info_face_update(void *face, void *a2, void *a3, void *a4) {
  reinterpret_cast<decltype(&unit_info_face_update)>(unit_info_face_hook.original)(face, a2, a3, a4);
  static void *active_face = nullptr, *image_pane = nullptr, *text_pane = nullptr, *shown_atlas = nullptr;
  static std::wstring shown_name;
  static std::size_t built_count = 0;
  static bool parts_failed = false;
  auto *dialog = native_field<void *>(canvas_input(), 0x5C0);
  if (!dialog || native_field<std::uintptr_t>(dialog, 0) != native_ui_module + 0x26F8288)
    return;

  auto *page = native_field<void *>(dialog, 0x618);
  if (!page || native_field<void *>(page, 0x370) != face)
    return;

  const auto face_number = native_field<std::uint16_t>(face, 0x1D4);
  BattleGroupPlaque plaque;

  {
    std::lock_guard lock(battle_group_plaque_mutex);
    for (auto &[officer, each] : battle_group_plaques)
      if (officer != battle_group_default_plaque && officer_face(officer) == face_number) {
        if (!each.atlas && each.picture)
          each.atlas = load_turning_point_picture(*each.picture);
        plaque = each;
        break;
      }
  }

  auto *host = static_cast<std::byte *>(page) + 0x1D0;
  auto *resource = native_field<void *>(host, 0x98);
  auto *nodes = resource ? static_cast<std::byte *>(native_field<void *>(resource, 0x10)) + 0x18 : nullptr;
  const auto *methods = nodes ? native_field<std::uintptr_t *>(nodes, 0) : nullptr;
  const auto count = methods ? reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes) : 0;

  // 창을 다시 열면 같은 주소에 새 탭이 설 수 있다. 칸 수가 줄었으면 옛 칸은 지워졌으니 다시 만든다.
  if (active_face != face || (image_pane && count < built_count)) {
    active_face = face;
    image_pane = text_pane = shown_atlas = nullptr;
    shown_name.clear();
    parts_failed = false;
  }

  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  if (!plaque.atlas) {
    if (image_pane) {
      visible(image_pane, false);
      visible(text_pane, false);
    }

    return;
  }

  if (!image_pane) {
    if (parts_failed || !resource || !methods)
      return;

    reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 2);
    image_pane = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
        host, unit_info_plaque_x, unit_info_plaque_y, plaque_width, plaque_height, 0x93);
    text_pane = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(native_ui_module + 0x1EDAB20)(
        host, unit_info_plaque_x + (plaque_text_x - plaque_x), unit_info_plaque_y + (plaque_text_y - plaque_y),
        plaque_text_width, plaque_text_height, L"");
    wchar_t line[160];
    swprintf_s(line, L"unit_info_plaque face=%p number=%u image=%p text=%p nodes=%zu", face, face_number, image_pane,
               text_pane, count);
    log_background(line);

    if (!image_pane || !text_pane) {
      parts_failed = true;
      image_pane = text_pane = nullptr;
      return;
    }

    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(text_pane,
                                                                                    plaque_font << 25 | plaque_text_middle);
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(text_pane, 0);
    built_count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
  }

  if (shown_atlas != plaque.atlas) {
    void *picture = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        native_field<void *>(resource, 0x10), "s8_battle_group_unit_info",
        static_cast<std::byte *>(plaque.atlas) + 0x28, 1);
    auto *table = native_field<std::uintptr_t *>(image_pane, 0);
    void *drawable =
        picture ? reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(image_pane, 0, 0) : nullptr;
    if (drawable) {
      table = native_field<std::uintptr_t *>(drawable, 0);
      reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, picture);
      shown_atlas = plaque.atlas;
    }
  }

  if (shown_name != plaque.name) {
    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(text_pane, plaque.name.c_str());
    shown_name = plaque.name;
  }

  visible(image_pane, shown_atlas == plaque.atlas);
  visible(text_pane, true);
}
