#pragma once

#include "koei_archive.h"

#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// Cell-level edits to the game's message file (0001_PK_KR/GameMsg.bin), so several
// tools can each change their own cells. No Windows or game dependency.
//
// The file is a "zp1" pack: "zp1\0", u32 unpacked size, u32 chunk size, u32 chunk
// count, u32 (stored size + 4) per chunk, padding to 0x800, then per chunk a u32
// stored size and a zlib stream, each padded to 0x80. Unpacked: u32 group count,
// (u32 offset, u32 size) per group, groups 4-byte aligned; a group is u32 entry
// count, u32 offset per entry (from the group start), entries back to back.
namespace s8::scripting {
  Bytes zlib_pack(const std::uint8_t *data, std::size_t size);
  std::optional<Bytes> zlib_unpack(const std::uint8_t *data, std::size_t size, std::size_t limit);

  struct MessageFile {
    std::vector<std::vector<Bytes>> groups;
    std::uint32_t chunk = 0;
  };

  // One cell a mod writes. index may be the group's entry count: the cell is appended.
  struct MessageEdit {
    std::uint32_t group = 0, index = 0;
    Bytes entry;
  };

  // What a cell held before an edit; before is empty when the edit appended it.
  struct MessageUndo {
    std::uint32_t group = 0, index = 0;
    Bytes entry;
    std::optional<Bytes> before;
  };

  // {"<group>": {"<index>": "plain text", ...}, ...}. Text is stored as an
  // uncoloured cell (07 07 01, UTF-16LE, 07 07 02 05 05 05).
  std::expected<std::vector<MessageEdit>, std::wstring> parse_message_edits(std::string_view json);

  std::expected<MessageFile, std::wstring> read_message_file(const Bytes &file);

  // Packs each chunk as one fixed-Huffman zlib stream (the game rejects stored blocks).
  Bytes write_message_file(const MessageFile &messages);

  // Every edit's cell holds its entry.
  bool message_edits_present(const MessageFile &messages, const std::vector<MessageEdit> &edits);

  // Writes the edits in order. Fails, leaving messages unchanged, when a group is
  // missing or an index lies past the end of its group.
  std::expected<std::vector<MessageUndo>, std::wstring> apply_message_edits(MessageFile &messages,
                                                                           const std::vector<MessageEdit> &edits);

  // Puts back each cell that still holds the edit's entry (another tool's later
  // text stays). An appended cell is removed only while it is last in its group.
  // Returns how many cells were left as they were.
  std::size_t undo_message_edits(MessageFile &messages, const std::vector<MessageUndo> &undos);

  std::string write_message_undos(const std::vector<MessageUndo> &undos);
  std::optional<std::vector<MessageUndo>> parse_message_undos(std::string_view json);
} // namespace s8::scripting
