#include "../src/scripting/code_watch.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>

// CodeWatch over a made-up game image: what a hook library, a byte patch and our own hook leave behind.
namespace {
  using namespace s8::scripting;

  std::uint8_t *page(std::size_t size, std::uintptr_t near_to = 0) {
    for (std::uintptr_t step = near_to ? 0x100000 : 0;; step += 0x100000) {
      auto *memory = VirtualAlloc(reinterpret_cast<void *>(near_to ? (near_to & ~0xFFFFull) + step : 0), size,
                                  MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
      if (memory)
        return static_cast<std::uint8_t *>(memory);
      assert(near_to && step < 0x70000000);
    }
  }

  std::uintptr_t at(const std::uint8_t *pointer) { return reinterpret_cast<std::uintptr_t>(pointer); }

  void jump_near(std::uint8_t *site, const std::uint8_t *target) {
    const auto relative = static_cast<std::int32_t>(target - (site + 5));
    site[0] = 0xE9;
    std::memcpy(site + 1, &relative, 4);
  }

  void jump_far(std::uint8_t *site, const std::uint8_t *target) {
    const std::uint8_t head[]{0xFF, 0x25, 0, 0, 0, 0};
    std::memcpy(site, head, 6);
    std::memcpy(site + 6, &target, 8);
  }
}

void code_watch() {
  constexpr std::size_t size = 0x30000;
  auto *game = page(size);
  std::memset(game, 0x90, size);
  auto *stub = page(0x1000, at(game) + size);
  auto *other = page(0x1000), *own = page(0x1000);
  const ModuleRange image{at(game), at(game) + size, L"game.exe", false, false};

  const std::vector<ModuleRange> modules{image,
                                         {at(other), at(other) + 0x1000, L"other.dll", false, false},
                                         {at(own), at(own) + 0x1000, L"own.dll", false, true}};

  const std::vector<std::uintptr_t> starts{at(game) + 0x100, at(game) + 0x200};

  CodeWatch untouched;
  untouched.take_baseline(at(game), size);
  assert(untouched.ready());
  assert(untouched.scan(image, modules, starts).empty());

  // Already hooked before the baseline: found at a function start and through a stub, not at a stray E9.
  jump_far(game + 0x100, other + 0x20);
  jump_far(stub, other + 0x40);
  jump_near(game + 0x1234, stub);
  jump_near(game + 0x4321, stub + 0x800); // leads nowhere: the middle of some instruction

  CodeWatch watch;
  watch.take_baseline(at(game), size);
  auto changes = watch.scan(image, modules, starts);
  assert(changes.size() == 2);
  assert(changes[0].site == at(game) + 0x100 && changes[0].owner == L"other.dll" && !changes[0].ours);
  assert(changes[1].site == at(game) + 0x1234 && changes[1].owner == L"other.dll");

  // After the baseline: a jump over a chunk edge, our own hook, a stub that calls by register, a plain byte.
  jump_far(game + 0x10000 - 6, other + 0x60);
  jump_far(stub + 0x100, own + 0x10);
  jump_near(game + 0x200, stub + 0x100);
  std::memset(stub + 0x200, 0x50, 0x20);
  stub[0x220] = 0x48, stub[0x221] = 0xB8; // mov rax, other+0x80

  const auto *callback = other + 0x80;
  std::memcpy(stub + 0x222, &callback, 8);
  jump_near(game + 0x5003, stub + 0x200);
  game[0x20010] = 0xC3;
  changes = watch.scan(image, modules, starts);
  assert(changes.size() == 6);
  assert(changes[1].site == at(game) + 0x200 && changes[1].owner == L"own.dll" && changes[1].ours);
  assert(changes[3].site == at(game) + 0x5003 && changes[3].owner == L"other.dll");
  assert(changes[4].site == at(game) + 0x10000 - 6 && changes[4].target == at(other) + 0x60);
  assert(changes[5].site == at(game) + 0x20000 && changes[5].target == 0 && changes[5].owner.empty());

  // Put back: no longer reported.
  game[0x20010] = 0x90;
  assert(watch.scan(image, modules, starts).size() == 5);

  // A stub at the very end of its memory, and one that only goes back to the game beside it.
  auto *cave = page(0x1000, at(game) + size);
  jump_far(cave + 0xFF0, own + 0x30);
  jump_near(game + 0x6000, cave + 0xFF0);
  std::memset(cave + 0x10, 0x90, 8);
  jump_near(cave + 0x18, game + 0x7005);
  jump_near(game + 0x7000, cave + 0x10);
  changes = watch.scan(image, modules, starts);
  assert(changes.size() == 7);
  assert(changes[4].site == at(game) + 0x6000 && changes[4].owner == L"own.dll");
  assert(changes[5].site == at(game) + 0x7000 && changes[5].owner == L"own.dll" && changes[5].ours);

  // Nothing in the stub leads to its maker, but the maker's variables hold its address.
  auto *lone = page(0x1000, at(game) + size);
  jump_near(lone, game + 0x8005);
  jump_near(game + 0x8000, lone);
  assert(watch.scan(image, modules, starts)[6].owner.empty());

  std::memcpy(other + 0x200, &lone, 8);
  assert(watch.scan(image, modules, starts)[6].owner == L"other.dll");

  for (auto *memory : {game, stub, other, own, cave, lone})
    VirtualFree(memory, 0, MEM_RELEASE);
}
