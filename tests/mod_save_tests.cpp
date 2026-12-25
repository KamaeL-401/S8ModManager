#include "../src/scripting/game_files.h"
#include "../src/scripting/game_messages.h"
#include "../src/scripting/script_api.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <bcrypt.h>

#include <array>
#include <cassert>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#include <unordered_map>

namespace {
  using namespace s8::scripting;

  namespace ui_detail {
    struct Hook {
      void *original = nullptr;
    };
  } // namespace ui_detail

  std::mutex native_ui_mutex;

  struct {
    bool ready = true;
    std::uint64_t epoch = 1;
  } game_publication;

  std::uintptr_t native_ui_module = 0;
  void *ai_runtime_world = nullptr;

  template <class T> T &native_field(void *object, std::size_t offset) {
    return *reinterpret_cast<T *>(static_cast<char *>(object) + offset);
  }

#include "../src/scripting/save_services.inl"

  void completed(void *) {}
  std::uint32_t loaded(void *, int, const char *, int) { return 0; }
} // namespace

void mod_saves() {
  const auto directory =
      std::filesystem::temp_directory_path() / (L"s8-mod-save-check-" + std::to_wstring(GetCurrentProcessId()));
  std::filesystem::create_directory(directory);
  const auto game = directory / L"save.bin";
  auto compressed = game;
  compressed += L".s8mods.bin";

  auto legacy = game;
  legacy += L".s8mods";
  const auto path = game.string();
  alignas(std::max_align_t) std::array<char, 128> archive{};

  native_field<const char *>(archive.data(), 0x58) = path.c_str();
  native_field<std::size_t>(archive.data(), 0x68) = path.size();
  native_field<std::size_t>(archive.data(), 0x70) = path.size();
  archive_complete_save_hook.original = reinterpret_cast<void *>(&completed);
  archive_load_save_hook.original = reinterpret_cast<void *>(&loaded);

  std::ofstream(game, std::ios::binary) << "game save";

  std::string state;
  for (int i = 0; i < 10000; ++i)
    state += R"({"officer":123,"event":456})";
  archive_save_snapshots[archive.data()] = state;
  complete_archive_save(archive.data());
  assert(std::filesystem::file_size(compressed) < state.size() / 10);
  world_save_blob.clear();
  assert(load_archive_save(nullptr, 0, path.c_str(), 0) == 0);
  assert(world_save_blob == state);

  ModSaveHeader header;
  header.bytes = static_cast<std::uint32_t>(state.size());
  std::ifstream game_stream(game, std::ios::binary);
  std::istringstream state_stream(state);
  assert(hash_save_bytes(game_stream, header.game_hash));
  game_stream.close();
  assert(hash_save_bytes(state_stream, header.state_hash));

  {
    std::ofstream file(legacy, std::ios::binary);
    file.write(reinterpret_cast<const char *>(&header), sizeof(header));
    file.write(state.data(), static_cast<std::streamsize>(state.size()));
  }

  std::filesystem::remove(compressed);
  world_save_blob.clear();
  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob == state);

  const std::string newer = "new mod state";
  archive_save_snapshots[archive.data()] = newer;
  complete_archive_save(archive.data());
  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob == newer);

  Bytes valid;
  {
    std::ifstream file(compressed, std::ios::binary);
    valid.assign(std::istreambuf_iterator<char>(file), {});
  }

  {
    std::ofstream file(compressed, std::ios::binary | std::ios::app);
    file << 'x';
  }

  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());

  archive_save_snapshots[archive.data()] = newer;
  complete_archive_save(archive.data());
  std::ofstream(game, std::ios::binary | std::ios::trunc) << "different game save";
  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());

  std::filesystem::resize_file(compressed, 10);
  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());
  std::ofstream(game, std::ios::binary | std::ios::trunc) << "game save";
  std::memcpy(&header, valid.data(), sizeof(header));

  {
    std::ofstream file(compressed, std::ios::binary | std::ios::trunc);
    header.bytes = static_cast<std::uint32_t>(MAX_WORLD_SAVE_BYTES + 1);
    file.write(reinterpret_cast<const char *>(&header), sizeof(header));
    file.write(reinterpret_cast<const char *>(valid.data() + sizeof(header)), valid.size() - sizeof(header));
  }

  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());

  {
    std::ofstream file(compressed, std::ios::binary | std::ios::trunc);
    header.bytes = static_cast<std::uint32_t>(newer.size() + 1);
    file.write(reinterpret_cast<const char *>(&header), sizeof(header));
    file.write(reinterpret_cast<const char *>(valid.data() + sizeof(header)), valid.size() - sizeof(header));
  }

  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());

  {
    std::ofstream file(compressed, std::ios::binary | std::ios::trunc);
    header.bytes = static_cast<std::uint32_t>(newer.size());
    header.version = 99;
    file.write(reinterpret_cast<const char *>(&header), sizeof(header));
    file.write(reinterpret_cast<const char *>(valid.data() + sizeof(header)), valid.size() - sizeof(header));
  }

  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());
  std::filesystem::remove(compressed);
  std::filesystem::remove(legacy);
  load_archive_save(nullptr, 0, path.c_str(), 0);
  assert(world_save_blob.empty());

  const auto packed = zlib_pack(reinterpret_cast<const std::uint8_t *>(state.data()), state.size());
  assert(!zlib_unpack(packed.data(), packed.size(), state.size() - 1));
  assert(!zlib_unpack(packed.data(), packed.size() - 1, state.size()));
  std::filesystem::remove(game);
  std::filesystem::remove(directory);
}
