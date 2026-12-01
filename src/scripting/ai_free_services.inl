using AiFreeBattle = void (*)(void *, void *);
using AiFreeDefense = std::uint64_t (*)(std::uintptr_t, void *, void *, void *);
ui_detail::Hook ai_free_battle_hook{}, ai_free_defense_hook{};
bool ai_free_battle_ready = false, ai_free_defense_ready = false, ai_free_retry_enabled = false;
std::array<std::uint8_t, 121> ai_free_failed_city{};
void *ai_free_runtime_world = nullptr;

struct AiFreeAttempt {
  void *target = nullptr;
  std::uint32_t defense = UINT32_MAX;
  std::uint8_t skip = 0;
  bool evaluated = false;
  bool submitted = false;
};
thread_local AiFreeAttempt *ai_free_attempt = nullptr;

void reset_ai_free_runtime() {
  ai_free_failed_city = {};
  ai_free_runtime_world = nullptr;
}

void ai_note_free_march(void *packet, bool succeeded) {
  if (succeeded && ai_free_attempt && static_cast<void **>(packet)[1] == ai_free_attempt->target)
    ai_free_attempt->submitted = true;
}

std::uint64_t ai_free_defense(std::uintptr_t mode, void *city, void *force, void *parts) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  const auto result = reinterpret_cast<AiFreeDefense>(ai_free_defense_hook.original)(mode, city, force, parts);
  if (!ai_free_attempt || caller != 0x145A012)
    return result;
  auto &attempt = *ai_free_attempt;
  attempt.evaluated = true;
  if (attempt.skip && native_field<std::uint8_t>(city, 8) == attempt.skip)
    return UINT32_MAX;
  const auto defense = static_cast<std::uint32_t>(result);
  if (defense < attempt.defense) {
    attempt.defense = defense;
    attempt.target = city;
  }
  return result;
}

void ai_free_battle(void *self, void *force) {
  const auto original = reinterpret_cast<AiFreeBattle>(ai_free_battle_hook.original);
  if (!ai_free_retry_enabled || !ai_alive(force)) {
    original(self, force);
    return;
  }
  void *const world = ai_world();
  const auto id = native_field<std::uint8_t>(force, 8);
  if (!id || id >= ai_free_failed_city.size() || force == ai_player_force(world)) {
    original(self, force);
    return;
  }
  if (world != ai_free_runtime_world) {
    reset_ai_free_runtime();
    ai_free_runtime_world = world;
  }
  AiFreeAttempt attempt;
  attempt.skip = ai_free_failed_city[id];
  auto *const outer = std::exchange(ai_free_attempt, &attempt);
  original(self, force);
  ai_free_attempt = outer;
  // No candidate scoring means the original chance/actor/location gates stopped this decision.
  // Keep the previous exclusion for the next actual candidate pass.
  if (!attempt.evaluated)
    return;
  ai_free_failed_city[id] = !attempt.submitted && attempt.target ? native_field<std::uint8_t>(attempt.target, 8) : 0;
  if (ai_free_failed_city[id])
    log_trait(L"인공지능 방랑군 출진 실패 세력 " + std::to_wstring(id) + L" 도시 " +
              std::to_wstring(ai_free_failed_city[id]) + L" 다음 후보 판단에서 한 번 제외");
}

bool set_ai_free_retry(bool enabled) {
  if (!enabled) {
    ai_free_retry_enabled = false;
    reset_ai_free_runtime();
    return true;
  }
  if ((!ai_free_battle_ready && !game::native_bytes_match(native_ui_module + 0x1459B70,
                                                       game::native_hex("488BC4554154415541564157488DA838"))) ||
      (!ai_free_defense_ready && !game::native_bytes_match(native_ui_module + 0x17A4070,
                                                        game::native_hex("488BC456574154415641574881ECD000"))))
    return false;
  if (!ai_ensure_hook(ai_free_battle_ready, ai_free_battle_hook, 0x1459B70, &ai_free_battle) ||
      !ai_ensure_hook(ai_free_defense_ready, ai_free_defense_hook, 0x17A4070, &ai_free_defense))
    return false;
  ai_free_retry_enabled = true;
  return true;
}
