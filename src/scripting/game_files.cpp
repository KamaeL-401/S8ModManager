#include "game_files.h"
#include "../platform/windows/process_memory.h"
#include "game_messages.h"
#include "koei_archive.h"
#include "mod_registry.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>

// Game data files that enabled mods change (mod.json "gameFiles"). Runs once at
// process start, before the game opens its data: the game keeps root.rdb locked
// while it runs, so nothing can be changed later in the session.
//
// scripts\game_files.json records what is in place, so a change is undone even
// after its mod folder is deleted. A file in a state that is neither the game's
// own nor ours is never touched; the mod's changes are then skipped as a whole.
namespace s8::scripting {
  namespace {
    namespace fs = std::filesystem;

    struct Applied {
      std::string mod;
      fs::path target;
      GameFileKind kind = GameFileKind::Replace;
      std::uint64_t size = 0; // append: the game's own size
      fs::path backup;        // replace: the game's own file; records: a copy of the records;
                              // overrides: the records they replaced
      fs::path index;         // records: the root.rdb that lists the target
      std::string append_md5; // verified decoded content of a compressed append
    };

    constexpr const char *kind_names[]{"append", "replace", "records", "messages", "overrides"};

    fs::path game_folder;

    void log(std::wstring_view message, std::wstring_view prefix = L"[게임 파일] ") {
      if (game_folder.empty())
        return;

      const auto line = fs::path(std::wstring(prefix).append(message)).u8string();
      std::ofstream(game_folder / L"scripts" / L"mod_manager.log", std::ios::app | std::ios::binary)
          << std::string(line.begin(), line.end()) << '\n';
      OutputDebugStringW(std::wstring(L"[S8 mods] ").append(message).append(L"\n").c_str());
    }

    std::wstring wide(const std::string &text) {
      return fs::path(std::u8string(text.begin(), text.end())).wstring();
    }

    std::string narrow(const fs::path &path) {
      const auto text = path.generic_u8string();
      return {text.begin(), text.end()};
    }

    std::string read_text(const fs::path &path) {
      std::ifstream file(path, std::ios::binary);
      std::ostringstream content;
      content << file.rdbuf();

      return content.str();
    }

    // RFC 1321. Written out because this runs inside DllMain, where BCrypt (which
    // loads further DLLs under the loader lock) must not be called.
    class Md5 {
    public:
      void update(const unsigned char *data, std::size_t size) {
        for (std::size_t i = 0; i < size; ++i) {
          block_[filled_++] = data[i];
          if (filled_ == 64) {
            transform();
            filled_ = 0;
          }
        }

        length_ += size;
      }

      std::array<unsigned char, 16> finish() {
        const std::uint64_t bits = length_ * 8;
        const unsigned char pad = 0x80, zero = 0;
        update(&pad, 1);
        while (filled_ != 56)
          update(&zero, 1);

        for (int i = 0; i < 8; ++i) {
          const auto byte = static_cast<unsigned char>(bits >> (8 * i));
          update(&byte, 1);
        }

        std::array<unsigned char, 16> digest{};
        for (int i = 0; i < 16; ++i)
          digest[i] = static_cast<unsigned char>(state_[i / 4] >> (8 * (i % 4)));
        return digest;
      }

    private:
      void transform() {
        static constexpr std::uint32_t k[64]{
            0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
            0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
            0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
            0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
            0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
            0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
            0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
            0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};

        static constexpr int r[64]{7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
                                   5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20,
                                   4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
                                   6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};

        std::uint32_t m[16];
        for (int i = 0; i < 16; ++i)
          m[i] = static_cast<std::uint32_t>(block_[i * 4]) | (static_cast<std::uint32_t>(block_[i * 4 + 1]) << 8) |
                 (static_cast<std::uint32_t>(block_[i * 4 + 2])
                   << 16) | (static_cast<std::uint32_t>(block_[i * 4 + 3]) << 24);
        auto [a, b, c, d] = state_;

        for (int i = 0; i < 64; ++i) {
          std::uint32_t f;
          int g;
          if (i < 16) {
            f = (b & c) | (~b & d);
            g = i;
          }
          else if (i < 32) {
            f = (d & b) | (~d & c);
            g = (5 * i + 1) % 16;
          }
          else if (i < 48) {
            f = b ^ c ^ d;
            g = (3 * i + 5) % 16;
          }
          else {
            f = c ^ (b | ~d);
            g = (7 * i) % 16;
          }

          const auto rotated = a + f + k[i] + m[g];
          a = d;
          d = c;
          c = b;
          b += (rotated << r[i]) | (rotated >> (32 - r[i]));
        }

        state_[0] += a;
        state_[1] += b;
        state_[2] += c;
        state_[3] += d;
      }

      std::array<std::uint32_t, 4> state_{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
      std::array<unsigned char, 64> block_{};
      std::size_t filled_ = 0;
      std::uint64_t length_ = 0;
    };

    std::string md5_hex(Md5 &md5) {
      std::string text;
      for (const auto byte : md5.finish()) {
        constexpr char digits[] = "0123456789abcdef";
        text += digits[byte >> 4];
        text += digits[byte & 15];
      }

      return text;
    }

    std::optional<std::string> md5_of(const fs::path &path, std::uint64_t offset = 0) {
      std::ifstream file(path, std::ios::binary);
      if (!file || (offset && !file.seekg(static_cast<std::streamoff>(offset))))
        return std::nullopt;

      Md5 md5;
      std::vector<char> buffer(1 << 20);

      while (file) {
        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        md5.update(reinterpret_cast<const unsigned char *>(buffer.data()), static_cast<std::size_t>(file.gcount()));
      }

      if (!file.eof())
        return std::nullopt;

      return md5_hex(md5);
    }

    std::uint64_t size_of(const fs::path &path) {
      std::error_code error;
      const auto size = fs::file_size(path, error);
      return error ? 0 : size;
    }

    fs::path state_file() {
      return game_folder / L"scripts" / L"game_files.json";
    }

    std::vector<Applied> load_applied() {
      std::vector<Applied> applied;
      const auto root = nlohmann::json::parse(read_text(state_file()), nullptr, false);
      if (!root.is_object() || !root.contains("changes") || !root["changes"].is_array())
        return applied;

      for (const auto &item : root["changes"]) {
        if (!item.is_object() || !item.contains("mod") || !item.contains("target"))
          continue;

        Applied entry;
        entry.mod = item.value("mod", "");
        entry.target = wide(item.value("target", ""));
        const auto kind = item.value("kind", std::string(item.value("append", false) ? "append" : "replace"));
        const auto known = std::ranges::find(kind_names, kind);
        if (known == std::end(kind_names))
          continue;

        entry.kind = static_cast<GameFileKind>(known - std::begin(kind_names));
        entry.index = wide(item.value("index", ""));
        entry.size = item.value("size", std::uint64_t{0});
        entry.append_md5 = item.value("appendMd5", std::string{});
        entry.backup = wide(item.value("backup", ""));
        applied.push_back(std::move(entry));
      }

      return applied;
    }

    void save_applied(const std::vector<Applied> &applied) {
      auto changes = nlohmann::json::array();
      for (const auto &entry : applied)
        changes.push_back({{"mod", entry.mod},
                           {"target", narrow(entry.target)},
                           {"kind", kind_names[static_cast<int>(entry.kind)]},
                           {"size", entry.size},
                           {"appendMd5", entry.append_md5},
                           {"backup", narrow(entry.backup)},
                           {"index", narrow(entry.index)}});
      const auto temporary = state_file().wstring() + L".tmp";
      std::ofstream(temporary, std::ios::binary | std::ios::trunc)
          << nlohmann::json{{"version", 1}, {"changes", changes}}.dump(2) << '\n';
      std::error_code error;
      fs::rename(temporary, state_file(), error);
    }

    bool append_file(const fs::path &target, const fs::path &source) {
      std::ifstream input(source, std::ios::binary);
      std::ofstream output(target, std::ios::binary | std::ios::app);
      if (!input || !output)
        return false;

      output << input.rdbuf();
      output.flush();
      return static_cast<bool>(output);
    }

    // Legacy LZ4 frame: little-endian magic and independent blocks of up to 8 MiB.
    bool append_lz4(const fs::path &target, const fs::path &source, const GameFileChange &change) {
      std::ifstream input(source, std::ios::binary);
      std::uint32_t word = 0;
      if (!input.read(reinterpret_cast<char *>(&word), sizeof(word)) || word != 0x184C2102)
        return false;

      std::ofstream output(target, std::ios::binary | std::ios::app);
      constexpr std::uint64_t block_size = 8 * 1024 * 1024;
      Md5 md5;

      for (auto remaining = change.unpacked_size; remaining > 0;) {
        const auto size = static_cast<std::size_t>(std::min(remaining, block_size));
        if (!input.read(reinterpret_cast<char *>(&word), sizeof(word)) || word == 0 || word > size + size / 255 + 16)
          return false;

        Bytes block(word);
        if (!input.read(reinterpret_cast<char *>(block.data()), word))
          return false;

        auto decoded = decode_lz4_block(block, size);
        if (!decoded || !output.write(reinterpret_cast<const char *>(decoded->data()), size))
          return false;

        md5.update(decoded->data(), size);
        remaining -= size;
      }

      return input.peek() == std::char_traits<char>::eof() && !input.bad() && output.flush() &&
          md5_hex(md5) == change.md5;
    }

    std::optional<Bytes> read_bytes(const fs::path &path) {
      std::ifstream file(path, std::ios::binary);
      if (!file)
        return std::nullopt;
      return Bytes(std::istreambuf_iterator<char>(file), {});
    }

    // Through a temporary file, so a failed write never leaves half an index.
    bool write_bytes(const fs::path &path, const Bytes &data) {
      const auto temporary = path.wstring() + L".s8tmp";
      {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        file.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
        if (!file.flush())
          return false;
      }

      std::error_code error;
      fs::rename(temporary, path, error);
      return !error;
    }

    // Merges (or takes out) records in target and, for a list file, its root.rdb entry.
    bool edit_game_records(const fs::path &target, const fs::path &index, const Bytes &records, bool add) {
      const auto file = read_bytes(game_folder / target);
      if (!file)
        return false;

      auto edit = edit_records(*file, records, add);
      if (!edit) {
        log(target.wstring() + L": " + edit.error());
        return false;
      }

      std::optional<Bytes> root;
      if (edit->index) {
        const auto current = index.empty() ? std::nullopt : read_bytes(game_folder / index);
        auto updated = current ? update_index(*current, *edit->index)
                               : std::expected<Bytes, std::wstring>(
                                 std::unexpected(std::wstring(L"index 가 없습니다.")));
        if (!updated) {
          log(target.wstring() + L": " + updated.error());
          return false;
        }

        root = std::move(*updated);
      }

      // The list first: the root entry then never points at a list that is not there.
      return write_bytes(game_folder / target, edit->file) && (!root || write_bytes(game_folder / index, *root));
    }

    std::optional<MessageFile> read_messages(const fs::path &target) {
      const auto file = read_bytes(game_folder / target);
      if (!file)
        return std::nullopt;

      auto messages = read_message_file(*file);
      if (!messages) {
        log(target.wstring() + L": " + messages.error());
        return std::nullopt;
      }

      return std::move(*messages);
    }

    std::optional<std::vector<MessageEdit>> message_edits(const ModManifest &mod, const GameFileChange &change) {
      auto edits = parse_message_edits(read_text(mod.directory / change.file));
      if (!edits) {
        log(wide(mod.id) + L": " + change.file.wstring() + L": " + edits.error());
        return std::nullopt;
      }

      return std::move(*edits);
    }

    // Puts back the cells this mod wrote; cells another tool has changed since stay.
    bool restore_messages(const Applied &entry) {
      std::error_code error;
      const auto undos = parse_message_undos(read_text(game_folder / entry.backup));
      auto messages = undos ? read_messages(entry.target) : std::nullopt;
      if (!messages)
        return false;

      if (const auto kept = undo_message_edits(*messages, *undos))
        log(entry.target.wstring() + L": 다른 도구가 바꾼 글 칸 " + std::to_wstring(kept) + L"개는 그대로 둡니다.");
      if (!write_bytes(game_folder / entry.target, write_message_file(*messages)))
        return false;

      fs::remove(game_folder / entry.backup, error);
      return true;
    }

    // Puts a file back as the game had it.
    bool restore(const Applied &entry) {
      const auto target = game_folder / entry.target;
      std::error_code error;
      if (entry.kind == GameFileKind::Messages) {
        if (!restore_messages(entry)) {
          log(L"글 칸을 되돌리지 못했습니다: " + entry.target.wstring());
          return false;
        }
      } else if (entry.kind == GameFileKind::Append) {
        if (size_of(target) > entry.size)
          fs::resize_file(target, entry.size, error);
      } else if (entry.kind == GameFileKind::Records) {
        const auto records = read_bytes(game_folder / entry.backup);
        if (!records || !edit_game_records(entry.target, entry.index, *records, false)) {
          log(L"항목을 빼지 못했습니다: " + entry.target.wstring());
          return false;
        }

        fs::remove(game_folder / entry.backup, error);
        error.clear();
      } else if (entry.kind == GameFileKind::Overrides) {
        const auto originals = read_bytes(game_folder / entry.backup);
        if (!originals || !edit_game_records(entry.target, entry.index, *originals, true)) {
          log(L"덮은 항목을 되돌리지 못했습니다: " + entry.target.wstring());
          return false;
        }

        fs::remove(game_folder / entry.backup, error);
        error.clear();
      } else if (!entry.backup.empty() && fs::is_regular_file(game_folder / entry.backup, error)) {
        fs::copy_file(game_folder / entry.backup, target, fs::copy_options::overwrite_existing, error);
        if (!error)
          fs::remove(game_folder / entry.backup, error);
      }

      if (error)
        log(L"되돌리지 못했습니다: " + entry.target.wstring() + L" (" + wide(error.message()) + L")");
      return !error;
    }

    std::vector<Applied> *active_applied = nullptr; // apply_game_files' list, for shared appends

    const Applied *applied_entry(const std::string &mod, const fs::path &target, GameFileKind kind) {
      if (!active_applied)
        return nullptr;
      const auto it = std::ranges::find_if(*active_applied, [&](const Applied &a) {
        return a.mod == mod && a.target == target && a.kind == kind;
      });
      return it == active_applied->end() ? nullptr : &*it;
    }

    // The first position at or after from with the same remainder mod 16 as declared, so
    // the data keeps the alignment its records were written for.
    std::uint64_t aligned_like(std::uint64_t from, std::uint64_t declared) {
      return from + ((declared - from) & 15);
    }

    // Where a shared append's data starts: where it was put, or where it would go now.
    std::uint64_t shared_base(const ModManifest &mod, const GameFileChange &append) {
      const auto *entry = applied_entry(mod.id, append.target, GameFileKind::Append);
      return aligned_like(entry ? entry->size : size_of(game_folder / append.target), append.size);
    }

    std::uint64_t append_length(const ModManifest &mod, const GameFileChange &change) {
      return change.unpacked_size ? change.unpacked_size : size_of(mod.directory / change.file);
    }

    // The mod's records, with locators into its shared appends moved to where the data is.
    // A locator is the record's last 13 bytes: 01 04, offset, size, file id (u16), 0.
    std::optional<Bytes> mod_records(const ModManifest &mod, const GameFileChange &change) {
      auto records = read_bytes(mod.directory / change.file);
      if (!records)
        return records;

      auto &bytes = *records;
      // 위치값은 root.rdb 기록(IDRK)에만 있다. 목록 파일 기록(IDOK)은 그대로 둔다:
      // 고치려 들면 모양 검사에서 걸려 그 모드 전체가 「원본 아님」으로 빠진다.
      if (bytes.size() < 8 || std::memcmp(bytes.data(), "IDRK0000", 8) != 0)
        return records;

      for (const auto &append : mod.game_files) {
        if (append.kind != GameFileKind::Append || !append.shared_file_id)
          continue;

        const auto delta = shared_base(mod, append) - append.size;
        if (!delta)
          continue;

        for (std::size_t at = 0; at + 40 <= bytes.size();) {
          std::uint32_t length = 0, locator = 0;
          std::memcpy(&length, bytes.data() + at + 8, 4);
          std::memcpy(&locator, bytes.data() + at + 16, 4);
          if (std::memcmp(bytes.data() + at, "IDRK0000", 8) != 0 || length < 40 || length > bytes.size() - at)
            return std::nullopt;

          if (locator == 13) {
            auto *place = bytes.data() + at + length - 13;
            std::uint16_t file = 0;
            std::uint32_t offset = 0;
            std::memcpy(&file, place + 10, 2);
            std::memcpy(&offset, place + 2, 4);

            if (file == append.shared_file_id && offset >= append.size) {
              if (offset + delta > UINT32_MAX)
                return std::nullopt;
              const auto moved = static_cast<std::uint32_t>(offset + delta);
              std::memcpy(place + 2, &moved, 4);
            }
          }

          at += (static_cast<std::size_t>(length) + 3) & ~std::size_t{3};
        }
      }

      return records;
    }

    std::optional<RecordsState> records_now(const ModManifest &mod, const GameFileChange &change) {
      const auto file = read_bytes(game_folder / change.target);
      const auto records = mod_records(mod, change);
      if (!file || !records)
        return std::nullopt;

      const auto state = records_state(*file, *records);
      if (!state) {
        log(wide(mod.id) + L": " + change.target.wstring() + L": " + state.error());
        return std::nullopt;
      }

      return *state;
    }

    std::optional<Bytes> overridden(const ModManifest &mod, const GameFileChange &change) {
      const auto file = read_bytes(game_folder / change.target);
      const auto records = mod_records(mod, change);
      if (!file || !records)
        return std::nullopt;

      auto originals = existing_records(*file, *records);
      if (!originals) {
        log(wide(mod.id) + L": " + change.target.wstring() + L": " + originals.error());
        return std::nullopt;
      }

      return std::move(*originals);
    }

    bool is_ours(const ModManifest &mod, const GameFileChange &change) {
      const auto target = game_folder / change.target, source = mod.directory / change.file;
      switch (change.kind) {
      case GameFileKind::Append:
        if (change.shared_file_id) {
          const auto *entry = applied_entry(mod.id, change.target, GameFileKind::Append);
          return entry && size_of(target) >= aligned_like(entry->size, change.size) + append_length(mod, change);
        }

        return size_of(target) == change.size + (change.unpacked_size ? change.unpacked_size : size_of(source));

      case GameFileKind::Records:
      case GameFileKind::Overrides:
        return records_now(mod, change) == RecordsState::Present;
      case GameFileKind::Messages: {
        const auto edits = message_edits(mod, change);
        const auto messages = edits ? read_messages(change.target) : std::nullopt;
        return messages && message_edits_present(*messages, *edits);
      }
      default:
        return size_of(target) == size_of(source) && md5_of(target) == md5_of(source);
      }
    }

    // The target can take the change: the game's own file, or for records any
    // index that does not hold those keys yet.
    bool is_games(const ModManifest &mod, const GameFileChange &change) {
      const auto target = game_folder / change.target;
      switch (change.kind) {
      case GameFileKind::Append: // a shared one goes after whatever other mods appended
        return change.shared_file_id ? size_of(target) >= change.size : size_of(target) == change.size;
      case GameFileKind::Records:
        return records_now(mod, change) == RecordsState::Absent;
      case GameFileKind::Overrides: // every key is there, still with other bytes
        return records_now(mod, change) == RecordsState::Conflict && overridden(mod, change).has_value();
      case GameFileKind::Messages: { // any readable message file where every cell can be written
        const auto edits = message_edits(mod, change);
        auto messages = edits ? read_messages(change.target) : std::nullopt;
        if (!messages)
          return false;

        const auto applied = apply_message_edits(*messages, *edits);
        if (!applied)
          log(wide(mod.id) + L": " + applied.error());
        return applied.has_value();
      }

      default:
        return md5_of(target) == change.md5;
      }
    }

    std::optional<Applied> apply(const ModManifest &mod, const GameFileChange &change) {
      const auto target = game_folder / change.target, source = mod.directory / change.file;
      Applied entry{mod.id, change.target, change.kind, change.size, {}, change.index};
      std::error_code error;
      if (change.kind == GameFileKind::Append && change.shared_file_id) {
        const auto before = size_of(target);
        const auto base = aligned_like(before, change.size);
        entry.size = before; // taking it off cuts the file back to here
        bool done = false;

        {
          std::ofstream pad(target, std::ios::binary | std::ios::app);
          constexpr char zeros[16]{};
          done = pad && pad.write(zeros, static_cast<std::streamsize>(base - before)) && pad.flush();
        }

        done = done && (change.unpacked_size ? append_lz4(target, source, change) : append_file(target, source)) &&
               size_of(target) == base + append_length(mod, change);
        if (!done) {
          fs::resize_file(target, before, error);
          return std::nullopt;
        }

        entry.append_md5 = change.md5;
        return entry;
      }

      if (change.kind == GameFileKind::Append) {
        if (change.unpacked_size) {
          const fs::path temporary = target.wstring() + L".s8append-" + std::to_wstring(GetCurrentProcessId());
          if (!fs::copy_file(target, temporary, fs::copy_options::overwrite_existing, error) ||
              size_of(temporary) != change.size || !append_lz4(temporary, source, change) ||
              size_of(temporary) != change.size + change.unpacked_size || size_of(target) != change.size ||
              !ReplaceFileW(target.c_str(), temporary.c_str(), nullptr, 0, nullptr, nullptr)) {
            fs::remove(temporary, error);
            return std::nullopt;
          }
        } else if (!append_file(target, source) || !is_ours(mod, change)) {
          fs::resize_file(target, change.size, error);
          return std::nullopt;
        }

        entry.append_md5 = change.md5;
        return entry;
      }

      auto backup = fs::path(L"scripts") / L"game_files_backup" / wide(mod.id) / change.target;
      if (change.kind == GameFileKind::Records)
        backup += L".records";
      if (change.kind == GameFileKind::Overrides)
        backup += L".overridden";
      if (change.kind == GameFileKind::Messages)
        backup += L".cells.json";

      fs::create_directories((game_folder / backup).parent_path(), error);
      if (change.kind == GameFileKind::Messages) {
        // What each cell held before, written first so a crash mid-way can still be undone.
        const auto edits = message_edits(mod, change);
        auto messages = edits ? read_messages(change.target) : std::nullopt;
        const auto undos = messages ? apply_message_edits(*messages, *edits) : std::unexpected(std::wstring{});
        if (error || !undos)
          return std::nullopt;

        const auto text = write_message_undos(*undos);
        if (!write_bytes(game_folder / backup, Bytes(text.begin(), text.end())) ||
            !write_bytes(target, write_message_file(*messages)))
          return std::nullopt;

        entry.backup = std::move(backup);
        return entry;
      }

      if (change.kind == GameFileKind::Records) {
        // The removal later works from this copy, even if the mod folder is gone.
        const auto records = mod_records(mod, change);
        if (error || !records || !write_bytes(game_folder / backup, *records) ||
            !edit_game_records(change.target, change.index, *records, true))
          return std::nullopt;

        entry.backup = std::move(backup);
        return entry;
      }

      if (change.kind == GameFileKind::Overrides) {
        // What the keys held before, saved first so the game's records can always come back.
        const auto originals = overridden(mod, change);
        const auto records = mod_records(mod, change);
        if (error || !originals || !records || !write_bytes(game_folder / backup, *originals) ||
            !edit_game_records(change.target, change.index, *records, true))
          return std::nullopt;

        entry.backup = std::move(backup);
        return entry;
      }

      if (!error)
        fs::copy_file(target, game_folder / backup, fs::copy_options::overwrite_existing, error);
      if (!error)
        fs::copy_file(source, target, fs::copy_options::overwrite_existing, error);
      if (error)
        return std::nullopt;

      entry.backup = std::move(backup);
      return entry;
    }

    std::vector<ModManifest> enabled_mods() {
      std::vector<ModManifest> found;
      std::error_code error;

      for (const auto &folder : fs::directory_iterator(game_folder / L"scripts" / L"mods", error)) {
        const auto manifest_path = folder.path() / L"mod.json";
        if (!fs::is_regular_file(manifest_path, error))
          continue;
        if (auto manifest = parse_mod_manifest(read_text(manifest_path), folder.path()))
          found.push_back(std::move(*manifest));
      }

      // Same rule as the loader: a mod not yet in mods.json is enabled; a broken
      // mods.json enables nothing.
      const auto state_path = game_folder / L"scripts" / L"mods.json";
      std::optional<ModState> state;
      if (fs::is_regular_file(state_path, error)) {
        auto parsed = parse_mod_state(read_text(state_path));
        if (!parsed)
          return {};
        state = std::move(*parsed);
      }

      std::erase_if(found, [&](const ModManifest &mod) {
        if (!state)
          return false;
        const auto entry = std::ranges::find(state->mods, mod.id, &ModStateEntry::id);
        return entry != state->mods.end() && !entry->enabled;
      });
      return found;
    }

    // Documents folder from the registry: DllMain may not load shell32 (loader lock).
    fs::path documents_folder() {
      wchar_t raw[MAX_PATH]{};
      DWORD size = sizeof(raw);
      if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\User Shell Folders",
                       L"Personal", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr, raw, &size)
                       != ERROR_SUCCESS)
        return {};

      wchar_t expanded[MAX_PATH]{};
      const DWORD length = ExpandEnvironmentStringsW(raw, expanded, MAX_PATH);
      return length && length <= MAX_PATH ? fs::path(expanded) : fs::path{};
    }

    // Copies a mod's "addFaces" files into ADD_FACE and marks their slots used in
    // S8RMngDa.bin (3 bytes a slot, first byte 1 = used). A different picture already
    // in a slot is moved once to ADD_FACE\<mod id>-backup before it is replaced.
    void install_add_faces(const ModManifest &mod) {
      constexpr std::size_t slot_count = 1000;
      const auto documents = documents_folder();
      if (documents.empty()) {
        log(wide(mod.id) + L": 문서 폴더를 찾지 못해 얼굴을 넣지 않았습니다.");
        return;
      }

      const auto folder = documents / L"KoeiTecmo" / L"SAN8R" / L"ADD_FACE";
      const auto source = mod.directory / mod.add_faces;
      std::vector<std::size_t> slots;
      std::size_t written = 0;
      std::error_code error;

      for (const auto &item : fs::recursive_directory_iterator(source, error)) {
        if (!item.is_regular_file())
          continue;

        const auto name = item.path().filename().wstring();
        const auto mark = name.rfind(L'_');
        const auto dot = name.find(L".bin.zp");
        if (mark == std::wstring::npos || dot == std::wstring::npos || dot <= mark + 1)
          continue;

        const auto slot = std::wcstoul(name.substr(mark + 1, dot - mark - 1).c_str(), nullptr, 10);
        if (slot >= slot_count)
          continue;

        slots.push_back(slot);
        const auto relative = fs::relative(item.path(), source);
        const auto target = folder / relative;
        const auto data = read_bytes(item.path());
        if (!data)
          continue;

        if (const auto existing = read_bytes(target)) {
          if (*existing == *data)
            continue;
          const auto backup = folder / (wide(mod.id) + L"-backup") / relative;
          if (!fs::exists(backup)) {
            fs::create_directories(backup.parent_path(), error);
            fs::copy_file(target, backup, error);
          }
        }

        fs::create_directories(target.parent_path(), error);
        written += write_bytes(target, *data);
      }

      const auto management = folder / L"S8RMngDa.bin";
      auto flags = read_bytes(management).value_or(Bytes{});
      const bool missing = flags.empty();
      if (flags.size() < slot_count * 3)
        flags.resize(slot_count * 3);

      bool changed = missing && !slots.empty();
      for (const auto slot : slots) {
        changed |= flags[slot * 3] != 1;
        flags[slot * 3] = 1;
      }

      if (changed)
        write_bytes(management, flags);
      if (written || changed)
        log(wide(mod.id) + L": 얼굴 " + std::to_wstring(written) + L"개를 ADD_FACE 에 넣었습니다.");
    }
  } // namespace

  // Targets that an enabled mod replaced whole in this run. Native features that rely on
  // extra entries in a game file ask for the file, never for a particular mod.
  static std::vector<std::filesystem::path> replaced_game_files;
  static std::vector<std::uint16_t> dlc_faces;

  bool is_game_file_replaced(const std::filesystem::path &target) {
    return std::ranges::find(replaced_game_files, target) != replaced_game_files.end();
  }

  void load_native_mods(const std::filesystem::path &game) {
    game_folder = game;
    // Disabled mods are already gone, so the empty state only orders the rest and
    // applies dependencies and conflicts among them.
    const auto selection = select_mods(enabled_mods());
    for (const auto &skipped : selection.skipped)
      if (skipped.manifest.runtime == ModRuntime::Native)
        log(wide(skipped.manifest.id) + L": " + skipped.reason, L"[네이티브] ");

    for (const auto &mod : selection.active) {
      auto load = [&](const std::wstring &entry) {
        const auto path = mod.directory / entry;
        const auto module = LoadLibraryExW(path.c_str(), nullptr,
                                           LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        const auto error = module ? ERROR_SUCCESS : GetLastError();
        log(wide(mod.id) + L"/" + entry + (module ? L": 불러왔습니다." : L": 오류 " + std::to_wstring(error)),
            L"[네이티브] ");

        return module != nullptr;
      };

      if (mod.runtime == ModRuntime::Native)
        load(mod.entry);
      for (const auto &entry : mod.native_entries)
        if (!load(entry))
          break;
    }
  }

  std::uint32_t apply_game_files(const std::filesystem::path &game) {
    replaced_game_files.clear();
    game_folder = game;
    auto applied = load_applied();
    active_applied = &applied;

    const auto mods = enabled_mods();
    const auto wanted = [&](const Applied &entry) {
      const auto mod = std::ranges::find(mods, entry.mod, &ModManifest::id);
      return mod != mods.end() && std::ranges::any_of(mod->game_files, [&](const auto &change) {
               return change.target == entry.target && change.kind == entry.kind;
             });
    };

    // Undo what a switched-off or removed mod left behind.
    for (auto it = applied.begin(); it != applied.end();) {
      if (!wanted(*it) && restore(*it)) {
        log(wide(it->mod) + L": " + it->target.wstring() + L" 을(를) 원래대로 되돌렸습니다.");
        it = applied.erase(it);
        save_applied(applied);
      } else {
        ++it;
      }
    }

    // Shared appends sit one after another. If one is no longer whole (one before it was
    // taken off), take all of them off with those mods' records and put them back in order.
    std::vector<fs::path> broken;
    for (const auto &entry : applied) {
      const auto mod = std::ranges::find(mods, entry.mod, &ModManifest::id);
      if (entry.kind != GameFileKind::Append || mod == mods.end())
        continue;

      const auto change = std::ranges::find_if(mod->game_files, [&](const GameFileChange &c) {
        return c.kind == GameFileKind::Append && c.target == entry.target && c.shared_file_id;
      });
      if (change != mod->game_files.end() && !is_ours(*mod, *change) &&
          std::ranges::find(broken, entry.target) == broken.end())
        broken.push_back(entry.target);
    }

    for (const auto &target : broken) {
      std::vector<std::string> owners;
      for (const auto &entry : applied)
        if (entry.kind == GameFileKind::Append && entry.target == target)
          owners.push_back(entry.mod);

      for (auto it = applied.begin(); it != applied.end();) {
        const bool owned = std::ranges::find(owners, it->mod) != owners.end() &&
                           ((it->kind == GameFileKind::Append && it->target == target) ||
                             it->kind == GameFileKind::Records ||
                            it->kind == GameFileKind::Overrides);
        if (owned && restore(*it))
          it = applied.erase(it);
        else
          ++it;
      }

      log(target.wstring() + L" 의 공유 덧붙이기를 모두 되돌리고 차례대로 다시 붙입니다.");
      save_applied(applied);
    }

    std::uint32_t backgrounds = 0;
    for (const auto &mod : mods) {
      if (mod.game_files.empty())
        continue;

      // Check every file first, so a mod is applied whole or not at all.
      std::vector<const GameFileChange *> missing;
      bool usable = true;

      for (const auto &change : mod.game_files) {
        // Records (or message cells) from several mods share one file; any other change owns its file.
        const bool shared = change.kind == GameFileKind::Records || change.kind == GameFileKind::Overrides ||
                            change.kind == GameFileKind::Messages ||
                            (change.kind == GameFileKind::Append && change.shared_file_id);
        // Records and overrides edit the same index side by side, so they never own it against each other.
        const auto index_kind = [](GameFileKind k) {
          return k == GameFileKind::Records || k == GameFileKind::Overrides;
        };

        const auto beside = [&](const Applied &a) { return shared && index_kind(a.kind) && index_kind(change.kind); };
        auto owner = std::ranges::find_if(applied, [&](const Applied &a) {
          return a.target == change.target && a.mod == mod.id && a.kind == change.kind;
        });
        if (owner == applied.end())
          owner = std::ranges::find_if(applied, [&](const Applied &a) {
            return a.target == change.target && !beside(a) && (a.mod == mod.id || a.kind != change.kind || !shared);
          });
        if (owner != applied.end() && owner->mod != mod.id) {
          log(wide(mod.id) + L": " + change.target.wstring() + L" 은(는) 이미 " + wide(owner->mod)
              + L" 이(가) 쓰고 있습니다.");
          usable = false;
        } else if (owner == applied.end() && change.unpacked_size && is_ours(mod, change) &&
                   md5_of(game_folder / change.target, change.size) == change.md5) {
          // An interruption after the atomic replacement can precede the state-file write.
          applied.push_back({mod.id, change.target, change.kind, change.size, {}, {}, change.md5});
          save_applied(applied);
        } else if (owner != applied.end() && is_ours(mod, change) &&
                   (!change.unpacked_size || owner->append_md5 == change.md5 ||
                    md5_of(game_folder / change.target, change.size) == change.md5)) {
          // A previously appended raw file can already contain exactly this payload.
          if (change.unpacked_size)
            owner->append_md5 = change.md5;
          continue;
        } else if (owner != applied.end() && fs::is_regular_file(mod.directory / change.file) && restore(*owner)) {
          // An earlier version of this mod changed the file differently (the mod was updated):
          // the game's own state is back, so the new version applies as on a first run.
          log(wide(mod.id) + L": " + change.target.wstring()
              + L" 을(를) 예전 판에서 되돌리고 새 판으로 다시 바꿉니다.");
          applied.erase(owner);
          save_applied(applied);
          if (is_games(mod, change)) {
            missing.push_back(&change);
          } else {
            log(wide(mod.id) + L": " + change.target.wstring() +
                L" 이(가) 게임 원본 상태가 아니거나 모드 파일이 없습니다. 스팀 무결성 검사 뒤 다시 켜십시오.");
            usable = false;
          }
        } else if (!fs::is_regular_file(mod.directory / change.file) || !is_games(mod, change)) {
          log(wide(mod.id) + L": " + change.target.wstring() +
              L" 이(가) 게임 원본 상태가 아니거나 모드 파일이 없습니다. 스팀 무결성 검사 뒤 다시 켜십시오.");
          usable = false;
        } else {
          if (owner != applied.end()) // ours before, then restored by Steam: record again
            applied.erase(owner);
          missing.push_back(&change);
        }
      }

      if (!usable)
        continue;

      std::vector<Applied> done;
      for (const auto *change : missing) {
        auto entry = apply(mod, *change);
        if (!entry) {
          log(wide(mod.id) + L": " + change->target.wstring()
              + L" 을(를) 바꾸지 못해 이 모드의 변경을 모두 되돌립니다.");
          for (const auto &undo : done)
            restore(undo);
          std::erase_if(applied, [&](const Applied &a) { return a.mod == mod.id; });
          usable = false;
          break;
        }

        done.push_back(*entry);
        applied.push_back(std::move(*entry));
        save_applied(applied);
      }

      if (!usable)
        continue;

      for (const auto &change : mod.game_files)
        if (change.kind == GameFileKind::Replace || change.kind == GameFileKind::Messages)
          replaced_game_files.push_back(change.target);
      if (!missing.empty())
        log(wide(mod.id) + L": 게임 파일 " + std::to_wstring(missing.size()) + L"개를 바꿨습니다.");
      save_applied(applied);
      backgrounds = std::max(backgrounds, mod.background_count);
    }

    active_applied = nullptr;
    dlc_faces.clear();

    for (const auto &mod : mods) {
      if (!mod.add_faces.empty())
        install_add_faces(mod);
      dlc_faces.insert(dlc_faces.end(), mod.dlc_faces.begin(), mod.dlc_faces.end());
    }

    return backgrounds;
  }

  // The game draws a DLC face (5000~5999) only when its bit (face - 5000) is set in both
  // bit sets of the object at 3B8DC50 (+0 and +0x810, read by 12E830). It fills them from
  // the owned DLC, so the bits are set again on every call.
  void mark_dlc_faces(std::uintptr_t module) {
    constexpr std::uintptr_t owned_faces_rva = 0x3B8DC50;
    for (const auto face : dlc_faces) {
      const unsigned index = face - 5000u;
      auto *words = reinterpret_cast<volatile std::uint64_t *>(module + owned_faces_rva);
      const std::uint64_t bit = std::uint64_t{1} << (index % 64);
      words[index / 64] |= bit;
      words[0x810 / 8 + index / 64] |= bit;
    }
  }

  void log_background(std::wstring_view message) {
    log(message, L"[배경] ");
  }

  void log_trait(std::wstring_view message) {
    log(message, L"[기재] ");
  }

  void log_mods(std::wstring_view message) {
    log(message, L"[모드] ");
  }

  void note_save(const fs::path &file, bool loaded, int slot, int automatic) {
    if (game_folder.empty() || file.empty())
      return;

    log((loaded ? L"불러옴 " : L"씀 ") + file.filename().wstring() +
            (loaded ? L" 칸 " + std::to_wstring(slot + 1) : std::wstring()) + (automatic ? L" 자동" : L""),
        L"[저장] ");
    const auto text = file.u8string();
    std::ofstream(game_folder / L"scripts" / (loaded ? L"last_load.txt" : L"last_save.txt"),
                  std::ios::binary | std::ios::trunc)
        << std::string(text.begin(), text.end());
  }

  // The game's scene background limit (65) lives in a static object; it is read
  // when a background is requested, so it is raised once the code is decrypted.
  void apply_background_count(std::uintptr_t module, std::uint32_t count) {
    constexpr std::uintptr_t background_count_rva = 0x35007C4;
    auto *limit = reinterpret_cast<std::uint32_t *>(module + background_count_rva);
    std::uint32_t current = 0;
    SIZE_T copied = 0;
    const auto requested = L"limit requested=" + std::to_wstring(count);

    if (!s8::platform::windows::read_self(limit, &current, sizeof(current), &copied) || copied != sizeof(current)) {
      log_background(requested + L" status=read_failed");
      return;
    }

    const auto observed = requested + L" before=" + std::to_wstring(current);
    if (!count || current != 65) {
      log_background(observed + L" after=" + std::to_wstring(current) +
                     (!count ? L" status=no_request" : current == count ? L" status=already_set"
                       : L" status=unexpected_limit"));
      return;
    }

    DWORD previous = 0;
    if (!VirtualProtect(limit, sizeof(*limit), PAGE_READWRITE, &previous)) {
      log_background(observed + L" status=protect_failed win32=" + std::to_wstring(GetLastError()));
      return;
    }

    *limit = count;
    const bool restored = VirtualProtect(limit, sizeof(*limit), previous, &previous) != FALSE;
    log_background(observed + L" after=" + std::to_wstring(*limit) +
                   (restored ? L" status=applied" : L" status=protection_restore_failed"));
  }
} // namespace s8::scripting
