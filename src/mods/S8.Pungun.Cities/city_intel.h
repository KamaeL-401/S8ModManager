#pragma once

#include "city_expansion.h"

namespace s8::pungun::cities {

// 남의 도시에 들어가기만 해서는 정보가 열리지 않게 하고, 첩보가 더한 도시에도 통하게 한다.
// 세력 곁 배열(install_force_city_array)의 빈 줄을 쓰므로 그 뒤에 부른다.
bool install_city_intel(std::uintptr_t module, int extra, const Log& log);

} // namespace s8::pungun::cities
