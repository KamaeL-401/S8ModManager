#include "updater.h"

#include <windows.h>
#include <shldisp.h>

#include <algorithm>
#include <cwctype>
#include <fstream>
#include <optional>

namespace s8::updater {
namespace {

namespace fs = std::filesystem;

// Suffix for in-use files moved aside during an update; only files with it are cleaned up later.
constexpr wchar_t kAsideSuffix[] = L".s8old";

std::wstring widen(const std::string &text) {
    return fs::path(std::u8string(text.begin(), text.end())).wstring();
}

// True when path stays inside root after normalising (no "..", no other drive).
bool inside(const fs::path &root, const fs::path &path) {
    const auto base = fs::weakly_canonical(root);
    const auto full = fs::weakly_canonical(path);
    const auto [end, _] = std::mismatch(base.begin(), base.end(), full.begin(), full.end());

    return end == base.end();
}

// Files (not folders) a zip holds, from its central directory. Used to tell that an extraction
// that reports no error of its own (the shell's) really finished.
std::optional<std::size_t> zip_file_count(const fs::path &archive) {
    std::ifstream in(archive, std::ios::binary | std::ios::ate);
    if (!in)
        return std::nullopt;

    const auto size = static_cast<std::uint64_t>(in.tellg());
    const auto tail_size = static_cast<std::size_t>(std::min<std::uint64_t>(size, 22 + 65535));
    std::vector<unsigned char> tail(tail_size);
    in.seekg(static_cast<std::streamoff>(size - tail_size));
    in.read(reinterpret_cast<char *>(tail.data()), static_cast<std::streamsize>(tail_size));

    const auto u16 = [](const unsigned char *p) { return static_cast<std::uint32_t>(p[0] | p[1] << 8); };
    const auto u32 = [](const unsigned char *p) {
        return static_cast<std::uint32_t>(p[0] | p[1] << 8 | p[2] << 16) | static_cast<std::uint32_t>(p[3]) << 24;
    };

    for (std::size_t at = tail_size >= 22 ? tail_size - 22 + 1 : 0; at-- > 0;) {
        if (u32(&tail[at]) != 0x06054b50)
            continue;

        const auto directory_size = u32(&tail[at + 12]), directory_offset = u32(&tail[at + 16]);
        if (static_cast<std::uint64_t>(directory_offset) + directory_size > size)
            return std::nullopt;

        std::vector<unsigned char> directory(directory_size);
        in.seekg(directory_offset);
        in.read(reinterpret_cast<char *>(directory.data()), directory_size);
        if (!in)
            return std::nullopt;

        std::size_t files = 0;
        for (std::size_t p = 0; p + 46 <= directory.size() && u32(&directory[p]) == 0x02014b50;) {
            const auto name = u16(&directory[p + 28]), extra = u16(&directory[p + 30]),
                comment = u16(&directory[p + 32]);
            if (p + 46 + name > directory.size())
                return std::nullopt;

            if (name != 0 && directory[p + 46 + name - 1] != '/')
                ++files;
            p += 46 + name + extra + comment;
        }

        return files;
    }

    return std::nullopt;
}

std::size_t count_files(const fs::path &root) {
    std::error_code error;
    std::size_t files = 0;
    for (const auto &entry : fs::recursive_directory_iterator(root, error))
        if (entry.is_regular_file(error))
            ++files;

    return files;
}

// Windows ships bsdtar as tar.exe (1803+); it reads zip and refuses absolute or ".." entries by default.
// Its messages go to update.log: an exit code alone does not say which file stopped it.
std::expected<void, std::wstring> tar_extract(const fs::path &archive, const fs::path &into) {
    wchar_t system[MAX_PATH]{};
    GetSystemDirectoryW(system, MAX_PATH);
    const fs::path tar = fs::path(system) / L"tar.exe";
    if (!fs::exists(tar))
        return std::unexpected(std::wstring(L"이 윈도우에는 압축 풀기 도구(tar.exe)가 없습니다."));

    SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
    HANDLE read = nullptr, write = nullptr;
    if (!CreatePipe(&read, &write, &inherit, 0))
        return std::unexpected(L"압축 풀기를 시작하지 못했습니다(" + std::to_wstring(GetLastError()) + L")");

    SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0);
    std::wstring command =
        L"\"" + tar.wstring() + L"\" -xf \"" + archive.wstring() + L"\" -C \"" + into.wstring() + L"\"";
    STARTUPINFOW startup{sizeof(startup)};
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = write;
    startup.hStdError = write;

    PROCESS_INFORMATION process{};
    const BOOL started = CreateProcessW(tar.c_str(), command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr,
                                        nullptr, &startup, &process);
    const DWORD start_error = GetLastError();
    CloseHandle(write); // the child holds its own copy; reading ends when it exits

    if (!started) {
        CloseHandle(read);
        return std::unexpected(L"압축 풀기를 시작하지 못했습니다(" + std::to_wstring(start_error) + L")");
    }

    std::string output;
    char buffer[4096];
    DWORD got = 0;
    while (ReadFile(read, buffer, sizeof(buffer), &got, nullptr) && got > 0)
        if (output.size() < 16384)
            output.append(buffer, got);
    CloseHandle(read);
    WaitForSingleObject(process.hProcess, INFINITE);

    DWORD code = 1;
    GetExitCodeProcess(process.hProcess, &code);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    if (code == 0)
        return {};

    std::wstring text;
    if (!output.empty()) {
        const int length = MultiByteToWideChar(CP_ACP, 0, output.data(), static_cast<int>(output.size()), nullptr, 0);
        text.resize(static_cast<std::size_t>(length));
        MultiByteToWideChar(CP_ACP, 0, output.data(), static_cast<int>(output.size()), text.data(), length);
    }

    log(L"tar.exe 종료 코드 " + std::to_wstring(code) + (text.empty() ? L"" : L":\n" + text));
    return std::unexpected(L"압축 풀기에 실패했습니다(" + std::to_wstring(code) + L")");
}

// The same zip support Explorer uses. Its copy reports no failure, so the result is checked by
// counting the files that arrived against the zip's own list.
std::expected<void, std::wstring> shell_extract(const fs::path &archive, const fs::path &into) {
    const auto expected = zip_file_count(archive);
    if (!expected || *expected == 0)
        return std::unexpected(std::wstring(L"압축의 파일 목록을 읽지 못했습니다."));

    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool copied = false;
    IShellDispatch *shell = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_Shell, nullptr, CLSCTX_INPROC_SERVER, IID_IShellDispatch,
                                   reinterpret_cast<void **>(&shell)))) {
        VARIANT source{}, target{};
        source.vt = target.vt = VT_BSTR;
        source.bstrVal = SysAllocString(archive.c_str());
        target.bstrVal = SysAllocString(into.c_str());

        Folder *zip = nullptr, *destination = nullptr;
        FolderItems *items = nullptr;
        if (SUCCEEDED(shell->NameSpace(source, &zip)) && zip && SUCCEEDED(shell->NameSpace(target, &destination)) &&
            destination && SUCCEEDED(zip->Items(&items)) && items) {
            VARIANT what{}, options{};
            what.vt = VT_DISPATCH;
            what.pdispVal = items;
            options.vt = VT_I4;
            options.lVal = FOF_SILENT | FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI;
            copied = SUCCEEDED(destination->CopyHere(what, options));
        }

        if (items)
            items->Release();
        if (destination)
            destination->Release();
        if (zip)
            zip->Release();
        SysFreeString(source.bstrVal);
        SysFreeString(target.bstrVal);
        shell->Release();
    }

    if (SUCCEEDED(init))
        CoUninitialize();
    if (!copied)
        return std::unexpected(std::wstring(L"Windows 압축 기능으로도 풀지 못했습니다."));

    // The copy can finish on another thread: wait until every file is there, or the count stops moving.
    std::size_t last = 0;
    for (int still = 0, waited = 0; waited < 600; ++waited) {
        const auto now = count_files(into);
        if (now >= *expected)
            return {};

        still = now == last ? still + 1 : 0;
        if (still >= 20)
            break;

        last = now;
        Sleep(500);
    }

    return std::unexpected(L"Windows 압축 기능으로 풀었지만 파일이 모자랍니다(" + std::to_wstring(count_files(into)) +
                           L"/" + std::to_wstring(*expected) + L")");
}

std::expected<void, std::wstring> extract(const fs::path &archive, const fs::path &into) {
    auto extracted = tar_extract(archive, into);
    if (extracted)
        return extracted;

    // Some antivirus (V3 Lite was seen) stops tar.exe writing DLLs while Explorer's own zip copy works.
    log(L"tar.exe 로 풀지 못해 Windows 압축 기능으로 다시 풉니다: " + archive.filename().wstring());
    std::error_code error;
    fs::remove_all(into, error);
    fs::create_directories(into, error);
    if (auto fallback = shell_extract(archive, into); !fallback)
        return std::unexpected(extracted.error() + L" / " + fallback.error());

    return {};
}

std::filesystem::path self_path() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&self_path), &self);
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(self, path, MAX_PATH);

    return path;
}

bool same_file(const fs::path &a, const fs::path &b) {
    std::error_code error;
    return fs::equivalent(a, b, error);
}

// What one apply changed, so a failure can put everything back.
struct Journal {
    std::vector<std::pair<fs::path, fs::path>> replaced; // destination -> backup copy
    std::vector<fs::path> created;
    std::vector<std::pair<fs::path, fs::path>> renamed; // original -> .old (our own locked DLL)

    void roll_back() {
        std::error_code error;
        for (const auto &file : created)
            fs::remove(file, error);
        for (const auto &[target, backup] : replaced)
            fs::copy_file(backup, target, fs::copy_options::overwrite_existing, error);
        for (const auto &[original, old] : renamed)
            MoveFileExW(old.c_str(), original.c_str(), MOVEFILE_REPLACE_EXISTING);
    }
};

std::expected<void, std::wstring> place(const fs::path &source, const fs::path &target, const fs::path &backup,
                                        Journal &journal) {
    std::error_code error;
    fs::create_directories(target.parent_path(), error);
    if (fs::exists(target)) {
        fs::create_directories(backup.parent_path(), error);
        if (!fs::copy_file(target, backup, fs::copy_options::overwrite_existing, error))
            return std::unexpected(L"백업하지 못했습니다: " + target.wstring());

        journal.replaced.emplace_back(target, backup);
        if (same_file(target, self_path())) {
            // The launcher holds this DLL; Windows lets a loaded file be renamed, not overwritten.
            auto old = target;
            old += L".old";
            if (!MoveFileExW(target.c_str(), old.c_str(), MOVEFILE_REPLACE_EXISTING))
                return std::unexpected(L"업데이트 디엘엘을 옮기지 못했습니다("
                    + std::to_wstring(GetLastError()) + L")");

            journal.renamed.emplace_back(target, old);
        }
    } else {
        journal.created.push_back(target);
    }

    if (fs::copy_file(source, target, fs::copy_options::overwrite_existing, error))
        return {};

    // A DLL the game already loaded (nethost.dll, a mod's own) cannot be overwritten but can be renamed;
    // move it aside and put the new file in its place. remove_stale_self clears the leftovers next start.
    const auto copy_error = error;
    auto aside = target;
    aside += kAsideSuffix;
    if (fs::exists(target) && MoveFileExW(target.c_str(), aside.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        journal.renamed.emplace_back(target, aside);
        if (fs::copy_file(source, target, fs::copy_options::overwrite_existing, error))
            return {};
    }

    return std::unexpected(L"덮어쓰지 못했습니다: " + target.wstring() + L" (" + widen(copy_error.message()) + L")");
}

// Keeps only the newest backup of one mod: each update or removal backs up a whole mod folder
// (풍운 is about 190MB), and only the version just replaced is worth going back to.
void prune_backups(const fs::path &backups, const std::wstring &id, const fs::path &keep) {
    std::error_code error;
    for (const auto &entry : fs::directory_iterator(backups, error)) {
        const auto name = entry.path().filename().wstring();
        if (!entry.is_directory() || entry.path() == keep || !name.starts_with(id + L"-"))
            continue;

        const auto rest = name.substr(id.size() + 1);
        if (!rest.empty() && (std::iswdigit(rest[0]) || rest.starts_with(L"removed-")))
            fs::remove_all(entry.path(), error);
    }
}

} // namespace

std::expected<void, std::wstring> apply_archive(const fs::path &game, const Offer &offer, const fs::path &archive) {
    const auto id = widen(offer.mod.id);
    const auto update = game / L"scripts" / L"update";
    const auto staging = update / L"staging" / id;
    const auto backup = update / L"backup" / (id + L"-" + widen(to_string(offer.installed)));
    std::error_code error;
    fs::remove_all(staging, error);
    fs::remove_all(backup, error);
    fs::create_directories(staging, error);

    if (auto extracted = extract(archive, staging); !extracted)
        return extracted;

    // Every file must land inside the game folder; an archive that points elsewhere is refused whole.
    std::vector<fs::path> files;
    for (const auto &entry : fs::recursive_directory_iterator(staging, error))
        if (entry.is_regular_file()) {
            const auto relative = fs::relative(entry.path(), staging);
            if (!inside(game, game / relative) || !inside(staging, entry.path()))
                return std::unexpected(L"압축 안의 경로가 게임 폴더 밖을 가리킵니다: " + relative.wstring());
            files.push_back(relative);
        }

    if (files.empty())
        return std::unexpected(std::wstring(L"압축이 비어 있습니다."));

    Journal journal;
    for (const auto &relative : files)
        if (auto placed = place(staging / relative, game / relative, backup / relative, journal); !placed) {
            journal.roll_back();
            return placed;
        }

    for (const auto &path : offer.mod.remove) {
        const auto relative = fs::path(std::u8string(path.begin(), path.end()));
        const auto target = game / relative;
        if (relative.is_absolute() || !inside(game, target) || !fs::is_regular_file(target, error))
            continue;

        fs::create_directories((backup / relative).parent_path(), error);
        if (fs::copy_file(target, backup / relative, fs::copy_options::overwrite_existing, error)) {
            journal.replaced.emplace_back(target, backup / relative);
            fs::remove(target, error);
        }
    }

    fs::remove_all(staging, error);
    prune_backups(update / L"backup", id, backup);
    log(L"적용: " + id + L" " + widen(to_string(offer.installed)) + L" → " + widen(to_string(offer.mod.version)) +
        L", 파일 " + std::to_wstring(files.size()) + L"개");

    return {};
}

std::expected<void, std::wstring> remove_mod(const fs::path &game, const std::string &id, const Version &installed) {
    if (id == "s8.manager")
        return std::unexpected(std::wstring(L"모드매니저는 지울 수 없습니다."));

    const auto wid = widen(id);
    const auto folder = game / L"scripts" / L"mods" / wid;
    std::error_code error;
    if (!fs::is_directory(folder, error) || !inside(game / L"scripts" / L"mods", folder))
        return std::unexpected(L"설치된 폴더가 없습니다: " + wid);

    const auto backup = game / L"scripts" / L"update" / L"backup" / (wid + L"-removed-" + widen(to_string(installed)));
    fs::remove_all(backup, error);
    fs::create_directories(backup, error);
    fs::copy(folder, backup, fs::copy_options::recursive | fs::copy_options::overwrite_existing, error);
    if (error)
        return std::unexpected(L"백업하지 못해 지우지 않았습니다: " + widen(error.message()));

    fs::remove_all(folder, error);
    if (error) {
        fs::copy(backup, folder, fs::copy_options::recursive | fs::copy_options::overwrite_existing, error);
        return std::unexpected(
            std::wstring(L"지우지 못했습니다. 게임이나 다른 프로그램이 파일을 쓰고 있지 않은지 확인해 주십시오."));
    }

    prune_backups(game / L"scripts" / L"update" / L"backup", wid, backup);
    log(L"제거: " + wid + L" " + widen(to_string(installed)) + L" (백업 " + backup.wstring() + L")");
    return {};
}

void remove_stale_self(const fs::path &game) {
    // Only the updater's own renamed copy; other .old files are not ours.
    auto old = game / self_path().filename();
    old += L".old";
    std::error_code error;
    fs::remove(old, error);

    // In-use files moved aside by place(); a file still loaded fails to delete and waits for the next start.
    const auto sweep = [&](const fs::directory_entry &entry) {
        if (entry.is_regular_file(error) && entry.path().native().ends_with(kAsideSuffix))
            fs::remove(entry.path(), error);
    };

    for (const auto &entry : fs::directory_iterator(game, error))
        sweep(entry);
    for (const auto &entry : fs::recursive_directory_iterator(game / L"scripts", error))
        sweep(entry);
}

} // namespace s8::updater
