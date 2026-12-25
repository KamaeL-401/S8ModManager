// 징병 확정과 장수 하나의 부대 병사 상한(풍운 고유 기법 「사병운용」). 징병은 두 갈래다.
// - 군주 징병 1946BD0(병사 수, 징병하는 무장, …, 인자 여덟): 평정 징병(1441D11)과 AI 군주 징병(14593C0 의 14595A4)이
//   부른다. 같은 호출 안에서 도시(무장 +0x20)의 병사(+0xC4)가 늘고 병역 인구(+0xC8)가 준다(1784463 에서 씀).
//   2026-11-25 실측(cdb): 5475명 징병에 도시 병사 19443 → 24918, 병역 인구 12528 → 7053.
// - 장수에게 맡긴 징병 명령 1826000(징병하는 무장): 징병 화면(182FFC1)과 명령 실행(1443B83)이 부른다. 확정된 수를
//   16FCDF0 으로 세력(무장 +0x18) 병사 칸 +0x1FC 에 더한다(1826550). 16FCDF0 은 네 곳이 부르고 1826563 은 부른 뒤에도
//   edx 가 남아 있다고 가정하므로 거기 걸지 않는다. 2026-11-25 실측: 한 달에 두세 번, 한 번에 130~265명.
// 둘 다 함수 전체를 감싸 앞뒤 병사 차이로 확정된 수를 얻고, 몫은 같은 호출 안에서 그 칸에서 덜어 사병으로 옮긴다
// (중간 저장이 끼어들 틈이 없다).
ui_detail::Hook recruitment_hook{}, lord_recruitment_hook{};
std::atomic<bool> recruitment_watched{false};
thread_local bool recruitment_dispatching = false;
thread_local std::int64_t recruitment_taken = 0;
thread_local std::uint32_t recruitment_gain = 0;

// 평정 징병 단계(상태 함수 1442B40, 단계 번호 +0x20, 분기표 1442E48). 1441BC0 이 1946BD0 을 부른 뒤 7 로 두고,
// 7 은 화면 객체(+0x28)에 1A072D0 을 부르고 8 로, 8 은 1A07340 이 참인 동안 머문 뒤 9 로, 9 는 평정 메뉴(1)로
// 돌아간다. 9 에 들어설 때는 게임의 결과 대사가 평정 기록에 이미 올라가 있어, 이때 띄운 대사가 그 아래에 붙는다.
// 2026-11-26 실측: 징병 0.04초 뒤 9 에 들어섰고, 평정 기록에 결과 대사 → 보주 대사 → 모드 대사 순으로 남았다.
ui_detail::Hook council_recruit_step_hook{};
std::atomic<std::uint32_t> council_recruit_officer{0}; // 알림을 기다리는 평정 징병의 무장 번호 + 1, 없으면 0
constexpr std::uintptr_t council_recruit_return = 0x1441D11;
constexpr std::int32_t council_recruit_closed_step = 9;

void step_council_recruit(void *state) {
  if (read_native<std::int32_t>(static_cast<std::byte *>(state) + 0x20).value_or(0) == council_recruit_closed_step)
    if (const auto officer = council_recruit_officer.exchange(0))
      dispatch_mod_event(Event::CouncilRecruitmentReported, 0, static_cast<std::int32_t>(officer - 1));
  reinterpret_cast<void (*)(void *)>(council_recruit_step_hook.original)(state);
}

// 구주의 번영 도시 군사 가산(SetCityMilitaryBonus): 도시 번호마다 종류별 비율(%).
enum CityMilitaryKind : int {
  MilitaryRecruit, MilitaryCavalryCost, MilitaryShipCost, MilitarySiegeCost, MilitaryDiplomacyGift,
  MilitaryTavernReward, MilitaryKindCount
};

constexpr int max_military_city = city_id_capacity;
std::array<std::array<std::atomic<std::uint8_t>, MilitaryKindCount>, max_military_city + 1> city_military_bonus{};
std::atomic<bool> city_military_any{false};

// 장수가 있는 도시(무장 +0x20)의 그 종류 비율. 없으면 0.
int officer_city_military(void *officer, CityMilitaryKind kind) {
  if (!officer || !city_military_any.load(std::memory_order_relaxed))
    return 0;

  auto *city = read_native<std::byte *>(static_cast<std::byte *>(officer) + 0x20).value_or(nullptr);
  const auto number = city ? read_native<std::uint8_t>(city + 8).value_or(0) : 0;
  return number > 0 && number <= max_military_city ? city_military_bonus[number][kind].load(std::memory_order_relaxed)
                                                   : 0;
}

// 주점 증축: 그 도시에서 끝낸 주점 의뢰의 금 보수 가산(native_ui.cpp complete_tavern_mission_boosted).
int city_tavern_reward_percent(std::byte *city) {
  const auto number = city ? read_native<std::uint8_t>(city + 8).value_or(0) : 0;
  return number > 0 && number <= max_military_city
             ? city_military_bonus[number][MilitaryTavernReward].load(std::memory_order_relaxed) : 0;
}

// 징병 가산: 확정된 수의 비율만큼 그 칸에 더 넣는다(사병 배분 전, 한 번). 도시 병사 칸이면 도시 병사 상한(+0x100)까지.
std::uint32_t add_recruit_bonus(void *officer, std::byte *soldiers, std::uint32_t before, std::uint32_t after,
                                bool city_slot) {
  const int percent = officer_city_military(officer, MilitaryRecruit);
  if (!percent || after <= before)
    return after;

  std::int64_t extra = std::int64_t{after - before} * percent / 100;
  if (city_slot) {
    auto *city = read_native<std::byte *>(static_cast<std::byte *>(officer) + 0x20).value_or(nullptr);
    const std::int64_t limit = city ? read_native<std::uint32_t>(city + 0x100).value_or(after) : after;
    extra = std::min(extra, std::max<std::int64_t>(0, limit - after));
  }

  if (extra <= 0)
    return after;

  const auto raised = static_cast<std::uint32_t>(after + extra);
  *reinterpret_cast<std::uint32_t *>(soldiers) = raised;
  log_trait(L"도시 징병 가산: " + std::to_wstring(after - before) + L" +" + std::to_wstring(extra));

  return raised;
}

// 원본을 부른 뒤 soldiers 칸이 before 보다 늘었으면 도시 징병 가산을 더하고 모드에 알린 뒤, 모드가 덜어 간 만큼
// 그 칸에서 뺀다. 병사가 늘었으면 true.
bool share_recruitment(void *officer, std::byte *soldiers, std::uint32_t before, bool city_slot) {
  const auto after = add_recruit_bonus(officer, soldiers, before,
                                       read_native<std::uint32_t>(soldiers).value_or(before), city_slot);
  if (trace_private_sortie)
    log_trait(L"recruitment officer=" + std::to_wstring(native_field<std::uint16_t>(officer, 8)) +
              L" before=" + std::to_wstring(before) + L" after=" + std::to_wstring(after));
  if (after <= before)
    return false;
  if (!recruitment_watched.load(std::memory_order_relaxed))
    return true;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return true;

  recruitment_gain = after - before;
  recruitment_taken = 0;
  recruitment_dispatching = true;
  dispatch_mod_event(Event::RecruitmentConfirmed, native_field<std::uint16_t>(officer, 8),
                     static_cast<int>(recruitment_gain));
  recruitment_dispatching = false;
  if (const auto taken = static_cast<std::uint32_t>(std::clamp<std::int64_t>(recruitment_taken, 0, recruitment_gain)))
    *reinterpret_cast<std::uint32_t *>(soldiers) = after - taken;

  return true;
}

// 병사 칸을 찾을 수 없거나, 알림도 도시 징병 가산도 꺼져 있으면 nullptr.
std::byte *recruitment_slot(void *officer, std::ptrdiff_t holder, std::ptrdiff_t field) {
  if (!officer || recruitment_dispatching ||
      !recruitment_watched.load(std::memory_order_relaxed) && !officer_city_military(officer, MilitaryRecruit))
    return nullptr;
  auto *owner = read_native<std::byte *>(static_cast<std::byte *>(officer) + holder).value_or(nullptr);
  return owner ? owner + field : nullptr;
}

std::uint64_t confirm_recruitment(void *officer, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
  using Original = std::uint64_t (*)(void *, std::uint64_t, std::uint64_t, std::uint64_t);
  auto *soldiers = recruitment_slot(officer, 0x18, 0x1FC);
  const auto before = soldiers ? read_native<std::uint32_t>(soldiers).value_or(0) : 0;
  const auto result = reinterpret_cast<Original>(recruitment_hook.original)(officer, a2, a3, a4);
  if (soldiers)
    share_recruitment(officer, soldiers, before, false);

  return result;
}

// 「사병운용」 세력의 도시는 정규군과 그 도시 장수들의 사병(ai_city_soldiers)을 합쳐 병사 상한(도시 + 100)에 센다.
// 징병의 일부가 사병으로 빠져 정규군이 상한 밑으로 내려가면 다시 징병할 수 있어 합계가 상한을 넘기 때문이다
// (기획서 7.1 분배형). 넘쳐 있으면 징병만 막고 사병은 건드리지 않는다(7.3). 사병을 알리지 않은 세력은 그대로다.
std::uint64_t city_recruit_room(void *officer, std::uint64_t amount) {
  void *city = officer ? read_native<void *>(static_cast<std::byte *>(officer) + 0x20).value_or(nullptr) : nullptr;
  if (!ai_alive(city))
    return amount;

  const std::int64_t regular = native_field<std::int32_t>(city, 0xC4), total = ai_city_soldiers(city);
  if (total <= regular)
    return amount;

  const std::int64_t room = std::max<std::int64_t>(0, std::int64_t{native_field<std::uint32_t>(city, 0x100)} - total);
  const auto requested = static_cast<std::int64_t>(static_cast<std::int32_t>(amount));
  if (requested <= room)
    return amount;

  log_trait(L"사병 포함 병사 상한: 징병 " + std::to_wstring(requested) + L" → " + std::to_wstring(room) + L" (정규군 " +
            std::to_wstring(regular) + L", 사병 " + std::to_wstring(total - regular) + L", 상한 " +
            std::to_wstring(native_field<std::uint32_t>(city, 0x100)) + L")");
  return (amount & ~0xFFFF'FFFFull) | static_cast<std::uint32_t>(room);
}

std::uint64_t confirm_lord_recruitment(std::uint64_t amount, void *officer, std::uint64_t a3, std::uint64_t a4,
                                       std::uint64_t a5, std::uint64_t a6, std::uint64_t a7, std::uint64_t a8) {
  using Original = std::uint64_t (*)(std::uint64_t, void *, std::uint64_t, std::uint64_t, std::uint64_t,
                                     std::uint64_t, std::uint64_t, std::uint64_t);
  amount = city_recruit_room(officer, amount);
  auto *soldiers = recruitment_slot(officer, 0x20, 0xC4);
  const auto before = soldiers ? read_native<std::uint32_t>(soldiers).value_or(0) : 0;
  const auto result =
      reinterpret_cast<Original>(lord_recruitment_hook.original)(amount, officer, a3, a4, a5, a6, a7, a8);
  const bool council =
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module == council_recruit_return;
  if (soldiers && share_recruitment(officer, soldiers, before, true) && council &&
      recruitment_watched.load(std::memory_order_relaxed))
    council_recruit_officer.store(native_field<std::uint16_t>(officer, 8) + 1u);

  return result;
}

// 장수 하나만 넣은 편성 묶음으로 부대 병사 상한을 묻는다. 게임 AI 의 출진 계획(145F480)이 같은 방식으로 묻는다:
// 0x48 바이트 묶음에 189D280(묶음, 장수)로 부대장을 넣으면 병종 기록 칸(+0x18·+0x30)도 기본값으로 채워진다.
// 2026-11-25 실측: 그 값이 같은 장수를 편성 화면에서 고를 때의 값과 같았다. 부장이 없으므로 부장 가산은 빠진다.
std::int64_t officer_troop_capacity(void *officer) {
  alignas(16) std::array<std::byte, 0x60> entry{};
  reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x189D280)(entry.data(), officer);
  return reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189DFC0)(entry.data());
}

// 부대 하나의 편제금(1898BF0, 편성 묶음 0x48 바이트): 병종 몫(+0x18 병종의 +0x11 × 부대장 할인 × 병사 단위 수)과
// 병기 몫(+0x20)·함선 몫(+0x30)을 더해 돌려준다. 묶음 +0 은 부대장, +0x28 은 병사 수. 출진 편제 합산(189C540, 편성
// 화면 1431DCD·1434A2C 등)과 전투 준비(194A050)가 부른다. 2026-11-27 역어셈블로 확인.
// 두 칸을 거꾸로 알고 있었다: 2026-11-29 건녕 편성 화면에서 +0x20 쪽 할인을 100 으로 올리자 운제(600) 네 대 값이 빠졌다.
// 몫을 나누려고 묶음을 베껴 함선, 다음에 병기까지 비운 채 원본을 다시 부른다(원본은 읽기만 한다).
ui_detail::Hook formation_cost_hook{};
constexpr std::size_t formation_entry_size = 0x48;

std::int32_t formation_cost(void *entry) {
  using Original = std::int32_t (*)(void *);
  const auto original = reinterpret_cast<Original>(formation_cost_hook.original);
  const auto total = original(entry);
  auto *officer = entry ? read_native<void *>(entry).value_or(nullptr) : nullptr;
  const int cavalry = officer_city_military(officer, MilitaryCavalryCost);
  const int ship = officer_city_military(officer, MilitaryShipCost);
  const int siege = officer_city_military(officer, MilitarySiegeCost);
  if (total <= 0 || !cavalry && !ship && !siege)
    return total;

  alignas(16) std::array<std::byte, formation_entry_size> copy{};
  std::memcpy(copy.data(), entry, copy.size());
  std::memset(copy.data() + 0x30, 0, sizeof(void *));
  const auto without_ship = original(copy.data());
  std::memset(copy.data() + 0x20, 0, sizeof(void *));
  const auto soldier_part = original(copy.data());
  const int ship_part = std::max(0, total - without_ship), weapon_part = std::max(0, without_ship - soldier_part);
  std::int64_t cut = 0;
  auto *type = read_native<std::byte *>(static_cast<std::byte *>(entry) + 0x18).value_or(nullptr);
  const auto type_id = type ? read_native<std::uint8_t>(type + 8).value_or(0) : 0;
  if (cavalry && type_id >= 5 && type_id <= 8) // 원래 기병만. 특수 병종(17~)은 깎지 않는다(기획서)
    cut += std::int64_t{soldier_part} * cavalry / 100;
  if (ship)
    cut += std::int64_t{ship_part} * ship / 100;
  if (siege)
    cut += std::int64_t{weapon_part} * siege / 100;

  if (cut > 0) {
    // 편성 화면은 같은 부대를 자주 묻는다: 값이 바뀔 때만 남긴다.
    static thread_local std::int64_t last_total = -1, last_cut = -1;
    if (std::exchange(last_total, total) != total | std::exchange(last_cut, cut) != cut)
      log_trait(L"도시 편제금 할인: 병종 " + std::to_wstring(type_id) + L" 합계 " + std::to_wstring(total)
        + L" 병종 몫 " +
                std::to_wstring(soldier_part) + L" 함선 몫 " + std::to_wstring(ship_part) + L" 병기 몫 " +
                std::to_wstring(weapon_part) + L" -" +
                std::to_wstring(cut));
  }

  return cut > 0 ? static_cast<std::int32_t>(std::max<std::int64_t>(0, total - cut)) : total;
}

// 외교 예물(구주의 번영 외교부): 외교 제안이 받아들여지면 정산 함수 둘(18E6A90 동맹 등, 18EF0C0 친선 등)이 세력 금 증감
// 1772F70(세력, {증감, …})을 두 번 부른다. 먼저 받는 세력에 +금, 다음에 주는 세력에 -금(돌아올 자리 18E70B5·18EF7AD).
// 주는 쪽은 그 안에서 도시 금 증감 1785B60(도시, {증감, …})으로 수도에서 빠진다. 그 도시에 가산이 있으면 내는 금만
// 깎는다: 받는 금과, 그 앞에서 금액으로 매긴 성사 판정(18D6570)은 그대로다.
// 2026-11-28 게임에서 친선 금 1000 으로 확인: 세력 쪽 돌아올 자리 18EF7AD, 도시 쪽은 수도(광릉 23)가 받는다.
ui_detail::Hook force_gold_hook{};
ui_detail::Hook city_gold_hook{};
thread_local bool diplomacy_gift_paying = false;

void change_force_gold(void *force, std::int32_t *request) {
  using Original = void (*)(void *, std::int32_t *);
  const auto original = reinterpret_cast<Original>(force_gold_hook.original);
  const auto back = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  if (!request || *request >= 0 || back != 0x18E70B5 && back != 0x18EF7AD)
    return original(force, request);

  diplomacy_gift_paying = true;
  original(force, request);
  diplomacy_gift_paying = false;
}

void change_city_gold(void *city, std::int32_t *request) {
  using Original = void (*)(void *, std::int32_t *);
  const auto original = reinterpret_cast<Original>(city_gold_hook.original);
  if (!diplomacy_gift_paying || !city || !request || *request >= 0 ||
      !city_military_any.load(std::memory_order_relaxed))
    return original(city, request);

  const auto number = read_native<std::uint8_t>(static_cast<std::byte *>(city) + 8).value_or(0);
  const int percent = number > 0 && number <= max_military_city
                          ? city_military_bonus[number][MilitaryDiplomacyGift].load(std::memory_order_relaxed) : 0;
  if (!percent)
    return original(city, request);

  std::array<std::int32_t, 8> copy{}; // 원본이 읽는 칸은 +0x18 까지
  std::memcpy(copy.data(), request, sizeof(copy));
  const std::int64_t gift = -std::int64_t{copy[0]};
  copy[0] = static_cast<std::int32_t>(-(gift - gift * percent / 100));
  log_trait(L"외교 예물 할인: 도시 " + std::to_wstring(number) + L" 금 " + std::to_wstring(gift) + L" → " +
            std::to_wstring(-copy[0]));
  original(city, copy.data());
}

void install_recruitment(std::uintptr_t module) {
  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1785B60),
                                               reinterpret_cast<void *>(&change_city_gold))) {
    city_gold_hook = *hook;
    if (ui_detail::enable_hook(city_gold_hook) != 0)
      city_gold_hook = {};
  }

  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1772F70),
                                               reinterpret_cast<void *>(&change_force_gold))) {
    force_gold_hook = *hook;
    if (ui_detail::enable_hook(force_gold_hook) != 0)
      force_gold_hook = {};
  }

  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1898BF0),
                                               reinterpret_cast<void *>(&formation_cost))) {
    formation_cost_hook = *hook;
    if (ui_detail::enable_hook(formation_cost_hook) != 0)
      formation_cost_hook = {};
  }

  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1826000),
                                               reinterpret_cast<void *>(&confirm_recruitment))) {
    recruitment_hook = *hook;
    if (ui_detail::enable_hook(recruitment_hook) != 0)
      recruitment_hook = {};
  }

  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1946BD0),
                                               reinterpret_cast<void *>(&confirm_lord_recruitment))) {
    lord_recruitment_hook = *hook;
    if (ui_detail::enable_hook(lord_recruitment_hook) != 0)
      lord_recruitment_hook = {};
  }

  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1442B40),
                                               reinterpret_cast<void *>(&step_council_recruit))) {
    council_recruit_step_hook = *hook;
    if (ui_detail::enable_hook(council_recruit_step_hook) != 0)
      council_recruit_step_hook = {};
  }
}

std::optional<std::int64_t> invoke_recruitment_service(Operation operation, std::uint64_t target,
                                                       std::int64_t argument) {
  if (operation == Operation::SetCityMilitaryBonus) {
    if (target == 0) {
      for (auto &city : city_military_bonus)
        for (auto &each : city)
          each.store(0, std::memory_order_relaxed);
      city_military_any.store(false, std::memory_order_relaxed);
      return 0;
    }

    const int kind = static_cast<int>(argument & 0xFF), percent = static_cast<int>((argument >> 8) & 0xFF);
    if (target > max_military_city || argument < 0 || kind >= MilitaryKindCount || percent > 100)
      return static_cast<int>(Status::InvalidApi);

    city_military_bonus[target][kind].store(static_cast<std::uint8_t>(percent), std::memory_order_relaxed);
    if (percent)
      city_military_any.store(true, std::memory_order_relaxed);
    return 0;
  }

  if (operation == Operation::WatchRecruitment) {
    recruitment_watched.store(target != 0, std::memory_order_relaxed);
    return 0;
  }

  if (operation == Operation::TakeRecruits) {
    if (script_callback_event != Event::RecruitmentConfirmed || !recruitment_dispatching || argument < 0 ||
        recruitment_taken + argument > recruitment_gain)
      return static_cast<int>(Status::InvalidApi);
    recruitment_taken += argument;
    return 0;
  }

  if (operation != Operation::ReadOfficerTroopCapacity)
    return std::nullopt;

  WorldEntityBinding binding{};
  const auto status = invoke_world_service(Operation::ResolveOfficer, target, argument, &binding, sizeof(binding));
  if (*status <= 0)
    return *status == 0 ? static_cast<int>(Status::InvalidBinding) : *status;

  return std::max<std::int64_t>(officer_troop_capacity(reinterpret_cast<void *>(binding.memory.address)), 0);
}
