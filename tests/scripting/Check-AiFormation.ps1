[CmdletBinding()]
param([Parameter(Mandatory)][string]$Compiler, [string]$SourceFile)
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
if (-not $SourceFile) { $SourceFile = Join-Path $root 'src/scripting/ai_services.inl' }
$source = [IO.File]::ReadAllText($SourceFile)
function Get-Part([string]$From, [string]$To) {
  $start = $source.IndexOf($From)
  $end = if ($start -ge 0) { $source.IndexOf($To, $start) } else { -1 }
  if ($end -lt 0) { throw "소스에서 찾지 못함: $From" }
  $source.Substring($start, $end - $start)
}
$body = (Get-Part 'struct AiMarchLimit {' 'bool ai_march(bool (*original)') +
        (Get-Part 'constexpr std::int64_t ai_measured_lead' '// 원작 세력 배열을 바꾸지 않고')
$body = $body -replace '(?m)^#include .*$', ''
# 게임 호출만 대체하며 편성 함수의 판단과 병력 조정은 현재 소스를 사용한다.
$body = $body.Replace('reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army)', 'count_soldiers(army)')
$body = $body.Replace('reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()', 'game_settings.data()')
$prefix = @'
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <climits>
#include <string>
#include <utility>
template<class T> T &native_field(void *object, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}
alignas(8) std::array<std::byte, 0x300> city{}, target{}, elsewhere{}, enemy{}, player{};
alignas(8) std::array<std::byte, 0x400> army{};
alignas(8) std::array<std::byte, 0x5000> game_settings{};
alignas(8) std::array<std::byte, 0x8000> world{};
std::int64_t lead;
std::uintptr_t native_ui_module = 0, caller = 0x145AA46;
bool ai_focus_enabled = true, ai_formation_enabled = true;
void *ai_selection_army = nullptr;
bool ai_forming_vacant = false, ai_vacant_whole = false, ai_vacant_one_unit = false;
void *ai_free_attempt = nullptr, *ai_vacant_origin = nullptr;
std::int64_t ai_vacant_soldiers = 0;
constexpr int ai_front_officers = 5, ai_event_campaign = 800;
constexpr std::int64_t ai_war_least = 80, ai_probe_low = 60;
struct AiCandidateArmy { void *army = nullptr; };
AiCandidateArmy ai_candidates;
struct Focus { void *hammer = nullptr, *target = nullptr; };
std::array<Focus, 121> ai_focus{};
void *ai_world() { return world.data(); }
bool ai_alive(void *object) { return object != nullptr; }
bool ai_is_city(void *, void *object) { return object == city.data() || object == target.data() || object == elsewhere.data(); }
void *owner = city.data();
void *ai_force_of(void *object) { return object == target.data() ? enemy.data() : owner; }
void *ai_player_force(void *) { return player.data(); }
bool ai_history_on() { return false; }
bool ai_movable(void *, void *) { return true; }
int ai_officer_power(void *) { return 1; }
std::int64_t ai_city_power(void *) { return 1; }
int ai_region_weight(void *, void *) { return 0; }
bool ai_probe_march(void *, void *, bool = false) { return false; }
std::int64_t ai_enemy_pressure(void *, void *, void *) { return 0; }
std::int64_t ai_city_soldiers(void *c) { return native_field<int>(c, 0xC4); }
std::array<void *, 6> ai_neighbours(void *) { return {}; }
int threat;
int ai_home_reserve(void *c, void *, void *) { return std::max(threat, (native_field<int>(c, 0xC4) + 9) / 10); }
int target_weight = 100;
int ai_weak_weight(void *, void *) { return target_weight; }
std::int64_t ai_lead(void *, std::int64_t power, void *, void *) {
  return power == 1 ? lead : lead * power / native_field<std::int32_t>(city.data(), 0xC4);
}
void log_trait(const std::wstring &) {}
std::int32_t count_soldiers(void *object) {
  std::int32_t count = 0;
  for (int slot = 0; slot < 10; ++slot)
    count += native_field<std::int32_t>(object, 0x58 + slot * 0x48);
  return count;
}
int refined = 0, refined_soldiers = 0;
bool ai_refine_formation(void *object, bool = false) { ++refined; refined_soldiers = count_soldiers(object); return true; }
std::uint8_t original(void *, void *, void *, std::int32_t) { return 1; }
struct { void *original; } ai_formation_hook{reinterpret_cast<void *>(&original)};
using AiFormation = std::uint8_t (*)(void *, void *, void *, std::int32_t);
#define _ReturnAddress() reinterpret_cast<void *>(caller)
'@
$suffix = @'
void prepare(std::int64_t value, int food, int home = 1000, int formed = 1000) {
  city.fill({}); target.fill({}); army.fill({}); game_settings.fill({});
  native_field<void *>(army.data(), 0) = city.data();
  native_field<void *>(city.data(), 0xA8) = target.data();
  native_field<std::int32_t>(city.data(), 0xC4) = home;
  native_field<std::uint32_t>(city.data(), 0xC0) = food;
  native_field<std::int32_t>(army.data(), 0x58) = formed;
  native_field<std::int32_t>(game_settings.data(), 0x3A68) = 1;
  native_field<std::uint32_t>(game_settings.data(), 0x1A80) = 1;
  native_field<std::uint8_t>(city.data(), 0x39) = 50;
  for (int slot = 0; slot < 2; ++slot) {
    native_field<void *>(army.data(), 0x30 + slot * 0x48) = city.data();
    native_field<void *>(army.data(), 0x48 + slot * 0x48) = target.data();
  }
  lead = value;
}
int main() {
  int failures = 0;
  auto check = [&](bool condition, const char *name) {
    if (!condition) { std::cerr << name << '\n'; ++failures; }
  };
  prepare(120, 500);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 0, "군량 축소 뒤 열세인 군은 출진 취소");
  check(count_soldiers(army.data()) == 500, "군량 상한 적용");
  prepare(250, 500);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1, "군량 축소 뒤 우세이면 출진");
  prepare(1000, 50000, 100000, 90000);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1 && count_soldiers(army.data()) == 45000,
        "원편성 기준 적정 투입을 유지하고 군량을 적용");
  prepare(110, 2000);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 0 && count_soldiers(army.data()) == 900,
        "잔류 병력 조정 뒤 우세도 검사");
  prepare(120, 2000);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1 && count_soldiers(army.data()) == 900,
        "병사 한 할을 남기고 우세이면 출진");
  prepare(112, 2000);
  native_field<std::int32_t>(army.data(), 0x58) = 501;
  native_field<std::int32_t>(army.data(), 0xA0) = 499;
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1 && count_soldiers(army.data()) == 899,
        "부대별 정수 나눗셈 뒤 실제 합계 사용");
  prepare(120, 2000);
  native_field<std::uint8_t>(city.data(), 0x39) = 10;
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 0, "실제 부대장 능력으로 출진 재평가");
  prepare(120, 2000);
  threat = 800;
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 0 && count_soldiers(army.data()) == 200, "반격 수비병 확보 뒤 열세이면 출진 취소");
  threat = 0;
  prepare(105, 2000);
  native_field<int>(army.data(), 0x58) = 500;
  native_field<int>(army.data(), 0xA0) = 500;
  target_weight = 200;
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1, "두 부대로 마지막 도시 접전 허용");
  target_weight = 100;
  ai_focus_enabled = false;
  prepare(50, 500);
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 1 && count_soldiers(army.data()) == 500,
        "주공 기능이 꺼지면 군량 조정만 적용");

  // 194A050 이 부대를 버리고 다시 편성하는 흐름. 묶음은 +8 목적지, +18 판단에 쓴 부대다.
  alignas(8) static std::array<std::byte, 0x400> packet{}, second{};
  static std::array<int, 3> rebuilt{};
  static void *rebuilt_target = nullptr;
  static bool (*const depart)(void *) = [](void *) {
    second.fill({});
    native_field<void *>(second.data(), 0) = city.data();
    native_field<void *>(second.data(), 0x10) = rebuilt_target;
    for (int slot = 0; slot < 3; ++slot) {
      native_field<void *>(second.data(), 0x30 + slot * 0x48) = city.data();
      native_field<int>(second.data(), 0x58 + slot * 0x48) = rebuilt[slot];
    }
    caller = 0x194A554;
    const bool formed = ai_formation(nullptr, second.data(), nullptr, -1);
    caller = 0x145AA46;
    return formed;
  };
  const auto march = [&](int decided, std::array<int, 3> units, void *to) {
    packet.fill({});
    native_field<void *>(packet.data(), 8) = target.data();
    native_field<void *>(packet.data(), 0x18) = city.data();
    native_field<int>(packet.data(), 0x18 + 0x58) = decided;
    rebuilt = units;
    rebuilt_target = to;
    refined = refined_soldiers = 0;
    ai_run_march(depart, packet.data());
    return count_soldiers(second.data());
  };
  prepare(250, 500);
  for (const bool focus : {false, true}) {
    ai_focus_enabled = focus;
    check(march(500, {600, 300, 100}, target.data()) == 500, "실제 출진도 판단 때 병사 수를 지킴");
    check(native_field<int>(second.data(), 0x58) == 300 && native_field<int>(second.data(), 0xE8) == 50, "부대마다 같은 비율로 줄임");
    check(refined == 1 && refined_soldiers == 500, "줄인 병사로 비용을 다시 맞춤");
  }
  check(march(1000, {1001, 1001, 1001}, target.data()) <= 1000, "나머지가 있어도 한도를 넘지 않음");
  check(march(900, {300, 300, 100}, target.data()) == 700, "한도보다 적으면 그대로 둠");
  check(march(500, {600, 300, 100}, elsewhere.data()) == 1000, "목적지가 다른 편성에는 쓰지 않음");
  check(march(0, {600, 300, 100}, target.data()) == 1000, "판단 편성이 없는 출진은 그대로 둠");
  owner = player.data();
  check(march(500, {600, 300, 100}, target.data()) == 1000, "플레이어 세력 출진은 그대로 둠");
  owner = city.data();
  ai_free_attempt = city.data();
  check(march(500, {600, 300, 100}, target.data()) == 1000, "방랑군 시도는 그대로 둠");
  ai_free_attempt = nullptr;
  ai_forming_vacant = ai_vacant_whole = true;
  ai_vacant_origin = city.data();
  check(march(500, {600, 300, 100}, target.data()) == 500, "빈 도시 출진도 한도를 지킴");
  ai_forming_vacant = ai_vacant_whole = false;
  march(500, {600, 300, 100}, target.data());
  depart(nullptr);
  check(count_soldiers(second.data()) == 1000 && !ai_march_limit.soldiers, "출진이 끝나면 한도를 비움");
  std::cout << "편성 행동 검사 실패 " << failures << '\n';
  return failures ? 1 : 0;
}
'@
$output = Join-Path $root 'out/ai-formation-check'
[IO.Directory]::CreateDirectory($output) | Out-Null
$cpp = Join-Path $output 'check.cpp'
$exe = Join-Path $output 'check.exe'
[IO.File]::WriteAllText($cpp, "$prefix`n$body`n$suffix")
& $Compiler /nologo /std:c++latest /EHsc /utf-8 /Od "/Fo$output\check.obj" "/Fe$exe" $cpp
if ($LASTEXITCODE -ne 0) { throw '편성 행동 검사 컴파일 실패' }
& $exe
if ($LASTEXITCODE -ne 0) { throw '편성 행동 검사 실패' }
