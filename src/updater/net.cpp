#include "updater.h"

#include <windows.h>
#include <winhttp.h>

#include <fstream>
#include <memory>

namespace s8::updater {
namespace {

constexpr wchar_t user_agent[] = L"S8ModManager-Updater";
constexpr DWORD timeout_ms = 10'000;

struct HandleCloser {
    void operator()(HINTERNET handle) const { WinHttpCloseHandle(handle); }
};

using Handle = std::unique_ptr<void, HandleCloser>;

std::wstring last_error(const wchar_t *what) {
    return std::wstring(what) + L" 실패(" + std::to_wstring(GetLastError()) + L")";
}

// Opens a GET request and waits for the response headers. Redirects (GitHub sends asset downloads
// to another host) are followed by WinHTTP; only https is accepted.
struct Request {
    Handle session, connection, request;
    DWORD status = 0;
    std::uint64_t length = 0; // 0 when the server did not say
};

constexpr wchar_t get_headers[] = L"Accept: application/vnd.github+json, application/octet-stream\r\n";

// GET by default; a POST passes its headers and body and reads every status itself.
std::expected<Request, std::wstring> open(const std::wstring &url, const wchar_t *method = L"GET",
                                          const wchar_t *request_headers = get_headers, std::string_view body = {},
                                          std::istream *dump = nullptr, DWORD dump_bytes = 0) {
    URL_COMPONENTS parts{sizeof(parts)};
    wchar_t host[256]{}, path[2048]{};
    parts.lpszHostName = host;
    parts.dwHostNameLength = static_cast<DWORD>(std::size(host));
    parts.lpszUrlPath = path;
    parts.dwUrlPathLength = static_cast<DWORD>(std::size(path));

    wchar_t extra[2048]{};
    parts.lpszExtraInfo = extra;
    parts.dwExtraInfoLength = static_cast<DWORD>(std::size(extra));
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts) || parts.nScheme != INTERNET_SCHEME_HTTPS)
        return std::unexpected(L"주소가 https 가 아닙니다: " + url);

    Request result;
    result.session.reset(WinHttpOpen(user_agent, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0));
    if (!result.session)
        return std::unexpected(last_error(L"WinHttpOpen"));

    WinHttpSetTimeouts(result.session.get(), timeout_ms, timeout_ms, timeout_ms, timeout_ms * 3);
    DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
    WinHttpSetOption(result.session.get(), WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof(redirect));
    result.connection.reset(WinHttpConnect(result.session.get(), host, parts.nPort, 0));
    if (!result.connection)
        return std::unexpected(last_error(L"WinHttpConnect"));

    const std::wstring object = std::wstring(path) + extra;
    result.request.reset(WinHttpOpenRequest(result.connection.get(), method, object.c_str(), nullptr,
                                            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE));
    if (!result.request)
        return std::unexpected(last_error(L"WinHttpOpenRequest"));

    auto *data = body.empty() ? WINHTTP_NO_REQUEST_DATA : const_cast<char *>(body.data());
    const auto size_of_body = static_cast<DWORD>(body.size());
    if (dump) {
        DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
        if (!WinHttpSetOption(result.request.get(), WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy)))
            return std::unexpected(last_error(L"첨부 요청 설정"));
    }

    if (!WinHttpSendRequest(result.request.get(), request_headers, static_cast<DWORD>(-1L), data, size_of_body,
        size_of_body + dump_bytes, 0))
        return std::unexpected(last_error(L"요청"));

    if (dump) {
        dump->clear();
        dump->seekg(0);
        std::vector<char> buffer(256 * 1024);

        while (dump_bytes > 0) {
            const auto count = (std::min)(dump_bytes, static_cast<DWORD>(buffer.size()));
            if (!dump->read(buffer.data(), count))
                return std::unexpected(std::wstring(L"선택한 덤프를 읽지 못했습니다."));

            DWORD written = 0;
            if (!WinHttpWriteData(result.request.get(), buffer.data(), count, &written) || written != count)
                return std::unexpected(last_error(L"덤프 전송"));

            dump_bytes -= count;
        }
    }

    if (!WinHttpReceiveResponse(result.request.get(), nullptr))
        return std::unexpected(last_error(L"요청"));

    DWORD size = sizeof(result.status);
    WinHttpQueryHeaders(result.request.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &result.status, &size, WINHTTP_NO_HEADER_INDEX);
    wchar_t length[32]{};
    size = sizeof(length);
    if (WinHttpQueryHeaders(result.request.get(), WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, length,
                            &size, WINHTTP_NO_HEADER_INDEX))
        result.length = std::wcstoull(length, nullptr, 10);
    if (result.status != 200 && method == std::wstring_view(L"GET"))
        return std::unexpected(L"응답 " + std::to_wstring(result.status) + L": " + url);

    return result;
}

} // namespace

std::expected<std::vector<std::uint8_t>, std::wstring> http_get(const std::wstring &url, std::uint64_t limit) {
    auto request = open(url);
    if (!request)
        return std::unexpected(request.error());

    std::vector<std::uint8_t> body;
    for (;;) {
        std::uint8_t buffer[16 * 1024];
        DWORD read = 0;
        if (!WinHttpReadData(request->request.get(), buffer, sizeof(buffer), &read))
            return std::unexpected(last_error(L"읽기"));
        if (read == 0)
            return body;
        if (body.size() + read > limit)
            return std::unexpected(L"응답이 너무 큽니다: " + url);

        body.insert(body.end(), buffer, buffer + read);
    }
}

static std::expected<HttpReply, std::wstring> post_reply(std::expected<Request, std::wstring> request) {
    if (!request)
        return std::unexpected(request.error());
    HttpReply reply{static_cast<int>(request->status), {}};

    for (;;) {
        char buffer[4096];
        DWORD read = 0;
        if (!WinHttpReadData(request->request.get(), buffer, sizeof(buffer), &read))
            return std::unexpected(last_error(L"읽기"));
        if (read == 0)
            return reply;
        if (reply.body.size() + read > 64 * 1024)
            return std::unexpected(std::wstring(L"응답이 너무 큽니다."));

        reply.body.append(buffer, read);
    }
}

std::expected<HttpReply, std::wstring> http_post_json(const std::wstring &url, const std::string &body) {
    return post_reply(open(url, L"POST",
        L"Content-Type: application/json; charset=utf-8\r\nX-S8-Client: S8ModManager\r\n", body));
}

std::expected<HttpReply, std::wstring> http_post_dump(const std::wstring &url, const std::string &report,
                                                       std::istream &dump, std::uint64_t size) {
    if (report.size() > 80000 || size == 0 || size > 96ull * 1024 * 1024)
        return std::unexpected(std::wstring(L"신고 또는 덤프 크기가 전송 범위를 벗어났습니다."));
    const auto headers = L"Content-Type: application/octet-stream\r\nX-S8-Client: S8ModManager\r\nX-Report-Bytes: " +
                         std::to_wstring(report.size()) + L"\r\n";
    return post_reply(open(url, L"POST", headers.c_str(), report, &dump, static_cast<DWORD>(size)));
}

std::expected<void, std::wstring> http_download(const std::wstring &url, const std::filesystem::path &file,
                                                std::uint64_t expected_size, const Progress &progress) {
    auto request = open(url);
    if (!request)
        return std::unexpected(request.error());
    if (request->length && request->length != expected_size)
        return std::unexpected(L"크기가 목록과 다릅니다: " + url);

    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    if (!out)
        return std::unexpected(L"파일을 만들 수 없습니다: " + file.wstring());

    std::uint64_t done = 0;
    std::vector<std::uint8_t> buffer(256 * 1024);

    for (;;) {
        DWORD read = 0;
        if (!WinHttpReadData(request->request.get(), buffer.data(), static_cast<DWORD>(buffer.size()), &read))
            return std::unexpected(last_error(L"받기"));
        if (read == 0)
            break;

        done += read;
        if (done > expected_size)
            return std::unexpected(L"목록보다 큰 파일입니다: " + url);

        out.write(reinterpret_cast<const char *>(buffer.data()), read);
        if (!out)
            return std::unexpected(L"디스크에 쓰지 못했습니다: " + file.wstring());
        if (progress && !progress(done, expected_size))
            return std::unexpected(L"이용자가 그만두었습니다.");
    }

    if (done != expected_size)
        return std::unexpected(L"받은 크기가 목록과 다릅니다: " + url);

    return {};
}

} // namespace s8::updater
