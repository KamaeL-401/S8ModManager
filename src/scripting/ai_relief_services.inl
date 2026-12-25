// 145DCC0 calls this sort after 1461E40 and 145D9A0 have accepted the governors.
// Its later budget loop stops at the first unaffordable ally (145E2BC).
using AiReliefSort = void (*)(void *, void *);
ui_detail::Hook ai_relief_sort_hook{};
bool ai_relief_sort_ready = false;
thread_local void *ai_relief_budget_city = nullptr;

void ai_relief_sort(void *list, void *comparison) {
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
  reinterpret_cast<AiReliefSort>(ai_relief_sort_hook.original)(list, comparison);
  if (caller != 0x145E220 || !ai_relief_budget_city)
    return;

  void *const payer = ai_relief_budget_city;
  void *const force = ai_force_of(payer);
  if (force == ai_player_force(ai_world()))
    return;

  auto *const module = reinterpret_cast<void *>(native_ui_module);
  const auto *handle = native_field<const std::uint32_t *>(list, 8);
  if (!handle || !native_field<void *>(module, 0x34C8628))
    return;

  auto **const heads = native_field<void **>(module, 0x34C8630);
  std::vector<void **> nodes;
  for (auto **node = static_cast<void **>(heads[*handle]); node; node = static_cast<void **>(node[1]))
    nodes.push_back(node);

  const AiSupportConditions support;
  const auto base = ai_city_power(payer);
  struct Candidate { void *governor; std::int64_t power; };
  std::vector<Candidate> candidates;

  for (auto **node : nodes) {
    auto *city = native_field<void *>(node[0], 0x20);
    const auto power = ai_alive(city) && ai_force_of(city) ? support.ready(city, force, ai_city_power(city), base) : 0;
    candidates.push_back({node[0], power});
  }

  std::stable_sort(candidates.begin(), candidates.end(), [](const Candidate &a, const Candidate &b) {
    return a.power > b.power;
  });
  std::vector<void *> chosen;
  std::vector<void *> remaining;
  std::int64_t budget = native_field<std::int32_t>(payer, 0xBC);
  const auto allied_fee = reinterpret_cast<std::int32_t (*)()>(native_ui_module + 0x194CCE0)();

  for (const auto &[governor, power] : candidates) {
    const std::int64_t fee = native_field<void *>(governor, 0x18) == force ? 0 : allied_fee;
    if (chosen.size() < 2 && fee <= budget) {
      chosen.push_back(governor);
      budget -= fee;
    } else {
      remaining.push_back(governor);
    }
  }

  std::size_t index = 0;
  for (void *governor : chosen)
    nodes[index++][0] = governor;
  for (void *governor : remaining)
    nodes[index++][0] = governor;
}

bool ai_ensure_relief_budget_hook() {
  if (!ai_relief_sort_ready &&
      !game::native_bytes_match(native_ui_module + 0xB4C50, game::native_hex("48895C2420574883EC30488379080048")))
    return false;
  return ai_ensure_hook(ai_relief_sort_ready, ai_relief_sort_hook, 0xB4C50, &ai_relief_sort);
}
