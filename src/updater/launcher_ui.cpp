#include "updater.h"

#include "resource.h"

#include <windows.h>
#include <commctrl.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <set>
#include <thread>

// The 「모드 매니저」 button on the launcher and the mod list it opens. Both live on one thread of
// ours; the button is a child of the launcher's window but paints and handles input itself, so the
// launcher's own button code never sees it.
namespace s8::updater {
namespace {

namespace fs = std::filesystem;

constexpr wchar_t button_class[] = L"S8ModsButton";
constexpr wchar_t list_class[] = L"S8ModsList";
// Small, in the launcher's bottom-left corner (the user's choice, 2026-11-29).
constexpr int button_width = 160, button_height = 36, corner_margin = 8;
constexpr UINT loaded_message = WM_APP + 10, done_message = WM_APP + 11, auto_done_message = WM_APP + 12;
constexpr int id_list = 301, id_install = 302, id_update = 303, id_remove = 304, id_close = 305, id_status = 306, id_report = 307;
constexpr int id_history = 308;

HMODULE self_module() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&self_module), &module);
    return module;
}

std::wstring widen(const std::string &text) {
    return fs::path(std::u8string(text.begin(), text.end())).wstring();
}

// ---------------------------------------------------------------- button

struct ButtonState {
    HBITMAP art[4]{}; // normal, hover, pressed, disabled
    bool hover = false, pressed = false;
};
ButtonState button;
HWND launcher_window = nullptr;
std::atomic<bool> list_open = false;
std::atomic<HWND> list_window = nullptr; // the open mod list, for the automatic update thread to notify
void open_list(HWND owner);

LRESULT CALLBACK button_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        const int state = list_open ? 3 : button.pressed ? 2 : button.hover ? 1 : 0;
        HDC memory = CreateCompatibleDC(dc);
        HGDIOBJ old = SelectObject(memory, button.art[state]);
        BitBlt(dc, 0, 0, button_width, button_height, memory, 0, 0, SRCCOPY);
        SelectObject(memory, old);
        DeleteDC(memory);
        EndPaint(window, &paint);
        return 0;
    }
    case WM_MOUSEMOVE:
        if (!button.hover) {
            button.hover = true;
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, window, 0};
            TrackMouseEvent(&track);
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    case WM_MOUSELEAVE:
        button.hover = button.pressed = false;
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    case WM_LBUTTONDOWN:
        button.pressed = true;
        SetCapture(window);
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    case WM_LBUTTONUP: {
        const bool was_pressed = button.pressed;
        button.pressed = false;
        ReleaseCapture();
        InvalidateRect(window, nullptr, FALSE);
        POINT at{static_cast<short>(LOWORD(lparam)), static_cast<short>(HIWORD(lparam))};
        RECT area{};
        GetClientRect(window, &area);
        if (was_pressed && !list_open && PtInRect(&area, at))
            open_list(launcher_window);
        return 0;
    }
    case WM_SETCURSOR:
        SetCursor(LoadCursorW(nullptr, IDC_HAND));
        return TRUE;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

// The launcher's own bottom-left button (「설문」, BMP_ENQUETE_*, hidden in the Korean launcher): ours takes its row,
// level with 「게임 시작」 and clear of the logo.
HWND find_child_with_prefix(HWND top, const wchar_t *prefix) {
    struct Search {
        const wchar_t *prefix;
        HWND found;
    } search{prefix, nullptr};
    EnumChildWindows(top, [](HWND child, LPARAM data) -> BOOL {
        auto *search = reinterpret_cast<Search *>(data);
        wchar_t text[64]{};
        GetWindowTextW(child, text, 64);
        if (std::wstring_view(text).starts_with(search->prefix)) {
            search->found = child;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

HWND wait_for_launcher() {
    const DWORD self = GetCurrentProcessId();
    for (int attempt = 0; attempt < 600; ++attempt) { // up to a minute
        HWND window = nullptr;
        while ((window = FindWindowExW(nullptr, window, L"KT_SANGOKUSHI8R_LAUNCHER_WINDOW", nullptr))) {
            DWORD owner = 0;
            GetWindowThreadProcessId(window, &owner);
            if (owner == self && IsWindowVisible(window) && find_child_with_prefix(window, L"BMP_ENQUETE"))
                return window;
        }
        Sleep(100);
    }
    return nullptr;
}

// Region of the bitmap's pixels that are not pure black (one rectangle per run on each row).
HRGN shape_from_art(HBITMAP art) {
    DIBSECTION section{};
    if (!art || GetObjectW(art, sizeof(section), &section) != sizeof(section) || section.dsBm.bmBitsPixel != 24)
        return nullptr;
    const int width = section.dsBm.bmWidth, height = std::abs(section.dsBm.bmHeight);
    const bool bottom_up = section.dsBmih.biHeight > 0;
    const auto *bits = static_cast<const std::uint8_t *>(section.dsBm.bmBits);
    HRGN shape = CreateRectRgn(0, 0, 0, 0);
    for (int y = 0; y < height; ++y) {
        const auto *row = bits + static_cast<std::size_t>(bottom_up ? height - 1 - y : y) * section.dsBm.bmWidthBytes;
        for (int x = 0; x < width;) {
            const auto black = [&](int at) { return !row[at * 3] && !row[at * 3 + 1] && !row[at * 3 + 2]; };
            if (black(x)) {
                ++x;
                continue;
            }
            const int start = x;
            while (x < width && !black(x))
                ++x;
            HRGN run = CreateRectRgn(start, y, x, y + 1);
            CombineRgn(shape, shape, run, RGN_OR);
            DeleteObject(run);
        }
    }
    return shape;
}

void run_button() {
    set_log_folder(game_folder() / L"scripts" / L"update");
    launcher_window = wait_for_launcher();
    if (!launcher_window) {
        log(L"런처 창을 찾지 못해 모드 매니저 단추를 달지 않았습니다.");
        return;
    }
    HWND anchor = find_child_with_prefix(launcher_window, L"BMP_ENQUETE");
    HWND parent = GetParent(anchor);
    RECT client{};
    GetClientRect(parent, &client);

    HMODULE module = self_module();
    for (int index = 0; index < 4; ++index)
        button.art[index] = static_cast<HBITMAP>(
            LoadImageW(module, MAKEINTRESOURCEW(IDB_MODS_NORMAL + index), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    WNDCLASSEXW window_class{sizeof(window_class)};
    window_class.lpfnWndProc = button_procedure;
    window_class.hInstance = module;
    window_class.lpszClassName = button_class;
    RegisterClassExW(&window_class);
    HWND window = CreateWindowExW(0, button_class, L"모드 매니저", WS_CHILD | WS_VISIBLE, corner_margin,
                                  client.bottom - button_height - corner_margin, button_width, button_height, parent,
                                  nullptr, module, nullptr);
    if (!window) {
        log(L"모드 매니저 단추를 만들지 못했습니다(" + std::to_wstring(GetLastError()) + L")");
        return;
    }
    // The art's corners are pure black, which the launcher's own buttons do not show: cut them away.
    if (HRGN shape = shape_from_art(button.art[0]))
        SetWindowRgn(window, shape, FALSE);
    // The launcher paints its background art over the whole dialog, children included, which hid
    // the button; clipping children keeps its own buttons as they were and leaves ours visible.
    SetWindowLongPtrW(parent, GWL_STYLE, GetWindowLongPtrW(parent, GWL_STYLE) | WS_CLIPCHILDREN);
    SetWindowPos(window, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    RedrawWindow(parent, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    start_history(window);
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

// ---------------------------------------------------------------- mod list

struct Row {
    ManifestMod mod;
    std::optional<Installed> installed;
};

struct ListState {
    HWND window = nullptr, list = nullptr, status = nullptr;
    HWND install = nullptr, update = nullptr, remove = nullptr;
    fs::path game;
    ReleaseAssets release;
    std::optional<Manifest> manifest;
    std::vector<Installed> installed_all;
    std::vector<Row> rows;
    bool busy = false;
};
std::shared_ptr<ListState> list_state; // shared with the thread that reads the release

HFONT ui_font() {
    static HFONT font = [] {
        NONCLIENTMETRICSW metrics{sizeof(metrics)};
        SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
        return CreateFontIndirectW(&metrics.lfMessageFont);
    }();
    return font;
}

HWND add(HWND parent, const wchar_t *kind, const wchar_t *text, DWORD style, int x, int y, int w, int h, int id) {
    HWND control = CreateWindowExW(0, kind, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), self_module(), nullptr);
    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(ui_font()), TRUE);
    return control;
}

const Installed *find_installed(const ListState &state, const std::string &id) {
    const auto found = std::ranges::find(state.installed_all, id, &Installed::id);
    return found == state.installed_all.end() ? nullptr : &*found;
}

std::wstring version_text(const Version &version) { return widen(to_string(version)); }

void fill_rows(ListState &state) {
    ListView_DeleteAllItems(state.list);
    state.rows.clear();
    if (!state.manifest)
        return;
    state.installed_all = read_installed(state.game, *state.manifest);
    for (const auto &mod : state.manifest->mods) {
        Row row{mod, std::nullopt};
        if (const auto *have = find_installed(state, mod.id))
            row.installed = *have;
        state.rows.push_back(std::move(row));
    }
    for (int index = 0; index < static_cast<int>(state.rows.size()); ++index) {
        const auto &row = state.rows[static_cast<std::size_t>(index)];
        std::wstring name = row.mod.name, have = row.installed ? version_text(row.installed->version) : L"-",
                     latest = version_text(row.mod.version);
        std::wstring status = !row.installed ? L"설치 안 됨"
                              : row.mod.version > row.installed->version ? L"새 판 있음"
                              : wants_update(row.mod, *row.installed)     ? L"다시 받아야 함"
                                                                          : L"최신";
        LVITEMW item{LVIF_TEXT};
        item.iItem = index;
        item.pszText = name.data();
        ListView_InsertItem(state.list, &item);
        ListView_SetItemText(state.list, index, 1, have.data());
        ListView_SetItemText(state.list, index, 2, latest.data());
        ListView_SetItemText(state.list, index, 3, status.data());
    }
}

const Row *selected(const ListState &state) {
    const int index = ListView_GetNextItem(state.list, -1, LVNI_SELECTED);
    return index >= 0 && index < static_cast<int>(state.rows.size()) ? &state.rows[static_cast<std::size_t>(index)]
                                                                       : nullptr;
}

void refresh_buttons(ListState &state) {
    // While the automatic update runs, the list may be stale and a second download would race it.
    const Row *row = state.busy || auto_update_running() ? nullptr : selected(state);
    EnableWindow(state.install, row && !row->installed);
    EnableWindow(state.update, row && row->installed && wants_update(row->mod, *row->installed));
    EnableWindow(state.remove, row && row->installed && row->mod.id != "s8.manager");
}

void set_status(ListState &state, const std::wstring &text) { SetWindowTextW(state.status, text.c_str()); }

// Install: the mod plus whatever it requires that is not installed yet, all built for the manager's API.
std::expected<std::vector<Offer>, std::wstring> install_plan(const ListState &state, const ManifestMod &target) {
    const auto *manager = find_installed(state, "s8.manager");
    if (!manager)
        return std::unexpected(std::wstring(L"모드매니저 정보를 읽지 못했습니다."));
    std::vector<Offer> plan;
    std::set<std::string> seen;
    std::vector<const ManifestMod *> pending{&target};
    while (!pending.empty()) {
        const auto *mod = pending.back();
        pending.pop_back();
        if (!seen.insert(mod->id).second || find_installed(state, mod->id))
            continue;
        if (mod->api != manager->api)
            return std::unexpected(mod->name + L" 은(는) 지금 모드매니저와 판이 맞지 않습니다. 모드매니저를 먼저 업데이트해 주십시오.");
        plan.push_back({*mod, Version{}});
        for (const auto &id : mod->needs) {
            const auto found = std::ranges::find(state.manifest->mods, id, &ManifestMod::id);
            if (found == state.manifest->mods.end())
                return std::unexpected(mod->name + L" 에 필요한 " + widen(id) + L" 을(를) 릴리스에서 찾지 못했습니다.");
            pending.push_back(&*found);
        }
    }
    std::ranges::reverse(plan); // what is required first
    return plan;
}

// Update: the manager may raise the API and then brings our other mods along (choose_offers).
std::vector<Offer> update_plan(const ListState &state, const Row &row) {
    if (row.mod.id == "s8.manager")
        return choose_offers(*state.manifest, state.installed_all, {});
    if (const auto *manager = find_installed(state, "s8.manager"); !manager || manager->api != row.mod.api)
        return {};
    return {Offer{row.mod, row.installed->version}};
}

void run_job(ListState &state, std::vector<Offer> offers) {
    state.busy = true;
    refresh_buttons(state);
    set_status(state, L"받는 중…");
    std::thread([window = state.window, game = state.game, release = state.release, offers = std::move(offers)] {
        auto *result = new std::wstring(install_offers(game, release, offers));
        PostMessageW(window, done_message, 0, reinterpret_cast<LPARAM>(result));
    }).detach();
}

bool ask_yes(HWND owner, const std::wstring &text) {
    return MessageBoxW(owner, text.c_str(), L"모드 매니저", MB_YESNO | MB_ICONQUESTION) == IDYES;
}

void on_install(ListState &state) {
    const Row *row = selected(state);
    if (!row)
        return;
    auto plan = install_plan(state, row->mod);
    if (!plan) {
        MessageBoxW(state.window, plan.error().c_str(), L"모드 매니저", MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring text = L"다음 모드를 설치합니다.\n\n";
    for (const auto &offer : *plan)
        text += L"• " + offer.mod.name + L" " + version_text(offer.mod.version) + L"\n";
    text += L"\n설치한 모드는 게임 안 「모드」 설정 탭에서 켜고 끌 수 있습니다. 설치할까요?";
    if (ask_yes(state.window, text))
        run_job(state, std::move(*plan));
}

void on_update(ListState &state) {
    const Row *row = selected(state);
    if (!row || !row->installed)
        return;
    auto plan = update_plan(state, *row);
    if (plan.empty()) {
        MessageBoxW(state.window, L"이 판은 지금 모드매니저와 맞지 않거나, 함께 올려야 할 모드가 릴리스에 없습니다.\n모드매니저를 먼저 업데이트해 주십시오.",
                    L"모드 매니저", MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring text = L"다음 모드를 업데이트합니다.\n\n";
    for (const auto &offer : plan)
        text += L"• " + offer.mod.name + L" " + version_text(offer.installed) + L" → " + version_text(offer.mod.version) + L"\n";
    if (ask_yes(state.window, text + L"\n업데이트할까요?"))
        run_job(state, std::move(plan));
}

void on_remove(ListState &state) {
    const Row *row = selected(state);
    if (!row || !row->installed)
        return;
    std::wstring dependents;
    for (const auto &other : state.rows)
        if (other.installed && std::ranges::find(other.mod.needs, row->mod.id) != other.mod.needs.end())
            dependents += L"\n• " + other.mod.name;
    std::wstring text = row->mod.name + L" " + version_text(row->installed->version) + L" 을(를) 지웁니다.\n";
    if (!dependents.empty())
        text += L"\n이 모드가 필요한 모드가 있습니다. 지우면 아래 모드가 올라가지 않습니다:" + dependents + L"\n";
    text += L"\n지운 폴더는 scripts\\update\\backup 에 남기고, 이 모드가 바꾼 게임 파일은 다음 게임 시작 때 되돌립니다.\n잠시 끄기만 하려면 게임 안 「모드」 설정 탭을 쓰십시오. 지울까요?";
    if (!ask_yes(state.window, text))
        return;
    if (auto removed = remove_mod(state.game, row->mod.id, row->installed->version); !removed)
        MessageBoxW(state.window, removed.error().c_str(), L"모드 매니저", MB_OK | MB_ICONWARNING);
    fill_rows(state);
    refresh_buttons(state);
    set_status(state, L"지웠습니다.");
}

LRESULT CALLBACK list_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    auto &state = *list_state;
    switch (message) {
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case id_install:
        case id_update:
        case id_remove:
            if (is_game_running(state.game)) {
                MessageBoxW(window, L"게임이 실행 중입니다. 게임을 끈 뒤에 다시 해 주십시오.", L"모드 매니저", MB_OK | MB_ICONWARNING);
                return 0;
            }
            LOWORD(wparam) == id_install ? on_install(state) : LOWORD(wparam) == id_update ? on_update(state) : on_remove(state);
            return 0;
        case id_report:
            open_report(window);
            return 0;
        case id_history:
            open_history(window, self_module());
            return 0;
        case id_close:
            if (!state.busy)
                DestroyWindow(window);
            return 0;
        }
        break;
    case WM_NOTIFY:
        if (reinterpret_cast<NMHDR *>(lparam)->idFrom == id_list &&
            reinterpret_cast<NMHDR *>(lparam)->code == LVN_ITEMCHANGED)
            refresh_buttons(state);
        break;
    case loaded_message:
        fill_rows(state);
        set_status(state, !state.manifest       ? L"릴리스를 읽지 못했습니다. 인터넷 연결을 확인해 주십시오."
                          : auto_update_running() ? L"자동 업데이트 중입니다. 끝나면 목록이 바뀝니다."
                                                  : L"릴리스 " + state.release.tag + L" 기준입니다. 모드를 고르십시오.");
        refresh_buttons(state);
        return 0;
    case auto_done_message:
        fill_rows(state);
        refresh_buttons(state);
        if (state.manifest && !state.busy)
            set_status(state, L"자동 업데이트가 끝났습니다. 릴리스 " + state.release.tag + L" 기준입니다.");
        return 0;
    case done_message: {
        std::unique_ptr<std::wstring> result(reinterpret_cast<std::wstring *>(lparam));
        state.busy = false;
        fill_rows(state);
        refresh_buttons(state);
        set_status(state, *result);
        return 0;
    }
    case WM_CLOSE:
        if (!state.busy)
            DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        set_history_button(nullptr);
        list_open = false;
        list_window = nullptr;
        EnableWindow(launcher_window, TRUE);
        SetForegroundWindow(launcher_window);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

void open_list(HWND owner) {
    static bool registered = [] {
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES};
        InitCommonControlsEx(&controls);
        WNDCLASSEXW window_class{sizeof(window_class)};
        window_class.lpfnWndProc = list_procedure;
        window_class.hInstance = self_module();
        window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        window_class.lpszClassName = list_class;
        return RegisterClassExW(&window_class) != 0;
    }();
    if (!registered)
        return;
    list_state = std::make_shared<ListState>();
    auto &state = *list_state;
    state.game = game_folder();
    constexpr int width = 728, height = 420;
    RECT owner_rect{};
    GetWindowRect(owner, &owner_rect);
    state.window = CreateWindowExW(WS_EX_DLGMODALFRAME, list_class, L"모드 매니저", WS_CAPTION | WS_SYSMENU,
                                   owner_rect.left + (owner_rect.right - owner_rect.left - width) / 2,
                                   owner_rect.top + (owner_rect.bottom - owner_rect.top - height) / 2, width, height,
                                   owner, nullptr, self_module(), nullptr);
    if (!state.window)
        return;
    state.list = add(state.window, WC_LISTVIEWW, L"", LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | WS_BORDER,
                     12, 12, width - 40, height - 130, id_list);
    ListView_SetExtendedListViewStyle(state.list, LVS_EX_FULLROWSELECT);
    const std::pair<const wchar_t *, int> columns[] = {{L"모드", 288}, {L"설치된 판", 120}, {L"최신 판", 120}, {L"상태", 150}};
    for (int index = 0; index < 4; ++index) {
        LVCOLUMNW column{LVCF_TEXT | LVCF_WIDTH};
        column.pszText = const_cast<wchar_t *>(columns[index].first);
        column.cx = columns[index].second;
        ListView_InsertColumn(state.list, index, &column);
    }
    state.status = add(state.window, L"STATIC", L"릴리스를 읽는 중…", SS_LEFT, 12, height - 110, width - 40, 36, id_status);
    state.install = add(state.window, L"BUTTON", L"설치", BS_PUSHBUTTON, 12, height - 70, 100, 30, id_install);
    state.update = add(state.window, L"BUTTON", L"업데이트", BS_PUSHBUTTON, 120, height - 70, 100, 30, id_update);
    state.remove = add(state.window, L"BUTTON", L"제거", BS_PUSHBUTTON, 228, height - 70, 100, 30, id_remove);
    add(state.window, L"BUTTON", L"버그 신고", BS_PUSHBUTTON, 344, height - 70, 100, 30, id_report);
    set_history_button(add(state.window, L"BUTTON", L"신고 내역", BS_PUSHBUTTON, 452, height - 70, 140, 30, id_history));
    add(state.window, L"BUTTON", L"닫기", BS_PUSHBUTTON, width - 128, height - 70, 100, 30, id_close);
    refresh_buttons(state);
    list_open = true;
    list_window = state.window;
    EnableWindow(owner, FALSE);
    ShowWindow(state.window, SW_SHOW);
    std::thread([window = state.window, target = list_state] {
        // Read on another thread; the result is only used after loaded_message arrives on the window's thread.
        ReleaseAssets release;
        auto manifest = fetch_latest(release);
        target->release = std::move(release);
        target->manifest = std::move(manifest);
        PostMessageW(window, loaded_message, 0, 0);
    }).detach();
}

} // namespace

void auto_update_finished() {
    if (HWND window = list_window)
        PostMessageW(window, auto_done_message, 0, 0);
}

void start_launcher_button() {
    std::thread([] {
        try {
            run_button();
        } catch (const std::exception &error) {
            const std::string what = error.what();
            log(L"모드 매니저 단추 예외: " + std::wstring(what.begin(), what.end()));
        }
    }).detach();
}

} // namespace s8::updater
