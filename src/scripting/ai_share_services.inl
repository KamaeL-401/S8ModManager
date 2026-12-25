// 수송 한 번(1458380)에 실을 몫을 정한다. 내륙 비축 반출, 전선끼리 나눔, 급한 전선에 갈 몫 남기기와
// 오래 막힌 전선의 약한 목표를 되살리는 판단을 다룬다.
// 통합치트 1.17 의 판단을 우리 기록만으로 다시 만든 것이며 치트의 메모리나 함수는 읽지 않는다.

// 달마다 여러 도시에서 일어나는 처리라 게임을 켠 뒤 처음 한 번만 적는다.
enum AiShareNote { InlandExport, UrgentHold, Breakthrough, ShareNotes };

void ai_note_first(AiShareNote note, const wchar_t *text, void *from, void *to) {
  static std::array<std::once_flag, ShareNotes> noted;
  std::call_once(noted[note], [&] {
    log_trait(std::wstring(L"인공지능 첫 ") + text + L" 도시 " + std::to_wstring(native_field<std::uint8_t>(from, 8)) +
              (to ? L"→" + std::to_wstring(native_field<std::uint8_t>(to, 8)) : L"") + ai_date(ai_world()));
  });
}

AiFieldStrength ai_strength_of(void *city, void *force, bool ready, int rate) {
  AiFieldStrength field;
  ai_officers(city, [&](void *person) {
    if (ai_alive(person) && ai_field_member(person, city, force, ready))
      field.add(native_field<int>(person, 0x374), native_field<int>(person, 0x368), rate);
  });
  return field;
}

bool ai_quiet_city(void *world, void *city) {
  return !ai_front_player_city(world, city) && !native_field<std::uint8_t>(city, 0x105) &&
         !native_field<std::uint8_t>(city, 0xE9) && city != native_field<void *>(world, 0x1EDF08) &&
         city != native_field<void *>(world, 0x1EDFB0);
}

// 240685+14444. 이웃이 모두 같은 세력인 후방 도시.
bool ai_inland_city(void *world, void *city, void *force) {
  const int kind = native_field<int>(city, 0x290);
  if ((kind != 0 && kind != 3 && kind != 4) || ai_front_player_city(world, city) ||
      native_field<std::uint8_t>(city, 0x105) || city == native_field<void *>(world, 0x1EDF08) ||
      city == native_field<void *>(world, 0x1EDFB0))
    return false;

  for (void *other : ai_neighbours(city))
    if (other && ai_force_of(other) != force)
      return false;
  return true;
}

// 240685+8BF8. 이웃한 적 도시 전력 합의 125%를 갖추는 데 더 필요한 병사. 재지 못하거나 갖출 수 없으면 -1.
int ai_safety_need(void *world, void *city, void *force, int now) {
  const int regular = native_field<int>(city, 0xC4), food = native_field<int>(city, 0xC0);
  if (regular < 0 || regular > 999999 || food < regular + 1000)
    return -1;

  const AiSupportConditions support;
  const auto own = ai_strength_of(city, force, false, support.private_rate);
  const int capacity = own.troops.total(), power = own.power.total();
  if (!own.valid || capacity <= 0 || power <= 0)
    return -1;

  std::int64_t threat = 0;
  for (void *other : ai_neighbours(city)) {
    if (!other)
      continue;

    auto *owner = ai_alive(other) ? ai_force_of(other) : nullptr;
    if (!owner)
      return -1;
    if (owner == force || ai_allied(force, owner))
      continue;

    const auto field = ai_strength_of(other, owner, true, support.private_rate);
    if (!field.valid)
      return -1;

    threat += field.available(static_cast<int>(AiSupportConditions::mobilized(other)));
  }

  const auto needed = (threat * 125 + 99) / 100;
  int goal = static_cast<int>(std::min<std::int64_t>(999999, (needed * capacity + power - 1) / power));
  if (goal > capacity || own.available(goal) * 100LL < threat * 125)
    return -1;

  goal = std::max(goal, ai_battle_supply(world, city, force, now).occupation);
  return goal <= capacity && goal + 1000 <= food ? std::max(0, goal - regular) : -1;
}

// 240685+14FC0 뒷부분. 비축 단계가 보통인 내륙은 유지량을 넘는 몫을 내보낸다. 게임이 정한 양보다 줄이지 않는다.
void ai_inland_export(void *city, int *stock) {
  auto *module = reinterpret_cast<void *>(native_ui_module);
  const int size = native_field<int>(city, 0x100), troops = std::max(0, native_field<int>(city, 0xC4));
  if (size < 0 || size > 999999)
    return;

  const auto part = [&](std::uintptr_t at, std::int64_t &out) {
    const int share = native_field<int>(module, at), whole = native_field<int>(module, at + 4);
    if (share < 0 || share > 1000 || whole < 1 || whole > 999)
      return false;

    out = std::int64_t{share} * size;
    return true;
  };

  constexpr std::array<int, 3> levels{0x10A, 0x10B, 0x109}, most{50000, 20000, 20000};
  for (int kind = 0; kind < 3; ++kind) {
    if (native_field<std::uint8_t>(city, levels[kind]) != 2)
      continue;

    std::int64_t kept = 0;
    if (kind == 0) {
      const int days = native_field<int>(module, 0x3BB0090);
      if (days < 1 || days > 999 || !part(0x3BB17C4, kept))
        continue;

      kept = kept * 30 / native_field<int>(module, 0x3BB17C8) / days;
      kept = std::max<std::int64_t>(kept, std::max(200000LL, troops * 4LL + 1000));
    } else if (kind == 1) {
      if (!part(0x3BB17CC, kept))
        continue;
      kept = std::max<std::int64_t>(kept / native_field<int>(module, 0x3BB17D0), std::max(3000, troops / 10));
    } else {
      kept = std::max(20000, native_field<int>(module, 0x3BB17C0));
    }

    const int held = native_field<int>(city, ai_stock_fields[kind]);
    if (kept >= 1000000 || held < 0 || held >= 1000000)
      continue;

    const int spare = static_cast<int>(std::clamp<std::int64_t>(held - kept, 0, most[kind]));
    if (spare > stock[kind]) {
      ai_note_first(InlandExport, L"내륙 반출 확대", city, nullptr);
      stock[kind] = spare;
    }
  }
}

// 전선 도시가 자기 목표에 견주어 어떤 처지인가(240685+9910). 석 달 안에 잰 기록만 쓴다.
struct AiStanding {
  int attack = 0, defense = 0, goal = 0;
  bool known() const { return attack > 0 && defense > 0; }
  bool inferior() const { return known() && attack < defense; }
  std::int64_t ratio() const { return known() ? std::min(1000000LL, attack * 10000LL / defense) : 0; }
};

AiStanding ai_standing(void *world, void *city, void *force, int now) {
  if (!ai_quiet_city(world, city))
    return {};
  const auto request = ai_front_reinforcement(world, city, force, nullptr, now, 0);
  return {request.attack, request.defense, request.goal};
}

template <class Visit> void ai_corps_cities(void *source, void *force, Visit visit) {
  auto *corps = native_field<void *>(source, 0x90);
  std::array<bool, 256> seen{};
  std::vector<void *> queue{source};
  seen[native_field<std::uint8_t>(source, 8)] = true;

  for (std::size_t next = 0; next < queue.size(); ++next)
    for (void *other : ai_neighbours(queue[next])) {
      if (!other || !ai_alive(other) || ai_force_of(other) != force || native_field<void *>(other, 0x90) != corps ||
          std::exchange(seen[native_field<std::uint8_t>(other, 8)], true))
        continue;
      queue.push_back(other);
      visit(other);
    }
}

// 240685+9510. 군단에서 아홉 달 넘게 막힌 열세 전선 가운데 목표에 가장 가까이 다가선 곳. 한 달 묵을 때마다 5%씩 낮춰 본다.
void *ai_corps_front(void *world, void *source, void *force, int now) {
  const AiSupportConditions support;
  auto *corps = native_field<void *>(source, 0x90);
  void *best = nullptr;
  std::int64_t highest = 0;
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);

  for (auto *each = begin; each && each < end; ++each) {
    void *city = *each;
    if (!ai_alive(city) || native_field<void *>(city, 0x90) != corps || ai_force_of(city) != force ||
        !ai_quiet_city(world, city))
      continue;

    const int kind = native_field<int>(city, 0x290);
    if (kind != 1 && kind != 2)
      continue;

    const auto id = native_field<std::uint8_t>(city, 8);
    const auto &progress = ai_city_progress[id];
    if (progress.owner != force || now - progress.capture < 9)
      continue;

    const auto &history = ai_front_history[id];
    for (void *target : ai_neighbours(city)) {
      auto *enemy = target && ai_alive(target) ? ai_force_of(target) : nullptr;
      const auto *entry =
          enemy && enemy != force ? history.find(world, city, force, target, enemy, now, support) : nullptr;
      if (!entry || now - entry->month > 3)
        continue;

      const int defense = history.adjusted(*entry, entry->defense, now);
      if (entry->attack <= 0 || entry->attack >= defense)
        continue;

      const auto score =
          std::clamp<std::int64_t>(entry->attack * 10000LL / defense * (100 - 5 * (now - entry->month)) / 100,
            1, 1000000);
      if (!best || score > highest || (score == highest && id < native_field<std::uint8_t>(best, 8))) {
        best = city;
        highest = score;
      }
    }
  }

  return best;
}

constexpr int ai_share_least_ratio = 7000, ai_share_ratio_gap = 500;

bool ai_share_receiver(void *world, void *city, const AiStanding &standing, int level) {
  const int kind = native_field<int>(city, 0x290);
  return (kind == 1 || kind == 2) && ai_quiet_city(world, city) && standing.inferior() &&
         standing.ratio() >= ai_share_least_ratio && native_field<std::uint8_t>(city, level) == 2;
}

// 240685+A0E0. 남는 군량이 없다고 본 전선이라도 넉넉하면 더 급한 전선에 1할까지 나눈다.
bool ai_share_food(const AiTransportStaff &staff, void *front, AiFrontShare &share) {
  auto *city = staff.city;
  const int food = native_field<int>(city, 0xC0), troops = native_field<int>(city, 0xC4);
  if (native_field<std::uint8_t>(city, 0x10A) != 2 || food < 0 || food > 999999 || troops < 0 || troops > 999999)
    return false;

  int amount = std::min({food - troops - 1000, food / 10, 15000});
  const auto own = ai_standing(staff.world, city, staff.force, staff.month);
  if (own.known()) {
    if (!own.inferior())
      return false;
    amount = std::min(amount, food - ai_front_supply.food_goal(own.goal));
  }

  if (amount <= 0)
    return false;

  std::int64_t highest = 0;
  int need = 0;
  void *best = nullptr;
  ai_corps_cities(city, staff.force, [&](void *other) {
    const auto standing = ai_standing(staff.world, other, staff.force, staff.month);
    if (!ai_share_receiver(staff.world, other, standing, 0x10A) || standing.ratio() < own.ratio() + ai_share_ratio_gap)
      return;

    const int missing = ai_front_supply.food_goal(standing.goal) - native_field<int>(other, 0xC0);
    if (missing <= 0)
      return;

    const auto score = standing.ratio() * (other == front ? 2 : 1);
    if (!best || score > highest ||
        (score == highest && (missing < need || (missing == need && native_field<std::uint8_t>(other, 8) <
                                                                        native_field<std::uint8_t>(best, 8))))) {
      best = other;
      highest = score;
      need = missing;
    }
  });
  if (!best)
    return false;

  share.to = best;
  share.kind = 0;
  share.amount = std::min(amount, need);

  return true;
}

// 240685+A874. 적 한 곳만 맞대고 그 적보다 25% 넘게 강한 전선은 병사를 5천까지 나눈다.
bool ai_share_troops(const AiTransportStaff &staff, void *front, AiFrontShare &share) {
  auto *city = staff.city;
  const int troops = native_field<int>(city, 0xC4), food = native_field<int>(city, 0xC0);
  const AiSupportConditions support;
  if (native_field<std::uint8_t>(city, 0x10B) != 2 || support.event || troops < 10000 || troops > 999999 || food < 0 ||
      food > 999999)
    return false;

  int kept = std::max(5000, static_cast<int>((troops * 95LL + 99) / 100));
  const auto own = ai_standing(staff.world, city, staff.force, staff.month);
  if (own.known()) {
    if (!own.inferior())
      return false;
    kept = std::max(kept, std::min(troops, own.goal));
  }

  const int spare = std::min(5000, troops - kept);
  if (spare < 1000)
    return false;

  void *enemy = nullptr;
  for (void *other : ai_neighbours(city)) {
    if (!other)
      continue;

    auto *owner = ai_alive(other) ? ai_force_of(other) : nullptr;
    if (!owner || (owner != staff.force && enemy))
      return false;

    if (owner != staff.force)
      enemy = other;
  }

  if (!enemy)
    return false;

  const auto home = ai_strength_of(city, staff.force, false, support.private_rate);
  const auto facing = ai_strength_of(enemy, ai_force_of(enemy), false, support.private_rate);
  if (!home.valid || !facing.valid || troops > home.troops.total())
    return false;

  const int threat = facing.available(static_cast<int>(AiSupportConditions::mobilized(enemy)));
  if (threat <= 0 || home.available(troops - spare) * 100LL < threat * 125LL)
    return false;

  std::int64_t highest = 0;
  void *best = nullptr;
  int amount = 0;
  const int rate = ai_front_supply.limited ? ai_front_supply.rate : 100;
  ai_corps_cities(city, staff.force, [&](void *other) {
    const auto standing = ai_standing(staff.world, other, staff.force, staff.month);
    if (!ai_share_receiver(staff.world, other, standing, 0x10B) ||
        ai_front_supply.food_goal(standing.goal) > native_field<int>(other, 0xC0))
      return;

    const auto field = ai_strength_of(other, staff.force, true, support.private_rate);
    const int mobilized = static_cast<int>(AiSupportConditions::mobilized(other));
    const int sent =
        std::min({field.troops.total() - mobilized, standing.goal - native_field<int>(other, 0xC4), spare});
    if (!field.valid || sent < 1000)
      return;

    const int before = field.available(mobilized);
    if (field.available(mobilized + static_cast<int>(sent * 1LL * rate / 100)) - before < std::max(100, before / 100))
      return;

    const auto score = standing.ratio() * (other == front ? 2 : 1);
    if (!best || score > highest ||
        (score == highest && native_field<std::uint8_t>(other, 8) < native_field<std::uint8_t>(best, 8))) {
      best = other;
      highest = score;
      amount = sent;
    }
  });
  if (!best)
    return false;

  share.to = best;
  share.kind = 1;
  share.amount = amount;

  return true;
}

// 나눔은 도시마다 분기에 한 번, 게임이 그 물자를 내보내지 않는다고 본 달에만 한다.
void ai_plan_share(const AiTransportStaff &staff, int *stock, int own_food, int own_troops) {
  auto *city = staff.city;
  auto &share = ai_front_shares[native_field<std::uint8_t>(city, 8)];
  const int kind = native_field<int>(city, 0x290), quarter = (staff.month - 1) / 3;
  if ((kind != 1 && kind != 2) || !ai_quiet_city(staff.world, city) || !staff.district ||
      native_field<void *>(staff.district, 0x58) || native_field<void *>(city, 0x118) ||
      ai_battle_supply(staff.world, city, staff.force, staff.month).occupation ||
      (share.world == staff.world && share.force == staff.force && share.quarter == quarter))
    return;

  auto *front = ai_corps_front(staff.world, city, staff.force, staff.month);
  AiFrontShare plan{staff.world, staff.force, nullptr, quarter};
  if (!(own_food == 0 && stock[0] == 0 && ai_share_food(staff, front, plan)) &&
      !(own_troops == 0 && stock[1] == 0 && ai_share_troops(staff, front, plan)))
    return;

  plan.active = true;
  stock[plan.kind] = plan.amount;
  share = plan;
  log_trait(L"인공지능 전선 나눔 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
            std::to_wstring(native_field<std::uint8_t>(plan.to, 8)) + (plan.kind ? L" 병사 " : L" 군량 ") +
            std::to_wstring(plan.amount) + ai_date(staff.world));
}

// 14585A8. 수송이 시작될 때마다 실을 수 있는 양과 긴급 배정의 기준을 새로 잡는다.
std::uint32_t ai_prepare_shipment(const AiTransportStaff &staff, std::int32_t *stock, std::uint32_t any, int own_food,
    int own_troops) {
  auto *city = staff.city;
  if (!any)
    stock[0] = stock[1] = stock[2] = 0;
  ai_front_shares[native_field<std::uint8_t>(city, 8)].active = false; // 지난 수송에서 못 보낸 나눔은 버린다.
  if (ai_inland_city(staff.world, city, staff.force))
    ai_inland_export(city, stock);
  else
    ai_plan_share(staff, stock, own_food, own_troops);
  ai_shipment = {city, {stock[0], stock[1], stock[2]}};
  ai_urgent_supply[native_field<std::uint8_t>(city, 8)] = {};
  ai_urgent_destination(staff, stock[1], nullptr);
  ai_urgent_current = nullptr;

  return stock[0] || stock[1] || stock[2];
}

// 145877B. 고른 도시에 실제로 실을 양. 나눔은 정한 도시로만 가고, 급한 전선에 갈 병사는 남긴다(240685+12224, 2004).
std::uint32_t ai_shipment_demand(void *city, std::int32_t *asked, std::uint32_t any) {
  const auto *staff = ai_transport_current;
  if (!staff || !asked || !city || ai_shipment.city != staff->city || !ai_resupply_enabled)
    return any;

  const auto id = native_field<std::uint8_t>(staff->city, 8);
  if (const auto &share = ai_front_shares[id]; share.active) {
    if (city != share.to) {
      if (any)
        asked[share.kind] = 0;
    } else {
      if (!any)
        asked[0] = asked[1] = asked[2] = 0;
      asked[share.kind] = share.amount;
      any = 1;
    }
  }

  const auto &plan = ai_urgent_supply[id];
  if (!any || asked[1] < 1 || !plan.target || plan.target == city || plan.source != staff->city ||
      !ai_alive(plan.target) || ai_force_of(plan.target) != staff->force || !ai_alive(city) ||
      ai_force_of(city) != staff->force ||
      native_field<std::uint8_t>(city, 0x10B) != 2)
    return any;

  const int need = ai_urgent_request(staff->world, plan.target, staff->force, staff->month).urgent;
  const int allowed = plan.hold(native_field<int>(staff->city, 0xC4), need, asked[1],
                                ai_safety_need(staff->world, city, staff->force, staff->month));
  if (allowed < asked[1])
    ai_note_first(UrgentHold, L"급한 전선 몫 남김", staff->city, plan.target);
  asked[1] = allowed;

  return any;
}

// 240685+4424. 한 해 넘게 막힌 전선에서 약한 후보로 빠질 목표라도 지금 전력으로 이길 수 있으면 되살린다.
// 되살릴 수 없으면 0. 수비 쪽은 가장 센 원군 둘의 3할까지 더해 105%를 요구한다.
float ai_breakthrough_score(void *world, void *city, void *force, void *target, int now, float score) {
  const auto &progress = ai_city_progress[native_field<std::uint8_t>(city, 8)];
  const int kind = native_field<int>(city, 0x290);
  auto *enemy = target && ai_alive(target) ? ai_force_of(target) : nullptr;
  if (!ai_resupply_enabled || score < 0 || score >= 1 || (kind != 1 && kind != 2) || !ai_quiet_city(world, city) ||
      progress.owner != force || now - progress.capture < 12 || !enemy || enemy == force || ai_allied(force, enemy) ||
      native_field<std::uint8_t>(target, 0x105) || native_field<std::uint8_t>(target, 0xE9) ||
      (native_field<std::uint16_t>(target, 0x120) & 0x880) || !ai_next_to(city, target) ||
      ai_corps_objective(city, target))
    return 0;

  for (int slot = 0; slot < 51; ++slot)
    if (native_field<void *>(force, 0x338 + slot * 16) == enemy ||
      native_field<void *>(force, 0x668 + slot * 16) == target)
      return 0;
  const AiSupportConditions support;
  const int garrison = native_field<int>(target, 0xC4);
  if (support.event || garrison < 1 || garrison > 999999)
    return 0;

  const int mobilized = static_cast<int>(AiSupportConditions::mobilized(city));
  const auto ours = ai_strength_of(city, force, true, support.private_rate);
  const auto theirs = ai_strength_of(target, enemy, false, support.private_rate);
  const int attack = ours.available(mobilized), base = theirs.available(garrison);
  if (attack <= 0 || base <= 0)
    return 0;

  std::array<int, 2> relief{};
  for (void *other : ai_neighbours(target)) {
    if (!other || other == city)
      continue;

    auto *owner = ai_alive(other) ? ai_force_of(other) : nullptr;
    if (!owner)
      return 0;
    if ((owner != enemy && !ai_allied(enemy, owner)) || native_field<std::uint8_t>(other, 0x105) ||
        native_field<std::uint8_t>(other, 0xE9))
      continue;

    const int troops = native_field<int>(other, 0xC4);
    const auto field = ai_strength_of(other, owner, true, support.private_rate);
    if (!field.valid || troops < 0 || troops > 999999)
      return 0;

    int value = field.available(troops / 2, 5);
    for (int &slot : relief)
      if (value > slot)
        std::swap(value, slot);
  }

  const auto defense = std::min(100000000LL, base + ((std::int64_t{relief[0]} + relief[1]) * 30 + 99) / 100);
  if (attack * 100LL < defense * 105)
    return 0;

  const auto *entry =
      ai_front_history[native_field<std::uint8_t>(city, 8)].find(world, city, force, target, enemy, now, support);
  const bool grown = entry && now - entry->month <= 3 && entry->unassigned && entry->committed > 0 &&
                     entry->candidates.limit < entry->additional_goal && entry->additional_goal <= mobilized;
  ai_note_first(Breakthrough, L"막힌 전선 목표 되살림", city, target);

  return std::min(static_cast<float>(attack) / static_cast<float>(defense), grown ? 1.2f : 1.1f);
}
