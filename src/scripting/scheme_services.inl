// Schemes against a city: sabotage (18B7730) lowers its defense, incite (18B4890) its
// public order. Both end in the city change function (1783CA0) with a negative amount;
// mods change that amount through SchemeRequested. The scheme object's second slot is
// the officer who carried it out, its eighth the target city.
ui_detail::Hook sabotage_hook{}, incite_hook{}, city_change_hook{};

enum SchemeKind : int { Sabotage, Incite };

std::atomic<bool> scheme_watched{false};
thread_local int scheme_kind = -1;
thread_local std::uint16_t scheme_officer = 0;
thread_local bool scheme_dispatching = false;
thread_local std::int64_t scheme_delta = 0;

void run_scheme(ui_detail::Hook &hook, SchemeKind kind, std::int64_t *plot, std::uint64_t a2) {
  const auto original = reinterpret_cast<void (*)(std::int64_t *, std::uint64_t)>(hook.original);
  void *officer = plot ? read_native<void *>(plot + 1).value_or(nullptr) : nullptr;
  if (!officer || !scheme_watched.load(std::memory_order_relaxed)) {
    original(plot, a2);
    return;
  }

  scheme_kind = kind;
  scheme_officer = read_native<std::uint16_t>(static_cast<std::byte *>(officer) + 8).value_or(0);
  original(plot, a2);
  scheme_kind = -1;
}

void sabotage_step(std::int64_t *plot, std::uint64_t a2) { run_scheme(sabotage_hook, Sabotage, plot, a2); }
void incite_step(std::int64_t *plot, std::uint64_t a2) { run_scheme(incite_hook, Incite, plot, a2); }

// The change request: +0 the value (3 public order, 4 defense), +4 the signed amount.
// Only the scheme's own change is offered, once; its sign is kept.
void city_change(void *city, std::byte *request) {
  const auto original = reinterpret_cast<void (*)(void *, std::byte *)>(city_change_hook.original);
  const int expected = scheme_kind == Sabotage ? 4 : scheme_kind == Incite ? 3 : 0;
  if (!expected || !city || !request || static_cast<int>(request[0]) != expected) {
    original(city, request);
    return;
  }

  const int kind = scheme_kind;
  scheme_kind = -1;
  auto &amount = *reinterpret_cast<std::int32_t *>(request + 4);
  const auto city_id = read_native<std::uint8_t>(static_cast<std::byte *>(city) + 8).value_or(0);
  std::unique_lock guard(dispatch_lock, std::try_to_lock);

  if (amount >= 0 || city_id < 1 || city_id > native_max_city_id() || !guard || scheme_dispatching) {
    original(city, request);
    return;
  }

  const std::int32_t saved = amount;
  scheme_dispatching = true;
  scheme_delta = 0;
  dispatch_mod_event(Event::SchemeRequested, kind | (city_id << 8) | (scheme_officer << 16), -saved);
  scheme_dispatching = false;
  guard.unlock();
  amount = -static_cast<std::int32_t>(std::clamp<std::int64_t>(-std::int64_t{saved} + scheme_delta, 0, 0x7FFFFFFF));
  original(city, request);
  amount = saved;
}

std::optional<std::int64_t> invoke_scheme_service(Operation operation, std::uint64_t target) {
  if (operation == Operation::WatchScheme) {
    scheme_watched.store(target != 0);
    return 0;
  }

  if (operation != Operation::AddSchemeEffect)
    return std::nullopt;
  if (script_callback_event != Event::SchemeRequested || !scheme_dispatching)
    return -1;

  scheme_delta += static_cast<std::int64_t>(target);
  return 0;
}
