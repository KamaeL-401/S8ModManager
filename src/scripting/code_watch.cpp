#include "code_watch.h"

#include "../platform/windows/process_memory.h"

#include <windows.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>

namespace s8::scripting {
  namespace {
    using platform::windows::is_committed_memory;
    using platform::windows::read_self;

    constexpr std::size_t chunk_size = 0x10000;
    constexpr std::size_t largest_allocation = 0x10000;
    constexpr std::size_t largest_stub_area = 0x400000; // beyond this it is someone's heap, not hook stubs
    constexpr std::size_t most_changes = 20000;         // the code was rewritten as a whole: no use listing more
    constexpr std::size_t longest_jump = 14; // FF 25 00000000 + address
    constexpr std::size_t stub_bytes = 128;
    constexpr std::size_t page_size = 0x1000;

    std::uint32_t hash_block(const std::uint8_t *bytes) {
      std::uint64_t value = 0x9E3779B97F4A7C15;
      for (std::size_t index = 0; index < CodeWatch::block_size; index += 8) {
        std::uint64_t word = 0;
        std::memcpy(&word, bytes + index, 8);
        value = (value ^ word) * 0xD6E8FEB86659FD93;
        value ^= value >> 32;
      }

      return static_cast<std::uint32_t>(value);
    }

    // Asked before reading: a failed read would be written down as an exception in our code.
    bool read_checked(std::uintptr_t address, std::uint8_t *out, std::size_t size) {
      return is_committed_memory(address, size) && read_self(reinterpret_cast<const void *>(address), out, size);
    }

    bool executable(std::uintptr_t address) {
      MEMORY_BASIC_INFORMATION page{};
      constexpr DWORD mask = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
      return VirtualQuery(reinterpret_cast<const void *>(address), &page, sizeof(page)) && page.State == MEM_COMMIT &&
             (page.Protect & mask) && !(page.Protect & PAGE_GUARD);
    }

    struct Jump {
      std::uintptr_t target = 0;
      std::size_t size = 0;
    };

    // The shapes hook libraries write. `available` bytes are readable at `code`.
    std::optional<Jump> decode_jump(const std::uint8_t *code, std::size_t available, std::uintptr_t site) {
      if (available >= 5 && (code[0] == 0xE9 || code[0] == 0xE8)) {
        std::int32_t relative = 0;
        std::memcpy(&relative, code + 1, 4);
        return Jump{site + 5 + relative, 5};
      }

      std::uintptr_t target = 0;
      if (available >= 14 && code[0] == 0xFF && code[1] == 0x25 && !code[2] && !code[3] && !code[4] && !code[5]) {
        std::memcpy(&target, code + 6, 8);
        return Jump{target, 14};
      }

      if (available >= 12 && code[0] == 0x48 && code[1] == 0xB8 && code[10] == 0xFF && code[11] == 0xE0) {
        std::memcpy(&target, code + 2, 8);
        return Jump{target, 12};
      }

      return std::nullopt;
    }

    // A hook usually lands in a stub outside every module first; the stub holds the address it goes on to.
    const ModuleRange *owner_of(std::uintptr_t target, const ModuleRange &image,
                                const std::vector<ModuleRange> &modules) {
      for (int hop = 0; hop < 4; ++hop) {
        if (const auto *module = module_at(modules, target))
          return module;

        std::array<std::uint8_t, stub_bytes> stub{};
        // MinHook fills its pages from the end, so the next page is often not there.
        if (!read_checked(target, stub.data(), stub.size()) &&
            !read_checked(target, stub.data(), std::min<std::size_t>(stub_bytes, page_size - target % page_size)))
          return nullptr;

        if (const auto next = decode_jump(stub.data(), stub.size(), target);
            next && stub[0] != 0xE8 && !(next->target >= image.begin && next->target < image.end)) {
          target = next->target;
          continue;
        }

        for (std::size_t index = 0; index + 8 <= stub.size(); ++index) {
          std::uintptr_t value = 0;
          std::memcpy(&value, stub.data() + index, 8);
          if (value >= image.begin && value < image.end)
            continue;
          if (const auto *module = module_at(modules, value); module && !module->system)
            return module;
        }

        return nullptr;
      }

      return nullptr;
    }

    std::uintptr_t allocation_of(std::uintptr_t address) {
      MEMORY_BASIC_INFORMATION page{};
      return VirtualQuery(reinterpret_cast<const void *>(address), &page, sizeof(page))
                 ? reinterpret_cast<std::uintptr_t>(page.AllocationBase)
                 : 0;
    }

    // Some stubs only jump back into the game. One allocation has one maker, so the module most
    // addresses in the whole allocation lead to is the owner of those too.
    const ModuleRange *owner_of_allocation(std::uintptr_t base, const ModuleRange &image,
                                           const std::vector<ModuleRange> &modules) {
      std::vector<std::uint8_t> bytes(largest_allocation);
      std::size_t size = 0;
      while (size < bytes.size() && allocation_of(base + size) == base &&
             read_checked(base + size, bytes.data() + size, page_size))
        size += page_size;
      std::map<const ModuleRange *, int> votes;

      for (std::size_t index = 0; index + 8 <= size; ++index) {
        std::uintptr_t value = 0;
        std::memcpy(&value, bytes.data() + index, 8);
        if (value < 0x10000 || value >> 47 || (value >= image.begin && value < image.end))
          continue;

        if (const auto *module = module_at(modules, value); module && !module->system)
          ++votes[module];
      }

      const auto most = std::ranges::max_element(votes, {}, [](const auto &vote) { return vote.second; });
      return most == votes.end() ? nullptr : most->first;
    }

    std::uintptr_t allocation_end(std::uintptr_t base) {
      auto end = base;
      for (MEMORY_BASIC_INFORMATION page{};
           VirtualQuery(reinterpret_cast<const void *>(end), &page, sizeof(page)) &&
           reinterpret_cast<std::uintptr_t>(page.AllocationBase) == base;)
        end += page.RegionSize;
      return end;
    }

    // Last clue: the maker keeps the allocation's address in its own variables. The cheat's
    // stubs hold nothing that leads back to it. One pass over every module's data for all of them.
    void find_keepers(std::map<std::uintptr_t, const ModuleRange *> &makers, const ModuleRange &image,
                      const std::vector<ModuleRange> &modules) {
      struct Allocation {
        std::uintptr_t begin, end;
        const ModuleRange **maker;
      };

      std::vector<Allocation> unknown;
      for (auto &[base, maker] : makers)
        if (const auto end = base && !maker ? allocation_end(base) : 0; end && end - base <= largest_stub_area)
          unknown.push_back({base, end, &maker});
      std::vector<std::uint8_t> bytes(largest_allocation);
      constexpr DWORD writable = PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

      for (const auto &module : modules) {
        if (unknown.empty())
          return;
        if (module.system || module.begin == image.begin)
          continue;

        MEMORY_BASIC_INFORMATION page{};
        for (auto at = module.begin;
            at < module.end && VirtualQuery(reinterpret_cast<const void *>(at), &page, sizeof(page));) {
          const auto end = std::min(module.end, reinterpret_cast<std::uintptr_t>(page.BaseAddress) + page.RegionSize);
          for (; page.State == MEM_COMMIT && (page.Protect & writable) && at < end; at += bytes.size()) {
            const auto size = std::min<std::size_t>(bytes.size(), end - at);
            if (!read_checked(at, bytes.data(), size))
              break;

            for (std::size_t index = 0; index + 8 <= size; index += 8) {
              std::uintptr_t value = 0;
              std::memcpy(&value, bytes.data() + index, 8);
              for (const auto &allocation : unknown)
                if (value >= allocation.begin && value < allocation.end && !*allocation.maker)
                  *allocation.maker = &module;
            }
          }

          at = end;
        }

        std::erase_if(unknown, [](const Allocation &allocation) { return *allocation.maker != nullptr; });
      }
    }
  } // namespace

  const ModuleRange *module_at(const std::vector<ModuleRange> &modules, std::uintptr_t address) {
    const auto found = std::ranges::find_if(
        modules, [&](const ModuleRange &module) { return address >= module.begin && address < module.end; });
    return found == modules.end() ? nullptr : &*found;
  }

  void CodeWatch::take_baseline(std::uintptr_t begin, std::size_t size) {
    begin_ = begin;
    early_sites_.clear();
    searched_all_ = false;
    std::vector<std::uint32_t> hashes(size / block_size);
    std::vector<std::uint8_t> chunk(chunk_size);

    for (std::size_t at = 0; at < hashes.size() * block_size; at += chunk_size) {
      const auto bytes = std::min(chunk_size, hashes.size() * block_size - at);
      if (!read_checked(begin + at, chunk.data(), bytes)) {
        hashes_.clear();
        return;
      }

      for (std::size_t offset = 0; offset < bytes; offset += block_size)
        hashes[(at + offset) / block_size] = hash_block(chunk.data() + offset);
    }

    hashes_ = std::move(hashes);
  }

  std::vector<CodeChange> CodeWatch::scan(const ModuleRange &image, const std::vector<ModuleRange> &modules,
                                          const std::vector<std::uintptr_t> &function_starts) {
    std::map<std::uintptr_t, CodeChange> found;
    const std::size_t size = hashes_.size() * block_size;
    const auto inside = [&](std::uintptr_t address) { return address >= image.begin && address < image.end; };

    const auto add = [&](std::uintptr_t site, std::uintptr_t target, const ModuleRange *owner) {
      found.insert_or_assign(site, CodeChange{site, target, owner ? owner->name : L"", owner && owner->ours});
    };

    bool read_all = true;
    if (!searched_all_)
      early_sites_.clear();

    // Each chunk is read with the bytes around it, so a jump across its edge is seen whole.
    std::vector<std::uint8_t> chunk(chunk_size + 2 * longest_jump);
    for (std::size_t at = 0; at < size; at += chunk_size) {
      const std::size_t before = at ? longest_jump : 0;
      const std::size_t bytes = std::min(chunk_size, size - at);
      const std::size_t after = std::min(longest_jump, size - at - bytes);
      const std::uintptr_t first = begin_ + at - before;
      const std::size_t length = before + bytes + after;

      if (!read_checked(first, chunk.data(), length)) {
        read_all = false;
        continue;
      }

      // Jumps from before the baseline: the bytes look unchanged, so an E9 here may be the middle of
      // an instruction. Counted only at a function's start, or when its stub leads into a module.
      if (!searched_all_)
        for (std::size_t offset = before; offset < before + bytes; ++offset) {
          const auto site = first + offset;
          const auto jump = decode_jump(chunk.data() + offset, length - offset, site);
          if (!jump || inside(jump->target) || !executable(jump->target))
            continue;

          const bool start = std::ranges::binary_search(function_starts, site);
          if (start || (!module_at(modules, jump->target) && owner_of(jump->target, image, modules)))
            early_sites_.push_back(site);
        }

      for (std::size_t offset = 0; offset < bytes; offset += block_size) {
        const std::size_t block = before + offset;
        if (hash_block(chunk.data() + block) == hashes_[(at + offset) / block_size])
          continue;

        bool explained = false;
        for (std::size_t start = block >= longest_jump - 1 ? block - (longest_jump - 1) : 0; start < block + block_size;
             ++start) {
          const auto jump = decode_jump(chunk.data() + start, length - start, first + start);
          if (!jump || start + jump->size <= block || inside(jump->target) || !executable(jump->target))
            continue;

          add(first + start, jump->target, owner_of(jump->target, image, modules));
          explained = true;
        }

        if (!explained && found.size() < most_changes)
          add(first + block, 0, nullptr);
      }
    }

    searched_all_ = searched_all_ || read_all;

    for (const auto site : early_sites_) {
      std::array<std::uint8_t, longest_jump> code{};
      if (found.contains(site) || !read_checked(site, code.data(), code.size()))
        continue;
      if (const auto jump = decode_jump(code.data(), code.size(), site); jump && !inside(jump->target))
        add(site, jump->target, owner_of(jump->target, image, modules));
    }

    std::map<std::uintptr_t, const ModuleRange *> makers;
    for (const auto &[site, change] : found) {
      if (!change.target || !change.owner.empty())
        continue;

      const auto base = allocation_of(change.target);
      const auto [maker, added] = makers.try_emplace(base, nullptr);
      if (added && base)
        maker->second = owner_of_allocation(base, image, modules);
    }

    find_keepers(makers, image, modules);
    for (auto &[site, change] : found)
      if (change.target && change.owner.empty())
        if (const auto *maker = makers[allocation_of(change.target)])
          add(site, change.target, maker);

    std::vector<CodeChange> changes;
    changes.reserve(found.size());
    for (auto &[site, change] : found)
      changes.push_back(std::move(change));

    return changes;
  }
}
