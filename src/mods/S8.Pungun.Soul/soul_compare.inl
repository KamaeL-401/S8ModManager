// 모드 폴더에 compare 파일이 있을 때만 돈다. 지금 올라온 장수 자료로 충성과 등용 계산을
// 원작 거리와 바뀐 거리로 한 번씩 불러 compare.csv 에 적는다. 게임 값은 바꾸지 않는다.
// 충성 0x174BCD0(군주, 장수, 군주 가족 목록), 등용 0x1756EA0(조건 묶음) 은 거리를 안에서 부른다.
constexpr std::uintptr_t LOYALTY = 0x174bcd0, RECRUIT = 0x1756ea0, RANK = 0x1711890, PARAMETERS = 0x3bae610;

struct RecruitTerms {
    std::uintptr_t recruiter, target;
    int kind;
    std::uint8_t rank;
    int* reason;
    std::uintptr_t gift;
    int loyalty_rule;
    std::uintptr_t fixed;
    std::uint8_t ignore_lord;
    std::uintptr_t unused;
    std::uint8_t certain;
};

static_assert(offsetof(RecruitTerms, rank) == 0x14 && offsetof(RecruitTerms, loyalty_rule) == 0x28 &&
              offsetof(RecruitTerms, ignore_lord) == 0x38 && offsetof(RecruitTerms, certain) == 0x48);

std::uintptr_t lord_of(std::uintptr_t person) {
    __try {
        const auto force = read<std::uintptr_t>(person + 0x18);
        return force ? read<std::uintptr_t>(force + 0xc0) : 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

int loyalty(std::uintptr_t lord, std::uintptr_t person, bool original) {
    std::uintptr_t family[4]{};
    original_distance = original;
    int value = -1;

    __try {
        value = reinterpret_cast<int (*)(std::uintptr_t, std::uintptr_t, void*)>(game_base + LOYALTY)(lord,
            person, family);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }

    original_distance = false;
    return value;
}

int recruit(std::uintptr_t lord, std::uintptr_t person, bool original, int& reason) {
    reason = 0;
    original_distance = original;
    int value = -1;

    __try {
        const auto rank = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(game_base + RANK)(person);
        RecruitTerms terms{lord, person, 0, rank, &reason};

        // 다른 세력 소속 장수는 친분이 없으면 값을 내기 전에 막힌다. 여기서는 친분이 있다고 본다.
        // 시작할 때는 모두 충성이 95 를 넘어 막히므로 충성 문턱도 보지 않는 조건으로 부른다.
        const bool serving = lord_of(person) != 0;
        terms.certain = serving;
        terms.loyalty_rule = serving;
        value = reinterpret_cast<int (*)(RecruitTerms*)>(game_base + RECRUIT)(&terms);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }

    original_distance = false;
    return value;
}

void compare() {
    if (GetFileAttributesW((folder + L"compare").c_str()) == INVALID_FILE_ATTRIBUTES)
        return;

    std::uintptr_t person = 0;
    for (unsigned i = 0; i < 600 && !(officer_ready(521, person) && officer_ready(952, person)); ++i)
        Sleep(500);

    // 시험 게임은 켠 뒤 30초쯤에 저장을 스스로 불러온다. 도중에 장수 자료가 바뀌지 않게 그 뒤에 시작한다.
    Sleep(60000);
    FILE* file = nullptr;
    if (_wfopen_s(&file, (folder + L"compare.csv").c_str(), L"w") || !file)
        return;

    for (const unsigned at : {0x2a1cu, 0x2a20u, 0x2a24u, 0x2a28u, 0x2a2cu, 0x2a30u, 0x2a34u, 0x2a44u, 0x2a48u, 0x2a50u,
                              0x2a54u, 0x2a58u, 0x2a64u, 0x2a68u, 0x2a6cu, 0x2a70u, 0x2c04u, 0x2c20u, 0x2c24u, 0x2c28u,
                              0x2c2cu, 0x2c30u})
        std::fprintf(file, "상수,%x,%d\n", at, read<int>(game_base + PARAMETERS + at));
    std::array<std::uintptr_t, OFFICER_COUNT + 1> people{}, lords{};
    for (unsigned id = 1; id <= OFFICER_COUNT; ++id)
        if (officer_ready(id, people[id]))
            lords[id] = lord_of(people[id]);
    const auto distance = reinterpret_cast<std::uint8_t (*)(std::uintptr_t, std::uintptr_t)>(game_base + DISTANCE);

    for (unsigned id = 1; id <= OFFICER_COUNT; ++id) {
        const auto own = lords[id];
        if (!people[id])
            continue;

        std::fprintf(file, "장수,%u,%u,%u", id, own ? read<std::uint16_t>(own + 8) : 0,
            read<std::uint8_t>(people[id] + 0xec));
        if (own && own != people[id])
            std::fprintf(file, ",%d,%d,%u", loyalty(own, people[id], true), loyalty(own, people[id], false),
                distance(own, people[id]));
        std::fputc('\n', file);
        if (own == people[id])
            continue;

        for (unsigned lord = 1; lord <= OFFICER_COUNT; ++lord) {
            if (!people[lord] || lords[lord] != people[lord] || people[lord] == own)
                continue;

            int why_before = 0, why_after = 0;
            const int before = recruit(people[lord], people[id], true, why_before);
            const int after = recruit(people[lord], people[id], false, why_after);
            std::fprintf(file, "등용,%u,%u,%d,%d,%d,%d\n", lord, id, before, why_before, after, why_after);
        }
    }

    for (unsigned a = 1; a <= OFFICER_COUNT; ++a) {
        for (unsigned b = a + 1; b <= OFFICER_COUNT; ++b) {
            if (!people[a] || !people[b] || !bonded(people[a], people[b]))
                continue;

            original_distance = true;
            const unsigned before = distance(people[a], people[b]);
            original_distance = false;
            std::fprintf(file, "인연,%u,%u,%u,%u,%u,%d\n", a, b, before, distance(people[a], people[b]),
                distance(people[b], people[a]),
                         family(people[a], people[b]));
        }
    }

    std::fclose(file);
}
