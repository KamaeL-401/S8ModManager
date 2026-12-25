#include "../src/scripting/koei_archive.h"

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>

using namespace s8::scripting;

namespace {
  void put32(Bytes &data, std::size_t at, std::uint32_t value) { std::memcpy(data.data() + at, &value, 4); }
  void put64(Bytes &data, std::size_t at, std::uint64_t value) { std::memcpy(data.data() + at, &value, 8); }

  Bytes record(const char *tag, std::size_t length, std::size_t key_at, std::uint32_t key, std::uint8_t fill) {
    Bytes r(length, fill);
    std::memcpy(r.data(), tag, 8);
    put32(r, 8, static_cast<std::uint32_t>(length));
    put32(r, key_at, key);

    return r;
  }

  Bytes root(std::initializer_list<Bytes> records) {
    Bytes data(0x20, 0);
    std::memcpy(data.data(), "_DRK0000", 8);
    put32(data, 8, 0x20);
    put32(data, 0x10, static_cast<std::uint32_t>(records.size()));
    for (const auto &r : records)
      data.insert(data.end(), r.begin(), r.end());

    return data;
  }

  Bytes join(std::initializer_list<Bytes> parts) {
    Bytes data;
    for (const auto &p : parts)
      data.insert(data.end(), p.begin(), p.end());
    return data;
  }

  Bytes read(const std::filesystem::path &path) {
    std::ifstream file(path, std::ios::binary);
    return Bytes(std::istreambuf_iterator<char>(file), {});
  }
} // namespace

void koei_archive() {
  // root.rdb: records go in key order, come out again, and a clash is refused.
  const auto a = record("IDRK0000", 0x30, 0x24, 10, 1), c = record("IDRK0000", 0x30, 0x24, 30, 3);
  const auto b = record("IDRK0000", 0x30, 0x24, 20, 2);
  const auto game = root({a, c});
  assert(records_state(game, b) == RecordsState::Absent);

  const auto added = edit_records(game, b, true);
  assert(added && added->file == root({a, b, c}) && !added->index);
  assert(records_state(added->file, b) == RecordsState::Present);
  assert(records_state(added->file, join({b, record("IDRK0000", 0x30, 0x24, 40, 4)})) == RecordsState::Conflict);
  assert(records_state(game, record("IDRK0000", 0x30, 0x24, 10, 9)) == RecordsState::Conflict);
  assert(edit_records(added->file, b, false)->file == game);
  assert(!records_state(Bytes{1, 2, 3}, b));

  // Overrides: an existing key is replaced, the old record comes back from what was kept.
  const auto a2 = record("IDRK0000", 0x30, 0x24, 10, 7);
  const auto kept = existing_records(game, a2);
  assert(kept && *kept == a);
  const auto overridden = edit_records(game, a2, true);
  assert(overridden && overridden->file == root({a2, c}));
  assert(records_state(overridden->file, a2) == RecordsState::Present);
  assert(edit_records(overridden->file, *kept, true)->file == game);
  assert(!existing_records(game, b));

  // A list file: rewritten unpacked, and root.rdb learns its new sizes.
  Bytes table(0x1C, 0);
  std::memcpy(table.data(), "_DOK0000", 8);
  put32(table, 8, 0x1C);
  put32(table, 0x10, 1);

  const auto x = record("IDOK0000", 0x48, 0x0C, 5, 7), y = record("IDOK0000", 0x48, 0x0C, 6, 8);
  table.insert(table.end(), x.begin(), x.end());
  put32(table, 0x18, static_cast<std::uint32_t>(table.size()));
  Bytes list(0x10 + 0x45, 0);
  std::memcpy(list.data(), "PDRK0000", 8);
  std::memcpy(list.data() + 0x10, "IDRK0000", 8);
  put64(list, 0x10 + 0x18, table.size());
  put32(list, 0x10 + 0x24, 99);
  list.insert(list.end(), table.begin(), table.end());

  const auto listed = edit_records(list, y, true);
  assert(listed && listed->index && listed->index->key == 99 && listed->index->unpacked == table.size() + 0x48 &&
         listed->index->stored == listed->file.size() - 0x10);
  assert(records_state(listed->file, y) == RecordsState::Present);
  auto entry = record("IDRK0000", 0x54, 0x24, 99, 0);
  put32(entry, 8, 0x52);

  const auto indexed = update_index(root({entry}), *listed->index);
  assert(indexed);

  // The real season-background files, when this machine has them: merging the
  // mod's records into the game's own index and list gives the package's files.
  if (const char *folder = std::getenv("S8_ARCHIVE_FIXTURES")) {
    const std::filesystem::path f = folder;
    const auto list_edit = edit_records(read(f / "game_list.fdata"), read(f / "list.records"), true);
    assert(list_edit && list_edit->file == read(f / "pack_list.fdata"));
    auto root_now = update_index(read(f / "game_root.rdb"), *list_edit->index);
    assert(root_now);

    const auto root_edit = edit_records(*root_now, read(f / "root.records"), true);
    assert(root_edit && root_edit->file == read(f / "pack_root.rdb"));

    // And taking them out leaves an index the game can read with none of them.
    assert(records_state(edit_records(root_edit->file, read(f / "root.records"), false)->file,
                         read(f / "root.records")) == RecordsState::Absent);
  }
}
