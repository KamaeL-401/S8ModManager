#include "relation_services.inl"

// Included after world entity resolution. Requests use IDs and a session,
// never a caller-supplied object pointer or function address.
std::optional<std::int64_t> invoke_entity_data_service(Operation operation, std::uint64_t target,
                                                       std::int64_t argument, void *data, std::uint32_t bytes) {
  if (operation != Operation::ReadEntityValue && operation != Operation::SetEntityValue &&
      operation != Operation::AddEntityValue)
    return std::nullopt;

  struct Request {
    std::uint64_t session;
    std::uint32_t kind, index;
    std::int64_t value;
  };

  static_assert(sizeof(Request) == 24);
  if (!data || bytes != sizeof(Request) || argument)
    return static_cast<int>(Status::InvalidApi);

  const auto request = *static_cast<const Request *>(data);
  const bool reading = operation == Operation::ReadEntityValue;
  const bool adding = operation == Operation::AddEntityValue;
  if (!request.session || request.session > INT64_MAX || request.kind > 23 ||
      (reading && request.value != 0) ||
      (adding && (request.value < INT32_MIN || request.value > INT32_MAX)) ||
      (!reading && !adding && (request.value < 0 || request.value > UINT32_MAX)))
    return static_cast<int>(Status::InvalidApi);

  const auto index = request.index;
  std::uint32_t get = 0, set = 0, add = 0;
  unsigned maximum = UINT32_MAX;
  struct CityAccessor { std::uint32_t get, set, add; unsigned maximum; };

  constexpr CityAccessor city[]{
      {0x17122D0, 0x1712700, 0x1710F00, UINT32_MAX}, // Gold
      {0x17122E0, 0x1712720, 0x1710F60, UINT32_MAX}, // Grain
      {0x17122F0, 0x1712740, 0x1710FC0, UINT32_MAX}, // Troops
      {0x1712220, 0x1712270, 0, UINT16_MAX},        // Development
      {0x1712240, 0x1712290, 0, UINT16_MAX},        // Commerce
      {0x1712260, 0x17122B0, 0, UINT16_MAX},        // Defense
      {0x1712320, 0x17128B0, 0, UINT16_MAX},        // Technology
      {0x1712210, 0x17127A0, 0, UINT16_MAX},        // Development limit
      {0x1712230, 0x17127E0, 0, UINT16_MAX},        // Commerce limit
      {0x1712250, 0x1712820, 0, UINT16_MAX},        // Defense limit
      {0x1712310, 0, 0, UINT16_MAX},               // Technology limit: read only
      {0x170CF90, 0x1703540, 0, UINT32_MAX},       // Troop limit
      {0x170FBF0, 0x1703590, 0, UINT8_MAX},        // Revolt
      // 치안 (public order): city +DE, 0..100; the setter clamps to 100 (1712330 returns it).
      {0x1712340, 0x17128D0, 0, 100}};             // Public order

  switch (request.kind) {
  case 0: // Base stat IDs are one-based.
    if (index < 1 || index > 5)
      return static_cast<int>(Status::InvalidApi);

    maximum = UINT8_MAX;
    break;
  case 1:
    get = 0x17117B0;
    set = 0x1712620;
    add = 0x17103A0;
    break;
  case 2:
    get = 0x1711880;
    set = 0x1711840;
    maximum = UINT8_MAX;
    break;
  case 3: {
    constexpr std::uint32_t getters[]{0x1711BA0, 0x1711B90, 0x1711BB0};
    constexpr std::uint32_t setters[]{0x1711C00, 0x1711BC0, 0x1711C40};
    if (index >= 3)
      return static_cast<int>(Status::InvalidApi);

    get = getters[index];
    set = setters[index];
    maximum = UINT16_MAX;
    break;
  }

  case 4:
  case 5:
    if (index < 1 || index > (request.kind == 4 ? 35u : 24u))
      return static_cast<int>(Status::InvalidApi);

    maximum = 3;
    break;
  case 6:
    if (index >= 3)
      return static_cast<int>(Status::InvalidApi);

    maximum = 254;
    break;
  case 7:
    // Harvest, the index after the table: bit 10 of the city's flags at +120, set in July
    // by the monthly events 1C74440 for the cities its roll picks (풍작) and read by the
    // grain income 17A71B0. No game accessor; read and changed here.
    if (index == std::size(city)) {
      maximum = 1;
      break;
    }

    // 병역인구 (the people a city can still draft, shown under its soldiers): city +C8, at most 3,000,000.
    // It comes after Harvest so that the numbers before it stay as they were. 17037C0 is what the game's
    // own recruiting takes from it with (182 6568).
    if (index == std::size(city) + 1) {
      get = 0x1712300;
      set = 0x1712760;
      add = 0x17037C0;
      maximum = 3000000;
      break;
    }

    if (index >= std::size(city))
      return static_cast<int>(Status::InvalidApi);

    get = city[index].get;
    set = city[index].set;
    add = city[index].add;
    maximum = city[index].maximum;
    break;

  case 8: // District sentiment.
    if (index < 1 || index > 10)
      return static_cast<int>(Status::InvalidApi);

    maximum = 100;
    break;
  case 9: // Inspection cost in action points.
    if (!reading || !is_inspection_action(index))
      return static_cast<int>(Status::InvalidApi);

    break;
  case 10: // 충성: PersonData +EC. The setter clamps to 100.
    if (index != 0)
      return static_cast<int>(Status::InvalidApi);

    get = 0x1711CE0;
    set = 0x1711CF0;
    maximum = 100;
    break;

  case 12: // Mod loyalty penalty 0..100, taken off the game's loyalty calculation (loyalty_services.inl).
    // index 1 = restore a saved penalty: the saved loyalty already has it taken off, so leave loyalty alone.
    if (index > 1 || (reading && index) || (!reading && !loyalty_calculation_hook.original))
      return static_cast<int>(Status::InvalidApi);

    maximum = 100;
    break;

  case 13: // Friendship 0..100 of this city's force toward force `index` (ForceData +D0 + force id). Read only.
    // Measured: the game's own editor setting 77 between forces 1 and 2 wrote +D2 of force 1 and +D1 of force 2.
    if (!reading || index < 1 || index > 51)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 14: // 전략P: the council commands an officer may still give (see the read below).
    if (index != 0)
      return static_cast<int>(Status::InvalidApi);

    maximum = 15;
    break;
  case 15: // 특권: the protagonist's privileges (root +EA). A write may only spend them.
    if (index != 0)
      return static_cast<int>(Status::InvalidApi);

    maximum = 255;
    break;
  case 16: // 상주: 0 = the protagonist's petitions left (root +7229), 1 = whether the 상주 tab is on (read only).
    if (index > 1 || (index == 1 && !reading))
      return static_cast<int>(Status::InvalidApi);

    maximum = 4;
    break;
  case 17: // The game's date (root +72D0: year, month << 16), read through any officer.
    if (!reading || index)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 18: // Whether this city's force stands with the force owning city `index` (ai_allied: one force, ally or coalition). Read only.
    if (!reading || index < 1 || index > native_max_city_id())
      return static_cast<int>(Status::InvalidApi);

    break;
  case 19: // 친밀 toward officer `index`, written as 친밀 + 30 (relation_services.inl).
    maximum = 130;
    break;
  case 20: // 의형제 1 / 배우자 2 / 원수 3 with officer `index`; a write bonds 1 or 2, +0x100 with the game's notice
           // and scene (relation_services.inl).
    if (!reading && (request.value & 0xFF) != 1 && (request.value & 0xFF) != 2 || (request.value & ~0x1FFu) != 0)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 21: // How many relations of kind `index` (1..3) this officer has. Read only.
    if (!reading || index < 1 || index > 3)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 22: // 성별: 0 male. Read only.
    if (!reading || index)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 23: // 1 when this city's 시설 9 is the protagonist's 자택 (0x17ABB60), 0 when it is an inn (여관). Read only.
    if (!reading || index)
      return static_cast<int>(Status::InvalidApi);

    break;
  case 11: // Adjacent city link 0..5 (CityData +20, see ai_services.inl); 0 when empty.
    if (!reading || index >= 6)
      return static_cast<int>(Status::InvalidApi);

    break;
  }

  if ((adding && !add) || (!reading && !adding && static_cast<std::uint64_t>(request.value) > maximum) ||
      (!reading && !adding && request.kind == 7 && !set && index != std::size(city)) ||
      ((request.kind == 1 || request.kind == 2) && index != 0))
    return static_cast<int>(Status::InvalidApi);

  WorldEntityBinding binding{};
  const auto status =
      invoke_world_service(request.kind == 7 || request.kind == 8 || request.kind == 11 || request.kind == 13 ||
                                               request.kind == 18 || request.kind == 23
                                               ? Operation::ResolveCity : Operation::ResolveOfficer,
                                           target, static_cast<std::int64_t>(request.session), &binding,
                                           sizeof(binding));
  if (*status <= 0)
    return *status == 0 ? static_cast<int>(Status::InvalidBinding) : *status;

  auto *record = reinterpret_cast<void *>(binding.memory.address);
  const auto value = static_cast<unsigned>(request.value);

  if (request.kind == 23)
    return reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x17ABB60)(record) ? 1 : 0;

  if (const auto relation = relation_entity_value(request.kind, index, reading, value, request.session, record))
    return *relation;

  if (request.kind == 0 || request.kind == 4 || request.kind == 5) {
    const auto getter = native_ui_module + (request.kind == 0 ? 0x17118D0 : request.kind == 4 ? 0x1713280 : 0x1713150);
    const auto setter = native_ui_module + (request.kind == 0 ? 0x17118F0 : request.kind == 4 ? 0x17133C0 : 0x17131E0);
    if (!reading)
      reinterpret_cast<void (*)(void *, std::uint8_t, std::uint8_t)>(setter)(
          record, static_cast<std::uint8_t>(value), static_cast<std::uint8_t>(index));

    return reinterpret_cast<std::uint8_t (*)(void *, std::uint8_t)>(getter)(record, static_cast<std::uint8_t>(index));
  }

  if (request.kind == 6) {
    if (!reading) {
      Personality personality{};
      if (value && invoke_engine(Operation::GetPersonality, value, 0, &personality, sizeof(personality),
                                 request.session) != 1)
        return static_cast<int>(Status::InvalidBinding);
      reinterpret_cast<void (*)(void *, void *, unsigned)>(native_ui_module + 0x1711940)(
          record, reinterpret_cast<void *>(personality.memory.address), index);
    }

    auto *personality = reinterpret_cast<void *(*)(void *, unsigned)>(native_ui_module + 0x1711920)(record, index);
    std::uint16_t id = 0;
    SIZE_T copied = 0;
    if (personality && !s8::platform::windows::read_self(static_cast<std::byte *>(personality) + 8,
                                        &id, sizeof(id), &copied))
      return static_cast<int>(Status::InvalidBinding);

    return id;
  }

  if (request.kind == 7 && index == std::size(city)) {
    auto &flags = *reinterpret_cast<std::uint16_t *>(static_cast<std::byte *>(record) + 0x120);
    if (!reading)
      flags = value ? flags | 0x10 : flags & ~0x10;
    return (flags & 0x10) ? 1 : 0;
  }

  if (request.kind == 13) {
    auto *force = reinterpret_cast<std::byte *(*)(void *)>(native_ui_module + 0x17121D0)(record);
    return force ? native_field<std::uint8_t>(force, 0xD0 + index) : 0;
  }

  if (request.kind == 18) {
    void *world = ai_world();
    void *other =
        world ? native_field<void *>(world, native_city_offset() + static_cast<std::size_t>(index) * 8) : nullptr;
    void *ours = ai_force_of(record), *theirs = other ? ai_force_of(other) : nullptr;

    return ours && theirs && ai_allied(ours, theirs) ? 1 : 0;
  }

  if (request.kind == 14) {
    // OfficerData +ED, at most 15. 192A140 takes one per council command in the ordinary (통상) tab.
    // In the 상주 tab (root +7280) the game takes a petition (root +7229) instead and sets root +7281, after
    // which 1D08780 leaves the council menu hidden for the petition scene. Never touch those here.
    auto &points = native_field<std::uint8_t>(record, 0xED);
    if (!reading)
      points = static_cast<std::uint8_t>(std::min(value, 15u));
    return points;
  }

  if (request.kind == 17) {
    auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    return root ? static_cast<int>(native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF)
                : static_cast<int>(Status::InvalidBinding);
  }

  if (request.kind == 16) {
    void leave_petition_row();
    auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    if (!root || native_field<void *>(root, 0xE0) != record)
      return static_cast<int>(Status::InvalidBinding);
    if (index == 1)
      return native_field<std::uint8_t>(root, 0x7280) ? 1 : 0;

    auto &petitions = native_field<std::uint8_t>(root, 0x7229);
    if (!reading) {
      // The game's own petition (192A140) also sets root +7281, and 1D08780 then hands the council to the
      // petition scene instead of bringing the menu back. A mod has no such scene, so +7281 stays clear and
      // the tab stays where it is: clearing +7280 here leaves the 상주 command row under a 통상 tab, because
      // only the game's tab switch (1636320) rebuilds the row. The one exception is the last petition, where
      // a tab left on would let 192A140 run further commands without taking anything: the tab goes back to
      // 통상 and the row is swapped with it.
      petitions = static_cast<std::uint8_t>(value);
      if (!petitions && native_field<std::uint8_t>(root, 0x7280)) {
        native_field<std::uint8_t>(root, 0x7280) = 0;
        leave_petition_row();
      }
    }

    return petitions;
  }

  if (request.kind == 15) {
    auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    if (!root || native_field<void *>(root, 0xE0) != record)
      return static_cast<int>(Status::InvalidBinding);

    auto &privileges = native_field<std::uint8_t>(root, 0xEA);
    if (!reading) {
      if (value > privileges)
        return static_cast<int>(Status::InvalidApi);
      // 17275E0 takes one and keeps the game's usage counter and notices; never decrement the byte here.
      for (unsigned left = privileges - value; left && privileges; --left)
        reinterpret_cast<void (*)()>(native_ui_module + 0x17275E0)();
    }

    return privileges;
  }

  if (request.kind == 11) {
    auto *link = native_field<std::byte *>(record, 0x20 + index * sizeof(void *));
    if (!link)
      return 0;
    if (native_field<std::uintptr_t>(link, 0) != native_ui_module + 0x2689638)
      return static_cast<int>(Status::InvalidBinding);

    return native_field<std::uint8_t>(link, 8);
  }

  if (request.kind == 12) {
    const int previous = loyalty_penalty(binding.id);
    if (!reading && static_cast<int>(value) != previous) {
      set_loyalty_penalty(binding.id, static_cast<int>(value));
      if (index == 1)
        return loyalty_penalty(binding.id);

      // Show it now instead of at the game's next recalculation.
      const int current = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1711CE0)(record);
      if (current > 0)
        reinterpret_cast<void (*)(void *, std::uint8_t)>(native_ui_module + 0x1711CF0)(
            record, static_cast<std::uint8_t>(std::clamp(current + previous - static_cast<int>(value), 0, 100)));
    }

    return loyalty_penalty(binding.id);
  }

  if (request.kind == 10) {
    if (!reading)
      reinterpret_cast<void (*)(void *, std::uint8_t)>(native_ui_module + set)(record,
        static_cast<std::uint8_t>(value));
    return reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + get)(record);
  }

  if (request.kind == 8 || request.kind == 9) {
    auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    if (request.kind == 8) {
      auto &sentiment = reinterpret_cast<std::uint8_t *>(root + 0x148)[(binding.id - 1) * 11 + index - 1];
      if (!reading)
        sentiment = static_cast<std::uint8_t>(value);
      return sentiment;
    }

    void *action = native_field<void *>(root, 0x5469E0 + index * sizeof(void *));
    return reinterpret_cast<int (*)(void *, void *, std::uint8_t)>(native_ui_module + 0x179CAA0)(
        action, record, 0);
  }

  if (adding)
    reinterpret_cast<void (*)(void *, std::int32_t)>(native_ui_module + add)(record,
      static_cast<std::int32_t>(request.value));
  else if (!reading)
    reinterpret_cast<void (*)(void *, unsigned)>(native_ui_module + set)(record, value);
  return reinterpret_cast<unsigned (*)(void *)>(native_ui_module + get)(record);
}
