#include "../src/scripting/game_files.h"
#include "../src/scripting/game_messages.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

// Message cells: the zp1 round trip (also over the installed game's file when it
// is there), apply and undo, and a mod's cells living beside another tool's.
namespace {
  using namespace s8::scripting;
  namespace fs = std::filesystem;

  Bytes cell(std::initializer_list<std::uint8_t> bytes) {
    return Bytes(bytes);
  }

  // The text a {"group": {"index": "A"}} edit stores.
  Bytes text(char16_t unit) {
    return Bytes{7, 7, 1, static_cast<std::uint8_t>(unit), 0, 7, 7, 2, 5, 5, 5};
  }

  MessageFile sample() {
    return {{{cell({1}), cell({2, 2})}, {}, {cell({3}), cell({4}), cell({5, 5, 5})}}, 8};
  }

  void write(const fs::path &path, const Bytes &data) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary | std::ios::trunc)
        .write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
  }

  void write(const fs::path &path, const std::string &text) {
    write(path, Bytes(text.begin(), text.end()));
  }

  Bytes read(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return Bytes(std::istreambuf_iterator<char>(file), {});
  }

  void round_trip() {
    const auto file = write_message_file(sample());
    const auto back = read_message_file(file);
    assert(back && back->groups == sample().groups && back->chunk == 8);
    assert(!read_message_file(Bytes(file.begin(), file.begin() + 0x810)));

    // The game's own file is packed by real zlib: inflate must read it exactly.
    const fs::path game = L"C:\\Program Files (x86)\\Steam\\steamapps\\common\\SAN8R\\0001_PK_KR\\GameMsg.bin";
    std::error_code error;
    if (fs::is_regular_file(game, error)) {
      const auto original = read_message_file(read(game));
      assert(original && original->groups.size() > 215);
      const auto packed = write_message_file(*original);
      const auto again = read_message_file(packed);
      assert(again && again->groups == original->groups && again->chunk == original->chunk);

      // The game crashes on a compressed chunk not smaller than the chunk itself.
      const auto chunks = packed[12] | (packed[13] << 8);
      for (int i = 0; i < chunks; ++i) {
        const auto stored = packed[16 + 4 * i] | (packed[17 + 4 * i] << 8) | (packed[18 + 4 * i] << 16);
        assert(static_cast<std::uint32_t>(stored) < original->chunk / 2);
      }

      std::printf("GameMsg.bin 다시 묶음: %zu 바이트\n", packed.size());
    }
  }

  void cells() {
    const auto edits = parse_message_edits(R"({"2": {"3": "A", "1": "B"}, "0": {"0": "C"}})");
    assert(edits && edits->size() == 3);

    // Ascending within a group, so 3 (the append) follows 1.
    assert((*edits)[0].group == 0 && (*edits)[1].group == 2 && (*edits)[1].index == 1 && (*edits)[2].index == 3);
    assert(!parse_message_edits(R"({"x": {"0": "A"}})") && !parse_message_edits(R"({"0": {"0": 1}})"));

    auto messages = sample();
    const auto undos = apply_message_edits(messages, *edits);
    assert(undos && message_edits_present(messages, *edits));
    assert(messages.groups[2].size() == 4 && messages.groups[2][3] == text(u'A') &&
        messages.groups[0][0] == text(u'C'));

    const auto saved = parse_message_undos(write_message_undos(*undos));
    assert(saved && saved->size() == 3 && !(*saved)[2].before && (*saved)[1].before == cell({4}));

    // Another tool rewrites one of our cells: that cell stays theirs.
    messages.groups[0][0] = cell({9});
    assert(undo_message_edits(messages, *saved) == 1);
    assert(messages.groups[0][0] == cell({9}) && messages.groups[2] == sample().groups[2]);

    // A cell past the end of its group, or a missing group, changes nothing.
    auto untouched = sample();
    assert(!apply_message_edits(untouched, *parse_message_edits(R"({"0": {"0": "A", "3": "B"}})")));
    assert(!apply_message_edits(untouched, *parse_message_edits(R"({"7": {"0": "A"}})")));
    assert(untouched.groups == sample().groups);
  }

  void enable(const fs::path &game, bool enabled) {
    write(game / "scripts" / "mods.json",
          std::string(R"({"version":1,"mods":[{"id":"t.cells","enabled":)") + (enabled ? "true" : "false") + "}]}");
  }

  void beside_another_tool() {
    const auto game = fs::temp_directory_path() / ("s8-game-cells-" + std::to_string(GetCurrentProcessId()));
    fs::remove_all(game);
    const auto target = game / "0001_PK_KR" / "GameMsg.bin";
    write(target, write_message_file(sample()));

    const auto mod = game / "scripts" / "mods" / "t.cells";
    write(mod / "files" / "cells.json", std::string(R"({"2": {"1": "A", "3": "B"}})"));
    write(mod / "mod.json", std::string(R"({"id":"t.cells","version":"1.0.0","runtime":"aot","entry":"x.dll",
      "gameFiles":[{"target":"0001_PK_KR/GameMsg.bin","messages":"files/cells.json"}]})"));

    enable(game, true);
    apply_game_files(game);
    assert(is_game_file_replaced(L"0001_PK_KR/GameMsg.bin"));
    auto now = read_message_file(read(target));
    assert(now && now->groups[2].size() == 4 && now->groups[2][1] == text(u'A') && now->groups[2][3] == text(u'B'));

    // Another tool (the scenario generator) writes its own cell; a second start keeps both.
    now->groups[0][1] = cell({8});
    write(target, write_message_file(*now));
    apply_game_files(game);
    now = read_message_file(read(target));
    assert(now && now->groups[0][1] == cell({8}) && now->groups[2][1] == text(u'A'));

    enable(game, false);
    apply_game_files(game);
    now = read_message_file(read(target));
    assert(now && now->groups[0][1] == cell({8}) && now->groups[2] == sample().groups[2]);
    assert(!is_game_file_replaced(L"0001_PK_KR/GameMsg.bin"));
    fs::remove_all(game);
  }
} // namespace

void game_messages() {
  round_trip();
  cells();
  beside_another_tool();
}
