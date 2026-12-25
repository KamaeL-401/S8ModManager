#pragma once

#include <cstdint>
#include <filesystem>
#include <string_view>

namespace s8::scripting {
  // Brings the game data files in line with the enabled mods' "gameFiles" and
  // returns the background limit they need (0 = leave the game's). Call before
  // the game opens its data files.
  std::uint32_t apply_game_files(const std::filesystem::path &game);

  // Loads the enabled "native" mods' DLLs in load order. Call from a thread, not
  // DllMain (loader lock). Each DLL waits for the decrypted code on its own.
  void load_native_mods(const std::filesystem::path &game);

  // Marks the enabled mods' "dlcFaces" as owned DLC faces. Call after the code is decrypted, repeatedly.
  void mark_dlc_faces(std::uintptr_t module);

  // Raises the game's scene background limit from 65 to count.
  void apply_background_count(std::uintptr_t module, std::uint32_t count);

  // True when an enabled mod replaced this game file (path as written in "gameFiles").
  bool is_game_file_replaced(const std::filesystem::path &target);
  void log_background(std::wstring_view message);
  void log_trait(std::wstring_view message);

  // Mod loading problems (manifest, state file, .NET host) go to mod_manager.log under [모드].
  void log_mods(std::wstring_view message);

  // Which save file the game just read or wrote: one log line, and scripts\last_load.txt or
  // last_save.txt holding the full path so a bug report can pick the file up.
  void note_save(const std::filesystem::path &file, bool loaded, int slot, int automatic);
} // namespace s8::scripting
