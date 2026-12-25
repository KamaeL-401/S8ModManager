// WarTurnEndState step 14 finishes the original turn-end sequence and changes
// state. Keep these bindings separate from dialog selection and UI drafts.
struct BattleUnitRecord {
  std::uint64_t token, identity;
  std::uint32_t soldiers, capacity;
  std::uint16_t officers[3];
  std::uint16_t personalities[3][3];
  // Morale (unit model +80), the grid column and row of the unit's cell (flat-topped hexes
  // in columns; read 2026-11-09) and the side (slot +78: 0 attacking,
  // 1 defending).
  std::int32_t morale, x, y;
  std::uint8_t side;
  std::uint8_t reserved[3];
};

static_assert(sizeof(BattleUnitRecord) == 64);

void read_battle_unit_state(void *unit, BattleUnitRecord &record) {
  auto *model = native_field<void *>(unit, 8);
  if (!model)
    return;

  record.morale = native_field<std::uint8_t>(model, 0x80);
  // Model +40 is the unit's map cell (cell +10 is the terrain slot +48 returns); the cell
  // holds its column and row at +8 and +C.
  if (auto *cell = native_field<void *>(model, 0x40)) {
    record.x = native_field<std::int32_t>(cell, 8);
    record.y = native_field<std::int32_t>(cell, 0xC);
  }

  record.side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit);
}

struct BattleEventContext {
  std::uint64_t session, sequence, acting_unit;
  Event event;
  std::uint32_t reserved = 0;
  std::uint64_t world_session = 0;
};

static_assert(sizeof(BattleEventContext) == 40);

struct BattleUnitBinding {
  BattleUnitRecord record;
  void *unit;
};

ui_detail::Hook battle_turn_hook{}, battle_unit_end_hook{}, battle_select_hook{}, battle_destroy_hook{};
thread_local std::vector<BattleUnitBinding> *battle_units = nullptr;
thread_local const BattleEventContext *battle_context = nullptr;
std::atomic<std::uint64_t> battle_sequence{0};
std::uint64_t battle_session_id = 0, battle_session_epoch = 0, battle_unit_sequence = 0;
void *battle_session_root = nullptr, *battle_session_manager = nullptr;
std::unordered_map<void *, std::pair<void *, std::uint64_t>> battle_unit_ids;

struct BattleObjective {
  std::uint64_t actor, target;
};

std::vector<BattleObjective> battle_objectives;
bool battle_objectives_enabled();
thread_local LONGLONG battle_presentation_ticks = 0;

void clear_repeat_attack();
void recover_daily_battle_soldiers(void *actor);
bool recover_at_turn_start = false;
int last_recovery_day = 0;

void reset_battle_session() {
  last_recovery_day = 0;
  battle_objectives.clear();
  clear_repeat_attack();
  if (!battle_session_root)
    return;

  battle_session_root = nullptr;
  battle_session_manager = nullptr;
  battle_unit_ids.clear();
  ++battle_session_id;
  if (application_ready)
    dispatch_mod_event(Event::BattleSessionEnded, 0);
}

// Read these counters without breakpoints. Presentation time includes the
// player's dialogue wait and is excluded from script processing time.
struct BattleScriptTiming {
  std::atomic<std::uint64_t> calls{0};
  std::atomic<std::uint64_t> last_microseconds{0};
  std::atomic<std::uint64_t> maximum_microseconds{0};
  std::atomic<std::uint64_t> presentation_microseconds{0};
};

BattleScriptTiming battle_script_timing{};

bool holds_battle_personality(const BattleUnitRecord &unit, std::uint16_t officer, std::uint16_t personality) {
  for (unsigned member = 0; member < 3; ++member) {
    if (unit.officers[member] == officer)
      return std::find(std::begin(unit.personalities[member]), std::end(unit.personalities[member]), personality) !=
             std::end(unit.personalities[member]);
  }

  return false;
}

ui_detail::Hook battle_personality_page_hook{}, battle_personality_view_hook{};
thread_local std::wstring_view battle_personality_caption;
constexpr auto script_battle_caption = std::byte{2};

void *copy_battle_personality_page(void *allocator, void *list, void *next, std::byte *page) {
  const auto caption = battle_personality_caption;
  if (!caption.empty() &&
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0xAF369) {
    // Carry the script caption with the page to the dialogue thread.
    page[0x2180] = script_battle_caption;
    std::memcpy(page + 0x2182, caption.data(), caption.size() * sizeof(wchar_t));
    std::memset(page + 0x2182 + caption.size() * sizeof(wchar_t), 0, sizeof(wchar_t));
  }

  return reinterpret_cast<decltype(&copy_battle_personality_page)>(battle_personality_page_hook.original)(
      allocator, list, next, page);
}

void show_battle_personality_page(void *view, std::byte *page) {
  const auto original =
      reinterpret_cast<decltype(&show_battle_personality_page)>(battle_personality_view_hook.original);
  if (page[0x2180] != script_battle_caption) {
    original(view, page);
    return;
  }

  // The standalone caption widget draws another badge. Use the trait widget's own caption.
  page[0x2180] = std::byte{};
  original(view, page);
  page[0x2180] = script_battle_caption;
  if (auto *badge = native_field<void *>(view, 0x2508))
    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x13F8BF0)(
        badge, reinterpret_cast<const wchar_t *>(page + 0x2182));
}

void show_battle_personality(std::uint16_t officer, std::uint16_t personality, const wchar_t *speech,
                             std::wstring_view caption = {}) {
  if (!can_present_personality(personality))
    return;

  // The native battle dialogue resolves the portrait and configured voice, and
  // waits for presentation before returning.
  using ShowPersonality = void (*)(std::uint16_t, std::uint16_t, const wchar_t *,
                                  std::uint16_t, std::uintptr_t, std::uintptr_t, std::uintptr_t, bool);
  LARGE_INTEGER before{}, after{};
  QueryPerformanceCounter(&before);
  const auto previous = std::exchange(battle_personality_caption, caption);
  reinterpret_cast<ShowPersonality>(native_ui_module + 0xAF530)(
      personality, officer, speech, 0, 0, 0, 0, false);
  battle_personality_caption = previous;
  QueryPerformanceCounter(&after);
  battle_presentation_ticks += after.QuadPart - before.QuadPart;
}

std::optional<std::int64_t> invoke_battle_service(Operation operation, std::uint64_t target, std::int64_t argument,
                                                  void *data, std::uint32_t bytes) {
  if (operation == Operation::GetBattleContext) {
    if (!data || bytes != sizeof(BattleEventContext) || target || argument)
      return static_cast<int>(Status::InvalidApi);

    *static_cast<BattleEventContext *>(data) = battle_context && battle_context->session == battle_session_id
                                                 ? *battle_context : BattleEventContext{};
    return 0;
  }

  if (operation != Operation::ReadBattleUnits && operation != Operation::SetBattleSoldiers &&
      operation != Operation::ShowBattlePersonality && operation != Operation::ReadBattleSoldiers &&
      operation != Operation::AddBattleMorale)
    return std::nullopt;

  if (!battle_units || !battle_context)
    return static_cast<int>(Status::InvalidBinding);
  if (battle_context->session != battle_session_id)
    return static_cast<int>(Status::StaleSession);

  if (operation == Operation::ReadBattleUnits) {
    if (!data && !bytes)
      return battle_units->size();
    if (!data || bytes != battle_units->size() * sizeof(BattleUnitRecord))
      return static_cast<int>(Status::InvalidApi);

    auto *output = static_cast<BattleUnitRecord *>(data);
    for (const auto &binding : *battle_units)
      *output++ = binding.record;
    return battle_units->size();
  }

  const auto found = std::find_if(battle_units->begin(), battle_units->end(),
                                  [target](const auto &binding) { return binding.record.token == target; });
  if (found == battle_units->end())
    return static_cast<int>(Status::StaleSession);

  const auto identity = battle_unit_ids.find(found->unit);
  if (identity == battle_unit_ids.end() || identity->second.second != found->record.identity)
    return static_cast<int>(Status::StaleSession);

  // Morale belongs to the effect's whole side (a trait raising every ally's morale), so
  // it is open for any unit of the event. This follows the game's own morale effect
  // 1D69DB0 (caught writing the morale of a unit the 고무 tactic raised, 2026-11-09): the
  // morale object (slot +C0, model +78, morale at +8) is set through 1E41620 between the
  // unit's floor 1E40520 and the game's maximum (config +1AC8), then an entry of the
  // battle's popup queue (1D66760 via 750620 on [[model +10]] +A8) gets the unit and the
  // change: state 1 at +8, unit at +10, change at +18. That entry shows the rising or
  // falling morale over the unit.
  if (operation == Operation::AddBattleMorale) {
    if (data || bytes || argument < -100 || argument > 100)
      return static_cast<int>(Status::InvalidApi);

    using Slot = void *(*)(void *);
    auto *morale = reinterpret_cast<Slot>(native_ui_module + 0x1E3A5C0)(found->unit);
    auto *model = native_field<void *>(found->unit, 8);
    if (!morale || !model)
      return static_cast<int>(Status::StaleSession);

    const int current = native_field<std::uint8_t>(morale, 8);
    const int floor = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E40520)(native_field<void *>(morale, 0));
    auto *config = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x685840)();
    const int maximum = native_field<std::int32_t>(config, 0x1AC8);
    int next = current + static_cast<int>(argument);
    next = next >= maximum ? maximum : std::max(next, floor);
    reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1E41620)(morale, next);
    next = native_field<std::uint8_t>(morale, 8);
    found->record.morale = next;

    if (next != current) {
      auto *owner = native_field<void **>(model, 0x10);
      auto *queue = owner ? static_cast<std::byte *>(*owner) + 0xA8 : nullptr;
      auto *entry = queue ? reinterpret_cast<std::byte *(*)(void *)>(native_ui_module + 0x750620)(queue) : nullptr;
      if (entry && native_field<std::int32_t>(entry, 8) == 0) {
        native_field<void *>(entry, 0x10) = found->unit;
        native_field<std::int32_t>(entry, 0x18) = next - current;
        native_field<std::int32_t>(entry, 8) = 1;
      }
    }

    return next;
  }

  if (battle_context->acting_unit && found->record.identity != battle_context->acting_unit) {
    // 이동을 마친 구원 부대는 지정한 인접 아군의 병력만 회복할 수 있다.
    const auto actor = battle_context->acting_unit;
    const auto helper = std::ranges::find_if(*battle_units, [&](const auto &u) { return u.record.identity == actor; });
    if (operation == Operation::ShowBattlePersonality || !battle_objectives_enabled() ||
        helper == battle_units->end() || helper->record.side != found->record.side ||
        !helper->record.soldiers || !found->record.soldiers ||
        !std::ranges::any_of(battle_objectives, [&](const auto &g) {
          return g.actor == actor && g.target == found->record.identity;
        }))
      return static_cast<int>(Status::InvalidBinding);

    const auto &a = helper->record, &b = found->record;
    const int dx = a.x - b.x, dz = (a.y - a.x / 2) - (b.y - b.x / 2);
    if (std::max({std::abs(dx), std::abs(dz), std::abs(dx + dz)}) > 2 ||
        (operation == Operation::SetBattleSoldiers && argument < b.soldiers))
      return static_cast<int>(Status::InvalidBinding);
  }

  if (operation == Operation::ShowBattlePersonality) {
    if (argument < 0 || static_cast<std::uint64_t>(argument) > 0xFFFFFFFF || !data ||
        bytes < sizeof(wchar_t) || bytes > 1024 || bytes % sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);

    const auto *speech = static_cast<const wchar_t *>(data);
    const auto length = wcsnlen_s(speech, bytes / sizeof(wchar_t));
    const auto officer = static_cast<std::uint16_t>(argument);
    const auto personality = static_cast<std::uint16_t>(argument >> 16);

    if (!length || length + 1 != bytes / sizeof(wchar_t) || personality < 1 || personality > 254)
      return static_cast<int>(Status::InvalidApi);

    if (!holds_battle_personality(found->record, officer, personality))
      return static_cast<int>(Status::InvalidBinding);

    show_battle_personality(officer, personality, speech);
    return 0;
  }

  if (data || bytes || argument < 0 || argument > 65535 ||
      (operation == Operation::ReadBattleSoldiers && argument))
    return static_cast<int>(Status::InvalidApi);

  if (operation == Operation::ReadBattleSoldiers)
    return reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(found->unit);

  // The engine setter clamps to the current unit capacity.
  reinterpret_cast<void (*)(void *, unsigned)>(native_ui_module + 0x1E3A880)(
      found->unit, static_cast<unsigned>(argument));
  return 0;
}

void dispatch_battle_event(void *root, void *manager, Event event, void *selected_unit = nullptr) {
  if (!ensure_application())
    return;

  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = native_ui_publication.epoch.value;
  }

  if (root != battle_session_root || manager != battle_session_manager || epoch != battle_session_epoch) {
    reset_battle_session();
    battle_session_root = root;
    battle_session_manager = manager;
    battle_session_epoch = epoch;
    ++battle_session_id;
  }

  LARGE_INTEGER started{}, finished{};
  QueryPerformanceCounter(&started);

  auto *services = native_field<void *>(root, 0x50);
  auto *collection = native_field<void *>(services, 0x108);
  auto **begin = native_field<void **>(collection, 0x20);
  auto **end = native_field<void **>(collection, 0x28);
  const auto first = reinterpret_cast<std::uintptr_t>(begin);
  const auto last = reinterpret_cast<std::uintptr_t>(end);
  if (last < first || (last - first) % sizeof(void *) || (last - first) / sizeof(void *) > 60)
    return;

  // 통합치트의 일일 처리 뒤, 차례 시작 스크립트가 병력을 읽기 전에 한 번만 적용한다.
  const int day = native_field<int>(root, 0x28);
  const bool recover = recover_at_turn_start && event == Event::BattleTurnStarted &&
                       day > 1 && day > last_recovery_day;
  if (recover)
    last_recovery_day = day;
  std::vector<BattleUnitBinding> bindings;
  const auto sequence = ++battle_sequence;
  BattleEventContext context{battle_session_id, sequence, 0, event, 0, epoch};

  for (auto **entry = begin; entry != end; ++entry) {
    void *unit = *entry;
    if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188)
      continue;

    if (recover)
      recover_daily_battle_soldiers(unit);
    BattleUnitBinding binding{};
    binding.unit = unit;
    std::fill(std::begin(binding.record.officers), std::end(binding.record.officers), std::uint16_t{0xFFFF});
    binding.record.token = (sequence << 8) | (bindings.size() + 1);
    binding.record.soldiers = reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(unit);
    binding.record.capacity = reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A860)(unit);

    auto *model = native_field<void *>(unit, 8);
    auto [identity, inserted] = battle_unit_ids.try_emplace(unit, model, 0);
    if (inserted || identity->second.first != model) {
      identity->second = {model, ++battle_unit_sequence};
    }

    binding.record.identity = identity->second.second;
    if (unit == selected_unit)
      context.acting_unit = binding.record.identity;

    for (unsigned member = 0; member < 3; ++member) {
      auto *officer = native_field<void *>(model, 0x60 + member * sizeof(void *));
      if (!officer)
        continue;

      binding.record.officers[member] = native_field<std::uint16_t>(officer, 8);
      for (unsigned slot = 0; slot < 3; ++slot) {
        auto *personality = native_field<void *>(officer, 0x88 + slot * sizeof(void *));
        if (personality)
          binding.record.personalities[member][slot] = native_field<std::uint16_t>(personality, 8);
      }
    }

    read_battle_unit_state(unit, binding.record);
    binding.record.reserved[0] =
        !reinterpret_cast<bool (*)(void *, bool, bool)>(native_ui_module + 0x1E435B0)(unit, true, false) &&
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E41B10)(unit);
    bindings.push_back(binding);
  }

  std::erase_if(battle_unit_ids, [&bindings](const auto &entry) {
    return std::none_of(bindings.begin(), bindings.end(), [&entry](const auto &binding) {
      return binding.unit == entry.first;
    });
  });

  // Read the full roster for lifetime reconciliation, but allow an action-end
  // callback to mutate only its acting unit. Removed units have no live token.
  if (selected_unit && !context.acting_unit)
    return;

  auto *previous = battle_units;
  const auto *previous_context = battle_context;
  battle_units = &bindings;
  battle_context = &context;
  if (event == Event::BattleTurnStarted) battle_objectives.clear();

  const auto previous_presentation = battle_presentation_ticks;
  battle_presentation_ticks = 0;
  dispatch_mod_event(event, 0, day);
  QueryPerformanceCounter(&finished);

  static const LONGLONG frequency = [] {
    LARGE_INTEGER value{};
    QueryPerformanceFrequency(&value);
    return value.QuadPart;
  }();
  const auto processing = static_cast<std::uint64_t>(
      (finished.QuadPart - started.QuadPart - battle_presentation_ticks) * 1000000 / frequency);
  battle_script_timing.last_microseconds.store(processing, std::memory_order_relaxed);
  auto maximum = battle_script_timing.maximum_microseconds.load(std::memory_order_relaxed);

  while (maximum < processing && !battle_script_timing.maximum_microseconds.compare_exchange_weak(
                                     maximum, processing, std::memory_order_relaxed)) {
  }

  battle_script_timing.presentation_microseconds.store(
      static_cast<std::uint64_t>(battle_presentation_ticks * 1000000 / frequency), std::memory_order_relaxed);
  battle_script_timing.calls.fetch_add(1, std::memory_order_relaxed);
  battle_presentation_ticks = previous_presentation;
  battle_units = previous;
  battle_context = previous_context;
}

void ai_retry_policies();

void battle_turn_step(void *state) {
  const auto stage = native_field<unsigned>(state, 0x20);
  void *manager = native_field<void *>(state, 0x10);
  void *root = native_field<void *>(native_field<void *>(state, 0x18), 0);

  reinterpret_cast<void (*)(void *)>(battle_turn_hook.original)(state);

  // Stage 14 can remain pending during presentation. A stage number alone
  // does not establish completion: wait for the manager to own WarUnitActState.
  if (stage == 14) {
    void *next = native_field<void *>(manager, 0x30);
    if (native_field<std::uintptr_t>(next, 0) == native_ui_module + 0x27079A0) {
      ai_retry_policies();
      dispatch_battle_event(root, manager, Event::BattleTurnStarted);
    }
  }
}

// 1일째는 차례 상태(1D86520)를 거치지 않고 곧장 부대 행동 상태로 들어간다: 차례 상태는 1일째 끝에 처음 돌며
// 날짜(root+0x28)를 2 로 올린다(2026-11-29 시험 게임에서 cdb 로 확인). 그래서 1일째 「차례 시작」은 첫 고르기에서 보낸다.
void *battle_day_one_manager = nullptr;

void battle_select_unit(void *state) {
  ai_retry_policies();
  void *manager = native_field<void *>(state, 0x10);
  void *root = native_field<void *>(native_field<void *>(state, 0x18), 0);

  if (native_field<int>(root, 0x28) == 1 && manager != battle_day_one_manager) {
    battle_day_one_manager = manager;
    dispatch_battle_event(root, manager, Event::BattleTurnStarted);
  }

  reinterpret_cast<void (*)(void *)>(battle_select_hook.original)(state);

  // WarUnitActState selects state 5 only when no next acting unit remains.
  // Read the surviving manager, not the old state released by ChangeState.
  void *next = native_field<void *>(manager, 0x30);
  if (native_field<std::uintptr_t>(next, 0) == native_ui_module + 0x2707880)
    dispatch_battle_event(root, manager, Event::BattleTurnEnded);
}

bool battle_unit_action_end(void *state) {
  void *manager = native_field<void *>(state, 0x10);
  void *root = native_field<void *>(native_field<void *>(state, 0x18), 0);
  void *unit = native_field<void *>(state, 0x38);

  const bool completed = reinterpret_cast<bool (*)(void *)>(battle_unit_end_hook.original)(state);
  if (completed)
    note_battle_progress(true);

  // The step can wait for presentation. Emit once only after native cleanup
  // transitions away; a battle result has no subsequent unit callback.
  void *next = native_field<void *>(manager, 0x30);
  if (completed && next != state) {
    clear_repeat_attack();
    if (unit && native_field<std::uint8_t>(next, 8) != 19)
      dispatch_battle_event(root, manager, Event::BattleUnitActionEnded, unit);
  }

  return completed;
}

void *battle_state_machine_destroy(void *manager, unsigned flags) {
  note_battle_progress(false);
  if (manager == battle_session_manager)
    reset_battle_session();
  if (manager == battle_day_one_manager)
    battle_day_one_manager = nullptr;

  return reinterpret_cast<void *(*)(void *, unsigned)>(battle_destroy_hook.original)(manager, flags);
}
