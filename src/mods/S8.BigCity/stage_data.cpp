// 도시 자료는 모드 폴더의 files/stage.data 한 벌뿐이다. 게임의 작은 묶음 파일 하나를 앞에 그대로 담고 그 뒤에 도시 자료를
// 이어 놓은 것이라, 게임이 그 묶음을 열 때 대신 열어 주면 읽고 푸는 일은 게임이 원래 하던 대로 한다.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "stage_data.h"

#include <cwchar>
#include <fstream>
#include <iterator>
#include <string>

namespace {
constexpr std::uintptr_t CREATE_FILE_IMPORT = 0x1FC2300;
constexpr wchar_t PACK_NAME[] = L"0x2b96a30d.fdata";  // tools/pack_bigcity_stage.py 의 DATA_FILE 과 같아야 한다

std::wstring stage_data;
using CreateFileFunction = decltype(&CreateFileW);
CreateFileFunction game_create_file = nullptr;

HANDLE WINAPI create_file(const wchar_t* path, DWORD access, DWORD share, SECURITY_ATTRIBUTES* security, DWORD mode,
                          DWORD flags, HANDLE like) {
    const std::size_t name = std::size(PACK_NAME) - 1;
    const std::size_t length = path ? std::wcslen(path) : 0;
    if (length >= name && _wcsicmp(path + length - name, PACK_NAME) == 0)
        path = stage_data.c_str();
    return game_create_file(path, access, share, security, mode, flags, like);
}
} // namespace

bool open_stage_data(const std::filesystem::path& path, const std::filesystem::path& game_folder) {
    std::ifstream pack(game_folder / L"0002" / PACK_NAME, std::ios::binary), data(path, std::ios::binary);
    const std::string original{std::istreambuf_iterator<char>(pack), {}};
    std::string head(original.size(), '\0');
    if (original.empty() || !data.read(head.data(), static_cast<std::streamsize>(head.size())) || head != original)
        return false;
    stage_data = path.wstring();
    return true;
}

bool serve_stage_data(std::uintptr_t game) {
    const auto slot = reinterpret_cast<void**>(game + CREATE_FILE_IMPORT);
    HMODULE owner = nullptr;
    if (!*slot || !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                      static_cast<const wchar_t*>(*slot), &owner))
        return false;

    DWORD before = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &before))
        return false;
    game_create_file = reinterpret_cast<CreateFileFunction>(*slot);
    InterlockedExchangePointer(slot, reinterpret_cast<void*>(&create_file));
    VirtualProtect(slot, sizeof(*slot), before, &before);
    return true;
}
