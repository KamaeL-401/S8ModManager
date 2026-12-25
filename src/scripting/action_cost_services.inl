ui_detail::Hook action_cost_quote_hook{}, action_cost_charge_hook{};
std::atomic<unsigned> action_cost_watchers{0};
std::atomic<bool> free_player_actions{false};
std::atomic<std::uintptr_t> action_player{0};
thread_local bool action_cost_dispatching = false;
thread_local std::int64_t action_cost_delta = 0;

bool is_inspection_action(unsigned action) {
  return action >= 2 && action <= 42 && action % 10 == 2;
}

int adjust_action_cost(void *officer, std::uint8_t action, int cost) {
  if (cost > 0 && officer && free_player_actions.load() &&
      reinterpret_cast<std::uintptr_t>(officer) == action_player.load())
    return 0;
  if (cost <= 0 || !officer || !is_inspection_action(action) || action_cost_dispatching ||
      !action_cost_watchers.load(std::memory_order_relaxed))
    return cost;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return cost;

  const auto officer_id = native_field<std::uint16_t>(officer, 8);
  action_cost_delta = 0;
  action_cost_dispatching = true;
  dispatch_mod_event(Event::InspectionCostRequested, officer_id | (action << 16), cost);
  action_cost_dispatching = false;

  return static_cast<int>(std::clamp<std::int64_t>(cost + action_cost_delta, 0, INT_MAX));
}

// Availability and the command menu use the action record. The execution
// routine uses the action ID to look up the record before charging the officer.
int quote_action_cost(void *action, void *officer, std::uint8_t alternate) {
  const auto original = reinterpret_cast<int (*)(void *, void *, std::uint8_t)>(action_cost_quote_hook.original);
  const auto cost = original(action, officer, alternate);
  return cost > 0 ? adjust_action_cost(officer, native_field<std::uint8_t>(action, 8), cost) : cost;
}

int charge_action_cost(void *officer, std::uint8_t action, std::uint8_t alternate, int fallback) {
  const auto original = reinterpret_cast<int (*)(void *, std::uint8_t, std::uint8_t, int)>(
      action_cost_charge_hook.original);
  return adjust_action_cost(officer, action, original(officer, action, alternate, fallback));
}

std::optional<std::int64_t> invoke_action_cost_service(Operation operation, std::uint64_t target,
                                                       std::int64_t argument) {
  if (operation == Operation::WatchInspectionCost) {
    if (target)
      action_cost_watchers.fetch_add(1, std::memory_order_relaxed);
    else
      action_cost_watchers.fetch_sub(1, std::memory_order_relaxed);
    return 0;
  }

  if (operation != Operation::AddInspectionCost)
    return std::nullopt;
  if (script_callback_event != Event::InspectionCostRequested || !action_cost_dispatching)
    return static_cast<int>(Status::InvalidApi);

  action_cost_delta += argument;
  return 0;
}
