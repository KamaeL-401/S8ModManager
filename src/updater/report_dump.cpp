#include "report_dump.h"

#include <windows.h>
#include <dbghelp.h>
#include <shlobj.h>
#include <share.h>
#include <algorithm>
#include <chrono>
#include <format>
#include <vector>

namespace s8::updater {
namespace {
namespace fs = std::filesystem;

struct Candidate {
    fs::path path;
    fs::file_time_type time;
};

// Read only directories, module headers and names. Never copy process memory into the summary.
class DumpReader {
public:
    std::ifstream &file;
    std::uint64_t size;

    bool read(std::uint64_t at, void *data, std::size_t bytes) {
        if (at > size || bytes > size - at)
            return false;

        file.clear();
        file.seekg(at);
        return static_cast<bool>(file.read(static_cast<char *>(data), bytes));
    }

    template<class T> bool get(std::uint64_t at, T &value) { return read(at, &value, sizeof(value)); }

    std::wstring name(RVA at) {
        ULONG bytes{};
        if (!get(at, bytes) || bytes == 0 || bytes > 65534 || bytes % sizeof(wchar_t))
            return {};

        std::wstring text(bytes / sizeof(wchar_t), L'\0');
        if (!read(std::uint64_t(at) + sizeof(bytes), text.data(), bytes) || text.find(L'\0') != text.npos)
            return {};

        return text;
    }
};

ReportDump inspect(const Candidate &candidate, const fs::path &game) {
    auto file = std::make_shared<std::ifstream>(candidate.path, std::ios::binary | std::ios::ate, _SH_DENYWR);
    if (!*file || file->tellg() <= 0)
        return {};

    DumpReader reader{*file, static_cast<std::uint64_t>(file->tellg())};
    MINIDUMP_HEADER header{};
    if (!reader.get(0, header) || header.Signature != MINIDUMP_SIGNATURE || header.NumberOfStreams > 256)
        return {};

    const auto stamp = std::chrono::sys_seconds(std::chrono::seconds(header.TimeDateStamp));
    const auto now = std::chrono::system_clock::now();
    if (stamp > now || now - stamp > std::chrono::days(3))
        return {};

    MINIDUMP_EXCEPTION_STREAM crash{};
    bool has_exception = false;
    MINIDUMP_LOCATION_DESCRIPTOR modules{};
    DWORD pid = 0;

    for (ULONG i = 0; i < header.NumberOfStreams; ++i) {
        MINIDUMP_DIRECTORY entry{};
        if (!reader.get(std::uint64_t(header.StreamDirectoryRva) + i * sizeof(entry), entry))
            return {};

        if (entry.StreamType == ModuleListStream)
            modules = entry.Location;
        if (entry.StreamType == ExceptionStream && entry.Location.DataSize >= sizeof(crash))
            has_exception = reader.get(entry.Location.Rva, crash);
        if (entry.StreamType == MiscInfoStream && entry.Location.DataSize >= sizeof(MINIDUMP_MISC_INFO)) {
            MINIDUMP_MISC_INFO misc{};
            if (reader.get(entry.Location.Rva, misc) && (misc.Flags1 & MINIDUMP_MISC1_PROCESS_ID))
                pid = misc.ProcessId;
        }
    }

    ULONG count{};
    if (!modules.Rva || !reader.get(modules.Rva, count) || !count || count > 8192 ||
        sizeof(count) + count * sizeof(MINIDUMP_MODULE) > modules.DataSize)
        return {};

    const auto exe = (game / L"SAN8RPK.exe").lexically_normal().wstring();
    bool matches_game = false;
    std::wstring location;

    for (ULONG i = 0; i < count; ++i) {
        MINIDUMP_MODULE module{};
        if (!reader.get(std::uint64_t(modules.Rva) + sizeof(count) + i * sizeof(module), module))
            return {};

        const auto address = crash.ExceptionRecord.ExceptionAddress;
        const bool contains_fault = has_exception && address >= module.BaseOfImage &&
                                    address - module.BaseOfImage < module.SizeOfImage;
        if (!matches_game || contains_fault) {
            const auto path = reader.name(module.ModuleNameRva);
            if (_wcsicmp(path.c_str(), exe.c_str()) == 0)
                matches_game = true;
            if (contains_fault && !path.empty())
                location = std::format(L"{}+{:X}", fs::path(path).filename().wstring(), address - module.BaseOfImage);
        }
    }

    if (!matches_game)
        return {};

    auto summary =
        std::format(L"{} ({:%F %T} UTC, {} 바이트)", candidate.path.filename().wstring(), stamp, reader.size);
    if (pid)
        summary += std::format(L" PID {} (0x{:X})", pid, pid);
    if (has_exception)
        summary += std::format(L" 예외 {:08X} 스레드 {} 위치 {}", crash.ExceptionRecord.ExceptionCode,
                               crash.ThreadId, location.empty() ? L"모듈 미확인" : location);
    else
        summary += L" 예외 스트림 없음";

    return {std::move(file), std::move(summary), reader.size, candidate.path.filename().wstring()};
}
}

ReportDump recent_game_dump(const fs::path &game) {
    std::vector<Candidate> candidates;
    const auto now = fs::file_time_type::clock::now();

    auto collect = [&](const fs::path &dir, bool windows) {
        std::error_code ec;
        for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
            const auto &path = it->path();
            const auto name = path.filename().wstring();
            if (_wcsicmp(path.extension().c_str(), L".dmp") != 0 ||
                (windows ? _wcsnicmp(name.c_str(), L"SAN8RPK.exe.", 11) != 0 :
                           !(name.starts_with(L"crash-") || name.starts_with(L"hang-") || name.starts_with(L"fault-") ||
                             name.starts_with(L"exit-") || name.starts_with(L"code-") || name.starts_with(L"memory-") ||
                             name.starts_with(L"stall-"))))
                continue;

            std::error_code error;
            const auto time = it->last_write_time(error);
            if (!error && time <= now && now - time <= std::chrono::days(3))
                candidates.push_back({path, time});
        }
    };

    collect(game / L"scripts", false);
    PWSTR local = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local))) {
        collect(fs::path(local) / L"CrashDumps", true);
        CoTaskMemFree(local);
    }

    std::ranges::sort(candidates, std::greater{}, &Candidate::time);
    for (const auto &candidate : candidates)
        if (auto dump = inspect(candidate, game); dump.file)
            return dump;
    return {};
}
}
