// 출진 편제의 병종 목록. 1465870(출력 vector, 세력 또는 장수)이 고를 수 있는 병종(SoldierTypeData*)을 모은다:
// 1·5·9 는 늘 넣고, 나머지는 부대장의 병종 적성 비트(PersonData +1E4, 16비트)로 거른다. 병종 표는
// world + 5841B8 + 번호*8 에 1~20 까지 있지만, 적성 비트가 16비트라 17~20 은 원래 목록에 들 수 없다.
// 같은 함수를 부대 상세(1433600)·출진 편제(142E4A0)·자동 편성(1462CC0)이 함께 쓴다.
// 세력마다 허용한 추가 병종(hid.dll 의 17~20, 우리 21~29)을 원래 목록 뒤에 붙인다. 표 칸이 비어 있으면 붙이지 않는다.
ui_detail::Hook soldier_type_list_hook{};

constexpr unsigned first_extra_soldier_type = 17;
constexpr unsigned last_extra_soldier_type = 20;
constexpr std::size_t max_force_id = 120;

// 통합치트와 번호를 공유한다. 독립 실행은 원작 육상 병종의 지형별 이동값과 외형을 사용한다.
struct SharedSoldier {
  std::uint8_t base, model, initiative, damage, range, attack, defense;
};

constexpr SharedSoldier shared_soldiers[]{
    {4, 3, 30, 120, 0, 120, 140}, {8, 7, 70, 100, 0, 130, 110},
    {12, 12, 10, 100, 2, 110, 70}, {7, 8, 50, 100, 1, 120, 60}};

bool standalone_soldiers{};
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

struct SoldierSettings {
  std::vector<OwnSoldierType> own;
  std::vector<SoldierOverride> changes;

  std::array<std::wstring, 4> descriptions{
      L"군주를 지키는 정예 보병", L"군주를 따르는 정예 기병",
      L"궁궐을 지키는 정예 궁병", L"범과 표범 같은 정예 기병"};
};

const SoldierSettings &soldier_settings();
// 우리 글자를 둔 자리와 그때의 표. 같은 표면 자리를 다시 쓴다(판을 불러오면 표 내용이 다시 읽혀 칸이 비기도 한다).
std::byte *soldier_type_text_table{};
std::byte *soldier_type_text_block{};
// 목록 훅(게임 스레드)과 세력 허용 설정(스크립트 스레드)이 함께 부른다.
std::mutex soldier_type_text_mutex;

// [low, high) 안의 빈 영역(MEM_FREE)에 읽기·쓰기 메모리를 잡는다. upward 면 low 쪽부터, 아니면 high 쪽부터 찾는다.
// 주소를 하나씩 찍어 보면 바로 위가 다른 할당으로 차 있을 때 모두 실패하므로 영역 목록을 따라간다.
std::byte *allocate_free_region(std::uintptr_t low, std::uintptr_t high, std::size_t bytes, bool upward) {
  constexpr std::uintptr_t granularity = 0x10000;
  const auto size = (bytes + granularity - 1) & ~(granularity - 1);
  MEMORY_BASIC_INFORMATION region{};

  for (auto cursor = upward ? low : high - 1;
       cursor >= low && cursor < high && VirtualQuery(reinterpret_cast<void *>(cursor), &region, sizeof(region));) {
    const auto start = reinterpret_cast<std::uintptr_t>(region.BaseAddress), end = start + region.RegionSize;
    if (region.State == MEM_FREE) {
      const auto first = (std::max(start, low) + granularity - 1) & ~(granularity - 1);
      const auto last = (std::min(end, high) - size) & ~(granularity - 1);
      if (first + size <= std::min(end, high))
        if (auto *memory = VirtualAlloc(reinterpret_cast<void *>(upward ? first : last), size, MEM_RESERVE | MEM_COMMIT,
                                        PAGE_READWRITE))
          return static_cast<std::byte *>(memory);
    }

    if (upward)
      cursor = end;
    else if (start == 0)
      break;
    else
      cursor = start - 1;
  }

  return nullptr;
}

// 게임 힙에서 [low, high) 안에 떨어진 조각을 받는다(돌려주지 않는다). 없으면 nullptr.
// 한 번 받은 조각이 범위 밖이면 그것을 쥔 채 다시 받아야 다른 자리가 나온다(바로 돌려주면 같은 자리가 또 온다).
// 12-09: 표 위 4GB 에 64KB 빈 영역이 하나도 없어 장면 표·제목을 못 실었다. 힙마다 여러 번 받아 본다.
std::byte *heap_block_in_range(std::uintptr_t low, std::uintptr_t high, std::size_t bytes) {
  std::array<HANDLE, 64> heaps{};
  const auto heap_count = std::min<DWORD>(GetProcessHeaps(static_cast<DWORD>(heaps.size()), heaps.data()),
                                          static_cast<DWORD>(heaps.size()));
  constexpr int tries_per_heap = 64;

  for (DWORD i = 0; i < heap_count; ++i) {
    auto heap = heaps[i];
    std::vector<void *> misses;
    std::byte *found = nullptr;

    for (int attempt = 0; attempt < tries_per_heap && !found; ++attempt) {
      auto *block = static_cast<std::byte *>(HeapAlloc(heap, HEAP_ZERO_MEMORY, bytes));
      if (!block)
        break;

      const auto at = reinterpret_cast<std::uintptr_t>(block);
      if (at >= low && at + bytes < high)
        found = block;
      else
        misses.push_back(block);
    }

    for (void *miss : misses)
      HeapFree(heap, 0, miss);
    if (found)
      return found;
  }

  return nullptr;
}

// ── 옮겨 실은 공용 글자 표 ──
// 칸 값이 표 시작에서의 u32 거리라 우리 글자는 표 뒤 4GB 안에 있어야 하는데, 그 범위를 게임 힙이 거의 다
// 채워 판에 따라 자리를 못 얻었다(12-12, 신병종 이름이 빈 칸). 그래서 머리부터 칸 목록까지와 모든 글자를
// 새 묶음에 베끼고 뒤에 우리 몫의 빈 칸을 붙인 뒤 [2C64390] 을 새 머리로 돌린다. 게임은 묶음을 [2C64348]
// 파일 객체로 해제하고 머리는 0 으로 비우기만 하므로(1716630) 새 묶음을 해제하지 않는다. 다른 스레드가
// 쥔 옛 머리도 옛 묶음이 그대로 있어 읽힌다. 이미 다른 모드가 바꾼 칸의 글자도 함께 베낀다.
// 통합치트가 있으면 본문은 게임 묶음에 두고 목록과 추가 글자 공간만 따로 둔다.
// 새 묶음은 옛 묶음 바로 아래에 둔다: 표 위쪽 힙에 자리를 받는 다른 코드(도시 모듈 이름)도 계속 닿는다.
std::byte *relocated_text_header{};
std::byte *relocated_text_arena{}, *relocated_text_arena_end{};
constexpr std::size_t relocated_text_arena_bytes = 0x40000;
constexpr std::size_t max_text_chars = 0x8000;

// 칸이 가리키는 글자 길이(끝 0 제외). 읽을 수 없으면 SIZE_MAX.
std::size_t guarded_text_length(const wchar_t *text) {
  __try {
    return wcsnlen(text, max_text_chars);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return SIZE_MAX;
  }
}

std::byte *relocate_text_table(std::byte *header, bool keep_text) {
  const auto count = read_native<std::uint16_t>(header + 8).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  if (!count || stride < 4 || !table_offset)
    return nullptr;

  std::byte *table = header + table_offset;
  const std::size_t head_bytes = table_offset + std::size_t{count} * stride;

  // 통합치트는 병종 편집을 열 때 이름과 설명의 실제 주소를 세계 안의 원래 주소와 대조한다.
  // 이때는 목록만 옮기고 본문은 게임 파일 객체에 둔다. 통합치트가 거리를 부호 있게 읽는다.
  std::uint32_t furthest = 0;
  std::vector<std::byte> strings;
  std::unordered_map<std::uint32_t, std::uint32_t> moved;
  std::vector<std::uint32_t> offsets(count);
  std::vector<bool> original(count);
  const std::size_t strings_start = (head_bytes + 1) & ~std::size_t{1};

  for (std::size_t i = 0; i < count; ++i) {
    const auto offset = read_native<std::uint32_t>(table + i * stride).value_or(0);
    if (!offset)
      continue;

    // 이미 따로 배치한 혼인 장수 이름 등은 새 묶음에 복사한다. 그 거리가 원본 표의 배치를 막지 않게 한다.
    if (keep_text && offset < 0x100000) {
      offsets[i] = offset;
      original[i] = true;
      furthest = std::max(furthest, offset);
      continue;
    }

    if (const auto found = moved.find(offset); found != moved.end()) {
      offsets[i] = found->second;
      continue;
    }

    const auto *text = reinterpret_cast<const wchar_t *>(table + offset);
    const auto length = guarded_text_length(text);
    if (length == SIZE_MAX)
      continue; // 읽을 수 없는 칸은 비운다.

    const auto at = static_cast<std::uint32_t>(strings_start - table_offset + strings.size());
    const auto bytes = (length + 1) * sizeof(wchar_t);
    strings.resize(strings.size() + bytes);
    std::memcpy(strings.data() + strings.size() - bytes, text, bytes);
    moved.emplace(offset, at);
    offsets[i] = at;
  }

  const std::size_t total = strings_start + strings.size() + relocated_text_arena_bytes;
  const auto origin = reinterpret_cast<std::uintptr_t>(header);

  // 묶음은 1.7GB 쯤 되는 힙 덩어리 안에 있다. 그 아래를 영역 목록으로 훑으면 끝나지 않아 게임이 멈췄다(12-12),
  // 64MB 간격의 자리를 3GB 아래까지 바로 잡아 본다(차 있으면 곧바로 실패한다).
  std::byte *block = nullptr;
  constexpr std::uintptr_t step = 0x4000000;

  for (std::uintptr_t distance = step; !block && distance <= 0xC0000000 && distance < origin; distance += step) {
    const auto address = (origin - distance) & ~std::uintptr_t{0xFFFF};
    if (keep_text && origin - address + furthest > INT32_MAX)
      break;
    block = static_cast<std::byte *>(VirtualAlloc(reinterpret_cast<void *>(address), total, MEM_COMMIT | MEM_RESERVE,
                                                 PAGE_READWRITE));
  }

  if (!block && !keep_text)
    block = static_cast<std::byte *>(VirtualAlloc(nullptr, total, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
  if (!block)
    return nullptr;

  for (std::size_t i = 0; i < table_offset; ++i)
    block[i] = read_native<std::byte>(header + i).value_or(std::byte{});
  for (std::size_t i = 0; i < count; ++i) {
    if (original[i])
      offsets[i] += static_cast<std::uint32_t>(origin - reinterpret_cast<std::uintptr_t>(block));
    std::memcpy(block + table_offset + i * stride, &offsets[i], sizeof(std::uint32_t));
    for (std::size_t k = 4; k < stride; ++k)
      block[table_offset + i * stride + k] = read_native<std::byte>(table + i * stride + k).value_or(std::byte{});
  }

  if (!strings.empty())
    std::memcpy(block + strings_start, strings.data(), strings.size());
  relocated_text_arena = block + strings_start + strings.size();
  relocated_text_arena_end = block + total;
  if (keep_text)
    log_trait(L"[글자 표] 통합치트 호환: 본문 유지, 목록 " + std::to_wstring(count) + L"칸 이전");
  else
    log_trait(L"[글자 표] 옮겨 실음: 칸 " + std::to_wstring(count) + L", 글자 " + std::to_wstring(moved.size()));

  return block;
}

// 공용 글자 표 머리. 처음 부를 때(그리고 게임이 표를 다시 읽었을 때) 옮겨 싣는다. 글자를 써 넣는 곳은
// 표 시작을 이 머리로 계산해야 우리 빈 칸을 쓸 수 있다.
std::byte *text_table_header(bool game_step = false) {
  static std::mutex mutex;
  std::lock_guard lock(mutex);
  auto **global = reinterpret_cast<std::byte **>(native_ui_module + 0x2C64390);
  auto *header = read_native<std::byte *>(global).value_or(nullptr);
  if (!header || header == relocated_text_header)
    return header;

  static std::byte *failed_header{};
  if (header == failed_header)
    return header;

  static const bool keep_text = overlay_cheat_present();
  if (keep_text && read_native<std::uint32_t>(header + 8) == (22564u | (4u << 16)) &&
      read_native<std::uint32_t>(header + 0x10) == 24u) {
    // 글자 파일은 병종보다 먼저 올라온다. 게임 쪽 자료 읽기와 도시·평정 갱신에서만
    // 본문을 맞바꾸고, 아직 준비되지 않은 경우에는 이전 실패로 기록하지 않는다.
    if (!game_step)
      return header;

    auto root = native_ui_module;
    for (const auto offset : {0x34C8630, 0, 8, 16, 0}) {
      root = read_native<std::uintptr_t>(reinterpret_cast<void *>(root + offset)).value_or(0);
      if (!root)
        return header;
    }

    auto *table = header + 24;
    auto *slots = reinterpret_cast<std::uint32_t *>(table);
    const auto address = reinterpret_cast<std::uintptr_t>(table);
    if (address == root + 0x193E024) {
      // 통합치트가 확인하는 원본 병종 20개의 번호가 모두 채워진 뒤에만 적용한다.
      const auto records = read_native<std::array<std::uint32_t, 200>>(reinterpret_cast<void *>(root + 0x4B2F00));
      if (!records)
        return header;

      for (unsigned i = 0; i < 20; ++i)
        if ((*records)[i * 10] != i + 1)
          return header;

      // 같은 길이인 두 구간만 맞바꾼다. 다른 모드가 구간 밖으로 옮긴 칸은 그대로 두고,
      // 같은 본문을 함께 가리키는 칸은 모두 따라가게 한다.
      constexpr std::uint32_t first = 0x35094, second = 0x3D6B4, bytes = 0x1A98;
      if (slots[15643] == first && slots[15729] == first + bytes &&
          slots[18903] == second && slots[19394] == second + bytes &&
          slots[18972] == 0x3D8E8 && slots[19277] == 0x3EA92 && slots[19293] == 0x3EB2C &&
          slots[19335] == 0x3EDCA) {
        std::swap_ranges(table + first, table + first + bytes, table + second);
        for (auto &offset : std::span(slots, 22564)) {
          if (offset >= first && offset < first + bytes)
            offset += second - first;
          else if (offset >= second && offset < second + bytes)
            offset -= second - first;
        }

        log_trait(L"[글자 표] 병종 20종 준비 후 시나리오 설명과 병종 위치 맞춤 완료");
      } else if (slots[19277] != 0x3EA92 - (second - first)) {
        log_trait(L"[글자 표] 한국어 병종 글자 경계가 달라 원래 위치를 유지합니다.");
      }
    }

    log_trait(L"[글자 표] 자료 시작 기준 경보병 위치 " + std::to_wstring(address + slots[19277] - root));
  }

  auto *block = relocate_text_table(header, keep_text);
  if (!block) {
    failed_header = header;
    log_trait(L"[글자 표] 옮겨 싣지 못해 원래 표를 씁니다.");
    return header;
  }

  relocated_text_header = block;
  InterlockedExchangePointer(reinterpret_cast<void *volatile *>(global), block);
  return block;
}

// 글자 표 시작보다 뒤, 4GB 안쪽에 글자를 둘 자리를 잡는다(위치가 u32 라서).
std::byte *soldier_type_text_storage(std::byte *table, std::size_t bytes) {
  // 옮겨 실은 표면 붙여 둔 빈 칸에서 떼어 준다.
  if (relocated_text_header &&
      table == relocated_text_header + read_native<std::uint32_t>(relocated_text_header + 0x10).value_or(0)) {
    static std::mutex arena_mutex;
    std::lock_guard lock(arena_mutex);
    const auto aligned = (bytes + 7) & ~std::size_t{7};
    if (relocated_text_arena && relocated_text_arena + aligned <= relocated_text_arena_end) {
      auto *memory = relocated_text_arena;
      relocated_text_arena += aligned;
      return memory;
    }

    log_trait(L"[글자 표] 붙여 둔 빈 칸이 모자랍니다.");
  }

  const auto origin = reinterpret_cast<std::uintptr_t>(table);
  const auto high = origin + 0xFFFF0000;

  // 표 위 4GB 는 게임 힙이 거의 다 채우고 있어 64KB 빈 영역이 없을 때가 많다.
  if (auto *found = heap_block_in_range(origin + 1, high, bytes))
    return found;

  auto *memory = allocate_free_region(origin, high, bytes, true);
  if (!memory)
    log_trait(L"[병종 이름] 글자를 둘 자리를 얻지 못했습니다.");
  return memory;
}

void ensure_soldier_type_names() {
  std::lock_guard lock(soldier_type_text_mutex);
  auto *header = text_table_header();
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

  // 통합치트는 17~20번 빈 칸의 주소도 대조한다. 이름이 채워지기 전에도 그 칸은 맡긴다.
  if (!standalone_soldiers)
    return;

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
    texts.append(soldier_settings().descriptions[i]).push_back(L'\0');
  }

  // 자리를 못 얻은 표는 다시 찾지 않는다. 실패한 채로 목록이 불릴 때마다 힙 할당과 영역 훑기를 되풀이해
  // 한 판에 1900번 넘게 돌며 랙이 걸렸다(12-12).
  if (soldier_type_text_table == table && !soldier_type_text_block)
    return;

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

// 혼인 장수(10PK 배우자) 이름 글자. 장수 기록의 성(+0x28)·이름(+0x2A)은 글자 표 번호인데 성 「백·홍·지」와
// 이름 「낭·향연·월화·옥봉·소청·앵앵·옥당」은 표에 없다. 남의 몫이 아닌 칸에 둔다: 자 칸은 「3000 + 장수 번호」라
// 우리 장수(4034~4040, 4052~4059)의 자 칸 7034~7059 는 우리만 쓴다(등록무장 이름 칸 2500~2999 는 쓰지 않는다).
// 장수 칸 쓰기가 기록을 쓰기 전에 부른다.
struct WindText {
  std::uint32_t id;
  const wchar_t *text;
};

constexpr WindText wind_surnames[]{{7034, L"백"},   {7035, L"홍"},   {7052, L"향연"}, {7053, L"월화"}, {7054, L"옥봉"},
                                   {7055, L"소청"}, {7056, L"앵앵"}, {7057, L"낭"},   {7058, L"지"},   {7059, L"옥당"}};
std::byte *wind_surname_text_table{};
std::byte *wind_surname_text_block{};

void ensure_wind_surnames() {
  std::lock_guard lock(soldier_type_text_mutex);
  auto *header = text_table_header();
  if (!header)
    return;

  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  if (!table_offset || stride < 4)
    return;

  std::byte *table = header + table_offset;
  std::wstring texts;
  std::array<std::size_t, std::size(wind_surnames)> starts{};

  for (std::size_t i = 0; i < starts.size(); ++i) {
    starts[i] = texts.size();
    texts.append(wind_surnames[i].text).push_back(L'\0');
  }

  if (wind_surname_text_table != table || !wind_surname_text_block) {
    wind_surname_text_block = soldier_type_text_storage(table, texts.size() * sizeof(wchar_t));
    wind_surname_text_table = table;
    if (!wind_surname_text_block)
      return;

    std::memcpy(wind_surname_text_block, texts.data(), texts.size() * sizeof(wchar_t));
  }

  for (std::size_t i = 0; i < starts.size(); ++i) {
    auto *slot = table + std::size_t{wind_surnames[i].id} * stride;
    const auto current = read_native<std::uint32_t>(slot).value_or(0);
    const auto offset = static_cast<std::uint32_t>(wind_surname_text_block + starts[i] * sizeof(wchar_t) - table);
    if (current == offset)
      continue;
    if (const auto *text = reinterpret_cast<const wchar_t *>(table + current); current && *text)
      continue; // 빈 칸이 아니면(게임 판이 바뀌었거나 다른 모드가 썼으면) 건드리지 않는다.

    DWORD old = 0;
    if (VirtualProtect(slot, sizeof(offset), PAGE_READWRITE, &old)) {
      std::memcpy(slot, &offset, sizeof(offset));
      VirtualProtect(slot, sizeof(offset), old, &old);
    }
  }
}

// ── 넓힌 병종 표 ──
// 원래 표는 세계 +5841B8 에 0~20 의 21칸으로 고정이고 바로 뒤(+584260)에 다른 표가 붙어 있다. 그래서
// 세계에서 2GB 안에 칸이 더 많은 표를 새로 잡고, 번호로 표를 읽는 19곳의 변위(세계 기준)와 번호 검사
// (번호-1 ≤ 0x13, 번호 < 0x15)를 새 표로 돌린다. 0~20 칸은 원래 표를 그대로 베끼므로 원래 기록과
// hid.dll 이 고친 17~20 기록이 그대로 쓰인다. 원래 표를 통째로 도는 곳(만들기·지우기·저장)은 건드리지 않는다.
// 21번부터는 우리가 가진 기록이다. 기록 +0xC 는 이름 글자 번호(19276 + 값)라 21~41 은 빈 이름 칸을 쓴다.
constexpr unsigned soldier_type_capacity = 30;    // 0~29
constexpr unsigned first_own_soldier_type = 21;
constexpr std::size_t soldier_type_record_size = 0x28;
constexpr std::uint32_t soldier_type_table_offset = 0x5841B8;
constexpr unsigned original_soldier_type_count = 21;

struct SoldierTypeSite {
  std::uint32_t displacement, below, count; // 변위 4바이트, 0x13 한 바이트, 0x15 한 바이트(모듈 기준)
};

constexpr SoldierTypeSite soldier_type_sites[]{
    {0x62F72F, 0x62F715, 0x62F71E},    {0x62F799, 0x62F77F, 0x62F788},    {0x129923D, 0x1299222, 0x129922B},
    {0x1353251, 0x1353236, 0x135323F}, {0x1465BC1, 0x1465BA6, 0x1465BAF}, {0x16E22FD, 0x16E22E6, 0x16E22EF},
    {0x16E79ED, 0x16E79D6, 0x16E79DF}, {0x16E7C68, 0x16E7C58, 0x16E7C61}, {0x170A60F, 0x170A5F8, 0x170A601},
    {0x171DC89, 0x171DC6A, 0x171DC77}, {0x1CAEE5E, 0x1CAEE47, 0x1CAEE50}, {0x1D5B3C5, 0x1D5B3AA, 0x1D5B3B3},
    {0x1D5E42F, 0x1D5E40B, 0x1D5E421}, {0x1DB5D3A, 0x1DB5D1B, 0x1DB5D28}, {0x1DD0A4A, 0x1DD0A2B, 0x1DD0A38},
    {0x1DF9F1A, 0x1DF9EFB, 0x1DF9F08}, {0x1E056E0, 0x1E056C1, 0x1E056CE}, {0x1E3CEC6, 0x1E3CEAF, 0x1E3CEB8},
    {0x1E40960, 0x1E40949, 0x1E40952},
};

// 우리 병종: 베낄 원본 병종 번호와 바꿀 값(편제금 +11, 공격 +15, 방어 +16)과 이름.
const SoldierSettings &soldier_settings() {
  static const auto catalog = []() -> SoldierSettings {
    try {
      std::wstring exe(32768, L'\0');
      const auto size = GetModuleFileNameW(nullptr, exe.data(), static_cast<DWORD>(exe.size()));
      if (size && size < exe.size()) {
        exe.resize(size);
        std::ifstream input(std::filesystem::path(exe).parent_path() /
                            L"scripts/mods/s8.pungun/assets/data/technique-balance.json", std::ios::binary);
        if (input) {
          const auto root = nlohmann::json::parse(input);
          if (root.contains("soldierTypes")) {
            SoldierSettings settings;
            settings.own = read_soldier_catalog(root);
            if (root.contains("soldierOverrides"))
              settings.changes = read_soldier_overrides(root.at("soldierOverrides"));
            for (unsigned i = 0; i < 4; ++i)
              settings.descriptions[i] += soldier_unlocks(root.at("techniques"), 17 + i);
            log_trait(L"[병종 표] 설정에서 " + std::to_wstring(settings.own.size()) + L"종 등록, 기존 병종 "
                + std::to_wstring(settings.changes.size()) + L"종 변경");

            return settings;
          }
        }
      }
    } catch (const std::exception &) {
      log_trait(L"[병종 표] 잘못된 병종 설정. 기본 6종 유지");
    }

    SoldierSettings fallback;
    fallback.own = {
    {21, 5, 20, 125, 95, L"서량철기", L"돌격에 능한 서량의 정예 기병．풍운 기법 「맹습돌격」으로 편제"},
    {22, 3, 10, 110, 125, L"청주병", L"청주 황건의 항복병으로 이룬 보병．풍운 기법 「둔전제」로 편제"},
    {23, 3, 20, 115, 145, L"대극사", L"큰 극을 들고 전열을 지키는 보병．풍운 기법 「동원술」로 편제"},
    {24, 3, 20, 125, 125, L"단양병", L"공격과 방어에 두루 능한 단양의 정예 보병．풍운 기법 「사병운용」으로 편제"},
    {25, 5, 20, 130, 80, L"오환돌기", L"공격력이 높은 북방 오환의 기병．풍운 기법 「동원술」로 편제"},
    {26, 12, 25, 110, 60, L"원융노병", L"연발 쇠뇌를 쓰는 궁병．풍운 기법 「한실부흥」으로 편제"},
    };

    return fallback;
  }();
  return catalog;
}

const std::vector<OwnSoldierType> &soldier_catalog() { return soldier_settings().own; }

// 우리 병종은 전용 모형이 없어 바탕 병종과 같은 병과의 정예 병종 모형을 빌린다.
// 육상 병종은 병과마다 넷씩(보병 1~4, 기병 5~8, 궁병 9~12)이고 셋째가 정예(3·7·11)다.
constexpr std::uint8_t elite_visual(std::uint8_t base) { return static_cast<std::uint8_t>((base - 1) / 4 * 4 + 3); }
static_assert(elite_visual(1) == 3 && elite_visual(5) == 7 && elite_visual(12) == 11);

ui_detail::Hook soldier_world_create_hook{}, soldier_world_clear_hook{}, soldier_data_load_hook{};
std::mutex soldier_table_mutex;
std::byte *soldier_table{};        // 새 표(soldier_type_capacity 칸)
std::byte *soldier_table_world{};  // 지금 변위가 가리키는 세계(없으면 원래 변위 그대로)
std::byte *soldier_table_pointed{};  // 지금 변위가 가리키는 표(옮겨 잡으면 soldier_table 과 잠시 다르다)

alignas(16) std::byte own_soldier_records[soldier_type_capacity - first_own_soldier_type][soldier_type_record_size]{};

std::byte *soldier_world() {
  return read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8)).value_or(nullptr);
}

constexpr std::uintptr_t soldier_table_reach = 0x7FF00000;

// 세계에서 변위(부호 있는 32비트) 안에 표 자리를 잡는다. 게임 힙 조각을 먼저 쓴다. 빈 영역 훑기는 2GB 를
// VirtualQuery 로 따라가 오래 걸릴 수 있어 힙에서 못 받을 때만 한다(위쪽부터, 없으면 아래쪽).
std::byte *allocate_soldier_table(std::byte *world) {
  const auto started = std::chrono::steady_clock::now();
  const auto origin = reinterpret_cast<std::uintptr_t>(world);
  const auto low = origin > soldier_table_reach ? origin - soldier_table_reach : 0x10000;
  constexpr std::size_t bytes = soldier_type_capacity * sizeof(void *);
  const wchar_t *how = L"힙";
  auto *memory = heap_block_in_range(low, origin + soldier_table_reach, bytes);

  if (!memory) {
    how = L"빈 영역";
    memory = allocate_free_region(origin, origin + soldier_table_reach, bytes, true);
    if (!memory)
      memory = allocate_free_region(low, origin, bytes, false);
  }

  const auto ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - started).count();
  if (memory)
    log_trait(L"[병종 표] 새 표 자리(" + std::wstring(how) + L") " + std::to_wstring(ms) + L"밀리초");
  return memory;
}

// 19곳의 변위와 번호 검사를 이 세계의 새 표로 돌린다. 세계가 바뀌면 다시 돌린다.
bool point_soldier_sites(std::byte *world) {
  namespace pw = s8::platform::windows;
  const auto old_displacement = soldier_table_world
                                    ? static_cast<std::int32_t>(soldier_table_pointed - soldier_table_world)
                                    : static_cast<std::int32_t>(soldier_type_table_offset);
  const auto new_displacement = static_cast<std::int32_t>(soldier_table - world);
  const std::uint8_t old_below = soldier_table_world ? soldier_type_capacity - 2 : 0x13;
  const std::uint8_t old_count = soldier_table_world ? soldier_type_capacity : 0x15;
  const std::uint8_t new_below = soldier_type_capacity - 2, new_count = soldier_type_capacity;
  std::vector<pw::CodePatch> patches;
  patches.reserve(std::size(soldier_type_sites) * 3);

  for (const auto &site : soldier_type_sites) {
    patches.push_back({native_ui_module + site.displacement, std::as_bytes(std::span(&old_displacement, 1)),
                       std::as_bytes(std::span(&new_displacement, 1))});
    patches.push_back({native_ui_module + site.below, std::as_bytes(std::span(&old_below, 1)),
                       std::as_bytes(std::span(&new_below, 1))});
    patches.push_back({native_ui_module + site.count, std::as_bytes(std::span(&old_count, 1)),
                       std::as_bytes(std::span(&new_count, 1))});
  }

  // 병종 기록의 유효 검사(가상 함수 +48, 16F2280)도 번호-1 ≤ 0x13 이다. 출진 목록은 이게 거짓이면 「---」로 그린다.
  // 세계와 상관없는 자리라 처음 한 번만 고친다.
  constexpr std::uintptr_t valid_check = 0x16F2287;
  constexpr std::uint8_t valid_old = 0x13, valid_new = soldier_type_capacity - 2;
  if (!soldier_table_world)
    patches.push_back({native_ui_module + valid_check, std::as_bytes(std::span(&valid_old, 1)),
                       std::as_bytes(std::span(&valid_new, 1))});
  const auto result = pw::commit_code_patches(patches);

  if (!pw::code_patch_succeeded(result)) {
    log_trait(L"[병종 표] 조회 자리 연결 실패 " + std::to_wstring(static_cast<int>(result)));
    return false;
  }

  soldier_table_world = world;
  soldier_table_pointed = soldier_table;
  log_trait(L"[병종 표] " + std::to_wstring(soldier_type_capacity) + L"칸으로 넓힘");

  return true;
}

// 우리 병종 이름을 비어 있는 이름 칸(19276 + 번호)에 넣는다.
void ensure_own_soldier_type_names() {
  static std::byte *names_table{};
  static std::byte *names_block{};
  auto *header = text_table_header();
  if (!header)
    return;

  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  if (!table_offset || stride < 4)
    return;

  std::byte *table = header + table_offset;
  std::wstring texts;
  std::vector<std::size_t> starts;

  for (const auto &type : soldier_catalog()) {
    starts.push_back(texts.size());
    texts.append(type.name).push_back(L'\0');
  }

  if (names_table != table || !names_block) {
    names_block = soldier_type_text_storage(table, texts.size() * sizeof(wchar_t));
    names_table = table;
    if (!names_block)
      return;

    std::memcpy(names_block, texts.data(), texts.size() * sizeof(wchar_t));
  }

  for (std::size_t i = 0; i < std::size(soldier_catalog()); ++i) {
    auto *slot = table + std::size_t{soldier_type_name_text + soldier_catalog()[i].id} * stride;
    const auto current = read_native<std::uint32_t>(slot).value_or(0);

    // 저장을 다시 불러오면 칸에 지난번 우리 글 자리가 남아 풀린 곳을 가리킬 수 있다. 칸 값이 표 밖을 가리킬 수 있어
    // 글자도 안전하게 읽는다. 바로 읽다 접근 위반이 나면 게임 쪽 처리기가 삼키고 넘어가, 병종 표 잠금이 풀리지 않은 채
    // 남아 다음 맞춤에서 게임이 멈췄다(12-11 출진 직후 멈춤 덤프).
    if (current && current != static_cast<std::uint32_t>(names_block + starts[i] * sizeof(wchar_t) - table) &&
        read_native<wchar_t>(table + current).value_or(L'\0'))
      continue;

    const auto offset = static_cast<std::uint32_t>(names_block + starts[i] * sizeof(wchar_t) - table);
    DWORD old = 0;
    if (VirtualProtect(slot, sizeof(offset), PAGE_READWRITE, &old)) {
      std::memcpy(slot, &offset, sizeof(offset));
      VirtualProtect(slot, sizeof(offset), old, &old);
    }
  }
}

// 새 표를 원래 표에 맞춘다. 세계를 만들거나 지우거나 병종 자료를 읽은 뒤, 그리고 목록을 만들 때 부른다.
void sync_soldier_table() {
  std::lock_guard lock(soldier_table_mutex);
  auto *world = soldier_world();
  if (!world)
    return;

  if (!soldier_table && !(soldier_table = allocate_soldier_table(world))) {
    log_trait(L"[병종 표] 새 표 자리를 얻지 못했습니다.");
    return;
  }

  const auto reach = static_cast<std::ptrdiff_t>(soldier_table_reach);
  if (const auto distance = soldier_table - world; distance < -reach || distance > reach) {
    // 새 세계가 옛 표에서 변위 밖이면 새 세계 근처에 다시 잡는다. 옛 표는 다른 스레드가 아직 읽고 있을 수
    // 있어 풀지 않는다(240바이트).
    auto *moved = allocate_soldier_table(world);
    if (!moved) {
      log_trait(L"[병종 표] 새 표가 세계에서 너무 멀고 다시 잡지도 못했습니다.");
      return;
    }

    soldier_table = moved;
  }

  auto **slots = reinterpret_cast<std::byte **>(soldier_table);
  auto **original = reinterpret_cast<std::byte **>(world + soldier_type_table_offset);
  std::copy_n(original, original_soldier_type_count, slots);
  if (standalone_soldiers) {
    for (unsigned i = 0; i < std::size(shared_soldiers); ++i) {
      const auto &type = shared_soldiers[i];
      const unsigned id = first_extra_soldier_type + i;
      auto *record = original[id];
      const auto *base = original[type.base];

      // 세계 생성 직후에는 기반 자료가 아직 비어 있다. 다른 모드가 채운 칸도 보존한다.
      if (!record || record[8] != std::byte(id) || record[0x10] != std::byte{} ||
          !base || base[0x15] == std::byte{})
        continue;

      std::memcpy(record + 0xC, &id, sizeof(id));
      std::memcpy(record + 0x10, base + 0x10, soldier_type_record_size - 0x10);
      record[0x11] = std::byte{30};
      record[0x12] = std::byte{type.initiative};
      record[0x13] = std::byte{type.damage};
      record[0x14] = std::byte{type.range};
      record[0x15] = std::byte{type.attack};
      record[0x16] = std::byte{type.defense};
    }
  }

  for (const auto &change : soldier_settings().changes)
    // 병용 시 목록을 다시 열 때도 통합치트의 공용 병종 수치를 유지한다.
    if (standalone_soldiers || change.id < first_extra_soldier_type)
      change.apply(original[change.id]);
  for (std::size_t i = 0; i < std::size(soldier_catalog()); ++i) {
    const auto &type = soldier_catalog()[i];
    std::byte *base = original[type.base];
    auto *record = own_soldier_records[i];
    // 원래 기록이 아직 읽히지 않았어도(공격 0) 칸은 비우지 않고 우리 기록을 걸어 둔다. 비워 두면 게임을 켜자마자
    // 불러온 저장의 우리 병종 부대가 빈 병종 기록(편성 +0x20 = 0)으로 만들어져, 전법 목록(1E0E0B0)이 그
    // +0x10 을 읽다 터졌다(12-11 덤프 fault-20261211-075356). 내용은 바탕이 읽힌 뒤의 다음 맞춤에서 채운다.
    if (!base || !std::to_integer<int>(base[0x15])) {
      record[0x8] = std::byte{type.id};
      slots[type.id] = record;
      continue;
    }

    std::memcpy(record, base, soldier_type_record_size);
    record[0x8] = std::byte{type.id};
    const std::uint32_t name = type.id;
    std::memcpy(record + 0xC, &name, sizeof(name));
    record[0x11] = std::byte{type.cost};
    record[0x15] = std::byte{type.attack};
    record[0x16] = std::byte{type.defense};
    slots[type.id] = record;
  }

  if (soldier_table_world != world)
    point_soldier_sites(world);
  if (standalone_soldiers && original[first_extra_soldier_type] &&
      original[first_extra_soldier_type][0x15] != std::byte{})
    ensure_soldier_type_names();
  ensure_own_soldier_type_names();
}

// ── 전투 모형 ──
// 전투는 부대의 병종 번호로 모형 칸(육상 1~12, 칸마다 0x2B0)을 고른다. 1D34DB0 은 번호가 1~12 가 아니면
// 기본 칸을 주는데 21번에는 빈 칸이라 1D3BED2 에서 터진다. 1D3518C 는 「이 그림 병종을 쓰는 부대가 있나」를
// 찾아 불러올 모형을 정한다. hid.dll 은 1D34DB0(22바이트)·1D3514B(14바이트)를 자기 코드로 바꿔 17~20 을
// 그림용 번호로 돌린 뒤 원래 자리로 돌아온다. 그래서 그 뒤쪽(1D34DC6, 1D3518C)에서 21번 이후를 그림용
// 번호로 바꾼다. hid.dll 이 있든 없든 같은 바이트다.
template <std::uint8_t first>
void install_soldier_visual_sites(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  constexpr std::uint8_t last = soldier_type_capacity - 1;
  std::array<std::uint8_t, soldier_type_capacity - first> visuals{};
  if constexpr (first == first_extra_soldier_type)
    for (unsigned i = 0; i < std::size(shared_soldiers); ++i)
      visuals[i] = shared_soldiers[i].model;
  for (const auto &type : soldier_catalog())
    visuals[type.id - first] = type.model ? type.model : elite_visual(type.base);

  const auto pick = module + 0x1D34DC6, pick_back = module + 0x1D34DCF;
  const auto scan = module + 0x1D3518C, scan_match = module + 0x1D35194, scan_skip = module + 0x1D35199;
  constexpr std::uint8_t pick_expected[]{0x0F, 0xB6, 0xC2, 0x84, 0xC9, 0x41, 0x0F, 0x44, 0xC5};
  constexpr std::uint8_t scan_expected[]{0x41, 0x8D, 0x41, 0xFF, 0x3C, 0x13, 0x77, 0x05};

  // dl = 병종(hid.dll 이 바꾼 뒤), cl = 육상 1~12 인가. eax 는 곧 덮이므로 써도 된다.
  std::uint8_t pick_code[]{
      0x80, 0xFA, first,                         // cmp dl, 21
      0x72, 0x16,                                // jb original
      0x80, 0xFA, last,                          // cmp dl, 29
      0x77, 0x11,                                // ja original
      0x48, 0x8D, 0x05, 0, 0, 0, 0,              // lea rax, [rip + visuals]
      0x0F, 0xB6, 0x54, 0x10, 0x100 - first,     // movzx edx, byte ptr [rax + rdx - 21]
      0x84, 0xD2,                                // test dl, dl
      0x0F, 0x95, 0xC1,                          // setne cl
      0x0F, 0xB6, 0xC2,                          // original: movzx eax, dl
      0x84, 0xC9,                                // test cl, cl
      0x41, 0x0F, 0x44, 0xC5,                    // cmove eax, r13d
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] pick_back
  };

  // r9b = 병종(hid.dll 이 바꾼 뒤). 원래 검사 앞에서 21번 이후를 그림용 번호로 바꾼다. eax 는 원래도 덮인다.
  std::uint8_t scan_code[]{
      0x41, 0x80, 0xF9, first,                   // cmp r9b, 21
      0x72, 0x13,                                // jb check
      0x41, 0x80, 0xF9, last,                    // cmp r9b, 29
      0x77, 0x0D,                                // ja check
      0x48, 0x8D, 0x05, 0, 0, 0, 0,              // lea rax, [rip + visuals]
      0x46, 0x0F, 0xB6, 0x4C, 0x08, 0x100 - first, // movzx r9d, byte ptr [rax + r9 - 21]
      0x41, 0x8D, 0x41, 0xFF,                    // check: lea eax, [r9 - 1]
      0x3C, 0x13,                                // cmp al, 0x13
      0x77, 0x0E,                                // ja skip
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] scan_match
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // skip: jmp [rip] scan_skip
  };

  constexpr std::size_t pick_lea = 13, scan_lea = 15;
  const auto bytes = sizeof(pick_code) + sizeof(scan_code) + visuals.size();
  const auto stub = pw::allocate_code_near(pick, bytes);
  if (!stub) {
    log_trait(L"[병종 표] 전투 모형 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto scan_stub = stub + sizeof(pick_code), table = scan_stub + sizeof(scan_code);
  const auto pick_rel = static_cast<std::int32_t>(table - (stub + pick_lea + 4));
  const auto scan_rel = static_cast<std::int32_t>(table - (scan_stub + scan_lea + 4));
  std::memcpy(pick_code + pick_lea, &pick_rel, sizeof(pick_rel));
  std::memcpy(pick_code + sizeof(pick_code) - 8, &pick_back, sizeof(pick_back));
  std::memcpy(scan_code + scan_lea, &scan_rel, sizeof(scan_rel));
  std::memcpy(scan_code + sizeof(scan_code) - 22, &scan_match, sizeof(scan_match));
  std::memcpy(scan_code + sizeof(scan_code) - 8, &scan_skip, sizeof(scan_skip));
  std::memcpy(reinterpret_cast<void *>(stub), pick_code, sizeof(pick_code));
  std::memcpy(reinterpret_cast<void *>(scan_stub), scan_code, sizeof(scan_code));
  std::memcpy(reinterpret_cast<void *>(table), visuals.data(), visuals.size());
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), bytes);

  std::uint8_t pick_jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90};
  std::uint8_t scan_jump[]{0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90};
  const auto pick_jump_rel = static_cast<std::int32_t>(stub - (pick + 5));
  const auto scan_jump_rel = static_cast<std::int32_t>(scan_stub - (scan + 5));
  std::memcpy(pick_jump + 1, &pick_jump_rel, sizeof(pick_jump_rel));
  std::memcpy(scan_jump + 1, &scan_jump_rel, sizeof(scan_jump_rel));

  const pw::CodePatch patches[]{
      {pick, std::as_bytes(std::span(pick_expected)), std::as_bytes(std::span(pick_jump))},
      {scan, std::as_bytes(std::span(scan_expected)), std::as_bytes(std::span(scan_jump))},
  };

  const auto result = pw::commit_code_patches(patches);
  if (pw::code_patch_succeeded(result)) {
    log_trait(L"[병종 표] 전투 모형 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"[병종 표] 전투 모형 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

// 두 공격 효과 표(27041DC, 270421C)는 원본 병종 번호를 받는다. 통합치트가 17~20을
// 처리하는 1405CB1 직전에 풍운 병종만 기반 번호로 바꾼다. 모형 설정은 사용하지 않는다.
void install_soldier_attack_effects(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  const auto site = module + 0x1405CA9, resume = module + 0x1405CB1;
  constexpr std::uint8_t expected[]{0x0F, 0xB6, 0x43, 0x08, 0xEB, 0x02};
  std::array<std::uint8_t, 256> bases{};
  for (std::size_t i = 0; i < bases.size(); ++i)
    bases[i] = static_cast<std::uint8_t>(i);
  if (standalone_soldiers)
    for (unsigned i = 0; i < std::size(shared_soldiers); ++i)
      bases[first_extra_soldier_type + i] = shared_soldiers[i].model;
  for (const auto &type : soldier_catalog())
    bases[type.id] = type.base;

  // 원래의 병종 읽기와 분기만 대체한다. 병종이 없는 경우의 1405CAF는 그대로 둔다.
  std::uint8_t code[]{
      0x0F, 0xB6, 0x43, 0x08,             // movzx eax, byte ptr [rbx + 8]
      0x48, 0x8D, 0x15, 9, 0, 0, 0,       // lea rdx, [rip + 9] (bases)
      0x0F, 0xB6, 0x04, 0x02,             // movzx eax, byte ptr [rdx + rax]
      0xE9, 0, 0, 0, 0,                   // jmp 1405CB1
  };

  const auto bytes = sizeof(code) + bases.size();
  const auto stub = pw::allocate_code_near(site, bytes);
  if (!stub) {
    log_trait(L"[병종 표] 공격 효과 연결: 코드 공간을 얻지 못했습니다.");
    return;
  }

  const auto back = static_cast<std::int32_t>(resume - (stub + sizeof(code)));
  std::memcpy(code + sizeof(code) - sizeof(back), &back, sizeof(back));
  std::memcpy(reinterpret_cast<void *>(stub), code, sizeof(code));
  std::memcpy(reinterpret_cast<void *>(stub + sizeof(code)), bases.data(), bases.size());
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), bytes);

  std::uint8_t jump[]{0xE9, 0, 0, 0, 0, 0x90};
  const auto rel = static_cast<std::int32_t>(stub - (site + 5));
  std::memcpy(jump + 1, &rel, sizeof(rel));

  const pw::CodePatch patches[]{
      {site, std::as_bytes(std::span(expected)), std::as_bytes(std::span(jump))},
  };

  const auto result = pw::commit_code_patches(patches);
  if (pw::code_patch_succeeded(result)) {
    log_trait(L"[병종 표] 공격 효과 기반 병종 연결 완료");
  } else {
    if (result != pw::CodePatchResult::RollbackFailed && result != pw::CodePatchResult::ResumeFailed)
      pw::free_code(stub);
    log_trait(L"[병종 표] 공격 효과 연결 실패 " + std::to_wstring(static_cast<int>(result)));
  }
}

template <ui_detail::Hook &hook>
std::uintptr_t after_soldier_world_change(void *a, void *b, void *c, void *d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, void *, void *, void *)>(hook.original)(a, b, c, d);
  if constexpr (&hook == &soldier_data_load_hook)
    text_table_header(true);

  // 세계를 비울 때(게임 종료·시작 화면) 표가 아직 없으면 새로 잡지 않는다. 비우는 세계에는 표가 필요 없고, 자리를
  // 잡으려 세계 위아래 2GB 를 훑다 종료가 20초 넘게 멈췄다(12-14 hang-20261214-165404.dmp).
  if constexpr (&hook == &soldier_world_clear_hook)
    if (!soldier_table)
      return result;
  sync_soldier_table();
  return result;
}

#include "soldier_type_info.inl"

// 169D100 ends a run (quit or back to the title) and first frees the world (16A9970 → 16E39B0, the
// clear hooked above). Its start and end go to the cleanup watch in crash_report.cpp, so a long stop
// here leaves stacks and a dump although the window still answers.
ui_detail::Hook game_cleanup_hook{};

std::uintptr_t game_cleanup(void *a, void *b, void *c, void *d) {
  note_game_cleanup(true);
  S8StopControlledMap();
  discard_prepared_map();
  const auto result =
      reinterpret_cast<std::uintptr_t (*)(void *, void *, void *, void *)>(game_cleanup_hook.original)(a, b, c, d);
  note_game_cleanup(false);

  return result;
}

void install_soldier_type_table(std::uintptr_t module) {
  standalone_soldiers = !overlay_cheat_present();
  const std::pair<std::uintptr_t, std::pair<void *, ui_detail::Hook *>> bindings[]{
      {0x16C8DB0, {reinterpret_cast<void *>(&after_soldier_world_change<soldier_world_create_hook>),
        &soldier_world_create_hook}},
      {0x16E39B0, {reinterpret_cast<void *>(&after_soldier_world_change<soldier_world_clear_hook>),
        &soldier_world_clear_hook}},
      {0x16D7A60, {reinterpret_cast<void *>(&after_soldier_world_change<soldier_data_load_hook>),
        &soldier_data_load_hook}},
      {0x169D100, {reinterpret_cast<void *>(&game_cleanup), &game_cleanup_hook}}};

  for (const auto &[rva, binding] : bindings)
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + rva), binding.first)) {
      *binding.second = *hook;
      if (ui_detail::enable_hook(*binding.second) != 0)
        *binding.second = {};
    }

  if (standalone_soldiers)
    install_soldier_visual_sites<first_extra_soldier_type>(module);
  else
    install_soldier_visual_sites<first_own_soldier_type>(module);
  install_soldier_attack_effects(module);
  sync_soldier_table();
  install_soldier_info(module);
}

void soldier_type_list(std::byte *output, std::byte *person) {
  reinterpret_cast<void (*)(std::byte *, std::byte *)>(soldier_type_list_hook.original)(output, person);
  if (!output || !person)
    return;

  const auto force = soldier_type_force(person);
  const auto mask = force ? force_soldier_types[force].load(std::memory_order_relaxed) : 0;
  if (!mask)
    return;

  sync_soldier_table();
  if (!soldier_table)
    return;

  for (unsigned type = first_extra_soldier_type; type < soldier_type_capacity; ++type) {
    if (!(mask & (1u << (type - 1))))
      continue;

    void *entry = read_native<void *>(soldier_table + type * sizeof(void *)).value_or(nullptr);
    if (!entry || static_cast<std::byte *>(entry)[0x15] == std::byte{})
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

std::optional<std::int64_t> invoke_soldier_type_service(Operation operation, std::uint64_t target,
    std::int64_t argument) {
  if (operation != Operation::SetForceSoldierTypes)
    return std::nullopt;

  if (target == 0) {
    for (auto &each : force_soldier_types)
      each.store(0, std::memory_order_relaxed);
    return 0;
  }

  if (target > max_force_id)
    return static_cast<int>(Status::InvalidApi);

  constexpr std::uint32_t allowed =
      ((1u << (soldier_type_capacity - 1)) - 1) & ~((1u << (first_extra_soldier_type - 1)) - 1);
  force_soldier_types[target].store(static_cast<std::uint32_t>(argument) & allowed, std::memory_order_relaxed);

  // 이미 신병종 부대가 있는 저장을 불러왔을 때도 이름이 보이도록 미리 채운다.
  if ((argument & allowed) || !soldier_settings().changes.empty())
    sync_soldier_table();
  return 0;
}
