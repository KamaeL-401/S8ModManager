// 보주 능력 가산만 전달한다. 원작의 기본 능력 저장칸과 위명 보정은 건드리지 않는다.
namespace jewels {
constexpr unsigned limit = 5200;
std::array<std::atomic<std::uint64_t>, limit + 1> bonuses{};

struct Student {
    std::uint16_t id, merit;
};

extern "C" __declspec(dllexport) unsigned SoulJewelRosterV1(Student* out, unsigned capacity) {
    if (!game_base || !out || capacity < limit) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root) return 0;

    const auto hero = read<std::uintptr_t>(root + 0xe0);
    if (!hero) return 0;

    unsigned count = 0;
    const auto role_of = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + 0x17126c0);

    for (unsigned id = 1; id <= limit; ++id) {
        const auto person = read<std::uintptr_t>(root + ROOT_OFFICERS + id * 8);
        if (!person || person == hero || read<std::uintptr_t>(person) != game_base + 0x2688548 ||
            read<std::uint16_t>(person + 8) != id) continue;

        const auto role = role_of(person);
        if (role >= 1 && role <= 10)
            out[count++] = {static_cast<std::uint16_t>(id), read<std::uint16_t>(person + 0x100)};
    }

    return count;
}

extern "C" __declspec(dllexport) void SoulJewelBonusV1(unsigned id, std::uint64_t stats) {
    if (!id) {
        for (auto& value : bonuses) value.store(0, std::memory_order_relaxed);
    } else if (id <= limit) bonuses[id].store(stats, std::memory_order_relaxed);
}

// 0x175c6a0의 일반 장수 반환 경로. 주인공과 원작의 특수 가산은 이 지점을 거치지 않는다.
void bonus(Registers& regs) {
    const auto stat = static_cast<unsigned char>(regs.rdi);
    if (!regs.rbx || stat < 1 || stat > 5) return;

    const auto id = read<std::uint16_t>(regs.rbx + 8);
    if (id <= limit)
        regs.rax = (bonuses[id].load(std::memory_order_relaxed) >> (8 * (stat - 1))) & 255;
}

// 장수 교체 직후의 실제 주인공을 확인하고 이미 열려 있는 보주에 합친다.
extern "C" __declspec(dllexport) int SoulOpenJewelsV1(unsigned id, const std::uint8_t* earned, unsigned size) {
    if (!game_base || !earned || size != 34) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto hero = root ? read<std::uintptr_t>(root + 0xe0) : 0;
    if (!hero || read<std::uint16_t>(hero + 8) != id) return 0;

    auto* opened = reinterpret_cast<std::uint8_t*>(root + 0x71e0);
    for (unsigned i = 0; i < size; ++i)
        if (earned[i]) opened[i] |= earned[i];
    return 1;
}
}
