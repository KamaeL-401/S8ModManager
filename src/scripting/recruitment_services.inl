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

// 원본을 부른 뒤 soldiers 칸이 before 보다 늘었으면 모드에 알리고, 모드가 덜어 간 만큼 그 칸에서 뺀다.
void share_recruitment(void *officer, std::byte *soldiers, std::uint32_t before) {
  const auto after = read_native<std::uint32_t>(soldiers).value_or(before);
  if (trace_private_sortie)
    log_trait(L"recruitment officer=" + std::to_wstring(native_field<std::uint16_t>(officer, 8)) +
              L" before=" + std::to_wstring(before) + L" after=" + std::to_wstring(after));
  if (after <= before)
    return;
  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return;

  recruitment_gain = after - before;
  recruitment_taken = 0;
  recruitment_dispatching = true;
  dispatch_mod_event(Event::RecruitmentConfirmed, native_field<std::uint16_t>(officer, 8),
                     static_cast<int>(recruitment_gain));
  recruitment_dispatching = false;
  if (const auto taken = static_cast<std::uint32_t>(std::clamp<std::int64_t>(recruitment_taken, 0, recruitment_gain)))
    *reinterpret_cast<std::uint32_t *>(soldiers) = after - taken;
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

std::uint64_t confirm_lord_recruitment(std::uint64_t amount, void *officer, std::uint64_t a3, std::uint64_t a4,
                                       std::uint64_t a5, std::uint64_t a6, std::uint64_t a7, std::uint64_t a8) {
  using Original = std::uint64_t (*)(std::uint64_t, void *, std::uint64_t, std::uint64_t, std::uint64_t,
                                     std::uint64_t, std::uint64_t, std::uint64_t);
  auto *soldiers = recruitment_slot(officer, 0x20, 0xC4);
  const auto before = soldiers ? read_native<std::uint32_t>(soldiers).value_or(0) : 0;
  const auto result =
      reinterpret_cast<Original>(lord_recruitment_hook.original)(amount, officer, a3, a4, a5, a6, a7, a8);
  if (soldiers)
    share_recruitment(officer, soldiers, before);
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
