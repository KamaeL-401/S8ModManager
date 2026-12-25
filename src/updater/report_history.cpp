#include "updater.h"
#include "resource.h"

#include <commctrl.h>
#include <shellapi.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <future>
#include <map>
#include <sstream>
#include <thread>

namespace s8::updater {
namespace {
using json = nlohmann::json;
constexpr wchar_t project[] = L"https://github.com/KamaeL-401/S8ModManager";
constexpr wchar_t issues[] = L"https://api.github.com/repos/KamaeL-401/S8ModManager/issues/";
constexpr wchar_t read_key[] = LR"(Software\S8ModManager\ReportHistory)";

struct Issue {
    int number, count, read;
    std::wstring title, text, state, date;
    std::string updated;

    int unread() const { return std::max(0, count - read); }
};

struct Replies {
    std::wstring text, release;
    std::wstring last_reply;
    int count = 0;
    std::string last_developer;
};

using Reports = std::vector<Issue>;
using Listing = std::expected<Reports, std::wstring>;
using Discussion = std::expected<Replies, std::wstring>;

std::wstring wide(std::string_view s) {
    return std::filesystem::path(std::u8string(s.begin(), s.end())).wstring();
}

std::wstring local_time(const std::string &utc) {
    SYSTEMTIME t{}, local{};
    if (sscanf_s(utc.c_str(), "%hu-%hu-%huT%hu:%hu:%huZ", &t.wYear, &t.wMonth, &t.wDay, &t.wHour, &t.wMinute,
        &t.wSecond) != 6 ||
        !SystemTimeToTzSpecificLocalTime(nullptr, &t, &local))
        return wide(utc);

    wchar_t stamp[32]{};
    swprintf_s(stamp, L"%04d-%02d-%02d %02d:%02d", local.wYear, local.wMonth, local.wDay, local.wHour, local.wMinute);
    return stamp;
}

std::wstring read_name(const std::string &tag, int number) {
    return wide(tag) + L"-" + std::to_wstring(number);
}

json request(const std::wstring &url) {
    auto data = http_get(url, 8 << 20);
    if (!data)
        return nullptr;
    return json::parse(data->begin(), data->end(), nullptr, false);
}

Listing fetch_reports(const std::string &tag) {
    Reports rows;
    const std::string marker = "\n- 신고자 구분 값: " + tag + "\n- 설치된 모드:";

    for (int page = 1; page <= 20; ++page) {
        auto result = request(L"https://api.github.com/search/issues?q=repo:KamaeL-401/S8ModManager+is:issue+in:body+" +
                              wide(tag) + L"&sort=created&order=desc&per_page=50&page=" + std::to_wstring(page));
        if (!result.is_object() || !result["items"].is_array() || result["incomplete_results"] != false)
            return std::unexpected(L"신고 목록을 받아오지 못했습니다. 잠시 후 새로 고침을 눌러 주세요.");

        for (auto &item : result["items"]) {
            if (!item.is_object() || !item["body"].is_string() || !item["number"].is_number_integer() ||
                !item["comments"].is_number_integer() || !item["created_at"].is_string())
                continue;

            auto body = item["body"].get<std::string>();
            std::erase(body, '\r');
            const auto end = body.find("\n\n---\n- 모드매니저:");
            if (end == std::string::npos || body.find(marker, end) == std::string::npos)
                continue;

            body.resize(end);
            const int number = item["number"];
            DWORD seen = 0, size = sizeof(seen);
            RegGetValueW(HKEY_CURRENT_USER, read_key, read_name(tag, number).c_str(),
                RRF_RT_REG_DWORD | RRF_ZEROONFAILURE,
                         nullptr, &seen, &size);

            const int count = item["comments"];
            rows.push_back({number, count, static_cast<int>(std::min(seen, static_cast<DWORD>(count))),
                            wide(body.substr(0, body.find('\n'))), wide(body),
                            item["state"] == "closed" ? L"종료" : L"열림", local_time(item["created_at"]),
                            item.value("updated_at", std::string{})});
        }

        if (result["items"].size() < 50)
            break;
    }

    return rows;
}

Discussion fetch_replies(int number) {
    Replies replies;
    const std::wstring prefix = std::wstring(project) + L"/releases/tag/";

    for (int page = 1;; ++page) {
        auto data = request(issues + std::to_wstring(number) + L"/comments?per_page=50&page=" + std::to_wstring(page));
        if (!data.is_array())
            return std::unexpected(L"답변을 불러올 수 없습니다. 잠시 후 다시 시도해 주세요.");

        for (auto &comment : data) {
            if (!comment.is_object() || !comment["body"].is_string() || !comment["created_at"].is_string())
                return std::unexpected(L"답변 형식을 읽을 수 없습니다.");

            constexpr std::string_view marker = "<!-- s8-reporter-reply -->\n【신고자 답글】\n\n";
            const bool staff = comment["author_association"] == "OWNER" || comment["author_association"] == "MEMBER" ||
                               comment["author_association"] == "COLLABORATOR";
            auto &raw = comment["body"].get_ref<std::string &>();
            std::erase(raw, '\r');
            const bool reporter = staff && raw.starts_with(marker);
            const bool developer = staff && !reporter;
            const auto name = comment["user"].is_object() && comment["user"]["login"].is_string()
                                ? wide(comment["user"]["login"].get<std::string>()) : L"알 수 없음";
            auto body = wide(raw);

            if (reporter) {
                body.clear();
                std::wistringstream lines(wide(raw.substr(marker.size())));
                for (std::wstring line; std::getline(lines, line);)
                    body += (line.starts_with(L"    ") ? line.substr(4) : line) + L"\n";
                replies.last_reply = body;
            }

            if (developer) {
                replies.last_developer = comment["created_at"].get<std::string>();
                const auto start = body.find(prefix);
                if (start != std::wstring::npos) {
                    const auto tag = start + prefix.size();
                    const auto end =
                        body.find_first_not_of(
                            L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._", tag);
                    if (tag < body.size() && end != tag)
                        replies.release = body.substr(start, end - start);
                }
            }

            replies.text +=
                (reporter ? L"\n\n【내 답글】" : (developer ? L"\n\n【개발자 답변】 " : L"\n\n【댓글】 ") + name)
                + L"  ·  " +
                            local_time(comment["created_at"]) + L"\n" + body;
            ++replies.count;
        }

        if (data.size() < 50)
            return replies;
    }
}

// 창과 조회 결과는 실행기 단추의 스레드에서만 다룬다. 선택을 바꾸면 이전 작업의 결과는 버린다.
HWND host{}, menu{}, dialog{};
std::string account;
Reports rows;
int selected = -1;
std::wstring status, release;
std::future<Listing> listing;
std::future<Discussion> replies;
std::future<std::expected<std::wstring, std::wstring>> sending;
std::map<int, std::wstring> drafts;
std::map<int, std::wstring> submitted;
int jump_to = 0;

struct Notices {
    std::vector<std::pair<int, std::string>> pending;
};

std::future<Notices> notices;
std::string since;

Notices find_notices(Reports reports) {
    Notices result;
    for (const auto &row : reports) {
        if (!row.unread() || row.updated <= since)
            continue;
        auto discussion = fetch_replies(row.number);
        if (discussion && !discussion->last_developer.empty())
            result.pending.emplace_back(row.number, discussion->last_developer);
    }

    return result;
}

void save_draft() {
    if (selected < 0)
        return;

    wchar_t text[2001]{};
    GetDlgItemTextW(dialog, IDC_REPLY_TEXT, text, 2001);
    drafts[rows[selected].number] = text;
}

void reply_controls() {
    const bool ready = selected >= 0 && !sending.valid();
    EnableWindow(GetDlgItem(dialog, IDC_REPLY_TEXT), ready);
    EnableWindow(GetDlgItem(dialog, IDC_REPLY_SEND), ready);
    EnableWindow(GetDlgItem(dialog, IDC_REPORTS), !sending.valid());
    EnableWindow(GetDlgItem(dialog, IDC_REFRESH_HISTORY), !listing.valid() && !sending.valid());
}

constexpr UINT_PTR poll = 71;

void update_badge() {
    int unread = 0;
    for (const auto &row : rows)
        unread += row.unread();
    if (menu)
        SetWindowTextW(menu, unread ? (L"신고 내역 (" + std::to_wstring(unread) + L")").c_str() : L"신고 내역");
}

void show_count(int index) {
    const auto &row = rows[index];
    auto count = std::to_wstring(row.count);
    if (row.unread())
        count += L" (새 글 " + std::to_wstring(row.unread()) + L")";
    ListView_SetItemText(GetDlgItem(dialog, IDC_REPORTS), index, 3, count.data());
}

void show_list() {
    update_badge();
    if (!dialog)
        return;

    HWND list = GetDlgItem(dialog, IDC_REPORTS);
    ListView_DeleteAllItems(list);
    SetDlgItemTextW(dialog, IDC_HISTORY_STATUS, status.c_str());
    SetDlgItemTextW(dialog, IDC_REPLIES, L"");
    EnableWindow(GetDlgItem(dialog, IDC_ISSUE), FALSE);
    EnableWindow(GetDlgItem(dialog, IDC_RELEASE_PAGE), FALSE);
    SetDlgItemTextW(dialog, IDC_REPLY_TEXT, L"");
    reply_controls();

    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        auto &row = rows[i];
        auto number = L"#" + std::to_wstring(row.number);
        LVITEMW item{LVIF_TEXT};
        item.iItem = i;
        item.pszText = number.data();
        ListView_InsertItem(list, &item);
        ListView_SetItemText(list, i, 1, row.title.data());
        ListView_SetItemText(list, i, 2, row.state.data());
        show_count(i);

        if (row.number == jump_to) {
            jump_to = 0;
            ListView_SetItemState(list, i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(list, i, FALSE);
        }
    }
}

void show_text(const std::wstring &tail) {
    const auto &row = rows[selected];
    std::wstring text;

    for (wchar_t c : L"【내 신고】 " + row.date + L"\n" + row.text + tail) {
        if (c == L'\n') text += L'\r';
        if (c != L'\r') text += c;
    }

    SetDlgItemTextW(dialog, IDC_REPLIES, text.c_str());
}

template<class Result, class Arg>
std::future<Result> query(Result (*fn)(Arg), std::remove_cvref_t<Arg> arg);

void CALLBACK check_results(HWND, UINT, UINT_PTR, DWORD) {
    using namespace std::chrono_literals;
    if (listing.valid() && listing.wait_for(0ms) == std::future_status::ready) {
        auto result = listing.get();
        if (result) {
            rows = std::move(*result);
            if (!since.empty())
                notices = query(find_notices, rows);
            status = rows.empty() ? L"이 계정으로 검색된 신고가 없습니다. 새 신고는 반영까지 시간이 걸립니다."
                                  : L"신고를 선택하면 내용과 답변을 볼 수 있습니다. 시각은 현지 기준입니다.";
        } else {
            status = result.error();
        }

        show_list();
    }

    if (replies.valid() && replies.wait_for(0ms) == std::future_status::ready) {
        auto result = replies.get();
        if (!result) {
            show_text(L"\n\n" + result.error());
        } else {
            show_text(result->count ? result->text : L"\n\n아직 답변이 없습니다.");
            release = std::move(result->release);
            EnableWindow(GetDlgItem(dialog, IDC_RELEASE_PAGE), !release.empty());
            auto &row = rows[selected];

            if (auto it = submitted.find(row.number); it != submitted.end() && it->second == result->last_reply) {
                save_draft();
                std::wstring current = drafts[row.number];
                std::erase(current, L'\r');
                if (current + L"\n" == it->second) {
                    drafts.erase(row.number);
                    SetDlgItemTextW(dialog, IDC_REPLY_TEXT, L"");
                }

                submitted.erase(it);
            }

            row.count = row.read = result->count;
            if (RegSetKeyValueW(HKEY_CURRENT_USER, read_key, read_name(account, row.number).c_str(), REG_DWORD,
                                &row.read, sizeof(row.read)) != ERROR_SUCCESS)
                SetDlgItemTextW(dialog, IDC_HISTORY_STATUS, L"읽음 상태를 저장하지 못했습니다.");
            show_count(selected);
            update_badge();
        }
    }

    if (sending.valid() && sending.wait_for(0ms) == std::future_status::ready) {
        auto link = sending.get();
        reply_controls();
        if (!link)
            SetDlgItemTextW(dialog, IDC_HISTORY_STATUS, link.error().c_str());
        else if (reinterpret_cast<INT_PTR>(ShellExecuteW(dialog, L"open", link->c_str(), nullptr, nullptr,
            SW_SHOWNORMAL)) <= 32)
            SetDlgItemTextW(dialog, IDC_HISTORY_STATUS, L"브라우저를 열지 못했습니다. 다시 시도해 주세요.");
        else {
            int number = rows[selected].number;
            auto &posted = submitted[number];
            posted = drafts[number] + L"\n";
            std::erase(posted, L'\r');
            SetDlgItemTextW(dialog, IDC_HISTORY_STATUS, L"브라우저에서 게시를 완료한 뒤 새로 고침을 눌러 주세요.");
        }
    }

    if (notices.valid() && notices.wait_for(0ms) == std::future_status::ready && !dialog && !menu) {
        auto found = notices.get();
        HWND launcher = GetParent(host);
        int first = 0;
        if (IsWindowVisible(launcher) && account == reporter_tag()) {
            for (const auto &[number, stamp] : found.pending) {
                auto row = std::find_if(rows.begin(), rows.end(), [number](const Issue &r) {
                    return r.number == number;
                });
                if (row == rows.end() || !row->unread() || stamp <= since)
                    continue;

                auto key = read_name(account, number) + L"-notified";
                wchar_t prior[32]{};
                DWORD bytes = sizeof(prior);
                RegGetValueW(HKEY_CURRENT_USER, read_key, key.c_str(), RRF_RT_REG_SZ | RRF_ZEROONFAILURE, nullptr,
                    prior, &bytes);

                auto value = wide(stamp);
                if (value <= prior)
                    continue;

                RegSetKeyValueW(HKEY_CURRENT_USER, read_key, key.c_str(), REG_SZ, value.c_str(),
                                static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
                if (!first) first = number;
            }
        }

        if (first && MessageBoxW(host,
            L"신고하신 내용에 개발자 답변이 등록되었습니다.\n모드매니저 신고 내역을 확인해 주세요.\n\n지금 신고 내역을 여시겠습니까?",
                                 L"새 개발자 답변", MB_YESNO | MB_ICONINFORMATION) == IDYES) {
            jump_to = first;
            open_history(host, reinterpret_cast<HMODULE>(GetWindowLongPtrW(host, GWLP_HINSTANCE)));
        }
    }

    if (!listing.valid() && !replies.valid() && !sending.valid() && !notices.valid())
        KillTimer(host, poll);
}

template<class Result, class Arg>
std::future<Result> query(Result (*fn)(Arg), std::remove_cvref_t<Arg> arg) {
    std::packaged_task<Result(Arg)> task(fn);
    auto result = task.get_future();
    std::thread(std::move(task), std::move(arg)).detach();
    SetTimer(host, poll, 100, check_results);

    return result;
}

INT_PTR CALLBACK history_proc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
    case WM_INITDIALOG: {
        dialog = window;
        SendDlgItemMessageW(window, IDC_REPLY_TEXT, EM_SETLIMITTEXT, 2000, 0);
        HWND list = GetDlgItem(window, IDC_REPORTS);
        ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);

        RECT area{};
        GetClientRect(list, &area);
        const wchar_t *names[]{L"번호", L"신고 내용", L"상태", L"댓글"};
        const int widths[]{11, 49, 15, 25};

        for (int i = 0; i < 4; ++i) {
            LVCOLUMNW column{LVCF_TEXT | LVCF_WIDTH};
            column.pszText = const_cast<wchar_t *>(names[i]);
            column.cx = (area.right - GetSystemMetrics(SM_CXVSCROLL)) * widths[i] / 100;
            ListView_InsertColumn(list, i, &column);
        }

        show_list();
        return TRUE;
    }

    case WM_NOTIFY: {
        auto *change = reinterpret_cast<NMLISTVIEW *>(lp);
        if (change->hdr.idFrom != IDC_REPORTS || change->hdr.code != LVN_ITEMCHANGED ||
            !(change->uNewState & LVIS_SELECTED) || (change->uOldState & LVIS_SELECTED))
            break;
        if (change->iItem < 0 || change->iItem >= static_cast<int>(rows.size()))
            break;

        save_draft();
        selected = change->iItem;
        SetDlgItemTextW(window, IDC_REPLY_TEXT, drafts[rows[selected].number].c_str());
        reply_controls();
        release.clear();
        EnableWindow(GetDlgItem(window, IDC_ISSUE), TRUE);
        EnableWindow(GetDlgItem(window, IDC_RELEASE_PAGE), FALSE);
        show_text(L"\n\n답변을 불러오는 중…");
        replies = query(fetch_replies, rows[selected].number);

        return TRUE;
    }

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_REPLY_SEND: {
            if (selected < 0 || sending.valid()) return TRUE;

            save_draft();
            int number = rows[selected].number;
            auto &draft = drafts[number];
            auto start = draft.find_first_not_of(L" \r\n\t");

            if (start == std::wstring::npos) {
                SetDlgItemTextW(window, IDC_HISTORY_STATUS, L"답글 내용을 입력해 주세요.");
                return TRUE;
            }

            draft = draft.substr(start, draft.find_last_not_of(L" \r\n\t") - start + 1);
            SetDlgItemTextW(window, IDC_REPLY_TEXT, draft.c_str());
            sending = query(prepare_reply, ReplyDraft{number, account, draft});
            reply_controls();
            SetDlgItemTextW(window, IDC_HISTORY_STATUS, L"답글 확인 페이지를 준비하고 있습니다.");

            return TRUE;
        }

        case IDC_REFRESH_HISTORY:
            refresh_history();
            return TRUE;
        case IDC_ISSUE:
            if (selected >= 0)
                ShellExecuteW(window, L"open",
                    (project + std::wstring(L"/issues/") + std::to_wstring(rows[selected].number)).c_str(),
                              nullptr, nullptr, SW_SHOWNORMAL);
            return TRUE;

        case IDC_RELEASE_PAGE:
            if (!release.empty())
                ShellExecuteW(window, L"open", release.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            return TRUE;
        case IDCANCEL:
            if (sending.valid()) return TRUE;

            save_draft();
            EndDialog(window, 0);
            return TRUE;
        }

        break;

    case WM_DESTROY:
        sending = {};
        dialog = nullptr;
        selected = -1;
        replies = {};
        break;
    }

    return FALSE;
}
} // namespace

void start_history(HWND button) {
    host = button;
    // 이 기능이 처음 실행된 시각 이전의 댓글은 읽음 여부와 관계없이 알리지 않는다.
    char stamp[32]{};
    DWORD bytes = sizeof(stamp);
    if (RegGetValueA(HKEY_CURRENT_USER, "Software\\S8ModManager\\ReportHistory", "NotifySince",
                     RRF_RT_REG_SZ, nullptr, stamp, &bytes) != ERROR_SUCCESS) {
        SYSTEMTIME now{};
        GetSystemTime(&now);
        sprintf_s(stamp, "%04u-%02u-%02uT%02u:%02u:%02uZ", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
            now.wSecond);
        RegSetKeyValueW(HKEY_CURRENT_USER, read_key, L"NotifySince", REG_SZ, wide(stamp).c_str(), 21 * sizeof(wchar_t));
    }

    since = stamp;
    refresh_history();
}

void refresh_history() {
    if (sending.valid()) return;

    if (dialog) save_draft();
    notices = {};
    auto previous = account;
    account = reporter_tag();

    if (previous != account) {
        drafts.clear();
        submitted.clear();
    }

    rows.clear();
    selected = -1;
    replies = {};
    listing = {};

    if (account.empty()) {
        status = L"스팀 로그인 후 새로 고침을 눌러 주세요.";
    } else {
        status = L"신고 내역을 확인하는 중…";
        listing = query(fetch_reports, account);
    }

    show_list();
}

void set_history_button(HWND button) {
    menu = button;
    update_badge();
}

void open_history(HWND owner, HMODULE module) {
    if (account != reporter_tag() || (!listing.valid() && rows.empty()))
        refresh_history();
    DialogBoxParamW(module, MAKEINTRESOURCEW(IDD_HISTORY), owner, history_proc, 0);
}
} // namespace s8::updater
