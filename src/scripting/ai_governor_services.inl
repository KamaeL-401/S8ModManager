game::NativePatchGroup ai_governor_employ_patches{};
game::NativePatchGroup ai_governor_schemes_patches{};

// 1.17의 257E10. 명령마다 다시 확인해야 앞 명령에서 행동을 마친 태수가 빠진다.
void *ai_solo_governor(void *city) {
  auto *world = ai_world();
  if (!world || !ai_is_city(world, city))
    return nullptr;

  auto *governor = native_field<void *>(city, 0x98);
  auto *force = ai_force_of(city);
  if (!force || !ai_alive(governor) || native_field<void *>(governor, 0x20) != city ||
      native_field<void *>(governor, 0x18) != force || native_field<std::uint8_t>(force, 0x1E0) ||
      (native_field<std::uint8_t>(force, 0x288) & 4) || (native_field<std::uint8_t>(governor, 0x320) & 1) ||
      !native_field<std::uint8_t>(governor, 0xED))
    return nullptr;

  if (auto *player = native_field<void *>(world, 0xE0)) {
    auto *role = native_field<void *>(player, 0x10);
    if (player == governor || native_field<void *>(player, 0x20) == city ||
        (role && native_field<std::uint8_t>(role, 8) == 2 &&
         native_field<void *>(player, 0x98) == native_field<void *>(city, 0x90)))
      return nullptr;
  }

  std::uint8_t reason = 0xFF;
  return reinterpret_cast<bool (*)(void *, std::uint8_t *, std::uint16_t, int)>(native_ui_module + 0x1933340)(
             governor, &reason, 0xFFFF, 0) ? governor : nullptr;
}

constexpr std::array<std::uintptr_t, 6> ai_governor_calls{0x145D51F, 0x145D537, 0x145D54F, 0x145D567,
    0x145D577, 0x145D58B};
constexpr std::array<std::uintptr_t, 6> ai_governor_tasks{0x1456160, 0x1455A30, 0x1455360, 0x1457B80,
    0x1456ED0, 0x14541F0};

template <std::size_t Task>
void ai_governor_command(void *self, void *actor, void *third, void *fourth, void *fifth) {
  const auto invoke = [&](void *pool) {
    const auto address = native_ui_module + ai_governor_tasks[Task];
    if constexpr (Task < 4)
      reinterpret_cast<void (*)(void *, void *, void *, void *, void *)>(address)(self, actor, third, pool, fifth);
    else
      reinterpret_cast<void (*)(void *, void *, void *, void *)>(address)(self, actor, pool, fourth);
  };

  auto *pool = Task < 4 ? fourth : third;
  if (!pool || native_field<std::uintptr_t>(pool, 0) != native_ui_module + 0x2578A30) {
    invoke(pool);
    return;
  }

  bool occupied = false;
  ai_list_items(pool, [&](void *) { occupied = true; });
  if (occupied) {
    invoke(pool);
    return;
  }

  if (!actor)
    return;

  auto *city = Task == 5 ? native_field<void *>(actor, 0x20) : actor;
  auto *governor = ai_solo_governor(city);
  if (!governor || (Task == 5 && governor != actor))
    return;

  // 원작의 목록 생성·회수 함수를 사용하고 원래 부하 목록과 행동 비용 인수를 보존한다.
  std::array<std::uintptr_t, 2> solo{native_ui_module + 0x2578A30, 0};
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10D10)(solo.data());
  if (!solo[1])
    return;

  ai_list_add(solo.data(), governor);
  bool added = false;
  ai_list_items(solo.data(), [&](void *item) { added = item == governor; });
  if (added)
    invoke(solo.data());
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10A20)(solo.data());
}

template <std::size_t Task>
void ai_governor_pair(void *self, void *actor, void *pool, void *cost) {
  ai_governor_command<Task>(self, actor, pool, cost, nullptr);
}

bool set_ai_governor_commands(game::NativePatchGroup &group, bool enabled, bool employ) {
  if (group.count)
    return game::set_native_patch_group(group, enabled);
  if (!enabled)
    return true;

  const std::array<std::uintptr_t, 6> callbacks{
      reinterpret_cast<std::uintptr_t>(&ai_governor_command<0>),
      reinterpret_cast<std::uintptr_t>(&ai_governor_command<1>),
      reinterpret_cast<std::uintptr_t>(&ai_governor_command<2>),
      reinterpret_cast<std::uintptr_t>(&ai_governor_command<3>),
      reinterpret_cast<std::uintptr_t>(&ai_governor_pair<4>), reinterpret_cast<std::uintptr_t>(&ai_governor_pair<5>)};

  game::NativePatchGroup pending{};
  const auto relay = platform::windows::allocate_code_near(native_ui_module + ai_governor_calls[0], 4096);
  if (!relay)
    return false;

  bool ok = true;
  if (!employ) {
    const auto gate = native_ui_module + 0x145D442;
    constexpr auto original = game::native_hex("0F8424010000");

    // 부하가 있으면 원래 경로로, 빈 경우에만 도시(RBX)의 태수를 확인한 뒤 목표를 고른다.
    const auto check = relay + 128;
    auto code = game::native_hex("0F85000000004889D948B80000000000000000FFD04885C00F8400000000E900000000");
    ok = game::native_bytes_match(gate, original) &&
         game::put_native_rel32(code, 2, check + 2, gate + 6) &&
         game::put_native_pointer(code, 11, reinterpret_cast<std::uintptr_t>(&ai_solo_governor)) &&
         game::put_native_rel32(code, 26, check + 26, native_ui_module + 0x145D56C) &&
         game::put_native_rel32(code, 31, check + 31, gate + 6) &&
         game::append_native_branch(pending, gate, check, original);
    if (ok)
      std::memcpy(reinterpret_cast<void *>(check), code.data(), code.size());
  }

  for (std::size_t task = employ ? 5 : 0; ok && task < (employ ? 6u : 5u); ++task) {
    const auto site = native_ui_module + ai_governor_calls[task];
    const auto stub = relay + task * 16;
    auto call = game::native_hex("E800000000");
    auto jump = game::native_hex("FF25000000000000000000000000");
    ok = game::put_native_rel32(call, 1, site + 1, native_ui_module + ai_governor_tasks[task]) &&
         game::native_bytes_match(site, call) && game::put_native_pointer(jump, 6, callbacks[task]) &&
         game::append_native_branch(pending, site, stub, call, std::byte{0xE8});
    if (ok)
      std::memcpy(reinterpret_cast<void *>(stub), jump.data(), jump.size());
  }

  if (!ok || !FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(relay), 4096)) {
    platform::windows::free_code(relay);
    group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
    return false;
  }

  group = pending;
  return game::set_native_patch_group(group, true);
}

bool set_ai_governor_employ(bool enabled) {
  return set_ai_governor_commands(ai_governor_employ_patches, enabled, true);
}

bool set_ai_governor_schemes(bool enabled) {
  return set_ai_governor_commands(ai_governor_schemes_patches, enabled, false);
}
