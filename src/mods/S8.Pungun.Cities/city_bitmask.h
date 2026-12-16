#pragma once

#include "city_expansion.h"

#include <span>

namespace s8::pungun::cities {

bool install_target_marks(std::uintptr_t module, std::size_t extra, const Log& log);
void reset_target_marks();

// 뿌리+0x1E4A10 의 칸 1~5 비트 묶음(u64, 비트 = 도시 번호-1)은 64번까지만 담는다.
// 65~67번은 경계(0x3F)에서 빠지므로, 묶음을 다루는 함수 둘과 같은 일을 하는 안쪽 코드 넷에 손잡이를 끼워
// 65~67번 비트만 따로 둔 칸 다섯에 넣고 뺀다. 저장 시 곁 파일의 각 바이트에 세 도시를 함께 담는다.
bool install_city_bitmask(std::uintptr_t module, const Log& log);

// 새 시나리오를 연 뒤 부른다. 65~67번 칸을 비운다.
void reset_city_bitmask();

// 저장·불러오기용: 65~67번 비트 칸(0~5, 1~5번만 쓴다).
std::span<std::uint8_t> city_bitmask_bytes();

} // namespace s8::pungun::cities
