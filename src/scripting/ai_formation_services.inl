game::NativePatchGroup ai_formation_equipment_patches{};
std::uintptr_t ai_formation_equipment_cave = 0;

struct AiCandidateArmy {
  void *army = nullptr;
  int cheapest = -1;
  int reserved = 0;
};

thread_local AiCandidateArmy ai_candidates;

int ai_deputy_candidate(void *officer, void *skill, void *row) {
  const auto aptitude =
      reinterpret_cast<std::uint8_t (*)(void *, void *, void *, void *)>(native_ui_module + 0x1790DB0);
  const int level = aptitude(officer, skill, nullptr, nullptr);
  if (!ai_candidates.army)
    return level;

  auto *leader = native_field<void *>(row, 0x30);
  if (!ai_alive(leader))
    return level;

  const auto id = native_field<std::uint16_t>(leader, 8);
  if (id >= 0x1005 && id <= 0x103B)
    return level;

  // 원작의 비교 레지스터에는 최초에 대장 적성만 들어 있다. 후보 점수도 같은 기준으로 거른다.
  const int threshold = aptitude(leader, skill, nullptr, nullptr);
  auto *command = native_field<void *>(ai_world(), 0x583DC0);
  bool valid = ai_alive(command) && native_field<std::uint8_t>(command, 8) < 0x97;
  int previous = 0;

  for (int rank = 1; valid && rank <= 3; ++rank) {
    const int bonus = native_field<std::int16_t>(command, 2 + rank * 16);
    valid = bonus >= previous;
    previous = bonus;
  }

  if (!valid)
    return level > threshold ? level * 100000000 : 0;

  const auto strengths = [&](void *person) {
    const int rank = std::min<int>(3, aptitude(person, command, nullptr, nullptr));
    const int bonus = rank ? native_field<std::int16_t>(command, 2 + rank * 16) : 0;
    int trait = 0;

    for (int slot = 0; slot < 3 && trait < 3; ++slot) {
      auto *entry = native_field<void *>(person, 0x88 + slot * 8);
      if (!ai_alive(entry))
        continue;
      for (int k = 0; k < 6; ++k)
        if (native_field<std::uint16_t>(entry, 0xA + k * 6) == 0x93)
          trait = std::max<int>(trait, native_field<std::uint16_t>(entry, 0xC + k * 6));
    }

    return std::pair{bonus, trait};
  };

  int command_best = 0, trait_best = 0;
  for (int k = 0; k < 3; ++k)
    if (auto *member = native_field<void *>(row, 0x30 + k * 8)) {
      const auto [bonus, trait] = strengths(member);
      command_best = std::max(command_best, bonus);
      trait_best = std::max(trait_best, trait);
    }

  const auto [bonus, trait] = strengths(officer);
  const int gain = std::max(0, bonus - command_best) + std::max(0, trait - trait_best);
  const int effective = gain > 0 ? std::max(threshold, level) : level;
  const int score = (effective * 100000 + std::min(gain, 99996)) * 1000 +
                    std::clamp(native_field<int>(officer, 0x368), 0, 999);

  return score > threshold * 100000000 ? score : 0;
}

// R12D is the live budget after the game's base costs. Only the original march owns it.
int ai_hold_weapons(int budget, void *army) {
  if (!ai_candidates.army || army != ai_candidates.army || budget <= 0)
    return budget;

  auto *map = reinterpret_cast<void *(*)(void *, void *, std::uint8_t)>(native_ui_module + 0x17A5940)(
      native_field<void *>(army, 0), native_field<void *>(army, 0x10), 0);
  const int kind = ai_alive(map) ? native_field<std::uint8_t>(map, 8) : 24;
  if (kind >= 24 || !(ai_weapon_battlefields & (1u << kind)))
    return budget;

  auto *force = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x189DE40)(army);
  const auto research = native_field<std::uint16_t>(force, 0x1E8);
  const auto cost = reinterpret_cast<std::int64_t (*)(void *, void *, void *, void *)>(native_ui_module + 0x17BB7D0);
  std::int64_t cheapest = INT64_MAX;

  for (int id = 1; id <= 16; ++id) {
    if (!(research & (1u << (id - 1))))
      continue;
    auto *weapon = native_field<void *>(ai_world(), 0x588E48 + id * 8);
    if (ai_alive(weapon))
      cheapest = std::min(cheapest, cost(force, nullptr, weapon, nullptr));
  }

  if (cheapest == INT64_MAX || cheapest <= 0)
    return budget;

  int units = 0;
  for (int i = 0; i < 10; ++i) {
    auto *row = static_cast<std::byte *>(army) + 0x48 * i;
    units += native_field<void *>(row, 0x30) && native_field<int>(row, 0x58) > 0;
  }

  ai_candidates.cheapest = static_cast<int>(cheapest);
  ai_candidates.reserved = static_cast<int>(std::min<std::int64_t>(budget, units * cheapest));
  return budget - ai_candidates.reserved;
}

int ai_return_weapons(int budget, void *army) {
  return army == ai_candidates.army ? budget + std::exchange(ai_candidates.reserved, 0) : budget;
}

std::int64_t ai_weapon_candidate(void *force, void *row, void *weapon, int budget) {
  const auto cost = reinterpret_cast<std::int64_t (*)(void *, void *, void *, void *)>(native_ui_module + 0x17BB7D0);
  const auto price = cost(force, nullptr, weapon, nullptr);
  auto *army = ai_candidates.army;
  const auto cheapest = ai_candidates.cheapest;
  if (!army || cheapest <= 0)
    return price;

  int later = 0;
  auto *end = static_cast<std::byte *>(army) + 10 * 0x48;
  for (auto *next = static_cast<std::byte *>(row) + 0x48; next < end; next += 0x48)
    later += native_field<void *>(next, 0x30) && native_field<int>(next, 0x58) > 0;

  return price + later * cheapest <= budget ? price : INT32_MAX;
}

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
  constexpr auto checks =
      game::native_hex(
        "4883BCCD98000000000F852E00000083BCCDC0000000000F85200000004883BCCDB8000000000F8511000000415B9DFF2500000000");
  std::array<std::byte, 32 + checks.size()> code;

  std::uintptr_t skip;
  if (!platform::windows::read_memory(stub, code) ||
      !platform::windows::read_memory(stub + code.size(), std::as_writable_bytes(std::span(&skip, 1))) ||
      !std::equal(head.begin(), head.end(), code.begin()) ||
      !std::equal(checks.begin(), checks.end(), code.begin() + 32))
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
      std::uint8_t mask = 0;
      if (platform::windows::read_memory(native_ui_module + 0x145AC70, std::as_writable_bytes(std::span(&mask, 1))))
        ai_weapon_battlefields = 0xA01BA4u | (mask & 0x40u) << 16; // 치트가 넓힌 만큼만 따른다.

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
    // 방랑군 출진(1459B70)의 같은 검사. 편성은 RBP+48, 대장은 +78, 병기는 +98 이다.
    auto roaming = game::native_hex("8BC6488D0CC04883BCCD78000000000F8400000000E900000000");

    // R13 = army + 0x48 * unit, R12D = remaining gold at the weapon call.
    auto deputy = game::native_hex("4D89E848B80000000000000000FFE0");
    auto weapon = game::native_hex("4C89EA4589E148B80000000000000000FFE0");
    auto pick = game::native_hex("E8000000008BC890");

    // Pass R12D and R15, restore the displaced instructions and their flags before rejoining.
    auto hold = game::native_hex("4489E14C89FA48B80000000000000000FFD04189C4418B47204084F6E900000000");
    auto release = game::native_hex("4489E14C89FA48B80000000000000000FFD04189C441837F2001E900000000");
    const auto before = native_ui_module + 0x1464375;
    const auto after = native_ui_module + 0x14645EE;
    const auto deputy_site = native_ui_module + 0x1463DF6;
    const auto roaming_site = native_ui_module + 0x145A1AF;

    // 병기를 갖추는 전장에 22번을 더한다. 게임의 두 검사와 우리 편성이 같은 값을 본다.
    constexpr auto fields = game::native_hex("B9A41BA000"), wider = game::native_hex("B9A41BE000");
    game::NativePatchGroup pending{};
    if (!game::put_native_rel32(code, 17, cave + 17, native_ui_module + 0x145ACB0) ||
        !game::put_native_rel32(code, 22, cave + 22, native_ui_module + 0x145AC8E) ||
        !game::put_native_rel32(roaming, 17, cave + 0x140 + 17, native_ui_module + 0x145A1CF) ||
        !game::put_native_rel32(roaming, 22, cave + 0x140 + 22, roaming_site + 6) ||
        !game::put_native_pointer(deputy, 5, reinterpret_cast<std::uintptr_t>(&ai_deputy_candidate)) ||
        !game::put_native_pointer(weapon, 8, reinterpret_cast<std::uintptr_t>(&ai_weapon_candidate)) ||
        !game::put_native_rel32(pick, 1, deputy_site + 1, cave + 0x40) ||
        !game::put_native_pointer(hold, 8, reinterpret_cast<std::uintptr_t>(&ai_hold_weapons)) ||
        !game::put_native_pointer(release, 8, reinterpret_cast<std::uintptr_t>(&ai_return_weapons)) ||
        !game::put_native_rel32(hold, 29, cave + 0xC0 + 29, before + 7) ||
        !game::put_native_rel32(release, 27, cave + 0x100 + 27, after + 5) ||
        (std::memcpy(reinterpret_cast<void *>(cave), code.data(), code.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x40), deputy.data(), deputy.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x80), weapon.data(), weapon.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0xC0), hold.data(), hold.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x100), release.data(), release.size()),
         std::memcpy(reinterpret_cast<void *>(cave + 0x140), roaming.data(), roaming.size()),
         !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(cave), 0x140 + roaming.size())) ||
        !game::append_native_branch(pending, before, cave + 0xC0, game::native_hex("418B47204084F6")) ||
        !game::append_native_branch(pending, after, cave + 0x100, game::native_hex("41837F2001")) ||
        !game::append_native_branch(pending, address, cave, original) ||
        !game::append_native_branch(pending, roaming_site, cave + 0x140, game::native_hex("8BC6488D0CC0")) ||
        !game::append_native_patch(pending, native_ui_module + 0x145AC6D, fields, wider) ||
        !game::append_native_patch(pending, native_ui_module + 0x145A197, fields, wider) ||
        !game::append_native_patch(pending, deputy_site, game::native_hex("E8B5CF32000FB6C8"), pick) ||
        !game::append_native_branch(pending, native_ui_module + 0x1464705, cave + 0x80,
                                    game::native_hex("E8C6703500"), std::byte{0xE8})) {
      platform::windows::free_code(cave);
      group.last_result = platform::windows::CodePatchResult::WriteFailed;
      return false;
    }

    group = std::move(pending);
    ai_formation_equipment_cave = cave;
  }

  const bool done = game::set_native_patch_group(group, enabled);
  if (done)
    ai_weapon_battlefields = enabled ? 0xE01BA4u : 0xA01BA4u;
  return done;
}

bool ai_refine_formation(void *army, bool final_pass = false) {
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
  const bool required = map < 24 && ((ai_weapon_battlefields >> map) & 1) != 0;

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

  if (remaining < 0) {
    ai_note_weapon_spending(city, force, std::int64_t{gold} - base_cost, -remaining);
    return false;
  }

  std::int64_t unaffordable = 0;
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
        } else {
          unaffordable += extra_weapon - remaining;
        }
      }
    }
  }

  if (final_pass)
    ai_note_weapon_spending(city, force, std::int64_t{gold} - base_cost - remaining, unaffordable);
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
      if (officers[deputy])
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
      if (a == b || (final_pass && (!*deputies[first].field || !*deputies[second].field)))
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
