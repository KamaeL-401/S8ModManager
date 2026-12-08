#pragma once

#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

namespace s8::updater {
struct ReportDump {
    std::shared_ptr<std::ifstream> file;
    std::wstring summary;
    std::uintmax_t size = 0;
};
ReportDump recent_game_dump(const std::filesystem::path &game);
}
