#include "koei_archive.h"

#include <algorithm>
#include <cstring>
#include <map>

namespace s8::scripting {
  namespace {
    constexpr std::size_t list_header = 0x10;    // "PDRK0000" ...
    constexpr std::size_t list_record = 0x45;    // its IDRK header, before the payload
    constexpr std::uint8_t packed_flags = 0x50;  // at IDRK +0x2E: payload is LZ4

    template <class T> T get(const Bytes &data, std::size_t at) {
      T value{};
      std::memcpy(&value, data.data() + at, sizeof(T));
      return value;
    }

    template <class T> void put(Bytes &data, std::size_t at, T value) {
      std::memcpy(data.data() + at, &value, sizeof(T));
    }

    bool tag(const Bytes &data, std::size_t at, const char *text) {
      return data.size() >= at + 8 && std::memcmp(data.data() + at, text, 8) == 0;
    }

    struct Table {
      Bytes head;
      std::map<std::uint32_t, Bytes> records;
    };

    struct Layout {
      const char *record_tag;
      std::size_t key_at, count_at;
      std::optional<std::size_t> size_at; // header field holding head + records size
    };

    std::expected<Table, std::wstring> read_table(const Bytes &data, std::size_t head_size, const Layout &layout) {
      if (data.size() < head_size || head_size < layout.count_at + 4)
        return std::unexpected(L"색인 머리가 짧습니다.");

      Table table{{data.begin(), data.begin() + static_cast<std::ptrdiff_t>(head_size)}, {}};
      for (std::size_t at = head_size; at < data.size();) {
        if (!tag(data, at, layout.record_tag) || data.size() < at + 12)
          return std::unexpected(L"색인 항목이 어긋납니다.");

        const auto length = (static_cast<std::size_t>(get<std::uint32_t>(data, at + 8)) + 3) & ~std::size_t{3};
        if (length < layout.key_at + 4 || at + length > data.size())
          return std::unexpected(L"색인 항목 크기가 어긋납니다.");

        Bytes record(data.begin() + static_cast<std::ptrdiff_t>(at),
                     data.begin() + static_cast<std::ptrdiff_t>(at + length));
        if (!table.records.emplace(get<std::uint32_t>(record, layout.key_at), std::move(record)).second)
          return std::unexpected(L"색인에 같은 키가 두 번 있습니다.");

        at += length;
      }

      if (get<std::uint32_t>(data, layout.count_at) != table.records.size())
        return std::unexpected(L"색인 항목 수가 머리와 다릅니다.");

      return table;
    }

    Bytes write_table(const Table &table, const Layout &layout) {
      Bytes data = table.head;
      for (const auto &[key, record] : table.records)
        data.insert(data.end(), record.begin(), record.end());
      put<std::uint32_t>(data, layout.count_at, static_cast<std::uint32_t>(table.records.size()));
      if (layout.size_at)
        put<std::uint32_t>(data, *layout.size_at, static_cast<std::uint32_t>(data.size()));

      return data;
    }

    // One LZ4 block, decoded to exactly size bytes.
    std::optional<Bytes> lz4(const std::uint8_t *in, std::size_t length, std::size_t size) {
      Bytes out;
      out.reserve(size);
      std::size_t i = 0;

      const auto extend = [&](std::size_t &value) {
        for (std::uint8_t byte = 255; byte == 255;) {
          if (i >= length)
            return false;
          byte = in[i++];
          value += byte;
        }

        return true;
      };

      while (out.size() < size) {
        if (i >= length)
          return std::nullopt;

        const auto token = in[i++];
        std::size_t literal = token >> 4;
        if (literal == 15 && !extend(literal))
          return std::nullopt;
        if (i + literal > length || out.size() + literal > size)
          return std::nullopt;

        out.insert(out.end(), in + i, in + i + literal);
        i += literal;
        if (out.size() == size)
          break;
        if (i + 2 > length)
          return std::nullopt;

        const std::size_t offset = in[i] | (in[i + 1] << 8);
        i += 2;
        std::size_t match = token & 15;
        if (match == 15 && !extend(match))
          return std::nullopt;

        match += 4;
        if (offset == 0 || offset > out.size() || out.size() + match > size)
          return std::nullopt;

        for (std::size_t n = 0; n < match; ++n)
          out.push_back(out[out.size() - offset]);
      }

      return out;
    }

    const Layout root_layout{"IDRK0000", 0x24, 0x10, std::nullopt};
    const Layout list_layout{"IDOK0000", 0x0C, 0x10, 0x18};

    struct Parsed {
      Table table;
      const Layout *layout;
      bool list;
      Bytes list_head; // PDRK header and its IDRK header
    };

    std::expected<Parsed, std::wstring> parse(const Bytes &file) {
      if (tag(file, 0, "_DRK0000")) {
        if (file.size() < 12)
          return std::unexpected(L"색인 머리가 짧습니다.");

        auto table = read_table(file, get<std::uint32_t>(file, 8), root_layout);
        if (!table)
          return std::unexpected(table.error());

        return Parsed{std::move(*table), &root_layout, false, {}};
      }

      if (!tag(file, 0, "PDRK0000") || !tag(file, list_header, "IDRK0000") || file.size() < list_header + list_record)
        return std::unexpected(L"알 수 없는 색인 파일입니다.");

      Bytes head(file.begin(), file.begin() + list_header + list_record);
      const auto unpacked = get<std::uint64_t>(file, list_header + 0x18);
      const std::uint8_t *payload = file.data() + list_header + list_record;
      std::size_t length = file.size() - list_header - list_record;
      Bytes body;

      if (file[list_header + 0x2E] & packed_flags) {
        // One chunk: u16 LZ4 block length, 8 bytes we have no use for, the block,
        // then 2 more bytes (measured on the game's list file).
        const std::size_t block = length < 10 ? 0 : get<std::uint16_t>(file, list_header + list_record);
        if (block == 0 || block > length - 10)
          return std::unexpected(L"압축된 목록 파일의 모양을 모릅니다.");

        auto decoded = lz4(payload + 10, block, static_cast<std::size_t>(unpacked));
        if (!decoded)
          return std::unexpected(L"압축된 목록 파일을 풀지 못했습니다.");

        body = std::move(*decoded);
      } else {
        if (length != unpacked)
          return std::unexpected(L"목록 파일 크기가 머리와 다릅니다.");
        body.assign(payload, payload + length);
      }

      if (!tag(body, 0, "_DOK0000") || body.size() < 0x1C)
        return std::unexpected(L"목록 파일 안의 표 머리가 없습니다.");

      auto table = read_table(body, get<std::uint32_t>(body, 8), list_layout);
      if (!table)
        return std::unexpected(table.error());

      return Parsed{std::move(*table), &list_layout, true, std::move(head)};
    }

    std::expected<std::vector<Bytes>, std::wstring> split(const Bytes &records, const Layout &layout) {
      std::vector<Bytes> out;
      for (std::size_t at = 0; at < records.size();) {
        if (!tag(records, at, layout.record_tag) || records.size() < at + 12)
          return std::unexpected(L"모드의 항목 파일이 이 색인의 모양이 아닙니다.");

        const auto length = (static_cast<std::size_t>(get<std::uint32_t>(records, at + 8)) + 3) & ~std::size_t{3};
        if (length < layout.key_at + 4 || at + length > records.size())
          return std::unexpected(L"모드의 항목 크기가 어긋납니다.");

        out.emplace_back(records.begin() + static_cast<std::ptrdiff_t>(at),
                         records.begin() + static_cast<std::ptrdiff_t>(at + length));
        at += length;
      }

      if (out.empty())
        return std::unexpected(L"모드의 항목 파일이 비었습니다.");

      return out;
    }
  } // namespace

  std::optional<Bytes> decode_lz4_block(const Bytes &block, std::size_t size) {
    return lz4(block.data(), block.size(), size);
  }

  std::expected<RecordsState, std::wstring> records_state(const Bytes &file, const Bytes &records) {
    auto parsed = parse(file);
    if (!parsed)
      return std::unexpected(parsed.error());

    auto mine = split(records, *parsed->layout);
    if (!mine)
      return std::unexpected(mine.error());

    std::size_t present = 0;
    for (const auto &record : *mine) {
      const auto found = parsed->table.records.find(get<std::uint32_t>(record, parsed->layout->key_at));
      if (found == parsed->table.records.end())
        continue;
      if (found->second != record)
        return RecordsState::Conflict;

      ++present;
    }

    if (present == 0)
      return RecordsState::Absent;

    return present == mine->size() ? RecordsState::Present : RecordsState::Conflict;
  }

  std::expected<Bytes, std::wstring> existing_records(const Bytes &file, const Bytes &records) {
    auto parsed = parse(file);
    if (!parsed)
      return std::unexpected(parsed.error());

    auto mine = split(records, *parsed->layout);
    if (!mine)
      return std::unexpected(mine.error());

    Bytes out;
    for (const auto &record : *mine) {
      const auto found = parsed->table.records.find(get<std::uint32_t>(record, parsed->layout->key_at));
      if (found == parsed->table.records.end())
        return std::unexpected(L"덮을 항목이 색인에 없습니다.");
      out.insert(out.end(), found->second.begin(), found->second.end());
    }

    return out;
  }

  std::expected<ArchiveEdit, std::wstring> edit_records(const Bytes &file, const Bytes &records, bool add) {
    auto parsed = parse(file);
    if (!parsed)
      return std::unexpected(parsed.error());

    auto mine = split(records, *parsed->layout);
    if (!mine)
      return std::unexpected(mine.error());

    for (auto &record : *mine) {
      const auto key = get<std::uint32_t>(record, parsed->layout->key_at);
      if (add)
        parsed->table.records.insert_or_assign(key, std::move(record));
      else if (const auto found = parsed->table.records.find(key);
               found != parsed->table.records.end() && found->second == record)
        parsed->table.records.erase(found);
    }

    auto body = write_table(parsed->table, *parsed->layout);
    if (!parsed->list)
      return ArchiveEdit{std::move(body), std::nullopt};

    // Written back unpacked, as the season-background package does; the game
    // reads both forms.
    Bytes out = parsed->list_head;
    put<std::uint64_t>(out, list_header + 0x08, list_record + body.size());
    put<std::uint64_t>(out, list_header + 0x10, body.size());
    put<std::uint64_t>(out, list_header + 0x18, body.size());
    out[list_header + 0x2E] &= static_cast<std::uint8_t>(~packed_flags);
    out.insert(out.end(), body.begin(), body.end());

    const IndexUpdate index{get<std::uint32_t>(out, list_header + 0x24), body.size(),
                            static_cast<std::uint32_t>(out.size() - list_header)};
    return ArchiveEdit{std::move(out), index};
  }

  std::expected<Bytes, std::wstring> update_index(const Bytes &root, const IndexUpdate &update) {
    auto parsed = parse(root);
    if (!parsed || parsed->list)
      return std::unexpected(parsed ? L"root.rdb 가 아닙니다." : parsed.error());

    const auto found = parsed->table.records.find(update.key);
    if (found == parsed->table.records.end())
      return std::unexpected(L"root.rdb 에 목록 파일 항목이 없습니다.");

    auto &record = found->second;
    const auto size = get<std::uint32_t>(record, 8);
    if (size < 0x30 || size > record.size())
      return std::unexpected(L"목록 파일 항목의 모양을 모릅니다.");

    put<std::uint64_t>(record, 0x18, update.unpacked);
    record[0x2E] &= static_cast<std::uint8_t>(~packed_flags);
    put<std::uint32_t>(record, size - 7, update.stored);

    return write_table(parsed->table, *parsed->layout);
  }
} // namespace s8::scripting
