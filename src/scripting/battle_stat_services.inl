// Battle attack and defense. 1E2D5D0 computes a unit's final attack (kind 7) or defense
// (kind 8) for one exchange: the unit's base value, morale, terrain and the trait bonus
// sums 1E2CFC0 (attack) and 1E2CCA0 (defense), which read the game's own trait effects
// 124/136/159/179/180/182/183/184/191. The unit is the battle unit (vtable 2718188) at
// [context]. With the fourth argument set the game asks only for the base part and the
// result is left alone. Measured 2026-11-09 with hardware read watchpoints on the
// attacker's trait records during a normal attack.
ui_detail::Hook battle_stat_hook{};

// terrain: the tile's terrain (1 road .. 12 rock, the numbers of game effect 185), read
// as 185 does through the unit's +48 slot. troop: the troop type (1 .. 16, 13..16 ships,
// the numbers of effect 159), the object 1E2CFC0 gets from the +F8 and +28 slots.
struct BattleStatSide {
  BattleUnitRecord record;
  std::int32_t morale;
  std::int32_t present;
  std::uint8_t terrain, troop;
  // 0 the attacking side, 1 the defending side: slot +78, the flag that separates game
  // effects 182 (attacker) and 183 (defender).
  std::uint8_t side;
  std::uint8_t battle_day;
  std::uint8_t reserved[4];
};

static_assert(sizeof(BattleStatSide) == 80);

// The opponent: for attack the target's +8 is the unit being hit (measured
// 2026-11-09). For defense +8 is the defender itself; the game asks the attacker's
// attack right before, so that attacker is the opponent.
// tactic, tactic_kind: the tactic of the exchange (target +28), its number at +8 (the
// numbers of effect 157) and line at +C (1 infantry .. 5 strategy .. 8 siege, effect 179).
// Both are 0 for a normal attack.
struct BattleStatUnit {
  BattleStatSide self, opponent;
  std::int32_t tactic, tactic_kind;
  // Units with soldiers left on each side, the unit itself included in allies; both 0
  // when no battle root is found.
  std::int32_t allies, enemies;
  // The battle's services (root +50, which also holds the unit list): weather at +E8
  // (0 clear, 1 cloudy, 2 rain, 3 heavy rain, 4 snow), wind strength at +F9 (0 calm .. 3)
  // and wind direction at +F8 (0 north, then clockwise over the six hex sides: 1 north-east,
  // 2 south-east, 3 south, 4 south-west, 5 north-west; 255 with no wind). Clear, cloudy,
  // rain, strengths 0..3 and south were matched with the screen, the wind set by the 풍변
  // tactic (2026-11-09).
  std::int32_t weather, wind, wind_direction;
  // Move: open-ground tile cost. StatusChance: status ID. TacticArea: secondary-effect flag.
  // NearbyAttack and NearbyDefense: the trait being evaluated.
  // StatusReceive: origin of the status.
  std::int32_t step_cost;
};

static_assert(sizeof(BattleStatUnit) == 192);

std::atomic<bool> battle_stat_watched{false};
std::atomic<unsigned> tactic_receive_watchers{0};
std::atomic<unsigned> tactic_uses_watchers{0};
std::atomic<unsigned> tactic_environment_watchers{0};
std::atomic<unsigned> tactic_area_watchers{0};
thread_local bool battle_stat_dispatching = false;
thread_local std::int64_t battle_stat_delta = 0;
thread_local std::optional<std::int64_t> starting_tactic_uses_delta;
thread_local bool battle_stat_loss_prevented = false;
thread_local const BattleStatUnit *battle_stat_unit = nullptr;
thread_local void *battle_stat_last_attacker = nullptr, *battle_stat_last_defender = nullptr;

void read_battle_stat_officer(void *officer, BattleStatSide &out, unsigned member) {
  out.record.officers[member] = 0xFFFF;
  if (!officer)
    return;

  out.record.officers[member] = read_native<std::uint16_t>(static_cast<std::byte *>(officer) + 8).value_or(0xFFFF);
  for (unsigned slot = 0; slot < 3; ++slot) {
    auto *personality =
        read_native<void *>(static_cast<std::byte *>(officer) + 0x88 + slot * sizeof(void *)).value_or(nullptr);
    if (personality)
      out.record.personalities[member][slot] =
          read_native<std::uint16_t>(static_cast<std::byte *>(personality) + 8).value_or(0);
  }
}

void read_battle_stat_officers(void *model, BattleStatSide &out) {
  for (unsigned member = 0; member < 3; ++member)
    read_battle_stat_officer(
        read_native<void *>(static_cast<std::byte *>(model) + 0x60 + member * sizeof(void *)).value_or(nullptr),
        out, member);
}

bool read_battle_stat_unit(void *unit, BattleStatSide &out) {
  if (!unit || read_native<std::uintptr_t>(unit).value_or(0) != native_ui_module + 0x2718188)
    return false;

  auto *model = read_native<void *>(static_cast<std::byte *>(unit) + 8).value_or(nullptr);
  if (!model)
    return false;

  out = {};
  read_battle_stat_officers(model, out);
  out.record.soldiers = reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(unit);
  out.record.capacity = reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A860)(unit);

  if (auto *cell = read_native<void *>(static_cast<std::byte *>(model) + 0x40).value_or(nullptr)) {
    out.record.x = native_field<std::int32_t>(cell, 8);
    out.record.y = native_field<std::int32_t>(cell, 0xC);
    out.reserved[0] = 1;
  }

  // Slot +B0 of the unit's table: the morale 1E2D5D0 compares with its threshold.
  out.morale = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E3A5D0)(unit);
  using Slot = void *(*)(void *);
  if (auto *tile = reinterpret_cast<Slot>(native_ui_module + 0x1E3A840)(unit))
    out.terrain = read_native<std::uint8_t>(static_cast<std::byte *>(tile) + 8).value_or(0);
  const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A650)(unit);
  if (auto *troop = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x1E3A8E0)(unit, variant))
    out.troop = read_native<std::uint8_t>(static_cast<std::byte *>(troop) + 8).value_or(0);
  out.side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit);
  out.present = 1;

  return true;
}

// The battle root: the one battle events saw, or before the first event of a battle
// loaded from a save, the root the game keeps at [[[[3510578]+100]+78]] (the path hid.dll
// uses for its unit list; measured to give the same nine units, 2026-11-09).
void *battle_stat_root() {
  if (battle_session_root)
    return battle_session_root;

  void *node = read_native<void *>(reinterpret_cast<void *>(native_ui_module + 0x3510578)).value_or(nullptr);
  for (const std::uintptr_t offset : {0x100, 0x78, 0x0}) {
    if (!node)
      return nullptr;
    node = read_native<void *>(static_cast<std::byte *>(node) + offset).value_or(nullptr);
  }

  return node;
}

// The battle's units, as dispatch_battle_event reads them from the root.
void count_battle_sides(std::uint8_t side, BattleStatUnit &out, std::span<void *> living = {}) {
  void *root = battle_stat_root();
  if (!root)
    return;

  auto *services = read_native<void *>(static_cast<std::byte *>(root) + 0x50).value_or(nullptr);
  if (services) {
    out.weather = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xE8).value_or(0);
    out.wind = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xF9).value_or(0);
    out.wind_direction = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xF8).value_or(0xFF);
  }

  auto *collection =
      services ? read_native<void *>(static_cast<std::byte *>(services) + 0x108).value_or(nullptr) : nullptr;
  if (!collection)
    return;

  auto **begin = read_native<void **>(static_cast<std::byte *>(collection) + 0x20).value_or(nullptr);
  auto **end = read_native<void **>(static_cast<std::byte *>(collection) + 0x28).value_or(nullptr);
  if (!begin || end < begin || end - begin > 60)
    return;

  for (auto **entry = begin; entry != end; ++entry) {
    void *unit = read_native<void *>(entry).value_or(nullptr);
    if (!unit || read_native<std::uintptr_t>(unit).value_or(0) != native_ui_module + 0x2718188 ||
        !reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(unit))
      continue;

    if (!living.empty())
      living[out.allies + out.enemies] = unit;
    if (reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit) == side)
      ++out.allies;
    else
      ++out.enemies;
  }
}

struct BattleActivation {
  std::uint16_t officer, personality;
  std::wstring speech, caption;
};

struct BattleActivations {
  std::vector<BattleActivation> entries;

  void add(BattleActivation activation) {
    if (std::none_of(entries.begin(), entries.end(), [&](const auto &entry) {
          return entry.officer == activation.officer && entry.personality == activation.personality;
        }))
      entries.push_back(std::move(activation));
  }

  void show() const {
    for (const auto &entry : entries)
      show_battle_personality(entry.officer, entry.personality, entry.speech.c_str(), entry.caption);
  }
};

thread_local BattleActivations *requested_battle_activations = nullptr;
thread_local BattleActivations *combat_activations = nullptr;
thread_local BattleActivations *burn_activations = nullptr;

std::int64_t dispatch_battle_stat(int kind, int amount, const BattleStatUnit &unit,
                                  BattleActivations *activations = nullptr) {
  const auto previous = std::exchange(requested_battle_activations, activations);
  const auto count = activations ? activations->entries.size() : 0;
  battle_stat_dispatching = true;
  battle_stat_delta = kind == 5 ? (std::numeric_limits<std::int64_t>::max)() : 0;
  starting_tactic_uses_delta.reset();
  battle_stat_loss_prevented = false;
  battle_stat_unit = &unit;

  const auto event = kind == 8 ? Event::TacticAreaRequested
                   : kind == 6 ? Event::TacticEnvironmentRequested
                   : kind == 5 ? Event::TacticUsesRequested
                   : kind == 4 ? Event::TacticReceiveRequested : Event::BattleStatRequested;
  dispatch_mod_event(event, kind, amount);
  battle_stat_unit = nullptr;
  battle_stat_dispatching = false;
  requested_battle_activations = previous;

  const auto delta =
      (kind == 3 || kind == 7 || kind == 39) && battle_stat_loss_prevented ? -static_cast<std::int64_t>(amount)
                   : kind == 5 ? (std::min)(starting_tactic_uses_delta.value_or(0), battle_stat_delta)
                   : battle_stat_delta;
  const bool ineffective_stat = (kind == 0 || kind == 1) &&
                                ((amount == 0 && delta < 0) || (amount == INT32_MAX && delta > 0));
  if (activations && (delta == 0 || ineffective_stat || (kind == 4 && delta > 0) ||
                      ((kind == 6 || kind == 14 || kind == 15) && delta < 0)))
    activations->entries.resize(count);

  return delta;
}

ui_detail::Hook tactic_status_chance_hook{}, ambush_status_hook{};
ui_detail::Hook private_troop_deployment_hook{}, private_troop_settlement_hook{};
ui_detail::Hook private_troop_march_hook{};
bool private_troop_march_pending = false; // 치트가 먼저 대조하도록 출진 실행 훅을 미루는 중

void enable_private_troop_march();
void *sortie_private_draft_owner = nullptr;
// The UI and march run on different threads. Publish the officer ID and count together.
std::atomic<std::uint32_t> sortie_private_draft{};
// 그 편성 화면이 읽은 부대 병사 상한(부장 가산 포함). 출진 때 사병 몫을 이 상한 안에서 잰다.
std::atomic<std::uint32_t> sortie_private_capacity{};
thread_local bool player_march = false;
// 194A050 안에서 AI 출진이 도는 동안 참. 이때 짜는 부대(공격군·원군·수비군 모두)는 부대장 사병을 데려간다.
thread_local bool ai_march_running = false;

// 전투 부대(0x70 바이트)는 1D5E280 이 전투 편 객체 안의 배열에 덧붙여 만든다. 배열이 늘면 통째로 옮겨지므로
// 부대 주소는 정산 때까지 남지 않는다. 그래서 배열 머리(편 객체 안이라 옮겨지지 않는다)와 순번을 적어 둔다.
struct PrivateUnit {
  std::byte *header;  // [header] 가 배열 시작
  std::ptrdiff_t index;
  std::uint16_t officer;
};

thread_local struct {
  void *unit;
  std::byte *header;
  std::ptrdiff_t index;
} created_unit{};

ui_detail::Hook unit_create_hook{};

std::uintptr_t create_battle_unit(void *side, std::uintptr_t kind) {
  const auto unit = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t)>(unit_create_hook.original)(side, kind);
  auto *header = static_cast<std::byte *>(side) + (kind & 0xFF) * 0x18 + 8;
  const auto begin = read_native<std::uintptr_t>(header).value_or(0);

  created_unit = {
    reinterpret_cast<void *>(unit), header,
                  begin && unit >= begin ? static_cast<std::ptrdiff_t>((unit - begin) / 0x70) : -1
  };

  return unit;
}

// 이번 출진에서 사병을 실은 전투 부대와 그 부대장. 진 수비군처럼 1E4E5B0 을 거치지 않고 1D5BB40·1D5BA80 으로
// 바로 정산되는 부대를 결과 기록(부대 + 0x30)으로 찾는 데 쓴다. 정산은 출진과 다른 스레드에서 돌 수 있으므로
// 공용으로 두고, 가장 바깥 출진이 시작할 때 비운다.
std::mutex private_units_lock;
std::vector<PrivateUnit> private_units;
thread_local int march_depth = 0;

bool private_unit_has_record(const PrivateUnit &unit, void *record) {
  const auto begin = read_native<std::uintptr_t>(unit.header).value_or(0);
  return begin && read_native<void *>(reinterpret_cast<std::byte *>(begin + unit.index * 0x70 + 0x30))
                          .value_or(nullptr) == record;
}

// record 를 결과 기록으로 가진 사병 부대의 부대장. 없으면 nullopt.
std::optional<std::uint16_t> private_unit_officer(void *record) {
  std::lock_guard units(private_units_lock);
  for (const auto &unit : private_units)
    if (private_unit_has_record(unit, record))
      return unit.officer;
  return std::nullopt;
}

void forget_private_unit(void *record) {
  std::lock_guard units(private_units_lock);
  std::erase_if(private_units, [record](const auto &unit) { return private_unit_has_record(unit, record); });
}

thread_local bool settling_unit = false;
bool trace_private_sortie = false;

// 주인공이 이 부대에 실을 수 있는 사병 수. regular 는 정규군 최소 편성 수, capacity 는 부대 병사 상한이다.
int sortie_private_troop_capacity(void *leader, std::uint32_t regular, std::uint32_t capacity) {
  auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!leader || !root || leader != native_field<void *>(root, 0xE0) || regular > UINT16_MAX ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return 0;

  std::lock_guard guard(dispatch_lock);
  BattleStatUnit request{};
  request.self.record.officers[0] = native_field<std::uint16_t>(leader, 8);
  request.self.record.soldiers = regular;
  request.self.record.capacity = capacity;

  return static_cast<int>(std::clamp<std::int64_t>(
      dispatch_battle_stat(34, 0, request), 0, UINT16_MAX - regular));
}

// 정규군과 사병의 합이 부대 병사 상한이 되게 게임의 정규군 막대(편성 화면 + 0x590)를 맞춘다. 막대의 단위(+ 0x1B0)로
// 내려 맞추므로 합은 상한 이하다. 막대 값은 0x1695660 으로 넣고, 부대의 병사 수(+ 0x28)와 그 줄의 숫자(0x19EE2F0)도
// 함께 바꾼다(1A1AC62 이 부대를 고를 때 막대를 같은 함수로 채운다).
void fit_sortie_regular(void *scene, std::byte *unit, int capacity, int private_count) {
  auto *bar = native_field<void *>(scene, 0x590);
  if (!bar || capacity <= 0)
    return;

  const int minimum = std::max(0, native_field<int>(bar, 0x1A8));
  const int maximum = std::max(minimum, native_field<int>(bar, 0x1A4));
  const int step = std::max(1, native_field<int>(bar, 0x1B0));
  const int target = std::clamp(std::max(0, capacity - private_count) / step * step, minimum, maximum);
  if (native_field<std::uint32_t>(unit, 0x28) == static_cast<std::uint32_t>(target))
    return;

  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1695660)(bar, target);
  native_field<std::uint32_t>(unit, 0x28) = static_cast<std::uint32_t>(target);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x19EE2F0)(scene);
  if (trace_private_sortie)
    log_trait(L"private sortie regular fitted capacity=" + std::to_wstring(capacity) + L" private=" +
              std::to_wstring(private_count) + L" regular=" + std::to_wstring(target));
}

void update_sortie_private_troops(void *scene) {
  const int index = native_field<int>(scene, 0x250);
  if (index < 0 || index >= 10)
    return;

  auto *unit = static_cast<std::byte *>(scene) + 0x288 + index * 0x48;
  auto *leader = native_field<void *>(unit, 0);
  const auto officer = leader ? native_field<std::uint16_t>(leader, 8) : UINT16_MAX;
  const auto officer_key = static_cast<std::uint32_t>(officer) << 16;
  const auto regular = native_field<std::uint32_t>(unit, 0x28);
  auto *owner = native_field<void *>(scene, 0x958);
  const bool owner_changed = sortie_private_draft_owner != owner;

  if (owner_changed) {
    if (trace_private_sortie) {
      log_trait(L"private sortie owner thread=" + std::to_wstring(GetCurrentThreadId()) +
                L" old=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(sortie_private_draft_owner)) +
                L" new=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(owner)) +
                L" clearing=" + std::to_wstring(static_cast<std::uint16_t>(sortie_private_draft.load())));
    }

    sortie_private_draft_owner = owner;
    sortie_private_draft.store(0);
  }

  static NativeInputBuffer keypad;
  static bool pending = false;
  static bool left_down = false;
  static void *active_scene = nullptr;
  static void *active_soldier_heading = nullptr;
  static void *active_leader = nullptr;
  static std::uint32_t active_regular = 0;
  static int active_capacity = 0;
  static int fitted_private = -1;
  constexpr int row_top = 794;

  // Left arrow corner and bar width, aligned with the sortie soldier row above.
  constexpr int slider_x = 307, slider_y = row_top + 14, bar_width = 232;
  static NativeSlider slider;
  static void *background = nullptr;
  static void *heading_band = nullptr;
  static void *heading = nullptr;
  static void *number = nullptr;
  static void *number_plate = nullptr;
  static bool parts_failed = false;
  const auto panes = native_field<void **>(scene, 0x148);
  auto *soldier_heading = panes[127];
  auto *resource = native_field<void *>(scene, 0x98);
  auto *nodes = static_cast<std::byte *>(native_field<void *>(resource, 0x10)) + 0x18;
  const auto *methods = native_field<std::uintptr_t *>(nodes, 0);
  const auto count = reinterpret_cast<std::size_t (*)(void *)>(methods[3])(nodes);
  const bool new_layout = active_scene != scene || active_soldier_heading != soldier_heading ||
                          (heading && count == 229);

  if (new_layout || owner_changed || active_leader != leader) {
    if (new_layout) {
      heading = nullptr;
      number = nullptr;
      parts_failed = false;
      pending = false;
      left_down = false;
    }

    active_scene = scene;
    active_soldier_heading = soldier_heading;
    active_leader = leader;
    active_regular = regular;

    // 사병 막대는 정규군을 최소 편성 수까지 줄였을 때 남는 자리까지 열고, 이 부대장을 처음 고르면 최대로 채운다.
    // 정규군은 아래에서 사병에 맞춰 줄인다.
    auto *regular_bar = native_field<void *>(scene, 0x590);
    const int minimum_regular = regular_bar ? std::max(0, native_field<int>(regular_bar, 0x1A8)) : 0;
    active_capacity = leader ? reinterpret_cast<int (*)(void *)>(native_ui_module + 0x189DFC0)(unit) : 0;
    const int maximum = sortie_private_troop_capacity(leader, static_cast<std::uint32_t>(minimum_regular),
                                                      static_cast<std::uint32_t>(std::max(0, active_capacity)));
    auto draft = sortie_private_draft.load();
    const bool selected = draft != 0 && (draft & 0xFFFF0000u) == officer_key;
    set_native_slider_range(slider, 0, maximum, selected ? static_cast<std::uint16_t>(draft) : maximum);
    fitted_private = -1;

    if (maximum > 0) {
      sortie_private_capacity.store(static_cast<std::uint32_t>(std::max(0, active_capacity)));
      sortie_private_draft.store(officer_key | static_cast<std::uint32_t>(slider.value));
    }
  } else if (active_regular != regular) {
    // 정규군 막대를 직접 움직였으면 합이 상한을 넘지 않게 사병을 줄인다.
    active_regular = regular;
    const int room = std::max(0, active_capacity - static_cast<int>(regular));
    if (slider.maximum > 0 && slider.value > room) {
      slider.value = std::max(slider.minimum, room);
      sortie_private_draft.store(officer_key | static_cast<std::uint32_t>(slider.value));
    }
  }

  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  // With no listening mod there is no private troop feature, so the row stays hidden.
  if (!battle_stat_watched.load(std::memory_order_relaxed)) {
    if (heading) {
      for (auto *pane : {background, heading, number, number_plate})
        visible(pane, false);
      if (heading_band)
        visible(native_field<void *>(heading_band, 0xA0), false);
      set_native_slider_visible(slider, false);
    }

    return;
  }

  if (!heading) {
    // One attempt per layout: a failed build must not allocate new parts every frame.
    if (parts_failed)
      return;

    reinterpret_cast<void (*)(void *, std::size_t)>(methods[12])(nodes, count + 6);
    const auto image = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(
        native_ui_module + 0x1ED5570);
    const auto create = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(
        native_ui_module + 0x1EDAB20);

    // Panels are created first: later nodes draw on top, and the slider parts must sit above the panel.
    // Use the game's original texture identifiers so the image pane sets up the drawable.
    background = image(scene, 283, row_top, 520, 60, 0x452);
    // The soldier caption's band and text, as the sortie layout describes them (panes 127 and 128):
    // a window pane with sprite 0x3F whose sides fade out, and size-28 centred text in palette 14.
    heading_band = create_window_part(scene, 110, row_top + 10, 160, 40, 0x3F);
    heading = create(scene, 134, row_top + 16, 112, 28, L"사병");
    constexpr std::uint64_t caption_font = 28, centred = 2;
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(heading,
        caption_font << 25 | centred);
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(heading, 14);
    number_plate = image(scene, 629, row_top + 6, 152, 48, 0x93);

    // 크기를 정하지 않으면 글자가 칸 높이에 꽉 차게 그려진다(「0」 한 글자가 판을 넘친다): 위 병사 수와 같은 크기로 둔다.
    number = create(scene, 629, row_top + 16, 152, 28, L"");
    reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(number,
        caption_font << 25 | centred);
    if (!heading_band ||
        !create_native_slider(slider, scene, slider_x, slider_y, bar_width, slider.minimum, slider.maximum,
                              slider.value)) {
      parts_failed = true;
      heading = nullptr; // keeps the per-frame code below from using missing parts
      return;
    }
  }

  const auto set_text = reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0);
  set_text(number, std::to_wstring(slider.value).c_str());
  for (auto *pane : {background, heading, number, number_plate})
    visible(pane, true);
  visible(native_field<void *>(heading_band, 0xA0), true);

  // Widgets are placed relative to the scene, which slides while the screen opens.
  reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
      native_field<void *>(heading_band, 0xA0), 110.0f - native_field<float>(scene, 0x20),
      row_top + 10.0f - native_field<float>(scene, 0x24));
  set_native_slider_visible(slider, true);
  place_native_slider(slider, scene);
  // 사병 수가 바뀔 때마다(처음 채울 때·막대·숫자판) 정규군을 상한에 맞춘다. 사병을 실을 수 없는 부대장은 건드리지 않는다.
  if (slider.maximum > 0 && slider.value != fitted_private) {
    fitted_private = slider.value;
    fit_sortie_regular(scene, unit, active_capacity, slider.value);
    active_regular = native_field<std::uint32_t>(unit, 0x28);
  }

  const bool active = !pending && native_field<void *>(canvas_input(), 0x5C0) == scene;
  if (handle_native_slider_input(slider, active)) {
    sortie_private_draft.store(officer_key | static_cast<std::uint32_t>(slider.value));
    if (trace_private_sortie) {
      log_trait(L"private sortie slider thread=" + std::to_wstring(GetCurrentThreadId()) +
                L" owner=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(owner)) +
                L" leader=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(leader)) +
                L" selected=" + std::to_wstring(slider.value));
    }
  }

  const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  const bool clicked = !down && left_down;
  left_down = down;
  std::int64_t x{}, y{};

  // Clicking the number plate opens the game's number pad.
  if (!active || slider.span() <= 0 || !clicked || !game_cursor(x, y) || x < 629 || x >= 781 ||
      y < row_top + 6 || y >= row_top + 54)
    return;

  pending = true;
  keypad.input_number(native_ui_module, slider.value, 0, slider.maximum,
      [leader, officer_key, owner, scene](bool accepted, int count) {
    pending = false;
    if (accepted && active_scene == scene && active_leader == leader && sortie_private_draft_owner == owner) {
      slider.value = std::clamp(count, slider.minimum, slider.maximum);
      sortie_private_draft.store(officer_key | static_cast<std::uint32_t>(slider.value));
    }
  });
}

// What runs the game's own march in place of a plain call, when set: the strategic
// AI's record of where forces marched and what came of it (ai_services.inl).
bool (*march_around)(bool (*)(void *), void *) = nullptr;
void (*ai_battle_settled)(void *, void *, void *, void *, int) = nullptr;

// A city's number, for a pointer that is one of the game's cities (world + 546808 + number * 8); 0 otherwise.
int march_city_number(void *candidate) {
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!world || !candidate)
    return 0;

  for (int number = 1; number <= native_max_city_id(); ++number)
    if (native_field<void *>(world, native_city_offset() + number * 8) == candidate)
      return number;
  return 0;
}

// MarchStarting: every march comes through here (the player's, a city's own decision, a mod's request),
// and its battle is decided before the game's function returns. packet[1] is the city it goes to and
// packet[3] the city it leaves (ai_services.inl).
// The two cities are read before the game's function runs and handed back for MarchEnded: the packet is the
// caller's and may be gone by then. Returns origin | destination << 8, 0 when nothing was raised.
int raise_march_starting(void *march, bool player_formation) {
  auto **const packet = static_cast<void **>(march);
  // 본진강화: 이 출진의 전투에서 건물을 지키는 쪽은 목적 도시의 주인이다(전투 전에 읽는다).
  remember_battle_defender(packet && march_city_number(packet[1]) ? packet[1] : nullptr);
  const int origin = packet ? march_city_number(packet[3]) : 0;
  if (!origin)
    return 0;

  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return 0;
  }

  const int destination = march_city_number(packet[1]);
  // packet[0] is the commanding officer where the game gave one (the player's own march leaves it empty).
  const int commander = packet[0] ? read_native<std::uint16_t>(static_cast<std::byte *>(packet[0]) + 8).value_or(0) : 0;

  // Bit 24: the player may still call this march off in the formation screen; MarchConfirmed follows if not.
  dispatch_mod_event(Event::MarchStarting, origin, destination | commander << 8 | (player_formation ? 1 << 24 : 0));
  return origin | destination << 8;
}

// 0x1431570 runs the player's formation screen inside the march (194A050 calls it at 14194A706 and again at
// 14194A887 after a refused cancel) and returns 0 when the player backed out of it. The first time it returns
// otherwise the march is going ahead: the defender's army and the reliefs are made after this.
ui_detail::Hook march_formation_hook{};
int march_awaiting_formation = 0;

std::uintptr_t run_march_formation(std::uintptr_t first, std::uintptr_t second, std::uintptr_t third,
                                   std::uintptr_t fourth) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t,
                                                          std::uintptr_t)>(march_formation_hook.original)(
      first, second, third, fourth);
  if (static_cast<int>(result)) {
    if (const int march = std::exchange(march_awaiting_formation, 0)) {
      // 간언으로 철회하면 상대 비책을 소모하지 않는다. 편제 반환값은 보존하고
      // 평정으로 돌아가는 분기는 꿈과 영혼이 원작 편제 정리 지점에서 처리한다.
      if (auto soul = GetModuleHandleW(L"S8.Pungun.Soul.dll"))
        if (auto review = reinterpret_cast<int (*)(int, int)>(GetProcAddress(soul, "SoulReviewMarchV1")))
          if (review(march & 0xFF, march >> 8))
            return result;
      dispatch_mod_event(Event::MarchConfirmed, march & 0xFF, march >> 8);
    }
  }

  return result;
}

// 0x18FBB30 forms one group of reinforcements for a battle: from a city of the same force or from an allied
// force, up to four groups a side (REA 18F9420 for the defender, 194A050 for the attacker). request + 0x30
// is the side (2 the attacker's, 4 the defender's); the third argument goes on to the game's formation
// (0x1462CC0) as the most units it may form, below 0 for the game's own limit. A formation holds ten units of
// 0x48 bytes from + 0x30: the leader first, the soldiers a 32-bit count at + 0x28. The soldiers leave their
// city only after the formations are settled, so what is cut here stays at home.
// While LimitMarchRelief holds, a group forms no more units than may still come and each brings no more
// than the limit. The game asks 189DFC0 how many soldiers a unit may hold (auto formation, the player's
// formation screen and its soldier bar all do), so the limit is answered there while the group is formed:
// the player's screen runs on the UI thread while the march waits here, hence the atomic.
ui_detail::Hook relief_formation_hook{}, unit_capacity_hook{};
std::atomic<int> relief_unit_capacity{};

// A force's SetForceUnitCapacity percent is added first, up to 30000 (the leader is at the unit's + 0,
// their force at + 0x18, its number at + 8); the relief limit then cuts whatever came out.
// AI 출진의 편성(1462CC0·18FBB30·18F9420 이 모두 194A050 안에서 189DFC0 에 묻는다)에서 부대장이 실을 사병 몫을
// 정규군 상한에서 비워 둔다(정규군과 사병의 합은 부대 병사 상한 이하). 병사는 편성이 끝난 뒤 도시를 떠나므로 비운 만큼의 정규군은
// 도시에 남고, 사병은 1D5E3F0 에서 그 자리에 실린다. 주인공은 AI 출진에서 사병을 데려가지 않으므로 비우지 않는다.
int reserve_private_troops(void *leader, int capacity) {
  if (!ai_march_running || player_march || !leader || capacity <= 0 ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return 0;

  auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || leader == native_field<void *>(root, 0xE0))
    return 0;

  std::lock_guard guard(dispatch_lock);
  BattleStatUnit request{};
  request.self.record.officers[0] = native_field<std::uint16_t>(leader, 8);
  request.self.record.soldiers = static_cast<std::uint32_t>(capacity);
  request.self.record.capacity = static_cast<std::uint32_t>(capacity);

  const auto reserved = static_cast<int>(
      std::clamp<std::int64_t>(-dispatch_battle_stat(44, capacity, request), 0, capacity - 1));
  if (trace_private_sortie && reserved)
    log_trait(L"private sortie reserve officer=" + std::to_wstring(request.self.record.officers[0]) +
              L" capacity=" + std::to_wstring(capacity) + L" reserved=" + std::to_wstring(reserved));
  return reserved;
}

int unit_capacity(void *unit) {
  int capacity = reinterpret_cast<int (*)(void *)>(unit_capacity_hook.original)(unit);
  const auto alive = [](void *object) {
    return object && reinterpret_cast<bool (*)(void *)>((*static_cast<void ***>(object))[9])(object);
  };

  constexpr int raised_limit = 30000;
  auto *leader = unit ? native_field<void *>(unit, 0) : nullptr;
  auto *force = alive(leader) ? native_field<void *>(leader, 0x18) : nullptr;
  if (const int percent = alive(force) ? force_unit_capacity[native_field<std::uint8_t>(force, 8)].load(
                              std::memory_order_relaxed) : 0;
      percent > 0 && capacity > 0 && capacity < raised_limit)
    capacity = std::min(raised_limit, capacity + capacity * percent / 100);

  const int limit = relief_unit_capacity.load(std::memory_order_relaxed);
  if (limit > 0)
    capacity = std::min(capacity, limit);
  return capacity - reserve_private_troops(leader, capacity);
}

void form_relief(void *request, void *formation, int units) {
  const auto original = reinterpret_cast<void (*)(void *, void *, int)>(relief_formation_hook.original);
  const auto side = request ? native_field<std::uint32_t>(request, 0x30) : 0;
  auto &limit = march_relief;
  if (limit.soldiers && formation)
    log_trait(L"원군 편성 쪽 " + std::to_wstring(side) + L" 남은 부대 " + std::to_wstring(limit.units) + L" 한도 쪽 " +
              std::to_wstring(limit.sides));

  if (!limit.soldiers || !formation || !((side == 4 && (limit.sides & 1)) || (side == 2 && (limit.sides & 2)))) {
    original(request, formation, units);
    // Where the group comes from: its first leader's city (officer + 20), the officers still at home here.
    void *leader = formation ? native_field<void *>(formation, 0x30) : nullptr;
    void *from = leader ? native_field<void *>(leader, 0x20) : nullptr;
    if (from) {
      int formed = 0;
      for (int index = 0; index < 10; ++index)
        formed += native_field<void *>(static_cast<std::byte *>(formation) + 0x30 + index * 0x48, 0) ? 1 : 0;
      log_trait(L"원군 편성 쪽 " + std::to_wstring(side) + L" 출발 도시 "
          + std::to_wstring(native_field<std::uint8_t>(from, 8)) +
                L" 부대 " + std::to_wstring(formed));
    }

    return;
  }

  // The game's formation takes 0 units as no limit: with none left the group is left empty the way 18FBB30 itself
  // starts one (189BCE0), and the march adds no empty group (189BE90).
  if (limit.units <= 0) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x189BCE0)(formation);
    return;
  }

  relief_unit_capacity.store(limit.soldiers);
  original(request, formation, units < 0 || units > limit.units ? limit.units : units);
  relief_unit_capacity.store(0);

  for (int index = 0; index < 10; ++index) {
    auto *unit = static_cast<std::byte *>(formation) + 0x30 + index * 0x48;
    auto &soldiers = native_field<std::int32_t>(unit, 0x28);
    if (!native_field<void *>(unit, 0) || soldiers <= 0)
      continue;

    soldiers = std::min(soldiers, limit.soldiers);
    limit.units = std::max(0, limit.units - 1);
  }
}

bool march_with_private_troops(void *march) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  const bool player_sortie = caller == 0x143FD53 || caller == 0x195D448 || caller == 0x195DDD7;
  // The player can edit the formation while the original march is running.
  if (trace_private_sortie) {
    log_trait(L"private sortie begin caller=" + std::to_wstring(caller) +
              L" thread=" + std::to_wstring(GetCurrentThreadId()) +
              L" selected=" + std::to_wstring(static_cast<std::uint16_t>(sortie_private_draft.load())));
  }

  const int raised = raise_march_starting(march, player_sortie);
  const bool previous = std::exchange(player_march, player_sortie);
  const bool previous_ai = std::exchange(ai_march_running, !player_sortie);
  if (march_depth++ == 0) {
    std::lock_guard units(private_units_lock);
    private_units.clear();
  }

  const auto original = reinterpret_cast<bool (*)(void *)>(private_troop_march_hook.original);
  const auto outer_march = std::exchange(march_awaiting_formation, player_sortie ? raised : 0);

  // 일반 장수의 건의는 편제 화면을 거치지 않는다. 승인 후 자동 편성한 부대의
  // 심의가 끝난 경우에만 수동 편제와 동일한 출진 확정 알림을 보낸다.
  if (march_awaiting_formation)
    if (auto soul = GetModuleHandleW(L"S8.Pungun.Soul.dll"))
      if (auto bind = reinterpret_cast<void (*)(void (*)(int, int))>(GetProcAddress(soul, "SoulBindProposalV1")))
        bind([](int origin, int target) {
          if (march_awaiting_formation == (origin | target << 8)) {
            march_awaiting_formation = 0;
            dispatch_mod_event(Event::MarchConfirmed, origin, target);
          }
        });
  const auto result = march_around ? march_around(original, march) : original(march);
  march_awaiting_formation = outer_march;
  march_relief = {};
  if (raised)
    dispatch_mod_event(Event::MarchEnded, raised & 0xFF, raised >> 8);
  if (player_sortie && !previous)
    sortie_private_draft.store(0);
  player_march = previous;
  ai_march_running = previous_ai;

  if (--march_depth == 0 && trace_private_sortie) {
    std::lock_guard units(private_units_lock);
    for (const auto &unit : private_units)
      log_trait(L"private sortie unsettled officer=" + std::to_wstring(unit.officer) +
                L" index=" + std::to_wstring(unit.index));
  }

  return result;
}

void set_deployed_soldiers(void *formation, std::uint32_t soldiers) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  const auto original = reinterpret_cast<void (*)(void *, std::uint32_t)>(private_troop_deployment_hook.original);
  if ((caller == 0x194C616 || caller == 0x194C8C9) &&
      battle_stat_watched.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
    auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    auto *leader = native_field<void *>(formation, 8);
    const bool protagonist = leader && root && leader == native_field<void *>(root, 0xE0);
    // AI 출진(145A1E8·145B31A 도 194A050 을 지나 여기로 온다)은 부대장이 가진 사병을 모두 데려간다.
    // 플레이어 출진의 다른 부대장은 고를 화면이 없으므로 예전처럼 사병 없이 나간다.
    if (leader && root && (protagonist || !player_march) && soldiers < UINT16_MAX) {
      std::lock_guard guard(dispatch_lock);
      BattleStatUnit request{};
      request.self.record.officers[0] = native_field<std::uint16_t>(leader, 8);
      request.self.record.soldiers = soldiers;
      request.tactic = native_field<std::uint8_t>(formation, 0x68) | (caller == 0x194C8C9 ? 0x100 : 0);

      int assigned = protagonist ? 0 : UINT16_MAX;
      if (protagonist && caller == 0x194C616 && player_march) {
        auto draft = sortie_private_draft.load();
        if ((draft >> 16) == request.self.record.officers[0] &&
            sortie_private_draft.compare_exchange_strong(draft, 0)) {
          assigned = static_cast<std::uint16_t>(draft);
          request.self.record.capacity = sortie_private_capacity.load();
        }
      }

      const auto added = static_cast<std::uint32_t>(std::clamp<std::int64_t>(
          dispatch_battle_stat(31, assigned, request), 0, UINT16_MAX - soldiers));
      if (trace_private_sortie) {
        log_trait(L"private sortie deploy caller=" + std::to_wstring(caller) +
                  L" thread=" + std::to_wstring(GetCurrentThreadId()) +
                  L" leader=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(leader)) +
                  L" assigned=" + std::to_wstring(assigned) +
                  L" regular=" + std::to_wstring(soldiers) + L" added=" + std::to_wstring(added));
      }

      soldiers += added;
      // 194C563 이 방금 1D5E280 으로 만든 부대다. 아니면(훅이 없을 때) 1E4E5B0 을 거치는 정산만 남는다.
      const bool known = created_unit.unit == formation && created_unit.index >= 0;
      if (added && known) {
        std::lock_guard units(private_units_lock);
        private_units.push_back({created_unit.header, created_unit.index, request.self.record.officers[0]});
      }

      if (added && trace_private_sortie)
        log_trait(L"private sortie unit officer=" + std::to_wstring(request.self.record.officers[0]) +
                  L" known=" + std::to_wstring(known) + L" index=" + std::to_wstring(created_unit.index));
    }
  }

  original(formation, soldiers);
}

std::uintptr_t settle_deployed_soldiers(void *result, void *city) {
  const auto inner = reinterpret_cast<std::uintptr_t (*)(void *, void *)>(private_troop_settlement_hook.original);
  // 이 함수가 안에서 부르는 1D5BB40·1D5BA80 이 같은 부대를 두 번 정산하지 않게 한다.
  const auto original = [inner](void *unit, void *target) {
    const bool previous = std::exchange(settling_unit, true);
    const auto returned = inner(unit, target);
    settling_unit = previous;

    return returned;
  };

  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching || !result)
    return original(result, city);

  auto *record = native_field<void *>(result, 0x30);
  auto *leader = native_field<void *>(result, 8);
  auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);

  // 사병을 데려간 부대장이면 누구든(AI 포함) 정산한다. 데려가지 않았으면 C# 쪽이 0 을 돌려준다.
  if (!record || !leader || !root || native_field<std::uint8_t>(record, 0xC))
    return original(result, city);

  auto &deployed = native_field<std::uint32_t>(result, 0);
  auto &survivors = native_field<std::uint32_t>(record, 8);
  const auto total = deployed;
  if (!total || total > UINT16_MAX || survivors > total)
    return original(result, city);

  std::lock_guard guard(dispatch_lock);
  BattleStatUnit request{};
  request.self.record.officers[0] = native_field<std::uint16_t>(leader, 8);
  request.self.record.soldiers = total;

  const auto count = dispatch_battle_stat(32, 0, request);
  if (count <= 0 || count > total)
    return original(result, city);

  const auto living = survivors;
  const auto private_survivors = static_cast<std::uint32_t>(static_cast<std::uint64_t>(living) * count / total);
  deployed -= static_cast<std::uint32_t>(count);
  survivors -= private_survivors;
  const auto returned = original(result, city);
  deployed = total;
  survivors = living;
  if (native_field<std::uint8_t>(record, 0xC))
    dispatch_battle_stat(33, static_cast<int>(private_survivors), request);
  if (trace_private_sortie)
    log_trait(L"private sortie settle officer=" + std::to_wstring(request.self.record.officers[0]) +
              L" total=" + std::to_wstring(total) + L" private=" + std::to_wstring(count) +
              L" survivors=" + std::to_wstring(living) + L" private_survivors=" + std::to_wstring(private_survivors) +
              L" settled=" + std::to_wstring(native_field<std::uint8_t>(record, 0xC)));

  return returned;
}

// 0x1D5BB40 hands a unit's soldiers back to a city when its battle is settled (1E4C450 and 1E4E5B0 call it
// for the attacker's units, both sides' reliefs and a beaten garrison). record + 8 is how many are left of the
// soldiers it took out (the third argument); a garrison that held its city does not come through here.
// 0x1D5BA80 is the same with the soldiers going to the force (16FCDF0) instead of a city: a beaten garrison
// that falls back (1E4C450 calls both straight, without 1E4E5B0). Both mark record + 0xC and return 1 when done.
ui_detail::Hook unit_return_hook{}, unit_fallback_hook{};
using UnitReturn = std::uintptr_t (*)(void *, void *, std::uint32_t, std::uint32_t, std::uint32_t);

// 1E4E5B0 을 거치지 않은 부대의 사병 몫을 떼고 돌려준다. 사병을 실은 부대가 아니면 그대로 부른다.
std::uintptr_t return_private_share(UnitReturn original, void *record, void *city, std::uint32_t deployed,
                                    std::uint32_t percent, std::uint32_t other) {
  const auto plain = [&] { return original(record, city, deployed, percent, other); };
  if (settling_unit || !record || battle_stat_dispatching ||
      !battle_stat_watched.load(std::memory_order_relaxed) || native_field<std::uint8_t>(record, 0xC))
    return plain();

  const auto officer = private_unit_officer(record);
  auto &survivors = native_field<std::uint32_t>(record, 8);
  if (!officer || !deployed || deployed > UINT16_MAX || survivors > deployed)
    return plain();

  std::lock_guard guard(dispatch_lock);
  BattleStatUnit request{};
  request.self.record.officers[0] = *officer;
  request.self.record.soldiers = deployed;

  const auto count = dispatch_battle_stat(32, 0, request);
  if (count <= 0 || count > deployed)
    return plain();

  const auto living = survivors;
  const auto private_survivors = static_cast<std::uint32_t>(static_cast<std::uint64_t>(living) * count / deployed);
  survivors -= private_survivors;
  const auto returned = original(record, city, deployed - static_cast<std::uint32_t>(count), percent, other);
  survivors = living;

  const bool settled = native_field<std::uint8_t>(record, 0xC);
  if (settled) {
    dispatch_battle_stat(33, static_cast<int>(private_survivors), request);
    forget_private_unit(record);
  }

  if (trace_private_sortie)
    log_trait(L"private sortie return officer=" + std::to_wstring(request.self.record.officers[0]) +
              L" total=" + std::to_wstring(deployed) + L" private=" + std::to_wstring(count) +
              L" survivors=" + std::to_wstring(living) + L" private_survivors=" + std::to_wstring(private_survivors) +
              L" settled=" + std::to_wstring(settled) +
              L" fallback=" + std::to_wstring(original == reinterpret_cast<UnitReturn>(unit_fallback_hook.original)));
  return returned;
}

// 전선 퇴각(ai_services.inl): 전투 결과를 적용하는 동안의 전투 도시(apply_battle).
thread_local void *applying_battle_city = nullptr;
void *ai_front_retreat_city(void *force, void *battle_city, void *fallback);
bool ai_retreat_wounded_on();
std::wstring ai_neighbour_summary(void *city);
std::wstring ai_city_name(void *city);

extern thread_local std::unordered_map<void *, int> ai_retreat_sent;
thread_local void *retreated_to = nullptr, *retreat_from = nullptr;
thread_local std::vector<int> pending_wounded;

void flush_pending_wounded() {
  const int number = retreated_to ? march_city_number(retreated_to) : 0;
  if (!number) return;

  for (const int packed : pending_wounded) {
    log_trait(L"[전선 퇴각] 부상병 도시 " + ai_city_name(retreated_to) + L" 출진 " + std::to_wstring(packed >> 16) +
              L" 생존 " + std::to_wstring(packed & 0xFFFF));
    dispatch_mod_event(Event::UnitReturned, number, packed);
  }

  pending_wounded.clear();
}

std::uintptr_t fall_back_unit(void *record, void *force, std::uint32_t deployed, std::uint32_t percent,
                              std::uint32_t other) {
  const auto survivors = record ? native_field<std::uint32_t>(record, 8) : 0;
  const auto returned = return_private_share(reinterpret_cast<UnitReturn>(unit_fallback_hook.original), record, force,
                                             deployed, percent, other);
  // 극악: 함락된 도시에서 세력으로 물러나는 수비군의 부상병은 수비 무장이 물러난 도시에 남긴다.
  // 무장이 옮겨지기 전이면 모아 두었다가 옮겨질 때(move_officer)나 정산 끝(apply_battle)에 보낸다.
  if (applying_battle_city && deployed && ai_retreat_wounded_on()) {
    pending_wounded.push_back(static_cast<int>(std::min<std::uint32_t>(survivors, 0xFFFF) |
                                               std::min<std::uint32_t>(deployed, 0xFFFF) << 16));
    flush_pending_wounded();
  }

  return returned;
}

std::uintptr_t return_unit(void *record, void *city, std::uint32_t deployed, std::uint32_t percent,
                           std::uint32_t other) {
  const auto survivors = record ? native_field<std::uint32_t>(record, 8) : 0;
  // 수비 무장을 전선 도시로 돌렸으면, 원작이 같은 도시(원작 퇴각지)로 보내는 수비 병사도 함께 돌린다.
  if (applying_battle_city && retreat_from && city == retreat_from && retreated_to && retreated_to != retreat_from)
    city = retreated_to;
  const auto returned = return_private_share(reinterpret_cast<UnitReturn>(unit_return_hook.original), record, city,
                                             deployed, percent, other);
  if (const int number = march_city_number(city); number && deployed)
    dispatch_mod_event(Event::UnitReturned, number,
                       static_cast<int>(std::min<std::uint32_t>(survivors, 0xFFFF) |
                                        std::min<std::uint32_t>(deployed, 0xFFFF) << 16));

  return returned;
}

// 함락된 도시의 수비 무장은 1E4C450 안에서 17B0BA0(무장, 도시, 세력, ...)으로 이웃한 자기 도시에 옮겨진다
// (시험 판: 48번 함락, 수비 넷이 48→45, 이긴 쪽은 43→48). 전투 도시에 있던 무장이 다른 도시로 갈 때만 바꾼다.
ui_detail::Hook battle_apply_hook{}, officer_move_hook{};
using BattleApply = std::uintptr_t (*)(void *, void *, void *, void *, void *, void *);
using OfficerMove = std::uintptr_t (*)(void *, void *, void *, void *, std::uint8_t, std::uint8_t, std::uint8_t,
                                       std::uint8_t, std::uint8_t);

// 전투 도시는 첫째 인자가 아니라 세계 + 1EDFB0(전투 상태 + 110)이다(1E4C450 이 [rbp-20] 에 담아 쓴다).
std::uintptr_t apply_battle(void *a, void *b, void *c, void *d, void *e, void *f) {
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  void *const previous = std::exchange(applying_battle_city, world ? native_field<void *>(world, 0x1EDFB0) : nullptr);
  void *const previous_retreat = std::exchange(retreated_to, nullptr);
  void *const previous_from = std::exchange(retreat_from, nullptr);
  ai_retreat_sent.clear();

  auto *attacker = world ? native_field<void *>(world, 0x1EDF10) : nullptr;
  auto *defender = world ? native_field<void *>(world, 0x1EDFB8) : nullptr;
  const int winner = world ? native_field<std::uint8_t>(world, 0x1EE030) : -1;
  const auto result = reinterpret_cast<BattleApply>(battle_apply_hook.original)(a, b, c, d, e, f);
  if (ai_battle_settled && world)
    ai_battle_settled(world, applying_battle_city, attacker, defender, winner);
  flush_pending_wounded();
  pending_wounded.clear();
  retreated_to = previous_retreat;
  retreat_from = previous_from;
  applying_battle_city = previous;

  return result;
}

std::uintptr_t move_officer(void *officer, void *city, void *force, void *r9, std::uint8_t s0, std::uint8_t s1,
                            std::uint8_t s2, std::uint8_t s3, std::uint8_t s4) {
  if (applying_battle_city && officer && city && city != applying_battle_city &&
      native_field<void *>(officer, 0x20) == applying_battle_city) {
    void *owner = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1712A60)(officer);
    void *front = ai_front_retreat_city(owner, applying_battle_city, city);
    if (front != city)
      log_trait(L"[전선 퇴각] 무장 " + std::to_wstring(native_field<std::uint16_t>(officer, 8)) + L" 세력 " +
              std::to_wstring(owner ? native_field<std::uint8_t>(owner, 8) : 0) + L" " +
              ai_city_name(applying_battle_city) + L" 함락, 원작 " + ai_city_name(city) + L" → " + ai_city_name(front) +
              L" 병사 " + std::to_wstring(native_field<std::int32_t>(city, 0xC4)) + L"/" +
              std::to_wstring(native_field<std::int32_t>(front, 0xC4)) + L" 이웃" +
              ai_neighbour_summary(applying_battle_city));
    retreat_from = city;
    city = front;
    retreated_to = front;
    flush_pending_wounded();
  }

  return reinterpret_cast<OfficerMove>(officer_move_hook.original)(officer, city, force, r9, s0, s1, s2, s3, s4);
}

void install_private_troop_hooks(std::uintptr_t module) {
  if (const auto apply = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1E4C450),
          reinterpret_cast<void *>(&apply_battle))) {
    battle_apply_hook = *apply;
    ui_detail::enable_hook(battle_apply_hook);
  }

  if (const auto move = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x17B0BA0),
          reinterpret_cast<void *>(&move_officer))) {
    officer_move_hook = *move;
    ui_detail::enable_hook(officer_move_hook);
  }

  wchar_t executable[MAX_PATH];
  const auto length = GetModuleFileNameW(nullptr, executable, MAX_PATH);
  if (length && length < MAX_PATH) {
    const auto marker = std::filesystem::path(executable).parent_path() / L"scripts" / L"trace_private_sortie";
    trace_private_sortie = GetFileAttributesW(marker.c_str()) != INVALID_FILE_ATTRIBUTES;
  }

  const auto settlement = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1E4E5B0),
      reinterpret_cast<void *>(&settle_deployed_soldiers));
  const auto deployment = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1D5E3F0),
      reinterpret_cast<void *>(&set_deployed_soldiers));
  const auto march = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x194A050),
      reinterpret_cast<void *>(&march_with_private_troops));
  if (!settlement || !deployment || !march)
    return;

  // Without this one a limited march only loses its limit: the march itself does not depend on it.
  if (const auto relief = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x18FBB30),
          reinterpret_cast<void *>(&form_relief))) {
    relief_formation_hook = *relief;
    ui_detail::enable_hook(relief_formation_hook);
    if (const auto capacity = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x189DFC0),
            reinterpret_cast<void *>(&unit_capacity))) {
      unit_capacity_hook = *capacity;
      ui_detail::enable_hook(unit_capacity_hook);
    }
  }

  if (const auto returned = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1D5BB40),
          reinterpret_cast<void *>(&return_unit))) {
    unit_return_hook = *returned;
    ui_detail::enable_hook(unit_return_hook);
  }

  if (const auto created = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1D5E280),
          reinterpret_cast<void *>(&create_battle_unit))) {
    unit_create_hook = *created;
    ui_detail::enable_hook(unit_create_hook);
  }

  if (const auto fallback = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1D5BA80),
          reinterpret_cast<void *>(&fall_back_unit))) {
    unit_fallback_hook = *fallback;
    ui_detail::enable_hook(unit_fallback_hook);
  }

  if (const auto formation = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1431570),
          reinterpret_cast<void *>(&run_march_formation))) {
    march_formation_hook = *formation;
    ui_detail::enable_hook(march_formation_hook);
  }

  private_troop_settlement_hook = *settlement;
  private_troop_deployment_hook = *deployment;
  private_troop_march_hook = *march;
  if (ui_detail::enable_hook(private_troop_settlement_hook) != 0)
    return;

  if (ui_detail::enable_hook(private_troop_deployment_hook) != 0) {
    ui_detail::disable_hook(private_troop_settlement_hook);
    return;
  }

  // 통합치트 「AI 전투 빈도」는 수송을 켜면 출진 실행(194A050) 머리를 원본 그대로인지 대조하고, 다르면 전체를 보류한다
  // (「AI 검증 영역 충돌」, V1.15·V1.152). 머리를 고치지는 않으므로 치트가 적용을 마친 뒤에 건다: 같은 함수 안쪽
  // 194A16C 에 치트 조각이 깔리거나 30초가 지나면. 그 뒤에 치트 설정을 바꿔 다시 적용하면 치트 쪽이 보류된다.
  private_troop_march_pending = true;
  if (!overlay_cheat_present())
    enable_private_troop_march();
}

void enable_private_troop_march() {
  if (!private_troop_march_pending)
    return;
  private_troop_march_pending = false;
  if (ui_detail::enable_hook(private_troop_march_hook) != 0) {
    ui_detail::disable_hook(private_troop_deployment_hook);
    ui_detail::disable_hook(private_troop_settlement_hook);
  }
}

void tick_private_troop_march() {
  static std::uint64_t first = 0;
  if (!private_troop_march_pending)
    return;

  const auto now = GetTickCount64();
  if (!first)
    first = now;
  if (*reinterpret_cast<const std::uint8_t *>(native_ui_module + 0x194A16C) == 0xE9 || now - first >= 30000)
    enable_private_troop_march();
}

ui_detail::Hook ambush_forecast_hook{}, ambush_forecast_chance_hook{};
ui_detail::Hook status_eligibility_hook{}, status_extension_hook{};
thread_local bool resolving_tactic_status = false;

// 전법 기록: 누가 어떤 전법을 누구에게 썼고 병사·사기·상태 이상이 어떻게 됐는지 전투 기록에 남긴다.
// 대상은 실행 전후 전장 부대 전체의 병사·사기 차이로 잡는다(피해 계산 경로를 따로 훅하지 않는다).
struct TacticLogUnit {
  void *unit;
  unsigned soldiers;
  int morale;
  std::uint8_t number, side;
  int x = -1, y = -1;
  const void *identity = nullptr;
  int terrain = -1;
};

thread_local std::wstring tactic_log_statuses;
// 전법에 맞아 병사 0 이 된 부대 번호(1..60). 전장 이탈 기록이 「전법에 전멸」로 적는 데 쓴다.
std::array<bool, 60> tactic_wiped_units{};
std::uint64_t tactic_wiped_session = ~0ull;
// 한 번에 상대 편 두 부대 이상을 깎은 전법을 쓴 부대(1..60, 그 편). 전장 AI 가 이 적 근처에서 간격을 벌린다.
s8::battle_compare::MultiHits ai_multi_hits;
std::array<bool, 60> tactic_area_casters{};
std::uint64_t tactic_area_session = ~0ull;
// 전법 실행 중(1E0F3D0 안)에 원본이 고른 겨냥 칸과 범위 칸. 범위형 전법이 어디를 덮었는지 남긴다.
thread_local bool tactic_log_running = false;
thread_local std::wstring tactic_log_area;
thread_local AiBattlePoint tactic_log_aim{-1,-1};
thread_local int tactic_log_rank{};
std::uint64_t tactic_log_session = ~0ull;
int tactic_log_lines = 0;
constexpr int tactic_log_limit = 600;

std::uint8_t tactic_log_number(void *unit) {
  return reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(unit))[1])(unit);
}

void *battle_log_collection(void *caster) {
  auto *model = native_field<void *>(caster, 8);
  auto *owner = model ? native_field<void *>(model, 0x10) : nullptr;
  auto *root = owner ? native_field<void *>(owner, 0) : nullptr;
  auto *services = root ? native_field<void *>(root, 0x50) : nullptr;

  return services ? native_field<void *>(services, 0x108) : nullptr;
}

int battle_log_terrain(void *tile);

std::vector<TacticLogUnit> battle_log_units(void *collection) {
  std::vector<TacticLogUnit> out;
  if (!collection)
    return out;

  auto **begin = native_field<void **>(collection, 0x20);
  auto **end = native_field<void **>(collection, 0x28);
  if (!begin || end < begin || end - begin > 120)
    return out;

  for (auto **entry = begin; entry != end; ++entry) {
    auto *unit = *entry;
    if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188)
      continue;

    TacticLogUnit entry_unit{unit, reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(unit),
                             reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E3A5D0)(unit),
                             tactic_log_number(unit),
                             reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit)};

    // 전장 AI 기록과 같은 좌표(모델 +0x48). 칸 객체 +8·+0xC 는 다른 좌표계라 맞지 않았다(12-11: 4,5 가 4,3 으로 찍힘).
    if (auto *unit_model = native_field<void *>(unit, 8)) {
      entry_unit.identity = unit_model;
      entry_unit.terrain = battle_log_terrain(native_field<void *>(unit_model,0x40));
      entry_unit.x = native_field<std::int32_t>(unit_model, 0x48);
      entry_unit.y = native_field<std::int32_t>(unit_model, 0x4C);
    }

    out.push_back(entry_unit);
  }

  return out;
}

std::vector<TacticLogUnit> tactic_log_snapshot(void *caster) {
  return battle_log_units(battle_log_collection(caster));
}

int battle_log_terrain(void *tile) {
  auto *type = tile ? native_field<void *>(tile,0x10) : nullptr;
  return type ? native_field<std::uint8_t>(type,8) : -1;
}

// Same pattern factory, virtual mask builder and terrain filter as 1E0F050.
// No execution, target mutation or hit rolls. The shape lives in caller storage.
bool tactic_mask(void *caster, AiBattlePoint aim, std::uint8_t pattern, s8::battle_compare::TileMask &result,
                 AiBattlePoint &size, const AiBattlePoint *forecast_origin = nullptr) {
  if (!caster || !pattern || pattern > 11)
    return false;

  auto *model = native_field<void *>(caster, 8);
  auto *owner = model ? native_field<void *>(model, 0x10) : nullptr;
  auto *root = owner ? native_field<void *>(owner, 0) : nullptr;
  auto *services = root ? native_field<void *>(root, 0x50) : nullptr;
  auto *terrain = services ? native_field<void *>(services, 0x18) : nullptr;
  if (!terrain)
    return false;

  size = native_field<AiBattlePoint>(terrain, 0x190);
  if (size.x <= 0 || size.y <= 0 || std::int64_t(size.x) * size.y > 600 || aim.x < 0 || aim.x >= size.x || aim.y < 0 ||
      aim.y >= size.y)
    return false;

  alignas(16) std::byte storage[0x20]{};
  auto *shape = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x1D70290)(storage, pattern);
  if (!shape)
    return false;

  auto **methods = *static_cast<void ***>(shape);
  using Build = void *(*)(void *, void *, const AiBattlePoint *, const AiBattlePoint *, const AiBattlePoint *);
  const auto origin = forecast_origin ? *forecast_origin : native_field<AiBattlePoint>(model, 0x48);
  reinterpret_cast<Build>(methods[1])(shape, &result, &origin, &aim, &size);
  if (storage[0x10] != std::byte{})
    reinterpret_cast<void (*)(void *, unsigned)>(methods[0])(shape, 0);

  const auto side = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(caster))[15])(caster);
  reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x1D58FC0)(&result, owner, side);
  return true;
}

void log_tactic_mask(void **context, void *effect, std::uint8_t pattern) {
  if (!tactic_log_running || !effect || !context || context[0xD] != effect)
    return;

  auto aim = native_field<AiBattlePoint>(context, 0x18);
  if (native_field<std::uint8_t>(effect, 2) == 10)
    aim = native_field<AiBattlePoint>(native_field<void *>(context[1], 8), 0x48);
  s8::battle_compare::TileMask mask{};
  AiBattlePoint size{};
  if (!tactic_mask(context[1], aim, pattern, mask, size))
    return;

  const bool primary = effect == static_cast<std::byte *>(context[2]) + 6;
  tactic_log_area += primary ? L" primary=" : L" secondary=";
  tactic_log_area += std::to_wstring(pattern) + L"[";

  for (int i = 0; i < size.x * size.y; ++i)
    if (mask.has(i)) {
      if (tactic_log_area.back() != L'[')
        tactic_log_area += L"|";
      tactic_log_area += std::to_wstring(i / size.y) + L"," + std::to_wstring(i % size.y);
    }

  tactic_log_area += L"]";
}

void note_tactic_status(void *target, std::uint8_t status, int chance) {
  if (!target || native_field<std::uintptr_t>(target, 0) != native_ui_module + 0x2718188)
    return;
  tactic_log_statuses += L" 상태" + std::to_wstring(status) + L"→" + std::to_wstring(tactic_log_number(target)) +
                         L"(확률 " + std::to_wstring(chance) + L")";
}

void write_tactic_log(void *caster, int tactic, bool success, const std::vector<TacticLogUnit> &before) {
  if (tactic_log_session != battle_session_id) {
    tactic_log_session = battle_session_id;
    tactic_log_lines = 0;
  }

  // Collect real, surviving co-victims before the diagnostic line cap.
  // A missing entry, status-only hit or slot reuse must not create a pair.
  auto *model = native_field<void *>(caster, 8);
  auto *owner = model ? native_field<void *>(model, 0x10) : nullptr;
  auto *root = owner ? native_field<void *>(owner, 0) : nullptr;
  const int today = root ? native_field<int>(root,0x28) : -1;
  const auto after = tactic_log_snapshot(caster);
  const auto caster_side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(caster);

  if (success && caster_side == 0 && root) {
    std::vector<s8::battle_compare::Identity> survivors;
    for (const auto &old : before) {
      if (old.side != 1 || !old.number || old.number > 60 || !old.identity || !old.soldiers) continue;
      for (const auto &now : after)
        if (now.unit == old.unit && now.identity == old.identity && now.number == old.number &&
            now.side == old.side && now.soldiers && now.soldiers < old.soldiers) {
          survivors.push_back({old.number,old.unit,old.identity});
          break;
        }
    }

    ai_multi_hits.remember(battle_session_id,root,today,survivors);
  }

  if (tactic_log_lines >= tactic_log_limit) {
    battle_journal::record(L"cast_unavailable", [&](auto &o) {
      o << L" reason=legacy_limit tactic=" << tactic << L" success=" << success;
    });
    return;
  }

  const auto cast = ++battle_journal::cast_number;
  battle_journal::plan::Impact impact;
  const auto caster_number = tactic_log_number(caster);
  std::wstring hits, where;
  int enemy_hits = 0;
  for (const auto &unit : before)
    if (unit.unit == caster)
      where = L" 위치 " + std::to_wstring(unit.x) + L"," + std::to_wstring(unit.y);

  for (const auto &old : before) {
    const auto now = std::find_if(after.begin(), after.end(), [&](const auto &unit) { return unit.unit == old.unit; });
    const unsigned soldiers = now == after.end() ? 0 : now->soldiers;
    const int morale = now == after.end() ? 0 : now->morale;
    if (old.side != caster_side) {
      if (now == after.end())
        battle_journal::record(L"victim_missing", [&](auto &o) {
          o << L" cast=" << cast << L" unit=" << +old.number << L" side=" << +old.side << L" before=" << old.soldiers;
        });
      const bool found = now != after.end() && old.identity && old.identity == now->identity &&
                         old.number == now->number && old.side == now->side;
      impact.observe(old.soldiers, soldiers, found);
      if (tactic==35) battle_journal::record(L"special_target",[&](auto &o){
        o << L" cast=" << cast << L" tactic=" << tactic << L" unit=" << +old.number << L" day=" << today
          << L" cell=" << old.x << L',' << old.y << L" terrain=" << old.terrain << L" observed=" << found;
        if (found) o << L" loss=" << (std::int64_t(old.soldiers)-soldiers) << L" morale_delta=" << (morale-old.morale);
      });
      if (success && caster_side == 0 && old.side == 1)
        battle_journal::report_exposure(cast, old.number, old.unit, old.identity, {old.x,old.y},
                                        old.soldiers, soldiers, found);
      if (success && found && !soldiers && old.soldiers && old.number > 0 && old.number <= 60)
        battle_journal::current().wiped[old.number] = cast;
    }

    if (soldiers == old.soldiers && morale == old.morale)
      continue;

    if (soldiers == 0 && old.number >= 1 && old.number <= tactic_wiped_units.size()) {
      if (tactic_wiped_session != battle_session_id) {
        tactic_wiped_units = {};
        tactic_wiped_session = battle_session_id;
      }

      tactic_wiped_units[old.number - 1] = true;
    }

    if (old.side != caster_side && soldiers < old.soldiers)
      ++enemy_hits;
    hits += L" / " + std::to_wstring(old.number) + L"(편 " + std::to_wstring(old.side) + L") " +
            std::to_wstring(old.x) + L"," + std::to_wstring(old.y) + L" 병사 " +
            std::to_wstring(old.soldiers) + L"→" + std::to_wstring(soldiers) + L" 사기 " +
            std::to_wstring(old.morale) + L"→" + std::to_wstring(morale) + (soldiers == 0 ? L" 전멸" : L"");
  }

  if (enemy_hits >= 2 && caster_number >= 1 && caster_number <= tactic_area_casters.size()) {
    if (tactic_area_session != battle_session_id) {
      tactic_area_casters = {};
      tactic_area_session = battle_session_id;
    }

    tactic_area_casters[caster_number - 1] = true;
  }

  ++tactic_log_lines;
  if (success && impact.hits >= 2 && caster_number >= 1 && caster_number <= 60)
    battle_journal::current().area[caster_number] = {caster,tactic,cast};
  if (caster_side == 0 && caster_number >= 1 && caster_number <= 60 && battle_journal::enabled()) {
    using namespace s8::battle_compare;
    const auto &h = battle_journal::current();
    auto match = ForecastMatch::unavailable;
    const int age = forecast_age(h.previous_day,today);
    AiBattlePoint from{-1, -1};
    for (const auto &old : before)
      if (old.unit == caster && old.identity == model) from = {old.x, old.y};

    const auto *reason = !h.previous_decision ? L"no_snapshot" :
                         !root || root != h.previous_root ? L"battle" : age < 0 ? L"expired" :
                         h.previous_casters[caster_number] != caster ? L"caster" :
                         !model || h.previous_models[caster_number] != model ? L"model" :
                         from.x < 0 || from.y < 0 ? L"position" : L"ok";
    if (std::wcscmp(reason,L"ok") == 0)
      match = match_cast(h.previous_casts, caster_number, tactic, tactic_log_rank, from, tactic_log_aim,
        h.previous_singles);
    constexpr const wchar_t *names[]{L"unavailable", L"tactic_missing", L"origin_missing", L"aim_missing", L"exact"};
    battle_journal::record(L"cast_check", [&](auto &o) {
      o << L" cast=" << cast << L" previous=" << h.previous_decision << L" caster=" << +caster_number
        << L" tactic=" << tactic << L" origin=" << from.x << L',' << from.y
        << L" aim=" << tactic_log_aim.x << L',' << tactic_log_aim.y << L" match="
        << (tactic==35 && (h.special_seen & (1ull<<caster_number)) &&
                            match==ForecastMatch::tactic_missing ? L"special" : names[int(match)])
        << L" day=" << today << L" previous_day=" << h.previous_day << L" age=" << age
        << L" reason=" << reason << L" hits=" << impact.hits;
    });
  }

  battle_journal::record(L"cast", [&](auto &o) {
    o << L" cast=" << cast << L" caster=" << +caster_number << L" side=" << +caster_side
      << L" tactic=" << tactic << L" success=" << success << L" hits=" << impact.hits
      << L" wiped=" << impact.wiped << L" missing=" << impact.missing << L" loss=" << impact.loss
      << L" legacy_hits=" << enemy_hits << L" complete=" << (!before.empty() && !after.empty() && !impact.missing)
      << L" limit=" << (tactic_log_lines == tactic_log_limit) << where << tactic_log_area << hits
      << tactic_log_statuses;
  });
  log_trait(L"전장 전법 " + std::to_wstring(tactic_log_number(caster)) + L"(편 " +
            std::to_wstring(reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(caster)) +
            L")" + where + L" 전법 "
            + std::to_wstring(tactic) + (enemy_hits >= 2 ? L" 범위 " + std::to_wstring(enemy_hits) + L"부대" : L"") +
            (success ? L"" : L" 실행 실패") +
            tactic_log_area + (hits.empty() ? L" / 변화 없음" : hits) + tactic_log_statuses);
}

thread_local void *ambush_forecast_caster = nullptr;
thread_local void *ambush_forecast_target = nullptr;

int resolve_status_chance(int chance, void *caster, void *target, void *tactic,
                          int status, BattleActivations *activations) {
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return chance;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(caster, unit.self) ||
      !read_battle_stat_unit(target, unit.opponent))
    return chance;

  if (tactic) {
    unit.tactic = native_field<std::uint8_t>(tactic, 8);
    unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  }

  unit.step_cost = status;
  count_battle_sides(unit.self.side, unit);
  const auto delta = dispatch_battle_stat(16, chance, unit, activations);

  return static_cast<int>(chance + std::clamp<std::int64_t>(
      delta, -static_cast<std::int64_t>(chance), 100LL - chance));
}

std::uint64_t tactic_status_chance(void *effect, void *caster, void *target, void *tactic) {
  const auto original = reinterpret_cast<decltype(&tactic_status_chance)>(tactic_status_chance_hook.original);
  const auto chance = original(effect, caster, target, tactic);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;

  // Both status activator paths check immunity before asking for the chance.
  const bool executing = resolving_tactic_status && caller == 0x1D6DFE7;
  if (!tactic || (!executing && caller != 0x1D6DD77))
    return chance;

  if (executing)
    note_tactic_status(target, native_field<std::uint8_t>(effect, 2), static_cast<int>(chance));
  return resolve_status_chance(static_cast<int>(chance), caster, target, tactic,
                               native_field<std::uint8_t>(effect, 2),
                               executing ? combat_activations : nullptr);
}

void *ambush_status(void *context, void *result, void *target, int duration, int chance) {
  const auto original = reinterpret_cast<decltype(&ambush_status)>(ambush_status_hook.original);
  // The ambush attack passes its caster in the status context and keeps the stock duration.
  if (reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x1E3C5EB)
    return original(context, result, target, duration, chance);

  constexpr std::uint8_t panic = 3;
  const auto status = native_field<std::uint8_t>(context, 8);
  auto *caster = native_field<void *>(context, 0x10);
  BattleActivations activations;
  const auto adjusted = resolve_status_chance(chance, caster, target, nullptr, status, &activations);
  auto *applied = original(context, result, target, duration, adjusted);
  const auto outcome = native_field<std::uint8_t>(result, 0);

  if (outcome == 1 || outcome == 5 || outcome == 6) {
    if (status == panic && battle_stat_watched.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
      std::unique_lock guard(dispatch_lock, std::try_to_lock);
      BattleStatUnit record{};
      if (guard && read_battle_stat_unit(caster, record.self) && read_battle_stat_unit(target, record.opponent))
        dispatch_battle_stat(40, 0, record);
    }

    activations.show();
  }

  return applied;
}

void forecast_ambush_status(void *view, void *result, void *action) {
  const auto original = reinterpret_cast<decltype(&forecast_ambush_status)>(ambush_forecast_hook.original);
  // The forecast reads the caster from the action, but the chance call only uses the target.
  auto *previous = std::exchange(ambush_forecast_caster, native_field<void *>(action, 8));
  const auto target_at_cursor = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1E24C50);
  auto *previous_target = std::exchange(ambush_forecast_target,
      native_field<std::uint8_t>(action, 0x1D8) && !native_field<std::uint8_t>(action, 0x1D9)
          ? target_at_cursor(action) : nullptr);
  original(view, result, action);
  ambush_forecast_target = previous_target;
  ambush_forecast_caster = previous;
}

int ambush_forecast_chance(void *unused, void *target) {
  const auto original = reinterpret_cast<decltype(&ambush_forecast_chance)>(ambush_forecast_chance_hook.original);
  const auto chance = original(unused, target);
  if (!ambush_forecast_caster || !battle_stat_watched.load(std::memory_order_relaxed) ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x1DF0C23)
    return chance;

  constexpr std::uint8_t confusion = 3;
  if (chance == 0) {
    // Zero can mean immunity or an eligible target whose resistance reduced the chance to zero.
    const auto settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
    const auto duration = native_field<int>(settings, 0x1B8C);
    const auto accepts_status = reinterpret_cast<bool (*)(std::uint8_t, void *, int)>(native_ui_module + 0x1E2BC20);
    if (!accepts_status(confusion, target, duration))
      return chance;
  }

  return resolve_status_chance(chance, ambush_forecast_caster, target, nullptr, confusion, nullptr);
}

enum class StatusSource { Direct, Trap, SelfTriggered, BattleEvent };

StatusSource status_source(std::uint8_t status, std::uintptr_t caller) {
  // The same stock predicate serves both forecasts and applications. Only the
  // original special-effect callers need their outer frames inspected.
  if (caller != 0x13996CC && caller != 0x1E2A13F && caller != 0x1E2B61E &&
      (caller != 0x1D6DF91 || status != 1))
    return StatusSource::Direct;

  void *frames[16];
  const auto count = CaptureStackBackTrace(0, static_cast<DWORD>(std::size(frames)), frames, nullptr);

  const auto has_frame = [&](std::uintptr_t rva) {
    return std::find(frames, frames + count, reinterpret_cast<void *>(native_ui_module + rva)) != frames + count;
  };

  if ((caller == 0x13996CC || (caller == 0x1E2A13F && has_frame(0x1399705)) ||
       (caller == 0x1E2B61E && has_frame(0x1E2A2A0) && has_frame(0x1399705))) &&
      (has_frame(0x1399E7D) || has_frame(0x1399F5B)))
    return StatusSource::SelfTriggered;
  if (status == 1 && has_frame(0x1D6E1D3) && has_frame(0x1466ABA) &&
      (caller == 0x1D6DF91 || (caller == 0x1E2B61E && has_frame(0x1D6E12D))))
    return StatusSource::Trap;
  if (status == 3 && caller == 0x1E2B61E && has_frame(0x1E25865))
    return StatusSource::BattleEvent;

  return StatusSource::Direct;
}

bool block_status(std::uint8_t status, void *recipient, void *caster, std::uintptr_t caller) {
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return false;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(recipient, unit.self))
    return false;

  read_battle_stat_unit(caster, unit.opponent);
  unit.step_cost = static_cast<int>(status_source(status, caller));
  count_battle_sides(unit.self.side, unit);
  const bool applying = caller == 0x1D6DF91 || caller == 0x1E2B61E ||
                        caller == 0x1E2A13F || caller == 0x13996CC || caller == 0x1D68944;

  return dispatch_battle_stat(20, status, unit, applying ? combat_activations : nullptr) > 0;
}

bool check_status_eligibility(std::uint8_t status, void *recipient, unsigned duration) {
  const auto original = reinterpret_cast<decltype(&check_status_eligibility)>(status_eligibility_hook.original);
  return original(status, recipient, duration) &&
         !block_status(status, recipient, nullptr,
           reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module);
}

void *find_status_to_extend(void *statuses, void *request) {
  const auto original = reinterpret_cast<decltype(&find_status_to_extend)>(status_extension_hook.original);
  auto *status = original(statuses, request);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  if (!status || caller != 0x1D68944)
    return status;

  const auto kind = native_field<std::uint8_t>(request, 0);
  if (kind >= 6 && kind <= 8 &&
      block_status(kind - 5, native_field<void *>(request, 0x10), native_field<void *>(request, 8), caller))
    return nullptr;

  return status;
}

ui_detail::Hook action_completed_hook{}, next_action_state_hook{}, command_auto_wait_hook{};

// Only the active unit has a native command group. Keep the allowance until
// that unit finishes its turn, even after the second command has been started.
struct RepeatAttack {
  void *group = nullptr;
  bool pending = false;
  BattleActivations activations;
};

RepeatAttack repeat_attack;

void clear_repeat_attack() {
  repeat_attack = {};
}

void *active_command_group(void *root) {
  auto *services = native_field<void *>(root, 0x50);
  return native_field<void *>(native_field<void *>(services, 0x108), 0x58);
}

void complete_battle_action(void *group, void *action) {
  const auto original = reinterpret_cast<decltype(&complete_battle_action)>(action_completed_hook.original);
  const bool attack = action == static_cast<std::byte *>(group) + 0x290 &&
                      native_field<int>(action, 0x38) == 17;
  original(group, action);
  if (!attack || repeat_attack.group == group || native_field<std::uint8_t>(action, 0x18) ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return;

  auto *caster = native_field<void *>(action, 8);
  auto *model = native_field<void *>(caster, 8);
  auto **battle = native_field<void **>(model, 0x10);
  if (active_command_group(*battle) != group)
    return;

  BattleStatUnit unit{};
  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard || !read_battle_stat_unit(caster, unit.self))
    return;

  if (auto **entry = native_field<void **>(action, 0x1B8)) {
    unit.tactic = native_field<std::uint8_t>(*entry, 8);
    unit.tactic_kind = native_field<std::uint8_t>(*entry, 0xC);
  }

  count_battle_sides(unit.self.side, unit);
  auto *move = static_cast<std::byte *>(group) + 0x20;
  const int budget = reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E25FE0)(move)
                         ? reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E25D80)(move)
                         : 0;
  if (dispatch_battle_stat(15, budget, unit, &repeat_attack.activations) > 0) {
    repeat_attack.group = group;
    repeat_attack.pending = true;
  }
}

std::uint8_t next_battle_action_state(void **battle) {
  const auto original = reinterpret_cast<decltype(&next_battle_action_state)>(next_action_state_hook.original);
  const auto next = original(battle);
  if (!repeat_attack.pending ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x1D82587)
    return next;

  repeat_attack.pending = false;
  auto activations = std::move(repeat_attack.activations);
  auto *group = active_command_group(*battle);
  if ((next != 8 && next != 9) || group != repeat_attack.group)
    return next;

  // The attack state has consumed phase 17. Reopen its slot alone. The move
  // slot retains its post-action flag, March budget, path and movement count.
  auto *action = static_cast<std::byte *>(group) + 0x290;
  native_field<std::uint8_t>(action, 0x19) = 0;
  native_field<void *>(action, 0x20) = nullptr;
  native_field<void *>(action, 0x28) = nullptr;
  native_field<std::uint64_t>(action, 0x30) = 0x8000000080000000ull;
  native_field<int>(action, 0x38) = 0;
  native_field<void *>(action, 0x1B8) = nullptr;
  native_field<std::uint16_t>(action, 0x1D8) = 0;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1E21050)(action);
  activations.show();

  return next;
}

bool battle_command_auto_wait(void *state) {
  const auto original = reinterpret_cast<decltype(&battle_command_auto_wait)>(command_auto_wait_hook.original);
  if (repeat_attack.group) {
    auto *root = *native_field<void **>(state, 0x18);
    auto *group = active_command_group(root);

    // An empty March range normally auto-waits. Keep the command open while
    // the extra attack is available; the player can still choose to wait.
    if (group == repeat_attack.group && !native_field<std::uint8_t>(group, 0x2A9) &&
        !native_field<std::uint8_t>(root, 0x180D4))
      return true;
  }

  return original(state);
}

ui_detail::Hook normal_attack_hook{}, burn_unit_hook{};
ui_detail::Hook normal_attack_range_hook{}, normal_attack_context_hook{};
thread_local void *normal_attack_execution = nullptr;
thread_local void *normal_attack_preview = nullptr;
ui_detail::Hook normal_attack_preview_hook{};

void *preview_normal_attack(void *result, void *action) {
  const auto original = reinterpret_cast<decltype(&preview_normal_attack)>(normal_attack_preview_hook.original);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  auto *previous = std::exchange(normal_attack_preview, caller == 0x1E1A3B3 ? action : nullptr);
  auto *output = original(result, action);
  normal_attack_preview = previous;

  return output;
}

bool is_active_battle_unit(void *unit) {
  if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188)
    return false;

  auto *model = static_cast<std::byte *>(native_field<void *>(unit, 8));
  if (!model)
    return false;

  auto **owner = native_field<void **>(model, 0x10);
  auto *root = owner ? *owner : nullptr;
  if (!root)
    return false;

  auto *phase = native_field<void *>(root, 0x88);
  if (!phase || native_field<void **>(phase, 0x18) != owner)
    return false;

  // Unit turn begin, act, player and automatic command, attack, move, tactic, end, pause.
  switch (native_field<std::uintptr_t>(phase, 0) - native_ui_module) {
  case 0x2707758: case 0x27079A0: case 0x27076B0: case 0x2707B20:
  case 0x2707820: case 0x2707680: case 0x27076F8: case 0x2707728: case 0x2707910:
    break;
  default:
    return false;
  }

  auto *services = native_field<void *>(root, 0x50);
  auto *collection = services ? native_field<void *>(services, 0x108) : nullptr;
  return collection && native_field<void **>(collection, 8) == owner &&
         native_field<void *>(collection, 0x50) == unit;
}

int normal_attack_range_for(void *unit, int range, void *target = nullptr) {
  if (range != 1 || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching ||
      !is_active_battle_unit(unit))
    return range;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit record{};
  if (!guard || !read_battle_stat_unit(unit, record.self))
    return range;

  BattleActivations *activations = nullptr;
  if (target && read_battle_stat_unit(target, record.opponent)) {
    auto *model = native_field<std::byte *>(unit, 8);
    auto *target_model = static_cast<std::byte *>(native_field<void *>(target, 8));
    const auto distance = reinterpret_cast<int (*)(void *, void *)>(native_ui_module + 0x1D784F0);
    if (distance(model + 0x48, target_model + 0x48) > range)
      activations = combat_activations;
  }

  count_battle_sides(record.self.side, record);
  return dispatch_battle_stat(19, range, record, activations) > 0 ? 2 : range;
}

// 원작은 사거리 코드 0과 1만 해석한다. 유효한 병종의 확장 코드만 3·4칸으로 보완한다.
int soldier_attack_distance(void *unit, std::uint8_t variant, int original) {
  if (!unit || (standalone_soldiers ? original != 0 : original <= 0 || original >= 4))
    return original;

  const auto methods = *static_cast<void ***>(unit);
  auto *type = reinterpret_cast<void *(*)(void *, std::uint8_t)>(methods[0x28 / 8])(unit, variant);
  if (!type)
    return original;

  // 통합치트 1.17 편집기는 3칸까지다. 원본 표를 바꾸지 않고 풍운의 명시적 4칸만 반영한다.
  if (!standalone_soldiers) {
    static const auto four_tiles = [] {
      std::array<bool, 256> enabled{};
      for (const auto &change : soldier_settings().changes)
        if (change.range == 3) enabled[change.id] = true;
      return enabled;
    }();
    return four_tiles[native_field<std::uint8_t>(type, 8)] ? 4 : original;
  }

  const auto code = native_field<std::uint8_t>(type, 0x14);
  if (code != 2 && code != 3)
    return 0;

  const auto valid = (*static_cast<void ***>(type))[0x48 / 8];
  return reinterpret_cast<bool (*)(void *)>(valid)(type) ? code + 1 : 0;
}

int normal_attack_range(void *unit, std::uint8_t variant) {
  const auto original = reinterpret_cast<decltype(&normal_attack_range)>(normal_attack_range_hook.original);
  const auto range = soldier_attack_distance(unit, variant, original(unit, variant));
  auto *action = normal_attack_execution;
  auto *target = action && native_field<void *>(action, 8) == unit &&
                         reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x1E24196
                     ? native_field<void *>(action, 0x20) : nullptr;

  return normal_attack_range_for(unit, range, target);
}

void *normal_attack_context(void *result, void *action, void *target) {
  const auto original = reinterpret_cast<decltype(&normal_attack_context)>(normal_attack_context_hook.original);
  auto *out = original(result, action, target);

  // This constructor inlines both troop classifications instead of using 1E25D00.
  auto *unit = native_field<void *>(out, 0x20);
  for (std::uint8_t variant = 0; variant < 2; ++variant) {
    auto &distance = native_field<int>(out, 0x3C + 4 * variant);
    distance = soldier_attack_distance(unit, variant, distance);
  }

  if (native_field<int>(out, 0x3C) == 1 || native_field<int>(out, 0x40) == 1) {
    if (normal_attack_range_for(unit, 1) == 2) {
      for (const auto offset : {0x3C, 0x40})
        if (native_field<int>(out, offset) == 1)
          native_field<int>(out, offset) = 2;
    }
  }

  return out;
}

thread_local BattleStatUnit *normal_attack_commit = nullptr;
thread_local std::vector<BattleStatUnit> *defense_commits = nullptr;

// Observe only the committed normal attack state, never the preview or
// an AI damage estimate. A removed/reused target is not a confirmed kill.
void observe_normal_attack(void *actor, void *target, bool success, bool committed,
                           const std::vector<TacticLogUnit> &before) {
  const auto find = [](const auto &units, void *object) -> const TacticLogUnit * {
    for (const auto &u : units)
      if (u.unit == object && u.identity) return &u;
    return nullptr;
  };

  const auto *source = find(before,actor), *old = find(before,target);
  if (!source || !old || source->side == old->side) return;

  const auto after = tactic_log_snapshot(actor);
  const auto *now = find(after,target);
  const bool observed = now && now->identity == old->identity && now->number == old->number && now->side == old->side;
  battle_journal::record(L"normal_attack",[&](auto &o){
    o << L" unit=" << +source->number << L" enemy=" << +old->number << L" success=" << success
      << L" committed=" << committed << L" pos=" << source->x << L',' << source->y
      << L" target=" << old->x << L',' << old->y << L" before=" << old->soldiers << L" observed=" << observed;
    if (observed)
      o << L" after=" << now->soldiers << L" loss=" << (old->soldiers - std::min(old->soldiers,now->soldiers));
  });
}

bool execute_normal_attack(void *state) {
  const auto original = reinterpret_cast<decltype(&execute_normal_attack)>(normal_attack_hook.original);
  if (native_field<int>(state, 0x38) != 4 || !battle_stat_watched.load(std::memory_order_relaxed))
    return original(state);

  BattleActivations activations;
  const auto previous = std::exchange(combat_activations, &activations);
  auto *previous_attack = std::exchange(normal_attack_execution, native_field<void *>(state, 0x1B8) ? nullptr : state);
  BattleStatUnit committed{};
  void *actor = normal_attack_execution && battle_journal::enabled() ? native_field<void *>(state,8) : nullptr;
  void *victim = actor ? native_field<void *>(state,0x20) : nullptr;
  const auto before = victim && native_field<std::uintptr_t>(actor,0) == native_ui_module + 0x2718188
                        ? tactic_log_snapshot(actor) : std::vector<TacticLogUnit>{};
  auto *previous_commit = std::exchange(normal_attack_commit, normal_attack_execution ? &committed : nullptr);
  std::vector<BattleStatUnit> defenses;
  auto *previous_defenses = std::exchange(defense_commits, normal_attack_execution ? &defenses : nullptr);
  const bool success = original(state);
  defense_commits = previous_defenses;
  normal_attack_commit = previous_commit;
  normal_attack_execution = previous_attack;
  combat_activations = previous;
  if (!before.empty()) observe_normal_attack(actor,victim,success,committed.self.present,before);

  if (success) {
    if (committed.self.present) {
      std::unique_lock guard(dispatch_lock, std::try_to_lock);
      if (guard) {
        dispatch_battle_stat(36, 0, committed);
        for (const auto &defense : defenses)
          dispatch_battle_stat(38, 0, defense);
      }
    }

    activations.show();
  }

  return success;
}

std::uint64_t apply_unit_burn(void *context, void *unit) {
  const auto original = reinterpret_cast<decltype(&apply_unit_burn)>(burn_unit_hook.original);
  // PK calls this at burn resolution. A movement query never incurs damage.
  const auto apply = [&]() {
    if (!battle_stat_watched.load(std::memory_order_relaxed)) return original(context,unit);

    BattleActivations activations;
    const auto previous = std::exchange(burn_activations,&activations);
    const auto result = original(context,unit);
    burn_activations = previous;
    activations.show();

    return result;
  };

  if (!battle_journal::enabled() || !unit || native_field<std::uintptr_t>(unit,0)!=native_ui_module+0x2718188)
    return apply();

  auto *model = native_field<std::byte *>(unit,8);
  auto *tile = model ? native_field<void *>(model,0x40) : nullptr;
  if (!tile || native_field<void *>(tile,0x18)!=unit) return apply();

  const bool raw = native_field<std::uint8_t>(tile,0x38)!=0;
  const bool status = reinterpret_cast<bool (*)(void *,std::uint8_t)>(native_ui_module+0x1E27D60)(model+0x228,4);
  if (!raw && !status) return apply();

  const int terrain = battle_log_terrain(tile);
  const bool water = terrain==11 || terrain==12;
  auto *owner = native_field<void *>(model,0x10);
  auto *root = owner ? native_field<void *>(owner,0) : nullptr;
  const int day = root ? native_field<int>(root,0x28) : -1;
  auto *collection = battle_log_collection(unit);
  const auto before = battle_log_units(collection);
  const auto result = apply();

  // Reacquire through the collection. The original may have removed the unit.
  const auto after = battle_log_units(collection);
  for (const auto &u:before) if (u.unit==unit && u.identity==model) {
    const auto now=std::ranges::find_if(after,[&](const auto &v){
      return v.unit==unit && v.identity==model && v.number==u.number && v.side==u.side;
    });
    battle_journal::record(L"burn_tick",[&](auto &o){
      o << L" day=" << day << L" unit=" << +u.number << L" side=" << +u.side << L" cell=" << u.x << L',' << u.y
        << L" terrain=" << terrain << L" raw_tile=" << raw << L" ground=" << (raw && terrain>0 && !water)
        << L" unit_fire=" << status << L" ship=" << (water && status) << L" before=" << u.soldiers
        << L" observed=" << (now!=after.end());
      if (now!=after.end()) o << L" after=" << now->soldiers << L" loss=" << (std::int64_t(u.soldiers)-now->soldiers)
                              << L" morale_delta=" << (now->morale-u.morale);
    });
    break;
  }

  return result;
}

std::uint64_t battle_stat(void **context, int kind, void *target, char base_only, std::uint8_t flag) {
  using Original = std::uint64_t (*)(void **, int, void *, char, std::uint8_t);
  const auto result = reinterpret_cast<Original>(battle_stat_hook.original)(context, kind, target, base_only, flag);
  if (base_only || (kind != 7 && kind != 8) || !context || !battle_stat_watched.load(std::memory_order_relaxed) ||
      battle_stat_dispatching)
    return result;

  void *self = *context;
  void *opponent = nullptr;
  if (target && read_native<std::uint8_t>(target).value_or(0) == 1) {
    void *hit = read_native<void *>(static_cast<std::byte *>(target) + 8).value_or(nullptr);
    if (kind == 7) {
      opponent = hit;
      battle_stat_last_attacker = self;
      battle_stat_last_defender = hit;
    } else if (hit == self && battle_stat_last_defender == self) {
      opponent = battle_stat_last_attacker;
    }
  }

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return result;

  // The strategy map's battles (computed without a battlefield) use MapWarUnit, whose model keeps its
  // officers at + 0x40 and its soldiers at + 0x30. Those ask as kinds 42 and 43, with the unit alone:
  // handlers written for the battlefield (terrain, opponent, neighbours) never see them as Attack or Defense.
  // Troop and side come from the same table slots WarUnit answers in read_battle_stat_unit (+F8, +28, +78).
  if (read_native<std::uintptr_t>(self).value_or(0) == native_ui_module + 0x25AE958) {
    auto *map_model = read_native<std::byte *>(static_cast<std::byte *>(self) + 8).value_or(nullptr);
    if (!map_model)
      return result;

    BattleStatUnit map_unit{};
    for (unsigned member = 0; member < 3; ++member)
      read_battle_stat_officer(read_native<void *>(map_model + 0x40 + member * sizeof(void *)).value_or(nullptr),
                               map_unit.self, member);
    map_unit.self.record.soldiers = read_native<std::uint16_t>(map_model + 0x30).value_or(0);
    const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x13A0130)(self);
    if (auto *troop = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x13A0380)(self, variant))
      map_unit.self.troop = read_native<std::uint8_t>(static_cast<std::byte *>(troop) + 8).value_or(0);
    map_unit.self.side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x13A0200)(self);
    map_unit.self.present = 1;

    const auto map_amount = static_cast<std::int32_t>(result);
    const auto map_adjusted = std::clamp<std::int64_t>(
        map_amount + dispatch_battle_stat(kind == 7 ? 42 : 43, map_amount, map_unit), 0, 0x7FFFFFFF);
    return (result & ~std::uint64_t{0xFFFFFFFF}) | static_cast<std::uint32_t>(map_adjusted);
  }

  BattleStatUnit unit{};
  if (!read_battle_stat_unit(self, unit.self))
    return result;

  if (opponent && opponent != self)
    read_battle_stat_unit(opponent, unit.opponent);
  std::array<void *, 60> living;
  count_battle_sides(unit.self.side, unit, living);
  if (target) {
    if (auto *tactic = read_native<void *>(static_cast<std::byte *>(target) + 0x28).value_or(nullptr)) {
      unit.tactic = read_native<std::uint8_t>(static_cast<std::byte *>(tactic) + 8).value_or(0);
      unit.tactic_kind = read_native<std::uint8_t>(static_cast<std::byte *>(tactic) + 0xC).value_or(0);
    }
  }

  auto *action = normal_attack_execution ? normal_attack_execution : normal_attack_preview;
  if (kind == 7 && unit.tactic == 0 && unit.opponent.present) {
    const bool ambush_action = action && native_field<void *>(action, 8) == self &&
        native_field<void *>(action, 0x20) == opponent &&
        native_field<std::uint8_t>(action, 0x1D8) && !native_field<std::uint8_t>(action, 0x1D9);
    const bool ambush_forecast = !normal_attack_execution &&
        ambush_forecast_caster == self && ambush_forecast_target == opponent;
    unit.self.reserved[1] = ambush_action || ambush_forecast;
  }

  if (normal_attack_commit && kind == 7 && unit.tactic == 0 && unit.opponent.present &&
      !normal_attack_commit->self.present)
    *normal_attack_commit = unit;
  if (defense_commits && kind == 8 &&
      std::none_of(defense_commits->begin(), defense_commits->end(), [&](const auto &prior) {
        return prior.self.record.officers[0] == unit.self.record.officers[0];
      }))
    defense_commits->push_back(unit);

  const auto amount = static_cast<std::int32_t>(result);
  auto delta = dispatch_battle_stat(kind == 7 ? 0 : 1, amount, unit,
                                    unit.opponent.present ? combat_activations : nullptr);
  auto *model = native_field<std::byte *>(self, 8);
  const auto distance = reinterpret_cast<int (*)(void *, void *)>(native_ui_module + 0x1D784F0);
  std::int64_t strongest_nearby[2][255]{};

  for (auto *source : std::span(living).first(unit.allies + unit.enemies)) {
    if (source == self)
      continue;

    auto *source_model = native_field<std::byte *>(source, 8);
    if (!source_model || distance(model + 0x48, source_model + 0x48) != 1)
      continue;

    BattleStatUnit nearby = unit;
    if (!read_battle_stat_unit(source, nearby.self))
      continue;

    nearby.opponent = unit.self;
    const bool enemy = nearby.self.side != unit.self.side;
    if (enemy)
      std::swap(nearby.allies, nearby.enemies);
    std::uint16_t evaluated[9]{};
    auto *end = evaluated;

    for (const auto &member : nearby.self.record.personalities) {
      for (const auto trait : member) {
        if (!trait || trait >= std::size(strongest_nearby[0]) ||
            std::find(evaluated, end, trait) != end)
          continue;

        *end++ = trait;
        nearby.step_cost = trait;
        const auto adjustment = dispatch_battle_stat(kind == 7 ? 26 : 27, amount, nearby);
        auto &strongest = strongest_nearby[enemy][trait];

        const auto magnitude = [](std::int64_t value) {
          return value < 0 ? 0 - static_cast<std::uint64_t>(value) : static_cast<std::uint64_t>(value);
        };

        if (magnitude(adjustment) > magnitude(strongest))
          strongest = adjustment;
      }
    }
  }

  for (const auto &side : strongest_nearby)
    for (const auto adjustment : side)
      delta += adjustment;
  const auto adjusted = std::clamp<std::int64_t>(static_cast<std::int64_t>(amount) + delta, 0, 0x7FFFFFFF);
  return (result & ~std::uint64_t{0xFFFFFFFF}) | static_cast<std::uint32_t>(adjusted);
}

// Move range. 1D789B0 starts the pathfinder for a request: +20 the movement budget (60 for
// every troop in a battle, measured 2026-11-09; 0xFFFE for the AI's unbounded searches),
// +28 the unit. Troops differ only by what each tile costs them. The event BattleStatRequested
// goes out with owner 2 and the budget; the change is applied to this call only, and the
// request is restored after, because the caller may hand the same request in again.
ui_detail::Hook move_budget_hook{}, move_cost_hook{};

struct MoveCostQuery {
  void *actor;

  struct Cost {
    std::uint32_t base = 0xFF;
    std::uint32_t adjusted = 0;
  };

  std::array<Cost, 18> terrain{};
};

thread_local MoveCostQuery *move_cost_query = nullptr;

std::uint32_t battle_move_cost(void *actor, void *cell, std::uint32_t cost) {
  const auto original = reinterpret_cast<decltype(&battle_move_cost)>(move_cost_hook.original);
  if (cost >= 0xFF || !cell || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return original(actor, cell, cost);

  auto *terrain = native_field<void *>(cell, 0x10);
  if (!terrain)
    return original(actor, cell, cost);

  const auto destination = native_field<std::uint8_t>(terrain, 8);
  if (destination < 1 || destination > 17 || (0xFF02u & (1u << destination)) ||
      !is_active_battle_unit(actor))
    return original(actor, cell, cost);

  auto *cached = move_cost_query && move_cost_query->actor == actor
                   ? &move_cost_query->terrain[destination] : nullptr;
  if (cached && cached->base == cost)
    return original(actor, cell, cached->adjusted);

  const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A650)(actor);
  auto *troop = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x1E3A8E0)(actor, variant);
  if (troop) {
    const auto plain = native_field<std::uint8_t>(troop, 0x18);
    if (plain != 0xFF) {
      std::unique_lock guard(dispatch_lock, std::try_to_lock);
      BattleStatUnit unit{};
      if (guard && read_battle_stat_unit(actor, unit.self)) {
        unit.tactic = destination;
        unit.step_cost = plain;
        const auto delta = dispatch_battle_stat(24, static_cast<int>(cost), unit);
        const auto adjusted = static_cast<std::uint32_t>(cost + std::clamp<std::int64_t>(
            delta, -static_cast<std::int64_t>(cost), 0xFE - static_cast<std::int64_t>(cost)));
        if (cached)
          *cached = {cost, adjusted};
        cost = adjusted;
      }
    }
  }

  return original(actor, cell, cost);
}

std::uint64_t move_budget(void *finder, std::uint32_t *request, void *a3, void *a4) {
  using Original = std::uint64_t (*)(void *, std::uint32_t *, void *, void *);
  const auto original = reinterpret_cast<Original>(move_budget_hook.original);
  if (!request || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return original(finder, request, a3, a4);

  const auto budget = request[8];
  void *unit = *reinterpret_cast<void **>(request + 10);
  if (budget >= 0xFFFE)
    return original(finder, request, a3, a4);

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit record{};
  if (!guard || !read_battle_stat_unit(unit, record.self))
    return original(finder, request, a3, a4);

  count_battle_sides(record.self.side, record);
  const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A650)(unit);
  if (auto *troop =
      reinterpret_cast<std::byte *(*)(void *, std::uint8_t)>(native_ui_module + 0x1E3A8E0)(unit, variant)) {
    const auto cost = native_field<std::uint8_t>(troop, 0x16 + 2);
    record.step_cost = cost == 0xFF ? 0 : cost;
  }

  const auto delta = dispatch_battle_stat(2, static_cast<int>(budget), record);
  guard.unlock();
  request[8] = static_cast<std::uint32_t>(std::clamp<std::int64_t>(budget + delta, 0, 0xFFFD));
  MoveCostQuery query{unit};
  auto *previous = std::exchange(move_cost_query, &query);
  const auto result = original(finder, request, a3, a4);
  move_cost_query = previous;
  request[8] = budget;

  return result;
}

template <int kind>
int adjust_burn_loss(void *unit, int damage) noexcept {
  if (damage <= 0 || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return damage;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit record{};
  if (!guard || !read_battle_stat_unit(unit, record.self))
    return damage;

  count_battle_sides(record.self.side, record);

  const auto delta = dispatch_battle_stat(kind, damage, record, burn_activations);
  return static_cast<int>(std::clamp<std::int64_t>(damage + delta, 0, INT32_MAX));
}

void *apply_trap_morale(void *context, void *result, void *target, int amount);

// 불 사기 자리(1E495F3)는 이 함수로 돌려져 있다. 사기 함수 입구에 훅이 없으니 사기 감소 사건이 빠지지 않게
// 다른 호출 자리와 같은 apply_trap_morale 을 거쳐 원본으로 간다.
void *apply_burn_morale(void *context, void *result, void *unit, int change) {
  const auto original = &apply_trap_morale;
  if (change < 0) {
    change = -adjust_burn_loss<7>(unit, -change);
    if (change == 0)
      return result;
  }

  return original(context, result, unit, change);
}

// Behind the overlay cheat's 「추가 기재」: it rewrites the burn call at 1E493B2 and comes
// back to 1E493B7 with its own loss in r14d. The loss is only used after this point, so it
// is adjusted here; the two game instructions it replaces run at the end of the stub.
void install_burn_after_cheat(std::uintptr_t module) {
  const auto at = module + 0x1E493B7;
  constexpr std::uint8_t expected[]{0x44, 0x0F, 0xB6, 0xE0, 0x48, 0x8B, 0x33}; // movzx r12d, al; mov rsi, [rbx]

  std::uint8_t code[]{
      0x50,                                           // push rax (the call's result)
      0x48, 0x83, 0xEC, 0x28,                         // sub rsp, 28h
      0x48, 0x8B, 0xCF,                               // mov rcx, rdi
      0x41, 0x8B, 0xD6,                               // mov edx, r14d
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, adjust_burn_loss<3>
      0xFF, 0xD0,                                     // call rax
      0x44, 0x8B, 0xF0,                               // mov r14d, eax
      0x48, 0x83, 0xC4, 0x28,                         // add rsp, 28h
      0x58,                                           // pop rax
      0x44, 0x0F, 0xB6, 0xE0,                         // movzx r12d, al
      0x48, 0x8B, 0x33,                               // mov rsi, [rbx]
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] 1E493BE
  };

  const auto callback = reinterpret_cast<std::uintptr_t>(&adjust_burn_loss<3>);
  const std::uint64_t back = module + 0x1E493BE;
  std::memcpy(code + 13, &callback, 8);
  std::memcpy(code + sizeof(code) - 8, &back, 8);
  const auto stub = s8::platform::windows::allocate_code_near(at, sizeof(code));

  if (!stub) {
    log_trait(L"염상 병력: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));
  log_trait(patch_jump(at, expected, stub) ? L"염상 병력: 통합 치트 뒤에 연결" : L"염상 병력: 통합 치트 뒤 연결 실패");
}

void install_burn_loss_sites(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  // The burn roll has ended. RCX/RDI is the unit and R14D is the rolled loss.
  // Replace this call alone, before both the lethal-hit check and troop subtraction.
  const auto soldiers_site = module + 0x1E493B2;
  const auto morale_site = module + 0x1E495F3;
  const auto original = module + 0x1E42540;
  constexpr std::uint8_t soldiers_expected[]{0xE8, 0x89, 0x91, 0xFF, 0xFF};
  constexpr std::uint8_t morale_expected[]{0xE8, 0x28, 0x9A, 0xFF, 0xFF};

  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x28,                         // sub rsp, 28h
      0x41, 0x8B, 0xD6,                               // mov edx, r14d
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, adjust_burn_loss<3>
      0xFF, 0xD0,                                     // call rax
      0x44, 0x8B, 0xF0,                               // mov r14d, eax
      0x48, 0x8B, 0xCF,                               // mov rcx, rdi
      0x48, 0x83, 0xC4, 0x28,                         // add rsp, 28h
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 // jmp [rip] to the original call target
  };

  std::uint8_t morale_code[]{0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  const auto callback = reinterpret_cast<std::uintptr_t>(&adjust_burn_loss<3>);
  const auto morale_callback = reinterpret_cast<std::uintptr_t>(&apply_burn_morale);
  const auto stub = pw::allocate_code_near(soldiers_site, sizeof(code) + sizeof(morale_code));

  if (!stub) {
    log_trait(L"염상 피해 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(code + 9, &callback, sizeof(callback));
  std::memcpy(code + sizeof(code) - sizeof(original), &original, sizeof(original));
  std::memcpy(morale_code + 6, &morale_callback, sizeof(morale_callback));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  std::memcpy(reinterpret_cast<void *>(stub + sizeof(code)), morale_code, sizeof(morale_code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code) + sizeof(morale_code));

  std::uint8_t soldiers_call[]{0xE8, 0, 0, 0, 0}, morale_call[]{0xE8, 0, 0, 0, 0};
  const auto soldiers_relative = static_cast<std::int32_t>(stub - (soldiers_site + sizeof(soldiers_call)));
  const auto morale_relative = static_cast<std::int32_t>(stub + sizeof(code) - (morale_site + sizeof(morale_call)));
  std::memcpy(soldiers_call + 1, &soldiers_relative, sizeof(soldiers_relative));
  std::memcpy(morale_call + 1, &morale_relative, sizeof(morale_relative));

  const pw::CodePatch patches[]{
      {morale_site, std::as_bytes(std::span(morale_expected)), std::as_bytes(std::span(morale_call))},
      {soldiers_site, std::as_bytes(std::span(soldiers_expected)), std::as_bytes(std::span(soldiers_call))},
  };

  // The soldiers call is one of the cheat's 「추가 기재」 sites; with the cheat loaded it keeps it.
  const bool cheat = overlay_cheat_present();
  const auto result = pw::commit_code_patches(std::span(patches, cheat ? 1 : 2));
  if (cheat)
    install_burn_after_cheat(module);
  if (pw::code_patch_succeeded(result)) {
    log_trait(cheat ? L"염상 피해 연결 완료(병력 자리는 통합 치트에 양보)" : L"염상 피해 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"염상 피해 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

// PK builds a 12-byte sort record per unit. hid.dll inspects the call,
// byte store and byte load directly, independently of cheat_save_original.
// Leave all three intact. Its full-width variant uses the same scratch
// slot and returns with EAX unchanged. Never add the upper bytes twice.
constexpr std::uint8_t initiative_byte_load[]{0x41,0x0F,0xB6,0x46,0xFF};
constexpr std::uint8_t initiative_full_load[]{0x41,0x8B,0x46,0xF7,0x90};

struct InitiativeSample {
  void *actor{};
  int leadership{}, partial{}, restore{};
  const wchar_t *mode{};
};

thread_local InitiativeSample initiative_sample{};

int initiative_partial(void *actor, int partial, int leadership) {
  const auto *load = reinterpret_cast<const void *>(native_ui_module + 0x1E20648);
  const bool byte = !std::memcmp(load, initiative_byte_load, sizeof(initiative_byte_load));
  const bool full = !std::memcmp(load, initiative_full_load, sizeof(initiative_full_load));
  const int restore = byte ? leadership - static_cast<std::uint8_t>(leadership) : 0;
  initiative_sample = {actor, leadership, partial, restore, byte ? L"manager" : full ? L"external" : L"unknown"};

  return static_cast<int>(static_cast<unsigned>(partial) + static_cast<unsigned>(restore));
}

int adjust_battle_initiative(void *actor, int score) {
  const auto sample = std::exchange(initiative_sample, InitiativeSample{});
  int result = score;
  if (battle_stat_watched.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
    std::unique_lock guard(dispatch_lock, std::try_to_lock);
    BattleStatUnit unit{};
    if (guard && read_battle_stat_unit(actor, unit.self))
      result = static_cast<int>(score + std::clamp<std::int64_t>(dispatch_battle_stat(22, score, unit),
          static_cast<std::int64_t>(INT32_MIN) - score, static_cast<std::int64_t>(INT32_MAX) - score));
  }

  if (battle_journal::enabled() && actor && native_field<std::uintptr_t>(actor, 0) == native_ui_module + 0x2718188)
    battle_journal::record(L"initiative", [&](auto &o) {
      o << L" unit=" << +tactic_log_number(actor) << L" mode=" << (sample.actor == actor ? sample.mode : L"unobserved");
      if (sample.actor == actor)
        o << L" leadership=" << sample.leadership << L" partial=" << sample.partial << L" restore=" << sample.restore;
      o << L" score=" << score << L" final=" << result;
    });
  return result;
}

game::NativePatchGroup full_leadership_patch{};
ULONGLONG full_leadership_retry_after = 0;

void install_full_leadership_initiative(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  auto &patch = full_leadership_patch;
  if (patch.applied || patch.uncertain || GetTickCount64() < full_leadership_retry_after) return;

  // Do not assume a foreign save stub preserves EAX. The original or
  // hid's known full-width load is required before taking these sites.
  const auto save = module + 0x1E205FE, sum = module + 0x1E20639;
  constexpr std::uint8_t store[]{0x41,0x88,0x46,0xFF,0x48,0x8B,0xCF};
  constexpr std::uint8_t original_save[]{0x48,0x8B,0x1F,0xFF,0x93,0xF8,0,0,0};
  constexpr std::uint8_t original_sum[]{0x41,0x0F,0xB6,0x16,0x48,0x8B,0xCF,0x66,0x41,0x89,0x46,0xFB,0x98,0x03,0xD0};
  const auto *load = reinterpret_cast<const void *>(module + 0x1E20648);

  if (std::memcmp(load, initiative_full_load, 5) &&
      (std::memcmp(load, initiative_byte_load, 5) ||
       std::memcmp(reinterpret_cast<const void *>(module + 0x1E205F7), store, sizeof(store)))) {
    if (!full_leadership_retry_after) log_trait(L"선공 통솔 보정 보류 (알 수 없는 저장·읽기 경로)");
    full_leadership_retry_after = GetTickCount64() + 1000;
    return;
  }

  if (!patch.count) {
    // Both sites are inside the existing aligned frame with shadow space.
    // At save, preserve EAX before the vcall. At sum, pass the original
    // partial sum and full leadership to the helper, then let PK add EAX.
    std::uint8_t capture[]{
      0x41,0x89,0x46,0xF7,                         // mov [r14-9], eax
      0x48,0x8B,0x1F,0xFF,0x93,0xF8,0,0,0,          // mov rbx,[rdi] / call [rbx+F8]
      0xFF,0x25,0,0,0,0, 0,0,0,0,0,0,0,0
    };

    std::uint8_t combine[]{
      0x41,0x0F,0xB6,0x16,0x48,0x8B,0xCF,0x66,0x41,0x89,0x46,0xFB,0x98,0x03,0xD0,
      0x45,0x8B,0x46,0xF7,                        // mov r8d,[r14-9]
      0x48,0xB8, 0,0,0,0,0,0,0,0, 0xFF,0xD0,       // call initiative_partial
      0x8B,0xD0,0x48,0x8B,0xCF,                    // mov edx,eax / mov rcx,rdi
      0xFF,0x25,0,0,0,0, 0,0,0,0,0,0,0,0
    };

    const auto callback = reinterpret_cast<std::uintptr_t>(&initiative_partial);
    const auto saved = save + sizeof(original_save), combined = sum + sizeof(original_sum);
    std::memcpy(capture + sizeof(capture)-8, &saved, 8);
    std::memcpy(combine + sizeof(original_sum)+6, &callback, 8);
    std::memcpy(combine + sizeof(combine)-8, &combined, 8);
    const auto stub = pw::allocate_code_near(save, sizeof(capture) + sizeof(combine));
    game::NativePatchGroup next{};

    if (!stub || !game::append_native_branch(next, save, stub, std::as_bytes(std::span(original_save))) ||
        !game::append_native_branch(next, sum, stub + sizeof(capture), std::as_bytes(std::span(original_sum)))) {
      if (stub) pw::free_code(stub);
      full_leadership_retry_after = GetTickCount64() + 1000;
      log_trait(L"선공 통솔 보정 준비 실패");

      return;
    }

    std::memcpy(reinterpret_cast<void *>(stub), capture, sizeof(capture));
    std::memcpy(reinterpret_cast<void *>(stub + sizeof(capture)), combine, sizeof(combine));
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(capture) + sizeof(combine));
    patch = next;
  }

  if (game::set_native_patch_group(patch, true))
    log_trait(L"선공 통솔 보정 연결 완료 (통합치트 원본 검사 위치 유지)");
  else {
    if (!full_leadership_retry_after)
      log_trait(L"선공 통솔 보정 연결 실패 " + std::to_wstring(static_cast<int>(patch.last_result)));
    full_leadership_retry_after = GetTickCount64() + 1000;
  }
}

// Behind the overlay cheat's 「추가 기재」: it rewrites 1E2064F, stores its own score at
// [r14-9] and comes back to 1E20656 with rax the actor's table and rcx the actor. The
// score is adjusted there, then the two game instructions it replaces run.
void install_initiative_after_cheat(std::uintptr_t module) {
  const auto at = module + 0x1E20656;
  constexpr std::uint8_t expected[]{0xFF, 0x50, 0x30, 0x66, 0x41, 0x89, 0x46, 0xFD}; // call [rax+30h]; mov [r14-3], ax

  std::uint8_t code[]{
      0x50, 0x51, 0x52, 0x41, 0x50, 0x41, 0x51,       // push rax, rcx, rdx, r8, r9
      0x48, 0x83, 0xEC, 0x28,                         // sub rsp, 28h
      0x41, 0x8B, 0x56, 0xF7,                         // mov edx, [r14-9]
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, adjust_battle_initiative
      0xFF, 0xD0,                                     // call rax
      0x41, 0x89, 0x46, 0xF7,                         // mov [r14-9], eax
      0x48, 0x83, 0xC4, 0x28,                         // add rsp, 28h
      0x41, 0x59, 0x41, 0x58, 0x5A, 0x59, 0x58,       // pop r9, r8, rdx, rcx, rax
      0xFF, 0x50, 0x30,                               // call [rax+30h]
      0x66, 0x41, 0x89, 0x46, 0xFD,                   // mov [r14-3], ax
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] 1E2065E
  };

  const auto callback = reinterpret_cast<std::uintptr_t>(&adjust_battle_initiative);
  const std::uint64_t back = module + 0x1E2065E;
  std::memcpy(code + 17, &callback, 8);
  std::memcpy(code + sizeof(code) - 8, &back, 8);
  const auto stub = s8::platform::windows::allocate_code_near(at, sizeof(code));

  if (!stub) {
    log_trait(L"선공치: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));
  log_trait(patch_jump(at, expected, stub) ? L"선공치: 통합 치트 뒤에 연결" : L"선공치: 통합 치트 뒤 연결 실패");
}

void install_battle_initiative_site(std::uintptr_t module) {
  // A 「추가 기재」 site of the overlay cheat; with the cheat loaded the adjustment moves behind its code.
  if (overlay_cheat_present()) {
    install_initiative_after_cheat(module);
    return;
  }

  namespace pw = s8::platform::windows;
  const auto site = module + 0x1E2064F;

  constexpr std::uint8_t expected[]{
      0x41, 0x89, 0x56, 0xF7,  // mov [r14-9], edx
      0x48, 0x8B, 0x07,        // mov rax, [rdi]
      0xFF, 0x50, 0x30,        // call [rax+30h]
  };

  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x28,                // sub rsp, 28h
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0, // mov rax, adjust_battle_initiative
      0xFF, 0xD0,                            // call rax
      0x41, 0x89, 0x46, 0xF7,                // mov [r14-9], eax
      0x48, 0x8B, 0xCF,                      // mov rcx, rdi
      0x48, 0x83, 0xC4, 0x28,                // add rsp, 28h
      0x48, 0x8B, 0x07,                      // mov rax, [rdi]
      0xFF, 0x60, 0x30,                      // jmp [rax+30h]
  };

  const auto stub = pw::allocate_code_near(site, sizeof(code));
  if (!stub) {
    log_trait(L"선공치 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&adjust_battle_initiative);
  std::memcpy(code + 6, &callback, sizeof(callback));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));

  std::uint8_t call[]{0xE8, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90, 0x90};
  const auto relative = static_cast<std::int32_t>(stub - (site + 5));
  std::memcpy(call + 1, &relative, sizeof(relative));
  const pw::CodePatch patches[]{{site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(call))}};
  auto result = pw::commit_code_patches(patches);

  for (int retry = 0; retry < 20 && (result == pw::CodePatchResult::ThreadAccessFailed ||
                                   result == pw::CodePatchResult::ThreadSuspendFailed ||
                                   result == pw::CodePatchResult::ThreadContextFailed ||
                                   result == pw::CodePatchResult::Busy); ++retry) {
    Sleep(10);
    result = pw::commit_code_patches(patches);
  }

  if (!pw::code_patch_succeeded(result)) {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"선공치 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  } else {
    log_trait(L"선공치 연결 완료");
  }
}

void install_ambush_panic_probability_fix(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  const auto site = module + 0x1E32F30;
  constexpr std::uint8_t original[]{0xE8, 0x7B, 0xFC, 0xFF, 0xFF}; // call 1E32BB0
  if (std::memcmp(reinterpret_cast<const void *>(site), original, sizeof(original)) != 0) {
    log_trait(L"복병 공황 확률 수정: 기존 명령 유지");
    return;
  }

  // The two return addresses and the action flag identify the ambush path.
  // Skip only its spurious rejection, then resume the game's probability roll.
  // The stack offsets include the two pushes below and assume entry by jump.
  std::uint8_t code[]{
      0x9C, 0x50,                              // pushfq; push rax
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,     // mov rax, inner return
      0x48, 0x39, 0x84, 0x24, 0x88, 0, 0, 0,  // cmp [rsp+88h], rax
      0x75, 0x28,                              // jne original check
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,     // mov rax, outer return
      0x48, 0x39, 0x84, 0x24, 0xC8, 0, 0, 0,  // cmp [rsp+C8h], rax
      0x75, 0x14,                              // jne original check
      0x80, 0xBC, 0x24, 0x30, 0x01, 0, 0, 0x81, // cmp byte ptr [rsp+130h], 81h
      0x75, 0x0A,                              // jne original check
      0x58, 0x9D, 0x32, 0xC0,                  // pop rax; popfq; xor al, al
      0xFF, 0x25, 0x0E, 0, 0, 0,              // jmp [resume]
      0x58, 0x9D,                              // original check: pop rax; popfq
      0xFF, 0x15, 0x0E, 0, 0, 0,              // call [original]
      0xFF, 0x25, 0, 0, 0, 0,                 // jmp [resume]
      0, 0, 0, 0, 0, 0, 0, 0,                 // resume
      0, 0, 0, 0, 0, 0, 0, 0,                 // original
  };

  const auto stub = pw::allocate_code_near(site, sizeof(code));
  if (!stub)
    return;

  const auto inner_return = module + 0x1E4154C;
  const auto outer_return = module + 0x1E335DD;
  const auto resume = site + sizeof(original);
  const auto check = module + 0x1E32BB0;
  std::memcpy(code + 4, &inner_return, sizeof(inner_return));
  std::memcpy(code + 24, &outer_return, sizeof(outer_return));
  std::memcpy(code + 76, &resume, sizeof(resume));
  std::memcpy(code + 84, &check, sizeof(check));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));

  std::uint8_t jump[]{0xE9, 0, 0, 0, 0};
  const auto relative = static_cast<std::int32_t>(stub - (site + sizeof(jump)));
  std::memcpy(jump + 1, &relative, sizeof(relative));
  const pw::CodePatch patch{site, std::as_bytes(std::span(original)), std::as_bytes(std::span(jump))};
  const auto result = pw::commit_code_patches(std::span(&patch, 1));

  if (!pw::code_patch_succeeded(result)) {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"복병 공황 확률 수정 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

void recover_daily_battle_soldiers(void *actor) {
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(actor, unit.self) ||
      !unit.self.record.soldiers || unit.self.record.soldiers >= unit.self.record.capacity)
    return;

  const auto room = unit.self.record.capacity - unit.self.record.soldiers;
  const auto recovery = std::clamp<std::int64_t>(dispatch_battle_stat(25, 0, unit), 0, room);
  if (recovery)
    reinterpret_cast<void (*)(void *, unsigned)>(native_ui_module + 0x1E3A880)(
        actor, unit.self.record.soldiers + static_cast<unsigned>(recovery));
}

void install_daily_battle_recovery_site(std::uintptr_t module) {
  recover_at_turn_start = overlay_cheat_present();
  if (recover_at_turn_start) {
    log_trait(L"일일 병력 회복 연결: 통합 치트 처리 후 차례 시작 시 적용");
    return;
  }

  namespace pw = s8::platform::windows;
  const auto site = module + 0x1396233;
  constexpr std::uint8_t expected[]{0xFF, 0x90, 0x10, 0x01, 0, 0};

  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x28,                 // sub rsp, 28h
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,  // mov rax, recover_daily_battle_soldiers
      0xFF, 0xD0,                             // call rax
      0x48, 0x83, 0xC4, 0x28,                 // add rsp, 28h
      0x48, 0x8B, 0xCE,                       // mov rcx, rsi
      0x48, 0x8B, 0x06,                       // mov rax, [rsi]
      0xFF, 0xA0, 0x10, 0x01, 0, 0,           // jmp [rax+110h]
  };

  const auto stub = pw::allocate_code_near(site, sizeof(code));
  if (!stub) {
    log_trait(L"일일 병력 회복 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&recover_daily_battle_soldiers);
  std::memcpy(code + 6, &callback, sizeof(callback));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));

  std::uint8_t call[]{0xE8, 0, 0, 0, 0, 0x90};
  const auto relative = static_cast<std::int32_t>(stub - (site + 5));
  std::memcpy(call + 1, &relative, sizeof(relative));
  const pw::CodePatch patches[]{{site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(call))}};
  const auto result = pw::commit_code_patches(patches);

  if (!pw::code_patch_succeeded(result)) {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"일일 병력 회복 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

bool bypass_ambush_detection(void *actor, void *target) {
  if (battle_stat_dispatching || !battle_stat_watched.load(std::memory_order_relaxed))
    return false;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(actor, unit.self))
    return false;

  read_battle_stat_unit(target, unit.opponent);
  return dispatch_battle_stat(23, 0, unit) > 0;
}

bool ambush_is_detected(void *target, void *actor) {
  const auto original = reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1399320);
  return original(target) && !bypass_ambush_detection(actor, target);
}

bool allow_ambush_execution(void *state) {
  return !native_field<std::uint8_t>(state, 0x1D9) ||
         (!native_field<void *>(state, 0x1B8) &&
          bypass_ambush_detection(native_field<void *>(state, 8), native_field<void *>(state, 0x20)));
}

void install_ambush_detection_site(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  const auto site = module + 0x1E19B26;
  const auto undetected = module + 0x1E19B46;
  const auto detected = module + 0x1E19B2F;
  const auto action_site = module + 0x1E19536;
  const auto preview_site = module + 0x1E1A315;
  const auto forecast_site = module + 0x1DF0BE0;
  const auto forecast_lookup = module + 0x1DF0BE8;
  const auto forecast_chance = module + 0x1DF0C1B;

  constexpr std::uint8_t expected[]{
      0x80, 0xB9, 0xD9, 0x01, 0, 0, 0, // cmp byte ptr [rcx+1D9h], 0
      0x74, 0x17,                      // je undetected
  };

  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x30,                // sub rsp, 30h
      0x48, 0x89, 0x4C, 0x24, 0x20,          // mov [rsp+20h], rcx
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0, // mov rax, allow_ambush_execution
      0xFF, 0xD0,                            // call rax
      0x48, 0x8B, 0x4C, 0x24, 0x20,          // mov rcx, [rsp+20h]
      0x48, 0x83, 0xC4, 0x30,                // add rsp, 30h
      0x84, 0xC0,                            // test al, al
      0x74, 0x0E,                            // je detected jump
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  };

  constexpr std::uint8_t action_expected[]{0xE8, 0xE5, 0xFD, 0x57, 0xFF};
  constexpr std::uint8_t preview_expected[]{0xE8, 0x06, 0xF0, 0x57, 0xFF};
  constexpr std::uint8_t forecast_expected[]{0x48, 0x8B, 0x50, 0x10, 0x48, 0x8B, 0x48, 0x08};
  std::uint8_t action_code[]{0x48, 0x8B, 0x53, 0x08, 0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::uint8_t preview_code[]{0x48, 0x8B, 0x57, 0x08, 0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  std::uint8_t forecast_code[]{
      0x48, 0x83, 0xEC, 0x30,                 // sub rsp, 30h
      0x48, 0x89, 0x44, 0x24, 0x20,           // save the target's effect list
      0x4C, 0x89, 0xE1,                       // mov rcx, r12
      0x4C, 0x89, 0xFA,                       // mov rdx, r15
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,  // mov rax, bypass_ambush_detection
      0xFF, 0xD0,                             // call rax
      0x84, 0xC0,                             // test al, al
      0x48, 0x8B, 0x44, 0x24, 0x20,           // restore the effect list
      0x48, 0x8D, 0x64, 0x24, 0x30,           // restore rsp without changing flags
      0x74, 0x0E,                             // je stock lookup
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0x48, 0x8B, 0x50, 0x10, 0x48, 0x8B, 0x48, 0x08,
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  };

  const auto size = sizeof(code) + sizeof(action_code) + sizeof(preview_code) + sizeof(forecast_code);
  const auto stub = pw::allocate_code_near(site, size);
  if (!stub) {
    log_trait(L"복병 간파 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&allow_ambush_execution);
  std::memcpy(code + 11, &callback, sizeof(callback));
  std::memcpy(code + sizeof(code) - 22, &undetected, sizeof(undetected));
  std::memcpy(code + sizeof(code) - 8, &detected, sizeof(detected));
  const auto detection_callback = reinterpret_cast<std::uintptr_t>(&ambush_is_detected);
  std::memcpy(action_code + 10, &detection_callback, sizeof(detection_callback));
  std::memcpy(preview_code + 10, &detection_callback, sizeof(detection_callback));
  const auto forecast_callback = reinterpret_cast<std::uintptr_t>(&bypass_ambush_detection);
  std::memcpy(forecast_code + 17, &forecast_callback, sizeof(forecast_callback));
  std::memcpy(forecast_code + sizeof(forecast_code) - 30, &forecast_chance, sizeof(forecast_chance));
  std::memcpy(forecast_code + sizeof(forecast_code) - 8, &forecast_lookup, sizeof(forecast_lookup));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  const auto action_stub = stub + sizeof(code);
  const auto preview_stub = action_stub + sizeof(action_code);
  const auto forecast_stub = preview_stub + sizeof(preview_code);
  std::memcpy(reinterpret_cast<void *>(action_stub), action_code, sizeof(action_code));
  std::memcpy(reinterpret_cast<void *>(preview_stub), preview_code, sizeof(preview_code));
  std::memcpy(reinterpret_cast<void *>(forecast_stub), forecast_code, sizeof(forecast_code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), size);

  std::uint8_t jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90};
  const auto relative = static_cast<std::int32_t>(stub - (site + 5));
  std::memcpy(jump + 1, &relative, sizeof(relative));
  std::uint8_t action_call[]{0xE8, 0, 0, 0, 0}, preview_call[]{0xE8, 0, 0, 0, 0};
  std::uint8_t forecast_jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90};
  const auto action_relative = static_cast<std::int32_t>(action_stub - (action_site + 5));
  const auto preview_relative = static_cast<std::int32_t>(preview_stub - (preview_site + 5));
  const auto forecast_relative = static_cast<std::int32_t>(forecast_stub - (forecast_site + 5));
  std::memcpy(action_call + 1, &action_relative, sizeof(action_relative));
  std::memcpy(preview_call + 1, &preview_relative, sizeof(preview_relative));
  std::memcpy(forecast_jump + 1, &forecast_relative, sizeof(forecast_relative));

  const pw::CodePatch patches[]{
      {site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(jump))},
      {action_site, std::as_bytes(std::span(action_expected)), std::as_bytes(std::span(action_call))},
      {preview_site, std::as_bytes(std::span(preview_expected)), std::as_bytes(std::span(preview_call))},
      {forecast_site, std::as_bytes(std::span(forecast_expected)), std::as_bytes(std::span(forecast_jump))},
  };

  const auto result = pw::commit_code_patches(patches);
  if (!pw::code_patch_succeeded(result)) {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"복병 간파 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

ui_detail::Hook trap_preview_hook{}, trap_detect_hook{}, trap_immunity_hook{};

std::int64_t defending_trap_rule(void *root, void *target, int kind, int amount) {
  if (!root || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return 0;

  auto *sides = native_field<std::byte *>(root, 8);
  if (!sides)
    return 0;

  auto *defense = sides + 0xC0;
  const auto begin = reinterpret_cast<std::uintptr_t>(native_field<void *>(defense, 8));
  const auto end = reinterpret_cast<std::uintptr_t>(native_field<void *>(defense, 0x10));
  if (end < begin || end - begin > 0x7000 || (end - begin) % 0x70)
    return 0;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return 0;

  BattleStatUnit unit{};
  unit.self.side = 1;
  unit.self.present = 1;
  unit.self.record.officers[1] = unit.self.record.officers[2] = 0xFFFF;
  read_battle_stat_unit(target, unit.opponent);

  const auto evaluate = [&](void *officer) {
    if (!officer || !reinterpret_cast<bool (*)(void *)>(native_field<void **>(officer, 0)[9])(officer))
      return std::int64_t{0};

    std::fill(std::begin(unit.self.record.personalities[0]), std::end(unit.self.record.personalities[0]), 0);
    read_battle_stat_officer(officer, unit.self, 0);
    return dispatch_battle_stat(kind, amount, unit);
  };

  auto result = evaluate(native_field<void *>(defense, 0x90));
  for (auto entry = begin; entry != end; entry += 0x70)
    if (native_field<std::uint8_t>(reinterpret_cast<void *>(entry), 0x2A) == 2)
      result = (std::max)(result, evaluate(native_field<void *>(reinterpret_cast<void *>(entry), 8)));
  return result;
}

bool check_trap_approach(void ***context, std::uint8_t side) {
  const auto original = reinterpret_cast<decltype(&check_trap_approach)>(trap_preview_hook.original);
  return (side != 0 || defending_trap_rule(**context, nullptr, 28, 0) <= 0) && original(context, side);
}

bool bypass_trap_detection(void *target) {
  if (!target || native_field<std::uintptr_t>(target, 0) != native_ui_module + 0x2718188)
    return false;

  auto *model = native_field<void *>(target, 8);
  auto **owner = model ? native_field<void **>(model, 0x10) : nullptr;
  return owner && defending_trap_rule(*owner, target, 29, 0) > 0;
}

bool show_trap_detection(void *target) {
  const auto original = reinterpret_cast<decltype(&show_trap_detection)>(trap_detect_hook.original);
  return !bypass_trap_detection(target) && original(target);
}

bool check_trap_immunity(void *target) {
  const auto original = reinterpret_cast<decltype(&check_trap_immunity)>(trap_immunity_hook.original);
  return original(target) && !bypass_trap_detection(target);
}

void install_trap_immunity_sites(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  struct Site {
    std::uintptr_t address, scan, no_immunity;
    std::uint8_t stock_opcode, bypass_operand;
  };

  constexpr Site sites[]{
      {0x1466B9A, 0x1466B9F, 0x1466BAE, 0xB9, 0xD0},
      {0x1466D3B, 0x1466D40, 0x1466D4E, 0xB8, 0xD1},
  };

  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x40,                // sub rsp, 40h
      0x48, 0x89, 0x44, 0x24, 0x20,          // save rax
      0x48, 0x89, 0x4C, 0x24, 0x28,          // save rcx
      0x48, 0x89, 0x54, 0x24, 0x30,          // save rdx
      0x48, 0x8B, 0xCF,                      // mov rcx, rdi
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0, // mov rax, bypass_trap_detection
      0xFF, 0xD0,                            // call rax
      0x84, 0xC0,                            // test al, al
      0x48, 0x8B, 0x44, 0x24, 0x20,          // restore rax
      0x48, 0x8B, 0x4C, 0x24, 0x28,          // restore rcx
      0x48, 0x8B, 0x54, 0x24, 0x30,          // restore rdx
      0x48, 0x8D, 0x64, 0x24, 0x40,          // restore rsp without changing flags
      0x75, 0x13,                            // jne end of stock search
      0, 0xB0, 0, 0, 0,                     // mov ecx/eax, 0B0h
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0x48, 0x89, 0,                         // mov rax/rcx, rdx
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  };

  const auto stub = pw::allocate_code_near(module + sites[0].address, sizeof(code) * std::size(sites));
  if (!stub) {
    log_trait(L"함정 간파 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&bypass_trap_detection);
  std::memcpy(code + 24, &callback, sizeof(callback));
  std::uint8_t expected[std::size(sites)][5]{}, jumps[std::size(sites)][5]{};
  pw::CodePatch patches[std::size(sites)]{};

  for (std::size_t i = 0; i < std::size(sites); ++i) {
    const auto &site = sites[i];
    const auto scan = module + site.scan;
    const auto no_immunity = module + site.no_immunity;
    code[58] = site.stock_opcode;
    code[79] = site.bypass_operand;

    std::memcpy(code + 69, &scan, sizeof(scan));
    std::memcpy(code + 86, &no_immunity, sizeof(no_immunity));
    const auto entry = stub + sizeof(code) * i;
    std::memcpy(reinterpret_cast<void *>(entry), code, sizeof(code));
    expected[i][0] = site.stock_opcode;
    expected[i][1] = 0xB0;
    jumps[i][0] = 0xE9;

    const auto address = module + site.address;
    const auto relative = static_cast<std::int32_t>(entry - (address + 5));
    std::memcpy(jumps[i] + 1, &relative, sizeof(relative));
    patches[i] = {address, std::as_bytes(std::span(expected[i])), std::as_bytes(std::span(jumps[i]))};
  }

  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code) * std::size(sites));
  const auto result = pw::commit_code_patches(patches);
  if (!pw::code_patch_succeeded(result)) {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"함정 간파 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

std::atomic<bool> supply_morale_exception{};
thread_local void *supply_loss_unit = nullptr;

void *apply_trap_morale(void *context, void *result, void *target, int amount) {
  const auto original = reinterpret_cast<decltype(&apply_trap_morale)>(native_ui_module + 0x1E43020);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  if ((caller == 0x14667D8 || caller == 0x1467240) && amount < 0 &&
      native_field<std::uintptr_t>(target, 0) == native_ui_module + 0x2718188) {
    auto *model = native_field<void *>(target, 8);
    auto **owner = model ? native_field<void **>(model, 0x10) : nullptr;
    if (owner) {
      const auto loss = -static_cast<std::int64_t>(amount);
      const auto extra =
          defending_trap_rule(*owner, target, 30, static_cast<int>((std::min)(loss, std::int64_t{INT32_MAX})));
      amount -= static_cast<int>((std::min)(extra, static_cast<std::int64_t>(amount) - INT32_MIN));
    }
  }

  if (amount < 0 && battle_stat_watched.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
    std::unique_lock guard(dispatch_lock, std::try_to_lock);
    BattleStatUnit record{};
    if (guard && read_battle_stat_unit(target, record.self) && record.self.morale > 0) {
      BattleActivations activations;
      const auto loss = static_cast<int>((std::min)(-static_cast<std::int64_t>(amount), std::int64_t{INT32_MAX}));
      const auto delta = dispatch_battle_stat(39, loss, record, &activations);
      if (delta != 0)
        amount = -static_cast<int>(std::clamp<std::int64_t>(loss + delta, 0, INT32_MAX));
    }
  }

  const auto previous = supply_loss_unit;
  supply_loss_unit = caller == 0x1E61DB3 && amount < 0 && supply_morale_exception.load() ? target : nullptr;
  auto *out = original(context, result, target, amount);
  supply_loss_unit = previous;

  return out;
}

// 사기 함수(1E43020) 입구는 통합치트 「군규」가 원본 그대로를 기대하고 고친다. 그래서 입구에 훅을 걸지 않고,
// 그 함수를 부르는 call 의 대상만 우리 함수로 돌린다(돌아올 자리 = 표의 값). 본체는 원본 그대로 남는다.
// 34곳 가운데 불 사기 자리(1E495F8)는 install_burn_loss_sites 가 apply_burn_morale 로 돌려 두어 여기서 뺐다.
constexpr std::uint32_t trap_morale_call_returns[]{
    0x1354B49, 0x1354EFD, 0x139552B, 0x1395829, 0x13959D7, 0x1395B4A, 0x1395E4D, 0x14667D8, 0x1467240,
    0x1D50394, 0x1D547BD, 0x1D578FF, 0x1E1B49A, 0x1E1B716, 0x1E1EBE8, 0x1E1ED9B, 0x1E1EF91, 0x1E1F231,
    0x1E309FF, 0x1E30C38, 0x1E30E60, 0x1E30FE8, 0x1E372C3, 0x1E3864D, 0x1E38E0E, 0x1E3C544,
    0x1E5F768, 0x1E60279, 0x1E60346, 0x1E604E7, 0x1E605BE, 0x1E61DB3, 0x1E643B4};

s8::game::NativePatchGroup trap_morale_calls{};

void install_trap_morale_calls(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  const auto target = module + 0x1E43020;
  const auto thunk = pw::allocate_code_near(target, 16);
  if (!thunk) {
    log_trait(L"함정 사기 호출 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::uint8_t code[14]{0xFF, 0x25, 0, 0, 0, 0}; // jmp [rip] to apply_trap_morale
  const auto callback = reinterpret_cast<std::uintptr_t>(&apply_trap_morale);
  std::memcpy(code + 6, &callback, sizeof(callback));
  std::memcpy(reinterpret_cast<void *>(thunk), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(thunk), sizeof(code));

  int skipped = 0;
  // 통합치트 「178 군규」는 이 가운데 1E61DAE 의 call 을 원본 그대로 기대하고 고친다(1.16 화면의 오류 주소).
  // 통합치트가 있으면 그 한 곳은 원본으로 둔다.
  const bool cheat = overlay_cheat_present();

  for (const auto returned : trap_morale_call_returns) {
    if (cheat && returned == 0x1E61DB3)
      continue;

    const auto call = module + returned - 5;
    std::array<std::byte, 5> original{};
    std::memcpy(original.data(), reinterpret_cast<const void *>(call), original.size());
    std::int32_t relative = 0;
    std::memcpy(&relative, original.data() + 1, sizeof(relative));
    if (original[0] != std::byte{0xE8} || module + returned + relative != target ||
        !s8::game::append_native_branch(trap_morale_calls, call, thunk, original, std::byte{0xE8}))
      ++skipped;
  }

  if (s8::game::set_native_patch_group(trap_morale_calls, true))
    log_trait(L"함정 사기 호출 연결 완료 " + std::to_wstring(trap_morale_calls.count) + L"곳" +
              (skipped ? L", 건너뜀 " + std::to_wstring(skipped) : L""));
  else
    log_trait(L"함정 사기 호출 연결 실패 " + std::to_wstring(static_cast<int>(trap_morale_calls.last_result)));
}

bool bypass_tactic_immunity(void *caster, void *recipient, void *tactic) {
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return false;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(caster, unit.self) || !read_battle_stat_unit(recipient, unit.opponent))
    return false;

  unit.tactic = native_field<std::uint8_t>(tactic, 8);
  unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  count_battle_sides(unit.self.side, unit);

  return dispatch_battle_stat(11, 1, unit) > 0;
}

// 통합치트가 검사하는 명령과 그 복귀 지점은 그대로 둔다. 게임이 간파·면역을
// 확정할 때만 노드를 호출한다. 각 지점은 기존 호출용 스택 공간을 사용한다.
void install_detection_results(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  using Bytes = std::vector<std::uint8_t>;

  struct Site {
    std::uintptr_t offset, bypass;
    Bytes expected, arguments;
    std::uintptr_t callback;
  };

  const auto ambush = reinterpret_cast<std::uintptr_t>(&bypass_ambush_detection);
  const auto trap = reinterpret_cast<std::uintptr_t>(&bypass_trap_detection);

  const Site sites[]{
      // 복병 실행과 미리보기 모두 간파 실패 분기가 상태의 +1D9를 0으로 저장한다.
      {0x1E1953F, 0x1E1954D, {0xB0,1,0x88,0x83,0xD9,1,0,0},
       {0x48,0x8B,0x4B,8, 0x48,0x8B,0x53,0x20}, ambush}, // [rbx+8], [rbx+20h]
      {0x1E1A31E, 0x1E1A328, {0xB0,1,0x88,0x87,0xD9,1,0,0},
       {0x48,0x8B,0x4F,8, 0x48,0x8B,0x57,0x20}, ambush}, // [rdi+8], [rdi+20h]
      {0x1DF0C0F, 0x1DF0C1B, {0x48,0x89,0x77,4,0x89,0x77,0x0C},
       {0x4C,0x89,0xE1, 0x4C,0x89,0xFA}, ambush}, // r12, r15
      {0x139B29C, 0x139B278, {0x41,0xB0,2,0x48,0x8B,0xD6},
       {0x49,0x8B,0xCF, 0x48,0x8B,0xD6, 0x4C,0x8B,0xC7},
       reinterpret_cast<std::uintptr_t>(&bypass_tactic_immunity)}, // r15, rsi, rdi
      {0x1466BC3, 0x1466BCD, {0xE8,0xA8,0xB4,0xF2,0xFF}, {0x48,0x8B,0xCF}, trap},
      {0x1466D57, 0x1466D65, {0x48,0x85,0xC0,0x74,9}, {0x48,0x8B,0xCF}, trap},
  };

  Bytes code, jumps[std::size(sites)];
  pw::CodePatch patches[std::size(sites)]{};
  std::size_t entries[std::size(sites)]{};

  for (std::size_t i = 0; i < std::size(sites); ++i) {
    const auto &s = sites[i];
    entries[i] = code.size();
    const auto emit = [&](const Bytes &bytes) { code.insert(code.end(), bytes.begin(), bytes.end()); };

    const auto address = [&](std::uintptr_t value) {
      const auto *p = reinterpret_cast<const std::uint8_t *>(&value);
      code.insert(code.end(), p, p + sizeof(value));
    };

    const auto jump = [&](std::uintptr_t offset) {
      emit({0xFF,0x25,0,0,0,0});
      address(module + offset);
    };

    if (s.offset == 0x1466D57) {
      emit({0x48,0x85,0xC0,0x75,14}); // 면역을 찾지 못했으면 원래 진행
      jump(s.bypass);
    }

    if (s.offset == 0x139B29C)
      emit({0x66,0x81,0x3B,0xA1,0,0x75,0}); // 특정 전법 면역만 대상, 계통 면역은 유지
    const auto check = code.size();
    if (s.offset == 0x1DF0C0F)
      emit({0x48,0x83,0xEC,0x30, 0x48,0x89,0x54,0x24,0x20}); // 효과 목록 끝 보존
    emit(s.arguments);
    emit({0x48,0xB8});
    address(s.callback);
    emit({0xFF,0xD0,0x84,0xC0}); // call rax / test al,al
    if (s.offset == 0x1DF0C0F)
      emit({0x48,0x8B,0x4C,0x24,0x20, 0x48,0x8D,0x64,0x24,0x30}); // 미발견 경로의 rcx
    if (s.offset == 0x1466BC3)
      emit(s.arguments); // 양쪽 모두 rcx에 대상 부대가 필요하다.
    emit({0x74,14});
    jump(s.bypass);
    if (s.offset == 0x139B29C)
      code[check - 1] = static_cast<std::uint8_t>(code.size() - check);

    if (s.offset == 0x1466BC3) {
      emit({0x48,0xB8});
      address(module + 0x1392070);
      emit({0xFF,0xD0});
    } else if (s.offset != 0x1466D57) {
      emit(s.expected);
    }

    jump(s.offset + s.expected.size());
  }

  const auto stub = pw::allocate_code_near(module + sites[0].offset, code.size());
  if (!stub) {
    log_trait(L"간파·면역 결과 연결 공간 부족");
    return;
  }

  for (std::size_t i = 0; i < std::size(sites); ++i) {
    const auto at = module + sites[i].offset;
    const auto delta = static_cast<std::int64_t>(stub + entries[i]) - static_cast<std::int64_t>(at + 5);
    if (delta < INT32_MIN || delta > INT32_MAX) {
      pw::free_code(stub);
      log_trait(L"간파·면역 결과 연결 거리 초과");
      return;
    }

    jumps[i].resize(sites[i].expected.size(), 0x90);
    jumps[i][0] = 0xE9;
    const auto relative = static_cast<std::int32_t>(delta);
    std::memcpy(jumps[i].data() + 1, &relative, sizeof(relative));
    patches[i] = {at, std::as_bytes(std::span(sites[i].expected)), std::as_bytes(std::span(jumps[i]))};
  }

  std::memcpy(reinterpret_cast<void *>(stub), code.data(), code.size());
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), code.size());
  const auto result = pw::commit_code_patches(patches);
  if (pw::code_patch_succeeded(result)) {
    log_trait(L"복병·전법·함정 결과 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"간파·면역 결과 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

void install_tactic_immunity_site(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  const auto site = module + 0x139B253;
  const auto immune = module + 0x139B29C;
  const auto next = module + 0x139B278;
  constexpr std::uint8_t expected[]{0x8B, 0x43, 0x04, 0x38, 0x47, 0x08, 0xEB, 0x1B};

  // The caller's existing 32-byte call area is available at this point.
  // Only the specific-tactic immunity branch asks the script. Continue scanning
  // the recipient's remaining effects after a bypass.
  std::uint8_t code[]{
      0x8B, 0x43, 0x04,                              // mov eax, [rbx + 4]
      0x38, 0x47, 0x08,                              // cmp [rdi + 8], al
      0x75, 0x27,                                    // jne next
      0x49, 0x8B, 0xCF,                              // mov rcx, r15 (caster)
      0x48, 0x8B, 0xD6,                              // mov rdx, rsi (recipient)
      0x4C, 0x8B, 0xC7,                              // mov r8, rdi (tactic)
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,            // mov rax, bypass_tactic_immunity
      0xFF, 0xD0,                                    // call rax
      0x84, 0xC0,                                    // test al, al
      0x75, 0x0E,                                    // jne next
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] to immune
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0  // jmp [rip] to next
  };

  const auto stub = pw::allocate_code_near(site, sizeof(code));
  if (!stub) {
    log_trait(L"전법 무효 판정 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&bypass_tactic_immunity);
  std::memcpy(code + 19, &callback, sizeof(callback));
  std::memcpy(code + 39, &immune, sizeof(immune));
  std::memcpy(code + 53, &next, sizeof(next));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));

  std::uint8_t jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90};
  const auto relative = static_cast<std::int32_t>(stub - (site + 5));
  std::memcpy(jump + 1, &relative, sizeof(relative));
  const pw::CodePatch patch{site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(jump))};
  const auto result = pw::commit_code_patches(std::span(&patch, 1));

  if (pw::code_patch_succeeded(result)) {
    log_trait(L"전법 무효 판정 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"전법 무효 판정 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

ui_detail::Hook soldier_heal_hook{}, abnormal_state_end_hook{}, morale_tactic_hook{}, tactic_list_hook{};
ui_detail::Hook tactic_effect_factory_hook{}, tactic_environment_hook{}, tactic_target_environment_hook{},
    tactic_targets_hook{}, tactic_target_check_hook{}, tactic_affected_cells_hook{}, tactic_prepare_hook{};
ui_detail::Hook tactic_terrain_hook{}, tactic_fire_terrain_hook{}, tactic_wind_hook{}, tactic_weather_hook{};
ui_detail::Hook tactic_area_hook{};
ui_detail::Hook tactic_recipient_hook{};
ui_detail::Hook treatment_target_hook{};
ui_detail::Hook tactic_hit_hook{};
ui_detail::Hook tactic_range_hook{};
ui_detail::Hook tactic_deployment_hook{};
ui_detail::Hook tactic_command_hook{}, tactic_command_step_hook{};

struct TacticCommand;
thread_local TacticCommand *tactic_command = nullptr;

struct TacticCommand {
  void *state;
  std::uintptr_t deployment_return;
  TacticCommand *previous;
  BattleActivations activations;

  TacticCommand(void *state, std::uintptr_t deployment_return)
      : state(state), deployment_return(deployment_return), previous(std::exchange(tactic_command, this)) {}

  ~TacticCommand() {
    tactic_command = previous;
    // Stage 7 is reached only after both the deployment and the chosen target pass.
    if (!activations.entries.empty() && native_field<int>(state, 0x38) == 7)
      activations.show();
  }
};

template <ui_detail::Hook &hook, std::uintptr_t deployment_return, typename Result>
Result advance_tactic_command(void *state) {
  const auto original = reinterpret_cast<Result (*)(void *)>(hook.original);
  if (native_field<int>(state, 0x38) != 6 || !battle_stat_watched.load(std::memory_order_relaxed))
    return original(state);

  TacticCommand command(state, native_ui_module + deployment_return);
  return original(state);
}

std::uint8_t check_tactic_deployment(void **list, std::uint32_t index, const std::uint32_t *flags) {
  const auto original = reinterpret_cast<decltype(&check_tactic_deployment)>(tactic_deployment_hook.original);
  auto reason = original(list, index, flags);
  if ((reason != 3 && reason != 4 && reason != 6) ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return reason;

  auto *entry = static_cast<std::byte *>(list[1]) + index * 0x28;
  auto *tactic = native_field<void *>(entry, 0);

  BattleStatUnit unit{};
  if (!read_battle_stat_unit(list[0], unit.self))
    return reason;

  unit.tactic = native_field<std::uint8_t>(tactic, 8);
  unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  count_battle_sides(unit.self.side, unit);

  auto *command = tactic_command;
  if (command && (reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != command->deployment_return ||
                  native_field<void *>(command->state, 8) != list[0]))
    command = nullptr;

  // A ship mismatch can precede a land rejection. Use the game's reason mask
  // and rerun its checks so neither bypass hides a later unrelated failure.
  auto allowed = *flags;
  while (reason == 3 || reason == 4 || reason == 6) {
    const auto bit = std::uint32_t{1} << (reason - 1);
    {
      std::unique_lock guard(dispatch_lock, std::try_to_lock);
      if ((allowed & bit) || !guard)
        return reason;
      if (dispatch_battle_stat(14, reason, unit, command ? &command->activations : nullptr) <= 0)
        return reason;
    }

    allowed |= bit;
    reason = original(list, index, &allowed);
  }

  return reason;
}

thread_local const std::uint32_t *initial_tactic_unavailable_list = nullptr;

void build_first_tactic_tab(void *popup, const std::uint32_t *unavailable) {
  const auto previous = std::exchange(initial_tactic_unavailable_list, unavailable);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1DDECF0)(popup);
  initial_tactic_unavailable_list = previous;
}

std::atomic<bool> show_unlocked_tactics{true};
bool tactic_tab_installed = false;

bool allow_tactic_in_first_tab(void *popup, void *row) {
  if (!show_unlocked_tactics.load(std::memory_order_relaxed) ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return false;

  auto *tactic = native_field<void *>(row, 0);
  const auto kind = native_field<std::uint8_t>(tactic, 0xC);
  if (kind < 1 || kind > 4)
    return false;

  if (kind != 4) {
    const auto troop = native_field<std::uint8_t>(popup, 0x238);
    const auto required = native_field<std::uint8_t>(tactic, 0xD);
    if (!troop || !(required & 0xFB) || required == troop)
      return false; // Already admitted by the stock tab filter.
  }

  // The popup checked each row before building its pages. On the first pass
  // the unavailable list is still local to the caller; later passes own it.
  const auto *unavailable = initial_tactic_unavailable_list;
  if (!unavailable)
    unavailable = native_field<const std::uint32_t *>(popup, 0x2F0);
  if (!unavailable)
    return false;

  auto *module = reinterpret_cast<void *>(native_ui_module);
  auto **heads = native_field<void **>(module, 0x34C8630);
  const auto index = *unavailable;
  if (!heads || index >= native_field<std::uint32_t>(module, 0x34C8660))
    return false;

  for (auto **node = static_cast<void **>(heads[index]); node; node = static_cast<void **>(node[1]))
    if (node[0] == row)
      return false;
  return true;
}

// 통합치트(게임 폴더의 hid.dll)가 올라와 있으면 참. 시스템 hid.dll 은 따지지 않는다.
void install_tactic_tab_site(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  // 이 자리(1DDEE96·1E0841A)는 통합치트 「기재로 열린 전법을 사용 가능 탭에 표시」가 같은 바이트를 고친다.
  // 같은 바이트는 함께 고칠 수 없고 하는 일도 같으니, 통합치트가 있으면 표시는 그쪽 설정에 맡긴다.
  if (overlay_cheat_present()) {
    log_trait(L"전법 사용가능 목록 연결: 통합치트가 있어 그쪽 「기재로 열린 전법 표시」 설정을 따릅니다.");
    return;
  }

  const auto site = module + 0x1DDEE96;
  const auto first_build = module + 0x1E0841A;
  const auto count_result = module + 0x1D9E510;
  const auto count_next = module + 0x1D9E517;
  const auto count_done = module + 0x1D9E520;
  const auto include = module + 0x1DDEF12;
  const auto filter = module + 0x1DDEE9E;
  constexpr std::uint8_t expected[]{0x41, 0x0F, 0xB6, 0x85, 0x38, 0x02, 0, 0};
  constexpr std::uint8_t first_expected[]{0xE8, 0xD1, 0x68, 0xFD, 0xFF};
  constexpr std::uint8_t count_expected[]{0x84, 0xC0, 0x75, 0x03, 0x41, 0xFF, 0xC6};

  // Use the page builder's shadow space, then either insert the available row
  // or resume the game's troop and ship filters.
  std::uint8_t code[]{
      0x48, 0x8B, 0xD7,                              // mov rdx, rdi (row)
      0x49, 0x8B, 0xCD,                              // mov rcx, r13 (popup)
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,            // mov rax, allow_tactic_in_first_tab
      0xFF, 0xD0,                                    // call rax
      0x84, 0xC0,                                    // test al, al
      0x74, 0x0E,                                    // je original filter
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] to row insertion
      0x48, 0x8B, 0x0F,                              // restore rcx from the row in rdi
      0x41, 0x0F, 0xB6, 0x85, 0x38, 0x02, 0, 0,      // movzx eax, byte ptr [r13 + 238h]
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0  // jmp [rip] to original filter
  };

  std::uint8_t first_code[]{
      0x48, 0x8B, 0x54, 0x24, 0x58,                   // mov rdx, [rsp + 58h] (unavailable list handle)
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0  // jmp [rip] to build_first_tactic_tab
  };

  // The HUD consumes only a threshold test: the selected target needs one
  // tactic, otherwise the button needs two. Stop as soon as it can be enabled.
  std::uint8_t count_code[]{
      0x84, 0xC0,                                    // test al, al (deployment result)
      0x75, 0x15,                                    // jne advance
      0x41, 0xFF, 0xC6,                              // inc r14d (available count)
      0x45, 0x84, 0xE4,                              // test r12b, r12b
      0x74, 0x07,                                    // je compare with two
      0x45, 0x3B, 0xF5,                              // cmp r14d, r13d
      0x73, 0x16,                                    // jae count done
      0xEB, 0x06,                                    // jmp advance
      0x41, 0x83, 0xFE, 0x02,                        // cmp r14d, 2
      0x73, 0x0E,                                    // jae count done
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] to native iterator advance
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0  // jmp [rip] to count done
  };

  const auto stub = pw::allocate_code_near(site, sizeof(code) + sizeof(first_code) + sizeof(count_code));
  if (!stub) {
    log_trait(L"전법 사용가능 목록 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto callback = reinterpret_cast<std::uintptr_t>(&allow_tactic_in_first_tab);
  const auto first_callback = reinterpret_cast<std::uintptr_t>(&build_first_tactic_tab);
  std::memcpy(code + 8, &callback, sizeof(callback));
  std::memcpy(code + 28, &include, sizeof(include));
  std::memcpy(code + 53, &filter, sizeof(filter));
  std::memcpy(first_code + 11, &first_callback, sizeof(first_callback));
  std::memcpy(count_code + 31, &count_next, sizeof(count_next));
  std::memcpy(count_code + 45, &count_done, sizeof(count_done));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  std::memcpy(reinterpret_cast<void *>(stub + sizeof(code)), first_code, sizeof(first_code));
  const auto count_stub = stub + sizeof(code) + sizeof(first_code);
  std::memcpy(reinterpret_cast<void *>(count_stub), count_code, sizeof(count_code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub),
                        sizeof(code) + sizeof(first_code) + sizeof(count_code));

  std::uint8_t jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90};
  std::uint8_t first_call[]{0xE8, 0, 0, 0, 0};
  std::uint8_t count_jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90};
  const auto relative = static_cast<std::int32_t>(stub - (site + 5));
  const auto first_relative = static_cast<std::int32_t>(stub + sizeof(code) - (first_build + 5));
  const auto count_relative = static_cast<std::int32_t>(count_stub - (count_result + 5));
  std::memcpy(jump + 1, &relative, sizeof(relative));
  std::memcpy(first_call + 1, &first_relative, sizeof(first_relative));
  std::memcpy(count_jump + 1, &count_relative, sizeof(count_relative));

  const pw::CodePatch patches[]{
      {site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(jump))},
      {first_build, std::as_bytes(std::span(first_expected)), std::as_bytes(std::span(first_call))},
      {count_result, std::as_bytes(std::span(count_expected)), std::as_bytes(std::span(count_jump))},
  };

  const auto result = pw::commit_code_patches(patches);
  if (pw::code_patch_succeeded(result)) {
    tactic_tab_installed = true;
    log_trait(L"전법 사용가능 목록 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"전법 사용가능 목록 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

struct TacticAreaExecution {
  void **context;
  void *expanded_self_effect = nullptr;
  void *extinguish_target = nullptr;
};

thread_local TacticAreaExecution *tactic_area_execution = nullptr;

std::uint8_t check_tactic_recipient(void *caster, void *tile, std::uint8_t target, std::uint8_t visible_only) {
  const auto original = reinterpret_cast<decltype(&check_tactic_recipient)>(tactic_recipient_hook.original);
  const auto *execution = tactic_area_execution;
  if (target == 10 && execution && execution->expanded_self_effect &&
      execution->context[0xD] == execution->expanded_self_effect && execution->context[1] == caster &&
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x75A67B)
    target = 4; // Same side, including the caster.

  return original(caster, tile, target, visible_only);
}

void *build_tactic_range(void **entry, void *tiles, void *caster) {
  const auto original = reinterpret_cast<decltype(&build_tactic_range)>(tactic_range_hook.original);
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return original(entry, tiles, caster);

  auto *tactic = static_cast<std::byte *>(entry[0]);
  const auto rank = native_field<std::uint32_t>(entry, 8);
  if (rank < 1 || rank > 3)
    return original(entry, tiles, caster);

  const auto offset = 0x10 + (rank - 1) * 0x22;
  const int minimum = native_field<std::uint8_t>(tactic + offset, 3);
  const int maximum = native_field<std::uint8_t>(tactic + offset, 4);
  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  std::int64_t delta = 0;
  bool allow_self = false;

  if (guard && read_battle_stat_unit(caster, unit.self)) {
    unit.tactic = native_field<std::uint8_t>(tactic, 8);
    unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
    count_battle_sides(unit.self.side, unit);
    delta = dispatch_battle_stat(10, maximum, unit);

    const auto target = native_field<std::uint8_t>(tactic + offset, 8);
    if (minimum > 0 && (target == 4 || target == 6))
      allow_self = dispatch_battle_stat(17, minimum, unit) > 0;
  }

  if (guard)
    guard.unlock();
  const auto change = std::clamp<std::int64_t>(delta, (std::min)(0, minimum - maximum), 255 - maximum);
  if (!change && !allow_self)
    return original(entry, tiles, caster);

  // The range builder reads only the definition pointer and rank from the entry.
  alignas(void *) std::byte definition[0x10 + 3 * 0x22];
  std::memcpy(definition, tactic, sizeof(definition));
  if (allow_self)
    definition[offset + 3] = std::byte{0};
  definition[offset + 4] = static_cast<std::byte>(maximum + change);
  alignas(void *) std::byte range_entry[2 * sizeof(void *)];

  std::memcpy(range_entry, entry, sizeof(range_entry));
  native_field<void *>(range_entry, 0) = definition;
  return original(reinterpret_cast<void **>(range_entry), tiles, caster);
}

std::uint8_t *apply_tactic_hit(void **context, std::uint8_t *result, void **tile) {
  const auto original = reinterpret_cast<decltype(&apply_tactic_hit)>(tactic_hit_hook.original);
  auto *out = original(context, result, tile);
  if ((*out != 1 && *out != 5 && *out != 6) ||
      !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return out;

  // The executor visits each cell separately for each effect. Only a successful
  // primary hit may request ignition, and only flammable terrain can catch fire.
  if (context[0xD] != static_cast<std::byte *>(context[2]) + 6 || native_field<std::uint8_t>(tile, 0x38))
    return out;

  auto *terrain = tile[2];
  if (!terrain || !reinterpret_cast<bool (*)(void *)>((*reinterpret_cast<void ***>(terrain))[9])(terrain))
    return out;

  const auto flammability = native_field<std::uint8_t>(terrain, 0x11);
  if (flammability != 1 && flammability != 2)
    return out;

  auto *caster = context[1];
  auto *tactic = *static_cast<void **>(context[0]);
  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(caster, unit.self))
    return out;

  read_battle_stat_unit(context[0x18], unit.opponent);
  unit.tactic = native_field<std::uint8_t>(tactic, 8);
  unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  count_battle_sides(unit.self.side, unit);
  if (dispatch_battle_stat(9, 0, unit) <= 0)
    return out;

  guard.unlock();

  auto *model = native_field<void *>(caster, 8);
  auto *owner = native_field<void **>(model, 0x10);
  auto *root = static_cast<std::byte *>(*owner);
  auto *services = native_field<void *>(root, 0x50);
  reinterpret_cast<void (*)(void *, void **)>(native_ui_module + 0x1E4AA20)(
      native_field<void *>(services, 0x100), tile);

  if (auto *event = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1D66760)(root + 0xA8)) {
    // WarFireDirection, as queued by the game's ignition effect (1D6B260).
    if (native_field<std::uint8_t>(event, 0x60))
      reinterpret_cast<void (*)(void *, int)>((*reinterpret_cast<void ***>(event))[0])(event, 0);
    native_field<std::uintptr_t>(event, 0) = native_ui_module + 0x2704DA8;
    native_field<void **>(event, 8) = owner;
    native_field<std::uint64_t>(event, 0x10) = native_field<std::uint64_t>(tile[0], 0);
    native_field<int>(event, 0x18) = 1;
    native_field<std::uint8_t>(event, 0x60) = 1;
  }

  return out;
}

std::uint8_t resolve_tactic_area(void **entry, void *caster, void *effect) {
  const auto original = reinterpret_cast<decltype(&resolve_tactic_area)>(tactic_area_hook.original);
  const auto area = original(entry, caster, effect);
  if (!tactic_area_watchers.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return area;

  auto *tactic = static_cast<std::byte *>(entry[0]);
  const auto rank = native_field<std::uint32_t>(entry, 8);
  if (rank < 1 || rank > 3)
    return area;

  const auto *primary = tactic + 0x16 + (rank - 1) * 0x22;
  const bool secondary = effect == primary + 0xE && native_field<std::uint16_t>(effect, 0) == 31 &&
                         native_field<std::uint16_t>(effect, 4) == 0;
  if (!secondary && (!area || effect != primary))
    return area;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(caster, unit.self))
    return area;

  unit.tactic = native_field<std::uint8_t>(tactic, 8);
  unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  unit.step_cost = secondary;
  count_battle_sides(unit.self.side, unit);

  const auto proposed = dispatch_battle_stat(8, area, unit);
  // Keep target type 10 so the executor centers on the caster. Widen only
  // the recipient check inside the actual application of this primary effect.
  if (auto *execution = tactic_area_execution; proposed == 9 && execution &&
      execution->context[0] == entry && execution->context[1] == caster && execution->context[0xD] == effect &&
      native_field<std::uint8_t>(effect, 2) == 10)
    execution->expanded_self_effect = effect;
  return proposed ? static_cast<std::uint8_t>(proposed) : area;
}

std::uint8_t tactic_area(void **entry, void *caster, void *effect) {
  const auto pattern = resolve_tactic_area(entry, caster, effect);
  auto *execution = tactic_area_execution;
  if (tactic_log_running && execution && execution->context[0] == entry && execution->context[1] == caster)
    log_tactic_mask(execution->context, effect, pattern);

  return pattern;
}

struct TacticEnvironmentScope;
thread_local TacticEnvironmentScope *tactic_environment_scope = nullptr;

struct TacticEnvironmentScope {
  TacticEnvironmentScope *previous = tactic_environment_scope;
  void *primary_effect = nullptr;
  std::vector<void *> activators;
  BattleActivations activations;
  BattleActivations *execution;

  TacticEnvironmentScope(void **entry, void *caster, void *level = nullptr, BattleActivations *execution = nullptr)
      : execution(execution) {
    tactic_environment_scope = nullptr;
    if (!entry || !caster || !tactic_environment_watchers.load(std::memory_order_relaxed) || battle_stat_dispatching)
      return;

    auto *tactic = static_cast<std::byte *>(entry[0]);
    const auto rank = native_field<std::uint32_t>(entry, 8);
    if (!tactic || rank < 1 || rank > 3)
      return;

    if (!level)
      level = tactic + 0x10 + (rank - 1) * 0x22;
    auto *effect = static_cast<std::byte *>(level) + 6;
    const auto condition = native_field<std::uint16_t>(effect, 0);
    if (condition != 9 && (condition < 25 || condition > 29))
      return;

    std::unique_lock guard(dispatch_lock, std::try_to_lock);
    BattleStatUnit unit{};
    if (!guard || !read_battle_stat_unit(caster, unit.self))
      return;

    unit.tactic = native_field<std::uint8_t>(tactic, 8);
    unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
    count_battle_sides(unit.self.side, unit);
    if (dispatch_battle_stat(6, condition, unit, execution ? &activations : nullptr) > 0) {
      primary_effect = effect;
      tactic_environment_scope = this;
    }
  }

  ~TacticEnvironmentScope() { tactic_environment_scope = previous; }
};

void *create_tactic_effect(void *storage, void *effect) {
  const auto original = reinterpret_cast<void *(*)(void *, void *)>(tactic_effect_factory_hook.original);
  auto *scope = tactic_environment_scope;
  if (!scope)
    return original(storage, effect);

  // The factory reuses its storage for the secondary effect. Keep the original
  // activator for damage and animation, and tag only the primary instance.
  std::erase(scope->activators, storage);
  auto *activator = original(storage, effect);
  if (activator && effect == scope->primary_effect)
    scope->activators.push_back(activator);

  return activator;
}

template <ui_detail::Hook &hook>
std::uint64_t check_tactic_effect_environment(void *activator, void *target) {
  const auto original = reinterpret_cast<std::uint64_t (*)(void *, void *)>(hook.original);
  auto *scope = tactic_environment_scope;
  if (!target || !scope ||
      std::find(scope->activators.begin(), scope->activators.end(), activator) == scope->activators.end())
    return original(activator, target);

  // The script's permission alone is not a use of the trait. The stock
  // predicate must reject the actual target.
  if (!scope->activations.entries.empty() && original(activator, target) != 0) {
    for (auto &activation : scope->activations.entries)
      scope->execution->add(std::move(activation));
    scope->activations.entries.clear();
  }

  return 0; // Both terrain and weather predicates return a rejection reason, or 0 to allow.
}

template <ui_detail::Hook &hook, typename... Args>
std::uint64_t check_tactic_environment(void **entry, void *caster, Args... args) {
  const auto original = reinterpret_cast<std::uint64_t (*)(void **, void *, Args...)>(hook.original);
  const TacticEnvironmentScope scope(entry, caster);
  return original(entry, caster, args...);
}

void tactic_affected_cells(void *caster, void **entry, void *cell, void *target, void *affected, void *blocked) {
  const auto original = reinterpret_cast<decltype(&tactic_affected_cells)>(tactic_affected_cells_hook.original);
  const TacticEnvironmentScope scope(entry, caster);
  original(caster, entry, cell, target, affected, blocked);
}

// 전법 실행(1E0FE40 의 호출)에서 왔는지. 통합치트 「추가 기재」는 이 호출을 자기 코드(따로 잡은 메모리)로 바꿔
// 그 안에서 원본을 부른다. 그때 돌아올 주소는 1E0FE45 가 아니라 그 메모리 안이다(12-11: 전법 기록 0줄,
// 우리 전법 효과 35·38 도 함께 빠짐).
bool from_tactic_execute_site(std::uintptr_t return_address) {
  if (return_address == native_ui_module + 0x1E0FE45)
    return true;

  const auto *site = reinterpret_cast<const std::uint8_t *>(native_ui_module + 0x1E0FE40);
  if (site[0] != 0xE8)
    return false;

  const auto target = reinterpret_cast<std::uintptr_t>(site) + 5 + *reinterpret_cast<const std::int32_t *>(site + 1);
  if (target == native_ui_module + 0x1E0F3D0)
    return false;

  MEMORY_BASIC_INFORMATION patched{}, caller{};
  return VirtualQuery(reinterpret_cast<void *>(target), &patched, sizeof(patched)) &&
         VirtualQuery(reinterpret_cast<void *>(return_address), &caller, sizeof(caller)) &&
         patched.AllocationBase && patched.AllocationBase == caller.AllocationBase;
}

bool prepare_tactic_effects(void **context) {
  const auto original = reinterpret_cast<decltype(&prepare_tactic_effects)>(tactic_prepare_hook.original);
  auto *command = tactic_command;
  const bool executing = from_tactic_execute_site(reinterpret_cast<std::uintptr_t>(_ReturnAddress()));
  const auto activations = executing && command && native_field<void *>(command->state, 8) == context[1]
                               ? &command->activations : nullptr;
  const TacticEnvironmentScope scope(static_cast<void **>(context[0]), context[1], context[2], activations);
  TacticAreaExecution execution{context};
  auto *previous = std::exchange(tactic_area_execution, &execution);
  const auto previous_activations = std::exchange(combat_activations, activations);
  const auto previous_status = std::exchange(resolving_tactic_status, executing);
  BattleStatUnit committed{};
  int logged_tactic = -1;
  std::vector<TacticLogUnit> logged_before;

  // 진단: 전투마다 처음 불릴 때 한 번, 실제 실행 판정과 시전자 유무를 남긴다(12-11 전법 기록 0줄 원인 찾기).
  static std::uint64_t first_call_session = ~0ull;
  if (first_call_session != battle_session_id) {
    first_call_session = battle_session_id;
    wchar_t text[48];
    swprintf_s(text, L" 돌아올 곳 %llX", static_cast<unsigned long long>(
        reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module));
    log_trait(std::wstring(L"전장 전법 효과 준비 첫 호출 실행 ") + (executing ? L"1" : L"0") + L" 시전자 " +
              (context[1] ? L"있음" : L"없음") + text);
  }

  if (executing && context[1]) {
    auto **entry = static_cast<void **>(context[0]);
    logged_tactic = entry && entry[0] ? native_field<std::uint8_t>(entry[0], 8) : 0;
    logged_before = tactic_log_snapshot(context[1]);
    tactic_log_statuses.clear();

    const auto aim = native_field<AiBattlePoint>(context, 0x18);
    tactic_log_aim = aim;
    tactic_log_rank = entry ? native_field<int>(entry, 8) : 0;
    tactic_log_area = L" aim=" + std::to_wstring(aim.x) + L"," + std::to_wstring(aim.y) + L" rank=" +
                      std::to_wstring(entry ? native_field<int>(entry, 8) : 0);

    if (entry && entry[0] && tactic_log_rank>=1 && tactic_log_rank<=3) {
      auto *primary=static_cast<std::byte *>(entry[0])+0x16+(tactic_log_rank-1)*0x22;
      tactic_log_area+=L" effect="+std::to_wstring(native_field<std::uint16_t>(primary,0))+
          L" target_kind="+std::to_wstring(native_field<std::uint8_t>(primary,2))+
          L" secondary_effect="+std::to_wstring(native_field<std::uint16_t>(primary,0xE))+
          L" secondary_target="+std::to_wstring(native_field<std::uint8_t>(primary,0x10));
    }

    tactic_log_running = true;
  }

  if (executing && battle_stat_watched.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
    auto **entry = static_cast<void **>(context[0]);
    if (entry && entry[0] && read_battle_stat_unit(context[1], committed.self)) {
      committed.tactic = native_field<std::uint8_t>(entry[0], 8);
      committed.tactic_kind = native_field<std::uint8_t>(entry[0], 0xC);
    }
  }

  // The battle state machine advances to the next phase only on success.
  std::vector<BattleStatUnit> defenses;
  auto *previous_defenses = std::exchange(defense_commits, executing ? &defenses : nullptr);
  const bool success = original(context);
  defense_commits = previous_defenses;
  resolving_tactic_status = previous_status;
  combat_activations = previous_activations;
  tactic_area_execution = previous;
  tactic_log_running = false;
  if (logged_tactic >= 0)
    write_tactic_log(context[1], logged_tactic, success, logged_before);

  if (success && committed.self.present) {
    std::unique_lock guard(dispatch_lock, std::try_to_lock);
    if (guard) {
      dispatch_battle_stat(35, 0, committed);
      for (const auto &defense : defenses)
        dispatch_battle_stat(38, 0, defense);
    }
  }

  return success;
}

void sync_soldier_table();

std::uint64_t initialize_tactic_list(void **list) {
  const auto original = reinterpret_cast<std::uint64_t (*)(void **)>(tactic_list_hook.original);
  // 저장을 곧바로 불러와 병종 자료 읽기 훅보다 부대가 먼저 만들어진 경우, 우리 병종 기록 내용을 여기서라도 채운다.
  sync_soldier_table();
  const auto result = original(list);
  const bool watch_uses = tactic_uses_watchers.load(std::memory_order_relaxed) != 0;
  const bool watch_stats = battle_stat_watched.load(std::memory_order_relaxed);
  if (!result || (!watch_uses && !watch_stats) || battle_stat_dispatching)
    return result;

  // The list has its owning unit at +0. Only the roster is needed while the model is being built.
  std::lock_guard guard(dispatch_lock);
  BattleStatUnit record{};
  read_battle_stat_officers(native_field<void *>(list[0], 8), record.self);
  if (watch_stats) {
    auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8);
    auto **tactics = reinterpret_cast<void **>(static_cast<std::byte *>(root) + 0x5454D8);
    std::array<bool, 256> listed{};
    for (auto *entry = static_cast<std::byte *>(list[1]); entry != list[2]; entry += 0x28)
      listed[native_field<std::uint8_t>(native_field<void *>(entry, 0), 8)] = true;

    for (auto *tactic : std::span(tactics, 0x97)) {
      if (!tactic)
        continue;

      record.tactic = native_field<std::uint8_t>(tactic, 8);
      if (listed[record.tactic])
        continue;

      record.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
      const bool siege = record.tactic_kind == 8;
      if (siege && !reinterpret_cast<bool (*)(void *)>((*reinterpret_cast<void ***>(tactic))[9])(tactic))
        continue;

      const auto uses = siege ? dispatch_battle_stat(12, 0, record) : dispatch_battle_stat(21, 0, record);
      if (uses <= 0)
        continue;

      auto *begin = static_cast<std::byte *>(list[1]);
      auto *end = static_cast<std::byte *>(list[2]);
      auto *entry = end;
      const int index = static_cast<int>((reinterpret_cast<std::uintptr_t>(end) -
                                          reinterpret_cast<std::uintptr_t>(begin)) / 0x28);

      if (end == list[3]) {
        entry = reinterpret_cast<std::byte *(*)(void **, void *)>(native_ui_module + 0x75AA50)(list + 1, end);
      } else {
        std::memset(entry, 0, 0x28);
        list[2] = entry + 0x28;
      }

      native_field<void *>(entry, 0) = tactic;
      native_field<int>(entry, 8) = 1;
      native_field<int>(entry, 0xC) = index;
      native_field<int>(entry, 0x10) = siege ? 1 : static_cast<int>((std::min)(uses, std::int64_t{INT32_MAX}));
      listed[record.tactic] = true;
    }
  }

  auto *end = static_cast<std::byte *>(list[2]);
  bool has_bow_tactic = false;

  for (auto *entry = static_cast<std::byte *>(list[1]); entry != end; entry += 0x28) {
    auto *tactic = native_field<void *>(entry, 0);
    record.tactic = native_field<std::uint8_t>(tactic, 8);
    record.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
    has_bow_tactic |= record.tactic_kind == 3;

    if (watch_uses) {
      auto &uses = native_field<int>(entry, 0x10);
      const auto delta = dispatch_battle_stat(5, uses, record);
      uses += static_cast<int>(std::clamp(delta, -static_cast<std::int64_t>(uses),
                                        static_cast<std::int64_t>((std::numeric_limits<int>::max)()) - uses));
    }

    if (!watch_stats || record.tactic_kind != 8)
      continue;

    const auto rank = native_field<std::uint32_t>(entry, 8);
    const auto primary = 0x16 + (rank - 1) * 0x22;
    if (native_field<std::uint16_t>(tactic, primary) != 5)
      continue;

    const auto power = native_field<std::int16_t>(tactic, primary + 4);
    const auto delta = dispatch_battle_stat(13, power, record);
    const auto adjusted = power + std::clamp<std::int64_t>(delta, -power, 32767 - power);
    if (!delta || adjusted <= 0)
      continue;

    // Siege definitions are value records with a vtable pointer. Intern the
    // variants so native lists can retain a stable pointer across recalculations.
    struct alignas(void *) SiegeDefinition {
      std::array<std::byte, 0x80> bytes;
    };

    static std::deque<SiegeDefinition> variants;
    SiegeDefinition modified;
    std::memcpy(modified.bytes.data(), tactic, modified.bytes.size());
    native_field<std::uint8_t>(modified.bytes.data(), primary + 2) = 3; // Enemy units or buildings.
    native_field<std::int16_t>(modified.bytes.data(), primary + 4) = static_cast<std::int16_t>(adjusted);
    auto found = std::find_if(variants.begin(), variants.end(), [&](const auto &variant) {
      return variant.bytes == modified.bytes;
    });

    if (found == variants.end()) {
      variants.push_back(modified);
      native_field<void *>(entry, 0) = variants.back().bytes.data();
    } else {
      native_field<void *>(entry, 0) = found->bytes.data();
    }
  }

  if (watch_stats)
    dispatch_battle_stat(37, has_bow_tactic ? 1 : 0, record);
  return result;
}

void **tactic_burning_tile(void *recipient) {
  if (!recipient || !reinterpret_cast<bool (*)(void *)>((*reinterpret_cast<void ***>(recipient))[14])(recipient))
    return nullptr;

  auto *model = native_field<std::byte *>(recipient, 8);
  auto **tile = native_field<void **>(model, 0x40);
  if (!tile || tile[3] != recipient)
    return nullptr;

  const auto has_status = reinterpret_cast<bool (*)(void *, std::uint8_t)>(native_ui_module + 0x1E27D60);
  return native_field<std::uint8_t>(tile, 0x38) || has_status(model + 0x228, 4) ? tile : nullptr;
}

bool can_extinguish_with_tactic(void *caster, void *recipient, void *tactic) {
  if (!battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return false;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit unit{};
  if (!guard || !read_battle_stat_unit(caster, unit.self) || !read_battle_stat_unit(recipient, unit.opponent) ||
      unit.self.side != unit.opponent.side)
    return false;

  unit.tactic = native_field<std::uint8_t>(tactic, 8);
  unit.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
  count_battle_sides(unit.self.side, unit);

  return dispatch_battle_stat(18, 1, unit) > 0;
}

std::uint8_t check_treatment_target(void *effect, void **tile) {
  const auto original = reinterpret_cast<decltype(&check_treatment_target)>(treatment_target_hook.original);
  const auto reason = original(effect, tile);
  auto *execution = tactic_area_execution;
  if (!reason || !execution || !resolving_tactic_status ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x75A68F)
    return reason;

  auto *recipient = tile[3];
  auto **context = execution->context;
  if (!tactic_burning_tile(recipient) ||
      !can_extinguish_with_tactic(context[1], recipient, *static_cast<void **>(context[0])))
    return reason;

  execution->extinguish_target = recipient;
  return 0;
}

template <ui_detail::Hook &hook>
std::uint8_t *apply_tactic_effect(void *effect, std::uint8_t *result, void *caster, void *recipient,
                                 std::uint32_t power, std::uint64_t context, void *tactic) {
  using Original = std::uint8_t *(*)(void *, std::uint8_t *, void *, void *, std::uint32_t, std::uint64_t, void *);
  const auto original = reinterpret_cast<Original>(hook.original);
  // The battle executor calls these unit-effect methods directly at 1E0EF6A.
  // Status 2 leaves the affected unit unchanged and lets the executor process other targets.
  if (tactic && recipient && tactic_receive_watchers.load(std::memory_order_relaxed) && !battle_stat_dispatching) {
    std::unique_lock guard(dispatch_lock, std::try_to_lock);
    BattleStatUnit record{};
    if (guard && read_battle_stat_unit(recipient, record.self) &&
        reinterpret_cast<bool (*)(void *)>((*reinterpret_cast<void ***>(recipient))[14])(recipient)) {
      record.tactic = native_field<std::uint8_t>(tactic, 8);
      record.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
      if (caster == recipient)
        record.opponent = record.self;
      else
        read_battle_stat_unit(caster, record.opponent);
      count_battle_sides(record.self.side, record);

      if (dispatch_battle_stat(4, 1, record, combat_activations) < 0) {
        *result = 2; // The game's no-effect result for a valid unit.
        return result;
      }
    }
  }

  // Healing and morale tactics take their strength here; mods may scale it (kind 41, TacticPower).
  if constexpr (&hook == &soldier_heal_hook || &hook == &morale_tactic_hook) {
    if (tactic && recipient && caster && power > 0 && !battle_stat_dispatching) {
      std::unique_lock guard(dispatch_lock, std::try_to_lock);
      BattleStatUnit record{};
      if (guard && read_battle_stat_unit(caster, record.self)) {
        record.tactic = native_field<std::uint8_t>(tactic, 8);
        record.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
        if (caster == recipient)
          record.opponent = record.self;
        else
          read_battle_stat_unit(recipient, record.opponent);
        count_battle_sides(record.self.side, record);

        const auto delta =
            dispatch_battle_stat(41, static_cast<int>((std::min)(power, std::uint32_t{INT32_MAX})), record);
        power = static_cast<std::uint32_t>(std::clamp<std::int64_t>(std::int64_t{power} + delta, 0, INT32_MAX));
      }
    }
  }

  auto *out = original(effect, result, caster, recipient, power, context, tactic);
  if constexpr (&hook == &abnormal_state_end_hook) {
    if (tactic && resolving_tactic_status && tactic_area_execution && (*out == 1 || *out == 2)) {
      auto *execution = tactic_area_execution;
      const bool allowed = std::exchange(execution->extinguish_target, nullptr) == recipient;
      if (auto **tile = tactic_burning_tile(recipient);
          tile && (allowed || can_extinguish_with_tactic(caster, recipient, tactic))) {
        // If there was no status to clear, the stock method did not roll for treatment.
        if (*out == 2) {
          const auto chance = reinterpret_cast<int (*)(void *, void *, void *, void *)>(native_ui_module + 0x1D79760);
          const auto roll = reinterpret_cast<bool (*)(int, void *, void *)>(native_ui_module + 0x1D79080);
          if (!roll(chance(static_cast<std::byte *>(effect) + 8, caster, recipient, tactic), caster, recipient))
            return out;
        }

        auto *model = native_field<void *>(recipient, 8);
        auto **owner = native_field<void **>(model, 0x10);
        auto *root = static_cast<std::byte *>(*owner);
        auto *fire = native_field<void *>(native_field<void *>(root, 0x50), 0x100);
        const auto extinguish = reinterpret_cast<void (*)(void *, void **, std::uint8_t)>(native_ui_module + 0x1E4A900);
        extinguish(fire, tile, 1);
        extinguish(fire, tile, 1); // The first call clears the tile; the second clears the unit's burning status.

        if (auto *event = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1D66760)(root + 0xA8)) {
          if (native_field<std::uint8_t>(event, 0x60))
            reinterpret_cast<void (*)(void *, int)>((*reinterpret_cast<void ***>(event))[0])(event, 0);
          native_field<std::uintptr_t>(event, 0) = native_ui_module + 0x2704E18;
          native_field<void **>(event, 8) = owner;
          native_field<std::uint64_t>(event, 0x10) = native_field<std::uint64_t>(tile[0], 0);
          native_field<int>(event, 0x18) = 1;
          native_field<std::uint8_t>(event, 0x60) = 1;
        }

        *out = 1;
      }
    }
  }

  return out;
}

std::optional<std::int64_t> invoke_battle_stat_service(Operation operation, std::uint64_t target,
                                                       std::int64_t argument, void *data, std::uint32_t bytes) {
  if (operation == Operation::WatchBattleStat) {
    battle_stat_watched.store(target != 0);
    return 0;
  }

  if (operation == Operation::WatchTacticReceive || operation == Operation::WatchTacticUses ||
      operation == Operation::WatchTacticEnvironment || operation == Operation::WatchTacticArea) {
    auto &watchers = operation == Operation::WatchTacticArea ? tactic_area_watchers
                   : operation == Operation::WatchTacticEnvironment ? tactic_environment_watchers
                   : operation == Operation::WatchTacticUses ? tactic_uses_watchers : tactic_receive_watchers;
    if (target)
      watchers.fetch_add(1, std::memory_order_relaxed);
    else
      watchers.fetch_sub(1, std::memory_order_relaxed);
    return 0;
  }

  if (operation != Operation::AddBattleStat && operation != Operation::ReadBattleStatUnit &&
      operation != Operation::QueueTacticActivation)
    return std::nullopt;
  if ((script_callback_event != Event::BattleStatRequested && script_callback_event != Event::TacticReceiveRequested &&
       script_callback_event != Event::TacticUsesRequested &&
       script_callback_event != Event::TacticEnvironmentRequested &&
       script_callback_event != Event::TacticAreaRequested) ||
      !battle_stat_dispatching || !battle_stat_unit)
    return static_cast<int>(Status::InvalidBinding);

  if (operation == Operation::ReadBattleStatUnit) {
    if (!data || bytes != sizeof(BattleStatUnit) || target)
      return static_cast<int>(Status::InvalidApi);

    *static_cast<BattleStatUnit *>(data) = *battle_stat_unit;
    if (script_callback_event == Event::BattleStatRequested && battle_stat_unit->self.present) {
      if (auto *root = battle_stat_root())
        static_cast<BattleStatUnit *>(data)->self.battle_day =
            read_native<std::uint8_t>(static_cast<std::byte *>(root) + 0x28).value_or(0);
    }

    return requested_battle_activations ? 1 : 0;
  }

  if (operation == Operation::QueueTacticActivation) {
    if (!requested_battle_activations)
      return static_cast<int>(Status::InvalidBinding);
    if (target > 0xFFFFFFFF || argument < 0 || argument > 512 || !data ||
        bytes < sizeof(wchar_t) || bytes > (512 + 128) * sizeof(wchar_t) ||
        bytes % sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);

    const auto *speech = static_cast<const wchar_t *>(data);
    const auto characters = bytes / sizeof(wchar_t);
    const auto speech_size = argument ? static_cast<std::size_t>(argument) : characters;
    if (speech_size > 512 || speech_size > characters)
      return static_cast<int>(Status::InvalidApi);

    const auto length = wcsnlen_s(speech, speech_size);
    if (!length || length + 1 != speech_size)
      return static_cast<int>(Status::InvalidApi);

    std::wstring caption;
    if (argument) {
      const auto size = characters - speech_size;
      const auto *text = speech + speech_size;
      if (size < 2 || size > 128 || wcsnlen_s(text, size) + 1 != size)
        return static_cast<int>(Status::InvalidApi);

      caption.assign(text, size - 1);
    }

    const auto officer = static_cast<std::uint16_t>(target);
    const auto personality = static_cast<std::uint16_t>(target >> 16);
    if (!personality || !holds_battle_personality(battle_stat_unit->self.record, officer, personality))
      return static_cast<int>(Status::InvalidBinding);

    requested_battle_activations->add({officer, personality, std::wstring(speech, length), std::move(caption)});
    return 0;
  }

  const auto delta = static_cast<std::int64_t>(target);
  if (script_callback_event == Event::TacticAreaRequested) {
    if (delta != 3 && delta != 9)
      return static_cast<int>(Status::InvalidApi);
    if (!battle_stat_delta)
      battle_stat_delta = delta;
  } else if (script_callback_event == Event::TacticUsesRequested) {
    if (argument == 1)
      starting_tactic_uses_delta = (std::min)(starting_tactic_uses_delta.value_or(delta), delta);
    else
      battle_stat_delta = (std::min)(battle_stat_delta, delta);
  } else if (script_callback_event == Event::BattleStatRequested && argument == 1) {
    battle_stat_loss_prevented = true;
  } else {
    battle_stat_delta += delta;
  }

  return 0;
}
