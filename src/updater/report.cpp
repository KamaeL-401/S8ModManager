#include "updater.h"

#include <nlohmann/json.hpp>

#include <winevt.h>

#include <fstream>
#include <regex>
#include <thread>

#pragma comment(lib, "wevtapi.lib")

namespace s8::updater {
namespace {

namespace fs = std::filesystem;
using json = nlohmann::json;

// The relay in tools/bug-report-worker (README.md). A placeholder here makes the window say
// the report server is not ready instead of sending anywhere.
constexpr wchar_t report_url[] = L"https://s8-bug-report.s8modmanager.workers.dev/report";
constexpr std::size_t log_tail_bytes = 24000; // the relay keeps at most this much of each log
constexpr int min_text = 5;

constexpr wchar_t report_class[] = L"S8BugReport";
constexpr int id_text = 401, id_preview = 402, id_send = 403, id_cancel = 404;
constexpr UINT sent_message = WM_APP + 21;

std::wstring from_utf8(std::string_view text) {
    const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), size);
    return wide;
}

std::string to_utf8(std::wstring_view text) {
    const int size =
        WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    std::string narrow(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), narrow.data(), size, nullptr, nullptr);
    return narrow;
}

// The last part of a log, cut on a whole UTF-8 character.
std::wstring log_tail(const fs::path &file, std::size_t limit = log_tail_bytes) {
    std::ifstream in(file, std::ios::binary);
    if (!in)
        return {};
    in.seekg(0, std::ios::end);
    const auto size = static_cast<std::size_t>(in.tellg());
    const auto start = size > limit ? size - limit : 0;
    in.seekg(static_cast<std::streamoff>(start));
    std::string bytes(size - start, '\0');
    in.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    std::size_t skip = 0;
    while (skip < bytes.size() && (static_cast<unsigned char>(bytes[skip]) & 0xC0) == 0x80)
        ++skip;
    return from_utf8(std::string_view(bytes).substr(skip));
}

// Player names show up in paths (C:\Users\<name>\OneDrive\...); they never leave the machine.
// The game folder may sit under a folder named after the player (D:\홍길동\SAN8R), outside C:\Users.
void mask_game_folder(std::wstring &text) {
    auto folder = game_folder().wstring();
    while (!folder.empty() && (folder.back() == L'\\' || folder.back() == L'/'))
        folder.pop_back();
    if (folder.size() < 4)
        return;
    const auto lower = [](std::wstring value) {
        CharLowerBuffW(value.data(), static_cast<DWORD>(value.size()));
        return value;
    };
    const auto needle = lower(folder);
    auto haystack = lower(text);
    for (std::size_t at = haystack.find(needle); at != std::wstring::npos; at = haystack.find(needle, at + 1)) {
        text.replace(at, folder.size(), L"<게임 폴더>");
        haystack.replace(at, folder.size(), L"<게임 폴더>");
    }
}

std::wstring mask(std::wstring text) {
    mask_game_folder(text);
    static const std::wregex users(LR"(([A-Za-z]:\\Users\\)[^\\\r\n]+)", std::regex::icase);
    text = std::regex_replace(text, users, L"$1<사용자>");
    wchar_t name[256]{};
    if (GetEnvironmentVariableW(L"USERNAME", name, 256) && wcslen(name) >= 3)
        for (std::size_t at; (at = text.find(name)) != std::wstring::npos;)
            text.replace(at, wcslen(name), L"<사용자>");
    return text;
}

std::wstring with_crlf(const std::wstring &text) {
    std::wstring out;
    for (wchar_t c : text) {
        if (c == L'\r')
            continue;
        if (c == L'\n')
            out += L'\r';
        out += c;
    }
    return out;
}

// Windows' own record of the game ending badly (1000 crash, 1002 "not responding"), from the
// last three days: it also covers a crash before the manager loaded and a kill after a hang.
constexpr int max_windows_events = 5;
constexpr std::size_t windows_event_chars = 360;
constexpr std::size_t windows_events_reserve = 3000; // bytes taken from mod_manager.log's tail for these

std::wstring windows_events() {
    const EVT_HANDLE query = EvtQuery(nullptr, L"Application",
                                      L"*[System[(EventID=1000 or EventID=1002) and "
                                      L"TimeCreated[timediff(@SystemTime) <= 259200000]]]",
                                      EvtQueryChannelPath | EvtQueryReverseDirection);
    if (!query)
        return {};
    std::wstring text;
    int found = 0;
    EVT_HANDLE events[16]{};
    DWORD returned = 0;
    while (found < max_windows_events && EvtNext(query, 16, events, 0, 0, &returned)) {
        for (DWORD index = 0; index < returned; ++index) {
            DWORD used = 0;
            std::wstring message(4096, L'\0');
            const bool formatted = EvtFormatMessage(nullptr, events[index], 0, 0, nullptr, EvtFormatMessageEvent,
                                                    static_cast<DWORD>(message.size()), message.data(), &used);
            EvtClose(events[index]);
            if (!formatted || found >= max_windows_events)
                continue;
            message.resize(used ? used - 1 : 0);
            if (message.find(L"SAN8RPK") == std::wstring::npos)
                continue;
            std::replace(message.begin(), message.end(), L'\r', L' ');
            std::replace(message.begin(), message.end(), L'\n', L' ');
            text += message.substr(0, windows_event_chars) + L"\n";
            ++found;
        }
    }
    EvtClose(query);
    return text.empty() ? text : L"----- 윈도우 오류 기록(최근 3일, 최신순) -----\n" + text + L"-----\n";
}

// 같은 사람이 보낸 신고끼리 묶으려고 스팀 번호를 해시해 붙인다. 원래 번호는 보내지 않는다.
// 스팀이 기록한 로그인 계정(레지스트리 ActiveUser)을 읽어 64비트 번호로 바꾼 뒤 소금을 섞어 SHA-256 앞 16자만 쓴다.
std::string reporter_tag() {
    DWORD account = 0, size = sizeof(account);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam\\ActiveProcess", L"ActiveUser", RRF_RT_REG_DWORD,
                     nullptr, &account, &size) != ERROR_SUCCESS || account == 0)
        return {};
    const auto steam_id = 76561197960265728ull + account;
    const auto hash = sha256_text("s8modmanager-bug-report:" + std::to_string(steam_id));
    return hash.substr(0, 16);
}

struct Report {
    HWND window = nullptr, owner = nullptr, text = nullptr, send = nullptr;
    std::string manager, reporter;
    std::vector<std::string> mods;
    std::vector<std::pair<std::string, std::wstring>> logs; // name -> masked text
    bool busy = false;
};
Report *report = nullptr;

void read_report(Report &state, const fs::path &game) {
    state.reporter = reporter_tag();
    std::error_code error;
    for (const auto &entry : fs::directory_iterator(game / L"scripts" / L"mods", error)) {
        std::ifstream in(entry.path() / L"mod.json", std::ios::binary);
        const auto mod = json::parse(in, nullptr, false);
        if (!mod.is_object())
            continue;
        const auto id = mod.value("id", std::string{});
        const auto version = mod.value("version", std::string{});
        if (id == "s8.manager")
            state.manager = version;
        else if (!id.empty())
            state.mods.push_back(id + " " + version);
    }
    const std::pair<const char *, fs::path> files[] = {{"mod_manager.log", game / L"scripts" / L"mod_manager.log"},
                                                       {"update.log", game / L"scripts" / L"update" / L"update.log"}};
    // The relay keeps the start of each log, so Windows' record goes first and the tail shrinks for it.
    const auto events = windows_events();
    for (const auto &[name, file] : files) {
        const bool first = &file == &files[0].second;
        auto text = log_tail(file, first && !events.empty() ? log_tail_bytes - windows_events_reserve : log_tail_bytes);
        if (first)
            text = events + text;
        if (!text.empty())
            state.logs.emplace_back(name, mask(std::move(text)));
    }
}

std::wstring preview(const Report &state) {
    std::wstring text = L"모드매니저: " + from_utf8(state.manager.empty() ? "모름" : state.manager) +
        L"\n신고자 구분 값: " + from_utf8(state.reporter.empty() ? "없음" : state.reporter) + L"\n설치된 모드: ";
    for (const auto &mod : state.mods)
        text += from_utf8(mod) + L", ";
    for (const auto &[name, log] : state.logs)
        text += L"\n\n===== " + from_utf8(name) + L" =====\n" + log;
    return with_crlf(text);
}

std::wstring sent_text(const HttpReply &reply) {
    const auto body = json::parse(reply.body, nullptr, false);
    if (reply.status == 200 && body.is_object())
        return L"보냈습니다. 고맙습니다.\n\n이슈 번호: #" + std::to_wstring(body.value("number", 0)) + L"\n" +
               from_utf8(body.value("url", std::string{}));
    const auto error = body.is_object() ? body.value("error", std::string{}) : std::string{};
    return L"보내지 못했습니다(" + std::to_wstring(reply.status) + L").\n" + from_utf8(error);
}

void on_send(Report &state) {
    const int length = GetWindowTextLengthW(state.text);
    std::wstring text(length, L'\0');
    GetWindowTextW(state.text, text.data(), length + 1);
    if (length < min_text) {
        MessageBoxW(state.window, L"무슨 일이 있었는지 조금 더 적어 주십시오.", L"버그 신고", MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (std::wstring_view(report_url).find(L"REPLACE") != std::wstring_view::npos) {
        MessageBoxW(state.window, L"아직 신고 서버가 준비되지 않았습니다. 카페 쪽지로 보내 주십시오.", L"버그 신고",
                    MB_OK | MB_ICONWARNING);
        return;
    }
    json body{{"text", to_utf8(mask(text))}, {"manager", state.manager}, {"reporter", state.reporter}, {"mods", state.mods}, {"logs", json::array()}};
    for (const auto &[name, log] : state.logs)
        body["logs"].push_back({{"name", name}, {"text", to_utf8(log)}});
    state.busy = true;
    EnableWindow(state.send, FALSE);
    SetWindowTextW(state.send, L"보내는 중…");
    std::thread([window = state.window, payload = body.dump()] {
        const auto reply = http_post_json(report_url, payload);
        auto *message = new std::wstring(reply ? sent_text(*reply) : L"보내지 못했습니다.\n" + reply.error());
        log(L"버그 신고: " + *message);
        PostMessageW(window, sent_message, reply && reply->status == 200, reinterpret_cast<LPARAM>(message));
    }).detach();
}

LRESULT CALLBACK report_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (!report)
        return DefWindowProcW(window, message, wparam, lparam);
    auto &state = *report;
    switch (message) {
    case WM_COMMAND:
        if (LOWORD(wparam) == id_send && !state.busy)
            on_send(state);
        else if (LOWORD(wparam) == id_cancel && !state.busy)
            DestroyWindow(window);
        return 0;
    case sent_message: {
        std::unique_ptr<std::wstring> text(reinterpret_cast<std::wstring *>(lparam));
        state.busy = false;
        MessageBoxW(window, text->c_str(), L"버그 신고", MB_OK | (wparam ? MB_ICONINFORMATION : MB_ICONWARNING));
        if (wparam)
            DestroyWindow(window);
        else {
            EnableWindow(state.send, TRUE);
            SetWindowTextW(state.send, L"보내기");
        }
        return 0;
    }
    case WM_CLOSE:
        if (!state.busy)
            DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        EnableWindow(state.owner, TRUE);
        SetForegroundWindow(state.owner);
        delete report;
        report = nullptr;
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

HFONT message_font() {
    static HFONT font = [] {
        NONCLIENTMETRICSW metrics{sizeof(metrics)};
        SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
        return CreateFontIndirectW(&metrics.lfMessageFont);
    }();
    return font;
}

HMODULE this_module() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&this_module), &module);
    return module;
}

HWND control(HWND parent, const wchar_t *kind, const wchar_t *text, DWORD style, RECT box, int id = 0) {
    HWND made = CreateWindowExW(0, kind, text, WS_CHILD | WS_VISIBLE | style, box.left, box.top, box.right, box.bottom,
                                parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), this_module(), nullptr);
    SendMessageW(made, WM_SETFONT, reinterpret_cast<WPARAM>(message_font()), TRUE);
    return made;
}

} // namespace

void open_report(HWND owner) {
    if (report)
        return;
    static const bool registered = [] {
        WNDCLASSEXW window_class{sizeof(window_class)};
        window_class.lpfnWndProc = report_procedure;
        window_class.hInstance = this_module();
        window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        window_class.lpszClassName = report_class;
        return RegisterClassExW(&window_class) != 0;
    }();
    if (!registered)
        return;
    report = new Report;
    auto &state = *report;
    state.owner = owner;
    read_report(state, game_folder());

    constexpr int width = 640, height = 690;
    RECT owner_rect{};
    GetWindowRect(owner, &owner_rect);
    state.window = CreateWindowExW(WS_EX_DLGMODALFRAME, report_class, L"버그 신고", WS_CAPTION | WS_SYSMENU,
                                   owner_rect.left + (owner_rect.right - owner_rect.left - width) / 2,
                                   owner_rect.top + (owner_rect.bottom - owner_rect.top - height) / 2, width, height,
                                   owner, nullptr, this_module(), nullptr);
    if (!state.window) {
        delete report;
        report = nullptr;
        return;
    }
    constexpr int inner = width - 40;
    control(state.window, L"STATIC", L"무슨 일이 있었는지 적어 주십시오. 어느 화면에서 무엇을 눌렀는지 적어 주시면 찾기 쉽습니다.",
            SS_LEFT, {12, 12, inner, 20});
    control(state.window, L"STATIC", L"이름·연락처·카페나 스팀 계정 같은 개인정보는 적지 마십시오. 쓴 글은 그대로 공개됩니다.",
            SS_LEFT, {12, 32, inner, 20});
    state.text = control(state.window, L"EDIT", L"", ES_MULTILINE | ES_WANTRETURN | ES_AUTOVSCROLL | WS_VSCROLL | WS_BORDER | WS_TABSTOP,
                         {12, 56, inner, 110}, id_text);
    SendMessageW(state.text, EM_SETLIMITTEXT, 4000, 0);
    control(state.window, L"STATIC",
            L"아래 내용이 함께 보내집니다. 사용자 이름이 든 경로와 게임 폴더 경로는 가렸습니다.", SS_LEFT,
            {12, 176, inner, 20});
    control(state.window, L"EDIT", preview(state).c_str(),
            ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL | WS_HSCROLL | WS_BORDER, {12, 200, inner, 240},
            id_preview);
    // 개인정보 수집·이용과 국외 이전 고지. 「보내기」가 동의다.
    control(state.window, L"STATIC",
            L"「보내기」를 누르면 위의 글·모드 목록·로그·신고자 구분 값(스팀 번호를 되돌릴 수 없게 바꾼 값)을 버그를 고치는 데 쓰도록 보내는 데 동의하는 것입니다.\n"
            L"내용은 미국의 클라우드플레어 서버를 거쳐 깃허브(KamaeL-401/S8ModManager) 이슈로 누구나 볼 수 있게 "
            L"올라가며, 지울 때까지 남습니다.\n"
            L"보낼 때의 IP 주소는 너무 잦은 신고를 막는 데만 잠깐 쓰고 저장하지 않습니다.\n"
            L"지우고 싶으시면 이슈 번호와 함께 카페 쪽지로 알려 주십시오.",
            SS_LEFT, {12, 450, inner, 140});
    state.send = control(state.window, L"BUTTON", L"보내기", BS_DEFPUSHBUTTON | WS_TABSTOP, {width - 236, height - 80, 100, 30}, id_send);
    control(state.window, L"BUTTON", L"취소", BS_PUSHBUTTON | WS_TABSTOP, {width - 128, height - 80, 100, 30}, id_cancel);
    EnableWindow(owner, FALSE);
    ShowWindow(state.window, SW_SHOW);
    SetFocus(state.text);
}

} // namespace s8::updater
