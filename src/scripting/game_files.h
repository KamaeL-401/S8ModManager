#pragma once

#include <cstdint>
#include <filesystem>
#include <string_view>

namespace s8::scripting {
  // Brings the game data files in line with the enabled mods' "gameFiles" and
  // returns the background limit they need (0 = leave the game's). Call before
  // the game opens its data files.
  std::uint32_t apply_game_files(const std::filesystem::path &game);

  // Raises the game's scene background limit from 65 to count.
  void apply_background_count(std::uintptr_t module, std::uint32_t count);
  bool has_title_story_messages();
  void log_background(std::wstring_view message);
  void log_trait(std::wstring_view message);
} // namespace s8::scripting
