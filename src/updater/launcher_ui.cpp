#include "updater.h"

#include "resource.h"
#include "save_vault.h"
#include <format>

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
constexpr int id_list = 301, id_install = 302, id_update = 303, id_remove = 304, id_close = 305, id_status = 306,
    id_report = 307;
constexpr int id_history = 308;

enum {
    id_mods = 310,
    id_saves,
    id_refresh,
    id_manual,
    id_auto,
    id_archive,
    id_rows,
    id_transfer,
    id_slot,
    id_manage,
    id_minimize
};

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
        if (HWND manager = list_window; manager && message.message == WM_KEYDOWN &&
            message.wParam == VK_TAB && (message.hwnd == manager || IsChild(manager, message.hwnd))) {
            SetFocus(GetNextDlgTabItem(manager, message.hwnd == manager ? nullptr : message.hwnd,
                                      GetKeyState(VK_SHIFT) < 0));
            continue;
        }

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
    HWND saves{}, transfer{}, slot{}, manage{};
    int page = 0;
    vault::Paths paths = vault::folders();
    vault::Usage cloud;
    vault::Listing files;
    fs::path game;
    ReleaseAssets release;
    std::optional<Manifest> manifest;
    std::vector<Installed> installed_all;
    std::vector<Row> rows;
    bool loaded = false, busy = false;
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
    SendMessageW(state.list, LB_RESETCONTENT,0,0);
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

    for (const auto &row : state.rows)
        SendMessageW(state.list,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(row.mod.name.c_str()));
    SendMessageW(state.list,LB_SETCURSEL,0,0);
}

const Row *selected(const ListState &state) {
    const int index = static_cast<int>(SendMessageW(state.list,LB_GETCURSEL,0,0));
    return index >= 0 && index < static_cast<int>(state.rows.size()) ? &state.rows[static_cast<std::size_t>(index)]
                                                                       : nullptr;
}

void refresh_buttons(ListState &state) {
    InvalidateRect(state.window,nullptr,FALSE);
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
            return std::unexpected(mod->name
                + L" 은(는) 지금 모드매니저와 판이 맞지 않습니다. 모드매니저를 먼저 업데이트해 주십시오.");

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
        MessageBoxW(state.window,
            L"이 판은 지금 모드매니저와 맞지 않거나, 함께 올려야 할 모드가 릴리스에 없습니다.\n모드매니저를 먼저 업데이트해 주십시오.",
                    L"모드 매니저", MB_OK | MB_ICONWARNING);
        return;
    }

    std::wstring text = L"다음 모드를 업데이트합니다.\n\n";
    for (const auto &offer : plan)
        text += L"• " + offer.mod.name + L" " + version_text(offer.installed) + L" → "
        + version_text(offer.mod.version) + L"\n";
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

const vault::Row *chosen_save(const ListState &s) {
    if (!s.page)
        return nullptr;
    auto i = SendMessageW(s.saves, LB_GETCURSEL, 0, 0);
    return i == LB_ERR ? nullptr : &s.files.rows[i];
}

std::wstring slot_label(vault::Slot slot) {
    return std::format(L"{} {} {:02}", slot.pk ? L"확장판" : L"원판", slot.automatic ? L"자동" : L"수동", slot.number);
}

void select_save(ListState &s) {
    auto row = chosen_save(s);
    EnableWindow(s.transfer, row != nullptr);
    ShowWindow(s.slot, s.page == 3 && row ? SW_SHOW : SW_HIDE);
    if (s.page == 3 && row) {
        SendMessageW(s.slot, CB_RESETCONTENT, 0, 0);
        auto slot = row->slot;
        for (slot.number = 1; slot.number <= slot.maximum(); ++slot.number)
            SendMessageW(s.slot, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(slot_label(slot).c_str()));
        SendMessageW(s.slot, CB_SETCURSEL, row->slot.number - 1, 0);
    }

    InvalidateRect(s.window, nullptr, FALSE);
}

void switch_page(ListState &s, int page) {
    s.page = page;
    s.cloud = vault::usage(s.paths.saves);
    for (HWND control : {s.list, s.install, s.update, s.remove, s.status})
        ShowWindow(control, page ? SW_HIDE : SW_SHOW);
    for (int id : {id_manual, id_auto, id_archive, id_rows, id_transfer})
        ShowWindow(GetDlgItem(s.window, id), page ? SW_SHOW : SW_HIDE);
    SetWindowTextW(s.manage, page == 0 ? L"저장 자료 관리" : page == 3 ? L"수동 저장 보기" : L"보관함 열기");

    if (page) {
        SetWindowTextW(s.transfer, page == 3 ? L"선택한 칸에 복원" : L"보관함으로 이동");
        SendMessageW(s.saves, LB_RESETCONTENT, 0, 0);
        s.files = vault::list(s.paths, page == 3);
        if (page != 3)
            std::erase_if(s.files.rows, [page](const vault::Row &row) { return row.slot.automatic != (page == 2); });
        for (auto &row : s.files.rows)
            SendMessageW(s.saves, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(row.officer.c_str()));
        SendMessageW(s.saves, LB_SETCURSEL, 0, 0);
    }

    select_save(s);
    RedrawWindow(s.window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

void transfer_save(ListState &s) {
    const auto *row = chosen_save(s);
    if (!row)
        return;

    const bool restoring = s.page == 3;
    auto target = row->slot;
    std::string digest;
    std::wstring prompt = row->officer + L"  ·  " + row->scenario + L"  ·  " + row->date + L"\n\n";

    if (restoring) {
        target.number = 1 + static_cast<int>(SendMessageW(s.slot, CB_GETCURSEL, 0, 0));
        if (!target.number)
            return;

        auto current = vault::target_digest(s.paths, target);
        if (!current) {
            MessageBoxW(s.window, current.error().c_str(), L"저장 복원", MB_ICONWARNING);
            return;
        }

        digest = *current;
        if (!digest.empty())
            prompt += L"이 칸의 기존 자료를 먼저 보관한 뒤 교체합니다.\n";
        prompt += slot_label(target) + L"번에 복원할까요? 보관본은 유지됩니다.";
    } else {
        prompt += slot_label(target) + L"번의 원본과 부가 파일을 압축해 아래에 보관합니다.\n"
            + s.paths.archive.wstring() +
                  L"\n\n검증이 끝나면 게임 저장 폴더에서 해당 파일을 제거합니다.\n스팀 동기화 시 클라우드에서도 삭제될 수 "
                  L"있습니다. 이동할까요?";
    }

    if (MessageBoxW(s.window, prompt.c_str(), L"저장 자료 관리", MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION) != IDYES)
        return;

    if (is_game_running({})) {
        MessageBoxW(s.window, L"게임을 종료한 뒤 다시 시도하세요.", L"저장 자료 관리", MB_ICONWARNING);
        return;
    }

    auto result = restoring ? vault::restore(s.paths, *row, target.number, digest) : vault::store(s.paths, *row);
    switch_page(s, s.page);
    if (!result)
        MessageBoxW(s.window, result.error().c_str(), L"저장 자료 관리", MB_ICONWARNING);
    else if (restoring)
        MessageBoxW(s.window, (slot_label(target) + L"번에 복원했습니다.").c_str(), L"저장 자료 관리", MB_OK);
}

constexpr COLORREF ink = RGB(246, 246, 248), soft = RGB(202, 202, 209), lime = RGB(184, 237, 108),
    gold = RGB(255, 220, 85),
                   mint = RGB(83, 212, 197), panel = RGB(62, 62, 65), dark = RGB(37, 37, 40), bar = RGB(41, 41, 44),
                   edge = RGB(24, 24, 26);

void box(HDC dc, int x, int y, int w, int h, COLORREF color) {
    RECT rect{x, y, x + w, y + h};
    SetDCBrushColor(dc, color);
    FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

void caption(HDC dc, int x, int y, int w, int h, const std::wstring &value, COLORREF color = ink, int size = 14,
             bool bold = false, bool center = false) {
    RECT rect{x, y, x + w, y + h};
    HFONT font = CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"맑은 고딕");
    auto previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextW(dc, value.c_str(), -1, &rect,
              DT_NOPREFIX | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | (center ? DT_CENTER : DT_LEFT));
    SelectObject(dc, previous);
    DeleteObject(font);
}

void draw_control(const ListState &s, const DRAWITEMSTRUCT &d) {
    HDC dc = d.hDC;
    int y = d.rcItem.top, w = d.rcItem.right - d.rcItem.left, h = d.rcItem.bottom - y;
    if (d.CtlType == ODT_BUTTON) {
        auto id = d.CtlID;
        bool disabled = d.itemState & ODS_DISABLED;
        bool active = !disabled && ((id == id_mods && !s.page) || (id == id_saves && s.page) || id == id_transfer);
        bool tab = s.page && id == static_cast<UINT>(id_manual + s.page - 1);
        wchar_t value[128]{};
        GetWindowTextW(d.hwndItem, value, 128);
        box(dc, 0, 0, w, h, edge);
        box(dc, 1, 1, w - 2, h - 2,
            d.itemState & ODS_SELECTED ? RGB(85, 95, 99)
            : active                   ? lime
            : tab                      ? RGB(38, 79, 79)
            : disabled                 ? RGB(51, 51, 54)
                                       : RGB(66, 66, 69));
        caption(dc, 0, 0, w, h, value,
                disabled ? RGB(159, 159, 163)
                : active ? edge
                : tab    ? mint
                         : ink,
                id == id_close ? 20 : 14, true, true);
        if (d.itemState & ODS_FOCUS)
            DrawFocusRect(dc, &d.rcItem);

        return;
    }

    if (d.itemID == UINT(-1))
        return;

    bool highlight = d.itemState & ODS_SELECTED;
    box(dc, 0, y, w, h, highlight ? RGB(65, 79, 90) : d.itemID % 2 ? RGB(56, 56, 59) : panel);
    if (highlight) {
        SetDCBrushColor(dc, RGB(122, 204, 255));
        FrameRect(dc, &d.rcItem, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
    }

    if (d.CtlID == id_rows) {
        auto &r = s.files.rows[d.itemID];
        caption(dc, 10, y, 90, h, slot_label(r.slot), RGB(150, 212, 255), 12);
        caption(dc, 106, y, 111, h, r.officer, ink, 15, true);
        caption(dc, 222, y, 150, h, r.scenario);
        caption(dc, 379, y, 130, h, r.date, soft, 13);
        caption(dc, 514, y, w - 516, h, std::format(L"{} KB", (r.bytes + 1023) / 1024), soft, 13);
    } else {
        auto &r = s.rows[d.itemID];
        caption(dc, 20, y, 205, h, r.mod.name, ink, 15, highlight);
        caption(dc, 232, y, 138, h, r.installed ? version_text(r.installed->version) : L"—");
        caption(dc, 380, y, 105, h, version_text(r.mod.version));

        bool update = r.installed && wants_update(r.mod, *r.installed);
        caption(dc, 495, y, w - 496, h,
                !r.installed ? L"미설치"
                : update     ? L"업데이트"
                             : L"✓  최신",
                !r.installed ? soft
                : update     ? gold
                             : mint);
    }
}

void paint_manager(const ListState &s, HDC dc) {
    bool saves = s.page != 0;
    box(dc, 0, 0, 982, 620, RGB(29, 29, 31));
    box(dc, 0, 0, 982, 51, bar);
    auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(s.window, GCLP_HICON));
    DrawIconEx(dc, 16, 9, icon, 32, 32, 0, nullptr, DI_NORMAL);
    caption(dc, 57, 0, 150, 50, L"모드 매니저", ink, 19, true);
    box(dc, 0, 572, 982, 48, dark);

    auto node = [&](int x, int y, int w, int h, COLORREF color, const wchar_t *symbol, const wchar_t *category,
                    const std::wstring &title) {
        box(dc, x + 3, y + 4, w, h, RGB(15, 15, 16));
        box(dc, x, y, w, h, RGB(93, 93, 96));
        box(dc, x + 1, y + 1, w - 2, h - 2, panel);
        box(dc, x + 1, y + 1, w - 2, 3, color);
        box(dc, x + 1, y + 4, w - 2, 55, RGB(53, 53, 56));
        box(dc, x + 1, y + 59, w - 2, 1, edge);
        caption(dc, x + 8, y + 3, 42, 52, symbol, color, 29, true, true);
        caption(dc, x + 58, y + 6, w - 66, 18, category, soft, 13);
        caption(dc, x + 58, y + 22, w - 66, 27, title, ink, 19, true);
    };

    node(16, 71, 620, 484, saves ? mint : gold, L"≡", L"조회", saves ? L"저장 목록" : L"모드 목록");
    if (!saves)
        caption(dc, 450, 77, 165, 47, std::format(L"전체 모드    {}개", s.rows.size()), soft, 14, false, true);
    box(dc, 17, 130, 618, 35, bar);
    caption(dc, 30, 130, 200, 35, saves ? L"저장 칸      /     무장" : L"이름", soft, 13);
    caption(dc, 239, 130, 145, 35, saves ? L"시나리오" : L"설치된 판", soft, 13);
    caption(dc, 396, 130, 110, 35, saves ? L"저장 날짜" : L"최신 판", soft, 13);
    caption(dc, saves ? 531 : 512, 130, 94, 35, saves ? L"동기화 크기" : L"상태", soft, 13);

    auto field = [&](int y, const wchar_t *label, const std::wstring &v) {
        caption(dc, 671, y, 98, 28, label, soft);
        box(dc, 772, y, 176, 28, dark);
        caption(dc, 782, y, 161, 28, v);
    };

    auto mod = selected(s);
    auto file = chosen_save(s);
    node(654, 71, 311, 236, lime, saves ? L"▣" : L"ϟ", saves ? L"선택한 저장" : L"선택한 모드",
         saves ? (file ? file->officer : L"저장 선택") : (mod ? mod->mod.name : L"모드 선택"));
    if (saves) {
        if (file) {
            field(145, L"시나리오", file->scenario);
            if (s.page == 3)
                caption(dc, 671, 181, 99, 28, L"복원할 칸", soft);
            else
                field(181, L"저장 종류", slot_label(file->slot));
            caption(dc, 671, 211, 280, 33, std::format(L"원본 1개  ·  부가 파일 {}개", file->companions), soft);
        }

        auto info = s.files.error.empty() ? std::format(L"{}개   ·   읽기 실패 {}개    |    보관함   {}",
                                                        s.files.rows.size(), s.files.skipped, s.paths.archive.wstring())
                                          : s.files.error;
        caption(dc, 20, 572, 942, 48, info, s.files.skipped || !s.files.error.empty() ? gold : soft, 13);
    } else if (mod) {
        field(145, L"설치된 판", mod->installed ? version_text(mod->installed->version) : L"미설치");
        field(181, L"최신 판", version_text(mod->mod.version));
        caption(dc, 671, 211, 280, 33, mod->mod.summary, soft, 13);
    }

    node(654, 323, 311, 232, RGB(207, 143, 255), L"☷", L"저장 공간", L"스팀 클라우드");
    int percent = s.cloud.readable ? s.cloud.percent() : 0;
    auto color = percent >= 100 ? RGB(255, 140, 125) : percent >= 90 ? gold : mint;
    caption(dc, 671, 392, 280, 24, s.cloud.label(), ink, 13);
    caption(dc, 671, 416, 280, 21, L"로컬 예상 사용량  ·  설정 파일 제외", soft, 12);
    box(dc, 671, 443, 277, 11, dark);

    if (s.cloud.readable) {
        box(dc, 671, 443, 277 * std::min(100, percent) / 100, 11, color);
        caption(dc, 671, 458, 279, 35,
                std::format(L"{}% 사용   ·   {}", percent,
                            percent >= 100  ? L"한도 도달 또는 초과"
                            : percent >= 90 ? L"남은 공간이 적습니다"
                                            : L"여유 있음"),
                color, 14, true);
    }
}

LRESULT CALLBACK list_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    auto &state = *list_state;
    switch (message) {
    case WM_ERASEBKGND:
        return TRUE;
    case WM_LBUTTONDOWN:
        if (HIWORD(lparam) < 51)
            SendMessageW(window, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        return 0;
    case WM_MEASUREITEM:
        reinterpret_cast<MEASUREITEMSTRUCT *>(lparam)->itemHeight = 46;
        return TRUE;
    case WM_DRAWITEM:
        draw_control(state, *reinterpret_cast<DRAWITEMSTRUCT *>(lparam));
        return TRUE;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORLISTBOX: {
        auto dc = reinterpret_cast<HDC>(wparam);
        SetTextColor(dc, ink);
        SetBkColor(dc, dark);
        SetDCBrushColor(dc, dark);

        return reinterpret_cast<LRESULT>(GetStockObject(DC_BRUSH));
    }

    case WM_PAINT: {
        PAINTSTRUCT ps{};
        auto dc = BeginPaint(window, &ps);
        auto buffer = CreateCompatibleDC(dc);
        auto bitmap = CreateCompatibleBitmap(dc, 982, 620);
        auto old = SelectObject(buffer, bitmap);
        paint_manager(state, buffer);
        BitBlt(dc, 0, 0, 982, 620, buffer, 0, 0, SRCCOPY);
        SelectObject(buffer, old);
        DeleteObject(bitmap);
        DeleteDC(buffer);
        EndPaint(window, &ps);

        return 0;
    }

    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case id_minimize:
            ShowWindow(window, SW_MINIMIZE);
            return 0;
        case id_mods:
            switch_page(state, 0);
            return 0;
        case id_saves:
        case id_manual:
            switch_page(state, 1);
            return 0;
        case id_auto:
            switch_page(state, 2);
            return 0;
        case id_archive:
            switch_page(state, 3);
            return 0;
        case id_manage:
            switch_page(state, state.page == 1 || state.page == 2 ? 3 : 1);
            return 0;
        case id_refresh:
            if (!state.page && !state.busy && !auto_update_running() && state.loaded) {
                fill_rows(state);
                refresh_buttons(state);
            }

            switch_page(state, state.page);
            return 0;

        case id_transfer:
            transfer_save(state);
            return 0;
        case id_list:
            if (HIWORD(wparam) == LBN_SELCHANGE)
                refresh_buttons(state);
            return 0;
        case id_rows:
            if (HIWORD(wparam) == LBN_SELCHANGE)
                select_save(state);
            return 0;
        case id_install:
        case id_update:
        case id_remove:
            if (is_game_running(state.game)) {
                MessageBoxW(window, L"게임이 실행 중입니다. 게임을 끈 뒤에 다시 해 주십시오.", L"모드 매니저",
                            MB_OK | MB_ICONWARNING);
                return 0;
            }

            LOWORD(wparam) == id_install  ? on_install(state)
            : LOWORD(wparam) == id_update ? on_update(state)
                                          : on_remove(state);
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

    case loaded_message:
        state.loaded = true;
        fill_rows(state);
        set_status(state, !state.manifest         ? L"릴리스를 읽지 못했습니다. 인터넷 연결을 확인해 주십시오."
                          : auto_update_running() ? L"자동 업데이트 중입니다. 끝나면 목록이 바뀝니다."
                                                  : L"릴리스 " + state.release.tag
                                                  + L" 기준입니다. 모드를 고르십시오.");
        refresh_buttons(state);
        return 0;

    case auto_done_message:
        if (!state.loaded)
            return 0;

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
        window_class.hIcon = static_cast<HICON>(
            LoadImageW(window_class.hInstance, MAKEINTRESOURCEW(IDI_MOD_MANAGER), IMAGE_ICON, 32, 32, LR_SHARED));
        window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        window_class.lpszClassName = list_class;

        return RegisterClassExW(&window_class) != 0;
    }();
    if (!registered)
        return;

    list_state = std::make_shared<ListState>();
    auto &state = *list_state;
    state.game = game_folder();
    constexpr int width = 982, height = 620;
    RECT owner_rect{};
    GetWindowRect(owner, &owner_rect);

    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &monitor);
    auto work = monitor.rcWork;
    auto left = std::max(work.left, std::min(work.right - width, (owner_rect.left + owner_rect.right - width) / 2));
    auto top = std::max(work.top, std::min(work.bottom - height, (owner_rect.top + owner_rect.bottom - height) / 2));
    state.window =
        CreateWindowExW(0, list_class, L"모드 매니저", WS_POPUP | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN,
                                   left, top, width, height, owner, nullptr, self_module(), nullptr);
    if (!state.window)
        return;

    auto add_button = [&](const wchar_t *label, int x, int y, int w, int id) {
        return add(state.window, L"BUTTON", label, BS_OWNERDRAW | WS_TABSTOP, x, y, w, 31, id);
    };

    add_button(L"모드 관리", 212, 10, 108, id_mods);
    add_button(L"저장 자료", 325, 10, 108, id_saves);
    add_button(L"새로 고침", 438, 10, 102, id_refresh);
    add_button(L"버그 신고", 674, 10, 96, id_report);
    set_history_button(add_button(L"신고 내역", 775, 10, 115, id_history));
    add_button(L"─", 897, 10, 34, id_minimize);
    add_button(L"×", 935, 10, 34, id_close);
    add_button(L"수동 저장", 300, 87, 101, id_manual);
    add_button(L"자동 저장", 406, 87, 101, id_auto);
    add_button(L"보관함", 512, 87, 108, id_archive);

    auto list_style = LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_TABSTOP;
    state.list = add(state.window, L"LISTBOX", L"", list_style, 17, 165, 618, 388, id_list);
    state.saves = add(state.window, L"LISTBOX", L"", list_style, 17, 165, 618, 388, id_rows);
    state.status = add(state.window, L"STATIC", L"릴리스를 읽는 중…", SS_LEFT, 20, 581, 940, 36, id_status);
    state.install = add_button(L"설치", 670, 252, 84, id_install);
    state.update = add_button(L"업데이트", 759, 252, 100, id_update);
    state.remove = add_button(L"제거", 864, 252, 84, id_remove);
    state.transfer = add_button(L"보관함으로 이동", 670, 252, 278, id_transfer);
    state.slot =
        add(state.window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 772, 184, 176, 245, id_slot);
    state.manage = add_button(L"저장 자료 관리", 670, 502, 278, id_manage);
    switch_page(state, 0);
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
