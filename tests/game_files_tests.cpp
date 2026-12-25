#include "../src/scripting/game_files.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <cassert>
#include <fstream>
#include <sstream>
#include <string>

// apply_game_files over a fake game folder: append and replace go in when the
// mod is enabled, come out when it is switched off, and a file that is neither
// the game's nor ours is left alone.
namespace {
  namespace fs = std::filesystem;

  void write(const fs::path &path, const std::string &text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary | std::ios::trunc) << text;
  }

  std::string read(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    std::ostringstream content;
    content << file.rdbuf();

    return content.str();
  }

  void enable(const fs::path &game, bool enabled) {
    write(game / "scripts" / "mods.json",
          std::string(R"({"version":1,"mods":[{"id":"t.files","enabled":)") + (enabled ? "true" : "false") + "}]}");
  }
} // namespace

void game_files() {
  const auto game = fs::temp_directory_path() / ("s8-game-files-" + std::to_string(GetCurrentProcessId()));
  fs::remove_all(game);
  write(game / "0002" / "pack.fdata", "GAME");
  write(game / "0002" / "root.rdb", "abc"); // MD5 900150983cd24fb0d6963f7d28e17f72

  const auto mod = game / "scripts" / "mods" / "t.files";
  write(mod / "files" / "extra.bin", "-EXTRA");
  write(mod / "files" / "root.rdb", "OURS");
  write(mod / "mod.json", R"({"id":"t.files","version":"1.0.0","runtime":"aot","entry":"x.dll","backgroundCount":99,
    "gameFiles":[{"target":"0002/pack.fdata","append":"files/extra.bin","size":4},
                 {"target":"0002/root.rdb","replace":"files/root.rdb","md5":"900150983cd24fb0d6963f7d28e17f72"}]})");

  enable(game, true);
  assert(s8::scripting::apply_game_files(game) == 99);
  assert(read(game / "0002" / "pack.fdata") == "GAME-EXTRA" && read(game / "0002" / "root.rdb") == "OURS");

  // A second start finds everything in place and changes nothing.
  assert(s8::scripting::apply_game_files(game) == 99);
  assert(read(game / "0002" / "pack.fdata") == "GAME-EXTRA");

  enable(game, false);
  assert(s8::scripting::apply_game_files(game) == 0);
  assert(read(game / "0002" / "pack.fdata") == "GAME" && read(game / "0002" / "root.rdb") == "abc");

  // A changed game file (another tool, a game update) is never touched.
  write(game / "0002" / "root.rdb", "other");
  enable(game, true);
  assert(s8::scripting::apply_game_files(game) == 0);
  assert(read(game / "0002" / "pack.fdata") == "GAME" && read(game / "0002" / "root.rdb") == "other");

  fs::remove_all(game);
}
