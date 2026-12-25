// 충성은 게임이 다시 계산해 PersonData +EC 에 덮어쓰는 값이다. 갱신 함수 17B58A0 과 193A0A0 이
// 계산 함수 174BCD0(군주, 장수, 목록) 의 결과를 100 으로 잘라 쓴다. 그래서 값을 직접 쓰면 다음
// 갱신에서 사라진다. 모드는 장수별 감점을 여기 두고, 계산 결과를 자른 뒤 감점만큼 뺀다.
// 감점은 저장되지 않는다. 모드가 세션마다 자기 저장에서 다시 넣는다. 칸마다 넣은 세션 번호를
// 함께 적어 두어(위 56비트), 다른 저장을 불러오면 지난 세션의 감점은 0 으로 본다.
std::array<std::atomic<std::uint64_t>, 5201> loyalty_penalties{};

int loyalty_penalty(std::uint16_t id) {
  if (id == 0 || id >= loyalty_penalties.size())
    return 0;
  const auto entry = loyalty_penalties[id].load(std::memory_order_relaxed);
  return (entry >> 8) == (game_publication.epoch & 0x00FFFFFFFFFFFFFF) ? static_cast<int>(entry & 0xFF) : 0;
}

void set_loyalty_penalty(std::uint16_t id, int penalty) {
  loyalty_penalties[id].store(((game_publication.epoch & 0x00FFFFFFFFFFFFFF) << 8) | static_cast<std::uint8_t>(penalty),
                              std::memory_order_relaxed);
}

ui_detail::Hook loyalty_calculation_hook{};

int calculate_loyalty(void *lord, void *officer, void *list) {
  const int loyalty = reinterpret_cast<int (*)(void *, void *, void *)>(loyalty_calculation_hook.original)(
      lord, officer, list);
  const int penalty = officer ? loyalty_penalty(native_field<std::uint16_t>(officer, 8)) : 0;
  return penalty ? (std::max)(0, (std::min)(loyalty, 100) - penalty) : loyalty;
}

void install_loyalty_penalty_hook(std::uintptr_t module) {
  const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x174BCD0),
                                           reinterpret_cast<void *>(&calculate_loyalty));
  if (!hook)
    return;

  loyalty_calculation_hook = *hook;
  if (ui_detail::enable_hook(loyalty_calculation_hook) != 0)
    loyalty_calculation_hook = {};
}
