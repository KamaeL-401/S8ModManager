#include "game_messages.h"

#include "../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"

#include <algorithm>
#include <array>
#include <charconv>

namespace s8::scripting {
  namespace {
    constexpr std::uint32_t max_unpacked = 96u << 20; // the game's message file unpacks to about 10 MB

    std::uint32_t read32(const Bytes &data, std::size_t at) {
      return data[at] | (data[at + 1] << 8) | (data[at + 2] << 16) | (static_cast<std::uint32_t>(data[at + 3]) << 24);
    }

    void put32(Bytes &data, std::size_t at, std::uint32_t value) {
      for (int i = 0; i < 4; ++i)
        data[at + i] = static_cast<std::uint8_t>(value >> (8 * i));
    }

    void push32(Bytes &data, std::uint32_t value) {
      data.resize(data.size() + 4);
      put32(data, data.size() - 4, value);
    }

    void pad(Bytes &data, std::size_t alignment) {
      data.resize((data.size() + alignment - 1) / alignment * alignment);
    }

    // RFC 1951 length and distance codes: base value and extra bits per code.
    constexpr int length_base[29]{3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27,
                                  31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
    constexpr int length_extra[29]{0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5,
        5, 5, 5, 0};

    constexpr int distance_base[30]{1,    2,    3,    4,    5,    7,     9,     13,    17,  25,
                                    33,   49,   65,   97,   129,  193,   257,   385,   513, 769,
                                    1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};

    constexpr int distance_extra[30]{0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11,
        12, 12, 13, 13};

    // RFC 1951 inflate, after zlib's "puff". Returns nothing on any malformed stream.
    class Inflater {
    public:
      Inflater(const std::uint8_t *data, std::size_t size, std::size_t limit) : in_(data), size_(size), limit_(limit) {}

      std::optional<Bytes> run() {
        int last = 0;
        do {
          last = bits(1);
          const int type = bits(2);
          const bool ok = type == 0 ? stored() : type == 1 ? fixed() : type == 2 ? dynamic() : false;
          if (!ok || failed_)
            return std::nullopt;
        } while (!last);

        return std::move(out_);
      }

      std::size_t consumed() const { return at_; }

    private:
      struct Huffman {
        std::array<short, 16> count{};
        std::array<short, 288> symbol{};
      };

      int bits(int need) {
        long value = bit_buffer_;
        while (bit_count_ < need) {
          if (at_ >= size_) {
            failed_ = true;
            return 0;
          }

          value |= static_cast<long>(in_[at_++]) << bit_count_;
          bit_count_ += 8;
        }

        bit_buffer_ = static_cast<int>(value >> need);
        bit_count_ -= need;
        return static_cast<int>(value & ((1L << need) - 1));
      }

      bool stored() {
        bit_buffer_ = 0;
        bit_count_ = 0;
        if (at_ + 4 > size_)
          return false;

        const unsigned length = in_[at_] | (in_[at_ + 1] << 8);
        const unsigned check = in_[at_ + 2] | (in_[at_ + 3] << 8);
        at_ += 4;
        if (length != (~check & 0xffff) || at_ + length > size_ || out_.size() + length > limit_)
          return false;

        out_.insert(out_.end(), in_ + at_, in_ + at_ + length);
        at_ += length;
        return true;
      }

      int decode(const Huffman &table) {
        int code = 0, first = 0, index = 0;
        for (int length = 1; length < 16; ++length) {
          code |= bits(1);
          const int count = table.count[length];
          if (code - count < first)
            return table.symbol[index + (code - first)];

          index += count;
          first += count;
          first <<= 1;
          code <<= 1;
        }

        failed_ = true;
        return -1;
      }

      // 0 = complete, positive = incomplete (allowed only for a single code), negative = over-subscribed.
      static int build(Huffman &table, const short *lengths, int n) {
        table.count.fill(0);
        for (int symbol = 0; symbol < n; ++symbol)
          ++table.count[lengths[symbol]];
        if (table.count[0] == n)
          return 0;

        int left = 1;
        for (int length = 1; length < 16; ++length) {
          left <<= 1;
          left -= table.count[length];
          if (left < 0)
            return left;
        }

        std::array<short, 16> offsets{};
        for (int length = 1; length < 15; ++length)
          offsets[length + 1] = static_cast<short>(offsets[length] + table.count[length]);
        for (int symbol = 0; symbol < n; ++symbol)
          if (lengths[symbol])
            table.symbol[offsets[lengths[symbol]]++] = static_cast<short>(symbol);

        return left;
      }

      bool codes(const Huffman &lengths, const Huffman &distances) {
        for (;;) {
          int symbol = decode(lengths);
          if (failed_ || symbol < 0)
            return false;
          if (symbol < 256) {
            if (out_.size() >= limit_)
              return false;
            out_.push_back(static_cast<std::uint8_t>(symbol));
          } else if (symbol == 256) {
            return true;
          } else {
            symbol -= 257;
            if (symbol >= 29)
              return false;

            const int length = length_base[symbol] + bits(length_extra[symbol]);
            const int code = decode(distances);
            if (failed_ || code < 0 || code >= 30)
              return false;

            const std::size_t distance = distance_base[code] + bits(distance_extra[code]);
            if (failed_ || distance > out_.size() || out_.size() + length > limit_)
              return false;

            for (int i = 0; i < length; ++i)
              out_.push_back(out_[out_.size() - distance]);
          }
        }
      }

      bool fixed() {
        static const auto tables = [] {
          std::pair<Huffman, Huffman> result;
          short lengths[288];
          std::fill(lengths, lengths + 144, short{8});
          std::fill(lengths + 144, lengths + 256, short{9});
          std::fill(lengths + 256, lengths + 280, short{7});
          std::fill(lengths + 280, lengths + 288, short{8});
          build(result.first, lengths, 288);

          std::fill(lengths, lengths + 30, short{5});
          build(result.second, lengths, 30);
          return result;
        }();
        return codes(tables.first, tables.second);
      }

      bool dynamic() {
        static constexpr short order[19]{16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
        const int literal_count = bits(5) + 257, distance_count = bits(5) + 1, code_count = bits(4) + 4;
        if (failed_ || literal_count > 286 || distance_count > 30)
          return false;

        short lengths[320]{};
        for (int i = 0; i < code_count; ++i)
          lengths[order[i]] = static_cast<short>(bits(3));
        Huffman length_codes, literal_codes, distance_codes;
        if (build(length_codes, lengths, 19) != 0)
          return false;

        for (int i = 0; i < literal_count + distance_count;) {
          int symbol = decode(length_codes);
          if (failed_ || symbol < 0)
            return false;

          if (symbol < 16) {
            lengths[i++] = static_cast<short>(symbol);
            continue;
          }

          short value = 0;
          int repeat = 0;
          if (symbol == 16) {
            if (i == 0)
              return false;
            value = lengths[i - 1];
            repeat = 3 + bits(2);
          } else {
            repeat = symbol == 17 ? 3 + bits(3) : 11 + bits(7);
          }

          if (failed_ || i + repeat > literal_count + distance_count)
            return false;

          while (repeat--)
            lengths[i++] = value;
        }

        if (lengths[256] == 0)
          return false;

        const int literal_left = build(literal_codes, lengths, literal_count);
        if (literal_left < 0 || (literal_left > 0 && literal_count - literal_codes.count[0] != 1))
          return false;

        const int distance_left = build(distance_codes, lengths + literal_count, distance_count);
        if (distance_left < 0 || (distance_left > 0 && distance_count - distance_codes.count[0] != 1))
          return false;

        return codes(literal_codes, distance_codes);
      }

      const std::uint8_t *in_;
      std::size_t size_, limit_, at_ = 0;
      int bit_buffer_ = 0, bit_count_ = 0;
      bool failed_ = false;
      Bytes out_;
    };

    std::uint32_t adler32(const std::uint8_t *data, std::size_t size) {
      std::uint32_t a = 1, b = 0;
      for (std::size_t i = 0; i < size; ++i) {
        a = (a + data[i]) % 65521;
        b = (b + a) % 65521;
      }

      return (b << 16) | a;
    }

  } // namespace

  std::optional<Bytes> zlib_unpack(const std::uint8_t *data, std::size_t size, std::size_t limit) {
    if (size < 6 || (data[0] & 0x0f) != 8 || ((data[0] << 8) | data[1]) % 31 != 0 || (data[1] & 0x20))
      return std::nullopt;

    Inflater inflater(data + 2, size - 6, limit);
    auto out = inflater.run();
    if (!out)
      return std::nullopt;

    const std::size_t end = 2 + inflater.consumed();
    if (end + 4 > size)
      return std::nullopt;

    const std::uint32_t stored = (data[end] << 24) | (data[end + 1] << 16) | (data[end + 2] << 8) | data[end + 3];
    if (stored != adler32(out->data(), out->size()))
      return std::nullopt;

    return out;
  }

  namespace {
    class BitWriter {
    public:
      explicit BitWriter(Bytes &out) : out_(out) {}

      void put(std::uint32_t value, int count) { // least significant bit first
        buffer_ |= static_cast<std::uint64_t>(value) << filled_;
        filled_ += count;

        while (filled_ >= 8) {
          out_.push_back(static_cast<std::uint8_t>(buffer_));
          buffer_ >>= 8;
          filled_ -= 8;
        }
      }

      void code(std::uint32_t value, int count) { // Huffman codes go most significant bit first
        std::uint32_t reversed = 0;
        for (int i = 0; i < count; ++i)
          reversed |= ((value >> i) & 1) << (count - 1 - i);
        put(reversed, count);
      }

      void flush() {
        if (filled_)
          put(0, 8 - filled_);
      }

    private:
      Bytes &out_;
      std::uint64_t buffer_ = 0;
      int filled_ = 0;
    };

    void literal(BitWriter &bits, int symbol) { // the fixed literal/length code (RFC 1951 3.2.6)
      if (symbol < 144)
        bits.code(0x30 + symbol, 8);
      else if (symbol < 256)
        bits.code(0x190 + symbol - 144, 9);
      else if (symbol < 280)
        bits.code(symbol - 256, 7);
      else
        bits.code(0xc0 + symbol - 280, 8);
    }

    // One fixed-Huffman block with greedy LZ77 matching. The game's reader holds a
    // compressed chunk in a buffer no larger than the chunk itself, so stored
    // (uncompressed) blocks, which are slightly larger, crash it.
  } // namespace

  Bytes zlib_pack(const std::uint8_t *data, std::size_t size) {
    constexpr std::size_t window = 32768, min_match = 3, max_match = 258, chain_limit = 64;
    constexpr std::uint32_t hash_bits = 15;
    Bytes out{0x78, 0x01};
    BitWriter bits(out);
    bits.put(1, 1); // last block
    bits.put(1, 2); // fixed codes

    std::vector<std::int64_t> head(std::size_t{1} << hash_bits, -1), previous(window, -1);
    const auto hash = [&](std::size_t at) {
      return ((data[at] << 10) ^ (data[at + 1] << 5) ^ data[at + 2]) & ((1u << hash_bits) - 1);
    };

    const auto insert = [&](std::size_t at) {
      if (at + min_match > size)
        return;

      const auto key = hash(at);
      previous[at % window] = head[key];
      head[key] = static_cast<std::int64_t>(at);
    };

    for (std::size_t at = 0; at < size;) {
      std::size_t best = 0, distance = 0;
      if (at + min_match <= size) {
        auto candidate = head[hash(at)];
        for (std::size_t tries = 0; candidate >= 0 && tries < chain_limit; ++tries) {
          const auto from = static_cast<std::size_t>(candidate);
          if (at - from > window - 1)
            break;

          const auto limit = std::min(max_match, size - at);
          std::size_t length = 0;
          while (length < limit && data[from + length] == data[at + length])
            ++length;
          if (length > best) {
            best = length;
            distance = at - from;
            if (length == limit)
              break;
          }

          candidate = previous[from % window];
        }
      }

      if (best < min_match) {
        literal(bits, data[at]);
        insert(at++);
        continue;
      }

      int code = 28;
      while (length_base[code] > static_cast<int>(best))
        --code;
      literal(bits, 257 + code);
      bits.put(static_cast<std::uint32_t>(best - length_base[code]), length_extra[code]);
      code = 29;
      while (distance_base[code] > static_cast<int>(distance))
        --code;
      bits.code(code, 5);
      bits.put(static_cast<std::uint32_t>(distance - distance_base[code]), distance_extra[code]);
      for (std::size_t i = 0; i < best; ++i)
        insert(at + i);
      at += best;
    }

    literal(bits, 256);
    bits.flush();
    const auto check = adler32(data, size);
    for (int shift = 24; shift >= 0; shift -= 8)
      out.push_back(static_cast<std::uint8_t>(check >> shift));

    return out;
  }

  namespace {
    Bytes text_entry(const std::u16string &text) {
      Bytes entry{7, 7, 1};
      for (const char16_t unit : text) {
        entry.push_back(static_cast<std::uint8_t>(unit));
        entry.push_back(static_cast<std::uint8_t>(unit >> 8));
      }

      entry.insert(entry.end(), {7, 7, 2, 5, 5, 5});
      return entry;
    }

    std::optional<std::u16string> utf16(std::string_view text) {
      std::u16string out;
      for (std::size_t i = 0; i < text.size();) {
        const auto lead = static_cast<unsigned char>(text[i]);
        const int extra = lead < 0x80 ? 0 : (lead >> 5) == 6 ? 1 : (lead >> 4) == 14 ? 2 : (lead >> 3) == 30 ? 3 : -1;
        if (extra < 0 || i + extra >= text.size() + (extra == 0))
          return std::nullopt;

        char32_t code = extra == 0 ? lead : lead & (0x3f >> extra);
        for (int k = 1; k <= extra; ++k) {
          const auto next = static_cast<unsigned char>(text[i + k]);
          if ((next & 0xc0) != 0x80)
            return std::nullopt;
          code = (code << 6) | (next & 0x3f);
        }

        i += extra + 1;
        if (code >= 0x10000) {
          code -= 0x10000;
          out.push_back(static_cast<char16_t>(0xd800 + (code >> 10)));
          out.push_back(static_cast<char16_t>(0xdc00 + (code & 0x3ff)));
        } else {
          out.push_back(static_cast<char16_t>(code));
        }
      }

      return out;
    }

    std::optional<std::uint32_t> number(std::string_view text) {
      std::uint32_t value = 0;
      const auto [next, error] = std::from_chars(text.data(), text.data() + text.size(), value);
      if (text.empty() || error != std::errc{} || next != text.data() + text.size())
        return std::nullopt;

      return value;
    }

    std::string hex(const Bytes &data) {
      static constexpr char digits[] = "0123456789abcdef";
      std::string text;

      for (const auto byte : data) {
        text += digits[byte >> 4];
        text += digits[byte & 15];
      }

      return text;
    }

    std::optional<Bytes> unhex(const std::string &text) {
      if (text.size() % 2)
        return std::nullopt;

      Bytes data;
      for (std::size_t i = 0; i < text.size(); i += 2) {
        std::uint8_t byte = 0;
        const auto [next, error] = std::from_chars(text.data() + i, text.data() + i + 2, byte, 16);
        if (error != std::errc{} || next != text.data() + i + 2)
          return std::nullopt;

        data.push_back(byte);
      }

      return data;
    }
  } // namespace

  std::expected<std::vector<MessageEdit>, std::wstring> parse_message_edits(std::string_view json) {
    const wchar_t *shape = L"글 칸 파일은 {\"그룹 번호\": {\"칸 번호\": \"글\"}} 형식이어야 합니다.";
    const auto root = nlohmann::json::parse(json, nullptr, false);
    if (root.is_discarded() || !root.is_object())
      return std::unexpected(shape);

    std::vector<MessageEdit> edits;
    for (const auto &[group_key, cells] : root.items()) {
      const auto group = number(group_key);
      if (!group || !cells.is_object())
        return std::unexpected(shape);

      std::vector<MessageEdit> in_group;
      for (const auto &[index_key, text] : cells.items()) {
        const auto index = number(index_key);
        const auto units = text.is_string() ? utf16(text.get<std::string>()) : std::nullopt;
        if (!index || !units)
          return std::unexpected(shape);

        in_group.push_back({*group, *index, text_entry(*units)});
      }

      // Ascending, so cells appended at the end follow one another.
      std::ranges::sort(in_group, {}, &MessageEdit::index);
      edits.insert(edits.end(), in_group.begin(), in_group.end());
    }

    return edits;
  }

  std::expected<MessageFile, std::wstring> read_message_file(const Bytes &file) {
    const auto bad = [](const wchar_t *what) { return std::unexpected(std::wstring(L"글 파일: ") + what); };
    if (file.size() < 16 || file[0] != 'z' || file[1] != 'p' || file[2] != '1' || file[3] != 0)
      return bad(L"zp1 묶음이 아닙니다.");

    const auto total = read32(file, 4), chunk = read32(file, 8), count = read32(file, 12);
    if (total > max_unpacked || chunk == 0 || 16ull + 4ull * count > file.size())
      return bad(L"머리가 올바르지 않습니다.");

    Bytes raw;
    std::size_t at = (16 + 4 * static_cast<std::size_t>(count) + 0x7ff) & ~std::size_t{0x7ff};

    for (std::uint32_t i = 0; i < count; ++i) {
      if (at + 4 > file.size() || at + 4 + read32(file, at) > file.size())
        return bad(L"조각이 잘렸습니다.");

      const auto stored = read32(file, at);
      auto part = zlib_unpack(file.data() + at + 4, stored, total - raw.size());
      if (!part)
        return bad(L"조각을 풀지 못했습니다.");

      raw.insert(raw.end(), part->begin(), part->end());
      at = (at + 4 + stored + 0x7f) & ~std::size_t{0x7f};
    }

    if (raw.size() != total || raw.size() < 4)
      return bad(L"풀린 크기가 맞지 않습니다.");

    MessageFile messages{{}, chunk};
    const auto groups = read32(raw, 0);
    if (4ull + 8ull * groups > raw.size())
      return bad(L"그룹 표가 잘렸습니다.");

    for (std::uint32_t g = 0; g < groups; ++g) {
      const std::size_t offset = read32(raw, 4 + 8 * g), size = read32(raw, 8 + 8 * g);
      if (offset + size > raw.size() || size < 4)
        return bad(L"그룹 위치가 올바르지 않습니다.");

      const auto entries = read32(raw, offset);
      if (4ull + 4ull * entries > size)
        return bad(L"그룹 형식이 올바르지 않습니다.");

      auto &cells = messages.groups.emplace_back();
      for (std::uint32_t k = 0; k < entries; ++k) {
        const std::size_t begin = read32(raw, offset + 4 + 4 * k);
        const std::size_t end = k + 1 < entries ? read32(raw, offset + 8 + 4 * k) : size;
        if (begin > end || end > size)
          return bad(L"글 칸 위치가 올바르지 않습니다.");

        cells.emplace_back(raw.begin() + offset + begin, raw.begin() + offset + end);
      }
    }

    return messages;
  }

  Bytes write_message_file(const MessageFile &messages) {
    const auto groups = static_cast<std::uint32_t>(messages.groups.size());
    Bytes raw(4 + 8 * static_cast<std::size_t>(groups));
    put32(raw, 0, groups);

    for (std::uint32_t g = 0; g < groups; ++g) {
      pad(raw, 4);
      const auto start = raw.size();
      const auto &cells = messages.groups[g];
      push32(raw, static_cast<std::uint32_t>(cells.size()));

      auto position = static_cast<std::uint32_t>(4 + 4 * cells.size());
      for (const auto &cell : cells) {
        push32(raw, position);
        position += static_cast<std::uint32_t>(cell.size());
      }

      for (const auto &cell : cells)
        raw.insert(raw.end(), cell.begin(), cell.end());
      put32(raw, 4 + 8 * g, static_cast<std::uint32_t>(start));
      put32(raw, 8 + 8 * g, static_cast<std::uint32_t>(raw.size() - start));
    }

    std::vector<Bytes> parts;
    for (std::size_t at = 0; at < raw.size(); at += messages.chunk)
      parts.push_back(zlib_pack(raw.data() + at, std::min<std::size_t>(messages.chunk, raw.size() - at)));
    Bytes file{'z', 'p', '1', 0};
    push32(file, static_cast<std::uint32_t>(raw.size()));
    push32(file, messages.chunk);
    push32(file, static_cast<std::uint32_t>(parts.size()));
    for (const auto &part : parts)
      push32(file, static_cast<std::uint32_t>(part.size() + 4));
    pad(file, 0x800);

    for (const auto &part : parts) {
      push32(file, static_cast<std::uint32_t>(part.size()));
      file.insert(file.end(), part.begin(), part.end());
      pad(file, 0x80);
    }

    return file;
  }

  bool message_edits_present(const MessageFile &messages, const std::vector<MessageEdit> &edits) {
    return std::ranges::all_of(edits, [&](const MessageEdit &edit) {
      return edit.group < messages.groups.size() && edit.index < messages.groups[edit.group].size() &&
             messages.groups[edit.group][edit.index] == edit.entry;
    });
  }

  std::expected<std::vector<MessageUndo>, std::wstring> apply_message_edits(MessageFile &messages,
                                                                           const std::vector<MessageEdit> &edits) {
    auto changed = messages;
    std::vector<MessageUndo> undos;

    for (const auto &edit : edits) {
      if (edit.group >= changed.groups.size())
        return std::unexpected(L"글 파일에 그룹 " + std::to_wstring(edit.group) + L" 이(가) 없습니다.");

      auto &cells = changed.groups[edit.group];
      if (edit.index > cells.size())
        return std::unexpected(L"글 파일 그룹 " + std::to_wstring(edit.group) + L" 은(는) " +
                               std::to_wstring(cells.size()) + L"칸이라 " + std::to_wstring(edit.index) +
                               L"번 칸을 쓸 수 없습니다.");

      MessageUndo undo{edit.group, edit.index, edit.entry, std::nullopt};
      if (edit.index == cells.size()) {
        cells.push_back(edit.entry);
      } else {
        undo.before = cells[edit.index];
        cells[edit.index] = edit.entry;
      }

      undos.push_back(std::move(undo));
    }

    messages = std::move(changed);
    return undos;
  }

  std::size_t undo_message_edits(MessageFile &messages, const std::vector<MessageUndo> &undos) {
    std::size_t kept = 0;
    // Last edit first, so appended cells come off the end in reverse.
    for (auto undo = undos.rbegin(); undo != undos.rend(); ++undo) {
      auto *cells = undo->group < messages.groups.size() ? &messages.groups[undo->group] : nullptr;
      if (!cells || undo->index >= cells->size() || (*cells)[undo->index] != undo->entry ||
          (!undo->before && undo->index + 1 != cells->size())) {
        ++kept;
        continue;
      }

      if (undo->before)
        (*cells)[undo->index] = *undo->before;
      else
        cells->pop_back();
    }

    return kept;
  }

  std::string write_message_undos(const std::vector<MessageUndo> &undos) {
    auto cells = nlohmann::json::array();
    for (const auto &undo : undos) {
      nlohmann::json cell{{"group", undo.group}, {"index", undo.index}, {"entry", hex(undo.entry)}};
      if (undo.before)
        cell["before"] = hex(*undo.before);
      cells.push_back(std::move(cell));
    }

    return nlohmann::json{{"cells", cells}}.dump(1);
  }

  std::optional<std::vector<MessageUndo>> parse_message_undos(std::string_view json) {
    const auto root = nlohmann::json::parse(json, nullptr, false);
    if (!root.is_object() || !root.contains("cells") || !root["cells"].is_array())
      return std::nullopt;

    std::vector<MessageUndo> undos;
    for (const auto &cell : root["cells"]) {
      if (!cell.is_object() || !cell.contains("group") || !cell["group"].is_number_unsigned() ||
          !cell.contains("index") || !cell["index"].is_number_unsigned() || !cell.contains("entry") ||
          !cell["entry"].is_string() || (cell.contains("before") && !cell["before"].is_string()))
        return std::nullopt;

      auto entry = unhex(cell["entry"].get<std::string>());
      auto before = cell.contains("before") ? unhex(cell["before"].get<std::string>()) : std::optional<Bytes>{};
      if (!entry || (cell.contains("before") && !before))
        return std::nullopt;

      undos.push_back({cell["group"].get<std::uint32_t>(), cell["index"].get<std::uint32_t>(), std::move(*entry),
                       std::move(before)});
    }

    return undos;
  }
} // namespace s8::scripting
