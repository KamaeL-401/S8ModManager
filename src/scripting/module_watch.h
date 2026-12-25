#pragma once

#include <cstdint>

namespace s8::scripting {
  // Writes the DLLs in the game and what they changed (game code, import table, Direct3D tables) to
  // scripts\module_watch.txt, the run before to module_watch-prev.txt. Reads only; never restores.
  // Call once, in the game only.
  void start_module_watch(const wchar_t *game_folder);

  // The game's code is unpacked and none of our hooks are in yet: remember what it looks like.
  void note_code_ready(std::uintptr_t game);
}
