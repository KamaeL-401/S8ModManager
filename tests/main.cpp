#include <cstdio>
#include <cstdlib>
#include <crtdbg.h>

void mod_selection();
void release_channels();
void battle_ai_geometry();
void game_files();
void koei_archive();
void game_messages();
void mod_saves();
void event_talk();
void officer_tabs();
void scenario_tab_bridge();
void mod_state_and_order();
void code_watch();

int main() {
  // A failed assert prints and exits; no dialog box on the desktop.
  _set_error_mode(_OUT_TO_STDERR);
  _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
  _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
  _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
  _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
  _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
  mod_selection();
  release_channels();
  battle_ai_geometry();
  game_files();
  koei_archive();
  game_messages();
  mod_saves();
  event_talk();
  officer_tabs();
  scenario_tab_bridge();
  mod_state_and_order();
  code_watch();
  std::puts("mod manager checks passed");
  return 0;
}
