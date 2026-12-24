[CmdletBinding()]
param([Parameter(Mandatory)][string]$Compiler, [string]$SourceFile)
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
if (-not $SourceFile) { $SourceFile = Join-Path $root 'src/scripting/ai_transport_services.inl' }
$source = [IO.File]::ReadAllText($SourceFile)
$from = $source.IndexOf('bool ai_transport_staff_reserved(')
$to = $source.IndexOf('std::vector<void *> ai_transport_pool(')
if ($from -lt 0 -or $to -lt $from) { throw '담당자 보호 코드를 소스에서 찾지 못함' }
# 게임 호출만 대체하고 담당자 판정과 이동 검사는 현재 소스를 쓴다.
$body = $source.Substring($from, $to - $from)
$prefix = @'
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>
template<class T> T &native_field(void *object, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}
alignas(8) std::array<std::byte, 0x8000> world{};
alignas(8) std::array<std::byte, 0x400> city{}, other{}, officer{}, courier{}, plain{};
int force, player_force, corps, other_corps;
struct AiTransportStaff { void *world, *city, *force, *district, *administrator, *courier; int month; };
std::array<AiTransportStaff, 68> ai_transport_staff{};
std::atomic<bool> ai_transport_enabled{true};
void *ai_world() { return world.data(); }
bool ai_alive(void *object) { return object != nullptr; }
bool ai_is_city(void *, void *object) { return object == city.data() || object == other.data(); }
void *owner = &force;
void *ai_force_of(void *) { return owner; }
void *ai_player_force(void *) { return &player_force; }
int month = 100;
int ai_month(void *) { return month; }
void *arrived = nullptr;
bool ai_arrival_reserved(void *who, void *) { return who == arrived; }
std::vector<void *> refreshed;
bool ai_transport_refresh_administrator(void *c) { refreshed.push_back(c); return true; }
'@
$suffix = @'
int main() {
  int failures = 0;
  auto check = [&](bool condition, const char *name) {
    if (!condition) { std::cerr << name << '\n'; ++failures; }
  };
  native_field<std::uint8_t>(city.data(), 8) = 3;
  native_field<std::uint8_t>(other.data(), 8) = 4;
  native_field<void *>(city.data(), 0x90) = &corps;
  native_field<void *>(other.data(), 0x90) = &other_corps;
  for (auto *person : {officer.data(), courier.data(), plain.data()}) {
    native_field<void *>(person, 0x18) = &force;
    native_field<void *>(person, 0x20) = city.data();
  }
  ai_transport_staff[3] = {world.data(), city.data(), &force, &corps, officer.data(), courier.data(), month};
  check(!ai_posting_free(officer.data()), "내정 담당을 배치에서 뺌");
  check(!ai_posting_free(courier.data()), "수송 담당을 배치에서 뺌");
  check(ai_posting_free(plain.data()), "다른 장수는 게임 판단을 따름");
  arrived = plain.data();
  check(!ai_posting_free(plain.data()), "전선에 막 닿은 무장을 배치에서 뺌");
  arrived = nullptr;
  ++month;
  check(ai_posting_free(officer.data()), "지난달 예약은 쓰지 않음");
  --month;
  owner = &player_force;
  check(ai_posting_free(officer.data()), "플레이어 세력은 그대로 둠");
  owner = &force;
  native_field<void *>(officer.data(), 0x20) = nullptr;
  check(ai_posting_free(officer.data()), "소속 도시가 없어도 안전함");
  native_field<void *>(officer.data(), 0x20) = city.data();
  void *cities[] = {city.data(), other.data()};
  native_field<void **>(world.data(), 0x7378) = cities;
  native_field<void **>(world.data(), 0x7380) = cities + 2;
  ai_transport_reserve_corps(&corps);
  check(refreshed == std::vector<void *>{city.data()}, "배치할 군단의 도시만 담당자를 정함");
  ai_transport_enabled = false;
  ai_transport_reserve_corps(&corps);
  check(refreshed.size() == 1 && ai_posting_free(officer.data()), "수송 항목이 꺼지면 관여하지 않음");
  std::cout << "담당자 보호 검사 실패 " << failures << '\n';
  return failures ? 1 : 0;
}
'@
$output = Join-Path $root 'out/ai-posting-check'
[IO.Directory]::CreateDirectory($output) | Out-Null
$cpp = Join-Path $output 'check.cpp'
$exe = Join-Path $output 'check.exe'
[IO.File]::WriteAllText($cpp, "$prefix`n$body`n$suffix")
& $Compiler /nologo /std:c++latest /EHsc /utf-8 /Od "/Fo$output\check.obj" "/Fe$exe" $cpp
if ($LASTEXITCODE -ne 0) { throw '담당자 보호 검사 컴파일 실패' }
& $exe
if ($LASTEXITCODE -ne 0) { throw '담당자 보호 검사 실패' }
