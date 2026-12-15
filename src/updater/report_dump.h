#pragma once

#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace s8::updater {
struct ReportDump {
    std::shared_ptr<std::ifstream> file;
    std::wstring summary;
    std::uintmax_t size = 0;
    std::wstring name; // file name, as it goes into the bundle
};
ReportDump recent_game_dump(const std::filesystem::path &game);

// S8RPK_cheat_config.json as one short line: true/false options as bit flags, the rest as
// key=value, compressed (LZMS) and base64. tools/bug-report-worker/read_report.py reads it back.
std::wstring cheat_config_line(const std::filesystem::path &game);

// What goes with the dump: the save last loaded and last written (with their side files) and the
// registered officers (edit_*person* and PERSONDATA). Portraits (ADD_FACE) and settings never.
struct ReportFile {
    std::string name; // path inside the bundle
    std::filesystem::path path;
};
std::vector<ReportFile> report_files(const std::filesystem::path &game);

// "S8RZ", raw size, then the LZMS-compressed list of files (dump first). Empty when it fails.
std::string pack_report(const ReportDump &dump, const std::vector<ReportFile> &files);
}
