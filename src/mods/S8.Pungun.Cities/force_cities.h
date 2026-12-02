#pragma once

#include "city_expansion.h"

namespace s8::pungun::cities {

// 세력(ForceData, 0x998 바이트씩 이어진 배열) +0x24E 의 도시별 바이트 배열은 51번까지만 자리가 있다(+0x284 부터 다른 칸).
// 읽고 쓰는 12곳을 우회해, 52번부터는 세력 번호(+8)마다 16바이트씩 놓은 곁 배열을 쓰게 한다.
// open_extra_cities 보다 먼저 부른다. 성공하면 세력 경계(SiteGroup::Force)를 더한 도시 수만큼 넓혀도 된다.
bool install_force_city_array(std::uintptr_t module, const Log& log);

// 새 시나리오를 연 뒤 부른다. 곁 배열을 0 으로 비운다(곁 배열은 저장되지 않는다).
void reset_force_city_array();

} // namespace s8::pungun::cities
