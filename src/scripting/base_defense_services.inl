// 전투 피해 계산의 반환값에 적용하는 두 가지: 수비측 부대의 건물 내구 비례 피해 감소(균형 보정, 모든 전투),
// 수비전에서 아군 방어시설이 받는 피해를 세력별로 줄이기(풍운 고유 기법 「본진강화」).
// 부대가 건물을 치면 1E19852 가 피해 계산(1E26A10, 문맥 하나)을 부르고, 돌려받은 값만큼 건물 내구(건물 +0x28)를
// 깎는다(1E198A5). 2026-11-25 실측: 건물 피해 연출(1403550)까지 그 경로를 지났다.
// 피해 계산은 공용 함수라(AI 예측 등 20여 곳) 건물 피해는 돌아갈 자리가 1E19857 일 때만 바꾼다. 그때 건물은 부른 쪽
// 스택 +0x58 에 있다(1E19805 에서 넣음). 건물 +0x30 은 편(0 공격측, 1 수비측)이다.

// 세력마다 건물 피해 감소율(%).
std::array<std::atomic<std::uint8_t>, max_force_id + 1> force_building_guard{};
// 지금 전투의 수비 세력: 출진 때 목적 도시의 주인(raise_march_starting 이 적는다).
std::atomic<std::uint8_t> battle_defender_force{0};

constexpr std::uintptr_t building_hit_return = 0x1E19857;
constexpr std::uint8_t defending_side = 1;

// 균형 보정: 수비측 부대가 받는 피해를 수비측 건물 내구 비율만큼 줄인다. 건물이 모두 온전하면 이 값(%)만큼,
// 반쯤 부서지면 그 절반만큼. 건물을 무시하고 부대만 치는 공격이 덜 유리해진다.
constexpr int fortification_cover_percent = 10;

// 피해 계산 문맥(1E23B10 이 채움): +0x28 맞는 쪽 종류(1 부대, 2 건물), +0x30 부대, +0x38 건물.
// 전투 부대는 vtable 2718188, 1E3A710 이 편을 돌려준다(0 공격측, 1 수비측; 건물 +0x30 과 같은 값).
// 전투 건물은 뿌리 +0x50(서비스) +0x40 벡터에 있다: +0x28 내구, +0x2C 최대 내구, +0x30 편.
// 2026-11-25 실측(공성전): 성 21000, 망루 둘·봉화대 각 3760 은 편 1, 공격측 본진 5000 은 편 0.
void *battle_stat_root();

int fortification_cover() {
  auto *root = static_cast<std::byte *>(battle_stat_root());
  auto *services = root ? read_native<std::byte *>(root + 0x50).value_or(nullptr) : nullptr;
  auto **begin = services ? read_native<std::byte **>(services + 0x40).value_or(nullptr) : nullptr;
  auto **end = services ? read_native<std::byte **>(services + 0x48).value_or(nullptr) : nullptr;
  if (!begin || end < begin || end - begin > 64)
    return 0;

  std::int64_t current = 0, maximum = 0;
  for (auto **entry = begin; entry != end; ++entry) {
    auto *building = read_native<std::byte *>(entry).value_or(nullptr);
    if (!building || read_native<std::uint8_t>(building + 0x30).value_or(0) != defending_side)
      continue;

    current += read_native<std::uint32_t>(building + 0x28).value_or(0);
    maximum += read_native<std::uint32_t>(building + 0x2C).value_or(0);
  }

  return maximum > 0 ? static_cast<int>(fortification_cover_percent * std::min(current, maximum) * 100 / maximum) : 0;
}

bool is_defending_unit(std::byte *context) {
  if (read_native<std::uint8_t>(context + 0x28).value_or(0) != 1)
    return false;

  auto *unit = read_native<std::byte *>(context + 0x30).value_or(nullptr);
  if (!unit || read_native<std::uintptr_t>(unit).value_or(0) != native_ui_module + 0x2718188)
    return false;

  return reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit) == defending_side;
}

// 피해에서 basis_points(만분율)만큼 반올림해 덜어낸다.
std::uint64_t reduce_damage(std::uint64_t result, int basis_points) {
  const int damage = static_cast<int>(static_cast<std::uint32_t>(result));
  if (damage <= 0 || basis_points <= 0)
    return result;

  const int reduced = damage - static_cast<int>((std::int64_t{damage} * basis_points + 5000) / 10000);
  return (result & ~0xFFFFFFFFull) | static_cast<std::uint32_t>(std::max(reduced, 0));
}

std::uint64_t building_damage(std::uint64_t result, std::byte *context, void *const *return_slot) {
  // 2026-11-25 실측: 일반 공격·전법·AI 예측 등 일곱 자리(1D6C1FC·1D6C90D·1D6CAAA·1D6CCF8·1DF0BBE·1E2414B·1E272C3)에서
  // 수비 부대 피해가 모두 이 계산을 지났고, 건물이 온전할 때 10% 줄었다(10888 → 9799).
  if (context && is_defending_unit(context))
    return reduce_damage(result, fortification_cover());
  if (reinterpret_cast<std::uintptr_t>(*return_slot) != native_ui_module + building_hit_return)
    return result;

  const auto force = battle_defender_force.load(std::memory_order_relaxed);
  const int percent = force ? force_building_guard[force].load(std::memory_order_relaxed) : 0;
  auto *building = static_cast<std::byte *>(return_slot[1 + 0x58 / sizeof(void *)]);
  if (!percent || !building || read_native<std::uint8_t>(building + 0x30).value_or(0) != defending_side)
    return result;

  return reduce_damage(result, percent * 100);
}

void remember_battle_defender(void *destination_city) {
  battle_defender_force.store(destination_city ? city_force_id(destination_city) : 0, std::memory_order_relaxed);
}

void install_base_defense(std::uintptr_t module) {
  // The stock and 1.15 damage paths both restore RSP and rejoin at pop rdi; ret.
  // The three padding bytes allow a five-byte hook without touching either path.
  auto *tail = reinterpret_cast<void *>(module + 0x1E26DE2);
  constexpr std::uint8_t expected[]{0x5F, 0xC3, 0xCC, 0xCC, 0xCC};
  if (std::memcmp(tail, expected, sizeof(expected)) == 0) {
    if (const auto hook = ui_detail::create_hook(tail, reinterpret_cast<void *>(&s8_damage_return));
        hook && ui_detail::enable_hook(*hook) == 0)
      return;
  }

  log_trait(L"전투 피해 보정: 피해 계산 반환 지점 연결 실패");
}

std::optional<std::int64_t> invoke_base_defense_service(Operation operation, std::uint64_t target,
                                                        std::int64_t argument) {
  if (operation != Operation::SetForceBuildingGuard)
    return std::nullopt;

  if (target == 0) {
    for (auto &each : force_building_guard)
      each.store(0, std::memory_order_relaxed);
    return 0;
  }

  if (target > max_force_id || argument < 0 || argument > 90)
    return static_cast<int>(Status::InvalidApi);

  force_building_guard[target].store(static_cast<std::uint8_t>(argument), std::memory_order_relaxed);
  return 0;
}
