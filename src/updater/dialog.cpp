#include "updater.h"

#include <windows.h>
#include <commctrl.h>

#include <atomic>
#include <mutex>
#include <thread>

// Plain Win32 windows on the updater's own thread, above the launcher. The game's UI pieces do not
// exist in the launcher, so these are ours.
namespace s8::updater {
namespace {

constexpr wchar_t ask_class[] = L"S8UpdaterAsk";
constexpr wchar_t progress_class[] = L"S8UpdaterProgress";
constexpr int button_download = 101, button_skip = 102, button_later = 103, button_cancel = 104;

HFONT ui_font() {
    static HFONT font = [] {
        NONCLIENTMETRICSW metrics{sizeof(metrics)};
        SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
        return CreateFontIndirectW(&metrics.lfMessageFont);
    }();
    return font;
}

HWND add(HWND parent, const wchar_t *kind, const std::wstring &text, DWORD style, int x, int y, int w, int h,
    int id = 0) {
    HWND control = CreateWindowExW(0, kind, text.c_str(), WS_CHILD | WS_VISIBLE | style, x, y, w, h, parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                   GetModuleHandleW(nullptr), nullptr);
    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(ui_font()), TRUE);
    return control;
}

void center(HWND window, int width, int height) {
    RECT area{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
    SetWindowPos(window, HWND_TOPMOST, area.left + (area.right - area.left - width) / 2,
                 area.top + (area.bottom - area.top - height) / 2, width, height, SWP_SHOWWINDOW);
}

void register_class(const wchar_t *name, WNDPROC procedure) {
    WNDCLASSEXW window_class{sizeof(window_class)};
    window_class.lpfnWndProc = procedure;
    window_class.hInstance = GetModuleHandleW(nullptr);
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    window_class.lpszClassName = name;
    RegisterClassExW(&window_class);
}

Choice ask_choice = Choice::Later;

LRESULT CALLBACK ask_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_COMMAND) {
        switch (LOWORD(wparam)) {
        case button_download: ask_choice = Choice::Download; break;
        case button_skip: ask_choice = Choice::Skip; break;
        default: ask_choice = Choice::Later; break;
        }

        DestroyWindow(window);
        return 0;
    }

    if (message == WM_CLOSE) {
        ask_choice = Choice::Later;
        DestroyWindow(window);
        return 0;
    }

    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wparam, lparam);
}

std::wstring offer_text(const std::vector<Offer> &offers) {
    std::wstring text = L"삼국지8 리메이크 모드 새 판이 있습니다.\r\n\r\n";
    std::uint64_t total = 0;

    for (const auto &offer : offers) {
        total += offer.mod.size;
        const auto from = to_string(offer.installed), to = to_string(offer.mod.version);
        text += L"• " + offer.mod.name + L"  " + std::wstring(from.begin(), from.end()) + L" → " +
                std::wstring(to.begin(), to.end());
        if (!offer.mod.summary.empty())
            text += L"  (" + offer.mod.summary + L")";
        text += L"\r\n";
    }

    text += L"\r\n받을 크기: " + std::to_wstring((total + (1 << 20) - 1) >> 20) + L"MB";
    text += L"\r\n받은 뒤 게임을 시작하면 새 판으로 실행됩니다.";
    return text;
}

} // namespace

Choice ask(const std::vector<Offer> &offers) {
    register_class(ask_class, ask_procedure);
    const int lines = static_cast<int>(offers.size());
    const int width = 520, height = 230 + lines * 20;
    HWND window = CreateWindowExW(WS_EX_TOPMOST | WS_EX_DLGMODALFRAME, ask_class, L"모드매니저 업데이트",
                                  WS_CAPTION | WS_SYSMENU, 0, 0, width, height, nullptr, nullptr,
                                  GetModuleHandleW(nullptr), nullptr);
    if (!window)
        return Choice::Later;

    add(window, L"STATIC", offer_text(offers), SS_LEFT, 16, 14, width - 40, height - 110);
    add(window, L"BUTTON", L"받기", BS_DEFPUSHBUTTON, width - 360, height - 86, 100, 30, button_download);
    add(window, L"BUTTON", L"이번 판 건너뛰기", BS_PUSHBUTTON, width - 252, height - 86, 120, 30, button_skip);
    add(window, L"BUTTON", L"나중에", BS_PUSHBUTTON, width - 124, height - 86, 100, 30, button_later);
    center(window, width, height);
    SetForegroundWindow(window);
    ask_choice = Choice::Later;

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(window, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    return ask_choice;
}

struct ProgressWindow::Impl {
    std::thread thread;
    std::mutex lock;
    HWND window = nullptr, label = nullptr, bar = nullptr, button = nullptr;
    std::atomic<bool> ready = false, cancel = false;
};

namespace {
std::atomic<bool> *progress_cancel = nullptr;

constexpr UINT close_message = WM_APP + 1;
std::atomic<bool> progress_finished = false;

LRESULT CALLBACK progress_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == close_message) {
        DestroyWindow(window);
        return 0;
    }

    if ((message == WM_COMMAND && LOWORD(wparam) == button_cancel) || message == WM_CLOSE) {
        if (progress_finished)
            DestroyWindow(window); // after finish() the button only closes
        else if (progress_cancel)
            progress_cancel->store(true);
        return 0;
    }

    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wparam, lparam);
}
} // namespace

ProgressWindow::ProgressWindow() : impl_(std::make_unique<Impl>()) {
    progress_cancel = &impl_->cancel;
    progress_finished = false;
    impl_->thread = std::thread([impl = impl_.get()] {
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_PROGRESS_CLASS};
        InitCommonControlsEx(&controls);
        register_class(progress_class, progress_procedure);
        const int width = 460, height = 170;
        impl->window = CreateWindowExW(WS_EX_TOPMOST | WS_EX_DLGMODALFRAME, progress_class, L"모드매니저 업데이트",
                                       WS_CAPTION | WS_SYSMENU, 0, 0, width, height, nullptr, nullptr,
                                       GetModuleHandleW(nullptr), nullptr);
        impl->label = add(impl->window, L"STATIC", L"준비 중…", SS_LEFT, 16, 14, width - 40, 40);
        impl->bar = add(impl->window, PROGRESS_CLASSW, L"", 0, 16, 58, width - 48, 20);
        impl->button =
            add(impl->window, L"BUTTON", L"그만두기", BS_PUSHBUTTON, width - 132, 88, 100, 28, button_cancel);
        center(impl->window, width, height);
        impl->ready = true;

        MSG message;
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    });
    while (!impl_->ready)
        Sleep(10);
}

// After finish() the window stays until the player closes it; otherwise it closes at once.
ProgressWindow::~ProgressWindow() {
    if (impl_->window && !progress_finished)
        PostMessageW(impl_->window, close_message, 0, 0);
    if (impl_->thread.joinable())
        impl_->thread.join();
    progress_cancel = nullptr;
}

void ProgressWindow::set(const std::wstring &text, int percent) {
    SetWindowTextW(impl_->label, text.c_str());
    SendMessageW(impl_->bar, PBM_SETPOS, static_cast<WPARAM>(std::clamp(percent, 0, 100)), 0);
}

bool ProgressWindow::cancelled() const { return impl_->cancel; }

void ProgressWindow::finish(const std::wstring &message) {
    set(message, 100);
    SetWindowTextW(impl_->button, L"닫기");
    EnableWindow(impl_->button, TRUE);
    progress_finished = true;
}

} // namespace s8::updater
