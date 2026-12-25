// Scene backgrounds. Mods pick the background a talk or a scripted scene shows,
// through BackgroundRequested.
//
// Talk: 0x185E6C0 int (officer *place, uint8 alternate) returns the talk background;
// it is hooked. Installed apart from the other hooks: another background mod may
// already patch it, and that must not stop the rest of the manager.
//
// Scene: the scene bundle sits at [game data manager + 0x78]. Its getter 0x17DAD60
// must NOT be hooked: it is a leaf the game calls as if it kept every other register,
// and a detour broke all text lookups (talk lines, loading-screen biographies).
// Instead the tables are rewritten in place on game-thread moments (month change,
// council entry), as the original season-background mod did.
ui_detail::Hook talk_background_hook{};
thread_local int background_answer = 0;
thread_local int background_picture_answer = 0;

constexpr std::uintptr_t background_count_rva = 0x35007C4;
constexpr std::uintptr_t game_data_manager_rva = 0x2EA65B8;
constexpr std::uintptr_t game_root_rva = 0x2E98BC8;
constexpr std::uint32_t scene_count = 0x435;

template <class T> std::optional<T> read_native(const void *address) {
  T value{};
  SIZE_T copied = 0;
  if (!address || !s8::platform::windows::read_self(address, &value, sizeof(value), &copied) ||
      copied != sizeof(value))
    return std::nullopt;

  return value;
}

int background_count() {
  const auto count = read_native<std::uint32_t>(reinterpret_cast<void *>(native_ui_module + background_count_rva));
  return count && *count > 0 && *count < 0x1000 ? static_cast<int>(*count) : 0;
}

// EventBG lookups use a cache slot on the UI thread and name hashes on the
// archive worker. Keep the two requested backgrounds tied to both identifiers.
struct EventBackgroundTrace {
  int id;
  std::atomic<int> slot{-1};
  std::atomic<std::uint32_t> archive_key{0};
};

EventBackgroundTrace event_background_trace[]{{73}, {77}};
thread_local int event_background_io = 0;
thread_local int event_background_layer = 0;

EventBackgroundTrace *background_trace_for_slot(int slot) {
  if (slot < 0)
    return nullptr;
  for (auto &trace : event_background_trace)
    if (trace.slot == slot)
      return &trace;
  return nullptr;
}

template <class... Args> void trace_event_background(const wchar_t *format, Args... args) {
  static std::mutex mutex;
  wchar_t line[256]{};
  swprintf_s(line, format, args...);
  std::lock_guard lock(mutex);
  log_background(line);
}

using BackgroundSlotLookup = int (*)(void *, int, int, std::uint8_t);
BackgroundSlotLookup background_slot_original{};

int trace_background_slot(void *table, int group, int id, std::uint8_t flags) {
  const int result = background_slot_original(table, group, id, flags);
  if (group == 0x33)
    for (auto &trace : event_background_trace)
      if (trace.id == id) {
        trace.slot = result;
        trace_event_background(L"trace id=%d stage=slot_lookup result=%d", id, result);
        break;
      }

  return result;
}

using BackgroundArchiveQueue = int (*)(void *, void *, int, int, std::uint32_t, std::uint32_t, std::uint8_t);
BackgroundArchiveQueue background_archive_queue_original{};

int trace_background_archive_queue(void *manager, void *source, int group, int slot, std::uint32_t layout_key,
                                   std::uint32_t archive_key, std::uint8_t flags) {
  auto *trace = group == 0x33 ? background_trace_for_slot(slot) : nullptr;
  if (trace) {
    trace->archive_key = archive_key;
    trace_event_background(L"trace id=%d stage=archive_request slot=%d layout_key=%08X archive_key=%08X",
                           trace->id, slot, layout_key, archive_key);
  }

  const int result = background_archive_queue_original(manager, source, group, slot, layout_key, archive_key, flags);
  if (trace)
    trace_event_background(L"trace id=%d stage=archive_queued result=%d", trace->id, result);
  return result;
}

using BackgroundArchiveWork = bool (*)(const std::byte *);
BackgroundArchiveWork background_archive_work_original{};

bool trace_background_archive_work(const std::byte *job) {
  const auto key = *reinterpret_cast<const std::uint32_t *>(job + 0x3C);
  for (const auto &trace : event_background_trace)
    if (key != 0 && key == trace.archive_key) {
      const auto previous = std::exchange(event_background_io, trace.id);
      const bool result = background_archive_work_original(job);
      event_background_io = previous;
      trace_event_background(L"trace id=%d stage=archive_worker_result archive_key=%08X result=%d job_state=%d",
                             trace.id, key, result, *reinterpret_cast<const int *>(job + 0x50));

      return result;
    }

  return background_archive_work_original(job);
}

using BackgroundArchiveLoad = bool (*)(void *, void *, std::uint32_t, std::uint8_t, std::uint8_t,
                                      void *, std::uint8_t, int, std::uint8_t, std::uint32_t);
BackgroundArchiveLoad background_archive_load_original{};

bool trace_background_archive_load(void *archive, void *job, std::uint32_t entry_key, std::uint8_t option1,
                                   std::uint8_t option2, void *options, std::uint8_t option3, int mode,
                                   std::uint8_t option4, std::uint32_t name_key) {
  const bool result = background_archive_load_original(archive, job, entry_key, option1, option2, options,
                                                       option3, mode, option4, name_key);
  if (event_background_io)
    trace_event_background(L"trace id=%d stage=archive_load archive_key=%08X entry_key=%08X result=%d",
                           event_background_io, name_key, entry_key, result);
  return result;
}

using BackgroundFileLookup = void *(*)(void *, void *, std::uint32_t);
BackgroundFileLookup background_file_lookup_original{};

void *trace_background_file_lookup(void *archive, void *options, std::uint32_t index) {
  const auto result = background_file_lookup_original(archive, options, index);
  if (event_background_io)
    trace_event_background(L"trace id=%d stage=archive_lookup archive_index=%08X result=%p",
                           event_background_io, index, result);
  return result;
}

using BackgroundReadFile = decltype(&ReadFile);
BackgroundReadFile background_read_file_original{};

BOOL WINAPI trace_background_read_file(HANDLE file, LPVOID buffer, DWORD bytes, LPDWORD copied, LPOVERLAPPED pending) {
  const auto result = background_read_file_original(file, buffer, bytes, copied, pending);
  if (event_background_io) {
    const auto error = GetLastError();
    trace_event_background(L"trace id=%d stage=file_read requested=%lu read=%lu result=%d win32=%lu overlapped=%d",
                           event_background_io, bytes, result && copied ? *copied : 0UL, result,
                           result ? 0UL : error, pending != nullptr);
    SetLastError(error);
  }

  return result;
}

using BackgroundCachePublish = bool (*)(void *, void *, int, int, void *, void *, void *, std::uint8_t, std::uint8_t);
BackgroundCachePublish background_cache_original{};

bool trace_background_cache(void *manager, void *arg2, int group, int slot, void *data, void *secondary,
                            void *loaded, std::uint8_t flags, std::uint8_t mode) {
  const bool result = background_cache_original(manager, arg2, group, slot, data, secondary, loaded, flags, mode);
  if (const auto *trace = group == 0x33 ? background_trace_for_slot(slot) : nullptr) {
    const auto *entries = *reinterpret_cast<void ***>(static_cast<std::byte *>(manager) + 8);
    const auto *entry = static_cast<const std::byte *>(entries[slot]);
    const auto payload = entry ? *reinterpret_cast<void *const *>(entry + 8) : nullptr;
    trace_event_background(L"trace id=%d stage=cache_publish result=%d slot=%d input=%p entry=%p data=%p",
                           trace->id, result, slot, data, entry, payload);
  }

  return result;
}

using BackgroundUiRequest = bool (*)(const std::byte *);
BackgroundUiRequest background_ui_request_original{};

bool trace_background_ui_request(const std::byte *request) {
  const auto group = *reinterpret_cast<const int *>(request + 8);
  const auto id = *reinterpret_cast<const int *>(request + 12);
  if (group != 0x33 || (id != 73 && id != 77))
    return background_ui_request_original(request);

  const auto previous = std::exchange(event_background_layer, id);
  trace_event_background(L"trace id=%d stage=ui_request", id);
  const bool result = background_ui_request_original(request);
  event_background_layer = previous;
  trace_event_background(L"trace id=%d stage=ui_request_result result=%d", id, result);

  return result;
}

using BackgroundLayerCreate = void *(*)(void *, void *, const std::byte *, const char *, const char *, int);
BackgroundLayerCreate background_layer_original{};

void *trace_background_layer(void *arg1, void *arg2, const std::byte *entry, const char *name,
                             const char *override_name, int flags) {
  int id = event_background_layer;
  if (!id && name) {
    if (std::strcmp(name, "stl_event_bg_073") == 0)
      id = 73;
    else if (std::strcmp(name, "stl_event_bg_077") == 0)
      id = 77;
  }

  const auto payload = id && entry ? *reinterpret_cast<void *const *>(entry + 8) : nullptr;
  const auto result = background_layer_original(arg1, arg2, entry, name, override_name, flags);
  if (id)
    trace_event_background(L"trace id=%d stage=ui_layer_create name=%hs entry=%p data=%p result=%p",
                           id, name ? name : "", entry, payload, result);

  return result;
}

void install_event_background_trace() {
  auto install = []<class Function>(const wchar_t *name, void *target, Function detour, Function &original) {
    const auto hook = ui_detail::create_hook(target, reinterpret_cast<void *>(detour));
    if (!hook) {
      trace_event_background(L"trace hook=%ls create_error=%d", name, hook.error());
      return;
    }

    original = reinterpret_cast<Function>(hook->original);
    trace_event_background(L"trace hook=%ls enable_result=%d", name, ui_detail::enable_hook(*hook));
  };

  auto native = [&]<class Function>(const wchar_t *name, std::uintptr_t rva,
                                   const std::array<unsigned char, 8> &bytes, Function detour, Function &original) {
    auto *target = reinterpret_cast<void *>(native_ui_module + rva);
    if (read_native<std::array<unsigned char, 8>>(target) == bytes)
      install(name, target, detour, original);
    else
      trace_event_background(L"trace hook=%ls prologue_mismatch", name);
  };

  native(L"slot_lookup", 0x1EF4E70, {0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C},
         &trace_background_slot, background_slot_original);
  native(L"archive_queue", 0x1EEAA50, {0x48, 0x8B, 0xC4, 0x44, 0x89, 0x48, 0x20, 0x53},
         &trace_background_archive_queue, background_archive_queue_original);
  native(L"archive_worker", 0x17F90D0, {0x48, 0x8B, 0xC4, 0x57, 0x48, 0x83, 0xEC, 0x70},
         &trace_background_archive_work, background_archive_work_original);
  native(L"archive_load", 0xB170A0, {0x40, 0x55, 0x56, 0x57, 0x41, 0x56, 0x48, 0x83},
         &trace_background_archive_load, background_archive_load_original);
  native(L"archive_lookup", 0x1804E30, {0x4C, 0x8B, 0xDC, 0x57, 0x48, 0x83, 0xEC, 0x40},
         &trace_background_file_lookup, background_file_lookup_original);
  native(L"cache_publish", 0x1EE9EA0, {0x40, 0x53, 0x55, 0x57, 0x41, 0x56, 0x48, 0x81},
         &trace_background_cache, background_cache_original);
  native(L"ui_request", 0x1D10530, {0x48, 0x8B, 0xC4, 0x55, 0x41, 0x54, 0x41, 0x55},
         &trace_background_ui_request, background_ui_request_original);
  native(L"ui_layer_create", 0x1EEA300, {0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C},
         &trace_background_layer, background_layer_original);
  if (const auto target = read_native<void *>(reinterpret_cast<void *>(native_ui_module + 0x1FC2290));
      target && *target)
    install(L"ReadFile", *target, &trace_background_read_file, background_read_file_original);
}

// Season pictures, as SAN8R_SeasonBg's resswap: a background keeps its number, but
// its record in the EventBG list (IDOK, 0x48 bytes, list id 0x79991E79 at +0x10,
// record id at +0xC, picture key at +0x3C) is pointed at another picture's key. Both
// ids are the list's name hashes of the background number. Pictures above the
// background count exist only as root.rdb keys (from a mod's package), never as backgrounds.
constexpr std::uint32_t background_list_id = 0x79991E79;
constexpr std::uintptr_t background_record_rva = 0x35007A0;
constexpr std::uintptr_t resource_cache_rva = 0x2EA6838;
constexpr std::uintptr_t drop_cache_slot_rva = 0x1EEA630;

constexpr std::uint32_t background_record_id(std::uint32_t n) {
  return (n % 10) * 0x4DBF7801u + 0x37BEB9AEu + (n / 10 % 10) * 0x7E6103DFu;
}

constexpr std::uint32_t background_picture_key(std::uint32_t n) {
  return (n / 10) * 0xA98DAB55u + (n / 100) * 0x3589F84Au + n * 0x8D3AB181u + 0x648E2F5Fu;
}

static_assert(background_picture_key(73) == 0x4D2A7C7B && background_record_id(73) == 0x95A43CCA);

// scan: 0 not started, 1 running (worker thread), 2 done. fields belong to
// the worker until scan reads 2, then to the game thread.
struct BackgroundPictures {
  std::atomic<int> scan{0};
  std::unordered_map<std::uint32_t, std::vector<std::uint32_t *>> fields; // record id -> key fields
  std::array<std::uint32_t, 0x100> shown{};                               // background -> picture key (0 own)
} background_pictures;

// The list sits in private heap memory, so it is found by scanning, as the original
// mod does. Copies 8 MiB at a time and skips the copy buffer itself.
void scan_background_pictures_once() {
  auto &pictures = background_pictures;
  pictures.fields.clear();
  std::unordered_map<std::uint32_t, std::uint32_t> wanted; // record id -> background
  for (std::uint32_t n = 1; n < pictures.shown.size(); ++n)
    wanted.emplace(background_record_id(n), n);

  constexpr std::size_t chunk = 0x800000, record = 0x48, page_size = 0x1000;
  std::vector<std::byte> buffer(chunk + record);
  MEMORY_BASIC_INFORMATION own{};
  VirtualQuery(buffer.data(), &own, sizeof(own));

  const auto started = GetTickCount64();
  MEMORY_BASIC_INFORMATION page{};

  for (auto *at = reinterpret_cast<std::byte *>(0x10000); VirtualQuery(at, &page, sizeof(page)) && page.RegionSize;
       at = static_cast<std::byte *>(page.BaseAddress) + page.RegionSize) {
    const auto protect = page.Protect & 0xFF;
    if (page.State != MEM_COMMIT || page.Type != MEM_PRIVATE || (page.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
        !(protect == PAGE_READWRITE || protect == PAGE_WRITECOPY || protect == PAGE_EXECUTE_READWRITE) ||
        page.AllocationBase == own.AllocationBase)
      continue;

    auto *region = static_cast<std::byte *>(page.BaseAddress);
    // Only pages already in the working set are read. Reading the rest would fault in
    // the game's whole 1.7 GB heap, after which every VirtualQuery on it (other mods
    // check pointers that way) walks each page: measured 3-4x slower, frame drops.
    for (std::size_t chunk_offset = 0; chunk_offset < page.RegionSize; chunk_offset += chunk) {
      const auto chunk_length = std::min(page.RegionSize - chunk_offset, chunk);
      const auto pages = chunk_length / page_size;
      std::vector<PSAPI_WORKING_SET_EX_INFORMATION> residency(pages);
      for (std::size_t p = 0; p < pages; ++p)
        residency[p].VirtualAddress = region + chunk_offset + p * page_size;
      if (!QueryWorkingSetEx(GetCurrentProcess(), residency.data(),
                             static_cast<DWORD>(pages * sizeof(PSAPI_WORKING_SET_EX_INFORMATION))))
        continue;

      for (std::size_t first = 0; first < pages;) {
        if (!residency[first].VirtualAttributes.Valid) {
          ++first;
          continue;
        }

        std::size_t last = first;
        while (last < pages && residency[last].VirtualAttributes.Valid)
          ++last;
        auto *base = region + chunk_offset + first * page_size;
        const std::size_t offset = 0, length = (last - first) * page_size;
        first = last;

      SIZE_T copied = 0;
      if (length < record || !s8::platform::windows::read_self(base + offset, buffer.data(), length, &copied) ||
          copied != length)
        continue;

      for (std::size_t i = 0; i + record <= length; i += 4) {
        const auto *r = buffer.data() + i;
        std::uint32_t size, list;
        std::memcpy(&size, r + 8, 4);
        std::memcpy(&list, r + 0x10, 4);
        if (std::memcmp(r, "IDOK0000", 8) != 0 || size != record || list != background_list_id)
          continue;

        std::uint32_t id, key;
        std::memcpy(&id, r + 0xC, 4);
        std::memcpy(&key, r + 0x3C, 4);

        // As the original (FUN_18001da70): only a record still showing its own
        // picture. The scan also crosses the .NET heap, where copies or stray bytes
        // can look like records (one had key 2).
        const auto wanted_background = wanted.find(id);
        if (wanted_background != wanted.end() && key == background_picture_key(wanted_background->second))
          pictures.fields[id].push_back(reinterpret_cast<std::uint32_t *>(base + offset + i + 0x3C));
      }
      }
    }
  }

  std::size_t count = 0;
  for (const auto &[id, list] : pictures.fields)
    count += list.size();
  log_background(L"picture_scan records=" + std::to_wstring(count) + L" ms="
      + std::to_wstring(GetTickCount64() - started));
}

// The game loads the list on its title screen (all of it about 30 s after launch,
// measured), so the scan starts with the manager and repeats every 5 s until every
// game background has its record, giving up after five minutes.
void scan_background_pictures() {
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::minutes(5);
  for (;;) {
    scan_background_pictures_once();
    int missing = 0;
    for (std::uint32_t n = 1; n <= 65; ++n)
      missing += !background_pictures.fields.contains(background_record_id(n));
    if (!missing || std::chrono::steady_clock::now() >= deadline)
      break;

    std::this_thread::sleep_for(std::chrono::seconds(5));
  }

  background_pictures.scan.store(2, std::memory_order_release);
}

void start_background_picture_scan() {
  int idle = 0;
  if (background_pictures.scan.compare_exchange_strong(idle, 1))
    std::thread(scan_background_pictures).detach();
}

// Drops the background's loaded picture so its next use reads the new key, as the
// original's dropnow does. A slot the cache still marks in use is left alone.
void drop_background_cache(int background) {
  const auto *record = reinterpret_cast<const std::byte *>(native_ui_module + background_record_rva);
  const auto magic = read_native<std::uint32_t>(record);
  const auto first = read_native<std::int32_t>(record + 0x20), count = read_native<std::int32_t>(record + 0x24);
  const auto slot_start = read_native<std::int32_t>(record + 0x17C);
  if (magic != 0x33u || !first || !count || !slot_start || background < *first || background >= *first + *count)
    return;

  const auto slot = static_cast<std::uint32_t>(background - *first + *slot_start);
  const auto cache = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + resource_cache_rva));
  if (!cache || !*cache)
    return;

  // Use table at [cache + 0x18]: +8 first slot, +0xC slot count, +0x10 int per slot.
  if (const auto use = read_native<std::byte *>(*cache + 0x18); use && *use) {
    const auto low = read_native<std::uint32_t>(*use + 8), length = read_native<std::uint32_t>(*use + 0xC);
    const auto entries = read_native<std::byte *>(*use + 0x10);
    if (low && length && entries && *entries && slot >= *low && slot - *low < *length &&
        read_native<std::int32_t>(*entries + (slot - *low) * 4).value_or(1) != 0) {
      log_background(L"picture_drop background=" + std::to_wstring(background) + L" status=in_use");
      return;
    }
  }

  // As the original's dropnow: only a loaded entry (its first word 0x33) is freed, and
  // dropfree frees it through the game. The slot is logged before and after, since an
  // old picture was once seen to stay after this call.
  const auto slots = read_native<std::byte *>(*cache + 8);
  auto *entry = slots && *slots ? *slots + static_cast<std::size_t>(slot) * 8 : nullptr;
  const auto before = entry ? read_native<std::byte *>(entry).value_or(nullptr) : nullptr;
  if (!before || read_native<std::uint32_t>(before) != 0x33u) {
    log_background(L"picture_drop background=" + std::to_wstring(background) + L" status=not_loaded");
    return;
  }

  reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + drop_cache_slot_rva)(*cache, slot);
  const auto after = read_native<std::byte *>(entry).value_or(nullptr);
  log_background(L"picture_drop background=" + std::to_wstring(background) + L" slot=" + std::to_wstring(slot) +
                 L" before=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(before)) +
                 L" after=" + std::to_wstring(reinterpret_cast<std::uintptr_t>(after)));
}

// Game thread. key 0 gives the background its own picture back. A key need not be a
// numbered picture's: the night pictures have keys of their own.
void show_background_key(int background, std::uint32_t key) {
  auto &pictures = background_pictures;
  if (background <= 0 || background >= static_cast<int>(pictures.shown.size()))
    return;

  if (key == background_picture_key(static_cast<std::uint32_t>(background)))
    key = 0;
  if (pictures.shown[background] == key)
    return;

  if (pictures.scan.load(std::memory_order_acquire) != 2) {
    start_background_picture_scan();
    return;
  }

  const auto found = pictures.fields.find(background_record_id(static_cast<std::uint32_t>(background)));
  // Pictures past 76 are only in root.rdb, not in the list, so the key is not checked
  // against the list (the original does not check it either).
  if (found == pictures.fields.end()) {
    log_background(L"picture background=" + std::to_wstring(background) + L" key=" + std::to_wstring(key) +
                   L" status=not_listed");
    return;
  }

  // Every field is checked again before the write (as FUN_18001d3d0 does): the whole
  // record must still be this background's, holding the key we last put there. A
  // moved .NET object at an old address fails it; the key itself is swapped with a
  // compare-exchange, so nothing changes between that check and the write.
  const auto record_id = background_record_id(static_cast<std::uint32_t>(background));
  const auto own = background_picture_key(static_cast<std::uint32_t>(background));
  const auto expected = pictures.shown[background] ? pictures.shown[background] : own;
  const auto wanted = key ? key : own;
  int written = 0, refused = 0;

  for (auto *field : found->second) {
    const auto *head = reinterpret_cast<const std::byte *>(field) - 0x3C;
    const auto record = read_native<std::array<std::byte, 0x48>>(head);
    std::uint32_t size = 0, id = 0, list = 0;
    if (record) {
      std::memcpy(&size, record->data() + 8, 4);
      std::memcpy(&id, record->data() + 0xC, 4);
      std::memcpy(&list, record->data() + 0x10, 4);
    }

    const bool same_record = record && std::memcmp(record->data(), "IDOK0000", 8) == 0 && size == 0x48 &&
                             id == record_id && list == background_list_id;
    if (same_record &&
        static_cast<std::uint32_t>(InterlockedCompareExchange(reinterpret_cast<volatile LONG *>(field),
                                                              static_cast<LONG>(wanted),
                                                              static_cast<LONG>(expected))) ==
            expected)
      ++written;
    else
      ++refused;
  }

  if (refused)
    log_background(L"picture background=" + std::to_wstring(background) + L" refused=" + std::to_wstring(refused) +
                   L" written=" + std::to_wstring(written));
  if (!written)
    return;

  pictures.shown[background] = key;
  drop_background_cache(background);
  log_background(L"picture background=" + std::to_wstring(background) + L" shows_key=" + std::to_wstring(key));
}

void show_background_picture(int background, int picture) {
  if (picture >= 0 && picture < static_cast<int>(background_pictures.shown.size()))
    show_background_key(background, picture ? background_picture_key(static_cast<std::uint32_t>(picture)) : 0);
}

// Never starts the application; only mods already running are asked.
bool background_mods_ready() {
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return false;
  }

  return application_ready;
}

// The city the player is in now, as SAN8R_SeasonBg reads it for its no-season cities:
// [player officer + 0x20] is the location, its +8 the city number (1..255). Not the
// officer's home city.
int player_location() {
  void *root = read_native<void *>(reinterpret_cast<void *>(native_ui_module + game_root_rva)).value_or(nullptr);
  auto *player = root ? read_native<std::byte *>(static_cast<std::byte *>(root) + 0xE0).value_or(nullptr) : nullptr;
  auto *place = player ? read_native<std::byte *>(player + 0x20).value_or(nullptr) : nullptr;
  const auto city = place ? read_native<std::uint16_t>(place + 8).value_or(0) : 0;

  return city >= 1 && city <= 0xFF ? city : 0;
}

bool city_facilities_at_night();

// 그림 번호 -> 밤 그림 키(0 없음). SetNightPicture 로 모드가 채운다. 키는 번호로 셈하지 않는다:
// 셈식은 두 자리까지만 맞아 100 번 이상은 게임 자원 키와 겹친다.
std::array<std::atomic<std::uint32_t>, 0x100> night_pictures{};

// owner: kind (0 talk, 1 scene, 2 picture) | alternate << 4 | month << 8 | background count << 16
// | player's location << 24; action: original | officer << 16.
int request_background(int kind, int original, std::uint16_t officer, bool alternate) {
  void *root = read_native<void *>(reinterpret_cast<void *>(native_ui_module + game_root_rva)).value_or(nullptr);
  const auto date = root ? read_native<std::uint32_t>(static_cast<std::byte *>(root) + 0x72D0).value_or(0) : 0;
  const int month = static_cast<int>((date >> 16) & 0xFF);
  const int limit = background_count();
  const auto previous = background_answer, previous_picture = background_picture_answer;
  background_answer = 0;
  background_picture_answer = 0;

  const bool dispatched = dispatch_mod_event(
      Event::BackgroundRequested,
      static_cast<int>(
        static_cast<std::uint32_t>(kind | (alternate ? 0x10 : 0) | (month << 8) | (std::min(limit, 0xFF) << 16)) |
                       static_cast<std::uint32_t>(player_location()) << 24),
      original | (static_cast<int>(officer) << 16));
  const auto answer = background_answer;
  auto picture = background_picture_answer;
  background_answer = previous;
  background_picture_answer = previous_picture;

  // kind 2 asks only for the picture of original itself.
  const int selected = kind == 2 ? original : answer ? answer : original;
  // 밤에는 보일 그림(모드가 고른 그림, 없으면 배경 자기 그림)의 밤 그림으로 바꾼다.
  if (const auto night = night_pictures[picture ? picture : selected & 0xFF].load();
      night && city_facilities_at_night())
    show_background_key(selected, night);
  else
    show_background_picture(selected, picture);
  if (kind == 0) {
    const std::array<int, 8> decision{officer, alternate, month, limit, original, answer, selected, dispatched};
    static thread_local std::array<int, 8> last_decision{};
    if (decision != last_decision) {
      last_decision = decision;
      wchar_t line[256]{};
      swprintf_s(line,
          L"talk officer=%u alternate=%d month=%d limit=%d original=%d override=%d selected=%d dispatch_ok=%d",
                 static_cast<unsigned>(officer), alternate, month, limit, original, answer, selected, dispatched);
      log_background(line);
    }
  }

  return selected;
}

void sweep_background_pictures_if_stale();

int talk_background(void *place, std::uint8_t alternate) {
  const auto original =
      reinterpret_cast<int (*)(void *, std::uint8_t)>(talk_background_hook.original)(place, alternate);
  if (!place || original <= 0 || !background_mods_ready())
    return original;

  sweep_background_pictures_if_stale();
  const auto officer = read_native<std::uint16_t>(static_cast<std::byte *>(place) + 8);
  if (!officer || *officer == 0)
    return original;

  return request_background(0, original, *officer, alternate != 0);
}

// Game thread. Asks every background for its picture (kind 2) and shows it under
// that background's own number, whenever the session, month or player's city differs
// from the last sweep: screens such as the talk menu (5) pick their background
// without asking, so their picture must already be in place.
std::uint64_t background_pictures_swept = 0;

void sweep_background_pictures_if_stale() {
  if (background_pictures.scan.load(std::memory_order_acquire) != 2) {
    start_background_picture_scan();
    return;
  }

  void *root = read_native<void *>(reinterpret_cast<void *>(native_ui_module + game_root_rva)).value_or(nullptr);
  auto *player = root ? read_native<std::byte *>(static_cast<std::byte *>(root) + 0xE0).value_or(nullptr) : nullptr;
  const auto officer = player ? read_native<std::uint16_t>(player + 8).value_or(0) : 0;
  const auto date = root ? read_native<std::uint32_t>(static_cast<std::byte *>(root) + 0x72D0).value_or(0) : 0;
  if (!officer)
    return;

  std::uint64_t epoch = 0;
  {
    std::lock_guard lock(native_ui_mutex);
    epoch = game_publication.epoch;
  }

  // 밤·낮이 바뀌어도 다시 묻는다: 밤 그림으로 바꾸거나 되돌린다.
  const std::uint64_t state = epoch << 17 | (city_facilities_at_night() ? 1ull << 16 : 0) |
                              ((date >> 16) & 0xFF) << 8 | static_cast<std::uint64_t>(player_location());
  if (state == background_pictures_swept)
    return;

  background_pictures_swept = state;
  const int count = std::min(background_count(), static_cast<int>(background_pictures.shown.size()) - 1);
  for (int background = 1; background <= count; ++background)
    request_background(2, background, officer, false);
}

// Field address -> game's value, for fields we changed. The bundle stays loaded for
// the whole process, so the addresses stay valid.
std::unordered_map<std::uintptr_t, std::uint16_t> scene_originals;

struct SceneTableHeader {
  char magic[3];
  std::uint8_t pad[5];
  std::uint16_t rows, row_size;
  std::uint32_t pad2;
  std::uint32_t data;
};

// The game session (publication epoch) the scene tables were last chosen for.
std::uint64_t scene_backgrounds_epoch = 0;

// Game thread only. Asks once per distinct background, then writes every row.
void refresh_scene_backgrounds() {
  if (!background_mods_ready())
    return;

  const auto manager =
      read_native<std::uintptr_t>(reinterpret_cast<void *>(native_ui_module + game_data_manager_rva));
  // A nonzero byte-order flag means big-endian values; this build has none.
  if (!manager || read_native<std::uint8_t>(reinterpret_cast<void *>(*manager + 0xA0)).value_or(1) != 0)
    return;

  auto *head = read_native<std::byte *>(reinterpret_cast<void *>(*manager + 0x78)).value_or(nullptr);
  if (!head || read_native<std::uint32_t>(head) != scene_count)
    return;

  MEMORY_BASIC_INFORMATION page{};
  if (!VirtualQuery(head, &page, sizeof(page)) || page.State != MEM_COMMIT ||
      !(page.Protect & (PAGE_READWRITE | PAGE_EXECUTE_READWRITE)))
    return;

  void *root = read_native<void *>(reinterpret_cast<void *>(native_ui_module + game_root_rva)).value_or(nullptr);
  void *player = root ? read_native<void *>(static_cast<std::byte *>(root) + 0xE0).value_or(nullptr) : nullptr;

  const std::uint16_t officer =
      player ? read_native<std::uint16_t>(static_cast<std::byte *>(player) + 8).value_or(std::uint16_t{})
             : std::uint16_t{};

  if (!officer)
    return;

  sweep_background_pictures_if_stale();
  // Marked only once the tables are reachable, so an early call is retried.
  {
    std::lock_guard lock(native_ui_mutex);
    scene_backgrounds_epoch = game_publication.epoch;
  }

  std::array<int, 0x100> answers{};
  for (std::uint32_t scene = 0; scene < scene_count; ++scene) {
    const auto entry = read_native<std::array<std::uint32_t, 2>>(head + 4 + scene * 8);
    if (!entry)
      return;

    auto *table = head + (*entry)[0];
    const auto header = read_native<SceneTableHeader>(table);
    if (!header || header->magic[0] != 'X' || header->magic[1] != 'L' || header->magic[2] != 0x13 ||
        header->rows == 0 || header->rows > 400 || header->row_size != 0x4E || header->data != 0x3C ||
        (*entry)[1] < header->data + static_cast<std::uint32_t>(header->rows) * header->row_size)
      continue;

    for (std::uint16_t row = 0; row < header->rows; ++row) {
      auto *field = reinterpret_cast<std::uint16_t *>(table + header->data +
                                                      static_cast<std::size_t>(row) * header->row_size);
      const auto key = reinterpret_cast<std::uintptr_t>(field);
      const auto found = scene_originals.find(key);
      const std::uint16_t original = found != scene_originals.end() ? found->second : *field;
      if (original == 0 || original >= answers.size())
        continue;

      if (!answers[original])
        answers[original] = request_background(1, original, officer, false);
      const auto chosen = static_cast<std::uint16_t>(answers[original]);
      if (*field != chosen)
        *field = chosen;
      if (chosen == original) {
        if (found != scene_originals.end())
          scene_originals.erase(found);
      } else if (found == scene_originals.end()) {
        scene_originals.emplace(key, original);
      }
    }
  }
}

// A loaded save or a new game has its first scene before any month change, so the
// tables are chosen the first time the game thread shows or picks UI in a session.
// Also where the season pictures catch up once the worker's scan has found the list.
void refresh_scene_backgrounds_if_stale() {
  if (background_mods_ready())
    sweep_background_pictures_if_stale();
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return;
    if (game_publication.epoch == scene_backgrounds_epoch)
      return;
  }

  refresh_scene_backgrounds();
}

std::optional<std::int64_t> invoke_background_service(Operation operation, std::uint64_t target) {
  if (operation == Operation::SetNightPicture) {
    const auto picture = target & 0xFF;
    if (!picture || (target >> 40) != 0)
      return -1;

    night_pictures[picture].store(static_cast<std::uint32_t>(target >> 8));
    background_pictures_swept = 0; // 이미 한 갱신에도 밤 그림이 들도록 다시 묻는다.
    return 0;
  }

  if (operation != Operation::SetBackground)
    return std::nullopt;

  // target: background (0 keeps the original) | picture << 16 (0 = its own picture).
  const auto background = static_cast<int>(target & 0xFFFF), picture = static_cast<int>((target >> 16) & 0xFFFF);
  if (script_callback_event != Event::BackgroundRequested || target == 0 || (target >> 32) != 0 ||
      background > background_count() || picture >= 0x100)
    return -1;

  // mods.json order: the first mod to answer wins.
  if (!background_answer && !background_picture_answer) {
    background_answer = background;
    background_picture_answer = picture;
  }

  return 0;
}

void install_background_hooks() {
  start_background_picture_scan();
  wchar_t trace_enabled[2]{};
  if (GetEnvironmentVariableW(L"S8_TRACE_EVENT_BG", trace_enabled, std::size(trace_enabled)) == 1 &&
      trace_enabled[0] == L'1')
    install_event_background_trace();
  constexpr std::uintptr_t talk_rva = 0x185E6C0;
  constexpr std::array<unsigned char, 16> talk_bytes{0x48, 0x89, 0x5c, 0x24, 0x08, 0x57, 0x48, 0x83,
                                                     0xec, 0x20, 0x0f, 0xb6, 0xfa, 0x48, 0x8b, 0xd9};
  auto *target = reinterpret_cast<void *>(native_ui_module + talk_rva);

  if (read_native<std::array<unsigned char, 16>>(target) != talk_bytes) {
    log_background(L"talk_hook status=prologue_mismatch");
    return;
  }

  const auto hook = ui_detail::create_hook(target, reinterpret_cast<void *>(&talk_background));
  if (!hook) {
    log_background(L"talk_hook status=create_failed");
    return;
  }

  // The detour calls through original, so it is set before the hook goes live.
  talk_background_hook = *hook;
  const auto status = ui_detail::enable_hook(talk_background_hook);
  log_background(L"talk_hook enable_status=" + std::to_wstring(status));
}
