// 원작 명부에서 실제 장수만 번호순으로 읽는다. 이름, 능력이 없는 예약 칸은 다음 조사로 미룬다.
struct AdditionalOfficer {
    std::uint16_t id;
    std::uint8_t stats[5], personality, greed, values;
};

static_assert(sizeof(AdditionalOfficer) == 10);

bool read_additional(std::uintptr_t person, unsigned id, AdditionalOfficer& row) {
    if (!person || read<std::uintptr_t>(person) != game_base + 0x2688548 ||
        read<std::uint16_t>(person + 8) != id) return false;

    const auto surname = read<std::uint16_t>(person + 0x28);
    const auto given = read<std::uint16_t>(person + 0x2a);
    if ((!surname || surname == UINT16_MAX) && (!given || given == UINT16_MAX)) return false;

    std::memcpy(row.stats, reinterpret_cast<const void*>(person + 0x39), sizeof(row.stats));
    if (std::none_of(std::begin(row.stats), std::end(row.stats), [](auto n) { return n && n != 255; }))
        std::memcpy(row.stats, reinterpret_cast<const void*>(person + 0xaa), sizeof(row.stats));
    if (std::none_of(std::begin(row.stats), std::end(row.stats), [](auto n) { return n && n != 255; })) return false;

    row.id = static_cast<std::uint16_t>(id);
    row.personality = read<std::uint8_t>(person + 0x64);
    row.greed = read<std::uint8_t>(person + 0x82);
    row.values = read<std::uint8_t>(person + 0xa4);

    return true;
}

// 이전 저장에 영혼이 없는 추가 장수가 새 주인공이 된 경우만 현재 장수를 읽는다.
extern "C" __declspec(dllexport) int SoulAdditionalHeroV1(unsigned id, AdditionalOfficer* out) {
    if (!game_base || !out || id <= OFFICER_COUNT || id > 5200) return 0;
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    return root && read_additional(read<std::uintptr_t>(root + 0xe0), id, *out);
}

extern "C" __declspec(dllexport) unsigned SoulAdditionalV1(AdditionalOfficer* out, unsigned capacity) {
    if (!game_base || !out || capacity < 5200 - OFFICER_COUNT) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root) return 0;

    const auto hero = read<std::uintptr_t>(root + 0xe0);
    if (!hero) return 0;

    unsigned count = 0;
    for (unsigned id = OFFICER_COUNT + 1; id <= 5200; ++id) {
        const auto person = read<std::uintptr_t>(root + ROOT_OFFICERS + id * 8);
        if (person != hero && read_additional(person, id, out[count])) ++count;
    }

    return count;
}
