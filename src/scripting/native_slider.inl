// The game's arrow + slider control (sortie soldier row look), rebuilt from the game's own
// layouts so it matches the original screens. Shared by the sortie private troop row and
// mod canvases.

void destroy_slider_widget(void *part) {
  const auto *methods = native_field<std::uintptr_t *>(part, 0);
  reinterpret_cast<void (*)(void *, unsigned)>(methods[0])(part, 1);
}

// Allocates a widget from the game's UI heap and runs the base widget constructor.
void *allocate_widget(std::size_t size) {
  auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)();
  auto *heap = native_field<void *>(manager, 0x118);
  std::uint64_t tag[2]{0x35, 0};
  auto *part = reinterpret_cast<void *(*)(void *, std::size_t, void *)>(
      native_field<std::uintptr_t *>(heap, 0)[0x28 / 8])(heap, size, tag);
  if (!part)
    return nullptr;
  std::memset(part, 0, size);
  reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1EDE250)(part);
  return part;
}

// Hangs an initialised widget under the scene. Widgets attached later draw on top.
void *attach_widget(void *scene, void *part, int x, int y) {
  void *node = native_field<void *>(part, 0xA0);
  if (!node) {
    destroy_slider_widget(part);
    return nullptr;
  }
  reinterpret_cast<void (*)(void *, void *, bool)>(native_ui_module + 0xAA9690)(native_field<void *>(scene, 0xA0),
                                                                              node, true);
  reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
      node, x - native_field<float>(scene, 0x20), y - native_field<float>(scene, 0x24));
  const auto *table = native_field<std::uintptr_t *>(part, 0);
  reinterpret_cast<void (*)(void *, int)>(table[0x80 / 8])(part, native_field<int>(scene, 0x14) + 1);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDF240)(part);
  return part;
}

// Builds one of the game's slider layouts (arrow, handle) as a widget under the scene,
// the same way the game's own slider screens create them.
void *create_slider_part(void *scene, const char *layout, int x, int y) {
  auto *part = allocate_widget(0x1C0);
  if (!part)
    return nullptr;
  const auto *table = native_field<std::uintptr_t *>(part, 0);
  reinterpret_cast<void (*)(void *, int, int, void *, const char *, int, void *)>(table[0x220 / 8])(
      part, x, y, scene, layout, 0, nullptr);
  return attach_widget(scene, part, x, y);
}

// A widget holding one stretchable window pane (ends kept, middle stretched), built from the same
// pane description record the game's layouts use: kind 7, rectangle, sprite, terminator -1 at +0x58.
void *create_window_part(void *scene, int x, int y, int width, int height, std::uint32_t sprite) {
  auto *part = allocate_widget(0x1A0);
  if (!part)
    return nullptr;
  reinterpret_cast<void (*)(void *, int, int, int, int, void *, int)>(native_ui_module + 0x1EDF550)(
      part, x, y, width, height, scene, 0);
  std::byte records[0x60]{};
  const std::uint32_t window_kind = 7;
  const std::int32_t rect[4]{0, 0, width, height}, end = -1;
  std::memcpy(records, &window_kind, 4);
  std::memcpy(records + 4, rect, sizeof(rect));
  std::memcpy(records + 0x18, &sprite, 4);
  std::memcpy(records + 0x58, &end, 4);
  reinterpret_cast<void (*)(void *, void *, int, void *)>(native_ui_module + 0x1D13E60)(
      static_cast<std::byte *>(part) + 0x140, records, 1, part);
  return attach_widget(scene, part, x, y);
}

// The frame behind the sortie soldier bar: sprite 0x435, one pixel larger than the bar on each
// side, as the game's slider builds it.
void *create_bar_frame(void *scene, int x, int y, int width, int height) {
  return create_window_part(scene, x, y, width, height, 0x435);
}

// The sortie soldier bar itself: the game's gauge class with the small bar layout
// (000_32_10_10_bar_hanyou_s, 14 high). Its fill is set with the game's gauge fill function.
void *create_soldier_bar(void *scene, int x, int y, int width) {
  auto *part = allocate_widget(0x1C0);
  if (!part)
    return nullptr;
  *static_cast<std::uintptr_t *>(part) = native_ui_module + 0x25F1938;
  constexpr int bar_height = 14, small_layout = 1;
  reinterpret_cast<void (*)(void *, int, int, int, int, void *, int)>(native_field<std::uintptr_t *>(part, 0)[0x1A8 / 8])(
      part, x, y, width, bar_height, scene, small_layout);
  return attach_widget(scene, part, x, y);
}

// Layouts name their sprite slots; the game binds each slot to a texture after loading.
// `names` is the game's table of slot names for the part, in the same order as its textures.
void bind_slider_part(void *part, std::uintptr_t names, int count, int first_texture, bool single_texture) {
  const auto bind = reinterpret_cast<void (*)(void *, std::uint64_t, int)>(native_ui_module + 0x1D17320);
  for (int i = 0; i < count; ++i)
    bind(part, *reinterpret_cast<std::uint64_t *>(native_ui_module + names + i * 8),
         single_texture ? first_texture : first_texture + i);
}

// Cursor in the game's 1920x1080 layout space; false while another window has focus.
bool game_cursor(std::int64_t &x, std::int64_t &y) {
  const HWND window = GetForegroundWindow();
  DWORD pid{};
  GetWindowThreadProcessId(window, &pid);
  if (pid != GetCurrentProcessId())
    return false;
  POINT cursor{};
  RECT bounds{};
  if (!GetCursorPos(&cursor) || !ScreenToClient(window, &cursor) || !GetClientRect(window, &bounds) ||
      !bounds.right || !bounds.bottom)
    return false;
  // The game keeps the layout 16:9 inside its render size and leaves bars on the wider side (its own
  // conversion is at 17EC4B6), so a plain stretch is only right at 16:9.
  const auto screen = *reinterpret_cast<void **>(native_ui_module + 0x2EA67D8);
  double width = screen ? native_field<std::int32_t>(screen, 0x10) : 0;
  double height = screen ? native_field<std::int32_t>(screen, 0x14) : 0;
  if (width <= 0 || height <= 0)
    width = 1920, height = 1080;
  const double across = cursor.x * width / bounds.right, down = cursor.y * height / bounds.bottom;
  if (width * 9 > height * 16) {
    x = static_cast<std::int64_t>((across - (width - height * 16 / 9) / 2) * 1080 / height);
    y = static_cast<std::int64_t>(down * 1080 / height);
  } else {
    x = static_cast<std::int64_t>(across * 1920 / width);
    y = static_cast<std::int64_t>((down - (height - width * 9 / 16) / 2) * 1920 / width);
  }
  return true;
}

struct NativeSlider {
  // Geometry measured from the sortie soldier row; x, y is the left arrow's top-left corner.
  static constexpr int arrow_size = 32, bar_offset_x = 40, bar_offset_y = 9, bar_height = 14;
  static constexpr int thumb_inset = 15, thumb_start_inset = 12, thumb_half = 15, thumb_offset_y = -3, right_gap = 5;
  static constexpr int thumb_height = 38;
  static constexpr int extra_width = bar_offset_x + right_gap + arrow_size; // total width = bar width + this
  // Button states, as the game's slider handle uses them (0x1696E90): normal, focus (hovered),
  // press (held or dragged) and disable. Each plays the layout animation of the same name.
  enum State { Normal, Focus, Press, Disable };

  void *frame{}, *bar{}, *thumb{}, *left{}, *right{};
  int x{}, y{}, width{}, minimum{}, maximum{}, value{};
  int left_state{-1}, right_state{-1}, thumb_state{-1};
  int filled_value{-1}, filled_span{-1};
  bool dragging{}, left_down{};

  int bar_x() const { return x + bar_offset_x; }
  int bar_y() const { return y + bar_offset_y; }
  int travel_start() const { return bar_x() + thumb_start_inset; } // measured: the handle sits 3 px further left at the minimum
  int travel_end() const { return bar_x() + width - thumb_inset; }
  int right_x() const { return bar_x() + width + right_gap; }
  int span() const { return maximum - minimum; }
  float fraction() const { return span() > 0 ? static_cast<float>(value - minimum) / span() : 0.0f; }
  float thumb_x() const { return travel_start() + (travel_end() - travel_start()) * fraction() - thumb_half; }
};

// Slot name tables and texture numbers used by the game's own slider screens.
constexpr std::uintptr_t slider_handle_names = 0x21A0F10, slider_left_names = 0x219F928,
                         slider_right_names = 0x219F8F8;
constexpr int slider_handle_texture = 0x438, slider_left_texture = 0x443, slider_right_texture = 0x449;

void set_native_slider_range(NativeSlider &slider, int minimum, int maximum, int value) {
  slider.minimum = minimum;
  slider.maximum = std::max(minimum, maximum);
  slider.value = std::clamp(value, slider.minimum, slider.maximum);
}

// Plays a button state the way the game's slider does (0x1697070): stop the running animation, play
// the state's layout animation, and sound the focus effect when the pointer first enters.
void set_slider_part_state(void *part, int &current, int state) {
  if (std::exchange(current, state) == state)
    return;
  // Animation names "normal", "focus", "press", "disable" in the game's string table.
  constexpr std::uintptr_t names[]{0x210D8A4, 0x210D8F8, 0x210D8F0, 0x210D8E8};
  if (state == NativeSlider::Focus) {
    auto *sound = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E99738);
    constexpr int focus_sound = 0x51;
    if (sound)
      reinterpret_cast<void (*)(void *, int, float, float, int)>(native_ui_module + 0x1565F40)(sound + 0x140, focus_sound,
                                                                                            0.0f, 0.0f, state);
  }
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1EDE800)(part);
  reinterpret_cast<void (*)(void *, const char *, int, float)>(native_ui_module + 0x1ED4880)(
      static_cast<std::byte *>(part) + 0xA8, reinterpret_cast<const char *>(native_ui_module + names[state]), 1, 1.0f);
}

// Builds the parts under `scene`. Later parts draw on top: frame, bar, arrows, then the handle.
bool create_native_slider(NativeSlider &slider, void *scene, int x, int y, int width, int minimum, int maximum,
                          int value) {
  slider.x = x;
  slider.y = y;
  slider.width = width;
  set_native_slider_range(slider, minimum, maximum, value);
  slider.frame = create_bar_frame(scene, slider.bar_x() - 1, slider.bar_y() - 1, width + 2,
                                  NativeSlider::bar_height + 2);
  slider.bar = create_soldier_bar(scene, slider.bar_x(), slider.bar_y(), width);
  slider.left = create_slider_part(scene, "000_31_20_00_sld_btn_left", x, y);
  slider.right = create_slider_part(scene, "000_31_20_10_sld_btn_right", slider.right_x(), y);
  slider.thumb = create_slider_part(scene, "000_31_20_20_sld_btn_handle",
                                    slider.travel_start() - NativeSlider::thumb_half, y + NativeSlider::thumb_offset_y);
  slider.left_state = slider.right_state = slider.thumb_state = -1;
  slider.filled_value = slider.filled_span = -1;
  slider.dragging = false;
  slider.left_down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  if (!slider.frame || !slider.bar || !slider.left || !slider.right || !slider.thumb)
    return false;
  // Every sprite slot gets its texture; the state animations pick which slot shows.
  bind_slider_part(slider.left, slider_left_names, 6, slider_left_texture, false);
  bind_slider_part(slider.right, slider_right_names, 6, slider_right_texture, false);
  bind_slider_part(slider.thumb, slider_handle_names, 11, slider_handle_texture, false);
  return true;
}

void set_native_slider_visible(const NativeSlider &slider, bool shown) {
  const auto visible = reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0);
  for (auto *part : {slider.frame, slider.bar, slider.left, slider.right, slider.thumb})
    if (part)
      visible(native_field<void *>(part, 0xA0), shown);
}

// Applies the value to the parts: gauge fill and positions. Parts are placed relative to the scene,
// which may slide while a screen opens, so call this every frame.
void place_native_slider(NativeSlider &slider, void *scene) {
  // The game's gauge fill (value over maximum); set only on change, as the game does.
  const int fill = slider.span() > 0 ? slider.value - slider.minimum : 0, span = std::max(slider.span(), 1);
  if (std::exchange(slider.filled_value, fill) != fill || std::exchange(slider.filled_span, span) != span)
    reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x162EAC0)(slider.bar, fill, span);

  const auto move = reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640);
  const float origin_x = native_field<float>(scene, 0x20), origin_y = native_field<float>(scene, 0x24);
  const auto place = [&](void *part, float px, float py) {
    move(native_field<void *>(part, 0xA0), px - origin_x, py - origin_y);
  };
  place(slider.frame, slider.bar_x() - 1.0f, slider.bar_y() - 1.0f);
  place(slider.bar, static_cast<float>(slider.bar_x()), static_cast<float>(slider.bar_y()));
  place(slider.left, static_cast<float>(slider.x), static_cast<float>(slider.y));
  place(slider.right, static_cast<float>(slider.right_x()), static_cast<float>(slider.y));
  place(slider.thumb, slider.thumb_x(), static_cast<float>(slider.y + NativeSlider::thumb_offset_y));
}

// Mouse handling: drag the handle or the bar, click an arrow for one step, and the button state
// animations (an arrow at its limit, and every part of a slider with nothing to choose, is disabled).
// `active` is false while the slider's screen does not own the input. Returns true when the value changed.
bool handle_native_slider_input(NativeSlider &slider, bool active) {
  const bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
  const bool released = !down && slider.left_down;
  const bool pressed = down && !slider.left_down;
  slider.left_down = down;
  std::int64_t x{-1}, y{-1};
  const bool movable = slider.span() > 0;
  if (!active || !movable || !game_cursor(x, y)) {
    slider.dragging = false;
    x = y = -1;
  }
  const int before = slider.value;
  const int top = slider.y, bottom = slider.y + NativeSlider::arrow_size;
  const int start = slider.travel_start(), end = slider.travel_end();
  const bool on_left = y >= top && y < bottom && x >= slider.x && x < slider.x + NativeSlider::arrow_size;
  const bool on_right = y >= top && y < bottom && x >= slider.right_x() && x < slider.right_x() + NativeSlider::arrow_size;
  const int thumb_left = static_cast<int>(slider.thumb_x()), thumb_top = slider.y + NativeSlider::thumb_offset_y;
  const bool on_thumb = x >= thumb_left && x < thumb_left + 2 * NativeSlider::thumb_half && y >= thumb_top &&
                        y < thumb_top + NativeSlider::thumb_height;
  if (x >= 0) {
    if (pressed && y >= top && y < bottom && x >= start - NativeSlider::thumb_half && x <= end + NativeSlider::thumb_half)
      slider.dragging = true;
    if (slider.dragging) {
      const auto offset = std::clamp<std::int64_t>(x, start, end) - start;
      slider.value = slider.minimum + static_cast<int>((offset * slider.span() + (end - start) / 2) / (end - start));
      if (released)
        slider.dragging = false;
    } else if (released && on_left) {
      slider.value = std::max(slider.minimum, slider.value - 1);
    } else if (released && on_right) {
      slider.value = std::min(slider.maximum, slider.value + 1);
    }
  }
  const auto state = [&](bool enabled, bool held, bool hovered) {
    return !enabled ? NativeSlider::Disable : held ? NativeSlider::Press : hovered ? NativeSlider::Focus : NativeSlider::Normal;
  };
  set_slider_part_state(slider.left, slider.left_state,
                        state(movable && slider.value > slider.minimum, down && on_left && !slider.dragging, on_left));
  set_slider_part_state(slider.right, slider.right_state,
                        state(movable && slider.value < slider.maximum, down && on_right && !slider.dragging, on_right));
  set_slider_part_state(slider.thumb, slider.thumb_state, state(movable, slider.dragging, on_thumb));
  return slider.value != before;
}
