#include "updater.h"

#include <windows.h>

#include <algorithm>
#include <cwctype>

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

// Windows ships bsdtar as tar.exe (1803+); it reads zip and refuses absolute or ".." entries by default.
std::expected<void, std::wstring> extract(const fs::path &archive, const fs::path &into) {
    wchar_t system[MAX_PATH]{};
    GetSystemDirectoryW(system, MAX_PATH);
    const fs::path tar = fs::path(system) / L"tar.exe";
    if (!fs::exists(tar))
        return std::unexpected(std::wstring(L"이 윈도우에는 압축 풀기 도구(tar.exe)가 없습니다."));
    std::wstring command = L"\"" + tar.wstring() + L"\" -xf \"" + archive.wstring() + L"\" -C \"" + into.wstring() + L"\"";
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(tar.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr,
                        &startup, &process))
        return std::unexpected(L"압축 풀기를 시작하지 못했습니다(" + std::to_wstring(GetLastError()) + L")");
    WaitForSingleObject(process.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(process.hProcess, &code);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    if (code != 0)
        return std::unexpected(L"압축 풀기에 실패했습니다(" + std::to_wstring(code) + L")");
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
                return std::unexpected(L"업데이트 디엘엘을 옮기지 못했습니다(" + std::to_wstring(GetLastError()) + L")");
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
        return std::unexpected(std::wstring(L"지우지 못했습니다. 게임이나 다른 프로그램이 파일을 쓰고 있지 않은지 확인해 주십시오."));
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
