// The strategic AI policy items of the options tab (인공지능). The sites are checked
// against the game's bytes first, so an item whose sites another mod already
// changed is refused instead of stacked on top.
game::AiWarPolicy ai_war_policy;
std::mutex ai_war_policy_mutex;
std::atomic<std::uint32_t> ai_policy_pending{0};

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
  for (std::size_t number = 1; number <= 51; ++number)
    if (native_field<void *>(world, 0x546808 + number * 8) == candidate)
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
// points, 2 support (item 9), 3 repeated defeats (item 12), 4 main effort (item 15).
std::array<bool, 5> ai_decision_items{};
std::array<std::int32_t, 121> ai_last_march{};
constexpr int ai_stalled_months = 6, ai_stalled_roll = 20, ai_stalled_margin = 15;

// Weak points (item 6), our own. REA 145B440 reads the city's chosen target from
// city + A8; both are cities with their soldiers at + C4. A city that outnumbers
// its target's garrison rolls higher for this one decision, and one that is
// outnumbered holds back instead of spending the army.
int ai_opportunism_roll(void *city) {
  void *target = native_field<void *>(city, 0xA8);
  if (!target)
    return 0;
  const std::int64_t own = native_field<std::int32_t>(city, 0xC4);
  const std::int64_t theirs = std::max(native_field<std::int32_t>(target, 0xC4), 1);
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
  const std::int64_t own = native_field<std::int32_t>(city, 0xC4);
  const std::int64_t theirs = std::max(native_field<std::int32_t>(target, 0xC4), 1);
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
      help += native_field<std::int32_t>(other, 0xC4);
    else if (owner == theirs)
      relief += native_field<std::int32_t>(other, 0xC4);
  }
  if (relief >= native_field<std::int32_t>(city, 0xC4))
    return 20;
  if (help > 0 && help >= relief * 2)
    return -15;
  return 0;
}

// Battles (items 12 and 13), our own. REA 194A050 carries a march out: packet[1]
// is the city it goes to, packet[3] the city it left, and the battle is over when
// it returns. A march on another force's city that did not end with the city in
// the attacker's hands is a defeat. Kept for this session only.
struct AiDefeat {
  std::uint8_t force, target;
  std::int32_t month;
};
bool ai_resupply_enabled = false;
std::vector<AiDefeat> ai_defeats;
std::array<std::int32_t, 64> ai_city_fought{};
// Counted in months, with a force's strategic turn coming once a season: seven
// and four reach two turns back and one turn on.
constexpr int ai_defeat_memory = 7, ai_defeat_limit = 2, ai_defeat_ban = 4, ai_resupply_months = 4;

// Repeated defeats (item 12): two defeats at one city inside six months, the last
// within three, and the force looks elsewhere.
bool ai_banned(std::uint8_t force, std::uint8_t target, std::int32_t now) {
  int count = 0;
  std::int32_t latest = 0;
  for (const auto &defeat : ai_defeats) {
    if (defeat.force != force || defeat.target != target || defeat.month > now ||
        now - defeat.month >= ai_defeat_memory)
      continue;
    ++count;
    latest = std::max(latest, defeat.month);
  }
  return count >= ai_defeat_limit && now - latest < ai_defeat_ban;
}

// Another neighbour the city may attack, the weakest garrison first. REA 1704940
// (a city that can be attacked) and 1461CD0 (the force may march on it) are the
// game's own checks; REA 17121D0 gives a city's force.
bool ai_needs_full_army(void *city, void *target);

void *ai_other_target(void *city, void *force, std::uint8_t force_id, std::int32_t now) {
  void *best = nullptr;
  for (void *other : ai_neighbours(city)) {
    void *owner = other ? reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(other) : nullptr;
    if (!owner || owner == force || ai_banned(force_id, native_field<std::uint8_t>(other, 8), now) ||
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(other) ||
        !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, other) ||
        ai_needs_full_army(city, other))
      continue;
    if (!best || native_field<std::int32_t>(other, 0xC4) < native_field<std::int32_t>(best, 0xC4))
      best = other;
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
};
std::array<AiFocus, 121> ai_focus{};
std::array<std::int32_t, 121> ai_press_until{};
std::array<std::uint8_t, 121> ai_spearhead{};
bool ai_focus_enabled = false;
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

// A city's strength in the field: its soldiers, counted from half to one and a
// half times by the better of leadership and war (officer + 39, 3A) of its best
// three officers.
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
  return std::int64_t{native_field<std::int32_t>(city, 0xC4)} * (50 + (best[0] + best[1] + best[2]) / 3) / 100;
}

std::int64_t ai_city_guard(void *city) {
  const int walls = native_field<std::uint16_t>(city, 0xD6) * 100 / std::max<int>(native_field<std::uint16_t>(city, 0xD8), 1);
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
bool ai_needs_full_army(void *city, void *target) {
  void *between = reinterpret_cast<void *(*)(void *, void *, std::uint8_t)>(native_ui_module + 0x17A5940)(city, target, 0);
  const std::uint8_t kind = ai_alive(between) ? native_field<std::uint8_t>(between, 8) : std::uint8_t{0xFF};
  return kind <= 0x17 && ((0xA01BA4u >> kind) & 1) != 0;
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

// What comes to a city's defence. A demo play showed the map war (REA 13A9E40)
// giving the defender up to two reinforcing armies from the cities next to the
// target, its own or an ally's, and that those, not the soldiers in the city,
// decided most of the lost attacks. The strongest two count here.

struct AiRelief {
  std::int64_t own = 0, allied = 0;
};

AiRelief ai_relief(void *target, void *holder) {
  std::array<std::pair<std::int64_t, bool>, 2> best{};
  for (void *beside : ai_neighbours(target)) {
    void *theirs = beside ? ai_force_of(beside) : nullptr;
    if (!theirs || (theirs != holder && !ai_allied(theirs, holder)))
      continue;
    std::pair<std::int64_t, bool> army{ai_city_power(beside), theirs != holder};
    for (auto &slot : best)
      if (army.first > slot.first)
        std::swap(army, slot);
  }
  AiRelief relief;
  for (const auto &slot : best)
    (slot.second ? relief.allied : relief.own) += slot.first;
  return relief;
}

int ai_officer_count(void *city) {
  int count = 0;
  ai_officers(city, [&](void *officer) { count += ai_alive(officer) ? 1 : 0; });
  return count;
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
  if (came) {
    const AiRelief relief = ai_relief(target, holder);
    *came = relief.own + relief.allied;
  }
  void *force = ai_force_of(city);
  if (!diversion && force) {
    const auto id = native_field<std::uint8_t>(force, 8);
    if (id < ai_focus.size() && ai_focus[id].target == target && ai_focus[id].month == ai_month(ai_world()))
      diversion = ai_focus[id].feint;
  }
  std::int64_t beside = 0, support = 0;
  for (void *other : ai_neighbours(target)) {
    void *theirs = other ? ai_force_of(other) : nullptr;
    if (theirs && (theirs == holder || ai_allied(theirs, holder)))
      beside += native_field<std::int32_t>(other, 0xC4);
    else if (theirs && theirs == force && other != city && other != diversion && ai_officer_count(other) > 0)
      support = std::max(support, ai_city_power(other) / 2);
  }
  const auto main_power = power / (ai_officer_count(city) < 2 ? 2 : 1);
  // 도착이 확정되지 않은 원군은 한 도시만, 주력의 절반까지만 인정한다.
  return (main_power + std::min(main_power / 2, support)) * 100 /
         std::max<std::int64_t>(ai_city_power(target) + beside / 2, 1);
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

// Holding back what a neighbour could counterattack with left the sorties too thin to win (seed runs:
// 27.6 cities changing hands against 33.4 with a flat tenth), so only the tenth stays.
int ai_home_reserve(void *city, void *target, void *, bool = false) {
  const int home = native_field<std::int32_t>(city, 0xC4);
  return ai_force_of(target) ? (home + 9) / 10 : 0;
}

std::int64_t ai_sortie_power(void *city, void *target, void *force, std::int64_t power) {
  const int home = native_field<std::int32_t>(city, 0xC4);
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

void *ai_city_strike(void *world, void *force, std::uint8_t id, std::int32_t now, void *city, std::int64_t &lead,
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
    if (!owner || owner == force || enemy == main_target || ai_banned(id, native_field<std::uint8_t>(enemy, 8), now) ||
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(enemy) ||
        !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, enemy) ||
        ai_needs_full_army(city, enemy))
      continue;
    if (main_target && (!ai_next_to(main_target, enemy) || (owner != defender && !ai_allied(owner, defender))))
      continue;
    const std::int64_t ahead = ai_lead(city, ai_sortie_power(city, enemy, force, power), enemy, owner, nullptr, hammer);
    const std::int64_t value = main_target ? std::int64_t{native_field<std::int32_t>(enemy, 0xC4)} * ahead :
                                 ai_city_worth(enemy, largest) * ahead / 100 * ai_weak_weight(world, owner) / 100;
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
         static_cast<std::int32_t>(native_field<std::uint32_t>(settings, 0x3B70) * native_field<std::uint32_t>(city, 0xF8) / 100);
}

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
                    ? native_field<void *>(world, 0x546808 + ai_spearhead[id] * std::size_t{8})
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
      if (!owner || owner == force || ai_banned(id, number, now) ||
          !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(enemy) ||
          !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, enemy))
        continue;
      std::int64_t first = -1;
      int cities = 0;
      void *hammer = nullptr;
      for (void *ours : ai_neighbours(enemy)) {
        if (!ours || ai_force_of(ours) != force || ai_held_up(world, ours) || ai_needs_full_army(ours, enemy))
          continue;
        const auto power = ai_sortie_power(ours, enemy, force, ai_city_power(ours));
        ++cities;
        if (power > first) {
          first = power;
          hammer = ours;
        }
      }
      if (!hammer)
        continue;
      std::int64_t relief = 0;
      const auto ahead = ai_lead(hammer, first, enemy, owner, &relief);
      if (ahead < ai_focus_least)
        continue;
      std::int64_t value = ai_city_worth(enemy, largest) * ahead / 100 * ai_weak_weight(world, owner) / 100;
      if (cities >= 2)
        value = value * 5 / 4;
      if (pressing && ai_next_to(taken, enemy))
        value = value * 3 / 2;
      if (value <= best)
        continue;
      best = value;
      lead = ahead;
      came = relief;
      focus.target = enemy;
      focus.hammer = hammer;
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
      void *source = ai_city_strike(world, force, id, now, origin, odds, focus.target, focus.hammer);
      if (!source)
        continue;
      const auto value = std::int64_t{native_field<std::int32_t>(source, 0xC4)} * odds;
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
            (focus.feint ? L" 부공 " + std::to_wstring(native_field<std::uint8_t>(focus.feint, 8)) : std::wstring{}) + ai_date(world));
  return focus;
}

// Officers to the hammer. REA 1451550 (self, corps) fills the cities of one corps
// of a force (city + 90; its force at + 10) with officers once a month: 144F0A0 (self, cities, wanted, kept, moves left) brings a
// front city (city + 290 is 1 or 2) up to `wanted` officers from the force's other
// cities, where a front city gives only what it has over the taker, a rear city
// (+ 290 is 3) keeps `kept`, and any other keeps one. Ahead of the game's first
// pass the hammer takes its turn alone: the other front cities count as rear
// cities for that one call, so they give down to the rear cities' share, and the
// hammer is filled to four over the game's highest front count with moves of its
// own. The game's passes then run as they are.
using AiPosting = void (*)(void *, void *);
using AiPost = void (*)(void *, void *, std::int32_t, std::int32_t, std::int32_t *);
ui_detail::Hook ai_posting_hook{}, ai_post_hook{};
bool ai_posting_ready = false, ai_post_ready = false;
thread_local void *ai_posting_corps = nullptr;
constexpr int ai_hammer_moves = 6, ai_hammer_over = 4;

void ai_posting(void *self, void *corps) {
  void *const outer = std::exchange(ai_posting_corps, ai_focus_enabled ? corps : nullptr);
  reinterpret_cast<AiPosting>(ai_posting_hook.original)(self, corps);
  ai_posting_corps = outer;
}

void ai_post(void *self, void *cities, std::int32_t wanted, std::int32_t kept, std::int32_t *moves) {
  const auto original = reinterpret_cast<AiPost>(ai_post_hook.original);
  void *corps = std::exchange(ai_posting_corps, nullptr); // the first pass of this posting only
  void *force = ai_alive(corps) ? native_field<void *>(corps, 0x10) : nullptr;
  void *world = force ? ai_world() : nullptr;
  if (!world || !ai_alive(force) || force == ai_player_force(world))
    return original(self, cities, wanted, kept, moves);
  auto *const forces = native_field<void **>(world, 0x7360), *const forces_end = native_field<void **>(world, 0x7368);
  const std::uint8_t id = std::find(forces, forces_end, force) != forces_end ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  void *settings = id != 0 && id < ai_focus.size() ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)() : nullptr;
  void *hammer = settings ? ai_focus_of(world, force, id, ai_month(world)).hammer : nullptr;
  if (!ai_alive(hammer) || native_field<void *>(hammer, 0x90) != corps)
    return original(self, cities, wanted, kept, moves);

  std::array<std::pair<void *, std::int32_t>, 64> changed{};
  std::size_t count = 0;
  auto *const begin = native_field<void **>(world, 0x7378), *const end = native_field<void **>(world, 0x7380);
  for (auto *each = begin; each && each < end && count < changed.size(); ++each) {
    if (!ai_alive(*each) || native_field<void *>(*each, 0x90) != corps)
      continue;
    auto &kind = native_field<std::int32_t>(*each, 0x290);
    const bool front = kind == 1 || kind == 2;
    if (*each == hammer ? front : !front)
      continue;
    changed[count++] = {*each, kind};
    kind = *each == hammer ? 1 : 3;
  }
  std::int32_t own = ai_hammer_moves;
  original(self, cities, native_field<std::int32_t>(settings, 0x3A0C) + ai_hammer_over,
           native_field<std::int32_t>(settings, 0x3A00), &own);
  for (std::size_t index = 0; index < count; ++index)
    native_field<std::int32_t>(changed[index].first, 0x290) = changed[index].second;
  log_trait(L"인공지능 주공 세력 " + std::to_wstring(id) + L" 도시 " + std::to_wstring(native_field<std::uint8_t>(hammer, 8)) +
              L" 무장 " + std::to_wstring(ai_hammer_moves - own) + L"명 이동");
  original(self, cities, wanted, kept, moves);
}

bool ai_march(bool (*original)(void *), void *march) {
  auto **const packet = static_cast<void **>(march);
  void *world = (ai_decision_items[3] || ai_resupply_enabled || ai_focus_enabled) && packet ? ai_world() : nullptr;
  // Seen in a demo play: packet[0] is the commanding officer, packet[1] the city the
  // march goes to and packet[3] the city it leaves. Both cities are looked up among
  // the game's before anything is read from them.
  void *origin = world ? packet[3] : nullptr, *destination = world ? packet[1] : nullptr;
  void *attacker = ai_is_city(world, origin) && ai_alive(origin) ? ai_force_of(origin) : nullptr;
  void *defender = attacker && ai_is_city(world, destination) && ai_alive(destination) ? ai_force_of(destination) : nullptr;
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
  const int reserve = ai_focus_enabled && attacker_id && defender != attacker && attacker != player &&
                              (!defender || defender != player) && ai_alive(destination)
                          ? ai_home_reserve(origin, destination, attacker) : 0;
  if (reserve > 0) {
    const int available = native_field<std::int32_t>(origin, 0xC4) - reserve;
    const int sent = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(packet + 3);
    if (sent > available || available <= 0)
      return false;
  }
  if (ai_focus_enabled && attacker_id && attacker_id < ai_focus.size() && defender && defender != attacker) {
    ai_focus[attacker_id].last_origin = origin;
    ai_focus[attacker_id].last_target = destination;
  }
  const bool result = original(march);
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
  if (won && ai_focus_enabled && attacker_id < ai_press_until.size()) {
    // The city just taken is the spearhead: the force presses on from it, and it
    // is filled first like a city that fought.
    ai_press_until[attacker_id] = now + ai_press_months;
    ai_spearhead[attacker_id] = to;
    if (to < ai_city_fought.size())
      ai_city_fought[to] = now;
  }
  std::erase_if(ai_defeats, [&](const AiDefeat &defeat) {
    return defeat.month > now || now - defeat.month >= ai_defeat_memory ||
           (won && defeat.force == attacker_id && defeat.target == to);
  });
  if (!won)
    ai_defeats.push_back({attacker_id, to, now});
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
bool ai_ensure_march_hook() {
  march_around = &ai_march;
  return true;
}

// The byte items (1..4 and 10) that were asked for while another patch was being
// written: the patcher answers Busy and nobody asks again in a play where the
// options are never opened. Half the demo plays ran without them, and the eleven
// rulers of REA 145BD60 never took a vacant city. Tried again at a city's decision.
void ai_retry_policies();

std::uint64_t ai_stalled_decision(AiCityDecision original, void *self, void *city, bool attack) {
  ai_retry_policies();
  void *world = ai_world();
  const bool any = ai_decision_items[0] || ai_decision_items[1] || ai_decision_items[2] || ai_decision_items[3] ||
                   ai_focus_enabled;
  void *force = any && world && city ? ai_force_of(city) : nullptr;
  const std::uint8_t id = force ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
  void *settings = id != 0 && id < ai_last_march.size()
                       ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()
                       : nullptr;
  if (!settings)
    return original(self, city);

  const std::int32_t now = ai_month(world);
  auto &last = ai_last_march[id];
  if (last == 0 || last > now) // first seen, or an earlier save was loaded
    last = now;

  const auto city_id = native_field<std::uint8_t>(city, 8);
  AiFocus *plan = ai_focus_enabled ? &ai_focus_of(world, force, id, now) : nullptr;
  if (plan && city_id < plan->canceled.size() && plan->canceled[city_id])
    return 0;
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
        const int home = native_field<std::int32_t>(city, 0xC4);
        const int available = home - ai_home_reserve(city, focus.target, force);
        const auto power = home > 0 ? ai_city_power(city) * available / home : 0;
        const auto ahead = ai_lead(city, power, focus.target, holder);
        const wchar_t *reason = !reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1461CD0)(force, focus.target)
                                    ? L"경로 제한" : ai_needs_full_army(city, focus.target) ? L"편성 제한" :
                                      ahead < ai_focus_least ? L"전력 부족" : nullptr;
        log_trait(L"인공지능 대체 주공 후보 " + std::to_wstring(city_id) + L"→" +
                  std::to_wstring(native_field<std::uint8_t>(focus.target, 8)) + L" 가용 " + std::to_wstring(available) +
                  L" 우세 " + std::to_wstring(ahead) + L" " + (reason ? reason : L"선정") + ai_date(world));
        if (!reason) {
          focus.hammer = city;
          if (focus.feint == city) focus.feint = nullptr;
          focus.margin = ai_margin_for(ahead);
          focus.needs_hammer = false;
        }
      }
    }
    // 모루는 이 차례의 세력 공격과 빈 도시 출진을 모두 쉬며 주공 원군을 남긴다.
    if (focus.target && city != focus.hammer && city != focus.feint && ai_next_to(focus.target, city)) {
      target = own_target;
      return 0;
    }
    if (attack && focus.target && city == focus.hammer) {
      target = picked = focus.target;
      press = focus.margin;
      sure = true;
    } else if (attack && focus.target && city == focus.feint) {
      std::int64_t lead = 0;
      void *source = ai_city_strike(world, force, id, now, city, lead, focus.target, focus.hammer);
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
      if (void *strike = ai_city_strike(world, force, id, now, city, lead)) {
        target = picked = strike;
        press = ai_margin_for(lead);
        sure = true;
        log_trait(L"인공지능 타격 세력 " + std::to_wstring(id) + L" 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) +
                  L"→" + std::to_wstring(native_field<std::uint8_t>(strike, 8)) + L" 우세 " + std::to_wstring(lead) + ai_date(world));
      }
    }
  }

  if (attack && !picked && !sure && ai_decision_items[3] && ai_alive(target) &&
      ai_banned(id, native_field<std::uint8_t>(target, 8), now)) {
    target = ai_other_target(city, force, id, now);
    if (!target) {
      target = own_target;
      return 0;
    }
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

  const int steps = ai_decision_items[0] ? std::min((now - last) / ai_stalled_months, 2) : 0;
  const int weak = ai_decision_items[1] && attack ? ai_opportunism_roll(city) : 0;
  const int lead = ai_decision_items[1] && attack ? ai_opportunism_margin(city) : 0;
  const int support = ai_decision_items[2] && attack ? ai_support_margin(city) : 0;
  auto &roll = native_field<std::int32_t>(settings, 0x3A4C);
  auto &margin = native_field<std::int32_t>(settings, 0x3A38);
  const std::int32_t own_roll = roll, own_margin = margin;
  roll = sure ? 100 : std::clamp(own_roll + ai_stalled_roll * steps + weak, 0, 100);
  margin = std::max(0, own_margin - ai_stalled_margin * steps) - lead + support - press;
  if (picked) {
    plan->last_origin = nullptr;
    plan->last_target = nullptr;
  }
  const auto marched = original(self, city);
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
    last = now;
  return marched;
}

std::uint64_t ai_attack_decision(void *self, void *city) {
  return ai_stalled_decision(reinterpret_cast<AiCityDecision>(ai_attack_decision_hook.original), self, city, true);
}

std::uint64_t ai_vacant_decision(void *self, void *city) {
  return ai_stalled_decision(reinterpret_cast<AiCityDecision>(ai_vacant_decision_hook.original), self, city, false);
}

bool set_ai_decision_item(std::size_t which, bool enabled) {
  if (!ai_stalled_hooks_ready) {
    if (!enabled)
      return true;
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
  if (which == 3 && enabled && !ai_ensure_march_hook())
    return false;
  // The hooks stay; off only stops the item, so a decision in flight is safe.
  if (which == 0 && enabled && !ai_decision_items[0])
    ai_last_march = {};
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
bool ai_formation_ready = false, ai_formation_enabled = false;

// 원편성의 적정 투입과 군량 조정을 마친 뒤 실제 합계로 출진 여부를 정한다.
constexpr std::int64_t ai_measured_lead = 300, ai_measured_least = 50, ai_march_least = 100;

std::uint8_t ai_formation(void *self, void *army, void *extra, std::int32_t limit) {
  const auto original = reinterpret_cast<AiFormation>(ai_formation_hook.original);
  const bool march = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x145AA46;
  const auto formed = original(self, army, extra, limit);
  void *city = formed && march && army ? native_field<void *>(army, 0) : nullptr;
  if (!ai_alive(city))
    return formed;

  void *target = ai_focus_enabled ? native_field<void *>(city, 0xA8) : nullptr;
  void *holder = ai_alive(target) ? ai_force_of(target) : nullptr;
  const bool measure = holder && holder != ai_force_of(city);
  const bool sortie = ai_focus_enabled && ai_alive(target) && (!holder || measure);
  const std::int64_t home = sortie ? native_field<std::int32_t>(city, 0xC4) : 0;
  const std::int64_t city_lead = measure && home > 0 ? ai_lead(city, ai_city_power(city), target, holder) : 0;
  const std::int64_t total = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);

  if (sortie && home > 0 && total > 0) {
    const auto available = home - ai_home_reserve(city, target, ai_force_of(city), true);
    const std::int64_t sent = city_lead * total / home;
    const std::int64_t most = available * 100 / total;
    const std::int64_t share =
        std::min(sent > ai_measured_lead ? std::max(ai_measured_lead * 100 / sent, ai_measured_least) : std::int64_t{100}, most);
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

  void *settings = ai_formation_enabled ? reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)() : nullptr;
  if (settings) {
    const std::int64_t days = native_field<std::int32_t>(settings, 0x3A68), unit = native_field<std::uint32_t>(settings, 0x1A80);
    const std::int64_t reserve = native_field<std::int32_t>(settings, 0x3A74), food = native_field<std::uint32_t>(city, 0xC0);
    const std::int64_t adjusted = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army);
    if (days > 0 && unit > 0 && adjusted > 0 && food > reserve && food < reserve + days * adjusted / unit) {
      const std::int64_t fed = (food - reserve) * unit / days;
      if (fed * 10 >= adjusted * 4) {
        for (std::size_t slot = 0; slot < 10; ++slot) {
          auto &soldiers = native_field<std::int32_t>(army, 0x58 + slot * 0x48);
          if (soldiers > 0)
            soldiers = static_cast<std::int32_t>(std::max<std::int64_t>(1, soldiers * fed / adjusted));
        }
      }
    }
  }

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
    if (final_lead < ai_march_least && !decisive) {
      log_trait(L"인공지능 출진 접음 도시 " + std::to_wstring(native_field<std::uint8_t>(city, 8)) + L"→" +
                std::to_wstring(native_field<std::uint8_t>(target, 8)) + L" 최종 편성 우세 " + std::to_wstring(final_lead) +
                L" 병사 " + std::to_wstring(final_total) + L"/" + std::to_wstring(home));
      return 0;
    }
  }
  return formed;
}

// Turn order (item 11), our own. REA 1BD3C60 takes the force at world + 73A8 of
// the forces in turn order and runs its month; 1BD2120, 1BD47F0 and 1BD5220 read
// the same place. Around each of the four the index is turned by the month, so a
// different force goes first every month and the same forces do not always reach a
// vacant city or a weak neighbour ahead of the others.
using AiTurnStep = std::uint64_t (*)(void *, void *, void *, void *);
constexpr std::array<std::uintptr_t, 4> ai_turn_sites{0x1BD2120, 0x1BD3C60, 0x1BD47F0, 0x1BD5220};
std::array<ui_detail::Hook, 4> ai_turn_hooks{};
bool ai_turn_ready = false;

template <std::size_t Site> std::uint64_t ai_turn_step(void *a, void *b, void *c, void *d) {
  const auto original = reinterpret_cast<AiTurnStep>(ai_turn_hooks[Site].original);
  void *world = ai_turn_enabled ? ai_world() : nullptr;
  if (!world)
    return original(a, b, c, d);
  const std::size_t count =
      (native_field<std::uintptr_t>(world, 0x7368) - native_field<std::uintptr_t>(world, 0x7360)) / sizeof(void *);
  auto &index = native_field<std::uint8_t>(world, 0x73A8);
  const std::uint8_t own = index;
  if (count < 2 || count > 255 || own >= count)
    return original(a, b, c, d);
  const auto turned = static_cast<std::uint8_t>((own + static_cast<std::size_t>(ai_month(world))) % count);
  index = turned;
  const auto result = original(a, b, c, d);
  index = static_cast<std::uint8_t>(own + (index - turned)); // a step inside moves on from its own place
  return result;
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

std::uint32_t ai_demand(void *city, std::int32_t *asked) {
  const auto any = reinterpret_cast<AiDemand>(ai_demand_hook.original)(city, asked);
  if (any && asked && ai_is_hammer(city)) {
    for (std::size_t kind = 0; kind < 3; ++kind)
      asked[kind] *= 2;
    return any;
  }
  if (!any || !asked || !ai_resupplied(city))
    return any;
  for (std::size_t kind = 0; kind < 3; ++kind)
    asked[kind] += asked[kind] / 2;
  return any;
}

// The hammer of its force's main effort asks for twice as much.
bool ai_is_hammer(void *city) {
  void *world = ai_focus_enabled && ai_alive(city) ? ai_world() : nullptr;
  void *force = world ? ai_force_of(city) : nullptr;
  const std::uint8_t id = force && force != ai_player_force(world) ? native_field<std::uint8_t>(force, 8) : std::uint8_t{};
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

bool set_ai_resupply(bool enabled) {
  if (enabled && (!ai_ensure_march_hook() || !ai_ensure_hook(ai_demand_ready, ai_demand_hook, 0x17A6190, &ai_demand) ||
                  !ai_ensure_hook(ai_draft_ready, ai_draft_hook, 0x14593C0, &ai_draft)))
    return false;
  ai_resupply_enabled = enabled;
  return true;
}

// Income by office (item 14), our own. REA 17B95B0 answers "is this the player's
// force", and the income of a city (food 17A71B0 at 17A728B, gold 17A74B0 at
// 17A7577, soldiers 17AF140 at 17AF1B3), its draft (14593C0 at 1459410) and a
// force's whole income (17A6F71, 179539B) ask it to choose the player's rates.
// The three income functions already carry the income hooks (income_services.inl),
// which note the city asked about. A
// player who is not the ruler does not run the whole force, so at those six places
// the answer is yes only for what the player's office covers: the ruler's force,
// the commander's district, the governor's own city.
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
  if (!ai_alive(player) || native_field<void *>(force, 0xC0) == player)
    return mine;
  if (back == 0x17A6F76 || back == 0x17953A0)
    return false;
  if (back != 0x17A7290 && back != 0x17A757C && back != 0x17AF1B8 && back != 0x1459415)
    return mine;
  void *city = income_city;
  if (!ai_alive(city))
    return mine;
  void *district = native_field<void *>(city, 0x90);
  return native_field<void *>(city, 0x98) == player ||
         (ai_alive(district) && native_field<void *>(district, 0x20) == player);
}

bool set_ai_income(bool enabled) {
  if (enabled && (!ai_ensure_hook(ai_draft_ready, ai_draft_hook, 0x14593C0, &ai_draft) ||
                  !ai_ensure_hook(ai_player_force_ready, ai_player_force_hook, 0x17B95B0, &ai_is_player_force)))
    return false;
  ai_income_enabled = enabled;
  return true;
}

// Items: 1..4 and 10 change the game's bytes (ai_war_policy), the rest are hooks.
// 1 march decisions, 2 honor and surrender, 3 peaceful rulers, 4 two-tigers check,
// 5 stalled forces, 6 weak points, 7 city work, 8 army to fit the food, 9 support,
// 10 a governor carries, 11 turn order, 12 repeated defeats, 13 resupply after a
// battle, 14 income by office, 15 main effort.
std::int64_t set_ai_policy(std::uint64_t item, std::int64_t enabled) {
  if (item < 1 || item > 15 || (enabled != 0 && enabled != 1))
    return static_cast<int>(Status::InvalidApi);
  std::lock_guard lock(ai_war_policy_mutex);
  const bool on = enabled != 0;
  if (item >= 5 && item != 10) {
    bool done = false;
    switch (item) {
    case 5: done = set_ai_decision_item(0, on); break;
    case 6: done = set_ai_decision_item(1, on); break;
    case 7: done = set_ai_city_work(on); break;
    case 8:
      done = !on || ai_ensure_hook(ai_formation_ready, ai_formation_hook, 0x1462CC0, &ai_formation);
      if (done)
        ai_formation_enabled = on;
      break;
    case 9: done = set_ai_decision_item(2, on); break;
    case 11: done = set_ai_turn_order(on); break;
    case 12: done = set_ai_decision_item(3, on); break;
    case 13: done = set_ai_resupply(on); break;
    case 15:
      // Rides on the decision hooks (made by any decision item), the march hook, the demand hook
      // and the two posting hooks.
      done = set_ai_decision_item(4, on) &&
             (!on || (ai_ensure_march_hook() && ai_ensure_hook(ai_demand_ready, ai_demand_hook, 0x17A6190, &ai_demand) &&
                      ai_ensure_hook(ai_formation_ready, ai_formation_hook, 0x1462CC0, &ai_formation) &&
                      ai_ensure_hook(ai_posting_ready, ai_posting_hook, 0x1451550, &ai_posting) &&
                      ai_ensure_hook(ai_post_ready, ai_post_hook, 0x144F0A0, &ai_post)));
      if (done)
        ai_focus_enabled = on;
      break;
    default: done = set_ai_income(on); break;
    }
    if (!done)
      log_trait(L"인공지능 판단 훅 실패 " + std::to_wstring(item));
    return done ? 1 : 0;
  }
  const auto war_item = item == 10 ? game::AiWarItem::GovernorCarries : static_cast<game::AiWarItem>(item);
  const bool done = game::set_ai_war_policy(ai_war_policy, native_ui_module, war_item, on);
  if (!done) {
    const auto &group = item == 1   ? ai_war_policy.decisions
                        : item == 2 ? ai_war_policy.surrender
                        : item == 3 ? ai_war_policy.rulers
                        : item == 4 ? ai_war_policy.rivalry
                                    : ai_war_policy.governor;
    log_trait(L"인공지능 항목 " + std::to_wstring(item) + (enabled ? L" 켜기" : L" 끄기") + L" 실패 " +
              std::to_wstring(static_cast<int>(group.last_result)));
    if (on && group.last_result == platform::windows::CodePatchResult::Busy)
      ai_policy_pending |= 1u << item;
  }
  if (done || !on)
    ai_policy_pending &= ~(1u << item);
  return done ? 1 : 0;
}

void ai_retry_policies() {
  if (!ai_policy_pending.load())
    return;
  std::lock_guard lock(ai_war_policy_mutex);
  for (std::uint32_t item : {1u, 2u, 3u, 4u, 10u}) {
    if (!(ai_policy_pending & (1u << item)))
      continue;
    const auto war_item = item == 10 ? game::AiWarItem::GovernorCarries : static_cast<game::AiWarItem>(item);
    if (!game::set_ai_war_policy(ai_war_policy, native_ui_module, war_item, true))
      continue;
    ai_policy_pending &= ~(1u << item);
    log_trait(L"인공지능 항목 " + std::to_wstring(item) + L" 다시 켬");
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
  if (operation == Operation::SetAiPolicy)
    return set_ai_policy(target, argument);
  if (operation == Operation::SetAiParameter)
    return set_ai_parameter(target, argument);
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
  if (!ReadProcessMemory(GetCurrentProcess(), static_cast<std::byte *>(city) + 0x20,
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
    if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void *>(address), &header, sizeof(header), &copied) ||
        header.vtable != native_ui_module + 0x2689638 || header.id < 1 || header.id > 51)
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
