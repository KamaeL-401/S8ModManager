#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <vector>

// The game's data indexes, as read from root.rdb and the list files beside it.
// No Windows or game dependency, so the rules can be checked in isolation.
//
// Both are a header followed by records sorted by a 32-bit key:
//   root.rdb   "_DRK0000" header (count at +0x10), "IDRK0000" records, key at +0x24
//   list file  "PDRK0000" + one "IDRK0000" header (+0x45), whose payload, LZ4-compressed
//              when flag 0x50 at +0x2E is set, is "_DOK0000" (count +0x10, size +0x18)
//              followed by "IDOK0000" records, key at +0x0C
// Every record carries its own size at +0x08 and is padded to 4 bytes.
namespace s8::scripting {
  using Bytes = std::vector<std::uint8_t>;
  std::optional<Bytes> decode_lz4_block(const Bytes &block, std::size_t size);

  // What root.rdb must learn after a list file is rewritten: the list's own entry.
  struct IndexUpdate {
    std::uint32_t key = 0;
    std::uint64_t unpacked = 0; // list payload size
    std::uint32_t stored = 0;   // list file size - 0x10
  };

  struct ArchiveEdit {
    Bytes file;
    std::optional<IndexUpdate> index;
  };

  enum class RecordsState { Absent, Present, Conflict };

  // records: the records to add, back to back. Present = every one is already in
  // file byte for byte; Conflict = some key is there with other bytes, or only
  // part of them are there.
  std::expected<RecordsState, std::wstring> records_state(const Bytes &file, const Bytes &records);

  // The records file now holds under the same keys, back to back; an error when a key is missing.
  // An "overrides" change keeps them to put back.
  std::expected<Bytes, std::wstring> existing_records(const Bytes &file, const Bytes &records);

  // Adds the records in key order, or removes those keys when add is false.
  // A list file comes back uncompressed, with the root.rdb entry to update.
  std::expected<ArchiveEdit, std::wstring> edit_records(const Bytes &file, const Bytes &records, bool add);

  std::expected<Bytes, std::wstring> update_index(const Bytes &root, const IndexUpdate &update);
} // namespace s8::scripting
