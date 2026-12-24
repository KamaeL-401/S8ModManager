#include "native_ui.h"
#include "../../third_party/imgui/imgui.h"
#include "../../third_party/imgui/backends/imgui_impl_dx11.h"
#include "../../third_party/meshoptimizer/meshoptimizer.h"
#include "../platform/windows/process_memory.h"
#include "map_controller.h"
#include "crash_report.h"
#include "battle_ai_geometry.h"
#include "battle_group_panel.h"
#include "battle_ai_planner.h"
#include "soldier_catalog.h"
#include "native_ui_input.h"
#include "chronicle_result_preview.h"
#include "official_scene.h"
#include "script_api.h"
#include "engine_services.h"
#include "game_files.h"
#include "game_messages.h"
#include "scenario_tab_bridge.h"
#include "../domain/city_management.h"
#include "../domain/ids.h"
#include "../game/ai_war_policy.h"
#include "../game/native_patch.h"
#include "../platform/windows/code_memory.h"
#include "../platform/windows/code_patch.h"

#include <algorithm>
#include <bit>
#include <functional>
#include <numeric>
#include <limits>
#include <array>
#include <atomic>
#include <cstring>
#include <deque>
#include <cwchar>
#include <cwctype>
#include <cstdio>
#include <expected>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <memory>
#include <mutex>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <thread>
#include <condition_variable>
#include <chrono>
#include <cmath>
#include <span>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <Xinput.h>
#pragma comment(lib, "xinput9_1_0.lib")
#include <psapi.h>
#include <bcrypt.h>
#include <d3d11.h>
#include <d3d11_1.h>
#include <d3d11_2.h>
#include <dxgi1_4.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <d2d1.h>
#include <dwrite.h>
#include <imm.h>
#include <wrl/client.h>
#include <CommCtrl.h>
#include <intrin.h>

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "imm32.lib")

extern "C" int S8ScriptDispatch(const s8::scripting::EngineApi *, s8::scripting::Event, int, int);

namespace s8::scripting {
  const Connection &game_connection();

  namespace ui_detail {
    UiHookApi hooks{};

    struct Hook {
      void *target;
      void *original;
    };

    std::expected<Hook, int> create_hook(void *target, void *detour) {
      Hook hook{target, nullptr};
      const int result = hooks.create(target, detour, &hook.original);

      if (result != 0)
        return std::unexpected(result);

      return hook;
    }

    int enable_hook(const Hook &hook) {
      return hooks.enable(hook.target);
    }

    int disable_hook(const Hook &hook) {
      return hooks.disable(hook.target);
    }

    int remove_hook(const Hook &hook) {
      return hooks.remove ? hooks.remove(hook.target) : -1;
    }
  } // namespace ui_detail

  extern "C" {
    ui_detail::Hook s8_menu_factory_hook{};
    void s8_menu_factory_after_cheat();
    void s8_damage_return();
    void s8_build_menu_controls(void *, const void *, int, void *);
  }
  static_assert(offsetof(ui_detail::Hook, original) == 8); // Used by menu_factory.asm.

  bool palette_blocks_input();

  namespace {

    struct NativeListRow {
      std::wstring label;
      std::wstring text;
      std::size_t action;
      int height = 64;
    };

    struct NativeListCell {
      std::int32_t kind = 1, reserved = 0;
      const wchar_t *text = nullptr;
      std::int32_t color = 0x7FFFFFFF, padding = 0;
      void *extra = nullptr;

      std::uint64_t flags = 0;
    };

    static_assert(sizeof(NativeListCell) == 0x28);

    const wchar_t *native_list_label(const NativeListRow *row) {
      return row->label.c_str();
    }

    const wchar_t *native_list_text(const NativeListRow *row) {
      return row->text.c_str();
    }

    NativeListCell *native_label_cell(NativeListCell *output, const NativeListRow *row) {
      *output = {};
      output->text = row->label.c_str();
      return output;
    }

    NativeListCell *native_text_cell(NativeListCell *output, const NativeListRow *row) {
      *output = {};
      output->text = row->text.c_str();
      return output;
    }

    // CCmnInfoList's column descriptor: use editor-owned getters and formatters
    // rather than the original PersonalityData column functions.
    struct NativeListColumn {
      std::int32_t id, reserved;
      const wchar_t *heading;
      std::int32_t width, kind;
      const wchar_t *(*get)(const NativeListRow *);
      void *unused1;
      NativeListCell *(*format)(NativeListCell *, const NativeListRow *);
      void *unused2;
      void *unused3;
      void *count;

      std::uint64_t options;
      std::uint64_t unused4;
    };

    static_assert(sizeof(NativeListColumn) == 0x58);

    // The card list's row text is several cells with tabs between them. The tabs become ends of string
    // in place, once, so a cell is a string inside the row's own text.
    template <int Cell> const wchar_t *native_card_text(const NativeListRow *row) {
      auto &text = const_cast<std::wstring &>(row->text);
      std::replace(text.begin(), text.end(), L'\t', L'\0');
      const wchar_t *cell = text.c_str(), *const end = cell + text.size();
      for (int skipped = 0; skipped < Cell && cell < end; ++skipped)
        cell += std::wcslen(cell) + 1;
      return cell <= end ? cell : L"";
    }

    template <int Cell> NativeListCell *native_card_cell(NativeListCell *output, const NativeListRow *row) {
      *output = {};
      output->text = native_card_text<Cell>(row);
      return output;
    }

    // Columns 0 and 1 are every list's. 2 to 5 are the card list's (DialogSpec.padding = 1): a table
    // narrower by native_card_list_shift, which starts further right by as much (native_list_initialized)
    // so that its left is free for a picture beside it. 6 and 7 are the card list without 재고 (padding = 2):
    // its row text two cells, 기간 and 설명.
    std::array<NativeListColumn, 11> native_list_columns{
        {{0, 0, L"항목", 260, 1, native_list_label, nullptr, native_label_cell, nullptr, nullptr, nullptr, 0x10000FFFF,
          0},
         {1, 0, L"설명", 1140, 1, native_list_text, nullptr, native_text_cell, nullptr, nullptr, nullptr, 0x10000FFFF,
          0},
         {2, 0, L"비책", 220, 1, native_list_label, nullptr, native_label_cell, nullptr, nullptr, nullptr, 0x10000FFFF,
          0},
         {3, 0, L"재고", 90, 1, native_card_text<0>, nullptr, native_card_cell<0>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {4, 0, L"기간", 150, 1, native_card_text<1>, nullptr, native_card_cell<1>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {5, 0, L"설명", 750, 1, native_card_text<2>, nullptr, native_card_cell<2>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {6, 0, L"기간", 150, 1, native_card_text<0>, nullptr, native_card_cell<0>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {7, 0, L"설명", 840, 1, native_card_text<1>, nullptr, native_card_cell<1>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {8, 0, L"시행 중", 140, 1, native_card_text<0>, nullptr, native_card_cell<0>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {9, 0, L"설명", 1000, 1, native_card_text<1>, nullptr, native_card_cell<1>, nullptr, nullptr, nullptr,
          0x10000FFFF, 0},
         {10, 0, L"연월", 260, 1, native_list_label, nullptr, native_label_cell, nullptr, nullptr, nullptr,
          0x10000FFFF, 0}}};
    constexpr int native_card_list_shift = 190;

    const std::array<int, 4> native_order_columns{0, 8, 9, -1};
    const std::array<int, 3> native_column_order{0, 1, -1};
    const std::array<int, 3> native_date_columns{10, 1, -1};
    const std::array<int, 5> native_card_column_order{2, 3, 4, 5, -1};
    const std::array<int, 4> native_plain_card_column_order{2, 6, 7, -1};

    struct NativeListTab {
      const int *columns;
      const wchar_t *label;
      std::uint64_t options;
    };

    // The dialog resolves message IDs in-place; 0xFFFF keeps the supplied label.
    std::array<NativeListTab, 2> native_order_tabs{{{native_order_columns.data(), L"기본", 0xFFFF}, {}}};
    std::array<NativeListTab, 2> native_list_tabs{{{native_column_order.data(), L"기본", 0xFFFF}, {}}};
    std::array<NativeListTab, 2> native_date_tabs{{{native_date_columns.data(), L"기본", 0xFFFF}, {}}};
    std::array<NativeListTab, 2> native_card_tabs{{{native_card_column_order.data(), L"비책", 0xFFFF}, {}}};
    std::array<NativeListTab, 2> native_plain_card_tabs{{{native_plain_card_column_order.data(), L"비책", 0xFFFF}, {}}};

    struct NativeUiPublication {
      domain::GameEpoch epoch{};
      bool ready = false;
    };

    std::mutex native_ui_mutex;
    NativeUiPublication native_ui_publication;
    std::atomic<bool> native_ui_active{false};
    std::uintptr_t native_ui_module = 0;

    // 도시 포인터 표(root+0x546808)는 도시를 늘리는 패치가 다른 자리로 옮기고, 게임 명령의 변위를
    // 새 자리로 고친다. 그 변위를 그대로 읽어 표 자리와 도시 수를 안다(원본이면 0x546808, 51개).
    constexpr std::uintptr_t city_table_start_rva = 0xCDE46;  // [reg+0x546808] 의 변위
    constexpr std::uintptr_t city_table_end_rva = 0x164ED3E;  // 표 끝 [reg+0x5469A8] 의 변위
    constexpr int city_id_capacity = 67;                      // 도시별 정적 배열이 받는 가장 큰 번호

    int native_max_city_id();
    std::size_t native_city_offset() {
      // 끝 자리까지 맞아떨어질 때만 옮긴 표로 본다. 게임 판이 달라 엉뚱한 바이트를 읽으면 원래 자리.
      if (!native_ui_module || native_max_city_id() <= 51)
        return 0x546808;
      return static_cast<std::uint32_t>(*reinterpret_cast<const std::int32_t *>(native_ui_module + city_table_start_rva));
    }

    // 0번 칸을 뺀 도시 번호 최대값. 읽은 값이 이상하면 원본의 51 로 둔다.
    int native_max_city_id() {
      if (!native_ui_module)
        return 51;
      const auto start = *reinterpret_cast<const std::int32_t *>(native_ui_module + city_table_start_rva);
      const auto end = *reinterpret_cast<const std::int32_t *>(native_ui_module + city_table_end_rva);
      const auto bytes = static_cast<std::int64_t>(end) - start;
      if (start <= 0 || bytes % 8 != 0)
        return 51;
      const auto slots = bytes / 8;
      return slots >= 52 && slots <= city_id_capacity + 1 ? static_cast<int>(slots - 1) : 51;
    }

    ui_detail::Hook native_ui_select_hook{};
    ui_detail::Hook native_ui_dialog_hook{};
    ui_detail::Hook native_list_init_hook{};
    ui_detail::Hook native_ui_close_hook{};
    ui_detail::Hook native_ui_input_hook{};
    ui_detail::Hook native_ui_input_event_hook{};
    ui_detail::Hook native_ui_input_click_hook{};
    ui_detail::Hook native_ui_destroy_hook{};
    ui_detail::Hook native_layout_destroy_hook{};
    ui_detail::Hook native_ui_state_close_hook{};
    ui_detail::Hook native_ui_button_hover_hook{};
    ui_detail::Hook native_ui_set_text_hook{};

    enum class NativeDialogStyle { List, Form, CompactForm, Text, MultilineText, Message, GemTree, MultiSelect, CityMap };
    constexpr int owned_event_page_flag = 1 << 8;
    constexpr int view_only_page_flag = 1 << 9;

    struct NativeDialogFrame {
      std::vector<NativeListRow> visible;
      std::array<std::uintptr_t, 2> native_rows{};
      std::optional<std::size_t> selection;
      std::vector<int> selection_values;
      std::array<void *, 64> text_nodes{}, buttons{};
      std::array<bool, 64> disabled{};
      std::array<std::array<int, 4>, 64> button_bounds{};
      std::array<std::array<int, 3>, 64> button_labels{};
      std::array<std::array<int, 4>, 64> button_icons{};
      std::array<scripting::RowBadge, 64> row_badges{}; // resource 0 = plain text
      struct RowSprite {
        std::uint32_t row, slot;
        int resource;
      };
      std::vector<RowSprite> row_sprites;
      std::array<std::array<std::uintptr_t, 2>, 6> city_lists{};
      std::array<std::uintptr_t, 24> city_map_methods{};
      std::uintptr_t *city_map_table = nullptr;
      void *city_source = nullptr;
      int script_owner = 0;
      int input_layer = 6;
      bool confirm_closes = true;
      bool owned_event_page = false;
      bool view_only = false; // 보기 전용 일람표: 고르기 없이 확인 단추만
      bool owner_detached = false;
      bool hide_form_decoration = false;
      bool close_requested = false;
      // A native-owned talk page may advance only after its modal has been removed.
      std::function<void(bool)> after_close;

      // Form tabs: the dialog's own list tab bar, with rows grouped by tab.
      std::vector<std::wstring> tab_labels;
      std::vector<NativeListTab> tab_config;
      std::array<std::uint8_t, 64> row_tabs{};
      std::array<std::array<void *, 3>, 64> row_nodes{}; // button pane, value text, badge image
      // List pages: which text pane last drew which row (index, 0 = label, 1 = text).
      // The list reuses panes while scrolling and never redraws on its own, so SetRow writes here.
      struct ListPane {
        void *pane;
        std::size_t row;
        int column;
      };
      std::vector<ListPane> list_panes;
      int hovered_row = -1; // List dialogs: the row under the mouse, see update_dialog_overlay
      int hovered_action = -1; // List dialogs: the action last sent with RowHovered
      std::vector<int> list_order; // List dialogs: the order the rows were last seen in (native_list_order)
      bool order_columns = false;
      bool date_columns = false;
      bool card_columns = false; // List dialogs: the card list's columns (DialogSpec.padding = 1 or 2)
      bool card_stock = true;    // and they have 재고 (padding 1; 2 has not)
      int tab = 0;

      std::wstring title, caption, input_initial;
      int input_limit = 0;
      void *dialog = nullptr;

      NativeDialogStyle page = NativeDialogStyle::List;
      alignas(16) std::array<std::byte, 0x50> tree_state{};

      std::array<std::byte, 0x138> tree_context{};
      std::array<std::byte, 0x68> tree_owner{};
      std::array<std::byte, 0x18> tree_root{};
    };

    struct NativeUiSession {
      NativeUiPublication source;
      std::vector<std::unique_ptr<NativeDialogFrame>> frames;

      NativeDialogFrame &frame() {
        return *frames.back();
      }

      NativeInputBuffer input;
      bool text_input_open = false;
      void *text_input_owner = nullptr;
      void *text_input_layout = nullptr;

      std::wstring input_result;

      // SetDialogTabs arrives before ShowDialog: the dialog config takes the tab
      // array when the dialog is shown, not when its controls are created.
      int pending_tabs_owner = 0;
      std::vector<std::wstring> pending_tab_labels;
      std::array<std::uint8_t, 64> pending_row_tabs{};
    } native_ui_session;

    struct TreeView {
      void *layout = nullptr;
      void *parent_window = nullptr;
      bool shown = false, categories_bound = false, suspended = false, refresh = false;
      std::unordered_map<std::uint16_t, TreeNode> nodes;

      struct Footer {
        int action;
        bool enabled;
        std::wstring label;
        bool custom_label;
      };

      std::vector<Footer> footers;
    } native_tree_view;

    UiPublication game_publication{};
    bool ui_hooks_installed = false;
    void update_native_tree(void *layout, void *event);
    void native_tree_clicked(void *callback, void **argument);
    void native_tree_footer_clicked(void *callback, void **argument);
    void native_tree_back_clicked(void *callback, void **argument);
    void update_native_window(void *window, void *event);
    void update_native_tree_dialog(void *dialog, void *event);
    void update_dialog_overlay();
    bool native_window_dirty(void *window);
    void native_window_exit(void *state);
    void native_tree_visual(void *gem, int animation);
    ui_detail::Hook tree_update_hook{}, tree_click_hook{}, tree_footer_hook{}, tree_back_hook{};
    ui_detail::Hook tree_dialog_hook{}, tree_visual_hook{}, window_update_hook{}, window_dirty_hook{},
        window_exit_hook{};

    template <class T> T &native_field(void *object, std::size_t offset) {
      return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
    }

    void native_ui_button_hover(void *button) {
      if ((native_field<std::uint32_t>(button, 0x40) & 4) == 0 &&
          native_ui_active.load(std::memory_order_acquire)) {
        for (const auto &frame : native_ui_session.frames) {
          const auto found = std::find(frame->buttons.begin(), frame->buttons.end(), button);
          if (found != frame->buttons.end() && frame->disabled[found - frame->buttons.begin()])
            return;
        }
      }
      reinterpret_cast<void (*)(void *)>(native_ui_button_hover_hook.original)(button);
    }

    // The list widget hands set_text the c_str of our NativeListRow strings; remember the pane.
    const wchar_t *city_private_text(void *pane, const wchar_t *text);

    void native_ui_set_text(void *pane, const wchar_t *text) {
      if (pane && text && native_ui_active.load(std::memory_order_acquire))
        for (const auto &frame : native_ui_session.frames) {
          if (frame->page != NativeDialogStyle::List)
            continue;
          auto &panes = frame->list_panes;
          std::erase_if(panes, [pane](const auto &entry) { return entry.pane == pane; });
          for (std::size_t i = 0; i < frame->visible.size(); ++i) {
            const auto &row = frame->visible[i];
            if (text == row.label.c_str() || text == row.text.c_str()) {
              panes.push_back({pane, i, text == row.label.c_str() ? 0 : 1});
              break;
            }
          }
        }
      if (const auto *replaced = city_private_text(pane, text))
        text = replaced;
      // 통합치트의 교체 확인창은 그대로 두고 꿈과 영혼에서만 손실 경고를 덧붙인다.
      if (text && (*text == L'주' || *text == L'기')) {
        constexpr auto question = L"주인공을 교체하시겠습니까?\n기존 주인공의 소지금만 계승됩니다.";
        constexpr auto notice = L"기존 주인공의 소지금만 계승됩니다.";
        const bool full = std::wcscmp(text, question) == 0;
        if ((full || std::wcscmp(text, notice) == 0) && GetModuleHandleW(L"S8.Pungun.Soul.dll"))
          text = full ? L"주인공을 교체하시겠습니까?\n소지금만 계승되며 주인공의 일부 진행 정보가 사라집니다."
                      : L"소지금만 계승되며 주인공의 일부 진행 정보가 사라집니다.";
      }
      reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_set_text_hook.original)(pane, text);
    }

    void show_native_dialog(NativeDialogStyle page, const scripting::DialogSpec &spec);
    bool council_room_active();
    bool council_exit_requested();
    void close_council_room();
    bool dispatch_mod_event(scripting::Event event, int owner, int action = 0);
    // The game calls into mods from more than one thread (city income is computed on
    // worker threads); managed code runs one dispatch at a time.
    std::recursive_mutex dispatch_lock;
    thread_local int dispatch_depth = 0;

    // A native call that waits for the player (a spoken line) is made from inside a dispatch.
    // The UI thread rebuilds menus while the line is up and needs to dispatch too, so the
    // waiting thread gives the lock up for the wait and takes it back before returning to the mod.
    struct DispatchYield {
      int depth = dispatch_depth;
      DispatchYield() {
        for (int level = 0; level < depth; ++level)
          dispatch_lock.unlock();
      }
      ~DispatchYield() {
        for (int level = 0; level < depth; ++level)
          dispatch_lock.lock();
      }
    };
    void refresh_scene_backgrounds_if_stale();
    thread_local scripting::Event script_callback_event = scripting::Event::Closed;

    // 목록 창 아래 단추 줄(+0x258)의 「결정」만 켜고 끈다. 단추는 줄 +0x1A8 → +0x1A0 부터 여섯 칸이고(0x1697A50 이 같은 길로
    // 누름을 잇는다), 번호는 단추 +0x88, 켜기는 단추 함수표 +0x110 이다. 트리 창 켜기(0x1693230)는 +0x1A0 길이라 여기선 빈다.
    void set_list_confirm_enabled(void *dialog, bool enabled) {
      void *footer = native_field<void *>(dialog, 0x258);
      void *config = native_field<void *>(dialog, 0x290);
      if (!footer || !config)
        return;
      void *bar = native_field<void *>(footer, 0x1A8);
      if (!bar)
        return;
      const int confirm_id = native_field<int>(config, 0x98) != 0 ? 1 : 0;
      for (std::size_t slot = 0; slot < 6; ++slot) {
        void *button = native_field<void *>(bar, 0x1A0 + slot * sizeof(void *));
        if (!button || native_field<int>(button, 0x88) != confirm_id)
          continue;
        auto *vtable = native_field<std::uintptr_t *>(button, 0);
        reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, enabled);
      }
    }

    // 목록 창 아래 단추 줄에서 결정이 아닌 단추(뒤로)를 숨긴다. 숨기기는 단추 함수표 +0x108 이다.
    void hide_list_back_button(void *dialog) {
      void *footer = native_field<void *>(dialog, 0x258);
      void *config = native_field<void *>(dialog, 0x290);
      void *bar = footer ? native_field<void *>(footer, 0x1A8) : nullptr;
      if (!bar || !config)
        return;
      const int confirm_id = native_field<int>(config, 0x98) != 0 ? 1 : 0;
      for (std::size_t slot = 0; slot < 6; ++slot) {
        void *button = native_field<void *>(bar, 0x1A0 + slot * sizeof(void *));
        if (!button || native_field<int>(button, 0x88) == confirm_id)
          continue;
        auto *vtable = native_field<std::uintptr_t *>(button, 0);
        reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, false);
      }
    }

    void restore_native_ui_dialog(void *dialog) {
      auto *vtable = native_field<std::uintptr_t *>(dialog, 0);
      void *controller = native_field<void *>(dialog, 0x238);
      // The retained parent's controller is already on the native modal stack.
      // Show without pushing it again: a duplicate push hides that same parent.
      const bool managed = native_field<bool>(dialog, 0x593);
      native_field<bool>(dialog, 0x593) = false;
      reinterpret_cast<void (*)(void *, bool)>(vtable[0x2C0 / 8])(dialog, true);
      native_field<bool>(dialog, 0x593) = managed;
      native_field<bool>(controller, 0x1CC) = managed;
      reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(dialog, true);
    }

    void native_ui_state_closed(void *state, void *event) {
      if (native_field<std::uintptr_t>(state, 0) == native_ui_module + 0x257E0B8) {
        void *dialog = native_field<void *>(state, 0x478);

        for (const auto &frame : native_ui_session.frames) {
          if (frame->dialog != dialog)
            continue;

          // Pushing a child also finishes the parent's hide animation and
          // emits event 100. That event must not pop the child state.

          if (frame.get() != &native_ui_session.frame() || native_field<int>(dialog, 0x230) == -1)
            return;

          break;
        }
      }

      reinterpret_cast<void (*)(void *, void *)>(native_ui_state_close_hook.original)(state, event);
    }

    void native_ui_state_destroyed(void *state, void *context) {
      void *dialog = native_field<void *>(state, 0x478);

      for (const auto &frame : native_ui_session.frames) {
        if (frame->dialog != dialog)
          continue;

        // CDataSelect's destructor deletes its list before the base layout
        // unregisters. Remove this popup while its children are still alive.
        auto *vtable = native_field<std::uintptr_t *>(dialog, 0);
        reinterpret_cast<void (*)(void *)>(vtable[0x50 / 8])(dialog);
        break;
      }

      reinterpret_cast<void (*)(void *, void *)>(native_ui_destroy_hook.original)(state, context);
    }

    // 화면 파괴(0x1EDE2E0)는 입력 관리자의 활성 화면(+0x5C0)만 비우고 입력 독점 목록(+0x5B8)은 그대로 둔다. 숨기기 전에
    // 파괴된 창이 그 목록에 남으면 이후 클릭이 모두 막힌다(12-18, 야간 평정 닫은 직후의 해설 창). 여기서 함께 뺀다.
    void native_layout_destroyed(void *layout) {
      void *input = reinterpret_cast<void *(*)()>(native_ui_module + 0xF410)();
      const auto *handle = native_field<const std::uint32_t *>(input, 0x5B8);
      auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
      void *node = handle && heads ? heads[*handle] : nullptr;
      while (node && native_field<void *>(node, 0) != layout)
        node = native_field<void *>(node, 8);
      if (node) {
        void *frames[16];
        const auto count = CaptureStackBackTrace(1, static_cast<DWORD>(std::size(frames)), frames, nullptr);
        std::wstring callers;
        for (std::size_t i = 0; i < count; ++i)
          callers += std::format(L" {:x}", reinterpret_cast<std::uintptr_t>(frames[i]) - native_ui_module);
        log_trait(std::format(L"입력 독점 목록에 남은 채 파괴된 화면을 뺌. 부른 곳{}", callers));
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF710)(layout);
      }
      reinterpret_cast<void (*)(void *)>(native_layout_destroy_hook.original)(layout);
    }

    void read_native_selection(NativeDialogFrame &frame) {
      frame.selection_values.clear();
      void *list = native_field<void *>(frame.dialog, 0x250);
      void *core = native_field<void *>(list, 0x140);
      const auto *handle = native_field<const std::uint32_t *>(core, 0x168);
      auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x3B94AC0);
      for (void *node = handle ? heads[*handle] : nullptr; node; node = native_field<void *>(node, 8)) {
        const int index = native_field<int>(node, 0);
        if (index >= 0 && static_cast<std::size_t>(index) < frame.visible.size())
          frame.selection_values.push_back(static_cast<int>(frame.visible[index].action));
      }
    }

    // The rows of a List dialog in the order it shows them (a column header sorts them): indices into
    // frame.visible. Its core (dialog+0x250, then +0x140) holds pointers to our rows at +0x1D0, as many as +0x1D8.
    std::vector<int> native_list_order(const NativeDialogFrame &frame) {
      std::vector<int> order;
      void *list = frame.dialog ? native_field<void *>(frame.dialog, 0x250) : nullptr;
      void *core = list ? native_field<void *>(list, 0x140) : nullptr;
      auto **rows = core ? native_field<NativeListRow **>(core, 0x1D0) : nullptr;
      const int count = core ? native_field<int>(core, 0x1D8) : 0;
      if (!rows || count != static_cast<int>(frame.visible.size()))
        return order;
      for (int at = 0; at < count; ++at) {
        const auto row = rows[at] ? rows[at] - frame.visible.data() : -1;
        if (row < 0 || row >= count)
          return {};
        order.push_back(static_cast<int>(row));
      }
      return order;
    }

    void native_ui_dialog_closed(void *dialog, int result) {
      auto &session = native_ui_session;

      for (const auto &frame : session.frames) {
        if (frame->dialog != dialog)
          continue;

        // Only the top popup may close. Native keyboard/back events also use
        // this entry point, independently of our button callbacks.

        if (frame.get() != &session.frame())
          return;

        if (frame->page == NativeDialogStyle::MultiSelect && result == 0x7FFFFFFD)
          read_native_selection(*frame);

        if (session.text_input_open) {
          // The native footer also maps Backspace to cancel. While a text
          // popup owns input, leave that key to CInputString's deletion path.

          if (session.text_input_layout && result == 0x7FFFFFFE && (GetKeyState(VK_BACK) & 0x8000) != 0)
            return;

          if (session.text_input_layout) {
            native_field<int>(session.text_input_layout, 0x208) = result == 0x7FFFFFFD;
            native_field<int>(session.text_input_layout, 0x204) = 1;
          }

          return;
        }

        break;
      }

      reinterpret_cast<void (*)(void *, int)>(native_ui_close_hook.original)(dialog, result);
    }

    bool native_ui_input_initialized(void *state, void *context) {
      const bool result = reinterpret_cast<bool (*)(void *, void *)>(native_ui_input_hook.original)(state, context);
      auto &session = native_ui_session;

      if (session.text_input_open && (session.frame().page == NativeDialogStyle::Text ||
                                      session.frame().page == NativeDialogStyle::MultilineText)) {
        session.text_input_layout = native_field<void *>(state, 0x478);
        // The input state is the textbox inside our popup. Restore the owning
        // dialog after the engine suspends it so its backdrop/footer remain.
        restore_native_ui_dialog(session.text_input_owner);
      }

      return result;
    }

    bool native_ui_input_event(void *layout, void *event) {
      if (layout == native_ui_session.text_input_layout) {
        // CInputString normally cancels on a click outside the textbox. Here
        // the popup footer owns acceptance/cancellation, so let it receive
        // that click without first popping the input state as cancelled.
        return reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1EDFC50)(layout, event);
      }

      return reinterpret_cast<bool (*)(void *, void *)>(native_ui_input_event_hook.original)(layout, event);
    }

    void native_ui_input_clicked(void *layout) {
      auto &session = native_ui_session;

      if (layout == session.text_input_layout) {
        void *mouse = reinterpret_cast<void *(*)()>(native_ui_module + 0xD4D40)();

        const int x = native_field<int>(mouse, 0x48);
        const int y = native_field<int>(mouse, 0x4C);
        const int left = native_field<int>(layout, 0x20C);
        const int top = native_field<int>(layout, 0x210);

        if (x < left || x > left + native_field<int>(layout, 0x214) || y < top ||
            y > top + native_field<int>(layout, 0x218)) {
          // The textbox captures mouse release. Route releases over its own
          // footer using the controls' live logical positions, not screen pixels.
          void *footer = native_field<void *>(session.text_input_owner, 0x258);
          void *buttons = native_field<void *>(footer, 0x1A8);

          for (int index = 0; index < 6; ++index) {
            void *button = native_field<void *>(buttons, 0x1A0 + index * 8);

            if (!button || !reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1EDE760)(button))
              continue;

            float bx = 0, by = 0;

            for (void *parent = button; parent; parent = native_field<void *>(parent, 8)) {
              bx += native_field<float>(parent, 0x20);
              by += native_field<float>(parent, 0x24);
            }

            if (x >= bx && x <= bx + native_field<int>(button, 0x28) && y >= by &&
                y <= by + native_field<int>(button, 0x2C)) {
              auto *vtable = native_field<std::uintptr_t *>(button, 0);
              reinterpret_cast<void (*)(void *)>(vtable[0x78 / 8])(button);
              break;
            }
          }

          return;
        }
      }

      reinterpret_cast<void (*)(void *)>(native_ui_input_click_hook.original)(layout);
    }

    void begin_native_ui_text_input(void *dialog) {
      auto &session = native_ui_session;
      auto &frame = session.frame();

      if (!frame.input_limit || session.text_input_open)
        return;

      const int owner = frame.script_owner;
      std::string initial(frame.input_initial.size() * 3, '\0');
      const int bytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, frame.input_initial.data(),
                                            static_cast<int>(frame.input_initial.size()), initial.data(),
                                            static_cast<int>(initial.size()), nullptr, nullptr);
      initial.resize(bytes);
      session.text_input_open = true;
      session.text_input_owner = dialog;
      session.input.input_text(native_ui_module, std::move(initial), frame.page == NativeDialogStyle::MultilineText,
                               frame.input_limit, [dialog, owner](NativeInputResult result, std::string text) {
                                 auto &current = native_ui_session;
                                 current.text_input_open = false;
                                 current.text_input_owner = nullptr;
                                 current.text_input_layout = nullptr;
                                 current.input_result.resize(text.size());
                                 const int units = text.empty() ? 0 : MultiByteToWideChar(
                                     CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()),
                                     current.input_result.data(), static_cast<int>(current.input_result.size()));
                                 current.input_result.resize(units);
                                 dispatch_mod_event(scripting::Event::TextInput, owner,
                                                    result == NativeInputResult::Accepted      ? 1
                                                    : result == NativeInputResult::Cancelled   ? 0
                                                    : result == NativeInputResult::InvalidText ? -1
                                                                                               : -2);
                                 native_ui_dialog_closed(dialog, result == NativeInputResult::Accepted ? 0x7FFFFFFD
                                                                                                       : 0x7FFFFFFE);
                               });
    }

    bool apply_native_button_sprite(void *button, std::uint32_t image_slot, int resource) {
      if (!button)
        return false;
      const auto type = native_field<std::uintptr_t>(button, 0) - native_ui_module;
      // The form CButton and the stock command button share the image node array.
      if ((type != 0x25FA310 && type != 0x2602578) || image_slot >= native_field<std::uint32_t>(button, 0x150))
        return false;
      auto **nodes = native_field<void **>(button, 0x148);
      void *node = nodes ? nodes[image_slot] : nullptr;
      if (!node)
        return false;

      const auto node_type = native_field<std::uintptr_t>(node, 0) - native_ui_module;
      if (node_type == 0x274EBA0) {
        using FindImage = void *(*)(void *, void *, int, const char *, int);
        auto *manager = *reinterpret_cast<void **>(native_ui_module + 0x2EA6838);
        void *image = reinterpret_cast<FindImage>(native_ui_module + 0x1EF4A70)(
            manager, native_field<void *>(button, 0x90), resource, nullptr, 1);
        if (!image)
          return false;
        auto *methods = native_field<std::uintptr_t *>(node, 0);
        using GetDrawable = void *(*)(void *, int, int);
        for (int slice = 1; slice <= 9; ++slice)
          if (void *drawable = reinterpret_cast<GetDrawable>(methods[0x88 / 8])(node, 0, slice)) {
            auto *drawable_methods = native_field<std::uintptr_t *>(drawable, 0);
            reinterpret_cast<void (*)(void *, void *)>(drawable_methods[0x20 / 8])(drawable, image);
          }
        return true;
      }
      if (node_type != 0x274E878)
        return false;

      using ApplyImage = void (*)(void *, int, void *, int, int, int, bool);
      // Ordinary form images use direct assignment to the drawable. Command buttons use the scoped resource path.
      const int scoped_resource = type == 0x2602578 ? 1 : 0;
      reinterpret_cast<ApplyImage>(native_ui_module + 0x1D122D0)(node, resource, button, scoped_resource, 1, 0, true);
      return (native_field<std::uint32_t>(node, 0x104) & 0x40) == 0;
    }


    struct NativeButtonParts {
      void *pane;
      void *button;
    };

    NativeButtonParts create_native_button(void *parent, int x, int y, int width, int height) {
      using CreatePane = void *(*)(void *, int, int, int, int);
      void *pane = reinterpret_cast<CreatePane>(native_ui_module + 0x1ED8200)(parent, x, y, width, height);
      void *button = reinterpret_cast<void *(*)(std::size_t)>(native_ui_module + 0xEE70)(0x1E0);
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1694A10)(button);
      using InitializeButton = void (*)(void *, int, int, int, int, void *);
      reinterpret_cast<InitializeButton>(native_ui_module + 0x16945C0)(button, x, y, width, height, parent);
      return {pane, button};
    }

    // The list dialog's tab bar (CTabGroup). Its tab-change event 0x44C passes the
    // group itself; the selected tab index is the group's control value at +0x88.
    constexpr int native_tab_changed_event = 0x44C;

    bool is_native_tab_group(void *part) {
      return native_field<std::uintptr_t>(part, 0) == native_ui_module + 0x2590FA8;
    }

    void apply_native_tab(NativeDialogFrame &frame) {
      for (const auto &row : frame.visible) {
        if (row.action >= frame.row_tabs.size())
          continue;
        const bool shown = frame.row_tabs[row.action] == frame.tab;
        for (void *node : frame.row_nodes[row.action])
          if (node)
            reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(node, shown);
        if (void *button = frame.buttons[row.action]) {
          auto *vtable = native_field<std::uintptr_t *>(button, 0);
          reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, shown);
        }
      }
    }

    void bind_native_tabs(void *dialog, void *group) {
      // The dialog registered its own list-tab handler; a form has no list to
      // switch, so clear that entry and route the change to the script instead.
      auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
      if (void *events = native_field<void *>(group, 0x80)) {
        for (void *node = heads[native_field<std::uint32_t>(events, 0)]; node; node = native_field<void *>(node, 8)) {
          void *entry = native_field<void *>(node, 0);
          if (native_field<int>(entry, 0) == native_tab_changed_event)
            *reinterpret_cast<std::function<void(void *)> *>(static_cast<std::byte *>(entry) + 8) = nullptr;
        }
      }

      std::function<void(void *)> changed = [dialog](void *source) {
        auto &session = native_ui_session;
        if (session.frames.empty() || session.frame().dialog != dialog || session.text_input_open)
          return;
        auto &frame = session.frame();
        const int tab = native_field<int>(source, 0x88);
        if (tab == frame.tab || tab < 0 || static_cast<std::size_t>(tab) >= frame.tab_labels.size())
          return;
        frame.tab = tab;
        apply_native_tab(frame);
        dispatch_mod_event(scripting::Event::TabChanged, frame.script_owner, tab);
      };
      reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(group, native_tab_changed_event,
                                                                               &changed);
    }

    // The dialog hands its list a place and a size (CCmnInfoList's init, 0x5C700; 256, 237, 1420 by 629
    // for this dialog). The card list starts further right and is narrower by as much.
    using NativeListInit = void (*)(void *, int, int, int, int, void *, void *, int, void *, void *, void *, int,
                                    void *, int, int);
    void native_list_initialized(void *list, int x, int y, int width, int height, void *dialog, void *rows, int count,
                                 void *tabs, void *columns, void *fifth, int sixth, void *seventh, int eighth,
                                 int ninth) {
      if (columns == native_list_columns.data() && !native_ui_session.frames.empty() &&
          native_ui_session.frame().card_columns) {
        x += native_card_list_shift;
        width -= native_card_list_shift;
      }
      reinterpret_cast<NativeListInit>(native_list_init_hook.original)(list, x, y, width, height, dialog, rows, count,
                                                                       tabs, columns, fifth, sixth, seventh, eighth,
                                                                       ninth);
    }

    // A pane keeps its place (four floats) at *(pane+0xE8)+0x30, which 0x9ECB0 sets.
    void shift_native_pane(void *pane, float right) {
      void *place = pane ? native_field<void *>(pane, 0xE8) : nullptr;
      if (!place)
        return;
      std::array<float, 4> moved{};
      std::memcpy(moved.data(), static_cast<std::byte *>(place) + 0x30, sizeof(moved));
      moved[0] += right;
      reinterpret_cast<void (*)(void *, const float *)>(native_ui_module + 0x9ECB0)(pane, moved.data());
    }

    // The card list's table starts further right (native_list_initialized). Its white panel and the tabs
    // follow it, so that the paper shows on their left. The panel is the dialog's pane 4 (a framed
    // picture, kind 3, 1428 wide); the tabs are a layout of their own, which keeps its place at +0x20
    // and its root pane at +0xA0, and whose pane 0 is the line under them (kind 3, 1448 wide).
    void narrow_card_list_frame(void *dialog) {
      constexpr int panel_index = 4, panel_width = 1428;
      auto **panes = native_field<void **>(dialog, 0x148);
      void *panel = panes && native_field<int>(dialog, 0x150) > panel_index ? panes[panel_index] : nullptr;
      if (panel && native_field<std::uint8_t>(panel, 0x112) == 3 &&
          native_field<std::uint16_t>(panel, 0xF0) == panel_width) {
        native_field<std::uint16_t>(panel, 0xF0) = static_cast<std::uint16_t>(panel_width - native_card_list_shift);
        shift_native_pane(panel, static_cast<float>(native_card_list_shift));
      }
      if (void *tabs = native_field<void *>(dialog, 0x268)) {
        native_field<float>(tabs, 0x20) += static_cast<float>(native_card_list_shift);
        shift_native_pane(native_field<void *>(tabs, 0xA0), static_cast<float>(native_card_list_shift));
        constexpr int rule_width = 1448;
        auto **parts = native_field<void **>(tabs, 0x148);
        void *rule = parts && native_field<int>(tabs, 0x150) > 0 ? parts[0] : nullptr;
        // The game's own width setter (0x1D15CA0) keeps the pane's left where it is.
        if (rule && native_field<std::uint8_t>(rule, 0x112) == 3 &&
            native_field<std::uint16_t>(rule, 0xF0) == rule_width)
          reinterpret_cast<void (*)(void *, int, bool)>(native_ui_module + 0x1D15CA0)(
              rule, rule_width - native_card_list_shift, true);
      }
    }

    // An event may detach before layout construction or while a child modal covers it.
    // Close only the current, initialized frame, using the same cancel status as its footer.
    void cancel_detached_event_page(NativeDialogFrame &frame) {
      if (!frame.owner_detached || !frame.dialog || frame.close_requested)
        return;
      frame.close_requested = true;
      auto *methods = native_field<std::uintptr_t *>(frame.dialog, 0);
      reinterpret_cast<void (*)(void *, int)>(methods[0x2C8 / 8])(frame.dialog, 0x7FFFFFFE);
    }

    void native_ui_dialog_initialized(void *dialog, void *config) {
      reinterpret_cast<void (*)(void *, void *)>(native_ui_dialog_hook.original)(dialog, config);
      refresh_scene_backgrounds_if_stale(); // a loaded or new game, before its first scene

      auto &session = native_ui_session;

      if (native_field<const void *>(config, 0x18) != native_list_columns.data())
        return;

      session.frame().dialog = dialog;

      auto *dialog_vtable = native_field<std::uintptr_t *>(dialog, 0);
      reinterpret_cast<void (*)(void *, int)>(dialog_vtable[0x80 / 8])(dialog, session.frame().input_layer);

      if (session.frame().page == NativeDialogStyle::GemTree) {
        // The selection state supplies modal lifetime; the game's own tree supplies its UI.
        void *panes = native_field<void *>(dialog, 0x148);
        void *background = native_field<void *>(panes, sizeof(void *));
        reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(background, false);

        for (std::size_t offset : {0x250u, 0x258u, 0x268u, 0x270u}) {
          void *child = native_field<void *>(dialog, offset);

          if (child) {
            auto *vtable = native_field<std::uintptr_t *>(child, 0);
            reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(child, false);
          }
        }

        auto &state = session.frame().tree_state;
        native_field<std::uintptr_t>(state.data(), 0) = native_ui_module + 0x26988C8;
        native_field<int>(state.data(), 0x2C) = 1; // Full unlock tree, including common/status categories.
        // Init resolves its UI parent through context->owner->root->layout.
        // Keep that indirection alive in the frame and point it at this modal,
        // not the suspended city's CityUILayoutRoot.
        auto &frame = session.frame();
        native_field<void *>(state.data(), 0x18) = frame.tree_context.data();
        native_field<void *>(frame.tree_context.data(), 0x130) = frame.tree_owner.data();
        native_field<void *>(frame.tree_owner.data(), 0x60) = frame.tree_root.data();
        native_field<void *>(frame.tree_root.data(), 0x10) = dialog;
        // Init creates the normal native objects, but its game-state Update (which
        // charges courage and changes the selected category) is never called.
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x183B180)(state.data());
        native_tree_view.layout = native_field<void *>(state.data(), 0x20);
        // CityStateGemUnlock::Init registers the tree but leaves it hidden;
        // normally the city state machine performs Show afterwards. Our modal
        // owns that step. The temporary COfsLayout belongs to the city scene,
        // not this modal: unregister and destroy it before it can receive events.
        void *offset_layout = native_field<void *>(state.data(), 0x30);
        native_field<void *>(state.data(), 0x30) = nullptr;
        alignas(16) std::array<std::byte, 0x38> offset_state{};
        native_field<void *>(offset_state.data(), 0x30) = offset_layout;
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x183B0E0)(offset_state.data());
        // Init already registered the tree and its children on the inherited
        // input layer. Changing it afterwards leaves callbacks on the old layer.
        native_tree_view.shown = false;
        native_tree_view.categories_bound = false;
        return;
      }

      const bool list_page =
          session.frame().page == NativeDialogStyle::List || session.frame().page == NativeDialogStyle::MultiSelect;

      if (session.frame().page == NativeDialogStyle::MultiSelect) {
        void *list = native_field<void *>(dialog, 0x250);
        void *core = native_field<void *>(list, 0x140);
        const auto *handle = native_field<const std::uint32_t *>(core, 0x168);
        for (int action : session.frame().selection_values) {
          const auto &rows = session.frame().visible;
          const auto found =
              std::find_if(rows.begin(), rows.end(), [action](const auto &row) { return row.action == action; });
          void *node = reinterpret_cast<void *(*)(void *, std::uint32_t, bool)>(native_ui_module + 0x11050)(
              reinterpret_cast<void *>(native_ui_module + 0x3B94AB0), *handle, true);
          *static_cast<int *>(node) = static_cast<int>(found - rows.begin());
        }
      }

      if (session.frame().page == NativeDialogStyle::MultiSelect) {
        reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x37F10)(
            dialog, static_cast<int>(session.frame().selection_values.size()),
            static_cast<int>(session.frame().visible.size()));
      }

      // Keep the game's backdrop and heading. Form controls replace the list,
      // tabs and scrollbar on the editor's own detail pages. Keep the native
      // octagonal confirm/back footer, including its layout and input controls.

      if (!list_page)
        for (std::size_t offset : {0x250u, 0x268u, 0x270u}) {
          void *part = native_field<void *>(dialog, offset);

          if (part && !session.frame().tab_config.empty() && is_native_tab_group(part)) {
            bind_native_tabs(dialog, part);
            continue;
          }

          if (part) {
            auto *vtable = native_field<std::uintptr_t *>(part, 0);
            reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(part, false);
          }
        }

      std::function<void(void *)> footer_clicked = [dialog](void *button) {
        if (native_ui_session.frame().dialog != dialog)
          return;

        void *current_config = native_field<void *>(dialog, 0x290);

        const int confirm_id = native_field<int>(current_config, 0x98) != 0 ? 1 : 0;
        bool confirmed = native_field<int>(button, 0x88) == confirm_id;
        auto &current = native_ui_session;

        if (confirmed && current.frame().page == NativeDialogStyle::List && !current.frame().selection &&
            !current.frame().view_only) {
          if (!current.frame().owned_event_page)
            return;
          confirmed = false;
        }

        if (confirmed && !current.frame().confirm_closes) {
          if (current.frame().selection)
            dispatch_mod_event(scripting::Event::Select, current.frame().script_owner,
                               static_cast<int>(*current.frame().selection));
          return;
        }

        if (!confirmed)
          current.frame().selection.reset();

        auto *vtable = native_field<std::uintptr_t *>(dialog, 0);
        reinterpret_cast<void (*)(void *, int)>(vtable[0x2C8 / 8])(dialog, confirmed ? 0x7FFFFFFD : 0x7FFFFFFE);
      };

      reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x1697A50)(native_field<void *>(dialog, 0x258),
                                                                               &footer_clicked);

      if (list_page) {
        if (session.frame().card_columns)
          narrow_card_list_frame(dialog);
        reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x38550)(dialog, true);
        if (session.frame().view_only)
          hide_list_back_button(dialog); // 보기 전용 일람표는 확인 단추 하나만 둔다
        else if (session.frame().page == NativeDialogStyle::List)
          set_list_confirm_enabled(dialog, session.frame().selection.has_value()); // 줄을 고르기 전에는 결정을 막는다
        cancel_detached_event_page(session.frame());
        return;
      }

      if (session.frame().hide_form_decoration) {
        // The backdrop list belongs to the object referenced by dialog+0x180.
        // Keep its input layer and hide only the background controls.
        void *backgrounds = native_field<void *>(dialog, 0x180);
        if (backgrounds) {
          void *handle = native_field<void *>(backgrounds, 8);
          if (handle) {
            const auto index = native_field<std::uint32_t>(handle, 0);
            auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
            for (void *node = heads[index]; node; node = native_field<void *>(node, 8)) {
              void *entry = native_field<void *>(node, 0);
              const int id = native_field<int>(entry, 0);
              if (id != 2 && id != 3)
                continue;
              void *background = native_field<void *>(entry, 8);
              auto *methods = native_field<std::uintptr_t *>(background, 0);
              reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(background, false);
            }
          }
        }
        void *group = static_cast<std::byte *>(dialog) + 0x140;
        auto **panes = native_field<void **>(group, 8);
        const int count = native_field<int>(group, 0x10);
        for (int index = 1; index < count; ++index)
          if (panes[index])
            reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(panes[index], false);
        void *footer = native_field<void *>(dialog, 0x258);
        auto *methods = native_field<std::uintptr_t *>(footer, 0);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x108 / 8])(footer, false);
        reinterpret_cast<void (*)(void *, bool)>(methods[0x120 / 8])(footer, false);
      }

      const bool compact =
          session.frame().page == NativeDialogStyle::Text || session.frame().page == NativeDialogStyle::CompactForm;

      if (compact) {
        // Scale the background subtree, including the generated texture children.
        // Resizing its container alone leaves those textures at their original size.
        void *resource_group = static_cast<std::byte *>(dialog) + 0x140;

        auto **panes = native_field<void **>(resource_group, 8);
        const int count = native_field<int>(resource_group, 0x10);
        void *background = panes[1];

        const auto xy = reinterpret_cast<std::uint64_t (*)(void *)>(native_ui_module + 0x1D16250)(background);
        using SetPaneProperty = void (*)(void *, int, double);
        reinterpret_cast<SetPaneProperty>(native_ui_module + 0xAAB2E0)(background, 6, 0.6);
        reinterpret_cast<SetPaneProperty>(native_ui_module + 0xAAB2E0)(background, 7, 0.5);
        reinterpret_cast<void (*)(void *, float, float)>(native_ui_module + 0x1D12640)(
            background, static_cast<float>(static_cast<std::int32_t>(xy)) * 0.6f + 384.0f,
            static_cast<float>(static_cast<std::int32_t>(xy >> 32)) * 0.5f + 270.0f);

        for (int index = 5; index < count; ++index)
          reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x1D15BC0)(panes[index], false);
        void *footer = native_field<void *>(dialog, 0x258);
        // This operation translates the existing footer; it does not set an
        // absolute position. Keep its native horizontal alignment.
        reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x1EE0760)(footer, 0, -300);
      }
      // A form does not select list rows; enable confirm independently of the
      // hidden list's selection count.
      reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x38550)(dialog, true);
      // CLayout updates and destroys interactive children through its descriptor
      // group, not merely through the rendered scene/parent relationship.
      void *group = static_cast<std::byte *>(dialog) + 0x140;

      const int first_control = native_field<int>(group, 0x10);
      const int form_count =
          session.frame().page == NativeDialogStyle::Message ? 0 : static_cast<int>(session.frame().visible.size());

      if (form_count > 0) {
        void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)();
        void *allocator = native_field<void *>(manager, 0x28);

        auto *allocation_vtable = native_field<std::uintptr_t *>(allocator, 0);
        const std::array<std::uint64_t, 2> allocation_tag{0x37, 0};

        for (std::size_t offset : {std::size_t{0}, std::size_t{8}}) {
          const std::size_t stride = offset == 0 ? 0x60 : sizeof(void *);
          const std::size_t old_size = static_cast<std::size_t>(first_control) * stride;
          const std::size_t new_size = static_cast<std::size_t>(first_control + form_count) * stride;
          auto *previous = native_field<std::byte *>(group, offset);
          auto *extended = reinterpret_cast<std::byte *(*)(void *, std::size_t, const void *)>(
              allocation_vtable[0x28 / 8])(allocator, new_size, allocation_tag.data());

          std::copy_n(previous, old_size, extended);
          std::fill(extended + old_size, extended + new_size, std::byte{});
          native_field<std::byte *>(group, offset) = extended;
          reinterpret_cast<void (*)(void *, void *)>(allocation_vtable[0x58 / 8])(allocator, previous);
        }

        native_field<int>(group, 0x10) = first_control + form_count;
      }
      // Resource-based dialogs bypass the descriptor factory. Create native children
      // after the resource layout exists, using the same constructors as type 14/1.
      // Each tab lays its rows out from the top; without tabs every row is on tab 0.
      std::array<int, 8> tab_y{};
      tab_y.fill(session.frame().page == NativeDialogStyle::Form ? 240 : 430);

      const int button_x = compact ? 600 : 280;
      const int text_x = compact ? 850 : 530;

      for (std::size_t index = 0; index < session.frame().visible.size(); ++index) {
        const auto *row = &session.frame().visible[index];
        const bool confirm = session.frame().page == NativeDialogStyle::Message;
        const std::size_t action = row->action;
        int &y = tab_y[action < session.frame().row_tabs.size() ? session.frame().row_tabs[action] : 0];

        const auto [label_x, label_y, font_size] = confirm ? std::array<int, 3>{} : session.frame().button_labels[action];

        if (!confirm) {
          // Resource children need a pane in the parent's scene, just like the
          // descriptor factory's type-14 controls. Parenting the C++ object alone
          // registers input/lifetime but does not attach its rendered resource.
          const auto &bounds = session.frame().button_bounds[action];
          const auto [x, top, width, height] = bounds[2] ? bounds : std::array{button_x, y, 220, 48};
          const auto [pane, button] = create_native_button(dialog, x, top, width, height);

          auto *button_vtable = native_field<std::uintptr_t *>(button, 0);
          reinterpret_cast<void (*)(void *, const wchar_t *)>(button_vtable[0x298 / 8])(button, font_size ? L"" : row->label.c_str());
          const int control_id = first_control + static_cast<int>(index);
          native_field<int>(button, 0x88) = control_id;
          native_field<int>(button, 0x8C) = 1;

          auto *descriptor = native_field<std::byte *>(group, 0) + control_id * 0x60;
          native_field<int>(descriptor, 0) = 14;
          native_field<int>(descriptor, 4) = x;
          native_field<int>(descriptor, 8) = top;
          native_field<int>(descriptor, 0xC) = width;
          native_field<int>(descriptor, 0x10) = height;
          native_field<std::uint64_t>(descriptor, 0x18) = 0xFFFF;
          native_field<const wchar_t *>(descriptor, 0x20) = row->label.c_str();
          native_field<void **>(group, 8)[control_id] = pane;
          reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0x1D16E10)(group, control_id, button);
          session.frame().buttons[action] = button;
          if (action < session.frame().row_nodes.size())
            session.frame().row_nodes[action][0] = pane;
          if (session.frame().disabled[action]) {
            reinterpret_cast<void (*)(void *, bool)>(button_vtable[0x110 / 8])(button, false);
            reinterpret_cast<void (*)(void *, bool)>(button_vtable[0x120 / 8])(button, false);
          }
          for (const auto &sprite : session.frame().row_sprites)
            if (sprite.row == action)
              apply_native_button_sprite(button, sprite.slot, sprite.resource);

          std::function<void(void *)> clicked = [dialog, action](void *) {
            auto &current = native_ui_session;

            if (current.frame().dialog != dialog || current.text_input_open || current.frame().disabled[action])
              return;

            dispatch_mod_event(scripting::Event::Click, current.frame().script_owner, static_cast<int>(action));
          };
          // CButton emits 0x7FFFFFFE on activation; 0x44C is the tab-change event.
          reinterpret_cast<void (*)(void *, int, void *)>(native_ui_module + 0xEF40)(button, 0x7FFFFFFE, &clicked);
        }

        auto reserve_node = [&] {
          // CreateText does not grow the resource's node array. The native
          // descriptor path first reserves a node via CreatePane (1ED8200).
          // Mirror that reservation before adding text to this loaded layout.
          void *resource = native_field<void *>(dialog, 0x98);
          void *scene = native_field<void *>(resource, 0x10);
          void *nodes = static_cast<std::byte *>(scene) + 0x18;

          auto *nodes_vtable = native_field<std::uintptr_t *>(nodes, 0);
          // Slot 0x60 adds that many entries to a 16-bit capacity (slot 0x20): add one only when full.
          const auto count = reinterpret_cast<std::size_t (*)(void *)>(nodes_vtable[0x18 / 8])(nodes);
          const auto capacity = reinterpret_cast<std::uint16_t (*)(void *)>(nodes_vtable[0x20 / 8])(nodes);
          if (count >= capacity)
            reinterpret_cast<void (*)(void *, std::size_t)>(nodes_vtable[0x60 / 8])(nodes, 1);
        };

        if (!confirm) {
          const auto [resource, x, top, size] = session.frame().button_icons[action];
          if (size) {
            reserve_node();
            using CreateImage = void *(*)(void *, int, int, int, int, int);
            void *icon = reinterpret_cast<CreateImage>(native_ui_module + 0x1ED5570)(
                dialog, x, top, size, size, resource);
            if (icon && (native_field<std::uint32_t>(icon, 0x104) & 0x40)) {
              using ApplyImage = void (*)(void *, int, void *, int, int, int, bool);
              reinterpret_cast<ApplyImage>(native_ui_module + 0x1D122D0)(icon, resource, dialog, 1, 1, 0, true);
            }
          }
        }

        auto create_text = [&](int x, int top, int width, int height, const wchar_t *value, int size, int palette) {
          reserve_node();
          using CreateText = void *(*)(void *, int, int, int, int, const wchar_t *);
          void *text = reinterpret_cast<CreateText>(native_ui_module + 0x1EDAB20)(
              dialog, x, top, width, height, value);
          // Text flags encode size in bits 25..31 and top-left alignment in bit 0.
          reinterpret_cast<void (*)(void *, std::uint64_t)>(native_ui_module +
                                                            0x1D13550)(text, (static_cast<std::uint64_t>(size) << 25) | 1);
          reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x1D167B0)(text, palette);
          return text;
        };

        if (font_size)
          create_text(label_x, label_y, session.frame().button_bounds[action][2], font_size + 8,
                      row->label.c_str(), font_size, 0);
        if (!session.frame().hide_form_decoration && action < session.frame().text_nodes.size()) {
          const auto badge = session.frame().row_badges[action];
          if (badge.resource) {
            // Game badges are a pill image with the name centred on it (24px glyphs).
            reserve_node();
            using CreateImage = void *(*)(void *, int, int, int, int, int);
            void *image = reinterpret_cast<CreateImage>(native_ui_module + 0x1ED5570)(
                dialog, text_x, y + 8, badge.width, badge.height, badge.resource);
            if (image && (native_field<std::uint32_t>(image, 0x104) & 0x40)) {
              using ApplyImage = void (*)(void *, int, void *, int, int, int, bool);
              reinterpret_cast<ApplyImage>(native_ui_module + 0x1D122D0)(image, badge.resource, dialog, 1, 1, 0, true);
            }
            session.frame().row_nodes[action][2] = image;
            const int glyphs = static_cast<int>(row->text.size()) * 24;
            session.frame().text_nodes[action] = session.frame().row_nodes[action][1] =
                create_text(text_x + std::max(0, (badge.width - glyphs) / 2), y + 8 + (badge.height - 28) / 2,
                            badge.width, 32, row->text.c_str(), 24, badge.palette);
          } else {
            session.frame().text_nodes[action] = session.frame().row_nodes[action][1] = create_text(
                text_x, y + 12, compact ? 450 : 1110, row->height > 64 ? row->height : 60, row->text.c_str(), 24, 1);
          }
        }

        y += row->height;
      }

      if (!session.frame().tab_config.empty())
        apply_native_tab(session.frame());

      if (session.frame().page == NativeDialogStyle::Text || session.frame().page == NativeDialogStyle::MultilineText)
        begin_native_ui_text_input(dialog);
      else if (session.frame().page == NativeDialogStyle::Message)
        cancel_detached_event_page(session.frame());
    }

    void native_ui_selected(void *dialog, void *control) {
      refresh_scene_backgrounds_if_stale();
      auto &session = native_ui_session;
      void *config = native_field<void *>(dialog, 0x290);

      if (native_ui_active.load(std::memory_order_acquire) && config &&
          native_field<const void *>(config, 0x18) == native_list_columns.data()) {
        if (session.frame().dialog != dialog || session.text_input_open)
          return;

        if (session.frame().page == NativeDialogStyle::MultiSelect) {
          reinterpret_cast<void (*)(void *, void *)>(native_ui_select_hook.original)(dialog, control);
          reinterpret_cast<void (*)(void *, bool)>(native_ui_module + 0x38550)(dialog, true);
          read_native_selection(session.frame());
          dispatch_mod_event(Event::Select, session.frame().script_owner);
          return;
        }

        void *list = native_field<void *>(dialog, 0x250);
        void *core = native_field<void *>(list, 0x140);

        auto *handle = native_field<const std::uint32_t *>(core, 0x168);

        if (session.frame().owned_event_page)
          session.frame().selection.reset();
        if (handle) {
          auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x3B94AC0);
          void *node = heads[*handle];

          if (node) {
            const int index = native_field<int>(node, 0);
            auto **data = native_field<NativeListRow **>(core, 0x1D0);
            if (index >= 0 && static_cast<std::size_t>(index) < session.frame().visible.size() && data && data[index])
              session.frame().selection = data[index]->action;
          }
        }

        if (session.frame().page == NativeDialogStyle::List && !session.frame().view_only)
          set_list_confirm_enabled(dialog, session.frame().selection.has_value());

        if (session.frame().selection) {
          const std::size_t action = *session.frame().selection;
          dispatch_mod_event(scripting::Event::Select, session.frame().script_owner, static_cast<int>(action));
        } else if (session.frame().owned_event_page) {
          dispatch_mod_event(scripting::Event::Select, session.frame().script_owner, -1);
        }

        return;
      }

      reinterpret_cast<void (*)(void *, void *)>(native_ui_select_hook.original)(dialog, control);
    }

    void finish_native_dialog(void *state) {
      auto &session = native_ui_session;
      auto &frame = session.frame();
      if (frame.owned_event_page)
        frame.close_requested = true;
      // 마우스로 줄을 누르면 고름 훅을 거치지 않고 곧장 결정으로 닫혀 고른 값이 비어 0 줄이 넘어간다(12-09 전역 선포 창).
      // 그때는 마우스가 올라가 있던 줄을 고른 것으로 친다.
      if (frame.page == NativeDialogStyle::List && !frame.selection && frame.hovered_row >= 0 && frame.hovered_action >= 0 &&
          native_field<int>(state, 8) == 0x7FFFFFFD)
        frame.selection = static_cast<std::size_t>(frame.hovered_action);
      const bool accepted = native_field<int>(state, 8) == 0x7FFFFFFD && !frame.owner_detached &&
                            !(frame.page == NativeDialogStyle::List && !frame.selection && !frame.view_only); // 고른 줄 없이 결정하면 뒤로로 친다

      if (frame.page == NativeDialogStyle::GemTree) {
        // Native tree construction pushes its caption; Exit only destroys layouts.
        reinterpret_cast<void (*)(void *, int)>(native_ui_module +
                                                0x16913E0)(*reinterpret_cast<void **>(native_ui_module + 0x350A4C0), 0);
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x183B0E0)(frame.tree_state.data());
        native_tree_view.layout = nullptr;
      }
      if (session.frames.size() == 1) {
        void *parent = native_tree_view.parent_window;
        native_tree_view.parent_window = nullptr;
        if (parent) {
          // The selection modal hid the enclosing EditInGameUIRootLayout, not
          // just its protagonist window. Restore its retained animation without
          // pushing another entry onto the game's modal stack.
          void *root = native_field<void *>(parent, 8);
          void *animation = native_field<void *>(root, 0x1C8);

          const bool managed = native_field<bool>(animation, 0x1CC);
          native_field<bool>(animation, 0x1CC) = false;

          const auto caption_flags = native_field<std::uint32_t>(animation, 0x1C0);
          native_field<std::uint32_t>(animation, 0x1C0) = caption_flags & ~0x5u;
          reinterpret_cast<void (*)(void *, int, int)>(native_ui_module +
                                                       0x1697F90)(animation, native_field<int>(animation, 0x1C4), 0);
          native_field<std::uint32_t>(animation, 0x1C0) = caption_flags;
          native_field<bool>(animation, 0x1CC) = managed;

          auto *root_vtable = native_field<std::uintptr_t *>(root, 0);
          reinterpret_cast<void (*)(void *, bool)>(root_vtable[0x108 / 8])(root, true);
          reinterpret_cast<void (*)(void *, bool)>(root_vtable[0x120 / 8])(root, true);

          auto *vtable = native_field<std::uintptr_t *>(parent, 0);
          reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(parent, true);
        }
      }

      if (frame.script_owner >= 0)
        dispatch_mod_event(scripting::Event::Closing, frame.script_owner,
                           accepted ? static_cast<int>(frame.selection.value_or(0)) : -1);
      auto after_close = std::move(frame.after_close);
      if (frame.page == NativeDialogStyle::CityMap) {
        for (auto &list : frame.city_lists) {
          auto *vtable = reinterpret_cast<std::uintptr_t *>(list[0]);
          reinterpret_cast<void (*)(void *, unsigned)>(vtable[0])(list.data(), 0);
        }
      } else {
        reinterpret_cast<void (*)(void *)>(native_ui_module + 0x72DD0)(frame.native_rows.data());
      }

      session.frames.pop_back();

      if (session.frames.empty()) {
        if (after_close && !council_exit_requested()) {
          after_close(accepted);
          if (!session.frames.empty())
            return;
        }
        // Owner zero resumes deferred event choices after the closed frame is gone.
        if (!council_exit_requested())
          dispatch_mod_event(scripting::Event::Resume, 0);
        if (!session.frames.empty())
          return;
        if (council_room_active())
          return;
        dispatch_mod_event(scripting::Event::Closed, 0);
        native_ui_active.store(false, std::memory_order_release);
        return;
      }

      auto &parent = session.frame();
      restore_native_ui_dialog(parent.dialog);
      if (parent.page == NativeDialogStyle::GemTree) {
        native_tree_view.suspended = false;
        native_tree_view.shown = false;
      }

      if (after_close && !council_exit_requested()) {
        after_close(accepted);
        if (&session.frame() != &parent)
          return;
      }
      if (parent.owner_detached) {
        cancel_detached_event_page(parent);
        return;
      }
      if (parent.script_owner > 0)
        dispatch_mod_event(scripting::Event::Resume, parent.script_owner);

      if (parent.input_limit)
        begin_native_ui_text_input(parent.dialog);

      dispatch_mod_event(scripting::Event::Resume, 0);
    }

    void show_native_dialog(NativeDialogStyle page, const scripting::DialogSpec &spec) {
      auto &session = native_ui_session;

      const int input_layer = session.frames.empty() ? 6
                                                     : session.frame().input_layer +
                                                           (session.frame().page == NativeDialogStyle::GemTree ? 2 : 1);

      if (!session.frames.empty()) {
        void *parent = session.frame().dialog;

        auto *vtable = native_field<std::uintptr_t *>(parent, 0);
        reinterpret_cast<void (*)(void *, bool)>(vtable[0x120 / 8])(parent, false);
        if (session.frame().page == NativeDialogStyle::GemTree) {
          native_tree_view.suspended = true;
          auto *tree_vtable = native_field<std::uintptr_t *>(native_tree_view.layout, 0);
          reinterpret_cast<void (*)(void *, bool)>(tree_vtable[0x120 / 8])(native_tree_view.layout, false);
          reinterpret_cast<void (*)(void *, bool)>(tree_vtable[0x108 / 8])(native_tree_view.layout, false);
        }
      }

      session.frames.push_back(std::make_unique<NativeDialogFrame>());
      session.frame().page = page;
      session.frame().input_layer = input_layer;

      auto &frame = session.frame();
      frame.script_owner = spec.owner;
      frame.confirm_closes = spec.confirm_closes != 0;
      // DialogSpec.Padding bit 8 is reserved for the SDK's ordered world-event pages.
      frame.owned_event_page = (page == NativeDialogStyle::List || page == NativeDialogStyle::Message) &&
                               spec.padding == owned_event_page_flag;
      frame.date_columns = page == NativeDialogStyle::List && spec.padding == (view_only_page_flag | 4);
      frame.view_only = frame.date_columns || (page == NativeDialogStyle::List && spec.padding == view_only_page_flag);
      frame.card_columns = page == NativeDialogStyle::List && (spec.padding == 1 || spec.padding == 2);
      frame.card_stock = spec.padding != 2;
      frame.order_columns = page == NativeDialogStyle::List && spec.padding == 3;
      frame.title = spec.title;
      frame.caption = spec.caption;
      if (spec.selection_count)
        frame.selection_values.assign(spec.selection, spec.selection + spec.selection_count);

      for (int i = 0; i < spec.count; ++i)
        frame.visible.push_back({spec.rows[i].label, spec.rows[i].text, static_cast<std::size_t>(spec.rows[i].action),
                                 spec.rows[i].height});

      if (session.pending_tabs_owner == spec.owner && page == NativeDialogStyle::Form) {
        frame.tab_labels = std::move(session.pending_tab_labels);
        for (const auto &label : frame.tab_labels)
          frame.tab_config.push_back({native_column_order.data(), label.c_str(), 0xFFFF});
        frame.tab_config.push_back({}); // terminator: the dialog counts tabs up to a null column list
        frame.row_tabs = session.pending_row_tabs;
      }
      session.pending_tabs_owner = 0;
      session.pending_tab_labels.clear();

      if (page == NativeDialogStyle::CityMap) {
        // The original selector owns its map, native city list/detail windows,
        // animation and cancellation. Mode 3 selects a city; it does not dispatch a march.
        struct CityNode { void *city; CityNode *next; };
        auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
        std::vector<CityNode> nodes(spec.count);
        for (int index = 0; index < spec.count; ++index)
          nodes[index] = {native_field<void *>(root, native_city_offset() + spec.rows[index].action * sizeof(void *)),
                          index + 1 < spec.count ? &nodes[index + 1] : nullptr};

        alignas(16) std::array<std::byte, 0x80> config{};
        for (std::size_t index = 0; index < frame.city_lists.size(); ++index) {
          auto &list = frame.city_lists[index];
          list[0] = native_ui_module + 0x258BFE8;
          reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10D10)(list.data());
          native_field<void *>(config.data(), index * sizeof(void *)) = list.data();
        }
        CityNode *first = nodes.data(), *end = nullptr;
        reinterpret_cast<void (*)(void *, CityNode **, CityNode **)>(native_ui_module + 0x30340)(
            frame.city_lists[3].data(), &first, &end);
        void *source = native_field<void *>(root, native_city_offset() + spec.reserved * sizeof(void *));
        frame.city_source = source;
        native_field<std::uint8_t>(config.data(), 0x30) = 3;
        native_field<void *>(config.data(), 0x38) = source;
        native_field<void *>(config.data(), 0x48) =
            reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x17121D0)(source);
        native_field<int>(config.data(), 0x78) = 0x7FFFFFFF;

        std::function<void(void *)> completed = [](void *state) {
          auto &selected = native_ui_session.frame();
          native_field<std::uintptr_t *>(state, 0) = selected.city_map_table;
          const auto *handle = reinterpret_cast<const std::uint32_t *>(selected.city_lists[0][1]);
          auto **heads = *reinterpret_cast<void ***>(native_ui_module + 0x34C8630);
          void *node = handle ? heads[*handle] : nullptr;
          if (node)
            selected.selection = native_field<std::uint8_t>(native_field<void *>(node, 0), 8);
          finish_native_dialog(state);
        };
        void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
        using Enqueue = void (*)(void *, const char *, void *, std::function<void(void *)> *);
        reinterpret_cast<Enqueue>(native_ui_module + 0xF3120)(
            manager, "ConferenceDepartCityDlgState", config.data(), &completed);
        const auto count = native_field<std::size_t>(manager, 0x30);
        auto *queue = native_field<std::byte *>(manager, 0x40);
        void *state = native_field<void *>(queue, (count - 1) * 0x10 + 8);
        frame.city_map_table = native_field<std::uintptr_t *>(state, 0);
        std::copy_n(frame.city_map_table - 1, frame.city_map_methods.size(), frame.city_map_methods.data());
        auto *methods = frame.city_map_methods.data() + 1;
        methods[0x10 / 8] = reinterpret_cast<std::uintptr_t>(+[](void *state) {
          auto &view = native_ui_session.frame();
          reinterpret_cast<void (*)(void *)>(view.city_map_table[0x10 / 8])(state);
          void *map = native_field<void *>(state, 0x480);
          void *cities = native_field<void *>(map, 0x1D8);
          native_field<void *>(cities, 0x210) = view.city_source;
          void *caption = native_field<void *>(map, 0x538);
          reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1EF6360)(
              native_field<void *>(caption, 0x1A0), view.title.c_str());
        });
        methods[0x30 / 8] = reinterpret_cast<std::uintptr_t>(+[](void *state) {
          auto &view = native_ui_session.frame();
          void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
          const auto count = native_field<std::size_t>(manager, 0x10);
          auto **states = native_field<void **>(manager, 0x20);
          void *map = native_field<void *>(state, 0x480);
          if ((native_field<std::uint8_t>(state, 0x478) == 6 || council_exit_requested()) &&
              count && states[count - 1] == state &&
              (!map || !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x168EB70)(map))) {
            native_field<int>(state, 8) = 0x7FFFFFFE;
            reinterpret_cast<void (*)(void *)>(native_ui_module + 0xF150)(manager);
            return;
          }
          reinterpret_cast<void (*)(void *)>(view.city_map_table[0x30 / 8])(state);
        });
        native_field<std::uintptr_t *>(state, 0) = methods;
        return;
      }

      // The count at config+0x10 limits selection; it does not enumerate rows.
      // Supply the engine's linked list at config+0. Its nodes own only row pointers.
      struct RowNode {
        NativeListRow *row;
        RowNode *next;
      };

      std::vector<RowNode> nodes(session.frame().visible.size());

      for (std::size_t index = 0; index < nodes.size(); ++index) {
        nodes[index] = {&session.frame().visible[index], index + 1 < nodes.size() ? &nodes[index + 1] : nullptr};
      }

      session.frame().native_rows = {native_ui_module + 0x25869F8, 0};
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x10D10)(session.frame().native_rows.data());
      RowNode *first = nodes.empty() ? nullptr : nodes.data();
      RowNode *end = nullptr;
      reinterpret_cast<void (*)(void *, RowNode **, RowNode **)>(native_ui_module + 0x30340)(
          session.frame().native_rows.data(), &first, &end);

      // Use the engine constructor/destructor for every embedded callback and
      // string in this configuration. State creation deep-copies it before return.
      alignas(16) std::array<std::byte, 0x2580> config{};
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1A870)(config.data());
      native_field<void *>(config.data(), 0) = session.frame().native_rows.data();
      native_field<const void *>(config.data(), 8) =
          !session.frame().tab_config.empty() ? session.frame().tab_config.data() :
          session.frame().date_columns ? native_date_tabs.data() :
          session.frame().order_columns ? native_order_tabs.data() :
          !session.frame().card_columns ? native_list_tabs.data() :
          session.frame().card_stock ? native_card_tabs.data() : native_plain_card_tabs.data();
      native_field<int>(config.data(), 0x10) = static_cast<int>(session.frame().visible.size());
      native_field<const void *>(config.data(), 0x18) = native_list_columns.data();
      native_field<int>(config.data(), 0x20) = page == NativeDialogStyle::MultiSelect ? 2 : session.frame().view_only ? 0 : 1;
      native_field<bool>(config.data(), 0x9C) = true;
      native_field<const wchar_t *>(config.data(), 0x130) = session.frame().title.c_str();
      native_field<const wchar_t *>(config.data(), 0x138) = session.frame().caption.c_str();

      std::function<void *(int)> get_row = [frame = &session.frame()](int index) -> void * {
        auto &rows = frame->visible;
        // The engine supplies this index, including terminal lookup probes.

        if (index < 0 || static_cast<std::size_t>(index) >= rows.size())
          return nullptr;

        return &rows[static_cast<std::size_t>(index)];
      };

      reinterpret_cast<void (*)(void *, const void *)>(native_ui_module + 0x10830)(config.data() + 0x48, &get_row);

      std::function<void(void *)> completed = finish_native_dialog;
      void *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0xF0B0)();
      using Enqueue = void (*)(void *, const char *, void *, std::function<void(void *)> *);
      reinterpret_cast<Enqueue>(native_ui_module + 0x5D530)(manager, "CDataSelectState<PersonalityData>", config.data(),
                                                            &completed);
      reinterpret_cast<void (*)(void *)>(native_ui_module + 0x179F0)(config.data());
    }

    void suspend_native_window();
    void execute_pending_march(bool privileged_only = false);
    std::optional<std::int64_t> invoke_ui_service(scripting::Operation, std::uint64_t, std::int64_t, void *,
                                                  std::uint32_t);

std::optional<std::int64_t> invoke_battle_service(scripting::Operation, std::uint64_t, std::int64_t, void *,
                                                     std::uint32_t);

#include "council_room_ui.inl"
#include "night_work_decide.inl"
#include "native_ui_api.inl"

    bool dispatch_mod_event(scripting::Event event, int owner, int action) {
      static const scripting::EngineApi api{scripting::api_version, sizeof(scripting::EngineApi), game_connection(),
                                            script_engine_invoke};
      std::lock_guard dispatch_guard(dispatch_lock);
      struct Depth {
        Depth() { ++dispatch_depth; }
        ~Depth() { --dispatch_depth; }
      } depth;

      const auto previous = script_callback_event;
      script_callback_event = event;

      const auto status = static_cast<scripting::Status>(S8ScriptDispatch(&api, event, owner, action));
      const bool success = status == scripting::Status::Ready;
      script_callback_event = previous;

      if (!success) {
        OutputDebugStringW(scripting::status_message(status));

        if (event == scripting::Event::Open)
          MessageBoxW(nullptr, scripting::status_message(status), L"모드 실행", MB_OK | MB_ICONERROR);
      }

      return success;
    }

#include "native_tree.inl"
#include "native_title_particles.inl"

    ui_detail::Hook tavern_mission_hook{};
    ui_detail::Hook chronicle_completion_hook{};
    ui_detail::Hook chronicle_result_hook{}, chronicle_result_lines_hook{};
    thread_local int *chronicle_result_fame = nullptr;
    thread_local int chronicle_display_fame = 0;
    ui_detail::Hook tavern_candidates_hook{};
    ui_detail::Hook tavern_dialog_hook{};
    ui_detail::Hook tavern_list_hook{};

    // 게임이 쓰지 않는 청부 기록(574~600번). 모드 의뢰는 이 번호에만 얹을 수 있다.
    constexpr std::uint16_t tavern_request_first = 574, tavern_request_last = 600;
    // 시설 단추 번호 0x79~0x8D 가 나타내는 청부 +0x3A 시설 명령 번호(시설 메뉴 함수 일곱 개에서 읽은 짝).
    constexpr std::uint8_t tavern_facility_commands[]{3,  14, 28, 29, 43, 55, 56, 57, 4,  5, 6,
                                                      15, 16, 35, 36, 37, 44, 45, 68, 69, 70};
    // 원본 완료 함수는 대사 키를 청부 번호*2 + 0x10291B 로 만든다(0x175F1C4).
    constexpr std::uint32_t tavern_source_dialog = 0x10291B;

    bool tavern_mission_done(std::byte *data, std::uint16_t id) {
      return (native_field<std::uint8_t>(data, 0x1EBD86 + (id - 1) / 8) & (1u << ((id - 1) % 8))) != 0;
    }

    // 모드가 등록한 주점 의뢰(RegisterTavernRequests). 게임이 쓰지 않는 청부 기록 574~600번에 얹는다.
    // 청부 목록에서 수락하면 바로 끝나지 않고 414(물자 수색)와 같은 종류 4 의뢰로 진행 중 칸에 들어가,
    // command(청부 +0x3A) 시설에 단추가 생긴다. 매달 offers 개만 목록에 뜬다.
    // 대사는 의뢰마다 세 항목(수락, 현장, 완료)이 dialog_base 부터 등록 순서대로 있어야 한다.
    struct TavernRequestEntry {
      std::uint16_t id;
      std::uint8_t command;
      std::uint16_t client; // 시설에서 현장·완료 대사를 말하는 일반 인물 번호
      std::wstring title;   // 시설 단추에 쓰는 이름
      bool may_evict;       // 빈 칸이 없으면 게임 청부가 든 칸을 내주게 할지
    };
    std::vector<TavernRequestEntry> tavern_requests; // 청부 번호 오름차순
    // 모드가 SetTavernOffers 로 정한 이번 달 목록. tavern_chosen_month 와 달이 다르면 쓰지 않는다.
    std::vector<std::uint16_t> tavern_chosen_offers;
    std::uint32_t tavern_chosen_month = 0;
    std::uint16_t tavern_request_host = 0;           // 수락 대사를 말하는 인물
    std::uint16_t tavern_request_cost = 0;           // 수락할 때 드는 행동력(청부 +0x80)
    std::uint32_t tavern_dialog_base = 0;
    std::size_t tavern_request_offers = 0;
    std::byte *title_tavern_city = nullptr; // 마지막으로 청부 목록을 연 도시
    bool title_request_completing = false;  // 시설 단추가 완료 함수를 부르는 중
    unsigned facility_command_generation = 0;

    std::ptrdiff_t tavern_request_index(std::uint16_t id) {
      const auto found = std::ranges::find(tavern_requests, id, &TavernRequestEntry::id);
      return found == tavern_requests.end() ? -1 : found - tavern_requests.begin();
    }

    bool title_request_active(std::byte *data, std::byte *mission) {
      for (int slot = 0; slot < 10; ++slot)
        if (native_field<std::byte *>(data, 0x5960 + slot * 0x30) == mission)
          return true;
      return false;
    }

    // 일반 인물 기록은 게임 청부(1~573)의 의뢰인 칸에서 찾는다.
    std::byte *title_request_person(std::byte *data, std::uint16_t id) {
      for (int mission = 1; mission < tavern_request_first; ++mission) {
        auto *record = reinterpret_cast<std::byte **>(data + 0x5759C0)[mission];
        auto *person = record ? native_field<std::byte *>(record, 0x10) : nullptr;
        if (person && native_field<std::uint16_t>(person, 8) == id)
          return person;
      }
      return nullptr;
    }

    // 이번 달(data +0x72D0: 연도 16비트, 월 8비트)을 씨앗으로 순위를 매겨 앞에서부터 offers 개를 고른다.
    // 시설 명령이 같은 의뢰는 단추 하나를 두고 겹치므로 같은 달에 함께 내놓지 않는다.
    bool title_request_offered(std::byte *data, std::size_t index) {
      const auto month = native_field<std::uint32_t>(data, 0x72D0) & 0xFFFFFF;
      if (!tavern_chosen_offers.empty() && tavern_chosen_month == month)
        return std::ranges::find(tavern_chosen_offers, tavern_requests[index].id) != tavern_chosen_offers.end();
      // 곱셈 하나짜리 해시는 달마다 순위가 통째로 밀리기만 해서 늘 이웃한 의뢰가 함께 떴다.
      // 달과 의뢰 번호를 섞은 뒤 splitmix64 마무리로 비트를 고루 흩는다.
      const auto rank = [seed = native_field<std::uint32_t>(data, 0x72D0) & 0xFFFFFF](std::size_t i) {
        std::uint64_t value = (static_cast<std::uint64_t>(seed) << 32 | static_cast<std::uint32_t>(i)) +
                              0x9E3779B97F4A7C15ull;
        value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ull;
        value = (value ^ (value >> 27)) * 0x94D049BB133111EBull;
        return value ^ (value >> 31);
      };
      std::vector<std::size_t> order(tavern_requests.size());
      std::iota(order.begin(), order.end(), std::size_t{});
      std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) { return rank(a) < rank(b); });
      bool used[256]{};
      std::size_t offers = 0;
      for (const auto each : order) {
        if (std::exchange(used[tavern_requests[each].command], true))
          continue;
        if (each == index)
          return true;
        if (++offers == tavern_request_offers)
          break;
      }
      return false;
    }

    // 목록에 올릴 수 있는 상태(종류 9)의 기록을 돌려준다. 진행 중이거나 이번 달에 끝낸 의뢰는 nullptr.
    std::byte *register_title_request(std::byte *data, const TavernRequestEntry &request) {
      static std::uint32_t month = 0;
      if (!data)
        return nullptr;
      auto **missions = reinterpret_cast<std::byte **>(data + 0x5759C0);
      const auto now = native_field<std::uint32_t>(data, 0x72D0) & 0xFFFFFF;
      if (month != now) { // 달이 바뀌면 끝낸 의뢰를 다시 맡을 수 있다.
        month = now;
        for (const auto &each : tavern_requests)
          native_field<std::uint8_t>(data, 0x1EBD86 + (each.id - 1) / 8) &=
              static_cast<std::uint8_t>(~(1u << ((each.id - 1) % 8)));
      }
      auto *const source = missions[489];
      auto *const target = missions[request.id];
      if (!source || !target || native_field<std::uint16_t>(target, 8) != request.id ||
          native_field<std::uint8_t>(source, 0x18) != 9 || tavern_mission_done(data, request.id) ||
          title_request_active(data, target))
        return nullptr;
      if (native_field<std::uint8_t>(target, 0x18) == 0) {
        std::memcpy(target + 0x10, source + 0x10, 9);
        native_field<std::uint16_t>(target, 0xA) = request.id;
        native_field<std::uint16_t>(target, 0x58) = request.id;
        native_field<std::uint16_t>(target, 0x5A) = request.id;
        native_field<std::uint16_t>(target, 0x80) = tavern_request_cost;
      }
      return native_field<std::uint8_t>(target, 0x18) == 9 ? target : nullptr;
    }

    // 수락한 의뢰 기록을 진행 중 의뢰로 채운다. 기록 칸은 저장되지 않는 실행 중 자료다.
    void fill_accepted_request(std::byte *data, std::byte *mission, const TavernRequestEntry &request,
                               const std::byte *source) {
      std::memcpy(mission + 0x10, source + 0x10, 0x80);
      if (auto *person = title_request_person(data, request.client))
        native_field<std::byte *>(mission, 0x10) = person;
      native_field<std::uint16_t>(mission, 0xA) = request.id;
      native_field<std::uint16_t>(mission, 0x58) = request.id;
      native_field<std::uint16_t>(mission, 0x5A) = request.id;
      native_field<std::uint16_t>(mission, 0x3A) = request.command;
    }

    // 청부 목록에서 수락된 모드 의뢰를 진행 중 의뢰로 등록한다. 등록했으면 true.
    bool accept_title_request(std::byte *data, std::byte *mission, std::uint16_t id) {
      auto *const source = reinterpret_cast<std::byte **>(data + 0x5759C0)[414];
      const auto index = tavern_request_index(id);
      if (index < 0 || !source || !title_tavern_city ||
          native_field<std::uint8_t>(source, 0x18) != 4 || native_field<std::uint8_t>(mission, 0x18) != 9)
        return false;
      fill_accepted_request(data, mission, tavern_requests[index], source);
      reinterpret_cast<void (*)(void *, void *, void *, void *, int, bool)>(native_ui_module + 0x1762D70)(
          mission, native_field<void *>(mission, 0x10), title_tavern_city, nullptr,
          native_field<std::uint16_t>(mission, 0x40), true);
      if (!title_request_active(data, mission)) { // 빈 칸이 없으면 목록에 그대로 둔다.
        native_field<std::uint8_t>(mission, 0x18) = 0;
        return false;
      }
      // 게임의 청부 완료 함수가 하던 행동력 차감(0x175F522 → 0x16F6290, 값은 주인공 +0xEE)을 수락 때 대신 한다.
      if (auto *protagonist = native_field<void *>(data, 0xE0))
        reinterpret_cast<void (*)(void *, int)>(native_ui_module + 0x16F6290)(
            protagonist, -static_cast<int>(tavern_request_cost));
      ++facility_command_generation;
      // 수락 대사(의뢰의 첫 항목). 청부 목록 상태는 게임 논리 스레드에서 돌아 대사가 기다린다.
      if (tavern_dialog_hook.original) {
        const auto *line = reinterpret_cast<const wchar_t *(*)(void *, std::uint32_t)>(tavern_dialog_hook.original)(
            reinterpret_cast<void *>(native_ui_module + 0x2C64650),
            tavern_dialog_base + static_cast<std::uint32_t>(index) * 3);
        if (line)
          reinterpret_cast<void (*)(std::uint16_t, std::uint16_t, const wchar_t *, std::uint16_t, std::uintptr_t,
                                    std::uintptr_t, std::uintptr_t, bool)>(native_ui_module + 0xAF530)(
              0, tavern_request_host, line, 0, 0, 0, 0, false);
      }
      return true;
    }

    // 저장된 게임을 불러오면 진행 중 칸(data +0x5960, 열 칸)은 청부 번호로 기록을 되찾지만, 수락 때
    // 채운 기록 칸은 비어 있어 빈 의뢰로 남는다. 게임 논리 스레드의 시설·청부 훅에서 다시 채운다.
    void restore_active_tavern_requests(std::byte *data) {
      if (!data || tavern_requests.empty())
        return;
      auto *const source = reinterpret_cast<std::byte **>(data + 0x5759C0)[414];
      if (!source || native_field<std::uint8_t>(source, 0x18) != 4)
        return;
      for (int slot = 0; slot < 10; ++slot) {
        auto *entry = data + 0x5960 + slot * 0x30;
        auto *mission = native_field<std::byte *>(entry, 0);
        const auto index = mission ? tavern_request_index(native_field<std::uint16_t>(mission, 8)) : -1;
        if (index < 0)
          continue;
        const auto &request = tavern_requests[index];
        if (native_field<std::uint16_t>(mission, 0x3A) != request.command || !native_field<void *>(mission, 0x10)) {
          fill_accepted_request(data, mission, request, source);
          ++facility_command_generation;
        }
        if (!native_field<void *>(entry, 0x10))
          native_field<void *>(entry, 0x10) = native_field<void *>(mission, 0x10);
      }
    }

    // 시설 단추 번호(0x79~0x8D)에 걸린 모드 의뢰의 진행 중 칸과 정의를 찾는다. 게임 의뢰가 같은
    // 명령에 걸려 있거나 해당 의뢰가 없으면 칸 번호 -1.
    int title_request_slot(std::uint16_t button_id, const TavernRequestEntry **request = nullptr) {
      auto *data = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
      if (button_id < 0x79 || button_id > 0x8D || !data || tavern_requests.empty())
        return -1;
      int found = -1;
      for (int slot = 0; slot < 10; ++slot) {
        auto *mission = native_field<std::byte *>(data, 0x5960 + slot * 0x30);
        if (!mission || native_field<std::uint16_t>(mission, 0x3A) != tavern_facility_commands[button_id - 0x79])
          continue;
        const auto index = tavern_request_index(native_field<std::uint16_t>(mission, 8));
        if (index < 0 || found >= 0)
          return -1;
        found = slot;
        if (request)
          *request = &tavern_requests[index];
      }
      return found;
    }

    std::atomic<bool> repeat_tavern{false}, rotate_tavern{false};
    std::atomic<int> tavern_minimum{0};
    std::vector<std::uint16_t> pinned_tavern;
    constexpr std::size_t tavern_pin_limit = 10;
    void collect_title_tavern_candidates() {
      auto *data = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
      restore_active_tavern_requests(data);
      const auto original = reinterpret_cast<void (*)()>(tavern_candidates_hook.original);
      std::vector<std::byte *> hidden(tavern_requests.size());
      for (std::size_t i = 0; i < tavern_requests.size(); ++i) {
        auto *mission = register_title_request(data, tavern_requests[i]);
        if (mission && !title_request_offered(data, i)) {
          native_field<std::uint8_t>(mission, 0x18) = 0;
          hidden[i] = mission;
        }
      }
      original();
      for (auto *mission : hidden)
        if (mission)
          native_field<std::uint8_t>(mission, 0x18) = 9;
    }

    // 빈 칸에 넣는다. evict 면 빈 칸이 없을 때 게임 청부(574번 미만)가 든 칸을 내주고 넣는다.
    void place_title_tavern_mission(std::byte *city, std::byte *mission, bool open, bool evict = false) {
      std::byte *empty = nullptr;
      std::byte *replaceable = nullptr;
      for (int index = 0; index < 5; ++index) {
        auto *slot = city + 0x178 + index * 0x28;
        const auto candidate = native_field<void *>(slot, 0);
        if (candidate == mission) {
          if (!open)
            std::memset(slot, 0, 0x28);
          return;
        }
        if (!candidate && !empty)
          empty = slot;
        if (candidate && !replaceable && native_field<std::uint16_t>(candidate, 8) < tavern_request_first)
          replaceable = slot;
      }
      if (!empty && evict)
        empty = replaceable;
      if (open && empty) {
        std::memset(empty, 0, 0x28);
        native_field<void *>(empty, 0) = mission;
        native_field<void *>(empty, 8) = native_field<void *>(mission, 0x10);
        native_field<void *>(empty, 0x10) = city;
        native_field<std::uint16_t>(empty, 0x20) = native_field<std::uint16_t>(mission, 0x40);
      }
    }

    void ai_list_add(void *list,void *item);
    ui_detail::Hook tavern_choice_hook{}, tavern_name_hook{}, tavern_step_hook{};
    std::atomic<bool> showing_extra_tavern{false};
    thread_local std::byte *selected_extra_tavern = nullptr;

    const wchar_t *tavern_mission_name(void *mission,void *city) {
      const auto *text = reinterpret_cast<decltype(&tavern_mission_name)>(tavern_name_hook.original)(mission,city);
      // 175FD50은 도시의 다섯 칸에 없는 청부에 빈 문자열을 돌려준다.
      if (!showing_extra_tavern.load() || (text && *text) || !mission ||
          native_field<unsigned char>(mission,0x18) != 9) return text;
      auto *messages = reinterpret_cast<void *>(native_ui_module+0x2C64650);
      reinterpret_cast<void (*)(void *)>(native_ui_module+0x1720240)(messages);
      return reinterpret_cast<const wchar_t *(*)(void *,unsigned)>(native_ui_module+0x171CEC0)(
          messages,0x107AC0u + native_field<std::uint16_t>(mission,0xA));
    }

    void step_tavern_choice(void *state) {
      const auto original = reinterpret_cast<void (*)(void *)>(tavern_step_hook.original);
      // 단계 3에서 원작은 선택한 청부를 도시에서 찾아 처리한 뒤 그 칸을 비운다.
      if (native_field<int>(state,0x38)!=3 || !selected_extra_tavern ||
          native_field<void *>(state,0x30)!=selected_extra_tavern) {
        original(state);
        return;
      }
      auto *city = native_field<std::byte *>(state,0x28);
      auto *mission = std::exchange(selected_extra_tavern,nullptr);
      auto *slot = city + 0x178;
      std::array<std::byte,0x28> saved;
      std::memcpy(saved.data(),slot,saved.size());
      std::memset(slot,0,saved.size());
      place_title_tavern_mission(city,mission,true);
      original(state);
      std::memcpy(slot,saved.data(),saved.size());
    }
    thread_local const std::vector<std::byte *> *tavern_extra = nullptr;
    void *choose_tavern_mission(void *state,void *choices,void *disabled,std::uintptr_t flags,const wchar_t *title) {
      if (tavern_extra && !tavern_extra->empty()) {
        auto *data = *reinterpret_cast<void **>(native_ui_module+0x2E98BC8);
        auto *player = native_field<void *>(data,0xE0);
        const auto actions = native_field<unsigned char>(player,0xEE);
        for (auto *mission : *tavern_extra) {
          ai_list_add(choices,mission);
          if (native_field<unsigned char>(mission,0x80)>actions)
            ai_list_add(disabled,mission);
        }
      }
      showing_extra_tavern.store(tavern_extra && !tavern_extra->empty());
      auto *selected = static_cast<std::byte *>(reinterpret_cast<decltype(&choose_tavern_mission)>(
          tavern_choice_hook.original)(state,choices,disabled,flags,title));
      showing_extra_tavern.store(false);
      return selected;
    }

    void populate_title_tavern_list(void *state) {
      auto *data = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
      auto *city = native_field<std::byte *>(state, 0x28);
      title_tavern_city = city;
      restore_active_tavern_requests(data);
      const auto original = reinterpret_cast<void (*)(void *)>(tavern_list_hook.original);
      auto *player = data ? native_field<void *>(data,0xE0) : nullptr;
      if (!city || !player || !tavern_choice_hook.original) {
        if (city)
          for (std::size_t i = 0; i < tavern_requests.size(); ++i)
            if (auto *mission = register_title_request(data, tavern_requests[i]))
              place_title_tavern_mission(city,mission,title_request_offered(data,i),tavern_requests[i].may_evict);
        original(state);
        return;
      }
      const auto current = native_field<std::uint32_t>(data,0x72D0) & 0xFFFFFF;
      const bool repeat = repeat_tavern.load();
      const bool refresh = rotate_tavern.load();
      const int minimum = tavern_minimum.load();
      if (!repeat && !refresh && !minimum && tavern_requests.empty() && pinned_tavern.empty()) {
        original(state);
        return;
      }

      // 명성 조건을 공유하되 기존 도시별 의뢰와 추가 의뢰의 순위는 따로 매긴다.
      auto **missions = reinterpret_cast<std::byte **>(data + 0x5759C0);
      const int civil = native_field<std::uint16_t>(player,0x104);
      const int martial = native_field<std::uint16_t>(player,0x106);
      const int infamy = native_field<std::uint16_t>(player,0x108);
      const int fame[]{-1,martial,civil,infamy,std::max({civil,martial,infamy})};
      std::array<bool,256> used{};
      int active = 0;
      for (int i=0;i<10;++i) {
        auto *mission = native_field<void *>(data,0x5960+i*0x30);
        if (!mission) continue;
        ++active;
        used[native_field<unsigned char>(mission,0x3A)] = true;
      }
      static std::uint64_t draw = 0;
      const std::uint64_t seed = (std::uint64_t(current)<<32) |
          (std::uint64_t(native_field<unsigned char>(city,8))<<24) | (refresh ? ++draw : 0);
      const auto rank = [seed](std::uint16_t id) {
        auto value = seed + id * 0x9E3779B97F4A7C15ull;
        value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ull;
        value = (value ^ (value >> 27)) * 0x94D049BB133111EBull;
        return value ^ (value >> 31);
      };
      std::vector<std::uint16_t> titles, existing, pool;
      if (active < 10) {
        for (const auto &request : tavern_requests)
          if (register_title_request(data,request)) titles.push_back(request.id);
        std::ranges::sort(titles,{},rank);
      }
      for (int i=0;i<5;++i) {
        auto *mission = native_field<std::byte *>(city,0x178 + i*0x28);
        if (!mission) continue;
        const auto id = native_field<std::uint16_t>(mission,8);
        if (id && id<tavern_request_first && !title_request_active(data,mission))
          existing.push_back(id);
      }
      static std::unordered_map<void *,std::vector<std::uint16_t>> offers;
      static std::uint32_t generation = 0, month = 0;
      static std::byte *world = nullptr;
      if (!repeat || world != data || generation != world_save_generation || month != current) {
        offers.clear();
        world = data;
        generation = world_save_generation;
        month = current;
      }
      auto &ids = offers[city];
      std::vector<std::uint16_t> chosen;
      std::vector<std::uint16_t> completed;
      for (const auto id : ids)
        if (missions[id] && tavern_mission_done(data,id) && !title_request_active(data,missions[id]))
          completed.push_back(id);
      for (std::uint16_t id=1;id<tavern_request_first;++id) {
        auto *mission = missions[id];
        if (!mission || native_field<unsigned char>(mission,0x18)!=9 ||
            tavern_mission_done(data,id) || title_request_active(data,mission)) continue;
        const auto kind = native_field<unsigned char>(mission,0x88);
        if (kind >= std::size(fame) || fame[kind] < native_field<std::uint16_t>(mission,0x8A) ||
            fame[kind] > native_field<std::uint16_t>(mission,0x8C)) continue;
        pool.push_back(id);
      }
      std::ranges::sort(pool,{},rank);
      const std::size_t target = minimum ? static_cast<std::size_t>(minimum) :
          (tavern_requests.empty() ? std::max(existing.size(),pinned_tavern.size()) : 5);
      // 고정 순서가 추첨 순위보다 우선한다. 같은 시설의 두 의뢰는 함께 걸지 않는다.
      std::size_t pinned_titles = 0;
      for (const auto id : pinned_tavern) {
        if (chosen.size() >= target) break;
        if (id >= tavern_request_first) {
          if (std::ranges::find(titles,id)==titles.end()) continue;
          const auto command = tavern_requests[tavern_request_index(id)].command;
          if (std::exchange(used[command],true)) continue;
          ++pinned_titles;
        } else if (std::ranges::find(pool,id)==pool.end() &&
                   std::ranges::find(completed,id)==completed.end()) continue;
        chosen.push_back(id);
      }
      std::erase_if(titles,[&](auto id) {
        return std::exchange(used[tavern_requests[tavern_request_index(id)].command],true);
      });
      auto add = [&](const auto &candidates,std::size_t limit) {
        for (auto id : candidates) {
          if (chosen.size()>=limit) break;
          if (std::ranges::find(chosen,id)==chosen.end()) chosen.push_back(id);
        }
      };
      // 월 고정은 기존 도시 의뢰 우선, 매번 변경은 원작 후보도 다시 추첨한다.
      add(completed,target);
      if (pinned_titles < target/2)
        add(titles,std::min(target,chosen.size()+target/2-pinned_titles));
      if (!refresh) add(existing,target);
      add(pool,target);
      add(existing,target);
      add(titles,target);
      if (repeat)
        for (auto id : chosen)
          if (id<tavern_request_first && std::ranges::find(ids,id)==ids.end()) ids.push_back(id);

      // 선택창을 만드는 동안에만 도시의 다섯 칸을 대여한다. 수락은 원작 단계 3에서 실행한다.
      std::array<std::byte,5*0x28> saved;
      auto *slots = city+0x178;
      std::memcpy(saved.data(),slots,saved.size());
      std::memset(slots,0,saved.size());
      std::vector<std::byte *> extra;
      for (std::size_t i=0;i<chosen.size();++i) {
        auto *mission = missions[chosen[i]];
        if (i<5) place_title_tavern_mission(city,mission,true);
        else extra.push_back(mission);
      }
      const auto pending = std::exchange(tavern_extra,&extra);
      original(state);
      tavern_extra = pending;
      std::memcpy(slots,saved.data(),saved.size());
      selected_extra_tavern = nullptr;
      if (native_field<int>(state,0x38)==1) {
        auto *selected = native_field<std::byte *>(state,0x30);
        for (int i=0;i<5;++i)
          if (native_field<void *>(slots,i*0x28)==selected) return;
        selected_extra_tavern = selected;
      }
    }

    std::uint32_t mod_chronicle_message_key(std::uint32_t key); // chronicle_event_services.inl
    bool copy_mod_chronicle_result_preview(std::uint16_t event, wchar_t *buffer, std::size_t capacity);

    // 완료 함수가 찾는 두 줄(청부 번호*2 + 0x10291B, +1)을 모드 의뢰의 현장·완료 대사로 돌린다.
    // 모드 연의전 사건의 설명 줄도 여기서 모드가 준 글 칸으로 돌린다.
    const wchar_t *chronicle_scene_line(std::uint32_t key);
    const wchar_t *mod_chronicle_summary(std::uint32_t key); // chronicle_event_services.inl
    std::atomic<unsigned> assassin_dialog_group{};
    void *title_tavern_dialog(void *messages, std::uint32_t key) {
      const auto group = assassin_dialog_group.load(std::memory_order_relaxed);
      if (group && key / 20000 == group) {
        const wchar_t *line = nullptr;
        switch (key % 20000) {
          case 1161: line = L"네 목숨을 거두러 왔다!"; break;
          case 1131: case 1141: case 1151: line = L"이걸로 의뢰는 끝이군."; break;
          case 1121: line = L"크윽, 이럴 수가……"; break;
        }
        if (line) {
          log_trait(L"자객 접전 대사 " + std::to_wstring(key) + L" / " + line);
          return const_cast<wchar_t *>(line);
        }
      }
      if (const auto *summary = mod_chronicle_summary(key))
        return const_cast<wchar_t *>(summary);
      key = mod_chronicle_message_key(key);
      const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
      // 대사 줄(0x1B875E4)과 질문·단추 글(해석기 0x1B83040 등)이 모두 장면 해석기 안에서 글을 찾는다.
      if (caller >= 0x1B80000 && caller < 0x1B90000)
        if (const auto *text = chronicle_scene_line(key))
          return const_cast<wchar_t *>(text);
      const std::uint32_t line = caller == 0x175F2A5 ? 0 : caller == 0x175F402 ? 1 : 2;
      if (line < 2 && key >= tavern_source_dialog + line && (key - tavern_source_dialog - line) % 2 == 0) {
        const auto mission = (key - tavern_source_dialog - line) / 2;
        if (mission <= tavern_request_last)
          if (const auto index = tavern_request_index(static_cast<std::uint16_t>(mission)); index >= 0)
            key = tavern_dialog_base + static_cast<std::uint32_t>(index) * 3 + 1 + line;
      }
      return reinterpret_cast<void *(*)(void *, std::uint32_t)>(tavern_dialog_hook.original)(messages, key);
    }
    void *eligible_chronicle_group(void *stage, std::uint16_t stage_id) {
      if (!stage || stage_id < 501 || stage_id > 938 ||
          native_field<std::uint8_t>(stage, 0x0C) != 1 || native_field<std::uint8_t>(stage, 0xFD))
        return nullptr;
      auto *group = native_field<void *>(stage, 0x10);
      if (!group)
        return nullptr;
      const auto kind = native_field<std::uint8_t>(group, 0x0C);
      if (kind != 3 && kind != 4 && kind != 7)
        return nullptr;
      return reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1B8A960)(stage) ? group : nullptr;
    }

    void show_chronicle_result(void *layout, std::uint16_t stage_id, void *results) {
      const auto original = reinterpret_cast<void (*)(void *, std::uint16_t, void *)>(
          chronicle_result_hook.original);
      const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
      int points = 0;
      if (caller == 0x17CB690 && stage_id >= 501 && stage_id <= 938) {
        auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
        auto *stage = root ? native_field<void *>(root, 0x554E08 + stage_id * sizeof(void *)) : nullptr;
        if (auto *group = eligible_chronicle_group(stage, stage_id)) {
          auto *previous = std::exchange(chronicle_result_fame, &points);
          dispatch_mod_event(Event::ChronicleResultRequested, native_field<std::uint16_t>(group, 8), stage_id);
          chronicle_result_fame = previous;
        }
      }
      const auto previous = std::exchange(chronicle_display_fame, points);
      const auto copy_rows = reinterpret_cast<chronicle_preview::CopyRows>(native_ui_module + 0x5B3500);
      if (!chronicle_preview::show_authored(layout, stage_id, results, caller, copy_mod_chronicle_result_preview,
                                            copy_rows, original))
        original(layout, stage_id, results);
      chronicle_display_fame = previous;
    }

    int build_chronicle_result_lines(const wchar_t *text, int first_row, int indent, void *rows, void *row_styles) {
      const auto original = reinterpret_cast<int (*)(const wchar_t *, int, int, void *, void *)>(
          chronicle_result_lines_hook.original);
      const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
      if (caller == 0x1B15CAC && chronicle_display_fame > 0) {
        auto annotated = L"위명 명성 +" + std::to_wstring(std::exchange(chronicle_display_fame, 0));
        if (text && *text) {
          annotated += L'\n';
          annotated += text;
        }
        return original(annotated.c_str(), first_row, indent, rows, row_styles);
      }
      return original(text, first_row, indent, rows, row_styles);
    }

    extern std::atomic<bool> screen_ready_requested;

    void complete_chronicle_stage(void *stage, std::uint8_t category, int mode) {
      const auto original = reinterpret_cast<void (*)(void *, std::uint8_t, int)>(
          chronicle_completion_hook.original);
      const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
      // Regular and deferred settlement both run with mode 0. Do not count
      // scenario setup (notably pre-cleared fame milestones) as play.
      if ((caller != 0x1B8F087 && caller != 0x17AA3E2) || mode != 0 || !stage) {
        original(stage, category, mode);
        return;
      }
      const auto stage_id = native_field<std::uint16_t>(stage, 8);
      auto *group = eligible_chronicle_group(stage, stage_id);
      // 보상 통지가 없는 교류·지도와 중간 단계도 원작 장면을 닫은 뒤 기억을 처리한다.
      bool reflect = false;
      if (stage_id >= 501 && stage_id <= 938 && native_field<std::uint8_t>(stage, 0x0C) == 1 &&
          !native_field<std::uint8_t>(stage, 0xFD)) {
        if (auto *story = native_field<void *>(stage, 0x10)) {
          const auto kind = native_field<std::uint8_t>(story, 0x0C);
          reflect = (kind == 2 || kind == 3 || kind == 4 || kind == 6 || kind == 7) &&
                    GetModuleHandleW(L"S8.Pungun.Soul.dll") != nullptr;
        }
      }
      original(stage, category, mode);
      if (reflect && native_field<std::uint8_t>(stage, 0xFD))
        screen_ready_requested.store(true, std::memory_order_release);
      if (group && native_field<std::uint8_t>(stage, 0xFD) &&
          native_field<std::uint8_t>(group, 0x61)) {
        if (!dispatch_mod_event(Event::ChronicleEventCompleted, native_field<std::uint16_t>(group, 8), stage_id))
          OutputDebugStringW(L"[위명] 연의전 보상 처리 실패");
      }
    }

    int city_tavern_reward_percent(std::byte *city); // recruitment_services.inl

    // 구주의 번영 주점 증축: 완료 함수(175F0F0)는 청부 기록의 보수 두 칸(+0x78·+0x7C 종류, +0x7A·+0x7E 양)을
    // 차례로 준다. 종류 4 가 금(17AFC10, 주인공 소지금)이다. 지금 도시의 가산만큼 그 양을 부르는 동안만 늘린다.
    void complete_tavern_mission_boosted(void (*original)(void *, void *), void *mission, void *city) {
      auto *const here = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x179B430)();
      const int percent = mission && here ? city_tavern_reward_percent(here) : 0;
      std::array<std::int16_t, 2> saved{};
      for (int slot = 0; percent && slot < 2; ++slot) {
        auto &amount = native_field<std::int16_t>(mission, 0x7A + slot * 4);
        saved[slot] = amount;
        if (native_field<std::uint8_t>(mission, 0x78 + slot * 4) == 4 && amount > 0)
          amount = static_cast<std::int16_t>(std::min<int>(INT16_MAX, amount + amount * percent / 100));
      }
      original(mission, city);
      for (int slot = 0; percent && slot < 2; ++slot)
        native_field<std::int16_t>(mission, 0x7A + slot * 4) = saved[slot];
    }

    void complete_tavern_mission(void *mission, void *city) {
      using Original = void (*)(void *, void *);
      const auto original = reinterpret_cast<Original>(tavern_mission_hook.original);
      const auto id = mission ? native_field<std::uint16_t>(mission, 8) : 0;
      auto *const state = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
      if (id < 1 || id > tavern_request_last || !state) {
        original(mission, city);
        return;
      }
      if (tavern_request_index(id) >= 0 && !title_request_completing) {
        // 청부 목록에서 수락한 모드 의뢰: 끝내지 않고 진행 중 의뢰로 돌린다.
        auto *record = static_cast<std::byte *>(mission);
        if (accept_title_request(state, record, id) && title_tavern_city)
          place_title_tavern_mission(title_tavern_city, record, false);
        return;
      }
      const auto offset = 0x1EBD86 + (id - 1) / 8;
      const auto mask = 1u << ((id - 1) % 8);
      const bool was_completed = (native_field<std::uint8_t>(state, offset) & mask) != 0;
      complete_tavern_mission_boosted(original, mission, city);
      if (!was_completed &&
          state == *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8) &&
          (native_field<std::uint8_t>(state, offset) & mask) != 0)
        dispatch_mod_event(Event::TavernMissionCompleted, 0, id);
    }
    // The overlay cheat (hid.dll beside the game) checks the game's own bytes at each of
    // its 「추가 기재」 sites and turns the whole feature down at the first that differs.
    // Where our hooks share those sites we never take them first while it is loaded.
    HMODULE overlay_cheat() {
      std::array<wchar_t, MAX_PATH> path{};
      const DWORD length = GetModuleFileNameW(nullptr, path.data(), MAX_PATH);
      if (!length || length >= MAX_PATH)
        return nullptr;
      std::wstring name(path.data(), length);
      name = name.substr(0, name.find_last_of(L'\\') + 1) + L"hid.dll";
      return GetModuleHandleW(name.c_str());
    }

    // Our first ticks can run before the game has loaded hid.dll: the file being there is enough
    // to wait, or the heads are taken on the game's own bytes and the cheat's 「추가 기재」 fails.
    bool overlay_cheat_present() {
      if (overlay_cheat())
        return true;
      std::array<wchar_t, MAX_PATH> path{};
      const DWORD length = GetModuleFileNameW(nullptr, path.data(), MAX_PATH);
      if (!length || length >= MAX_PATH)
        return false;
      std::wstring name(path.data(), length);
      name = name.substr(0, name.find_last_of(L'\\') + 1) + L"hid.dll";
      return GetFileAttributesW(name.c_str()) != INVALID_FILE_ATTRIBUTES;
    }

    // The cheat's 「매월 평정」 setting, kept in monthly_council.ini beside it ([Council] Monthly=1 is on).
    bool cheat_monthly_council() {
      std::array<wchar_t, MAX_PATH> path{};
      const HMODULE cheat = overlay_cheat();
      const DWORD length = cheat ? GetModuleFileNameW(cheat, path.data(), MAX_PATH) : 0;
      if (!length || length >= MAX_PATH)
        return false;
      std::wstring name(path.data(), length);
      name = name.substr(0, name.find_last_of(L'\\') + 1) + L"monthly_council.ini";
      return GetPrivateProfileIntW(L"Council", L"Monthly", 0, name.c_str()) != 0;
    }

#include "native_slider.inl"
#include "native_canvas.inl"
#include "native_menus.inl"
#include "battle_services.inl"
#include "battle_ai_journal.inl"
#include "background_services.inl"
#include "income_services.inl"
#include "scheme_services.inl"
#include "raid_services.inl"
#include "duel_services.inl"
#include "soldier_type_services.inl"
#include "wind_officer_services.inl"
#include "domestic_gain_services.inl"
#include "base_defense_services.inl"
#include "action_cost_services.inl"
#include "personal_activity_services.inl"
#include "save_services.inl"
#include "loyalty_services.inl"
#include "council_plot_menu.inl"
#include "work_research_tab.inl"
#include "city_facility_sites.inl"
#include "title_movie.inl"
#include "native_options.inl"
#include "battle_stat_services.inl"
#include "battle_group_services.inl"
    struct ChronicleConditionRow;
    void assign_chronicle_conditions(void *destination, const ChronicleConditionRow *first, const ChronicleConditionRow *last) {
      using Assign = void (*)(void *, const ChronicleConditionRow *, const ChronicleConditionRow *);
      reinterpret_cast<Assign>(native_ui_module + 0x648FE0)(destination, first, last);
    }
    void assign_chronicle_results(void *destination, const chronicle_preview::Rows *source) {
      using Assign = void (*)(void *, const chronicle_preview::Rows *);
      reinterpret_cast<Assign>(native_ui_module + 0x5B3390)(destination, source);
    }
    void append_chronicle_notice(void *registry, void *record, std::uintptr_t address) {
      reinterpret_cast<void (*)(void *, void *)>(native_ui_module + address)(registry, record);
    }
#include "chronicle_event_services.inl"
#include "event_talk_services.inl"
#include "practice_quiet.inl"
#include "officer_notices.inl"
#include "chronicle_scene_services.inl"
#include "official_scene_services.inl"
#include "exchange_promise.inl"
#include "native_ui_services.inl"
#include "user_scenario_tab.inl"

  } // namespace

  extern "C" void s8_dispatch_menu_controls(void *group, const NativeMenuControl *controls, int count, void *parent) {
    native_menu_controls(group, controls, count, parent);
  }

  extern "C" std::uint64_t s8_adjust_damage(std::uint64_t result, std::byte *context, void *const *return_slot) {
    return building_damage(result, context, return_slot);
  }

  // Function heads the cheat's 「추가 기재」 also hooks. With the cheat loaded each waits
  // until the cheat's jump is there, then goes on top of it (MinHook follows that jump),
  // so both run; without the cheat they are taken on the first tick.
  // A monthly head belongs to the cheat's 「매월 평정」 instead: it waits only while that setting is on, and
  // the 「추가 기재」 heads going in do not let it go.
  struct DeferredHook {
    std::uintptr_t rva;
    void *detour;
    ui_detail::Hook *hook;
    const wchar_t *name;
    bool monthly = false;
    // Taken only while an enabled mod subscribes to this event; a disabled mod never does,
    // so the cheat keeps the game's own bytes at its 「추가 기재」 code check.
    const std::atomic<unsigned> *watchers = nullptr, *other_watchers = nullptr;
    bool installed = false, wait_logged = false;
    bool over_cheat = false; // installed on top of the cheat's jump, not on the original head
    // Taken off for the cheat's code check: goes back only on top of its jump, or after a while.
    std::atomic<std::uint64_t> yielded_until{0};
  };

  DeferredHook deferred_hooks[]{
      {0x1E25D00, reinterpret_cast<void *>(&normal_attack_range), &normal_attack_range_hook, L"일반 공격 사거리"},
      {0x1D6DA30, reinterpret_cast<void *>(&apply_tactic_effect<abnormal_state_end_hook>), &abnormal_state_end_hook,
       L"상태 이상 종료", false, &tactic_receive_watchers, &tactic_area_watchers},
      {0x1D6EB80, reinterpret_cast<void *>(&create_tactic_effect), &tactic_effect_factory_hook, L"전법 효과 생성", false,
       &tactic_environment_watchers},
      {0x1E11330, reinterpret_cast<void *>(&check_tactic_recipient), &tactic_recipient_hook, L"전법 대상 판정", false,
       &tactic_receive_watchers},
      {0x1E2A110, reinterpret_cast<void *>(&ambush_status), &ambush_status_hook, L"복병 상태"},
      {0x1392070, reinterpret_cast<void *>(&show_trap_detection), &trap_detect_hook, L"함정 간파 표시"},
      {0x1392230, reinterpret_cast<void *>(&check_trap_immunity), &trap_immunity_hook, L"함정 면역"},
      {0x1E0F3D0, reinterpret_cast<void *>(&prepare_tactic_effects), &tactic_prepare_hook, L"전법 효과 준비"},
      {0x1E108D0, reinterpret_cast<void *>(&check_tactic_environment<tactic_target_check_hook>),
       &tactic_target_check_hook, L"전법 대상 환경", false, &tactic_environment_watchers},
      {0x1394C10, reinterpret_cast<void *>(&battle_move_cost), &move_cost_hook, L"이동 비용"},
      {0x1E11A90, reinterpret_cast<void *>(&build_tactic_range), &tactic_range_hook, L"전법 범위", false, &tactic_area_watchers},
      {0x1726190, reinterpret_cast<void *>(&native_work_commit), &work_commit_hook, L"임무 확정", true},
      {0x1C80A90, reinterpret_cast<void *>(&native_work_evaluate), &work_evaluate_hook, L"임무 분기 평가", true},
      {0x19D2A30, reinterpret_cast<void *>(&council_command_run), &council_command_run_hook, L"평정 명령 실행"},
  };

  // The cheat's 「매월 평정 실시」 checkbox calls its apply (hid.dll +145330, cl = on) the moment it is ticked, and
  // that checks the two monthly heads before patching or restoring them. Our hooks come off just before, so it
  // finds the game's own bytes; the next tick puts them back (on top of its jump when it is on).
  constexpr std::uint8_t cheat_monthly_apply_head[]{0x40, 0x55, 0x53, 0x56, 0x57, 0x41, 0x56, 0x41,
                                                    0x57, 0x48, 0x8D, 0x6C, 0x24, 0xD1, 0x48, 0x81};
  ui_detail::Hook cheat_monthly_apply_hook{};
  bool cheat_monthly_apply_tried = false;
  std::atomic<bool> cheat_monthly_applying = false; // the ticks leave the monthly heads alone meanwhile
  std::atomic<bool> cheat_monthly_applied = false; // once it has run, the heads are as it left them: no more waiting

  std::uintptr_t cheat_monthly_apply(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
    cheat_monthly_applying.store(true, std::memory_order_release);
    for (auto &entry : deferred_hooks)
      if (entry.monthly && entry.installed) {
        if (entry.hook->target && ui_detail::remove_hook(*entry.hook) != 0)
          log_trait(std::wstring(entry.name) + L": 매월 평정 적용 전 떼기 실패");
        *entry.hook = {};
        entry.installed = entry.wait_logged = entry.over_cheat = false;
      }
    const auto result =
        reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
            cheat_monthly_apply_hook.original)(a, b, c, d);
    cheat_monthly_applied.store(true, std::memory_order_release);
    cheat_monthly_applying.store(false, std::memory_order_release);
    return result;
  }

#include "palette_cheat.inl"

  void install_cheat_monthly_apply() {
    cheat_monthly_apply_tried = true;
    const auto cheat = cheat_palette::known_module();
    if (!cheat)
      return;
    auto *target = cheat->base + cheat->layout->monthly_apply;
    if (!std::equal(std::begin(cheat_monthly_apply_head), std::end(cheat_monthly_apply_head), target)) {
      log_trait(L"매월 평정 적용 함수: 치트 판이 달라 걸지 않음");
      return;
    }
    const auto hook = ui_detail::create_hook(target, reinterpret_cast<void *>(&cheat_monthly_apply));
    if (hook)
      cheat_monthly_apply_hook = *hook; // 켜기 전에: 치트 창 스레드가 곧바로 부를 수 있다
    if (!hook || ui_detail::enable_hook(cheat_monthly_apply_hook) != 0) {
      log_trait(L"매월 평정 적용 함수 연결 실패");
      return;
    }
    log_trait(L"매월 평정 적용 함수 연결");
  }

  // The cheat's 「추가 기재」 checks each head it patches (hid.dll +174510 on V1.14) and refuses
  // the whole setting when our hook is there. A head of ours it is about to check comes off
  // first; the tick puts it back on top of the cheat's jump.
  constexpr std::uint8_t cheat_save_original_head[]{0x40, 0x55, 0x53, 0x56, 0x57, 0x41, 0x54, 0x41,
                                                    0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8D, 0x6C};
  constexpr std::uint64_t cheat_yield_ms = 5000;
  ui_detail::Hook cheat_save_original_hook{};
  bool cheat_save_original_tried = false;
  std::mutex deferred_hooks_lock;

  std::uintptr_t cheat_save_original(std::uintptr_t list, std::uintptr_t address, std::uintptr_t expected,
                                     std::uintptr_t base) {
    {
      std::lock_guard guard(deferred_hooks_lock);
      for (auto &entry : deferred_hooks)
        if (entry.installed && native_ui_module + entry.rva == address) {
          if (entry.hook->target && ui_detail::remove_hook(*entry.hook) != 0) {
            log_trait(std::wstring(entry.name) + L": 통합 치트 검사 전 떼기 실패");
            continue;
          }
          *entry.hook = {};
          entry.installed = entry.wait_logged = entry.over_cheat = false;
          entry.yielded_until.store(GetTickCount64() + cheat_yield_ms, std::memory_order_release);
          log_trait(std::wstring(entry.name) + L": 통합 치트 검사 전에 뗌");
        }
    }
    return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
        cheat_save_original_hook.original)(list, address, expected, base);
  }

  void install_cheat_save_original() {
    cheat_save_original_tried = true;
    const auto cheat = cheat_palette::known_module();
    if (!cheat || !cheat->layout->save_original)
      return;
    auto *target = cheat->base + cheat->layout->save_original;
    if (!std::equal(std::begin(cheat_save_original_head), std::end(cheat_save_original_head), target)) {
      log_trait(L"추가 기재 검사 함수: 치트 판이 달라 걸지 않음");
      return;
    }
    const auto hook = ui_detail::create_hook(target, reinterpret_cast<void *>(&cheat_save_original));
    if (hook)
      cheat_save_original_hook = *hook;
    if (!hook || ui_detail::enable_hook(cheat_save_original_hook) != 0) {
      log_trait(L"추가 기재 검사 함수 연결 실패");
      return;
    }
    log_trait(L"추가 기재 검사 함수 연결");
  }

#include "palette_overlay.inl"
#include "movie_gallery.inl"

  void tick_deferred_hooks(std::uintptr_t module) {
    if (!module)
      return;
    cheat_palette::initialize();
    tick_palette_overlay();
    tick_private_troop_march();
    if (!cheat_monthly_apply_tried && overlay_cheat())
      install_cheat_monthly_apply();
    if (!cheat_save_original_tried && overlay_cheat())
      install_cheat_save_original();
    std::lock_guard guard(deferred_hooks_lock);
    install_full_leadership_initiative(module);
    const bool overlay_present = overlay_cheat_present();
    bool cheat = overlay_present;
    // Once the cheat has taken one of these heads its 「추가 기재」 is in; the heads it
    // left alone are not its sites, so they are taken now. Only a head we put on top of the
    // cheat's jump counts: our own hooks write E9 too, and counting those took the cheat's
    // heads before it did, so its 「추가 기재」 failed to restore (기재 코드 불일치).
    if (cheat)
      for (const auto &entry : deferred_hooks)
        if (!entry.monthly && entry.over_cheat)
          cheat = false;
    std::optional<bool> monthly;
    for (auto &entry : deferred_hooks) {
      // 함정 판정은 통합치트의 함수 진입점을 덮지 않고 결과 쪽에서 처리한다.
      if (overlay_present && (entry.hook == &trap_detect_hook || entry.hook == &trap_immunity_hook))
        continue;
      if (entry.installed || (entry.monthly && cheat_monthly_applying.load(std::memory_order_acquire)) ||
          (entry.watchers && entry.watchers->load(std::memory_order_relaxed) == 0 &&
           (!entry.other_watchers || entry.other_watchers->load(std::memory_order_relaxed) == 0)))
        continue;
      if (entry.monthly && !monthly)
        monthly = !cheat_monthly_applied.load(std::memory_order_acquire) && cheat_palette::known_module() && cheat_monthly_council();
      const auto target = reinterpret_cast<const std::uint8_t *>(module + entry.rva);
      if (const auto until = entry.yielded_until.load(std::memory_order_acquire)) {
        if (target[0] != 0xE9 && GetTickCount64() < until)
          continue; // the cheat checked this head and is about to patch it
        entry.yielded_until.store(0, std::memory_order_release);
      }
      const bool waits = entry.monthly ? *monthly : cheat;
      const bool on_cheat = waits && target[0] == 0xE9;
      if (waits && !on_cheat) {
        if (!entry.wait_logged)
          log_trait(std::wstring(entry.name) + L": 통합 치트가 먼저 걸도록 기다림");
        entry.wait_logged = true;
        continue;
      }
      entry.installed = true;
      const auto hook = ui_detail::create_hook(const_cast<std::uint8_t *>(target), entry.detour);
      if (hook)
        *entry.hook = *hook; // 켜기 전에: 다른 스레드가 곧바로 부를 수 있다
      if (!hook || ui_detail::enable_hook(*entry.hook) != 0) {
        log_trait(std::wstring(entry.name) + L" 연결 실패");
        continue;
      }
      entry.over_cheat = on_cheat;
      if (on_cheat)
        log_trait(std::wstring(entry.name) + L": 통합 치트 연결 위에 얹음");
    }
  }

  bool install_native_ui_hooks(std::uintptr_t module) {
    native_ui_module = module;

    struct Binding {
      std::uintptr_t rva;
      void *callback;
      ui_detail::Hook *hook;
    };

    const Binding bindings[]{
        {0x16D0270, reinterpret_cast<void *>(&stage_archive_save), &archive_stage_save_hook},
        {0x16B5010, reinterpret_cast<void *>(&build_archive_header), &archive_header_hook},
        {0x16D04C0, reinterpret_cast<void *>(&complete_archive_save), &archive_complete_save_hook},
        {0x16CCC70, reinterpret_cast<void *>(&load_archive_save), &archive_load_save_hook},
        {0x16E6860, reinterpret_cast<void *>(&load_scenario_save), &archive_scenario_save_hook},
        {0x1BDC950, reinterpret_cast<void *>(&month_advance), &month_advance_hook},
        {0x1BD96A0, reinterpret_cast<void *>(&map_war_update), &map_war_update_hook},
        {0x1C76E50, reinterpret_cast<void *>(&settlement_step), &settlement_hook},
        {0x17A74B0, reinterpret_cast<void *>(&gold_income), &gold_income_hook},
        {0x17A71B0, reinterpret_cast<void *>(&grain_income), &grain_income_hook},
        {0x17AF140, reinterpret_cast<void *>(&troop_income), &troop_income_hook},
        {0x17A6C50, reinterpret_cast<void *>(&officer_salary), &salary_hook},
        {0x17A52B0, reinterpret_cast<void *>(&grain_upkeep), &grain_upkeep_hook},
        {0x18B7730, reinterpret_cast<void *>(&sabotage_step), &sabotage_hook},
        {0x18B4890, reinterpret_cast<void *>(&incite_step), &incite_hook},
        {0x1851A60, reinterpret_cast<void *>(&raid_step), &raid_hook},
        {0x14A6960, reinterpret_cast<void *>(&duel_setup), &duel_setup_hook},
        {0x1465870, reinterpret_cast<void *>(&soldier_type_list), &soldier_type_list_hook},
        {0x1783CA0, reinterpret_cast<void *>(&city_change), &city_change_hook},
        {0x179CAA0, reinterpret_cast<void *>(&quote_action_cost), &action_cost_quote_hook},
        {0x1796470, reinterpret_cast<void *>(&charge_action_cost), &action_cost_charge_hook},
        {0x197A1F0, reinterpret_cast<void *>(&council_entry_step), &council_entry_hook},
        {0x1BD1660, reinterpret_cast<void *>(&user_strategy_update), &user_strategy_update_hook},
        {0x1B95110, reinterpret_cast<void *>(&opening_scene), &opening_scene_hook},
        {0x1BDDA20, reinterpret_cast<void *>(&restore_game_update), &restore_game_update_hook},
        {0x131C3F0, reinterpret_cast<void *>(&turning_point_layout_build), &turning_point_layout_hook},
        {0xAADBA0, reinterpret_cast<void *>(&turning_point_resource_set), &turning_point_resource_hook},
        {0x1635AC0, reinterpret_cast<void *>(&turning_point_effect_make), &turning_point_effect_hook},
        {0x1634900, reinterpret_cast<void *>(&turning_point_effect_update), &turning_point_effect_update_hook},
        {0x132C750, reinterpret_cast<void *>(&turning_point_state_update), &turning_point_state_hook},
        {0x1683320, reinterpret_cast<void *>(&header_caption_number), &header_caption_hook},
        {0x16913E0, reinterpret_cast<void *>(&header_caption_pop), &header_caption_pop_hook},
        {0x1840AB0, reinterpret_cast<void *>(&domestic_activity_step), &domestic_activity_hook},
        {0x185E910, reinterpret_cast<void *>(&communicate_talk_step), &communicate_talk_hook},
        {0x1857F70, reinterpret_cast<void *>(&present_give), &present_give_hook},
        {0x18598B0, reinterpret_cast<void *>(&present_grade), &present_grade_hook},
        {0x17D8A00, reinterpret_cast<void *>(&scene_choice), &scene_choice_hook},
        {0xB10A0, reinterpret_cast<void *>(&copy_battle_personality_page), &battle_personality_page_hook},
        {0x13FBB10, reinterpret_cast<void *>(&show_battle_personality_page), &battle_personality_view_hook},
        {0x1D86520, reinterpret_cast<void *>(&battle_turn_step), &battle_turn_hook},
        {0x1D827F0, reinterpret_cast<void *>(&battle_unit_action_end), &battle_unit_end_hook},
        {0x1D85B60, reinterpret_cast<void *>(&battle_select_unit), &battle_select_hook},
        {0x751130, reinterpret_cast<void *>(&battle_state_machine_destroy), &battle_destroy_hook},
        {0x1E2D5D0, reinterpret_cast<void *>(&battle_stat), &battle_stat_hook},
        {0x1DECB40, reinterpret_cast<void *>(&fill_unit_panel), &unit_panel_fill_hook},
        {0x755F70, reinterpret_cast<void *>(&set_unit_panel_row), &unit_panel_row_hook},
        {0x1D947C0, reinterpret_cast<void *>(&war_unit_layout_update), &war_unit_layout_hook},
        {0x1D91A60, reinterpret_cast<void *>(&war_unit_root_init), &war_unit_root_hook},
        {0x1E05500, reinterpret_cast<void *>(&fill_war_active_panel), &war_active_panel_hook},
        {0x1DF9D50, reinterpret_cast<void *>(&fill_war_right_panel), &war_right_panel_hook},
        {0x1DA95A0, reinterpret_cast<void *>(&war_root_layout_update), &war_root_layout_hook},
        {0x16620E0, reinterpret_cast<void *>(&unit_info_face_update), &unit_info_face_hook},
        {0x1B16A30, reinterpret_cast<void *>(&register_chronicles), &chronicle_register_hook},
        {0x1B17080, reinterpret_cast<void *>(&build_chronicle_bar_list), &chronicle_bar_hook},
        {0x1B8E720, reinterpret_cast<void *>(&run_chronicle_event), &chronicle_run_hook},
        {0x17D4030, reinterpret_cast<void *>(&chronicle_command_step), &chronicle_command_hook},
        {0x5BFD20, reinterpret_cast<void *>(&relation_detail::open_game_state), &relation_detail::social_record_hook},
        {0x1E1C610, reinterpret_cast<void *>(&complete_battle_action), &action_completed_hook},
        {0x1D85AC0, reinterpret_cast<void *>(&next_battle_action_state), &next_action_state_hook},
        {0x1D79C50, reinterpret_cast<void *>(&battle_command_auto_wait), &command_auto_wait_hook},
        {0x1E19C50, reinterpret_cast<void *>(&execute_normal_attack), &normal_attack_hook},
        {0x1E1F740, reinterpret_cast<void *>(&preview_normal_attack), &normal_attack_preview_hook},
        {0x1E17300, reinterpret_cast<void *>(&normal_attack_context), &normal_attack_context_hook},
        {0x1E491A0, reinterpret_cast<void *>(&apply_unit_burn), &burn_unit_hook},
        {0x1D68C70, reinterpret_cast<void *>(&apply_tactic_effect<soldier_heal_hook>), &soldier_heal_hook},
        {0x1D6D9D0, reinterpret_cast<void *>(&check_treatment_target), &treatment_target_hook},
        {0x1D69DB0, reinterpret_cast<void *>(&apply_tactic_effect<morale_tactic_hook>), &morale_tactic_hook},
        {0x1E0E0B0, reinterpret_cast<void *>(&initialize_tactic_list), &tactic_list_hook},
        {0x1D6BA80, reinterpret_cast<void *>(&check_tactic_effect_environment<tactic_terrain_hook>), &tactic_terrain_hook},
        {0x1D6CF40, reinterpret_cast<void *>(&check_tactic_effect_environment<tactic_fire_terrain_hook>), &tactic_fire_terrain_hook},
        {0x1D6B890, reinterpret_cast<void *>(&check_tactic_effect_environment<tactic_wind_hook>), &tactic_wind_hook},
        {0x1D6B990, reinterpret_cast<void *>(&check_tactic_effect_environment<tactic_weather_hook>), &tactic_weather_hook},
        {0x1E10C30, reinterpret_cast<void *>(&check_tactic_environment<tactic_environment_hook>), &tactic_environment_hook},
        {0x1E123A0, reinterpret_cast<void *>(&check_tactic_environment<tactic_target_environment_hook, void *>), &tactic_target_environment_hook},
        {0x1E10570, reinterpret_cast<void *>(&check_tactic_environment<tactic_targets_hook, void *>), &tactic_targets_hook},
        {0x1E1A700, reinterpret_cast<void *>(&tactic_affected_cells), &tactic_affected_cells_hook},
        {0x1E120A0, reinterpret_cast<void *>(&tactic_area), &tactic_area_hook},
        {0x1E129C0, reinterpret_cast<void *>(&check_tactic_deployment), &tactic_deployment_hook},
        {0x1E19580, reinterpret_cast<void *>(&advance_tactic_command<tactic_command_hook, 0x1E19649, bool>),
         &tactic_command_hook},
        {0x1E21180, reinterpret_cast<void *>(&advance_tactic_command<tactic_command_step_hook, 0x1E213E7, void>),
         &tactic_command_step_hook},
        {0x1E0ED90, reinterpret_cast<void *>(&apply_tactic_hit), &tactic_hit_hook},
        {0x1D79760, reinterpret_cast<void *>(&tactic_status_chance), &tactic_status_chance_hook},
        {0x1DF0790, reinterpret_cast<void *>(&forecast_ambush_status), &ambush_forecast_hook},
        {0x1E3C8F0, reinterpret_cast<void *>(&ambush_forecast_chance), &ambush_forecast_chance_hook},
        {0x1E2BC20, reinterpret_cast<void *>(&check_status_eligibility), &status_eligibility_hook},
        {0x1E2C050, reinterpret_cast<void *>(&find_status_to_extend), &status_extension_hook},
        {0x1D789B0, reinterpret_cast<void *>(&move_budget), &move_budget_hook},
        {0x1465F60, reinterpret_cast<void *>(&check_trap_approach), &trap_preview_hook},
        {0x3C190, reinterpret_cast<void *>(&native_ui_selected), &native_ui_select_hook},
        {0x1631F60, reinterpret_cast<void *>(&native_ui_button_hover), &native_ui_button_hover_hook},
        {0x1D154E0, reinterpret_cast<void *>(&native_ui_set_text), &native_ui_set_text_hook},
        {0x392D0, reinterpret_cast<void *>(&native_ui_dialog_initialized), &native_ui_dialog_hook},
        {0x5C700, reinterpret_cast<void *>(&native_list_initialized), &native_list_init_hook},
        {0x294B0, reinterpret_cast<void *>(&native_ui_dialog_closed), &native_ui_close_hook},
        {0x1EC60B0, reinterpret_cast<void *>(&native_ui_input_initialized), &native_ui_input_hook},
        {0x1EC65E0, reinterpret_cast<void *>(&native_ui_input_event), &native_ui_input_event_hook},
        {0x1ECA700, reinterpret_cast<void *>(&native_ui_input_clicked), &native_ui_input_click_hook},
        {0x5C2B0, reinterpret_cast<void *>(&native_ui_state_destroyed), &native_ui_destroy_hook},
        {0x1EDE2E0, reinterpret_cast<void *>(&native_layout_destroyed), &native_layout_destroy_hook},
        {0x11B10, reinterpret_cast<void *>(&native_ui_state_closed), &native_ui_state_close_hook},
        {0x15EB4A0, reinterpret_cast<void *>(&update_native_tree), &tree_update_hook},
        {0x16F860, reinterpret_cast<void *>(&native_tree_clicked), &tree_click_hook},
        {0x16F660, reinterpret_cast<void *>(&native_tree_footer_clicked), &tree_footer_hook},
        {0x16F6D0, reinterpret_cast<void *>(&native_tree_back_clicked), &tree_back_hook},
        {0x12D4870, reinterpret_cast<void *>(&update_native_window), &window_update_hook},
        {0x28B10, reinterpret_cast<void *>(&update_native_tree_dialog), &tree_dialog_hook},
        {0x12D47B0, reinterpret_cast<void *>(&native_window_dirty), &window_dirty_hook},
        {0x1349BB0, reinterpret_cast<void *>(&native_tree_visual), &tree_visual_hook},
        {0x133EE30, reinterpret_cast<void *>(&native_tree_category_allowed), &tree_category_filter_hook},
        {0x12E56F0, reinterpret_cast<void *>(&native_window_exit), &window_exit_hook},
        {0x162DCE0, reinterpret_cast<void *>(&options_set_tabs), &options_set_tabs_hook},
        {0x1B2C710, reinterpret_cast<void *>(&options_tab_changed), &options_tab_changed_hook},
        {0x1B2FE00, reinterpret_cast<void *>(&options_build_row), &options_build_row_hook},
        {0x1B2F7E0, reinterpret_cast<void *>(&options_row_event), &options_row_event_hook},
        {0x1B2BCF0, reinterpret_cast<void *>(&options_describe), &options_describe_hook},
        {0x1714E40, reinterpret_cast<void *>(&options_text_layout), &options_text_layout_hook}};

    for (const auto &binding : bindings) {
      const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + binding.rva), binding.callback);
      if (!hook)
        return false;
      *binding.hook = *hook;
    }

    // These state steps are taken through their vtable slots, not their code: the cheat's 편집기 확장
    // checks the original bytes of 1846C40, 1848AD0, 19797C0 and 19798F0 and gives up the whole extension on a mismatch.
    const struct {
      std::uintptr_t slot, function;
      void *callback;
      ui_detail::Hook *hook;
    } slot_bindings[]{
        {0x2699028, 0x1846C40, reinterpret_cast<void *>(&native_city_facility_step), &city_facility_step_hook},
        {0x2699020, 0x1848AD0, reinterpret_cast<void *>(&city_command_main_step), &city_command_main_hook},
        {0x26A7B28, 0x19798F0, reinterpret_cast<void *>(&council_command_main_step), &council_command_main_hook},
        {0x26A7B30, 0x19797C0, reinterpret_cast<void *>(&council_command_main_update), &council_command_update_hook},
        {0x25A5310, 0x13686C0, reinterpret_cast<void *>(&movie_gallery::update), &movie_gallery::update_hook},
        {0x26D3698, 0x1C08AD0, reinterpret_cast<void *>(&title_state_update), &title_state_update_hook},
    };
    for (const auto &binding : slot_bindings) {
      auto **slot = reinterpret_cast<void **>(module + binding.slot);
      DWORD old = 0;
      if (*slot != reinterpret_cast<void *>(module + binding.function) ||
          !VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &old)) {
        log_trait(L"상태 단계 가상 함수 표 칸을 바꾸지 못함");
        return false;
      }
      *binding.hook = {slot, *slot};
      *slot = binding.callback;
      VirtualProtect(slot, sizeof(*slot), old, &old);
    }

    std::size_t enabled = 0;
    for (const auto &binding : bindings) {
      if (ui_detail::enable_hook(*binding.hook) != 0)
        break;
      ++enabled;
    }
    if (enabled == std::size(bindings) && install_native_menu_hooks()) {
      install_background_hooks();
      install_salary_sites(module);
      install_burn_loss_sites(module);
      if (overlay_cheat_present()) {
        install_detection_results(module);
      } else {
        install_tactic_immunity_site(module);
        install_ambush_detection_site(module);
        install_trap_immunity_sites(module);
      }
      install_tactic_tab_site(module);
      install_trap_morale_calls(module);
      install_full_leadership_initiative(module);
      install_battle_initiative_site(module);
      install_ambush_panic_probability_fix(module);
      install_daily_battle_recovery_site(module);
      install_private_troop_hooks(module);
      install_resume_frame_guard(module);
      install_transport_pool_guard(module);
      install_officer_city_guard(module);
      install_chronicle_title_redirect(module);
      install_loyalty_penalty_hook(module);
      install_council_plot_menu(module);
      install_user_scenario_tab(module);
      if (!install_night_council_system_menu(module))
        log_trait(L"야간 평정 상단 메뉴 연결 실패. 원본 판정 유지");
      install_soldier_type_table(module);
      install_domestic_gain(module);
      install_base_defense(module);
      install_recruitment(module);
      install_work_research_tab(module);
      install_city_facility_sites(module);
      if (const auto chronicle = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1B8BA10),
                                                       reinterpret_cast<void *>(&complete_chronicle_stage))) {
        chronicle_completion_hook = *chronicle;
        if (ui_detail::enable_hook(chronicle_completion_hook) == 0) {
          const auto lines = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1B13850),
                                                   reinterpret_cast<void *>(&build_chronicle_result_lines));
          const auto result = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x17CB8A0),
                                                    reinterpret_cast<void *>(&show_chronicle_result));
          if (lines && result) {
            chronicle_result_lines_hook = *lines;
            chronicle_result_hook = *result;
            if (ui_detail::enable_hook(chronicle_result_lines_hook) == 0 &&
                ui_detail::enable_hook(chronicle_result_hook) != 0)
              ui_detail::disable_hook(chronicle_result_lines_hook);
          }
        }
      }
      const auto completion = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x175F0F0),
                                                     reinterpret_cast<void *>(&complete_tavern_mission));
      bool completion_enabled = false;
      if (completion) {
        tavern_mission_hook = *completion;
        completion_enabled = ui_detail::enable_hook(tavern_mission_hook) == 0;
      }
      if (completion_enabled) { // 등록된 모드 의뢰가 없으면 세 훅 모두 원래 함수로 넘긴다.
        const auto dialog = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x171CEC0),
                                                   reinterpret_cast<void *>(&title_tavern_dialog));
        const auto candidates = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x17600E0),
                                                       reinterpret_cast<void *>(&collect_title_tavern_candidates));
        const auto list = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x18326C0),
                                                 reinterpret_cast<void *>(&populate_title_tavern_list));
        if (dialog && candidates && list) {
          tavern_dialog_hook = *dialog;
          tavern_candidates_hook = *candidates;
          tavern_list_hook = *list;
          if (ui_detail::enable_hook(tavern_dialog_hook) == 0) {
            if (ui_detail::enable_hook(tavern_candidates_hook) != 0) {
              ui_detail::disable_hook(tavern_dialog_hook);
            } else if (ui_detail::enable_hook(tavern_list_hook) != 0) {
              ui_detail::disable_hook(tavern_candidates_hook);
              ui_detail::disable_hook(tavern_dialog_hook);
            } else {
              const auto name = ui_detail::create_hook(reinterpret_cast<void *>(module+0x175FD50),
                                                        reinterpret_cast<void *>(&tavern_mission_name));
              const auto step = ui_detail::create_hook(reinterpret_cast<void *>(module+0x1832DF0),
                                                        reinterpret_cast<void *>(&step_tavern_choice));
              const auto choice = ui_detail::create_hook(reinterpret_cast<void *>(module+0x1831EC0),
                                                          reinterpret_cast<void *>(&choose_tavern_mission));
              if (name && step && choice) {
                tavern_name_hook = *name;
                tavern_step_hook = *step;
                tavern_choice_hook = *choice;
              }
              if (!name || !step || !choice || ui_detail::enable_hook(*name) != 0 ||
                  ui_detail::enable_hook(*step) != 0 || ui_detail::enable_hook(*choice) != 0) {
                if (choice) ui_detail::remove_hook(*choice);
                if (step) ui_detail::remove_hook(*step);
                if (name) ui_detail::remove_hook(*name);
                tavern_choice_hook = {};
                log_trait(L"주점 추가 청부 연결 실패");
              }
            }
          }
        }
      }
      return true;
    }

    for (std::size_t i = enabled; i > 0; --i)
      ui_detail::disable_hook(*bindings[i - 1].hook);
    return false;
  }

  // The mod manager owns these entry points; no other DLL publishes game state.
  bool attach_native_ui(const UiHookApi &hooks) {
    if (hooks.version != ui_host_version || hooks.size != sizeof(UiHookApi) || !hooks.create || !hooks.enable ||
        !hooks.disable || game_connection().status != Status::Ready)
      return false;

    ui_detail::hooks = hooks;
    ui_hooks_installed = install_native_ui_hooks(reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)));
    return ui_hooks_installed;
  }

  // Polled by the manager thread. A new epoch starts when the game root, the
  // player object or the loaded save generation changes.
  void refresh_game_publication() {
    if (!native_ui_module)
      return;

    check_prepared_map_memory();
    const auto read = [](std::uintptr_t address, void *output, std::size_t bytes) {
      SIZE_T copied = 0;
      return address && s8::platform::windows::read_self(reinterpret_cast<const void *>(address), output, bytes,
                                          &copied) &&
             copied == bytes;
    };

    std::uintptr_t root = 0, player = 0;
    std::uint16_t protagonist = 0;
    std::uint8_t bitmap[34]{};
    {
      std::unique_lock lock(work_faces_mutex, std::try_to_lock);
      if (!lock)
        return;
      read(native_ui_module + 0x2E98BC8, &root, sizeof(root));
      if (root)
        read(root + 0xE0, &player, sizeof(player));
    }
    if (player > 0x10000)
      read(player + 8, &protagonist, sizeof(protagonist));
    const bool has_bitmap = root && read(root + 0x71E0, bitmap, sizeof(bitmap));
    const auto mask = jewel_force_mask();

    static std::uintptr_t last_root = 0, last_player = 0;
    static std::uint32_t last_generation = 0;
    static std::uint64_t epoch = 0;

    // 진단: 세션이 바뀐 까닭(진짜 세이브 교체인지, 시나리오 자료만 다시 읽었는지 가르려고). 잠금 밖에서 적는다.
    std::wstring epoch_reason;
    {
      std::lock_guard lock(native_ui_mutex);
      if (epoch == 0 || root != last_root || player != last_player || world_save_generation != last_generation) {
        if (epoch != 0)
          epoch_reason = std::format(L"세션 {} → {}: 뿌리 {} 플레이어 {} 저장 세대 {}→{}", epoch, epoch + 1,
                                     root != last_root ? L"바뀜" : L"같음", player != last_player ? L"바뀜" : L"같음",
                                     last_generation, world_save_generation);
        ++epoch;
        last_root = root;
        last_player = player;
        last_generation = world_save_generation;
        march_requests.clear();
      }

      UiPublication publication{};
      publication.epoch = epoch;
      std::copy(mask.begin(), mask.end(), publication.mask);
      std::copy(std::begin(bitmap), std::end(bitmap), publication.bitmap);
      publication.ready = root != 0;
      publication.has_bitmap = has_bitmap && protagonist != 0;
      publication.protagonist_id = protagonist ? protagonist : 0xFFFF;
      action_player.store(player);
      publication.menus_installed = ui_hooks_installed && application_ready;
      game_publication = publication;
      published_save_generation = world_save_generation;
      native_ui_publication = {{epoch}, publication.ready};
    }
    if (!epoch_reason.empty()) {
      // 저장을 직접 불러오면 병종 자료 읽기보다 늦게 원본 표가 복원된다.
      // 첫 병종 목록을 만들기 전에 공용 병종과 사용자 변경값을 다시 적용한다.
      if (root && protagonist && ui_hooks_installed)
        sync_soldier_table();
      refresh_city_lights(false);
      log_trait(epoch_reason);
    }
    // Outside the UI lock: applying the trait catalog may install hooks or write the trait table.
    tick_trait_catalog(root, epoch);
    if (ui_hooks_installed)
      tick_deferred_hooks(native_ui_module);
  }

} // namespace s8::scripting
