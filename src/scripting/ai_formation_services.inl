game::NativePatchGroup ai_formation_equipment_patches{};
std::uintptr_t ai_formation_equipment_cave = 0;

// 통합치트 1.17 은 같은 자리에 같은 일을 하는 검사(장수·병사·병기가 모두 빈 부대는 145ACB0 으로 건너뜀)를 먼저 건다.
// 그 코드가 맞을 때만 자리를 맡기고 우리 패치는 넣지 않는다.
bool ai_formation_equipment_guarded(std::uintptr_t address) {
  constexpr auto jump = game::native_hex("E9");
  constexpr auto rest = game::native_hex("90");
  if (!game::native_bytes_match(address, jump) || !game::native_bytes_match(address + 5, rest))
    return false;
  std::int32_t relative;
  std::memcpy(&relative, reinterpret_cast<const void *>(address + 1), sizeof relative);
  const std::uintptr_t stub = address + 5 + relative;
  constexpr auto head = game::native_hex("8BC3488D0CC09C415349BB");
  constexpr auto checks = game::native_hex("4883BCCD98000000000F852E00000083BCCDC0000000000F85200000004883BCCDB8000000000F8511000000415B9DFF2500000000");
  std::array<std::byte, 32 + checks.size()> code;
  std::uintptr_t skip;
  if (!platform::windows::read_memory(stub, code) ||
      !platform::windows::read_memory(stub + code.size(), std::as_writable_bytes(std::span(&skip, 1))) ||
      !std::equal(head.begin(), head.end(), code.begin()) || !std::equal(checks.begin(), checks.end(), code.begin() + 32))
    return false;
  return skip == native_ui_module + 0x145ACB0;
}

bool set_ai_formation_equipment(bool enabled) {
  auto &group = ai_formation_equipment_patches;
  if (!group.count) {
    if (!enabled)
      return true;
    constexpr auto original = game::native_hex("8BC3488D0CC0");
    const auto address = native_ui_module + 0x145AC88;
    if (ai_formation_equipment_guarded(address)) {
      static std::once_flag noted;
      std::call_once(noted, [] { log_trait(L"인공지능 군량 맞춤: 빈 부대 검사는 통합치트 것을 씀"); });
      return true;
    }
    if (!game::native_bytes_match(address, original)) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }
    const auto cave = platform::windows::allocate_code_near(address, 0x1000);
    if (!cave) {
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }
    // Replay the index calculation. Empty leader slots skip to INC EBX; active
    // slots continue through the original weapon pointer and liveness checks.
    auto code = game::native_hex("8BC3488D0CC04883BCCD98000000000F8400000000E900000000");
    if (!game::put_native_rel32(code, 17, cave + 17, native_ui_module + 0x145ACB0) ||
        !game::put_native_rel32(code, 22, cave + 22, native_ui_module + 0x145AC8E) ||
        (std::memcpy(reinterpret_cast<void *>(cave), code.data(), code.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), code.size())) ||
        !game::append_native_branch(group, address, cave, original)) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }
    ai_formation_equipment_cave = cave;
  }
  return game::set_native_patch_group(group, enabled);
}

bool ai_refine_formation(void *army) {
  void *world = ai_world();
  void *city = native_field<void *>(army, 0);
  if (!ai_is_city(world, city))
    return true;
  void *force = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x189DE40)(army);
  if (!ai_alive(city) || !ai_alive(force))
    return true;
  void *player = native_field<void *>(world, 0xE0);
  if (ai_alive(player) && force == native_field<void *>(player, 0x18))
    return true;

  using Cost = std::int64_t (*)(void *, void *, void *, void *);
  const auto cost = reinterpret_cast<Cost>(native_ui_module + 0x17BB7D0);
  const auto gold = reinterpret_cast<std::uint32_t (*)(void *)>(native_ui_module + 0x189DEB0)(army);
  const auto base_cost = reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x194CCE0)(force);
  std::int64_t remaining = static_cast<std::int64_t>(gold) - base_cost;
  void *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  const auto soldiers_per_purchase = native_field<std::int32_t>(settings, 0x520);
  void *target = native_field<void *>(army, 0x10);
  void *battlefield = ai_alive(target)
      ? reinterpret_cast<void *(*)(void *, void *, std::uint8_t)>(native_ui_module + 0x17A5940)(city, target, 0)
      : nullptr;
  const auto map = ai_alive(battlefield) ? native_field<std::uint8_t>(battlefield, 8) : std::uint8_t{0xFF};
  const bool required = map < 24 && ((0xA01BA4u >> map) & 1) != 0;

  void *cheapest_weapon = nullptr;
  std::int64_t weapon_cost = INT64_MAX;
  const auto research = native_field<std::uint16_t>(force, 0x1E8);
  for (int id = 1; id <= 20; ++id) {
    if (!(research & (1u << (id - 1))))
      continue;
    void *weapon = native_field<void *>(world, 0x588E48 + id * 8);
    if (ai_alive(weapon)) {
      const auto price = cost(force, nullptr, weapon, nullptr);
      if (price < weapon_cost) {
        cheapest_weapon = weapon;
        weapon_cost = price;
      }
    }
  }
  if (required && !cheapest_weapon)
    return false;

  struct Slot {
    std::byte *unit = nullptr;
    void *troop = nullptr;
    void *weapon = nullptr;
    std::int64_t troop_cost = 0;
    std::int32_t purchases = 0;
  };
  std::array<Slot, 10> slots{};
  // 1465870 returns the same researched troop types the original formation uses.
  struct TroopChoices { void **begin = nullptr, **end = nullptr, **capacity = nullptr; } choices;
  reinterpret_cast<void (*)(TroopChoices *, void *)>(native_ui_module + 0x1465870)(&choices, force);
  for (std::size_t index = 0; index < slots.size(); ++index) {
    auto *unit = static_cast<std::byte *>(army) + 0x30 + index * 0x48;
    const auto soldiers = native_field<std::int32_t>(unit, 0x28);
    if (!ai_alive(native_field<void *>(unit, 0)) || soldiers <= 0)
      continue;
    auto &slot = slots[index];
    slot.unit = unit;
    slot.troop = native_field<void *>(unit, 0x18);
    // 1464554 performs signed integer division before the rounding helper.
    slot.purchases = soldiers / soldiers_per_purchase;
    slot.troop_cost = cost(force, slot.troop, nullptr, nullptr) * slot.purchases;
    const auto category = native_field<std::uint8_t>(slot.troop, 0x10);
    for (auto **entry = choices.begin; entry != choices.end; ++entry) {
      if (native_field<std::uint8_t>(*entry, 0x10) != category)
        continue;
      const auto price = cost(force, *entry, nullptr, nullptr) * slot.purchases;
      if (price < slot.troop_cost) {
        slot.troop = *entry;
        slot.troop_cost = price;
      }
    }
    remaining -= slot.troop_cost + cost(force, nullptr, nullptr, native_field<void *>(unit, 0x30));
    if (required) {
      slot.weapon = cheapest_weapon;
      remaining -= weapon_cost;
    }
  }
  if (choices.begin) {
    void *allocator = native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)(), 0x28);
    reinterpret_cast<void (*)(void *, void *)>((*static_cast<void ***>(allocator))[11])(allocator, choices.begin);
  }
  if (remaining < 0)
    return false;

  // Restore the original troop upgrades first, then weapons, within the single
  // budget. No city/force resource is altered here; the original march pays it.
  for (auto &slot : slots) {
    if (!slot.unit)
      continue;
    void *original = native_field<void *>(slot.unit, 0x18);
    const auto extra = cost(force, original, nullptr, nullptr) * slot.purchases - slot.troop_cost;
    if (extra <= remaining) {
      slot.troop = original;
      remaining -= extra;
    }
  }
  for (auto &slot : slots) {
    if (!slot.unit)
      continue;
    void *weapon = native_field<void *>(slot.unit, 0x20);
    if (ai_alive(weapon)) {
      const auto id = native_field<std::uint8_t>(weapon, 8);
      if (id >= 1 && id <= 20 && (research & (1u << (id - 1)))) {
        const auto extra_weapon = cost(force, nullptr, weapon, nullptr) - (required ? weapon_cost : 0);
        if (extra_weapon <= remaining) {
          slot.weapon = weapon;
          remaining -= extra_weapon;
        }
      }
    }
  }
  for (const auto &slot : slots) {
    if (!slot.unit)
      continue;
    native_field<void *>(slot.unit, 0x18) = slot.troop;
    native_field<void *>(slot.unit, 0x20) = slot.weapon;
  }

  // Reassign only the deputies already selected by the game. Leaders, commander,
  // officer eligibility and soldier counts remain the original formation's.
  using Aptitude = std::uint32_t (*)(void *, void *, void *, void *);
  const auto aptitude = reinterpret_cast<Aptitude>(native_ui_module + 0x1790DB0);
  struct Deputy { void **field = nullptr; std::size_t slot = 0, officer = 0; };
  std::array<Deputy, 20> deputies{};
  std::array<void *, 20> officers{};
  std::array<std::array<std::uint32_t, 20>, 10> levels{};
  std::array<std::uint32_t, 10> leaders{};
  std::size_t count = 0;
  for (std::size_t index = 0; index < slots.size(); ++index) {
    if (!slots[index].unit)
      continue;
    for (const std::size_t offset : {std::size_t{8}, std::size_t{0x10}}) {
      auto **field = &native_field<void *>(slots[index].unit, offset);
      officers[count] = *field;
      deputies[count] = {field, index, count};
      ++count;
    }
  }
  for (std::size_t index = 0; index < slots.size(); ++index) {
    if (!slots[index].unit)
      continue;
    const auto category = native_field<std::uint8_t>(slots[index].troop, 0x10);
    void *skill = native_field<void *>(world, 0x583D00 + (category + 12) * 8);
    leaders[index] = aptitude(native_field<void *>(slots[index].unit, 0), skill, nullptr, nullptr);
    for (std::size_t deputy = 0; deputy < count; ++deputy)
      levels[index][deputy] = aptitude(officers[deputy], skill, nullptr, nullptr);
  }
  const auto level = [&](std::size_t unit, std::size_t replaced, std::size_t candidate) {
    auto value = leaders[unit];
    for (std::size_t deputy = 0; deputy < count; ++deputy)
      if (deputies[deputy].slot == unit)
        value = std::max(value, levels[unit][deputy == replaced ? candidate : deputies[deputy].officer]);
    return static_cast<std::int64_t>(value) * native_field<std::int32_t>(slots[unit].unit, 0x28);
  };
  struct DeputyScore {
    std::array<std::int32_t, 3> abilities{};
    std::array<std::int64_t, 2> bonuses{};
  };
  const auto evaluate = [&](std::size_t unit, std::size_t replaced, std::size_t candidate) {
    std::array<void *, 2> pair{};
    std::size_t position = 0;
    for (std::size_t deputy = 0; deputy < count; ++deputy)
      if (deputies[deputy].slot == unit)
        pair[position++] = officers[deputy == replaced ? candidate : deputies[deputy].officer];
    struct CompanionSpan { void **data; std::uint64_t count; } companions{pair.data(), pair.size()};
    void *leader = native_field<void *>(slots[unit].unit, 0);
    DeputyScore score{};
    // 145FB10 calls this read-only evaluator for kinds 1, 2 and 3. It includes
    // ability modifiers and the leader/deputy relationship bonus (kind 2).
    const auto ability = reinterpret_cast<std::int32_t (*)(std::uint8_t, void *, CompanionSpan *)>(
        native_ui_module + 0x1E2DAF0);
    for (std::size_t kind = 0; kind < score.abilities.size(); ++kind)
      score.abilities[kind] = ability(static_cast<std::uint8_t>(kind + 1), leader, &companions);

    // Preserve both marginal recruit scores: leader -> first deputy, then
    // leader+first -> second. 145FF00 reads only those two prefix pointers.
    std::array<void *, 2> prefix{leader, nullptr};
    for (std::size_t deputy = 0; deputy < pair.size(); ++deputy) {
      std::array<std::int32_t, 2> flags{};
      reinterpret_cast<void (*)(void **, std::int32_t *, std::int32_t *)>(native_ui_module + 0x145FF00)(
          prefix.data(), &flags[0], &flags[1]);
      if (void *officer = pair[deputy]; officer) {
        for (std::size_t trait = 0; trait < 3; ++trait) {
          void *entry = native_field<void *>(officer, 0x88 + trait * 8);
          if (!ai_alive(entry))
            continue;
          const auto id = native_field<std::uint16_t>(entry, 8);
          if (flags[0] && id == 0x26)
            score.bonuses[0] += native_field<std::int32_t>(settings, 0x4AC);
          if (flags[1] && id == 0x24)
            score.bonuses[1] += native_field<std::int32_t>(settings, 0x4B0);
        }
      }
      prefix[1] = pair[deputy];
    }
    return score;
  };
  std::array<DeputyScore, 10> original_scores{};
  for (std::size_t unit = 0; unit < slots.size(); ++unit)
    if (slots[unit].unit)
      original_scores[unit] = evaluate(unit, count, 0);
  for (std::size_t first = 0; first < count; ++first)
    for (std::size_t second = first + 1; second < count; ++second) {
      const auto a = deputies[first].slot, b = deputies[second].slot;
      if (a == b)
        continue;
      const auto before = level(a, count, 0) + level(b, count, 0);
      const auto after = level(a, first, deputies[second].officer) + level(b, second, deputies[first].officer);
      if (after > before) {
        const auto a_score = evaluate(a, first, deputies[second].officer);
        const auto b_score = evaluate(b, second, deputies[first].officer);
        bool preserves_original = true;
        for (std::size_t kind = 0; kind < a_score.abilities.size(); ++kind)
          preserves_original = preserves_original && a_score.abilities[kind] >= original_scores[a].abilities[kind] &&
                               b_score.abilities[kind] >= original_scores[b].abilities[kind];
        for (std::size_t bonus = 0; bonus < a_score.bonuses.size(); ++bonus)
          preserves_original = preserves_original && a_score.bonuses[bonus] >= original_scores[a].bonuses[bonus] &&
                               b_score.bonuses[bonus] >= original_scores[b].bonuses[bonus];
        if (!preserves_original)
          continue;
        std::swap(deputies[first].officer, deputies[second].officer);
        std::swap(*deputies[first].field, *deputies[second].field);
        original_scores[a] = a_score;
        original_scores[b] = b_score;
      }
    }
  return true;
}
