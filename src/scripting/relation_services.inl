// 장수 두 사람 사이의 친밀과 특수 관계(의형제·배우자·원수). entity_data_services.inl 이 읽는다.
//
// 친밀: 뿌리 +0x72C8 표의 쌍별 바이트, -30..100. 읽기 1712670(표, 번호A, 번호B), 쓰기 1706F60(표, A, B, 값)
// 이 범위로 자른다. 상생·상극 기록(뿌리 +0x547AA0)과는 다른 값이다.
// 특수 관계: 뿌리 +0x57AE38 에 기록 3000칸. 기록 +8 종류(1 의형제, 2 배우자, 3 원수), +0x10·+0x18 두 장수,
// +0x20 원수의 원인 장수, +0x28 의형제 무리의 맏이. 비어 있는 칸은 종류 0 이다. 사건 조건 690 이 쓰는
// 17B6AA0(A, B, 0) 이 이 종류를 돌려준다.
// 맺기는 게임의 17926B0 을 부른다. 한도는 그 함수가 보지 않고 부르는 쪽이 본다(배우자 남 3·여 1, 의형제 자신
// 외 3). 장수 +0x30 이 성별(0 남), +0x34 가 생년이다.
namespace relation_detail {

constexpr std::size_t special_table = 0x57AE38;
constexpr std::size_t special_slots = 0xBB8;

std::byte *world_root() {
  return native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
}

int intimacy(std::byte *root, void *a, void *b) {
  return static_cast<std::int8_t>(reinterpret_cast<std::uint8_t (*)(void *, std::uint16_t, std::uint16_t)>(
      native_ui_module + 0x1712670)(root + 0x72C8, native_field<std::uint16_t>(a, 8),
      native_field<std::uint16_t>(b, 8)));
}

void set_intimacy(std::byte *root, void *a, void *b, int value) {
  reinterpret_cast<void (*)(void *, void *, void *, int)>(native_ui_module + 0x1706F60)(root + 0x72C8, a, b, value);
}

std::uint8_t kind_between(void *a, void *b) {
  return reinterpret_cast<std::uint8_t (*)(void *, void *, void *)>(native_ui_module + 0x17B6AA0)(a, b, nullptr);
}

// 이 장수가 든 kind 기록 수. leader 가 있으면 의형제 기록의 맏이를 함께 돌려준다.
int count(std::byte *root, void *officer, std::uint8_t kind, void **leader = nullptr) {
  int found = 0;
  for (std::size_t slot = 0; slot < special_slots; ++slot) {
    auto *record = native_field<std::byte *>(root, special_table + slot * sizeof(void *));
    if (!record || native_field<std::uint8_t>(record, 8) != kind ||
        (native_field<void *>(record, 0x10) != officer && native_field<void *>(record, 0x18) != officer))
      continue;

    ++found;
    if (leader && kind == 1)
      *leader = native_field<void *>(record, 0x28);
  }

  return found;
}

// 게임의 관계 연출(DirectRelationScene)을 띄우고 끝날 때까지 기다린다. 주인공 쪽 맺기(17A2C51~17A2D4B)와 같다:
// 0xC0 바이트를 꼬리표 0x37 로 받아 1B12DC0 으로 만들고, 인자 묶음(59AC80: +0 종류, +2·+4 두 장수 번호, +8 목록,
// +0x18 1)을 함수표 +0x28 로 넘긴 뒤 연출기(166AF0)에 등록(1B0F4A0)하고 재생(1B0F620)한다. 재생은 게임 작업
// 안에서 기다리므로 잠금을 풀어 둔다. 연출 객체는 연출기가 맡는다.
void play_relation_scene(void *a, void *b, std::uint8_t kind) {
  auto *heap = native_field<void *>(reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)(), 0x28);
  struct { std::int32_t tag; std::int32_t pad; std::uint64_t zero; } request{0x37, 0, 0};
  auto *memory =
      reinterpret_cast<void *(*)(void *, std::size_t, void *)>(native_field<void **>(heap, 0)[5])(heap, 0xC0, &request);
  if (!memory)
    return;

  void *scene = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1B12DC0)(memory);
  alignas(16) std::byte parameters[0x20]{};
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x59AC80)(parameters);
  native_field<std::uint8_t>(parameters, 0) = kind;
  native_field<std::uint16_t>(parameters, 2) = native_field<std::uint16_t>(a, 8);
  native_field<std::uint16_t>(parameters, 4) = native_field<std::uint16_t>(b, 8);
  reinterpret_cast<void (*)(void *, void *)>(native_field<void **>(scene, 0)[5])(scene, parameters);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10A20)(parameters + 8);
  reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1B0F4A0)(
      reinterpret_cast<void *(*)()>(native_ui_module + 0x166AF0)(), scene);

  const DispatchYield yield;
  reinterpret_cast<void (*)()>(native_ui_module + 0x1B0F620)();
}

// 관계 연출(DirectRelationScene)은 끝에 상관도(CallSocialRecordDlgState)를 연다(1B0EBB0). 설정 +0 장수 칸을 비워 두므로
// 게임은 주인공 상관도를 띄운다(원작 1D00328 은 +0 에 장수를 넣는다). 만남 주선 연출 동안에는 이 칸에 첫 장수를 넣는다.
ui_detail::Hook social_record_hook{};
void *social_record_officer = nullptr;

void open_game_state(void *manager, const char *name, void *config, void *callback) {
  if (social_record_officer && config && name && std::strcmp(name, "CallSocialRecordDlgState") == 0) {
    if (!native_field<void *>(config, 0))
      native_field<void *>(config, 0) = std::exchange(social_record_officer, nullptr);
  }

  reinterpret_cast<void (*)(void *, const char *, void *, void *)>(social_record_hook.original)(manager, name,
      config, callback);
}

// 배우자(2)나 의형제(1)를 맺는다. 이미 관계가 있거나 한도를 넘으면 맺지 않는다. 맺은 뒤의 종류를 돌려준다.
std::uint8_t bond(std::byte *root, void *a, void *b, std::uint8_t kind, bool presented) {
  const auto current = kind_between(a, b);
  if (a == b || current != 0)
    return current;

  void *leader = nullptr;
  if (kind == 2) {
    const auto male = [](void *officer) { return native_field<std::uint8_t>(officer, 0x30) == 0; };
    if (male(a) == male(b) || count(root, a, 2) >= (male(a) ? 3 : 1) || count(root, b, 2) >= (male(b) ? 3 : 1))
      return current;
  } else {
    void *first = nullptr, *second = nullptr;
    if (count(root, a, 1, &first) >= 3 || count(root, b, 1, &second) >= 3 || (first && second && first != second))
      return current;

    // 기존 무리의 맏이를 잇고, 둘 다 처음이면 게임처럼 나이 많은 쪽(1743940)이 맏이다.
    leader = first ? first : second ? second
        : reinterpret_cast<void *(*)(void *, void *)>(native_ui_module + 0x1743940)(a, b);
  }

  // 여섯째 인자는 끝나면 부르는 콜백(std::function 크기 0x40, +0x38 이 비면 빈 것)이다. 컴퓨터 세력의 혼인(185C56C)은
  // 깃발을 모두 0 으로, 주인공 쪽 맺기(17A278B·192CCCD 등)는 (1, 0, 1, 0) 으로 부르고 연출은 따로 띄운다.
  alignas(16) std::byte callback[0x40]{};
  const std::uint8_t shown = presented ? 1 : 0;
  reinterpret_cast<bool (*)(void *, void *, std::uint8_t, void *, void *, void *, std::uint8_t, std::uint8_t,
                            std::uint8_t, std::uint8_t)>(native_ui_module + 0x17926B0)(
      a, b, kind, nullptr, leader, callback, shown, 0, shown, 0);
  const auto bonded = kind_between(a, b);

  if (presented && bonded == kind) {
    social_record_officer = social_record_hook.original ? a : nullptr;
    play_relation_scene(a, b, kind);
  }

  return bonded;
}

} // namespace relation_detail

// kind 19 친밀(index 상대 번호, 읽기·쓰기 값 모두 친밀 + 30), 20 특수 관계(index 상대 번호, 쓰기 1 의형제·2 배우자),
// 쓰기에 +0x100 이면 게임의 알림·연출과 함께 맺는다. 21 특수 관계 수(index 종류), 22 성별(0 남). 처리할 종류가 아니면 nullopt.
std::optional<std::int64_t> relation_entity_value(std::uint32_t kind, std::uint32_t index, bool reading, unsigned value,
                                                  std::uint64_t session, void *record) {
  if (kind < 19 || kind > 22)
    return std::nullopt;

  auto *root = relation_detail::world_root();
  if (!root)
    return static_cast<int>(Status::InvalidBinding);
  if (kind == 22)
    return native_field<std::uint8_t>(record, 0x30);
  if (kind == 21)
    return relation_detail::count(root, record, static_cast<std::uint8_t>(index));

  WorldEntityBinding other{};
  const auto status = invoke_world_service(Operation::ResolveOfficer, index, static_cast<std::int64_t>(session), &other,
                                           sizeof(other));
  if (*status <= 0)
    return *status == 0 ? static_cast<int>(Status::InvalidBinding) : *status;

  auto *partner = reinterpret_cast<void *>(other.memory.address);
  if (partner == record)
    return static_cast<int>(Status::InvalidApi);

  if (kind == 19) {
    if (!reading)
      relation_detail::set_intimacy(root, record, partner, static_cast<int>(value) - 30);
    // 음수는 엔진 거부로 읽히므로 쓰기처럼 +30 해서 돌려준다(0..130).
    return relation_detail::intimacy(root, record, partner) + 30;
  }

  return reading ? relation_detail::kind_between(record, partner)
                 : relation_detail::bond(root, record, partner, static_cast<std::uint8_t>(value & 0xFF),
                   (value & 0x100) != 0);
}
