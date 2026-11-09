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
  std::uint8_t reserved[5];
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
  // Move requests only: what one open-ground tile (terrain 2) costs the unit's troop, from
  // the per-terrain costs at troop +16 the pathfinder reads (1D73E00). 0 otherwise.
  std::int32_t step_cost;
};

static_assert(sizeof(BattleStatUnit) == 192);

std::atomic<bool> battle_stat_watched{false};
std::atomic<unsigned> tactic_receive_watchers{0};
std::atomic<unsigned> tactic_uses_watchers{0};
std::atomic<unsigned> tactic_environment_watchers{0};
thread_local bool battle_stat_dispatching = false;
thread_local std::int64_t battle_stat_delta = 0;
thread_local const BattleStatUnit *battle_stat_unit = nullptr;
thread_local void *battle_stat_last_attacker = nullptr, *battle_stat_last_defender = nullptr;

void read_battle_stat_officers(void *model, BattleStatSide &out) {
  std::fill(std::begin(out.record.officers), std::end(out.record.officers), std::uint16_t{0xFFFF});
  for (unsigned member = 0; member < 3; ++member) {
    auto *officer = read_native<void *>(static_cast<std::byte *>(model) + 0x60 + member * sizeof(void *)).value_or(nullptr);
    if (!officer)
      continue;
    out.record.officers[member] = read_native<std::uint16_t>(static_cast<std::byte *>(officer) + 8).value_or(0xFFFF);
    for (unsigned slot = 0; slot < 3; ++slot) {
      auto *personality =
          read_native<void *>(static_cast<std::byte *>(officer) + 0x88 + slot * sizeof(void *)).value_or(nullptr);
      if (personality)
        out.record.personalities[member][slot] =
            read_native<std::uint16_t>(static_cast<std::byte *>(personality) + 8).value_or(0);
    }
  }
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
void count_battle_sides(std::uint8_t side, BattleStatUnit &out) {
  void *root = battle_stat_root();
  if (!root)
    return;
  auto *services = read_native<void *>(static_cast<std::byte *>(root) + 0x50).value_or(nullptr);
  if (services) {
    out.weather = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xE8).value_or(0);
    out.wind = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xF9).value_or(0);
    out.wind_direction = read_native<std::uint8_t>(static_cast<std::byte *>(services) + 0xF8).value_or(0xFF);
  }
  auto *collection = services ? read_native<void *>(static_cast<std::byte *>(services) + 0x108).value_or(nullptr) : nullptr;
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
    if (reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit) == side)
      ++out.allies;
    else
      ++out.enemies;
  }
}

std::int64_t dispatch_battle_stat(int kind, int amount, const BattleStatUnit &unit) {
  battle_stat_dispatching = true;
  battle_stat_delta = 0;
  battle_stat_unit = &unit;
  const auto event = kind == 6 ? Event::TacticEnvironmentRequested
                   : kind == 5 ? Event::TacticUsesRequested
                   : kind == 4 ? Event::TacticReceiveRequested : Event::BattleStatRequested;
  dispatch_mod_event(event, kind, amount);
  battle_stat_unit = nullptr;
  battle_stat_dispatching = false;
  return battle_stat_delta;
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

  BattleStatUnit unit{};
  if (!read_battle_stat_unit(self, unit.self))
    return result;
  if (opponent && opponent != self)
    read_battle_stat_unit(opponent, unit.opponent);
  count_battle_sides(unit.self.side, unit);
  if (target) {
    if (auto *tactic = read_native<void *>(static_cast<std::byte *>(target) + 0x28).value_or(nullptr)) {
      unit.tactic = read_native<std::uint8_t>(static_cast<std::byte *>(tactic) + 8).value_or(0);
      unit.tactic_kind = read_native<std::uint8_t>(static_cast<std::byte *>(tactic) + 0xC).value_or(0);
    }
  }

  const auto amount = static_cast<std::int32_t>(result);
  const auto delta = dispatch_battle_stat(kind == 7 ? 0 : 1, amount, unit);
  const auto adjusted = std::clamp<std::int64_t>(static_cast<std::int64_t>(amount) + delta, 0, 0x7FFFFFFF);
  return (result & ~std::uint64_t{0xFFFFFFFF}) | static_cast<std::uint32_t>(adjusted);
}

// Move range. 1D789B0 starts the pathfinder for a request: +20 the movement budget (60 for
// every troop in a battle, measured 2026-11-09; 0xFFFE for the AI's unbounded searches),
// +28 the unit. Troops differ only by what each tile costs them. The event BattleStatRequested
// goes out with owner 2 and the budget; the change is applied to this call only, and the
// request is restored after, because the caller may hand the same request in again.
ui_detail::Hook move_budget_hook{};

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
  if (auto *troop = reinterpret_cast<std::byte *(*)(void *, std::uint8_t)>(native_ui_module + 0x1E3A8E0)(unit, variant)) {
    const auto cost = native_field<std::uint8_t>(troop, 0x16 + 2);
    record.step_cost = cost == 0xFF ? 0 : cost;
  }

  const auto delta = dispatch_battle_stat(2, static_cast<int>(budget), record);
  guard.unlock();
  if (!delta)
    return original(finder, request, a3, a4);
  request[8] = static_cast<std::uint32_t>(std::clamp<std::int64_t>(budget + delta, 0, 0xFFFD));
  const auto result = original(finder, request, a3, a4);
  request[8] = budget;
  return result;
}

int adjust_burn_damage(void *unit, int damage) noexcept {
  if (damage <= 0 || !battle_stat_watched.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return damage;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  BattleStatUnit record{};
  if (!guard || !read_battle_stat_unit(unit, record.self))
    return damage;
  count_battle_sides(record.self.side, record);

  const auto delta = dispatch_battle_stat(3, damage, record);
  return static_cast<int>(std::clamp<std::int64_t>(damage + delta, 0, INT32_MAX));
}

void install_burn_damage_site(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  // The burn roll has ended. RCX/RDI is the unit and R14D is the rolled loss.
  // Replace this call alone, before both the lethal-hit check and troop subtraction.
  const auto site = module + 0x1E493B2;
  const auto original = module + 0x1E42540;
  constexpr std::uint8_t expected[]{0xE8, 0x89, 0x91, 0xFF, 0xFF};
  std::uint8_t code[]{
      0x48, 0x83, 0xEC, 0x28,                         // sub rsp, 28h
      0x41, 0x8B, 0xD6,                               // mov edx, r14d
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, adjust_burn_damage
      0xFF, 0xD0,                                     // call rax
      0x44, 0x8B, 0xF0,                               // mov r14d, eax
      0x48, 0x8B, 0xCF,                               // mov rcx, rdi
      0x48, 0x83, 0xC4, 0x28,                         // add rsp, 28h
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 // jmp [rip] to the original call target
  };
  const auto callback = reinterpret_cast<std::uintptr_t>(&adjust_burn_damage);
  const auto stub = pw::allocate_code_near(site, sizeof(code));
  if (!stub) {
    log_trait(L"염상 피해 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }
  std::memcpy(code + 9, &callback, sizeof(callback));
  std::memcpy(code + sizeof(code) - sizeof(original), &original, sizeof(original));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));

  std::uint8_t replacement[]{0xE8, 0, 0, 0, 0};
  const auto relative = static_cast<std::int32_t>(static_cast<std::intptr_t>(stub) -
                                                  static_cast<std::intptr_t>(site + sizeof(replacement)));
  std::memcpy(replacement + 1, &relative, sizeof(relative));
  const pw::CodePatch patch{site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(replacement))};
  const auto result = pw::commit_code_patches(std::span(&patch, 1));
  if (pw::code_patch_succeeded(result)) {
    log_trait(L"염상 피해 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"염상 피해 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

ui_detail::Hook soldier_heal_hook{}, abnormal_state_end_hook{}, morale_tactic_hook{}, tactic_list_hook{};
ui_detail::Hook tactic_effect_factory_hook{}, tactic_environment_hook{}, tactic_target_environment_hook{},
    tactic_targets_hook{}, tactic_target_check_hook{}, tactic_affected_cells_hook{}, tactic_prepare_hook{};
ui_detail::Hook tactic_terrain_hook{}, tactic_fire_terrain_hook{}, tactic_wind_hook{}, tactic_weather_hook{};

struct TacticEnvironmentScope;
thread_local TacticEnvironmentScope *tactic_environment_scope = nullptr;

struct TacticEnvironmentScope {
  TacticEnvironmentScope *previous = tactic_environment_scope;
  void *primary_effect = nullptr;
  std::vector<void *> activators;

  TacticEnvironmentScope(void **entry, void *caster, void *level = nullptr) {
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
    if (dispatch_battle_stat(6, condition, unit) > 0) {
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

template <ui_detail::Hook &hook, std::uint8_t accepted>
std::uint64_t check_tactic_effect_environment(void *activator, void *target) {
  const auto original = reinterpret_cast<std::uint64_t (*)(void *, void *)>(hook.original);
  const auto *scope = tactic_environment_scope;
  if (!scope || std::find(scope->activators.begin(), scope->activators.end(), activator) == scope->activators.end())
    return original(activator, target);
  if constexpr (&hook == &tactic_fire_terrain_hook) {
    // This predicate also rejects ships. Clear just the terrain mask for this call.
    alignas(void *) std::byte copy[0x1c];
    std::memcpy(copy, activator, sizeof(copy));
    native_field<std::uint32_t>(copy, 0x18) = 0;
    return original(copy, target);
  }
  return accepted;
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

void prepare_tactic_effects(void **context) {
  const auto original = reinterpret_cast<decltype(&prepare_tactic_effects)>(tactic_prepare_hook.original);
  const TacticEnvironmentScope scope(static_cast<void **>(context[0]), context[1], context[2]);
  original(context);
}

std::uint64_t initialize_tactic_list(void **list) {
  const auto original = reinterpret_cast<std::uint64_t (*)(void **)>(tactic_list_hook.original);
  const auto result = original(list);
  if (!result || !tactic_uses_watchers.load(std::memory_order_relaxed) || battle_stat_dispatching)
    return result;

  // The list has its owning unit at +0. Only the roster is needed while the model is being built.
  std::lock_guard guard(dispatch_lock);
  BattleStatUnit record{};
  read_battle_stat_officers(native_field<void *>(list[0], 8), record.self);
  auto *end = static_cast<std::byte *>(list[2]);
  for (auto *entry = static_cast<std::byte *>(list[1]); entry != end; entry += 0x28) {
    auto *tactic = native_field<void *>(entry, 0);
    record.tactic = native_field<std::uint8_t>(tactic, 8);
    record.tactic_kind = native_field<std::uint8_t>(tactic, 0xC);
    auto &uses = native_field<int>(entry, 0x10);
    uses += static_cast<int>((std::max)(-static_cast<std::int64_t>(uses), dispatch_battle_stat(5, uses, record)));
  }
  return result;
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
      if (dispatch_battle_stat(4, 1, record) < 0) {
        *result = 2; // The game's no-effect result for a valid unit.
        return result;
      }
    }
  }
  return original(effect, result, caster, recipient, power, context, tactic);
}

std::optional<std::int64_t> invoke_battle_stat_service(Operation operation, std::uint64_t target, void *data,
                                                       std::uint32_t bytes) {
  if (operation == Operation::WatchBattleStat) {
    battle_stat_watched.store(target != 0);
    return 0;
  }
  if (operation == Operation::WatchTacticReceive || operation == Operation::WatchTacticUses ||
      operation == Operation::WatchTacticEnvironment) {
    auto &watchers = operation == Operation::WatchTacticEnvironment ? tactic_environment_watchers
                   : operation == Operation::WatchTacticUses ? tactic_uses_watchers : tactic_receive_watchers;
    if (target)
      watchers.fetch_add(1, std::memory_order_relaxed);
    else
      watchers.fetch_sub(1, std::memory_order_relaxed);
    return 0;
  }
  if (operation != Operation::AddBattleStat && operation != Operation::ReadBattleStatUnit)
    return std::nullopt;
  if ((script_callback_event != Event::BattleStatRequested && script_callback_event != Event::TacticReceiveRequested &&
       script_callback_event != Event::TacticUsesRequested && script_callback_event != Event::TacticEnvironmentRequested) ||
      !battle_stat_dispatching || !battle_stat_unit)
    return static_cast<int>(Status::InvalidBinding);
  if (operation == Operation::ReadBattleStatUnit) {
    if (!data || bytes != sizeof(BattleStatUnit) || target)
      return static_cast<int>(Status::InvalidApi);
    *static_cast<BattleStatUnit *>(data) = *battle_stat_unit;
    return 0;
  }
  const auto delta = static_cast<std::int64_t>(target);
  if (script_callback_event == Event::TacticUsesRequested)
    battle_stat_delta = (std::min)(battle_stat_delta, delta);
  else
    battle_stat_delta += delta;
  return 0;
}
