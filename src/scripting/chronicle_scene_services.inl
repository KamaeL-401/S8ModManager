// PK 1.1.3 EventView takes an event number and a dialogue table. Queue the
// same game state as scene opcode 1700, with a close callback instead of
// suspending the logic thread inside a managed UI callback.
namespace {
constexpr unsigned scene_xl = 804;
constexpr unsigned first_scene_message = 5938, first_scene_key = 620224;
constexpr size_t max_scene_lines = 30, xl_header = 60, xl_stride = 78;
// 제어 행(질문·갈래)까지 센 행 상한. 대사 줄은 여전히 max_scene_lines 개(문구 번호 범위 때문).
constexpr size_t max_scene_rows = 48;

std::atomic<int> scene_last_choice{-1}; // 아래 scene_choice 훅이 적는 장면 안 질문의 답

struct ChronicleScenePlayback {
  std::vector<std::wstring> lines;
  std::byte *bank{};
  std::uint32_t original{}, published{};
  std::uint64_t epoch{};
  unsigned seen{};
  int owner{};
  std::uint32_t fade_result{};
  std::uint32_t *title_cell{}; // 빌린 사건의 제목 칸(아래 borrow_scene_title)
  std::uint32_t title_original{}, title_published{};
};

std::mutex scene_mutex;
std::shared_ptr<ChronicleScenePlayback> playing_scene;
std::byte *scene_storage{}, *scene_storage_bank{};

// 사건 1151~1200 은 원작이 따로 쓰는 번호대라(0x1B16A30 의 비트표 구간) EventView 에 그 번호를 주면 대사 열쇠가 0 으로
// 나와 글이 빈다(12-08 확인: 같은 장면을 1148 로 열면 글이 나옴). 그 칸의 장면은 우리 사건 1150 번을 빌려 열고,
// 열려 있는 동안만 1150 번 제목 칸을 원래 사건의 제목 글로 돌린다.
constexpr std::uint16_t last_scene_event = 1150;

std::uint32_t *scene_title_cell(std::uint16_t event) {
  auto *header = text_table_header();
  if (!header)
    return nullptr;

  const auto table_offset = read_native<std::uint32_t>(header + 0x10).value_or(0);
  const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
  const auto count = read_native<std::uint16_t>(header + 8).value_or(0);
  const std::size_t index = 0x3D72 + event; // chronicle_event_title_text
  if (!table_offset || stride < 4 || index >= count)
    return nullptr;

  return reinterpret_cast<std::uint32_t *>(header + table_offset + index * stride);
}

bool write_title_cell(std::uint32_t *cell, std::uint32_t value) {
  DWORD old = 0;
  if (!VirtualProtect(cell, sizeof(value), PAGE_READWRITE, &old))
    return false;

  *cell = value;
  VirtualProtect(cell, sizeof(value), old, &old);
  return true;
}

void restore_scene_title(ChronicleScenePlayback &scene) {
  if (scene.title_cell && *scene.title_cell == scene.title_published)
    write_title_cell(scene.title_cell, scene.title_original);
  scene.title_cell = nullptr;
}

std::byte *dialogue_bank() {
  auto *manager =
      read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + game_data_manager_rva)).value_or(nullptr);
  return manager ? read_native<std::byte *>(manager + 0x78).value_or(nullptr) : nullptr;
}

bool scene_bank_writable(std::byte *entry) {
  MEMORY_BASIC_INFORMATION info{};
  return VirtualQuery(entry, &info, sizeof(info)) && info.State == MEM_COMMIT &&
         (info.Protect == PAGE_READWRITE || info.Protect == PAGE_WRITECOPY);
}
} // namespace

const wchar_t *chronicle_scene_line(std::uint32_t key) {
  if (key < first_scene_key || key >= first_scene_key + max_scene_lines) {
    return nullptr;
  }

  std::lock_guard lock(scene_mutex);
  const auto index = key - first_scene_key;
  if (!playing_scene || index >= playing_scene->lines.size())
    return nullptr;

  playing_scene->seen |= 1u << index;
  thread_local std::wstring result;
  result = playing_scene->lines[index];

  return result.c_str();
}

std::atomic<std::uint64_t> chronicle_hold_epoch{0}; // 붙든 판의 번호, 0 이면 안 붙듦
void show_city_view(bool visible);

void finish_chronicle_scene(const std::shared_ptr<ChronicleScenePlayback> &scene) {
  bool read = false;
  {
    std::lock_guard lock(scene_mutex);
    if (scene != playing_scene)
      return;

    if (dialogue_bank() == scene->bank) {
      auto *entry = scene->bank + 4 + 8 * scene_xl;
      if (scene_bank_writable(entry))
        InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(entry), scene->original, scene->published);
    }

    read = scene->seen == (1u << scene->lines.size()) - 1;
    restore_scene_title(*scene);
    playing_scene.reset();
  }

  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || game_publication.epoch != scene->epoch)
      return;
    if (native_ui_publication.ready)
      native_ui_session.source = native_ui_publication;
  }

  const bool active = native_ui_active.exchange(true);
  // 값: 비트 0 = 줄을 다 읽음, 그 위 = 장면 안 질문의 답 + 1(0 이면 질문 없음). 답했으면 갈래 줄을 못 본 것은 읽음으로 친다.
  const int choice = scene_last_choice.exchange(-1, std::memory_order_acq_rel);
  dispatch_mod_event(Event::ChronicleSceneClosed, scene->owner,
      (read || choice >= 0 ? 1 : 0) | (choice >= 0 ? (choice + 1) << 1 : 0));
  log_trait(L"[ChronicleScene] close continuation returned");

  // EventView 는 닫힐 때 화면을 검게 덮은 채로 둔다. 각본이 바로 다음 장면을 이었으면 그대로 두고(사이에 빈 하늘이
  // 비치지 않게), 일람·결과창으로 넘어갔거나 끝났을 때만 원작 호출자처럼 밝힌다.
  bool chained = false;
  {
    std::lock_guard lock(scene_mutex);
    chained = playing_scene != nullptr;
  }

  if (!chained) {
    // 일람·결과창 뒤가 빈 하늘이 되지 않게, 밝히기 전에 도시 화면을 되살린다. 다음 장면이 열릴 때 다시 끈다.
    if (chronicle_hold_epoch.load())
      show_city_view(true);
    reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();
  }

  if (!active && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false);
}

// 대사 줄들로 XL 행을 만들어 칸 804 의 표 자리를 바꿔 넣고 playing_scene 으로 둔다. 0 이면 성공.
std::int64_t publish_scene_rows(const std::shared_ptr<ChronicleScenePlayback> &scene, std::uint64_t argument,
                                const void *data, size_t bytes) {
  auto *raw = scene.get();
  using Row = std::array<std::uint16_t, xl_stride / 2>;
  Row blank{};
  blank[9] = blank[10] = UINT16_MAX;
  for (int i = 12; i <= 20; i += 2) blank[i] = UINT16_MAX;
  for (int i = 26; i <= 36; i += 2) blank[i] = UINT16_MAX;

  std::vector<Row> rows{blank};
  auto place = static_cast<std::uint16_t>(argument); // 장면 바꿈(10) 뒤로는 새 장소
  auto branch_place = place; // 갈래가 갈리기 전 장소: 둘째 갈래와 합류는 여기서 다시 시작한다
  rows.front()[11] = 1;
  rows.front()[12] = 0;
  rows.front()[13] = 6;
  rows.front()[15] = 2;
  rows.front()[16] = static_cast<std::uint16_t>(argument >> 16);

  const auto *words = static_cast<const std::uint16_t *>(data);
  for (size_t at = 0, count = bytes / 2; at < count;) {
    if (count - at < 6 || rows.size() > max_scene_rows)
      return static_cast<int>(Status::InvalidApi);

    const auto *line = words + at;
    const auto length = line[5], side = line[2];

    // 제어 행: 말하는 쪽 0, [3] = 제어(25 글 지정 두 단추 질문 · 1 단추 글 · 19 첫째 답 갈래 · 20 둘째 답 갈래 · 24 합류).
    // 원본 XL 2 의 5~13행과 같다. 질문 바로 뒤 두 행이 단추 글이다(0x1B83DA0). 27 은 기본 질문이라 글이 원본 것으로 바뀌어 안 쓴다.
    // Stock XL 29 row 10 has no cast, speaker or control, only a message.
    const bool narration = side == 0 && line[3] == 0 && !line[0] && !line[1] && line[4] == UINT16_MAX;
    if (side == 0 && !narration) {
      const auto command = line[3];
      const bool question = command == 25 || command == 1;
      if ((command != 25 && command != 1 && command != 19 && command != 20 && command != 24 && command != 8 &&
          command != 9 &&
           command != 10) || (question != (length != 0)) || (command == 10 && (!line[4] || line[4] > 65)) ||
          length > 150 || count - at - 6 < length || (question && raw->lines.size() == max_scene_lines))
        return static_cast<int>(Status::InvalidApi);

      if (command == 10)
        place = line[4];
      else if (command == 19)
        branch_place = place;
      else if (command == 20 || command == 24)
        place = branch_place;
      Row row = blank;
      row[0] = place;
      row[1] = line[0];
      row[2] = 2;
      row[5] = line[1];
      row[6] = 2;

      if (command != 1) {
        row[11] = command;
        row[12] = 0;
      }

      if (question) {
        row[9] = static_cast<std::uint16_t>(first_scene_message + raw->lines.size());
        std::wstring literal;

        for (size_t i = 0; i < length; ++i) {
          const wchar_t c = line[6+i];
          if (!c) return static_cast<int>(Status::InvalidApi);

          if (c == L'%') literal.push_back(c);
          literal.push_back(c);
        }

        raw->lines.push_back(std::move(literal));
      }

      rows.push_back(row);
      at += 6 + length;
      continue;
    }

    if (raw->lines.size() == max_scene_lines)
      return static_cast<int>(Status::InvalidApi);

    const auto valid_actor = [](unsigned id) { return (id >= 1 && id <= 5199) || id == 9051; };
    // PK XL 21:7, 38:1. Side 2 has a single actor in the middle slot, flag zero.
    const bool solo_center = side == 2 && !line[0] && !line[1] && valid_actor(line[3]) && line[4] == UINT16_MAX;
    if ((!narration && !solo_center && ((side != 1 && side != 3) || !valid_actor(line[3]) ||
         line[3] != line[side == 1 ? 0 : 1] || (line[0] && !valid_actor(line[0])) ||
         (line[1] && !valid_actor(line[1])))) || !length || length > 150 || count - at - 6 < length)
      return static_cast<int>(Status::InvalidApi);

    Row row = blank;
    row[0] = place;
    row[1] = line[0];
    row[2] = line[0] ? 2 : 0;
    row[5] = line[1];
    row[6] = line[1] ? 2 : 0;
    if (solo_center) row[3] = line[3];
    row[7] = side;
    row[8] = line[3];
    row[9] = static_cast<std::uint16_t>(first_scene_message + raw->lines.size());
    row[10] = line[4];
    row[21] = line[3];
    row[22] = line[side == 1 ? 1 : 0];
    rows.push_back(row);

    std::wstring literal;
    for (size_t i = 0; i < length; ++i) {
      const wchar_t c = line[6+i];
      if (!c) return static_cast<int>(Status::InvalidApi);

      if (c == L'%') literal.push_back(c); // EventView copies the result through a format function.
      literal.push_back(c);
    }

    raw->lines.push_back(std::move(literal));
    at += 6 + length;
  }

  rows.push_back(blank);
  rows.back()[11] = 7;
  auto *state_manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  if (!state_manager || reinterpret_cast<bool (*)()>(native_ui_module + 0x1C67F90)())
    return static_cast<int>(Status::InvalidBinding);

  {
    std::lock_guard lock(scene_mutex);
    auto *bank = dialogue_bank();
    if (playing_scene || !bank || read_native<unsigned>(bank) != scene_count)
      return static_cast<int>(Status::InvalidBinding);

    auto *entry = bank + 4 + 8 * scene_xl;
    const auto record = read_native<std::array<unsigned,2>>(entry);
    if (!record || (*record)[1] != xl_header || !scene_bank_writable(entry))
      return static_cast<int>(Status::InvalidBinding);

    const auto header = read_native<std::array<std::byte,xl_header>>(bank + (*record)[0]);
    if (!header || std::memcmp(header->data(), "XL\x13\0\0\0\x26\0\0\0\x4e\0", 12) != 0)
      return static_cast<int>(Status::InvalidBinding);

    if (scene_storage_bank != bank || !scene_storage) {
      scene_storage = soldier_type_text_storage(bank, xl_header + xl_stride * (max_scene_rows + 2));
      scene_storage_bank = bank;
    }

    if (!scene_storage) return static_cast<int>(Status::InvalidBinding);

    std::memcpy(scene_storage, header->data(), xl_header);
    native_field<std::uint16_t>(scene_storage, 4) = static_cast<std::uint16_t>(xl_header + xl_stride * rows.size());
    native_field<std::uint16_t>(scene_storage, 8) = static_cast<std::uint16_t>(rows.size());
    std::memcpy(scene_storage + xl_header, rows.data(), xl_stride * rows.size());
    raw->original = (*record)[0];
    raw->bank = bank;
    raw->published =
        static_cast<std::uint32_t>(reinterpret_cast<uintptr_t>(scene_storage) - reinterpret_cast<uintptr_t>(bank));

    // The native XL reader follows the offset and reads its internal header.
    // Keep the stock directory length so external archive scanners skip this transient table.
    if (InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(entry), raw->published, raw->original)
        != raw->original)
      return static_cast<int>(Status::InvalidBinding);

    playing_scene = scene;
  }

  return 0;
}

std::int64_t play_chronicle_scene(std::uint64_t owner, std::uint64_t argument, const void *data, size_t bytes) {
  if (!owner || owner > INT_MAX || (argument >> 32) >= mod_chronicle_slots || !data || !bytes || bytes % 2)
    return static_cast<int>(Status::InvalidApi);
  if ((script_callback_event != Event::ChronicleEventRun && script_callback_event != Event::Resume &&
       script_callback_event != Event::ChronicleSceneClosed) || !native_ui_session.frames.empty() ||
      !native_ui_active.load() || !tavern_dialog_hook.original)
    return static_cast<int>(Status::InvalidBinding);

  auto scene = std::make_shared<ChronicleScenePlayback>();
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return static_cast<int>(Status::InvalidBinding);
    scene->epoch = game_publication.epoch;
  }

  scene->owner = static_cast<int>(owner);
  scene_last_choice.store(-1, std::memory_order_release);
  if (const auto status = publish_scene_rows(scene, argument, data, bytes))
    return status;

  auto *state_manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  struct ViewRequest {
    std::uint16_t event, pad;
    std::uint32_t xl, mode, reserved;
    void *context;
    std::uint32_t first, second;
  } request{
    static_cast<std::uint16_t>(chronicle_slots::event(argument >> 32)), 0, scene_xl, 3, 0, nullptr, 0, 1
  };

  if (request.event > last_scene_event) {
    auto *own = scene_title_cell(request.event), *borrowed = scene_title_cell(last_scene_event);
    if (own && borrowed) {
      std::lock_guard lock(scene_mutex);
      scene->title_original = *borrowed;
      scene->title_published = *own;
      if (write_title_cell(borrowed, *own))
        scene->title_cell = borrowed;
    }

    request.event = last_scene_event;
  }

  static_assert(sizeof(std::function<void()>) == 0x40 && offsetof(ViewRequest, context) == 0x10);
  auto open = [scene, request]() mutable {
    {
      std::lock_guard lock(scene_mutex);
      if (scene != playing_scene) {
        restore_scene_title(*scene);
        return;
      }
    }

    // 도시 화면은 검게 덮인 뒤에 끈다. 먼저 끄면 덮이는 동안 빈 하늘이 보인다.
    if (chronicle_hold_epoch.load())
      show_city_view(false);
    std::function<void()> closed = [scene] { finish_chronicle_scene(scene); };
    using QueueView = void (*)(void *, void *, ViewRequest *, std::function<void()> *);
    auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
    reinterpret_cast<QueueView>(native_ui_module + 0x669200)(manager, nullptr, &request, &closed);
  };

  // 원작 사건 실행 함수(0x1B966C0)는 장면을 열기 전에 화면을 0.2초 동안 검게 덮는다(0x127430). EventView 는 그 안에서
  // 배경과 인물을 읽고 한꺼번에 밝힌다. 덮지 않고 열면 글이 먼저 나오고 인물은 2~3초 뒤에야 뜬다.
  // 0x127430 은 논리 스레드를 멈춰 기다리므로, 어둡게 하기와 기다림 상태 예약(0x127690)만 따로 부른다.
  constexpr unsigned fade_ms = 200;
  auto *fade = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0xF740)();
  const auto fade_state = fade ? native_field<std::uint32_t>(fade, 8) : 4u;
  if (fade_state == 4 || fade_state <= 1) {
    open();
    return 0;
  }

  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1D0F360)(fade);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1D0F2D0)(fade);
  auto *screen = native_field<std::byte *>(fade, 0);
  auto *level = reinterpret_cast<std::uint32_t *>(screen + 0x1C0);
  reinterpret_cast<void (*)(void *, unsigned, std::uint32_t *)>(native_ui_module + 0x1629440)(screen, fade_ms, level);

  native_field<std::uint32_t>(fade, 8) = *level == 0 ? 1 : 0;
  struct WaitRequest {
    std::uint32_t ms, pad;
    std::uint32_t *result;
    std::uint32_t mode, pad2;
  } wait{fade_ms, 0, &scene->fade_result, 0, 0};

  std::function<void()> faded = open;
  using QueueWait = void (*)(void *, const char *, WaitRequest *, std::function<void()> *);
  reinterpret_cast<QueueWait>(native_ui_module + 0x127690)(
      state_manager, reinterpret_cast<const char *>(native_ui_module + 0x25C3AD0), &wait, &faded);

  return 0;
}

// 원작 사건 대화(명령 1700 의 본체 0x1B42700)로 우리 대사를 띄우고 끝날 때까지 기다린다. 게임 작업(관리자 +0x48)
// 안에서만 부른다(PlayerReady). 사건 번호는 제목 띠를 정한다: 0x1B42700 은 [0x2E9C960]+0x2C 가 0 이 아니면 그것을,
// 아니면 [0x2EA65B8]+0x1620 을 읽으므로 그 자리를 잠시 바꾼다. argument 는 연의전 장면과 같게 하위 16비트 배경,
// 그 위 16비트 음악이다. 원작 실행기(0x1B966C0)처럼 0.2초 어둡게 덮고 도시 화면을 끈 뒤 띄우고, 끝나면 되돌려 밝힌다.
// 장면 해석기(0x1B84B10~0x1B87894) 안 질문(0x17D8A00)의 마지막 답. play_event_talk_waiting 이 장면 전에 -1 로 비우고
// 끝나면 돌려준다(0 첫째, 1 둘째). quiet_talk 처럼 인자 열 개를 그대로 넘기는 통과 훅이다.
ui_detail::Hook scene_choice_hook{};

std::uint64_t scene_choice(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d, std::uint64_t e,
    std::uint64_t f,
                           std::uint64_t g, std::uint64_t h, std::uint64_t i, std::uint64_t j) {
  using Call = std::uint64_t (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
      std::uint64_t,
                                 std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
  const auto back = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  const auto result = reinterpret_cast<Call>(scene_choice_hook.original)(a, b, c, d, e, f, g, h, i, j);
  if (back >= native_ui_module + 0x1B84B10 && back < native_ui_module + 0x1B87894)
    scene_last_choice.store(static_cast<int>(result), std::memory_order_release);

  return result;
}

void *recent_exchange_state();
void request_exchange_portraits();

// 결과: 질문이 있었으면 고른 단추 번호 + 1(1 첫째, 2 둘째), 없거나 고르지 않았으면 0, 실패는 음수.
// argument 비트 32(이어 둠): 끝나고 도시 화면·곡·밝기를 되돌리지 않는다. 비트 33(이어 받음): 앞 호출이 이어 둔 화면에서
// 시작하므로 어둡게 덮지 않는다. 원작 장면 36 처럼 대사 → 단기접전 → 대사 동안 사건 배경이 내려가지 않게 한다
// (원작 실행기도 사건이 다 끝날 때 한 번만 도시를 되살린다, 0x1B9717C).
// 이어 두는 동안의 상태: 처음 호출이 기억한 곡, 그대로 둔 우리 대화 표와 사건 번호 칸(승부가 그 사건 배경을 읽게).
static int held_song = -1;
static std::shared_ptr<ChronicleScenePlayback> held_scene;
static std::uint16_t *held_slot = nullptr;
static std::uint16_t held_slot_saved = 0;

// 원작 실행기(0x1B966C0)는 사건 시작 때 종류 0x35 화면 배치(사건 배경, 크기 0x1B0, 감싸기 0x162A680)를 만들어
// 사건 내내 두고(0x1B96ABB~0x1B96B1D) 끝날 때 걷는다(0x1B96F7C~0x1B96FE2). 장면 명령의 배경 바꾸기(0x1B845AF)는
// 같은 종류 배치에 묶음 0x35·배경 번호를 요청해 건다. 대사 화면은 장면기 +0x108 에 놓인 층에 장면 그림을 건다.
static void *held_layer = nullptr;
static void **held_layer_slot = nullptr;
static void *held_layer_saved = nullptr;

static void open_scene_layer() {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (held_layer || !root || native_field<std::uint8_t>(root, 0x1ED59F))
    return;

  auto *owner = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x14ED0)();
  auto *factory = owner ? native_field<void *>(owner, 0x118) : nullptr;
  if (!factory)
    return;

  struct { std::uint32_t kind, pad; void *extra; } request{0x35, 0, nullptr};
  using Make = void *(*)(void *, std::uint32_t, void *);
  auto *object = reinterpret_cast<Make>((*reinterpret_cast<void ***>(factory))[0x28 / 8])(factory, 0x1B0, &request);
  if (!object)
    return;

  object = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x162A680)(object);
  auto **vt = *reinterpret_cast<void ***>(object);
  reinterpret_cast<void (*)(void *, std::uint64_t)>(vt[0x30 / 8])(object, 0);
  reinterpret_cast<void (*)(void *)>(vt[0x48 / 8])(object);
  held_layer = object;

  // 실행기는 이 층을 자기 기록(장면기 +0xE0)의 +0x28, 곧 장면기 +0x108 에 둔다. 원작 승부 확인창 때 이 칸은
  // 채워져 있었고 우리는 비어 있었다(12-08 덤프 비교). 대사 화면이 여기 놓인 층에 장면 그림을 건다고 보고 넣는다.
  if (auto *machine = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2EA65B8), 0)) {
    held_layer_slot = &native_field<void *>(machine, 0x108);
    held_layer_saved = *held_layer_slot;
    *held_layer_slot = object;
  }
}

static void close_scene_layer() {
  auto *object = held_layer;
  if (!object)
    return;

  held_layer = nullptr;
  if (held_layer_slot && *held_layer_slot == object)
    *held_layer_slot = held_layer_saved;
  held_layer_slot = nullptr;
  auto **vt = *reinterpret_cast<void ***>(object);
  reinterpret_cast<void (*)(void *, std::uint64_t)>(vt[0x108 / 8])(object, 0);

  auto *list = reinterpret_cast<void *(*)()>(native_ui_module + 0xF410)();
  if (reinterpret_cast<int (*)(void *, void *)>(native_ui_module + 0x1EC1F90)(list, object))
    reinterpret_cast<void (*)(void *)>(vt[0x50 / 8])(object);
  auto *screen = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E99C98), 0);
  reinterpret_cast<void (*)(void *, void *)>(vt[0x38 / 8])(object,
      screen ? native_field<void *>(screen, 0x190) : nullptr);
  reinterpret_cast<void (*)(void *, std::uint64_t)>(vt[0])(object, 1);
}

struct SceneTitleOverride {
  std::uint32_t *cell{};
  std::uint32_t original{}, published{};

  void restore() {
    if (cell && *cell == published)
      write_title_cell(cell, original);
    cell = nullptr;
  }
};

SceneTitleOverride held_title{};

void release_held_scene() {
  if (held_scene) {
    std::lock_guard lock(scene_mutex);
    if (held_scene == playing_scene) {
      auto *entry = held_scene->bank + 4 + 8 * scene_xl;
      if (dialogue_bank() == held_scene->bank && scene_bank_writable(entry))
        InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(entry), held_scene->original,
          held_scene->published);
      playing_scene.reset();
    }

    held_scene.reset();
  }

  if (held_slot)
    *held_slot = held_slot_saved;
  held_slot = nullptr;
  held_title.restore();
}

// 사건 화면의 제목 띠 글을 바꾼다. 자료 맨 앞에 [0xFFFF, 글자 수, 글자…] 가 있으면 그 글을 제목으로 쓴다
// (대사 줄의 첫 칸은 장수 번호라 0xFFFF 일 수 없다). 장면 동안만 그 사건의 제목 칸을 우리 글로 돌린다.
// 글자 자리를 못 얻으면 원래 제목으로 띄운다.
std::unordered_map<std::wstring, std::uint32_t> scene_title_offsets;
std::byte *scene_title_table{};

std::uint32_t scene_title_offset(const std::wstring &title) {
  auto *header = text_table_header();
  const auto table_offset = header ? read_native<std::uint32_t>(header + 0x10).value_or(0) : 0;
  if (!table_offset)
    return 0;

  auto *table = header + table_offset;
  if (table != scene_title_table) {
    scene_title_table = table;
    scene_title_offsets.clear();
  }

  if (const auto found = scene_title_offsets.find(title); found != scene_title_offsets.end())
    return found->second;

  const auto size = (title.size() + 1) * sizeof(wchar_t);
  auto *storage = soldier_type_text_storage(table, size);
  if (!storage)
    return 0;

  std::memcpy(storage, title.c_str(), size);
  const auto offset =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(storage) - reinterpret_cast<std::uintptr_t>(table));
  scene_title_offsets.emplace(title, offset);

  return offset;
}


std::int64_t play_event_talk_waiting_rows(std::uint16_t event, std::uint64_t argument, const void *data, size_t bytes);

std::int64_t play_event_talk_waiting(std::uint16_t event, std::uint64_t argument, const void *data, size_t bytes) {
  const auto *words = static_cast<const std::uint16_t *>(data);
  if (!words || bytes < 4 || words[0] != 0xFFFF)
    return play_event_talk_waiting_rows(event, argument, data, bytes);

  const std::size_t length = words[1];
  if (!length || length > 40 || bytes / 2 < 2 + length)
    return static_cast<int>(Status::InvalidApi);

  const std::wstring text(reinterpret_cast<const wchar_t *>(words + 2), length);
  held_title.restore(); // 앞 장면이 붙든 제목부터 돌려놓아야 아래 원래 값이 맞다
  SceneTitleOverride title{};
  if (auto *cell = scene_title_cell(event)) {
    const auto original = *cell;
    if (const auto offset = scene_title_offset(text); offset && write_title_cell(cell, offset))
      title = {cell, original, offset};
    else
      log_trait(L"사건 장면: 제목 글자 자리를 얻지 못해 원래 제목으로 띄움");
  }

  const auto result = play_event_talk_waiting_rows(event, argument, words + 2 + length, bytes - (2 + length) * 2);
  if ((argument >> 32) & 1) { // keep: 이어 받는 호출이나 release_held_scene 이 되돌린다
    if (title.cell)
      held_title = title;
  } else {
    title.restore();
  }

  return result;
}

std::int64_t play_event_talk_waiting_rows(std::uint16_t event, std::uint64_t argument, const void *data, size_t bytes) {
  const bool keep = (argument >> 32) & 1, continued = (argument >> 33) & 1;
  // 앞 호출이 이어 둔 표가 있으면 먼저 내려 놓는다(새 줄을 같은 자리에 싣는다). 사건 번호 칸은 아래에서 다시 쓴다.
  std::uint16_t chained_saved = held_slot_saved;
  const bool chained = continued && held_slot;
  release_held_scene();
  if (!event || !data || !bytes || bytes % 2 || !tavern_dialog_hook.original)
    return static_cast<int>(Status::InvalidApi);

  auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  if (!manager || !native_field<void *>(manager, 0x48)) {
    log_trait(L"사건 장면: 게임 작업 밖이라 띄우지 않음");
    return static_cast<int>(Status::InvalidBinding);
  }

  auto scene = std::make_shared<ChronicleScenePlayback>();
  if (const auto status = publish_scene_rows(scene, argument & 0xFFFFFFFF, data, bytes)) {
    wchar_t text[160];
    swprintf_s(text, L"사건 장면: 행 자료가 맞지 않아 띄우지 않음(상태 %lld, 바이트 %zu, 인자 %llx)",
        static_cast<long long>(status), bytes,
               static_cast<unsigned long long>(argument));
    log_trait(text);

    return status;
  }

  auto *context = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E9C960), 0);
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2EA65B8), 0);

  const auto restore = [&scene] {
    std::lock_guard lock(scene_mutex);
    if (scene != playing_scene)
      return;

    auto *entry = scene->bank + 4 + 8 * scene_xl;
    if (dialogue_bank() == scene->bank && scene_bank_writable(entry))
      InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(entry), scene->original, scene->published);
    playing_scene.reset();
  };

  std::uint16_t *slot =
      context && native_field<std::uint16_t>(context, 0x2C) ? reinterpret_cast<std::uint16_t *>(context + 0x2C)
                        : root ? reinterpret_cast<std::uint16_t *>(root + 0x1620) : nullptr;
  if (!slot) {
    restore();
    return static_cast<int>(Status::InvalidBinding);
  }

  const auto saved = chained ? chained_saved : *slot;
  *slot = event;

  // 사건 화면은 자기 곡(결혼 22 등)으로 바꾸고 되돌리지 않는다. 원작 실행기처럼 틀던 곡을 기억했다가 다시 건다.
  // 원작 실행기(0x1B966C0)처럼 요청 곡 칸(+0x10)을 기억했다가 저장 위치에서 이어 튼다.
  auto *sound = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E99738), 0);
  const int song = continued ? held_song : sound ? native_field<int>(sound + 0x50, 0x10) : -1;
  held_song = song;

  // 교류 화면이면 원작 교류 대화 상태처럼 들어갈 때 초상을 내보내고(0x185E9E0) 나올 때 되살린다(0x185E780).
  // 둘 다 **(상태+0x18) 만 쓴다. 그러지 않으면 장면 뒤 상대 초상이 비어 있었다(12-06 시험).
  void *exchange = continued ? nullptr : recent_exchange_state();
  if (exchange)
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x185E9E0)(exchange);
  scene_last_choice.store(-1, std::memory_order_release);

  {
    const DispatchYield yield;
    // 아래 작은 알림(능력치 상승·임무실적 등)이 남아 있으면 대사를 가린다. 0x1D11760 은 남은 알림이 다 지나갈 때까지 기다린다.
    if (!continued)
      reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1D11760)(nullptr, nullptr);

    // 원작 실행기 순서: 어둡게 덮고(0x1B96846) 배경 층을 만든 뒤(0x1B96ABB) 도시를 숨긴다(0x1B96BA7).
    if (!continued)
      reinterpret_cast<void (*)(unsigned, unsigned)>(native_ui_module + 0x127430)(200, 0);
    if (keep && !continued)
      open_scene_layer();
    if (!continued)
      show_city_view(false);
    reinterpret_cast<void (*)(unsigned)>(native_ui_module + 0x1B42700)(scene_xl);
  }

  if (keep) {
    // 표와 사건 번호를 그대로 둔다. 다음 이어 받는 호출이나 scene_duel(0) 이 되돌린다.
    held_scene = scene;
    held_slot = slot;
    held_slot_saved = saved;
    const int choice = scene_last_choice.load(std::memory_order_acquire);

    return choice >= 0 ? choice + 1 : 0;
  }

  *slot = saved;
  restore();
  close_scene_layer();
  held_song = -1;
  show_city_view(true);
  if (sound && song >= 0 && song < 35)
    // (채널, 곡, 이어 틀기, 밝아짐 ms, 잦아듦 ms, 같은 곡이면 그대로, 변형)
    reinterpret_cast<int (*)(void *, int, int, float, float, int, std::uint8_t)>(native_ui_module + 0x15678C0)(
        sound + 0x50, song, 1, 1000.0f, 500.0f, 0, 0);
  reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();

  if (exchange) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x185E780)(exchange);
    request_exchange_portraits(); // 교류 갱신(exchange_promise.inl)이 다음 틀부터 초상을 되살린다
  }

  const int choice = scene_last_choice.load(std::memory_order_acquire);
  return choice >= 0 ? choice + 1 : 0;
}

// 연의전 화면(CEventCommandState, 걸음 함수 0x17D4030)은 「실행」 뒤 단계 4 에서 자기가 화면 더미 맨 위가 되자마자
// 목록을 다시 만들고 창을 되살린다(단계 5). 원작 사건은 실행 함수 안에서 장면이 다 끝나므로 문제가 없지만, 모드
// 각본은 장면·일람을 하나씩 화면 차례에 넣어서 그 사이마다 연의전 화면이 맨 위가 된다. 그 틈에 넘어가면 다음 장면
// 위로 「연의전」 제목이 뜨고 화면 정리가 꼬인다(2026-11-28 시험). 그래서 각본이 끝날 때까지 단계 4 를 붙든다.
ui_detail::Hook chronicle_command_hook{};

// 원작 장면 실행기(0x1B966C0)는 사건 앞에서 도시 화면을 감추고(0x1808E40(view, 0), 0x1B96BA7) 끝에서
// view->vt[0x20]() 뒤 다시 켠다(0x1B9717C). 장면 창만 직접 띄우면 도시가 꺼진 채 남아 안개만 보인다.
// 끈 도시 화면 객체. 원작 실행기처럼 끌 때 잡아 두고 그걸로 되살린다([rsp+28], 0x1B9717C).
static void *hidden_city_view = nullptr;

void show_city_view(bool visible) {
  auto *manager = *reinterpret_cast<void **>(native_ui_module + 0x35100B8);
  if (!manager)
    return;

  // 끄면 0x1808E40 이 객체를 관리자 +0 에서 +8 로 옮겨 둔다. 그런데 사이에 단기접전(0x1BB7910)이 지나가면
  // +8 이 다른 값으로 바뀌어, 거기서 꺼낸 객체로 되살리다 꺼졌다(12-08, XINPUT1_4+105E93).
  auto *view = native_field<void *>(manager, 0);
  if (view && visible)
    return; // 끈 적이 없다

  if (!view && visible)
    view = hidden_city_view ? hidden_city_view : native_field<void *>(manager, 8);
  if (!view)
    return;

  hidden_city_view = visible ? nullptr : view;
  if (visible)
    (*reinterpret_cast<void (***)(void *)>(view))[4](view);
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1808E40)(view, visible);
}

std::int64_t hold_chronicle_screen(std::uint64_t slot, std::int64_t held) {
  if (slot >= mod_chronicle_slots)
    return static_cast<int>(Status::InvalidApi);

  std::uint64_t epoch = 0;
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return static_cast<int>(Status::InvalidBinding);
    if (held)
      epoch = game_publication.epoch;
  }

  // 붙들 때는 도시 화면을 그대로 둔다. 장면이 열릴 때 검게 덮인 뒤에 끈다(play_chronicle_scene).
  if (!held && chronicle_hold_epoch.load())
    show_city_view(true);
  chronicle_hold_epoch.store(epoch);
  return 0;
}

std::uint64_t chronicle_command_step(void *state) {
  if (const auto held = chronicle_hold_epoch.load(); held && native_field<int>(state, 0x478) == 4) {
    std::lock_guard lock(native_ui_mutex);
    if (game_publication.ready && game_publication.epoch == held)
      return 0;
    chronicle_hold_epoch.store(0); // 판이 바뀌었다
  }

  return reinterpret_cast<std::uint64_t (*)(void *)>(chronicle_command_hook.original)(state);
}

// 원작 장면 실행기는 장면 명령이 쌓은 결과 줄(0x64DD30 → 장면기 +0x2050)을 장면 끝에 0x681510 으로 띄운다
// (0x1B96E9D). 요청은 [u16 사건 번호, +8 결과 줄 목록]이고 상태가 목록을 복사해 간다(0x5B3390).
std::int64_t show_chronicle_result_window(std::uint64_t owner, std::uint64_t slot, const void *data, size_t bytes) {
  if (!owner || owner > INT_MAX || slot >= mod_chronicle_slots || !data || !bytes || bytes % 2)
    return static_cast<int>(Status::InvalidApi);
  if ((script_callback_event != Event::ChronicleEventRun && script_callback_event != Event::Resume &&
       script_callback_event != Event::ChronicleSceneClosed) || !native_ui_session.frames.empty() ||
      !native_ui_active.load())
    return static_cast<int>(Status::InvalidBinding);

  std::vector<chronicle_preview::Row> rows;
  const auto *words = static_cast<const wchar_t *>(data);

  for (size_t at = 0, count = bytes / 2; at < count;) {
    size_t length = 0;
    while (at + length < count && words[at + length]) ++length;
    if (!length || length > 279 || at + length == count || rows.size() == 16)
      return static_cast<int>(Status::InvalidApi);

    std::memcpy(rows.emplace_back().text, words + at, length * sizeof(wchar_t));
    at += length + 1;
  }

  std::uint64_t epoch = 0;
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return static_cast<int>(Status::InvalidBinding);
    epoch = game_publication.epoch;
  }

  auto *state_manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
  if (!state_manager || reinterpret_cast<bool (*)()>(native_ui_module + 0x1C67F90)())
    return static_cast<int>(Status::InvalidBinding);

  struct ResultRequest {
    std::uint16_t event;
    chronicle_preview::Rows rows;
  } request{
    static_cast<std::uint16_t>(chronicle_slots::event(slot)),
            {rows.data(), rows.data() + rows.size(), rows.data() + rows.size()}
  };

  static_assert(offsetof(ResultRequest, rows) == 8);
  std::function<void()> closed = [owner = static_cast<int>(owner), epoch] {
    {
      std::lock_guard lock(native_ui_mutex);
      if (!game_publication.ready || game_publication.epoch != epoch)
        return;
      if (native_ui_publication.ready)
        native_ui_session.source = native_ui_publication;
    }

    const bool active = native_ui_active.exchange(true);
    dispatch_mod_event(Event::ChronicleSceneClosed, owner, 1);
    if (!active && native_ui_session.frames.empty() && !council_room_active())
      native_ui_active.store(false);
  };

  using QueueResult = void (*)(void *, void *, ResultRequest *, std::function<void()> *);
  reinterpret_cast<QueueResult>(native_ui_module + 0x681510)(state_manager, nullptr, &request, &closed);
  return 0;
}

// 원본 교류 대련·토론. 0x1856A00(주인공, 상대, 토론 여부)이 거절 검사·승부 장면·기다리기·행동력 차감(대련 명령 0x55,
// 토론 0x50)을 모두 한다. 첫 인자는 반드시 주인공([뿌리+0xE0])이어야 한다. 승패는 주인공 기록 칸(뿌리 +0x5C88 대련
// 횟수, +0x5C8A 대련 승리, +0x5C8C 토론 횟수, +0x5C8E 토론 승리)을 앞뒤로 견주어 읽는다.
// 0x1856A00 안의 수락 판정(0x1856DCA~0x185722B)을 부작용 없이 옮긴 것. 난수가 없어 같은 상태면 원본과 같은 답이다.
// 원본 약속 기록(0x16C4790, 종류 2)으로 수락하는 갈래는 기록의 유효 검사 호출 형식을 몰라 뺐다. 그 경우만 거절로 볼 수 있다.
bool practice_accepts(void *me, void *you, bool debate) {
  const auto office = [](void *officer) -> std::uint8_t {
    auto *status = native_field<std::byte *>(officer, 0x10);
    return status ? native_field<std::uint8_t>(status, 8) : 0;
  };

  if ((you != practice_forced_rival.load(std::memory_order_acquire) &&
       reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x179DC10)(you) != 1))
    return false;

  const auto relation =
      reinterpret_cast<std::uint8_t (*)(void *, void *, int)>(native_ui_module + 0x17B6AA0)(me, you, 0);
  if (relation == 1 || relation == 2)
    return true;

  const auto kind = native_field<std::uint8_t>(you, 0xA4);
  if ((!debate && kind == 2) || (debate && kind == 1))
    return false;

  void *force = native_field<void *>(me, 0x18);
  const auto rank = office(me);
  if ((rank == 1 || rank == 2 || rank == 3 || rank == 8) && force && force == native_field<void *>(you, 0x18) &&
      reinterpret_cast<std::uint8_t (*)(void *, void *)>(native_ui_module + 0x173E1E0)(me, you) == 0)
    return true;
  if (kind == 5)
    return true;

  auto *config = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x685840)();
  if (!config)
    return true;

  const int gap = native_field<int>(config, 0x21F8), weak = native_field<int>(config, 0x21FC);
  const auto stat = [kind](void *officer) -> int {
    const int a = native_field<std::uint16_t>(officer, 0x104), b = native_field<std::uint16_t>(officer, 0x106);
    switch (kind) {
    case 1: return b;
    case 2: return a;
    case 3: return a > b ? a : b;
    case 4: return native_field<std::uint16_t>(officer, 0x108);
    default: return 0;
    }
  };

  if (kind == 6)
    return !(native_field<std::uint16_t>(me, 0x104) < weak && native_field<std::uint16_t>(me, 0x106) < weak);

  return stat(you) - stat(me) <= gap;
}

// 원작 장면 명령 800(단기접전, 처리 0x1BB7910)을 그대로 부른다. 「무예의 여인·승」(장면 36)이 대사 도중
// `800, 9051(주인공), 4022(현희), 이김 블록, 짐 블록, 무승부 블록, 0` 으로 승부를 열고 끝날 때까지 기다린 뒤,
// 장면기([0x2EA65B8]) +0xE0+0xC 에 다음 블록 번호를 쓴다. 우리는 그 칸을 잠시 빌려 승패만 읽고 되돌린다.
// 게임 작업(관리자 +0x48)이 없으면 처리 함수가 아무것도 안 하므로 먼저 본다. 장면기가 없으면 처리 함수가
// 빈 주소에 쓰므로 부르지 않는다. 결과 1 이김, 2 짐, 3 무승부, 못 열면 10 작업 없음, 11 장면기 없음, 12 안 열림.
// (음수는 관리 쪽이 오류 상태로 읽어 예외를 던지므로 쓰지 않는다.)
thread_local unsigned prepared_assassin{}, prepared_voice_group{};

std::int64_t scene_duel(std::int64_t target) {
  // target 0: 이어 둔 사건 화면을 닫는다(뒤 대사 없이 끝날 때). 도시를 되살리고 밝힌다.
  if (target == 0) {
    release_held_scene();
    close_scene_layer();
    held_song = -1;
    show_city_view(true);
    reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();

    return 0;
  }

  if (target < 0 || target >= 0x1450)
    return static_cast<std::int64_t>(Status::InvalidApi);

  auto *manager = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0xF0B0)();
  if (!manager || !native_field<void *>(manager, 0x48))
    return 10;

  auto *machine = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2EA65B8), 0);
  if (!machine)
    return 11;

  auto &next = native_field<std::int32_t>(machine, 0xEC);
  const auto saved = next;
  next = -1;
  std::int32_t operands[8]{800, 9051, static_cast<std::int32_t>(target), 2, 3, 4, 0, 0};

  {
    const DispatchYield yield;
    if (target == prepared_assassin) assassin_dialog_group.store(prepared_voice_group);
    reinterpret_cast<void (*)(std::int32_t *)>(native_ui_module + 0x1BB7910)(operands);
    if (target == prepared_assassin) assassin_dialog_group.store(0);
  }

  close_scene_layer(); // 뒤 대사는 자기 배경을 그린다
  const auto block = next;
  next = saved;

  return block == 2 ? 1 : block == 3 ? 2 : block == 4 ? 3 : 12;
}

// 병사의 공용 이름은 그대로 두고 사건 동안만 빈 글자 칸을 성으로 가리킨다.
std::int64_t set_scene_assassin(std::uint64_t id, bool active, std::uint64_t hero) {
  static thread_local struct {
    std::byte *person;
    std::byte *header;
    std::uint32_t *slot;
    std::uint32_t text;
    std::uint16_t surname, given;
    std::uint8_t voices[3];
    std::uint64_t epoch;
  } saved{};

  if (id < 5001 || id >= 5200) return 0;

  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  auto *person = root ? native_field<std::byte *>(root, 0x21BDF0 + id * 8) : nullptr;
  std::lock_guard lock(native_ui_mutex);
  if (!active) {
    if (!saved.person || prepared_assassin != id) return 0;

    prepared_assassin = prepared_voice_group = 0;
    if (saved.slot && saved.epoch == game_publication.epoch &&
        saved.header == native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C64390), 0))
      *saved.slot = saved.text;
    if (person == saved.person && saved.epoch == game_publication.epoch) {
      native_field<std::uint16_t>(person, 0x28) = saved.surname;
      native_field<std::uint16_t>(person, 0x2A) = saved.given;
      for (int i = 0; i < 3; ++i) native_field<std::uint8_t>(person, 0x68 + i * 4) = saved.voices[i];
    }

    saved = {};
    return 1;
  }

  auto *role = person ? native_field<std::byte *>(person, 0x10) : nullptr;
  if (saved.person || !role || native_field<std::uint8_t>(role, 8) != 14) return 0;
  if (hero >= 0x1450 || hero == id) return 0;

  auto *player = hero ? native_field<std::byte *>(root, 0x21BDF0 + hero * 8) : nullptr;
  if (hero && !player) return 0;

  // 나이별 세 말투 중 어느 것도 주인공과 공유하지 않는 일반 남성 말투를 쓴다.
  constexpr unsigned groups[] = {145, 146, 148, 149};
  std::uint8_t voice_id = 7;
  while (player && (native_field<std::uint8_t>(player, 0x68) == voice_id ||
                    native_field<std::uint8_t>(player, 0x6C) == voice_id ||
                    native_field<std::uint8_t>(player, 0x70) == voice_id)) ++voice_id;
  saved.surname = native_field<std::uint16_t>(person, 0x28);
  saved.given = native_field<std::uint16_t>(person, 0x2A);

  if (id == 5017) {
    auto *header = text_table_header();
    if (!header) return 0;

    auto *table = header + native_field<std::uint32_t>(header, 0x10);
    const auto count = native_field<std::uint16_t>(header, 8);
    const auto stride = native_field<std::uint16_t>(header, 0xA);

    // 통합치트와 함께 쓸 때 목록을 옮기지 못해도 원본의 빈 자 칸을 일시적으로 빌릴 수 있다.
    // 이름은 병종과 같은 방식으로 이 표에서 닿는 별도 공간에 둔다.
    if (stride < sizeof(std::uint32_t)) return 0;

    std::uint32_t *slot = nullptr;
    std::uint16_t alias = 0;

    // 사건용 인물의 자 칸 중 빈 칸만 빌린다. 5017의 칸부터 확인한다.
    for (int i = 0; i < 199; ++i) {
      alias = static_cast<std::uint16_t>(8001 + (16 + i) % 199);
      if (alias >= count) continue;

      auto *entry = reinterpret_cast<std::uint32_t *>(table + alias * stride);
      if ((!*entry || read_native<wchar_t>(table + *entry).value_or(1) == 0) &&
          scene_bank_writable(reinterpret_cast<std::byte *>(entry))) {
        slot = entry;
        break;
      }
    }

    if (!slot) {
      log_trait(L"자객 이름 준비 실패: 사건용 인물의 빈 자 칸이 없습니다.");
      return 0;
    }

    static std::byte *last_table{}, *label{};
    constexpr wchar_t name[] = L"자객";
    if (table != last_table || !label) {
      label = soldier_type_text_storage(table, sizeof(name));
      if (!label) return 0;

      last_table = table;
      std::memcpy(label, name, sizeof(name));
    }

    saved.header = header;
    saved.slot = slot;
    saved.text = *slot;
    *slot = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(label) - reinterpret_cast<std::uintptr_t>(table));
    log_trait(header == relocated_text_header ? L"자객 이름 준비: 이전한 글자 표" : L"자객 이름 준비: 원본 글자 표");

    native_field<std::uint16_t>(person, 0x28) = alias;
    native_field<std::uint16_t>(person, 0x2A) = 0;
  }

  saved.person = person;
  prepared_assassin = static_cast<unsigned>(id);
  prepared_voice_group = player ? groups[voice_id - 7] : 0;
  saved.epoch = game_publication.epoch;

  for (int i = 0; i < 3; ++i) {
    auto &voice = native_field<std::uint8_t>(person, 0x68 + i * 4);
    saved.voices[i] = voice;
    voice = voice_id;
  }

  return 1;
}

std::int64_t start_practice(std::int64_t target, std::int64_t argument) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!root || target <= 0 || target >= 0x1450)
    return static_cast<std::int64_t>(Status::InvalidApi);

  void *me = native_field<void *>(root, 0xE0);
  void *you = native_field<void *>(root, 0x21BDF0 + static_cast<std::size_t>(target) * 8);
  if (!me || !you || me == you)
    return static_cast<std::int64_t>(Status::InvalidBinding);

  const bool debate = (argument & 1) != 0;
  if (argument & 4) {
    practice_forced_rival.store((argument & 16) != 0 ? you : nullptr, std::memory_order_release);
    const bool accepts = practice_accepts(me, you, debate);
    practice_forced_rival.store(nullptr, std::memory_order_release);

    return accepts ? 1 : 3;
  }

  if (argument & 2)
    return reinterpret_cast<int (*)(void *, int, void *, void *)>(native_ui_module + 0x1796470)(me,
      debate ? 0x50 : 0x55,
                                                                                                    nullptr, nullptr);

  const std::size_t count_at = debate ? 0x5C8C : 0x5C88;
  const auto count = native_field<std::uint16_t>(root, count_at),
      wins = native_field<std::uint16_t>(root, count_at + 2);

  // +8: 조용한 대결(practice_quiet.inl). 원본 대사·보상·행동력 차감을 건너뛰고 승패 기록 칸도 되돌린다.
  const bool quiet = (argument & 8) != 0;
  // +16: 원본이 거절하는 신분(현자 등)도 받아 준다.
  practice_forced_rival.store((argument & 16) != 0 ? you : nullptr, std::memory_order_release);
  practice_quiet.store(quiet, std::memory_order_release);

  // 원본 대련 상태 진입(0x18621B0)처럼 승부 전에 초상 관리자(0x350A4B8)의 왼쪽 주인공 초상을 내보낸다
  // (0x168CA70(관리자, 0, 1, 0, 1)). 시설(주점·둔영)에서 열면 그 초상이 승부 장면 위에 남았다(12-12).
  // 끝나면 교류 들어옴(0x1865BC0)처럼 (0, 0) 으로 들인다. 상태 +0x10: 2 숨음.
  using PortraitMove = void (*)(void *, int, int, int, int);
  auto *portraits = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x350A4B8), 0);
  const bool portrait_shown = portraits && native_field<int>(portraits, 0x10) != 2;

  {
    const DispatchYield yield;
    if (portrait_shown)
      reinterpret_cast<PortraitMove>(native_ui_module + 0x168CA70)(portraits, 0, 1, 0, 1);
    reinterpret_cast<void (*)(void *, void *, bool)>(native_ui_module + 0x1856A00)(me, you, debate);
    if (portrait_shown)
      reinterpret_cast<PortraitMove>(native_ui_module + 0x168CA70)(portraits, 0, 0, 0, 1);
  }

  practice_quiet.store(false, std::memory_order_release);
  practice_forced_rival.store(nullptr, std::memory_order_release);
  const auto after_count = native_field<std::uint16_t>(root, count_at);
  const auto after_wins = native_field<std::uint16_t>(root, count_at + 2);

  if (quiet) {
    native_field<std::uint16_t>(root, count_at) = count;
    native_field<std::uint16_t>(root, count_at + 2) = wins;
  }

  if (after_count == count)
    return 3;

  return after_wins != wins ? 1 : 2;
}
