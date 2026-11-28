// PK 1.1.3 EventView takes an event number and a dialogue table. Queue the
// same game state as scene opcode 1700, with a close callback instead of
// suspending the logic thread inside a managed UI callback.
namespace {
constexpr unsigned scene_xl = 804;
constexpr unsigned first_scene_message = 5938, first_scene_key = 620224;
constexpr size_t max_scene_lines = 10, xl_header = 60, xl_stride = 78;

struct ChronicleScenePlayback {
  std::vector<std::wstring> lines;
  std::byte *bank{};
  std::uint32_t original{}, published{};
  std::uint64_t epoch{};
  unsigned seen{};
  int owner{};
};

std::mutex scene_mutex;
std::shared_ptr<ChronicleScenePlayback> playing_scene;
std::byte *scene_storage{}, *scene_storage_bank{};

std::byte *dialogue_bank() {
  auto *manager = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + game_data_manager_rva)).value_or(nullptr);
  return manager ? read_native<std::byte *>(manager + 0x78).value_or(nullptr) : nullptr;
}

bool scene_bank_writable(std::byte *entry) {
  MEMORY_BASIC_INFORMATION info{};
  return VirtualQuery(entry, &info, sizeof(info)) && info.State == MEM_COMMIT &&
         (info.Protect == PAGE_READWRITE || info.Protect == PAGE_WRITECOPY);
}
} // namespace

const wchar_t *chronicle_scene_line(std::uint32_t key) {
  if (key < first_scene_key || key >= first_scene_key + max_scene_lines)
    return nullptr;
  std::lock_guard lock(scene_mutex);
  const auto index = key - first_scene_key;
  if (!playing_scene || index >= playing_scene->lines.size())
    return nullptr;
  playing_scene->seen |= 1u << index;
  thread_local std::wstring result;
  result = playing_scene->lines[index];
  return result.c_str();
}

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
    playing_scene.reset();
  }
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || game_publication.epoch != scene->epoch)
      return;
    if (native_ui_publication.ready)
      native_ui_session.source = native_ui_publication;
  }
  // Original script callers lift EventView's full-screen fade when it closes.
  // An independently queued scene must release it before displaying its successor.
  auto *fade = reinterpret_cast<void *(*)()>(native_ui_module + 0xF740)();
  const int before = native_field<int>(fade, 8);
  reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)();
  wchar_t trace[120]{};
  swprintf_s(trace, L"[ChronicleScene] owner=%d lines=%u fade=%d->%d", scene->owner, scene->seen, before, native_field<int>(fade, 8));
  log_trait(trace);
  const bool active = native_ui_active.exchange(true);
  dispatch_mod_event(Event::ChronicleSceneClosed, scene->owner, read ? 1 : 0);
  log_trait(L"[ChronicleScene] close continuation returned");
  if (!active && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false);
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
  using Row = std::array<std::uint16_t, xl_stride / 2>;
  Row blank{};
  blank[9] = blank[10] = UINT16_MAX;
  for (int i = 12; i <= 20; i += 2) blank[i] = UINT16_MAX;
  for (int i = 26; i <= 36; i += 2) blank[i] = UINT16_MAX;
  std::vector<Row> rows{blank};
  rows.front()[11] = 1; rows.front()[12] = 0;
  rows.front()[13] = 6; rows.front()[15] = 2; rows.front()[16] = static_cast<std::uint16_t>(argument >> 16);
  const auto *words = static_cast<const std::uint16_t *>(data);
  for (size_t at = 0, count = bytes / 2; at < count;) {
    if (count - at < 6 || scene->lines.size() == max_scene_lines)
      return static_cast<int>(Status::InvalidApi);
    const auto *line = words + at;
    const auto length = line[5], side = line[2];
    const auto valid_actor = [](unsigned id) { return (id >= 1 && id <= 5199) || id == 9051; };
    if (!valid_actor(line[0]) || !valid_actor(line[1]) || (side != 1 && side != 3) ||
        line[3] != line[side == 1 ? 0 : 1] || !length || length > 150 || count - at - 6 < length)
      return static_cast<int>(Status::InvalidApi);
    Row row = blank;
    row[0] = static_cast<std::uint16_t>(argument);
    row[1] = line[0]; row[2] = 2; row[5] = line[1]; row[6] = 2;
    row[7] = side; row[8] = line[3]; row[9] = static_cast<std::uint16_t>(first_scene_message + scene->lines.size());
    row[10] = line[4]; row[21] = line[3]; row[22] = line[side == 1 ? 1 : 0];
    rows.push_back(row);
    std::wstring literal;
    for (size_t i = 0; i < length; ++i) {
      const wchar_t c = line[6+i];
      if (!c) return static_cast<int>(Status::InvalidApi);
      if (c == L'%') literal.push_back(c); // EventView copies the result through a format function.
      literal.push_back(c);
    }
    scene->lines.push_back(std::move(literal));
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
      scene_storage = soldier_type_text_storage(bank, xl_header + xl_stride * (max_scene_lines + 2));
      scene_storage_bank = bank;
    }
    if (!scene_storage) return static_cast<int>(Status::InvalidBinding);
    std::memcpy(scene_storage, header->data(), xl_header);
    native_field<std::uint16_t>(scene_storage, 4) = static_cast<std::uint16_t>(xl_header + xl_stride * rows.size());
    native_field<std::uint16_t>(scene_storage, 8) = static_cast<std::uint16_t>(rows.size());
    std::memcpy(scene_storage + xl_header, rows.data(), xl_stride * rows.size());
    scene->original = (*record)[0]; scene->bank = bank;
    scene->published = static_cast<std::uint32_t>(reinterpret_cast<uintptr_t>(scene_storage) - reinterpret_cast<uintptr_t>(bank));
    // The native XL reader follows the offset and reads its internal header.
    // Keep the stock directory length so external archive scanners skip this transient table.
    if (InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(entry), scene->published, scene->original) != scene->original)
      return static_cast<int>(Status::InvalidBinding);
    playing_scene = scene;
  }
  struct ViewRequest {
    std::uint16_t event, pad;
    std::uint32_t xl, mode, reserved;
    void *context;
    std::uint32_t first, second;
  } request{static_cast<std::uint16_t>(mod_chronicle_first_event + (argument >> 32)), 0, scene_xl, 3, 0, nullptr, 0, 1};
  std::function<void()> closed = [scene] { finish_chronicle_scene(scene); };
  static_assert(sizeof(closed) == 0x40 && offsetof(ViewRequest, context) == 0x10);
  using QueueView = void (*)(void *, void *, ViewRequest *, std::function<void()> *);
  reinterpret_cast<QueueView>(native_ui_module + 0x669200)(state_manager, nullptr, &request, &closed);
  return 0;
}

// 연의전 화면(CEventCommandState, 걸음 함수 0x17D4030)은 「실행」 뒤 단계 4 에서 자기가 화면 더미 맨 위가 되자마자
// 목록을 다시 만들고 창을 되살린다(단계 5). 원작 사건은 실행 함수 안에서 장면이 다 끝나므로 문제가 없지만, 모드
// 각본은 장면·일람을 하나씩 화면 차례에 넣어서 그 사이마다 연의전 화면이 맨 위가 된다. 그 틈에 넘어가면 다음 장면
// 위로 「연의전」 제목이 뜨고 화면 정리가 꼬인다(2026-11-28 시험). 그래서 각본이 끝날 때까지 단계 4 를 붙든다.
ui_detail::Hook chronicle_command_hook{};
std::atomic<std::uint64_t> chronicle_hold_epoch{0}; // 붙든 판의 번호, 0 이면 안 붙듦

// 원작 장면 실행기(0x1B966C0)는 사건 앞에서 도시 화면을 감추고(0x1808E40(view, 0), 0x1B96BA7) 끝에서
// view->vt[0x20]() 뒤 다시 켠다(0x1B9717C). 장면 창만 직접 띄우면 도시가 꺼진 채 남아 안개만 보인다.
void show_city_view(bool visible) {
  auto *manager = *reinterpret_cast<void **>(native_ui_module + 0x35100B8);
  if (!manager)
    return;
  // 끄면 0x1808E40 이 객체를 관리자 +0 에서 +8 로 옮겨 둔다. 되살릴 때는 거기서 꺼낸다.
  auto *view = native_field<void *>(manager, 0);
  if (!view && visible)
    view = native_field<void *>(manager, 8);
  if (!view)
    return;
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
  if (held || chronicle_hold_epoch.load())
    show_city_view(!held);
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
  } request{static_cast<std::uint16_t>(mod_chronicle_first_event + slot),
            {rows.data(), rows.data() + rows.size(), rows.data() + rows.size()}};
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
