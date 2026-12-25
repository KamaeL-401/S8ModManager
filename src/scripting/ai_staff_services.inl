// 전선 무장 보호와 금 수송 보강. 저장하지 않는 이력은 세계·세력·도시가 바뀌면 스스로 무효가 된다.
bool ai_staff_guard = false, ai_gold_supply = false;

struct AiArrival {
  void *world = nullptr, *force = nullptr, *city = nullptr;
  int month = 0;
};

std::unordered_map<void *, AiArrival> ai_arrivals;

// 도시마다 이번 달 행정·내정을 맡기는 한 사람.
struct AiAdminSeat {
  void *world = nullptr, *force = nullptr, *person = nullptr;
  int month = -1;
};

std::array<AiAdminSeat, city_id_capacity + 1> ai_admin_seats{};

struct AiWeaponShortage {
  void *world = nullptr, *force = nullptr;
  int month = 0, spent = 0, missing = 0;

  bool recent(void *current, void *owner, int now) const {
    return world == current && force == owner && now >= month && now - month <= 12 && missing > 0;
  }
};

std::array<AiWeaponShortage, city_id_capacity + 1> ai_weapon_shortages{};

void reset_ai_staff_runtime() {
  ai_arrivals.clear();
  ai_admin_seats = {};
  ai_weapon_shortages = {};
}

bool ai_front_city(void *world, void *city, void *force) {
  const int kind = native_field<int>(city, 0x290);
  return (kind == 1 || kind == 2) && force && force != ai_player_force(world) && !ai_front_player_city(world, city);
}

ui_detail::Hook ai_mover_hook{};
bool ai_mover_ready = false;

// 배치의 이동 함수. 컴퓨터 세력의 전선에 막 닿은 무장을 적어 석 달 동안 다시 빼 가지 않게 한다.
std::uintptr_t ai_mover(void *self, void *officer, void *city, void *extra) {
  const auto result = reinterpret_cast<decltype(&ai_mover)>(ai_mover_hook.original)(self, officer, city, extra);
  auto *world = ai_world();
  if (!ai_staff_guard || !world || !officer || !city || native_field<void *>(officer, 0x20) != city)
    return result;

  auto *force = ai_force_of(city);
  if (native_field<void *>(officer, 0x18) == force && ai_front_city(world, city, force))
    ai_arrivals[officer] = {world, force, city, ai_month(world)};
  else
    ai_arrivals.erase(officer);
  return result;
}

bool ai_arrival_reserved(void *officer, void *city) {
  if (!ai_staff_guard)
    return false;

  const auto found = ai_arrivals.find(officer);
  if (found == ai_arrivals.end())
    return false;

  auto *world = ai_world();
  const auto &entry = found->second;
  const int now = ai_month(world);
  // 행동을 마쳤거나 다른 곳으로 갔거나 전선이 뒤로 물러나면 보호도 끝난다.
  if (entry.world != world || entry.city != city || entry.force != ai_force_of(city) ||
      entry.force != native_field<void *>(officer, 0x18) || now < entry.month || now - entry.month > 3 ||
      (native_field<std::uint8_t>(officer, 0x320) & 1) || !ai_front_city(world, city, entry.force)) {
    ai_arrivals.erase(found);
    return false;
  }

  return true;
}

// 전선 도시에서 동원 병력을 채우는 데 필요한 사병 상위 무장은 행정·내정 후보에서 뺀다. 한 사람은 남긴다.
bool ai_admin_allowed(void *person) {
  auto *world = ai_world();
  auto *city = world ? native_field<void *>(person, 0x20) : nullptr;
  if (!ai_is_city(world, city) || !ai_alive(city))
    return true;

  auto *force = ai_force_of(city);
  auto *governor = native_field<void *>(city, 0x98);
  if (!ai_front_city(world, city, force) || !ai_field_member(person, city, force, true) || !ai_alive(governor) ||
      native_field<void *>(governor, 0x20) != city || native_field<void *>(governor, 0x18) != force ||
      person == native_field<void *>(world, 0xE0) || native_field<std::uint8_t>(person, 0x319) ||
      (native_field<std::uint8_t>(person, 0x320) & 1))
    return true;

  const AiSupportConditions support;
  struct Member { void *person; int troops; std::uint16_t id; };
  std::vector<Member> members;
  bool complete = true;
  ai_officers(city, [&](void *each) {
    if (!ai_alive(each) || !ai_field_member(each, city, force, true))
      return;

    const int raw = native_field<int>(each, 0x374);
    complete = complete && raw >= 0 && raw <= 200000;
    members.push_back({each, static_cast<int>(raw * 1LL * support.private_rate / 100),
        native_field<std::uint16_t>(each, 8)});
  });
  if (!complete || members.size() < 2)
    return true;

  std::sort(members.begin(), members.end(), [](const auto &a, const auto &b) {
    return a.troops != b.troops ? a.troops > b.troops : a.id < b.id;
  });
  const auto needed = support.mobilized(city);
  std::int64_t covered = 0;
  bool guarded = false;

  for (std::size_t slot = 0;
      slot < 10 && slot + 1 < members.size() && covered < needed && members[slot].troops > 0; ++slot) {
    covered += members[slot].troops;
    guarded = guarded || members[slot].person == person;
  }

  auto &seat = ai_admin_seats[native_field<std::uint8_t>(city, 8)];
  const int now = ai_month(world);
  if (seat.world != world || seat.force != force || seat.month != now)
    seat = {world, force, nullptr, now};
  // 우리 내정·수송 담당은 이미 가려 뽑은 사람이므로 그 자리를 그대로 쓴다.
  if (ai_transport_staff_reserved(person, city)) {
    if (ai_transport_staff[native_field<std::uint8_t>(city, 8)].administrator == person)
      seat.person = person;
    return true;
  }

  if (!seat.person)
    seat.person = person;
  return seat.person == person || !guarded;
}

bool ai_admin_free(void *officer) { return !ai_staff_guard || ai_admin_allowed(officer); }

// 배치 세 자리(17A8010 뒤)와 전선 행정 후보(1933340 뒤)에서 게임이 허락한 장수를 한 번 더 거른다.
// 항목이 꺼지면 두 함수가 늘 참을 돌려주므로 게임 결과 그대로다.
game::NativePatchGroup ai_posting_patches{};

bool ai_ensure_posting_patches() {
  auto &group = ai_posting_patches;
  if (group.applied)
    return true;

  if (!group.count) {
    const auto base = native_ui_module;
    constexpr auto first = game::native_hex("85C00F84A0000000"), second = game::native_hex("85C00F84A8000000");
    constexpr auto third = game::native_hex("85C0743C4885FF");
    constexpr auto admin = game::native_hex("84C00F8487000000");
    constexpr auto stub =
        game::native_hex("85C00F84000000004C89F148B80000000000000000FFD084C00F84000000000F1F00E900000000");

    struct Site {
      std::uintptr_t at, refused, next;
      std::span<const std::byte> original;
      std::array<std::byte, 3> officer; // mov rcx, 장수가 든 레지스터

      bool (*check)(void *);
    };

    const std::array<Site, 4> sites{{
        {0x144F68D, 0x144F735, 0x144F695, first, game::native_hex("4C89F1"), &ai_posting_free},
        {0x144EDA8, 0x144EE58, 0x144EDB0, second, game::native_hex("4889D9"), &ai_posting_free},
        {0x144E73D, 0x144E77D, 0x144E744, third, game::native_hex("4889F9"), &ai_posting_free},
        {0x1460F27, 0x1460FB6, 0x1460F2F, admin, game::native_hex("4889F9"), &ai_admin_free},
    }};

    for (const auto &site : sites)
      if (!game::native_bytes_match(base + site.at, site.original)) {
        group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
        return false;
      }

    const auto cave = platform::windows::allocate_code_near(base + sites[0].at, 0x1000);
    if (!cave) {
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    game::NativePatchGroup pending{};
    bool built = true;

    for (std::size_t index = 0; built && index < sites.size(); ++index) {
      const auto &site = sites[index];
      const auto place = cave + index * 0x40;
      auto code = stub;
      code[0] = site.original[0]; // 앞의 셋은 EAX, 행정 후보는 AL 로 결과를 준다.

      std::copy(site.officer.begin(), site.officer.end(), code.begin() + 8);
      if (index == 2) {
        // 덮어쓴 test rdi, rdi 의 플래그를 돌아간 자리의 je 가 쓴다.
        constexpr auto replay = game::native_hex("4885FF");
        std::copy(replay.begin(), replay.end(), code.begin() + 31);
      }

      built = game::put_native_rel32(code, 4, place + 4, base + site.refused) &&
              game::put_native_pointer(code, 13, reinterpret_cast<std::uintptr_t>(site.check)) &&
              game::put_native_rel32(code, 27, place + 27, base + site.refused) &&
              game::put_native_rel32(code, 35, place + 35, base + site.next) &&
              game::append_native_branch(pending, base + site.at, place, site.original);
      std::memcpy(reinterpret_cast<void *>(place), code.data(), code.size());
    }

    if (!built || !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), 0x100)) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    group = std::move(pending);
  }

  return game::set_native_patch_group(group, true);
}

// 144F0A0 첫 채우기에서 후방 도시(유형 3)에 남기는 무장 수를 1명에서 2명으로 올린다.
game::NativePatchGroup ai_rear_staff_patch{};

bool set_ai_rear_staff(bool enabled) {
  auto &group = ai_rear_staff_patch;
  if (!group.count) {
    if (!enabled)
      return true;

    const auto site = native_ui_module + 0x145183B;
    constexpr auto original = game::native_hex("41B901000000");
    if (!game::native_bytes_match(site, original)) {
      static std::once_flag noted;
      std::call_once(noted, [] { log_trait(L"인공지능 후방 무장 하한 생략: 배치 위치가 이미 변경됨"); });
      return true;
    }

    game::NativePatchGroup pending{};
    if (!game::append_native_patch(pending, site, original, game::native_hex("41B902000000")))
      return false;

    group = std::move(pending);
  }

  return game::set_native_patch_group(group, enabled);
}

bool set_ai_staff_guard(bool enabled) {
  if (enabled &&
      ((!ai_mover_ready &&
        !game::native_bytes_match(native_ui_module + 0x1450910,
          game::native_hex("48895C241048894C2408574883EC5049"))) ||
       !ai_ensure_hook(ai_mover_ready, ai_mover_hook, 0x1450910, &ai_mover) || !ai_ensure_posting_patches()))
    return false;

  if (!enabled) {
    ai_arrivals.clear();
    ai_admin_seats = {};
  }

  ai_staff_guard = enabled;
  return set_ai_rear_staff(enabled);
}

// 원군으로 뽑힌 무장의 도시를 적는다. 같은 세력을 도운 도시만 뒤에 물자를 더 요청한다(240685+173C, F7B8).
void ai_note_relief(void *chosen, void *battle) {
  auto *world = ai_world();
  if (!ai_is_city(world, battle) || !ai_alive(battle))
    return;

  auto *force = ai_force_of(battle);
  if (!force || force == ai_player_force(world))
    return;

  ai_list_items(chosen, [&](void *leader) {
    auto *from = ai_alive(leader) ? native_field<void *>(leader, 0x20) : nullptr;
    if (from != battle && ai_is_city(world, from) && ai_alive(from) && ai_force_of(from) == force)
      ai_front_history[native_field<std::uint8_t>(from, 8)].relief = {world, from, force, battle, ai_month(world)};
  });
}

// 최근 12개월 안에 원군을 보낸 도시는 다섯 부대를 다시 채울 병사와 군량을 요청한다.
std::uint32_t ai_relief_demand(void *city, std::int32_t *asked, std::uint32_t any) {
  if (!ai_resupply_enabled || !asked || !city || (ai_urgent_current && ai_urgent_current->target == city))
    return any;

  auto *world = ai_world();
  auto *force = world && ai_alive(city) ? ai_force_of(city) : nullptr;
  if (!force || force == ai_player_force(world) || ai_front_player_city(world, city))
    return any;

  const auto &sent = ai_front_history[native_field<std::uint8_t>(city, 8)].relief;
  const int now = ai_month(world);
  if (sent.world != world || sent.city != city || sent.force != force || now < sent.month || now - sent.month > 12 ||
      !ai_alive(sent.district) || ai_force_of(sent.district) != force)
    return any;

  const AiSupportConditions support;
  const auto field = ai_whole_strength(city, force, support.private_rate);
  const int regular = native_field<int>(city, 0xC4), food = native_field<int>(city, 0xC0),
      size = native_field<int>(city, 0x100);
  if (!field.valid || regular < 0 || regular > 999999 || food < 0 || food > 999999)
    return any;

  auto *module = reinterpret_cast<void *>(native_ui_module);
  const int part = native_field<int>(module, 0x3BB17B0), whole = native_field<int>(module, 0x3BB17B4);
  int goal = regular;
  if (size >= 1 && size <= 999999 && part >= 1 && part <= 100 && whole >= 1 && whole <= 100)
    goal = static_cast<int>(size * 1LL * part / whole);
  goal = std::min(goal, field.troops.total(5));

  const int troops = std::max(0, goal - regular);
  const int ration = std::max(0, static_cast<int>(goal * 1LL * std::max(15, ai_front_supply.days) / 15) + 1000 - food);
  if (!troops && !ration)
    return any;

  if (!any)
    asked[0] = asked[1] = asked[2] = 0;
  asked[0] = std::max(asked[0], ration);
  asked[1] = std::max(asked[1], troops);

  return 1;
}

constexpr int ai_gold_least = 20000, ai_gold_most = 80000, ai_gold_spare = 10000, ai_gold_export = 20000;

// 편성 뒤 병기나 병종을 사지 못한 금액을 남긴다. 다음 12개월의 금 요청에 쓴다.
void ai_note_weapon_spending(void *city, void *force, std::int64_t spent, std::int64_t missing) {
  auto *world = ai_world();
  if (!ai_gold_supply || !ai_front_city(world, city, force))
    return;

  auto &entry = ai_weapon_shortages[native_field<std::uint8_t>(city, 8)];
  const int now = ai_month(world);
  if (missing > 0)
    entry = {
      world, force, now, static_cast<int>(std::clamp<std::int64_t>(spent, 0, 999999)),
             static_cast<int>(std::min<std::int64_t>(missing, 999999))
    };
  else if (entry.recent(world, force, now))
    entry = {}; // 모자람 없이 편성했으면 지난 부족은 풀렸다.
}

// 병기를 쓸 전장이 있는 전선은 편성 비용만큼 금을 요청한다.
std::uint32_t ai_gold_demand(void *city, std::int32_t *asked, std::uint32_t any) {
  if (!ai_gold_supply || !asked || !city)
    return any;

  auto *world = ai_world();
  auto *force = world && ai_alive(city) ? ai_force_of(city) : nullptr;
  if (!ai_front_city(world, city, force))
    return any;

  const auto &shortage = ai_weapon_shortages[native_field<std::uint8_t>(city, 8)];
  const bool recent = shortage.recent(world, force, ai_month(world));
  bool needed = recent;

  for (void *other : ai_neighbours(city)) {
    if (needed)
      break;
    auto *owner = other ? ai_force_of(other) : nullptr;
    needed = owner && owner != force && !ai_allied(force, owner) && ai_needs_full_army(city, other);
  }

  if (!needed)
    return any;

  AiRoster roster;
  ai_officers(city, [&](void *person) {
    if (ai_alive(person) && ai_field_member(person, city, force, true))
      roster.insert(std::clamp(native_field<int>(person, 0x374), 0, 200000));
  });
  const auto troops = std::min<std::int64_t>(AiSupportConditions::mobilized(city), roster.total());
  if (troops <= 0)
    return any;

  auto goal = std::clamp<std::int64_t>(troops * 40 / 100 + ai_gold_spare, ai_gold_least, ai_gold_most);
  if (recent)
    goal = std::max(goal, std::int64_t{shortage.spent} + shortage.missing + ai_gold_spare);
  goal = std::min<std::int64_t>((goal + 999) / 1000 * 1000, ai_gold_most);
  const auto missing = static_cast<int>(goal - std::min<std::int64_t>(goal, native_field<std::uint32_t>(city, 0xBC)));
  if (missing <= 0)
    return any;

  if (!any)
    asked[0] = asked[1] = asked[2] = 0;
  asked[2] = std::max(asked[2], missing);
  return 1;
}

// 후방 도시(유형 3)는 1만을 남기고 2만까지 금을 내보낸다. 원작이 정한 양보다 줄이지는 않는다.
std::uint32_t ai_gold_surplus(void *city, std::int32_t *stock, std::uint32_t any) {
  if (!ai_gold_supply || !stock || !city)
    return any;

  auto *world = ai_world();
  auto *force = world && ai_alive(city) ? ai_force_of(city) : nullptr;
  if (!force || force == ai_player_force(world) || ai_front_player_city(world, city) ||
      native_field<int>(city, 0x290) != 3)
    return any;

  struct { void *city; std::uint64_t state; } mark{city, 0};
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x177DB80)(&mark);
  const auto level = native_field<std::uint8_t>(city, 0x109);
  if (!level || (mark.state & 0xFF00FF00u))
    return any;

  int wages = 0;
  ai_officers(city, [&](void *person) {
    if (auto *rank = ai_alive(person) ? native_field<void *>(person, 0xF0) : nullptr)
      wages += native_field<std::uint16_t>(rank, 0xE);
  });
  const int income = reinterpret_cast<int (*)(void *, std::uint16_t, int)>(native_ui_module + 0x17A74B0)(
      city, native_field<std::uint16_t>(city, 0xD2), 1);
  if (income < wages)
    return any;

  auto *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  const int kept =
      std::max(ai_gold_spare, native_field<int>(settings, level == 3 ? 0x31C4 : level == 1 ? 0x31AC : 0x31B0));
  const int spare = std::clamp(native_field<int>(city, 0xBC) - kept, 0, ai_gold_export);
  if (spare <= (any ? stock[2] : 0))
    return any;

  if (!any)
    stock[0] = stock[1] = 0;
  stock[2] = spare;
  return 1;
}

bool set_ai_gold_supply(bool enabled) {
  if (!enabled)
    ai_weapon_shortages = {};
  ai_gold_supply = enabled;
  return true;
}
