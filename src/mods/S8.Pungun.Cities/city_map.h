#pragma once

#include "city_expansion.h"

#include <filesystem>

namespace s8::pungun::cities {

// 중간 지도(910) 창에 더한 도시의 영역·커서·깃발·길을 만들고, 기존 도시 중 그림이 바뀐 곳을 새 그림으로 칠한다.
// 그림과 배치는 map 폴더(place.json, cities-map.json, *.g1t)에서 읽는다.
// open_extra_cities 보다 먼저 불러 준비만 한다(코드는 아직 쓰지 않는다). 실패하면 false(지도 창 묶음도 켜지 않는다).
bool install_city_map(std::uintptr_t module, std::span<const Signboard> signboards, const std::filesystem::path& folder,
    const Log& log);

// open_extra_cities 가 성공한 뒤 부른다. 준비해 둔 코드를 쓰고 지도 훅을 켠다.
void enable_city_map();

} // namespace s8::pungun::cities
