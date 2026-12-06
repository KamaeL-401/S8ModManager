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

void reset_ai_transport_runtime() { ai_transport_staff = {}; }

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

bool ai_transport_administrator_reserved(void *officer, void *origin) {
  if (!ai_transport_enabled.load(std::memory_order_relaxed))
    return false;
  const auto &staff = ai_transport_staff[native_field<std::uint8_t>(origin, 8)];
  return staff.city == origin && staff.world == ai_world() && staff.month == ai_month(staff.world) &&
         staff.district == native_field<void *>(origin, 0x90) && staff.force == ai_force_of(origin) &&
         staff.force != ai_player_force(staff.world) && native_field<void *>(officer, 0x18) == staff.force &&
         staff.administrator == officer && native_field<void *>(officer, 0x20) == origin;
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
  struct Scope { AiTransportStaff *previous; ~Scope() { ai_transport_current = previous; } }
    scope{std::exchange(ai_transport_current, staff.city == city ? &staff : nullptr)};
  original(self, city, phase);
}

void *ai_transport_actor(void *pool, void *governor, int *used) {
  auto *selected = reinterpret_cast<decltype(&ai_transport_actor)>(ai_transport_actor_hook.original)(pool, governor, used);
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
  auto *selected = reinterpret_cast<decltype(&ai_transport_next)>(ai_transport_next_hook.original)(pool, governor, used, skill);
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
  if (!reinterpret_cast<bool (*)(void *, int *)>(native_ui_module + 0x17A6430)(source, surplus.data()) ||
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
  const auto end = native_ui_module + reinterpret_cast<const IMAGE_NT_HEADERS64 *>(native_ui_module + dos->e_lfanew)->OptionalHeader.SizeOfImage;
  return (caller < native_ui_module || caller >= end) &&
         *reinterpret_cast<const std::uint8_t *>(native_ui_module + after_call - 5) == 0xE9;
}

void *ai_transport_primary(void *source, void *destination, void *cities) {
  auto *selected = reinterpret_cast<decltype(&ai_transport_primary)>(ai_transport_primary_hook.original)(source, destination, cities);
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  if (!ai_transport_current || !ai_transport_enabled.load(std::memory_order_relaxed) ||
      (caller != native_ui_module + 0x1458701 && !ai_transport_called_from(caller, 0x145872A)))
    return selected;
  // 기본 목적지의 요청이 이미 해소되었으면 원본의 다음 목적지/우선순위 탐색으로 넘긴다.
  std::array<int, 3> available{}, needed{};
  return selected && ai_transport_destination_cargo(source, selected, available, needed) ? selected : nullptr;
}

void *ai_transport_destination(void *source, int *surplus, void *cities) {
  auto *selected = reinterpret_cast<decltype(&ai_transport_destination)>(ai_transport_destination_hook.original)(source, surplus, cities);
  if (!ai_transport_current || !ai_transport_enabled.load(std::memory_order_relaxed) ||
      !ai_transport_called_from(reinterpret_cast<std::uintptr_t>(_ReturnAddress()), 0x1458751))
    return selected;
  std::array<int, 3> available{}, needed{};
  return selected && ai_transport_destination_cargo(source, selected, available, needed) ? selected : nullptr;
}

bool set_ai_transport(bool enabled) {
  if (enabled && !ai_transport_hooks_ready) {
    constexpr std::array<std::uintptr_t, 5> sites{0x145D1D0, 0x1461060, 0x1461470, 0x1458A20, 0x1458B10};
    if (!game::native_bytes_match(native_ui_module + sites[0], game::native_hex("488BC4488948085541564157488BEC48")) ||
        !game::native_bytes_match(native_ui_module + sites[1], game::native_hex("40565741564883EC4048C7442420FEFF")) ||
        !game::native_bytes_match(native_ui_module + sites[2], game::native_hex("6644894C242055565741544155415641")) ||
        !game::native_bytes_match(native_ui_module + sites[3], game::native_hex("48895C241048896C2418574883EC2049")) ||
        !game::native_bytes_match(native_ui_module + sites[4], game::native_hex("488BC4554154415541564157488DA8A8")))
      return false;
    const std::array<void *, 5> detours{reinterpret_cast<void *>(&ai_transport_driver), reinterpret_cast<void *>(&ai_transport_actor),
      reinterpret_cast<void *>(&ai_transport_next), reinterpret_cast<void *>(&ai_transport_primary),
      reinterpret_cast<void *>(&ai_transport_destination)};
    std::array<ui_detail::Hook *, 5> hooks{&ai_transport_driver_hook, &ai_transport_actor_hook, &ai_transport_next_hook,
      &ai_transport_primary_hook, &ai_transport_destination_hook};
    for (std::size_t index = 0; index < hooks.size(); ++index) {
      if (!hooks[index]->target) {
        const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + sites[index]), detours[index]);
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
