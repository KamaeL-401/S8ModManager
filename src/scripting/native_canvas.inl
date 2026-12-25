// An independent CmnMenuLayout registered alongside the city's active layouts.
// Escape or the right mouse button backs out of a canvas, as in the game's own screens.
inline bool back_held() {
  return (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0 || (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
}

// 파벌도에서 연 일람의 탭 수. 일람 창(함수표 0x2686AF0)이 탭 줄(162DCE0)을 만들 때 options_set_tabs 가 한 번 쓰고 비운다.
// 일파 장수 일람은 「관련」 탭만 남긴다. 원작의 다른 장수 일람에는 쓰이지 않는다.
std::atomic<int> social_list_tab_limit{0};
constexpr std::uintptr_t social_list_dialog_vtable = 0x2686AF0;

struct NativeCanvas {
  void *outingLoading{};

  void hideOutingLoading() {
    if (outingLoading) {
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EBBE50)(outingLoading, 0);
      outingLoading = nullptr;
    }
  }

  struct {
    int actions[4]{}, result{}, quiet{};
    bool open{}, covered{}, returning{}, can_replace{}, left_down{};
  } advisor;

  enum class Transition { None, Prepared, Darkening, Revealing, Leaving };
  std::chrono::steady_clock::time_point leaving_since{}; // when the close (B) began

  struct Node {
    void *pane;
    int x, y, width, height, page, action;
    bool text, empty_width{}, parallax{}, hidden{}, cropped{};
  };

  struct Image {
    void *atlas;
    void *resource;
    float left = 0, top = 0, right = 1, bottom = 1;
    bool cropped = false;
  };

  struct AnimationLayer { int node; std::vector<int> frames; };
  struct Slider { NativeSlider control; int page; };
  // 원작 상관도의 닫기 함수가 부모 배치 +0x200에서 보조 메뉴를 읽는다.
  alignas(16) std::array<std::byte, 0x208> layout{};
  std::array<std::uintptr_t, 0x290 / sizeof(void *)> methods{};

  std::vector<Image> images;
  pungun_atlas::Batch atlas_pages;
  struct HitArea { int x, y, width, height, action; };
  std::vector<HitArea> hit_areas;
  std::vector<HitArea> moving_hits;
  int parallax_x{}, parallax_y{};
  std::vector<Node> nodes;
  std::vector<Slider> sliders;
  std::vector<int> frames;
  std::vector<int> loop_frames;
  std::vector<AnimationLayer> synchronized_layers;
  std::chrono::steady_clock::time_point frame_start{};
  std::chrono::steady_clock::time_point loop_start{};
  int animated_node{}, frame_period{}, displayed_frame{};
  int loop_node{}, loop_period{}, loop_frame{};
  int blink_node{-1}, blink_period{};
  std::chrono::steady_clock::time_point blink_start{};
  void *shrine{}, *entry{}, *effect{};
  void *hidden_global_bar{};
  std::chrono::steady_clock::time_point retired{};
  int owner{}, page{}, overlay_page{-1};
  int hovered_action{-1};
  // Pad: the left stick moves the game's own cursor, the way the map does (0x164B270); see update_native_canvas.
  int stick_frames{};
  bool pad_cursor_shown{};
  // The pad cursor's place, kept here: the game's own (input +0x588) is moved by its menu code on decide (to the
  // chosen pane's centre, 0,0 on a canvas), which dragged the cursor to the corner on A.
  int pad_x{-1}, pad_y{-1};
  Transition transition{};
  std::uint32_t group{};
  bool left_down{}, back_down{}, restore_shrine{}, number_open{};
  // 시작 화면 위에 얹는 덧그림: 초점을 가져가지 않고 입력도 받지 않는다.
  bool passive{}, passive_shown{true};
  // 우리 대화창 위에 얹는 덧그림(열기 3): 그 대화창의 매 프레임 갱신이 이 판을 돌린다.
  // 묶음은 층마다 하나다(입력 객체 +0x10*(층+1)). 대화창은 6층에서 자기 아래 층을 모두 흐리게 덮으므로,
  // 이 판은 그 위층의 묶음에 등록한다. 다른 판처럼 3층 묶음(입력 +0x40)에 넣으면 흐림 아래에 깔린다.
  // 대화창의 배치 안에 칸을 직접 만드는 것은 안 된다(그림 칸의 바탕 자원이 없어 0x1ED5570 이 터진다).
  bool over_dialog{};
  // 6 = 뒷배경: 연의전 각본의 일람·결과창 뒤에 그림만 깐다. 초점·입력을 받지 않고, 연 쪽이 닫을 때까지 남는다.
  bool backdrop{};
  // 우리 대화창(일람표 등)이 화면 위에 떠 있었다: 닫히면 초점을 화면에 돌려준다.
  bool dialog_above{false};
  bool keep_under_game_dialog{}, game_dialog_above{}, right_cancel_pending{};
  // 게임 일람(상관도 일람, 명령 48)을 위에 띄웠다: 1 띄움, 2 초점이 그리로 감. 그동안 초점을 잃어도 화면을 닫지 않는다.
  int game_list{};
  bool in_council{};
  // 검게 덮고 닫은 판: 다 밝아질 때까지 붙들고 있다가 놓는다.
  bool reveal_after_retire{};

  // 칸을 정해진 시간 동안 옮긴다(MoveNode). 처음과 끝이 느리다. sized 면 크기도 from_width x from_height
  // 에서 제 크기로 함께 바뀐다. end_image(-1 = 없음)는 다 옮긴 뒤에 끼우는 그림이다.
  struct Move {
    int node;
    float from_x, from_y;
    int to_x, to_y, milliseconds;
    std::chrono::steady_clock::time_point start;
    bool sized = false;
    float from_width = 0, from_height = 0;
    int end_image = -1;
  };

  std::vector<Move> moves;
  // 외출 지도의 사물을 따라다니는 칸: 무엇(TravelPlace), 그 자리에서 떨어진 거리.
  struct Tracked { int node, what, dx, dy; };
  std::vector<Tracked> tracked;
};

// 시작 화면 메뉴 배치의 가상 함수 표(시작 화면에서 초점을 쥔 배치).
constexpr std::uintptr_t title_menu_layout_class = 0x26CDD40;

std::unique_ptr<NativeCanvas> native_canvas;
// 시차 칸이 화면 양옆으로 넘칠 수 있는 폭. 시점은 960 x 0.015 = 최대 15 화소 움직인다.
constexpr int parallax_margin = 32;
// 시점은 위로만 조금 올라간다(시차 칸이 아래로 내려간다): 마우스가 화면 위쪽(y 540 → 200)으로 갈수록 0 에서
// parallax_lift 까지. 기법 화면 위쪽 노드가 제목과 겹치지 않게 하려는 것이다. 종이는 고정 칸이라 드러나는 곳은
// 늘 한지이고, 아래로는 움직이지 않으므로 아래 가장자리는 비지 않는다.
constexpr int parallax_lift = 40;
scripting::NativeInputBuffer canvas_number_input;

void set_canvas_global_bar_hidden(NativeCanvas &canvas, bool hidden) {
  auto *global_ui = *reinterpret_cast<void **>(native_ui_module + 0x2E99460);
  auto *bar = global_ui ? native_field<void *>(global_ui, 0x28) : nullptr;
  constexpr auto visible_flag = 0x1u;
  const auto set_visible = reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDE560);

  if (hidden) {
    if (bar && !canvas.hidden_global_bar && (native_field<std::uint32_t>(bar, 0x40) & visible_flag)) {
      set_visible(bar, 0);
      canvas.hidden_global_bar = bar;
    }
  } else {
    if (bar && canvas.hidden_global_bar == bar)
      set_visible(bar, 1);
    canvas.hidden_global_bar = nullptr;
  }
}

void *canvas_input() {
  return reinterpret_cast<void *(*)()>(native_ui_module + 0xF410)();
}

void push_council_guard();
void hide_council_menu_under_canvas(bool hidden);
void leave_council_step_under_canvas(bool leave);

void *council_guard = nullptr; // the state pushed by push_council_guard while it is on the stack
// 새 게임 꿈 선택: 논리 일꾼 스레드가 이 가드가 빠지길 기다리며 잔다(opening_scene). 그때의 사건 실행기.
void *opening_runner = nullptr;
// 평정 입장(평정 대사 전, PlayerReady CouncilEntry)에는 명령 메뉴 배치가 아직 없다. 그때 여는 별도 화면(모드 5)은
// 이 표식을 배치 대신 쓴다(같음 비교에만 쓰인다). 메뉴 숨김·진행 단추 떼기는 지난 평정의 묵은 포인터일 수 있어 건너뛴다.
thread_local bool dispatching_council_entry = false;
char council_entry_shrine = 0;

// 그림 교체(0xAAC9F0)는 자원만 바꾼다. 그릴 때 0xAA8E20이 읽는 모서리 좌표는 판에 따로 있다.
bool bind_canvas_image(void *pane, const NativeCanvas::Image &picture, void *resource, bool was_cropped) {
  auto *table = native_field<std::uintptr_t *>(pane, 0);
  void *drawable = reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(pane, 0, 0);
  if (!drawable)
    return false;

  auto *methods = native_field<std::uintptr_t *>(drawable, 0);
  reinterpret_cast<void (*)(void *, void *)>(methods[0x20 / 8])(drawable, resource);
  if (picture.cropped || was_cropped) {
    // 0xAFC2E0: 첫 그림 층의 왼위, 오른위, 왼아래, 오른아래. 일반 그림으로 돌아갈 때도 복원한다.
    struct Point { float u, v; };
    const Point corners[] = {
      {picture.left, picture.top}, {picture.right, picture.top},
                             {picture.left, picture.bottom}, {picture.right, picture.bottom}
    };

    const auto set_corner = reinterpret_cast<void (*)(void *, int, int, const Point *)>(table[0x50 / 8]);
    for (int i = 0; i < 4; ++i)
      set_corner(pane, 0, i, &corners[i]);
  }

  return true;
}

bool set_canvas_image(NativeCanvas &canvas, int node, int image, const char *animation_name = nullptr) {
  const auto &picture = canvas.images[image];
  void *resource = picture.resource;
  if (!resource) {
    char image_name[40];
    if (!animation_name) {
      sprintf_s(image_name, "s8_canvas_frame_%d", image);
      animation_name = image_name;
    }

    auto *context = native_field<void *>(native_field<void *>(canvas.layout.data(), 0x98), 0x10);
    resource = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        context, animation_name, static_cast<std::byte *>(picture.atlas) + 0x28, 1);
    if (!resource)
      return false;
  }

  auto &slot = canvas.nodes[node];
  if (!bind_canvas_image(slot.pane, picture, resource, slot.cropped))
    return false;

  slot.cropped = picture.cropped;
  return true;
}

// 게임의 전체 화면이 위에 떠 있는 동안 지도 판을 감춘다.
extern "C" __declspec(dllexport) void S8ShowControlledMap(bool visible) {
  if (auto map = map_view_output.load()) map->cityHidden.store(visible);
  if (!visible) covered_city_context = nullptr;
  if (!map_view_output.load() || !native_canvas || native_canvas->retired != std::chrono::steady_clock::time_point{})
    return;

  void *layout = native_canvas->layout.data();
  reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(native_field<void *>(layout, 0xA0), visible);

  // 감춘 판도 마우스를 가로채므로 누름 영역까지 줄인다.
  native_field<int>(layout, 0x28) = visible ? 1920 : 1;
  native_field<int>(layout, 0x2C) = visible ? 1080 : 1;
}

void show_game_cursor(bool show);
void hide_ui_part(std::byte *group, int id);

// SocialRecordDialog가 +0x200에 두는 SocialRecordSubMenu. 이 화면 소유의 인스턴스만
// 명령을 바꾼다. 방문 가능 여부 등을 계산하는 원작 인물 판정에는 자문을 넘기지 않는다.
bool open_advisor_menu(NativeCanvas &canvas, const int *args, bool duties) {
  auto &state = canvas.advisor;
  if (state.open || native_field<void *>(canvas_input(), 0x5C0) != canvas.layout.data())
    return false;

  const auto enable = reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x1D13860);
  auto &menu = native_field<void *>(canvas.layout.data(), 0x200);
  if (!menu) {
    menu = allocate_widget(0x1F8);
    if (!menu)
      return false;

    auto *vt = reinterpret_cast<std::uintptr_t *>(native_ui_module + 0x26DA7B0);
    native_field<std::uintptr_t *>(menu, 0) = vt;
    reinterpret_cast<int (*)(void *, int, int, void *)>(native_ui_module + 0x1C83F90)(
        menu, 0, 0, canvas.layout.data());
    auto *group = static_cast<std::byte *>(menu) + 0x140;

    // 원작 상관도는 일반 목록과 별도 버튼 목록(+0x40)을 차례로 조회한다.
    void *buttons[4]{};
    for (int id = 2; id <= 5; ++id) {
      auto &button = buttons[id - 2];
      button = reinterpret_cast<void *(*)(void *, int)>(native_ui_module + 0x1D15440)(group, id);
      if (!button)
        button = reinterpret_cast<void *(*)(void *, int)>(native_ui_module + 0x1D15980)(group, id);
      if (!button) {
        log_background(L"파벌도 상관도 보조 메뉴 버튼 조회 실패");
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1ED45C0)(canvas.layout.data() + 0x1F8);
        return false;
      }
    }

    // 업무 지정이 없는 기존 호출에서만 세 줄 틀을 두 줄로 줄인다.
    auto *records = native_field<std::byte *>(group, 0);
    const int width = native_field<int>(records, 12);
    const int pitch = native_field<int>(records, 3 * 0x60 + 8) - native_field<int>(records, 2 * 0x60 + 8);
    const int height = native_field<int>(records, 16) - (duties ? 0 : pitch);
    void *frame = native_field<void *>(native_field<void *>(group, 8), 0);
    reinterpret_cast<void (*)(void *, int, int, bool)>(native_ui_module + 0x1D161A0)(frame, width, height, true);
    reinterpret_cast<void (*)(void *, int, int, int, int)>(vt[0x230 / 8])(menu, 0, 0, width, height);
    hide_ui_part(group, 1);

    for (int id = duties ? 5 : 4; id <= 5; ++id) {
      enable(group, id, 0);
      void *button = buttons[id - 2];
      auto *methods = native_field<std::uintptr_t *>(button, 0);
      reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(button, false);
    }

    // 상관도 버튼(종류 14)은 일반 문구 설정 대상에서 빠져 있어 원작의 제목 설정을 호출한다.
    for (int id = 2; id <= (duties ? 4 : 3); ++id) {
      void *button = buttons[id - 2];
      auto *methods = native_field<std::uintptr_t *>(button, 0);
      reinterpret_cast<void (*)(void *, const wchar_t *)>(methods[0x298 / 8])(button,
          id == 2 ? L"해임" : id == 3 ? L"교체" : L"업무 지정");
    }

    enable(group, 2, 1);
    if (duties) enable(group, 4, 1);

    // 원작 인물 설명 콜백은 상관도 전용 인물 자료를 참조한다.
    using Callback = std::function<void(void *)>;
    static_assert(sizeof(Callback) == 0x40);
    auto *hover = static_cast<std::byte *>(native_field<void *>(menu, 0x1E8));
    Callback noHint = [](void *) {};
    reinterpret_cast<void (*)(void *, Callback *)>(native_ui_module + 0x10830)(hover + 0x40, &noHint);

    // 버튼 처리 중에 창을 닫지 않고, 다음 화면 갱신에서 결과를 한 번만 전달한다.
    reinterpret_cast<void (*)(void *, Callback)>(native_ui_module + 0x1D15670)(group, [&state](void *button) {
      if (state.open && button && !state.result) {
        int id = native_field<int>(button, 0x88);
        if (id == 2 || (id == 3 && state.can_replace) || id == 4)
          state.result = state.actions[id == 4 ? 3 : id - 2];
      }
    });
    // 원작처럼 입력 등록은 메뉴를 만들 때 한 번만 하고 화면을 닫을 때 뺀다.
    reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(menu, 0)[0x48 / 8])(menu);
  }

  auto *vt = native_field<std::uintptr_t *>(menu, 0);
  enable(static_cast<std::byte *>(menu) + 0x140, 3, args[2]);
  std::copy_n(args + 3, 3, state.actions);
  state.actions[3] = duties ? args[6] : 0;
  state.can_replace = args[2] != 0;
  state.left_down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  state.open = true;
  reinterpret_cast<void (*)(void *, int, int)>(vt[0x90 / 8])(menu, args[0], args[1]);
  reinterpret_cast<void (*)(void *, int)>(vt[0x108 / 8])(menu, 1);
  reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D15BC0)(native_field<void *>(menu, 0xA0), 1);
  reinterpret_cast<void (*)(void *, bool)>(vt[0x238 / 8])(menu, true);
  log_background(L"파벌도 상관도 보조 메뉴 열림");

  return true;
}

void retire_native_canvas() {
  auto &canvas = *native_canvas;
  if (canvas.retired != std::chrono::steady_clock::time_point{})
    return;

  void *layout = canvas.layout.data();
  if (void *menu = native_field<void *>(layout, 0x200); menu && canvas.keep_under_game_dialog) {
    auto *vt = native_field<std::uintptr_t *>(menu, 0);
    if (canvas.advisor.open) {
      canvas.advisor.open = false;
      if (native_field<void *>(canvas_input(), 0x5C0) == menu)
        reinterpret_cast<void (*)(void *)>(vt[0x240 / 8])(menu);
      reinterpret_cast<void (*)(void *, int)>(vt[0x108 / 8])(menu, 0);
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D15BC0)(native_field<void *>(menu, 0xA0), 0);
    }

    canvas.advisor.returning = false;
    reinterpret_cast<void (*)(void *)>(vt[0x50 / 8])(menu);
  }

  set_canvas_global_bar_hidden(canvas, false);
  title_rim_output.store(nullptr);
  clear_reform_ink();
  title_wheel_output.store(nullptr);
  title_ceremony_output.store(nullptr);
  canvas.hideOutingLoading();

  if (loading_map) {
    loading_map->command(ReleaseGraphics, 0);
    loading_map.reset();
    map_result.store(-1);
  }

  if (auto map = map_view_output.exchange(nullptr); map && map->controller.frame) {
    map->cityHidden.store(false);
    if(auto* instance=map->precipitation; instance && native_field<void*>(instance,0x28)==map.get() &&
        native_field<int>(instance,0x1c)==map->weatherEffect && (native_field<unsigned>(instance,0x70)&1)) {
      auto* manager=reinterpret_cast<void *(*)()>(native_ui_module+0xCD3B0)();
      reinterpret_cast<void (*)(void*,void*,int)>(native_ui_module+0x1635D30)(manager,instance,0);
    }

    covered_city_context = nullptr;
    log_background(L"외출 중 생략한 도시 그리기 " + std::to_wstring(skipped_city_draws.exchange(0)) +
                   L"회 / 전국도 " + std::to_wstring(covered_city_frames.exchange(0)) + L"장");
    if (map->controller.command)
      map->controller.command(ReleaseGraphics, 0);
    map_result.store(map->done.load() == 1 ? 1 : -1);
  }

  if (canvas.effect) {
    title_particle_output.store(nullptr);
    const auto offset = native_field<void *>(canvas.effect, 0x10) ? 0x1635FC0 : 0x16350E0;
    reinterpret_cast<void (*)(void *)>(native_ui_module + offset)(canvas.effect);
  }

  if (native_field<void *>(canvas_input(), 0x5C0) == layout) {
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDFB50)(layout);
    canvas.restore_shrine = !canvas.in_council;
  }

  reinterpret_cast<void *(*)(void *, void *, std::uint32_t)>(native_ui_module + 0x10DD0)(
      reinterpret_cast<void *>(native_ui_module + 0x34C8620), canvas.entry, canvas.group);
  if (std::exchange(canvas.pad_cursor_shown, false))
    show_game_cursor(false);
  canvas.retired = std::chrono::steady_clock::now();
}

// 외출 중에 저장을 불러오거나 시작 화면으로 나가면 지도 판만 남는다. 그때 걷는다.
extern "C" __declspec(dllexport) void S8StopControlledMap() {
  if ((!loading_map && !map_view_output.load()) || !native_canvas ||
      native_canvas->retired != std::chrono::steady_clock::time_point{})
    return;

  const int owner = native_canvas->owner;
  retire_native_canvas();
  dispatch_mod_event(scripting::Event::Closing, owner, -1);
}

// 화면 누름 처리에서 대화창(일람표 등)을 열 수 있게, 메뉴 누름(native_menus.inl)처럼 대화창 원천을 싣고
// 우리 처리 깃발을 켠다. 깃발이 꺼진 채 연 일람표는 줄 누름이 게임 원래 처리로 가서 곧바로 「결정」으로 닫힌다.
void dispatch_canvas_click(int owner, int action) {
  const bool active = native_ui_active.load(std::memory_order_acquire);
  if (!active) {
    std::lock_guard lock(native_ui_mutex);
    if (native_ui_publication.ready)
      native_ui_session.source = native_ui_publication;
    native_ui_active.store(true, std::memory_order_release);
  }

  dispatch_mod_event(scripting::Event::Click, owner, action);
  // 대화창이 떠 있는 동안에는 화면 갱신이 불리지 않을 수 있어 여기서 표시해 둔다(닫히면 초점을 돌려준다).
  if (!native_ui_session.frames.empty() && native_canvas && native_canvas->owner == owner)
    native_canvas->dialog_above = true;
  if (!active && native_ui_session.frames.empty() && !council_room_active())
    native_ui_active.store(false, std::memory_order_release);
}

// The game's "pressed this frame" for decide and cancel, with the option that swaps them (input +0x5F8).
bool pad_pressed(bool cancel) {
  void *state = reinterpret_cast<void *(*)()>(native_ui_module + 0xCFCA0)();
  const int button = cancel ? reinterpret_cast<int (*)()>(native_ui_module + 0x17ED4E0)()
                            : 4 + (native_field<int>(canvas_input(), 0x5F8) != 0);
  return state && reinterpret_cast<bool (*)(void *, int)>(native_ui_module + 0x17ED480)(state, button);
}

// The game's software cursor (0x1ED8AB0 +0x08). Mouse play uses the Windows cursor and keeps it hidden; in pad
// play here it is shown at the pad cursor, as the map shows its own arrow there. The game puts it at the mouse
// state every frame (0x16ABFC2, its slot 0x90); writing the mouse state made the game take it for mouse input
// and flip between pad and mouse each frame. So while shown, the layout gets a copy of its methods whose slot
// 0x90 puts it at the canvas's pad cursor (pad_x, pad_y) instead.
std::array<std::uintptr_t, 0x80> pad_cursor_methods{};
const std::uintptr_t *pad_cursor_original{};
void *pad_cursor_layout{};

void place_at_pad_cursor(void *layout, int, int) {
  const bool ours = native_canvas && native_canvas->pad_x >= 0;
  reinterpret_cast<void (*)(void *, int, int)>(pad_cursor_original[0x90 / 8])(
      layout, ours ? native_canvas->pad_x : 960, ours ? native_canvas->pad_y : 540);
}

// In pad play the game skips the software cursor's per-frame update (slot 0x28, at 0x16AC01C and 0x1ED4310)
// while 0x2C7C4DC is set, so it is never drawn even when shown. The canvas layout's own slot 0x28 gets the same
// frame argument; it runs the cursor's update too while the pad cursor is shown.
std::uint64_t canvas_layout_tick(void *layout, void *second, void *third, void *fourth) {
  const auto original = *reinterpret_cast<std::uintptr_t *>(native_ui_module + 0x271C670 + 0x28);
  const auto result =
      reinterpret_cast<std::uint64_t (*)(void *, void *, void *, void *)>(original)(layout, second, third, fourth);
  if (pad_cursor_layout && native_canvas && native_canvas->layout.data() == layout)
    reinterpret_cast<void (*)(void *, void *, void *, void *)>(pad_cursor_original[0x28 / 8])(
        pad_cursor_layout, second, third, fourth);

  return result;
}void show_game_cursor(bool show) {
  void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0x1ED8AB0)();
  void *layout = manager ? native_field<void *>(manager, 0x08) : nullptr;
  if (pad_cursor_layout && (!show || pad_cursor_layout != layout)) {
    native_field<const std::uintptr_t *>(pad_cursor_layout, 0) = pad_cursor_original;
    pad_cursor_layout = nullptr;
  }

  if (show && layout && !pad_cursor_layout) {
    pad_cursor_original = native_field<const std::uintptr_t *>(layout, 0);
    std::memcpy(pad_cursor_methods.data(), pad_cursor_original, sizeof(pad_cursor_methods));
    pad_cursor_methods[0x90 / 8] = reinterpret_cast<std::uintptr_t>(&place_at_pad_cursor);
    native_field<const std::uintptr_t *>(layout, 0) = pad_cursor_methods.data();
    pad_cursor_layout = layout;
  }

  if (manager)
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1ED8B20)(manager, show);
}

// Pad play: the left stick moves the canvas's pad cursor (layout units) the way the map moves its own (0x588)
// (0x164B270): the stick is the pad state's [state + index*16 + 0x44/0x48] (floats, up is positive) and the
// step grows the longer it is held.
void move_pad_cursor(NativeCanvas &canvas, std::int64_t &x, std::int64_t &y) {
  if (canvas.pad_x < 0) {
    // First pad frame: start where the mouse was.
    std::int64_t mx = 960, my = 540;
    game_cursor(mx, my);
    canvas.pad_x = static_cast<int>(std::clamp<std::int64_t>(mx, 0, 1919));
    canvas.pad_y = static_cast<int>(std::clamp<std::int64_t>(my, 0, 1079));
  }

  int &cursor_x = canvas.pad_x, &cursor_y = canvas.pad_y;
  if (auto *state = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0xCFCA0)()) {
    const auto index = *reinterpret_cast<std::uint32_t *>(state);
    const float sx = *reinterpret_cast<float *>(state + index * 16 + 0x44);
    const float sy = *reinterpret_cast<float *>(state + index * 16 + 0x48);
    constexpr float dead_zone = 0.2f;

    if (std::abs(sx) >= dead_zone || std::abs(sy) >= dead_zone) {
      constexpr int longest_hold = 20;
      canvas.stick_frames = std::min(canvas.stick_frames + 1, longest_hold);
      const double step = 6.0 + canvas.stick_frames * 0.8; // 6 at first, up to 22 when held
      cursor_x = std::clamp(cursor_x + static_cast<int>(std::lround(sx * step)), 0, 1919);
      cursor_y = std::clamp(cursor_y - static_cast<int>(std::lround(sy * step)), 0, 1079);
    } else {
      canvas.stick_frames = 0;
    }
  }

  x = cursor_x;
  y = cursor_y;
}

void update_native_canvas(void *city_layout) {
  if (!native_canvas)
    return;

  auto &canvas = *native_canvas;
  if (canvas.retired != std::chrono::steady_clock::time_point{}) {
    const auto elapsed = std::chrono::steady_clock::now() - canvas.retired;
    if (canvas.restore_shrine && city_layout == canvas.shrine &&
        elapsed >= std::chrono::milliseconds(15) &&
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0 && !back_held()) {
      if (!native_field<void *>(canvas_input(), 0x5C0))
        reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(canvas.shrine, 0);
      canvas.restore_shrine = false;
    }

    if (canvas.reveal_after_retire) {
      if (!reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)())
        return;
      canvas.reveal_after_retire = false;
    }

    // The removed layout no longer submits draw work. Keep its resources alive
    // for the drain interval used by the in-game layout test.
    if (elapsed < std::chrono::milliseconds(500) ||
        (canvas.restore_shrine && elapsed < std::chrono::seconds(2)))
      return;

    // 게임의 소유 항목 정리 함수가 그래픽 문맥을 받아 설명창과 메뉴를 함께 해제한다.
    if (canvas.keep_under_game_dialog && native_field<void *>(canvas.layout.data(), 0x200))
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1ED45C0)(canvas.layout.data() + 0x1F8);
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDE390)(canvas.layout.data());

    for (const auto &image : canvas.images) {
      if (--native_field<std::uint32_t>(image.atlas, 8) == 0) {
        auto *methods = native_field<std::uintptr_t *>(image.atlas, 0);
        reinterpret_cast<void (*)(void *)>(methods[3])(image.atlas);
      }
    }

    native_canvas.reset();
    return;
  }

  if (canvas.number_open || canvas.backdrop)
    return;

  // 파벌도에서 원작 종료 확인창으로 초점이 넘어가도 도시로 복귀하지 않는다.
  // 다른 배치의 갱신에서 먼저 초점을 돌려받거나 창을 닫은 입력을 다시 읽지 않는다.
  if (canvas.keep_under_game_dialog && canvas.transition != NativeCanvas::Transition::Leaving) {
    if (city_layout != canvas.shrine)
      return;

    void *focus = native_field<void *>(canvas_input(), 0x5C0);
    // 보조 메뉴를 닫은 뒤 도시 바탕(CityUILayoutRoot)이 초점을 가져갈 때가 있다. 원작 창이 아니므로
    // 도시 명령판과 같이 보고 파벌도가 초점을 되찾게 한다.
    if (focus && native_field<std::uintptr_t>(focus, 0) == native_ui_module + 0x25DEB90)
      focus = canvas.shrine;
    auto &advisor = canvas.advisor;
    if (advisor.open || advisor.returning) {
      void *layout = canvas.layout.data();
      void *menu = native_field<void *>(layout, 0x200);
      const bool left = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
      const bool held = back_held() || left || pad_pressed(true) || pad_pressed(false);

      if (advisor.returning) {
        // 닫은 입력이 풀리고 부모가 한 번 갱신될 때까지 도시와 파벌도 양쪽에 전달하지 않는다.
        // 게임의 취소 판정이 뗀 뒤 한 프레임 늦게 들어올 수 있어 두 번 연속 조용할 때까지 기다린다.
        if (held || reinterpret_cast<int (*)(int, int, int)>(native_ui_module + 0x17EDF60)(1, 1, 1) ||
            reinterpret_cast<int (*)(int, int, int)>(native_ui_module + 0x17EDF60)(0, 1, 1)) {
          advisor.quiet = 0;
          return;
        }

        if (++advisor.quiet < 2)
          return;

        advisor.returning = false;
        if (!focus || focus == canvas.shrine || focus == menu)
          reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(layout, 0);
        const int result = std::exchange(advisor.result, 0);
        log_background(result == advisor.actions[0] ? L"파벌도 상관도 메뉴 해임" :
                       result == advisor.actions[1] ? L"파벌도 상관도 메뉴 교체" :
                       result == advisor.actions[3] ? L"파벌도 업무 지정" : L"파벌도 상관도 메뉴 취소");
        dispatch_canvas_click(canvas.owner, result);

        return;
      }

      auto *vt = native_field<std::uintptr_t *>(menu, 0);
      if (focus && focus != menu && focus != layout && focus != canvas.shrine) {
        advisor.covered = true;
        return;
      }

      if (advisor.covered) {
        if (held)
          return;

        advisor.covered = false;
        if (focus != menu)
          reinterpret_cast<void (*)(void *, bool)>(vt[0x238 / 8])(menu, false);
        return;
      }

      // 메뉴 단추 누름이 원작 단추 처리까지 오지 않는다(12-18: 클릭은 메뉴 안에 떨어지나 0x1D15670 처리가 한 번도
      // 불리지 않음). 우클릭처럼 왼쪽 단추를 뗄 때 우리가 원작 배치 기록의 단추 칸(2 해임, 3 교체, 4 업무 지정)과 맞춰 본다.
      if (advisor.left_down && !left && !advisor.result) {
        std::int64_t mx = -1, my = -1;
        if (game_cursor(mx, my)) {
          auto *records = native_field<std::byte *>(static_cast<std::byte *>(menu) + 0x140, 0);
          const auto rx = mx - static_cast<std::int64_t>(native_field<float>(menu, 0x20));
          const auto ry = my - static_cast<std::int64_t>(native_field<float>(menu, 0x24));

          for (int id = 2; id <= (advisor.actions[3] ? 4 : 3); ++id) {
            auto *record = records + id * 0x60;
            const int x = native_field<int>(record, 4), y = native_field<int>(record, 8);
            if (rx >= x && rx < x + native_field<int>(record, 12) && ry >= y &&
                ry < y + native_field<int>(record, 16) &&
                (id != 3 || advisor.can_replace))
              advisor.result = advisor.actions[id == 4 ? 3 : id - 2];
          }
        }
      }

      advisor.left_down = left;
      // 상관도와 같은 취소 판정. 초점 이동 자체는 취소가 아니다.
      if (!advisor.result && (reinterpret_cast<int (*)(int, int, int)>(native_ui_module + 0x17EDF60)(1, 1, 1) ||
                              back_held() || pad_pressed(true)))
        advisor.result = advisor.actions[2];
      if (!advisor.result)
        return;

      advisor.open = false;
      advisor.returning = true;
      advisor.quiet = 0;

      // 원작(0x1C8F21F)처럼 누른 순간 닫는다. 메뉴는 입력에서 빼지 않는다: 빼면 입력 관리자가
      // 초점을 이전 자리인 도시로 돌려 도시가 취소를 받는다.
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1C922F0)(layout);
      canvas.left_down = canvas.back_down = canvas.right_cancel_pending = false;
      log_background(L"파벌도 상관도 메뉴 숨김");

      return;
    }

    if (!native_ui_session.frames.empty()) {
      canvas.dialog_above = true;
      return;
    }

    // 상관도 일람의 열림·닫힘 판정은 아래의 공용 처리에 맡긴다.
    if (canvas.game_list == 2 && focus == canvas.layout.data()) {
      canvas.game_list = 0;
      social_list_tab_limit.store(0, std::memory_order_release); // 창이 탭을 만들지 못하고 닫혀도 남기지 않는다
      canvas.dialog_above = true;
    }

    if (!canvas.game_list && canvas.dialog_above)
      canvas.game_dialog_above = true;
    // 원작이 기존 초점을 먼저 비운 뒤 다음 갱신에 확인창을 올리는 경우도 기다린다.
    if (!canvas.game_list && focus != canvas.layout.data() &&
        (!canvas.game_dialog_above || (focus && focus != canvas.shrine))) {
      if (!canvas.game_dialog_above)
        log_background(L"파벌도 원작 창에 입력 양보");
      canvas.game_dialog_above = true;
      return;
    }

    if (!canvas.game_list && canvas.game_dialog_above) {
      canvas.right_cancel_pending = false;
      if (back_held() || (GetAsyncKeyState(VK_LBUTTON) & 0x8000) || pad_pressed(true) || pad_pressed(false))
        return;

      if (focus != canvas.layout.data())
        reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(canvas.layout.data(), 0);
      canvas.dialog_above = canvas.game_dialog_above = false;
      canvas.left_down = canvas.back_down = false;
      log_background(L"파벌도 원작 창 닫힘 후 입력 복귀");

      return;
    }
  }

  if(auto map=map_view_output.load();map && map->done.load()){
    dispatch_mod_event(scripting::Event::Click,canvas.owner,-2);
    return;
  }

  if (auto map = map_view_output.load(); map && map->controller.place) {
    if(auto* instance=map->precipitation) {
      ++map->weatherFrames;
      auto* handle=native_field<void*>(instance,0x10);
      if(handle && native_field<void*>(instance,0x28)==map.get() &&
         native_field<int>(instance,0x1c)==map->weatherEffect && native_field<int>(instance,0x18)) {
        auto* body=native_field<void*>(handle,0x20);
        auto* group=body?native_field<void*>(body,0xa0):nullptr;
        auto* emitters=group?native_field<void*>(group,0x128):nullptr;
        if(auto* emitter=emitters?native_field<void*>(emitters,0):nullptr) {
          // 전장의 시점 상대 위치를 효과층의 카메라 좌표계로 옮긴다.
          const auto* camera=reinterpret_cast<const float*>(static_cast<const char*>(emitter)+0x200);
          const float x=map->rainX.load(), y=map->rainY.load()-79.39f, z=map->rainZ.load()-100.4f;
          float origin[]{0.f,0.f,0.f,1.f};
          for(int i=0;i<3;++i)
            origin[i]=camera[12+i]+camera[i]*x+camera[4+i]*y+camera[8+i]*z;
          std::memcpy(static_cast<char*>(instance)+0x60,origin,sizeof(origin));
        }

        auto* pack=body?native_field<void*>(body,0x148):nullptr;
        // 원본 폭우는 두 장을 사용한다. 공용 한 화소 그림은 합성 대상에서 제외한다.
        const int pictures=pack?native_field<int>(pack,0x20):0;

        for(int slot=0;slot<2;++slot) {
          auto* picture=pictures>slot*2?native_field<void*>(pack,0x28+slot*16):nullptr;
          const bool active=picture && native_field<unsigned short>(picture,0x30)>1;
          for(int i=0;i<2;++i)
            map->rainViews[slot*2+i].store(active?native_field<ID3D11ShaderResourceView*>(picture,8+i*8):nullptr);
        }
      } else {
        for(auto& view:map->rainViews)view.store(nullptr);
      }

      if(map->weatherFrames==90 || map->weatherFrames==360)
        log_background(L"전국도 원본 강수 그림 "+std::to_wstring(map->rainViews[0].load()!=nullptr)+
            L" · 그리기 "+std::to_wstring(map->rainDraws.load())+L" · 지도 합성 "
            +std::to_wstring(map->rainFrames.load()));
    }

    if (map->controller.command) {
      const int change=map->controller.command(FareHudChange,0);
      if(change==1 || change==2)
        dispatch_mod_event(scripting::Event::Click,canvas.owner,change==1?-4:-5);
    }

    for (const auto &item : canvas.tracked) {
      auto &node = canvas.nodes[item.node];
      int x{}, y{};
      const bool shown = canvas.page != 2 && map->controller.place(item.what, &x, &y);
      if (shown) {
        node.x = x + item.dx;
        node.y = y + item.dy;
        reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
            node.pane, static_cast<float>(node.x), static_cast<float>(node.y));
      }

      if (shown == node.hidden) {
        node.hidden = !shown;
        reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(node.pane, shown);
      }
    }

    if (map->arrived.exchange(false)) {
      dispatch_mod_event(scripting::Event::Click, canvas.owner, -3);
      return;
    }
  }

  if (!canvas.moves.empty()) {
    const auto now = std::chrono::steady_clock::now();
    for (auto &move : canvas.moves) {
      const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - move.start).count();
      const float left = elapsed >= move.milliseconds ? 0.0f : 1.0f - static_cast<float>(elapsed) / move.milliseconds;

      // Slow at both ends (3t^2 - 2t^3): a start as gentle as the stop.
      const float passed = 1.0f - left, progress = passed * passed * (3.0f - 2.0f * passed);
      auto &node = canvas.nodes[move.node];
      const float x = move.from_x + (move.to_x - move.from_x) * progress;
      const float y = move.from_y + (move.to_y - move.from_y) * progress;
      node.x = std::lround(x);
      node.y = std::lround(y);

      // A pane's size is two words at +0xF0, which its picture is stretched over; the game's own width
      // setter (0x1D15CA0) writes them and then places the pane again, as the move below does.
      if (move.sized) {
        native_field<std::uint16_t>(node.pane, 0xF0) =
            static_cast<std::uint16_t>(std::lround(move.from_width + (node.width - move.from_width) * progress));
        native_field<std::uint16_t>(node.pane, 0xF2) =
            static_cast<std::uint16_t>(std::lround(move.from_height + (node.height - move.from_height) * progress));
      }

      reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(node.pane, x, y);
      if (left == 0.0f) {
        move.milliseconds = 0;
        if (move.end_image >= 0)
          set_canvas_image(canvas, move.node, move.end_image);
      }
    }

    std::erase_if(canvas.moves, [](const auto &move) { return move.milliseconds == 0; });
  }

  if (canvas.passive) {
    if (city_layout != canvas.shrine)
      return;
    // 시작 메뉴 위에서만 보인다: 편집 같은 하위 메뉴가 초점을 가져가면 숨긴다.
    const bool focused = native_field<void *>(canvas_input(), 0x5C0) == canvas.shrine;
    if (focused != canvas.passive_shown) {
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
          native_field<void *>(canvas.layout.data(), 0xA0), focused);
      canvas.passive_shown = focused;
    }
  } else if (const auto map = map_view_output.load();
             map && map->controller.command && map->controller.command(GameWindow, 0)) {
    // 외출 지도 위에 게임이 연 창(의뢰 목록, 상단 단추의 화면)은 초점을 가져가지 않는 것도 있다.
    canvas.dialog_above = true;
    return;
  } else if (canvas.transition != NativeCanvas::Transition::Leaving &&
             ((map && canvas.dialog_above) || native_field<void *>(canvas_input(), 0x5C0) != canvas.layout.data())) {
    // 게임 일람이 떠 있다. 닫힘 알림이 없어 초점으로 본다: 초점이 일람으로 가면 2, 그 뒤 초점이 비거나
    // 화면을 연 메뉴로 돌아가면 닫힌 것이다(일람 안의 상세 창 등 다른 곳이면 아직 열린 것으로 둔다).
    if (canvas.game_list) {
      void *focus = native_field<void *>(canvas_input(), 0x5C0);
      if (canvas.game_list == 1 && focus && focus != canvas.shrine)
        canvas.game_list = 2;
      else if (canvas.game_list == 2 && (!focus || focus == canvas.shrine)) {
        canvas.game_list = 0;
        canvas.dialog_above = true;
      }
      return;
    }

    // 우리 대화창(일람표 등)이 위에 뜨면 초점이 그리로 가지만 화면은 남긴다. 닫히면 단추를 뗀 뒤 초점을 돌려준다.
    if (!native_ui_session.frames.empty()) {
      canvas.dialog_above = true;
      return;
    }

    if (canvas.dialog_above) {
      if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0)
        return;

      canvas.dialog_above = false;
      // 일람을 닫은 취소 단추가 아직 눌려 있으면 화면이 그것을 새 취소로 받아 닫히지 않게 한다.
      canvas.back_down = back_held();
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(canvas.layout.data(), 0);

      return;
    }

    // In the council the pad moves the focus to the command button list behind (CmnCommandButtonListLayout).
    // While the council's state is held under ours that list does nothing, so the focus is taken back.
    if (council_guard) {
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(canvas.layout.data(), 0);
      return;
    }

    const int owner = canvas.owner;
    retire_native_canvas();
    dispatch_mod_event(scripting::Event::Closing, owner, -1);

    return;
  }

  // 게임 일람이 닫히며 초점을 스스로 돌려주었다.
  if (canvas.game_list == 2) {
    canvas.game_list = 0;
    canvas.back_down = back_held();
    return;
  }

  if (city_layout != canvas.shrine || canvas.transition == NativeCanvas::Transition::Prepared)
    return;

  if (canvas.transition == NativeCanvas::Transition::Darkening) {
    if (!reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFD20)())
      return;

    if (loading_map) {
      // 원작 1BDAF00의 인물 선정과 표시 순서. 암전은 외출 전환이 이미 맡고 있다.
      auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
      auto **states = native_field<void **>(manager, 0x20);
      const auto count = native_field<std::size_t>(manager, 0x10);

      for (size_t i=0; i<count; ++i) {
        if (native_field<std::uintptr_t>(states[i],0)!=native_ui_module+0x26CF608) continue;

        auto *screen = native_field<void *>(states[i],0x478);
        if (!screen || native_field<std::uintptr_t>(screen,0)!=native_ui_module+0x271BD88 ||
            (native_field<unsigned>(screen,0x40)&3)==3) break;

        reinterpret_cast<void (*)(void *,int)>(native_ui_module+0x1EBD660)(screen,0);
        if (!native_field<unsigned short>(screen,0x1A0)) break;

        reinterpret_cast<void (*)(void *,std::uintptr_t)>(native_ui_module+0x1ED8320)(
            screen,*reinterpret_cast<std::uintptr_t *>(native_ui_module+0x2117458));
        reinterpret_cast<void (*)(void *)>(native_ui_module+0x1EBDEE0)(native_field<void *>(screen,0x1B8));
        reinterpret_cast<void (*)(void *,int)>(native_ui_module+0x1EBBE50)(screen,1);
        canvas.outingLoading=screen;
        log_background(L"외출 원작 로딩 화면 표시");
        break;
      }
    }

    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        native_field<void *>(canvas.layout.data(), 0xA0), true);
    // 그림과 먹은 검은 동안 이미 걸려 있었다: 밝아지는 때를 시작으로 삼는다.
    restart_reform_ink_clock();
    canvas.frame_start = std::chrono::steady_clock::now();
    canvas.transition = NativeCanvas::Transition::Revealing;

    return;
  }

  // 상관도처럼 검게 덮은 뒤 닫고, 아래 화면이 밝아지는 것은 닫힌 판이 마저 돌린다.
  if (canvas.transition == NativeCanvas::Transition::Leaving) {
    if (!reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFD20)())
      return;

    retire_native_canvas();
    canvas.reveal_after_retire = true;
    return;
  }

  if (canvas.transition == NativeCanvas::Transition::Revealing) {
    if (!reinterpret_cast<bool (*)()>(native_ui_module + 0x1BDFC90)())
      return;

    canvas.transition = NativeCanvas::Transition::None;
    canvas.left_down = false;
    canvas.back_down = back_held();
  }

  if (loading_map) {
    // 준비 화면을 먼저 내보내고, 배경 작업이 끝날 때까지 게임의 갱신을 막지 않는다.
    if (canvas.outingLoading && std::chrono::steady_clock::now() - canvas.frame_start < std::chrono::milliseconds(1100))
      return;

    {
      std::scoped_lock lock(prepared_map.lock);
      if (prepared_map.working) return;
    }

    auto controller = *loading_map;
    loading_map.reset();
    starting_map = &controller;
    dispatch_mod_event(scripting::Event::Click, canvas.owner, -6);
    starting_map = nullptr;
    canvas.hideOutingLoading();

    if (!map_view_output.load()) {
      if (!map_result.load()) controller.command(ReleaseGraphics, 0);
      map_result.store(-1);
      if (canvas.retired == std::chrono::steady_clock::time_point{}) retire_native_canvas();
    }

    return;
  }

  if (!canvas.frames.empty()) {
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - canvas.frame_start).count();
    const auto last = static_cast<int>(canvas.frames.size()) - 1;
    const auto frame =
        static_cast<int>((std::min)(elapsed / canvas.frame_period, static_cast<decltype(elapsed)>(last)));
    if (frame != canvas.displayed_frame) {
      if (canvas.frames[frame] != canvas.frames[canvas.displayed_frame])
        set_canvas_image(canvas, canvas.animated_node, canvas.frames[frame]);
      for (const auto &layer : canvas.synchronized_layers)
        set_canvas_image(canvas, layer.node, layer.frames[frame], nullptr);
      canvas.displayed_frame = frame;
    }

    if (frame == last) {
      canvas.frames.clear();
      canvas.synchronized_layers.clear();
      dispatch_mod_event(scripting::Event::CanvasAnimationEnded, canvas.owner, canvas.animated_node);

      return;
    }
  }

  if (canvas.blink_node >= 0 && canvas.nodes[canvas.blink_node].page == canvas.page) {
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - canvas.blink_start).count();
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        canvas.nodes[canvas.blink_node].pane, (elapsed / canvas.blink_period) % 2 == 0);
  }

  if (!canvas.loop_frames.empty() && canvas.nodes[canvas.loop_node].page == canvas.page) {
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - canvas.loop_start).count();
    const auto frame = static_cast<int>((elapsed / canvas.loop_period) % canvas.loop_frames.size());
    if (frame != canvas.loop_frame) {
      char name[40];
      sprintf_s(name, "s8_canvas_loop_%d", canvas.loop_frames[frame]);
      if (set_canvas_image(canvas, canvas.loop_node, canvas.loop_frames[frame], name))
        canvas.loop_frame = frame;
    }
  }

  if (canvas.passive)
    return;

  for (std::size_t index = 0; index < canvas.sliders.size(); ++index) {
    auto &slider = canvas.sliders[index];
    const bool shown = slider.page < 0 || slider.page == canvas.page || slider.page == canvas.overlay_page;
    place_native_slider(slider.control, canvas.layout.data());
    if (handle_native_slider_input(slider.control, shown))
      dispatch_mod_event(scripting::Event::SliderChanged, canvas.owner, static_cast<int>(index));
  }

  HWND window = GetForegroundWindow();
  DWORD pid = 0;
  GetWindowThreadProcessId(window, &pid);
  if (pid != GetCurrentProcessId())
    return;

  const bool left = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  const bool right = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
  const bool back = right || (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
  bool click = !left && canvas.left_down;
  bool cancel = back && !canvas.back_down;
  canvas.left_down = left;
  canvas.back_down = back;

  const bool pad = native_field<int>(canvas_input(), 0x550) == 1;
  // 파벌도에서는 오른쪽 단추를 뗀 뒤 한 번만 닫는다. 누른 채로 도시나 다음 판에 넘기지 않는다.
  if (canvas.keep_under_game_dialog) {
    if (right) {
      canvas.right_cancel_pending |= cancel;
      canvas.left_down = false;
      return;
    }

    if (std::exchange(canvas.right_cancel_pending, false)) {
      cancel = true;
      log_background(L"파벌도 우클릭 해제 후 뒤로 한 번 전달");
    }
  }

  cancel = cancel || pad_pressed(true);
  if (pad)
    click = pad_pressed(false);

  // Shown again every pad frame: the decide button hides it.
  if (pad || std::exchange(canvas.pad_cursor_shown, false))
    show_game_cursor(pad);
  canvas.pad_cursor_shown = pad;
  if (cancel) {
    dispatch_mod_event(scripting::Event::Click, canvas.owner, -1);
    return;
  }

  std::int64_t x = 0, y = 0;
  if (pad)
    move_pad_cursor(canvas, x, y);
  else if (!game_cursor(x, y))
    return;
  if (auto map = map_view_output.load(); map && map->controller.pick) {
    const bool inside = x >= 0 && x < 1920 && y >= 0 && y < 1080;
    map->cursor.store(inside ? int(x) | (int(y) << 16) : -1);
    const bool on_button = std::any_of(canvas.nodes.begin(), canvas.nodes.end(), [&](const auto &node) {
      return !node.hidden && node.action >= 0 && (node.page < 0 || node.page == canvas.page) && x >= node.x &&
             x < node.x + node.width && y >= node.y && y < node.y + node.height;
    });
    if (click && inside && canvas.page == 0 && !on_button) {
      dispatch_canvas_click(canvas.owner, map->controller.pick(int(x), int(y)) ? 2 : 3);
      return;
    }
  }

  if (!canvas.moving_hits.empty()) {
    const int offset = static_cast<int>(std::lround((960 - std::clamp<std::int64_t>(x, 0, 1920)) * 0.015));
    const int lift = static_cast<int>(std::lround(
        (540 - std::clamp<std::int64_t>(y, 200, 540)) * static_cast<double>(parallax_lift) / 340));
    if (offset != canvas.parallax_x || lift != canvas.parallax_y) {
      canvas.parallax_x = offset;
      canvas.parallax_y = lift;
      for (const auto &node : canvas.nodes)
        if (node.parallax)
          reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
              node.pane, static_cast<float>(node.x + offset), static_cast<float>(node.y + lift));
    }
  }

  int action = -1;
  for (const auto &node : canvas.nodes) {
    const auto local_x = x - (node.parallax ? canvas.parallax_x : 0);
    const auto local_y = y - (node.parallax ? canvas.parallax_y : 0);
    if (node.hidden || node.action < 0 ||
        (canvas.overlay_page >= 0 ? node.page != canvas.overlay_page : (node.page >= 0 && node.page != canvas.page)) ||
        local_x < node.x || local_x >= node.x + node.width || local_y < node.y || local_y >= node.y + node.height)
      continue;

    action = node.action;
    break;
  }

  if (action < 0) {
    for (const auto &area : canvas.hit_areas) {
      if (x >= area.x && x < area.x + area.width && y >= area.y && y < area.y + area.height) {
        action = area.action;
        break;
      }
    }
  }

  if (action < 0) {
    const auto local_x = x - canvas.parallax_x;
    const auto local_y = y - canvas.parallax_y;
    std::int64_t closest{};

    for (const auto &area : canvas.moving_hits) {
      if (local_x < area.x || local_x >= area.x + area.width || local_y < area.y || local_y >= area.y + area.height)
        continue;

      const auto dx = (local_x - area.x) * 2 - area.width;
      const auto dy = (local_y - area.y) * 2 - area.height;
      const auto distance = dx * dx + dy * dy;
      if (action < 0 || distance < closest) {
        action = area.action;
        closest = distance;
      }
    }
  }

  if (action != std::exchange(canvas.hovered_action, action))
    dispatch_mod_event(scripting::Event::Select, canvas.owner, action);
  if (click && action >= 0)
    dispatch_canvas_click(canvas.owner, action);
}

// The update of an overlay's own layout (CmnMenuLayout slot 0x20), see Open.
std::uint64_t overlay_layout_update(void *layout, void *second, void *third, void *fourth) {
  const auto original = *reinterpret_cast<std::uintptr_t *>(native_ui_module + 0x271C670 + 0x20);
  const auto result =
      reinterpret_cast<std::uint64_t (*)(void *, void *, void *, void *)>(original)(layout, second, third, fourth);
  if (native_canvas && native_canvas->over_dialog && native_canvas->layout.data() == layout)
    update_native_canvas(native_canvas->shrine);

  return result;
}

void *current_council_command_layout();

// The layout's node list has a fixed capacity, and the game's node constructors fail when it is full
// (the 51st picture node used to crash the game). Slot 0x60 adds that many entries (it does not grow
// *to* a size), and the capacity (slot 0x20) is a 16-bit count. Keep a margin ahead of the count, so
// that constructors that make several nodes at once (sliders, game sprites) also fit, without letting
// the capacity wrap past 65535.
void reserve_canvas_nodes(void *layout) {
  constexpr std::size_t margin = 32;
  auto *context = native_field<void *>(native_field<void *>(layout, 0x98), 0x10);
  auto *nodes = static_cast<std::byte *>(context) + 0x18;
  auto *table = native_field<std::uintptr_t *>(nodes, 0);
  const auto count = reinterpret_cast<std::size_t (*)(void *)>(table[0x18 / 8])(nodes);
  const std::size_t capacity = reinterpret_cast<std::uint16_t (*)(void *)>(table[0x20 / 8])(nodes);
  if (count + margin > capacity && count + margin <= UINT16_MAX)
    reinterpret_cast<void (*)(void *, std::size_t)>(table[0x60 / 8])(nodes, count + margin - capacity);
}

// 전역 지방이라 외출을 막는지. 성문 메뉴를 만들 때 모드에 묻고(OutingBlockQuery), 마우스 올림·누름은 이 값을 쓴다.
bool outing_blocked_by_campaign = false;

// 상관도(SocialRecordDialog)의 일람 단추(1C91DB0, 장수 쪽)와 같게 정보 일람을 띄운다. 묶음(5838C0 이 583B60 에 풀어 넘김):
// +0 장수 목록, +0x18·+0x58 콜백 둘(std::function), +0x9C 6, +0xA0 1, +0xA4 탭 묶음 0x9D(관련·관계·상황·개인·전법·특기),
// +0xB8 1, +0xB9 1(상관도에서 연 일람). 583B60 은 목록을 베껴 창을 등록하고 곧바로 돌아온다.
// 콜백 둘은 상관도처럼 비워 둔다: 둘째는 창이 열릴 때 줄마다 불렸다(12-18 기록), 닫힘 알림이 아니다.
std::int64_t open_social_list(NativeCanvas &canvas, const std::uint16_t *ids, std::size_t count, bool valid) {
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  if (!valid || count > 1000 || canvas.game_list == 2 || canvas.passive)
    return -1;
  if (!root)
    return -8;

  struct Node {
    void *officer;
    Node *next;
  };

  std::vector<Node> nodes;
  for (std::size_t i = 0; i < count; ++i)
    if (void *officer =
      ids[i] && ids[i] < 0x1450 ? native_field<void *>(root, 0x21BDF0 + std::size_t{ids[i]} * 8) : nullptr)
      nodes.push_back({officer, nullptr});
  if (nodes.empty())
    return -1;

  for (std::size_t i = 0; i + 1 < nodes.size(); ++i)
    nodes[i].next = &nodes[i + 1];
  std::array<std::uintptr_t, 2> list{native_ui_module + 0x2578A30, 0};
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10D10)(list.data());
  Node *first = nodes.data(), *end = nullptr;
  reinterpret_cast<void (*)(void *, void *, void *)>(native_ui_module + 0x30340)(list.data(), &first, &end);

  const auto handle = list[1];

  struct alignas(16) Request {
    void *list;
    std::uint64_t unused[2];
    std::function<void(void *)> first, second;

    std::int32_t zero, six, one, tabs;
    std::uint64_t a8, b0;
    std::uint8_t b8, social, pad[2];
    std::int32_t bc;
  } request{list.data(), {}, {}, {}, 0, 6, 1, 0x9D, 0, 0, 1, 1, {}, 0};

  static_assert(offsetof(Request, first) == 0x18 && offsetof(Request, second) == 0x58 &&
      sizeof(std::function<void(void *)>) == 0x40);
  static_assert(offsetof(Request, zero) == 0x98 && offsetof(Request, tabs) == 0xA4 && offsetof(Request, b8) == 0xB8 &&
                offsetof(Request, bc) == 0xBC);
  canvas.game_list = 1;
  social_list_tab_limit.store(1, std::memory_order_release);
  reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x5838C0)(
      reinterpret_cast<void *(*)()>(native_ui_module + 0xD8F60)(), &request);

  // 창이 목록을 베꼈다. 핸들이 그대로일 때만 지운다(officer_choice_services 의 같은 주의).
  if (list[0] == native_ui_module + 0x2578A30 && list[1] && list[1] == handle)
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10A20)(list.data());
  return 0;
}

std::int64_t invoke_canvas(std::uint64_t target, std::int64_t command, void *data, std::uint32_t bytes) {
  if (!target || target > INT_MAX)
    return -1;

  // 46 = OutingBlockQuery 의 답: 외출을 막는다(int 1) / 연다(0). 화면이 없어도 된다.
  if (command == 46) {
    if (!data || bytes != sizeof(int))
      return -1;
    outing_blocked_by_campaign = *static_cast<const int *>(data) != 0;
    return 0;
  }

  // 45 = 외출 지도 자원을 미리 만들어 두라는 부탁(지도 파일 경로, UTF-16, 끝 0 포함). 화면이 없어도 된다.
  if (command == 45) {
    if (!data || bytes < 2 * sizeof(wchar_t) || bytes % sizeof(wchar_t) ||
        static_cast<const wchar_t *>(data)[bytes / sizeof(wchar_t) - 1])
      return -1;
    // 예전 호출의 대상 1은 기본 품질, 2~5는 하·중·상·최상이다.
    if (target > 5) return -1;

    const auto grade = target == 1 ? map_view_detail::Grade::Medium : static_cast<map_view_detail::Grade>(target - 2);
    request_map_prepare(std::wstring(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t) - 1), grade);
    return 0;
  }

  if (command == 0) {
    if ((data || bytes) && (!data || bytes != sizeof(int) || *static_cast<int *>(data) < 1 ||
                            *static_cast<int *>(data) > 7))
      return -1;

    const int requested = data ? *static_cast<int *>(data) : 0;
    const int mode = requested == 7 ? 1 : requested;

    const auto unavailable = [mode](const wchar_t *reason) -> std::int64_t {
      if (mode == 4 || mode == 5)
        log_background(std::wstring(L"평정 기법 화면 열기 실패: ") + reason);
      return -8;
    };

    // 3 = over one of our dialogs: the one case where a dialog must be open.
    if (native_canvas)
      return unavailable(L"기존 화면이 열려 있음");
    if (native_ui_session.frames.empty() != (!data || *static_cast<int *>(data) != 3))
      return unavailable(L"대화창 상태");

    void *input = canvas_input();
    auto *shrine = mode == 4 || mode == 5 ? current_council_command_layout() : native_field<void *>(input, 0x5C0);
    if (mode == 5 && !shrine && dispatching_council_entry)
      shrine = &council_entry_shrine;
    auto *group = native_field<const std::uint32_t *>(input, 0x40);
    const auto shrine_class = mode == 2 ? title_menu_layout_class : 0x25E5250;
    if (!group)
      return unavailable(L"그림을 올릴 묶음 없음");
    if (!shrine && mode != 6)
      return unavailable(L"입력을 받는 배치 없음");
    if (
        (mode < 3 && native_field<std::uintptr_t>(shrine, 0) != native_ui_module + shrine_class))
      return unavailable(L"시작 명령 불일치");

    auto canvas = std::make_unique<NativeCanvas>();
    canvas->owner = static_cast<int>(target);
    canvas->keep_under_game_dialog = requested == 7;
    canvas->shrine = shrine;

    // 5 = 평정 위 별도 화면: 1 처럼 숨겨 두었다가 RevealWithFade 로 검게 덮고 드러낸다.
    if (mode == 1 || mode == 5)
      canvas->transition = NativeCanvas::Transition::Prepared;
    canvas->passive = mode == 2 || mode == 3 || mode == 6;
    canvas->backdrop = mode == 6;
    canvas->in_council = mode == 4 || mode == 5;
    canvas->over_dialog = mode == 3;
    canvas->group = *group;

    int over_layer = native_ui_session.frames.empty() ? 0 : native_ui_session.frame().input_layer + 1;
    // 5 = 별도 화면: 평정 화면(3층)의 알림 표시 등이 위에 비치지 않게 그보다 높은 층에 올린다.
    // 대화창(6층)보다는 아래라 이 화면에서 띄운 확인창은 위에 온다.
    if (mode == 5) {
      over_layer = 0;
      for (const int layer : {5, 4})
        if (const auto *above =
          native_field<const std::uint32_t *>(input, 0x10 * (static_cast<std::size_t>(layer) + 1))) {
          canvas->group = *above;
          over_layer = layer;
          break;
        }

      log_background(L"평정 기법 화면 층: " + std::to_wstring(over_layer));
    }

    // 6 = 뒷배경: 게임 창의 단추(결과창 「다음」 등)가 가려지지 않게 가장 아래 층에 깐다(3층에 깔면 가렸다).
    if (mode == 6)
      for (const int layer : {0, 1, 2})
        if (const auto *below =
          native_field<const std::uint32_t *>(input, 0x10 * (static_cast<std::size_t>(layer) + 1))) {
          canvas->group = *below;
          break;
        }

    if (mode == 3) {
      const auto *above = over_layer < 0x1A ?
          native_field<const std::uint32_t *>(input, 0x10 * (static_cast<std::size_t>(over_layer) + 1)) : nullptr;
      if (!above)
        return -8;
      canvas->group = *above;
    }

    canvas->left_down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    canvas->back_down = back_held();
    void *layout = canvas->layout.data();
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDF000)(layout);

    std::memcpy(canvas->methods.data(), reinterpret_cast<const void *>(native_ui_module + 0x271C670),
                sizeof(canvas->methods));
    canvas->methods[0x278 / sizeof(void *)] = native_ui_module + 0xB8E0;
    canvas->methods[0x28 / sizeof(void *)] = reinterpret_cast<std::uintptr_t>(&canvas_layout_tick);

    // Over a dialog nothing else runs every frame for this canvas: its own layout's update (slot 0x20) does.
    if (mode == 3)
      canvas->methods[0x20 / sizeof(void *)] = reinterpret_cast<std::uintptr_t>(&overlay_layout_update);
    native_field<std::uintptr_t *>(layout, 0) = canvas->methods.data();
    if (!reinterpret_cast<int (*)(void *, int, int, int, int, void *, int)>(native_ui_module + 0x1EDF550)(
            layout, 0, 0, 1920, 1080, nullptr, 0)) {
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDE390)(layout);
      return unavailable(L"화면 배치 생성");
    }

    // 묶음 맨 뒤 배치의 영역이 마우스를 가져간다. 덧그림은 그리기만 하므로 영역을 1x1로 줄여
    // 시작 메뉴가 입력을 받게 한다(그림 위치에는 영향이 없다).
    if (canvas->passive) {
      native_field<int>(layout, 0x28) = 1;
      native_field<int>(layout, 0x2C) = 1;
    }

    auto *context = native_field<std::byte *>(native_field<void *>(layout, 0x98), 0x10);
    auto *resources = context + 0xB8;
    auto *resource_methods = native_field<std::uintptr_t *>(resources, 0);

    // Grow before image panes can retain pointers to registry entries.
    constexpr std::size_t canvas_resource_capacity = 1024;
    reinterpret_cast<void (*)(void *, std::size_t)>(resource_methods[0x68 / sizeof(void *)])(
        resources, canvas_resource_capacity);
    if (native_field<std::size_t>(resources, 0x28) < canvas_resource_capacity) {
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDE390)(layout);
      return unavailable(L"그림 자원 공간 확보");
    }

    canvas->entry = reinterpret_cast<void *(*)(void *, std::uint32_t, std::uint8_t)>(native_ui_module + 0x11050)(
        reinterpret_cast<void *>(native_ui_module + 0x34C8620), canvas->group, 1);
    if (!canvas->entry) {
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDE390)(layout);
      return unavailable(L"그림 묶음 등록");
    }

    native_field<void *>(canvas->entry, 0) = layout;
    if (mode == 3 || (mode == 5 && over_layer))
      reinterpret_cast<void (*)(void *, int)>(canvas->methods[0x80 / sizeof(void *)])(layout, over_layer);
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        native_field<void *>(layout, 0xA0), mode != 1 && mode != 5);
    if (!canvas->passive)
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(layout, 0);

    const bool guard = canvas->in_council && !canvas->passive;
    native_canvas = std::move(canvas);
    if (guard)
      push_council_guard();

    return 0;
  }

  if (!native_canvas || native_canvas->owner != target ||
      native_canvas->retired != std::chrono::steady_clock::time_point{})
    return command == 5 && !data && !bytes ? 0 : -8;

  auto &canvas = *native_canvas;
  void *layout = canvas.layout.data();

  if (command == 35 || command == 37) {
    if (!data || bytes != sizeof(NativeCanvas::HitArea))
      return -1;
    (command == 37 ? canvas.moving_hits : canvas.hit_areas)
        .push_back(*static_cast<const NativeCanvas::HitArea *>(data));
    return 0;
  }

  if (command == 24) {
    if (!data || bytes != sizeof(int))
      return -1;
    set_canvas_global_bar_hidden(canvas, *static_cast<const int *>(data) != 0);
    return 0;
  }

  if (command == 12) {
    if (data || bytes || canvas.transition != NativeCanvas::Transition::Prepared)
      return -1;

    if (starting_map && !map_view_output.load()) loading_map = *starting_map;
    canvas.transition = NativeCanvas::Transition::Darkening;
    return 0;
  }

  if (command == 5) {
    if (data || bytes)
      return -1;
    retire_native_canvas();
    return 0;
  }

  if (command == 39) {
    if (data || bytes || canvas.transition != NativeCanvas::Transition::None)
      return -1;

    canvas.transition = NativeCanvas::Transition::Leaving;
    canvas.leaving_since = std::chrono::steady_clock::now();
    return 0;
  }

  if (command == 1 || command == 10) {
    // 무압축 4096x2048(32MiB)에 머리말(56바이트)이 붙은 꿈 선택 카드 묶음까지 받는다.
    if (!data || bytes < 56 || bytes > 32 * 1024 * 1024 + 4096 || std::memcmp(data, "GT1G0600", 8) ||
        native_field<std::uint32_t>(data, 8) != bytes || native_field<std::uint32_t>(data, 16) != 1)
      return -1;

    struct { std::uintptr_t methods; const void *data; std::uint64_t size, position; } stream{
        native_ui_module + 0x271FA68, data, bytes, 0
    };

    pungun_atlas::Scope source(canvas.atlas_pages,data,static_cast<UINT>(bytes));
    auto *atlas = reinterpret_cast<void *(*)(void *, void *, int, int)>(native_ui_module + 0x78E8D0)(
        *reinterpret_cast<void **>(native_ui_module + 0x2EA6880), &stream, 0, INT_MAX);
    if (!atlas)
      return -8;

    NativeCanvas::Image loaded{atlas,nullptr};
    if (auto *i=source.applied; i && i->pw) {
      const auto &r=i->regions.front();
      loaded={
        atlas,nullptr,float(r.u)/i->pw,float(r.v)/i->ph,
              float(r.u+r.w)/i->pw,float(r.v+r.h)/i->ph,true
      };
    }

    if (command == 10) {
      canvas.images.push_back(loaded);
      return static_cast<std::int64_t>(canvas.images.size() - 1);
    }

    auto *context = native_field<void *>(native_field<void *>(layout, 0x98), 0x10);
    char name[40];
    sprintf_s(name, "s8_canvas_%zu", canvas.images.size());
    auto *resource = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        context, name, static_cast<std::byte *>(atlas) + 0x28, 1);
    loaded.resource=resource;
    canvas.images.push_back(loaded);

    return resource ? static_cast<std::int64_t>(canvas.images.size() - 1) : -8;
  }

  // 묶음 그림은 하나만 등록하고 각 영역의 좌표는 판에 연결할 때 적용한다.
  if (command == 47) {
    struct Region { int image; float left, top, right, bottom; };
    if (!data || bytes != sizeof(Region))
      return -1;

    const auto region = *static_cast<const Region *>(data);
    if (static_cast<std::size_t>(region.image) >= canvas.images.size() || region.left < 0 || region.top < 0 ||
        region.right > 1 || region.bottom > 1 || region.left >= region.right || region.top >= region.bottom)
      return -1;

    const auto &source = canvas.images[region.image];
    ++native_field<std::uint32_t>(source.atlas, 8); // 지울 때 그림마다 하나씩 줄인다
    canvas.images.push_back({source.atlas, source.resource, region.left, region.top, region.right,
        region.bottom, true});

    return static_cast<std::int64_t>(canvas.images.size() - 1);
  }

  if (command == 49) {
    if (!canvas.keep_under_game_dialog || !data || (bytes != 6 * sizeof(int) && bytes != 7 * sizeof(int)))
      return -1;
    return open_advisor_menu(canvas, static_cast<const int *>(data), bytes == 7 * sizeof(int)) ? 0 : -1;
  }

  // 48 = 상관도 일람(InfoListDlgBaseFromSocialRecord<PersonData>)을 주어진 장수만으로 띄운다(장수 번호 u16 배열).
  if (command == 48)
    return open_social_list(canvas, static_cast<const std::uint16_t *>(data), bytes / sizeof(std::uint16_t),
                            data && bytes && bytes % sizeof(std::uint16_t) == 0);

  if (command == 2 || command == 36) {
    struct Spec { int x, y, width, height, page, action, image, font, palette; };
    if (!data || bytes < sizeof(Spec))
      return -1;

    auto spec = *static_cast<const Spec *>(data);
    // 글자 크기에 더한 이 값은 칸 한가운데 맞춤이다(없으면 왼쪽 위).
    constexpr int centered_text = 0x100;
    const bool centered = spec.image < 0 && spec.font >= 0 && (spec.font & centered_text);
    if (centered)
      spec.font &= ~centered_text;

    // 시차 칸은 좌우로 움직이므로 가장자리가 비지 않게 화면 양옆으로 parallax_margin 까지 넘칠 수 있다.
    const int margin = command == 36 ? parallax_margin : 0;
    if (spec.x < -margin || spec.y < 0 || spec.width < 1 || spec.height < 1 ||
        spec.width > 1920 + 2 * margin || spec.height > 1080 || spec.x > 1920 + margin - spec.width ||
        spec.y > 1080 - spec.height ||
        spec.page < -1 || spec.action < -1 || spec.image < -1 || spec.font < 0 || spec.font > 127)
      return -1;

    void *node;
    auto reserve_node = [&] { reserve_canvas_nodes(layout); };
    if (spec.image >= 0) {
      if (bytes != sizeof(Spec) || static_cast<std::size_t>(spec.image) >= canvas.images.size() ||
          !canvas.images[spec.image].resource)
        return -1;

      reserve_node();
      node =reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
          layout, spec.x + (command == 36 ? canvas.parallax_x : 0), spec.y + (command == 36 ? canvas.parallax_y : 0),
          spec.width, spec.height, 0x475);
      if (!node)
        return -8;

      const auto &picture = canvas.images[spec.image];
      if (!bind_canvas_image(node, picture, picture.resource, false))
        return -8;
    } else {
      auto *text = reinterpret_cast<const wchar_t *>(static_cast<const std::byte *>(data) + sizeof(Spec));
      const auto length = (bytes - sizeof(Spec)) / sizeof(wchar_t);
      if (!length || bytes != sizeof(Spec) + length * sizeof(wchar_t) || text[length - 1] != L'\0')
        return -1;

      reserve_node();
      node = reinterpret_cast<void *(*)(void *, int, int, int, int, const wchar_t *)>(native_ui_module + 0x1EDAB20)(
          layout, spec.x, spec.y, spec.width, spec.height, text);
      if (!node)
        return -8;

      reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module + 0x1D13550)(
          node, (static_cast<std::uint64_t>(spec.font) << 25) | (centered ? 0x10 : 1));
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(node, spec.palette);
    }

    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        node, spec.page < 0 || spec.page == canvas.page);
    canvas.nodes.push_back({node, spec.x, spec.y, spec.width, spec.height, spec.page, spec.action, spec.image < 0,
                            false, command == 36, false, spec.image >= 0 && canvas.images[spec.image].cropped});
    return static_cast<std::int64_t>(canvas.nodes.size() - 1);
  }

  if (command == 3) {
    if (!data || (bytes != sizeof(int) && bytes != 2 * sizeof(int)) || *static_cast<const int *>(data) < 0)
      return -1;

    const int previous_overlay = canvas.overlay_page;
    const bool overlay_only = bytes == 2 * sizeof(int) && canvas.page == *static_cast<const int *>(data);
    if (canvas.page != *static_cast<const int *>(data)) {
      canvas.frames.clear();
      canvas.synchronized_layers.clear();
    }

    canvas.page = *static_cast<const int *>(data);
    canvas.overlay_page = bytes == 2 * sizeof(int) ? static_cast<const int *>(data)[1] : -1;
    canvas.hovered_action = -1;
    const auto visibility = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
    for (const auto &node : canvas.nodes)
      if (node.page >= 0 && (!overlay_only || node.page == previous_overlay || node.page == canvas.overlay_page))
        visibility(node.pane, (node.page == canvas.page || node.page == canvas.overlay_page) && !node.empty_width);
    for (auto &slider : canvas.sliders)
      if (slider.page >= 0)
        set_native_slider_visible(slider.control,
                                  slider.page == canvas.page || slider.page == canvas.overlay_page);

    return 0;
  }

  // AddSlider: {x, y, bar width, page, minimum, maximum, value} -> slider index. x, y is the left
  // arrow's top-left corner; the control is bar width + NativeSlider::extra_width wide and 32 high.
  if (command == 26) {
    struct Spec { int x, y, width, page, minimum, maximum, value; };
    if (!data || bytes != sizeof(Spec))
      return -1;

    const auto &spec = *static_cast<const Spec *>(data);
    if (spec.width < 32 || spec.x < 0 || spec.y < 0 || spec.x > 1920 - spec.width - NativeSlider::extra_width ||
        spec.y > 1080 - NativeSlider::arrow_size || spec.page < -1 || spec.minimum > spec.maximum)
      return -1;

    NativeCanvas::Slider slider{{}, spec.page};
    reserve_canvas_nodes(layout);
    if (!create_native_slider(slider.control, layout, spec.x, spec.y, spec.width, spec.minimum, spec.maximum,
                              spec.value)) {
      set_native_slider_visible(slider.control, false);
      return -8;
    }

    set_native_slider_visible(slider.control, spec.page < 0 || spec.page == canvas.page);
    place_native_slider(slider.control, layout);
    canvas.sliders.push_back(slider);

    return static_cast<std::int64_t>(canvas.sliders.size() - 1);
  }

  // SetSlider: {slider, minimum, maximum, value}. The value is kept within the range; no event is raised.
  if (command == 27) {
    if (!data || bytes != 4 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    if (request[0] < 0 || static_cast<std::size_t>(request[0]) >= canvas.sliders.size() || request[1] > request[2])
      return -1;

    auto &control = canvas.sliders[request[0]].control;
    set_native_slider_range(control, request[1], request[2], request[3]);
    place_native_slider(control, layout);

    return control.value;
  }

  // ReadSlider: {slider} -> current value.
  if (command == 28) {
    if (!data || bytes != sizeof(int))
      return -1;

    const int index = *static_cast<const int *>(data);
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.sliders.size())
      return -1;

    return canvas.sliders[index].control.value;
  }

  if (command == 4) {
    if (!data || bytes < 6 || bytes % 2)
      return -1;

    const auto index = *static_cast<const int *>(data);
    const auto *text = reinterpret_cast<const wchar_t *>(static_cast<const std::byte *>(data) + 4);
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.nodes.size() || !canvas.nodes[index].text ||
        text[(bytes - 4) / 2 - 1] != L'\0')
      return -1;

    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1D154E0)(canvas.nodes[index].pane, text);
    return 0;
  }

  if (command == 6) {
    if (!data || bytes != 3 * sizeof(int) || canvas.effect)
      return -1;

    std::array<void *, 3> textures{};
    const auto *images = static_cast<const int *>(data);

    for (std::size_t i = 0; i < textures.size(); ++i) {
      const int image = images[i];
      if (image < 0 || static_cast<std::size_t>(image) >= canvas.images.size() ||
          (i == 0 && !canvas.images[image].resource))
        return -1;
      textures[i] = native_field<void *>(canvas.images[image].atlas, 0x28);
    }

    if (!start_title_particle_output(textures[0], textures[1], textures[2]))
      return 0;

    auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xCD3B0)();
    if (manager)
      canvas.effect = reinterpret_cast<void *(*)(void *, int, const void *, const void *, void *, int)>(
          native_ui_module + 0x1635AC0)(manager, 0xAC, reinterpret_cast<const void *>(native_ui_module + 0x21A3710),
                                       reinterpret_cast<const void *>(native_ui_module + 0x279F3E0), layout, 3);
    if (!canvas.effect)
      title_particle_output.store(nullptr);

    return canvas.effect ? 1 : 0;
  }

  if (command == 7 || command == 14) {
    if (!data || bytes != 2 * sizeof(int))
      return -1;

    const auto *indices = static_cast<const int *>(data);
    const int node = indices[0], image = indices[1];
    if (node < 0 || static_cast<std::size_t>(node) >= canvas.nodes.size() || canvas.nodes[node].text ||
        image < 0 || static_cast<std::size_t>(image) >= canvas.images.size())
      return -1;

    const bool updated = command == 14 ? set_canvas_image(canvas, node, image, nullptr)
                                       : set_canvas_image(canvas, node, image);
    if (!updated)
      return -8;

    if (canvas.loop_node == node)
      canvas.loop_frames.clear();
    return 0;
  }

  if (command == 8 || command == 13) {
    if (!data || bytes % sizeof(int) || bytes < 4 * sizeof(int) || bytes > 122 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    const int node = request[0], period = request[1];
    if (node < 0 || static_cast<std::size_t>(node) >= canvas.nodes.size() || canvas.nodes[node].text || period <= 0)
      return -1;

    const auto *end = request + bytes / sizeof(int);
    if (!std::all_of(request + 2, end, [&](int image) {
          return image >= 0 && static_cast<std::size_t>(image) < canvas.images.size();
        }))
      return -1;

    char name[40];
    if (command == 13)
      sprintf_s(name, "s8_canvas_loop_%d", request[2]);
    if (!set_canvas_image(canvas, node, request[2], command == 13 ? name : nullptr))
      return -8;

    if (command == 13) {
      canvas.loop_frames.assign(request + 2, end);
      canvas.loop_node = node;
      canvas.loop_period = period;
      canvas.loop_frame = 0;
      canvas.loop_start = std::chrono::steady_clock::now();

      return 0;
    }

    canvas.frames.assign(request + 2, end);
    canvas.synchronized_layers.clear();
    canvas.animated_node = node;
    canvas.frame_period = period;
    canvas.displayed_frame = 0;
    canvas.frame_start = std::chrono::steady_clock::now();

    return 0;
  }

  if (command == 15) {
    if (!data || canvas.frames.empty() || bytes != (1 + canvas.frames.size()) * sizeof(int) ||
        canvas.synchronized_layers.size() >= 9)
      return -1;

    const auto *request = static_cast<const int *>(data);
    const int node = request[0];
    if (node < 0 || static_cast<std::size_t>(node) >= canvas.nodes.size() || canvas.nodes[node].text)
      return -1;

    const auto *end = request + 1 + canvas.frames.size();
    if (!std::all_of(request + 1, end, [&](int image) {
          return image >= 0 && static_cast<std::size_t>(image) < canvas.images.size();
        }))
      return -1;
    if (!set_canvas_image(canvas, node, request[1 + canvas.displayed_frame], nullptr))
      return -8;

    canvas.synchronized_layers.push_back({node, {request + 1, end}});
    return 0;
  }

  if (command == 16) {
    if (!data || bytes != 2 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    if (request[0] < -1 || (request[0] >= 0 && static_cast<std::size_t>(request[0]) >= canvas.nodes.size()) ||
        request[1] <= 0)
      return -1;

    if (canvas.blink_node != request[0])
      canvas.blink_start = std::chrono::steady_clock::now();
    canvas.blink_node = request[0];
    canvas.blink_period = request[1];

    return 0;
  }

  if (command == 9)
    return data || bytes ? -1 : !canvas.frames.empty();

  if (command == 11) {
    if (!data || bytes != 2 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    if (request[0] < 0 || static_cast<std::size_t>(request[0]) >= canvas.nodes.size())
      return -1;

    canvas.nodes[request[0]].hidden = request[1] == 0;
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        canvas.nodes[request[0]].pane, request[1] != 0);
    return 0;
  }

  if (command == 19) {
    if (!data || bytes != 3 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    const int index = request[0], x = request[1], y = request[2];
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.nodes.size())
      return -1;

    auto &node = canvas.nodes[index];
    const int margin = node.parallax ? parallax_margin : 0;
    if (x < -margin || y < 0 || x > 1920 + margin - node.width || y > 1080 - node.height)
      return -1;

    reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
        node.pane, static_cast<float>(x + (node.parallax ? canvas.parallax_x : 0)),
        static_cast<float>(y + (node.parallax ? canvas.parallax_y : 0)));
    node.x = x;
    node.y = y;

    return 0;
  }

  if (command == 17) {
    if (!data || bytes != 2 * sizeof(int))
      return -1;

    const auto *request = static_cast<const int *>(data);
    const int node = request[0], width = request[1];
    if (node < 0 || static_cast<std::size_t>(node) >= canvas.nodes.size() ||
        canvas.nodes[node].text || width < 0 || width > canvas.nodes[node].width)
      return -1;

    auto &image_node = canvas.nodes[node];
    void *pane = image_node.pane;
    if (width)
      reinterpret_cast<void (*)(void *, int, bool)>(native_ui_module + 0x1D15CA0)(pane, width, true);
    image_node.empty_width = width == 0;
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        pane, width != 0 && (image_node.page < 0 || image_node.page == canvas.page));

    return 0;
  }

  // A shader layer over one picture: image, second texture, milliseconds, hold, constant bytes, then the
  // constants and the compute shader. The shader writes the picture's replacement each frame it is drawn.
  if (command == 38) {
    std::array<int, 5> request;
    if (!data || bytes <= sizeof(request))
      return -1;

    std::memcpy(request.data(), data, sizeof(request));
    const auto [image, flow, duration, hold, constant_bytes] = request;
    if (image < 0 || flow < 0 || static_cast<std::size_t>(image) >= canvas.images.size() ||
        static_cast<std::size_t>(flow) >= canvas.images.size() || duration <= 0 || constant_bytes < 0 ||
        constant_bytes % 16 || static_cast<std::size_t>(constant_bytes) >= bytes - sizeof(request) ||
        constant_bytes > 65536 - 16)
      return -1;

    auto *art = native_field<void *>(canvas.images[image].atlas, 0x28);
    auto *map = native_field<void *>(canvas.images[flow].atlas, 0x28);
    const auto *payload = static_cast<const std::byte *>(data) + sizeof(request);

    return art && map && start_title_rim(art, duration,
        {payload + constant_bytes, bytes - sizeof(request) - constant_bytes}, map,
        {payload, static_cast<std::size_t>(constant_bytes)}, hold != 0) ? 1 : 0;
  }

  if (command == 18) {
    if (!data || bytes <= 2 * sizeof(int))
      return -1;

    std::array<int, 2> request;
    std::memcpy(request.data(), data, sizeof(request));
    const auto [image, duration] = request;
    if (image < 0 || static_cast<std::size_t>(image) >= canvas.images.size() || duration <= 0)
      return -1;

    auto *texture = native_field<void *>(canvas.images[image].atlas, 0x28);
    return texture && start_title_rim(texture, duration,
        {static_cast<const std::byte *>(data) + sizeof(request), bytes - sizeof(request)}) ? 1 : 0;
  }

  if (command == 29) {
    constexpr std::size_t texture_count = 4, part_count = 3;
    std::array<std::uint32_t, texture_count + part_count> request;
    if (!data || bytes < sizeof(request))
      return -1;

    std::memcpy(request.data(), data, sizeof(request));
    std::span<const std::byte> payload(static_cast<const std::byte *>(data) + sizeof(request), bytes - sizeof(request));
    std::array<std::span<const std::byte>, part_count> parts;

    for (std::size_t i = 0; i < parts.size(); ++i) {
      const auto size = request[texture_count + i];
      if (size > payload.size())
        return -1;

      parts[i] = payload.first(size);
      payload = payload.subspan(size);
    }

    if (!payload.empty())
      return -1;

    std::array<void *, texture_count> textures;
    for (std::size_t i = 0; i < textures.size(); ++i) {
      if (request[i] >= canvas.images.size())
        return -1;
      textures[i] = native_field<void *>(canvas.images[request[i]].atlas, 0x28);
      if (!textures[i])
        return -1;
    }

    return start_title_ceremony(textures, parts[0], parts[1], parts[2]) ? 1 : 0;
  }

  // 40 = 지도 렌더 시험 시작: 표식 그림, 셰이더 둘, 지도 파일 경로(UTF-16, 끝 0 포함). 0 이면 성공, 아니면 실패 단계.
  if (command == 40) {
    std::array<std::uint32_t, 4> request;
    if (!data || bytes < sizeof(request))
      return -1;

    std::memcpy(request.data(), data, sizeof(request));
    const auto [image, vertex_bytes, pixel_bytes, path_bytes] = request;
    const std::uint64_t total = sizeof(request) + std::uint64_t{vertex_bytes} + pixel_bytes + path_bytes;
    if (image >= canvas.images.size() || total != bytes || path_bytes < 2 * sizeof(wchar_t) ||
        path_bytes % sizeof(wchar_t))
      return -1;

    const auto *payload = static_cast<const std::byte *>(data) + sizeof(request);
    std::wstring path(path_bytes / sizeof(wchar_t) - 1, L' ');
    std::memcpy(path.data(), payload + vertex_bytes + pixel_bytes, path.size() * sizeof(wchar_t));
    auto *texture = native_field<void *>(canvas.images[image].atlas, 0x28);

    return texture
        ? start_map_view(texture, path.c_str(), {payload, vertex_bytes}, {payload + vertex_bytes, pixel_bytes})
                   : -1;
  }

  if (command == 42 && data && bytes == sizeof(int)) {
    const auto map = map_view_output.load();
    return map && map->controller.answer && map->controller.answer(*reinterpret_cast<const int*>(data) != 0);
  }

  // 43 = 외출 지도에 시키거나 묻기(TravelCommand, 값).
  if (command == 43 && data && bytes == 2 * sizeof(int)) {
    const auto *request = static_cast<const int *>(data);
    const auto map = map_view_output.load();
    const int answer = map && map->controller.command ? map->controller.command(request[0], request[1]) : 0;

    // 게임 창이 떠 있는 동안 갱신이 안 불려도, 닫힌 뒤 화면이 초점을 되찾게 한다.
    if (request[0] == Requests && answer > 0)
      canvas.dialog_above = true;
    return answer;
  }

  // 44 = 칸이 외출 지도의 사물을 따라다니게 한다(칸, TravelPlace, 떨어진 거리).
  if (command == 44) {
    if (!data || bytes != sizeof(NativeCanvas::Tracked))
      return -1;

    const auto &item = *static_cast<const NativeCanvas::Tracked *>(data);
    if (item.node < 0 || static_cast<std::size_t>(item.node) >= canvas.nodes.size())
      return -1;

    canvas.tracked.push_back(item);
    return 0;
  }

  // 41 = 지도 렌더의 평균 프레임 간격(마이크로초).
  if (command == 41) {
    const auto map = map_view_output.load();
    return map ? map->frame_microseconds.load(std::memory_order_relaxed) : -1;
  }

  if (command == 30) {
    const auto ceremony = title_ceremony_output.load();
    if (!ceremony)
      return -1;

    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    ceremony->fade_started.store(std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
    return 0;
  }

  if (command == 31) {
    if (!data || bytes != sizeof(int))
      return -1;

    const int index = *static_cast<const int *>(data);
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.sliders.size())
      return -1;

    auto &slider = canvas.sliders[index].control;
    if (canvas.number_open || slider.span() <= 0)
      return 0;

    canvas.number_open = true;
    canvas_number_input.input_number(native_ui_module, slider.value, slider.minimum, slider.maximum,
        [owner = canvas.owner, index](bool accepted, int value) {
          if (!native_canvas || native_canvas->owner != owner ||
              native_canvas->retired != std::chrono::steady_clock::time_point{})
            return;

          auto &view = *native_canvas;
          view.number_open = false;
          view.left_down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
          view.back_down = back_held();
          reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(view.layout.data(), 0);

          if (accepted) {
            auto &control = view.sliders[index].control;
            set_native_slider_range(control, control.minimum, control.maximum, value);
            place_native_slider(control, view.layout.data());
            dispatch_mod_event(scripting::Event::SliderChanged, owner, index);
          }
        });
    return 0;
  }

  if (command == 32) {
    struct Spec { int sprite, x, y, width, height, action; };
    if (!data || bytes != sizeof(Spec))
      return -1;

    const auto &spec = *static_cast<const Spec *>(data);
    if (spec.sprite < 0 || spec.sprite > UINT16_MAX || spec.x < 0 || spec.y < 0 ||
        spec.width <= 0 || spec.height <= 0 || spec.x > 1920 - spec.width ||
        spec.y > 1080 - spec.height || spec.action < -1)
      return -1;

    reserve_canvas_nodes(layout);
    auto *node = reinterpret_cast<void *(*)(void *, int, int, int, int, int)>(native_ui_module + 0x1ED5570)(
        layout, spec.x, spec.y, spec.width, spec.height, spec.sprite);
    if (!node)
      return -8;

    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(node, true);
    canvas.nodes.push_back({node, spec.x, spec.y, spec.width, spec.height, -1, spec.action, false});
    return static_cast<std::int64_t>(canvas.nodes.size() - 1);
  }

  if (command == 20 || command == 22 || command == 25) {
    const std::size_t texture_count = command == 25 ? 40 : command == 22 ? 38 : 14;
    const std::size_t header_size = (texture_count + 6) * sizeof(std::uint32_t);
    std::array<std::uint32_t, 46> request;
    if (!data || bytes < header_size)
      return -1;

    std::memcpy(request.data(), data, header_size);
    std::array<std::span<const std::byte>, 6> parts;
    std::span<const std::byte> payload(static_cast<const std::byte *>(data) + header_size, bytes - header_size);

    for (std::size_t i = 0; i < parts.size(); ++i) {
      const auto size = request[texture_count + i];
      if (size > payload.size())
        return -1;

      parts[i] = payload.first(size);
      payload = payload.subspan(size);
    }

    if (!payload.empty())
      return -1;

    std::array<void *, 40> textures;
    for (std::size_t i = 0; i < texture_count; ++i) {
      if (request[i] >= canvas.images.size())
        return -1;
      textures[i] = native_field<void *>(canvas.images[request[i]].atlas, 0x28);
      if (!textures[i])
        return -1;
    }

    return start_title_wheel(textures[0], {textures.data() + 1, texture_count - 1},
        parts[0], parts[1], parts[2], parts[3], parts[4], parts[5]) ? 1 : 0;
  }

  if (command == 21) {
    std::array<int, 3> motion;
    if (!data || bytes != sizeof(motion))
      return -1;

    std::memcpy(motion.data(), data, sizeof(motion));
    const auto wheel = title_wheel_output.load();
    if (!wheel || motion[0] < 0 || motion[0] >= 360000 || motion[1] < -60000 || motion[1] > 60000 ||
        motion[2] < 0 || (motion[1] != 0 && motion[2] == 0))
      return -1;

    wheel->motion.store(std::make_shared<TitleWheelOutput::Motion>(
        TitleWheelOutput::Motion{motion[0], motion[1], motion[2], std::chrono::steady_clock::now()}));
    return 0;
  }

  if (command == 33) {
    // {node, x, y, milliseconds}: from where it is. With {from x, from y, from width, from height, image
    // to show once there (-1 for none)} after those: an image, from that place and size.
    if (!data || (bytes != 4 * sizeof(int) && bytes != 9 * sizeof(int)))
      return -1;

    const auto *request = static_cast<const int *>(data);
    const int index = request[0], x = request[1], y = request[2], milliseconds = request[3];
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.nodes.size() || milliseconds < 1 ||
        milliseconds > 10000)
      return -1;

    const auto &node = canvas.nodes[index];
    if (x < 0 || y < 0 || x > 1920 - node.width || y > 1080 - node.height)
      return -1;

    NativeCanvas::Move move{index, static_cast<float>(node.x), static_cast<float>(node.y), x, y, milliseconds,
                            std::chrono::steady_clock::now()};
    if (bytes == 9 * sizeof(int)) {
      const int from_x = request[4], from_y = request[5], width = request[6], height = request[7], image = request[8];
      if (node.text || from_x < 0 || from_y < 0 || width < 1 || height < 1 || from_x + width > 1920 ||
          from_y + height > 1080 || image < -1 ||
          (image >= 0 && static_cast<std::size_t>(image) >= canvas.images.size()))
        return -1;

      move.from_x = static_cast<float>(from_x);
      move.from_y = static_cast<float>(from_y);
      move.sized = true;
      move.from_width = static_cast<float>(width);
      move.from_height = static_cast<float>(height);
      move.end_image = image;
    }

    std::erase_if(canvas.moves, [index](const auto &other) { return other.node == index; });
    canvas.moves.push_back(move);
    return 0;
  }

  if (command == 34) {
    // Where an image is and how large it is drawn right now, mid-move included: x, y, width and height,
    // sixteen bits each from the low end.
    if (!data || bytes != sizeof(int))
      return -1;

    const int index = *static_cast<const int *>(data);
    if (index < 0 || static_cast<std::size_t>(index) >= canvas.nodes.size() || canvas.nodes[index].text)
      return -1;

    const auto &node = canvas.nodes[index];
    return static_cast<std::int64_t>(node.x) | static_cast<std::int64_t>(node.y) << 16 |
           static_cast<std::int64_t>(native_field<std::uint16_t>(node.pane, 0xF0)) << 32 |
           static_cast<std::int64_t>(native_field<std::uint16_t>(node.pane, 0xF2)) << 48;
  }

  if (command == 23) {
    if (!data || bytes != 3 * sizeof(std::uint32_t))
      return -1;

    std::uint64_t acquired;
    int equipped;
    std::memcpy(&acquired, data, sizeof(acquired));
    std::memcpy(&equipped, static_cast<const std::byte *>(data) + sizeof(acquired), sizeof(equipped));
    const auto wheel = title_wheel_output.load();
    if (!wheel || !wheel->brightness || equipped < -1 || equipped >= 63 || acquired >> 63)
      return -1;

    const auto previous = wheel->highlights.load();
    if (!previous || previous->acquired != acquired || previous->equipped != equipped) {
      const auto started = previous && previous->equipped == equipped ?
          previous->started : std::chrono::steady_clock::now();
      wheel->highlights.store(std::make_shared<TitleWheelOutput::Highlights>(
          TitleWheelOutput::Highlights{acquired, equipped, started}));
    }

    return 0;
  }

  return -1;
}

// A canvas is released by the update of the layout it was opened on (the city's or the title's). Where
// neither runs (the council) a closed one would stay and keep the next from opening, and so would the
// title's overlay when a game was loaded straight from the title: it is closed here once the title menu
// no longer has the focus (in_game: only where the title is surely gone, since a dialog opened at the
// title takes its focus too). Called every frame from the council's command step and from our dialogs.
void release_stale_canvas(bool in_game) {
  if (!native_canvas)
    return;

  auto &canvas = *native_canvas;
  if (in_game && canvas.in_council) {
    update_native_canvas(canvas.shrine);
    return;
  }

  if (canvas.retired != std::chrono::steady_clock::time_point{}) {
    update_native_canvas(nullptr);
    return;
  }

  if (in_game && canvas.passive && !canvas.over_dialog && !canvas.backdrop &&
      native_field<void *>(canvas_input(), 0x5C0) != canvas.shrine) {
    const int owner = canvas.owner;
    retire_native_canvas();
    dispatch_mod_event(scripting::Event::Closing, owner, -1);
  }
}

// While a canvas is open in the council, a game state sits on top of the council's so that the council's
// update (which reads the pad) skips its work: every state's update begins by checking that it is the
// state manager's top (docs/research/game-state-stack.md). The state is the game's CTimeWaitState, pushed by
// the game's own 0x5B3DD0, with a copy of its method table whose update (slot 6) drives the canvas instead
// (the council's command step, which drives it otherwise, no longer runs) and pops the state once the
// canvas is gone. Slot 3 (exit) forgets it, whoever pops it.
std::array<std::uintptr_t, 21> council_guard_methods{};

void *state_manager() { return reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)(); }

void council_guard_update(void *self) {
  void *manager = state_manager();
  const auto count = native_field<std::size_t>(manager, 0x10);
  if (!count || native_field<void **>(manager, 0x20)[count - 1] != self)
    return;

  // Closing: the council gets its input back 30 ms after B, while the screen darkens and the canvas goes.
  // 평정 입장 전 화면(새 게임 꿈 선택)은 뒤에 돌려줄 평정이 없다: 판이 다 거둬질 때까지 남아 그 뒤의 평정실을 늦춘다.
  const bool closing = native_canvas && native_canvas->shrine != &council_entry_shrine &&
                       native_canvas->transition == NativeCanvas::Transition::Leaving &&
                       std::chrono::steady_clock::now() - native_canvas->leaving_since >= std::chrono::milliseconds(15);
  if (!closing && native_canvas && native_canvas->retired == std::chrono::steady_clock::time_point{}) {
    release_stale_canvas(true);
    if (native_canvas && native_canvas->shrine == &council_entry_shrine &&
        native_canvas->retired == std::chrono::steady_clock::time_point{} &&
        native_canvas->transition == NativeCanvas::Transition::Leaving &&
        std::chrono::steady_clock::now() - native_canvas->leaving_since >= std::chrono::seconds(3))
      retire_native_canvas(); // 화면이 끝내 어두워지지 않아도 멈춰 서지 않게
    if (native_canvas && native_canvas->retired == std::chrono::steady_clock::time_point{})
      return;
  }

  if (std::exchange(council_guard, nullptr) == self)
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF150)(manager);
}

void council_guard_exit(void *self) {
  if (council_guard == self)
    council_guard = nullptr;
  hide_council_menu_under_canvas(false);
  leave_council_step_under_canvas(false);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0xD90D0)(self);
}

void push_council_guard() {
  if (council_guard)
    return;

  const auto *original = reinterpret_cast<const std::uintptr_t *>(native_ui_module + 0x268EEF0);
  std::copy_n(original - 1, council_guard_methods.size(), council_guard_methods.begin());
  council_guard_methods[1 + 3] = reinterpret_cast<std::uintptr_t>(&council_guard_exit);
  council_guard_methods[1 + 6] = reinterpret_cast<std::uintptr_t>(&council_guard_update);

  void *manager = state_manager();
  std::uint64_t forever = ~std::uint64_t{} >> 1;

  // 콜백은 std::function 모양(저장 칸 7개 + 구현 포인터). 일꾼이 기다리면 게임 사건 명령(0x1BC8130)과 같은 깨우기
  // 콜백(함수표 0x26CE888, 실행기)을 단다: 가드가 빠질 때 일꾼의 대기 표시를 지우고 신호를 보낸다(0x13620).
  alignas(16) std::array<void *, 8> callback{};
  if (opening_runner) {
    callback[0] = reinterpret_cast<void *>(native_ui_module + 0x26CE888);
    callback[1] = opening_runner;
    callback[7] = callback.data();
  }

  reinterpret_cast<void (*)(void *, void *, void *, void *)>(native_ui_module + 0x5B3DD0)(
      manager, nullptr, &forever, callback.data());
  const auto queued = native_field<std::size_t>(manager, 0x30);
  if (!queued)
    return;

  void *state = native_field<void *>(native_field<std::byte *>(manager, 0x40) + (queued - 1) * 16, 8);
  native_field<const std::uintptr_t *>(state, 0) = council_guard_methods.data() + 1;
  council_guard = state;
  if (native_canvas && native_canvas->shrine == &council_entry_shrine)
    return;

  hide_council_menu_under_canvas(true);
  leave_council_step_under_canvas(true);
}

// 도시 사건 보류(HoldCityEvents): 모드가 도시 화면에서 이어 띄우는 창들(전역 연출 → 대사 → 전역 대응 →
// 진영 지도) 사이에 도시 상태가 다시 맨 위가 되면 원작 도시 사건이 끼어들어 다음 창을 밀어낸다(12-12,
// 전역 대응 뒤 회유 사건이 돌고 진영 지도가 안 뜸). 평정 가림과 같은 대기 상태를 도시 상태 위에 얹어 둔다.
// 모드 창의 상태는 그 위에 쌓인다. 풀면 대기 상태가 맨 위가 될 때 스스로 빠진다.
std::array<std::uintptr_t, 21> city_hold_methods{};
void *city_hold = nullptr;
std::atomic<bool> city_hold_wanted{false};
std::chrono::steady_clock::time_point city_hold_until{};

void city_hold_update(void *self) {
  if (city_hold == self && city_hold_until != std::chrono::steady_clock::time_point{} &&
      std::chrono::steady_clock::now() >= city_hold_until) {
    city_hold_until = {};
    city_hold_wanted.store(false, std::memory_order_release);
    dispatch_mod_event(scripting::Event::CityHoldElapsed, 0);
  }

  if (city_hold_wanted.load(std::memory_order_acquire))
    return;

  void *manager = state_manager();
  const auto count = native_field<std::size_t>(manager, 0x10);
  if (!count || native_field<void **>(manager, 0x20)[count - 1] != self)
    return;

  // 지도가 닫히는 프레임에 한 빼기 요청은 받아들여지지 않고 대기 상태가 남아 도시가 멈췄다(12-12). 그래서 빠질 때까지
  // (city_hold_exit 가 비울 때까지) 대기열이 빌 때마다 다시 요청한다. 대기열이 차 있으면 겹쳐 빼지 않게 기다린다.
  if (city_hold == self && native_field<std::size_t>(manager, 0x30) == 0)
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF150)(manager);
}

void city_hold_exit(void *self) {
  if (city_hold == self)
    city_hold = nullptr;
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0xD90D0)(self);
}

// 게임 논리 스레드(모드 처리기 안)에서 부른다.
void push_city_hold() {
  city_hold_wanted.store(true, std::memory_order_release);
  if (city_hold)
    return;

  const auto *original = reinterpret_cast<const std::uintptr_t *>(native_ui_module + 0x268EEF0);
  std::copy_n(original - 1, city_hold_methods.size(), city_hold_methods.begin());
  city_hold_methods[1 + 3] = reinterpret_cast<std::uintptr_t>(&city_hold_exit);
  city_hold_methods[1 + 6] = reinterpret_cast<std::uintptr_t>(&city_hold_update);

  void *manager = state_manager();
  std::uint64_t forever = ~std::uint64_t{} >> 1;
  alignas(16) std::array<void *, 8> no_callback{};
  reinterpret_cast<void (*)(void *, void *, void *, void *)>(native_ui_module + 0x5B3DD0)(
      manager, nullptr, &forever, no_callback.data());

  const auto queued = native_field<std::size_t>(manager, 0x30);
  if (!queued)
    return;

  void *state = native_field<void *>(native_field<std::byte *>(manager, 0x40) + (queued - 1) * 16, 8);
  native_field<const std::uintptr_t *>(state, 0) = city_hold_methods.data() + 1;
  city_hold = state;
}

// The overlay over one of our dialogs has no layout of the city or the title to drive it: the dialog's own
// update (0x28B10) does, every frame.
//
// It also tells a List dialog which row the mouse is over (Event::RowHovered, once when it comes over a
// row). The list's rows are not buttons with a hover of their own. Whether the mouse is over the rows goes by
// where the game's list dialog draws them on its 1920x1080 screen, measured: the first row's top at 290, 48
// apart, twelve to a page, from x 267 to 1659. Which row it is comes from the list itself: its core
// (dialog+0x250, then +0x140) keeps the row it highlights at +0x88, an index into its rows (+0x1D0), which
// follows the mouse and the scroll. A list of thirteen rows has a pane for each and only moves them when
// scrolled, so the panes cannot tell the top row.
int hovered_list_row(const NativeDialogFrame &frame) {
  void *list = frame.dialog ? native_field<void *>(frame.dialog, 0x250) : nullptr;
  void *core = list ? native_field<void *>(list, 0x140) : nullptr;
  auto **rows = core ? native_field<NativeListRow **>(core, 0x1D0) : nullptr;
  if (!rows)
    return -1;

  const int index = native_field<int>(core, 0x88);
  if (index < 0 || static_cast<std::size_t>(index) >= frame.visible.size() || !rows[index])
    return -1;

  const auto row = rows[index] - frame.visible.data();
  return row >= 0 && static_cast<std::size_t>(row) < frame.visible.size() ? static_cast<int>(row) : -1;
}

void update_dialog_overlay() {
  release_stale_canvas(false);
  if (native_canvas && native_canvas->over_dialog)
    update_native_canvas(native_canvas->shrine);

  auto &frame = native_ui_session.frame();
  if (frame.page != NativeDialogStyle::List)
    return;

  constexpr int first_top = 290, pitch = 48, page_rows = 12, left = 267, right = 1659;
  int row = -1;
  std::int64_t x = 0, y = 0;
  if (game_cursor(x, y)) {
    if (x >= left + (frame.card_columns ? native_card_list_shift : 0.0f) && x < right && y >= first_top &&
        y < first_top + pitch * page_rows)
      row = hovered_list_row(frame);
  }

  if (row >= static_cast<int>(frame.visible.size()))
    row = -1;
  // Sorted by a column header: the row last hovered is sent again, so the mod can lay its cards out in the new order.
  auto order = native_list_order(frame);
  const bool sorted = !frame.list_order.empty() && order != frame.list_order;
  frame.list_order = std::move(order);
  if (sorted)
    frame.hovered_row = -1;

  if (row != std::exchange(frame.hovered_row, row) && row >= 0) {
    frame.hovered_action = static_cast<int>(frame.visible[row].action);
    dispatch_mod_event(scripting::Event::RowHovered, frame.script_owner, frame.hovered_action);
  } else if (sorted && row < 0 && frame.hovered_action >= 0) {
    dispatch_mod_event(scripting::Event::RowHovered, frame.script_owner, frame.hovered_action);
  }
}
