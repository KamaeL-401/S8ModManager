[CmdletBinding()]
param([Parameter(Mandatory)][string]$Compiler)
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$source = [IO.File]::ReadAllText((Join-Path $root 'src/scripting/ai_services.inl'))
$start = $source.IndexOf('constexpr std::int64_t ai_measured_lead')
$body = $source.Substring($start, $source.IndexOf('// Turn order', $start) - $start)
# 게임 호출만 대체하며 편성 함수의 판단과 병력 조정은 현재 소스를 사용한다.
$body = $body.Replace('reinterpret_cast<std::int32_t (*)(void *)>(native_ui_module + 0x189D160)(army)', 'count_soldiers(army)')
$body = $body.Replace('reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)()', 'game_settings.data()')
$prefix = @'
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
template<class T> T &native_field(void *object, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}
alignas(8) std::array<std::byte, 0x300> city{}, target{};
alignas(8) std::array<std::byte, 0x400> army{};
alignas(8) std::array<std::byte, 0x5000> game_settings{};
std::int64_t lead;
std::uintptr_t native_ui_module = 0;
bool ai_focus_enabled = true, ai_formation_enabled = true;
bool ai_alive(void *object) { return object != nullptr; }
void *ai_force_of(void *object) { return object; }
std::int64_t ai_city_power(void *) { return 1; }
std::int64_t ai_lead(void *, std::int64_t, void *, void *) { return lead; }
int threat;
int ai_home_reserve(void *c, void *, void *, bool) { return std::max(threat,(native_field<int>(c,0xC4)+9)/10); }
void *ai_world() { return nullptr; }
int target_weight = 100;
int ai_weak_weight(void *, void *) { return target_weight; }
int measured_units;
std::int64_t ai_lead(void *, std::int64_t power, void *, void *, void *, int units) {
  measured_units = units;
  return lead * power / native_field<std::int32_t>(city.data(), 0xC4);
}
void log_trait(const std::wstring &) {}
std::int32_t count_soldiers(void *object) {
  std::int32_t count = 0;
  for (int slot = 0; slot < 10; ++slot)
    count += native_field<std::int32_t>(object, 0x58 + slot * 0x48);
  return count;
}
std::uint8_t original(void *, void *, void *, std::int32_t) { return 1; }
struct { void *original; } ai_formation_hook{reinterpret_cast<void *>(&original)};
using AiFormation = std::uint8_t (*)(void *, void *, void *, std::int32_t);
#define _ReturnAddress() reinterpret_cast<void *>(0x145AA46)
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
  check(measured_units == 2, "병사를 가진 부대 수 전달");
  prepare(120, 2000);
  native_field<std::uint8_t>(city.data(), 0x39) = 10;
  check(ai_formation(nullptr, army.data(), nullptr, -1) == 0 && measured_units == 1, "실제 부대장 능력으로 출진 재평가");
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
