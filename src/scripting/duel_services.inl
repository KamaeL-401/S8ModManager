// Duel setup (14A6960, its first argument the duel context) deals each of the two
// participants (context +0x400, 0xA8 apart) twelve cards of value 1..5 into a draw pile
// (participant +0x18 vector) and moves four into the hand (+0x30 vector). A card is 0x14
// bytes with its value at +4; 6 and 7 are special cards and are left alone. After setup,
// one chosen officer's low cards are raised to a floor.
ui_detail::Hook duel_setup_hook{};

constexpr std::size_t duel_participants_offset = 0x400;
constexpr std::size_t duel_participant_size = 0xA8;
constexpr std::size_t duel_pile_offset = 0x18;
constexpr std::size_t duel_hand_offset = 0x30;
constexpr std::size_t duel_card_size = 0x14;
constexpr std::int32_t duel_highest_plain_card = 5;

// Officer ID in the low 16 bits, floor (0 = off) in the next 8.
std::atomic<std::uint32_t> duel_card_floor{0};

void raise_duel_cards(std::byte *vector, std::int32_t floor) {
  auto *card = read_native<std::byte *>(vector).value_or(nullptr);
  auto *end = read_native<std::byte *>(vector + 8).value_or(nullptr);
  if (!card || !end || end < card || (end - card) % duel_card_size || end - card > 64 * duel_card_size)
    return;

  for (; card < end; card += duel_card_size) {
    auto &value = *reinterpret_cast<std::int32_t *>(card + 4);
    if (value >= 1 && value < floor)
      value = floor;
  }
}

bool duel_setup(std::byte *context, std::uint8_t mode) {
  const auto original = reinterpret_cast<bool (*)(std::byte *, std::uint8_t)>(duel_setup_hook.original);
  const bool result = original(context, mode);
  const auto setting = duel_card_floor.load(std::memory_order_relaxed);
  const auto officer_id = static_cast<std::uint16_t>(setting & 0xFFFF);
  const auto floor = std::min<std::int32_t>(static_cast<std::int32_t>(setting >> 16), duel_highest_plain_card);
  if (!context || !officer_id || floor < 2)
    return result;

  for (std::size_t index = 0; index < 2; ++index) {
    auto *participant = context + duel_participants_offset + index * duel_participant_size;
    auto *officer = read_native<std::byte *>(participant).value_or(nullptr);
    if (!officer || read_native<std::uint16_t>(officer + 8).value_or(0) != officer_id)
      continue;

    raise_duel_cards(participant + duel_pile_offset, floor);
    raise_duel_cards(participant + duel_hand_offset, floor);
  }

  return result;
}

std::optional<std::int64_t> invoke_duel_service(Operation operation, std::uint64_t target, std::int64_t argument) {
  if (operation != Operation::SetDuelCardFloor)
    return std::nullopt;

  const auto floor = static_cast<std::uint32_t>(std::clamp<std::int64_t>(argument, 0, duel_highest_plain_card));
  duel_card_floor.store(floor && target ? (static_cast<std::uint32_t>(target & 0xFFFF) | floor << 16) : 0);
  return 0;
}
