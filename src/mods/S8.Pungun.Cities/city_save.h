#pragma once

#include "city_expansion.h"

namespace s8::pungun::cities {

// 세력 곁 배열과 65~67번 비트는 게임 저장 파일에 들어가지 않는다.
// 저장이 끝나면(16D04C0) 저장 파일 옆 「…bin.cities.bin」에 쓰고, 불러오기(16CCC70)가 끝나면 읽어 채운다.
// 곁 파일이 없거나 형식이 다르면 둘 다 비운다.
bool install_city_save(std::uintptr_t module, const Log& log);
void reset_travel_distance();

} // namespace s8::pungun::cities
