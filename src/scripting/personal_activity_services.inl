// Measured personal activity and calendar/state-transition boundaries.
// Initializers and screen teardown callbacks can run on worker threads.
ui_detail::Hook domestic_activity_hook{}, communicate_talk_hook{}, month_advance_hook{}, council_entry_hook{},
    settlement_hook{};

void dispatch_personal_activity(Event event, int officer, int value, std::uint64_t epoch) {
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || game_publication.epoch != epoch)
      return;
  }

  LARGE_INTEGER started{}, finished{}, frequency{};
  QueryPerformanceCounter(&started);
  const bool success = dispatch_mod_event(event, officer, value);
  QueryPerformanceCounter(&finished);
  QueryPerformanceFrequency(&frequency);

  const auto microseconds = (finished.QuadPart - started.QuadPart) * 1000000 / frequency.QuadPart;
  char message[256];
  std::snprintf(message, sizeof(message),
                "[S8 activity] event=%d officer=%d value=%d success=%d nativeThread=%lu dispatchUs=%lld\n",
                static_cast<int>(event), officer, value, success, GetCurrentThreadId(), microseconds);
  OutputDebugStringA(message);

  if (success)
    execute_pending_march();
}

// The player's domestic actions: 개간 1, 상업 11, 성문 보수 21, 치안 31, 기술 41. Each was
// measured to finish here and return to CityStateCommandMain; AI officers' actions use
// the same execution function but never this state.
bool is_domestic_activity(int category) {
  return category == 1 || category == 11 || category == 21 || category == 31 || category == 41;
}

void domestic_activity_step(void *state) {
  void *activity = native_field<void *>(state, 0x20);
  const auto category = activity ? native_field<std::uint8_t>(activity, 0x38C) : 0;
  void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  void *officer = native_field<void *>(root, 0xE0);
  const auto officer_id = officer ? native_field<std::uint16_t>(officer, 8) : 0;
  void *city = native_field<void *>(native_field<void *>(state, 0x18), 0x130);
  void *manager = static_cast<std::byte *>(city) + 0x10;
  const bool ready = is_domestic_activity(category) && officer && ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(domestic_activity_hook.original)(state);

  // The original can replace the old state. Inspect the surviving manager,
  // and publish only after the measured return to CityStateCommandMain.
  if (ready && native_field<std::uintptr_t>(native_field<void *>(manager, 0x30), 0) ==
                   native_ui_module + 0x2699018)
    dispatch_personal_activity(Event::DomesticActivityCompleted, officer_id, category, epoch);
}

void communicate_talk_step(void *state) {
  void *manager = native_field<void *>(state, 0x10);
  void *root = native_field<void *>(native_field<void *>(state, 0x18), 0);
  void *officer = native_field<void *>(root, 0x68);
  void *partner = native_field<void *>(root, 0x60);
  const auto officer_id = native_field<std::uint16_t>(officer, 8);
  const auto partner_id = native_field<std::uint16_t>(partner, 8);
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(communicate_talk_hook.original)(state);

  // Random talk events and their input waits belong to the original call.
  // Dispatch after it returns to CommunicateMainCommandState, not inside it.
  if (ready && native_field<std::uintptr_t>(native_field<void *>(manager, 0x30), 0) ==
                   native_ui_module + 0x2699AF0)
  {
    dispatch_personal_activity(Event::TalkCompleted, officer_id, partner_id, epoch);
    refresh_scene_backgrounds(); // a talk can change the player's role
  }
}

void month_advance(void *state) {
  void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  const auto previous = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(month_advance_hook.original)(state);

  const auto current = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
  if (ready && current != previous) {
    dispatch_personal_activity(Event::MonthChanged, previous, current, epoch);
    refresh_scene_backgrounds();
  }
}

void council_entry_step(void *state) {
  void *manager = native_field<void *>(state, 0x10);
  const bool ready = ensure_application();
  std::uint64_t epoch;

  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  reinterpret_cast<void (*)(void *)>(council_entry_hook.original)(state);

  // This step returns after the entrance presentation and the transition
  // to the council command state. The initialization step precedes it.
  void *current = native_field<void *>(manager, 0x30);
  if (ready && native_field<std::uintptr_t>(current, 0) == native_ui_module + 0x26A7B18 &&
      native_field<std::uint8_t>(manager, 0x38) == 0) {
    void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    const auto date = native_field<std::uint32_t>(root, 0x72D0) & 0xFFFFFF;
    dispatch_personal_activity(Event::CouncilEntered, 0, date, epoch);
    refresh_scene_backgrounds();
  }
}

struct PendingActivation {
  std::uint16_t officer, personality;
  std::wstring speech;
};
std::mutex pending_activations_mutex;
std::vector<PendingActivation> pending_activations;

// ShowPersonality: the trait activation a battle shows (portrait, the trait's voice at
// record +30, the line), for effects outside battle. target = officer | personality << 16,
// data = the UTF-16 line with its terminator. Only while a month change is dispatched:
// that runs in the game's own state step, after the month advanced, where the
// presentation loop 0xAF530 waits on is running. The caller checks the officer holds it.
std::optional<std::int64_t> invoke_presentation_service(Operation operation, std::uint64_t target, void *data,
                                                        std::uint32_t bytes) {
  if (operation != Operation::ShowPersonality)
    return std::nullopt;
  const auto officer = static_cast<std::uint16_t>(target & 0xFFFF);
  const auto personality = static_cast<std::uint16_t>((target >> 16) & 0xFFFF);
  if (script_callback_event != Event::MonthChanged || (target >> 32) != 0 || officer < 1 || officer > 5200 ||
      personality < 1 || personality > 254 || !data || bytes < 2 * sizeof(wchar_t) || bytes > 1024 ||
      bytes % sizeof(wchar_t))
    return static_cast<int>(Status::InvalidApi);
  const auto *speech = static_cast<const wchar_t *>(data);
  if (wcsnlen_s(speech, bytes / sizeof(wchar_t)) + 1 != bytes / sizeof(wchar_t))
    return static_cast<int>(Status::InvalidApi);
  if (!is_unique_personality(personality))
    return 0;
  // Played when the month's settlement starts, after the month change's own presentation,
  // rather than in the middle of the fade that ends the month.
  std::lock_guard lock(pending_activations_mutex);
  pending_activations.push_back({officer, personality, std::wstring(speech)});
  return 0;
}

// The month's processing (0x1C7AEB0) runs the settlement after the month advanced and
// its presentation finished; activations asked for in the month change play here first.
// It returns 0 when done; the caller polls it until then.
std::uint64_t settlement_step(void *state) {
  std::vector<PendingActivation> activations;
  {
    std::lock_guard lock(pending_activations_mutex);
    activations.swap(pending_activations);
  }
  using ShowPersonality = void (*)(std::uint16_t, std::uint16_t, const wchar_t *, std::uint16_t, std::uintptr_t,
                                   std::uintptr_t, std::uintptr_t, bool);
  for (const auto &activation : activations)
    reinterpret_cast<ShowPersonality>(native_ui_module + 0xAF530)(activation.personality, activation.officer,
                                                                  activation.speech.c_str(), 0, 0, 0, 0, false);
  return reinterpret_cast<std::uint64_t (*)(void *)>(settlement_hook.original)(state);
}
