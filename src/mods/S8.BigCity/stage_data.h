#pragma once

#include <cstdint>
#include <filesystem>

// 도시 자료 files/stage.data 가 이 게임에 맞는지 보고, 게임이 묶음 파일을 여는 데 끼어들어 그 자료를 대신 열어 준다.
bool open_stage_data(const std::filesystem::path& path, const std::filesystem::path& game_folder);
bool serve_stage_data(std::uintptr_t game);
