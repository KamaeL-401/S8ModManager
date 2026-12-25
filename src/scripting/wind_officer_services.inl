// 바람이 가는 길 · 혼인 전용 장수(4034~4040, 10PK 배우자 4052~4059). 원본 장수 표의 빈 칸이라 판마다 이름·성별·얼굴·능력·생몰년을 써 넣는다.
// 기록(뿌리 +0x21BDF0 + 번호*8): +0x28 성·+0x2A 이름(공용 글자 표 번호), +0x2E 얼굴, +0x30 성별(1 여),
// +0x34 생년, +0x36 몰년, +0x39~0x3D 통솔·무력·지력·정치·매력. 값은 docs/design/Wind_Marriage_Officers.md.
// +0x68·+0x6C·+0x70 은 말투 번호(남 1~16, 여 17~22, 0 이면 단기접전 대사가 비어 나온다). 번호 n 은 GameMsg 의
// 말투 묶음 n 번째(127 부터, 17 = 묶음 165, 18 = 묶음 168 「자, 정정당당히 무예를 겨루자!」)다.
// 얼굴 5884~5899 는 풍운이 붙이는 추가 판매 얼굴 묶음(tools/face-pack, 얼굴 추가 칸 984~999 그림)이다. 등장·소재는 건드리지 않는다(혼인 사건이 맡는다).
struct WindOfficer {
  std::uint16_t id, surname, given, face, female, age;
  std::uint8_t stats[5];
  std::uint8_t voice = 0; // 0 이면 건드리지 않는다
};

constexpr WindOfficer wind_officers[]{
    {4034, 411, 1613, 5897, 1, 24, {38, 24, 83, 79, 82}, 20}, // 소영
    {4035, 851, 1857, 5895, 1, 27, {40, 30, 66, 85, 84}, 21}, // 유견
    {4036, 203, 1788, 5893, 1, 26, {74, 82, 50, 48, 76}, 18}, // 강리
    {4037, 854, 1614, 5898, 0, 30, {79, 74, 58, 46, 66}, 7}, // 양연
    {4038, 748, 1660, 5896, 0, 32, {46, 66, 63, 77, 70}, 3}, // 두형
    {4039, 897, 1522, 5894, 0, 29, {42, 30, 76, 80, 72}, 12}, // 육진
    {4040, 232, 1529, 5892, 1, 21, {24, 25, 71, 72, 92}, 20}, // 견희
    // 10PK 배우자 여덟(docs/design/Wind_10PK_Spouses.md). 이름은 원작대로 쓴다. 7034~7059 는 우리 장수의
    // 자 칸을 돌린 글자 칸(ensure_wind_surnames).
    {4052, 456, 7052, 5884, 1, 22, {38, 26, 72, 81, 88}, 20},  // 진향연
    {4053, 689, 7053, 5885, 1, 20, {64, 60, 52, 44, 84}, 21},  // 정월화
    {4054, 83, 7054, 5886, 1, 25, {68, 88, 46, 40, 78}, 18}, // 하옥봉
    {4055, 7034, 7055, 5887, 1, 21, {36, 28, 86, 70, 78}, 21}, // 백소청
    {4056, 317, 7056, 5888, 1, 20, {30, 24, 80, 70, 91}, 21},  // 최앵앵
    {4057, 7035, 7057, 5889, 1, 20, {44, 36, 74, 78, 84}, 19}, // 홍낭
    {4058, 7058, 1586, 5890, 0, 27, {48, 34, 84, 78, 72}, 14}, // 지화
    {4059, 7034, 7059, 5891, 0, 28, {76, 86, 48, 44, 70}, 3}, // 백옥당
};

// target = 지금 연도. 생년이 비어 있을 때만(처음 쓸 때) 연도-나이로 정해 저장 뒤에도 나이가 이어진다. 결과는 쓴 장수 수.
std::int64_t write_wind_officers(std::uint64_t year) {
  if (year < 100 || year > 400)
    return static_cast<int>(Status::InvalidApi);

  auto *root = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8)).value_or(nullptr);
  if (!root)
    return 0;

  ensure_wind_surnames();
  std::int64_t written = 0;

  for (const auto &officer : wind_officers) {
    auto *person = read_native<std::byte *>(root + 0x21BDF0 + std::size_t{officer.id} * 8).value_or(nullptr);
    if (!person || read_native<std::uintptr_t>(person).value_or(0) != native_ui_module + 0x2688548 ||
        read_native<std::uint16_t>(person + 8).value_or(0) != officer.id)
      continue;

    // 원래 빈 칸(이름 0)이거나 우리가 쓴 칸일 때만 쓴다. 다른 모드가 이 번호를 쓰고 있으면 비켜 간다.
    const auto surname = read_native<std::uint16_t>(person + 0x28).value_or(0xFFFF);
    // 1496~1499 는 예전 판이 이 장수들 성에 쓰던 칸이다(그 저장도 새 칸으로 옮긴다).
    if (surname != 0 && surname != officer.surname && (surname < 1496 || surname > 1499))
      continue;

    native_field<std::uint16_t>(person, 0x28) = officer.surname;
    native_field<std::uint16_t>(person, 0x2A) = officer.given;
    native_field<std::uint16_t>(person, 0x2E) = officer.face;
    native_field<std::uint16_t>(person, 0x30) = officer.female;

    if (read_native<std::uint16_t>(person + 0x34).value_or(0) == 0) {
      const auto birth = static_cast<std::uint16_t>(year - officer.age);
      native_field<std::uint16_t>(person, 0x34) = birth;
      native_field<std::uint16_t>(person, 0x36) = static_cast<std::uint16_t>(birth + 70);
    }

    std::memcpy(person + 0x39, officer.stats, sizeof(officer.stats));
    // 게임이 읽는 현재 능력(0x17118D0)은 같은 기록의 +0xAA~+0xAE 다. 빈 칸은 0 이라 대결 창에 무력 1 로 나왔다.
    // 판 중에 경험으로 오른 값은 지우지 않도록 그보다 낮을 때만 올린다.
    for (std::size_t i = 0; i < std::size(officer.stats); ++i)
      if (native_field<std::uint8_t>(person, 0xAA + i) < officer.stats[i])
        native_field<std::uint8_t>(person, 0xAA + i) = officer.stats[i];

    // 말투는 빈 칸(0)일 때만 채운다.
    if (officer.voice != 0 && native_field<std::uint8_t>(person, 0x68) == 0)
      for (const std::size_t offset : {0x68, 0x6C, 0x70})
        native_field<std::uint8_t>(person, offset) = officer.voice;
    ++written;
  }

  return written;
}

std::optional<std::int64_t> invoke_wind_officer_service(Operation operation, std::uint64_t target) {
  if (operation != Operation::WriteWindOfficers)
    return std::nullopt;
  return write_wind_officers(target);
}
