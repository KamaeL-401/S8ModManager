#include "updater.h"

#include "../platform/windows/hook.h"

#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>

#include <atomic>
#include <fstream>
#include <mutex>

// The launcher imports XInputGetState from xinput1_3 by ordinal 2; forward every export to the
// system copy so the launcher's pad input keeps working.
#pragma comment(linker, "/export:XInputGetState=C:\\Windows\\System32\\xinput1_3.XInputGetState,@2")
#pragma comment(linker, "/export:XInputSetState=C:\\Windows\\System32\\xinput1_3.XInputSetState,@3")
#pragma comment(linker, "/export:XInputGetCapabilities=C:\\Windows\\System32\\xinput1_3.XInputGetCapabilities,@4")
#pragma comment(linker, "/export:XInputEnable=C:\\Windows\\System32\\xinput1_3.XInputEnable,@5")
#pragma comment(linker, "/export:XInputGetDSoundAudioDeviceGuids=C:\\Windows\\System32\\xinput1_3.XInputGetDSoundAudioDeviceGuids,@6")
#pragma comment(linker, "/export:XInputGetBatteryInformation=C:\\Windows\\System32\\xinput1_3.XInputGetBatteryInformation,@7")
#pragma comment(linker, "/export:XInputGetKeystroke=C:\\Windows\\System32\\xinput1_3.XInputGetKeystroke,@8")
#pragma comment(linker, "/export:XInputGetStateEx=C:\\Windows\\System32\\xinput1_3.#100,@100,NONAME")
#pragma comment(linker, "/export:XInputWaitForGuideButton=C:\\Windows\\System32\\xinput1_3.#101,@101,NONAME")
#pragma comment(linker, "/export:XInputCancelGuideButtonWait=C:\\Windows\\System32\\xinput1_3.#102,@102,NONAME")
#pragma comment(linker, "/export:XInputPowerOffController=C:\\Windows\\System32\\xinput1_3.#103,@103,NONAME")

namespace s8::updater {
namespace {

namespace fs = std::filesystem;
namespace hooks = s8::platform::windows;

constexpr wchar_t latest_release[] = L"https://api.github.com/repos/KamaeL-401/S8ModManager/releases/latest";
constexpr std::uint64_t small_limit = 1 << 20;

// The game must not start from half-written files: while this is set, the launcher's
// ShellExecute calls for the game wait.
std::atomic<bool> applying = false;
std::atomic<bool> auto_applying = false; // only the automatic run, not installs from the mod list
std::mutex log_lock;
fs::path log_file;

hooks::Hook shell_execute_hook{}, shell_execute_ex_hook{};

bool launches_game(const wchar_t *file) {
    if (!file)
        return false;
    const auto name = fs::path(file).filename().wstring();
    return _wcsicmp(name.c_str(), L"SAN8RPK.exe") == 0 || _wcsicmp(name.c_str(), L"SAN8R.exe") == 0;
}

void wait_for_apply() {
    if (!applying)
        return;
    log(L"업데이트를 마칠 때까지 게임 시작을 기다립니다.");
    while (applying)
        Sleep(100);
}

HINSTANCE WINAPI shell_execute(HWND window, LPCWSTR operation, LPCWSTR file, LPCWSTR parameters, LPCWSTR directory,
                               INT show) {
    if (launches_game(file))
        wait_for_apply();
    return reinterpret_cast<decltype(&ShellExecuteW)>(shell_execute_hook.original)(window, operation, file, parameters,
                                                                                    directory, show);
}

BOOL WINAPI shell_execute_ex(SHELLEXECUTEINFOW *info) {
    if (info && launches_game(info->lpFile))
        wait_for_apply();
    return reinterpret_cast<decltype(&ShellExecuteExW)>(shell_execute_ex_hook.original)(info);
}

void hook_launch() {
    if (hooks::initialize_hooks() != 0)
        return;

    const auto attach = [](const char *name, void *detour, hooks::Hook &slot) {
        // The launcher imports shell32 itself; no loading inside DllMain.
        HMODULE shell = GetModuleHandleW(L"shell32.dll");
        void *target = shell ? reinterpret_cast<void *>(GetProcAddress(shell, name)) : nullptr;
        if (!target)
            return;

        if (auto hook = hooks::create_hook(target, detour); hook && hooks::enable_hook(*hook) == 0)
            slot = *hook;
    };

    attach("ShellExecuteW", reinterpret_cast<void *>(&shell_execute), shell_execute_hook);
    attach("ShellExecuteExW", reinterpret_cast<void *>(&shell_execute_ex), shell_execute_ex_hook);
}

bool game_running(const fs::path &game) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return game.empty();

    bool running = false;
    PROCESSENTRY32W entry{sizeof(entry)};

    for (BOOL more = Process32FirstW(snapshot, &entry); more && !running; more = Process32NextW(snapshot, &entry)) {
        if (_wcsicmp(entry.szExeFile, L"SAN8RPK.exe") != 0 && _wcsicmp(entry.szExeFile, L"SAN8R.exe") != 0)
            continue;

        if (game.empty()) { // All installations share SAVE_DATA.
            running = true;
            break;
        }

        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ProcessID);
        if (!process)
            continue;

        wchar_t path[MAX_PATH]{};
        DWORD size = MAX_PATH;
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            std::error_code error;
            running = fs::equivalent(fs::path(path).parent_path(), game, error);
        }

        CloseHandle(process);
    }

    CloseHandle(snapshot);
    return running;
}

// For testing against a pre-release: S8_UPDATER_RELEASE_URL names another release (https only;
// the manifest must still carry our signature).
std::wstring release_url() {
    wchar_t value[1024]{};
    const DWORD size = GetEnvironmentVariableW(L"S8_UPDATER_RELEASE_URL", value, static_cast<DWORD>(std::size(value)));
    if (size && size < std::size(value) &&
        std::wstring_view(value).starts_with(L"https://api.github.com/repos/KamaeL-401/"))
        return value;

    return latest_release;
}

} // namespace

std::optional<Manifest> fetch_signed_release(const std::wstring &url, ReleaseAssets &release) {
    auto body = http_get(url, small_limit);
    if (!body) {
        log(L"릴리스 확인 실패: " + body.error());
        return std::nullopt;
    }

    auto parsed = parse_release(*body);
    if (!parsed) {
        log(parsed.error());
        return std::nullopt;
    }

    release = std::move(*parsed);
    auto manifest_bytes = http_get(release.manifest_url, small_limit);
    auto signature = http_get(release.signature_url, 1024);
    if (!manifest_bytes || !signature) {
        log(L"목록 파일을 받지 못했습니다: " + release.tag);
        return std::nullopt;
    }

    if (!verify_signature(*manifest_bytes, *signature)) {
        log(L"서명이 맞지 않아 릴리스를 버립니다: " + release.tag);
        return std::nullopt;
    }

    auto manifest = parse_manifest(*manifest_bytes);
    if (!manifest) {
        log(manifest.error());
        return std::nullopt;
    }

    return std::move(*manifest);
}

namespace {
std::wstring percent_text(const Offer &offer, std::uint64_t done, std::uint64_t total) {
    return offer.mod.name + L" 받는 중  " + std::to_wstring(done >> 20) + L" / " + std::to_wstring(total >> 20) + L"MB";
}

constexpr wchar_t restarted_variable[] = L"S8_UPDATER_RESTARTED";

bool restarted() { return GetEnvironmentVariableW(restarted_variable, nullptr, 0) != 0; }

// The launcher allows one copy of itself, so the new one starts from a hidden shell after this one is gone.
bool restart_launcher() {
    wchar_t exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    const auto folder = fs::path(exe).parent_path();
    std::wstring command = L"cmd.exe /d /c ping -n 3 127.0.0.1 >nul & start \"\" /d \"" + folder.wstring() + L"\" \"" +
                           exe + L"\"";

    // The reopened launcher inherits this and never restarts again, even if the manager offer keeps coming back.
    SetEnvironmentVariableW(restarted_variable, L"1");
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, folder.c_str(),
                        &startup, &process))
        return false;

    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

// Downloads, checks and writes every offer; stops at the first failure (earlier mods stay applied,
// each one is whole on its own). With restart, a full success closes the launcher and opens it again
// so the freshly installed updater picks the rest; the game stays blocked until then.
std::wstring download_and_apply(const fs::path &game, const ReleaseAssets &release, const std::vector<Offer> &offers,
                                bool restart = false) {
    ProgressWindow window;
    const auto folder = game / L"scripts" / L"update" / L"download";
    std::error_code error;
    fs::create_directories(folder, error);
    applying = true;

    std::wstring result = L"적용했습니다. 게임을 시작하면 새 판으로 실행됩니다.";
    std::size_t done = 0;

    for (const auto &offer : offers) {
        const auto asset =
            std::ranges::find(release.assets, offer.mod.asset, &std::pair<std::string, std::wstring>::first);
        if (asset == release.assets.end()) {
            result = L"릴리스에 " + offer.mod.name + L" 압축이 없습니다.";
            break;
        }

        const auto file = folder / fs::path(std::u8string(offer.mod.asset.begin(), offer.mod.asset.end())).filename();
        auto downloaded =
            http_download(asset->second, file, offer.mod.size, [&](std::uint64_t done, std::uint64_t total) {
            window.set(percent_text(offer, done, total), total ? static_cast<int>(done * 100 / total) : 0);
            return !window.cancelled();
        });
        if (!downloaded) {
            result = downloaded.error();
            break;
        }

        window.set(offer.mod.name + L" 확인 중…", 100);
        if (auto hash = sha256_file(file); !hash || *hash != offer.mod.sha256) {
            result = offer.mod.name + L" 압축이 목록과 다릅니다. 받지 않았습니다.";
            break;
        }

        window.set(offer.mod.name + L" 적용 중…", 100);
        if (auto applied = apply_archive(game, offer, file); !applied) {
            result = applied.error() + L"\n카페 글에서 받아 주십시오.";
            break;
        }

        fs::remove(file, error);
        ++done;
    }

    if (restart && done == offers.size()) {
        window.set(L"모드매니저를 새로 깔았습니다. 실행 창을 다시 엽니다…", 100);
        log(L"모드매니저를 먼저 깔았습니다. 실행 창을 다시 열어 남은 모드를 받습니다.");
        if (restart_launcher())
            ExitProcess(0);
        result = L"모드매니저를 새로 깔았습니다. 실행 창을 닫고 다시 열면 남은 모드를 받습니다.";
    }

    applying = false;
    log(result);
    window.finish(result);

    return result;
}

void run() {
    const auto game = game_folder();
    set_log_folder(game / L"scripts" / L"update");
    remove_stale_self(game);
    if (fs::exists(game / L"scripts" / L"developer_mode")) {
        log(L"개발자 모드라 업데이트를 확인하지 않습니다.");
        return;
    }

    auto state = read_state(game);
    if (!state.enabled)
        return;

    ReleaseAssets release;
    const auto manifest = fetch_latest(release);
    if (!manifest)
        return;

    const auto offers = choose_offers(*manifest, read_installed(game, *manifest), state.skipped);
    log(L"릴리스 " + release.tag + L": 새 판 " + std::to_wstring(offers.size()) + L"개");
    if (offers.empty())
        return;

    if (game_running(game)) {
        log(L"게임이 이미 실행 중이라 이번에는 받지 않습니다.");
        return;
    }

    // 매니저 새 판이 다른 모드와 함께 오면 매니저만 먼저 깔고 실행 창을 다시 연다. 남은 모드는 새 업데이터가
    // 자기 규칙(새로 생긴 요구 모드 등)으로 다시 고른다.
    const auto manager = std::ranges::find(offers, std::string("s8.manager"),
                                           [](const Offer &offer) -> const std::string & { return offer.mod.id; });
    if (manager != offers.end() && offers.size() > 1 && !restarted()) {
        download_and_apply(game, release, {*manager}, true);
        return;
    }

    // 자동 업데이트가 켜져 있으면 묻지 않고 받는다(2026-11-29 사용자 결정). 진행 창은 그대로 띄운다.
    download_and_apply(game, release, offers);
}

DWORD WINAPI worker(void *) {
    auto_applying = true;
    try {
        run();
    } catch (const std::exception &error) {
        const std::string what = error.what();
        log(L"업데이트 중 예외: " + std::wstring(what.begin(), what.end()));
        applying = false;
    }

    auto_applying = false;
    auto_update_finished();
    return 0;
}

} // namespace

std::optional<Manifest> fetch_latest(ReleaseAssets &release) {
    const auto url = release_url();
    auto manifest = fetch_signed_release(url, release);
    if (manifest && url == latest_release) {
        auto selected = select_release_channel(game_folder(), *manifest, release);
        if (!selected) {
            log(selected.error());
            return std::nullopt;
        }
    }

    return manifest;
}

std::wstring install_offers(const fs::path &game, const ReleaseAssets &release, const std::vector<Offer> &offers) {
    return download_and_apply(game, release, offers);
}

bool is_game_running(const fs::path &game) { return game_running(game); }

bool auto_update_running() { return auto_applying; }

fs::path game_folder() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return fs::path(path).parent_path();
}

void set_log_folder(const fs::path &folder) {
    std::error_code error;
    fs::create_directories(folder, error);
    std::lock_guard guard(log_lock);
    log_file = folder / L"update.log";
}

void log(const std::wstring &line) {
    std::lock_guard guard(log_lock);
    if (log_file.empty())
        return;

    const int size =
        WideCharToMultiByte(CP_UTF8, 0, line.c_str(), static_cast<int>(line.size()), nullptr, 0, nullptr, nullptr);
    std::string text(static_cast<std::size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, line.c_str(), static_cast<int>(line.size()), text.data(), size, nullptr, nullptr);
    SYSTEMTIME now{};
    GetLocalTime(&now);

    char stamp[32]{};
    std::snprintf(stamp, sizeof(stamp), "%04d-%02d-%02d %02d:%02d:%02d ", now.wYear, now.wMonth, now.wDay, now.wHour,
                  now.wMinute, now.wSecond);
    std::ofstream(log_file, std::ios::app | std::ios::binary) << stamp << text << '\n';
}

} // namespace s8::updater

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;

    DisableThreadLibraryCalls(module);
    // Only inside the launcher: the game and the tools do not load xinput1_3, but stay safe if one does.
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (_wcsicmp(std::filesystem::path(path).filename().c_str(), L"S8R_Launcher.exe") != 0)
        return TRUE;

    s8::updater::hook_launch();
    s8::updater::start_launcher_button();
    if (HANDLE thread = CreateThread(nullptr, 0, s8::updater::worker, nullptr, 0, nullptr))
        CloseHandle(thread);

    return TRUE;
}
