namespace cheat_palette {
// Labels passed to the supported builds' Checkbox. Keep the ImGui suffix for identity, but show the player-facing name.
struct Setting {
  std::string_view label;
  std::wstring_view name;
};
#define S8_CHEAT_CHECK(label) Setting{label, L##label}
constexpr Setting tactics_setting = S8_CHEAT_CHECK("기재로 열린 전법을 ‘사용 가능’ 탭에 표시");
constexpr Setting successor_setting{"후계자", L"후계자 보정"};

constexpr Setting settings[]{
    S8_CHEAT_CHECK("시나리오 수정"), S8_CHEAT_CHECK("군주 전용 관직"), S8_CHEAT_CHECK("교지 <-> 건녕 도로 차단"),
    S8_CHEAT_CHECK("교지 <-> 회계 도로 차단"), S8_CHEAT_CHECK("조조 하후돈 가문 통합"),
    S8_CHEAT_CHECK("주인공 시작 교류치 수정"),
    S8_CHEAT_CHECK("중지성성, 주인공 성장 없음 설정"), S8_CHEAT_CHECK("사망장수 및 등용장수 알림"),
    S8_CHEAT_CHECK("재야 장수 등장 알림"),
    S8_CHEAT_CHECK("상성 인게임 표시"), S8_CHEAT_CHECK("도시명 변경"), S8_CHEAT_CHECK("행동력 무제한"),
    S8_CHEAT_CHECK("견문 시 민심 최대"),
    S8_CHEAT_CHECK("청부 무제한 (주점)"), S8_CHEAT_CHECK("명품 자동 배분 (평정 끝날 때)"),
    S8_CHEAT_CHECK("임무 미지원시 배정 제외"),
    S8_CHEAT_CHECK("등록명품 상점 등장"), S8_CHEAT_CHECK("내정 배율 적용"),
    S8_CHEAT_CHECK("특정 군주 관작 이벤트 막힘 조건 해제"),
    {"0 고정", L"악명 0 고정"}, S8_CHEAT_CHECK("목록 기재 설명 표시"), S8_CHEAT_CHECK("기재 3슬롯 활성화"),
    S8_CHEAT_CHECK("AI 무장 자동성장"), S8_CHEAT_CHECK("고수치 통솔 선공 밀림 버그 수정"),
    S8_CHEAT_CHECK("복병 공황 확률 버그 수정"),
    S8_CHEAT_CHECK("게임 중 시나리오 설정 편집"), S8_CHEAT_CHECK("만병 습득 조건 해제"),
    S8_CHEAT_CHECK("상병 습득 조건 해제"),
    S8_CHEAT_CHECK("유목기병 습득 조건 해제"), S8_CHEAT_CHECK("단절 영토 무장 이동 제한"),
    S8_CHEAT_CHECK("능력치 한계돌파"),
    S8_CHEAT_CHECK("도시 이동 후 평정 지속"), S8_CHEAT_CHECK("무장 능력 제한"),
    S8_CHEAT_CHECK("세력 도시 재야 무장 처단"),
    S8_CHEAT_CHECK("부하의 군주 이동 제안"), S8_CHEAT_CHECK("즉시 경애 맺기"), S8_CHEAT_CHECK("혐오/상극 무시 경애"),
    S8_CHEAT_CHECK("무조건 공명 발생"), S8_CHEAT_CHECK("무장 충성도 100"), S8_CHEAT_CHECK("도시 이벤트 생략"),
    S8_CHEAT_CHECK("AI 친밀도 상승"), S8_CHEAT_CHECK("군주 상성 등용 제한"), S8_CHEAT_CHECK("보주 필승 소양 획득"),
    S8_CHEAT_CHECK("AI 포로 처형 조건 변경"), S8_CHEAT_CHECK("부장도 함께 포로"),
    S8_CHEAT_CHECK("고립 도시 무조건 포로"),
    S8_CHEAT_CHECK("도독 포로 직접 처분"), S8_CHEAT_CHECK("원군 도착 즉시 행동"),
    S8_CHEAT_CHECK("수비측 원군 위치 변경"),
    S8_CHEAT_CHECK("공방 계산 오리지널화"), S8_CHEAT_CHECK("포탑 공격 강화"), S8_CHEAT_CHECK("단기접전 대기일수 변경"),
    S8_CHEAT_CHECK("단기접전 패배시 명마 보유자도 포박됨"), S8_CHEAT_CHECK("방어측 최소 무력 조건 해제"),
    S8_CHEAT_CHECK("공격측 무력 비교 조건 해제"),
    {"주인공##FOOTER_WIDGET", L"주인공 위젯"}, {"모든무장##FOOTER_WIDGET", L"모든무장 위젯"},
    {"알림확인##FOOTER_WIDGET", L"알림확인 위젯"},
    S8_CHEAT_CHECK("파일 로그 출력"), {"배속", L"게임 속도 배속"}, S8_CHEAT_CHECK("시작 시 치트창 표시"),
    S8_CHEAT_CHECK("매월 평정 실시"), S8_CHEAT_CHECK("매 계절 첫 달에만 충전"),
    tactics_setting,
    S8_CHEAT_CHECK("주인공 상극 차단"), S8_CHEAT_CHECK("CPU 태수 조건 보정"),
    S8_CHEAT_CHECK("직접 조작 부대의 신청·응전 선택"), S8_CHEAT_CHECK("수비 AI 수상 요격"),
    S8_CHEAT_CHECK("수비 AI 여울 우선"),
    S8_CHEAT_CHECK("무장 등급 표시"), S8_CHEAT_CHECK("무장 등급 편집"), S8_CHEAT_CHECK("범용 무장 편집"),
    S8_CHEAT_CHECK("범용 무장 주인공"), S8_CHEAT_CHECK("추가 기재 활성화"),
    S8_CHEAT_CHECK("전투 BGM 사용"), S8_CHEAT_CHECK("공격측 총대장 우선"), S8_CHEAT_CHECK("수비측 총대장 우선"),
    S8_CHEAT_CHECK("관할 도시 원군 직접 편성"), S8_CHEAT_CHECK("타세력 교류 제한"), S8_CHEAT_CHECK("명품 전법 편집"),
    // V1.16
    S8_CHEAT_CHECK("주인공 태수 직할 도시 보장"), S8_CHEAT_CHECK("방랑군 해산 시기"),
    S8_CHEAT_CHECK("주인공 소속 방랑군도 해산"),
    // V1.17
    S8_CHEAT_CHECK("결전 원군 자유 배치"), S8_CHEAT_CHECK("아군 전체 턴 종료"), S8_CHEAT_CHECK("단련"),
    S8_CHEAT_CHECK("연회"), S8_CHEAT_CHECK("낚시꾼"), S8_CHEAT_CHECK("상극 해소 시 등용 허용"),
    S8_CHEAT_CHECK("타 군단 도독 소속도시 편입"), S8_CHEAT_CHECK("배명·전속 희망 연의전 개방"),
    S8_CHEAT_CHECK("주인공 출전 우대 해제"), S8_CHEAT_CHECK("방랑군 동맹 기간 제한"), S8_CHEAT_CHECK("군사"),
    S8_CHEAT_CHECK("도독"),
    successor_setting, {"내정 BGM 사용", L"내정 BGM 사용 (타이틀·설전)"},
    S8_CHEAT_CHECK("세력 규모별 BGM"), {"화해 보주 확장", L"화해 보주 확장 (원수 화해)"},
    {"강행개문 확장", L"강행개문 확장 (면회·절연)"}};
#undef S8_CHEAT_CHECK

using Values = std::array<std::int8_t, std::size(settings)>;

constexpr Values empty_values() {
  Values values{};
  values.fill(-1);
  return values;
}

constexpr int owner = -10013;
constexpr wchar_t source_name[] = L"통합치트";
constexpr int editor_owner = -10014;

// The call site identifies the launcher, including buttons whose visible label is
// reused elsewhere. Only observe clicks the vendor UI enables. One table per build;
// V1.13·V1.14 share the V1.15 one as before.
struct Editor {
  std::wstring_view name;
  unsigned button_return, open_flag;
};

constexpr Editor editors[]{
    {L"도시 관리", 0x145616, 0x55b01f}, {L"명품", 0x14572f, 0x55afd3},
    {L"보주 목록 관리", 0x145ec0, 0x55b127}, {L"자녀 관리", 0x149d10, 0x55b01d},
    {L"주인공", 0x14e9cd, 0x55b0ac}, {L"모든 무장", 0x14ea8f, 0x55b02e},
    {L"전법 및 특기 일괄 변경", 0x14f259, 0x55afd5}, {L"무장 기재 배정기", 0x14f329, 0x58b917},
    {L"기재 편집", 0x14f456, 0x58b74e}, {L"전투 환경·조건·책략 설정", 0x14ab44, 0x55afd0},
    {L"전법 편집", 0x14cab7, 0x55af4c}, {L"종합 편집", 0x14cb68, 0x58ac22},
    {L"군주 관직 편집", 0x154790, 0x5800c8}, {L"전투맵 편성기", 0x15713d, 0x58ac26},
    {L"전기 목록 관리", 0x1574a6, 0x58b447}, {L"세력별 기술력 편집 및 초기화", 0x1618bb, 0x55afd2},
    {L"평정 주기 설정 및 전략 P 편집", 0x161973, 0x55b09e}, {L"BGM 설정", 0x141c00, 0x55d50b},
    {L"청부 목록", 0, 0}}; // V1.16 에만 있는 단추. 돌아올 주소 0 은 어떤 부른 자리와도 맞지 않는다.

// V1.152: 같은 순서. 단추 뒤 「열림」 표시 쓰기와 단추 앞 이름 글자로 맞췄다(docs/research/hid-1.152-compat.md).
constexpr Editor editors_v1152[]{
    {L"도시 관리", 0x146766, 0x55f07f}, {L"명품", 0x14687f, 0x55f034},
    {L"보주 목록 관리", 0x147010, 0x55f187}, {L"자녀 관리", 0x14b5fe, 0x55f07d},
    {L"주인공", 0x15020d, 0x55f0f8}, {L"모든 무장", 0x1502cf, 0x55f08e},
    {L"전법 및 특기 일괄 변경", 0x150a99, 0x55f035}, {L"무장 기재 배정기", 0x150b69, 0x58f8ff},
    {L"기재 편집", 0x150c96, 0x58f5de}, {L"전투 환경·조건·책략 설정", 0x14c464, 0x55f030},
    {L"전법 편집", 0x14e391, 0x55efac}, {L"종합 편집", 0x14e43d, 0x58ec82},
    {L"군주 관직 편집", 0x155f90, 0x584128}, {L"전투맵 편성기", 0x1588fd, 0x58ec86},
    {L"전기 목록 관리", 0x158c66, 0x58f4bf}, {L"세력별 기술력 편집 및 초기화", 0x162fab, 0x55f032},
    {L"평정 주기 설정 및 전략 P 편집", 0x163063, 0x55f0a4}, {L"BGM 설정", 0x142de0, 0x56156b},
    {L"청부 목록", 0, 0}};

static_assert(std::size(editors_v1152) == std::size(editors));

// V1.153: V1.152 와 코드가 통째로 0xDB0, 자료가 대개 0x2010 밀렸다. 「열림」 표시 몇 칸은 자리가 바뀌어 그 칸을 쓰는
// 명령에서 하나씩 읽었다(docs/research/hid-1.152-compat.md 「V1.153」).
constexpr Editor editors_v1153[]{
    {L"도시 관리", 0x147516, 0x56108f}, {L"명품", 0x14762f, 0x56104b},
    {L"보주 목록 관리", 0x147dc0, 0x561197}, {L"자녀 관리", 0x14c3ae, 0x56108e},
    {L"주인공", 0x150fbd, 0x56110c}, {L"모든 무장", 0x15107f, 0x56109e},
    {L"전법 및 특기 일괄 변경", 0x151849, 0x561059}, {L"무장 기재 배정기", 0x151919, 0x59f1cf},
    {L"기재 편집", 0x151a46, 0x59eeba}, {L"전투 환경·조건·책략 설정", 0x14d214, 0x561048},
    {L"전법 편집", 0x14f141, 0x560fb4}, {L"종합 편집", 0x14f1ed, 0x590c92},
    {L"군주 관직 편집", 0x156d40, 0x586138}, {L"전투맵 편성기", 0x1596ad, 0x590c96},
    {L"전기 목록 관리", 0x159a16, 0x59ed8f}, {L"세력별 기술력 편집 및 초기화", 0x163d5b, 0x561049},
    {L"평정 주기 설정 및 전략 P 편집", 0x163e13, 0x5610fb}, {L"BGM 설정", 0x143b90, 0x56357b},
    {L"청부 목록", 0, 0}};

static_assert(std::size(editors_v1153) == std::size(editors));

// V1.16: 코드는 대개 +0x3CE0~+0x4230, 자료는 +0x136E0~+0x15CF0 밀렸다. V1.153 의 주소마다 그 자리의 명령(상대 주소 칸은
// 가림)을 새 판에서 찾고, 자료 주소는 그 주소를 쓰는 명령을 따라 옮겼다. 「청부」 단추는 이 판에 새로 생겼다.
constexpr Editor editors_v116[]{
    {L"도시 관리", 0x14b29c, 0x57476f}, {L"명품", 0x14b3b1, 0x574724},
    {L"보주 목록 관리", 0x14bbf1, 0x574886}, {L"자녀 관리", 0x1504ae, 0x57476e},
    {L"주인공", 0x154eed, 0x5747ed}, {L"모든 무장", 0x154faf, 0x57477e},
    {L"전법 및 특기 일괄 변경", 0x155779, 0x574725}, {L"무장 기재 배정기", 0x155849, 0x5b4ea4},
    {L"기재 편집", 0x155976, 0x5b4b9f}, {L"전투 환경·조건·책략 설정", 0x151314, 0x574720},
    {L"전법 편집", 0x153241, 0x5746a4}, {L"종합 편집", 0x1532ed, 0x5a416b},
    {L"군주 관직 편집", 0x15ac70, 0x599828}, {L"전투맵 편성기", 0x15d364, 0x5a416f},
    {L"전기 목록 관리", 0x15d6b4, 0x5a4bbd}, {L"세력별 기술력 편집 및 초기화", 0x167f8b, 0x574722},
    {L"평정 주기 설정 및 전략 P 편집", 0x168043, 0x574796}, {L"BGM 설정", 0x147870, 0x576c6a},
    {L"청부 목록", 0x14b456, 0x5a43c5}};

static_assert(std::size(editors_v116) == std::size(editors));

constexpr Editor editors_v117[]{
    {L"도시 관리", 0x1632cc, 0x5b5c04}, {L"명품", 0x1633e1, 0x5b5bc5},
    {L"보주 목록 관리", 0x163c31, 0x5b5d27}, {L"자녀 관리 · 배우자 동행", 0x168a5d, 0x5b5c03},
    {L"주인공", 0x16d6dd, 0x5b5ce1}, {L"모든 무장", 0x16d79f, 0x5b5c12},
    {L"전법 및 특기 일괄 변경", 0x16df69, 0x5b5bc6}, {L"무장 기재 배정기", 0x16e039, 0x5f6706},
    {L"기재 편집", 0x16e166, 0x5f63ad}, {L"전투 환경·조건·책략 설정", 0x169b1e, 0x5b5bb4},
    {L"전법 편집", 0x16ba50, 0x5b5b1d}, {L"종합 편집", 0x16e1ea, 0x5e5b05},
    {L"군주 관직 편집", 0x173460, 0x5dbaaf}, {L"전투맵 편성기", 0x1758d2, 0x5e5b1a},
    {L"전기 목록 관리", 0x175ad2, 0x5f3c7f}, {L"세력별 기술력 편집 및 초기화", 0x18106b, 0x5b5bb0},
    {L"평정 주기 설정 및 전략 P 편집", 0x181123, 0x5b5c7d},
    {L"BGM 설정 · 내정 음악 · 계절별 선곡 · 도시 수", 0x15f5f0, 0x5b810b},
    {L"청부 목록", 0x163486, 0x5e5f24}};

static_assert(std::size(editors_v117) == std::size(editors));
constexpr Editor editors_v118[]{
    {L"도시 관리", 0x16e7ac, 0x5eed36}, {L"명품", 0x16e8c1, 0x5eecfb},
    {L"보주 목록 관리", 0x16f111, 0x5eee59}, {L"자녀 관리 · 배우자 동행", 0x1743ad, 0x5eed35},
    {L"주인공", 0x17987d, 0x5eedcb}, {L"모든 무장", 0x17993f, 0x5eed45},
    {L"전법 및 특기 일괄 변경", 0x17a109, 0x5eed04}, {L"무장 기재 배정기", 0x17a1d9, 0x62f94d},
    {L"기재 편집", 0x17a306, 0x62f60c}, {L"전투 환경·조건·책략 설정", 0x175464, 0x5eecde},
    {L"전법 편집", 0x177422, 0x5eec4f}, {L"종합 편집", 0x1774df, 0x61eb49},
    {L"군주 관직 편집", 0x17f600, 0x614b9a}, {L"전투맵 편성기", 0x182866, 0x61eb4d},
    {L"전기 목록 관리", 0x182ada, 0x61f596}, {L"세력별 기술력 편집 및 초기화", 0x18df9b, 0x5eecf9},
    {L"평정 주기 설정 및 전략 P 편집", 0x18e053, 0x5eedb1},
    {L"BGM 설정 · 내정 음악 · 계절별 선곡 · 도시 수", 0x16aad0, 0x5f123d},
    {L"청부 목록", 0x16e966, 0x61ed9f}};

static_assert(std::size(editors_v118) == std::size(editors));
using EditorFlags = std::array<bool, std::size(editors)>;

// RVAs in each release image. The supported builds share the ImGui structure offsets below.
struct Layout {
  const wchar_t *version;
  std::array<unsigned char, 32> digest;
  unsigned timestamp, image_size;
  unsigned checkbox, visible, render, begin, find_window, monthly_apply;
  unsigned visible_return, main_begin_a, main_begin_b, council_begin;
  unsigned engine, context, expand, collapsed, council_open;
  std::array<std::uint8_t, 8> visible_head;
  unsigned tactics_widget, end_window; // V1.14's standalone tactics display setting
  // Checks a game head against the bytes the cheat expects and keeps them before it patches
  // (list, address, expected bytes, game base); a mismatch is its 「기재 코드 불일치」.
  unsigned save_original = 0;
  unsigned hidden_tick = 0, hidden_tick_return = 0, hidden_flag = 0;
  unsigned idle_input = 0, idle_input_return = 0, overlay_frame = 0, renderer = 0;
  unsigned button = 0, widget_only = 0;
  const Editor *editor_table = editors;
  unsigned domestic_music_tick = 0;
};

constexpr Layout layouts[]{
    {L"V1.13",
     {0xbf,0x69,0xd7,0xd0,0xd8,0xe2,0xc4,0x05,0xd0,0x9b,0x6f,0xcb,0xd2,0xb6,0xb8,0x1a,
      0x86,0xf8,0x28,0xbf,0x9b,0xae,0xb3,0x77,0x70,0x99,0x44,0xb0,0x23,0x35,0x86,0xda},
     0x6b0973b4, 0x600000,
     0x10eab0, 0x12b170, 0x126370, 0xdd6f0, 0xda790, 0x145330,
     0xc4f3a, 0x127a1d, 0x127b13, 0x146f84,
     0x527d88, 0x529358, 0x52946e, 0x52946d, 0x5294c8,
     {0x0f,0xb6,0x05,0xb5,0xdc,0x42,0x00,0x84}, 0, 0, 0x173ee0},
    {L"V1.14",
     {0x0a,0xc2,0xc6,0x4f,0x07,0x9d,0x04,0x4c,0x72,0x67,0x05,0x9b,0x19,0x89,0xaa,0x66,
      0x60,0xbd,0x11,0xad,0x34,0xcf,0xe7,0x97,0x2f,0x35,0x31,0x17,0x0f,0xf0,0xec,0xd7},
     0x6b0bffaa, 0x604000,
     0x10efc0, 0x12b6e0, 0x126880, 0xddc00, 0xdaca0, 0x1458d0,
     0xc541a, 0x127fa1, 0x127d25, 0x147524,
     0x52bde0, 0x52d3e8, 0x52d4fd, 0x52d4fe, 0x52d506,
     {0x0f,0xb6,0x05,0xd7,0x18,0x43,0x00,0x84}, 0x194c50, 0xe0290, 0x174510},
    {L"V1.15",
     {0x03,0xe7,0x31,0x6f,0x44,0x35,0x04,0x62,0xdc,0x9d,0x68,0xf7,0x16,0xe0,0x02,0x4c,
      0xd9,0x34,0x70,0x6c,0xbc,0x2c,0xa9,0xea,0xd6,0x74,0x37,0x3c,0xac,0x03,0xe9,0x66},
     0x6b12985f, 0x636000,
     0x1274b0, 0x143d60, 0x13eed0, 0xf60f0, 0xf3190, 0x15e410,
     0xdd9aa, 0x140604, 0x140388, 0x160064,
     0x5598c8, 0x55af18, 0x55b030, 0x55b02f, 0x55b09e,
     {0x0f,0xb6,0x05,0xf5,0x76,0x44,0x00,0x84}, 0x1b2660, 0xf8780, 0x18d1c0,
     0x1f7c90, 0xdda4e, 0x5cd242, 0xdb040, 0xdc4e3, 0xdd790, 0x5598b8, 0x1254f0, 0x5cd241},
    // V1.15 의 각 주소를 같은 바이트(상대 주소 칸은 가림)와 그 주소를 쓰는 명령으로 옮겼다.
    {L"V1.152",
     {0x41,0x66,0xcc,0xc2,0xc2,0x2e,0x1e,0xbf,0x69,0xa2,0xba,0xa6,0x2f,0x3e,0xeb,0x34,
      0xfd,0x95,0x80,0xc8,0x87,0x5f,0xca,0xc1,0x83,0x91,0x4d,0x9e,0x19,0xc6,0x5e,0xd4},
     0x6b154d5d, 0x63a000,
     0x128bf0, 0x144eb0, 0x1400b0, 0xf76c0, 0xf4810, 0x15fc50,
     0xdf50a, 0x1417e4, 0x141568, 0x1618a4,
     0x55d920, 0x55ef78, 0x55f090, 0x55f08f, 0x55f0a4,
     {0x0f,0xb6,0x05,0x1d,0xa6,0x44,0x00,0x84}, 0x1b37f0, 0xf9d50, 0x18e3e0,
     0x1f8cb0, 0xdf5ae, 0x5d1342, 0xdcba0, 0xde043, 0xdf2f0, 0x55d910, 0x126c30, 0x5d1341, editors_v1152},
    {L"V1.153",
     {0x4e,0xa6,0x43,0x3a,0xbd,0x83,0x7d,0x3d,0x49,0xd3,0x50,0xa7,0x4d,0x71,0xdd,0x35,
      0x33,0x34,0x69,0xe1,0x3f,0xc6,0x74,0xe2,0xca,0x4e,0x46,0x5d,0x74,0xd3,0x29,0x10},
     0x6b157715, 0x64a000,
     0x1299a0, 0x145c60, 0x140e60, 0xf8470, 0xf55c0, 0x160a00,
     0xe02ba, 0x142594, 0x142318, 0x162654,
     0x55f930, 0x560f88, 0x5610a0, 0x56109f, 0x5610fb,
     {0x0f,0xb6,0x05,0x35,0x91,0x45,0x00,0x84}, 0x1b45a0, 0xfab00, 0x18f190,
     0x1f9a60, 0xe035e, 0x5e0c22, 0xdd950, 0xdedf3, 0xe00a0, 0x55f920, 0x1279e0, 0x5e0c21, editors_v1153},
    {L"V1.16",
     {0x59,0xc1,0xfc,0x22,0x6d,0x1b,0x67,0x0a,0x7f,0xb9,0xb5,0x65,0xcb,0x96,0x4f,0xfa,
      0xed,0x24,0xde,0x88,0x06,0x36,0x89,0xf7,0x26,0x07,0x92,0x7e,0xb2,0xf4,0x6c,0x9d},
     0x6b1a4378, 0x661000,
     0x12d680, 0x149940, 0x144b40, 0xfc150, 0xf92a0, 0x164320,
     0xe3f9a, 0x146274, 0x145ff8, 0x166884,
     0x573018, 0x574668, 0x574780, 0x57477f, 0x574796,
     {0x0f,0xb6,0x05,0x77,0xb2,0x45,0x00,0x84}, 0x1b6800, 0xfe7e0, 0x193150,
     0x1fcb20, 0xe403e, 0x5f6912, 0xe1630, 0xe2ad3, 0xe3d80, 0x573008, 0x12b6c0, 0x5f6911, editors_v116},
    {L"V1.17",
     {0x25,0x73,0x87,0x8,0xcd,0x9d,0x6c,0x7a,0xa1,0x45,0x72,0x26,0x66,0xb4,0x31,0x98,0x79,0x25,0xf5,0x89,0xd,0xb4,0x58,
       0xdf,0xf7,0x3d,0xee,0x25,0x89,0x41,0xd5,0xb2},
     0x6b237eb0, 0x6a7000,
     0x145510, 0x161970, 0x15c8b0, 0x113fe0, 0x111190, 0x17d4b0,
     0xfad2a, 0x15dff4, 0x15dd78, 0x17f964,
     0x5b44b0, 0x5b5b00, 0x5b5c14, 0x5b5c15, 0x5b5c7d,
     {0xf,0xb6,0x5,0x1d,0x49,0x49,0x0,0x84}, 0x1d3210, 0x116600, 0x1ad5c0,
     0x219640, 0xfadce, 0x63b873, 0xf8530, 0xf987a, 0xfab10, 0x5b44a0, 0x143540, 0x63b872, editors_v117, 0x4b360},
    {L"V1.18",
     {0x5e,0x5c,0x03,0x1b,0xc5,0x00,0x01,0x6f,0xca,0xfb,0x2d,0xca,0xf6,0xd4,0xb2,0xed,
      0x68,0x5a,0x15,0x73,0x12,0x68,0x3c,0xec,0x5f,0x77,0x07,0x16,0x33,0x50,0x5e,0xe4},
     0x6b2e17d8, 0x6e0000,
     0x1509f0, 0x16ce50, 0x167d90, 0x11f540, 0x11c6f0, 0x18a3e0,
     0x10628a, 0x1694d4, 0x169258, 0x18c894,
     0x5ed5e8, 0x5eec30, 0x5eed47, 0x5eed46, 0x5eedb1,
     {0xf,0xb6,0x5,0x40,0x27,0x4b,0x0,0x84}, 0x1e19b0, 0x121b60, 0x1ba620,
     0x227f30, 0x10632e, 0x675002, 0x103a90, 0x104dda, 0x106070, 0x5ed5d8, 0x14ea20, 0x675001, editors_v118, 0x4b750}
};

struct Module {
  std::uint8_t *base;
  const Layout *layout;
};

const Module *known_module() {
  static std::atomic<const Module *> cached{};
  if (const auto *known = cached.load(std::memory_order_acquire))
    return known;

  const auto module = overlay_cheat();
  if (!module)
    return nullptr; // The game's local HID provider may load after the first mod tick.

  static const Module result = [module]() -> Module {
    wchar_t path[32768];
    const auto length = GetModuleFileNameW(module, path, static_cast<DWORD>(std::size(path)));
    if (!length || length >= std::size(path))
      return {};

    std::ifstream input(std::filesystem::path(path), std::ios::binary);
    std::array<unsigned char, 32> hash{};
    if (!input || !hash_save_bytes(input, hash))
      return {};

    const auto layout = std::ranges::find(layouts, hash, &Layout::digest);
    if (layout == std::end(layouts))
      return {};

    auto *base = reinterpret_cast<std::uint8_t *>(module);
    const auto *nt =
        reinterpret_cast<const IMAGE_NT_HEADERS64 *>(base + reinterpret_cast<const IMAGE_DOS_HEADER *>(base)->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != layout->timestamp || nt->OptionalHeader.SizeOfImage != layout->image_size)
      return {};

    HMODULE held{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(base), &held) ||
        held != module)
      return {};

    return {base, layout}; // Keep the exact image resident for the lifetime of its callbacks.
  }();
  if (result.layout)
    cached.store(&result, std::memory_order_release);
  return result.layout ? &result : nullptr;
}

struct Frame {
  Values observed = empty_values();
  Values requested = empty_values();
  bool applied = false, saw_tactics = false;
  bool mirror_main = false, mirror_council = false;
  bool hidden = false;
  EditorFlags editors_seen{};
  int editor_request = -1, launched = -1;
  std::vector<std::uint8_t *> hidden_windows;
  std::uint8_t *main_window = nullptr, *council_window = nullptr;
};

thread_local Frame *current_frame = nullptr;
std::mutex state_lock;
Values latest = empty_values(), requested = empty_values();
EditorFlags available_editors{};
int pending_editor = -1;

// Accessed only while rendering the cheat's UI.
struct EditorSession {
  EditorFlags opened{};
  bool active = false;
  std::uint8_t hidden = 0, widget_only = 0, main_shown = 0;
  std::uint8_t *shadow = nullptr;
};

thread_local EditorSession editor_session;
std::atomic<unsigned> scans{};
std::atomic<bool> bound{};
ui_detail::Hook checkbox_hook{}, visible_hook{}, render_hook{}, begin_hook{}, hidden_tick_hook{}, idle_input_hook{};
ui_detail::Hook button_hook{};
ui_detail::Hook domestic_music_hook{};
thread_local void *present_chain = nullptr;

void domestic_music(int event, std::uintptr_t manager, unsigned volume, std::uintptr_t state, int song) {
  // 내정 요청만 치트의 기존 정지 경로로 보낸다. 전투·단기·설전·제목 화면 요청은 그대로 둔다.
  if (event == 1 || event == 2) {
    HMODULE cities = nullptr;
    if (GetModuleHandleExW(0, L"S8.Pungun.Cities.dll", &cities)) {
      const auto keep = reinterpret_cast<int (*)()>(GetProcAddress(cities, "S8KeepCityMusic"));
      if (keep && keep())
        event = 3;
      FreeLibrary(cities);
    }
  }

  reinterpret_cast<void (*)(int, std::uintptr_t, unsigned, std::uintptr_t, int)>(domestic_music_hook.original)(
      event, manager, volume, state, song);
}

void scan() {
  if (bound.load(std::memory_order_acquire))
    scans.store(2, std::memory_order_release); // First appearance can skip contents for one frame.
}

void request(int id, int value) {
  if (!bound.load(std::memory_order_acquire) || id < 0 || static_cast<size_t>(id) >= std::size(settings) ||
      (value != 0 && value != 1))
    return;
  std::lock_guard lock(state_lock);
  if (latest[id] >= 0) {
    requested[id] = static_cast<std::int8_t>(value);
    scan();
  }
}

void request_editor(int id) {
  std::lock_guard lock(state_lock);
  if (id >= 0 && static_cast<size_t>(id) < available_editors.size() && available_editors[id]) {
    pending_editor = id;
    scan();
  }
}

bool button(const char *label, const void *size, int flags) {
  const bool pressed =
      reinterpret_cast<bool (*)(const char *, const void *, int)>(button_hook.original)(label, size, flags);
  if (!current_frame)
    return pressed;

  const auto &[base, layout] = *known_module();
  const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - reinterpret_cast<std::uintptr_t>(base);
  const auto *table = layout->editor_table;
  const auto *entry = std::find_if(table, table + std::size(editors), [caller](const Editor &e) {
    return e.button_return == caller;
  });
  if (entry == table + std::size(editors))
    return pressed;

  auto *context = *reinterpret_cast<std::uint8_t **>(base + layout->context);
  auto *window = *reinterpret_cast<std::uint8_t **>(context + 0x4078);
  if (!window || window[0xcf] || (*reinterpret_cast<int *>(context + 0x4a04) & 4) ||
      (*reinterpret_cast<int *>(context + 0x4a3c) & 4))
    return pressed;

  const int id = static_cast<int>(entry - table);
  current_frame->editors_seen[id] = true;
  if (current_frame->editor_request != id)
    return pressed;

  current_frame->editor_request = -1;
  current_frame->launched = id;
  return true;
}

bool checkbox(const char *label, bool *value) {
  const bool pressed = reinterpret_cast<bool (*)(const char *, bool *)>(checkbox_hook.original)(label, value);
  if (!current_frame || !label || !value)
    return pressed;

  auto entry = std::end(settings);
  const auto &module = *known_module();
  const bool v118 = module.layout->editor_table == editors_v118;
  const bool extended = v118 || module.layout->editor_table == editors_v117;
  std::string_view text(label);
  if (v118) {
    if (text == "등급 표시")
      text = "무장 등급 표시";
    else if (text == "주인공 직할 도시 유입 제한")
      text = "주인공 태수 직할 도시 보장";
  }
  if (extended &&
      (text == "태수" || text == "도독" || text == "군사" || text == "후계자")) {
    const auto caller =
        reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - reinterpret_cast<std::uintptr_t>(module.base);
    if (caller == (v118 ? 0x182d88u : 0x1771f1u) && text == "후계자")
      entry = std::ranges::find(settings, text, &Setting::label);
    else if (caller == (v118 ? 0x18317au : 0x175f46u))
      entry = std::ranges::find(settings, std::string_view("CPU 태수 조건 보정"), &Setting::label);
    else if (caller == (v118 ? 0x182f83u : 0x175d43u))
      entry = std::ranges::find(settings, std::string_view("도독"), &Setting::label);
    else if (caller == (v118 ? 0x1833a1u : 0x176144u))
      entry = std::ranges::find(settings, std::string_view("군사"), &Setting::label);
  } else {
    entry = std::ranges::find(settings, text, &Setting::label);
  }

  constexpr auto extras = std::ranges::find(settings, successor_setting.label, &Setting::label);
  if (entry == std::end(settings) ||
      (entry >= extras && !extended))
    return pressed;

  if (entry->label == tactics_setting.label)
    current_frame->saw_tactics = true;
  const auto id = entry - settings;

  // ItemAdd publishes this item's flags, including BeginDisabled and SetNextItemFlag.
  const auto context = *reinterpret_cast<std::uint8_t **>(module.base + module.layout->context);
  const auto window = context ? *reinterpret_cast<std::uint8_t **>(context + 0x4078) : nullptr;
  if (!window || window[0xcf] || (*reinterpret_cast<const int *>(context + 0x4a04) & 4) ||
      (*reinterpret_cast<const int *>(context + 0x4a3c) & 4))
    return pressed;

  current_frame->observed[id] = *value;
  const auto want = std::exchange(current_frame->requested[id], std::int8_t{-1});
  if (want < 0 || *value == (want != 0))
    return pressed;

  *value = want != 0;
  current_frame->applied = true;
  return true; // The original caller performs its apply, rollback, notification and save.
}

constexpr int no_settings_input_or_focus = (1 << 8) | (1 << 9) | (1 << 12) | (1 << 13) | (3 << 16);

bool begin_window(const char *title, bool *open, int flags) {
  const auto original = reinterpret_cast<bool (*)(const char *, bool *, int)>(begin_hook.original);
  if (!current_frame && !editor_session.active)
    return original(title, open, flags);

  const auto &module = *known_module();
  auto *base = module.base;
  const auto &layout = *module.layout;
  const auto caller = _ReturnAddress();
  const bool main = (editor_session.active || (current_frame && current_frame->mirror_main)) &&
                    (caller == base + layout.main_begin_a || caller == base + layout.main_begin_b);
  const bool council = current_frame && current_frame->mirror_council && caller == base + layout.council_begin;
  if (!main && !council && !(current_frame && current_frame->hidden))
    return original(title, open, flags);

  // Separate ImGui IDs preserve the real windows' focus, collapse and saved layout.
  const bool submit = original(main ? "###S8PaletteCheatMain" : council ? "###S8PaletteCheatCouncil" : title,
                               main || council ? nullptr : open, flags | no_settings_input_or_focus);
  auto *context = *reinterpret_cast<std::uint8_t **>(base + layout.context);
  auto *window = *reinterpret_cast<std::uint8_t **>(context + 0x4078);
  if (main && editor_session.active)
    editor_session.shadow = window;
  if (main && current_frame)
    current_frame->main_window = window;
  if (council)
    current_frame->council_window = window;
  if (current_frame && current_frame->hidden)
    current_frame->hidden_windows.push_back(window);

  return submit;
}

bool menu_visible() {
  const bool visible = reinterpret_cast<bool (*)()>(visible_hook.original)();
  const auto *module = known_module();
  return visible || (module && bound.load(std::memory_order_acquire) && scans.load(std::memory_order_acquire) &&
                     _ReturnAddress() == module->base + module->layout->visible_return);
}

void sample(bool hidden) {
  auto original = reinterpret_cast<void (*)()>(render_hook.original);
  unsigned remaining = scans.load(std::memory_order_acquire);
  if (!bound.load(std::memory_order_acquire) || !remaining ||
      !scans.compare_exchange_strong(remaining, remaining - 1)) {
    if (!hidden)
      original();
    return;
  }

  const auto &module = *known_module();
  auto *base = module.base;
  const auto &layout = *module.layout;
  auto *engine = *reinterpret_cast<std::uint8_t **>(base + layout.engine);

  if (!engine || !*reinterpret_cast<void **>(base + layout.context)) {
    {
      std::lock_guard lock(state_lock);
      latest = requested = empty_values();
      available_editors.fill(false);
      pending_editor = -1;
    }

    if (!hidden)
      original();
    return;
  }

  Frame frame;
  frame.hidden = hidden;

  {
    std::lock_guard lock(state_lock);
    frame.requested = requested;
    requested.fill(-1);
    frame.editor_request = std::exchange(pending_editor, -1);
  }

  // Sample in the cheat's own ImGui frame. Draft checkbox pointers may point to the
  // caller's stack and must never be retained. Window state is restored in this frame.
  const auto find_window = reinterpret_cast<std::uint8_t *(*)(unsigned)>(base + layout.find_window);
  auto *main = find_window(0x8cd1db8a); // ImHashStr("###SAM8_CHEAT")
  auto *council = find_window(0x5aa9980e); // ImHashStr("###MonthlyCouncilSettings")
  auto &expanded_request = base[layout.expand];
  auto &collapsed_flag = base[layout.collapsed];
  const auto was_collapsed = main ? main[0xcd] : collapsed_flag;
  const auto was_shown = engine[8];
  const auto old_expand = expanded_request;
  const auto old_collapsed = collapsed_flag;
  const auto council_was_shown = base[layout.council_open];
  frame.mirror_main = hidden || !was_shown || (was_collapsed && !old_expand);
  frame.mirror_council = hidden || !council_was_shown || (council && council[0xcd]);

  if (frame.mirror_main) {
    engine[8] = 1;
    expanded_request = 1;
  }

  if (frame.mirror_council)
    base[layout.council_open] = 1;
  current_frame = &frame;
  original();
  const bool sample_tactics = layout.tactics_widget && !frame.saw_tactics;
  const bool v118 = layout.editor_table == editors_v118;
  const bool sample_extensions = v118 || layout.editor_table == editors_v117;

  if (sample_tactics || sample_extensions) {
    // 닫힌 편집기의 선택 상자도 치트의 적용·저장 경로를 그대로 거친다.
    const auto begin = reinterpret_cast<bool (*)(const char *, bool *, int)>(begin_hook.original);
    const bool submit = begin("###S8PaletteCheatTactics", nullptr, no_settings_input_or_focus);
    auto *context = *reinterpret_cast<std::uint8_t **>(base + layout.context);
    auto *window = *reinterpret_cast<std::uint8_t **>(context + 0x4078);
    if (submit && sample_tactics)
      reinterpret_cast<void (*)()>(base + layout.tactics_widget)();

    if (submit && sample_extensions) {
      constexpr auto successor = std::ranges::find(settings, successor_setting.label, &Setting::label) - settings;
      // 1.18은 본창에서 후계자 선택 상자를 직접 그린다.
      if (!v118 && frame.observed[successor] < 0) {
        const auto rank =
            reinterpret_cast<void (*)(void *, unsigned, const char *, const void *, const void *)>(base + 0x1771c0);
        rank(nullptr, 1, "후계자", base + 0x4c8470, base + 0x4c8410);
      }

      // 넓은 보주 창에서는 두 항목 모두 “확장”으로 표시된다. 번호와 고유 이름으로 구분한다.
      const auto orb = reinterpret_cast<void (*)(unsigned short, const char *)>(base + (v118 ? 0x13a30 : 0x138a0));
      orb(8, "화해 보주 확장");
      orb(179, "강행개문 확장");
      const auto music = reinterpret_cast<void (*)(const char *, int, const char *)>(base + (v118 ? 0x4c200 : 0x4be10));
      music("내정 BGM 사용", 0, reinterpret_cast<const char *>(base + (v118 ? 0x366f80 : 0x338520)));
      music("세력 규모별 BGM", 1, reinterpret_cast<const char *>(base + (v118 ? 0x367250 : 0x338700)));
    }

    reinterpret_cast<void (*)()>(base + layout.end_window)();
    window[0xd2] = 1;
  }

  current_frame = nullptr;
  if (frame.mirror_main) {
    engine[8] = was_shown;
    expanded_request = old_expand;
    collapsed_flag = old_collapsed;
  }

  if (frame.mirror_council &&
      (frame.launched < 0 || layout.editor_table[frame.launched].open_flag != layout.council_open))
    base[layout.council_open] = council_was_shown;
  // ImGuiWindow::Hidden, set after layout and before ImGui::Render collects draw lists.
  for (auto *window : {frame.main_window, frame.council_window})
    if (window)
      window[0xd2] = 1;
  for (auto *window : frame.hidden_windows)
    window[0xd2] = 1;
  if (frame.launched >= 0 && base[layout.editor_table[frame.launched].open_flag]) {
    const auto widget_only = base[layout.widget_only];
    if (!editor_session.active && (hidden || !was_shown || widget_only)) {
      editor_session.active = true;
      editor_session.hidden = base[layout.hidden_flag];
      editor_session.widget_only = widget_only;
      editor_session.main_shown = was_shown;

      // The vendor draws and hit-tests child editors only in its normal UI mode.
      // Keep the launcher in its shadow window while the editor receives input.
      engine[8] = 1;
      InterlockedExchange8(reinterpret_cast<volatile char *>(base + layout.widget_only), 0);
      InterlockedExchange8(reinterpret_cast<volatile char *>(base + layout.hidden_flag), 0);
    }

    if (editor_session.active)
      editor_session.opened[frame.launched] = true;
  }

  std::lock_guard lock(state_lock);
  if (remaining == 1 && !frame.applied) {
    latest = frame.observed;
    available_editors = frame.editors_seen;
    static int last_count[2]{-1, -1};
    const int count = static_cast<int>(std::ranges::count_if(latest, [](auto value) { return value >= 0; }));
    if (std::exchange(last_count[hidden], count) != count)
      log_trait(std::wstring(L"명령 팔레트: 통합치트 ") + (hidden ? L"F2 숨김 " : L"") +
                std::to_wstring(count) + L"개 항목 확인");
  }

  if (frame.applied)
    scan(); // Re-read the caller's committed state, including any rollback.
  // A newly appearing window may not submit its widgets on the first pass.
  if (remaining > 1) {
    if (pending_editor < 0)
      pending_editor = frame.editor_request;
    for (size_t i = 0; i < requested.size(); ++i)
      if (requested[i] < 0)
        requested[i] = frame.requested[i];
  }
}

void finish_editor_frame() {
  if (!editor_session.active)
    return;

  if (editor_session.shadow) {
    editor_session.shadow[0xd2] = 1;
    editor_session.shadow = nullptr;
  }

  const auto &[base, layout] = *known_module();
  for (size_t i = 0; i < std::size(editors); ++i)
    if (editor_session.opened[i] && base[layout->editor_table[i].open_flag])
      return;
  auto *engine = *reinterpret_cast<std::uint8_t **>(base + layout->engine);
  if (engine)
    engine[8] = editor_session.main_shown;
  InterlockedExchange8(reinterpret_cast<volatile char *>(base + layout->widget_only), editor_session.widget_only);
  if (editor_session.hidden)
    InterlockedExchange8(reinterpret_cast<volatile char *>(base + layout->hidden_flag), 1);
  editor_session = {};
}

void render() {
  sample(false);
  finish_editor_frame();
}

void hidden_tick() {
  if (bound.load(std::memory_order_acquire) && scans.load(std::memory_order_acquire)) {
    const auto &module = *known_module();
    if (_ReturnAddress() == module.base + module.layout->hidden_tick_return && module.base[module.layout->hidden_flag])
      sample(true); // Same ImGui frame, immediately after the vendor's F2 branch.
  }

  reinterpret_cast<void (*)()>(hidden_tick_hook.original)();
}

void idle_input() {
  reinterpret_cast<void (*)()>(idle_input_hook.original)();
  if (!present_chain || !bound.load(std::memory_order_acquire) || !scans.load(std::memory_order_acquire))
    return;

  const auto &[base, layout] = *known_module();
  // The hidden Present fast path skips NewFrame entirely. Only this call site is
  // on that path. Other input resets can run inside a frame or on another thread.
  if (_ReturnAddress() != base + layout->idle_input_return)
    return;

  auto *renderer = *reinterpret_cast<std::uint8_t **>(base + layout->renderer);
  if (renderer && renderer[1])
    reinterpret_cast<void (*)(void *, void *)>(base + layout->overlay_frame)(renderer, present_chain);
}

void initialize() {
  if (bound.load(std::memory_order_acquire))
    return;

  static std::atomic_flag attempted{};
  const auto *module = known_module();
  if (!module || attempted.test_and_set())
    return;

  // 음악 호환은 명령 팔레트 연결 선택과 별개다. known_module에서 파일 판별을 마친 주소만 쓴다.
  if (module->layout->domestic_music_tick) {
    auto *target = module->base + module->layout->domestic_music_tick;
    constexpr std::uint8_t head[]{0x48,0x89,0x5c,0x24,0x10,0x55,0x56,0x57};
    if (std::ranges::equal(head, std::span(target, std::size(head)))) {
      if (const auto created = ui_detail::create_hook(target, reinterpret_cast<void *>(&domestic_music))) {
        domestic_music_hook = *created;
        if (ui_detail::enable_hook(domestic_music_hook) != 0) {
          ui_detail::remove_hook(domestic_music_hook);
          domestic_music_hook = {};
        } else
          log_trait(L"통합치트 내정 음악: 풍운 추가 도시와 외출 음악을 우선함");
      }
    }

    if (!domestic_music_hook.original)
      log_trait(L"통합치트 내정 음악: 풍운 음악 우선 연결 실패");
  }

  // 「통합치트 연결」 끔: the manager leaves scripts\cheat_link_off. Read once, so it takes effect on the next start.
  std::array<wchar_t, MAX_PATH> exe{};
  const DWORD exe_length = GetModuleFileNameW(nullptr, exe.data(), MAX_PATH);
  if (exe_length && exe_length < MAX_PATH &&
      std::filesystem::exists(std::filesystem::path(exe.data(), exe.data() + exe_length).parent_path() / L"scripts" /
                              L"cheat_link_off")) {
    log_trait(L"명령 팔레트: 통합치트 연결을 꺼 두어 걸지 않음");
    return;
  }

  auto *base = module->base;
  const auto &layout = *module->layout;

  struct Binding {
    unsigned rva; void *callback; ui_detail::Hook *hook; std::span<const std::uint8_t> head;
  };

  static constexpr std::uint8_t checkbox_head[]{0x48,0x8b,0xc4,0x48,0x89,0x58,0x18,0x55};
  static constexpr std::uint8_t render_head[]{0x40,0x53,0x48,0x81,0xec,0xa0,0x00,0x00};
  static constexpr std::uint8_t begin_head[]{0x4c,0x8b,0xdc,0x55,0x56,0x57,0x49,0x8d};
  static constexpr std::uint8_t hidden_tick_head[]{0x40,0x55,0x48,0x8d,0xac,0x24,0xf0,0xfe};
  static constexpr std::uint8_t idle_input_head[]{0x48,0x83,0xec,0x28,0x48,0x8d,0x0d};
  static constexpr std::uint8_t button_head[]{0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x55};

  const Binding all_bindings[]{{layout.checkbox, reinterpret_cast<void *>(&checkbox), &checkbox_hook, checkbox_head},
                           {layout.visible, reinterpret_cast<void *>(&menu_visible), &visible_hook,
                             layout.visible_head},
                           {layout.render, reinterpret_cast<void *>(&render), &render_hook, render_head},
                           {layout.begin, reinterpret_cast<void *>(&begin_window), &begin_hook, begin_head},
                           {layout.hidden_tick, reinterpret_cast<void *>(&hidden_tick), &hidden_tick_hook,
                             hidden_tick_head},
                           {layout.idle_input, reinterpret_cast<void *>(&idle_input), &idle_input_hook,
                             idle_input_head},
                           {layout.button, reinterpret_cast<void *>(&button), &button_hook, button_head}};

  const auto bindings = std::span(all_bindings).first(layout.hidden_tick ? std::size(all_bindings) : 4);
  for (const auto &b : bindings)
    if (!std::ranges::equal(b.head, std::span(base + b.rva, b.head.size())))
      return;

  for (const auto &b : bindings) {
    const auto created = ui_detail::create_hook(base + b.rva, b.callback);
    if (!created) {
      for (const auto &previous : bindings)
        if (previous.hook->target)
          ui_detail::remove_hook(*previous.hook);
      return;
    }

    *b.hook = *created;
  }

  for (size_t i = 0; i < std::size(bindings); ++i) {
    if (ui_detail::enable_hook(*bindings[i].hook) != 0) {
      // Keep previously enabled trampolines alive for callers already in flight.
      for (size_t j = 0; j < i; ++j)
        ui_detail::disable_hook(*bindings[j].hook);
      for (size_t j = i; j < std::size(bindings); ++j)
        ui_detail::remove_hook(*bindings[j].hook);
      return;
    }
  }

  bound.store(true, std::memory_order_release);
  log_trait(std::wstring(L"명령 팔레트: 통합치트 ") + layout.version + L" 체크박스 연결");
}
} // namespace cheat_palette
