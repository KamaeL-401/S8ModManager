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

// 원본을 부른 뒤 soldiers 칸이 before 보다 늘었으면 모드에 알리고, 모드가 덜어 간 만큼 그 칸에서 뺀다.
// 병사가 늘었으면 true.
bool share_recruitment(void *officer, std::byte *soldiers, std::uint32_t before) {
  const auto after = read_native<std::uint32_t>(soldiers).value_or(before);
  if (trace_private_sortie)
    log_trait(L"recruitment officer=" + std::to_wstring(native_field<std::uint16_t>(officer, 8)) +
              L" before=" + std::to_wstring(before) + L" after=" + std::to_wstring(after));
  if (after <= before)
    return false;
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

// 병사 칸을 찾을 수 없거나 알림이 꺼져 있으면 nullptr.
std::byte *recruitment_slot(void *officer, std::ptrdiff_t holder, std::ptrdiff_t field) {
  if (!officer || !recruitment_watched.load(std::memory_order_relaxed) || recruitment_dispatching)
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
    share_recruitment(officer, soldiers, before);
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
  if (soldiers && share_recruitment(officer, soldiers, before) && council)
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

void install_recruitment(std::uintptr_t module) {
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
