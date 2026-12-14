#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace s8::pungun::cities {

struct MidHook;
inline constexpr std::uintptr_t CITY_WORLD_POINTER_RVA = 0x2E98BC8;
inline constexpr std::uint32_t EXPANDED_CITY_TABLE_OFFSET = 0x3C21770;

using Log = std::function<void(const std::string&)>;

// 작은 지도 간판 자리: x, y, 너비, 높이(좌표표 2C113B0 의 한 줄).
using Signboard = std::array<std::int32_t, 4>;

// 코드 자리에 쓴다(보호 풀고 쓰고 되돌림, 명령 캐시 비움).
bool write_code(std::uintptr_t address, const void* bytes, std::size_t size);

// 게임 모듈에서 ±2GB 안의 실행 가능한 쪽을 받는다(rel32 로 닿아야 하는 코드·자료용).
std::uint8_t* allocate_near(std::uintptr_t module, std::size_t size);

// 세력 곁 배열(force_cities)이 걸린 뒤 부른다. 세력 경계를 빈틈 두 칸이 아니라 더한 도시 수만큼 넓힌다.
void allow_force_extra();

// 게임 코드의 압축이 풀린 직후, 뿌리 객체가 할당되기 전에 부른다.
// 뿌리 할당·해제 크기를 늘려 꼬리에 새 도시 표 자리를 만든다. 실패하면 false.
bool enlarge_root(std::uintptr_t module, const Log& log);

// 뿌리 객체가 생긴 뒤 부른다. 더할 도시 객체를 만들고, 다른 스레드를 멈춘 채
// 도시 표 변위·경계·유효 검사·저장 개수, 세력 도시 배열, 작은 지도 간판을 한꺼번에 고친다.
// 더할 도시는 간판 자리 수만큼이다. 한 곳이라도 원래 바이트가 다르면 아무것도 고치지 않고 false.
// with_map 이면 지도 창 묶음(map-sites 의 map)도 고친다.
bool open_extra_cities(std::uintptr_t module, const std::vector<Signboard>& signboards, bool with_map,
    const Log& log, std::span<const MidHook> trace_hooks = {});

} // namespace s8::pungun::cities
