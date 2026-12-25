using AiFreeBattle = void (*)(void *, void *);
using AiFreeDefense = std::uint64_t (*)(std::uintptr_t, void *, void *, void *);
ui_detail::Hook ai_free_battle_hook{}, ai_free_defense_hook{};
bool ai_free_battle_ready = false, ai_free_defense_ready = false, ai_free_retry_enabled = false;

struct AiFreeFailure {
  void *force = nullptr, *leader = nullptr, *base = nullptr, *target = nullptr, *owner = nullptr;
  int month = 0, losses = 0;
  void *unsubmitted = nullptr;
  void *unsubmitted_owner = nullptr;
};

std::array<AiFreeFailure, 121> ai_free_failures{};

// 근거지를 옮기는 판단에만 쓰는 기록. 전투 기록과 따로 만료된다.
struct AiFreeMemory {
  void *force = nullptr, *leader = nullptr, *base = nullptr;
  int guarded = 0, guarded_month = 0; // 이웃 원군 때문에 방어를 높여 본 달의 수
  void *move_target = nullptr, *move_owner = nullptr;
  int move_failures = 0, move_month = 0;

  void observe(void *side, void *ruler, void *home, int now) {
    if (side != force || ruler != leader || home != base || now < guarded_month || now < move_month)
      *this = {side, ruler, home};
    if (guarded && now - guarded_month > 12)
      guarded = 0;
    if (move_target && (now - move_month > 3 || !ai_alive(move_target) || ai_force_of(move_target) != move_owner)) {
      move_target = move_owner = nullptr;
      move_failures = 0;
    }
  }

  void guard(int now) {
    if (guarded && guarded_month == now)
      return;
    guarded = std::min(guarded + 1, 1000);
    guarded_month = now;
  }
};

std::array<AiFreeMemory, 121> ai_free_memories{};
void *ai_free_runtime_world = nullptr;

struct AiFreeAttempt {
  void *target = nullptr;
  std::uint32_t defense = UINT32_MAX;
  void *skip = nullptr;
  void *retry = nullptr;
  void *reinforced = nullptr;
  bool evaluated = false;
  void *owner = nullptr;
  bool submitted = false;
  AiFreeMemory *memory = nullptr;
};

void reset_ai_free_runtime() {
  ai_free_failures = {};
  ai_free_memories = {};
  ai_free_runtime_world = nullptr;
}

void ai_note_free_march(void *packet, bool succeeded) {
  if (succeeded && ai_free_attempt && static_cast<void **>(packet)[1] == ai_free_attempt->target)
    ai_free_attempt->submitted = true;
}

std::uint64_t ai_free_defense(std::uintptr_t mode, void *city, void *force, void *parts) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  const auto result = reinterpret_cast<AiFreeDefense>(ai_free_defense_hook.original)(mode, city, force, parts);
  if (!ai_free_attempt || caller != 0x145A012)
    return result;

  auto &attempt = *ai_free_attempt;
  attempt.evaluated = true;
  if (city && (city == attempt.skip || city == attempt.retry))
    return UINT32_MAX;

  auto defense = static_cast<std::uint32_t>(result);
  auto *owner = ai_force_of(city);
  const auto troops = native_field<std::int32_t>(city, 0xC4);
  if (owner && troops > 0 && defense < 1'000'000'000u) {
    std::int64_t relief = 0;
    std::array<std::int64_t, 2> strongest{};
    const auto coalition = native_field<void *>(owner, 0x1C8);

    for (auto *other : ai_neighbours(city)) {
      auto *ally = ai_force_of(other);
      if (!ally || (ally != owner && !ai_allied(owner, ally) &&
                    (!coalition || coalition != native_field<void *>(ally, 0x1C8))) ||
          native_field<std::uint8_t>(other, 0x105) || native_field<std::uint8_t>(other, 0xE9))
        continue;

      const auto soldiers = native_field<std::uint32_t>(other, 0xC4);
      if (soldiers > 999999)
        continue;

      std::int64_t half = soldiers / 2;
      relief += half;
      for (auto &slot : strongest)
        if (half > slot)
          std::swap(half, slot);
    }

    auto extra = std::min<std::int64_t>(defense, relief * defense * 35 / (100LL * troops));
    if (city == attempt.reinforced && troops <= 999999 && !native_field<std::uint8_t>(city, 0x105) &&
        !native_field<std::uint8_t>(city, 0xE9))
      extra = std::max(extra, std::min<std::int64_t>(1'000'000'000 - defense,
                                                    (strongest[0] + strongest[1]) * defense / troops));
    if (extra > 0 && attempt.memory)
      attempt.memory->guard(ai_month(ai_world()));
    defense += static_cast<std::uint32_t>(extra);
  }

  if (defense < attempt.defense) {
    attempt.defense = defense;
    attempt.target = city;
    attempt.owner = owner;
  }

  return defense;
}

void ai_free_battle(void *self, void *force) {
  const auto original = reinterpret_cast<AiFreeBattle>(ai_free_battle_hook.original);
  if (!ai_free_retry_enabled || !ai_alive(force)) {
    original(self, force);
    return;
  }

  void *const world = ai_world();
  const auto id = native_field<std::uint8_t>(force, 8);
  if (!world || !id || id >= ai_free_failures.size()) {
    original(self, force);
    return;
  }

  if (world != ai_free_runtime_world) {
    reset_ai_free_runtime();
    ai_free_runtime_world = world;
  }

  auto &failure = ai_free_failures[id];
  void *base = ai_wandering_base(force);
  if (!base || force == ai_player_force(world)) {
    failure = {};
    original(self, force);
    return;
  }

  void *leader = native_field<void *>(force, 0xC0);
  const int now = ai_month(world);
  if (failure.force != force || failure.leader != leader || failure.base != base ||
      now < failure.month || now - failure.month > 12 ||
      (failure.target && (!ai_alive(failure.target) || ai_force_of(failure.target) != failure.owner)))
    failure = {};

  auto &memory = ai_free_memories[id];
  memory.observe(force, leader, base, now);
  AiFreeAttempt attempt;
  attempt.memory = &memory;
  if (failure.unsubmitted && ai_alive(failure.unsubmitted) &&
      ai_force_of(failure.unsubmitted) == failure.unsubmitted_owner)
    attempt.retry = failure.unsubmitted;
  if (failure.losses >= 2 && now - failure.month <= 3)
    attempt.skip = failure.target;
  else if (failure.losses >= 2 && now - failure.month <= 12)
    attempt.reinforced = failure.target;

  auto *const outer = std::exchange(ai_free_attempt, &attempt);
  original(self, force);
  ai_free_attempt = outer;

  // 확률·인원 조건에서 멈춘 경우와 모든 후보가 제외된 경우에는 패배를 더하지 않는다.
  if (!attempt.evaluated)
    return;

  failure.unsubmitted = nullptr;
  if (!attempt.target)
    return;

  if (!attempt.submitted) {
    if (!failure.force)
      failure = {force, leader, base, nullptr, nullptr, now, 0};
    failure.unsubmitted = attempt.target;
    failure.unsubmitted_owner = attempt.owner;

    return;
  }

  if (ai_force_of(attempt.target) != attempt.owner) {
    failure = {};
    return;
  }

  // 플레이어 도시를 친 전투는 화면으로 넘어가 아직 끝나지 않았을 수 있다. 얻으면 다음 판단에서 소유자가 달라 지워진다.
  const int losses = failure.target == attempt.target ? std::min(failure.losses + 1, 1000000) : 1;
  failure = {force, leader, base, attempt.target, attempt.owner, now, losses};
}

bool set_ai_free_retry(bool enabled) {
  if (!enabled) {
    ai_free_retry_enabled = false;
    reset_ai_free_runtime();
    return true;
  }

  if ((!ai_free_battle_ready && !game::native_bytes_match(native_ui_module + 0x1459B70,
                                                       game::native_hex("488BC4554154415541564157488DA838"))) ||
      (!ai_free_defense_ready && !game::native_bytes_match(native_ui_module + 0x17A4070,
                                                        game::native_hex("488BC456574154415641574881ECD000"))))
    return false;
  if (!ai_ensure_hook(ai_free_battle_ready, ai_free_battle_hook, 0x1459B70, &ai_free_battle) ||
      !ai_ensure_hook(ai_free_defense_ready, ai_free_defense_hook, 0x17A4070, &ai_free_defense))
    return false;

  ai_free_retry_enabled = true;
  return true;
}

// 방랑군의 근거지 이동(1453DB0)
using AiFreeMove = std::uint64_t (*)(void *, void *, void *, void *);
ui_detail::Hook ai_free_move_hook{};
bool ai_free_move_ready = false, ai_free_moves = false;

struct AiFreeMoveAttempt {
  void *force = nullptr, *base = nullptr, *destination = nullptr;
  AiFreeMemory *memory = nullptr;
  bool pressed = false; // 거듭 졌거나 두 달 넘게 이웃 원군에 막혔다
};

thread_local AiFreeMoveAttempt *ai_free_move_attempt = nullptr;

std::uint64_t ai_free_move(void *self, void *force, void *pool, void *extra) {
  const auto original = reinterpret_cast<AiFreeMove>(ai_free_move_hook.original);
  void *world = ai_free_moves && ai_alive(force) ? ai_world() : nullptr;
  const auto id = world ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  void *base = id && id < ai_free_memories.size() && force != ai_player_force(world)
      ? ai_wandering_base(force) : nullptr;
  if (!base)
    return original(self, force, pool, extra);

  if (world != ai_free_runtime_world) {
    reset_ai_free_runtime();
    ai_free_runtime_world = world;
  }

  const int now = ai_month(world);
  void *leader = native_field<void *>(force, 0xC0);
  auto &memory = ai_free_memories[id];
  memory.observe(force, leader, base, now);

  const auto &failure = ai_free_failures[id];
  const bool beaten =
      failure.force == force && failure.leader == leader && failure.base == base && failure.losses >= 2 &&
                      now >= failure.month && now - failure.month <= 12 && ai_alive(failure.target) &&
                      ai_force_of(failure.target) == failure.owner;
  AiFreeMoveAttempt attempt{force, base, nullptr, &memory, beaten || memory.guarded >= 2};
  auto *const outer = std::exchange(ai_free_move_attempt, &attempt);
  const auto result = original(self, force, pool, extra);
  ai_free_move_attempt = outer;
  if (!attempt.destination)
    return result;

  if (ai_wandering_base(force) != base) {
    memory = {}; // 옮겼으면 옛 근거지의 기록은 모두 버린다.
    return result;
  }

  void *owner = ai_force_of(attempt.destination);
  const bool same = memory.move_target == attempt.destination && memory.move_owner == owner;
  memory.move_failures = same ? std::min(memory.move_failures + 1, 1000000) : 1;
  memory.move_target = attempt.destination;
  memory.move_owner = owner;
  memory.move_month = now;

  return result;
}

// 이동 확률이 있으면 거듭 막힌 방랑군은 반드시 옮긴다. 확률이 0 이하면 게임의 비교에서 그대로 멈춘다.
int ai_free_roll(int limit, int low, int mode) {
  const int rolled = reinterpret_cast<int (*)(int, int, int)>(native_ui_module + 0x125AA0)(limit, low, mode);
  return ai_free_move_attempt && ai_free_move_attempt->pressed ? 0 : rolled;
}

// 도시 병사와 그 도시를 도울 이웃 둘의 절반. 값이 어긋나거나 상태 이상이 붙은 도시면 -1.
std::int64_t ai_free_strength(void *city) {
  auto *owner = ai_force_of(city);
  const int troops = native_field<int>(city, 0xC4);
  if (!owner || troops < 0 || troops > 999999 || native_field<std::uint8_t>(city, 0x105) ||
      native_field<std::uint8_t>(city, 0xE9))
    return -1;

  std::array<std::int64_t, 2> strongest{};
  for (void *other : ai_neighbours(city)) {
    auto *ally = other ? ai_force_of(other) : nullptr;
    if (!ally || (ally != owner && !ai_allied(owner, ally)) || native_field<std::uint8_t>(other, 0x105) ||
        native_field<std::uint8_t>(other, 0xE9))
      continue;

    const int soldiers = native_field<int>(other, 0xC4);
    if (soldiers < 0 || soldiers > 999999)
      return -1;

    std::int64_t half = soldiers / 2;
    for (auto &slot : strongest)
      if (half > slot)
        std::swap(half, slot);
  }

  return troops + strongest[0] + strongest[1];
}

// 247459+41BC. 그 도시로 옮겼을 때 상대할 전력. 둘레에 더 약한 도시가 있으면 평균으로 낮춘다.
std::int64_t ai_free_move_score(void *city, void *force, const AiFreeMoveAttempt &attempt) {
  auto score = ai_free_strength(city), weakest = score;
  if (score < 0)
    return -1;

  for (void *other : ai_neighbours(city)) {
    if (!other || other == attempt.base)
      continue;

    auto *owner = ai_force_of(other);
    if (!owner)
      return -1;
    if (owner == force)
      continue;

    const auto strength = ai_free_strength(other);
    if (strength < 0)
      return -1;

    weakest = std::min(weakest, strength);
  }

  if (weakest < score)
    score = (weakest + score) / 2;
  if (attempt.memory->move_failures > 0 && attempt.memory->move_target == city)
    score += std::max<std::int64_t>(score, 10000);
  return score;
}

// 게임이 난수로 고른 도시보다 전력이 1할 넘게 약한 후보가 있으면 그쪽으로 바꾼다.
void *ai_free_move_target(const std::uint32_t *handle, void *selected) {
  auto *attempt = ai_free_move_attempt;
  if (!attempt || !attempt->pressed || !selected)
    return selected;

  auto *module = reinterpret_cast<void *>(native_ui_module);
  auto **heads = native_field<void **>(module, 0x34C8630);
  if (!handle || !heads || !native_field<void *>(module, 0x34C8628) ||
      *handle >= native_field<std::uint32_t>(module, 0x34C8660))
    return selected;

  void *world = ai_world(), *best = nullptr;
  std::int64_t least = 0, chosen = -1;
  int count = 0;

  for (auto **node = static_cast<void **>(heads[*handle]); node; node = static_cast<void **>(node[1])) {
    void *city = node[0];
    if (++count > 6 || !ai_is_city(world, city) || !ai_alive(city) || !ai_next_to(attempt->base, city))
      return selected;

    const auto score = ai_free_move_score(city, attempt->force, *attempt);
    if (score < 0)
      return selected;

    if (city == selected)
      chosen = score;
    if (!best || score < least ||
        (score == least && native_field<std::uint8_t>(city, 8) < native_field<std::uint8_t>(best, 8))) {
      best = city;
      least = score;
    }
  }

  if (!best || best == selected || chosen <= 0 || least * 100 >= chosen * 90)
    return selected;

  log_trait(L"인공지능 방랑군 이동 목적지 " + std::to_wstring(native_field<std::uint8_t>(selected, 8)) + L"→" +
            std::to_wstring(native_field<std::uint8_t>(best, 8)) + ai_date(world));
  return best;
}

std::uintptr_t ai_free_depart(void *packet, void *city, void *third, void *fourth) {
  if (ai_free_move_attempt)
    ai_free_move_attempt->destination = city;
  return reinterpret_cast<decltype(&ai_free_depart)>(native_ui_module + 0x194E770)(packet, city, third, fourth);
}

game::NativePatchGroup ai_free_move_patches{};

bool set_ai_free_moves(bool enabled) {
  auto &group = ai_free_move_patches;
  if (!enabled)
    ai_free_moves = false;
  if (!group.count) {
    if (!enabled)
      return true;

    const auto base = native_ui_module;
    constexpr auto roll = game::native_hex("E8EE1BCDFE"), pool = game::native_hex("C644242001");
    constexpr auto choice = game::native_hex("4C8B33EB07"), depart = game::native_hex("E8E9A54F00");
    if (!game::native_bytes_match(base + 0x1453EAD, roll) || !game::native_bytes_match(base + 0x1453FBC, pool) ||
        !game::native_bytes_match(base + 0x14540EA, choice) || !game::native_bytes_match(base + 0x1454182, depart) ||
        (!ai_free_move_ready &&
          !game::native_bytes_match(base + 0x1453DB0, game::native_hex("488BC448894808565741544156415748")))) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }

    const auto cave = platform::windows::allocate_code_near(base + 0x1453EAD, 0x1000);
    if (!cave) {
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    auto rolled = game::native_hex("48B80000000000000000FFE0");
    // RDI = 후보 목록, RBX = 고른 마디. 14540EF 부터는 목록을 정리하는 게임 코드다.
    auto chosen = game::native_hex("4C8B334889F94C89F248B80000000000000000FFD04989C6E900000000");
    auto left = game::native_hex("48B80000000000000000FFE0");
    game::NativePatchGroup pending{};

    if (!game::put_native_pointer(rolled, 2, reinterpret_cast<std::uintptr_t>(&ai_free_roll)) ||
        !game::put_native_pointer(chosen, 11, reinterpret_cast<std::uintptr_t>(&ai_free_move_target)) ||
        !game::put_native_rel32(chosen, 25, cave + 0x20 + 25, base + 0x14540EF) ||
        !game::put_native_pointer(left, 2, reinterpret_cast<std::uintptr_t>(&ai_free_depart)) ||
        (std::memcpy(reinterpret_cast<void *>(cave), rolled.data(), rolled.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x20), chosen.data(), chosen.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x60), left.data(), left.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), 0x60 + left.size())) ||
        !game::append_native_branch(pending, base + 0x1453EAD, cave, roll, std::byte{0xE8}) ||
        !game::append_native_patch(pending, base + 0x1453FBC, pool, game::native_hex("C644242000")) ||
        !game::append_native_branch(pending, base + 0x14540EA, cave + 0x20, choice) ||
        !game::append_native_branch(pending, base + 0x1454182, cave + 0x60, depart, std::byte{0xE8})) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    group = std::move(pending);
  }

  if (enabled && !ai_ensure_hook(ai_free_move_ready, ai_free_move_hook, 0x1453DB0, &ai_free_move))
    return false;

  const bool done = game::set_native_patch_group(group, enabled);
  ai_free_moves = enabled && done;
  return done;
}
