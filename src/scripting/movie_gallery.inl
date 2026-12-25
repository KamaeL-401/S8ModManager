namespace movie_gallery {
  ui_detail::Hook update_hook{};
  constexpr int slots = 8;

  struct Movie {
    std::string path;
    std::wstring title;
    std::filesystem::path thumbnail;
    void *atlas = nullptr;
  };

  std::vector<Movie> movies;
  int current = 0;
  bool unlocked[slots]{};

  struct Arrow {
    void *pictures[4];
    void *hint;
  };

  Arrow arrows[2]{};
  constexpr int arrow_x[]{60, 1828};
  constexpr int arrow_y = 498;
  // 공통 그림 꾸러미 000_cmn의 000_pad_07(LB), 000_pad_10(RB).
  constexpr int shoulder_icons[]{0x353, 0x356};

  void load() {
    for (auto &movie : movies) {
      if (movie.atlas && --native_field<std::uint32_t>(movie.atlas, 8) == 0)
        reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(movie.atlas, 0)[3])(movie.atlas);
    }

    movies.clear();
    wchar_t exe[MAX_PATH]{};
    const auto size = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (!size || size >= MAX_PATH)
      return;

    const auto root = std::filesystem::path(exe).parent_path();
    std::ifstream file(root / L"scripts/movie-gallery.txt");
    std::istringstream defaults(
        "0003/OPENING_KR|풍운 오프닝|scripts/mods/s8.pungun/assets/textures/movie-opening.g1t\n"
        "scripts/mods/s8.pungun-soul/movie/SOUL_INTRO|꿈과 영혼 서막|scripts/mods/s8.pungun/assets/textures/movie-soul.g1t\n");
    std::istream &input = file ? static_cast<std::istream &>(file) : static_cast<std::istream &>(defaults);
    std::unordered_set<std::string> seen;
    std::string line;

    while (std::getline(input, line)) {
      if (line.starts_with("\xEF\xBB\xBF"))
        line.erase(0, 3);
      if (line.empty() || line.front() == '#' || line.size() > 640)
        continue;

      const auto split = line.find('|');
      if (split == std::string::npos)
        continue;

      const auto end = line.find('|', split + 1);
      auto path = line.substr(0, split);
      std::replace(path.begin(), path.end(), '/', '\\');
      if (!mod_movie::valid_path(path) || !mod_movie::file_present(path))
        continue;

      auto image = end != std::string::npos ? line.substr(end + 1) : path + ".g1t";
      std::replace(image.begin(), image.end(), '/', '\\');
      if (!mod_movie::valid_path(image) || !image.ends_with(".g1t"))
        continue;

      const auto label = line.substr(split + 1, end - split - 1);
      wchar_t title[128]{};
      const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, label.data(),
                                             static_cast<int>(label.size()), title, 128);
      auto key = path;
      for (auto &ch : key)
        if (ch >= 'A' && ch <= 'Z')
          ch += 'a' - 'A';
      if (length > 0 && seen.insert(key).second)
        movies.push_back({std::move(path), std::wstring(title, length), root / image});
    }

    log_trait(L"추가 감상 영상 " + std::to_wstring(movies.size()) + L"편");
  }

  // 원작 136C200의 여덟 단추와 136BBA0의 제목 칸을 그대로 사용한다.
  void show_page(void *list, int number) {
    current = number;
    const auto *name = *reinterpret_cast<const char **>(native_ui_module + 0x2169D78);
    const auto *textures = reinterpret_cast<const int *>(native_ui_module + 0x25A5B40);

    for (int i = 0; i < slots; ++i) {
      auto *card = native_field<void *>(list, 0x1D8 + i * 8);
      const auto *table = native_field<std::uintptr_t *>(card, 0);
      const int index = (current - 1) * slots + i;
      const bool shown = index < static_cast<int>(movies.size());
      reinterpret_cast<void (*)(void *, bool)>(table[0x108 / 8])(card, shown);
      reinterpret_cast<void (*)(void *, bool)>(table[0x110 / 8])(card, current ? shown : unlocked[i]);
      if (!shown)
        continue;

      if (!current) {
        reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x136BBA0)(card, native_field<int>(card, 0x1D0));
        reinterpret_cast<void (*)(void *, const char *, int)>(native_ui_module + 0x1D17320)(
            card, name, textures[unlocked[i] ? i + 1 : 0]);
        continue;
      }

      auto &movie = movies[index];
      reinterpret_cast<void (*)(void *, int, const wchar_t *, bool)>(native_ui_module + 0x1D17190)(
          static_cast<std::byte *>(card) + 0x140, 0x14, movie.title.c_str(), false);
      if (!movie.atlas) {
        // 변환 도구가 만든 512×256 단일 그림만 게임에 넘긴다.
        std::ifstream input(movie.thumbnail, std::ios::binary | std::ios::ate);
        constexpr unsigned char header[]{
          0x47,0x54,0x31,0x47,0x30,0x36,0x30,0x30,0x38,0,2,0,0x20,0,0,0,
          1,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0x10,8,0x89,0,
          0x11,0x10,0x21,0x10,12,0,0,0,0,0,0,0,0,0,0,1};

        constexpr int bytes = sizeof(header) + 512 * 256;
        if (input.tellg() == bytes) {
          std::vector<std::byte> data(bytes);
          if (input.seekg(0).read(reinterpret_cast<char *>(data.data()), bytes) &&
              !std::memcmp(data.data(), header, sizeof(header)))
            movie.atlas = load_turning_point_picture(data);
        }
      }

      auto *layout = reinterpret_cast<void *(*)(void *)>(table[0x190 / 8])(card);
      auto *context = native_field<void *>(layout, 0x10);
      if (movie.atlas && context) {
        ResourcePicture picture{native_field<void *>(movie.atlas, 0x28), {0, 0, 1}};
        ResourceRectangle whole{{0, 0, 0, 1, 0, 0, 1, 1, 1}, 1};
        turning_point_resource_set(context, name, &picture, &whole, true);
      } else {
        log_trait(L"감상 대표 그림을 읽지 못함 " + movie.thumbnail.wstring());
        reinterpret_cast<void (*)(void *, const char *, int)>(native_ui_module + 0x1D17320)(card, name, textures[0]);
      }
    }

    log_trait(L"영상 감상 " + std::to_wstring(number + 1) + L"쪽");
  }

  void update(void *state) {
    const auto original = reinterpret_cast<void (*)(void *)>(update_hook.original);
    auto &phase = native_field<unsigned char>(state, 0xB4);
    auto *page = native_field<void *>(state, 0xC8);
    auto *list = native_field<void *>(state, 0xD0);
    static std::string playing;
    static bool queued = false;

    if (queued && phase != 5) {
      if (!title_movie::write_name(title_movie::saved_name)) {
        log_trait(L"감상 영상 이름 복구 실패");
        return;
      }

      title_movie::name_slot = nullptr;
      queued = false;
      playing.clear();
    }

    if (phase == 4 && !playing.empty() && page && list) {
      // 로고 번호는 항상 webm을 읽는다. 감상 전용 완료 함수가 목록을 다시 활성화한다.
      constexpr int id = 11;
      title_movie::name_slot = reinterpret_cast<const char **>(
          native_ui_module + title_movie::movie_names + id * title_movie::movie_stride);
      title_movie::saved_name = *title_movie::name_slot;
      if (!title_movie::write_name(playing.c_str())) {
        title_movie::name_slot = nullptr;
        playing.clear();
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1368480)(state);

        return;
      }

      struct alignas(16) Completion {
        const void *table;
        void *owner;
        std::byte padding[0x28];
        Completion *self;
      } done{reinterpret_cast<const void *>(native_ui_module + 0x25A5208), state, {}, nullptr};

      done.self = &done;
      int args[]{id, 1, 1, 0};
      auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
      reinterpret_cast<void (*)(void *, const char *, int *, Completion *)>(native_ui_module + 0xD5B00)(
          manager, "CCmnMovieState", args, &done);
      queued = true;
      phase = 5;
      log_trait(L"추가 영상 감상 시작");

      return;
    }

    static bool ready = false;

    static unsigned previous = 0;
    if (!phase)
      ready = false;
    if (phase != 1 || !page || !list || native_field<bool>(page, 0x1B0)) {
      original(state);
      return;
    }

    if (!ready) {
      ready = true;
      load();
      current = 0;
      previous = 0;
      playing.clear();

      if (!movies.empty()) {
        for (int i = 0; i < slots; ++i) {
          auto *card = native_field<void *>(list, 0x1D8 + i * 8);
          // 1631500은 0x04가 켜진 단추만 선택한다.
          unlocked[i] = (native_field<unsigned>(card, 0x40) & 4) != 0;
        }

        for (int i = 0; i < 2; ++i) {
          // 재생 뒤에도 안내와 화살표가 함께 남도록 목록의 그림 칸을 사용한다.
          const int left = arrow_x[i] - int(native_field<float>(list, 0x20));
          const int top = arrow_y - int(native_field<float>(list, 0x24));
          arrows[i] = {};
          reserve_canvas_nodes(list);

          const auto picture = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(
              native_ui_module + 0x1ED5570);
          for (int frame = 0; frame < 4; ++frame)
            arrows[i].pictures[frame] = picture(list, left, top, 32, 32,
                                                (i ? slider_right_texture : slider_left_texture) + frame);
          arrows[i].hint = picture(list, left, top - 38, 32, 32, shoulder_icons[i]);
        }
      }
    }

    if (movies.empty()) {
      original(state);
      return;
    }

    const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
    const bool pad = native_field<int>(canvas_input(), 0x550) == 1;
    auto &choice = native_field<int>(list, 0x284);
    const int last = (static_cast<int>(movies.size()) + slots - 1) / slots;
    std::int64_t x{}, y{};
    const bool focused = !palette.open && game_cursor(x, y);
    unsigned keys = (GetAsyncKeyState(VK_LEFT) & 0x8000 ? 1u : 0u) |
                          (GetAsyncKeyState(VK_RIGHT) & 0x8000 ? 2u : 0u) |
                          (GetAsyncKeyState(VK_LBUTTON) & 0x8000 ? 4u : 0u);

    if (pad) {
      static DWORD controller = 0;
      XINPUT_STATE input{};
      if (XInputGetState(controller, &input) == ERROR_SUCCESS) {
        if (input.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER)
          keys |= 1u;
        if (input.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER)
          keys |= 2u;
      } else {
        controller = (controller + 1) % XUSER_MAX_COUNT;
      }
    }

    const unsigned pressed = keys & ~std::exchange(previous, keys);
    int next = current;

    for (int i = 0; i < 2; ++i) {
      const bool enabled = i ? current < last : current > 0;
      const bool hover = !pad && focused && x >= arrow_x[i] - 10 && x < arrow_x[i] + 42 &&
                         y >= arrow_y - 10 && y < arrow_y + 42;
      const auto &arrow = arrows[i];
      if (arrow.hint)
        visible(arrow.hint, pad);

      const int appearance = !enabled ? NativeSlider::Disable : !hover ? NativeSlider::Normal :
                             (keys & 4) ? NativeSlider::Press : NativeSlider::Focus;
      for (int frame = 0; frame < 4; ++frame)
        if (arrow.pictures[frame])
          visible(arrow.pictures[frame], frame == appearance);
      if (focused && enabled && choice < 0 && ((pressed & (1u << i)) || (hover && (pressed & 4))))
        next += i ? 1 : -1;
    }

    if (next != current)
      show_page(list, next);
    if (current) {
      // 설명도 원작 영상 번호로 정해지므로 다른 영상의 설명을 남기지 않는다.
      if (auto *description = native_field<void *>(list, 0x218))
        reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(description, 0)[0x108 / 8])(
            description, false);
      if (choice >= 0) {
        for (int i = 0; i < slots; ++i) {
          if (native_field<int>(state, 0x24 + 8 * i) != choice)
            continue;

          const int index = (current - 1) * slots + i;
          if (index < static_cast<int>(movies.size()) && mod_movie::file_present(movies[index].path)) {
            playing = "..\\" + movies[index].path;
            log_trait(L"감상 선택 " + movies[index].title);
          }

          break;
        }

        if (playing.empty())
          choice = -1;
      }
    }

    original(state);
    if (phase != 2)
      playing.clear();
  }
} // namespace movie_gallery
