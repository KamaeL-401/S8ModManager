#pragma once

#include "city_expansion.h"

#include <filesystem>
#include <string>
#include <vector>

namespace s8::pungun::cities {

// cities.json 의 도시 한 곳. 번호는 표 순서(52, 53, …)로 매긴다.
struct CityDefinition {
    std::wstring name;
    std::vector<int> neighbours; // 이을 기존 도시 번호. 앞의 둘은 서로 이웃이어야 전장을 빌릴 수 있다.
    int kind_from = 0;           // 규모 정의·주(+0x10, +0x18)를 빌릴 도시
    int stats_from = 0;          // 새 판에서 내정 값(+0xC8, 0x20바이트)을 빌릴 도시
    int music = -1;              // 배경음 곡 번호(city_music.h). -1 이면 게임 곡
    Signboard signboard{};       // 작은 지도 간판 자리(x, y, 너비, 높이)
};

std::vector<CityDefinition> load_city_definitions(const std::filesystem::path& file, const Log& log);

// 새 시나리오(16C84F0)와 시나리오 자료 읽기(16C8BD0, 새 판과 불러오기 모두)가 51개 도시의 이웃·전장을 다시 만들므로,
// 둘이 돌아온 뒤 더한 도시를 다시 잇고 채운다.
bool install_city_links(std::uintptr_t module, std::vector<CityDefinition> definitions, const Log& log);

// cities.json 「addNative」로 새로 이은 원래 도시끼리의 길인지(순서 무관).
bool added_native_road(int a, int b);

} // namespace s8::pungun::cities
