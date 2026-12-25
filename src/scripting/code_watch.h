#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace s8::scripting {
  struct ModuleRange {
    std::uintptr_t begin = 0, end = 0;
    std::wstring name;
    bool system = false; // under the Windows folder
    bool ours = false;   // the manager, the updater, or a DLL under scripts\mods
  };

  // A place in the game's code that no longer holds what the game unpacked.
  struct CodeChange {
    std::uintptr_t site = 0;
    std::uintptr_t target = 0; // where a jump or call leaves the game; 0 for a plain byte change
    std::wstring owner;        // module the jump ends in; empty when none could be told
    bool ours = false;

    bool operator==(const CodeChange &) const = default;
  };

  const ModuleRange *module_at(const std::vector<ModuleRange> &modules, std::uintptr_t address);

  // Finds changes by hash, 64 bytes at a time: a second copy of the 32MB code would cost a
  // player who is short of memory. It only reads, and never puts anything back.
  class CodeWatch {
  public:
    static constexpr std::size_t block_size = 64;
    // The code as the game unpacked it. Jumps that are already there are still found, once, by scan.
    void take_baseline(std::uintptr_t begin, std::size_t size);
    bool ready() const { return !hashes_.empty(); }

    // image: the game's whole range; a jump inside it is the game's own.
    // function_starts: sorted; where a jump out of the game cannot be the middle of an instruction.
    // Result is sorted by site.
    std::vector<CodeChange> scan(const ModuleRange &image, const std::vector<ModuleRange> &modules,
                                 const std::vector<std::uintptr_t> &function_starts);

  private:
    std::uintptr_t begin_ = 0;
    std::vector<std::uint32_t> hashes_;
    std::vector<std::uintptr_t> early_sites_;
    bool searched_all_ = false;
  };
}
