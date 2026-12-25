// Opaque managed state, staged on admitted callbacks. File hooks never enter CLR.
ui_detail::Hook archive_stage_save_hook{}, archive_complete_save_hook{}, archive_load_save_hook{},
    archive_scenario_save_hook{}, archive_header_hook{};
std::uint32_t world_save_generation = 0;
std::uint32_t published_save_generation = 0;
enum class RestoreStep { None, Scenario, ScenarioScreens, Loaded, Screens };
std::atomic<RestoreStep> restore_step{RestoreStep::None};
std::string world_save_blob;
std::unordered_map<void *, std::string> archive_save_snapshots;
constexpr std::size_t MAX_WORLD_SAVE_BYTES = 1024 * 1024;

// 불러오기 도중에 인공지능 기록을 바로 지우면 게임이 「DATA ERROR」를 낸다(2026-11-30 시험).
// 기억한 세계만 지워 두면 다음 판단의 sync_ai_runtime 이 원본 처리 밖에서 초기화한다.
extern void *ai_runtime_world;

struct ModSaveHeader {
  std::uint32_t magic = 0x3153384D, version = 1, bytes = 0;
  // bytes는 복원 크기이며 state_hash는 파일에 기록된 본문을 검사한다.
  std::array<unsigned char, 32> game_hash{}, state_hash{};
};

static_assert(sizeof(ModSaveHeader) == 76);

// Hashes bytes once at each file boundary. No timer or directory scan.
bool hash_save_bytes(std::istream &input, std::array<unsigned char, 32> &output) {
  BCRYPT_ALG_HANDLE algorithm = nullptr;
  BCRYPT_HASH_HANDLE hash = nullptr;
  bool valid = BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0;
  if (valid)
    valid = BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0) >= 0;

  std::array<char, 65536> block{};
  while (valid && input) {
    input.read(block.data(), block.size());
    const auto bytes = input.gcount();
    if (bytes != 0)
      valid = BCryptHashData(hash, reinterpret_cast<unsigned char *>(block.data()),
                            static_cast<ULONG>(bytes), 0) >= 0;
  }

  valid = valid && input.eof() && !input.bad();
  if (valid)
    valid = BCryptFinishHash(hash, output.data(), static_cast<ULONG>(output.size()), 0) >= 0;
  if (hash)
    BCryptDestroyHash(hash);
  if (algorithm)
    BCryptCloseAlgorithmProvider(algorithm, 0);

  return valid;
}

std::filesystem::path archive_save_path(void *archive) {
  const auto length = native_field<std::size_t>(archive, 0x68);
  if (length == 0 || length > 32767)
    return {};

  const char *path = native_field<std::size_t>(archive, 0x70) > 15
      ? native_field<const char *>(archive, 0x58)
      : static_cast<const char *>(archive) + 0x58;
  return std::filesystem::u8path(path, path + length);
}

// Capture before serialization begins; delayed file finalization uses this copy.
// 저장 머리글 만들기(16B5010). 게임은 평정 화면이 쌓여 있으면 저장 종류(+0x1A9)를 0(평정), 개인 차례면 1 로 적고,
// 불러온 뒤 1C4CAF0 이 이 값으로 게임 단계를 덮어쓴다(0 이면 4, 1 이면 6). 야간 평정실의 저장은 개인 차례로 적는다.
void *build_archive_header(std::byte *header, std::uintptr_t second) {
  auto *result = reinterpret_cast<void *(*)(std::byte *, std::uintptr_t)>(archive_header_hook.original)(header, second);
  if (auto &kind = native_field<std::uint8_t>(header, 0x1A9); kind == 0 && council_room_active()) {
    kind = 1;
    log_trait(L"야간 평정 중 저장: 저장 종류 0 대신 1 로 적음");
  }

  return result;
}

// 풍운이 원본으로 보관한 점프를 거치면 복귀 주소는 도시 모듈에 있다.
const wchar_t *save_caller(void *address) {
  HMODULE caller = nullptr;
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(address), &caller))
    return L"미상";
  if (caller == GetModuleHandleW(nullptr))
    return L"게임";

  return caller == GetModuleHandleW(L"S8.Pungun.Cities.dll") ? L"풍운 도시" : L"기타";
}

// 원작이 마지막 오류를 갱신하지 않을 수도 있어 전후 값을 함께 남긴다.
void log_save_failure(const wchar_t *step, std::uint32_t result, DWORD before, DWORD after,
                      const std::filesystem::path &path) {
  auto line = std::format(L"저장 {} 실패 스레드 {} 결과 {} 윈도우 마지막 오류 {}→{}",
                          step, GetCurrentThreadId(), result, before, after);
  if (!path.empty()) {
    const auto attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES)
      line += std::format(L" 대상 조회 오류 {}", GetLastError());
    else
      line += std::format(L" 대상 속성 {:#x}", attributes);
    ULARGE_INTEGER available{};
    const auto directory = path.has_parent_path() ? path.parent_path() : std::filesystem::path(L".");
    if (GetDiskFreeSpaceExW(directory.c_str(), &available, nullptr, nullptr))
      line += std::format(L" 여유 {}바이트", available.QuadPart);
    else
      line += std::format(L" 여유 공간 조회 오류 {}", GetLastError());
  }

  log_mods(line);
}

std::uint32_t stage_archive_save(void *archive, std::uintptr_t second, const char *path,
                                 int automatic, int deferred, std::uintptr_t sixth) {
  const auto before = GetLastError();
  SYSTEMTIME now{};
  GetLocalTime(&now);
  const bool night = council_room_active();
  log_mods(std::format(L"저장 시작 {:02}:{:02}:{:02} 스레드 {} 호출 {} 자동 {} 지연 {} 야간 평정 {}",
                       now.wHour, now.wMinute, now.wSecond, GetCurrentThreadId(), save_caller(_ReturnAddress()),
                       automatic, deferred, int(night)));

  {
    std::lock_guard lock(native_ui_mutex);
    archive_save_snapshots.erase(archive);
    if (game_publication.ready && !world_save_blob.empty())
      archive_save_snapshots[archive] = world_save_blob;
  }

  // 야간 평정실은 화면 때문에 게임 단계(뿌리 +0xD0)를 평정(4·5)으로 바꿔 둔다. 그대로 저장하면 불러올 때 정규 평정이
  // 열려 분기 처리가 다시 돈다. 쓰는 동안만 방을 열기 전의 개인 단계(7)로 되돌린다(12-20).
  auto *phase = night ? *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8) + 0xD0 : nullptr;
  const int council_phase = phase ? std::exchange(native_field<int>(phase, 0), 7) : 0;
  SetLastError(before);
  const auto result = reinterpret_cast<std::uint32_t (*)(void *, std::uintptr_t, const char *, int, int,
                                                        std::uintptr_t)>(archive_stage_save_hook.original)(
      archive, second, path, automatic, deferred, sixth);
  const auto after = GetLastError();

  if (phase) {
    native_field<int>(phase, 0) = council_phase;
    log_trait(std::format(L"야간 평정 중 저장: 단계 {} 대신 7 로 적음", council_phase));
  }

  if (result != 0) {
    log_save_failure(L"시작", result, before, after,
        path && *path ? std::filesystem::u8path(path) : std::filesystem::path{});
    std::lock_guard lock(native_ui_mutex);
    archive_save_snapshots.erase(archive);
  } else {
    log_mods(std::format(L"저장 시작 반환 스레드 {} 결과 0", GetCurrentThreadId()));
  }

  SetLastError(after);
  return result;
}

// REA 16D04C0: replace old destination with the completed temporary game file.
void complete_archive_save(void *archive) {
  const auto before = GetLastError();
  const auto previous = native_field<std::uint32_t>(archive, 8);
  reinterpret_cast<void (*)(void *)>(archive_complete_save_hook.original)(archive);
  const auto after = GetLastError();

  struct RestoreError {
    DWORD value;
    ~RestoreError() { SetLastError(value); }
  } restore{after};

  const auto status = native_field<std::uint32_t>(archive, 8);
  log_mods(std::format(L"저장 확정 스레드 {} 호출 {} 상태 {}→{}",
                       GetCurrentThreadId(), save_caller(_ReturnAddress()), previous, status));
  const auto path = archive_save_path(archive);
  if (status == 0)
    note_save(path, false, 0, 0);
  else
    log_save_failure(L"확정", status, before, after, path);

  std::string snapshot;
  {
    std::lock_guard lock(native_ui_mutex);
    const auto found = archive_save_snapshots.find(archive);
    if (found == archive_save_snapshots.end())
      return;

    snapshot = std::move(found->second);
    archive_save_snapshots.erase(found);
  }

  if (status != 0 || path.empty())
    return;

  ModSaveHeader header;
  header.version = 2;
  header.bytes = static_cast<std::uint32_t>(snapshot.size());
  const auto packed = zlib_pack(reinterpret_cast<const std::uint8_t *>(snapshot.data()), snapshot.size());
  std::ifstream game_file(path, std::ios::binary);
  std::istringstream state_stream(std::string(reinterpret_cast<const char *>(packed.data()), packed.size()));

  if (!game_file || !hash_save_bytes(game_file, header.game_hash) ||
      !hash_save_bytes(state_stream, header.state_hash)) {
    log_mods(L"원작 저장 성공 후 모드 파일 검증값 계산 실패");
    return;
  }

  auto sidecar = path;
  sidecar += L".s8mods.bin";
  auto temporary = sidecar;
  temporary += L".tmp";

  std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
  file.write(reinterpret_cast<const char *>(&header), sizeof(header));
  file.write(reinterpret_cast<const char *>(packed.data()), static_cast<std::streamsize>(packed.size()));
  file.close();
  if (!file)
    log_mods(L"원작 저장 성공 후 모드 임시 파일 쓰기 실패");
  else if (!MoveFileExW(temporary.c_str(), sidecar.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    log_mods(std::format(L"원작 저장 성공 후 모드 파일 교체 실패 오류 {}", GetLastError()));
}

// REA 16CCC70 returns the archive status from +8, including checksum validation.
// 야간 평정 표시(TitleNightCouncil.cs 의 NightCouncilVisit)가 불러온 판의 연월과 같으면 저장 종류를 개인 차례로 본다.
// 저장 종류가 평정으로 적힌 예전 야간 평정 저장도 밤 도시로 열린다. 정규 평정은 같은 달의 밤보다 먼저라 겹치지 않는다.
void restore_night_council_kind(const std::string &state) {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  auto *loaded = *reinterpret_cast<std::byte **>(native_ui_module + 0x2EA6698);
  night_council_restored = false;
  if (!root || !loaded)
    return;

  const auto mark = std::format("\"s8.pungun.night-council.v1\":{{\"Year\":{},\"Month\":{},",
                                native_field<std::uint16_t>(root, 0x72D0), native_field<std::uint8_t>(root, 0x72D2));
  if (state.find(mark) == std::string::npos)
    return;

  night_council_restored = true;
  if (native_field<std::uint8_t>(loaded, 0x380) != 0)
    return;

  native_field<std::uint8_t>(loaded, 0x380) = 1;
  log_trait(L"야간 평정 저장을 불러옴: 저장 종류 0 대신 1 로 읽음");
}

std::uint32_t load_archive_save(void *archive, int slot, const char *path, int automatic) {
  const char *resolved = path && *path ? path
      : reinterpret_cast<const char *(*)(int, const char *, int)>(native_ui_module + 0x1791110)(slot,
        nullptr, automatic);
  const auto game_path = std::filesystem::u8path(resolved);
  const auto result = reinterpret_cast<std::uint32_t (*)(void *, int, const char *, int)>(
      archive_load_save_hook.original)(archive, slot, path, automatic);
  if (result != 0)
    return result;

  note_save(game_path, true, slot, automatic);
  ai_runtime_world = nullptr;
  std::string restored;
  if (!game_path.empty()) {
    auto sidecar = game_path;
    sidecar += L".s8mods.bin";
    std::ifstream file(sidecar, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
      sidecar = game_path;
      sidecar += L".s8mods";
      file.open(sidecar, std::ios::binary | std::ios::ate);
    }

    const auto file_bytes = file.tellg();
    file.seekg(0);
    ModSaveHeader header;
    if (file_bytes >= static_cast<std::streamoff>(sizeof(header)) &&
        file_bytes <= static_cast<std::streamoff>(sizeof(header) + 2 * MAX_WORLD_SAVE_BYTES + 64) &&
        file.read(reinterpret_cast<char *>(&header), sizeof(header)) &&
        header.magic == 0x3153384D && (header.version == 1 || header.version == 2) &&
        header.bytes <= MAX_WORLD_SAVE_BYTES) {
      std::string candidate(static_cast<std::size_t>(file_bytes) - sizeof(header), '\0');
      std::array<unsigned char, 32> game_hash{}, state_hash{};
      std::ifstream game_file(game_path, std::ios::binary);
      if (file.read(candidate.data(), static_cast<std::streamsize>(candidate.size())) && game_file) {
        std::istringstream state_stream(candidate);
        if (hash_save_bytes(game_file, game_hash) && hash_save_bytes(state_stream, state_hash) &&
            game_hash == header.game_hash && state_hash == header.state_hash) {
          if (header.version == 1 && candidate.size() == header.bytes)
            restored = std::move(candidate);
          else if (header.version == 2) {
            const auto unpacked = zlib_unpack(reinterpret_cast<const std::uint8_t *>(candidate.data()),
                                              candidate.size(), header.bytes);
            if (unpacked && unpacked->size() == header.bytes)
              restored.assign(reinterpret_cast<const char *>(unpacked->data()), unpacked->size());
          }
        }
        else
          OutputDebugStringA("[S8 saves] Mod sidecar hash mismatch; using empty mod state.\n");
      }
    }
  }

  restore_night_council_kind(restored);
  drop_city_return();
  std::lock_guard lock(native_ui_mutex);
  world_save_blob = std::move(restored);
  archive_save_snapshots.clear();
  ++world_save_generation;
  screen_ready_requested.store(false);
  restore_step.store(RestoreStep::Loaded);

  return result;
}

void refresh_city_lights(bool replacing) {
  if (auto cities = GetModuleHandleW(L"S8.Pungun.Cities.dll"))
    if (auto refresh = reinterpret_cast<void (*)(bool)>(GetProcAddress(cities, "S8RefreshCityLights")))
      refresh(replacing);
}

// Scenario replacement also runs before a disk load. A successful disk load
// subsequently installs its own verified sidecar; a new scenario starts empty.
void load_scenario_save(void *root, int scenario) {
  const bool replacing_world = root == *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
  if (replacing_world) {
    refresh_city_lights(true);
    drop_city_return();
    std::lock_guard lock(native_ui_mutex);
    world_save_blob.clear();
    restore_step.store(RestoreStep::Scenario);
    screen_ready_requested.store(false);
    archive_save_snapshots.clear();
    ++world_save_generation;
  }

  reinterpret_cast<void (*)(void *, int)>(archive_scenario_save_hook.original)(root, scenario);
  if (replacing_world)
    ai_runtime_world = nullptr;
}

// InGameState가 도시·평정·전투로 갈라지기 전이다. 전투 복원 중에는 일반 단계 선택을 건너뛰기도 한다.
// 영상과 선택 화면은 위에 쌓인 상태가 갱신한다. 이 상태에서는 다음 화면을 시작하는 원래 갱신만 미룬다.
ui_detail::Hook restore_game_update_hook{};

std::uint64_t restore_game_update(void *state, void *second, void *third, void *fourth) {
  using Update = std::uint64_t (*)(void *, void *, void *, void *);
  const auto original = reinterpret_cast<Update>(restore_game_update_hook.original);
  const auto step = restore_step.load();

  // 새 게임은 0x1C07E90과 0x1C09E5F에서 시작 단계를 정한다. 소개 장면이 없는 경우
  // 3단계부터 시작한다. 4단계의 0x1BDBB47에서 이미 평정실을 불러오므로 그 전에 멈춘다.
  const bool scenario = step == RestoreStep::Scenario || step == RestoreStep::ScenarioScreens;
  if (step == RestoreStep::Scenario) {
    auto *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    const auto phase = native_field<std::uint32_t>(root, 0xD0);
    log_trait(std::format(L"새 게임 첫 진행 단계 {}", phase));
    if (phase != 3) {
      restore_step.store(RestoreStep::None);
      hide_stale_loading_pane(state);
      return original(state, second, third, fourth);
    }
  } else if (step == RestoreStep::None) {
    hide_stale_loading_pane(state);
    return original(state, second, third, fourth);
  }

  if (!player_phase_idle(0x26CF720))
    return scenario || step == RestoreStep::Screens ? 0 : original(state, second, third, fourth);

  std::uint64_t epoch;
  {
    std::lock_guard lock(native_ui_mutex);
    if (published_save_generation != world_save_generation)
      return 0;
    epoch = game_publication.epoch;
  }

  if (step == RestoreStep::Loaded || step == RestoreStep::Scenario) {
    restore_step.store(scenario ? RestoreStep::ScenarioScreens : RestoreStep::Screens);
    // 첫 화면 요청을 확인하기 전에 관리 코드에 이번 세션을 알린다.
    if (ensure_application())
      dispatch_personal_activity(Event::SaveRestoring, 0, 0, epoch);
    log_trait(std::format(L"{} 세션 {} 화면 요청 {}", scenario ? L"새 게임 3단계" : L"저장 복원", epoch,
        screen_ready_requested.load()));
  }

  if (screen_ready_requested.load()) {
    if (!screen_free_for_ready())
      return 0;

    screen_ready_requested.store(false);
    dispatch_council_entry_ready(epoch, scenario ? PlayerReadyPlace::CouncilOpening : PlayerReadyPlace::SaveOpening);
    return 0;
  }

  restore_step.store(RestoreStep::None);
  hide_stale_loading_pane(state);
  log_trait(std::format(L"{} 세션 {} 원작 화면 진입 재개", scenario ? L"새 게임 3단계" : L"저장 복원", epoch));

  return original(state, second, third, fourth);
}

std::optional<std::int64_t> invoke_save_service(Operation operation, std::uint64_t session,
                                               std::int64_t generation, void *data, std::uint32_t bytes) {
  if (operation != Operation::ReadWorldSaveData && operation != Operation::StageWorldSaveData)
    return std::nullopt;
  if (session == 0 || generation < 0 || generation > UINT32_MAX || bytes > MAX_WORLD_SAVE_BYTES)
    return static_cast<int>(Status::InvalidApi);

  std::lock_guard lock(native_ui_mutex);
  if (session != game_publication.epoch || static_cast<std::uint32_t>(generation) != world_save_generation)
    return static_cast<int>(Status::StaleSession);
  if (!game_publication.ready)
    return static_cast<int>(Status::InvalidBinding);

  if (operation == Operation::ReadWorldSaveData) {
    if (!data && bytes == 0)
      return static_cast<std::int64_t>(world_save_blob.size());
    if (!data || bytes != world_save_blob.size())
      return static_cast<int>(Status::InvalidApi);
    std::memcpy(data, world_save_blob.data(), bytes);
  }
  else {
    if (!data || bytes == 0)
      return static_cast<int>(Status::InvalidApi);
    world_save_blob.assign(static_cast<const char *>(data), bytes);
  }

  return 0;
}
