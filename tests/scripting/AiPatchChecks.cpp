// Check-AiPatches.ps1 이 현재 소스를 끼워 넣어 컴파일한다.
// 순정 실행 파일을 메모리에 펼쳐, 통합치트가 없을 때 우리 삽입 지점이 붙고 실행되고 그대로 되돌려지는지 본다.
#define NOMINMAX
#include "game/native_patch.h"
#include "platform/windows/code_memory.h"
#include "platform/windows/process_memory.h"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <mutex>
#include <string>
#include <utility>
#include <vector>
using namespace s8;
std::uintptr_t native_ui_module = 0;
namespace ui_detail { struct Hook { void *original = nullptr; }; }
int gate_answer = 0, seen_own = 0, selected_score = 0;
float seen_ratio = 0, seen_needed = 0;
void *seen_officer = nullptr;
bool ai_measured_march = false, ai_private_selection = false, ai_free_moves = false, ai_free_move_ready = false;
std::uint32_t ai_weapon_battlefields = 0xA01BA4;
ui_detail::Hook ai_free_move_hook{};
game::NativePatchGroup ai_formation_equipment_patches{};
std::uintptr_t ai_formation_equipment_cave = 0;

int ai_march_gate(float ratio, float needed) { return seen_ratio = ratio, seen_needed = needed, gate_answer; }
int ai_march_chance(float ratio, int own) { return seen_ratio = ratio, seen_own = own, 37; }
int ai_selection_score(void *officer, int score) { return seen_officer = officer, selected_score = score, score + 7; }

bool officer_allowed = false;
bool ai_posting_free(void *officer) { return seen_officer = officer, officer_allowed; }
bool ai_admin_free(void *officer) { return seen_officer = officer, officer_allowed; }
void ai_prepare_attack() {}
void ai_free_roll() {}
void ai_free_move_target() {}
void ai_free_depart() {}
void ai_free_move() {}
void ai_deputy_candidate() {}
void ai_weapon_candidate() {}
void ai_hold_weapons() {}
void ai_return_weapons() {}

template <class Detour> bool ai_ensure_hook(bool &ready, ui_detail::Hook &, std::uintptr_t, Detour *) {
  return ready = true;
}

void log_trait(const std::wstring &) {}
// @BODY@

int failures = 0;

void check(bool condition, const char *name) {
  if (!condition) {
    std::cerr << name << '\n';
    ++failures;
  }
}

struct Registers {
  std::uint64_t rax, rbx, rsi, rdi; float ratio, needed; std::uint64_t exit, r14;
};

// 게임 코드의 한 지점으로 뛰어들고, 도착 지점에 심은 코드로 돌아온다.
struct Runner {
  std::uint8_t *code;
  Runner() : code(
      static_cast<std::uint8_t *>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE))) {}

  void landing(std::uintptr_t rva, std::uint32_t number) {
    auto *at = reinterpret_cast<std::uint8_t *>(native_ui_module + rva);
    at[0] = 0x41, at[1] = 0xBA; // mov r10d, number
    std::memcpy(at + 2, &number, 4);
    at[6] = 0x49, at[7] = 0xBB; // mov r11, exit

    void *exit = code + 0x200;
    std::memcpy(at + 8, &exit, 8);
    at[16] = 0x41, at[17] = 0xFF, at[18] = 0xE3; // jmp r11
  }

  std::uint64_t run(std::uintptr_t rva, Registers &r) {
    const std::uint8_t enter[]{0x53, 0x56, 0x57, 0x55, 0x41, 0x56, 0x48, 0x83, 0xEC, 0x40, // push rbx,rsi,rdi,rbp,r14; sub rsp,40
                               0x0F, 0x29, 0x74, 0x24, 0x20, 0x0F, 0x29, 0x7C, 0x24, 0x30, // movaps [rsp+20],xmm6; [rsp+30],xmm7
                               0x48, 0x89, 0xCD, // mov rbp,rcx
                               0x48, 0x8B, 0x45, 0x00, 0x48, 0x8B, 0x5D, 0x08, 0x48, 0x8B, 0x75, 0x10, 0x48,
                               0x8B, 0x7D, 0x18,
                               0xF3, 0x0F, 0x10, 0x7D, 0x20, 0xF3, 0x0F, 0x10, 0x75, 0x24, // movss xmm7,[rbp+20]; xmm6,[rbp+24]
                               0x4C, 0x8B, 0x75, 0x30, // mov r14,[rbp+30]
                               0x49, 0xBB, 0, 0, 0, 0, 0, 0, 0, 0, 0x41, 0xFF, 0xE3};

    const std::uint8_t leave[]{0x48, 0x89, 0x45, 0x00, 0x48, 0x89, 0x5D, 0x08, 0x48, 0x89, 0x75, 0x10, 0x48,
        0x89, 0x7D, 0x18,
                               0xF3, 0x0F, 0x11, 0x7D, 0x20, 0xF3, 0x0F, 0x11, 0x75, 0x24, 0x4C, 0x89, 0x55, 0x28,
                               0x0F, 0x28, 0x74, 0x24, 0x20, 0x0F, 0x28, 0x7C, 0x24, 0x30,
                               0x48, 0x83, 0xC4, 0x40, 0x41, 0x5E, 0x5D, 0x5F, 0x5E, 0x5B, 0xC3};

    std::memcpy(code, enter, sizeof(enter));
    const auto target = native_ui_module + rva;
    std::memcpy(code + sizeof(enter) - 11, &target, 8);
    std::memcpy(code + 0x200, leave, sizeof(leave));
    reinterpret_cast<void (*)(Registers *)>(code)(&r);

    return r.exit;
  }
};

bool load(const char *path) {
  std::ifstream file(path, std::ios::binary);
  std::vector<char> raw((std::istreambuf_iterator<char>(file)), {});
  if (raw.size() < 0x1000)
    return false;

  const auto *headers =
      reinterpret_cast<IMAGE_NT_HEADERS64 *>(raw.data() + reinterpret_cast<IMAGE_DOS_HEADER *>(raw.data())->e_lfanew);
  auto *image =
      static_cast<char *>(VirtualAlloc(nullptr, headers->OptionalHeader.SizeOfImage, MEM_COMMIT | MEM_RESERVE,
        PAGE_EXECUTE_READWRITE));
  const auto *section = IMAGE_FIRST_SECTION(headers);
  for (int i = 0; image && i < headers->FileHeader.NumberOfSections; ++i)
    if (section[i].PointerToRawData + section[i].SizeOfRawData <= raw.size())
      std::memcpy(image + section[i].VirtualAddress, raw.data() + section[i].PointerToRawData,
        section[i].SizeOfRawData);
  native_ui_module = reinterpret_cast<std::uintptr_t>(image);

  return image != nullptr;
}

int main(int, char **arguments) {
  if (!load(arguments[1])) {
    std::cerr << "게임 이미지를 읽지 못함\n";
    return 1;
  }

  const auto *code = reinterpret_cast<const std::uint8_t *>(native_ui_module + 0x1440000);
  const std::vector<std::uint8_t> clean(code, code + 0x40000);
  const auto untouched = [&] { return std::equal(clean.begin(), clean.end(), code); };

  const std::pair<const char *, bool (*)(bool)> groups[]{{"전력비 출진", &set_ai_measured_march},
                                                         {"사병 선발", &set_ai_private_selection},
                                                         {"방랑군 이동", &set_ai_free_moves},
                                                         {"편성 병기", &set_ai_formation_equipment},
                                                         {"전기 공격", &set_ai_event_attack},
                                                         {"후방 무장 하한", &set_ai_rear_staff}};

  for (const auto &[name, set] : groups) {
    check(set(false) && untouched(), "켠 적 없이 꺼도 그대로");
    const bool on = set(true), changed = !untouched();
    const bool off = set(false), clean_again = untouched();
    const bool twice = set(true) && set(true) && set(false) && untouched();
    std::cout << name << ": 켜짐 " << on << " 바뀜 " << changed << " 꺼짐 " << off << " 원복 " << clean_again
        << " 반복 " << twice << '\n';
    check(on && changed && off && clean_again && twice, name);
  }

  bool together = true;
  for (const auto &[name, set] : groups)
    together = set(true) && together;
  check(together, "여섯 묶음을 함께 켬");

  // 후방 도시가 남기는 무장을 하나에서 둘로 올린다. 다른 모드가 먼저 고친 자리는 건드리지 않는다.
  auto *keep = reinterpret_cast<std::uint8_t *>(native_ui_module + 0x145183B);
  check(keep[0] == 0x41 && keep[1] == 0xB9 && keep[2] == 2 && !keep[3] && !keep[4] && !keep[5],
      "후방에 무장 둘을 남김");
  check(set_ai_rear_staff(false) && keep[2] == 1, "끄면 원작처럼 하나");
  const auto kept = std::exchange(ai_rear_staff_patch, {});
  keep[2] = 3;
  check(set_ai_rear_staff(true) && keep[2] == 3 && set_ai_rear_staff(false) && keep[2] == 3,
      "이미 바뀐 자리는 그대로 둠");
  keep[2] = 1;
  ai_rear_staff_patch = kept;

  Runner runner;
  alignas(16) static std::array<std::byte, 0x4000> settings{};
  *reinterpret_cast<int *>(settings.data() + 0x3A3C) = 64;
  *reinterpret_cast<int *>(settings.data() + 0x3A40) = 5;
  runner.landing(0x145B01B, 0);
  runner.landing(0x145B26B, 1);
  runner.landing(0x145B22D, 2);

  for (int answer = 0; answer < 3; ++answer) {
    gate_answer = answer;
    Registers r{0, 11, 22, 33, 103.5f, 120.25f, 99};
    check(runner.run(0x145B228, r) == static_cast<std::uint64_t>(answer), "판단 결과대로 갈림");
    check(seen_ratio == 103.5f && seen_needed == 120.25f && r.ratio == 103.5f && r.needed == 120.25f && r.rbx == 11 &&
        r.rsi == 22 && r.rdi == 33,
          "전력비를 넘기고 레지스터를 지킴");
  }

  runner.landing(0x145B256, 3);
  Registers roll{reinterpret_cast<std::uint64_t>(settings.data()), 0, 22, 33, 106.0f, 120.0f, 99};
  check(runner.run(0x145B250, roll) == 3 && roll.rbx == 37 && seen_ratio == 106.0f && seen_own == 64,
      "확률을 RBX 로 돌려줌");
  runner.landing(0x1463873, 4);

  Registers pick{0, 11, 500, reinterpret_cast<std::uint64_t>(settings.data()), 0, 0, 99};
  check(runner.run(0x146386E, pick) == 4 && static_cast<int>(pick.rsi) == 507 && seen_officer == settings.data() &&
      selected_score == 500,
        "선발 점수를 ESI 로 돌려줌");

  const auto word = [&](std::uintptr_t rva) { return *reinterpret_cast<std::uint64_t *>(native_ui_module + rva); };
  const auto before = word(0x144F68D);
  check(ai_ensure_posting_patches() && ai_ensure_posting_patches() && word(0x144F68D) != before, "배치와 행정 네 자리");

  struct {
    std::uintptr_t at, refused, next;
  } sites[]{
    {0x144F68D, 0x144F735, 0x144F695}, {0x144EDA8, 0x144EE58, 0x144EDB0},
                                                       {0x144E73D, 0x144E77D, 0x144E744},
                                                       {0x1460F27, 0x1460FB6, 0x1460F2F}
  };

  for (const auto &site : sites) {
    runner.landing(site.refused, 5);
    runner.landing(site.next, 6);

    const auto run = [&](std::uint64_t result, bool allowed) {
      officer_allowed = allowed;
      seen_officer = nullptr;

      // 장수 레지스터는 자리마다 달라 셋에 같은 값을 넣는다.
      const auto who = reinterpret_cast<std::uint64_t>(settings.data());
      Registers r{result, who, 22, who, 0, 0, 99, who};
      const auto exit = runner.run(site.at, r);
      check(r.rbx == who && r.rdi == who && r.rsi == 22, "레지스터를 지킴");

      return exit;
    };

    check(run(0, true) == 5 && !seen_officer, "게임이 거절한 장수는 묻지 않음");
    check(run(1, true) == 6 && seen_officer == settings.data(), "둘 다 허락하면 이어 감");
    check(run(1, false) == 5, "우리가 막으면 거절 쪽으로 감");
  }

  std::cout << "삽입 지점 검사 실패 " << failures << '\n';
  return failures ? 1 : 0;
}
