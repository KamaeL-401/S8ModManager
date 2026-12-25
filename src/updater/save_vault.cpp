#include "save_vault.h"
#include <compressapi.h>
#include <shlobj.h>
#include <algorithm>
#include <format>
#include <fstream>
#include <cstring>

#pragma comment(lib, "cabinet.lib")

namespace s8::updater::vault {
namespace {
constexpr std::array suffixes = {L"", L".s8mods.bin", L".cities.bin", L".s8mods"};
constexpr size_t max_file = 16 * 1024 * 1024;
constexpr size_t max_bundle = max_file * suffixes.size() + 256;

fs::path known(REFKNOWNFOLDERID id, const fs::path &child) {
    PWSTR value = nullptr;
    if (FAILED(SHGetKnownFolderPath(id, 0, nullptr, &value)))
        return {};

    auto path = fs::path(value) / child;
    CoTaskMemFree(value);
    return path;
}

bool excluded(const fs::path &p) {
    return _wcsnicmp(p.filename().c_str(), L"config", 6) == 0;
}

std::optional<Slot> parse_slot(std::wstring_view name) {
    Slot slot;
    slot.automatic = name.starts_with(L"auto_");
    if (slot.automatic)
        name.remove_prefix(5);
    if (!name.starts_with(L"savedata"))
        return {};

    name.remove_prefix(8);
    slot.pk = name.starts_with(L"PK");
    if (slot.pk)
        name.remove_prefix(2);
    if (name.size() != 8 || name.substr(2) != L"KR.bin" || name[0] < '0' || name[0] > '9' || name[1] < '0' ||
        name[1] > '9')
        return {};

    slot.number = (name[0] - '0') * 10 + name[1] - '0';
    if (!slot.number || slot.number > slot.maximum())
        return {};

    return slot;
}

struct Group {
    Slot slot;
    std::array<std::string, 4> parts;
    FILETIME date{};

    bool empty() const { return std::ranges::all_of(parts, &std::string::empty); }
};

template <class T> using Read = std::expected<T, std::wstring>;

Read<std::string> read(const fs::path &p, size_t cap) {
    std::error_code ec;
    const auto size = fs::file_size(p, ec);
    if (ec || !size || size > cap || fs::is_symlink(p, ec) || ec)
        return std::unexpected(L"파일 크기 또는 경로 확인 실패  " + p.filename().wstring());

    std::string bytes(static_cast<size_t>(size), '\0');
    std::ifstream stream(p, std::ios::binary);
    if (!stream.read(bytes.data(), bytes.size()) || stream.peek() != EOF)
        return std::unexpected(L"파일 읽기 실패  " + p.filename().wstring());

    return bytes;
}

Read<Group> load(const fs::path &dir, Slot slot) {
    Group group{slot};
    if (dir.empty())
        return std::unexpected(L"저장 경로를 찾지 못했습니다.");

    for (size_t i = 0; i < suffixes.size(); ++i) {
        auto path = dir / (slot.name() + suffixes[i]);
        WIN32_FILE_ATTRIBUTE_DATA info{};
        if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &info)) {
            if (GetLastError() == ERROR_FILE_NOT_FOUND)
                continue;
            return std::unexpected(L"저장 파일에 접근할 수 없습니다.  " + path.filename().wstring());
        }

        auto data = read(path, max_file);
        if (!data)
            return std::unexpected(data.error());

        if (i == 0)
            group.date = info.ftLastWriteTime;
        group.parts[i] = std::move(*data);
    }

    return group;
}

// 묶음에는 경로를 저장하지 않는다. 파일 이름은 판과 종류, 칸 번호, 고정된 확장자로만 만든다.
std::string encode(const Group &group) {
    std::string raw = "S8V1";
    raw.push_back(group.slot.pk);
    raw.push_back(group.slot.automatic);
    raw.push_back(static_cast<char>(group.slot.number));
    raw.append(reinterpret_cast<const char *>(&group.date), sizeof(FILETIME));

    for (const auto &part : group.parts) {
        const uint32_t length = static_cast<uint32_t>(part.size());
        raw.append(reinterpret_cast<const char *>(&length), sizeof(length));
        raw.append(part);
    }

    return raw;
}

std::wstring header_text(const std::string &bytes, size_t start, size_t chars) {
    std::wstring result(chars, 0);
    std::memcpy(result.data(), bytes.data() + start, chars * sizeof(wchar_t));
    result.resize(wcsnlen(result.data(), chars));
    std::replace(result.begin(), result.end(), L'\ue060', L'·');

    return result.empty() ? L"—" : result;
}

Row describe(const Group &group) {
    Row row{};
    row.slot = group.slot;
    const auto &base = group.parts[0];
    if (base.size() >= 0xca) {
        row.officer = header_text(base, 12, 26);
        row.scenario = header_text(base, 64, 69);
    } else
        row.officer = row.scenario = L"확인 불가";

    FILETIME local{};
    SYSTEMTIME t{};
    if (FileTimeToLocalFileTime(&group.date, &local) && FileTimeToSystemTime(&local, &t))
        row.date = std::format(L"{:04}-{:02}-{:02} {:02}:{:02}", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute);

    for (size_t i = 0; i < group.parts.size(); ++i) {
        if (i && !group.parts[i].empty())
            ++row.companions;
        if (i != 3)
            row.bytes += group.parts[i].size();
    }

    row.digest = sha256_text(encode(group));
    return row;
}

Read<Group> unpack(const fs::path &path) {
    auto file = read(path, max_bundle + 4096);
    if (!file)
        return std::unexpected(file.error());

    const std::wstring bad = L"보관 자료가 손상되었거나 지원하지 않는 형식입니다.";
    if (file->size() <= 64)
        return std::unexpected(bad);

    DECOMPRESSOR_HANDLE handle{};
    if (!CreateDecompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &handle))
        return std::unexpected(bad);

    size_t length = 0;
    auto body = file->data() + 64;
    auto size = file->size() - 64;
    Decompress(handle, body, size, nullptr, 0, &length);

    std::string raw(length <= max_bundle ? length : 0, '\0');
    bool ok = !raw.empty() && Decompress(handle, body, size, raw.data(), raw.size(), &length);
    CloseDecompressor(handle);
    if (!ok || length != raw.size() || raw.size() < 15 || !raw.starts_with("S8V1") ||
        sha256_text(raw) != file->substr(0, 64) || static_cast<unsigned char>(raw[4]) > 1 ||
        static_cast<unsigned char>(raw[5]) > 1)
        return std::unexpected(bad);

    Group group{{raw[5] != 0, raw[4] != 0, raw[6]}};
    if (group.slot.number < 1 || group.slot.number > group.slot.maximum())
        return std::unexpected(bad);

    std::memcpy(&group.date, raw.data() + 7, sizeof(FILETIME));
    std::string_view rest(raw.data() + 15, raw.size() - 15);

    for (auto &part : group.parts) {
        uint32_t n;
        if (rest.size() < sizeof(n))
            return std::unexpected(bad);

        std::memcpy(&n, rest.data(), sizeof(n));
        rest.remove_prefix(sizeof(n));
        if (n > max_file || n > rest.size())
            return std::unexpected(bad);

        part.assign(rest.substr(0, n));
        rest.remove_prefix(n);
    }

    if (!rest.empty() || group.parts[0].size() < 0xca)
        return std::unexpected(bad);

    return group;
}

std::wstring unique() {
    GUID guid{};
    if (FAILED(CoCreateGuid(&guid)))
        return {};

    wchar_t text[40]{};
    StringFromGUID2(guid, text, 40);
    return text;
}

Result write_new(const fs::path &target, const std::string &contents, const FILETIME *date = nullptr) {
    HANDLE h = CreateFileW(target.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return std::unexpected(L"파일 생성 실패  " + target.filename().wstring());

    DWORD written = 0;
    bool ok = WriteFile(h, contents.data(), static_cast<DWORD>(contents.size()), &written, nullptr) &&
              written == contents.size() && (!date || SetFileTime(h, nullptr, nullptr, date)) && FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok) {
        DeleteFileW(target.c_str());
        return std::unexpected(L"파일을 저장하지 못했습니다. 남은 디스크 공간을 확인해 주세요.");
    }

    return {};
}

Result backup(const Paths &dirs, const Group &group) {
    auto raw = encode(group);
    auto packed = sha256_text(raw);
    COMPRESSOR_HANDLE handle{};
    if (packed.empty() || !CreateCompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &handle))
        return std::unexpected(L"압축을 준비하지 못했습니다.");

    size_t needed = 0;
    Compress(handle, raw.data(), raw.size(), nullptr, 0, &needed);
    packed.resize(64 + needed);
    const bool ok = needed && Compress(handle, raw.data(), raw.size(), packed.data() + 64, needed, &needed);
    CloseCompressor(handle);
    if (!ok)
        return std::unexpected(L"저장 묶음 압축 실패");

    packed.resize(64 + needed);
    std::error_code ec;
    fs::create_directories(dirs.archive, ec);
    auto key = unique();
    if (ec || key.empty())
        return std::unexpected(L"보관함을 만들 수 없습니다.");

    auto tmp = dirs.archive / (key + L".tmp");
    auto result = write_new(tmp, packed);
    if (!result)
        return result;

    auto checked = unpack(tmp);
    auto target = dirs.archive / (group.slot.name() + L"-" + key + L".s8vault");
    if (!checked || encode(*checked) != raw || !MoveFileExW(tmp.c_str(), target.c_str(), MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp.c_str());
        return std::unexpected(L"보관 파일 검증 또는 확정 실패. 원본은 유지했습니다.");
    }

    return {};
}

// 같은 볼륨의 임시 디렉터리에 새 자료와 기존 자료를 분리한다. 원작 파일은 마지막에 공개한다.
Result replace_group(const Paths &dirs, const Group &current, const Group *next) {
    auto key = unique();
    auto temp = dirs.saves / (L".s8-" + key);
    std::error_code ec;
    if (key.empty() || !fs::create_directory(temp, ec))
        return std::unexpected(L"저장 폴더에서 임시 작업을 시작하지 못했습니다.");

    std::array<fs::path, 4> live, old, fresh;
    std::array<bool, 4> moved{}, installed{}, staged{};
    std::wstring error;

    for (size_t i = 0; i < suffixes.size(); ++i) {
        live[i] = dirs.saves / (current.slot.name() + suffixes[i]);
        old[i] = temp / (L"old" + std::to_wstring(i));
        fresh[i] = temp / (L"new" + std::to_wstring(i));
        if (!next || next->parts[i].empty())
            continue;

        auto result = write_new(fresh[i], next->parts[i], &next->date);
        if (!result) {
            error = result.error();
            break;
        }

        staged[i] = true;
    }

    for (size_t i = 0; error.empty() && i < suffixes.size(); ++i) {
        if (current.parts[i].empty()) {
            if (GetFileAttributesW(live[i].c_str()) != INVALID_FILE_ATTRIBUTES ||
                GetLastError() != ERROR_FILE_NOT_FOUND)
                error = L"저장 칸이 변경되었습니다. 다시 확인해 주세요.";
            continue;
        }

        if (!MoveFileW(live[i].c_str(), old[i].c_str())) {
            error = L"저장 파일을 옮길 수 없습니다. 사용 중인지 확인해 주세요.";
            break;
        }

        moved[i] = true;
        auto check = read(old[i], max_file);
        if (!check || *check != current.parts[i])
            error = L"보관 중 저장 자료가 바뀌었습니다.";
    }

    for (int i = 3; error.empty() && i >= 0; --i) {
        if (!staged[i])
            continue;
        if (!MoveFileW(fresh[i].c_str(), live[i].c_str())) {
            error = L"복원 파일을 저장 칸에 놓지 못했습니다.";
            break;
        }

        installed[i] = true;
    }

    bool clean = true;
    for (int i = 3; i >= 0; --i) {
        if (!error.empty() && installed[i])
            clean &= MoveFileW(live[i].c_str(), fresh[i].c_str()) != FALSE;
        if (moved[i]) {
            if (error.empty())
                clean &= DeleteFileW(old[i].c_str()) != FALSE;
            else
                clean &= MoveFileW(old[i].c_str(), live[i].c_str()) != FALSE;
        }

        if (staged[i] && (!installed[i] || !error.empty()))
            clean &= DeleteFileW(fresh[i].c_str()) != FALSE;
    }

    if (!clean || !RemoveDirectoryW(temp.c_str()))
        return std::unexpected(L"작업 정리가 끝나지 않았습니다. 보관함과 다음 폴더를 확인해 주세요.\n"
            + temp.wstring());
    if (!error.empty())
        return std::unexpected(error);

    return {};
}
} // namespace

Paths folders() {
    return {known(FOLDERID_Documents, L"KoeiTecmo\\SAN8R\\SAVE_DATA"),
            known(FOLDERID_LocalAppData, L"S8ModManager\\SaveVault")};
}

std::wstring Slot::name() const {
    return std::format(L"{}savedata{}{:02}KR.bin", automatic ? L"auto_" : L"", pk ? L"PK" : L"", number);
}

Usage usage(const fs::path &directory) {
    Usage result;
    std::error_code ec;
    fs::directory_iterator it(directory, ec);

    for (; !ec && it != fs::directory_iterator{}; it.increment(ec)) {
        auto &p = it->path();
        if (excluded(p) || _wcsicmp(p.extension().c_str(), L".bin") || !it->is_regular_file(ec))
            continue;

        const auto size = it->file_size(ec);
        if (ec)
            break;

        result.bytes += size;
        ++result.files;
    }

    result.readable = !ec;
    return result;
}

int Usage::percent() const {
    return static_cast<int>((std::max)(bytes * 100 / budget, uint64_t(files) * 100 / file_limit));
}

std::wstring Usage::label() const {
    if (!readable)
        return L"저장 폴더를 읽을 수 없습니다.";
    return std::format(L"{:.2f} / 10 메가바이트   ·   {} / 550개", bytes / 1e6, files);
}

Listing list(const Paths &dirs, bool archived) {
    Listing out;
    auto &dir = archived ? dirs.archive : dirs.saves;
    std::error_code ec;
    if (archived && !dir.empty() && !fs::exists(dir, ec) && !ec)
        return out;

    fs::directory_iterator it(dir, ec);
    for (; !ec && it != fs::directory_iterator{}; it.increment(ec)) {
        auto &path = it->path();
        if (excluded(path))
            continue;

        auto slot = parse_slot(path.filename().wstring());
        if (archived ? path.extension() != L".s8vault" : !slot)
            continue;

        auto group = archived ? unpack(path) : load(dir, *slot);
        if (!group || group->parts[0].size() < 0xca) {
            ++out.skipped;
            continue;
        }

        Row row = describe(*group);
        if (row.digest.empty()) {
            ++out.skipped;
            continue;
        }

        if (archived) {
            row.archive = path;
            row.packed = it->file_size(ec);
            if (ec)
                break;
        }

        out.rows.push_back(std::move(row));
    }

    if (ec)
        out.error = L"목록을 모두 읽지 못했습니다. 저장 폴더의 접근 권한을 확인하세요.";
    std::ranges::sort(out.rows, [](const Row &a, const Row &b) {
        return a.date != b.date ? a.date > b.date : a.slot.name() < b.slot.name();
    });
    return out;
}

Read<std::string> target_digest(const Paths &dirs, Slot slot) {
    auto current = load(dirs.saves, slot);
    if (!current)
        return std::unexpected(current.error());
    if (current->empty())
        return std::string{};
    if (current->parts[0].size() < 0xca)
        return std::unexpected(L"기존 저장 묶음이 불완전합니다. 다른 칸을 선택해 주세요.");

    auto digest = sha256_text(encode(*current));
    if (digest.empty())
        return std::unexpected(L"기존 자료를 확인할 수 없습니다.");

    return digest;
}

Result store(const Paths &dirs, const Row &row) {
    auto data = load(dirs.saves, row.slot);
    if (!data)
        return std::unexpected(data.error());
    if (row.digest.empty() || sha256_text(encode(*data)) != row.digest)
        return std::unexpected(L"목록을 연 뒤 저장 내용이 변경되었습니다.");

    auto result = backup(dirs, *data);
    if (!result)
        return result;

    return replace_group(dirs, *data, nullptr);
}

Result restore(const Paths &dirs, const Row &row, int number, std::string_view expected_target) {
    auto data = unpack(row.archive);
    if (!data)
        return std::unexpected(data.error());
    if (row.digest.empty() || sha256_text(encode(*data)) != row.digest)
        return std::unexpected(L"목록을 연 뒤 보관 내용이 변경되었습니다.");

    auto slot = data->slot;
    if (number < 1 || number > slot.maximum())
        return std::unexpected(L"복원할 칸을 선택하세요.");

    slot.number = number;
    auto current = load(dirs.saves, slot);
    if (!current)
        return std::unexpected(current.error());
    if (expected_target.empty() != current->empty() ||
        (!current->empty() && sha256_text(encode(*current)) != expected_target))
        return std::unexpected(L"복원할 칸의 내용이 변경되었습니다.");

    if (!current->empty()) {
        auto result = backup(dirs, *current);
        if (!result)
            return result;
    }

    return replace_group(dirs, *current, &*data);
}
} // namespace s8::updater::vault
