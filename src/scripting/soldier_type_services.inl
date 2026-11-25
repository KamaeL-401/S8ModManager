// 출진 편제의 병종 목록. 1465870(출력 vector, 세력 또는 장수)이 고를 수 있는 병종(SoldierTypeData*)을 모은다:
// 1·5·9 는 늘 넣고, 나머지는 부대장의 병종 적성 비트(PersonData +1E4, 16비트)로 거른다. 병종 표는
// world + 5841B8 + 번호*8 에 1~20 까지 있지만, 적성 비트가 16비트라 17~20 은 원래 목록에 들 수 없다.
// 같은 함수를 부대 상세(1433600)·출진 편제(142E4A0)·자동 편성(1462CC0)이 함께 쓴다.
// 세력마다 허용한 추가 병종(17~20)을 원래 목록 뒤에 붙인다. 표 칸이 비어 있으면 붙이지 않는다.
ui_detail::Hook soldier_type_list_hook{};

constexpr unsigned first_extra_soldier_type = 17;
constexpr unsigned last_extra_soldier_type = 20;
constexpr std::size_t max_force_id = 120;
// 세력 번호마다 붙일 병종 비트(병종 번호 - 1).
std::array<std::atomic<std::uint32_t>, max_force_id + 1> force_soldier_types{};

// 출진 편제(142E4A0)는 둘째 인자로 세력(ForceData) 자체를 넘긴다. 장수(PersonData)가 오면 그 장수의 세력을 쓴다.
std::uint8_t soldier_type_force(std::byte *owner) {
  const auto vtable = read_native<std::uintptr_t>(owner).value_or(0);
  std::byte *force = owner;
  if (vtable == native_ui_module + 0x2688548)
    force = reinterpret_cast<std::byte *(*)(void *)>(native_ui_module + 0x1707410)(owner);
  else if (vtable != native_ui_module + 0x2688C98)
    return 0;
  if (!force || read_native<std::uintptr_t>(force).value_or(0) != native_ui_module + 0x2688C98)
    return 0;
  const auto id = read_native<std::uint8_t>(force + 8).value_or(0);
  return id <= max_force_id ? id : 0;
}

// 병종 이름·설명 글자. 게임의 공용 글자 표([2C64390])에서 병종 이름은 19276 + 번호, 설명은 19318 + 번호이고
// 17~20 칸은 빈 글자다. 표의 글자 위치(표 시작 기준 u32)를 우리 글자로 돌려, 목록·설명·전투 화면이 모두 읽게 한다.
// 이름은 hid.dll 의 신병종 이름과 같게 둔다.
constexpr std::uint32_t soldier_type_name_text = 19276;
constexpr std::uint32_t soldier_type_description_text = 19318;
constexpr const wchar_t *extra_soldier_type_names[]{L"근위병", L"친위대", L"금위궁", L"호표기"};
constexpr const wchar_t *extra_soldier_type_descriptions[]{
    L"군주를 지키는 정예 보병．풍운 기법 「부곡 세습제」로 편제",
    L"군주를 따르는 정예 기병．풍운 기법 「충격 기병」으로 편제",
    L"궁궐을 지키는 정예 궁병．풍운 기법 「징병 기간 연장」으로 편제",
    L"범과 표범 같은 정예 기병．풍운 기법 「마갑」으로 편제",
};
// 우리 글자를 둔 자리와 그때의 표. 같은 표면 자리를 다시 쓴다(판을 불러오면 표 내용이 다시 읽혀 칸이 비기도 한다).
std::byte *soldier_type_text_table{};
std::byte *soldier_type_text_block{};
// 목록 훅(게임 스레드)과 세력 허용 설정(스크립트 스레드)이 함께 부른다.
std::mutex soldier_type_text_mutex;

// 글자 표 시작보다 뒤, 4GB 안쪽에 글자를 둘 자리를 잡는다(위치가 u32 라서).
std::byte *soldier_type_text_storage(std::byte *table, std::size_t bytes) {
  constexpr std::uintptr_t granularity = 0x10000;
  auto hint = (reinterpret_cast<std::uintptr_t>(table) + granularity) & ~(granularity - 1);
  for (int attempt = 0; attempt < 0x4000; ++attempt, hint += granularity)
    if (auto *memory = VirtualAlloc(reinterpret_cast<void *>(hint), bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE))
      return static_cast<std::byte *>(memory);
  return nullptr;
}

void ensure_soldier_type_names() {
  std::lock_guard lock(soldier_type_text_mutex);
  auto *header = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C64390)).value_or(nullptr);
  if (!header)
    return;
  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  if (!table_offset || stride < 4)
    return;
  std::byte *table = header + table_offset;
  auto text_at = [&](std::uint32_t index) -> const wchar_t * {
    const auto offset = read_native<std::uint32_t>(table + std::size_t{index} * stride);
    return offset ? reinterpret_cast<const wchar_t *>(table + *offset) : nullptr;
  };
  // 표가 예상한 모양일 때만 고친다: 1번은 경보병, 17~20 은 빈 글자.
  const auto *first = text_at(soldier_type_name_text + 1);
  if (!first || std::wstring_view(first) != L"경보병")
    return;
  // 이름 칸이 채워져 있으면(이미 고쳤거나 다른 모드가 채웠으면) 할 일이 없다. 달마다·목록마다 불려도 싸다.
  if (const auto *named = text_at(soldier_type_name_text + first_extra_soldier_type); named && *named)
    return;
  std::wstring texts;
  std::array<std::size_t, 8> starts{};
  for (std::size_t i = 0; i < 4; ++i) {
    starts[i] = texts.size();
    texts.append(extra_soldier_type_names[i]).push_back(L'\0');
  }
  for (std::size_t i = 0; i < 4; ++i) {
    starts[4 + i] = texts.size();
    texts.append(extra_soldier_type_descriptions[i]).push_back(L'\0');
  }
  if (soldier_type_text_table != table || !soldier_type_text_block) {
    soldier_type_text_block = soldier_type_text_storage(table, texts.size() * sizeof(wchar_t));
    soldier_type_text_table = table;
    if (!soldier_type_text_block)
      return;
    std::memcpy(soldier_type_text_block, texts.data(), texts.size() * sizeof(wchar_t));
  }
  auto *storage = soldier_type_text_block;
  for (std::size_t i = 0; i < 8; ++i) {
    const auto type = first_extra_soldier_type + static_cast<std::uint32_t>(i % 4);
    const auto index = (i < 4 ? soldier_type_name_text : soldier_type_description_text) + type;
    auto *slot = table + std::size_t{index} * stride;
    const auto *current = text_at(index);
    if (current && *current)
      continue; // 다른 모드가 이미 채운 칸은 그대로 둔다.
    const auto offset = static_cast<std::uint32_t>(storage + starts[i] * sizeof(wchar_t) - table);
    DWORD old = 0;
    if (VirtualProtect(slot, sizeof(offset), PAGE_READWRITE, &old)) {
      std::memcpy(slot, &offset, sizeof(offset));
      VirtualProtect(slot, sizeof(offset), old, &old);
    }
  }
}

void soldier_type_list(std::byte *output, std::byte *person) {
  reinterpret_cast<void (*)(std::byte *, std::byte *)>(soldier_type_list_hook.original)(output, person);
  if (!output || !person)
    return;
  const auto force = soldier_type_force(person);
  const auto mask = force ? force_soldier_types[force].load(std::memory_order_relaxed) : 0;
  if (!mask)
    return;
  ensure_soldier_type_names();
  auto *world = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8)).value_or(nullptr);
  if (!world)
    return;
  for (unsigned type = first_extra_soldier_type; type <= last_extra_soldier_type; ++type) {
    if (!(mask & (1u << (type - 1))))
      continue;
    void *entry = read_native<void *>(world + 0x5841B8 + type * sizeof(void *)).value_or(nullptr);
    if (!entry)
      continue;
    auto *begin = read_native<void **>(output).value_or(nullptr);
    auto *end = read_native<void **>(output + 8).value_or(nullptr);
    auto *capacity = read_native<void **>(output + 0x10).value_or(nullptr);
    if (!begin || !end || end < begin || end - begin > 64 || std::find(begin, end, entry) != end)
      continue;
    if (end != capacity) {
      *end = entry;
      *reinterpret_cast<void ***>(output + 8) = end + 1;
    } else {
      // 원래 함수가 자리가 없을 때 부르는 vector 삽입(978B0: vector, 넣을 자리, 값 주소).
      reinterpret_cast<void (*)(std::byte *, void **, void **)>(native_ui_module + 0x978B0)(output, end, &entry);
    }
  }
}

std::optional<std::int64_t> invoke_soldier_type_service(Operation operation, std::uint64_t target, std::int64_t argument) {
  if (operation != Operation::SetForceSoldierTypes)
    return std::nullopt;
  if (target == 0) {
    for (auto &each : force_soldier_types)
      each.store(0, std::memory_order_relaxed);
    return 0;
  }
  if (target > max_force_id)
    return static_cast<int>(Status::InvalidApi);
  constexpr std::uint32_t allowed = ((1u << last_extra_soldier_type) - 1) & ~((1u << (first_extra_soldier_type - 1)) - 1);
  force_soldier_types[target].store(static_cast<std::uint32_t>(argument) & allowed, std::memory_order_relaxed);
  // 이미 신병종 부대가 있는 저장을 불러왔을 때도 이름이 보이도록 미리 채운다.
  if (argument & allowed)
    ensure_soldier_type_names();
  return 0;
}
