namespace ambition {
// 장수 +0x5e의 하위 네 자리는 의리, 상위 네 자리는 야망이다.
// 번호로 원본 명부를 재조회하지 않아 편집한 장수와 자녀의 현재 값도 반영된다.
template<auto Source, auto Target, int Indirect = -1>
void load(Registers& regs) {
    auto officer = regs.*Source;
    if constexpr (Indirect >= 0)
        officer = read<std::uintptr_t>(officer + Indirect);
    regs.*Target = officer ? read<std::uint8_t>(officer + 0x5e) >> 4
                           : read<std::uint8_t>(game_base + 0x3bb0adc);
}

Site site(std::uintptr_t rva, std::uint8_t destination, MidHandler handler) {
    // call 685840 / movzx 대상, byte ptr [rax+24cc]
    const auto delta = static_cast<std::int32_t>(0x685840 - static_cast<int>(rva) - 5);
    std::vector<std::uint8_t> code{0xe8, 0, 0, 0, 0};
    std::memcpy(code.data() + 1, &delta, sizeof(delta));
    if (rva == 0x177463e) code.push_back(0x44); // r9d
    code.insert(code.end(), {0x0f, 0xb6, destination, 0xcc, 0x24, 0, 0});

    return {rva, std::move(code), handler, false, Replay::omit};
}

void check() {
    std::uintptr_t officer = 0;
    for (unsigned i = 0; ; ++i) {
        if (officer_ready(521, officer) && officer_ready(952, officer)) break;
        if (i == 600) return;
        Sleep(500);
    }

    Sleep(2000);
    FILE* file = nullptr;
    if (_wfopen_s(&file, (folder + L"ambition-test.csv").c_str(), L"w") || !file) return;

    const auto value = reinterpret_cast<unsigned (*)(std::uintptr_t)>(game_base + 0x170c5c0);
    const auto field = reinterpret_cast<unsigned (*)(std::uintptr_t, std::uintptr_t)>(game_base + 0x1b9ee80);
    const auto honor = reinterpret_cast<unsigned (*)(std::uintptr_t)>(game_base + 0x1711b00);
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    std::fputs("id,packed,ambition,field,honor,after\n", file);

    for (unsigned id = 1; id <= OFFICER_COUNT; ++id) {
        officer = read<std::uintptr_t>(root + ROOT_OFFICERS + id * 8);
        if (!officer || read<std::uint16_t>(officer + 8) != id) continue;

        const unsigned packed = read<std::uint8_t>(officer + 0x5e);
        const unsigned a = value(officer), f = field(0, officer), h = honor(officer);
        std::fprintf(file, "%u,%u,%u,%u,%u,%u\n", id, packed, a, f, h, read<std::uint8_t>(officer + 0x5e));
    }

    std::fclose(file);
}
} // namespace ambition
