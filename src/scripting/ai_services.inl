// The strategic AI policy items of the options tab (인공지능). The sites are checked
// against the game's bytes first, so an item whose sites another mod already
// changed is refused instead of stacked on top.
game::AiWarPolicy ai_war_policy;
std::mutex ai_war_policy_mutex;
std::atomic<std::uint64_t> ai_policy_pending{0};
std::atomic<std::uint64_t> ai_policy_restore_pending{0};
// Set while ai_take_vacant marches on a vacant city (see there).
thread_local bool ai_forming_vacant = false;

void *ai_runtime_world = nullptr;
void reset_ai_runtime();
void ai_note_free_march(void *packet, bool succeeded);

struct AiFreeAttempt;
thread_local AiFreeAttempt *ai_free_attempt = nullptr;

void sync_ai_runtime(void *world) {
  if (world != ai_runtime_world)
    reset_ai_runtime();
}

// What the items below read. World (module + 2E98BC8): + E0 the player's officer
// (+ 18 its force), + 72D0 year, + 72D2 month, + 7360 the forces in turn order, +
// 73A8 whose turn it is. City: + 8 number, + 20 six neighbours, + 90 district (+ 10
// force, + 20 commander), + 98 governor, + A8 the target it means to attack, + C0
// food, + C4 soldiers. Force: + 8 number, + C0 ruler. Every object answers "still
// in use" from its vtable + 48.
void *ai_world() { return native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8); }

bool ai_alive(void *object) {
  return object && reinterpret_cast<bool (*)(void *)>((*static_cast<void ***>(object))[9])(object);
}

// Whether a pointer is one of the game's cities (world + 546808 + number * 8),
// told without reading through it.
bool ai_is_city(void *world, void *candidate) {
  if (!world || !candidate)
    return false;
  for (std::size_t number = 1; number <= static_cast<std::size_t>(native_max_city_id()); ++number)
    if (native_field<void *>(world, native_city_offset() + number * 8) == candidate)
      return true;
  return false;
}

void *ai_force_of(void *city) {
  void *district = city ? native_field<void *>(city, 0x90) : nullptr;
  return ai_alive(district) ? native_field<void *>(district, 0x10) : nullptr;
}

std::int32_t ai_month(void *world) {
  return native_field<std::int16_t>(world, 0x72D0) * 12 + native_field<std::uint8_t>(world, 0x72D2);
}

// The date as the log lines carry it.
std::wstring ai_date(void *world) {
  return L" (" + std::to_wstring(native_field<std::int16_t>(world, 0x72D0)) + L"년 " +
         std::to_wstring(native_field<std::uint8_t>(world, 0x72D2)) + L"월)";
}

void *ai_player_force(void *world) {
  void *player = native_field<void *>(world, 0xE0);
  return ai_alive(player) ? native_field<void *>(player, 0x18) : nullptr;
}

// The neighbours of a city that are cities in use.
std::array<void *, 6> ai_neighbours(void *city) {
  std::array<void *, 6> cities{};
  for (std::size_t link = 0; link < cities.size(); ++link) {
    void *other = native_field<void *>(city, 0x20 + link * 8);
    if (other && native_field<void *>(other, 0) == native_field<void *>(city, 0) && ai_alive(other))
      cities[link] = other;
  }

  return cities;
}

// 장수가 출진에 실을 수 있는 사병(풍운 「사병운용」, SetOfficerPrivates). 사병은 게임 밖 값이라 도시
// 병사(+ C4)에 들어 있지 않다. 출진하면 사병부터 싣고(battle_stat_services.inl), 수비 부대도 싣고 나오므로 전력을
// 견주는 곳은 도시 병사에 그 도시 장수들의 이 값을 더한 ai_city_soldiers 를 쓴다. 값을 주는 모드가 없으면 0 이다.
// ai_officer_held_privates 는 장수가 가진 사병 전부(세력 무관)로, 도시정보 화면의 사병 줄이 쓴다.
std::array<std::atomic<std::uint16_t>, 0x10000> ai_officer_privates{}, ai_officer_held_privates{};
std::int64_t ai_city_soldiers(void *city);

// argument = 출진 가능 사병 | 가진 사병 << 16.
std::int64_t set_officer_privates(std::uint64_t officer, std::int64_t counts) {
  if (officer > 0xFFFF || counts < 0 || counts > 0xFFFF'FFFF)
    return static_cast<int>(Status::InvalidApi);
  if (officer == 0) {
    for (auto &each : ai_officer_privates)
      each.store(0, std::memory_order_relaxed);
    for (auto &each : ai_officer_held_privates)
      each.store(0, std::memory_order_relaxed);
  } else {
    ai_officer_privates[officer].store(static_cast<std::uint16_t>(counts), std::memory_order_relaxed);
    ai_officer_held_privates[officer].store(static_cast<std::uint16_t>(counts >> 16), std::memory_order_relaxed);
  }

  return 1;
}

// Stalled forces (item 5), our own. A force that has not marched for half a year
// gets a better attack roll and a lower strength margin for its own decisions:
// the two settings are raised around the game's decision call and put back after.
// REA 145BDC0 calls 145B440 (attack a force) and, when that did nothing, 145BA10
// (take a vacant city) for one city; both return nonzero when an army marched.
// The count starts when a force is first seen in this session.
using AiCityDecision = std::uint64_t (*)(void *, void *);
ui_detail::Hook ai_attack_decision_hook{}, ai_vacant_decision_hook{};
bool ai_stalled_hooks_ready = false;
// The four items that ride on the two decision hooks: 0 stalled forces, 1 weak
// points, 2 support (item 9), 3 repeated defeats (item 12), 4 main effort (item 15),
// 5 historical regions (item 16).
std::array<bool, 6> ai_decision_items{};
enum class AiStallScope { Combined, City, Force, Both };
AiStallScope ai_stall_scope = AiStallScope::Combined;

struct AiProgress {
  void *owner = nullptr;
  int march = 0, capture = 0;

  void observe(void *force, int now) {
    if (owner != force || march > now || capture > now)
      *this = {force, now, now};
  }

  bool stalled(int now) const { return now - march >= 6 || now - capture >= 12; }

  int steps(const AiProgress &side, int now) const {
    const bool city_stalled = stalled(now), force_stalled = side.stalled(now);
    switch (ai_stall_scope) {
    case AiStallScope::City: return city_stalled;
    case AiStallScope::Force: return force_stalled;
    case AiStallScope::Both: return city_stalled && force_stalled;
    default: return !city_stalled ? 0 : force_stalled && now - capture >= 12 ? 2 : 1;
    }
  }
};

std::array<AiProgress, 121> ai_force_progress{};
std::array<AiProgress, city_id_capacity + 1> ai_city_progress{};
constexpr int ai_stalled_roll = 20, ai_stalled_margin = 15;

// Weak points (item 6), our own. REA 145B440 reads the city's chosen target from
// city + A8; both are cities with their soldiers at + C4. A city that outnumbers
// its target's garrison rolls higher for this one decision, and one that is
// outnumbered holds back instead of spending the army.
int ai_opportunism_roll(void *city) {
  void *target = native_field<void *>(city, 0xA8);
  if (!target)
    return 0;

  const std::int64_t own = ai_city_soldiers(city);
  const std::int64_t theirs = std::max<std::int64_t>(ai_city_soldiers(target), 1);
  if (own >= theirs * 3)
    return 30;
  if (own >= theirs * 2)
    return 15;
  if (own * 10 < theirs * 7)
    return -25;

  return 0;
}

// The game weighs only the army it put together against the whole defense it expects,
// so a city with several times the target's soldiers still holds back. With such a
// lead the needed margin is cut by this much.
int ai_opportunism_margin(void *city) {
  void *target = native_field<void *>(city, 0xA8);
  if (!target)
    return 0;

  const std::int64_t own = ai_city_soldiers(city);
  const std::int64_t theirs = std::max<std::int64_t>(ai_city_soldiers(target), 1);
  if (own >= theirs * 3)
    return 100;
  if (own >= theirs * 2)
    return 70;
  if (own * 2 >= theirs * 3)
    return 40;

  return 0;
}

// Support (item 9), our own. Around the target stand cities that can send help to
// either side: the target's own force's neighbours (relief) and the attacker's
// other cities next to it (help). Relief that matches the attacking city's whole
// garrison asks for a wider margin; help worth twice the relief allows a narrower
// one. Added to the margin for this one decision.
int ai_support_margin(void *city) {
  void *target = native_field<void *>(city, 0xA8);
  void *ours = ai_force_of(city), *theirs = ai_alive(target) ? ai_force_of(target) : nullptr;
  if (!ours || !theirs || ours == theirs)
    return 0;

  std::int64_t help = 0, relief = 0;
  for (void *other : ai_neighbours(target)) {
    if (!other || other == city)
      continue;
    void *owner = ai_force_of(other);
    if (owner == ours)
      help += ai_city_soldiers(other);
    else if (owner == theirs)
      relief += ai_city_soldiers(other);
  }

  if (relief >= ai_city_soldiers(city))
    return 20;
  if (help > 0 && help >= relief * 2)
    return -15;

  return 0;
}

// 수동 전투의 정산은 출진 함수가 돌아온 뒤에도 이어진다.
struct AiDefeat {
  void *attacker = nullptr, *defender = nullptr;
  int month = 0, count = 0;

  void observe(void *side, void *owner, int now) {
    if (side != attacker || owner != defender || now < month || now - month > 12)
      *this = {side, owner, now, 0};
  }
};

// 12개월 기록이 끝난 뒤에도 36개월까지 남는 패전. 졌을 때의 전력과 동원 병력을 함께 둔다.
struct AiLongDefeat {
  void *attacker = nullptr, *defender = nullptr;
  int month = 0, count = 0, power = -1, mobilized = 0;

  void observe(void *side, void *owner, int now, int months) {
    if (side != attacker || owner != defender || now < month || now - month > months)
      *this = {side, owner, now};
  }
};

struct AiRisk {
  void *attacker = nullptr, *defender = nullptr;
  int first = 0, last = 0;
};

std::array<std::array<AiLongDefeat, city_id_capacity + 1>, city_id_capacity + 1> ai_long_defeats{};
std::array<std::array<AiRisk, city_id_capacity + 1>, city_id_capacity + 1> ai_risks{};
bool ai_resupply_enabled = false;
std::array<std::array<AiDefeat, city_id_capacity + 1>, city_id_capacity + 1> ai_defeats{};
std::array<std::int32_t, city_id_capacity + 1> ai_city_fought{};
constexpr int ai_resupply_months = 4;

bool ai_repeated_loss(void *city, void *target, int now) {
  if (!ai_decision_items[3])
    return false;

  auto &record = ai_defeats[native_field<std::uint8_t>(city, 8)][native_field<std::uint8_t>(target, 8)];
  record.observe(ai_force_of(city), ai_force_of(target), now);
  return record.count >= 2;
}

ui_detail::Hook ai_score_hook{};
bool ai_score_ready = false;

float ai_front_score(void *world, void *city, void *force, void *target, int now, float score);
float ai_memory_score(void *city, void *target, void *force, int now, float score);
bool ai_weak_candidate(void *world, void *city, void *force, void *target, int now, float score);
float ai_breakthrough_score(void *world, void *city, void *force, void *target, int now, float score);

extern bool ai_measured_march;

// 일반 목표 비교와 권고 실패 보정 경로에서만 원작의 후보 점수를 조정한다.
float ai_target_score(void *city, void *target) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  float score = reinterpret_cast<decltype(&ai_target_score)>(ai_score_hook.original)(city, target);
  if ((!ai_decision_items[3] && !ai_resupply_enabled && !ai_measured_march) || score < 0 ||
      (caller != native_ui_module + 0x144D263 &&
       (!ai_war_policy.cave || caller - ai_war_policy.cave >= 0x1000)))
    return score;

  auto *force = ai_force_of(city);
  auto *world = ai_world();
  if (!world || !force || force == ai_player_force(world))
    return score;

  const int now = ai_month(world);
  if (ai_weak_candidate(world, city, force, target, now, score))
    score = ai_breakthrough_score(world, city, force, target, now, score);
  if (score <= 0)
    return 0; // 게임은 0보다 큰 점수만 후보로 삼는다.

  score = ai_memory_score(city, target, force, now, score);
  return ai_resupply_enabled ? ai_front_score(world, city, force, target, now, score) : score;
}


bool ai_needs_full_army(void *city, void *target);

// Historical regions (item 16): how much a ruler wants each city, in percent of an
// ordinary one. The mod sets them (SetAiRegionWeight); 100 where nothing is set, and
// a city marked 0 is one that ruler's cities never march on.
struct AiRegionRule {
  int percent = -1; // An explicit 0 or 100 must take precedence over inheritance.
  int since = 0;
};

using AiRegionRules = std::array<AiRegionRule, city_id_capacity + 1>;
std::unordered_map<std::uint16_t, AiRegionRules> ai_region_weights;
// A home city (300) adds 40 to the attack roll and takes 20 off the margin; an
// attack outside a ruler's regions loses 20 of the roll.
constexpr int ai_region_roll_step = 5, ai_region_margin_step = 10, ai_region_outside_roll = 20, ai_region_outside = 0;
std::mutex ai_region_mutex;

// Called under ai_region_mutex. The optional city component knows which base city
// supplies each added city's province, even when using the stock AI data file.
AiRegionRule ai_region_rule(const AiRegionRules &rules, std::uint8_t id) {
  if (id >= rules.size())
    return {};
  if (id > 51 && rules[id].percent < 0) {
    using Source = int (*)(int);
    static Source source = nullptr;
    if (!source)
      if (auto cities = GetModuleHandleW(L"S8.Pungun.Cities.dll"))
        source = reinterpret_cast<Source>(GetProcAddress(cities, "S8CityRegionSource"));
    const int parent = source ? source(id) : 0;
    if (parent > 0 && parent <= 51)
      return rules[parent];
  }

  return rules[id];
}

// What the mod set for this force's ruler and city; -1 for a ruler without regions.
int ai_region_listed(void *force, void *city) {
  void *ruler = native_field<void *>(force, 0xC0);
  if (!ai_alive(ruler))
    return -1;

  std::lock_guard lock(ai_region_mutex);
  const auto found = ai_region_weights.find(native_field<std::uint16_t>(ruler, 8));
  const std::uint8_t id = native_field<std::uint8_t>(city, 8);
  if (found == ai_region_weights.end() || id >= found->second.size())
    return -1;

  const auto rule = ai_region_rule(found->second, id);
  void *world = ai_world();
  if (world && rule.since > native_field<std::int16_t>(world, 0x72D0))
    return 0;

  return rule.percent < 0 ? 100 : rule.percent;
}

// Whether the ruler's year for the city (the [weight, year] of the regions) is still to come.
bool ai_region_early(void *force, void *city) {
  void *ruler = native_field<void *>(force, 0xC0);
  void *world = ai_world();
  if (!ai_alive(ruler) || !world)
    return false;

  std::lock_guard lock(ai_region_mutex);
  const auto found = ai_region_weights.find(native_field<std::uint16_t>(ruler, 8));
  const std::uint8_t id = native_field<std::uint8_t>(city, 8);

  return found != ai_region_weights.end() &&
         ai_region_rule(found->second, id).since > native_field<std::int16_t>(world, 0x72D0);
}

bool ai_allied(void *one, void *other);

// Whether a city of the ruler's regions still lies next to the force, vacant or held
// by a force it is not allied with. Looked at once a month for each force.
struct AiRegionOpen {
  std::int32_t month;
  bool open;
};

std::array<AiRegionOpen, 256> ai_region_open_of{};

bool ai_region_open(void *force) {
  void *world = ai_world();
  if (!world)
    return false;

  auto &known = ai_region_open_of[native_field<std::uint8_t>(force, 8)];
  const std::int32_t now = ai_month(world);
  if (known.month == now)
    return known.open;

  known = {now, false};
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);

  for (auto *each = begin; each && each < end && !known.open; ++each) {
    if (!ai_alive(*each) || ai_force_of(*each) != force)
      continue;
    for (void *other : ai_neighbours(*each)) {
      void *owner = other ? ai_force_of(other) : nullptr;
      if (other && owner != force && !(owner && ai_allied(owner, force)) && ai_region_listed(force, other) > 100)
        known.open = true;
    }
  }

  return known.open;
}

// Romance events (item 16). The mod hands over what the events still to come ask of
// the map (SetAiEventRule), read out of the game's event scripts: a ruler holding a
// city (script order 220), a ruler's force being there at all (200), and who may
// keep the emperor (1332). Kept while the event has neither run nor become
// impossible. Event (world + 554E08 + number * 8): + C kind, + 10 its romance (+ 61
// over), + F9 impossible, + FD run, + FE shut out. The emperor is kept by whoever
// holds the city at world + 192F60 while world + 7353 is 0 (REA 1773400).
struct AiEventRule {
  std::uint16_t event, ruler;
  std::uint8_t city;
};

std::vector<AiEventRule> ai_event_holds, ai_event_rulers;

// Two rulers who do not march on each other until the event has run (or cannot), or
// until the month named (year * 12 + month), whichever the rule gives.
struct AiEventTruce {
  std::uint16_t event, one, other;
  std::int32_t until;
};

std::vector<AiEventTruce> ai_event_truces;
// A war of the history: once the event has run (0 for none) and the month has come
// (0 for none), the ruler goes for every city of the other, and no one else does.
std::vector<AiEventTruce> ai_event_campaigns;
constexpr int ai_event_campaign = 800, ai_region_home = 300;
// A war of the history is marched on from a little behind too.
constexpr std::int64_t ai_war_least = 80;
std::vector<std::uint16_t> ai_event_enthroners;

// What an event comes after (another event, or a romance) and the month it waits for.
// When all of those have come and the event cannot run for ai_event_grace months, or
// the game marks it impossible, the history has gone another way: the historical AI
// (item 16) lifts every limit until a new play begins.
struct AiEventOrder {
  std::uint16_t event, after;
  bool romance;
  std::int32_t since;
};

std::vector<AiEventOrder> ai_event_orders;
std::array<std::int32_t, 0x4B1> ai_event_due{};
std::int32_t ai_history_month = -1;
bool ai_history_released = false;
constexpr std::int32_t ai_event_grace = 6;
// The last event of the history (제갈량 dies at 오장원, 234): once it has run, or
// ai_event_grace months after its month where the play never came to it, the
// historical AI lets go and the forces play on their own.
constexpr std::uint16_t ai_history_last_event = 925;

// The month an event's history happened in: before it the historical AI does not wait
// for the event. The player may run it whenever the game's own conditions hold. 0 for none.
std::array<std::int32_t, 0x4B1> ai_event_floor{};

bool ai_history_on() { return ai_decision_items[5] && !ai_history_released; }
constexpr int ai_event_goal = 400;

// What is kept this month: for each city the ruler no one else marches on while he
// holds it, the ruler an event wants to see take it, and the rulers who must last.
struct AiEventGuard {
  std::int32_t month = -1;
  std::array<std::uint16_t, city_id_capacity + 1> keeper{}, taker{};
  std::vector<std::uint16_t> lasting;
  std::vector<std::pair<std::uint16_t, std::uint16_t>> truces, campaigns;
};

AiEventGuard ai_event_guard;

std::uint16_t ai_ruler_of(void *force) {
  void *ruler = ai_alive(force) ? native_field<void *>(force, 0xC0) : nullptr;
  return ai_alive(ruler) ? native_field<std::uint16_t>(ruler, 8) : std::uint16_t{};
}

bool ai_event_pending(void *world, std::uint16_t number) {
  void *event = number && number <= 0x4B0 ? native_field<void *>(world, 0x554E08 + number * 8) : nullptr;
  void *romance = ai_alive(event) ? native_field<void *>(event, 0x10) : nullptr;
  return ai_alive(romance) && native_field<std::uint8_t>(event, 0xC) == 1 &&
      !native_field<std::uint8_t>(romance, 0x61) &&
         !native_field<std::uint8_t>(event, 0xF9) && !native_field<std::uint8_t>(event, 0xFD) &&
         !native_field<std::uint8_t>(event, 0xFE);
}

const AiEventGuard &ai_event_guard_now(void *world) {
  const std::int32_t now = ai_month(world);
  if (ai_event_guard.month == now)
    return ai_event_guard;

  AiEventGuard guard{.month = now};
  std::lock_guard lock(ai_region_mutex);
  // A month that goes back is another play.
  if (now < ai_history_month) {
    ai_event_due.fill(0);
    ai_history_released = false;
  }

  ai_history_month = now;
  // REA 1B41930 (event) says whether an event's conditions hold now.
  std::array<std::uint8_t, 0x4B1> state{}; // 1 something before it is still to come, 2 all of it has come

  for (const auto &order : ai_event_orders) {
    void *before = order.romance ? native_field<void *>(world, 0x583038 + order.after * std::size_t{8})
                                 : native_field<void *>(world, 0x554E08 + order.after * std::size_t{8});
    const bool come =
        ai_alive(before) && native_field<std::uint8_t>(before, order.romance ? 0x61 : 0xFD) && now >= order.since;
    state[order.event] = !come || state[order.event] == 1 ? 1 : 2;
  }

  for (std::uint16_t number = 1; number < state.size() && !ai_history_released; ++number) {
    void *event = state[number] == 2 ? native_field<void *>(world, 0x554E08 + number * std::size_t{8}) : nullptr;
    void *romance = ai_alive(event) ? native_field<void *>(event, 0x10) : nullptr;
    // An event shut out (+ FE) or of a romance that is over went the way of another
    // branch: that is the history too.
    if (!ai_alive(romance) || native_field<std::uint8_t>(event, 0xC) != 1 || native_field<std::uint8_t>(event, 0xFD) ||
        now < ai_event_floor[number] ||
        native_field<std::uint8_t>(event, 0xFE) || native_field<std::uint8_t>(romance, 0x61) ||
        reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1B41930)(event)) {
      ai_event_due[number] = 0;
      continue;
    }

    if (!ai_event_due[number])
      ai_event_due[number] = now;
    const bool impossible = native_field<std::uint8_t>(event, 0xF9) != 0;
    if (ai_decision_items[5] && (impossible || now - ai_event_due[number] >= ai_event_grace)) {
      ai_history_released = true;
      log_trait(L"인공지능 역사적 AI 해제 사건 " + std::to_wstring(number) +
                (impossible ? L" 불가"
                  : L" 성립하지 않음 " + std::to_wstring(now - ai_event_due[number]) + L"개월") + ai_date(world));
    }
  }

  if (void *last = native_field<void *>(world, 0x554E08 + ai_history_last_event * std::size_t{8});
      ai_decision_items[5] && !ai_history_released && ai_event_floor[ai_history_last_event]) {
    const bool ran = ai_alive(last) && native_field<std::uint8_t>(last, 0xFD);
    if (ran || now >= ai_event_floor[ai_history_last_event] + ai_event_grace) {
      ai_history_released = true;
      log_trait(std::wstring{L"인공지능 역사적 AI 해제 역사의 끝 "} + (ran ? L"오장원 사건 실행됨"
          : L"오장원의 달이 지남") + ai_date(world));
    }
  }

  // The events come in the order of the history, so of the rulers the events still to
  // come want in a city he does not hold, the one of the earliest event is its taker.
  // Only a ruler who leads a force now can be one; a force without a city counts
  // (world + 21BDF0 + id * 8 is the officer, + 18 his force, whose + C0 is its ruler).
  std::array<std::uint16_t, city_id_capacity + 1> wanted{};
  const auto leads = [&](std::uint16_t ruler) {
    void *officer = ruler && ruler <= 1200 ? native_field<void *>(world, 0x21BDF0 + ruler * 8) : nullptr;
    void *force = ai_alive(officer) ? native_field<void *>(officer, 0x18) : nullptr;
    return ai_alive(force) && native_field<void *>(force, 0xC0) == officer;
  };

  for (const auto &hold : ai_event_holds) {
    if (hold.city > native_max_city_id())
      continue;

    void *city = native_field<void *>(world, native_city_offset() + hold.city * 8);
    if (!ai_alive(city) || !ai_event_pending(world, hold.event))
      continue;

    if (ai_ruler_of(ai_force_of(city)) == hold.ruler) {
      guard.keeper[hold.city] = hold.ruler;
    } else if ((!wanted[hold.city] || hold.event < wanted[hold.city]) &&
               leads(hold.ruler)) {
      wanted[hold.city] = hold.event;
      guard.taker[hold.city] = hold.ruler;
    }
  }

  for (const auto &campaign : ai_event_campaigns) {
    void *begun = campaign.event ? native_field<void *>(world, 0x554E08 + campaign.event * 8) : nullptr;
    if ((!campaign.event || (ai_alive(begun) && native_field<std::uint8_t>(begun, 0xFD))) && now >= campaign.until)
      guard.campaigns.emplace_back(campaign.one, campaign.other);
  }

  for (const auto &truce : ai_event_truces)
    if ((truce.event || truce.until) && (!truce.event || ai_event_pending(world, truce.event)) &&
        (!truce.until || now < truce.until))
      guard.truces.emplace_back(truce.one, truce.other);
  for (const auto &needed : ai_event_rulers)
    if (std::ranges::find(guard.lasting, needed.ruler) == guard.lasting.end() && ai_event_pending(world, needed.event))
      guard.lasting.push_back(needed.ruler);
  void *court = native_field<std::uint8_t>(world, 0x7353) ? nullptr : native_field<void *>(world, 0x192F60);
  const std::uint16_t host = ai_alive(court) ? ai_ruler_of(ai_force_of(court)) : std::uint16_t{};
  const std::uint8_t seat = host ? native_field<std::uint8_t>(court, 8) : std::uint8_t{};
  const bool enthroned = seat && seat < guard.keeper.size() &&
                         std::ranges::find(ai_event_enthroners, host) != ai_event_enthroners.end();
  if (enthroned)
    guard.keeper[seat] = host;

  const auto kept = std::ranges::count_if(guard.keeper, [](std::uint16_t ruler) { return ruler != 0; });
  if (kept || !guard.lasting.empty() || !guard.truces.empty() || !guard.campaigns.empty())
    log_trait(L"인공지능 역사 사건 보호 도시 " + std::to_wstring(kept) + L" 군주 "
      + std::to_wstring(guard.lasting.size()) +
              L" 황제 도시 " + std::to_wstring(enthroned ? seat : 0) + L" 휴전 " + std::to_wstring(guard.truces.size())
              + L" 전쟁 " + std::to_wstring(guard.campaigns.size()) +
              ai_date(world));
  return ai_event_guard = std::move(guard);
}

// What the events make of a march by this force on this city: 0 not to be marched
// on (kept by its holder for an event, held by a ruler under truce with this one, a
// ruler's last city, or wanted by an event for another ruler), ai_event_goal a city
// an event wants this ruler to take, -1 nothing.
int ai_event_weight(void *force, void *city) {
  void *world = ai_world();
  void *owner = world ? ai_force_of(city) : nullptr;
  const std::uint8_t id = native_field<std::uint8_t>(city, 8);
  if (!world || owner == force || id > native_max_city_id())
    return -1;

  const auto &guard = ai_event_guard_now(world);
  const std::uint16_t mine = ai_ruler_of(force), theirs = ai_ruler_of(owner);

  // A war of the history comes before what is kept: its ruler goes for the city, the
  // others leave it to him.
  bool warred = false;
  for (const auto &[one, other] : guard.campaigns) {
    if (theirs && other == theirs && one == mine)
      return ai_event_campaign;
    warred = warred || (theirs && other == theirs);
  }

  if (warred)
    return 0;
  if (theirs && guard.keeper[id] == theirs && mine != theirs)
    return 0;

  for (const auto &[one, other] : guard.truces)
    if (mine && theirs && ((one == mine && other == theirs) || (one == theirs && other == mine)))
      return 0;
  if (theirs && std::ranges::find(guard.lasting, theirs) != guard.lasting.end() &&
      ai_region_listed(force, city) < ai_region_home) {
    int cities = 0;
    for (std::size_t number = 1; number <= static_cast<std::size_t>(native_max_city_id()); ++number) {
      void *other = native_field<void *>(world, native_city_offset() + number * 8);
      cities += ai_alive(other) && ai_force_of(other) == owner;
    }

    if (cities <= 1)
      return 0;
  }

  if (!guard.taker[id])
    return -1;
  if (mine == guard.taker[id])
    return ai_event_goal;

  // Another ruler marches on it only where his own regions count it for more than the
  // taker's do.
  std::lock_guard lock(ai_region_mutex);
  const auto listed = [&](std::uint16_t ruler) {
    const auto found = ai_region_weights.find(ruler);
    if (found == ai_region_weights.end() || id >= found->second.size())
      return 0;

    const auto rule = ai_region_rule(found->second, id);
    return rule.percent < 0 ? 100 : rule.percent;
  };

  return listed(mine) > 100 && listed(mine) > listed(guard.taker[id]) ? -1 : 0;
}

// target = kind << 56 | event << 32 | ruler << 16 | city. Kind 1 a hold, 2 a ruler
// who must last, 3 a ruler who may keep the emperor, 4 a truce (argument = the other
// ruler | the month it ends << 16, the event or the month may be 0), 5 a war (argument
// the same, the month the one it begins; the event is one that must have run); target
// 0 forgets them all.
std::int64_t set_ai_event_rule(std::uint64_t target, std::int64_t argument) {
  std::lock_guard lock(ai_region_mutex);
  ai_event_guard.month = -1;
  if (target == 0) {
    ai_event_holds.clear();
    ai_event_rulers.clear();
    ai_event_enthroners.clear();
    ai_event_truces.clear();
    ai_event_campaigns.clear();
    ai_event_orders.clear();
    ai_event_floor.fill(0);
    ai_event_due.fill(0);
    ai_history_released = false;

    return 1;
  }

  const auto kind = target >> 56;
  const AiEventRule rule{static_cast<std::uint16_t>(target >> 32), static_cast<std::uint16_t>(target >> 16),
                         static_cast<std::uint8_t>(target)};
  if ((target >> 48 & 0xFF) || (target >> 8 & 0xFF) || (rule.ruler == 0 && kind != 7) || kind < 1 || kind > 7 ||
      (kind < 3 && (rule.event == 0 || rule.event > 0x4B0)) || rule.event > 0x4B0 ||
      (kind == 1 && (rule.city < 1 || rule.city > native_max_city_id())))
    return static_cast<int>(Status::InvalidApi);

  if (kind == 7) {
    if (!rule.event || rule.ruler || rule.city || argument < 1 || argument > 0xFFFF)
      return static_cast<int>(Status::InvalidApi);
    ai_event_floor[rule.event] = static_cast<std::int32_t>(argument);
    return 1;
  }

  if (kind == 6) {
    if (!rule.event || rule.ruler > 0x4B0 || rule.city > 1 || argument < 0 || argument > 0xFFFF)
      return static_cast<int>(Status::InvalidApi);
    ai_event_orders.push_back({rule.event, rule.ruler, rule.city == 1, static_cast<std::int32_t>(argument)});
    return 1;
  }

  if (kind >= 4) {
    const AiEventTruce truce{rule.event, rule.ruler, static_cast<std::uint16_t>(argument),
                             static_cast<std::int32_t>(argument >> 16 & 0xFFFF)};
    if (!truce.other || truce.other == truce.one || (!truce.event && !truce.until) || rule.city)
      return static_cast<int>(Status::InvalidApi);

    (kind == 4 ? ai_event_truces : ai_event_campaigns).push_back(truce);
    return 1;
  }

  if (kind == 1)
    ai_event_holds.push_back(rule);
  else if (kind == 2)
    ai_event_rulers.push_back(rule);
  else
    ai_event_enthroners.push_back(rule.ruler);
  return 1;
}

// What an event asks comes first. A city outside a ruler's regions is not marched
// on while one inside them is still to be had, and counts for half an ordinary city
// after that.
int ai_region_weight(void *force, void *city) {
  if (!ai_history_on() || !force || !city)
    return 100;
  // An event's goal or a war of the history does not come before the city's year either.
  if (const int asked = ai_event_weight(force, city); asked >= 0)
    return asked > 0 && ai_region_early(force, city) ? 0 : asked;

  const int listed = ai_region_listed(force, city);
  if (listed < 0)
    return 100;
  if (listed != 100)
    return listed;

  return ai_region_open(force) ? 0 : ai_region_outside;
}

// Whether the mod gave this force's ruler regions at all.
bool ai_has_regions(void *force) {
  void *ruler = ai_history_on() && force ? native_field<void *>(force, 0xC0) : nullptr;
  if (!ai_alive(ruler))
    return false;

  std::lock_guard lock(ai_region_mutex);
  return ai_region_weights.contains(native_field<std::uint16_t>(ruler, 8));
}

std::int64_t set_ai_region_weight(std::uint64_t target, std::int64_t percent) {
  std::lock_guard lock(ai_region_mutex);
  if (target == 0) {
    ai_region_weights.clear();
    return 1;
  }

  const auto ruler = static_cast<std::uint16_t>(target & 0xFFFF);
  const auto city = (target >> 16) & 0xFF;

  // The argument carries the percent and, above it, the year the city counts from.
  const std::int64_t year = percent >> 16;
  percent &= 0xFFFF;
  if (target >> 24 || ruler == 0 || city < 1 || city > static_cast<std::uint64_t>(native_max_city_id()) ||
      percent > 1000 || year < 0 || year > 0x7FFF)
    return static_cast<int>(Status::InvalidApi);

  ai_region_weights[ruler][city] = {static_cast<int>(percent), static_cast<int>(year)};
  return 1;
}

// The neighbour the ruler's house cared for most, when that is more than it cared
// for the target the game picked; the game's target otherwise, or none when that
// one is marked 0 and nothing else can be marched on.
void *ai_history_target(void *city, void *force, void *own) {
  int most = ai_region_weight(force, own);
  void *best = most ? own : nullptr;

  for (void *other : ai_neighbours(city)) {
    void *owner = other ? reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(other) : nullptr;
    if (!owner || owner == force || other == own || ai_allied(owner, force) ||
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(other) ||
        !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, other) ||
        ai_needs_full_army(city, other))
      continue;

    const int weight = ai_region_weight(force, other);
    if (weight > most) {
      most = weight;
      best = other;
    }
  }

  return best;
}

// Main effort (item 15), our own: hammer and anvil, a feint, and pressing on.
// Once a month each force scores the enemy cities next to its own and picks one to
// throw its weight at.
//   worth   development + commerce + technology (city + CE, D2, DA), times a
//           weight for the kind of city: 150, 100 or 70 by its soldier limit
//           (city + 100) against the largest on the map
//   guard   the garrison's strength (soldiers at city + C4 scaled by its best
//           three officers, below) raised by up to half for the walls (defence at
//           city + D6 against its limit at + D8)
//   lead    the strength of the hammer alone, as a percentage of guard and half of
//           the relief the target can call on (ai_relief)
//   weak    worth * lead counts double, half more or a quarter more when the
//           holder has one, two or three cities (ai_weak_weight)
// The target is the city with the most worth for its guard, worth * lead, among
// those we lead by half or more (two or more of our cities next to it count a
// quarter more; for two months after the force took a city, a target next to
// that city counts half more). The strongest of our cities next to it is the
// hammer: it attacks that target for sure, with the margin cut by the lead. The
// others are the anvil: they keep their soldiers home, where the game draws on
// them as reinforcements for the hammer's battle (REA 145DCC0).
// 주공은 유지하고 지력 70 이상인 군주는 다른 아군 도시에서 적 원군 출발지를 견제한다.
// The hammer asks its force for twice the supplies (REA
// 17A6190) and is the first city the force fills with officers (below).
struct AiFocus {
  std::int32_t month = 0, margin = 0;
  void *target = nullptr, *hammer = nullptr, *feint = nullptr;
  std::array<bool, 121> canceled{};
  bool needs_hammer = false;
  void *last_origin = nullptr, *last_target = nullptr;
  bool probe = false;   // the target is a probe of the quiet years (ai_probe_gap)
  bool reclaim = false; // the target is a city a probe took from this force (ai_reclaims)
};

std::array<AiFocus, 121> ai_focus{};
std::array<std::int32_t, 121> ai_press_until{};
std::array<std::uint8_t, 121> ai_spearhead{};
bool ai_focus_enabled = false;
std::optional<bool> ai_wide_relief_override;

bool ai_wide_relief_enabled(void *force) {
  if (!ai_wide_relief_override.value_or(ai_focus_enabled || ai_decision_items[5]) || !ai_alive(force))
    return false;
  void *world = ai_world();

  // Use the side requesting support. The battle city's ruler may command the other side.
  return world && native_field<void *>(force, 0xC0) != native_field<void *>(world, 0xE0);
}

// The intelligence a ruler needs to make the feint: 70, the user's choice. Cao
// Cao's own is 93 as the game holds it (officer 521 at + 3B), which left the
// feint to very few rulers.
// The computer forces take their strategic turn once a season: a demo play from
// April 198 dated every pick and march April or July. Pressing on lasts into the
// next turn.
constexpr int ai_press_months = 3, ai_focus_least = 115, ai_attack_least = 100, ai_feint_wits = 70;

bool ai_next_to(void *city, void *other) {
  const auto around = ai_neighbours(city);
  return std::ranges::find(around, other) != around.end();
}

// The officers in a city. REA 170FB20 fills two cursors {table, node, end, two
// flags}, the first officer and the stop; a node holds the officer at + 0 and the
// next node at + 8, and the table's second entry says whether a node counts
// (144F0A0 walks it this way to count a city's officers).
template <class Visit> void ai_officers(void *city, Visit visit) {
  struct Cursor {
    void **table;
    void *node, *end;
    std::uint8_t flags[2];
  };

  static_assert(sizeof(Cursor) == 0x20);
  std::array<Cursor, 2> range{};
  reinterpret_cast<void *(*)(void *, void *, std::uint8_t)>(native_ui_module + 0x170FB20)(city, range.data(), 0);
  Cursor at = range[0];

  for (int guard = 0; at.node && at.node != range[1].node && guard < 400; ++guard) {
    visit(native_field<void *>(at.node, 0));
    do
      at.node = native_field<void *>(at.node, 8);
    while (at.node && at.node != at.end && !reinterpret_cast<bool (*)(Cursor *, void *)>(at.table[1])(&at, at.node));
    if (at.node == at.end)
      break;
  }
}

int ai_ready_privates(void *officer) {
  return ai_officer_privates[native_field<std::uint16_t>(officer, 8)].load(std::memory_order_relaxed);
}

// 열 번째는 새로 들어올 때 밀려나는 인원, 열한 번째는 떠난 뒤 올라오는 인원이다.
struct AiRoster {
  std::array<int, 11> counts{};

  void insert(int count) {
    if (count > counts.back())
      for (auto &slot : counts)
        if (count > slot)
          std::swap(count, slot);
  }

  int total(int units = 10) const {
    int sum = 0;
    for (int i = 0; i < units; ++i)
      sum += counts[i];
    return sum;
  }

  int loss(int count) const { return std::max(0, count - counts[10]); }
  int gain(int count) const { return std::max(0, count - counts[9]); }
};

bool ai_field_member(void *person, void *city, void *force, bool ready) {
  if (native_field<void *>(person, 0x20) != city || native_field<void *>(person, 0x18) != force)
    return false;

  auto *role = native_field<void *>(person, 0x10);
  const int status = role ? native_field<std::uint8_t>(role, 8) : 0;
  return status >= 1 && status <= 7 &&
         (!ready || native_field<std::uint8_t>(person, 0x319) || !(native_field<std::uint8_t>(person, 0x320) & 1));
}

// 240685+14AF4: 사병 수와 전력의 상위 열 명은 서로 다를 수 있다.
struct AiFieldStrength {
  AiRoster troops{}, power{};
  bool valid = true;

  void add(int raw, int strength, int rate) {
    if (raw < 0 || raw > 200000 || strength < 0 || strength > 3000) {
      valid = false;
      return;
    }

    const int count = raw * rate / 100;
    troops.insert(count);
    power.insert(static_cast<int>(count * 1LL * strength / 1000));
  }

  int available(int limit, int units = 10) const {
    const int capacity = troops.total(units);
    return valid && capacity > 0
        ? static_cast<int>(power.total(units) * 1LL * std::clamp(limit, 0, capacity) / capacity) : 0;
  }

  int reinforcement(int raw, int strength, int rate, int limit) const {
    auto after = *this;
    after.add(raw, strength, rate);
    const int gain = after.available(limit) - available(limit);
    if (gain <= 0 || (after.troops.total() == troops.total() && gain < std::max(500, power.total() / 50)))
      return 0;

    return gain;
  }
};

AiRoster ai_roster(void *city, int rate) {
  AiRoster roster;
  ai_officers(city, [&](void *officer) {
    if (ai_alive(officer))
      roster.insert(ai_ready_privates(officer) * rate / 100);
  });
  return roster;
}

std::int64_t ai_field_soldiers(void *city, int private_rate) {
  return native_field<std::int32_t>(city, 0xC4) + ai_roster(city, private_rate).total();
}

std::int64_t ai_city_soldiers(void *city) { return ai_field_soldiers(city, 100); }

// 도시정보 화면의 사병 줄: 그 도시 장수들이 가진 사병(출진 중인 몫 빼고)의 합.
std::int64_t ai_city_held_privates(void *city) {
  std::int64_t held = 0;
  ai_officers(city, [&](void *officer) {
    if (ai_alive(officer))
      held += ai_officer_held_privates[native_field<std::uint16_t>(officer, 8)].load(std::memory_order_relaxed);
  });
  return held;
}

// A city's strength in the field: its soldiers (with the privates its officers can
// take out), counted from half to one and a half times by the better of leadership
// and war (officer + 39, 3A) of its best three officers.
std::int64_t ai_city_power(void *city) {
  std::array<int, 3> best{};
  ai_officers(city, [&](void *officer) {
    if (!ai_alive(officer))
      return;
    int skill = std::max(native_field<std::uint8_t>(officer, 0x39), native_field<std::uint8_t>(officer, 0x3A));
    for (int &kept : best)
      if (skill > kept)
        std::swap(skill, kept);
  });
  return ai_city_soldiers(city) * (50 + (best[0] + best[1] + best[2]) / 3) / 100;
}

std::int64_t ai_city_guard(void *city) {
  const int walls =
      native_field<std::uint16_t>(city, 0xD6) * 100 / std::max<int>(native_field<std::uint16_t>(city, 0xD8), 1);
  return std::max<std::int64_t>(ai_city_power(city) * (100 + std::min(walls, 100) / 2) / 100, 1);
}

std::int64_t ai_city_worth(void *city, std::uint32_t largest) {
  const std::uint32_t limit = native_field<std::uint32_t>(city, 0x100);
  const int kind = limit * 3 >= largest * 2 ? 150 : limit * 3 >= largest ? 100 : 70;
  return (std::int64_t{native_field<std::uint16_t>(city, 0xCE)} + native_field<std::uint16_t>(city, 0xD2) +
          native_field<std::uint16_t>(city, 0xDA)) * kind / 100;
}

// A march the game will not make. REA 145A6B0 asks 17A5940 (city, target, 0) for
// what lies between the two, and when its number (+ 8) is one of 2, 5, 7, 8, 9, 11,
// 12, 21 or 23 the march goes only if every one of the formation's ten units holds
// something at unit + 20. In demo plays the formations had two to six units, most
// of them without it, and every hammer sent that way stayed home, so such a target
// is never the main effort.
std::uint32_t ai_weapon_battlefields = 0xA01BA4; // 군량 맞춤을 켜면 22번 전장을 더한다.

bool ai_needs_full_army(void *city, void *target) {
  void *between =
      reinterpret_cast<void *(*)(void *, void *, std::uint8_t)>(native_ui_module + 0x17A5940)(city, target, 0);
  const std::uint8_t kind = ai_alive(between) ? native_field<std::uint8_t>(between, 8) : std::uint8_t{0xFF};
  return kind <= 0x17 && ((ai_weapon_battlefields >> kind) & 1) != 0;
}

// Whether two forces stand together. REA 17AF090 (force, force) says so when they
// are one force, when the first holds an alliance with the second (force + 149 +
// the other's number is above zero) or when both are in one coalition (+ 1C8). The
// march (REA 194A050) was seen calling it, and the forces it would be true for sent
// the reinforcements a demo play showed.
bool ai_allied(void *one, void *other) {
  return ai_alive(one) && ai_alive(other) &&
         reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x17AF090)(one, other);
}

// 원작 방랑군 출진 판단과 같은 주둔지 조회. 정규 세력은 빈 값을 돌려준다.
void *ai_wandering_base(void *force) {
  return reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x170FF80)(force);
}

bool ai_wandering_front(void *city, void *force, const std::array<void *, 6> &around) {
  auto *world = ai_world();
  if (!world || !force || force == ai_player_force(world))
    return false;

  auto **begin = native_field<void **>(world, 0x7360);
  auto **end = native_field<void **>(world, 0x7368);

  for (auto **it = begin; it && it < end; ++it) {
    if (*it == force || !ai_alive(*it))
      continue;
    auto *base = ai_wandering_base(*it);
    if (base && (base == city || std::ranges::find(around, base) != around.end()) && !ai_allied(*it, force))
      return true;
  }

  return false;
}

// What comes to a city's defence. A demo play showed the map war (REA 13A9E40)
// giving the defender up to two reinforcing armies from the cities next to the
// target, its own or an ally's, and that those, not the soldiers in the city,
// decided most of the lost attacks. The strongest two count here.

struct AiRelief {
  std::int64_t own = 0, allied = 0;
};



struct AiSupportRange {
  std::array<bool, 256> within{};
  std::array<void *, 1 + 6 + 6 * 6> cities{};
  int count = 0;
};

AiSupportRange ai_support_range(void *battle, bool wide) {
  AiSupportRange range;
  range.within[native_field<std::uint8_t>(battle, 8)] = true;

  const auto add_neighbours = [&](void *city) {
    for (void *other : ai_neighbours(city))
      if (other && !std::exchange(range.within[native_field<std::uint8_t>(other, 8)], true))
        range.cities[range.count++] = other;
  };

  add_neighbours(battle);
  const int adjacent = range.count;
  if (wide)
    for (int i = 0; i < adjacent; ++i)
      add_neighbours(range.cities[i]);

  return range;
}

int ai_officer_count(void *city) {
  int count = 0;
  ai_officers(city, [&](void *officer) { count += ai_alive(officer) ? 1 : 0; });
  return count;
}

struct AiFrontSupply {
  int rate = 99, reserve = 0, days = 30;
  int limited = 1, assistance = 100;

  int regular(int troops) const {
    if (!limited)
      return troops;
    return static_cast<int>((troops * 100LL + rate - 1) / rate);
  }

  // 240685+74C0. 동원 병력은 버림, 소요 군량과 보존분 역산은 단계마다 올림한다.
  int food_goal(int regular_goal) const {
    const auto troops = regular_goal * 1LL * (limited ? rate : 100) / 100;
    const auto needed = (troops * days + 14) / 15 + 1000;
    const int usable = limited ? 100 - reserve : 100;

    return static_cast<int>(std::min(999999LL, (needed * 100 + usable - 1) / usable));
  }
};

AiFrontSupply ai_front_supply{};

struct AiSupportConditions {
  void *settings;
  int event = 0, private_rate = 100;

  AiSupportConditions() : settings(reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()) {
    auto *world = ai_world();
    if (!world || !native_field<std::uint8_t>(world, 0x1EBDF8))
      return;

    auto *active = native_field<void *>(world, 0x1EBDF0);
    if (!ai_alive(active))
      return;

    event = native_field<std::uint8_t>(active, 8);
    if (event != 14)
      return;

    const auto level = native_field<std::uint8_t>(reinterpret_cast<void *>(native_ui_module), 0x3BA9875);
    if (!level)
      return;

    const auto scale = native_field<int>(settings, 0x1300 + 4 * std::min<int>(level, 3));
    for (int slot = 0; slot < 6; ++slot)
      if (native_field<std::uint16_t>(active, 0x10 + slot * 6) == 14) {
        const auto effect = native_field<std::int16_t>(active, 0x14 + slot * 6);
        private_rate = std::clamp(100 - static_cast<int>((scale / -100.0f) * effect), 0, 1000);
        break;
      }
  }

  int arrival(void *city, void *side) const {
    if (event == 1)
      return 0;

    auto *owner = ai_force_of(city);
    const int id = native_field<std::uint8_t>(side, 8);
    int delay = native_field<int>(settings, 0x18A0);
    int category = 0x18AC;
    if (native_field<std::uint8_t>(owner, 0x1E0) || (native_field<std::uint8_t>(owner, 0x288) & 4))
      category = 0x18A4;
    else if (owner != side && native_field<std::int8_t>(owner, 0x149 + id) <= 0 &&
             native_field<void *>(owner, 0x1C8) &&
             native_field<void *>(owner, 0x1C8) == native_field<void *>(side, 0x1C8))
      category = 0x18A8;
    delay += native_field<int>(settings, category);
    if (owner != side)
      delay += (100 - native_field<std::uint8_t>(owner, 0xD0 + id)) * native_field<int>(settings, 0x18C0) / 100;

    int terrain = 0;
    const auto flags = native_field<std::uint8_t>(city, 0x120);

    for (int mask : {4, 8, 32}) {
      if (flags & mask)
        terrain = std::max(terrain, native_field<int>(settings, mask == 4 ? 0x18B4 : mask == 8 ? 0x18B8 : 0x18BC));
    }

    const int status = native_field<std::uint8_t>(city, 0x105);
    if (status >= 1 && status <= 3)
      delay += native_field<int>(settings, 0x18CC + status * 4);
    return std::clamp(delay + terrain, 0, 30);
  }

  static std::int64_t mobilized(void *city) {
    const std::int64_t regular = native_field<int>(city, 0xC4);
    if (!ai_front_supply.limited)
      return std::max<std::int64_t>(0, regular);

    const std::int64_t stock = native_field<int>(city, 0xC0);
    const auto usable = stock * (100 - ai_front_supply.reserve) / 100;
    return std::max<std::int64_t>(0, std::min(regular * ai_front_supply.rate / 100,
                                               (usable * 15 - 15000) / ai_front_supply.days));
  }

  // 1.17의 원군 합계와 본대 방어력 비율. 50~100% 구간에서 하한을 15~30%로 올린다.
  static int minimum_weight(std::int64_t relief, std::int64_t base) {
    if (relief <= 0 || relief * 2 <= base)
      return 15;
    if (relief >= base)
      return 30;
    return 15 + static_cast<int>(15 * (2 * relief - base) / base);
  }

  static int weight(int delay, int minimum) {
    return delay <= 7 ? 70 : std::max(minimum, (30 - delay) * 70 / 30);
  }

  std::int64_t ready(void *city, void *side, std::int64_t strength, std::int64_t base) const {
    const auto total = ai_city_soldiers(city);
    if (!side || total <= 0 || !ai_officer_count(city))
      return 0;

    const std::int64_t regular = native_field<int>(city, 0xC4);
    const auto privates = (private_rate == 100 ? total : ai_field_soldiers(city, private_rate)) - regular;
    const auto troops = mobilized(city) + privates;
    const auto available = strength * troops / total;

    return available * weight(arrival(city, side), minimum_weight(available, base)) / 100;
  }
};

// The strongest CPU city beyond the ordinary extended gathering radius.
void *ai_far_support(void *force, const AiSupportRange &range, void *battle) {
  void *world = ai_alive(force) ? ai_world() : nullptr;
  if (!world || force == ai_player_force(world))
    return nullptr;

  const AiSupportConditions support;
  void *best = nullptr;
  std::int64_t most = 0;
  const auto base = ai_city_soldiers(battle);
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);

  for (auto *each = begin; each && each < end; ++each) {
    if (!ai_alive(*each) || range.within[native_field<std::uint8_t>(*each, 8)] || ai_force_of(*each) != force)
      continue;
    if (const auto soldiers = support.ready(*each, force, ai_city_soldiers(*each), base); soldiers > most) {
      most = soldiers;
      best = *each;
    }
  }

  return best;
}

// Use the same radius and the same extra city in march estimates and gathering.
// The origin may be unavailable as a supporter, even if it ranks first.
template <typename Visit>
void ai_visit_support(void *battle, void *force, void *origin, Visit visit) {
  const bool wide = ai_wide_relief_enabled(force);
  const auto range = ai_support_range(battle, wide);
  for (int i = 0; i < range.count; ++i)
    if (range.cities[i] != origin)
      visit(range.cities[i]);
  if (wide)
    if (void *distant = ai_far_support(force, range, battle); distant && distant != origin)
      visit(distant);
}

AiRelief ai_relief(void *target, void *holder) {
  const AiSupportConditions support;
  const auto base = ai_city_power(target);
  std::array<std::pair<std::int64_t, bool>, 2> best{};
  ai_visit_support(target, holder, nullptr, [&](void *beside) {
    void *theirs = ai_force_of(beside);
    if (!theirs || (theirs != holder && !ai_allied(theirs, holder)))
      return;

    std::pair<std::int64_t, bool> army{support.ready(beside, holder, ai_city_power(beside), base), theirs != holder};
    for (auto &slot : best)
      if (army.first > slot.first)
        std::swap(army, slot);
  });

  AiRelief relief;
  for (const auto &slot : best)
    (slot.second ? relief.allied : relief.own) += slot.first;
  return relief;
}

// How far ahead an army of `power` from `city` stands against `target`, percent:
// against the target's own strength and half the soldiers of every city that
// stands with it next door. 152 map wars fought at any odds (three plays that
// marched from a lead of 60) set the count: with the army's true soldiers in it,
// 14 were won and 44 lost under 100, 84 won and 10 lost above. The walls told
// nothing there, and the soldiers that really march told more than the city's (a
// unit holds 6,000 to 15,000 by its officer), so the count is taken again on the
// formed army (ai_formation). An army of one officer fields one unit, which
// lost three map wars in five: it counts for half.
std::int64_t ai_lead(void *city, std::int64_t power, void *target, void *holder, std::int64_t *came = nullptr,
                     void *diversion = nullptr) {
  void *force = ai_force_of(city);
  if (!diversion && force) {
    const auto id = native_field<std::uint8_t>(force, 8);
    if (id < ai_focus.size() && ai_focus[id].target == target && ai_focus[id].month == ai_month(ai_world()))
      diversion = ai_focus[id].feint;
  }

  // Keep the existing weights, but take each side's candidates from the same
  // range used to gather its reinforcements, including its distant CPU city.
  const AiSupportConditions support;
  const auto around = ai_neighbours(target);
  std::int64_t beside = 0;
  const auto defending = ai_city_power(target);
  const auto defending_soldiers = ai_city_soldiers(target);
  std::array<std::int64_t, 2> ours{}, theirs_far{}, relief_power{};
  ai_visit_support(target, force, city, [&](void *other) {
    if (!force || ai_force_of(other) != force || other == diversion)
      return;
    for (std::int64_t held = support.ready(other, force, ai_city_power(other), power) / 2; auto &slot : ours)
      if (held > slot)
        std::swap(held, slot);
  });
  ai_visit_support(target, holder, nullptr, [&](void *other) {
    void *theirs = ai_force_of(other);
    if (!theirs || (theirs != holder && !ai_allied(theirs, holder)))
      return;

    const auto soldiers = support.ready(other, holder, ai_city_soldiers(other), defending_soldiers);
    if (std::ranges::find(around, other) != around.end())
      beside += soldiers;
    for (std::int64_t held = soldiers; auto &slot : theirs_far)
      if (held > slot)
        std::swap(held, slot);
    if (came)
      for (std::int64_t held = support.ready(other, holder, ai_city_power(other), defending); auto &slot : relief_power)
        if (held > slot)
          std::swap(held, slot);
  });
  if (came)
    *came = relief_power[0] + relief_power[1];

  const auto main_power = power / (ai_officer_count(city) < 2 ? 2 : 1);
  return (main_power + std::min(main_power, ours[0] + ours[1])) * 100 /
         std::max<std::int64_t>(defending + std::max(beside, theirs_far[0] + theirs_far[1]) / 2, 1);
}

std::uint32_t ai_largest_city(void *world) {
  std::uint32_t largest = 1;
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);
  for (auto *each = begin; each && each < end; ++each)
    if (ai_alive(*each))
      largest = std::max(largest, native_field<std::uint32_t>(*each, 0x100));

  return largest;
}

bool ai_turn_enabled = false;

// 적대 방랑군이 가까우면 최소 2할, 그 밖에는 1할을 남긴다. 다른 적 도시의 위협은 4할까지 반영한다.
int ai_home_reserve(void *city, void *target, void *force) {
  const int home = native_field<std::int32_t>(city, 0xC4);
  const auto around = ai_neighbours(city);
  const bool wandering = ai_wandering_front(city, force, around);
  if (!ai_force_of(target) && !wandering)
    return 0;

  std::int64_t threat = 0;
  for (void *other : around) {
    void *owner = other && other != target ? ai_force_of(other) : nullptr;
    if (owner && owner != force && !ai_allied(owner, force))
      threat = std::max<std::int64_t>(threat, ai_city_soldiers(other));
  }

  const int minimum = wandering ? (home + 4) / 5 : (home + 9) / 10;
  return static_cast<int>(std::clamp<std::int64_t>(threat / 2, minimum, std::max(minimum, home * 4 / 10)));
}

// 전선 퇴각(26)·극악 부상병 퇴각(27). 함락된 도시에 이웃한 자기 도시가 새 전선이 되므로, 물러나는 수비
// 무장(battle_stat_services.inl)을 그 가운데 병사가 가장 적은 곳으로 보낸다. 주인공이 군주인 세력과 주인공이
// 도독인 군단(도시 + 90 군단 + 20)은 건드리지 않는다. 그런 도시가 없으면 fallback 을 돌려준다.
bool ai_front_retreat_enabled = false, ai_retreat_wounded_enabled = false;

bool ai_retreat_wounded_on() { return ai_front_retreat_enabled && ai_retreat_wounded_enabled; }

thread_local std::unordered_map<void *, int> ai_retreat_sent; // apply_battle 이 정산마다 비운다

void *ai_front_retreat_city(void *force, void *battle_city, void *fallback) {
  void *world = ai_world();
  if (!ai_front_retreat_enabled || !world || !ai_alive(force) || force == ai_player_force(world))
    return fallback;

  void *player = native_field<void *>(world, 0xE0);
  const auto led_by_player = [&](void *city) {
    void *corps = native_field<void *>(city, 0x90);
    return ai_alive(player) && ai_alive(corps) && native_field<void *>(corps, 0x20) == player;
  };

  if (led_by_player(battle_city) || (fallback && led_by_player(fallback)))
    return fallback;

  // 이번 함락으로 처음 적과 맞닿게 된 도시(함락된 도시 말고는 적 이웃이 없던 후방)로 간다.
  // 원래부터 다른 적과 맞닿은 전선 도시는 이미 병력을 두고 있으니 고르지 않는다. 여럿이면 병사가 적은 곳.
  const auto newly_exposed = [&](void *city) {
    for (void *other : ai_neighbours(city)) {
      void *owner = other && other != battle_city ? ai_force_of(other) : nullptr;
      if (owner && owner != force && !ai_allied(owner, force)) return false;
    }

    return true;
  };

  // 그런 도시가 여럿이면 이번 정산에서 보낸 장수 수가 적은 곳부터 나눠 보낸다(같으면 병사가 적은 곳).
  const auto sent = [](void *city) {
    const auto found = ai_retreat_sent.find(city);
    return found == ai_retreat_sent.end() ? 0 : found->second;
  };

  void *chosen = nullptr;
  for (void *city : ai_neighbours(battle_city))
    if (city && ai_force_of(city) == force && !led_by_player(city) && newly_exposed(city) &&
        (!chosen || sent(city) < sent(chosen) ||
         (sent(city) == sent(chosen) && ai_city_soldiers(city) < ai_city_soldiers(chosen))))
      chosen = city;
  if (chosen) ++ai_retreat_sent[chosen];

  return chosen ? chosen : fallback;
}

int march_city_number(void *candidate);

std::wstring ai_city_name(void *city) {
  static const wchar_t *const names[] = {
      L"양평", L"북평", L"계", L"남피", L"업", L"평원", L"북해", L"제남", L"진양", L"상당", L"하비", L"소패",
      L"복양", L"진류", L"허창", L"초", L"여남", L"낙양", L"홍농", L"장안", L"천수", L"무위", L"광릉", L"서평",
      L"한중", L"무도", L"성도", L"영안", L"자동", L"강주", L"영창", L"완", L"신야", L"양양", L"강하", L"상용",
      L"강릉", L"장사", L"영릉", L"무릉", L"계양", L"수춘", L"여강", L"건업", L"오", L"회계", L"시상", L"파양",
      L"건녕", L"운남", L"교지"
  };

  const int number = city ? march_city_number(city) : 0;
  return number >= 1 && number <= 51 ? names[number - 1] : (city ? L"52번 이후" : L"없음");
}

std::wstring ai_neighbour_summary(void *city) {
  std::wstring text;
  for (void *other : ai_neighbours(city)) {
    if (!other) continue;
    void *owner = ai_force_of(other);
    text += L" " + ai_city_name(other) + L"(세력 " +
            std::to_wstring(owner ? native_field<std::uint8_t>(owner, 8) : 0) + L" 병사 " +
            std::to_wstring(ai_city_soldiers(other)) + L")";
  }

  return text;
}

std::int64_t ai_sortie_power(void *city, void *target, void *force, std::int64_t power) {
  const std::int64_t home = ai_city_soldiers(city); // 남기는 몫(ai_home_reserve)은 정규군에서만 뗀다
  return home > 0 ? power * (home - ai_home_reserve(city, target, force)) / home : 0;
}

// What our own pick takes off the game's bar (REA 189BB50 against 17A4070): the pick
// is made by the count above and checked again on the army the game forms.
int ai_margin_for(std::int64_t) { return 90; }

// A strike of its own for a front city the main effort leaves free: the neighbour
// it is furthest ahead of for what it is worth, by the main effort's own measure,
// or nothing when it is not ai_focus_least ahead of any. The game's roll picks
// neither whether such a city marches nor where.
// The weak first: a target counts double when it is its holder's last city, half
// more when the holder has two and a quarter more with three. A force that falls
// leaves one front fewer, and taking the small ones is the short way to size.
int ai_weak_weight(void *world, void *holder) {
  int cities = 0;
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);
  for (auto *each = begin; each && each < end; ++each)
    cities += ai_alive(*each) && ai_force_of(*each) == holder ? 1 : 0;

  return cities <= 1 ? 200 : cities == 2 ? 150 : cities == 3 ? 125 : 100;
}

void *ai_city_strike(void *world, void *force, std::int32_t now, void *city, std::int64_t &lead,
                     void *main_target = nullptr, void *hammer = nullptr) {
  void *defender = main_target ? ai_force_of(main_target) : nullptr;
  if (main_target && (!defender || defender == force || ai_allied(force, defender)))
    return nullptr;

  const std::int64_t power = ai_city_power(city);
  const std::uint32_t largest = main_target ? 0 : ai_largest_city(world);
  void *chosen = nullptr;
  std::int64_t best = 0;

  for (void *enemy : ai_neighbours(city)) {
    void *owner = enemy ? reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(enemy) : nullptr;
    if (!owner || owner == force || enemy == main_target ||
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(enemy) ||
        !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, enemy) ||
        ai_needs_full_army(city, enemy) || !ai_region_weight(force, enemy))
      continue;
    if (main_target && (!ai_next_to(main_target, enemy) || (owner != defender && !ai_allied(owner, defender))))
      continue;

    const std::int64_t ahead = ai_lead(city, ai_sortie_power(city, enemy, force, power), enemy, owner, nullptr, hammer);
    std::int64_t value = main_target ? ai_city_soldiers(enemy) * ahead :
                                 ai_city_worth(enemy, largest) * ahead / 100 * ai_weak_weight(world, owner) / 100 *
                                     ai_region_weight(force, enemy) / 100;
    if (ai_repeated_loss(city, enemy, now))
      value = value * 75 / 100;
    if (ahead < ai_focus_least || value <= best)
      continue;

    best = value;
    lead = ahead;
    chosen = enemy;
  }

  return chosen;
}

// A city under a condition (city + E9, with its amount at + F8 and the date it began
// at + FC / + FE) does not come to its attack decision: REA 145BDC0 passes it over in
// the month the condition began, and afterwards has it spend soldiers to end the
// condition, in place of the decision, while it holds more than [3B70] percent of the
// amount. A probe had two hammers picked in such cities, and neither was asked.
bool ai_held_up(void *world, void *city) {
  if (native_field<std::uint8_t>(city, 0xE9) == 0)
    return false;
  if (native_field<std::uint16_t>(city, 0xFC) == native_field<std::uint16_t>(world, 0x72D0) &&
      native_field<std::uint8_t>(city, 0xFE) == native_field<std::uint8_t>(world, 0x72D2))
    return true;

  void *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  return native_field<std::int32_t>(city, 0xC4) >
         static_cast<std::int32_t>(native_field<std::uint32_t>(settings, 0x3B70) * native_field<std::uint32_t>(city,
           0xF8) / 100);
}

// The quiet years. Where the next event of the history is ai_probe_gap months or more
// away, a force of the historical AI with no main effort marches once or twice on a
// neighbour it is a little behind (ai_probe_low..ai_probe_high), so the years
// between two events are not empty. Never on a city an event has a say in
// (ai_event_weight), nor on the player. A probe that wins against the history leaves
// the city thinly held (ai_reclaims): three quarters of its soldiers go home, and the
// force it was taken from marches on it at once; the taker sends the city no support
// (ai_support_cities). Not emptied: it is to look like a raid that could not be held,
// not like a gift. The march back is an effort, not a promise: a play measured it
// lost at 15,000 on 12,000, and the city then stays with its taker.
constexpr std::int32_t ai_probe_gap = 6;
constexpr std::int64_t ai_probe_low = 60, ai_probe_high = 95;
constexpr std::uint8_t ai_probe_most = 2;

struct AiProbe {
  std::int32_t until = 0; // the month of the event the gap ends with
  std::uint8_t marches = 0;
};

std::array<AiProbe, 121> ai_probes{};

// A city a probe took against the history: kept at `keep` soldiers by its taker until
// the ruler it was taken from has it again, another force has it, or a year is over.
constexpr std::int32_t ai_reclaim_months = 12;

struct AiReclaim {
  std::uint8_t city = 0, taker = 0;
  std::uint16_t ruler = 0; // of the force it was taken from
  std::int32_t month = 0, keep = 0;
};

std::vector<AiReclaim> ai_reclaims;

// The soldiers of `city` over `keep` go to `home`.
void ai_send_home(void *city, void *home, std::int32_t keep) {
  auto &there = native_field<std::int32_t>(city, 0xC4);
  if (there <= keep || !ai_alive(home))
    return;

  native_field<std::int32_t>(home, 0xC4) += there - keep;
  there = keep;
}

// The month of the next event of the history still to come, 0 for none.
std::int32_t ai_next_event_month(void *world, std::int32_t now) {
  std::int32_t next = 0;
  for (std::uint16_t number = 1; number < ai_event_floor.size(); ++number) {
    const std::int32_t floor = ai_event_floor[number];
    if (floor <= now || (next && floor >= next))
      continue;

    void *event = native_field<void *>(world, 0x554E08 + number * std::size_t{8});
    if (ai_alive(event) && !native_field<std::uint8_t>(event, 0xFD) && !native_field<std::uint8_t>(event, 0xFE))
      next = floor;
  }

  return next;
}

// Whether the march from `city` on `target` is its force's probe, or its march on a
// city a probe took from it.
bool ai_probe_march(void *city, void *target, bool reclaim = false) {
  void *force = city ? ai_force_of(city) : nullptr;
  const std::uint8_t id = ai_alive(force) ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  if (!id || id >= ai_focus.size() || ai_focus[id].target != target)
    return false;

  // The march back goes from whichever city the game asks: the lead it is measured by
  // counts the support the taker no longer sends.
  return reclaim ? ai_focus[id].reclaim : ai_focus[id].probe && ai_focus[id].hammer == city;
}

std::int64_t ai_enemy_pressure(void *city, void *force, void *skip); // below, with the vacant cities
std::int64_t ai_spare(void *city, void *force, void *skip);
bool ai_front_beyond(void *city, void *target, void *force);
bool ai_enemy_of(void *holder, void *force);

std::int64_t ai_review_supply(void *city, void *force, void *enemy, int now, std::int64_t score);

AiFocus &ai_focus_of(void *world, void *force, std::uint8_t id, std::int32_t now) {
  auto &focus = ai_focus[id];
  if (focus.month == now) {
    if (focus.target && ai_force_of(focus.target) == force) {
      focus.target = focus.hammer = focus.feint = nullptr;
      focus.needs_hammer = false;
    }

    return focus;
  }

  focus = {now, 0, nullptr, nullptr, nullptr};
  // REA: world + 546808 + number * 8 is the city by number.
  void *taken = ai_press_until[id] >= now && ai_spearhead[id] != 0
                    ? native_field<void *>(world, native_city_offset() + ai_spearhead[id] * std::size_t{8})
                    : nullptr;
  const bool pressing = ai_alive(taken) && ai_force_of(taken) == force;
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);
  const std::uint32_t largest = ai_largest_city(world);

  void *ruler = native_field<void *>(force, 0xC0);
  std::int64_t best = 0, lead = 0, came = 0;
  std::array<void *, 121> seen{};

  for (auto *each = begin; each && each < end; ++each) {
    if (!ai_alive(*each) || ai_force_of(*each) != force)
      continue;
    for (void *enemy : ai_neighbours(*each)) {
      const std::uint8_t number = enemy ? native_field<std::uint8_t>(enemy, 8) : std::uint8_t{};
      if (number == 0 || number >= seen.size() || seen[number])
        continue;

      seen[number] = enemy;
      void *owner = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(enemy);
      if (!owner || owner == force ||
          !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(enemy) ||
          !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, enemy))
        continue;

      std::int64_t first = -1;
      int cities = 0;
      void *hammer = nullptr;

      for (void *ours : ai_neighbours(enemy)) {
        if (!ours || ai_force_of(ours) != force || ai_held_up(world, ours) || ai_needs_full_army(ours, enemy))
          continue;

        // What marches once the city keeps home what holds it against its other enemy neighbours.
        const std::int64_t own_home = ai_city_soldiers(ours), own_keep = ai_enemy_pressure(ours, force, enemy);
        const auto power = own_home > own_keep
                               ? ai_sortie_power(ours, enemy, force,
                                 ai_city_power(ours)) * (own_home - own_keep) / own_home
                               : 0;
        ++cities;
        if (power > first) {
          first = power;
          hammer = ours;
        }
      }

      if (!hammer)
        continue;

      // The graph before and after the march. The hammer keeps home what holds it against its
      // other enemy neighbours (양양 against 강릉's 90,000 while it marched on 강하); only the
      // rest marches, and a hammer with nothing left over is no main effort. Once the target
      // is taken it faces the enemy cities beside it, held by what the march leaves and by our
      // cities beside it; each of our cities whose only enemy neighbour was the target becomes
      // a rear one.
      const std::int64_t home = ai_city_soldiers(hammer);
      const std::int64_t keep = ai_enemy_pressure(hammer, force, enemy);
      if (home <= keep)
        continue;

      const std::int64_t marching = first; // already less what stays home
      std::int64_t relief = 0;
      const auto ahead = ai_lead(hammer, marching, enemy, owner, &relief);
      const int region = ai_region_weight(force, enemy);

      // A force always has a main effort, however far behind: its hammer gathers the
      // officers (ai_rebalance) and wears the target down (ai_formation marches it at any
      // lead). A least lead here left a force with none, its officers spread over its fronts.
      if (!region || ahead < 1)
        continue;

      const std::int64_t after = ai_enemy_pressure(enemy, force, nullptr);
      std::int64_t cover = home - keep;
      int closed = 0;

      for (void *ours : ai_neighbours(enemy)) {
        if (!ours || ours == hammer || ai_force_of(ours) != force)
          continue;
        closed += ai_front_beyond(ours, enemy, force) ? 0 : 1;
      }

      closed += ai_front_beyond(hammer, enemy, force) ? 0 : 1;
      ai_visit_support(enemy, force, hammer, [&](void *city) {
        if (ai_force_of(city) == force)
          cover += ai_spare(city, force, enemy);
      });

      // The enemy cities the target opens to us: beside it and beside none of ours now.
      int opened = 0;
      for (void *next : ai_neighbours(enemy)) {
        if (!next || !ai_enemy_of(ai_force_of(next), force))
          continue;

        bool known = false;
        for (void *ours : ai_neighbours(next))
          known = known || (ours && ours != enemy && ai_force_of(ours) == force);
        opened += known ? 0 : 1;
      }

      const std::int64_t hold = after > 0 ? std::min<std::int64_t>(100, cover * 100 / after) : 100;
      std::int64_t value =
          ai_city_worth(enemy, largest) * ahead / 100 * ai_weak_weight(world, owner) / 100 * region / 100;

      // The front that closes the most scores the most: a quarter for each front city that
      // turns rear, a quarter less for each new enemy city it opens.
      value = value * hold / 100 * std::max(25, 100 + 25 * (closed - opened)) / 100;
      if (ahead >= 110 && ai_war_policy.decisions.applied && force != ai_player_force(world)) {
        auto *record = reinterpret_cast<void *>(ai_war_policy.cave + 0x1100 + 32 * id);
        if (native_field<void *>(record, 0) == force && native_field<void *>(record, 8) == owner &&
            native_field<void *>(record, 16) == world && now >= native_field<int>(record, 24) &&
            now < native_field<int>(record, 28))
          value = value * 5 / 4;
      }

      if (cities >= 2)
        value = value * 5 / 4;
      if (pressing && ai_next_to(taken, enemy))
        value = value * 3 / 2;
      if (ai_resupply_enabled)
        value = ai_review_supply(hammer, force, enemy, now, value);
      if (ai_repeated_loss(hammer, enemy, now))
        value = value * 75 / 100;
      log_trait(L"인공지능 주공 후보 세력 " + std::to_wstring(id) + L" 도시 "
          + std::to_wstring(native_field<std::uint8_t>(hammer, 8)) +
                L"→" + std::to_wstring(number) + L" 우세 " + std::to_wstring(ahead) + L" 출발지 지킬 병사 "
                + std::to_wstring(keep) +
                L"/" + std::to_wstring(home) + L" 점령 뒤 위협 " + std::to_wstring(after) + L" 지원 "
                + std::to_wstring(cover) +
                L" 지킴 " + std::to_wstring(hold) + L"% 닫히는 전선 " + std::to_wstring(closed) + L" 열리는 전선 "
                + std::to_wstring(opened) + L" 점수 " + std::to_wstring(value) +
                ai_date(world));
      if (value <= best)
        continue;

      best = value;
      lead = ahead;
      came = relief;
      focus.target = enemy;
      focus.hammer = hammer;
    }
  }

  if (ai_history_on()) {
    const std::uint16_t mine = ai_ruler_of(force);
    void *lost = nullptr, *from = nullptr;
    std::int64_t most = -1;
    std::erase_if(ai_reclaims, [&](const AiReclaim &each) {
      void *city = native_field<void *>(world, native_city_offset() + each.city * std::size_t{8});
      void *holder = ai_alive(city) ? ai_force_of(city) : nullptr;
      if (!ai_alive(holder) || native_field<std::uint8_t>(holder, 8) != each.taker || each.month > now ||
          now - each.month >= ai_reclaim_months)
        return true;

      void *ours = nullptr;
      std::int64_t strongest = -1;

      for (void *beside : ai_neighbours(city)) {
        if (!beside || ai_force_of(beside) != force)
          continue;
        // A city under a condition is passed over by the game this month (ai_held_up): it comes last.
        const auto power = ai_held_up(world, beside) ? 0 : ai_city_power(beside);
        if (power > strongest) {
          strongest = power;
          ours = beside;
        }
      }

      // The taker keeps it thin, whoever's turn it is; the ruler it was taken from marches
      // from his strongest city next to it.
      void *rear = nullptr;
      for (void *beside : ai_neighbours(city))
        if (beside && ai_force_of(beside) == holder &&
            (!rear || native_field<std::int32_t>(beside, 0xC4) < native_field<std::int32_t>(rear, 0xC4)))
          rear = beside;
      ai_send_home(city, rear, each.keep);
      if (each.taker != id && each.ruler == mine && mine && ours && strongest > most &&
               reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, city)) {
        most = strongest;
        lost = city;
        from = ours;
      }

      return false;
    });

    if (lost) {
      focus.target = lost;
      focus.hammer = from;
      focus.reclaim = true;
      log_trait(L"인공지능 탈환 출진 세력 " + std::to_wstring(id) + L" 도시 "
          + std::to_wstring(native_field<std::uint8_t>(from, 8)) +
                L"→" + std::to_wstring(native_field<std::uint8_t>(lost, 8)) + ai_date(world));

      return focus;
    }
  }

  if (!focus.target && ai_history_on() && id < ai_probes.size()) {
    const std::int32_t next = ai_next_event_month(world, now);
    auto &probe = ai_probes[id];
    if (probe.until != next)
      probe = {next, 0};
    void *player = ai_player_force(world);

    if (next - now >= ai_probe_gap && probe.marches < ai_probe_most) {
      for (auto *each = begin; each && each < end; ++each) {
        void *ours = *each;
        if (!ai_alive(ours) || ai_force_of(ours) != force || ai_held_up(world, ours))
          continue;

        for (void *enemy : ai_neighbours(ours)) {
          void *owner = enemy ? ai_force_of(enemy) : nullptr;
          if (!owner || owner == force || owner == player || ai_allied(force, owner) ||
              !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(enemy) ||
              !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, enemy) ||
              ai_needs_full_army(ours, enemy) || ai_event_weight(force, enemy) >= 0)
            continue;

          const auto ahead = ai_lead(ours, ai_sortie_power(ours, enemy, force, ai_city_power(ours)), enemy, owner);
          if (ahead < ai_probe_low || ahead > ai_probe_high || ahead <= lead)
            continue;

          lead = ahead;
          focus.target = enemy;
          focus.hammer = ours;
        }
      }

      if (focus.target) {
        focus.probe = true;
        focus.margin = 0;
        log_trait(L"인공지능 견제 출진 세력 " + std::to_wstring(id) + L" 도시 " +
                  std::to_wstring(native_field<std::uint8_t>(focus.hammer, 8)) + L"→" +
                  std::to_wstring(native_field<std::uint8_t>(focus.target, 8)) + L" 우세 " + std::to_wstring(lead) +
                  L" 다음 사건까지 " + std::to_wstring(next - now) + L"개월" + ai_date(world));

        return focus;
      }
    }
  }

  if (!focus.target)
    return focus;

  if (ai_alive(ruler) && native_field<std::uint8_t>(ruler, 0x3B) >= ai_feint_wits) {
    auto *holder = ai_force_of(focus.target);
    const auto power = ai_sortie_power(focus.hammer, focus.target, force, ai_city_power(focus.hammer));
    std::int64_t best_feint = 0;

    for (auto *each = begin; each && each < end; ++each) {
      void *origin = *each;
      if (!ai_alive(origin) || origin == focus.hammer || ai_force_of(origin) != force || ai_held_up(world, origin))
        continue;

      std::int64_t odds = 0;
      void *source = ai_city_strike(world, force, now, origin, odds, focus.target, focus.hammer);
      if (!source)
        continue;

      const auto value = ai_city_soldiers(source) * odds;
      if (value <= best_feint)
        continue;

      const auto main_lead = ai_lead(focus.hammer, power, focus.target, holder, nullptr, origin);
      if (main_lead >= ai_focus_least) {
        best_feint = value;
        focus.feint = origin;
        lead = main_lead;
      }
    }
  }

  focus.margin = ai_margin_for(lead) + (pressing ? 20 : 0);
  log_trait(L"인공지능 주공 세력 " + std::to_wstring(id) + L" 도시 " +
            std::to_wstring(native_field<std::uint8_t>(focus.hammer, 8)) + L"→" +
            std::to_wstring(native_field<std::uint8_t>(focus.target, 8)) + L" 우세 " + std::to_wstring(lead) +
            L" 원군 " + std::to_wstring(came) + L" 가치 " + std::to_wstring(best) + (pressing ? L" 전격" : L"") +
            (focus.feint ? L" 부공 " + std::to_wstring(native_field<std::uint8_t>(focus.feint, 8))
              : std::wstring{}) + ai_date(world));
  return focus;
}

// Officers, the plan of a computer force's corps, once a month (REA 1451550 (self, corps)). The game's passes
// (144F0A0 (self, cities, wanted, kept, moves)) only fill a front city (city + 290 is 1 or 2) short of `wanted`, and
// a front city gives only what it has over the taker plus one: two front cities of ten each kept their ten with no
// main effort to draw them (장안·천수, 264년 7월). For a computer corps our own posting runs instead of them:
//  - the hammer holds eleven, fifteen when it still faces an enemy past its target; the city beside the target with
//    the most power holds four, five when it faces another enemy;
//  - a city facing an enemy holds five, any other one;
//  - a city holds one more for each vacant neighbour it can take and keep (ai_vacant_takeable).
// The whole force is posted at once, on its first corps of the month, so the officers over a city's share go to any
// corps' city. Each corps' commander (corps + 20) and each city's governor (+ 98) stay. The officers over a city's
// share go, the strongest (통솔 + 무력) first; the hammer and its second take the strongest, the other cities the rest.
// What is left over a front city's share then goes to the rear cities: one beside a vacant city first, up to five,
// to march on it; then the fewest officers first, for their works
// (장안 kept nine of five with nowhere short, 264년 7월); a rear city's own leftover stays.
// An officer is moved the way 144F0A0 moves one (1450910 (self, officer, city)), after its own checks.
using AiPosting = void (*)(void *, void *);
using AiPost = void (*)(void *, void *, std::int32_t, std::int32_t, std::int32_t *);
ui_detail::Hook ai_posting_hook{}, ai_post_hook{};
bool ai_posting_ready = false, ai_post_ready = false;
thread_local void *ai_posting_corps = nullptr;
thread_local bool ai_posting_own = false; // the corps being posted is a computer force's: our posting, not the game's
constexpr std::int32_t ai_hammer_officers = 11, ai_hammer_front_officers = 15, ai_second_officers = 4,
                       ai_front_officers = 5, ai_rear_officers = 1;
constexpr int ai_posting_moves = 40;
std::array<std::int32_t, 121> ai_posted_month{}; // by force id: the month its officers were last posted

bool ai_vacant_takeable(void *city, void *other, void *force); // below, with the vacant cities
bool ai_front_beyond(void *city, void *target, void *force);
bool ai_enemy_of(void *holder, void *force);

int ai_officer_power(void *officer) {
  const auto stat = reinterpret_cast<std::uint8_t (*)(void *, std::uint8_t)>(native_ui_module + 0x17118D0);
  return stat(officer, 1) + stat(officer, 2); // 통솔 + 무력
}

// 144F0A0's checks on an officer it would move (144F688..144F6D1), and the two that stay.
bool ai_movable(void *officer, void *city) {
  void *corps = native_field<void *>(city, 0x90);
  if (!ai_alive(officer) || officer == native_field<void *>(city, 0x98) ||
      (ai_alive(corps) && officer == native_field<void *>(corps, 0x20)))
    return false;
  if (!reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x17A8010)(officer))
    return false;

  auto *const rules = static_cast<std::byte *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x17EA330)());
  if (reinterpret_cast<std::int32_t (*)(void *, std::int32_t)>(native_ui_module + 0x17EA420)(rules + 8, 0x25) != 1 &&
      native_field<std::uint8_t>(officer, 0x319) > 0)
    return false;

  return native_field<std::uint8_t>(officer, 0x370) == 0;
}

bool ai_faces_enemy(void *city, void *force) {
  const auto around = ai_neighbours(city);
  for (void *other : around)
    if (other && ai_enemy_of(ai_force_of(other), force))
      return true;
  return ai_wandering_front(city, force, around);
}

std::int32_t ai_officer_share(void *city, void *force, void *hammer, void *target, void *second) {
  if (city == hammer)
    return ai_front_beyond(city, target, force) ? ai_hammer_front_officers : ai_hammer_officers;

  // A vacant neighbour takes one officer, five when it faces an enemy (it is a front city once taken).
  std::int32_t vacants = 0;
  for (void *other : ai_neighbours(city))
    if (other && !ai_force_of(other) && ai_vacant_takeable(city, other, force))
      vacants += ai_faces_enemy(other, force) ? ai_front_officers : 1;
  if (city == second)
    return (ai_front_beyond(city, target, force) ? ai_front_officers : ai_second_officers) + vacants;

  return (ai_faces_enemy(city, force) ? ai_front_officers : ai_rear_officers) + vacants;
}

// A game list (a handle at list + 8 into the pool 34C8620: heads at + 10, their count at + 40), walked the way
// 1461E40 walks one (1462793..1462A42): a node holds the item at + 0 and the next node at + 8.
template <class Visit> void ai_list_items(void *list, Visit visit) {
  auto *const module = reinterpret_cast<void *>(native_ui_module);
  const auto *handle = list ? native_field<const std::uint32_t *>(list, 8) : nullptr;
  auto **const heads = native_field<void **>(module, 0x34C8630);
  if (!handle || !heads || !native_field<void *>(module, 0x34C8628) ||
      *handle >= native_field<std::uint32_t>(module, 0x34C8660))
    return;

  int guard = 0;
  for (auto **node = static_cast<void **>(heads[*handle]); node && guard < 400;
      node = static_cast<void **>(node[1]), ++guard)
    visit(node[0]);
}

#include "ai_transport_services.inl"

bool ai_governor_withdrawn(void *city, void *target, void *force);
template <class Detour>
bool ai_ensure_hook(bool &ready, ui_detail::Hook &kept, std::uintptr_t rva, Detour *detour);
#include "ai_march_services.inl"
#include "ai_staff_services.inl"
#include "ai_share_services.inl"

struct AiRecentPosting {
  void *force = nullptr, *destination = nullptr;
  int month = 0;
};

std::unordered_map<void *, AiRecentPosting> ai_recent_postings;

void ai_rebalance(void *self, void *force) {
  void *world = ai_world();
  if (!world || !ai_alive(force))
    return;

  auto *const forces = native_field<void **>(world, 0x7360), *const forces_end = native_field<void **>(world, 0x7368);
  const std::uint8_t id =
      std::find(forces, forces_end, force) != forces_end ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  if (id == 0 || id >= ai_posted_month.size() || ai_posted_month[id] == ai_month(world))
    return;

  const int now = ai_month(world);
  ai_posted_month[id] = now;
  void *settings = id < ai_focus.size() ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)() : nullptr;
  const AiFocus *focus = settings ? &ai_focus_of(world, force, id, ai_month(world)) : nullptr;
  void *hammer = focus && ai_alive(focus->hammer) && ai_force_of(focus->hammer) == force ? focus->hammer : nullptr;
  void *target = hammer && ai_alive(focus->target) ? focus->target : nullptr;
  void *second = nullptr;
  std::int64_t strongest = -1;

  if (target)
    for (void *other : ai_neighbours(target))
      if (other && other != hammer && ai_force_of(other) == force)
        if (const auto power = ai_city_power(other); power > strongest) {
          strongest = power;
          second = other;
        }

  struct Post {
    void *city;
    std::int32_t share, had, has;
    int rank; // the hammer first, then its second, the cities facing an enemy, the others
    bool preferred;
    AiRoster ready, held;
    AiFieldStrength field;
  };

  std::vector<Post> posts;
  const AiSupportConditions support;

  const auto add_member = [&](Post &post, void *person) {
    if (!ai_field_member(person, post.city, force, false))
      return;

    const int raw = native_field<int>(person, 0x374);
    post.ready.insert(ai_ready_privates(person));
    post.held.insert(raw);
    post.field.add(raw, native_field<int>(person, 0x368), support.private_rate);
  };

  std::vector<std::pair<void *, void *>> pool; // an officer over its city's share, and the city
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);

  for (auto *each = begin; each && each < end; ++each) {
    void *city = *each;
    if (!ai_alive(city) || ai_force_of(city) != force)
      continue;

    const std::int32_t share = ai_officer_share(city, force, hammer, target, second);
    ai_transport_refresh_administrator(city);
    std::vector<void *> movable;
    Post post{city, share, 0, 0, city == hammer ? 0 : city == second ? 1 : ai_faces_enemy(city, force) ? 2 : 3,
              false, {}, {}, {}};
    ai_officers(city, [&](void *officer) {
      if (!ai_alive(officer))
        return;

      ++post.had;
      add_member(post, officer);
      const auto last = ai_recent_postings.find(officer);
      if (last != ai_recent_postings.end() && last->second.force == force && last->second.destination == city &&
          now >= last->second.month && now - last->second.month < 6)
        return;

      if (ai_movable(officer, city) && !ai_transport_staff_reserved(officer, city))
        movable.push_back(officer);
    });
    post.has = post.had;
    if (post.had > share)
      for (auto *officer : movable)
        pool.emplace_back(officer, city);

    const int kind = native_field<int>(city, 0x290);
    bool interior = (kind == 0 || kind == 4) && city != native_field<void *>(world, 0x1EDF08) &&
                    city != native_field<void *>(world, 0x1EDFB0);
    if (interior) {
      auto *player = native_field<void *>(world, 0xE0);
      auto *role = player ? native_field<void *>(player, 0x10) : nullptr;
      if (player && (native_field<void *>(player, 0x20) == city ||
                     (role && native_field<std::uint8_t>(role, 8) == 2 &&
                      native_field<void *>(player, 0x98) == native_field<void *>(city, 0x90))))
        interior = false;
      for (auto *other : ai_neighbours(city))
        if (other && ai_force_of(other) != force)
          interior = false;
    }

    post.preferred = kind == 3 || interior;
    posts.push_back(post);
  }

  std::stable_sort(posts.begin(), posts.end(), [](const Post &a, const Post &b) { return a.rank < b.rank; });

  const auto mover = reinterpret_cast<void (*)(void *, void *, void *)>(native_ui_module + 0x1450910);
  std::array<Post *, city_id_capacity + 1> by_city{};
  for (auto &post : posts)
    by_city[native_field<std::uint8_t>(post.city, 8)] = &post;

  const auto refresh_roster = [&](void *city) {
    auto &post = *by_city[native_field<std::uint8_t>(city, 8)];
    post.ready = {};
    post.held = {};
    post.field = {};
    ai_officers(city, [&](void *officer) {
      if (ai_alive(officer))
        add_member(post, officer);
    });
  };

  int moved = 0;
  for (auto &post : posts) {
    while (post.has < post.share && moved < ai_posting_moves) {
      const int limit = static_cast<int>(support.mobilized(post.city));
      auto best = pool.end();
      std::int64_t best_score = -1;
      bool preferred = false;

      for (auto it = pool.begin(); it != pool.end(); ++it) {
        const auto [person, from] = *it;
        const auto *giver = by_city[native_field<std::uint8_t>(from, 8)];
        if (giver->has <= std::max(2, giver->share))
          continue;
        if (!giver->field.valid || !ai_field_member(person, from, force, false))
          continue;

        const int raw = native_field<int>(person, 0x374);
        const int count = raw * support.private_rate / 100;
        const auto &source = giver->field.troops;
        const int kind = native_field<int>(from, 0x290);
        const int regular = native_field<int>(from, 0xC4);
        const int kept = std::max(source.total() - source.loss(count),
                                  giver->ready.total() - giver->ready.loss(ai_ready_privates(person)));
        if (kept < (kind == 1 || kind == 2 ? regular : regular / 10) || !post.field.troops.gain(count))
          continue;

        const int power = native_field<int>(person, 0x368);
        const int gain = post.field.reinforcement(raw, power, support.private_rate, limit);
        if (!gain)
          continue;

        // 247459+2478: 열한 번째 무장이 메운 뒤 출발지에서 실제로 빠지는 사병만 반영한다.
        const int loss = giver->held.loss(raw);
        const auto score = gain * 10000LL / (100 + loss);
        const bool priority_source = giver->preferred;
        if (best != pool.end()) {
          if (priority_source != preferred) {
            if (!priority_source)
              continue;
          } else if (score < best_score || (score == best_score &&
                     native_field<std::uint16_t>(person, 8) >= native_field<std::uint16_t>(best->first, 8)))
            continue;
        }

        preferred = priority_source;
        best_score = score;
        best = it;
      }

      if (best == pool.end())
        break;

      const auto [officer, from] = *best;
      pool.erase(best);
      mover(self, officer, post.city);
      if (native_field<void *>(officer, 0x20) != post.city)
        continue;

      ai_recent_postings[officer] = {force, post.city, now};
      ++post.has;
      ++moved;
      --by_city[native_field<std::uint8_t>(from, 8)]->has;
      refresh_roster(from);
      refresh_roster(post.city);
    }
  }

  // The front cities' leftover to the rear.
  std::stable_sort(pool.begin(), pool.end(),
                   [](const auto &a, const auto &b) { return ai_officer_power(a.first) > ai_officer_power(b.first); });
  for (const auto &[officer, from] : pool) {
    if (moved >= ai_posting_moves)
      break;

    auto *giver = by_city[native_field<std::uint8_t>(from, 8)];
    if (giver->rank == 3 || giver->has <= giver->share)
      continue;

    // A rear city beside a vacant city first, up to five, to march on it; then the fewest officers.
    const auto order = [&](const Post &post) {
      if (post.rank != 3)
        return std::pair{2, INT_MAX};

      bool vacant = false;
      for (void *other : ai_neighbours(post.city))
        vacant = vacant || (other && !ai_force_of(other));
      return vacant && post.has < ai_front_officers ? std::pair{0, post.has} : std::pair{1, post.has};
    };

    auto taker = std::min_element(posts.begin(), posts.end(), [&](const Post &a, const Post &b) {
      return order(a) < order(b);
    });
    if (taker == posts.end() || taker->rank != 3)
      break;

    const int count = ai_ready_privates(officer);
    if (taker->ready.gain(count) < giver->ready.loss(count))
      continue;

    mover(self, officer, taker->city);
    if (native_field<void *>(officer, 0x20) != taker->city)
      continue;

    ai_recent_postings[officer] = {force, taker->city, now};
    refresh_roster(from);
    refresh_roster(taker->city);
    ++taker->has;
    --giver->has;
    ++moved;
  }

  int surplus = 0;
  for (const auto &post : posts)
    surplus += std::max(0, post.has - post.share);
  std::wstring changed;
  for (const auto &post : posts)
    if (post.has != post.had || post.has < post.share)
      changed += L" " + std::to_wstring(native_field<std::uint8_t>(post.city, 8)) + L":" + std::to_wstring(post.had) +
                 L"→" + std::to_wstring(post.has) + L"/" + std::to_wstring(post.share);
  log_trait(L"인공지능 장수 배치 세력 " + std::to_wstring(id) + L" 주공 " +
            std::to_wstring(hammer ? native_field<std::uint8_t>(hammer, 8) : 0) + L"→" +
            std::to_wstring(target ? native_field<std::uint8_t>(target, 8) : 0) + L" 둘째 " +
            std::to_wstring(second ? native_field<std::uint8_t>(second, 8) : 0) + L" 이동 " + std::to_wstring(moved) +
            L" 남은 여유 " + std::to_wstring(surplus) + L" 도시(전→후/정원)" + changed + ai_date(world));
}

void ai_posting(void *self, void *corps) {
  sync_ai_runtime(ai_world());
  void *const outer = std::exchange(ai_posting_corps, ai_focus_enabled ? corps : nullptr);
  const bool outer_own = ai_posting_own;
  void *force = ai_alive(corps) ? native_field<void *>(corps, 0x10) : nullptr;
  void *world = ai_focus_enabled && ai_alive(force) ? ai_world() : nullptr;
  ai_posting_own = world && force != ai_player_force(world);
  ai_transport_reserve_corps(corps);
  reinterpret_cast<AiPosting>(ai_posting_hook.original)(self, corps);
  ai_posting_corps = outer;
  ai_posting_own = outer_own;
}

void ai_post(void *self, void *cities, std::int32_t wanted, std::int32_t kept, std::int32_t *moves) {
  if (!ai_posting_own)
    return reinterpret_cast<AiPost>(ai_post_hook.original)(self, cities, wanted, kept, moves);
  // Our posting once, on the first of the game's passes; the game's own passes give way to it.
  if (void *corps = std::exchange(ai_posting_corps, nullptr); ai_alive(corps))
    ai_rebalance(self, native_field<void *>(corps, 0x10));
}

struct AiPendingBattle {
  void *world = nullptr, *origin = nullptr, *target = nullptr, *attacker = nullptr, *defender = nullptr;
  int month = 0;
  int power = -1, mobilized = 0; // 출진 직전 출발 도시의 전력과 동원 가능 병력
};

AiPendingBattle ai_pending_battle{};
ui_detail::Hook ai_auto_result_hook{};
bool ai_auto_result_ready = false;

void ai_note_battle(void *world, void *target, void *attacker, void *defender, int winner) {
  const auto pending = ai_pending_battle;
  if (!pending.world || pending.world != world || pending.target != target ||
      pending.attacker != attacker || pending.defender != defender)
    return;

  ai_pending_battle = {};
  // 월말에 시작한 전투는 달이 바뀐 뒤 정산될 수 있다. 같은 전투인지는 위에서 세계·목표·두 세력으로 가렸다.
  const int now = ai_month(world);
  if (world != ai_world() || now < pending.month || now - pending.month > 12 || winner < 0 || winner > 1)
    return;

  const auto id = native_field<std::uint8_t>(attacker, 8);
  const auto to = native_field<std::uint8_t>(target, 8);

  // 240685+4CB4. 승리 후 출발지와 점령지의 소유자가 같아진 정산만 기록한다.
  if (ai_resupply_enabled && winner == 0 && ai_force_of(pending.origin) == attacker && ai_force_of(target) == attacker)
    ai_front_history[to].occupation = {world, target, attacker, nullptr, now};
  // 240685+180BB. 정산에서 소모한 출진은 승패와 무관하게 출발 도시에 한 번만 남긴다.
  if (ai_resupply_enabled && ai_force_of(pending.origin) == attacker && !ai_front_player_city(world, pending.origin))
    ai_front_history[native_field<std::uint8_t>(pending.origin, 8)].sortie =
        {world, pending.origin, attacker, native_field<void *>(pending.origin, 0x90), now};

  if (ai_decision_items[0] && ai_force_of(pending.origin) == attacker) {
    auto &local = ai_city_progress[native_field<std::uint8_t>(pending.origin, 8)];
    auto &side = ai_force_progress[id];
    local.observe(attacker, now);
    side.observe(attacker, now);
    local.march = side.march = now;
    if (winner == 0 && ai_force_of(target) == attacker)
      local.capture = side.capture = now;
  }

  if (!ai_decision_items[3])
    return;

  auto &record = ai_defeats[native_field<std::uint8_t>(pending.origin, 8)][to];
  record.observe(attacker, defender, now);
  record.month = now;
  record.count = winner == 1 ? std::min(record.count + 1, 1000000) : 0;

  auto &old = ai_long_defeats[native_field<std::uint8_t>(pending.origin, 8)][to];
  old.observe(attacker, defender, now, ai_long_defeat_months);
  if (winner == 1)
    old = {attacker, defender, now, std::min(old.count + 1, 1000000), pending.power, pending.mobilized};
  else
    old = {};
}

// 자동 전투는 수동 정산(1E4C450)을 거치지 않을 수 있다. 원작이 결과를 확정한 뒤 읽는다.
void ai_auto_result(void *context) {
  reinterpret_cast<void (*)(void *)>(ai_auto_result_hook.original)(context);
  auto *world = ai_pending_battle.world;
  if (!world || world != ai_world())
    return;

  auto *state = native_field<void *>(context, 0);
  if (native_field<void *>(state, 8) != static_cast<std::byte *>(world) + 0x1EDEA0)
    return;

  ai_note_battle(world, native_field<void *>(world, 0x1EDFB0), native_field<void *>(world, 0x1EDF10),
                 native_field<void *>(world, 0x1EDFB8), native_field<std::uint8_t>(world, 0x1EE030));
}

bool ai_formation_enabled = false; // 군량 맞춤(항목 8), ai_formation

// 194A050 은 판단에 쓴 부대(packet + 18)를 버리고 194A54F 에서 처음부터 다시 편성한다. 판단 때 줄인 병사 수를
// 다시 편성한 부대에도 지키도록 그 출진이 도는 동안만 한도로 넘긴다. 플레이어 세력과 방랑군 시도에는 두지 않는다.
struct AiMarchLimit {
  void *origin = nullptr, *destination = nullptr;
  std::int64_t soldiers = 0;
};

thread_local AiMarchLimit ai_march_limit{};

std::int64_t ai_army_soldiers(void *army) {
  return reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);
}

AiMarchLimit ai_march_limit_of(void **packet) {
  void *world = packet && (ai_focus_enabled || ai_formation_enabled) && !ai_free_attempt ? ai_world() : nullptr;
  if (!world)
    return {};

  void *origin = packet[3], *destination = packet[1];
  if (origin == destination || !ai_is_city(world, origin) || !ai_is_city(world, destination) || !ai_alive(origin) ||
      !ai_force_of(origin) || ai_force_of(origin) == ai_player_force(world))
    return {};

  return {origin, destination, ai_army_soldiers(packet + 3)};
}

void ai_limit_march_army(void *army) {
  const auto limit = ai_march_limit;
  if (limit.soldiers <= 0 || native_field<void *>(army, 0) != limit.origin ||
      native_field<void *>(army, 0x10) != limit.destination)
    return;

  const auto formed = ai_army_soldiers(army);
  if (formed > limit.soldiers)
    for (std::size_t slot = 0; slot < 10; ++slot) {
      auto &soldiers = native_field<std::int32_t>(army, 0x58 + slot * 0x48);
      if (soldiers > 0)
        soldiers = static_cast<std::int32_t>(std::max<std::int64_t>(1, soldiers * limit.soldiers / formed));
    }

  log_trait(L"인공지능 실제 출진 병사 도시 " + std::to_wstring(native_field<std::uint8_t>(limit.origin, 8)) + L"→" +
            std::to_wstring(native_field<std::uint8_t>(limit.destination, 8)) + L" 판단 "
            + std::to_wstring(limit.soldiers) +
            L" 다시 편성 " + std::to_wstring(formed) + L" 적용 " + std::to_wstring(ai_army_soldiers(army)));
}

bool ai_run_march(bool (*original)(void *), void *march) {
  const auto outer = std::exchange(ai_march_limit, ai_march_limit_of(static_cast<void **>(march)));
  const bool result = original(march);
  ai_march_limit = outer;

  return result;
}

bool ai_march(bool (*original)(void *), void *march) {
  sync_ai_runtime(ai_world());
  auto **const packet = static_cast<void **>(march);
  void *world = (ai_decision_items[0] || ai_decision_items[3] || ai_resupply_enabled || ai_focus_enabled) && packet
      ? ai_world() : nullptr;

  // Seen in a demo play: packet[0] is the commanding officer, packet[1] the city the
  // march goes to and packet[3] the city it leaves. Both cities are looked up among
  // the game's before anything is read from them.
  void *origin = world ? packet[3] : nullptr, *destination = world ? packet[1] : nullptr;
  // 방랑군 토벌은 출진 도시와 전장이 같다. 도시간 점령·퇴각 기록을 만들지 않는다.
  if (origin && origin == destination)
    return original(march);

  void *attacker = ai_is_city(world, origin) && ai_alive(origin) ? ai_force_of(origin) : nullptr;
  void *defender =
      attacker && ai_is_city(world, destination) && ai_alive(destination) ? ai_force_of(destination) : nullptr;
  const std::uint8_t attacker_id = ai_alive(attacker) ? native_field<std::uint8_t>(attacker, 8) : std::uint8_t{};

  // What the defender has next to the target, for the log: its neighbours' soldiers
  // come into the battle as reinforcements.
  std::int64_t guard = 0;
  AiRelief relief;
  if (defender && defender != attacker && attacker_id != 0) {
    guard = ai_city_guard(destination);
    relief = ai_relief(destination, defender);
  }

  void *player = world ? ai_player_force(world) : nullptr;
  const int reserve = ai_focus_enabled && attacker_id && !ai_free_attempt &&
                              defender != attacker && attacker != player &&
                              (!defender || defender != player) && ai_alive(destination)
                          ? ai_home_reserve(origin, destination, attacker) : 0;
  if (reserve > 0) {
    const int available = native_field<std::int32_t>(origin, 0xC4) - reserve;
    const int sent = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(packet + 3);
    if (sent > available || available <= 0) {
      log_trait(L"인공지능 출진 취소 도시 " + std::to_wstring(native_field<std::uint8_t>(origin, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(destination, 8)) + L" 병사 " + std::to_wstring(sent) + L"/" +
                std::to_wstring(available));
      return false;
    }
  }

  if (ai_focus_enabled && attacker_id && attacker_id < ai_focus.size() && defender && defender != attacker) {
    ai_focus[attacker_id].last_origin = origin;
    ai_focus[attacker_id].last_target = destination;
  }

  // A city a probe took is at its thin garrison when the march back arrives.
  std::int32_t back_from = -1, back_guard = 0;
  for (const auto &each : ai_reclaims) {
    if (!ai_alive(destination) || each.city != native_field<std::uint8_t>(destination, 8) || !ai_alive(defender) ||
        native_field<std::uint8_t>(defender, 8) != each.taker)
      continue;

    void *rear = nullptr;
    for (void *beside : ai_neighbours(destination))
      if (beside && ai_force_of(beside) == defender &&
          (!rear || native_field<std::int32_t>(beside, 0xC4) < native_field<std::int32_t>(rear, 0xC4)))
        rear = beside;
    ai_send_home(destination, rear, each.keep);
    back_from = native_field<std::int32_t>(origin, 0xC4);
    back_guard = native_field<std::int32_t>(destination, 0xC4);
  }

  const int origin_before = ai_forming_vacant && ai_alive(origin) ? ai_officer_count(origin) : -1;
  // A vacant march, as it goes in (천수 21→22 marched with nobody): the army of the packet (REA 145A6B0 builds it at
  // packet + 18, its ten units at + 48), each unit's leader, deputies and soldiers, and the officers' own cities.
  if (origin_before >= 0) {
    auto *const units = static_cast<std::byte *>(march) + 0x48;
    std::wstring line;

    for (int slot = 0; slot < 10; ++slot) {
      auto *const unit = units + slot * 0x48;
      void *leader = native_field<void *>(unit, 0);
      if (!leader && !native_field<std::int32_t>(unit, 0x28))
        continue;

      line += L" [" + std::to_wstring(slot) + L" 대장 " +
              (ai_alive(leader) ? std::to_wstring(native_field<std::uint16_t>(leader, 8)) : std::wstring(L"없음"));
      for (const std::size_t deputy : {std::size_t{8}, std::size_t{0x10}})
        if (void *officer = native_field<void *>(unit, deputy); ai_alive(officer))
          line += L" 부장 " + std::to_wstring(native_field<std::uint16_t>(officer, 8));
      line += L" 병사 " + std::to_wstring(native_field<std::int32_t>(unit, 0x28)) + L" +20 " +
              (native_field<void *>(unit, 0x20) ? L"있음" : L"없음") + L"]";
    }

    log_trait(L"인공지능 빈 도시 행군 묶음 출발 " + std::to_wstring(native_field<std::uint8_t>(origin, 8)) + L" 목표 " +
              std::to_wstring(ai_alive(destination) ? native_field<std::uint8_t>(destination, 8) : 0) + L" 묶음 도시 " +
              std::to_wstring(ai_alive(native_field<void *>(march, 0x18))
                ? native_field<std::uint8_t>(native_field<void *>(march, 0x18), 8) : 0) +
              line);
  }

  const int arrived_before = origin_before >= 0 && ai_alive(destination) ? ai_officer_count(destination) : -1;
  const bool track = (ai_decision_items[0] || ai_decision_items[3] || ai_resupply_enabled) && attacker_id &&
                     attacker_id < ai_force_progress.size() && attacker != player && defender &&
                     defender != attacker && !ai_free_attempt;
  static thread_local int depth = 0;
  const auto outer_battle = depth++ ? ai_pending_battle : AiPendingBattle{};
  ai_pending_battle = {};

  if (track) {
    const AiSupportConditions support;
    const auto field = ai_whole_strength(origin, attacker, support.private_rate);

    ai_pending_battle = {
      world, origin, destination, attacker, defender, ai_month(world),
                         field.valid ? field.power.total() : -1, static_cast<int>(support.mobilized(origin))
    };
  }

  const bool result = ai_run_march(original, march);
  // 전투 화면으로 넘어간 경우 원군으로 참여한 플레이어도 같은 정산 경로를 거친다.
  if (--depth || !track || !result || !ai_pending_battle.world ||
      (defender != player && (native_field<void *>(world, 0x1EDFB0) != destination ||
       native_field<void *>(world, 0x1EDF10) != attacker || native_field<void *>(world, 0x1EDFB8) != defender)))
    ai_pending_battle = outer_battle;
  ai_note_free_march(march, result);
  if (origin_before >= 0)
    log_trait(L"인공지능 빈 도시 행군 출발 장수 " + std::to_wstring(origin_before) + L"→" +
              std::to_wstring(ai_officer_count(origin)) + L" 도착 장수 " + std::to_wstring(arrived_before) + L"→" +
              std::to_wstring(ai_alive(destination) ? ai_officer_count(destination) : -1));
  if (back_from >= 0)
    log_trait(L"인공지능 탈환 전투 도시 " + std::to_wstring(native_field<std::uint8_t>(destination, 8)) + L" 수비 " +
              std::to_wstring(back_guard) + L"→" + std::to_wstring(native_field<std::int32_t>(destination, 0xC4))
              + L" 출발 도시 병사 " +
              std::to_wstring(back_from) + L"→" + std::to_wstring(native_field<std::int32_t>(origin, 0xC4)));

  if (reserve > 0 && ai_force_of(destination) == attacker && ai_force_of(origin) == attacker) {
    auto &home = native_field<std::int32_t>(origin, 0xC4);
    auto &occupied = native_field<std::int32_t>(destination, 0xC4);
    const int returning = std::min(reserve - home, occupied - 1);
    if (returning > 0) {
      occupied -= returning;
      home += returning;
    }
  }

  if (!defender || defender == attacker || attacker_id == 0)
    return result;

  const std::int32_t now = ai_month(world);
  const std::uint8_t from = native_field<std::uint8_t>(origin, 8), to = native_field<std::uint8_t>(destination, 8);
  if (from < ai_city_fought.size())
    ai_city_fought[from] = now;

  // The player's battles run on the battle screen after this returns.
  if (attacker == player || defender == player)
    return result;

  const bool won = ai_force_of(destination) == attacker;
  if (attacker_id < ai_focus.size() && attacker_id < ai_probes.size() && ai_focus[attacker_id].probe &&
      ai_focus[attacker_id].target == destination) {
    ++ai_probes[attacker_id].marches;
    // A probe that took a city its force's history does not give it leaves the city
    // open for the force it took it from.
    const int listed = ai_region_listed(attacker, destination);
    const std::uint16_t ruler = ai_alive(defender) ? ai_ruler_of(defender) : std::uint16_t{};
    if (won && ruler && (listed <= 0 || listed == 100 || ai_region_early(attacker, destination))) {
      const std::int32_t keep = std::max(1, native_field<std::int32_t>(destination, 0xC4) / 4);
      ai_send_home(destination, origin, keep);
      ai_reclaims.push_back({native_field<std::uint8_t>(destination, 8), attacker_id, ruler, ai_month(world), keep});
      log_trait(L"인공지능 견제 점령 얇게 둠 병사 " + std::to_wstring(keep) + L" 세력 " + std::to_wstring(attacker_id)
          + L" 도시 " +
                std::to_wstring(native_field<std::uint8_t>(destination, 8)) + L" 되찾을 군주 "
                + std::to_wstring(ruler) + ai_date(world));
    }
  }

  if (won && ai_focus_enabled && attacker_id < ai_press_until.size()) {
    // The city just taken is the spearhead: the force presses on from it, and it
    // is filled first like a city that fought.
    ai_press_until[attacker_id] = now + ai_press_months;
    ai_spearhead[attacker_id] = to;
    if (to < ai_city_fought.size())
      ai_city_fought[to] = now;
  }

  log_trait(L"인공지능 출진 결과 세력 " + std::to_wstring(attacker_id) + L" 도시 " + std::to_wstring(from) + L"→" +
            std::to_wstring(to) + (won ? L" 점령" : L" 실패") + L" 수비 " + std::to_wstring(guard) + L" 원군 " +
            std::to_wstring(relief.own) + L" 동맹 " + std::to_wstring(relief.allied) + ai_date(world));
  return result;
}

bool ai_recently_fought(void *world, void *city) {
  const std::uint8_t id = native_field<std::uint8_t>(city, 8);
  const std::int32_t fought = id < ai_city_fought.size() ? ai_city_fought[id] : 0, now = ai_month(world);
  return fought != 0 && fought <= now && now - fought < ai_resupply_months;
}

// The march carries the private troops' hook (battle_stat_services.inl), which
// hands the game's own march to ai_march once this is set; that hook may be put in
// after the first policy is applied, so there is nothing to wait for here.
template <class Detour>
bool ai_ensure_hook(bool &ready, ui_detail::Hook &kept, std::uintptr_t rva, Detour *detour);

bool ai_ensure_march_hook() {
  march_around = &ai_march;
  ai_battle_settled = &ai_note_battle;
  return true;
}

// The byte items (1..4 and 10) that were asked for while another patch was being
// written: the patcher answers Busy and nobody asks again in a play where the
// options are never opened. Half the demo plays ran without them, and the eleven
// rulers of REA 145BD60 never took a vacant city. Tried again at a city's decision.
void ai_retry_policies();

// Vacant neighbours. The game's vacant decision (REA 145BA10) wants four officers in the city, an activity roll and
// the first vacant city of its list, and it runs only when the city did not attack (145BDC0). Its march (145A6B0)
// itself wants two officers for a vacant city (145A7DE). Cities left with a vacant dead end beside them for years,
// and the hammer of a main effort never looked at one, so every AI city takes a vacant neighbour on its own, with
// two officers and no roll, never one the ruler's history bars (weight 0).
// What the city is worth holding is read off the map graph past the link it is taken by (ai_vacant_exposure): a
// breadth-first walk from it, the origin left out, goes on through vacant cities up to ai_vacant_reach links and
// stops at the force's own and its allies'; an enemy city it meets is a threat, and one linked to the new city
// itself would march on it, so the new city must hold that city's soldiers. The origin keeps what its other enemy
// neighbours hold. A city with no enemy beside it gets one unit of ai_vacant_least soldiers and comes before an
// attack; one the origin cannot spare its need for is left. Lower need first, then the history's weight.
constexpr int ai_vacant_officers = 2, ai_vacant_reach = 2;
constexpr std::int64_t ai_vacant_least = 1000;

struct AiVacant {
  void *city = nullptr;
  int weight = 0;
  int enemy_links = 0;     // links to the nearest enemy city past the one taken by, 0 when none within reach
  std::int64_t threat = 0; // the strongest enemy city linked to it
  std::int64_t relief = 0; // what its other own and allied neighbours can send: the largest two spares
  std::int64_t need = 0;   // soldiers it must hold itself: the threat less the relief and the origin's own help
  std::int64_t spare = 0;  // soldiers the origin can give: its own less its other enemy neighbours' strongest
  bool safe = false;       // no enemy city linked to it
};

std::uint8_t ai_city_number(void *city) { return native_field<std::uint8_t>(city, 8); }

bool ai_enemy_of(void *holder, void *force) { return holder && holder != force && !ai_allied(holder, force); }

// The strongest enemy city linked to `city`, `skip` left out.
std::int64_t ai_enemy_pressure(void *city, void *force, void *skip) {
  std::int64_t most = 0;
  for (void *other : ai_neighbours(city))
    if (other && other != skip && ai_enemy_of(ai_force_of(other), force))
      most = std::max(most, ai_city_soldiers(other));
  return most;
}

// What `city` can send away and still hold against its enemy neighbours, `skip` left out.
std::int64_t ai_spare(void *city, void *force, void *skip) {
  return std::max<std::int64_t>(0, ai_city_soldiers(city) - ai_enemy_pressure(city, force, skip));
}

void ai_vacant_exposure(void *origin, AiVacant &vacant, void *force) {
  std::array<bool, 256> seen{};
  std::array<std::int64_t, 2> helpers{}; // the two largest spares of its other own and allied neighbours
  std::array<std::pair<void *, int>, city_id_capacity> queue{};
  std::size_t head = 0, tail = 0;
  seen[ai_city_number(origin)] = seen[ai_city_number(vacant.city)] = true;
  queue[tail++] = {vacant.city, 0};

  while (head < tail) {
    const auto [city, links] = queue[head++];
    for (void *other : ai_neighbours(city)) {
      if (!other || std::exchange(seen[ai_city_number(other)], true))
        continue;

      void *holder = ai_force_of(other);
      if (!holder) {
        if (links + 1 < ai_vacant_reach && tail < queue.size())
          queue[tail++] = {other, links + 1};
        continue;
      }

      if (!ai_enemy_of(holder, force)) {
        continue;
      }

      if (!vacant.enemy_links || links + 1 < vacant.enemy_links)
        vacant.enemy_links = links + 1;
      if (links == 0)
        vacant.threat = std::max(vacant.threat, ai_city_soldiers(other));
    }
  }

  vacant.spare = native_field<std::int32_t>(origin, 0xC4) - ai_enemy_pressure(origin, force, vacant.city);
  // The origin is linked to it too: what it keeps over the garrison it sends is one more helper.
  const std::int64_t origin_help = std::max<std::int64_t>(0, vacant.spare - ai_vacant_least);
  ai_visit_support(vacant.city, force, origin, [&](void *city) {
    void *holder = ai_force_of(city);
    if (holder && (holder == force || ai_allied(holder, force))) {
      auto spare = ai_spare(city, force, vacant.city);
      for (auto &slot : helpers)
        if (spare > slot)
          std::swap(spare, slot);
    }
  });
  vacant.relief = helpers[0] + std::max(helpers[1], origin_help);
  vacant.safe = vacant.threat == 0;
  vacant.need = std::max<std::int64_t>(0, vacant.threat - vacant.relief);
}

// Why a vacant neighbour was passed over, logged once a month for each city and neighbour: 닫힘 (1704940), 경로
// (1461CD0), 선호 0 (the history bars it).
std::array<std::array<std::int32_t, city_id_capacity + 1>, city_id_capacity + 1> ai_vacant_noted{};

void ai_note_vacant(void *city, void *other, const wchar_t *why) {
  void *world = ai_world();
  const auto from = native_field<std::uint8_t>(city, 8), to = native_field<std::uint8_t>(other, 8);
  const std::int32_t now = world ? ai_month(world) : 0;
  if (from > city_id_capacity || to > city_id_capacity || std::exchange(ai_vacant_noted[from][to], now) == now)
    return;

  log_trait(L"인공지능 빈 도시 못 감 " + std::to_wstring(from) + L"→" + std::to_wstring(to) + L" " + why +
            ai_date(world));
}

bool ai_front_beyond(void *city, void *target, void *force) {
  const auto around = ai_neighbours(city);
  for (void *other : around)
    if (other && other != target && ai_enemy_of(ai_force_of(other), force))
      return true;
  return ai_wandering_front(city, force, around);
}

bool ai_governor_withdrawn(void *city, void *other, void *force) {
  auto soul = GetModuleHandleW(L"S8.Pungun.Soul.dll");
  if (!soul) return false;

  using Check = int (*)(int, int, int, int, int);
  auto check = reinterpret_cast<Check>(GetProcAddress(soul, "SoulGovernorWithdrawnV1"));
  void *world = ai_world();
  if (!check || !force || !world) return false;

  return check(ai_month(world), native_field<std::uint8_t>(force, 8),
               native_field<std::uint8_t>(city, 8), native_field<std::uint8_t>(other, 8), 0) != 0;
}

// Why `city` cannot take its vacant neighbour `other`, empty when it can; `candidate` then holds what it would face.
std::wstring ai_vacant_refusal(void *city, void *other, void *force, AiVacant &candidate) {
  if (ai_governor_withdrawn(city, other, force))
    return L"이번 평정에서 간언 수용";
  if (!reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(other))
    return L"닫힘";
  if (!reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, other))
    return L"경로";

  const int weight = ai_region_weight(force, other);
  if (weight <= 0)
    return L"선호 0";

  candidate = AiVacant{other, weight};
  ai_vacant_exposure(city, candidate, force);
  if (candidate.spare < std::max(candidate.need, ai_vacant_least))
    return L"지킬 수 없음 위협 " + std::to_wstring(candidate.threat) + L" 원군 " + std::to_wstring(candidate.relief) +
           L" 필요 " + std::to_wstring(candidate.need) + L" 여유 " + std::to_wstring(candidate.spare);

  return {};
}

bool ai_vacant_takeable(void *city, void *other, void *force) {
  AiVacant candidate;
  return ai_vacant_refusal(city, other, force, candidate).empty();
}

AiVacant ai_vacant_choice(void *city, void *force) {
  AiVacant best;
  for (void *other : ai_neighbours(city)) {
    if (!other || ai_force_of(other))
      continue;

    AiVacant candidate;
    if (const auto refusal = ai_vacant_refusal(city, other, force, candidate); !refusal.empty()) {
      ai_note_vacant(city, other, refusal.c_str());
      continue;
    }

    const int weight = candidate.weight;
    if (!best.city || std::pair{-candidate.need, weight} > std::pair{-best.need, best.weight})
      best = candidate;
  }

  return best;
}

// While ai_take_vacant marches (ai_forming_vacant) the formation (ai_formation) brings the army down to these
// soldiers, and to one unit for a city with no enemy beside it, so the origin keeps officers for the next vacant
// neighbour (ai_take_vacants). The last argument of 1462CC0 is the most units, the game's own count ([318C] or
// [3184]) when negative.
thread_local std::int64_t ai_vacant_soldiers = 0;
thread_local bool ai_vacant_one_unit = false;
thread_local void *ai_vacant_origin = nullptr; // the city the vacant march leaves
// The way to the vacant city is one the game marches only whole (ai_needs_full_army): the army is not cut.
thread_local bool ai_vacant_whole = false;

std::uint64_t ai_take_vacant(void *world, void *city, const AiVacant &vacant) {
  if (const int officers = ai_officer_count(city); officers < ai_vacant_officers) {
    ai_note_vacant(city, vacant.city, (L"장수 " + std::to_wstring(officers)).c_str());
    return 0;
  }

  // The army is formed for the city's target (ai_formation reads city + A8).
  auto &target = native_field<void *>(city, 0xA8);
  void *const own_target = std::exchange(target, vacant.city);
  using TryMarch = std::uint64_t (*)(std::uintptr_t, void *, void *, std::uintptr_t);
  const int before = ai_officer_count(city);
  ai_forming_vacant = true;

  // The march (194A050) also forms the attacker's reinforcements from the force's cities linked to the target
  // (18FBB30, up to four groups): for a vacant city they took the officers the one unit left at home. Nobody
  // defends a vacant city, so no group comes (form_relief, the limit LimitMarchRelief sets; the march clears it).
  ai_vacant_soldiers = std::max(vacant.need, ai_vacant_least);
  // A vacant city beside an enemy is a front city once taken: it is marched on with a front city's five officers
  // (광릉 was taken by one, 264년 7월, beside 건업). One beside none gets the weakest officer.
  ai_vacant_one_unit = vacant.safe;
  ai_vacant_origin = city;

  // A way the game marches only whole is left whole (ai_needs_full_army).
  ai_vacant_whole = ai_needs_full_army(city, vacant.city);
  march_relief = {1, 0, 2};
  const auto marched = reinterpret_cast<TryMarch>(native_ui_module + 0x145A6B0)(0, city, vacant.city, 0);
  march_relief = {};
  ai_forming_vacant = false;
  target = own_target;
  log_trait(L"인공지능 빈 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
            std::to_wstring(native_field<std::uint8_t>(vacant.city, 8)) + L" 장수 " + std::to_wstring(before) + L"→" +
            std::to_wstring(ai_officer_count(city)) + L" 선호 " + std::to_wstring(vacant.weight) + L" 적 거리 " +
            (vacant.enemy_links ? std::to_wstring(vacant.enemy_links) : std::wstring(L"없음")) + L" 위협 " +
            std::to_wstring(vacant.threat) + L" 원군 " + std::to_wstring(vacant.relief) + L" 필요 " +
            std::to_wstring(vacant.need) + L" 여유 "
            + std::to_wstring(vacant.spare) + (ai_vacant_whole ? L" 지형 제한" : L"") +
            (static_cast<std::int32_t>(marched) != 0 ? L" 출진" : L" 접음") +
            ai_date(world));

  return marched;
}

// One vacant city after another while the city still has officers to send: the march takes the city at once, so
// the next choice sees it held. safe_only: only those no other force's city borders.
// The historical AI's vacant cities: a ruler with regions takes at once only a city its house cared for (a weight
// over 100). Any other it takes reluctantly, on half the game's vacant roll (settings + 3A5C, percent; the game's
// own draw, REA 125AA0 as 145B25E calls it), and one at a time. 여포 took vacant city after vacant city ahead of
// the events of his history once this was dropped (198년, 초 and 소패).
bool ai_vacant_wanted(void *force, const AiVacant &vacant) {
  if (!ai_has_regions(force) || vacant.weight > 100)
    return true;

  void *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  const std::int32_t roll = settings ? native_field<std::int32_t>(settings, 0x3A5C) / 2 : 0;
  return roll > reinterpret_cast<std::int32_t (*)(std::int32_t, std::int32_t, std::int32_t)>(
      native_ui_module + 0x125AA0)(100, 0, 0);
}

std::uint64_t ai_take_vacants(void *world, void *city, void *force, AiVacant vacant, bool safe_only) {
  std::uint64_t first = 0;
  for (int guard = 0; vacant.city && (vacant.safe || !safe_only) && guard < 6; ++guard) {
    // A reluctant ruler takes the first on its roll (the caller's) and no second.
    if (guard > 0 && ai_has_regions(force) && vacant.weight <= 100)
      break;

    const auto marched = ai_take_vacant(world, city, vacant);
    if (static_cast<std::int32_t>(marched) == 0 || ai_force_of(vacant.city) != force)
      break;

    if (static_cast<std::int32_t>(first) == 0)
      first = marched;
    vacant = ai_vacant_choice(city, force);
  }

  return first;
}

std::uint64_t ai_stalled_decision(AiCityDecision original, void *self, void *city, bool attack) {
  sync_ai_runtime(ai_world());
  ai_retry_policies();
  void *world = ai_world();
  const bool any =
      ai_measured_march || ai_decision_items[0] || ai_decision_items[1] || ai_decision_items[2] ||
      ai_decision_items[3] ||
                   ai_decision_items[5] || ai_focus_enabled;
  void *force = any && world && city ? ai_force_of(city) : nullptr;
  const std::uint8_t id = force ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  void *settings = id != 0 && id < ai_force_progress.size()
                       ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()
                       : nullptr;
  if (!settings)
    return original(self, city);

  const std::int32_t now = ai_month(world);
  const auto city_id = native_field<std::uint8_t>(city, 8);
  auto &local = ai_city_progress[city_id];
  auto &side = ai_force_progress[id];
  local.observe(force, now);
  side.observe(force, now);

  const auto record_march = [&](void *objective) {
    local.march = side.march = now;
    if (objective && ai_force_of(objective) == force)
      local.capture = side.capture = now;
  };

  AiFocus *plan = ai_focus_enabled ? &ai_focus_of(world, force, id, now) : nullptr;
  if (plan && city_id < plan->canceled.size() && plan->canceled[city_id])
    return 0;

  const AiVacant vacant = ai_vacant_choice(city, force);
  // Vacant cities first, every one a city can take and keep (ai_vacant_choice): each is land, people and revenue
  // for nothing. The attack waits for the next turn.
  if (attack && vacant.city && (!ai_has_regions(force) || vacant.weight > 100)) {
    if (const auto marched = ai_take_vacants(world, city, force, vacant, false);
        static_cast<std::int32_t>(marched) != 0) {
      record_march(vacant.city);
      return marched;
    }
  }

  // A target the force keeps losing at gives way to another neighbour for this
  // decision; with none to take its place the city keeps its army home.
  auto &target = native_field<void *>(city, 0xA8);
  void *const own_target = target;

  // The force's main effort this month: the hammer strikes its target, the anvil
  // keeps its soldiers for that battle.
  int press = 0;
  bool sure = false;
  void *picked = nullptr; // the target our own pick sends the city at
  if (ai_focus_enabled) {
    auto &focus = *plan;
    if (attack && focus.needs_hammer && ai_next_to(focus.target, city)) {
      void *holder = ai_force_of(focus.target);
      if (!holder || holder == force || ai_allied(holder, force)) {
        focus.target = focus.hammer = focus.feint = nullptr;
        focus.needs_hammer = false;
      } else {
        const std::int64_t home = ai_city_soldiers(city);
        const std::int64_t available = home - ai_home_reserve(city, focus.target, force);
        const auto power = home > 0 ? ai_city_power(city) * available / home : 0;
        const auto ahead = ai_lead(city, power, focus.target, holder);
        const wchar_t *reason =
            !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, focus.target)
                                    ? L"경로 제한" : ai_needs_full_army(city, focus.target) ? L"편성 제한" : nullptr;
        log_trait(L"인공지능 대체 주공 후보 " + std::to_wstring(city_id) + L"→" +
                  std::to_wstring(native_field<std::uint8_t>(focus.target, 8)) + L" 가용 "
                  + std::to_wstring(available) +
                  L" 우세 " + std::to_wstring(ahead) + L" " + (reason ? reason : L"선정") + ai_date(world));

        if (!reason) {
          focus.hammer = city;
          if (focus.feint == city) focus.feint = nullptr;
          focus.margin = ai_margin_for(ahead);
          focus.needs_hammer = false;
        }
      }
    }

    // One point of breakthrough: with a main effort only its hammer and its feint attack. Every other city keeps
    // its army home this turn (264년 7월 위 attacked from 수춘, 장안 and 천수 at once). Vacant cities are still taken
    // (ai_take_vacants, before this).
    if (attack && focus.target && city != focus.hammer && city != focus.feint) {
      target = own_target;
      return 0;
    }

    if (attack && focus.target && city == focus.hammer) {
      target = picked = focus.target;
      press = focus.margin;
      sure = true;
    } else if (attack && focus.target && city == focus.feint) {
      std::int64_t lead = 0;
      void *source = ai_city_strike(world, force, now, city, lead, focus.target, focus.hammer);
      if (!source) {
        target = own_target;
        return 0;
      }

      target = picked = source;
      press = ai_margin_for(lead);
      sure = true;
      log_trait(L"인공지능 원군 도시 견제 " + std::to_wstring(city_id) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(source, 8)) + L" 주공 목표 " +
                std::to_wstring(native_field<std::uint8_t>(focus.target, 8)) + ai_date(world));
    } else if (attack) {
      std::int64_t lead = 0;
      if (void *strike = ai_city_strike(world, force, now, city, lead)) {
        target = picked = strike;
        press = ai_margin_for(lead);
        sure = true;
        log_trait(L"인공지능 타격 세력 " + std::to_wstring(id) + L" 도시 "
            + std::to_wstring(native_field<std::uint8_t>(city, 8)) +
                  L"→" + std::to_wstring(native_field<std::uint8_t>(strike, 8)) + L" 우세 "
                  + std::to_wstring(lead) + ai_date(world));
      }
    }
  }

  if (attack && !picked && !sure && ai_history_on() && ai_alive(target)) {
    void *wanted = ai_history_target(city, force, target);
    if (!wanted) {
      target = own_target;
      return 0;
    }

    if (wanted != target)
      log_trait(L"인공지능 역사 지역 도시 " + std::to_wstring(city_id) + L" 목표 " +
                std::to_wstring(native_field<std::uint8_t>(target, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(wanted, 8)) + ai_date(world));
    target = wanted;
  }

  // Vacant cities: ours only (ai_vacant_choice). With none it can take and keep, the city keeps home: the game's
  // own vacant march (145BA10) went on where ours said no and left one officer behind (수춘, 264년 7월: ours said
  // 광릉 could not be held; nine officers had been posted down to five).
  if (!attack) {
    if (vacant.city && !ai_vacant_wanted(force, vacant)) {
      log_trait(L"인공지능 역사 지역 빈 도시 " + std::to_wstring(city_id) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(vacant.city, 8)) + L" 선호 "
                + std::to_wstring(vacant.weight) +
                L" 미룸" + ai_date(world));
      return 0;
    }

    if (vacant.city) {
      const auto marched = ai_take_vacants(world, city, force, vacant, false);
      if (static_cast<std::int32_t>(marched) != 0)
        record_march(vacant.city);
      return marched;
    }

    if (ai_focus_enabled || ai_has_regions(force))
      return 0;
  }

  // An attack on a city of the ruler's regions is rolled for more readily and at a
  // lower margin; a ruler with regions is slower to attack outside them.
  int region_roll = 0, region_margin = 0;
  if (attack && !sure && ai_alive(target) && ai_has_regions(force)) {
    const int weight = ai_region_weight(force, target);
    region_roll = weight > 100 ? (weight - 100) / ai_region_roll_step : -ai_region_outside_roll;
    region_margin = weight > 100 ? (weight - 100) / ai_region_margin_step : 0;
  }

  // No city marches on a target it is not even with: such attacks, left to the
  // game, lost whole armies to the defender's reinforcements.
  if (attack && ai_focus_enabled && !press) {
    void *holder = ai_alive(target) ? ai_force_of(target) : nullptr;
    if (holder && holder != force && ai_lead(city, ai_city_power(city), target, holder) < ai_attack_least) {
      target = own_target;
      return 0;
    }
  }

  if (ai_alive(target) && ai_governor_withdrawn(city, target, force)) {
    target = own_target;
    return 0;
  }

  const int steps = ai_decision_items[0] ? local.steps(side, now) : 0;
  const int weak = ai_decision_items[1] && attack ? ai_opportunism_roll(city) : 0;
  const int lead = ai_decision_items[1] && attack ? ai_opportunism_margin(city) : 0;
  const int support = ai_decision_items[2] && attack ? ai_support_margin(city) : 0;
  auto &roll = native_field<std::int32_t>(settings, 0x3A4C);
  auto &margin = native_field<std::int32_t>(settings, 0x3A38);
  const std::int32_t own_roll = roll, own_margin = margin;
  roll = sure ? 100 : std::clamp(own_roll + ai_stalled_roll * steps + weak + region_roll, 0, 100);
  margin = std::max(0, own_margin - ai_stalled_margin * steps) - lead + support - press - region_margin;

  if (picked) {
    plan->last_origin = nullptr;
    plan->last_target = nullptr;
  }

  auto *objective = ai_alive(target) && ai_force_of(target) != force ? target : nullptr;
  AiMarchTry attempt{city, false, sure || picked != nullptr};
  auto *const outer_try = std::exchange(ai_march_try, attack ? &attempt : nullptr);
  void *const tried = target;
  auto marched = original(self, city);

  // 출진 시도 추첨을 지난 공격이 편성·군량·전력에서 막히면 같은 차례에 다른 이웃을 다시 고른다.
  if (attack && ai_measured_march && !attempt.planned && attempt.prepared && static_cast<std::int32_t>(marched) == 0 &&
      force != ai_player_force(world)) {
    std::array<AiRetryChoice, 6> choices{};
    const int count = std::min(ai_retry_limit, ai_retry_choices(world, city, force, own_target, tried, now, choices));

    for (int each = 0; each < count && static_cast<std::int32_t>(marched) == 0; ++each) {
      // 도시를 얻으면 게임이 목표 칸(+A8)을 비우므로 출진한 뒤에는 그 칸을 읽지 않는다.
      void *const chosen = target = choices[each].target;
      margin = std::max(0, own_margin - ai_stalled_margin * steps) -
               (ai_decision_items[1] ? ai_opportunism_margin(city) : 0) + (ai_decision_items[2]
                 ? ai_support_margin(city) : 0);
      marched = ai_prepare_attack(self, city, chosen, nullptr);
      if (static_cast<std::int32_t>(marched) != 0) {
        objective = chosen;
        log_trait(L"인공지능 다른 목표로 출진 도시 " + std::to_wstring(city_id) + L"→" +
                  std::to_wstring(native_field<std::uint8_t>(chosen, 8)) + L" 시도 "
                  + std::to_wstring(each + 1) + ai_date(world));
      }
    }
  }

  ai_march_try = outer_try;
  roll = own_roll;
  margin = own_margin;
  target = own_target;

  if (picked && (plan->last_origin != city || plan->last_target != picked) &&
      ai_force_of(picked) != force) {
    if (city_id < plan->canceled.size()) plan->canceled[city_id] = true;
    if (plan->hammer == city && plan->target == picked) {
      plan->hammer = nullptr;
      plan->needs_hammer = true;
    }

    log_trait(L"인공지능 출진 보류 도시 " + std::to_wstring(city_id) + L"→" +
              std::to_wstring(native_field<std::uint8_t>(picked, 8)) + ai_date(world));
  }

  if (static_cast<std::int32_t>(marched) != 0)
    record_march(objective);
  return marched;
}

std::uint64_t ai_attack_decision(void *self, void *city) {
  return ai_stalled_decision(reinterpret_cast<AiCityDecision>(ai_attack_decision_hook.original), self, city, true);
}

std::uint64_t ai_vacant_decision(void *self, void *city) {
  return ai_stalled_decision(reinterpret_cast<AiCityDecision>(ai_vacant_decision_hook.original), self, city, false);
}

bool ai_ensure_decision_hooks() {
  if (!ai_stalled_hooks_ready) {
    const auto attack = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + 0x145B440),
                                               reinterpret_cast<void *>(&ai_attack_decision));
    const auto vacant = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + 0x145BA10),
                                               reinterpret_cast<void *>(&ai_vacant_decision));
    if (!attack || !vacant)
      return false;

    ai_attack_decision_hook = *attack;
    ai_vacant_decision_hook = *vacant;
    if (ui_detail::enable_hook(ai_attack_decision_hook) != 0)
      return false;

    if (ui_detail::enable_hook(ai_vacant_decision_hook) != 0) {
      ui_detail::disable_hook(ai_attack_decision_hook);
      return false;
    }

    ai_stalled_hooks_ready = true;
  }

  return true;
}

bool set_ai_decision_item(std::size_t which, bool enabled) {
  if (!ai_stalled_hooks_ready && (!enabled || !ai_ensure_decision_hooks()))
    return !enabled;
  if ((which == 0 || which == 3) && enabled && !ai_ensure_march_hook())
    return false;
  if (which == 3 && enabled &&
      (!ai_ensure_hook(ai_auto_result_ready, ai_auto_result_hook, 0x13A1770, &ai_auto_result) ||
       !ai_ensure_hook(ai_score_ready, ai_score_hook, 0x17A5130, &ai_target_score)))
    return false;

  // The hooks stay; off only stops the item, so a decision in flight is safe.
  if (which == 0 && enabled && !ai_decision_items[0]) {
    ai_city_progress = {};
    ai_force_progress = {};
  }

  if (which == 3 && !enabled) {
    for (auto &records : ai_defeats)
      records.fill({});
    for (auto &records : ai_long_defeats)
      records.fill({});
    for (auto &records : ai_risks)
      records.fill({});
  }

  ai_decision_items[which] = enabled;
  return true;
}

// City work (item 7), our own. REA 1443FF0: an officer with a city duty (officer +
// F8, 1..5) does the duty's work ceil(skill / [3B80]) times a month. For an officer
// of a computer force the divisor is halved around the game's call, so the same
// officers build their cities up twice as fast; the player's officers are untouched.
using AiCityWork = void (*)(void *, void *);
ui_detail::Hook ai_city_work_hook{};
bool ai_city_work_ready = false, ai_city_work_enabled = false;

void ai_city_work(void *self, void *officer) {
  const auto original = reinterpret_cast<AiCityWork>(ai_city_work_hook.original);
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8);
  void *player = ai_city_work_enabled && world && officer ? native_field<void *>(world, 0xE0) : nullptr;
  void *force = player ? native_field<void *>(officer, 0x18) : nullptr;
  void *settings = force && force != native_field<void *>(player, 0x18)
                       ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()
                       : nullptr;

  if (!settings) {
    original(self, officer);
    return;
  }

  auto &divisor = native_field<std::int32_t>(settings, 0x3B80);
  const std::int32_t own = divisor;
  divisor = std::max(1, own / 2);
  original(self, officer);
  divisor = own;
}

// One hook, made on first use and left in place; the item's flag turns it off.
template <class Detour>
bool ai_ensure_hook(bool &ready, ui_detail::Hook &kept, std::uintptr_t rva, Detour *detour) {
  if (ready)
    return true;

  const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + rva),
                                           reinterpret_cast<void *>(detour));
  if (!hook)
    return false;

  kept = *hook;
  if (ui_detail::enable_hook(kept) != 0)
    return false;

  return ready = true;
}

bool set_ai_city_work(bool enabled) {
  if (enabled && !ai_ensure_hook(ai_city_work_ready, ai_city_work_hook, 0x1443FF0, &ai_city_work))
    return false;
  ai_city_work_enabled = enabled;
  return true;
}

// Army to fit the food (item 8), our own. REA 145A6B0 puts an army together with
// 1462CC0 (called at 145AA41) and then gives the march up when the city's food is
// under [3A74] + [3A68] days * the army's soldiers / [1A80]. The army holds ten
// units of 0x48 bytes from + 30, each with its soldiers at + 28 (REA 189D160 adds
// them up). When the food covers at least four tenths of that army, every unit is
// cut to the share the food does cover, and the smaller army goes.
using AiFormation = std::uint8_t (*)(void *, void *, void *, std::int32_t);
ui_detail::Hook ai_formation_hook{};
bool ai_formation_ready = false;

// 원편성의 적정 투입과 군량 조정을 마친 뒤 실제 합계로 출진 여부를 정한다.
constexpr std::int64_t ai_measured_lead = 300, ai_measured_least = 50, ai_march_least = 100;
// What a gold buys of food when the historical AI buys for a march.
constexpr std::int64_t ai_food_per_gold = 2;

// After a cut of an army's units, its commander (army + 300) and adviser (+ 308), which 1462CC0 sets to officers
// of the army (14639C0, 1464320), are kept to officers still in it: an army whose commander was cut away marched
// with nobody (천수 21→22 every time; the armies that went had nothing cut).
void ai_keep_command(void *army) {
  auto *const units = static_cast<std::byte *>(army) + 0x30;
  const auto in_army = [&](void *officer) {
    for (int slot = 0; slot < 10; ++slot)
      for (const std::size_t at : {std::size_t{0}, std::size_t{8}, std::size_t{0x10}})
        if (officer && native_field<void *>(units + slot * 0x48, at) == officer)
          return true;
    return false;
  };

  void *first = nullptr;
  for (int slot = 0; slot < 10 && !first; ++slot)
    if (void *leader = native_field<void *>(units + slot * 0x48, 0); ai_alive(leader))
      first = leader;
  auto &commander = native_field<void *>(army, 0x300);
  if (!in_army(commander))
    commander = first;
  if (auto &adviser = native_field<void *>(army, 0x308); !in_army(adviser))
    adviser = nullptr;
}

#include "ai_free_services.inl"
#include "ai_formation_services.inl"

std::uint8_t ai_formation(void *self, void *army, void *extra, std::int32_t limit) {
  const auto original = reinterpret_cast<AiFormation>(ai_formation_hook.original);
  const auto from = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  const bool march = from == native_ui_module + 0x145AA46;

  // The march (194A050) forms an army once more at 194A54F, from the cities of its packet: the cut below is made
  // there too when that army leaves the vacant march's city.
  const bool again = from == native_ui_module + 0x194A554 && ai_forming_vacant;
  const auto outer_candidates = std::exchange(ai_candidates, AiCandidateArmy{});
  if (march && army && ai_formation_enabled && !ai_forming_vacant && !ai_free_attempt) {
    auto *origin = native_field<void *>(army, 0);
    auto *destination = native_field<void *>(army, 0x10);
    auto *world = ai_world();
    if (origin != destination && ai_is_city(world, origin) && ai_is_city(world, destination) &&
        ai_force_of(origin) && ai_force_of(origin) != ai_player_force(world) && ai_force_of(destination))
      ai_candidates.army = army;
  }

  auto *const outer_selection = std::exchange(ai_selection_army, nullptr);
  if ((march || from == native_ui_module + 0x194A554) && army && !ai_forming_vacant && !ai_free_attempt) {
    auto *origin = native_field<void *>(army, 0);
    auto *destination = native_field<void *>(army, 0x10);
    auto *world = ai_world();
    if (origin != destination && ai_is_city(world, origin) && ai_is_city(world, destination) && ai_force_of(origin) &&
        ai_force_of(origin) != ai_player_force(world) && ai_force_of(destination))
      ai_selection_army = army;
  }

  const auto formed = original(self, army, extra, limit);
  ai_selection_army = outer_selection;
  ai_candidates = outer_candidates;
  if (again) {
    int led = 0;
    for (int slot = 0; slot < 10; ++slot)
      led += ai_alive(native_field<void *>(static_cast<std::byte *>(army) + 0x30 + slot * 0x48, 0)) ? 1 : 0;
    void *at = army ? native_field<void *>(army, 0) : nullptr;
    log_trait(L"인공지능 빈 도시 행군 안 편성 도시 " +
              std::to_wstring(ai_alive(at) ? native_field<std::uint8_t>(at, 8) : 0) + L" 부대 " + std::to_wstring(led) +
              (at == ai_vacant_origin ? L" 출발 도시" : L" 다른 도시"));
  }

  // A vacant city no enemy can reach (ai_vacant_one_unit) gets the weakest officer the game would let march, with
  // no deputy: the game forms its units strongest first, one leader each (unit + 0, deputies + 8 and + 10), so
  // the weakest leader's unit is swapped to the front and the others are emptied before anything leaves the city.
  if ((march || (again && native_field<void *>(army, 0) == ai_vacant_origin)) && ai_forming_vacant &&
      !ai_vacant_whole &&
      ai_vacant_one_unit && formed && army) {
    const auto power = ai_officer_power;
    auto *const units = static_cast<std::byte *>(army) + 0x30;
    int weakest = -1, least = INT_MAX, led = 0;

    for (int slot = 0; slot < 10; ++slot)
      if (void *leader = native_field<void *>(units + slot * 0x48, 0); ai_alive(leader)) {
        ++led;
        // Not the governor or the corps' commander: a march led by one sent nobody (천수 21→22, 10→10, three
        // times; 영창 31→50 with five units went).
        if (!ai_movable(leader, native_field<void *>(army, 0)))
          continue;
        if (const int value = power(leader); value < least) {
          least = value;
          weakest = slot;
        }
      }

    // The weakest unit stays in its own slot and every other slot is emptied. Moving the weakest leader to the first
    // slot, whole unit or leader alone, sent nobody each time (천수 21→22, 5 units, the packet holding the leader and
    // 960 soldiers as 46→51 and 북평 2→1 did, whose one unit was already first).
    const int kept = weakest >= 0 ? weakest : 0;
    for (int slot = 0; slot < 10; ++slot) {
      auto *const unit = units + slot * 0x48;
      if (slot != kept) {
        native_field<void *>(unit, 0) = nullptr;
        native_field<std::int32_t>(unit, 0x28) = 0;
      }

      native_field<void *>(unit, 8) = native_field<void *>(unit, 0x10) = nullptr;
    }

    ai_keep_command(army);
    log_trait(L"인공지능 빈 도시 편성 후보 부대 " + std::to_wstring(led) + L" 가장 약한 장수 전투력 " +
              std::to_wstring(least));
  } else if ((march || (again && native_field<void *>(army, 0) == ai_vacant_origin)) && ai_forming_vacant &&
    !ai_vacant_whole &&
             formed && army) {
    // Five officers, the leaders and deputies in the game's order; a unit whose leader is past five goes whole.
    auto *const units = static_cast<std::byte *>(army) + 0x30;
    int kept = 0;

    for (int slot = 0; slot < 10; ++slot) {
      auto *const unit = units + slot * 0x48;
      if (!ai_alive(native_field<void *>(unit, 0)))
        continue;

      if (kept >= ai_front_officers) {
        native_field<void *>(unit, 0) = native_field<void *>(unit, 8) = native_field<void *>(unit, 0x10) = nullptr;
        native_field<std::int32_t>(unit, 0x28) = 0;
        continue;
      }

      ++kept;
      for (const std::size_t deputy : {std::size_t{8}, std::size_t{0x10}}) {
        auto &officer = native_field<void *>(unit, deputy);
        if (ai_alive(officer) && kept < ai_front_officers)
          ++kept;
        else
          officer = nullptr;
      }
    }

    ai_keep_command(army);
    log_trait(L"인공지능 빈 도시 편성 전선 장수 " + std::to_wstring(kept));
  }

  if (formed && army && from == native_ui_module + 0x194A554)
    ai_limit_march_army(army);
  // 194A554 ignores the formation result. Keep the game's army if no budget fits.
  if (formed && army && from == native_ui_module + 0x194A554 && ai_formation_enabled &&
      !ai_forming_vacant && !ai_free_attempt) {
    auto *origin = native_field<void *>(army, 0);
    auto *destination = native_field<void *>(army, 0x10);
    if (origin != destination && ai_is_city(ai_world(), destination) && ai_alive(destination) &&
        ai_force_of(destination))
      ai_refine_formation(army, true);

    return formed;
  }

  void *city = formed && march && army ? native_field<void *>(army, 0) : nullptr;
  if (!ai_alive(city))
    return formed;

  // 주둔군 토벌에는 이 도시가 다른 전선에서 고른 목표를 적용하지 않는다.
  if (native_field<void *>(army, 0x10) == city)
    return formed;

  void *target = ai_focus_enabled ? native_field<void *>(city, 0xA8) : nullptr;
  void *holder = ai_alive(target) ? ai_force_of(target) : nullptr;
  const bool measure = holder && holder != ai_force_of(city);
  const bool sortie = ai_focus_enabled && ai_alive(target) && (!holder || measure);
  const std::int64_t home = sortie ? native_field<std::int32_t>(city, 0xC4) : 0;
  const std::int64_t city_lead = measure && home > 0 ? ai_lead(city, ai_city_power(city), target, holder) : 0;
  const std::int64_t total = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);

  if (sortie && home > 0 && total > 0) {
    const auto available = home - ai_home_reserve(city, target, ai_force_of(city));
    const std::int64_t sent = city_lead * total / home;
    const std::int64_t most = available * 100 / total;
    std::int64_t share =
        std::min(sent > ai_measured_lead ? std::max(ai_measured_lead * 100 / sent, ai_measured_least)
          : std::int64_t{100}, most);
    if (!holder && ai_forming_vacant)
      share = std::min(share, std::max<std::int64_t>(1, ai_vacant_soldiers * 100 / total));
    if (share <= 0)
      return 0;

    if (share < 100) {
      for (std::size_t slot = 0; slot < 10; ++slot) {
        auto &soldiers = native_field<std::int32_t>(army, 0x58 + slot * 0x48);
        if (soldiers > 0)
          soldiers = static_cast<std::int32_t>(std::max<std::int64_t>(1, soldiers * share / 100));
      }

      log_trait(L"인공지능 적정 투입 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(target, 8)) + L" 우세 " + std::to_wstring(sent) + L" 병사 " +
                std::to_wstring(total) + L"→" + std::to_wstring(total * share / 100));
    }
  }

  // The historical AI (item 16) fits its army to the food however little that is: the
  // count below still gives up an army too small to win.
  const bool historical = ai_history_on() && sortie;
  void *settings =
      ai_formation_enabled || historical ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)() : nullptr;
  if (settings) {
    const std::int64_t days = native_field<std::int32_t>(settings, 0x3A68),
        unit = native_field<std::uint32_t>(settings, 0x1A80);
    const std::int64_t reserve = native_field<std::int32_t>(settings, 0x3A74);
    const std::int64_t adjusted = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);
    // The historical AI buys the food its march is short of with up to half the city's
    // gold (city + BC), at a rate of our own: the game's market is not read.
    // The force's other cities send the food a march of the historical AI is short of,
    // each what it holds over the food its own soldiers would march with.
    if (historical && days > 0 && unit > 0 && adjusted > 0) {
      auto &stock = native_field<std::uint32_t>(city, 0xC0);
      std::int64_t short_of = reserve + days * adjusted / unit + 1 - stock, sent = 0;
      void *world = ai_world(), *force = ai_force_of(city);
      auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);

      for (auto *each = begin; each && each < end && short_of > 0; ++each) {
        if (!ai_alive(*each) || *each == city || ai_force_of(*each) != force)
          continue;

        auto &theirs = native_field<std::uint32_t>(*each, 0xC0);
        const std::int64_t spare =
            std::int64_t{theirs} - reserve - days * native_field<std::int32_t>(*each, 0xC4) / unit;
        const std::int64_t given = std::min(spare, short_of);
        if (given <= 0)
          continue;

        theirs -= static_cast<std::uint32_t>(given);
        stock += static_cast<std::uint32_t>(given);
        short_of -= given;
        sent += given;
      }

      if (sent > 0)
        log_trait(L"인공지능 군량 지원 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L" 받음 " +
                  std::to_wstring(sent) + L" 군량 " + std::to_wstring(stock));
    }

    if (auto &gold = native_field<std::uint32_t>(city, 0xBC); historical && days > 0 && unit > 0 && adjusted > 0) {
      auto &stock = native_field<std::uint32_t>(city, 0xC0);
      const std::int64_t short_of = reserve + days * adjusted / unit + 1 - stock;
      const std::int64_t spent = std::min<std::int64_t>((short_of + ai_food_per_gold - 1) / ai_food_per_gold, gold / 2);
      if (short_of > 0 && spent > 0) {
        gold -= static_cast<std::uint32_t>(spent);
        stock += static_cast<std::uint32_t>(std::min(short_of, spent * ai_food_per_gold));
        log_trait(L"인공지능 군량 구매 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L" 금 " +
                  std::to_wstring(spent) + L" 군량 " + std::to_wstring(stock));
      }
    }

    const std::int64_t food = native_field<std::uint32_t>(city, 0xC0);
    if (days > 0 && unit > 0 && adjusted > 0 && food > reserve && food < reserve + days * adjusted / unit) {
      const std::int64_t fed = (food - reserve) * unit / days;
      if (fed * 10 >= adjusted * 4 || historical) {
        for (std::size_t slot = 0; slot < 10; ++slot) {
          auto &soldiers = native_field<std::int32_t>(army, 0x58 + slot * 0x48);
          if (soldiers > 0)
            soldiers = static_cast<std::int32_t>(std::max<std::int64_t>(1, soldiers * fed / adjusted));
        }
      }

      log_trait(L"인공지능 군량 맞춤 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L" 군량 " +
                std::to_wstring(food) + L" 병사 " + std::to_wstring(adjusted) + L"→" + std::to_wstring(fed));
    }
  }

  if (ai_formation_enabled && !ai_refine_formation(army))
    return 0;

  if (measure && home > 0 && total > 0) {
    const std::int64_t final_total = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);
    std::int64_t weighted = 0;
    int units = 0;

    for (std::size_t slot = 0; slot < 10; ++slot) {
      const auto offset = slot * 0x48;
      void *leader = native_field<void *>(army, 0x30 + offset);
      const int soldiers = native_field<std::int32_t>(army, 0x58 + offset);
      if (soldiers > 0 && ai_alive(leader) && ai_alive(native_field<void *>(army, 0x48 + offset))) {
        const int skill = std::max(native_field<std::uint8_t>(leader, 0x39), native_field<std::uint8_t>(leader, 0x3A));
        weighted += std::int64_t{soldiers} * (50 + skill);
        ++units;
      }
    }

    const auto final_lead = ai_lead(city, weighted / 100, target, holder);
    const bool decisive = units >= 2 && final_lead >= 90 && final_lead < ai_march_least &&
                          ai_weak_weight(ai_world(), holder) == 200;
    if (decisive)
      log_trait(L"인공지능 마지막 도시 접전 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(target, 8)) + L" 최종 우세 " + std::to_wstring(final_lead));
    const bool war = final_lead >= ai_war_least && ai_region_weight(ai_force_of(city), target) >= ai_event_campaign;
    const bool probe = (final_lead >= ai_probe_low && ai_probe_march(city, target)) ||
                       ai_probe_march(city, target, true);

    // The hammer on the main effort's target marches behind, a war of attrition, only when the city could still
    // hold if the whole army were lost: what stays home against its strongest enemy neighbour, the target too.
    void *force = ai_force_of(city);
    const std::uint8_t id = ai_alive(force) ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
    const bool hammer = id && id < ai_focus.size() && ai_focus[id].hammer == city && ai_focus[id].target == target;
    const std::int64_t left = ai_city_soldiers(city) - final_total,
        threat = hammer ? ai_enemy_pressure(city, force, nullptr) : 0;
    const bool main = hammer && left >= threat;
    if (hammer && final_lead < ai_march_least)
      log_trait(L"인공지능 소모전 " + std::wstring(main ? L"출진" : L"접음 방어 부족") + L" 도시 " +
                std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→"
                + std::to_wstring(native_field<std::uint8_t>(target, 8)) +
                L" 최종 우세 " + std::to_wstring(final_lead) + L" 남는 병사 " + std::to_wstring(left) + L" 위협 " +
                std::to_wstring(threat));

    if (final_lead < ai_march_least && !decisive && !war && !probe && !main) {
      log_trait(L"인공지능 출진 접음 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(target, 8)) + L" 최종 편성 우세 "
                + std::to_wstring(final_lead) +
                L" 병사 " + std::to_wstring(final_total) + L"/" + std::to_wstring(home));
      return 0;
    }
  }

  return formed;
}

// 원작 세력 배열을 바꾸지 않고 같은 분기 안에서 네 처리 지점이 같은 순서를 본다.
struct AiTurnCycle {
  void *world = nullptr;
  int start = 0, last = 0;
  std::size_t count = 0;
  std::array<void *, 120> order{};

  std::uint8_t position(void *current, int now, void **forces, std::size_t size, std::uint8_t index, bool reverse) {
    if (current != world || now < last || count != size ||
        !std::is_permutation(order.begin(), order.begin() + count, forces)) {
      world = current;
      start = now;
      count = size;
      std::copy_n(forces, size, order.begin());
    }

    last = now;
    auto *next = order[reverse ? count - index - 1 : (index + (now - start) / 3) % count];
    return static_cast<std::uint8_t>(std::find(forces, forces + count, next) - forces);
  }
};

AiTurnCycle ai_turn_cycle{};
bool ai_turn_reverse = false;
thread_local bool ai_turn_inside = false;
using AiTurnStep = std::uint64_t (*)(void *, void *, void *, void *);
constexpr std::array<std::uintptr_t, 4> ai_turn_sites{0x1BD2120, 0x1BD3C60, 0x1BD47F0, 0x1BD5220};
std::array<ui_detail::Hook, 4> ai_turn_hooks{};
bool ai_turn_ready = false;

template <std::size_t Site> std::uint64_t ai_turn_step(void *a, void *b, void *c, void *d) {
  sync_ai_runtime(ai_world());
  const auto original = reinterpret_cast<AiTurnStep>(ai_turn_hooks[Site].original);
  void *world = ai_turn_enabled && !ai_turn_inside ? ai_world() : nullptr;
  if (!world)
    return original(a, b, c, d);

  const std::size_t count =
      (native_field<std::uintptr_t>(world, 0x7368) - native_field<std::uintptr_t>(world, 0x7360)) / sizeof(void *);
  auto &index = native_field<std::uint8_t>(world, 0x73A8);
  const std::uint8_t own = index;
  auto **forces = native_field<void **>(world, 0x7360);

  if (!forces || count < 2 || count > ai_turn_cycle.order.size() || own >= count) {
    if (count < 2)
      ai_turn_cycle = {};
    return original(a, b, c, d);
  }

  const auto turned = ai_turn_cycle.position(world, ai_month(world), forces, count, own, ai_turn_reverse);
  ai_turn_inside = true;
  index = turned;
  const auto result = original(a, b, c, d);
  ai_turn_inside = false;
  index = static_cast<std::uint8_t>(own + (index - turned)); // a step inside moves on from its own place

  return result;
}

// The game's own crash on 「직전에서 시작하기」: a save made during another force's turn resumes
// straight into 1BD5220, which hides the strategy frame's header (module + 2E99460, + 20 and + 28)
// without checking that the frame exists. Resuming runs it before the frame is built, so the read at
// 1BD5270 faults. The read now goes through a stub that skips the hiding when there is no frame.
void install_resume_frame_guard(std::uintptr_t module) {
  const auto at = module + 0x1BD5269;
  // mov rax, [2E99460]; mov rcx, [rax+20h]
  constexpr std::uint8_t expected[]{0x48, 0x8B, 0x05, 0xF0, 0x41, 0x2C, 0x01, 0x48, 0x8B, 0x48, 0x20};

  std::uint8_t code[]{
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, module + 2E99460
      0x48, 0x8B, 0x00,                               // mov rax, [rax]
      0x48, 0x85, 0xC0,                               // test rax, rax
      0x74, 0x12,                                     // jz no_frame
      0x48, 0x8B, 0x48, 0x20,                         // mov rcx, [rax+20h]
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] 1BD5274
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // no_frame: jmp [rip] 1BD5299
  };

  const std::uint64_t frame = module + 0x2E99460, back = module + 0x1BD5274, skip = module + 0x1BD5299;
  std::memcpy(code + 2, &frame, 8);
  std::memcpy(code + 28, &back, 8);
  std::memcpy(code + 42, &skip, 8);
  const auto stub = s8::platform::windows::allocate_code_near(at, sizeof(code));

  if (!stub) {
    log_trait(L"이어하기 화면 틀 검사: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));
  if (!patch_jump(at, expected, stub))
    log_trait(L"이어하기 화면 틀 검사: 연결 실패");
}

// The game's own crash after a sortie: 14541F0 (called from the transport driver 145D1D0) checks
// that the officer pool is not empty, then filters it (14618C0, kind 5) and reads the first node
// without checking again. When the filter leaves the pool empty the read at 145499C faults on 0.
// The read now goes through a stub that leaves by the function's own empty-pool exit (1455222).
void install_transport_pool_guard(std::uintptr_t module) {
  const auto at = module + 0x1454999;
  // mov r9, r12; mov rdx, [rdx]; call 1939C70
  constexpr std::uint8_t expected[]{0x4D, 0x8B, 0xCC, 0x48, 0x8B, 0x12, 0xE8, 0xCC, 0x52, 0x4E, 0x00};

  std::uint8_t code[]{
      0x4D, 0x8B, 0xCC,                               // mov r9, r12
      0x48, 0x85, 0xD2,                               // test rdx, rdx
      0x74, 0x1D,                                     // jz empty
      0x48, 0x8B, 0x12,                               // mov rdx, [rdx]
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, module + 1939C70
      0xFF, 0xD0,                                     // call rax
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] 14549A4
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // empty: jmp [rip] 1455222
  };

  const std::uint64_t callee = module + 0x1939C70, back = module + 0x14549A4, empty = module + 0x1455222;
  std::memcpy(code + 13, &callee, 8);
  std::memcpy(code + 29, &back, 8);
  std::memcpy(code + 43, &empty, 8);
  const auto stub = s8::platform::windows::allocate_code_near(at, sizeof(code));

  if (!stub) {
    log_trait(L"수송 장수 목록 검사: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));
  if (!patch_jump(at, expected, stub))
    log_trait(L"수송 장수 목록 검사: 연결 실패");
}

// 1939C70 picks officers of other forces in a set of cities: for each officer it reads the city
// (+20) number without checking the city. An officer left alive in a force with no city crashed
// it at 1939DA4 (issue 24). Such an officer cannot be in any of the cities, so the stub sends it
// to the function's own "skip this officer" exit (1939ECA).
// Another officer loop (crashed at 1932DF2 during an ambush scheme, issue 25) reads the city number the
// same way at 1932DF2; its "skip this officer" exit is 1932ECB.
// The guard's skip path calls this to name the officer it skipped, once per officer and site, so a report
// shows who was left without a city. It runs inside the game's loop: read only, no game state changes.
void log_cityless_officer(void *officer, std::uint32_t site) {
  static std::array<std::array<std::atomic_bool, 5201>, 2> seen{};
  const auto id = native_field<std::uint16_t>(officer, 8);
  if (id > 5200 || seen[site & 1][id].exchange(true))
    return;

  std::wstring name;
  if (const auto *text = reinterpret_cast<const wchar_t *(*)(const void *)>(native_ui_module + 0x1713DB0)(officer))
    for (std::size_t i = 0; i < 32 && text[i]; ++i)
      name += text[i] >= 0xD800 && text[i] <= 0xDFFF ? L'?' : text[i];
  log_trait(L"도시 없는 장수 건너뜀 (" + std::wstring(site & 1 ? L"1932DEE" : L"1939DA0") + L"): 장수 " +
            std::to_wstring(id) + L" " + name);
}

void install_officer_city_guard(std::uintptr_t module, std::uintptr_t read, std::uintptr_t skip_to) {
  const auto at = module + read;
  // mov rax, [rdi+20h]; movzx ecx, byte ptr [rax+8]
  constexpr std::uint8_t expected[]{0x48, 0x8B, 0x47, 0x20, 0x0F, 0xB6, 0x48, 0x08};

  std::uint8_t code[]{
      0x48, 0x8B, 0x47, 0x20,                         // mov rax, [rdi+20h]
      0x48, 0x85, 0xC0,                               // test rax, rax
      0x74, 0x12,                                     // jz skip
      0x0F, 0xB6, 0x48, 0x08,                         // movzx ecx, byte ptr [rax+8]
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] read + 8
      // skip: keep the volatile registers, call log_cityless_officer(rdi, site) on an aligned stack
      0x50, 0x51, 0x52, 0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, // push rax rcx rdx r8-r11
      0x55, 0x48, 0x89, 0xE5,                         // push rbp; mov rbp, rsp
      0x48, 0x83, 0xE4, 0xF0, 0x48, 0x83, 0xEC, 0x20, // and rsp, -16; sub rsp, 20h
      0x48, 0x89, 0xF9,                               // mov rcx, rdi
      0xBA, 0, 0, 0, 0,                               // mov edx, site
      0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0,             // mov rax, log_cityless_officer
      0xFF, 0xD0,                                     // call rax
      0x48, 0x89, 0xEC, 0x5D,                         // mov rsp, rbp; pop rbp
      0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5A, 0x59, 0x58, // pop r11-r8 rdx rcx rax
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] skip_to
  };

  const std::uint64_t back = at + 8, skip = module + skip_to;
  const std::uint32_t site = read == 0x1932DEE ? 1 : 0;
  const auto logger = reinterpret_cast<std::uint64_t>(&log_cityless_officer);
  std::memcpy(code + 19, &back, 8);
  std::memcpy(code + 54, &site, 4);
  std::memcpy(code + 60, &logger, 8);
  std::memcpy(code + sizeof(code) - 8, &skip, 8);
  const auto stub = s8::platform::windows::allocate_code_near(at, sizeof(code));

  if (!stub) {
    log_trait(L"도시 없는 장수 검사: 코드 공간을 얻지 못했습니다.");
    return;
  }

  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), sizeof(code));
  if (!patch_jump(at, expected, stub))
    log_trait(L"도시 없는 장수 검사: 연결 실패");
}

void install_officer_city_guard(std::uintptr_t module) {
  install_officer_city_guard(module, 0x1939DA0, 0x1939ECA);
  install_officer_city_guard(module, 0x1932DEE, 0x1932ECB);
}

bool set_ai_turn_order(bool enabled) {
  if (enabled && !ai_turn_ready) {
    const std::array<AiTurnStep, 4> detours{&ai_turn_step<0>, &ai_turn_step<1>, &ai_turn_step<2>, &ai_turn_step<3>};
    std::array<ui_detail::Hook, 4> made{};

    for (std::size_t site = 0; site < made.size(); ++site) {
      const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + ai_turn_sites[site]),
                                               reinterpret_cast<void *>(detours[site]));
      if (!hook)
        return false;
      made[site] = *hook;
    }

    ai_turn_hooks = made;
    // All four or none: a turn read through one and not another would name two forces.
    for (std::size_t site = 0; site < made.size(); ++site) {
      if (ui_detail::enable_hook(ai_turn_hooks[site]) == 0)
        continue;
      while (site-- > 0)
        ui_detail::disable_hook(ai_turn_hooks[site]);
      return false;
    }

    ai_turn_ready = true;
  }

  if (!enabled)
    ai_turn_cycle = {};
  ai_turn_enabled = enabled;
  return true;
}

// Resupply after a battle (item 13), our own. REA 17A6190 answers what a city asks
// its force for (food, soldiers, gold in that order); REA 14593C0 drafts in a city
// when it can draft [3ABC] or more. For three months after a computer force's city
// marched into a battle it asks for half as much again and drafts from 500.
using AiDemand = std::uint32_t (*)(void *, std::int32_t *);
using AiDraft = std::uint64_t (*)(void *, void *, void *, void *);
ui_detail::Hook ai_demand_hook{}, ai_draft_hook{};
bool ai_demand_ready = false, ai_draft_ready = false;
constexpr std::int32_t ai_resupply_draft = 500;

bool ai_resupplied(void *city) {
  void *world = ai_resupply_enabled && city ? ai_world() : nullptr;
  if (!world || !ai_alive(city) || !ai_recently_fought(world, city))
    return false;

  void *force = ai_force_of(city);
  return force && force != ai_player_force(world);
}

bool ai_is_hammer(void *city);

// The historical AI (item 16) gathers its soldiers where its wars are: a city next to
// one its ruler is at war for, is to take for an event, or counts as home (a weight of
// 300 or more) asks its force for soldiers whether or not the game would have.
constexpr int ai_staging_weight = 300;
constexpr std::int32_t ai_staging_soldiers = 60000;

bool ai_is_staging(void *city) {
  void *world = ai_history_on() && ai_alive(city) ? ai_world() : nullptr;
  void *force = world ? ai_force_of(city) : nullptr;
  if (!force || force == ai_player_force(world))
    return false;

  for (void *other : ai_neighbours(city)) {
    void *owner = other ? ai_force_of(other) : nullptr;
    if (owner && owner != force && !ai_allied(owner, force) && ai_region_weight(force, other) >= ai_staging_weight)
      return true;
  }

  return false;
}

std::uint32_t ai_planned_demand(void *city, std::int32_t *asked) {
  auto any = reinterpret_cast<AiDemand>(ai_demand_hook.original)(city, asked);
  const int original_troops = any && asked ? asked[1] : 0;
  const bool hammer = asked && ai_is_hammer(city);
  AiFrontRequest front{};

  // 반복 수송은 최초 목표를 기준으로 하되 병력은 최근 편성과 전선 목표로 다시 계산한다.
  if (asked && ai_resupply_enabled && ai_transport_enabled.load(std::memory_order_relaxed) && city) {
    auto *force = ai_force_of(city);
    auto *world = ai_world();
    if (world && force && force != ai_player_force(world)) {
      const int now = ai_month(world);
      auto *plan = ai_front_plan(city, force, now);
      if (plan && plan->repeated(now) && !ai_recently_fought(world, city)) {
        const auto request = ai_front_reinforcement(world, city, force, plan->target, now,
            std::max(0, plan->goal[1] - native_field<int>(city, 0xC4)));
        for (int k = 0; k < 3; ++k) {
          const int deficit =
              k == 1 ? request.troops : std::max(0, plan->goal[k] - native_field<int>(city, ai_stock_fields[k]));
          asked[k] = std::max(any ? asked[k] : 0, deficit);
        }

        asked[0] = std::max(asked[0], request.food);
        return asked[0] > 0 || asked[1] > 0 || asked[2] > 0;
      }

      if (!hammer)
        front = ai_front_reinforcement(world, city, force, nullptr, now, 0);
    }
  }

  // The hammer asks whether or not the game would have, as a city staging a war does: the rear cities send
  // it soldiers, food and gold for the war of attrition.
  if (asked && (hammer || ai_is_staging(city))) {
    if (!any)
      asked[0] = asked[1] = asked[2] = 0;
    asked[1] = std::max(asked[1] * 3, ai_staging_soldiers);
    // The food to march them with too: the game gives a march up without it.
    if (void *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()) {
      const std::int64_t days = native_field<std::int32_t>(settings, 0x3A68),
          unit = native_field<std::uint32_t>(settings, 0x1A80);
      const std::int64_t held = native_field<std::int32_t>(city, 0xC4) + asked[1],
          food = native_field<std::uint32_t>(city, 0xC0);
      const std::int64_t needed =
          unit > 0 ? native_field<std::int32_t>(settings, 0x3A74) + days * held / unit - food : 0;
      asked[0] = static_cast<std::int32_t>(std::max<std::int64_t>(asked[0], needed));
    }

    any = 1;
  }

  if (any && hammer) {
    for (std::size_t kind = 0; kind < 3; ++kind)
      asked[kind] *= 2;
    if (ai_resupply_enabled && ai_transport_enabled.load(std::memory_order_relaxed)) {
      auto *world = ai_world();
      auto *force = ai_force_of(city);
      const auto &focus = ai_focus[native_field<std::uint8_t>(force, 8)];
      const auto request = ai_front_reinforcement(world, city, force, focus.target, ai_month(world), asked[1]);
      asked[0] = std::max(asked[0], request.food);
      asked[1] = std::max(original_troops, request.troops);
    }

    return any;
  }

  if (any && asked && ai_resupplied(city))
    for (std::size_t kind = 0; kind < 3; ++kind)
      asked[kind] += asked[kind] / 2;
  if (front.food || front.troops) {
    if (!any)
      asked[0] = asked[1] = asked[2] = 0;
    asked[0] = std::max(asked[0], front.food);
    asked[1] = std::max(asked[1], front.troops);

    return 1;
  }

  return any;
}

// 출진 뒤의 보강은 주공·반복 수송 등 기존 요청에 중복 가산하지 않는다.
std::uint32_t ai_supply_demand(void *city, std::int32_t *asked, std::uintptr_t caller) {
  const auto any = ai_planned_demand(city, asked);
  if (!asked || !city || !ai_resupply_enabled || !ai_transport_enabled.load(std::memory_order_relaxed))
    return any;

  auto *world = ai_world();
  auto *force = ai_force_of(city);
  if (!world || !force || force == ai_player_force(world))
    return any;

  const auto recent = ai_urgent_request(world, city, force, ai_month(world));
  // 1458776에서 실제로 싣기 직전에 묻는 병력만 제한한다. 다른 도시의 일반 요청에는 적용하지 않는다.
  auto *urgent = ai_urgent_current;
  if (urgent && urgent->target == city && ai_transport_called_from(caller, 0x145877B)) {
    if (!any)
      asked[0] = asked[2] = 0;
    asked[0] = std::max(asked[0], recent.food);
    asked[1] = urgent->remaining(native_field<int>(urgent->source, 0xC4), recent.urgent);

    return asked[0] || asked[1] || asked[2];
  }

  if (!recent.food && !recent.troops)
    return any;

  if (!any)
    asked[0] = asked[1] = asked[2] = 0;
  asked[0] = std::max(asked[0], recent.food);
  asked[1] = std::max(asked[1], recent.troops);

  return 1;
}

std::uint32_t ai_demand(void *city, std::int32_t *asked) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  const auto any = ai_gold_demand(city, asked, ai_relief_demand(city, asked, ai_supply_demand(city, asked, caller)));
  return ai_transport_called_from(caller, 0x145877B) ? ai_shipment_demand(city, asked, any) : any;
}

// The hammer of its force's main effort asks for twice as much.
bool ai_is_hammer(void *city) {
  void *world = ai_focus_enabled && ai_alive(city) ? ai_world() : nullptr;
  void *force = world ? ai_force_of(city) : nullptr;
  const std::uint8_t id =
      force && force != ai_player_force(world) ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  if (id == 0 || id >= ai_focus.size())
    return false;

  const auto &focus = ai_focus[id];
  const std::int32_t since = ai_month(world) - focus.month;
  return since == 0 && focus.hammer == city;
}

std::uint64_t ai_draft(void *self, void *city, void *pool, void *extra) {
  const auto original = reinterpret_cast<AiDraft>(ai_draft_hook.original);
  const IncomeCity asked(city); // item 14 below reads it
  void *settings = ai_resupplied(city) ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)() : nullptr;
  if (!settings)
    return original(self, city, pool, extra);

  auto &least = native_field<std::int32_t>(settings, 0x3ABC);
  const std::int32_t own = least;
  least = std::min(own, ai_resupply_draft);
  const auto result = original(self, city, pool, extra);
  least = own;

  return result;
}

bool ai_ensure_relief_choice_hook();

bool set_ai_resupply(bool enabled) {
  if (enabled && !ai_ensure_hook(ai_auto_result_ready, ai_auto_result_hook, 0x13A1770, &ai_auto_result))
    return false;
  if (enabled &&
      (!ai_ensure_march_hook() || !ai_ensure_hook(ai_score_ready, ai_score_hook, 0x17A5130, &ai_target_score) ||
                  !ai_ensure_hook(ai_demand_ready, ai_demand_hook, 0x17A6190, &ai_demand) ||
                  !ai_ensure_hook(ai_draft_ready, ai_draft_hook, 0x14593C0, &ai_draft) ||
                  !ai_ensure_relief_choice_hook()))
    return false;

  const bool applied = set_ai_assessment(enabled);
  if (!enabled && ai_resupply_enabled) {
    ai_urgent_supply = {};
    ai_routes = {};
    ai_front_plans = {};
    ai_front_history.fill({});
  }

  ai_resupply_enabled = enabled && applied;
  return applied;
}

// Income by office (item 14), our own. REA 17B95B0 answers "is this the player's
// force", and the income of a city (food 17A71B0 at 17A728B, gold 17A74B0 at
// 17A7577, soldiers 17AF140 at 17AF1B3), its draft (14593C0 at 1459410) and a
// force's whole income (17A6F71, 179539B) ask it to choose the player's rates.
// The three income functions already carry the income hooks (income_services.inl),
// which note the city asked about. A
// player who is not the ruler does not run the whole force, so at those six places
// the answer is yes only for what the player's office covers: the ruler's force,
// the commander's district, the governor's own city. A whole force's income goes by the
// office over the city the ruler is in.
using AiPlayerForce = bool (*)(void *);
ui_detail::Hook ai_player_force_hook{};
bool ai_player_force_ready = false, ai_income_enabled = false;

bool ai_is_player_force(void *force) {
  const bool mine = reinterpret_cast<AiPlayerForce>(ai_player_force_hook.original)(force);
  if (!mine || !ai_income_enabled)
    return mine;

  const std::uintptr_t back = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  void *world = ai_world();
  void *player = world ? native_field<void *>(world, 0xE0) : nullptr;
  void *ruler = native_field<void *>(force, 0xC0);
  if (!ai_alive(player) || ruler == player)
    return mine;

  // 세력 전체 수입 두 자리는 군주가 있는 도시를 기준으로 본다.
  const bool whole = back == 0x17A6F76 || back == 0x17953A0;
  if (!whole && back != 0x17A7290 && back != 0x17A757C && back != 0x17AF1B8 && back != 0x1459415)
    return mine;

  void *city = !whole ? income_city : ai_alive(ruler) ? native_field<void *>(ruler, 0x20) : nullptr;
  if (!ai_alive(city))
    return !whole && mine;

  void *role = native_field<void *>(player, 0x10), *district = native_field<void *>(city, 0x90);
  const int office = role ? native_field<std::uint8_t>(role, 8) : 0;
  return office == 3 ? native_field<void *>(city, 0x98) == player
                     : office == 2 && ai_alive(district) && native_field<void *>(district, 0x20) == player;
}

bool set_ai_income(bool enabled) {
  if (enabled && (!ai_ensure_hook(ai_draft_ready, ai_draft_hook, 0x14593C0, &ai_draft) ||
                  !ai_ensure_hook(ai_player_force_ready, ai_player_force_hook, 0x17B95B0, &ai_is_player_force)))
    return false;
  ai_income_enabled = enabled;
  return true;
}

// The romance condition "the officer belongs to the ruler's force" (order 625), REA
// 1B6D9A0 (words: 625, negated, officer, ruler). Event 592 sends Chen Deng (683) off
// with Liu Bei (952) when Lu Bu takes Xiapi, and 598 then waits forever for him to
// be Lu Bu's (987). With the historical AI on, Chen Deng under Liu Bei counts.
using AiEventMember = int (*)(std::int32_t *);
ui_detail::Hook ai_event_member_hook{};
bool ai_event_member_ready = false;

int ai_event_member(std::int32_t *words) {
  const auto original = reinterpret_cast<AiEventMember>(ai_event_member_hook.original);
  const int held = original(words);
  if (held || !ai_decision_items[5] || words[2] != 683 || words[3] != 987)
    return held;

  std::int32_t other[5] = {words[0], words[1], 683, 952, words[4]};
  return original(other);
}

// Support from the cities two steps away, our own. REA 1461E40 gathers the cities a
// battle's support may come from: with its ninth argument 0 only the neighbours of
// the battle's city (17B6070, returning to 1461FE8), otherwise every city within
// settings+0x1288 steps (17A4910 (out, city, steps)). The AI's battles pass 0, so a
// front city that does not touch the target sends nothing. With the main effort or
// the historical AI on, the neighbour list becomes the cities within two steps.
using AiSupportCities = std::uintptr_t (*)(void *, void *, void *, void *, void *, void *, void *, std::uint32_t,
                                           std::uint32_t, void *, std::int32_t *);
// 17B6070 (out, force or null, something or null, city, flag): the second and third are pointers (17A3AFC passes
// two; 1461FD9 passes none). Taken as 32-bit numbers they reached the game cut short and it read a bad address.
using AiNeighbours = std::uintptr_t (*)(void *, void *, void *, void *, std::uint8_t);
ui_detail::Hook ai_support_cities_hook{}, ai_step_cities_hook{};
bool ai_support_cities_ready = false, ai_step_cities_ready = false;
thread_local bool ai_support_wide = false, ai_support_none = false;
thread_local void *ai_support_force = nullptr; // the side the cities are gathered for
thread_local void *ai_support_far = nullptr;   // the far city put among them, kept until the choice returns
thread_local bool ai_support_traced = false;   // a wide gathering ran inside the choice now running
constexpr std::uint32_t ai_support_steps = 2;

// One item more at the end of a game list, the way 17A4910 adds one (17A4EEC..17A4F10): its slot comes from 11050
// (pool, handle's number or 0x14000, 1), under the pool's lock when the game runs it locked.
void ai_list_add(void *list, void *item) {
  const bool locked = *reinterpret_cast<std::int32_t *>(native_ui_module + 0x2E9A6EC) != 0;
  auto *const lock = reinterpret_cast<void *>(native_ui_module + 0x2E9A720);
  if (locked)
    (*reinterpret_cast<void (**)(void *)>(native_ui_module + 0x1FC2610))(lock);
  auto *const handle = native_field<std::uint32_t *>(list, 8);
  auto **const slot = reinterpret_cast<void **(*)(void *, std::uint32_t, std::uint8_t)>(native_ui_module + 0x11050)(
      reinterpret_cast<void *>(native_ui_module + 0x34C8620), handle ? *handle : 0x14000u, 1);
  if (slot)
    *slot = item;
  if (locked)
    (*reinterpret_cast<void (**)(void *)>(native_ui_module + 0x1FC2618))(lock);
}

// The checks 1461E40 puts a gathered city through (1462813..1462882) that a far city may fail: the city's soldiers
// against settings + 468 (+ 404 when ranged), its governor (+ 98), a free officer (170FB20 then 123A00).
std::wstring ai_support_drop(void *city) {
  auto *const settings = static_cast<std::byte *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)());
  const auto least = native_field<std::uint32_t>(settings, 0x468);
  const auto soldiers = native_field<std::uint32_t>(city, 0xC4);
  int officers = 0;
  ai_officers(city, [&](void *officer) { officers += ai_alive(officer) ? 1 : 0; });

  return L"병사 " + std::to_wstring(soldiers) + L"/최소 " + std::to_wstring(least) + L" 태수 " +
         (ai_alive(native_field<void *>(city, 0x98)) ? L"있음" : L"없음") + L" 장수 " + std::to_wstring(officers);
}

// 전역 출진(march_services.inl)을 실행하는 동안 켠다. 전역 원군은 싸우는 도시 가까이에서만 나오게, 먼 도시를
// 얹고 거리를 넓히는 원군 확장을 하지 않는다.
bool march_campaign_running = false;

std::uintptr_t ai_support_cities(void *a, void *b, void *c, void *d, void *city, void *force, void *g, std::uint32_t h,
                                 std::uint32_t ranged, void *j, std::int32_t *count) {
  const auto original = reinterpret_cast<AiSupportCities>(ai_support_cities_hook.original);
  // The taker of a city a probe took (ai_reclaims) sends it no support: the gathering is
  // left out, as the game itself leaves it out with a reach of 0 (1461FC0).
  const std::uint8_t battle = ai_alive(city) ? native_field<std::uint8_t>(city, 8) : std::uint8_t{};
  const std::uint8_t side = ai_alive(force) ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  const bool thin = std::ranges::any_of(ai_reclaims, [&](const AiReclaim &each) {
    return each.city == battle && each.taker == side;
  });
  ai_support_wide = !ranged && !thin && !march_campaign_running && ai_alive(city) && ai_wide_relief_enabled(force);
  ai_support_none = !ranged && thin;

  const bool wide = ai_support_wide;
  ai_support_force = wide ? force : nullptr;
  const std::uintptr_t result = original(a, b, c, d, city, force, g, h, ranged, j, count);
  ai_support_wide = ai_support_none = false;
  ai_support_force = nullptr;
  if (thin)
    log_trait(L"인공지능 원군 없음 도시 " + std::to_wstring(battle) + L" 세력 " + std::to_wstring(side));

  if (wide) {
    // What the game kept of the gathered cities: the list in its first argument (1462A04..1462A18 adds to it).
    std::wstring kept;
    bool far_kept = false;
    ai_list_items(a, [&](void *each) {
      if (!ai_alive(each))
        return;
      kept += L" " + std::to_wstring(native_field<std::uint8_t>(each, 8));
      far_kept = far_kept || each == ai_support_far;
    });
    std::wstring far_note;
    if (ai_alive(ai_support_far))
      far_note = L" 먼 도시 " + std::to_wstring(native_field<std::uint8_t>(ai_support_far, 8)) +
                 (far_kept ? std::wstring(L" 남음") : L" 빠짐 " + ai_support_drop(ai_support_far));
    log_trait(L"인공지능 원군 범위 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L" 거른 뒤" +
              (kept.empty() ? std::wstring(L" 없음") : kept) + far_note);
    ai_support_traced = true;
  }

  return result;
}

std::uintptr_t ai_step_cities(void *out, void *b, void *c, void *city, std::uint8_t e) {
  if (ai_support_none && reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x1461FE8) {
    ai_support_none = false;
    return reinterpret_cast<std::uintptr_t>(out);
  }

  if (ai_support_wide && reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x1461FE8) {
    ai_support_wide = false;
    const auto result =
        reinterpret_cast<std::uintptr_t (*)(void *, void *, std::uint32_t)>(native_ui_module + 0x17A4910)(
        out, city, ai_support_steps);
    // One city more, from anywhere in the force (ai_far_support).
    if (void *far_city = ai_far_support(ai_support_force, ai_support_range(city, true), city)) {
      ai_list_add(out, far_city);
      ai_support_far = far_city;
      log_trait(L"인공지능 원군 전역 후보 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L" 세력 " +
                std::to_wstring(native_field<std::uint8_t>(ai_support_force, 8)) + L" 먼 도시 " +
                std::to_wstring(native_field<std::uint8_t>(far_city, 8)));
    }

    return result;
  }

  return reinterpret_cast<AiNeighbours>(ai_step_cities_hook.original)(out, b, c, city, e);
}

// The choice of support. REA 145DCC0 (out, b, c, battle city, e, f, g, h, i): it gathers the cities (1461E40),
// ranks their governors by their city's strength (17A3CF0) and puts up to two in `out` (20 when ranged), an
// allied one costing gold (194CCE0) the battle's city must have (+ BC). Nine arguments, all passed on as they came.
#include "ai_relief_services.inl"

using AiReliefChoice =
    std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, void *, std::uintptr_t, std::uintptr_t,
                                          std::uintptr_t, std::uintptr_t, std::uintptr_t);
ui_detail::Hook ai_relief_choice_hook{};
bool ai_relief_choice_ready = false;

std::uintptr_t ai_relief_choice(void *out, std::uintptr_t b, std::uintptr_t c, void *city, std::uintptr_t e,
                                std::uintptr_t f, std::uintptr_t g, std::uintptr_t h, std::uintptr_t i) {
  void *const outer_far = std::exchange(ai_support_far, nullptr);
  const bool outer_traced = std::exchange(ai_support_traced, false);
  void *const outer_budget = std::exchange(ai_relief_budget_city,
      !static_cast<std::uint32_t>(h) && !static_cast<std::uint32_t>(i) &&
      (ai_focus_enabled || ai_decision_items[5]) && ai_alive(city) ? city : nullptr);
  const auto result = reinterpret_cast<AiReliefChoice>(ai_relief_choice_hook.original)(out, b, c, city, e, f, g, h, i);
  ai_relief_budget_city = outer_budget;
  if (ai_resupply_enabled && reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x194A9F5)
    ai_note_relief(out, city);

  if (ai_support_traced) {
    std::wstring chosen;
    bool far_chosen = false;
    ai_list_items(out, [&](void *governor) {
      void *from = ai_alive(governor) ? native_field<void *>(governor, 0x20) : nullptr;
      if (!ai_alive(from))
        return;

      chosen += L" " + std::to_wstring(native_field<std::uint8_t>(from, 8));
      far_chosen = far_chosen || from == ai_support_far;
    });
    log_trait(L"인공지능 원군 고름 도시 " + std::to_wstring(ai_alive(city) ? native_field<std::uint8_t>(city, 8) : 0) +
              L" →" + (chosen.empty() ? std::wstring(L" 없음") : chosen) +
              (ai_alive(ai_support_far) ? (far_chosen ? L" 먼 도시 뽑힘" : L" 먼 도시 안 뽑힘") : L""));
  }

  ai_support_far = outer_far;
  ai_support_traced = outer_traced;
  return result;
}

bool ai_ensure_relief_choice_hook() {
  return ai_ensure_hook(ai_relief_choice_ready, ai_relief_choice_hook, 0x145DCC0, &ai_relief_choice);
}

bool ai_ensure_support_hooks() {
  return ai_ensure_hook(ai_step_cities_ready, ai_step_cities_hook, 0x17B6070, &ai_step_cities) &&
         ai_ensure_hook(ai_support_cities_ready, ai_support_cities_hook, 0x1461E40, &ai_support_cities) &&
         ai_ensure_relief_choice_hook() &&
         ai_ensure_relief_budget_hook();
}

// No AI force surrenders to another AI force. REA 19525C0 (officer, officer of the
// one side, officer of the other, flag) merges a force into another once a call to
// surrender has succeeded: the AI's comes from 18D72FA, the player's turning point
// (MinorForcesMergePoint) from 1312332. Each officer's force is at +0x18. With the
// historical AI on it does nothing unless the player's force is one of the three.
using AiSurrender = std::uintptr_t (*)(void *, void *, void *, std::uintptr_t);
ui_detail::Hook ai_surrender_hook{};
bool ai_surrender_ready = false;

std::uintptr_t ai_surrender(void *actor, void *one, void *other, std::uintptr_t flag) {
  // Not after the historical AI has let go (ai_history_on).
  void *world = ai_history_on() ? ai_world() : nullptr;
  void *mine = world ? ai_player_force(world) : nullptr;
  const auto force = [](void *officer) { return ai_alive(officer) ? native_field<void *>(officer, 0x18) : nullptr; };
  const auto number = [](void *officer) { return ai_alive(officer) ? native_field<std::uint16_t>(officer, 8) : 0; };

  if (world && (!mine || (force(actor) != mine && force(one) != mine && force(other) != mine))) {
    log_trait(L"인공지능 항복 막음 무장 " + std::to_wstring(number(actor)) + L" "
        + std::to_wstring(number(one)) + L" " +
              std::to_wstring(number(other)) + ai_date(world));
    return 0;
  }

  return reinterpret_cast<AiSurrender>(ai_surrender_hook.original)(actor, one, other, flag);
}

#include "battle_ai_services.inl"
#include "ai_governor_services.inl"
#include "ai_wandering_services.inl"

// 저장·시나리오 교체의 원본 처리가 끝난 게임 호출 경계에서만 비운다.
// 지역·사건 정의와 사용자가 선택한 정책은 설정이므로 유지한다.
void reset_ai_runtime() {
  std::scoped_lock lock(ai_war_policy_mutex, ai_region_mutex);
  ai_city_progress = {};
  ai_force_progress = {};
  ai_pending_battle = {};
  ai_turn_cycle = {};
  for (auto &records : ai_defeats)
    records.fill({});
  for (auto &records : ai_long_defeats)
    records.fill({});
  for (auto &records : ai_risks)
    records.fill({});
  reset_ai_staff_runtime();
  ai_city_fought = {};
  ai_region_open_of = {};
  ai_event_due = {};
  ai_history_month = -1;
  ai_history_released = false;
  ai_event_guard = {};
  ai_focus = {};
  ai_press_until = {};
  ai_spearhead = {};
  ai_probes = {};
  ai_reclaims.clear();
  ai_posted_month = {};
  ai_recent_postings.clear();
  ai_vacant_noted = {};
  reset_ai_battle_runtime();
  reset_ai_free_runtime();
  reset_ai_transport_runtime();
  if (!game::reset_ai_war_history(ai_war_policy))
    log_trait(L"인공지능 권고 기록 초기화 실패");
  ai_runtime_world = ai_world();
}

// Items: 1..4 and 10 change the game's bytes (ai_war_policy), the rest are hooks.
// 1 march decisions, 2 honor and surrender, 3 peaceful rulers, 4 two-tigers check,
// 5 stalled forces, 6 weak points, 7 city work, 8 army to fit the food, 9 support,
// 10 a governor carries, 11 turn order, 12 repeated defeats, 13 resupply after a
// battle, 14 income by office, 15 main effort, 16 historical regions.
// 17 수비측 자동 부대의 전체 시야, 18 전장 역할과 목표 판단, 19 원군 즉시 행동, 20 수비 원군 배치.
game::NativePatchGroup ai_event_attack_patches{};

bool set_ai_event_attack(bool enabled) {
  auto &group = ai_event_attack_patches;
  if (!group.count) {
    if (!enabled)
      return true;

    // Keep both 132DBA0 predicates and the separate rival reduction untouched. Only the threshold's
    // reduction goes from 50 to 25; the 50 added to the chance ([3B64] at 145B6E9) stays.
    game::NativePatchGroup threshold{};
    if (!game::append_native_patch(threshold, native_ui_module + 0x145B219,
            game::native_hex("660F6E80703A00000F5BC0"), game::native_hex("31C0B019660F6EC00F5BC0")))
      return false;

    group = std::move(threshold);
  }

  return game::set_native_patch_group(group, enabled);
}

std::int64_t set_ai_policy(std::uint64_t item, std::int64_t enabled) {
  if (item < 1 || item > 37 || (enabled != 0 && enabled != 1))
    return static_cast<int>(Status::InvalidApi);

  std::lock_guard lock(ai_war_policy_mutex);
  const bool on = enabled != 0;

  // 240685+5CD4. 설정이 바뀌기 전에 잰 당월 보조 기록은 쓰지 않는다.
  static std::uint64_t chosen = 0;
  if (const auto bit = std::uint64_t{1} << item; ((chosen & bit) != 0) != on) {
    chosen ^= bit;
    for (auto &history : ai_front_history)
      history.credit = {};
  }

  if (item >= 5 && item != 10) {
    bool done = false;
    switch (item) {
    case 5: done = set_ai_decision_item(0, on); break;
    case 6: done = set_ai_decision_item(1, on); break;
    case 7: done = set_ai_city_work(on); break;
    case 8:
      done = (!on ||
          (ai_ensure_march_hook() &&
            ai_ensure_hook(ai_formation_ready, ai_formation_hook, 0x1462CC0, &ai_formation))) &&
             set_ai_formation_equipment(on);
      if (done || !on)
        ai_formation_enabled = on;
      break;

    case 9: done = set_ai_decision_item(2, on); break;
    case 11: done = set_ai_turn_order(on); break;
    case 12:
      done = set_ai_free_retry(on) && set_ai_decision_item(3, on);
      if (!done && on)
        set_ai_free_retry(false);
      break;
    case 13: done = set_ai_resupply(on); break;
    case 15:
      // Rides on the decision hooks (made by any decision item), the march hook, the demand hook
      // and the two posting hooks.
      done = set_ai_decision_item(4, on) &&
             (!on || (ai_ensure_march_hook() &&
               ai_ensure_hook(ai_demand_ready, ai_demand_hook, 0x17A6190, &ai_demand) &&
                      ai_ensure_hook(ai_formation_ready, ai_formation_hook, 0x1462CC0, &ai_formation) &&
                      ai_ensure_hook(ai_posting_ready, ai_posting_hook, 0x1451550, &ai_posting) &&
                      ai_ensure_hook(ai_post_ready, ai_post_hook, 0x144F0A0, &ai_post) && ai_ensure_support_hooks()));
      if (done) {
        if (!on && ai_focus_enabled) {
          ai_urgent_supply = {};
          ai_front_plans = {};
          ai_front_history.fill({});
        }

        ai_focus_enabled = on;
      }

      break;

    case 16:
      done = set_ai_decision_item(5, on) &&
             (!on || (ai_ensure_hook(ai_event_member_ready, ai_event_member_hook, 0x1B6D9A0, &ai_event_member) &&
                      ai_ensure_hook(ai_surrender_ready, ai_surrender_hook, 0x19525C0, &ai_surrender) &&
                      ai_ensure_support_hooks()));
      break;

    case 17: done = set_ai_battle_sight(on); break;
    case 18: done = set_ai_battle_tactics(on); break;
    case 19: done = set_ai_battle_arrival(on); break;
    case 20: done = set_ai_battle_placement(on); break;
    case 21: done = set_ai_governor_employ(on); break;
    case 22: done = set_ai_governor_schemes(on); break;
    case 23:
      // 게임 원래 배치도 담당자를 데려가지 않도록 배치 시작과 이동 검사를 함께 건다.
      done = (!on || (ai_ensure_hook(ai_posting_ready, ai_posting_hook, 0x1451550, &ai_posting) &&
                      ai_ensure_posting_patches())) &&
             set_ai_transport(on);
      break;

    case 28: done = set_ai_wandering(on); break;
    case 25:
      ai_battle_outposts_enabled = on;
      done = true;
      break;
    case 26:
      ai_front_retreat_enabled = on;
      done = true;
      break;
    case 27:
      ai_retreat_wounded_enabled = on;
      done = true;
      break;
    case 29: done = set_ai_event_attack(on); break;
    case 30:
      ai_turn_reverse = on;
      done = true;
      break;
    case 31:
      if (ai_strong_relief != on) {
        ai_urgent_supply = {};
        ai_strong_relief = on;
        ai_front_history.fill({});
      }

      done = true;
      break;

    case 32:
      ai_weighted_assault = on;
      done = true;
      break;
    case 33:
      // 후보 하한과 재시도는 출진 판단 훅과 점수 훅 위에서 돈다. 두 훅은 항목이 꺼져도 남아 원작 값을 돌려준다.
      done = (!on || (ai_ensure_decision_hooks() && ai_ensure_march_hook() &&
                      ai_ensure_hook(ai_score_ready, ai_score_hook, 0x17A5130, &ai_target_score))) &&
             set_ai_measured_march(on);
      break;

    case 34:
      done = (!on || ai_ensure_hook(ai_formation_ready, ai_formation_hook, 0x1462CC0, &ai_formation)) &&
             set_ai_private_selection(on);
      break;
    case 35: done = set_ai_staff_guard(on); break;
    case 36:
      done = (!on ||
          (ai_ensure_hook(ai_demand_ready, ai_demand_hook, 0x17A6190, &ai_demand) && ai_ensure_surplus_hook())) &&
             set_ai_gold_supply(on);
      break;
    case 37: done = set_ai_free_moves(on); break;
    case 24:
      done = !on || ai_ensure_support_hooks();
      if (done)
        ai_wide_relief_override = on;
      break;
    default: done = set_ai_income(on); break;
    }

    if (item == 8 || item == 13 || item == 21 || item == 22 || item == 28 || item == 29 || item == 33 || item == 34 ||
        item == 35 || item == 37) {
      const auto &group = item == 35 ? ai_rear_staff_patch : item == 33 ? ai_measured_patches : item == 34
          ? ai_selection_patches : item == 37 ? ai_free_move_patches
                         : item == 13 ? ai_assessment_patch : item == 29 ? ai_event_attack_patches : item == 28
                         ? ai_wandering_patches : item == 8 ? ai_formation_equipment_patches
                         : item == 21 ? ai_governor_employ_patches : ai_governor_schemes_patches;
      if (!done && on && group.last_result == platform::windows::CodePatchResult::Busy)
        ai_policy_pending |= std::uint64_t{1} << item;
      if (done || !on)
        ai_policy_pending &= ~(std::uint64_t{1} << item);
      if (done || on)
        ai_policy_restore_pending &= ~(std::uint64_t{1} << item);
      else if (group.applied || group.uncertain)
        ai_policy_restore_pending |= std::uint64_t{1} << item;
    }

    // 설정을 다시 적용할 때마다 같은 실패가 수백 줄 쌓였다(이슈 26·27). 성공할 때까지 항목당 한 번만 남긴다.
    static std::uint64_t failure_logged = 0;
    if (done)
      failure_logged &= ~(std::uint64_t{1} << item);
    else if (!(failure_logged & (std::uint64_t{1} << item))) {
      failure_logged |= std::uint64_t{1} << item;
      log_trait(L"인공지능 판단 훅 실패 " + std::to_wstring(item));
    }

    return done ? 1 : 0;
  }

  const auto war_item = item == 10 ? game::AiWarItem::GovernorCarries : static_cast<game::AiWarItem>(item);
  const bool done = game::set_ai_war_policy(ai_war_policy, native_ui_module, war_item, on);
  const auto &group = item == 1   ? ai_war_policy.decisions
                        : item == 2 ? ai_war_policy.surrender
                        : item == 3 ? ai_war_policy.rulers
                        : item == 4 ? ai_war_policy.rivalry
                                    : ai_war_policy.governor;

  // 판단 훅 항목처럼 같은 사유는 성공하거나 사유가 바뀔 때까지 항목당 한 번만 남긴다. 바이트가 다른 자리에서
  // 설정을 다시 적용할 때마다 같은 줄이 수백 번 쌓였다(12-11 제보 로그).
  static std::array<int, 23> war_failure_logged{};
  if (done)
    war_failure_logged[item] = 0;
  else if (const int reason = static_cast<int>(group.last_result) + 1; war_failure_logged[item] != reason) {
    war_failure_logged[item] = reason;
    if (on && group.last_result == platform::windows::CodePatchResult::ExpectedBytesMismatch)
      log_trait(L"인공지능 항목 " + std::to_wstring(item) + L": 다른 모드(통합치트 등)가 먼저 고친 자리라 맡김");
    else
      log_trait(L"인공지능 항목 " + std::to_wstring(item) + (enabled ? L" 켜기" : L" 끄기") + L" 실패 " +
                std::to_wstring(static_cast<int>(group.last_result)));
  }
  if (!done) {
    if (on && group.last_result == platform::windows::CodePatchResult::Busy)
      ai_policy_pending |= std::uint64_t{1} << item;
  }
  if (done || !on)
    ai_policy_pending &= ~(std::uint64_t{1} << item);
  if (done || on)
    ai_policy_restore_pending &= ~(std::uint64_t{1} << item);
  else if (group.applied || group.uncertain)
    ai_policy_restore_pending |= std::uint64_t{1} << item;

  return done ? 1 : 0;
}

void ai_retry_policies() {
  retry_ai_battle_arrival();
  if (!(ai_policy_pending.load() | ai_policy_restore_pending.load()))
    return;

  std::lock_guard lock(ai_war_policy_mutex);
  // Why a retry failed, logged once for each new reason (the retry runs at every city's decision).
  static std::array<int, 40> last_failure{};

  for (std::uint32_t item : {1u, 2u, 3u, 4u, 8u, 10u, 13u, 21u, 22u, 28u, 29u, 33u, 34u, 35u, 37u}) {
    if (!((ai_policy_pending.load() | ai_policy_restore_pending.load()) & (std::uint64_t{1} << item)))
      continue;

    const bool enabled = (ai_policy_pending & (std::uint64_t{1} << item)) != 0;
    const auto war_item = item == 10 ? game::AiWarItem::GovernorCarries : static_cast<game::AiWarItem>(item);
    const bool done = item == 8 ? set_ai_formation_equipment(enabled)
                    : item == 13 ? set_ai_resupply(enabled)
                    : item == 21 ? set_ai_governor_employ(enabled)
                    : item == 22 ? set_ai_governor_schemes(enabled)
                    : item == 28 ? set_ai_wandering(enabled)
                    : item == 29 ? set_ai_event_attack(enabled)
                    : item == 33 ? set_ai_measured_march(enabled)
                    : item == 34 ? set_ai_private_selection(enabled)
                    : item == 35 ? set_ai_staff_guard(enabled)
                    : item == 37 ? set_ai_free_moves(enabled)
                                 : game::set_ai_war_policy(ai_war_policy, native_ui_module, war_item, enabled);
    if (!done) {
      const auto &group = item == 1   ? ai_war_policy.decisions
                          : item == 2 ? ai_war_policy.surrender
                          : item == 3 ? ai_war_policy.rulers
                          : item == 4 ? ai_war_policy.rivalry
                          : item == 8 ? ai_formation_equipment_patches
                          : item == 13 ? ai_assessment_patch
                          : item == 21 ? ai_governor_employ_patches
                          : item == 22 ? ai_governor_schemes_patches
                          : item == 28 ? ai_wandering_patches
                          : item == 29 ? ai_event_attack_patches
                          : item == 33 ? ai_measured_patches
                          : item == 34 ? ai_selection_patches
                          : item == 35 ? ai_rear_staff_patch
                          : item == 37 ? ai_free_move_patches
                                      : ai_war_policy.governor;
      const int reason = static_cast<int>(group.last_result);
      if (std::exchange(last_failure[item], reason) != reason)
        log_trait(L"인공지능 항목 " + std::to_wstring(item) +
                  (enabled ? L" 다시 켜기 실패 " : L" 복원 재시도 실패 ") + std::to_wstring(reason));
      continue;
    }

    last_failure[item] = 0;
    if (item == 8)
      ai_formation_enabled = enabled;
    ai_policy_pending &= ~(std::uint64_t{1} << item);
    ai_policy_restore_pending &= ~(std::uint64_t{1} << item);
    log_trait(L"인공지능 항목 " + std::to_wstring(item) + (enabled ? L" 다시 켬" : L" 원본 복원"));
  }
}

// The game's AI reads its thresholds from the settings object (0x685840 returns it).
// REA 145A6B0, the march attempt: attack power / estimated defense * 100 at or over
// 100 + [3A38] marches; from 100 + [3A40] it marches on a roll under [3A3C]; the
// city must hold [3A74] + soldiers * [3A68] / [1A80] food first.
// REA 145B440, the attack attempt: nothing before month [3A64] of the scenario;
// then a roll under [3A4C] + [3A50] * the force's activity, plus [3B64] while an
// event runs. REA 145BA10, vacant cities: activity at least [3A58], a roll under
// [3A5C] * activity. REA 1451550, officer moves: front cities are filled to
// [39FC], [3A04], [3A0C] officers in three passes. REA 17A6430, what a rear city
// gives away: it keeps capacity * [31B4] / [31B8] of food and * [31BC] / [31C0]
// of soldiers, and [31B0] gold. REA 1453DB0: a roaming force moves its base on a
// roll under [3A8C] + 2 * [24CC].
// REA 17A5750, a force's activity: its character plus [2E5C..2E68] by the game's
// own AI stance option (0..3). REA 145A6B0: a march needs more officers than
// [3A2C]/[3A30]/[3A34]/[3A48] percent by that option. REA 144BAC0: a target whose
// strength * [3900] is under the attacker's scores as easy prey.
// REA 1456160, 1455A30, 1455360, 1457B80, 1456ED0: the five schemes against a
// neighbouring city (commands 0A..0E; sabotage and incite are two of them). A free
// officer runs one on a roll under base + step * activity, plus the (negative)
// third value when the city is not the player's own. REA 14593C0: a city drafts only when it can draft
// [3ABC] or more. REA 17A6190: a front city asks for soldiers up to capacity *
// [31A0] / [31A4].
// REA 134F840, battle turn end: from turn [1894] a defender's outpost with no enemy
// near sends its units back to guard the base. REA 1350950: a guarded building on
// alert answers enemies within [17D8] tiles.
struct AiParameter {
  std::uint32_t offset;
  std::int32_t low, high;
};

constexpr std::array<AiParameter, 40> ai_parameters{{
    {0x3A38, 0, 100},    // 1 sure-march margin, percent over even
    {0x3A3C, 0, 100},    // 2 roll for a narrow lead, percent
    {0x3A40, 0, 100},    // 3 narrow-lead margin, percent over even
    {0x3A68, 0, 90},     // 4 food days a march must have
    {0x3A74, 0, 100000}, // 5 food kept back
    {0x3A70, 0, 100},    // 6 margin taken off against a rival or during an event
    {0x1894, 1, 9999},   // 7 battle: turn the defender's outposts start to fall back
    {0x17D8, 3, 30},     // 8 battle: alert reach of a guarded building, tiles
    {0x3A64, 0, 120},    // 9 months of the scenario with no attack
    {0x3A4C, 0, 100},    // 10 attack roll base, percent
    {0x3A58, 0, 10},     // 11 activity a force needs to take a vacant city
    {0x3A5C, 0, 100},    // 12 vacant city roll per activity point, percent
    {0x39FC, 1, 30},     // 13 front city officers, first pass
    {0x3A04, 1, 30},     // 14 front city officers, second pass
    {0x3A0C, 1, 30},     // 15 front city officers, third pass
    {0x31B4, 0, 10},     // 16 rear city food kept, tenths of capacity
    {0x31BC, 0, 10},     // 17 rear city soldiers kept, tenths of capacity
    {0x31B0, 0, 100000}, // 18 rear city gold kept
    {0x3A8C, 0, 100},    // 19 roaming force base move roll, percent
    {0x3B64, 0, 100},    // 20 attack roll added while an event runs, percent
    {0x2E5C, 0, 5},      // 21 activity at stance 0
    {0x2E60, 0, 5},      // 22 activity at stance 1
    {0x3A2C, 0, 100},    // 23 officers a march needs at stance 0, percent
    {0x3A30, 0, 100},    // 24 officers a march needs at stance 1, percent
    {0x3900, 1, 20},     // 25 easy prey factor
    {0x3AD0, 0, 100},    // 26 scheme 0B roll base
    {0x3AE0, 0, 100},    // 27 scheme 0E roll base
    {0x3AEC, 0, 100},    // 28 scheme 0D roll base
    {0x3AFC, 0, 100},    // 29 scheme 0A roll base
    {0x3B10, 0, 100},    // 30 scheme 0C roll base
    {0x3AD8, -100, 0},   // 31 scheme 0B penalty
    {0x3AE8, -100, 0},   // 32 scheme 0E penalty
    {0x3AF4, -100, 0},   // 33 scheme 0D penalty
    {0x3B04, -100, 0},   // 34 scheme 0A penalty
    {0x3B18, -100, 0},   // 35 scheme 0C penalty
    {0x3ABC, 100, 100000}, // 36 fewest soldiers worth a draft
    {0x31A0, 1, 50},     // 37 front city soldier demand, tenths of capacity
    {0x38E0, 0, 120},    // 38 REA 1464AC0: months before any march at stance 0
    {0x38E4, 0, 120},    // 39 the same at stance 1
    {0x38E8, 0, 120},    // 40 the same at stance 2
}};

std::array<std::optional<std::int32_t>, ai_parameters.size()> ai_parameter_originals{};
constexpr std::int64_t ai_parameter_restore = -1000000; // argument: put the game's value back
constexpr std::int64_t ai_parameter_answer = 0x100000000; // added to the answer, so it is never a Status

std::int64_t set_ai_parameter(std::uint64_t index, std::int64_t value) {
  if (index >= 42 && index <= 46) {
    const AiFrontSupply defaults;
    static constexpr int AiFrontSupply::*members[] = {
      &AiFrontSupply::rate, &AiFrontSupply::reserve,
        &AiFrontSupply::days, &AiFrontSupply::limited, &AiFrontSupply::assistance
    };

    static constexpr int minimum[] = {1, 0, 15, 0, 0}, maximum[] = {100, 99, 365, 1, 100};
    const auto slot = index - 42;
    const auto member = members[slot];
    if (value == ai_parameter_restore)
      value = defaults.*member;
    if (value < minimum[slot] || value > maximum[slot] || (index == 46 && value != 0 && value != 100))
      return static_cast<int>(Status::InvalidApi);

    std::lock_guard lock(ai_war_policy_mutex);
    if (ai_front_supply.*member != value) {
      ai_urgent_supply = {};
      ai_front_supply.*member = static_cast<int>(value);
      ai_front_history.fill({});
      ai_front_plans = {};
    }

    return ai_parameter_answer + defaults.*member;
  }

  if (index == 41) {
    if (value == ai_parameter_restore)
      value = 0;
    if (value < 0 || value > 3)
      return static_cast<int>(Status::InvalidApi);

    std::lock_guard lock(ai_war_policy_mutex);
    ai_stall_scope = static_cast<AiStallScope>(value);
    return ai_parameter_answer;
  }

  if (index < 1 || index > ai_parameters.size())
    return static_cast<int>(Status::InvalidApi);

  const auto &parameter = ai_parameters[index - 1];
  const bool restore = value == ai_parameter_restore;
  if (!restore && (value < parameter.low || value > parameter.high))
    return static_cast<int>(Status::InvalidApi);

  std::lock_guard lock(ai_war_policy_mutex);
  void *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();

  // The game fills the object from its data on start; a zero food reserve means
  // it has not yet, and a value kept now would not be the game's.
  if (!settings || (ai_parameter_originals == decltype(ai_parameter_originals){} &&
                    native_field<std::int32_t>(settings, 0x3A74) == 0))
    return static_cast<int>(Status::RuntimeUnavailable);

  auto &field = native_field<std::int32_t>(settings, parameter.offset);
  auto &original = ai_parameter_originals[index - 1];
  if (!original)
    original = field;
  field = restore ? *original : static_cast<std::int32_t>(value);

  return static_cast<std::int64_t>(*original) + ai_parameter_answer; // the game's value may be negative
}

// ID/session boundary for city AI queries. Called on demand, with no roster scan.
std::optional<std::int64_t> invoke_ai_service(Operation operation, std::uint64_t target,
                                            std::int64_t argument, void *data, std::uint32_t bytes) {
  if (operation == Operation::SetBattleObjectives) {
    if (!battle_context || !battle_units || target != battle_session_id || target != battle_context->session ||
        argument || bytes % sizeof(BattleObjective) || bytes > 60 * 60 * sizeof(BattleObjective) || (bytes && !data))
      return static_cast<int>(Status::InvalidBinding);

    battle_objectives.clear();
    if (!battle_objectives_enabled()) return 0;

    if (bytes) {
      const auto *goals = static_cast<const BattleObjective *>(data);
      battle_objectives.assign(goals, goals + bytes / sizeof(BattleObjective));
    }

    return 1;
  }

  if (operation == Operation::SetAiPolicy)
    return set_ai_policy(target, argument);
  if (operation == Operation::SetAiParameter)
    return set_ai_parameter(target, argument);
  if (operation == Operation::SetAiRegionWeight)
    return set_ai_region_weight(target, argument);
  if (operation == Operation::SetAiEventRule)
    return set_ai_event_rule(target, argument);
  if (operation == Operation::SetOfficerPrivates)
    return set_officer_privates(target, argument);
  if (operation != Operation::ReadCityAttackCandidates)
    return std::nullopt;

  struct Candidate { std::uint32_t city, estimated_defense; };
  struct Request {
    std::uint64_t session;
    std::uint32_t count, reserved;
    std::array<Candidate, 6> candidates;
  };

  static_assert(sizeof(Request) == 64);
  if (!data || bytes != sizeof(Request) || argument)
    return static_cast<int>(Status::InvalidApi);

  auto &request = *static_cast<Request *>(data);
  if (!request.session || request.session > INT64_MAX)
    return static_cast<int>(Status::InvalidApi);

  WorldEntityBinding binding{};
  const auto status = invoke_world_service(Operation::ResolveCity, target,
                                           static_cast<std::int64_t>(request.session), &binding, sizeof(binding));
  if (*status <= 0)
    return *status == 0 ? static_cast<int>(Status::InvalidBinding) : *status;

  request.count = 0;
  request.reserved = 0;
  request.candidates = {};
  auto *city = reinterpret_cast<void *>(binding.memory.address);
  auto *force = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(city);
  if (!force)
    return 0;

  // REA 17B6070: the six links starting at CityData+20 are adjacent cities.
  // Read only these links; eligibility and evaluation use the game routines.
  std::array<std::uintptr_t, 6> adjacent{};
  SIZE_T copied = 0;
  if (!s8::platform::windows::read_self(static_cast<std::byte *>(city) + 0x20,
                         adjacent.data(), sizeof(adjacent), &copied))
    return static_cast<int>(Status::InvalidBinding);

  using Eligible = bool (*)(void *, void *);
  using Evaluate = std::uint32_t (*)(void *, void *, void *, const void *);

  for (const auto address : adjacent) {
    if (!address)
      continue;

    struct Header {
      std::uintptr_t vtable;
      std::uint8_t id;
      std::byte reserved[7];
    } header{};

    if (!s8::platform::windows::read_self(reinterpret_cast<void *>(address), &header, sizeof(header), &copied) ||
        header.vtable != native_ui_module + 0x2689638 || header.id < 1 || header.id > native_max_city_id())
      return static_cast<int>(Status::InvalidBinding);

    auto *candidate = reinterpret_cast<void *>(address);
    if (!reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(candidate) ||
        !reinterpret_cast<Eligible>(native_ui_module + 0x1461CD0)(force, candidate))
      continue;

    // Expose the game's unadjusted evaluation. C# owns the selection policy.
    std::array<std::uint64_t, 8> modifiers{};
    auto *defender = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(candidate);
    const auto defense = reinterpret_cast<Evaluate>(native_ui_module + 0x17A4070)(
        nullptr, candidate, defender, modifiers.data());
    request.candidates[request.count++] = {header.id, defense};
  }

  return 0;
}
