#pragma once

#include "city_expansion.h"

#include <filesystem>
#include <vector>

namespace s8::pungun::cities {

// 더한 도시의 배경음. tracks 는 52번부터의 곡 번호(풍운 bgm.append 의 순서)이고 -1 은 게임 곡 그대로다.
// 곡 자료는 풍운 모드가 게임 배경음 파일 끝에 붙여 둔다(tools/title-music/build_append.py).
bool install_city_music(std::uintptr_t module, std::vector<int> tracks, const std::filesystem::path& game_directory,
    const Log& log);

// 새 시나리오를 열거나 저장을 불러온 뒤 부른다. 외출 지도 곡을 끝낸다.
void reset_city_music();

} // namespace s8::pungun::cities
