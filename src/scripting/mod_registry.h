#pragma once

#include "../domain/package_version.h"
#include <cstdint>
#include <expected>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// Mod manifests, the manager state file and the selection rule. This file has
// no Windows or game dependency so the rules can be checked in isolation.
namespace s8::scripting {
  // Native: a plain DLL (no S8 API) the native loader loads at process start. It
  // cannot be stopped in a session; switching it changes the next launch.
  // Data: files only (for example a mod's large assets shipped as their own package so the
  // updater can version them apart). Nothing is loaded; the folder exists for its mod.json.
  enum class ModRuntime { Jit, Aot, Native, Data };

  using ModVersion = s8::PackageVersion;

  struct ModDependency {
    std::string id;
    ModVersion minimum;
  };

  // A game data file a mod changes while it is enabled (mod.json "gameFiles").
  // append: file is added at the end while the target is size bytes (the game's own).
  // replace: the target is swapped for file only while its MD5 is md5 (the game's own).
  // records: file holds index records (root.rdb or a list file) merged in key order
  //   into whatever the target holds now; index names the root.rdb a list file is
  //   listed in, so its entry follows the rewritten list.
  // messages: file lists message cells ({"group": {"index": "text"}}) written into
  //   the target (a zp1 message file); only cells still holding that text are put back.
  enum class GameFileKind { Append, Replace, Records, Messages, Overrides };

  struct GameFileChange {
    std::filesystem::path target; // relative to the game folder
    std::filesystem::path file;   // relative to the mod folder
    GameFileKind kind = GameFileKind::Replace;
    std::filesystem::path index;  // records only, optional
    std::uint64_t size = 0; // append: the game's own size
    std::string md5;        // replace: the game's own MD5, lowercase hex
    std::uint64_t unpacked_size = 0; // appendLz4: decoded byte count; md5 covers those bytes
    // append: nonzero lets other mods append to the same file. The data then starts at the
    // file's end (same alignment as size), and this mod's root.rdb records that point into
    // the file (locator file id == shared_file_id, offset >= size) are moved by the difference.
    std::uint16_t shared_file_id = 0;
  };

  struct ModManifest {
    std::string id;
    std::wstring name;
    std::wstring author; // optional; shown in the options screen
    ModVersion version;
    ModRuntime runtime = ModRuntime::Jit;
    std::filesystem::path directory;
    std::wstring entry; // file name inside directory
    std::wstring type;  // JIT only: the IScriptModule type name
    std::uint32_t api = 0; // required engine API version; 0 = not declared
    std::uint32_t game_build = 0; // game executable build stamp the mod targets; 0 = not declared
    std::vector<ModDependency> dependencies;
    std::vector<std::string> conflicts;
    std::vector<GameFileChange> game_files;
    // How many scene backgrounds the game should accept while game_files are in
    // place (the game's own limit is 65). 0 = not declared.
    std::uint32_t background_count = 0;
    // "addFaces": folder in the mod laid out like Documents\KoeiTecmo\SAN8R\ADD_FACE
    // (EDIT_KAO_<kind>\EDIT_KAO_<kind>_<slot>.bin.zp). Copied there before the game reads it.
    std::filesystem::path add_faces;
    // "dlcFaces": face numbers (5000~5399, 5500~5899) whose DLCFace_<n> packs the mod adds
    // through gameFiles. The manager marks them usable so the game does not swap in face 2167.
    std::vector<std::uint16_t> dlc_faces;
    std::vector<std::wstring> native_entries; // Early native components owned by a managed mod.
  };

  // scripts\mods.json: which mods are enabled and the order they load in.
  struct ModStateEntry {
    std::string id;
    bool enabled = true;
    bool operator==(const ModStateEntry &) const = default;
  };

  struct ModState {
    std::vector<ModStateEntry> mods;
    bool operator==(const ModState &) const = default;
  };

  struct SkippedMod {
    ModManifest manifest;
    std::wstring reason;
  };

  struct ModSelection {
    std::vector<ModManifest> active; // in load order
    std::vector<SkippedMod> skipped;
  };

  // The DLL a managed mod runs from. Lua mods all share the copy the manager ships in
  // scripts; one left in a mod's own folder by an older release is ignored.
  std::filesystem::path mod_assembly(const ModManifest &mod, const std::filesystem::path &scripts);

  std::optional<ModVersion> parse_mod_version(std::string_view text);
  std::expected<ModManifest, std::wstring> parse_mod_manifest(std::string_view json,
                                                              const std::filesystem::path &directory);

  std::expected<ModState, std::wstring> parse_mod_state(std::string_view json);
  std::string write_mod_state(const ModState &state);
  // Appends newly found ids (enabled) and keeps entries for absent mods, so a
  // mod that is removed for a while keeps its setting and position.
  ModState merge_mod_state(ModState state, const std::vector<ModManifest> &found);
  // Every found mod switched off: used when mods.json does not parse.
  ModState blocked_mod_state(const std::vector<ModManifest> &found);
  // The first dependency of mod listed in failed, if any.
  std::optional<std::string> failed_dependency(const ModManifest &mod, const std::vector<std::string> &failed);

  // One mod id is applied at most once: the higher version wins, and on a tie
  // JIT wins so a live-coded build replaces the shipped AOT build. Then disabled
  // mods, API and game build mismatches, unmet dependencies and conflicts are skipped, and the
  // rest is ordered by the state file with every dependency loaded first.
  // host_api 0 skips the API check, and host_build 0 the game build check.
  ModSelection select_mods(std::vector<ModManifest> candidates, const ModState &state = {},
                           std::uint32_t host_api = 0, std::uint32_t host_build = 0);
} // namespace s8::scripting
