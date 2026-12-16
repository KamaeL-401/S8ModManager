#include "report_dump.h"

#include <nlohmann/json.hpp>

#include <windows.h>
#include <compressapi.h>
#include <shlobj.h>
#include <wincrypt.h>

#include <algorithm>
#include <format>
#include <sstream>

#pragma comment(lib, "cabinet.lib")
#pragma comment(lib, "crypt32.lib")

namespace s8::updater {
namespace {
namespace fs = std::filesystem;

constexpr std::uintmax_t max_file_bytes = 16 * 1024 * 1024;  // one save or officer file
constexpr std::uintmax_t max_extra_bytes = 64 * 1024 * 1024; // all of them together

// LZMS is the strongest method Windows ships; the reader uses the same API.
std::string compress(std::string_view raw) {
    COMPRESSOR_HANDLE handle = nullptr;
    if (!CreateCompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &handle))
        return {};
    SIZE_T needed = 0;
    Compress(handle, raw.data(), raw.size(), nullptr, 0, &needed);
    std::string packed(needed, '\0');
    SIZE_T used = 0;
    const bool done = needed && Compress(handle, raw.data(), raw.size(), packed.data(), packed.size(), &used);
    CloseCompressor(handle);
    packed.resize(done ? used : 0);
    return packed;
}

std::wstring base64(std::string_view bytes) {
    DWORD size = 0;
    const auto *data = reinterpret_cast<const BYTE *>(bytes.data());
    const DWORD flags = CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF;
    if (!CryptBinaryToStringW(data, static_cast<DWORD>(bytes.size()), flags, nullptr, &size))
        return {};
    std::wstring text(size, L'\0');
    if (!CryptBinaryToStringW(data, static_cast<DWORD>(bytes.size()), flags, text.data(), &size))
        return {};
    text.resize(size);
    return text;
}

std::string read_file(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream out;
    out << in.rdbuf();
    return std::move(out).str();
}

std::string narrow(const std::wstring &text) {
    const auto bytes = fs::path(text).u8string();
    return {bytes.begin(), bytes.end()};
}

// Where the game keeps its saves: beside the save it last used, or the usual place under Documents.
fs::path save_folder(const std::vector<fs::path> &saves) {
    if (!saves.empty())
        return saves.front().parent_path();
    PWSTR documents = nullptr;
    fs::path folder;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &documents)))
        folder = fs::path(documents) / L"KoeiTecmo" / L"SAN8R" / L"SAVE_DATA";
    CoTaskMemFree(documents);
    return folder;
}
} // namespace

std::wstring cheat_config_line(const fs::path &game) {
    std::ifstream in(game / L"S8RPK_cheat_config.json", std::ios::binary);
    if (!in)
        return L"치트 설정: 파일 없음\n";
    const auto config = nlohmann::ordered_json::parse(in, nullptr, false, true);
    if (!config.is_object())
        return L"치트 설정: 읽지 못함\n";
    std::string names, bits, rest;
    unsigned char byte = 0;
    int count = 0, enabled = 0;
    for (const auto &[key, value] : config.items()) {
        if (!value.is_boolean()) {
            rest += key + "=" + value.dump() + "\n";
            continue;
        }
        names += (count ? "," : "") + key;
        const bool on = value.get<bool>();
        enabled += on;
        byte |= static_cast<unsigned char>(on << (count % 8));
        if (++count % 8 == 0) {
            bits += std::format("{:02x}", byte);
            byte = 0;
        }
    }
    if (count % 8)
        bits += std::format("{:02x}", byte);
    const auto packed = compress(names + "\n" + bits + "\n" + rest);
    if (packed.empty())
        return L"치트 설정: 압축 실패\n";
    return std::format(L"치트 설정(켬 {}/{}): S8C1:{}\n", enabled, count, base64(packed));
}

std::vector<ReportFile> report_files(const fs::path &game) {
    std::vector<fs::path> saves;
    for (const auto *note : {L"last_load.txt", L"last_save.txt"}) {
        const auto text = read_file(game / L"scripts" / note);
        std::error_code error;
        const auto path = fs::path(std::u8string(text.begin(), text.end()));
        if (!text.empty() && fs::is_regular_file(path, error) && std::ranges::find(saves, path) == saves.end())
            saves.push_back(path);
    }
    std::vector<ReportFile> files;
    std::uintmax_t total = 0;
    auto add = [&](const std::string &name, const fs::path &path) {
        std::error_code error;
        const auto size = fs::file_size(path, error);
        if (error || size == 0 || size > max_file_bytes || total + size > max_extra_bytes)
            return;
        total += size;
        files.push_back({name, path});
    };
    // The log carries only the start of the module list; the run before is kept for a crash seen after a restart.
    for (const auto *name : {"module_watch.txt", "module_watch-prev.txt"})
        add(name, game / L"scripts" / name);
    const auto folder = save_folder(saves);
    std::error_code error;
    for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error)) {
        if (!it->is_regular_file(error))
            continue;
        const auto name = it->path().filename().wstring();
        // A save and its side files (.s8mods.bin, .cities.bin) share the save's whole name as a prefix.
        const bool save = std::ranges::any_of(saves, [&](const fs::path &used) {
            const auto base = used.filename().wstring();
            return name == base || name.starts_with(base + L".");
        });
        if (save)
            add("save/" + narrow(name), it->path());
        else if (name.starts_with(L"edit_") && name.find(L"person") != name.npos)
            add("persons/" + narrow(name), it->path());
    }
    const auto persons = folder.parent_path() / L"PERSONDATA";
    for (fs::recursive_directory_iterator it(persons, error), end; !error && it != end; it.increment(error))
        if (it->is_regular_file(error))
            add("persons/PERSONDATA/" + narrow(fs::relative(it->path(), persons, error).generic_wstring()), it->path());
    return files;
}

std::string pack_report(const ReportDump &dump, const std::vector<ReportFile> &files) {
    std::string raw = "S8RB";
    auto put = [&](const auto &value) { raw.append(reinterpret_cast<const char *>(&value), sizeof(value)); };
    auto entry = [&](const std::string &name, const std::string &data) {
        put(static_cast<std::uint16_t>(name.size()));
        raw += name;
        put(static_cast<std::uint64_t>(data.size()));
        raw += data;
    };
    std::string image(dump.size, '\0');
    dump.file->clear();
    dump.file->seekg(0);
    if (!dump.file->read(image.data(), static_cast<std::streamsize>(image.size())))
        return {};
    put(static_cast<std::uint32_t>(files.size() + 1));
    entry("dump/" + narrow(dump.name), image);
    for (const auto &file : files)
        entry(file.name, read_file(file.path));
    const auto packed = compress(raw);
    if (packed.empty())
        return {};
    std::string out = "S8RZ";
    const auto size = static_cast<std::uint64_t>(raw.size());
    out.append(reinterpret_cast<const char *>(&size), sizeof(size));
    return out + packed;
}
} // namespace s8::updater
