// 일반 공격이 성립하지 않은 도시의 방랑군 토벌. 출진·비용·전투 처리는 원작에 맡긴다.
using AiLocalMarch = int (*)(void *, void *);
AiLocalMarch ai_local_march = nullptr;

int ai_attack_wandering(void *city) {
  auto *world = ai_world();
  auto *owner = ai_force_of(city);
  if (!world || !owner || owner == ai_player_force(world) || !native_field<std::uint8_t>(owner, 0x204) ||
      native_field<std::uint8_t>(owner, 0x1E0) || (native_field<std::uint8_t>(owner, 0x288) & 4))
    return 0;

  const auto ours = native_field<std::uint8_t>(owner, 8);
  auto **forces = reinterpret_cast<void **>(static_cast<std::byte *>(world) + 0x557390);
  if (!ours || ours > 120 || forces[ours] != owner)
    return 0;

  auto *governor = native_field<void *>(city, 0x98);
  if (!ai_alive(governor))
    return 0;

  void *target = nullptr;
  int lowest = INT_MAX, weakest = INT_MAX;

  for (int id = 1; id <= 120; ++id) {
    auto *other = forces[id];
    if (!other || native_field<std::uintptr_t>(other, 0) != native_ui_module + 0x2688C98 ||
        native_field<std::uint8_t>(other, 8) != id || !native_field<std::uint8_t>(other, 0x204) ||
        !native_field<std::uint8_t>(other, 0x1E0) || (native_field<std::uint8_t>(other, 0x288) & 4) ||
        !native_field<std::uint32_t>(other, 0x1FC))
      continue;

    auto *leader = native_field<void *>(other, 0xC0);
    if (!leader || native_field<void *>(leader, 0x18) != other || native_field<void *>(leader, 0x20) != city ||
        native_field<std::uint8_t>(other, 0x149 + ours) || native_field<std::uint8_t>(owner, 0x149 + id) ||
        ai_allied(other, owner))
      continue;

    const int relation = native_field<std::int8_t>(owner, 0xD0 + id);
    const int defense = reinterpret_cast<int (*)(void *, void *, void *, void *)>(
        native_ui_module + 0x17A4070)(city, city, other, nullptr);
    if (defense > 0 && (relation < lowest || (relation == lowest && defense < weakest))) {
      lowest = relation;
      weakest = defense;
      target = other;
    }
  }

  if (!target)
    return 0;

  const int activity = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x17A5750)(governor);
  auto *settings = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  const int chance = native_field<int>(settings, 0x3A4C) + activity * native_field<int>(settings, 0x3A50);
  if (chance <= 0 || reinterpret_cast<int (*)(int, int, int)>(native_ui_module + 0x125AA0)(100, 0, 0) >= chance)
    return 0;

  return ai_local_march(city, target);
}

// 원작은 출진지와 전장이 같으면 소유 세력을 구별하지 못한다. 이 호출의 복귀 주소로만
// 토벌을 구분한다. 호출자가 확보한 여섯째·일곱째 인수 자리에 상대와 선발 원군 전력을 둔다.
bool set_ai_wandering(bool enabled) {
  auto &group = ai_wandering_patches;
  if (group.count && group.applied == enabled && !group.uncertain)
    return true;
  if (group.count)
    return game::set_native_patch_group(group, enabled);
  if (!enabled)
    return true;

  const auto base = native_ui_module;
  const auto callback = reinterpret_cast<std::uintptr_t>(&ai_attack_wandering);
  if (!platform::windows::retain_callback_module(callback))
    return false;

  const auto cave = platform::windows::allocate_code_near(base + 0x145A6B0, 4096);
  if (!cave)
    return false;

  game::NativePatchGroup pending{};
  std::array<std::byte, 4096> bytes{};
  std::size_t pos = 0;
  bool ok = true;

  const auto emit = [&](auto data) {
    std::copy(data.begin(), data.end(), bytes.begin() + pos);
    pos += data.size();
  };

  const auto rel = [&](std::uintptr_t dest) {
    ok = game::put_native_rel32(bytes, pos, cave + pos, dest) && ok;
    pos += 4;
  };

  const auto jump = [&](std::uintptr_t rva) {
    emit(game::native_hex("E9"));
    rel(base + rva);
  };

  const auto site = [&](std::uintptr_t rva, auto original, bool call = false) {
    ok = ok && game::native_bytes_match(base + rva, original) &&
         game::append_native_branch(pending, base + rva, cave + pos, original,
           call ? std::byte{0xE8} : std::byte{0xE9});
  };

  // (도시, 상대) → 원작 출진(0, 도시, 도시, 0). 호출 직전 스택 정렬은 16바이트.
  emit(game::native_hex("4883EC384889542428C7442430000000004989C84889CA31C94531C9E8"));
  rel(base + 0x145A6B0);
  const auto local_return = cave + pos;
  emit(game::native_hex("4883C438C3"));

  const auto local_only = [&](std::uintptr_t normal) {
    emit(game::native_hex("41534C8D1D"));
    rel(local_return);
    emit(game::native_hex("4C399D38040000415B0F85"));
    rel(base + normal);
  };

  // 공격 실패 시에만 토벌을 시도하고, 불성립이면 원작의 빈 도시 판단으로 이어진다.
  site(0x145C057, game::native_hex("85C07508488BD7"));
  emit(game::native_hex("85C00F85"));
  rel(base + 0x145C063);
  emit(game::native_hex("514150415141524153504883EC204889F948B8"));
  ok = game::put_native_pointer(bytes, pos, callback) && ok;
  pos += 8;
  emit(game::native_hex("FFD04883C4204883C408415B415A415941585985C00F85"));
  rel(base + 0x145C063);
  emit(game::native_hex("488BD7"));
  jump(0x145C05E);

  for (const auto rva : {0x145A782, 0x145A7BC, 0x145B195}) {
    const auto original = rva == 0x145A782 ? game::native_hex("E8497A2B00") :
                          rva == 0x145A7BC ? game::native_hex("E80F7A2B00") : game::native_hex("E836702B00");
    site(rva, original, true);
    local_only(0x17121D0);
    emit(game::native_hex("488B8568040000C3"));
  }

  site(0x145A799, game::native_hex("E832750000"), true);
  local_only(0x1461CD0);
  emit(game::native_hex("B801000000C3"));

  // 출진 묶음의 전장·수비 세력과 편성 대상에 각각 주둔 도시와 방랑군을 전달한다.
  site(0x145A975, game::native_hex("4C897558498BD6"));
  emit(game::native_hex("4C897558498BD6"));
  local_only(0x145A97C);
  emit(game::native_hex("488B856804000048894560"));
  jump(0x145A97C);
  site(0x145A993, game::native_hex("4C8975784C89AD80000000"));
  emit(game::native_hex("4C8975784C89AD80000000"));
  local_only(0x145A99E);
  emit(game::native_hex("488B856804000048898580000000"));
  jump(0x145A99E);

  // 원군 선발에 상대를 넘기고, 원작이 실제 선발한 장수들의 전력만 합산한다.
  site(0x145AAEB, game::native_hex("E8D0310000"), true);
  local_only(0x145DCC0);
  emit(game::native_hex("4C8B95680400004C89542430C744244853384149"));
  jump(0x145DCC0);
  site(0x1461F37, game::native_hex("4889442460"));
  emit(game::native_hex("9C81BD88000000533841497504488B45789D4889442460"));
  jump(0x1461F3C);

  for (const auto rva : {0x145AB50, 0x145AB5A}) {
    const auto power = rva == 0x145AB50 ? 0x17A3CF0 : 0x17A3E10;
    site(rva, rva == 0x145AB50 ? game::native_hex("E89B913400") : game::native_hex("E8B1923400"), true);
    local_only(power);
    emit(game::native_hex("4883EC28E8"));
    rel(base + power);
    emit(game::native_hex("4883C42885C07E06018570040000C3"));
  }

  site(0x145AC42, game::native_hex("4533C0498BD6"));
  emit(game::native_hex("4533C0498BD6"));
  local_only(0x145AC48);
  emit(game::native_hex("31DB"));
  jump(0x145ACB7);
  site(0x145B19A, game::native_hex("4C8BC04C8D4DC0"));
  emit(game::native_hex("4C8BC04C8D4DC0"));
  local_only(0x145B1A1);
  emit(game::native_hex("4531C9498BD64889F1E8"));
  rel(base + 0x17A4070);
  jump(0x145B1AC);
  site(0x145B1AC, game::native_hex("660F6EFB0F5BFF"));
  emit(game::native_hex("660F6EFB0F5BFF"));
  local_only(0x145B1B3);
  emit(game::native_hex("4189DB44039D7004000066410F6EFB0F5BFF"));
  jump(0x145B1B3);
  site(0x145B31F, game::native_hex("498B8E90000000"));
  emit(game::native_hex("498B8E90000000"));
  local_only(0x145B326);
  emit(game::native_hex("84C00F84"));
  rel(base + 0x145B01B);
  jump(0x145B424);

  if (!ok || !platform::windows::write_code_memory(cave, bytes)) {
    platform::windows::free_code(cave);
    group.last_result = ok ? platform::windows::CodePatchResult::WriteFailed :
                             platform::windows::CodePatchResult::ExpectedBytesMismatch;
    return false;
  }

  ai_local_march = reinterpret_cast<AiLocalMarch>(cave);
  group = pending;
  return game::set_native_patch_group(group, true);
}
