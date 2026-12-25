// 원본 선택 뒤의 보강. 비용·운반량 적용은 194F880의 원본 명령으로 처리한다.
struct AiTransportStaff {
  void *city = nullptr, *force = nullptr, *district = nullptr, *world = nullptr;
  void *courier = nullptr, *administrator = nullptr;
  int month = -1;
};

std::array<AiTransportStaff, city_id_capacity + 1> ai_transport_staff{};
std::atomic<bool> ai_transport_enabled{false};
thread_local AiTransportStaff *ai_transport_current = nullptr;
ui_detail::Hook ai_transport_driver_hook{}, ai_transport_actor_hook{}, ai_transport_next_hook{};
ui_detail::Hook ai_transport_primary_hook{}, ai_transport_destination_hook{};
bool ai_transport_hooks_ready = false;
ui_detail::Hook ai_transfer_hook{}, ai_surplus_hook{};

// 원작의 요청 배열 순서. 수송 명령 인수는 금·군량·병사 순이므로 재고 변화를 직접 잰다.
constexpr std::array<int, 3> ai_stock_fields{0xC0, 0xC4, 0xBC};

struct AiSupplyRoute {
  void *world = nullptr, *force = nullptr, *from = nullptr, *to = nullptr;
  int month = 0;
  std::array<int, 3> floor{}, goal{}, received{};
};

std::array<AiSupplyRoute, city_id_capacity + 1> ai_routes{};

// 240685+1E86, 2C03, 3701. 월초가 아니라 그 달 처음 배정한 시점의 재고를 기준으로 삼는다.
struct AiUrgentSupply {
  void *world = nullptr, *source = nullptr, *force = nullptr, *district = nullptr, *target = nullptr;
  int month = -1, initial = 0, surplus = 0, budget = 0, delivered = 0;

  int remaining(int current, int need) const {
    const int spent = initial - current;
    if (spent < 0 || spent > surplus || surplus - spent < 1000)
      return 0;

    const int amount = std::min({budget - delivered, need, surplus - spent});
    return amount >= 1000 ? amount : 0;
  }

  // 240685+2004. 다른 도시로 실을 때 급한 전선에 갈 몫을 남긴다. 받는 도시의 안전에 필요한 병사는 먼저 준다.
  int hold(int current, int need, int asked, int safety) const {
    const int spent = initial - current, left = surplus - spent, kept = std::min(need, budget - delivered);
    if (spent < 0 || spent > surplus || left < 1 || kept < 1 || safety < 0 || safety >= left)
      return asked;
    return std::min(asked, std::max({safety, left - kept, 0}));
  }
};

std::array<AiUrgentSupply, city_id_capacity + 1> ai_urgent_supply{};
thread_local AiUrgentSupply *ai_urgent_current = nullptr;

// 전선끼리 나누기로 한 물자. kind 는 요청 배열 순서(군량·병사).
struct AiFrontShare {
  void *world = nullptr, *force = nullptr, *to = nullptr;
  int quarter = -1, kind = 0, amount = 0;
  bool active = false;
};

std::array<AiFrontShare, city_id_capacity + 1> ai_front_shares{};

// 지금 처리 중인 수송에 남은 양. 게임이 다시 재면 우리가 더한 몫이 빠지므로 실은 만큼 빼며 따로 센다.
struct AiShipment {
  void *city = nullptr;
  std::array<int, 3> left{};
};

thread_local AiShipment ai_shipment{};

struct AiFrontPlan {
  void *force = nullptr, *target = nullptr, *enemy = nullptr;
  int month = 0, last_delivery = 0, deliveries = 0;
  std::array<int, 3> goal{};
  std::int64_t initial_ratio = 0;
  int previous_delivery = 0;

  bool repeated(int now) const {
    return deliveries >= 2 && now - previous_delivery <= 3;
  }
};

std::array<AiFrontPlan, city_id_capacity + 1> ai_front_plans{};

// 원작 1781590이 채우는 네 칸 중 뒤의 두 칸이 수비 원군이다.
struct AiSupportSlot {
  void *leader = nullptr;
  int power = 0, reserved = 0;
};

static_assert(sizeof(AiSupportSlot) == 16);

bool ai_strong_relief = false, ai_weighted_assault = false;

struct AiDefense {
  int base = 0;
  std::array<void *, 2> leaders{};
  std::array<int, 2> raw{}, weighted{};
  int early = 0, earliest = 31, relief = 0, assistance = 0, event = 0;
  int near_relief = 0, late_relief = 0; // 열흘 안에 닿는 원군과, 지연까지 늘려 잡은 원군 합계

  int total() const { return base + weighted[0] + weighted[1]; }

  // 227F02+55A1. 지원을 더해도 선택한 방어 기준에 미달하면 원래 공격력으로 돌린다.
  int supported_attack(int attack) const {
    const int defense = total();
    if (ai_front_supply.assistance != 100 || event == 4 || assistance <= 0 || attack >= defense ||
        attack * 100LL < defense * 95LL)
      return attack;

    const int supported = attack + std::min(attack / 10, assistance);
    const int full = base + raw[0] + raw[1];
    const int threshold = ai_weighted_assault ? defense : std::max(defense, full);

    return full <= 100000000 && supported >= threshold ? supported : attack;
  }

  int front_defense(int attack, int discount) const {
    const int original = total();
    const bool close = early > 0 && earliest <= 7 && attack * 100LL >= original * 85LL &&
                       attack * 100LL <= original * 150LL && base + relief > attack;
    if (event == 4 || (early < base && !close))
      return 0;

    const int offset = std::clamp(assistance, 0, attack / 10);
    const int updated = std::clamp(base + relief - offset, 1, 100000000);
    return std::max(1, std::max(original, updated) - discount);
  }

  bool operator==(const AiDefense &) const = default;
};

bool ai_select_defense(void *city, void *target, void *enemy, const AiSupportConditions &support,
                       AiDefense &result) {
  std::array<AiSupportSlot, 4> slots{};
  reinterpret_cast<void (*)(void *, void *, void *)>(native_ui_module + 0x1781590)(city, target, slots.data());

  for (int i = 0; i < 2; ++i) {
    const auto &slot = slots[i + 2];
    if (slot.power < 0 || slot.power > 100000000 || (slot.power > 0) != (slot.leader != nullptr))
      return false;

    result.leaders[i] = slot.leader;
    result.raw[i] = slot.power;
  }

  const int minimum = support.minimum_weight(result.raw[0] + result.raw[1], result.base);
  result.event = support.event;

  for (int i = 0; i < 2; ++i) {
    if (!result.leaders[i])
      continue;

    auto *origin = native_field<void *>(result.leaders[i], 0x20);
    if (!ai_alive(origin) || !ai_force_of(origin))
      return false;

    const int days = support.arrival(origin, enemy);
    // 227F02+80DA의 기본 평가와 240685+EF70의 전선 평가를 분리한다.
    const int initial_weight = ai_strong_relief ? support.weight(days, minimum)
                                                : std::max(minimum, (30 - days) * 35 / 30);
    result.weighted[i] = static_cast<int>(result.raw[i] * 1LL * initial_weight / 100);
    const int soldiers = native_field<int>(origin, 0xC4);
    const int food = native_field<int>(origin, 0xC0);
    const auto supply = soldiers > 0 ? std::clamp(food * 1500LL / (15LL * soldiers), 70LL, 100LL) : 100LL;
    const int usable = static_cast<int>(result.raw[i] * supply / 100);

    if (days <= 7) {
      result.early += usable;
      result.earliest = std::min(result.earliest, days);
    }

    result.relief += static_cast<int>(usable * 1LL * support.weight(days, minimum) / 100);
    int late_weight = std::max((30 - days) * 70 / 30, minimum);
    if (days <= 10) {
      late_weight = std::max(late_weight, 70);
      result.near_relief += usable;
    }

    result.late_relief += static_cast<int>(usable * 1LL * late_weight / 100);
  }

  return true;
}

bool ai_front_player_city(void *world, void *city) {
  auto *player = native_field<void *>(world, 0xE0);
  if (!player)
    return false;

  auto *role = native_field<void *>(player, 0x10);
  return native_field<void *>(player, 0x20) == city ||
         (role && native_field<std::uint8_t>(role, 8) == 2 &&
          native_field<void *>(player, 0x98) == native_field<void *>(city, 0x90));
}

// 145A950에서 만든 출진 명단은 145B1A7 호출 동안에만 읽는다.
int ai_attack_assistance(void *world, void *city, void *target, void *force, void *list,
                         const AiSupportConditions &support) {
  if (native_field<std::uint8_t>(force, 0x1E0) || (native_field<std::uint8_t>(force, 0x288) & 4))
    return 0;

  std::array<void *, 2> seen{};
  int accepted = 0, total = 0;
  bool invalid = false;
  ai_list_items(list, [&](void *leader) {
    if (invalid || accepted == 2)
      return;

    auto *origin = ai_alive(leader) ? native_field<void *>(leader, 0x20) : nullptr;
    if (!ai_is_city(world, origin) || origin == seen[0] || origin == seen[1]) {
      invalid = true;
      return;
    }

    seen[accepted] = origin;
    if (origin == city || origin == target || ai_force_of(origin) != force || !ai_next_to(target, origin) ||
        ai_front_player_city(world, origin) || native_field<std::uint8_t>(origin, 0x105) ||
        native_field<std::uint8_t>(origin, 0xE9) || !ai_field_member(leader, origin, force, false) ||
        native_field<std::uint8_t>(leader, 0x319) || (native_field<std::uint8_t>(leader, 0x320) & 1))
      return;

    auto *rank = native_field<void *>(leader, 0xF0);
    const int privates = native_field<int>(leader, 0x374), power = native_field<int>(leader, 0x368);
    const int troops = native_field<int>(origin, 0xC4), food = native_field<int>(origin, 0xC0);
    if (!rank || privates < 1 || privates > 200000 || power < 1 || power > 3000 ||
        troops < 1 || troops > 999999 || food < 1000 || food > 999999 || support.arrival(origin, force) > 7)
      return;

    const int limit = std::min(troops / 2, (food - 1000) / 2);
    if (std::min({limit, privates * support.private_rate / 100,
                  static_cast<int>(native_field<std::uint16_t>(rank, 0x10))}) < 1000)
      return;

    AiFieldStrength field;
    ai_officers(origin, [&](void *person) {
      if (ai_alive(person) && ai_field_member(person, origin, force, true))
        field.add(native_field<int>(person, 0x374), native_field<int>(person, 0x368), support.private_rate);
    });
    const int value = field.available(limit, 5) / 2;
    if (value > 0) {
      total += value;
      ++accepted;
    }
  });

  return invalid ? 0 : total;
}

struct AiFrontState {
  void *world, *city, *force, *target, *enemy, *governor, *defender;
  std::int64_t home, garrison, power, guard;
  bool operator==(const AiFrontState &) const = default;
};

AiFrontState ai_front_state(void *world, void *city, void *force, void *target, void *enemy) {
  return {world, city, force, target, enemy, native_field<void *>(city, 0x98), native_field<void *>(target, 0x98),
          ai_city_soldiers(city), ai_city_soldiers(target), ai_city_power(city), ai_city_power(target)};
}

// 부대에 들지 않았던 무장도 다음 편성에서는 후보가 될 수 있다.
struct AiFrontCandidates {
  struct Officer {
    void *person, *role;
    int power, privates, capacity;
    std::uint16_t id;

    bool operator==(const Officer &) const = default;
  };

  std::vector<Officer> officers;
  int gold, food, regular, rate, limit;
  std::uint16_t research;

  bool operator==(const AiFrontCandidates &) const = default;

  static AiFrontCandidates read(void *city, void *force, int rate) {
    AiFrontCandidates result{{}, native_field<int>(city, 0xBC), native_field<int>(city, 0xC0),
                             native_field<int>(city, 0xC4), rate,
                             static_cast<int>(AiSupportConditions::mobilized(city)),
                             native_field<std::uint16_t>(force, 0x1E8)};

    ai_officers(city, [&](void *person) {
      if (!ai_alive(person) || !ai_field_member(person, city, force, true))
        return;
      auto *rank = native_field<void *>(person, 0xF0);
      result.officers.push_back({person, native_field<void *>(person, 0x10), native_field<int>(person, 0x368),
                                 native_field<int>(person, 0x374), rank ? native_field<std::uint16_t>(rank, 0x10) : 0,
                                 native_field<std::uint16_t>(person, 8)});
    });
    std::sort(result.officers.begin(), result.officers.end(), [](const Officer &a, const Officer &b) {
      return a.power != b.power ? a.power > b.power : a.id < b.id;
    });
    return result;
  }

  int available() const {
    AiFieldStrength field;
    for (const auto &officer : officers)
      field.add(officer.privates, officer.power, rate);
    return field.available(limit);
  }
};

struct AiFrontFormation {
  struct Unit {
    std::array<void *, 3> officers{};
    int troops = 0, power = 0;
    std::uint8_t kind = 0;

    bool operator==(const Unit &) const = default;
  };

  std::array<Unit, 10> units{};
  bool operator==(const AiFrontFormation &) const = default;

  bool matches(const AiFrontCandidates &current, int attack) const {
    float total = 0;
    for (const auto &unit : units) {
      if (!unit.officers[0])
        continue;
      for (auto *member : unit.officers) {
        if (!member)
          continue;
        const auto found = std::find_if(current.officers.begin(), current.officers.end(),
                                        [&](const auto &candidate) { return candidate.person == member; });
        if (found == current.officers.end() || (member == unit.officers[0] && found->power != unit.power))
          return false;
      }

      total += static_cast<float>(unit.power) * unit.troops;
    }

    return total > 0 &&
        static_cast<int>(total / *reinterpret_cast<const float *>(native_ui_module + 0x27AADE4)) == attack;
  }
};

struct AiFrontAssessment {
  AiFrontState state{};
  AiDefense defense{};
  int month = 0, attack = 0, discount = 0;
  AiFrontFormation formation{};
  AiFrontCandidates candidates{};
  int initial_power = 0, inferior_months = 0, committed = 0;
  int unit_count = 0, additional_goal = 0;
  bool unassigned = false;

  // 240685+9CD4. 열 부대도 실제 편성 병력은 쓰지만 추가 부대는 만들지 않는다.
  void record_formation(int minimum) {
    if (minimum < 1000 || minimum > 50000)
      return;

    int count = 0, sum = 0;
    for (const auto &unit : formation.units) {
      if (!unit.officers[0])
        continue;
      if (unit.troops <= 0 || unit.troops > 200000)
        return;

      ++count;
      sum += unit.troops;
    }

    if (!count || sum > candidates.limit || sum > 999999)
      return;

    committed = sum;
    unit_count = count;
    if (count == 10)
      return;

    std::array<const AiFrontCandidates::Officer *, 11> top{};
    for (const auto &officer : candidates.officers) {
      if (officer.privates * candidates.rate / 100 <= 0)
        continue;
      const auto *candidate = &officer;

      for (auto &slot : top) {
        if (!slot || candidate->privates > slot->privates)
          std::swap(slot, candidate);
        if (!candidate)
          break;
      }
    }

    for (const auto *member : top) {
      if (!member)
        break;
      if (std::none_of(formation.units.begin(), formation.units.end(), [&](const auto &unit) {
            return std::find(unit.officers.begin(), unit.officers.end(), member->person) != unit.officers.end();
          })) {
        unassigned = true;
        if (candidates.limit - sum < minimum)
          additional_goal = std::min(999999, sum + minimum + 1000);
        break;
      }
    }
  }

  // 240685+6BE6~6D62. 전력과 병력은 서로 다른 기준량에서 각각 올림한다.
  int required(int amount, int adjusted_defense, int maximum) const {
    const auto denominator = attack * 100LL;
    const auto scaled = (amount * 105LL * adjusted_defense + denominator - 1) / denominator;
    return static_cast<int>(std::min<long long>(maximum, scaled));
  }

  int estimate(int available) const {
    if (available <= 0 || initial_power <= 0)
      return 0;
    return static_cast<int>(std::min(attack * 1LL * available / initial_power, 100000000LL));
  }
};

struct AiFrontHistory {
  struct BattleRecord {
    void *world, *city, *force, *district;
    int month;

    bool recent(void *current, void *place, void *owner, int now) const {
      return world == current && city == place && force == owner && now >= month && now - month <= 3;
    }
  } sortie{}, occupation{}, relief{}; // relief 의 district 는 원군을 보낸 전투 도시

  std::array<AiFrontAssessment, 6> comparisons{};

  // 일반 전선의 기준 전력비와 전환 기한. 지정 주공과 반복 수송은 이 기록을 바꾸지 않는다.
  struct Objective {
    void *world, *city, *force, *target, *enemy;
    int capture, month, attack, defense, hold_until;
    int stalled_month = -1;
  } objective{};

  // 25C344+176A. 선택된 주공과 별개로 출발 도시마다 목표 여섯 곳을 추적한다.
  struct Campaign {
    struct Record {
      void *target, *enemy;
      std::uint64_t attempt;
      int month, troops, attack, defense, count, last_month;
      bool stalled;
    };

    std::array<Record, 6> records{};
    void *world = nullptr, *city = nullptr, *force = nullptr, *district = nullptr;
    int event = 0, rate = 0, latest = 0;

    void observe(const AiFrontAssessment &value, int defense, int capture, std::uint64_t attempt) {
      const auto &state = value.state;
      auto *corps = native_field<void *>(state.city, 0x90);
      if (world != state.world || city != state.city || force != state.force || district != corps ||
          event != value.defense.event || rate != value.candidates.rate || value.month < latest) {
        records = {};
        world = state.world;
        city = state.city;
        force = state.force;
        district = corps;
        event = value.defense.event;
        rate = value.candidates.rate;
      }

      latest = value.month;
      if (!value.committed || defense <= 0 || defense > 100000000)
        return;

      auto *slot = &records.front();
      for (auto &row : records) {
        if (row.target == state.target && row.enemy == state.enemy) {
          slot = &row;
          break;
        }

        if (!row.target || (slot->target && row.last_month < slot->last_month))
          slot = &row;
      }

      if (slot->target != state.target || slot->enemy != state.enemy) {
        *slot = {
          state.target, state.enemy, attempt, value.month, value.committed, value.attack,
                 defense, 1, value.month, false
        };

        return;
      }

      if (slot->attempt == attempt)
        return;

      slot->attempt = attempt;
      slot->last_month = value.month;
      ++slot->count;

      // 25C344+1857~1968. 장기 평가는 정확히 3% 개선해도 진전으로 인정한다.
      const bool improved = value.committed - slot->troops >= std::max(1000, slot->troops * 2 / 100) ||
                            value.attack * 100LL * slot->defense >= slot->attack * 103LL * defense;
      slot->stalled = !improved && value.month - capture >= 12 && value.month - slot->month >= 3 &&
                      slot->count >= 2;
      if (improved && value.month > slot->month) {
        slot->month = value.month;
        slot->troops = value.committed;
        slot->attack = value.attack;
        slot->defense = defense;
        slot->count = 1;
      }
    }

    bool stalled_now(const AiFrontAssessment &value, int now) const {
      const auto &state = value.state;
      if (latest != now || world != state.world || city != state.city || force != state.force ||
          district != native_field<void *>(state.city, 0x90) || event != value.defense.event ||
          rate != value.candidates.rate)
        return false;
      return std::any_of(records.begin(), records.end(), [&](const Record &row) {
        return row.target == state.target && row.enemy == state.enemy && row.last_month == now && row.stalled;
      });
    }
  } campaign{};

  struct Detail {
    void *world, *city, *force, *target, *enemy;
    int month, event, rate, attack, defense, final_defense;
  };

  std::array<Detail, 6> details{};

  // 240685+5CD4: 출발 도시별 당월 보조 기록. 최근 여섯 건과 독립적으로 갱신한다.
  struct Credit {
    void *world, *city, *force, *target, *enemy;
    int month, defense, discount;
  } credit{};

  const AiFrontAssessment *find(void *world, void *city, void *force, void *target, void *enemy,
                                int now, const AiSupportConditions &support) const {
    if (!force || !enemy || force == enemy || !ai_next_to(city, target))
      return nullptr;
    // 240685+13BA8. 인접 도시 순서가 달라져도 목표 도시 자체로 찾는다.
    for (const auto &entry : comparisons) {
      const auto &state = entry.state;
      if (state.target == target && state.world == world && state.city == city && state.force == force &&
          state.enemy == enemy && now >= entry.month && now - entry.month <= 6 && entry.initial_power > 0 &&
          entry.defense.event == support.event && entry.candidates.rate == support.private_rate)
        return &entry;
    }

    return nullptr;
  }

  // 240685+E9C4. 같은 달의 같은 평가에서 나온 상세값만 기본 기록과 결합한다.
  int detailed(const AiFrontAssessment &request, const AiDefense &current, int now) const {
    if (now < request.month || now - request.month > 3 || request.defense != current)
      return 0;

    const auto &state = request.state;
    for (const auto &row : details)
      if (row.target == state.target && row.enemy == state.enemy && row.city == state.city &&
          row.force == state.force && row.world == state.world && row.month == request.month &&
          row.event == current.event && row.rate == request.candidates.rate &&
          row.attack == request.attack && row.defense == current.total())
        return row.final_defense;
    return 0;
  }

  int adjusted(const AiFrontAssessment &request, const AiDefense &current, int now) const {
    if (now - request.month > 3)
      return request.defense.total();
    if (const int result = detailed(request, current, now))
      return result;

    const auto &state = request.state;
    if (credit.world == state.world && credit.city == state.city && credit.force == state.force &&
        credit.target == state.target && credit.enemy == state.enemy && credit.month == now &&
        request.month == now && credit.defense == current.total())
      return std::max(1, current.total() - credit.discount);

    return current.total();
  }

  const AiFrontAssessment *select(void *world, void *city, void *force, int now, int capture,
                                  const AiSupportConditions &support, int available) {
    struct Candidate {
      const AiFrontAssessment *record;
      int defense;
      std::int64_t score;
    };

    std::array<Candidate, 6> choices{};
    int count = 0;
    const Candidate *best = nullptr, *previous = nullptr;
    std::int64_t highest = -1;

    for (const auto &row : comparisons) {
      auto *other = row.state.target;
      if (!other || row.state.world != world || !ai_next_to(city, other))
        continue;

      auto *enemy = ai_force_of(other);
      if (find(world, city, force, other, enemy, now, support) != &row || ai_allied(force, enemy))
        continue;

      const int defense = adjusted(row, row.defense, now);
      const auto ratio = std::max(1, row.estimate(available)) * 10000LL / defense;
      const int weight = 100 - 3 * (now - row.month);

      // 65ED는 가중 전에, 67CB와 6A17은 가중 후에 점수를 제한한다.
      const auto score = std::clamp(ratio, 1LL, 1000000LL) * weight / 100;
      auto &choice = choices[count++];
      choice = {&row, defense, std::clamp(ratio * weight / 100, 1LL, 1000000LL)};
      if (!best || score > highest || (score == highest && native_field<std::uint8_t>(other, 8) <
                                                           native_field<std::uint8_t>(best->record->state.target, 8))) {
        best = &choice;
        highest = score;
      }

      if (objective.target == other && objective.enemy == enemy && objective.world == world &&
          objective.city == city && objective.force == force && objective.capture == capture && now >= objective.month)
        previous = &choice;
    }

    if (!best) {
      objective = {};
      return nullptr;
    }

    // 6740~6895. 전환한 달부터 세 달 동안 기존 목표가 최고점의 85% 이상이면 유지한다.
    if (previous && previous != best && now < objective.hold_until && previous->score * 100 >= highest * 85) {
      best = previous;
      highest = previous->score;
    }

    const auto &current = *best->record;
    const bool review = best == previous && current.month - objective.month >= 3;
    bool switched = false;
    if (best == previous && now - capture >= 9 && current.attack < best->defense) {
      // 68C8~6971. 최초 전력비 대비 개선 폭이 3% 이하이면 당월에 다른 전선도 검토한다.
      if (review && current.attack * 100LL * objective.defense <= objective.attack * 103LL * best->defense)
        objective.stalled_month = now;
      // 240685+C024, 69B6. 일반 정체와 장기 정체 중 하나만 성립해도 대체 후보를 찾는다.
      if (objective.stalled_month == now || (now - capture >= 12 && campaign.stalled_now(current, now))) {
        const Candidate *alternative = nullptr;
        for (int i = 0; i < count; ++i) {
          const auto &choice = choices[i];
          if (&choice != best && choice.score * 100 >= highest * 85 &&
              (!alternative || choice.score > alternative->score))
            alternative = &choice;
        }

        if (alternative) {
          best = alternative;
          switched = true;
        }
      }
    }

    // 6E3E~6E98. 기준 갱신은 평가 월과 구별해 현재 월로 기록한다.
    const auto &selected = *best->record;
    if (best != previous) {
      objective = {
        world, city, force, selected.state.target, selected.state.enemy, capture, now,
                   selected.attack, best->defense, switched ? now + 3 : 0
      };
    } else if (review) {
      objective.month = now;
      objective.attack = selected.attack;
      objective.defense = best->defense;
    }

    return &selected;
  }

  void remember(AiFrontAssessment value, int minimum, std::uint64_t attempt, const AiSupportConditions &support) {
    const auto neighbours = ai_neighbours(value.state.city);
    const auto slot = std::find(neighbours.begin(), neighbours.end(), value.state.target);
    if (slot == neighbours.end())
      return;

    const auto &state = value.state;
    const auto index = slot - neighbours.begin();
    auto &destination = comparisons[index];
    const auto &prior = destination.state;
    const auto &progress = ai_city_progress[native_field<std::uint8_t>(state.city, 8)];
    value.initial_power = value.candidates.available();

    // 240685+7D17. 기록을 교체하거나 지운 직후 남은 후보로 목표를 갱신한다.
    const auto review = [&, city = state.city, world = state.world, force = state.force,
                         now = value.month, available = value.initial_power] {
      if (progress.owner == force && now - progress.capture >= 6 && available > 0 && available <= 100000000)
        select(world, city, force, now, progress.capture, support, available);
    };

    for (auto &entry : comparisons)
      if (&entry != &destination && entry.state.target == state.target)
        entry = {};

    for (auto &row : details)
      if (row.target == state.target)
        row = {};

    // 240685+7CF5. 동원 평가가 성립하지 않은 칸에 이전 전력을 남기지 않는다.
    if (value.initial_power <= 0 || value.initial_power > 100000000 || value.defense.total() > 100000000) {
      destination = {};
      details[index] = {};
      if (credit.target == state.target)
        credit = {};
      if (objective.target == state.target)
        objective = {};
      review();

      return;
    }

    if (value.attack < value.defense.total()) {
      value.inferior_months = 1;
      if (prior.world == state.world && prior.city == state.city && prior.force == state.force &&
          prior.target == state.target && prior.enemy == state.enemy && destination.month <= value.month &&
          destination.defense.event == value.defense.event && destination.candidates.rate == value.candidates.rate)
        value.inferior_months = std::clamp(destination.inferior_months + (destination.month < value.month), 1, 1000);
    }

    value.record_formation(minimum);
    const int final_defense = value.defense.front_defense(value.attack, value.discount);

    details[index] = {
      state.world, state.city, state.force, state.target, state.enemy, value.month, value.defense.event,
                      value.candidates.rate, value.attack, value.defense.total(), final_defense
    };

    campaign.observe(value, adjusted(value, value.defense, value.month),
                     progress.owner == state.force ? progress.capture : value.month, attempt);
    destination = std::move(value);
    review();
  }
};

std::array<AiFrontHistory, city_id_capacity + 1> ai_front_history{};

// 주공·수송 계획의 요청은 유지하되 장기 열세와 도시 한도는 합산 후 한 번 적용한다.
struct AiFrontRequest {
  int troops, food;
  int keep_troops = 0, keep_food = 0, power_gap = 0;
  int priority = 0, urgent = 0;
  int occupation = 0;                      // 새 점령지가 갖출 병사
  int attack = 0, defense = 0, goal = 0;   // 석 달 안에 잰 전선 목표의 전력과 갖출 병사
};

// 240685+1453C, BE9C. 출진 도시의 전체 편성과 이웃 적 도시의 가용 편성을 비교한다.
AiFrontRequest ai_battle_supply(void *world, void *city, void *force, int now) {
  const auto &history = ai_front_history[native_field<std::uint8_t>(city, 8)];
  auto *district = native_field<void *>(city, 0x90);
  const bool sortie = history.sortie.recent(world, city, force, now) && district == history.sortie.district;
  const bool occupied = history.occupation.recent(world, city, force, now);
  if (!sortie && !occupied)
    return {};

  if (!district || native_field<void *>(district, 0x58) ||
      native_field<void *>(city, 0x118) || native_field<std::uint8_t>(city, 0x105) ||
      native_field<std::uint8_t>(city, 0xE9) || ai_front_player_city(world, city) ||
      city == native_field<void *>(world, 0x1EDF08) || city == native_field<void *>(world, 0x1EDFB0))
    return {};

  const int regular = native_field<int>(city, 0xC4), food = native_field<int>(city, 0xC0);
  const int size = native_field<int>(city, 0x100);
  if (regular < 0 || regular > 999999 || food < 0 || food > 999999 || size <= 0 || size > 999999)
    return {};

  const AiSupportConditions support;
  const auto strength = [&](void *place, void *owner, bool ready) {
    AiFieldStrength field;
    ai_officers(place, [&](void *person) {
      if (ai_alive(person) && ai_field_member(person, place, owner, ready))
        field.add(native_field<int>(person, 0x374), native_field<int>(person, 0x368), support.private_rate);
    });
    return field;
  };

  const auto home = strength(city, force, false);
  int threat = 0, occupation_threat = 0;
  bool valid_occupation = occupied;

  for (void *other : ai_neighbours(city)) {
    if (!other)
      continue;

    auto *enemy = ai_force_of(other);
    if (!enemy) {
      valid_occupation = false;
      continue;
    }

    if (enemy == force || native_field<std::int8_t>(force, 0x149 + native_field<std::uint8_t>(enemy, 8)) > 0 ||
        (native_field<void *>(force, 0x1C8) &&
          native_field<void *>(force, 0x1C8) == native_field<void *>(enemy, 0x1C8)))
      continue;

    const bool active = !native_field<std::uint8_t>(other, 0x105) && !native_field<std::uint8_t>(other, 0xE9);
    if (!sortie && !active)
      continue;

    const auto opponent = strength(other, enemy, true);
    if (!opponent.valid)
      return {};

    const int strength_now = opponent.available(static_cast<int>(AiSupportConditions::mobilized(other)));
    threat = std::max(threat, strength_now);
    if (active)
      occupation_threat = std::max(occupation_threat, strength_now);
  }

  // 25C344+1A50. 정규병으로 환산한 현재 전력과 무장 전체의 최대 전력을 구별한다.
  const int capacity = home.troops.total(), power = home.power.total();
  if (!home.valid || capacity <= 0 || power <= 0)
    return {};

  const int current = home.available(regular);
  const int ceiling = std::min({999999, size * 2, regular + 20000, capacity});
  int sortie_goal = 0, occupation_goal = 0;
  const auto required = std::min(100000000LL, (threat * 105LL + 99) / 100);
  if (sortie && current * 2LL < threat && power >= required)
    sortie_goal = std::max(regular, std::min(ceiling, static_cast<int>((capacity * required + power - 1) / power)));

  // 240685+11495. 점령지는 최대 전력이 부족해도 수용 한도까지 채운다. 병력 환산 때만 올림한다.
  if (valid_occupation && current * 100LL < occupation_threat * 105LL) {
    const auto denominator = power * 100LL;
    const auto goal = (capacity * 105LL * occupation_threat + denominator - 1) / denominator;
    occupation_goal = std::max(regular, static_cast<int>(std::min<long long>(ceiling, goal)));
  }

  // 240685+1159E. 요청과 잉여량 양쪽에서 병력 목표를 먼저 합친 뒤 군량을 계산한다.
  const int keep = std::max(sortie_goal, occupation_goal);
  if (!keep)
    return {};

  const int stock = std::min(999999, keep * 2 + 1000);
  AiFrontRequest request{native_field<std::uint8_t>(city, 0x10B) == 2 ? keep - regular : 0,
                         native_field<std::uint8_t>(city, 0x10A) == 2 ? std::clamp(stock - food, 0, 50000) : 0,
                         keep, stock};

  request.occupation = occupation_goal;
  if (request.troops) {
    if (sortie_goal > regular) {
      request.priority = 12000;
      request.urgent = sortie_goal - regular;
    } else {
      const auto ready = strength(city, force, true);
      if (ready.valid && ready.troops.total() > 0) {
        request.priority = 11000;
        request.urgent = occupation_goal - regular;
      }
    }
  }

  return request;
}

AiFrontRequest ai_front_reinforcement(void *world, void *city, void *force, void *target, int now, int extra) {
  const auto id = native_field<std::uint8_t>(city, 8);
  const auto &progress = ai_city_progress[id];
  auto &history = ai_front_history[id];
  const bool automatic = !target;

  if (automatic) {
    const int kind = native_field<int>(city, 0x290);
    if (progress.owner != force || now - progress.capture < 6 || (kind != 1 && kind != 2) ||
        ai_front_player_city(world, city) || native_field<std::uint8_t>(city, 0x105) ||
        native_field<std::uint8_t>(city, 0xE9) ||
        std::none_of(history.comparisons.begin(), history.comparisons.end(),
                     [](const auto &row) { return row.state.target != nullptr; }))
      return {extra, 0};
  }

  const AiSupportConditions support;
  const auto *entry = automatic ? nullptr : history.find(world, city, force, target, ai_force_of(target), now, support);
  if (!automatic && !entry)
    return {extra, 0};

  const auto candidates = AiFrontCandidates::read(city, force, support.private_rate);
  AiFieldStrength field;
  for (const auto &officer : candidates.officers)
    field.add(officer.privates, officer.power, candidates.rate);
  const int available = field.available(candidates.limit);
  if (available <= 0)
    return {extra, 0};

  const int capacity = field.troops.total();
  if (automatic) {
    entry = history.select(world, city, force, now, progress.capture, support, available);
    if (!entry)
      return {extra, 0};
  }

  const int defense = history.adjusted(*entry, entry->defense, now);
  const bool inferior = entry->attack < defense;
  const int basis = inferior && entry->committed ? entry->committed : candidates.limit;
  int goal = std::min(capacity, entry->required(basis, defense, 999999));
  const bool add_unit = inferior && now - entry->month <= 3 && entry->additional_goal > goal;
  if (add_unit)
    goal = std::min(capacity, entry->additional_goal);

  // 240685+EB00, 6D77. 동원율을 되돌린 뒤 도시 기준값의 두 배를 넘지 않는다.
  const bool stalled = entry->inferior_months >= 2 && entry->unit_count > 0 && entry->unit_count < 10 &&
                       !entry->unassigned && progress.owner == force && now - progress.capture >= 12 &&
                       capacity <= candidates.limit;
  const int size = native_field<int>(city, 0x100);
  int ceiling = size > 0 && size <= 999999 ? std::min(999999, size * 2) : 999999;
  if (stalled)
    ceiling = std::min(ceiling, ai_front_supply.regular(std::max(capacity, entry->committed)));

  const int regular_goal = std::min(ceiling, ai_front_supply.regular(goal));
  if (regular_goal <= 0 || candidates.regular < 0 || candidates.regular > 999999 ||
      candidates.food < 0 || candidates.food > 999999)
    return {extra, 0};

  // 원래 요청과 주공 가산을 보존하고, 전선에서 새로 요청하는 두 물자는 독립적으로 판정한다.
  AiFrontRequest request{std::min(extra, std::max(0, ceiling - candidates.regular)), 0};
  if (native_field<std::uint8_t>(city, 0x10B) == 2)
    request.troops = std::max(request.troops, regular_goal - candidates.regular);
  if (native_field<std::uint8_t>(city, 0x10A) == 2)
    request.food = std::clamp(ai_front_supply.food_goal(regular_goal) - candidates.food, 0, 50000);
  request.power_gap = std::max(0, entry->required(entry->initial_power, defense, 100000000) - available);

  if (now - entry->month <= 3) {
    request.attack = entry->attack;
    request.defense = defense;
    request.goal = regular_goal;
  }

  if (inferior) {
    request.keep_troops = std::min(regular_goal, ai_front_supply.regular(capacity));
    request.keep_food = ai_front_supply.food_goal(request.keep_troops);
  }

  return request;
}

// 도시마다 급히 채울 병력과 그 순위. 출진 뒤 회복 12000, 새 점령지 11000, 재어 본 전선은 전력비로 7000~10900.
AiFrontRequest ai_urgent_request(void *world, void *city, void *force, int now) {
  auto request = ai_battle_supply(world, city, force, now);
  if (request.urgent)
    return request;

  const auto id = native_field<std::uint8_t>(city, 8);
  const int kind = native_field<int>(city, 0x290);
  if ((kind != 1 && kind != 2) || native_field<std::uint8_t>(city, 0x10B) != 2)
    return request;

  const auto general = ai_front_reinforcement(world, city, force, nullptr, now, 0);
  const auto &history = ai_front_history[id];
  const auto &objective = history.objective;
  if (general.troops < 1000 || objective.world != world || objective.city != city || objective.force != force)
    return request;

  const AiSupportConditions support;
  const auto *entry = history.find(world, city, force, objective.target, objective.enemy, now, support);
  if (!entry || now - entry->month > 3 || !entry->committed)
    return request;

  AiFieldStrength field;
  for (const auto &officer : AiFrontCandidates::read(city, force, support.private_rate).officers)
    field.add(officer.privates, officer.power, support.private_rate);
  const int mobilized = static_cast<int>(AiSupportConditions::mobilized(city));
  const int own = entry->estimate(field.available(mobilized));
  const int defense = history.adjusted(*entry, entry->defense, now);
  const auto ratio = own * 10000LL / std::max(1, defense);
  if (ratio < 7000 || ratio > 9999)
    return request;

  const int amount = std::min(general.troops, 20000), missing = std::max(1, defense - own);
  const int gain =
      entry->estimate(
        field.available(mobilized + amount * (ai_front_supply.limited ? ai_front_supply.rate : 100) / 100)) - own;
  if (gain < std::max(1000, missing * 2 / 100))
    return request;

  request.urgent = amount;
  request.priority =
      static_cast<int>(std::min<std::int64_t>(10900,
        ratio + std::min(2000LL, gain * 10000LL / std::max(missing, 1000))));
  return request;
}

std::uint32_t ai_gold_surplus(void *city, std::int32_t *stock, std::uint32_t any); // ai_staff_services.inl

// 240685+8038. 원작이 내보낼 수 있다고 정한 몫만 줄인다. 금과 현재 전투 양쪽은 그대로 둔다.
std::uint32_t ai_limited_surplus(void *city, std::int32_t *stock, std::uint32_t any) {
  if (!any || !ai_transport_enabled.load(std::memory_order_relaxed) || !ai_resupply_enabled)
    return any;

  auto *world = ai_world();
  if (!world || city == native_field<void *>(world, 0x1EDF08) || city == native_field<void *>(world, 0x1EDFB0))
    return any;

  auto *force = ai_force_of(city);
  if (!force || force == ai_player_force(world))
    return any;

  const int now = ai_month(world);
  auto plan = ai_front_reinforcement(world, city, force, nullptr, now, 0);
  const auto recent = ai_battle_supply(world, city, force, now);
  plan.keep_troops = std::max(plan.keep_troops, recent.keep_troops);
  plan.keep_food = std::max(plan.keep_food, recent.keep_food);
  if (!plan.keep_troops)
    return any;

  for (int k = 0; k < 3; ++k)
    if (stock[k] < 0 || stock[k] > 999999)
      return any;
  if (native_field<std::uint8_t>(city, 0x10B) == 2)
    stock[1] = std::min(stock[1], std::max(0, native_field<int>(city, 0xC4) - plan.keep_troops));
  if (native_field<std::uint8_t>(city, 0x10A) == 2)
    stock[0] = std::min(stock[0], std::max(0, native_field<int>(city, 0xC0) - plan.keep_food));

  return stock[0] || stock[1] || stock[2];
}

bool ai_transport_called_from(std::uintptr_t caller, std::uintptr_t after_call);
std::uint32_t ai_prepare_shipment(const AiTransportStaff &staff, std::int32_t *stock, std::uint32_t any, int own_food,
                                  int own_troops); // ai_share_services.inl
int ai_safety_need(void *world, void *city, void *force, int now);

std::uint32_t ai_surplus(void *city, std::int32_t *stock) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  auto any = reinterpret_cast<decltype(&ai_surplus)>(ai_surplus_hook.original)(city, stock);
  const int own_food = any && stock ? stock[0] : 0, own_troops = any && stock ? stock[1] : 0;
  any = ai_limited_surplus(city, stock, ai_gold_surplus(city, stock, any));

  const auto *staff = ai_transport_current;
  if (!staff || staff->city != city || !stock || !ai_resupply_enabled ||
      !ai_transport_enabled.load(std::memory_order_relaxed) ||
      !ai_transport_called_from(caller, 0x14585A8))
    return any;

  return ai_prepare_shipment(*staff, stock, any, own_food, own_troops);
}

// 처리 중인 수송이면 남은 양을, 아니면 게임이 잰 양을 읽는다.
bool ai_shipment_surplus(void *from, void *to, std::array<int, 3> &surplus) {
  if (ai_shipment.city != from)
    return reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6430)(from, surplus.data());

  surplus = ai_shipment.left;
  const auto &share = ai_front_shares[native_field<std::uint8_t>(from, 8)];
  if (share.active && share.to != to)
    surplus[share.kind] = 0;

  return surplus[0] > 0 || surplus[1] > 0 || surplus[2] > 0;
}

int ai_objective_stall(void *world, void *city, void *force, int now); // 아래 셋은 ai_march_services.inl
bool ai_corps_objective(void *city, void *target);
float ai_crowded_score(void *city, void *target, const AiSupportConditions &support, float score);
void ai_note_risk(void *city, void *target, void *force, void *enemy, const AiDefense &defense, int attack, int now);

// 240685+13B3C. 연패 감점 이후 상세 방어력이 늘어난 전선만 다시 평가한다.
float ai_front_score(void *world, void *city, void *force, void *target, int now, float score) {
  if (!(score > 0 && score < 10000000) || !target)
    return score;

  const int kind = native_field<int>(city, 0x290);
  if ((kind != 1 && kind != 2) || ai_front_player_city(world, city) ||
      native_field<std::uint8_t>(city, 0x105) || native_field<std::uint8_t>(city, 0xE9))
    return score;

  const auto &history = ai_front_history[native_field<std::uint8_t>(city, 8)];
  const AiSupportConditions support;
  score = ai_crowded_score(city, target, support, score);
  const auto *entry = history.find(world, city, force, target, ai_force_of(target), now, support);
  const int defense = entry ? history.adjusted(*entry, entry->defense, now) : 0;
  const bool raised = entry && defense > entry->defense.total();

  // 240685+BAA8. 오래 머문 전선 목표는 다른 이웃보다 15%씩 두 단계까지 앞세운다.
  if (!(raised && history.objective.attack < history.objective.defense) && history.objective.target == target)
    score *= 1.0f + 0.15f * static_cast<float>(ai_objective_stall(world, city, force, now));
  if (!entry || now - entry->month > 3)
    return score;

  // 240685+F9FC. 군단 목표라도 한 해 넘게 못 얻고 열세가 이어지면 전력비만큼 낮춘다.
  const auto &progress = ai_city_progress[native_field<std::uint8_t>(city, 8)];
  const bool stuck = progress.owner == force && now - progress.capture >= 12 && entry->inferior_months >= 2 &&
                     entry->attack < defense && ai_corps_objective(city, target);
  if (!raised && !stuck)
    return score;

  const int attack = entry->estimate(AiFrontCandidates::read(city, force, support.private_rate).available());
  if (attack <= 0 || attack >= defense)
    return score;

  const auto percent = std::clamp(attack * 100LL / defense, 50LL, 100LL);
  if (raised)
    score = score * static_cast<float>(percent) / 100.0f;
  return stuck ? score * static_cast<float>(std::min(percent, 99LL)) / 100.0f : score;
}

bool ai_coalition_relation(void *world, void *settings, void *commander, void *ruler) {
  if (commander == ruler)
    return true;

  const int a = native_field<std::uint16_t>(commander, 8);
  const int b = native_field<std::uint16_t>(ruler, 8);
  const int count = native_field<int>(world, 0x22B1B8);
  if (a < 1 || b < 1 || a > 5200 || b > 5200 || count < 1 || count > 5200)
    return false;

  const int first = native_field<int>(world, 0x226078 + std::min(a, b) * 4) - 1;
  const int second = native_field<int>(world, 0x226078 + std::max(a, b) * 4);
  if (first < 0 || first >= count || second < 1 || second > count)
    return false;

  const int index = first * (2 * count - first - 1) / 2 - first + second - 2;
  if (index < 0 || index > 0x18BBA3)
    return false;

  const auto relation = native_field<std::int16_t>(world, 0x22DD88 + index * 2);
  if (relation >= 0 && relation < 3000) {
    auto *pair = native_field<void *>(world, 0x57AE38 + relation * 8);
    if (pair && native_field<void *>(pair, 0x10) == commander && native_field<void *>(pair, 0x18) == ruler &&
        native_field<std::uint8_t>(pair, 8) == 3)
      return false;
  }

  auto *bond = reinterpret_cast<void *(*)(void *, void *, void *)>(native_ui_module + 0x16C4790)(world,
      commander, ruler);
  if (ai_alive(bond) && native_field<std::uint8_t>(bond, 0x18) == 1 && !(native_field<std::uint8_t>(bond, 0x19) & 1))
    return false;

  return native_field<std::int8_t>(world, 0x73B8 + index) >= native_field<int>(settings, 0x2B34);
}

int ai_coalition_credit(void *world, void *force, void *enemy, void *army, int units,
    const AiSupportConditions &support) {
  auto *coalition = native_field<void *>(force, 0x1C8);
  auto *commander = native_field<void *>(army, 0x300);
  if (!coalition || native_field<void *>(force, 0x1D0) != enemy || !commander ||
      commander != native_field<void *>(native_field<void *>(army, 0), 0x98) ||
      support.event == 1 || support.event == 4 || support.event == 7 || support.event == 13)
    return 0;

  const int minimum = native_field<int>(support.settings, 0x404);
  const int limit = native_field<int>(support.settings, 0x408);
  const float divisor = native_field<float>(reinterpret_cast<void *>(native_ui_module), 0x27AADE4);
  if (minimum < 1000 || minimum > 999999 || limit < 1 || limit > 3 || !(divisor >= 100 && divisor <= 100000))
    return 0;

  struct Ally { void *force, *ruler, *city; int troops; };
  std::array<Ally, 16> allies{};
  int count = 0;

  for (int id = 1; id <= 120; ++id) {
    auto *ally = native_field<void *>(world, 0x557390 + id * 8);
    if (!ally || ally == force || ally == enemy || native_field<void *>(ally, 0x1C8) != coalition ||
        native_field<void *>(ally, 0x1D0) != enemy)
      continue;

    auto *ruler = native_field<void *>(ally, 0xC0);
    auto *city = ai_alive(ruler) ? native_field<void *>(ruler, 0x20) : nullptr;
    if (!ai_alive(city) || ai_force_of(city) != ally)
      continue;
    if (count == 16)
      return 0;

    allies[count++] = {ally, ruler, city, native_field<int>(city, 0xC4)};
  }

  std::sort(allies.begin(), allies.begin() + count, [](const Ally &a, const Ally &b) { return a.troops > b.troops; });
  for (int i = 1; i < count; ++i)
    if (allies[i].troops == allies[i - 1].troops)
      return 0;
  int credit = 0, remaining = 20 - units;
  auto *player = ai_player_force(world);

  for (int i = 0; i < count && remaining > 0; ++i) {
    const auto [ally, ruler, city, troops] = allies[i];
    if (troops < minimum)
      break;
    if (ally == player || native_field<std::uint8_t>(ally, 0x1E0) || (native_field<std::uint8_t>(ally, 0x288) & 4) ||
        native_field<std::uint8_t>(city, 0x105) || native_field<std::uint8_t>(city, 0xE9))
      continue;

    const int days = support.arrival(city, force);
    if (days > 10 || !ai_coalition_relation(world, support.settings, commander, ruler))
      continue;

    int officers = 0, capacity = 200001, quality = 3001;
    bool invalid = false;
    ai_officers(city, [&](void *person) {
      if (!ai_alive(person) || ally != native_field<void *>(person, 0x18) ||
          native_field<void *>(person, 0x20) != city)
        return;

      auto *role = native_field<void *>(person, 0x10);
      auto *rank = native_field<void *>(person, 0xF0);
      if (!role) {
        invalid = true;
        return;
      }

      const auto status = native_field<std::uint8_t>(role, 8);
      if (status < 1 || status > 7)
        return;

      const int soldiers = native_field<int>(person, 0x374), power = native_field<int>(person, 0x368);
      if (!rank || soldiers < 1 || soldiers > 200000 || power < 1 || power > 3000) {
        invalid = true;
        return;
      }

      capacity = std::min({capacity, soldiers * support.private_rate / 100,
                           static_cast<int>(native_field<std::uint16_t>(rank, 0x10))});
      quality = std::min(quality, power);
      ++officers;
    });
    if (invalid || !officers || capacity < 1000)
      continue;

    int pool = std::min(troops / 2, std::max(0, (native_field<int>(city, 0xC0) - 1000) / 2));
    int sent = 0;
    const int slots = std::min({limit, remaining, officers});

    for (int k = 0; k < slots && pool >= (k ? 5000 : 1000); ++k) {
      const int n = std::min(pool, capacity);
      sent += n;
      pool -= n;
    }

    const int power = static_cast<int>(static_cast<float>(sent) * quality / divisor);
    credit += power * (30 - days) / 60;
    remaining -= slots;
  }

  return credit;
}

using AiBaseDefense = int (*)(void *, void *, void *, void *);

std::uint64_t ai_front_assess(void *city, void *target, void *enemy, void *rows, int attack) {
  const int base = reinterpret_cast<AiBaseDefense>(native_ui_module + 0x17A4070)(city, target, enemy, rows);
  const auto unchanged = (std::uint64_t{static_cast<std::uint32_t>(base)} << 32) | static_cast<std::uint32_t>(attack);
  if (!ai_resupply_enabled || ai_free_attempt || attack <= 0 || base <= 0 ||
      attack > 100000000 || base > 100000000 || !enemy || city == target)
    return unchanged;

  auto *world = ai_world();
  auto *army = static_cast<std::byte *>(rows) + 0xA8;
  if (!ai_is_city(world, city) || !ai_is_city(world, target) || native_field<void *>(army, 0) != city ||
      native_field<void *>(army, 0x10) != target || ai_force_of(target) != enemy)
    return unchanged;

  auto *force = ai_force_of(city);
  if (!force || force == enemy || force == ai_player_force(world) ||
      native_field<std::uint8_t>(enemy, 0x1E0) || (native_field<std::uint8_t>(enemy, 0x288) & 4))
    return unchanged;

  int units = 0;
  AiFrontFormation formation;

  for (int k = 0; k < 10; ++k) {
    const int row = 0x30 + k * 0x48;
    auto *leader = native_field<void *>(army, row);
    const int troops = native_field<int>(army, row + 0x28);
    if (!ai_alive(leader) || troops <= 0)
      continue;

    formation.units[k] = {
      {leader, native_field<void *>(army, row + 8), native_field<void *>(army, row + 16)},
                          troops, native_field<int>(leader, 0x368), native_field<std::uint8_t>(army, row + 0x18)
    };

    ++units;
  }

  if (!units)
    return unchanged;

  // 원군 선발과 연합 평가 사이에 다른 출진 판단이 끼어들면 이전 결과를 넘기지 않는다.
  static thread_local std::uint64_t sequence = 0;
  const auto attempt = ++sequence;
  const int month = ai_month(world);
  const AiSupportConditions support;
  AiDefense defense{base};
  if (!ai_select_defense(city, target, enemy, support, defense) || sequence != attempt ||
      ai_world() != world || ai_month(world) != month || ai_force_of(city) != force || ai_force_of(target) != enemy ||
      native_field<void *>(army, 0) != city || native_field<void *>(army, 0x10) != target)
    return unchanged;

  defense.assistance = ai_attack_assistance(world, city, target, force, static_cast<std::byte *>(rows) - 0x38, support);
  const int total = defense.total();

  // 227F02+5526, 5707. 연합군은 지원 반영 후의 열세만 보완한다.
  const int supported = defense.supported_attack(attack);
  int discount = 0;
  if (supported >= base && supported < total && supported * 100LL >= total * 85LL)
    discount = std::min(supported / 5, ai_coalition_credit(world, force, enemy, army, units, support));
  if (sequence != attempt)
    return unchanged;

  ai_note_risk(city, target, force, enemy, defense, supported + discount, month);
  auto &history = ai_front_history[native_field<std::uint8_t>(city, 8)];
  history.credit = {world, city, force, target, enemy, month, total, discount};
  auto *module = reinterpret_cast<void *>(native_ui_module);
  const int first = native_field<int>(module, 0x3BAEAB0);
  const int next = native_field<int>(module, 0x3BAEAB8);
  history.remember({ai_front_state(world, city, force, target, enemy), defense, month, attack, discount, formation,
                    AiFrontCandidates::read(city, force, support.private_rate)},
                   std::min(first, next) >= 1000 ? std::max(first, next) : 0, attempt, support);

  return (std::uint64_t{static_cast<std::uint32_t>(total)} << 32) | static_cast<std::uint32_t>(supported + discount);
}

game::NativePatchGroup ai_assessment_patch{};
game::NativePatchGroup ai_wandering_patches{};

bool set_ai_assessment(bool enabled) {
  auto &group = ai_assessment_patch;
  if (enabled && !group.count) {
    const auto address = native_ui_module + 0x145B1A7;
    constexpr auto original = game::native_hex("E8C48E3400");
    if (!game::native_bytes_match(address, original) ||
        (!ai_wandering_patches.applied &&
         !game::native_bytes_match(address + original.size(), game::native_hex("660F6EFB0F5BFF")))) {
      static std::once_flag noted;
      std::call_once(noted, [] { log_trait(L"인공지능 전선 보조 기록 생략: 출진 전력 비교 위치가 이미 변경됨"); });
      return true;
    }

    const auto cave = platform::windows::allocate_code_near(address, 0x1000);
    if (!cave)
      return false;

    // 원래 네 인수와 EBX를 넘긴다. 방랑군 전용 경로는 이 호출을 건너뛴다.
    auto code = game::native_hex("4883EC30895C242048B80000000000000000FFD04883C43089C348C1E820E900000000");
    if (!game::put_native_pointer(code, 10, reinterpret_cast<std::uintptr_t>(&ai_front_assess)) ||
        !game::put_native_rel32(code, code.size() - 4, cave + code.size() - 4, address + original.size()) ||
        (std::memcpy(reinterpret_cast<void *>(cave), code.data(), code.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), code.size())) ||
        !game::append_native_branch(group, address, cave, original)) {
      platform::windows::free_code(cave);
      return false;
    }
  }

  return !group.count || game::set_native_patch_group(group, enabled);
}

std::int64_t ai_front_ratio(void *city, void *target, int now) {
  const auto attack = ai_city_soldiers(city);
  const auto garrison = ai_city_soldiers(target);
  auto *enemy = ai_force_of(target);
  auto *force = ai_force_of(city);
  const auto &history = ai_front_history[native_field<std::uint8_t>(city, 8)];
  const AiSupportConditions support;
  auto *world = ai_world();

  if (const auto *record = history.find(world, city, force, target, enemy, now, support)) {
    const auto &entry = *record;
    const auto candidates = AiFrontCandidates::read(city, force, support.private_rate);
    const int available = candidates.available();
    const int estimate = available > 0 ? std::max(1, entry.estimate(available)) : 0;

    if (now - entry.month > 3) {
      if (estimate > 0)
        return std::min<std::int64_t>(1000000, estimate * 10000LL / entry.defense.total());
    } else {
      std::array<AiSupportSlot, 4> rows{};
      AiDefense current{reinterpret_cast<AiBaseDefense>(native_ui_module + 0x17A4070)(city, target, enemy,
          rows.data())};
      if (current.base > 0 && current.base <= 100000000 && ai_select_defense(city, target, enemy, support, current)) {
        current.assistance = entry.defense.assistance;
        if (entry.candidates == candidates && entry.state == ai_front_state(world, city, force, target, enemy) &&
            entry.formation.matches(candidates, entry.attack))
          return std::min<std::int64_t>(1000000, entry.attack * 10000LL / history.adjusted(entry, current, now));
        if (estimate > 0) {
          const int defense = history.detailed(entry, current, now) > 0
                                  ? entry.defense.front_defense(entry.attack, 0) : current.total();
          return std::min<std::int64_t>(1000000, estimate * 10000LL / defense);
        }
      }
    }
  }

  // No formed attack on record. Estimate using deliverable reinforcements only.
  std::array<std::int64_t, 2> strongest{};
  ai_visit_support(target, enemy, nullptr, [&](void *other) {
    auto *owner = ai_force_of(other);
    if (!owner || (owner != enemy && !ai_allied(owner, enemy)))
      return;

    auto available = support.ready(other, enemy, ai_city_soldiers(other), garrison) / 2;
    for (auto &slot : strongest)
      if (available > slot)
        std::swap(available, slot);
  });
  return attack * 10000 / std::max<std::int64_t>(1, garrison + strongest[0] + strongest[1]);
}

void reset_ai_transport_runtime() {
  ai_transport_staff = {};
  ai_routes = {};
  ai_urgent_supply = {};
  ai_front_shares = {};
  ai_front_plans = {};
  ai_front_history.fill({});
}

AiFrontPlan *ai_front_plan(void *city, void *force, int now) {
  auto &plan = ai_front_plans[native_field<std::uint8_t>(city, 8)];
  if (!plan.target)
    return nullptr;

  if (plan.force != force || now < plan.last_delivery || now - plan.month > 6 ||
      !ai_alive(plan.target) || ai_force_of(plan.target) != plan.enemy ||
      !ai_next_to(city, plan.target) || ai_allied(force, plan.enemy)) {
    plan = {};
    return nullptr;
  }

  return &plan;
}

// 원래 목표와 상대가 그대로인데 두 번 이상 보낸 뒤에도 병력비가 나빠졌다면 다른 전선과 다시 경쟁시킨다.
std::int64_t ai_review_supply(void *city, void *force, void *enemy, int now, std::int64_t score) {
  const auto *plan = ai_front_plan(city, force, now);
  const auto ratio = ai_front_ratio(city, enemy, now);
  if (!plan || plan->target != enemy || !plan->repeated(now))
    return score;

  return ratio < plan->initial_ratio ? score * ratio / plan->initial_ratio : score;
}

// 원작 수송 처리에서 실제로 옮겨진 몫만 기록한다. 취소된 명령은 기존 기록도 건드리지 않는다.
void ai_transfer(void *actor, void *from, void *to, int gold, int food, int troops) {
  const auto original = reinterpret_cast<decltype(&ai_transfer)>(ai_transfer_hook.original);
  auto *staff = ai_transport_current;
  std::array<int, 3> surplus{};
  bool exporting = false;

  if (staff && staff->city == from && ai_resupply_enabled) {
    exporting = ai_shipment_surplus(from, to, surplus);
    if (ai_shipment.city == from) {
      const std::array<int, 3> loaded{food, troops, gold};
      for (int k = 0; k < 3; ++k)
        ai_shipment.left[k] = std::max(0, ai_shipment.left[k] - loaded[k]);
      if (auto &share = ai_front_shares[native_field<std::uint8_t>(from, 8)]; share.to == to)
        share.active = false;
    }
  }

  if (!staff || staff->city != from || !ai_resupply_enabled || !ai_transport_enabled.load(std::memory_order_relaxed) ||
      !ai_alive(to) || ai_force_of(to) != staff->force || !ai_faces_enemy(to, staff->force)) {
    original(actor, from, to, gold, food, troops);
    return;
  }

  AiSupplyRoute route{staff->world, staff->force, from, to, staff->month};
  std::array<int, 3> demand{}, before{};
  reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6190)(to, demand.data());
  auto *urgent = ai_urgent_current;
  const int initial = native_field<int>(from, 0xC4);
  const bool assigned = urgent && urgent->source == from && urgent->target == to && troops > 0;

  if (assigned) {
    const auto recent = ai_urgent_request(staff->world, to, staff->force, staff->month);
    troops = exporting ? std::min({troops, std::max(0, surplus[1]), urgent->remaining(initial, recent.urgent)}) : 0;
    if (!troops && !food && !gold)
      return;
  }

  for (int k = 0; k < 3; ++k) {
    before[k] = native_field<int>(to, ai_stock_fields[k]);
    route.floor[k] = native_field<int>(from, ai_stock_fields[k]) - surplus[k];
    route.goal[k] = before[k] + demand[k];
  }

  original(actor, from, to, gold, food, troops);
  // 240685+256B. 출발지와 도착지 모두 명령량만큼 변했을 때만 배정량에서 차감한다.
  if (assigned && troops > 0 &&
      initial - native_field<int>(from, 0xC4) == troops && native_field<int>(to, 0xC4) - before[1] == troops)
    urgent->delivered += troops;
  bool delivered = false;

  for (int k = 0; k < 3; ++k) {
    route.received[k] = std::max(0, native_field<int>(to, ai_stock_fields[k]) - before[k]);
    delivered |= route.received[k] > 0;
  }

  if (!delivered)
    return;

  ai_routes[native_field<std::uint8_t>(from, 8)] = route;
  const auto id = native_field<std::uint8_t>(staff->force, 8);
  if (!ai_focus_enabled || id >= ai_focus.size())
    return;

  const auto &focus = ai_focus[id];
  if (focus.hammer != to || !focus.target || !ai_next_to(to, focus.target))
    return;

  auto *enemy = ai_force_of(focus.target);
  if (!enemy || enemy == staff->force || ai_allied(staff->force, enemy))
    return;

  auto &plan = ai_front_plans[native_field<std::uint8_t>(to, 8)];
  if (!ai_front_plan(to, staff->force, route.month) || plan.target != focus.target) {
    plan = {staff->force, focus.target, enemy, route.month, route.month, 0, route.goal};
    plan.initial_ratio = ai_front_ratio(to, focus.target, route.month);
  }

  if (route.month - plan.last_delivery > 3)
    plan.deliveries = 0;
  plan.previous_delivery = plan.last_delivery;
  plan.last_delivery = route.month;
  ++plan.deliveries;
}

bool ai_transport_eligible(void *officer, const AiTransportStaff &staff) {
  if (!ai_alive(officer) || native_field<void *>(officer, 0x18) != staff.force ||
      native_field<void *>(officer, 0x20) != staff.city ||
      officer == native_field<void *>(staff.world, 0xE0) ||
      (native_field<std::uint8_t>(officer, 0x320) & 1))
    return false;
  std::uint8_t reason = 0;
  return reinterpret_cast<bool (*)(void *, std::uint8_t *, std::uint16_t, int)>(native_ui_module + 0x1933340)(
    officer, &reason, 0xFFFF, 0);
}

// 재배치 후보를 읽기 전에 도시마다 한 번 호출한다. 시야/화면 갱신에서는 호출하지 않는다.
bool ai_transport_refresh_administrator(void *city) {
  if (!ai_transport_enabled.load(std::memory_order_relaxed))
    return false;

  auto *world = ai_world();
  if (!ai_is_city(world, city) || !ai_alive(city))
    return false;

  const auto number = native_field<std::uint8_t>(city, 8);
  auto &staff = ai_transport_staff[number];
  staff = {};
  auto *force = ai_force_of(city);
  if (!force || force == ai_player_force(world))
    return false;

  staff.city = city;
  staff.force = force;
  staff.district = native_field<void *>(city, 0x90);
  staff.world = world;
  staff.month = ai_month(world);

  const bool front = ai_faces_enemy(city, force);
  std::array<int, 3> surplus{};
  bool exporting = reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6430)(city, surplus.data());
  if (exporting) {
    exporting = false;
    for (std::size_t target = 1; target <= static_cast<std::size_t>(native_max_city_id()) && !exporting; ++target) {
      auto *destination = native_field<void *>(world, native_city_offset() + target * 8);
      if (!ai_alive(destination) || destination == city || ai_force_of(destination) != force)
        continue;

      std::array<int, 3> demand{};
      if (reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6190)(destination, demand.data()))
        for (std::size_t kind = 0; kind < demand.size(); ++kind)
          exporting = exporting || (demand[kind] > 0 && surplus[kind] > 0);
    }
  }

  // 227F02+1704. 잉여가 크게 쌓인 내륙은 당장 받을 도시가 없어도 한 사람을 모병에 쓰지 않는다.
  if (!exporting && !front && native_field<int>(city, 0x290) != 1 && native_field<int>(city, 0x290) != 2) {
    const auto around = ai_neighbours(city);
    const bool inland = std::none_of(around.begin(), around.end(), [&](void *other) {
      return other && ai_force_of(other) != force;
    });
    exporting = inland && ((native_field<std::uint8_t>(city, 0x10A) == 3 && native_field<int>(city, 0xC0) > 200000) ||
                           (native_field<std::uint8_t>(city, 0x10B) == 3 && native_field<int>(city, 0xC4) > 50000) ||
                           (native_field<std::uint8_t>(city, 0x109) == 3 && native_field<int>(city, 0xBC) > 30000));
  }

  const auto stat = reinterpret_cast<std::uint8_t (*)(void *, std::uint8_t)>(native_ui_module + 0x17118D0);
  int administrative = -1, carrying = INT32_MAX;
  std::vector<void *> eligible;
  ai_officers(city, [&](void *officer) {
    if (officer == native_field<void *>(city, 0x98) || !ai_transport_eligible(officer, staff))
      return;

    eligible.push_back(officer);
    const int score = front ? stat(officer, 3) + stat(officer, 4) : 0;
    if (front && score > administrative) {
      staff.administrator = officer;
      administrative = score;
    }
  });

  // 내정 담당과 수송 담당을 같은 사람으로 예약하지 않는다. 적은 전투 전력의 여유 인원을 맡긴다.
  if (exporting)
    for (auto *officer : eligible) {
      const int power = ai_officer_power(officer);
      if (officer != staff.administrator && power < carrying) {
        staff.courier = officer;
        carrying = power;
      }
    }

  return true;
}

bool ai_transport_staff_reserved(void *officer, void *origin) {
  if (!ai_transport_enabled.load(std::memory_order_relaxed))
    return false;
  const auto &staff = ai_transport_staff[native_field<std::uint8_t>(origin, 8)];
  return staff.city == origin && staff.world == ai_world() && staff.month == ai_month(staff.world) &&
         staff.district == native_field<void *>(origin, 0x90) && staff.force == ai_force_of(origin) &&
         staff.force != ai_player_force(staff.world) && native_field<void *>(officer, 0x18) == staff.force &&
         (staff.administrator == officer || staff.courier == officer) && native_field<void *>(officer, 0x20) == origin;
}

// 군단 하나의 배치(1451550)가 시작되기 전에 그 군단 도시들의 담당자를 정한다.
void ai_transport_reserve_corps(void *corps) {
  auto *world = ai_transport_enabled.load(std::memory_order_relaxed) && ai_alive(corps) ? ai_world() : nullptr;
  if (!world)
    return;

  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);
  for (auto *each = begin; each && each < end; ++each)
    if (ai_alive(*each) && native_field<void *>(*each, 0x90) == corps)
      ai_transport_refresh_administrator(*each);
}

bool ai_arrival_reserved(void *officer, void *city); // ai_staff_services.inl

// 게임의 배치가 옮길 장수를 거르는 세 자리에서 담당자와 막 닿은 무장을 뺀다. 17A8010 은 배치 밖에서도 쓰이고
// 풍운의 첩보도 그 입구를 고치므로, 함수 대신 호출이 돌아온 자리(ai_ensure_posting_patches)에서 부른다.
bool ai_posting_free(void *officer) {
  auto *city = native_field<void *>(officer, 0x20);
  return !ai_is_city(ai_world(), city) ||
      (!ai_transport_staff_reserved(officer, city) && !ai_arrival_reserved(officer, city));
}

std::vector<void *> ai_transport_pool(void *pool) {
  std::vector<void *> actors;
  const auto *key = native_field<const std::uint32_t *>(pool, 8);
  const auto index = key ? *key : 0x14000u;
  auto **heads = native_field<void **>(reinterpret_cast<void *>(native_ui_module), 0x34C8630);
  const auto capacity = native_field<std::uint32_t>(reinterpret_cast<void *>(native_ui_module), 0x34C8660);
  if (!heads || index >= capacity)
    return actors;

  auto *node = heads[index];
  for (int count = 0; node && count < 5201; ++count, node = native_field<void *>(node, 8))
    actors.push_back(native_field<void *>(node, 0));
  return actors;
}

void ai_transport_driver(void *self, void *city, int phase) {
  const auto original = reinterpret_cast<decltype(&ai_transport_driver)>(ai_transport_driver_hook.original);
  if (!ai_transport_enabled.load(std::memory_order_relaxed)) {
    original(self, city, phase);
    return;
  }

  if (!ai_transport_refresh_administrator(city)) {
    original(self, city, phase);
    return;
  }

  const auto number = native_field<std::uint8_t>(city, 8);
  auto &staff = ai_transport_staff[number];

  struct Scope {
    AiTransportStaff *previous;
    AiUrgentSupply *urgent;
    AiShipment shipment;

    ~Scope() {
      ai_transport_current = previous;
      ai_urgent_current = urgent;
      ai_shipment = shipment;
    }
  } scope{
    std::exchange(ai_transport_current, staff.city == city ? &staff : nullptr),
          std::exchange(ai_urgent_current, nullptr), std::exchange(ai_shipment, AiShipment{})
  };

  original(self, city, phase);
}

void *ai_transport_actor(void *pool, void *governor, int *used) {
  auto *selected =
      reinterpret_cast<decltype(&ai_transport_actor)>(ai_transport_actor_hook.original)(pool, governor, used);
  auto *staff = ai_transport_current;
  if (!staff || !ai_transport_enabled.load(std::memory_order_relaxed) || !selected ||
      selected != staff->administrator ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x145857E)
    return selected;

  // 원본이 선택한 내정 담당을 운송으로 비우는 경우에만 같은 후보 목록에서 대안을 고른다.
  for (auto *officer : ai_transport_pool(pool))
    if (officer != staff->administrator && ai_transport_eligible(officer, *staff))
      return officer;
  if (governor != staff->administrator && ai_transport_eligible(governor, *staff))
    return governor;

  return nullptr;
}

void *ai_transport_next(void *pool, void *governor, int *used, std::int16_t skill) {
  auto *selected =
      reinterpret_cast<decltype(&ai_transport_next)>(ai_transport_next_hook.original)(pool, governor, used, skill);
  auto *staff = ai_transport_current;
  if (!staff || !selected || !ai_transport_enabled.load(std::memory_order_relaxed))
    return selected;

  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  const bool recruiting = caller == native_ui_module + 0x1459514;
  const bool carrying = caller == native_ui_module + 0x1458949;
  if ((!recruiting || selected != staff->courier) && (!carrying || selected != staff->administrator))
    return selected;

  void *fallback = nullptr;
  for (auto *officer : ai_transport_pool(pool)) {
    if ((recruiting && officer == staff->courier) || (carrying && officer == staff->administrator) ||
        !ai_transport_eligible(officer, *staff))
      continue;
    if (skill < 1 || skill > 300 ||
        reinterpret_cast<int (*)(void *, std::int16_t)>(native_ui_module + 0x170C080)(officer, skill))
      return officer;
    if (!fallback)
      fallback = officer;
  }

  if (governor && governor != selected && ai_transport_eligible(governor, *staff)) {
    if (skill < 1 || skill > 300 ||
        reinterpret_cast<int (*)(void *, std::int16_t)>(native_ui_module + 0x170C080)(governor, skill))
      return governor;
    if (!fallback)
      fallback = governor;
  }

  return fallback;
}

bool ai_transport_destination_cargo(void *source, void *destination, std::array<int, 3> &surplus,
                                    std::array<int, 3> &demand) {
  auto *staff = ai_transport_current;
  if (!staff || source != staff->city || staff->world != ai_world() ||
      ai_force_of(source) != staff->force || staff->force == ai_player_force(staff->world) ||
      !ai_is_city(staff->world, destination) || destination == source ||
      !ai_alive(destination) || ai_force_of(destination) != staff->force)
    return false;
  if (!ai_shipment_surplus(source, destination, surplus) ||
      !reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6190)(destination, demand.data()))
    return false;

  for (std::size_t kind = 0; kind < demand.size(); ++kind)
    if (surplus[kind] > 0 && demand[kind] > 0)
      return true;
  // 군단/도시의 기본 목적지는 일반 금 수요와 별도로 3AB8까지 금을 채운다.
  auto *district = native_field<void *>(source, 0x90);
  if (destination == native_field<void *>(source, 0x118) ||
      (district && destination == native_field<void *>(district, 0x58))) {
    auto *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
    return surplus[2] > 0 && native_field<int>(destination, 0xBC) < native_field<int>(settings, 0x3AB8);
  }

  return false;
}

// 통합치트 V1.152 는 수송 튕김을 고치며 목적지 고르기 호출 명령(1458725, 145874C)을 자기 조각으로 보낸다(V1.15 는 호출
// 다음 자리를 덮어 돌아올 주소가 그대로였다). 그러면 돌아올 주소가 치트 조각이 되므로, 그 호출이 E9 로 바뀌었고 부른 곳이
// 게임 밖이면 같은 자리로 본다.
bool ai_transport_called_from(std::uintptr_t caller, std::uintptr_t after_call) {
  if (caller == native_ui_module + after_call)
    return true;

  const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(native_ui_module);
  const auto end =
      native_ui_module + reinterpret_cast<const IMAGE_NT_HEADERS64 *>(
        native_ui_module + dos->e_lfanew)->OptionalHeader.SizeOfImage;
  return (caller < native_ui_module || caller >= end) &&
         *reinterpret_cast<const std::uint8_t *>(native_ui_module + after_call - 5) == 0xE9;
}

void *ai_transport_primary(void *source, void *destination, void *cities) {
  auto *selected =
      reinterpret_cast<decltype(&ai_transport_primary)>(ai_transport_primary_hook.original)(source,
        destination, cities);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  if (!ai_transport_current || !ai_transport_enabled.load(std::memory_order_relaxed) ||
      (caller != native_ui_module + 0x1458701 && !ai_transport_called_from(caller, 0x145872A)))
    return selected;

  // 기본 목적지의 요청이 이미 해소되었으면 원본의 다음 목적지/우선순위 탐색으로 넘긴다.
  ai_urgent_current = nullptr;
  std::array<int, 3> available{}, needed{};
  return selected && ai_transport_destination_cargo(source, selected, available, needed) ? selected : nullptr;
}

// 240685+14444, 1CF7. 통과할 수 있는 도시와 실제로 받을 수 있는 도시를 구별한다.
void *ai_urgent_destination(const AiTransportStaff &staff, int available, void *cities) {
  auto *source = staff.city;
  auto *district = staff.district;

  const auto eligible = [&](void *city) {
    return !ai_front_player_city(staff.world, city) && !native_field<std::uint8_t>(city, 0x105) &&
           !native_field<std::uint8_t>(city, 0xE9) && !(native_field<std::uint16_t>(city, 0x120) & 0x2080) &&
           !native_field<void *>(city, 0x118) && native_field<std::uint8_t>(city, 0x10B) == 2 &&
           city != native_field<void *>(staff.world, 0x1EDF08) && city != native_field<void *>(staff.world, 0x1EDFB0);
  };

  const int kind = native_field<int>(source, 0x290);
  if (available < 1000 || !district || native_field<void *>(district, 0x58) ||
      (kind != 0 && kind != 3 && kind != 4) || !eligible(source))
    return nullptr;

  for (auto *other : ai_neighbours(source))
    if (other && ai_force_of(other) != staff.force)
      return nullptr;

  const auto id = native_field<std::uint8_t>(source, 8);
  auto &plan = ai_urgent_supply[id];
  const int current = native_field<int>(source, 0xC4);
  if (plan.world != staff.world || plan.source != source || plan.force != staff.force ||
      plan.district != district || plan.month != staff.month)
    plan = {staff.world, source, staff.force, district, nullptr, staff.month, current, available};

  const int spent = plan.initial - current;
  if (spent < 0 || spent > plan.surplus || plan.surplus - spent < 1000)
    return nullptr;

  // 게임이 이번 수송에 넘긴 목록 밖의 도시로는 돌리지 않는다. 수송을 시작하며 미리 정할 때는 목록이 없다.
  std::array<bool, 256> listed{};
  listed.fill(!cities);
  if (cities)
    ai_list_items(cities, [&](void *each) {
      if (ai_alive(each))
        listed[native_field<std::uint8_t>(each, 8)] = true;
    });
  std::array<void *, 52> queue{source};
  std::array<bool, 256> visited{};
  visited[id] = true;

  std::size_t count = 1;
  void *best = nullptr;
  int priority = 0, need = 0, kept = 0;

  for (std::size_t next = 0; next < count; ++next) {
    for (auto *candidate : ai_neighbours(queue[next])) {
      if (!candidate || !ai_alive(candidate) || ai_force_of(candidate) != staff.force ||
          native_field<void *>(candidate, 0x90) != district)
        continue;

      const auto number = native_field<std::uint8_t>(candidate, 8);
      if (std::exchange(visited[number], true))
        continue;

      if (count < queue.size())
        queue[count++] = candidate;
      if ((plan.delivered && candidate != plan.target) || !listed[number] || !eligible(candidate))
        continue;

      const auto request = ai_urgent_request(staff.world, candidate, staff.force, staff.month);
      if (request.urgent < 1000)
        continue;

      if (candidate == plan.target)
        kept = request.urgent;
      if (request.priority < priority ||
          (best && request.priority == priority && number >= native_field<std::uint8_t>(best, 8)))
        continue;

      best = candidate;
      priority = request.priority;
      need = request.urgent;
    }
  }

  // 240685+2A90. 이번 달에 정한 곳이 아직 목록에 있으면 더 급한 곳이 생겨도 바꾸지 않는다.
  if (kept) {
    best = plan.target;
    need = kept;
  }

  if (!best)
    return nullptr;

  if (best != plan.target) {
    plan.budget = std::min({10000, need, (plan.surplus - spent) / 2, available / 2});
    plan.target = best;
  }

  if (!plan.remaining(current, need))
    return nullptr;

  ai_urgent_current = &plan;
  return best;
}

void *ai_transport_destination(void *source, int *surplus, void *cities) {
  auto *selected =
      reinterpret_cast<decltype(&ai_transport_destination)>(ai_transport_destination_hook.original)(source,
        surplus, cities);
  if (!ai_transport_current || !ai_transport_enabled.load(std::memory_order_relaxed) ||
      !ai_transport_called_from(reinterpret_cast<std::uintptr_t>(_ReturnAddress()), 0x1458751))
    return selected;

  std::array<int, 3> available{}, needed{};
  // 고정 목적지와 기존 반복 수송을 우선하고, 긴급 보강은 같은 군단의 연결 도시에서 찾는다.
  const auto &route = ai_routes[native_field<std::uint8_t>(source, 8)];
  const auto &staff = *ai_transport_current;
  ai_urgent_current = nullptr;

  if (const auto &share = ai_front_shares[native_field<std::uint8_t>(source, 8)];
      ai_resupply_enabled && ai_shipment.city == source && share.active) {
    bool listed = false;
    ai_list_items(cities, [&](void *candidate) { listed |= candidate == share.to; });
    if (listed && ai_alive(share.to) && ai_force_of(share.to) == staff.force)
      return share.to;
  }

  if (ai_resupply_enabled) {
    void *best = nullptr;
    std::int64_t best_ratio = -1;
    ai_list_items(cities, [&](void *candidate) {
      if (candidate == source || !ai_alive(candidate) || ai_force_of(candidate) != staff.force)
        return;

      const auto *plan = ai_front_plan(candidate, staff.force, staff.month);
      if (!plan || !plan->repeated(staff.month))
        return;

      const auto ratio = ai_front_ratio(candidate, plan->target, staff.month);
      if (ratio <= 0 || !ai_transport_destination_cargo(source, candidate, available, needed))
        return;

      const auto request = ai_front_reinforcement(staff.world, candidate, staff.force, plan->target, staff.month, 0);
      if (ratio >= 10000 && !request.power_gap)
        return;

      for (int k = 0; k < 3; ++k)
        if (available[k] > 0 && needed[k] > 0 &&
            (native_field<int>(candidate, ai_stock_fields[k]) < plan->goal[k] ||
             (k == 0 && request.food > 0) || (k == 1 && request.troops > 0)) &&
            (ratio > best_ratio || (ratio == best_ratio && candidate == selected))) {
          best = candidate;
          best_ratio = ratio;
          break;
        }
    });
    if (best)
      return best;

    if (source == staff.city && staff.world == ai_world() && staff.force == ai_force_of(source) &&
        staff.district == native_field<void *>(source, 0x90) && staff.month == ai_month(staff.world) && surplus) {
      if (auto *urgent = ai_urgent_destination(staff, surplus[1], cities)) {
        // 240685+2A90. 원래 고른 도시가 이웃 적에 견주어 안전할 때만 긴급 목적지로 돌린다.
        if (!selected || selected == urgent || !ai_transport_destination_cargo(source, selected, available, needed) ||
            ai_safety_need(staff.world, selected, staff.force, staff.month) == 0)
          return urgent;
        ai_urgent_current = nullptr;
      }
    }
  }

  if (ai_resupply_enabled && route.from == source && route.world == staff.world && route.force == staff.force &&
      staff.month >= route.month && staff.month - route.month <= 3 && route.to != selected &&
      ai_alive(route.to) && ai_force_of(route.to) == staff.force && ai_faces_enemy(route.to, staff.force)) {
    constexpr std::array<int, 3> flags{0x10A, 0x10B, 0x109};
    bool eligible = false;
    ai_list_items(cities, [&](void *candidate) { eligible |= candidate == route.to; });
    if (eligible && ai_transport_destination_cargo(source, route.to, available, needed)) {
      for (int k = 0; k < 3; ++k)
        if (route.received[k] > 0 && available[k] > 0 && needed[k] > 0 &&
            native_field<std::uint8_t>(source, flags[k]) == 2 &&
            native_field<int>(source, ai_stock_fields[k]) > route.floor[k] &&
            native_field<int>(route.to, ai_stock_fields[k]) < route.goal[k])
          return route.to;
    }
  }

  return selected && ai_transport_destination_cargo(source, selected, available, needed) ? selected : nullptr;
}

bool ai_surplus_ready = false;

bool ai_ensure_surplus_hook() {
  if (ai_surplus_ready)
    return true;
  if (!game::native_bytes_match(native_ui_module + 0x17A6436, game::native_hex("4157488D68A14881ECD0000000")))
    return false;

  if (!ai_surplus_hook.target) {
    const auto hook =
        ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + 0x17A6430),
          reinterpret_cast<void *>(&ai_surplus));
    if (!hook)
      return false;
    ai_surplus_hook = *hook;
  }

  return ai_surplus_ready = ui_detail::enable_hook(ai_surplus_hook) == 0;
}

bool set_ai_transport(bool enabled) {
  if (enabled && !ai_transport_hooks_ready) {
    constexpr std::array<std::uintptr_t, 6> sites{0x145D1D0, 0x1461060, 0x1461470, 0x1458A20, 0x1458B10, 0x18A56D0};
    if (!game::native_bytes_match(native_ui_module + sites[0], game::native_hex("488BC4488948085541564157488BEC48")) ||
        !game::native_bytes_match(native_ui_module + sites[1], game::native_hex("40565741564883EC4048C7442420FEFF")) ||
        !game::native_bytes_match(native_ui_module + sites[2], game::native_hex("6644894C242055565741544155415641")) ||
        !game::native_bytes_match(native_ui_module + sites[3], game::native_hex("48895C241048896C2418574883EC2049")) ||
        !game::native_bytes_match(native_ui_module + sites[4], game::native_hex("488BC4554154415541564157488DA8A8")) ||
        !game::native_bytes_match(native_ui_module + sites[5], game::native_hex("4885C90F844007000055535657415441")) ||
        !ai_ensure_surplus_hook())
      return false;

    const std::array<void *, 6> detours{reinterpret_cast<void *>(&ai_transport_driver),
        reinterpret_cast<void *>(&ai_transport_actor),
      reinterpret_cast<void *>(&ai_transport_next), reinterpret_cast<void *>(&ai_transport_primary),
      reinterpret_cast<void *>(&ai_transport_destination), reinterpret_cast<void *>(&ai_transfer)};

    std::array<ui_detail::Hook *, 6> hooks{&ai_transport_driver_hook, &ai_transport_actor_hook, &ai_transport_next_hook,
      &ai_transport_primary_hook, &ai_transport_destination_hook, &ai_transfer_hook};
    for (std::size_t index = 0; index < hooks.size(); ++index) {
      if (!hooks[index]->target) {
        const auto hook =
            ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + sites[index]), detours[index]);
        if (!hook)
          return false;
        *hooks[index] = *hook;
      }
    }

    for (std::size_t index = 0; index < hooks.size(); ++index) {
      if (ui_detail::enable_hook(*hooks[index]) == 0)
        continue;
      for (std::size_t undo = 0; undo < index; ++undo)
        ui_detail::disable_hook(*hooks[undo]);
      return false;
    }

    ai_transport_hooks_ready = true;
  }

  ai_transport_enabled.store(enabled, std::memory_order_relaxed);
  if (!enabled)
    reset_ai_transport_runtime();
  return true;
}
