#pragma once

namespace s8::scripting {
  // Writes the place of a crash in game code to scripts\mod_manager.log and a dump
  // to scripts\crash-*.dmp. Call once, in the game only.
  void install_crash_report(const wchar_t *game_folder);
  // The process is ending normally (ExitProcess): the next start must not report this run.
  void mark_clean_exit();
}
