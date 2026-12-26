// An independent CmnMenuLayout registered alongside the city's active layouts.
// Escape or the right mouse button backs out of a canvas, as in the game's own screens.
inline bool back_held() {
  return (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0 || (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
}

struct NativeCanvas {
  void *outingLoading{};
  void hideOutingLoading() {
    if (outingLoading) {
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EBBE50)(outingLoading, 0);
      outingLoading = nullptr;
    }
  }
  enum class Transition { None, Prepared, Darkening, Revealing, Leaving };
  std::chrono::steady_clock::time_point leaving_since{}; // when the close (B) began
  struct Node {
    void *pane;
    int x, y, width, height, page, action;
    bool text, empty_width{}, parallax{}, hidden{};
  };
  struct Image { void *atlas; void *resource; };
  struct AnimationLayer { int node; std::vector<int> frames; };
  struct Slider { NativeSlider control; int page; };
  alignas(16) std::array<std::byte, 0x1D0> layout{};
  std::array<std::uintptr_t, 0x290 / sizeof(void *)> methods{};
  std::vector<Image> images;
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
  std::uint64_t number_request{};
  bool left_down{}, back_down{}, restore_shrine{}, number_open{};
  // 시작 화면 위에 얹는 덧그림: 초점을 가져가지 않고 입력도 받지 않는다.
  bool passive{}, passive_shown{true}, replay_key_down{};
  // 우리 대화창 위에 얹는 덧그림(열기 3): 그 대화창의 매 프레임 갱신이 이 판을 돌린다.
  // 묶음은 층마다 하나다(입력 객체 +0x10*(층+1)). 대화창은 6층에서 자기 아래 층을 모두 흐리게 덮으므로,
  // 이 판은 그 위층의 묶음에 등록한다. 다른 판처럼 3층 묶음(입력 +0x40)에 넣으면 흐림 아래에 깔린다.
  // 대화창의 배치 안에 칸을 직접 만드는 것은 안 된다(그림 칸의 바탕 자원이 없어 0x1ED5570 이 터진다).
  bool over_dialog{};
  // 6 = 뒷배경: 연의전 각본의 일람·결과창 뒤에 그림만 깐다. 초점·입력을 받지 않고, 연 쪽이 닫을 때까지 남는다.
  bool backdrop{};
  // 우리 대화창(일람표 등)이 화면 위에 떠 있었다: 닫히면 초점을 화면에 돌려준다.
  bool dialog_above{false};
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
  void *pane = canvas.nodes[node].pane;
  auto *table = native_field<std::uintptr_t *>(pane, 0);
  void *drawable = reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(pane, 0, 0);
  if (!drawable)
    return false;
  table = native_field<std::uintptr_t *>(drawable, 0);
  reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, resource);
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
// Slider widgets register independently of the parent canvas. Remove them from input and
// both layout queues before retiring the parent. Queued drawing still needs their storage.
void detach_canvas_slider(NativeSlider &slider) {
  auto *input = static_cast<std::byte *>(canvas_input());
  const auto erase = reinterpret_cast<void (*)(void *, void **)>(native_ui_module + 0x1C5A0);
  set_native_slider_visible(slider, false);
  for (auto *part : {slider.thumb, slider.right, slider.left, slider.bar, slider.frame}) {
    if (!part)
      continue;
    const auto layer = native_field<int>(part, 0x14);
    erase(input + 0x5B0, &part);
    erase(input + 0x08 + 16 * layer, &part);
    erase(input + 0x1A8 + 16 * layer, &part);
    native_field<void *>(part, 8) = nullptr;
  }
}

void destroy_canvas_slider(NativeSlider &slider) {
  for (auto *part : {slider.thumb, slider.right, slider.left, slider.bar, slider.frame})
    if (part)
      destroy_slider_widget(part);
}

void retire_native_canvas() {
  auto &canvas = *native_canvas;
  if (canvas.retired != std::chrono::steady_clock::time_point{})
    return;

  void *layout = canvas.layout.data();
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
  for (auto &slider : canvas.sliders)
    detach_canvas_slider(slider.control);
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
    for (auto &slider : canvas.sliders)
      destroy_canvas_slider(slider.control);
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
  if(auto map=map_view_output.load();map && map->done.load()){
    dispatch_mod_event(scripting::Event::Click,canvas.owner,-2);
    return;
  }
  if (auto map = map_view_output.load(); map && map->controller.place) {
    if(auto* instance=map->precipitation) {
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
    // 우리 대화창(일람표 등)이 위에 뜨면 초점이 그리로 가지만 화면은 남긴다. 닫히면 단추를 뗀 뒤 초점을 돌려준다.
    if (!native_ui_session.frames.empty()) {
      canvas.dialog_above = true;
      return;
    }
    if (canvas.dialog_above) {
      if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0)
        return;
      canvas.dialog_above = false;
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
    const auto frame = static_cast<int>((std::min)(elapsed / canvas.frame_period, static_cast<decltype(elapsed)>(last)));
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

  if (canvas.passive) {
    if (!canvas.over_dialog && canvas.passive_shown && !canvas.nodes.empty() && canvas.nodes.front().action >= 0) {
      DWORD pid{};
      GetWindowThreadProcessId(GetForegroundWindow(), &pid);
      std::int64_t x{}, y{};
      int hovered = -1;
      if (pid == GetCurrentProcessId() && game_cursor(x, y)) {
        for (const auto &node : canvas.nodes) {
          if (!node.hidden && node.action >= 2 && x >= node.x && y >= node.y &&
              x < node.x + node.width && y < node.y + node.height) {
            hovered = node.action;
            break;
          }
        }
      }
      if (hovered != std::exchange(canvas.hovered_action, hovered))
        dispatch_mod_event(scripting::Event::Select, canvas.owner, hovered);
      const bool down = pid == GetCurrentProcessId() && (GetAsyncKeyState(VK_F8) & 0x8000);
      const bool pressed = down && !std::exchange(canvas.replay_key_down, down);
      if (!down)
        canvas.replay_key_down = false;
      if (pressed)
        dispatch_mod_event(scripting::Event::Click, canvas.owner, canvas.nodes.front().action);
    }
    return;
  }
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
  const bool back = back_held();
  bool click = !left && canvas.left_down;
  bool cancel = back && !canvas.back_down;
  canvas.left_down = left;
  canvas.back_down = back;
  const bool pad = native_field<int>(canvas_input(), 0x550) == 1;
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
                            *static_cast<int *>(data) > 6))
      return -1;
    const int mode = data ? *static_cast<int *>(data) : 0;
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
        if (const auto *above = native_field<const std::uint32_t *>(input, 0x10 * (static_cast<std::size_t>(layer) + 1))) {
          canvas->group = *above;
          over_layer = layer;
          break;
        }
      log_background(L"평정 기법 화면 층: " + std::to_wstring(over_layer));
    }
    // 6 = 뒷배경: 게임 창의 단추(결과창 「다음」 등)가 가려지지 않게 가장 아래 층에 깐다(3층에 깔면 가렸다).
    if (mode == 6)
      for (const int layer : {0, 1, 2})
        if (const auto *below = native_field<const std::uint32_t *>(input, 0x10 * (static_cast<std::size_t>(layer) + 1))) {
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
    (command == 37 ? canvas.moving_hits : canvas.hit_areas).push_back(*static_cast<const NativeCanvas::HitArea *>(data));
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
    if (!data || bytes < 56 || bytes > 16 * 1024 * 1024 || std::memcmp(data, "GT1G0600", 8) ||
        native_field<std::uint32_t>(data, 8) != bytes || native_field<std::uint32_t>(data, 16) != 1)
      return -1;

    struct { std::uintptr_t methods; const void *data; std::uint64_t size, position; } stream{
        native_ui_module + 0x271FA68, data, bytes, 0};
    auto *atlas = reinterpret_cast<void *(*)(void *, void *, int, int)>(native_ui_module + 0x78E8D0)(
        *reinterpret_cast<void **>(native_ui_module + 0x2EA6880), &stream, 0, INT_MAX);
    if (!atlas)
      return -8;
    if (command == 10) {
      canvas.images.push_back({atlas, nullptr});
      return static_cast<std::int64_t>(canvas.images.size() - 1);
    }
    auto *context = native_field<void *>(native_field<void *>(layout, 0x98), 0x10);
    char name[40];
    sprintf_s(name, "s8_canvas_%zu", canvas.images.size());
    auto *resource = reinterpret_cast<void *(*)(void *, const char *, void *, int)>(native_ui_module + 0xAADB20)(
        context, name, static_cast<std::byte *>(atlas) + 0x28, 1);
    canvas.images.push_back({atlas, resource});
    return resource ? static_cast<std::int64_t>(canvas.images.size() - 1) : -8;
  }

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
    int place = centered ? 0x10 : 1;
    if (spec.image < 0 && (spec.font >> 16) > 0) {
      place = spec.font >> 16;
      spec.font &= 0xFFFF;
      if (!std::has_single_bit(static_cast<unsigned>(place)) || place > 0x100)
        return -1;
    }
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
      auto *table = native_field<std::uintptr_t *>(node, 0);
      void *drawable = reinterpret_cast<void *(*)(void *, int, int)>(table[0x88 / 8])(node, 0, 0);
      if (!drawable)
        return -8;
      table = native_field<std::uintptr_t *>(drawable, 0);
      reinterpret_cast<void (*)(void *, void *)>(table[0x20 / 8])(drawable, canvas.images[spec.image].resource);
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
          node, (static_cast<std::uint64_t>(spec.font) << 25) | static_cast<std::uint64_t>(place));
      reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(node, spec.palette);
    }
    reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(
        node, spec.page < 0 || spec.page == canvas.page);
    canvas.nodes.push_back({node, spec.x, spec.y, spec.width, spec.height, spec.page, spec.action, spec.image < 0, false, command == 36});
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
      detach_canvas_slider(slider.control);
      destroy_canvas_slider(slider.control);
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
    return texture ? start_map_view(texture, path.c_str(), {payload, vertex_bytes}, {payload + vertex_bytes, pixel_bytes})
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
  if (command == 31 || command == 50) {
    int index = -1, initial, minimum, maximum;
    if (command == 31) {
      if (!data || bytes != sizeof(int))
        return -1;
      index = *static_cast<const int *>(data);
      if (index < 0 || static_cast<std::size_t>(index) >= canvas.sliders.size())
        return -1;
      const auto &slider = canvas.sliders[index].control;
      initial = slider.value;
      minimum = slider.minimum;
      maximum = slider.maximum;
    } else {
      struct Input { int initial, minimum, maximum; };
      if (!data || bytes != sizeof(Input))
        return -1;
      const auto &request = *static_cast<const Input *>(data);
      minimum = request.minimum;
      maximum = request.maximum;
      if (minimum > maximum)
        return -1;
      initial = std::clamp(request.initial, minimum, maximum);
    }
    if (canvas.number_open || minimum == maximum)
      return 0;
    static std::uint64_t sequence{};
    canvas.number_open = true;
    canvas.number_request = ++sequence;
    canvas_number_input.input_number(native_ui_module, initial, minimum, maximum,
        [owner = canvas.owner, index, request = canvas.number_request](bool accepted, int value) {
          if (!native_canvas || native_canvas->number_request != request ||
              native_canvas->retired != std::chrono::steady_clock::time_point{})
            return;
          auto &view = *native_canvas;
          view.number_open = false;
          view.left_down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
          view.back_down = back_held();
          reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1EDEDD0)(view.layout.data(), 0);
          if (accepted && index < 0) {
            dispatch_mod_event(scripting::Event::CanvasNumberAccepted, owner, value);
          } else if (accepted) {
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
          from_y + height > 1080 || image < -1 || (image >= 0 && static_cast<std::size_t>(image) >= canvas.images.size()))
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
  if (in_game && canvas.passive && !canvas.over_dialog && !canvas.backdrop && native_field<void *>(canvas_input(), 0x5C0) != canvas.shrine) {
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
  const bool closing = native_canvas && native_canvas->transition == NativeCanvas::Transition::Leaving &&
                       std::chrono::steady_clock::now() - native_canvas->leaving_since >= std::chrono::milliseconds(15);
  if (!closing && native_canvas && native_canvas->retired == std::chrono::steady_clock::time_point{}) {
    release_stale_canvas(true);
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
  alignas(16) std::array<void *, 8> no_callback{};
  reinterpret_cast<void (*)(void *, void *, void *, void *)>(native_ui_module + 0x5B3DD0)(
      manager, nullptr, &forever, no_callback.data());
  const auto queued = native_field<std::size_t>(manager, 0x30);
  if (!queued)
    return;
  void *state = native_field<void *>(native_field<std::byte *>(manager, 0x40) + (queued - 1) * 16, 8);
  native_field<const std::uintptr_t *>(state, 0) = council_guard_methods.data() + 1;
  council_guard = state;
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
    if (x >= left + (frame.card_columns ? native_card_list_shift : 0.0f) && x < right && y >= first_top && y < first_top + pitch * page_rows)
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
