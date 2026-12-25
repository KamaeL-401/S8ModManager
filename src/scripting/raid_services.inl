// The player's raid result (1851A60, its only argument the target officer) wounds the
// target lethally when a fixed roll (0..99, seeded from the date and officer IDs) is below
// the game setting at +0x2244 (default 50). That setting is read once per raid (185253A),
// so it is raised for the length of the call and put back afterwards.
ui_detail::Hook raid_hook{};

constexpr std::uintptr_t game_settings_rva = 0x3BAE610;
constexpr std::uintptr_t raid_lethal_chance_offset = 0x2244;

std::atomic<int> raid_lethal_bonus{0};

void raid_step(void *target) {
  const auto original = reinterpret_cast<void (*)(void *)>(raid_hook.original);
  const int bonus = raid_lethal_bonus.load(std::memory_order_relaxed);
  if (!bonus) {
    original(target);
    return;
  }

  auto *chance = reinterpret_cast<std::int32_t *>(native_ui_module + game_settings_rva + raid_lethal_chance_offset);
  const std::int32_t saved = *chance;
  *chance = std::clamp(saved + bonus, 0, 100);
  original(target);
  *chance = saved;
}

std::optional<std::int64_t> invoke_raid_service(Operation operation, std::uint64_t target) {
  if (operation != Operation::SetRaidLethalBonus)
    return std::nullopt;
  raid_lethal_bonus.store(static_cast<int>(std::clamp<std::int64_t>(static_cast<std::int64_t>(target), -100, 100)));
  return 0;
}
