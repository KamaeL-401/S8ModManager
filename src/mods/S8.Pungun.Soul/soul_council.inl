namespace council {
// 앞의 두 사람은 공세와 수비를 각각 주장한다. 결론과 설전은 원작이 처리한다.
constexpr const wchar_t* scripts[][6] = {
    {
        L"순찰을 늘려 민심을 다잡읍시다.", L"무작정 병사를 풀면\n백성들이 더 불안해할 겁니다.",
            L"그렇다고 성문을 비워 두자는 말이오?", L"백성들이 무엇을 두려워하는지부터 알아야겠군.",
            L"먼저 마을 어른들을 불러 보시지요.", L"성문부터 순찰을 늘리도록 건의하겠습니다."
    },
    {L"군량을 더 사들여야 합니다.", L"값을 묻지도 않고 사들이자는 거요?\n먼저 군량 장부를 살핍시다.",
        L"군사를 먹일 곡식을 언제까지 아끼기만 하겠소!", L"곡식을 사느냐, 씀씀이를 줄이느냐…",
        L"장부를 살핀 뒤 모자란 만큼만 사시지요.", L"제가 나서서 군량 매입을 청하겠습니다."},
    {L"장터를 키워 세입을 늘립시다.", L"장터를 키우는 데도 돈이 듭니다.\n당분간 지출을 줄이시지요.",
        L"돈을 아낀다고 세입이 늘겠소?", L"상인들을 불러들일 방도가 없겠는가?",
        L"우선 돈이 들지 않는 일부터 해 봅시다.", L"상인들의 사정을 듣고 상업 진흥을 청하지요."},
    {L"성을 지킬 병사를 더 모읍시다.", L"사람을 더 뽑으면 군량도 더 듭니다.\n지금 병사부터 조련합시다.",
        L"조련만으로 빈자리를 메울 수 있겠소?", L"병사를 더 뽑을지 훈련에 힘쓸지…", L"우선 있는 병사부터 조련하시지요.",
        L"필요한 병력을 헤아려 징병을 청하겠습니다."},
    {L"성벽을 손볼 곳부터 살핍시다.", L"성벽에만 의지할 수는 없소.\n파수부터 늘려야 합니다.",
        L"성벽이 튼튼해야 파수도 수월하지 않겠소?", L"성벽과 파수 중 어느 쪽이 급한가?",
        L"파수를 늘리고 그 틈에 성벽을 살피지요.", L"제가 성벽 보수를 건의하겠습니다."},
    {L"농지를 더 일구는 것이 어떻겠습니까?", L"일손을 어디서 구하시겠소?\n먼저 농가의 사정을 들어 봅시다.",
        L"그럼 일손이 닿는 곳부터 일굽시다.", L"농사철에 사람을 얼마나 쓸 수 있을까?",
        L"농가에 무리가 없을 때까지 기다리시지요.", L"일손을 헤아려 개간을 청하겠습니다."},
    {L"장터에 상인을 더 불러들입시다.", L"손님이 올 길부터 살펴야지요.\n먼저 길목의 파수를 늘립시다.",
        L"상인에게 물으면 어느 길로 오는지 알겠지요.", L"장터를 넓힐까, 길목을 살필까?",
        L"우선 장터로 드는 길부터 살펴봅시다.", L"제가 장터를 넓히자고 건의하겠습니다."},
    {L"군사를 나눠 번갈아 조련합시다.", L"훈련에만 매달리면 병사들이 지칩니다.\n쉴 틈도 주어야지요.",
        L"그래서 번을 나누자는 게 아니오!", L"파수를 서면서 언제 조련을 할까?", L"파수를 마친 병사들은 쉬게 하지요.",
        L"제가 번을 나눠 조련하는 방안을 올리겠습니다."},
};

struct Entry {
    int date;
    std::uint16_t hero, first, second;
    std::uint8_t force, city, kind, choice, story, reserved;
};

static_assert(sizeof(Entry) == 16 && std::size(scripts) == 8);
SRWLOCK lock = SRWLOCK_INIT;
std::vector<Entry> pending;
std::vector<std::pair<std::uintptr_t, std::uint16_t>> dissatisfied;
int percent = 20, decision_date = 0, played_date = 0;
unsigned roll = 0;

void clear() {
    AcquireSRWLockExclusive(&lock);
    pending.clear();
    dissatisfied.clear();
    decision_date = played_date = 0;
    ReleaseSRWLockExclusive(&lock);
}

int date(std::uintptr_t root) {
    return read<std::uint16_t>(root + 0x72d0) * 12 + read<std::uint8_t>(root + 0x72d2);
}

// 원작 설전은 출진지를 정하지 않는다. 주인공이 있는 도시에서 실제로 읽은 수치로 논제를 정한다.
struct DebateTopic { unsigned index, value; };

DebateTopic topic(std::uintptr_t city) {
    const auto order = read<std::uint8_t>(city + 0xde);
    const auto grain = read<std::uint32_t>(city + 0xc0);
    const auto soldiers = read<std::uint32_t>(city + 0xc4);
    const auto gold = read<std::uint32_t>(city + 0xbc);
    const auto commerce = read<std::uint16_t>(city + 0xd2);
    if (order < 70) return {0, order};
    if (grain < soldiers && gold >= 1000) return {1, grain};
    if (gold < 1000 && commerce < read<std::uint16_t>(city + 0xd4)) return {2, gold};
    if (soldiers < 10000 && grain >= 10000 && gold >= 1000 &&
        soldiers < reinterpret_cast<unsigned (*)(std::uintptr_t)>(game_base + 0x170cf90)(city)) return {3, soldiers};

    const auto defense = read<std::uint16_t>(city + 0xd6);
    if (defense < read<std::uint16_t>(city + 0xd8)) return {4, defense};

    const auto farms = read<std::uint16_t>(city + 0xce);
    if (farms < read<std::uint16_t>(city + 0xd0)) return {5, farms};
    if (commerce < read<std::uint16_t>(city + 0xd4)) return {6, commerce};

    return {7, soldiers};
}

thread_local struct DebateScene {
    std::uintptr_t city;
    int stamp;
    DebateTopic subject;
} debate{};

void line(Registers& r, unsigned part) {
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto hero = root ? read<std::uintptr_t>(root + 0xe0) : 0;
    const auto city = hero ? read<std::uintptr_t>(hero + 0x20) : 0;
    if (!city) return;

    const int stamp = date(root);
    if (!part || debate.city != city || debate.stamp != stamp) debate = {city, stamp, topic(city)};
    const auto [index, value] = debate.subject;
    if (part == 0) {
        static constexpr const wchar_t* reports[] = {
            L"이 고을의 치안은 %u입니다.", L"창고에 군량이 %u 남았습니다.", L"금고에 든 돈은 %u입니다.",
            L"우리 성의 병사는 %u명입니다.", L"지금 성의 방어는 %u입니다.", L"이 고을의 개발은 %u입니다.",
            L"이 고을의 상업은 %u입니다.", L"성 안의 병사가 %u명입니다."
        };

        static thread_local wchar_t report[128];
        swprintf_s(report, reports[index], value);
        wcscat_s(report, L"\n");
        wcscat_s(report, scripts[index][0]);
        r.rax = reinterpret_cast<std::uintptr_t>(report);
    } else {
        r.rax = reinterpret_cast<std::uintptr_t>(scripts[index][part]);
    }
}

// 원작의 두 사건과 추가 논의는 같은 평정에서 첫 추첨 결과 하나만 쓴다.
bool selected(int stamp, unsigned draw) {
    AcquireSRWLockExclusive(&lock);
    if (decision_date != stamp) {
        decision_date = stamp;
        roll = draw;
    }

    const bool result = played_date != stamp && roll < static_cast<unsigned>(percent);
    ReleaseSRWLockExclusive(&lock);
    return result;
}

void chance(Registers& r) {
    const auto id = read<std::uint8_t>(r.rdi + 8);
    if (id != 1 && id != 2) return;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root) return;

    // 뒤따르는 원작 비교는 (ecx - edx * 100) <= 발생 기준값(한 바이트).
    // 재발 제한과 참여 자격은 원작이 이어서 판정한다.
    const bool allow = selected(date(root), static_cast<unsigned>(r.rcx) % 100);
    r.rcx = 100u * static_cast<unsigned>(r.rdx) + (allow ? 0u : 256u);
}

void append(std::uintptr_t root, std::uintptr_t hero, std::uintptr_t a, std::uintptr_t b,
            std::uint8_t kind, std::uint8_t choice) {
    if (!hero || !a || hero == a || (b && (hero == b || a == b))) return;

    const auto force = read<std::uintptr_t>(hero + 0x18), city = read<std::uintptr_t>(hero + 0x20);
    if (!force || !city || read<std::uintptr_t>(a + 0x18) != force ||
        (b && read<std::uintptr_t>(b + 0x18) != force)) return;

    const int stamp = date(root);
    const auto index =
        kind != 1 ? 0u : debate.city == city && debate.stamp == stamp ? debate.subject.index : topic(city).index;

    Entry entry{stamp, read<std::uint16_t>(hero + 8), read<std::uint16_t>(a + 8),
        b ? read<std::uint16_t>(b + 8) : std::uint16_t{}, read<std::uint8_t>(force + 8),
        read<std::uint8_t>(city + 8), kind, choice, static_cast<std::uint8_t>(index),
        static_cast<std::uint8_t>(kind == 1 ? 2 : 0)};

    AcquireSRWLockExclusive(&lock);
    pending.push_back(entry);
    ReleaseSRWLockExclusive(&lock);
}

// 관직 변경 루프의 부호 판정과 같은 대상을 모은다. 충성도 차감이 생략되는 주인공도 포함된다.
void begin_offices(Registers&) {
    AcquireSRWLockExclusive(&lock);
    dissatisfied.clear();
    ReleaseSRWLockExclusive(&lock);
}

void office_change(Registers& r) {
    if (static_cast<std::int32_t>(r.rsi) >= 0) return;

    const auto id = read<std::uint16_t>(r.rdi + 8);
    if (!id) return;

    AcquireSRWLockExclusive(&lock);
    dissatisfied.emplace_back(read<std::uintptr_t>(r.rdi + 0x18), id);
    ReleaseSRWLockExclusive(&lock);
}

// 240314 안내 분기에 도달한 세력만 전달한다. 다른 세력의 인사 처리 중에는 이 분기를 타지 않는다.
void office_notice(Registers& r) {
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto hero = read<std::uintptr_t>(root + 0xe0);
    const auto force = read<std::uint8_t>(r.r13 + 8);
    const auto player = read<std::uint16_t>(hero + 8);
    const auto stamp = date(root);
    AcquireSRWLockExclusive(&lock);
    for (auto [owner, id] : dissatisfied)
        if (owner == r.r13) pending.push_back(Entry{stamp, player, id, 0, force, 0, 0, 0, 0, 1});
    dissatisfied.clear();
    ReleaseSRWLockExclusive(&lock);
}

void record(std::uintptr_t state, bool petition) {
    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    if (!root) return;

    AcquireSRWLockExclusive(&lock);
    played_date = date(root);
    ReleaseSRWLockExclusive(&lock);
    const auto choice = read<unsigned>(state + 0x4b0);
    const auto second = petition ? 0 : read<std::uintptr_t>(state + 0x4a0);
    if (choice > 2 || (!petition && !second)) return;

    append(root, read<std::uintptr_t>(root + 0xe0), read<std::uintptr_t>(state + 0x498),
           second, petition ? 2 : 1, static_cast<std::uint8_t>(choice));
}

// 상위 바이트는 소속 세력, 하위 바이트는 원작이 뽑은 조력자의 사양 확률이다.
std::array<std::uint16_t, OFFICER_COUNT + 1> reluctance{};

void volunteer(Registers& r) {
    if (!static_cast<unsigned>(r.rax)) return;

    const auto caller = read<std::uintptr_t>(r.rbp + 0x5f) - game_base;
    // 내정과 징병의 자발적 협력만 조정한다. 지정된 협력과 다른 사건은 그대로 둔다.
    if ((caller != 0x17a95df && caller != 0x18263a4) || read<int>(r.rdi + 0x28)) return;

    const auto helper = read<std::uintptr_t>(r.rdi + 0x30);
    const auto actor = read<std::uintptr_t>(r.rdi + 8);
    if (!helper || !actor) return;

    const auto id = read<std::uint16_t>(helper + 8);
    if (id > OFFICER_COUNT) return;

    AcquireSRWLockShared(&lock);
    const auto entry = reluctance[id];
    ReleaseSRWLockShared(&lock);
    if (!entry) return;

    const auto force = read<std::uintptr_t>(actor + 0x18);
    if (!force || read<std::uintptr_t>(helper + 0x18) != force ||
        read<std::uint8_t>(force + 8) != (entry >> 8) || bonded(actor, helper)) return;

    const auto memory = reaction_for(id, read<std::uint16_t>(actor + 8));
    if (memory.reason == soul::Recollection::rescue ||
        (memory.reason == soul::Recollection::release && memory.other == id)) return;

    static thread_local std::minstd_rand generator(GetTickCount());
    if (std::uniform_int_distribution<int>(0, 99)(generator) < (entry & 255))
        r.rax = 0;
}

void assistance(Registers& r) {
    const auto key = static_cast<unsigned>(r.rdx);
    const bool recruit = key == 4360394 || key == 4360395 || (key >= 340083 && key <= 340085);
    if (!recruit && key != 340075 && key != 340076 && key != 4360398) return;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto actor = read<std::uintptr_t>(r.rcx + 8);
    if (root && actor == read<std::uintptr_t>(root + 0xe0))
        append(root, actor, read<std::uintptr_t>(r.rcx + 0x30), 0, recruit ? 4 : 3, 0);
}
}

extern "C" __declspec(dllexport) void SoulCooperationV1(const std::uint16_t* values) {
    AcquireSRWLockExclusive(&council::lock);
    std::copy_n(values, council::reluctance.size(), council::reluctance.begin());
    ReleaseSRWLockExclusive(&council::lock);
}

extern "C" __declspec(dllexport) void SoulCouncilRateV1(int percent) {
    AcquireSRWLockExclusive(&council::lock);
    council::percent = percent;
    ReleaseSRWLockExclusive(&council::lock);
}

extern "C" __declspec(dllexport) int SoulCouncilDrawV1(int stamp, unsigned fallback) {
    return council::selected(stamp, fallback);
}

extern "C" __declspec(dllexport) int SoulCouncilV1(council::Entry* out, int ack) {
    AcquireSRWLockExclusive(&council::lock);
    auto& rows = council::pending;
    const int found = !rows.empty();
    if (found) {
        if (ack) rows.erase(rows.begin());
        else *out = rows.front();
    }

    ReleaseSRWLockExclusive(&council::lock);
    return found;
}

extern "C" __declspec(dllexport) const wchar_t* SoulCouncilLineV1(unsigned story, unsigned part) {
    return story < 8 && part < 6 ? council::scripts[story][part] : nullptr;
}

extern "C" __declspec(dllexport) int SoulCouncilBondV1(unsigned a, unsigned b) {
    if (!game_base) return 0;

    const auto root = read<std::uintptr_t>(game_base + CITY_WORLD_POINTER_RVA);
    const auto first = read<std::uintptr_t>(root + ROOT_OFFICERS + a * 8);
    const auto second = read<std::uintptr_t>(root + ROOT_OFFICERS + b * 8);

    return first && second && bonded(first, second);
}
