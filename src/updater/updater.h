#pragma once

#include "../domain/package_version.h"

#include <cstdint>
#include <expected>
#include <filesystem>
#include <functional>
#include <iosfwd>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include <windows.h>

// Launcher-time updater (docs/design/Auto_Update.md). Loaded into S8R_Launcher.exe as XINPUT1_3.dll,
// it reads the latest GitHub release's signed manifest, asks the player, downloads our mods' archives
// and writes them over the game folder before the game starts.
namespace s8::updater {

using Version = s8::PackageVersion;
std::optional<Version> parse_version(std::string_view text);
std::string to_string(const Version &version);

struct ManifestMod {
    std::string id;
    std::wstring name;
    Version version;
    int api = 0;
    std::string asset;
    std::uint64_t size = 0;
    std::string sha256; // lower-case hex
    std::wstring summary;
    std::vector<std::string> remove; // game-folder relative paths to delete
    std::vector<std::string> needs; // ids that must be installed with this mod
};

struct Manifest {
    std::vector<ManifestMod> mods;
    std::wstring notice;
};

// One update the player can take: what is installed and what the release offers.
struct Offer {
    ManifestMod mod;
    Version installed;
};

// --- log.cpp
void log(const std::wstring &line);
void set_log_folder(const std::filesystem::path &folder);

// --- net.cpp (WinHTTP, follows redirects, HTTPS only)
using Progress = std::function<bool(std::uint64_t done, std::uint64_t total)>; // false cancels
std::expected<std::vector<std::uint8_t>, std::wstring> http_get(const std::wstring &url, std::uint64_t limit);
std::expected<void, std::wstring> http_download(const std::wstring &url, const std::filesystem::path &file,
                                                std::uint64_t expected_size, const Progress &progress);

struct HttpReply {
    int status = 0;
    std::string body;
};

// Any status comes back as a reply; only a failure to talk to the server is an error.
std::expected<HttpReply, std::wstring> http_post_json(const std::wstring &url, const std::string &body);
std::expected<HttpReply, std::wstring> http_post_dump(const std::wstring &url, const std::string &report,
                                                       std::istream &dump, std::uint64_t size);

// --- verify.cpp (Windows CNG)
bool verify_signature(std::span<const std::uint8_t> data, std::span<const std::uint8_t> signature);
std::expected<std::string, std::wstring> sha256_file(const std::filesystem::path &file);
std::string sha256_text(std::string_view text); // lower-case hex, empty on failure

// --- manifest.cpp
std::expected<Manifest, std::wstring> parse_manifest(std::span<const std::uint8_t> bytes);

struct ReleaseAssets {
    bool prerelease = false;
    std::wstring tag;
    std::wstring manifest_url, signature_url;
    std::vector<std::pair<std::string, std::wstring>> assets; // name -> download url
};

std::expected<ReleaseAssets, std::wstring> parse_release(std::span<const std::uint8_t> bytes);
std::optional<Manifest> fetch_signed_release(const std::wstring &url, ReleaseAssets &release);
std::expected<void, std::wstring> select_release_channel(const std::filesystem::path &game, Manifest &catalog,
                                                        ReleaseAssets &assets);

// Our installed mods' versions and engine API, read from scripts\mods\<id>\mod.json.
struct Installed {
    std::string id;
    Version version;
    int api = 0;
};

// True when the release's copy should replace the installed one: a higher version, or the same version
// rebuilt for another API (11-28 rebuilt several mods at API 23 without raising their numbers).
bool wants_update(const ManifestMod &mod, const Installed &have);
std::vector<Installed> read_installed(const std::filesystem::path &game, const Manifest &manifest);

// Applies the API rules (5장 4): returns the offers to show, or an empty list with a reason in the log.
std::vector<Offer> choose_offers(const Manifest &manifest, const std::vector<Installed> &installed,
                                 const std::vector<std::pair<std::string, std::string>> &skipped);

// --- apply.cpp
std::expected<void, std::wstring> apply_archive(const std::filesystem::path &game, const Offer &offer,
                                                const std::filesystem::path &archive);
void remove_stale_self(const std::filesystem::path &game);

// --- state.cpp (scripts\update\state.json)
struct State {
    bool enabled = true;
    std::vector<std::pair<std::string, std::string>> skipped; // id -> version skipped by the player
};

State read_state(const std::filesystem::path &game);
void write_state(const std::filesystem::path &game, const State &state);

// --- dialog.cpp
enum class Choice { Download, Skip, Later };
Choice ask(const std::vector<Offer> &offers);

// Progress window; the callbacks run on the dialog's thread.
class ProgressWindow {
public:
    ProgressWindow();
    ~ProgressWindow();
    void set(const std::wstring &text, int percent);
    bool cancelled() const;
    void finish(const std::wstring &message);

    ProgressWindow(const ProgressWindow &) = delete;
    ProgressWindow &operator=(const ProgressWindow &) = delete;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// --- entry.cpp
std::filesystem::path game_folder();
std::optional<Manifest> fetch_latest(ReleaseAssets &release);

// Downloads and applies in order with a progress window; returns the message shown at the end.
std::wstring install_offers(const std::filesystem::path &game, const ReleaseAssets &release,
                            const std::vector<Offer> &offers);
bool is_game_running(const std::filesystem::path &game);

// True while the automatic update started with the launcher is downloading or applying.
bool auto_update_running();

// --- launcher_ui.cpp
// Tells an open mod list that the automatic update ended, so it rereads what is installed.
void auto_update_finished();

// Adds the 「모드 매니저」 button to the launcher (its own thread) and opens the mod list on click.
void start_launcher_button();

// Deletes one installed mod folder after backing it up; the manager undoes its game-file changes
// at the next game start (game_files.json).
std::expected<void, std::wstring> remove_mod(const std::filesystem::path &game, const std::string &id,
                                             const Version &installed);

// --- report.cpp
// The 「버그 신고」 window: the player writes what happened, sees the masked logs, and sends them as a
// GitHub issue through our relay (tools/bug-report-worker); no login is needed.
void open_report(HWND owner);
std::string reporter_tag();
struct ReplyDraft { int number; std::string account; std::wstring text; };

std::expected<std::wstring, std::wstring> prepare_reply(ReplyDraft draft);
void start_history(HWND button);
void refresh_history();
void set_history_button(HWND button);
void open_history(HWND owner, HMODULE module);

} // namespace s8::updater
