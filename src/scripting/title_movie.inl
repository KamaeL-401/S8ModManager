// 시작 로고 영상(LOGO_SAN_*) 뒤에 우리 오프닝 영상(0003\OPENING_KR.webm)을 하나 더 재생한다.
// 근거: docs/research/startup-movie-chain.md
//
// TitleGameState 갱신(0x1C08AD0)은 단계 +0x47C 로 시작 순서를 돈다. 4단계가 로고 영상 상태를 넣고, 로고가
// 끝나 빠지면 제목 상태가 다시 맨 위가 되어 5단계로 간다. 그 첫 틀에 원본을 부르지 않고 같은 CCmnMovieState 를
// 하나 더 넣는다. 그러면 재생·건너뛰기·끝 처리가 로고와 똑같다.
// 영상 번호는 로고 번호(언어+7)를 빌린다. 경로 함수(0x1804770)는 번호 표 칸(+0x20DEED0 + 번호*0x28)의 이름을
// 읽으므로, 우리 영상이 도는 동안만 그 칸의 이름을 바꿨다가 제목 상태로 돌아오면 되돌린다.
// 로고 칸은 플래그 A 가 1 이라 늘 .webm 을 연다.

ui_detail::Hook title_state_update_hook{};

namespace title_movie {
  constexpr std::uintptr_t movie_names = 0x20DEED0, movie_stride = 0x28;
  constexpr std::uintptr_t settings_global = 0x2E99C98, language_offset = 0x188;
  constexpr std::uint32_t step_offset = 0x47C, after_logo_step = 5, first_logo_id = 7, languages = 5;
  constexpr char movie_name[] = "OPENING_KR";

  enum class Phase { Idle, Playing, Done };
  Phase phase = Phase::Idle;
  const char **name_slot = nullptr;
  const char *saved_name = nullptr;
  std::uint64_t stack_depth = 0;

  bool write_name(const char *name) {
    DWORD old = 0;
    if (!VirtualProtect(name_slot, sizeof(*name_slot), PAGE_READWRITE, &old))
      return false;

    *name_slot = name;
    VirtualProtect(name_slot, sizeof(*name_slot), old, &old);
    return true;
  }

  bool movie_file_present() {
    wchar_t path[MAX_PATH]{};
    const auto length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!length || length >= MAX_PATH)
      return false;

    std::wstring file(path, length);
    file.erase(file.find_last_of(L'\\') + 1);
    file += L"0003\\OPENING_KR.webm";
    const auto attributes = GetFileAttributesW(file.c_str());

    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
  }

  // 상태 관리자: +0x10 쌓인 수, +0x20 배열(끝이 맨 위), +0x30 대기열 칸 수.
  bool is_top(void *manager, void *state) {
    const auto depth = native_field<std::uint64_t>(manager, 0x10);
    return depth && native_field<void **>(manager, 0x20)[depth - 1] == state &&
           native_field<std::uint64_t>(manager, 0x30) == 0;
  }

  bool start(void *manager) {
    auto *settings = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + settings_global), 0);
    if (!settings)
      return false;

    const std::uint32_t language = native_field<std::uint8_t>(settings, language_offset);
    // 원본도 언어 값이 5 이상이면 로고를 넣지 않는다.
    if (language >= languages || !movie_file_present())
      return false;

    const std::int32_t id = static_cast<std::int32_t>(first_logo_id + language);
    name_slot = reinterpret_cast<const char **>(native_ui_module + movie_names + movie_stride * id);
    saved_name = *name_slot;
    if (!write_name(movie_name))
      return false;

    // 인자와 순서는 원본 4단계(0x1C08D16~)와 같다: 화면 어둡게 하기(0x1D16D20, 시간 0), {번호, 1, 0, 1} 로 넣기,
    // 끝 콜백은 원본 것(함수표 0x26D0960, 담는 값 = 관리자 +0x48 일꾼), 넣은 뒤 0x1BE4FD0(일꾼).
    // 콜백을 비우면 영상이 끝나도 일꾼 신호가 풀리지 않아 제목 5단계가 검은 화면에서 멈춘다.
    auto *fade = reinterpret_cast<void *(*)()>(native_ui_module + 0xF740)();
    reinterpret_cast<int (*)(void *, void *, std::uint32_t)>(native_ui_module + 0x1D16D20)(fade, nullptr, 0);
    auto *worker = native_field<void *>(manager, 0x48);

    struct alignas(16) NativeFunction { // MSVC std::function<void()>: 작은 객체는 제자리, +0x38 이 구현 포인터
      const void *vtable;
      void *capture;
      std::byte pad[0x28];
      NativeFunction *impl;
    } finished{reinterpret_cast<const void *>(native_ui_module + 0x26D0960), worker, {}, nullptr};

    static_assert(sizeof(NativeFunction) == 0x40 && offsetof(NativeFunction, impl) == 0x38);
    finished.impl = &finished;
    std::int32_t parameters[4]{id, 1, 0, 1};
    using QueueState = void (*)(void *, const char *, std::int32_t *, NativeFunction *);
    stack_depth = native_field<std::uint64_t>(manager, 0x10);
    reinterpret_cast<QueueState>(native_ui_module + 0xD5B00)(manager, "CCmnMovieState", parameters, &finished);
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1BE4FD0)(worker);

    // 원본 4단계 끝(0x1C08DB6~): 어둡게 하기 값이 1 보다 크고 4 가 아니면 0x1D14E50(어둡게 하기, _, 1).
    // 이것으로 값이 4 로 돌아와야 제목 5단계(값 4 를 기다림)가 넘어간다. 빠뜨리면 5 에 멈춰 화면이 검다.
    const auto fade_state = native_field<std::uint32_t>(fade, 8);
    if (fade_state > 1 && fade_state != 4)
      reinterpret_cast<void (*)(void *, void *, std::uint32_t)>(native_ui_module + 0x1D14E50)(fade, nullptr, 1);
    log_trait(L"오프닝 영상 상태를 넣음");

    return true;
  }

  void finish() {
    if (name_slot && !write_name(saved_name))
      log_trait(L"오프닝 영상 이름 칸을 되돌리지 못함");
    name_slot = nullptr;
    phase = Phase::Done;
  }
} // namespace title_movie

std::uint64_t title_state_update(void *state, void *second, void *third, void *fourth) {
  if (pungun_atlas::measuring && pungun_atlas::active) {
    static unsigned ticks{};
    if (ticks < 12 && ++ticks == 12)
      pungun_atlas::trialRequested = true;
  }

  using Update = std::uint64_t (*)(void *, void *, void *, void *);
  const auto original = reinterpret_cast<Update>(title_state_update_hook.original);
  if (title_movie::phase != title_movie::Phase::Done) {
    auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
    const bool top = manager && title_movie::is_top(manager, state);
    if (title_movie::phase == title_movie::Phase::Playing) {
      // 우리 영상 상태가 빠져 제목 상태가 다시 맨 위가 되면 끝난 것이다.
      if (!top || native_field<std::uint64_t>(manager, 0x10) != title_movie::stack_depth)
        return 0; // 원본 5단계는 맨 위인지 보지 않고 제목 화면을 띄우므로, 영상이 끝날 때까지 부르지 않는다.
      title_movie::finish();
    } else if (top && native_field<std::uint32_t>(state, title_movie::step_offset) == title_movie::after_logo_step) {
      if (title_movie::start(manager)) {
        title_movie::phase = title_movie::Phase::Playing;
        return 0; // 이번 틀은 5단계를 건너뛴다. 영상이 끝난 뒤 다시 돈다.
      }

      title_movie::phase = title_movie::Phase::Done;
    } else if (native_field<std::uint32_t>(state, title_movie::step_offset) > title_movie::after_logo_step) {
      title_movie::phase = title_movie::Phase::Done; // 저장 불러오기 등으로 5단계를 건너뛴 경우
    }
  }

  return original(state, second, third, fourth);
}
