#pragma once

namespace s8::scripting {
  // Stack-scoped so a nested UI callback restores the enclosing operation.
  struct EditWindowTrace {
    EditWindowTrace(const char *stage, void *window, int slot = 0);
    ~EditWindowTrace();
    EditWindowTrace(const EditWindowTrace &) = delete;
    EditWindowTrace &operator=(const EditWindowTrace &) = delete;

    const char *stage;
    void *window;
    int slot;
    void *row = nullptr;
  private:
    EditWindowTrace *previous;
  };
  // Writes the place of a crash in game code to scripts\mod_manager.log and a dump
  // to scripts\crash-*.dmp. Call once, in the game only.
  void install_crash_report(const wchar_t *game_folder);
  void queue_renderer_slot_trace();
  // The process is ending normally (ExitProcess): the next start must not report this run.
  void mark_clean_exit();
  // A battle unit finished an action (true) or the battle ended (false); see the stall watch.
  void note_battle_progress(bool in_battle);
  // The game's run cleanup (169D100: quit or back to the title) begins (true) or returns (false).
  void note_game_cleanup(bool begin);
}
