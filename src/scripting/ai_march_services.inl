// 출진 판단 보강. 전력비 하한·단계별 확률·약한 후보 제외·실패 뒤 다시 고르기와 무장 선발 점수를 다룬다.
// 통합치트 1.17 의 판단을 우리 기록만으로 다시 만든 것이며 치트의 메모리나 함수는 읽지 않는다.
struct AiMarchTry {
  void *city = nullptr;
  bool prepared = false; // 출진 시도 추첨을 지나 145A6B0 까지 들어갔는가
  bool planned = false;  // 주공·견제·타격처럼 우리가 전력을 재고 정한 출진
};

thread_local AiMarchTry *ai_march_try = nullptr;
bool ai_measured_march = false, ai_private_selection = false;
constexpr int ai_ratio_floor = 100, ai_retry_limit = 5;
constexpr int ai_long_defeat_months = 36, ai_risk_months = 3;

// 0 접음, 1 바로 출진, 2 게임의 근소 우위 추첨. 감면이 겹쳐도 전력비 100 미만은 나가지 않는다.
int ai_march_gate(float ratio, float needed) {
  if (ai_measured_march && ai_march_try && !ai_march_try->planned && ratio < ai_ratio_floor)
    return 0;
  return ratio >= needed ? 1 : 2;
}

int ai_march_chance(float ratio, int own) {
  if (!ai_measured_march || !ai_march_try || ai_march_try->planned)
    return own;
  return ratio < 105 ? std::min(own, 20) : ratio < 110 ? std::min(own, 40) : own;
}

using AiPrepareAttack = std::uint64_t (*)(void *, void *, void *, void *);

// 145B440 의 두 꼬리 점프(145B504·145B738)만 여기로 온다.
std::uint64_t ai_prepare_attack(void *self, void *city, void *target, void *extra) {
  if (ai_march_try && ai_march_try->city == city)
    ai_march_try->prepared = true;
  return reinterpret_cast<AiPrepareAttack>(native_ui_module + 0x145A6B0)(self, city, target, extra);
}

// 군단이 정한 목표 세력(+30)이나 목표 지역(+38)에 드는 도시.
bool ai_corps_objective(void *city, void *target) {
  auto *corps = native_field<void *>(city, 0x90);
  if (!corps)
    return false;

  auto *region = native_field<void *>(corps, 0x38);
  return native_field<void *>(corps, 0x30) == ai_force_of(target) ||
         (region && region == native_field<void *>(target, 0x18));
}

// 전선 목표가 반년 넘게 그대로인 도시의 정체 단계. 6개월부터 1, 9개월부터 2.
int ai_objective_stall(void *world, void *city, void *force, int now) {
  const auto id = native_field<std::uint8_t>(city, 8);
  const auto &progress = ai_city_progress[id];
  const auto &objective = ai_front_history[id].objective;
  if (!ai_resupply_enabled || progress.owner != force || objective.world != world || objective.city != city ||
      objective.force != force || !objective.target || ai_force_of(objective.target) != objective.enemy)
    return 0;

  const int months = now - progress.capture;
  return months >= 9 ? 2 : months >= 6 ? 1 : 0;
}

// 군단 목표가 아닌 이웃은 점수가 이 값(%) 이상일 때만 후보로 둔다. 정체할수록 낮춘다.
int ai_candidate_floor(void *world, void *city, void *force, int now) {
  return 30 - 10 * ai_objective_stall(world, city, force, now);
}

bool ai_weak_candidate(void *world, void *city, void *force, void *target, int now, float score) {
  return ai_measured_march && !ai_corps_objective(city, target) &&
         score * 100.0f < static_cast<float>(ai_candidate_floor(world, city, force, now));
}

AiFieldStrength ai_whole_strength(void *city, void *force, int rate) {
  AiFieldStrength field;
  ai_officers(city, [&](void *person) {
    if (ai_alive(person) && ai_field_member(person, city, force, false))
      field.add(native_field<int>(person, 0x374), native_field<int>(person, 0x368), rate);
  });
  return field;
}

// 전기 1번에는 원군이 바로 닿는다. 목표를 도울 수비 쪽 도시가 세 곳 이상 몰려 있으면 점수를 5~25% 낮춘다(240685+14684).
float ai_crowded_score(void *city, void *target, const AiSupportConditions &support, float score) {
  const int reach = support.event == 1 ? native_field<int>(reinterpret_cast<void *>(native_ui_module), 0x3BAF898) : 0;
  const int garrison = native_field<int>(target, 0xC4);
  if (reach < 1 || reach > 6 || garrison < 1 || garrison > 999999)
    return score;

  void *defender = ai_force_of(target);
  std::array<std::pair<void *, int>, 256> queue{};
  std::array<bool, 256> seen{};
  seen[native_field<std::uint8_t>(target, 8)] = true;
  queue[0] = {target, 0};

  std::size_t count = 1;
  std::int64_t half = 0;
  int cities = 0;

  for (std::size_t next = 0; next < count; ++next) {
    const auto [at, steps] = queue[next];
    if (steps >= reach)
      continue;

    for (void *other : ai_neighbours(at)) {
      if (!other || std::exchange(seen[native_field<std::uint8_t>(other, 8)], true))
        continue;

      if (count < queue.size())
        queue[count++] = {other, steps + 1};
      auto *owner = ai_force_of(other);
      if (other == city || !owner || (owner != defender && !ai_allied(defender, owner)) ||
          native_field<std::uint8_t>(other, 0x105) || native_field<std::uint8_t>(other, 0xE9))
        continue;

      const int troops = native_field<int>(other, 0xC4);
      if (troops < 0 || troops > 999999)
        return score;

      if (troops >= 2000) {
        half += troops / 2;
        ++cities;
      }
    }
  }

  if (cities < 3 || half <= garrison * 2LL)
    return score;

  return score * static_cast<float>(100 - std::clamp<std::int64_t>(half * 5 / garrison, 5, 25)) / 100.0f;
}

// 거듭 진 목표의 감점. 12개월이 지난 뒤에도 36개월까지는 그때보다 전력이 1할 늘지 않았으면 계속 피한다.
// 진 기록이 없더라도 늦게 오는 원군에 뒤집힐 뻔한 출진은 석 달 동안 15% 낮춘다.
float ai_memory_score(void *city, void *target, void *force, int now, float score) {
  if (!ai_decision_items[3])
    return score;
  if (ai_repeated_loss(city, target, now))
    return score * 75.0f / 100.0f;

  const auto from = native_field<std::uint8_t>(city, 8), to = native_field<std::uint8_t>(target, 8);
  const AiSupportConditions support;
  auto &old = ai_long_defeats[from][to];
  old.observe(force, ai_force_of(target), now, ai_long_defeat_months);

  if (old.count >= 2 && old.power >= 0) {
    const auto field = ai_whole_strength(city, force, support.private_rate);
    if (field.valid && (field.power.total() * 100LL < old.power * 110LL ||
                        AiSupportConditions::mobilized(city) < old.mobilized))
      return score * 75.0f / 100.0f;
  }

  const auto &risk = ai_risks[from][to];
  if (support.event != 4 && risk.attacker == force && risk.defender == ai_force_of(target) && risk.last &&
      now >= risk.last && now - risk.last <= ai_risk_months)
    return score * 0.85f;

  return score;
}

// 열흘 안에 닿는 원군까지 오면 뒤집히는 출진을 적어 둔다(240685+12DBC). 출진을 막지는 않는다.
void ai_note_risk(void *city, void *target, void *force, void *enemy, const AiDefense &defense, int attack, int now) {
  if (!ai_decision_items[3] || attack < defense.total() || attack * 100LL >= defense.total() * 130LL ||
      defense.near_relief < defense.base || defense.base + defense.late_relief <= attack)
    return;

  auto &risk = ai_risks[native_field<std::uint8_t>(city, 8)][native_field<std::uint8_t>(target, 8)];
  if (risk.attacker != force || risk.defender != enemy || !risk.first || now < risk.first)
    risk = {force, enemy, now, 0};
  if (now - risk.first < ai_risk_months)
    risk.last = now;
}

struct AiRetryChoice {
  void *target = nullptr;
  std::int64_t rank = 0;
};

// 2481E0·240685+7664. 전선 목표, 반년 안에 잰 전력비, 이웃 순서로 줄을 세운다.
int ai_retry_choices(void *world, void *city, void *force, void *own_target, void *failed, int now,
                     std::array<AiRetryChoice, 6> &choices) {
  const auto &history = ai_front_history[native_field<std::uint8_t>(city, 8)];
  const auto &objective = history.objective;
  const AiSupportConditions support;
  const auto around = ai_neighbours(city);

  // 여섯 이웃을 모두 줄 세운 뒤 거른다. 원본의 자리바꿈 정렬은 동점의 앞뒤도 바꾸므로 같은 방식으로 정렬한다.
  std::array<AiRetryChoice, 6> order{};
  for (int slot = 0; slot < 6; ++slot) {
    void *other = around[slot];
    void *holder = other ? ai_force_of(other) : nullptr;
    const auto *entry = holder ? history.find(world, city, force, other, holder, now, support) : nullptr;
    const std::int64_t rank = entry ? 100 + std::clamp<std::int64_t>(entry->attack * 10000LL /
                                                std::max(1, history.adjusted(*entry, entry->defense, now)), 1, 1000000)
                                    : -slot;
    const bool wanted = other && objective.target == other && objective.enemy == holder && objective.force == force &&
                        objective.world == world && objective.city == city;
    order[slot] = {other, wanted ? 2000000 + rank : rank};
  }

  for (int left = 0; left < 5; ++left)
    for (int right = left + 1; right < 6; ++right)
      if (order[left].rank < order[right].rank)
        std::swap(order[left], order[right]);
  int count = 0;

  for (const auto &choice : order) {
    void *other = choice.target;
    void *holder = other ? ai_force_of(other) : nullptr;
    if (!holder || other == own_target || other == failed || holder == force || ai_allied(holder, force) ||
        std::any_of(choices.begin(), choices.begin() + count, [&](const auto &each) { return each.target == other; }))
      continue;

    const float score = reinterpret_cast<float (*)(void *, void *)>(ai_score_hook.original)(city, other);
    if (ai_weak_candidate(world, city, force, other, now, score) || ai_governor_withdrawn(city, other, force) ||
        (ai_history_on() && ai_region_weight(force, other) <= 0) ||
        (ai_focus_enabled && ai_lead(city, ai_city_power(city), other, holder) < ai_attack_least))
      continue;

    choices[count++] = choice;
  }

  return count;
}

game::NativePatchGroup ai_measured_patches{}, ai_selection_patches{};

bool set_ai_measured_march(bool enabled) {
  auto &group = ai_measured_patches;
  if (!enabled)
    ai_measured_march = false;
  if (!group.count) {
    if (!enabled)
      return true;

    const auto base = native_ui_module;
    constexpr auto compare = game::native_hex("0F2FFE733E");
    constexpr auto chance = game::native_hex("8B983C3A0000");
    constexpr auto first = game::native_hex("E9A7F1FFFF"), second = game::native_hex("E973EFFFFF");

    if (!game::native_bytes_match(base + 0x145B228, compare) || !game::native_bytes_match(base + 0x145B250, chance) ||
        !game::native_bytes_match(base + 0x145B504, first) || !game::native_bytes_match(base + 0x145B738, second) ||
        !game::native_bytes_match(base + 0x145B232, game::native_hex("8B88403A0000"))) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }

    const auto cave = platform::windows::allocate_code_near(base + 0x145B228, 0x1000);
    if (!cave) {
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    // XMM7 = 전력비, XMM6 = 필요한 전력비. 게임 함수가 다음 호출 전에 쓰는 휘발 레지스터는 없다.
    auto gate = game::native_hex("0F28C70F28CE48B80000000000000000FFD085C00F840000000083F8010F8400000000E900000000");
    auto roll = game::native_hex("0F28C78B903C3A000048B80000000000000000FFD08BD8E900000000");
    auto prepare = game::native_hex("48B80000000000000000FFE0");
    game::NativePatchGroup pending{};

    if (!game::put_native_pointer(gate, 8, reinterpret_cast<std::uintptr_t>(&ai_march_gate)) ||
        !game::put_native_rel32(gate, 22, cave + 22, base + 0x145B01B) ||
        !game::put_native_rel32(gate, 31, cave + 31, base + 0x145B26B) ||
        !game::put_native_rel32(gate, 36, cave + 36, base + 0x145B22D) ||
        !game::put_native_pointer(roll, 11, reinterpret_cast<std::uintptr_t>(&ai_march_chance)) ||
        !game::put_native_rel32(roll, 24, cave + 0x40 + 24, base + 0x145B256) ||
        !game::put_native_pointer(prepare, 2, reinterpret_cast<std::uintptr_t>(&ai_prepare_attack)) ||
        (std::memcpy(reinterpret_cast<void *>(cave), gate.data(), gate.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x40), roll.data(), roll.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x80), prepare.data(), prepare.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), 0x80 + prepare.size())) ||
        !game::append_native_branch(pending, base + 0x145B228, cave, compare) ||
        !game::append_native_branch(pending, base + 0x145B250, cave + 0x40, chance) ||
        !game::append_native_branch(pending, base + 0x145B504, cave + 0x80, first) ||
        !game::append_native_branch(pending, base + 0x145B738, cave + 0x80, second)) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    group = std::move(pending);
  }

  const bool done = game::set_native_patch_group(group, enabled);
  ai_measured_march = enabled && done;
  return done;
}

// 출진 부대를 뽑는 1462CC0 이 무장마다 매기는 점수. ai_formation 이 컴퓨터 세력의 도시 공격에만 부대를 넘긴다.
thread_local void *ai_selection_army = nullptr;

int ai_selection_score(void *officer, int score) {
  auto *army = ai_selection_army;
  if (!army || score < 0)
    return score;

  std::int64_t value = score;
  if (ai_private_selection) {
    int privates = native_field<int>(officer, 0x374);
    if (privates < 1 || privates > 200000) {
      auto *rank = native_field<void *>(officer, 0xF0);
      privates = rank ? native_field<std::uint16_t>(rank, 0x10) : 0;
    }

    value = value * (100 + std::min(100, privates / 1000 * 50 / 10)) / 100;
  }

  // 두 번 이상 진 목표에는 무장 번호로 순서를 조금 바꿔 같은 구성을 되풀이하지 않는다.
  if (auto *target = native_field<void *>(army, 0x10);
      ai_repeated_loss(native_field<void *>(army, 0), target, ai_month(ai_world())))
    value += native_field<std::uint16_t>(officer, 8) % 7;
  return static_cast<int>(std::min<std::int64_t>(value, INT32_MAX));
}

bool set_ai_private_selection(bool enabled) {
  auto &group = ai_selection_patches;
  if (!enabled)
    ai_private_selection = false;
  if (!group.count) {
    if (!enabled)
      return true;

    const auto site = native_ui_module + 0x146386E;
    if (!game::native_bytes_match(site - 5, game::native_hex("03F141FFC54C8B6424580FB74708"))) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }

    const auto cave = platform::windows::allocate_code_near(site, 0x1000);
    if (!cave) {
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    // RDI = 무장, ESI = 점수.
    auto code = game::native_hex("4889F989F248B80000000000000000FFD089C64C8B642458E900000000");
    game::NativePatchGroup pending{};
    if (!game::put_native_pointer(code, 7, reinterpret_cast<std::uintptr_t>(&ai_selection_score)) ||
        !game::put_native_rel32(code, 25, cave + 25, site + 5) ||
        (std::memcpy(reinterpret_cast<void *>(cave), code.data(), code.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), code.size())) ||
        !game::append_native_branch(pending, site, cave, game::native_hex("4C8B642458"))) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    group = std::move(pending);
  }

  const bool done = game::set_native_patch_group(group, enabled);
  ai_private_selection = enabled && done;
  return done;
}
