#include "module_watch.h"

#include "../platform/windows/process_memory.h"
#include "code_watch.h"

#include <windows.h>

#include <psapi.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <filesystem>
#include <format>
#include <fstream>
#include <set>

namespace s8::scripting {
  namespace {
    namespace fs = std::filesystem;
    using platform::windows::is_committed_memory;
    using platform::windows::read_self;

    // Early scans are close together: issue 47 crashed on the title screen.
    constexpr DWORD first_waits_ms[]{3'000, 5'000, 7'000, 15'000, 30'000};
    constexpr wchar_t unchecked_code[] = L"게임 코드: 아직 풀리지 않았거나 읽지 못함";
    constexpr DWORD later_wait_ms = 60'000;
    constexpr std::size_t short_list = 40; // places for each owner at the top, which a report carries
    constexpr std::size_t long_list = 3000; // in the full lists at the end
    constexpr int max_log_lines = 12; // in mod_manager.log, per run

    fs::path game_folder, scripts_folder;
    std::wstring run_started;
    CodeWatch code;
    std::vector<std::uintptr_t> function_starts;
    ModuleRange image;
    std::atomic<bool> code_noted{false};
    HANDLE code_ready_event = nullptr;

    struct Module : ModuleRange {
      std::wstring line; // how it is written in the file
      bool in_game_folder = false;
    };

    // A pointer that should lead into a Windows or game DLL and does not.
    struct TableChange {
      std::wstring table, owner;
      bool ours = false;
      bool operator==(const TableChange &) const = default;
    };

    struct Snapshot {
      std::vector<Module> modules;
      std::vector<CodeChange> code;
      std::vector<TableChange> imports, graphics;
      bool code_checked = false;
    };

    std::wstring lower(std::wstring text) {
      CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
      return text;
    }

    std::string utf8(std::wstring_view text) {
      const int size =
          WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
      std::string narrow(size, '\0');
      WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), narrow.data(), size,
          nullptr, nullptr);

      return narrow;
    }

    std::wstring wide(const std::string &ascii) { return {ascii.begin(), ascii.end()}; }

    std::wstring now() {
      SYSTEMTIME time{};
      GetLocalTime(&time);
      return std::format(L"{:04}-{:02}-{:02} {:02}:{:02}:{:02}", time.wYear, time.wMonth, time.wDay, time.wHour,
                         time.wMinute, time.wSecond);
    }

    template <typename T> bool read_at(std::uintptr_t address, T &value) {
      return is_committed_memory(address, sizeof(value)) &&
             read_self(reinterpret_cast<const void *>(address), &value, sizeof(value));
    }

    bool read_headers(std::uintptr_t base, IMAGE_NT_HEADERS64 &headers) {
      IMAGE_DOS_HEADER dos{};
      return read_at(base, dos) && dos.e_magic == IMAGE_DOS_SIGNATURE && read_at(base + dos.e_lfanew, headers) &&
             headers.Signature == IMAGE_NT_SIGNATURE && headers.OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC;
    }

    std::vector<IMAGE_SECTION_HEADER> read_sections(std::uintptr_t base, const IMAGE_NT_HEADERS64 &headers) {
      IMAGE_DOS_HEADER dos{};
      std::vector<IMAGE_SECTION_HEADER> sections(headers.FileHeader.NumberOfSections);
      if (!read_at(base, dos))
        return {};

      const auto first =
          base + dos.e_lfanew + offsetof(IMAGE_NT_HEADERS64, OptionalHeader) + headers.FileHeader.SizeOfOptionalHeader;
      for (std::size_t index = 0; index < sections.size(); ++index)
        if (!read_at(first + index * sizeof(IMAGE_SECTION_HEADER), sections[index]))
          return {};

      return sections;
    }

    // From the loaded resource: the version API would bring in version.dll, which in the game
    // folder is often another tool's proxy.
    std::wstring file_version(HMODULE module) {
      const HRSRC found = FindResourceW(module, MAKEINTRESOURCEW(1), RT_VERSION);
      const HGLOBAL loaded = found ? LoadResource(module, found) : nullptr;
      const auto *bytes = static_cast<const std::uint8_t *>(loaded ? LockResource(loaded) : nullptr);
      const DWORD size = found ? SizeofResource(module, found) : 0;

      for (DWORD at = 0; bytes && at + sizeof(VS_FIXEDFILEINFO) <= size; at += 4) {
        VS_FIXEDFILEINFO info{};
        memcpy(&info, bytes + at, sizeof(info));
        if (info.dwSignature == VS_FFI_SIGNATURE)
          return std::format(L"{}.{}.{}.{}", HIWORD(info.dwFileVersionMS), LOWORD(info.dwFileVersionMS),
                             HIWORD(info.dwFileVersionLS), LOWORD(info.dwFileVersionLS));
      }

      return L"판 없음";
    }

    // Outside the game folder only the file name: a folder may carry the player's name, and this goes out with a report.
    std::wstring shown_path(const std::wstring &path, bool in_game_folder) {
      return in_game_folder ? path.substr(game_folder.wstring().size() + 1) : fs::path(path).filename().wstring();
    }

    bool under(const std::wstring &path, const fs::path &folder) {
      const auto start = lower(folder.wstring()) + L"\\";
      return lower(path).starts_with(start);
    }

    std::vector<Module> read_modules() {
      std::vector<HMODULE> handles(1024);
      DWORD needed = 0;
      if (!K32EnumProcessModules(GetCurrentProcess(), handles.data(),
          static_cast<DWORD>(handles.size() * sizeof(HMODULE)), &needed))
        return {};

      handles.resize(std::min<std::size_t>(handles.size(), needed / sizeof(HMODULE)));
      wchar_t windows[MAX_PATH]{};
      GetWindowsDirectoryW(windows, MAX_PATH);
      std::vector<Module> modules;

      for (const HMODULE handle : handles) {
        // Held while it is read: another thread may be unloading it.
        HMODULE held = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(handle), &held))
          continue;

        std::wstring path(2048, L'\0');
        path.resize(GetModuleFileNameW(held, path.data(), static_cast<DWORD>(path.size())));
        IMAGE_NT_HEADERS64 headers{};
        if (!path.empty() && read_headers(reinterpret_cast<std::uintptr_t>(held), headers)) {
          Module module;
          module.begin = reinterpret_cast<std::uintptr_t>(held);
          module.end = module.begin + headers.OptionalHeader.SizeOfImage;
          module.name = fs::path(path).filename().wstring();
          module.system = under(path, windows);
          module.in_game_folder = under(path, game_folder);

          const auto name = lower(module.name);
          module.ours = under(path, scripts_folder) ||
                        (module.in_game_folder && (name == L"xinput1_4.dll" || name == L"xinput1_3.dll"));
          if (!module.system)
            module.line =
            std::format(L"{} {} 크기 {:X} 시각 {:08X}", shown_path(path, module.in_game_folder), file_version(held),
                                      headers.OptionalHeader.SizeOfImage, headers.FileHeader.TimeDateStamp);
          modules.push_back(std::move(module));
        }

        FreeLibrary(held);
      }

      return modules;
    }

    // Each import slot against the DLL it names: a slot that leads into a third DLL outside Windows,
    // or into no DLL at all, was replaced. Proxies (hid.dll, version.dll) match their own names.
    std::vector<TableChange> read_imports(const std::vector<ModuleRange> &modules) {
      std::vector<TableChange> changes;
      IMAGE_NT_HEADERS64 headers{};
      if (!read_headers(image.begin, headers))
        return changes;

      const auto &directory = headers.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
      const auto read_name = [](std::uintptr_t address) {
        std::string name;
        for (char letter = 0; name.size() < 128 && read_at(address + name.size(), letter) && letter;)
          name += letter;
        return name;
      };

      for (std::uintptr_t at = image.begin + directory.VirtualAddress, end = at + directory.Size;
           directory.VirtualAddress && at + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= end; at +=
           sizeof(IMAGE_IMPORT_DESCRIPTOR)) {
        IMAGE_IMPORT_DESCRIPTOR library{};
        if (!read_at(at, library) || !library.Name || !library.FirstThunk)
          break;

        const auto name = read_name(image.begin + library.Name);
        for (std::uintptr_t slot = 0;; slot += sizeof(std::uintptr_t)) {
          std::uintptr_t target = 0, original = 0;
          if (!read_at(image.begin + library.FirstThunk + slot, target) || !target)
            break;

          const auto *owner = module_at(modules, target);
          if (owner && (owner->system || lower(owner->name) == lower(wide(name))))
            continue;

          if (library.OriginalFirstThunk)
            read_at(image.begin + library.OriginalFirstThunk + slot, original);
          const bool ordinal = original & IMAGE_ORDINAL_FLAG64;
          const auto function = original && !ordinal ? read_name(image.begin + original + sizeof(WORD)) : std::string();

          // A runtime DLL beside the game and a forwarding proxy also answer under another name.
          const auto *wanted = ordinal ? MAKEINTRESOURCEA(original & 0xFFFF) : function.c_str();
          if (const HMODULE named = GetModuleHandleA(name.c_str());
              named && (ordinal || !function.empty()) &&
              reinterpret_cast<std::uintptr_t>(GetProcAddress(named, wanted)) == target)
            continue;

          const auto shown =
              ordinal ? std::format(L"#{}", original & 0xFFFF) : function.empty() ? L"?" : wide(function);
          changes.push_back({wide(name) + L" " + shown, owner ? owner->name : L"", owner && owner->ours});
        }
      }

      return changes;
    }

    // Direct3D keeps its method tables in the DLL's own data. A pointer there into a DLL outside
    // Windows is a method someone replaced (the portrait tool's dinput8.dll does this).
    std::vector<TableChange> read_graphics(const std::vector<ModuleRange> &modules) {
      std::vector<TableChange> changes;
      for (const auto &library : modules) {
        const auto name = lower(library.name);
        if (!library.system || (name != L"d3d11.dll" && name != L"dxgi.dll"))
          continue;

        IMAGE_NT_HEADERS64 headers{};
        if (!read_headers(library.begin, headers))
          continue;

        for (const auto &section : read_sections(library.begin, headers)) {
          if (section.Characteristics & IMAGE_SCN_MEM_EXECUTE || !(section.Characteristics & IMAGE_SCN_MEM_READ))
            continue;

          std::vector<std::uintptr_t> words(section.Misc.VirtualSize / sizeof(std::uintptr_t));
          const auto start = library.begin + section.VirtualAddress;
          const auto bytes = words.size() * sizeof(std::uintptr_t);
          if (!bytes || !is_committed_memory(start, bytes) ||
              !read_self(reinterpret_cast<const void *>(start), words.data(), bytes))
            continue;

          for (std::size_t index = 0; index < words.size(); ++index)
            if (const auto *owner = words[index] ? module_at(modules, words[index]) : nullptr;
              owner && !owner->system && owner->begin != image.begin)
              changes.push_back(
                {std::format(L"{}+{:X}", library.name, start + index * sizeof(std::uintptr_t) - library.begin),
                                 owner->name, owner->ours});
        }
      }

      return changes;
    }

    std::wstring owner_name(const std::wstring &owner) { return owner.empty() ? L"주인 모름" : owner; }

    // "version.dll 14곳: 1C0825D 1C67106 …", one line for each owner.
    template <typename T, typename Place>
    std::wstring by_owner(const std::vector<T> &changes, bool ours, Place place, std::size_t limit = short_list) {
      std::map<std::wstring, std::vector<std::wstring>> owners;
      for (const auto &change : changes)
        if (change.ours == ours)
          owners[owner_name(change.owner)].push_back(place(change));
      std::wstring text;

      for (const auto &[owner, places] : owners) {
        text += std::format(L"  {} {}곳:", owner, places.size());
        for (std::size_t index = 0; index < std::min(places.size(), limit); ++index)
          text += L" " + places[index];
        text += places.size() > limit ? L" …\n" : L"\n";
      }

      return text;
    }

    std::wstring code_place(const CodeChange &change) { return std::format(L"{:X}", change.site - image.begin); }

    std::wstring describe(const Snapshot &snapshot) {
      const auto jumps = [&] {
        auto kept = snapshot.code;
        std::erase_if(kept, [](const CodeChange &change) { return !change.target; });
        return kept;
      }();
      const auto table_place = [](const TableChange &change) { return change.table; };
      const auto none = [](std::wstring text) { return text.empty() ? std::wstring(L"  없음\n") : text; };
      std::wstring folder, outside;
      std::size_t windows = 0;

      for (const auto &module : snapshot.modules) {
        windows += module.system;
        if (!module.system && !module.ours &&
            module.begin != reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)))
          (module.in_game_folder ? folder : outside) += L"  " + module.line + L"\n";
      }

      std::wstring own;
      for (const auto &module : snapshot.modules)
        if (module.ours)
          own += L"  " + module.line + L"\n";

      // What others did comes first: a report carries only the start of this file.
      std::wstring text = std::format(L"[모듈 감시] 실행 {} 갱신 {}\n", run_started, now());
      text += L"게임 폴더의 다른 모듈:\n" + none(folder);
      if (!snapshot.code_checked)
        text += std::wstring(unchecked_code) + L"\n";
      else
        text += L"다른 모듈이 게임 코드를 바꾼 자리:\n" + none(by_owner(jumps, false, code_place));
      text += L"바뀐 들여오기 표:\n" + none(by_owner(snapshot.imports, false, table_place));
      text += L"바뀐 그래픽 함수표:\n" + none(by_owner(snapshot.graphics, false, table_place));
      text += L"풍운·매니저 모듈:\n" + none(own);
      text += std::format(L"윈도우 밖 그 밖의 모듈(윈도우 모듈 {}개 생략):\n", windows) + none(outside);
      text += L"다른 모듈이 게임 코드를 바꾼 자리 전체:\n" + none(by_owner(jumps, false, code_place, long_list));
      text += L"풍운·매니저가 게임 코드를 바꾼 자리 전체:\n" + none(by_owner(jumps, true, code_place, long_list));

      std::wstring patches;
      std::size_t count = 0;
      for (const auto &change : snapshot.code)
        if (!change.target && count++ < long_list)
          patches += (count % 16 == 1 ? L"\n  " : L" ") + code_place(change);
      text += std::format(L"점프 없이 값만 바뀐 64바이트 칸 {}개(누가 바꿨는지 모름, 풍운·매니저 것 포함):",
          count) + patches + L"\n";

      return text;
    }

    void append_log(const std::wstring &line) {
      static int written = 0;
      if (written++ < max_log_lines)
        std::ofstream(scripts_folder / L"mod_manager.log", std::ios::app | std::ios::binary) << utf8(line) << "\r\n";
    }

    // mod_manager.log only gets a line when another module is seen changing something for the first time.
    void log_news(const Snapshot &snapshot) {
      static std::set<std::wstring> told;
      const auto tell = [&](const wchar_t *what, const std::wstring &owner, bool ours) {
        if (!ours && !owner.empty() && told.insert(what + owner).second)
          append_log(std::format(L"[모듈 감시] {} {} 이(가) {} 바꿈. 자리는 module_watch.txt", now().substr(11),
            owner, what));
      };

      for (const auto &change : snapshot.code)
        tell(L"게임 코드를", change.owner, change.ours);
      for (const auto &change : snapshot.imports)
        tell(L"들여오기 표를", change.owner, change.ours);
      for (const auto &change : snapshot.graphics)
        tell(L"그래픽 함수표를", change.owner, change.ours);
    }

    // Returns false when nothing differs from the last scan.
    bool scan(Snapshot &last) {
      Snapshot snapshot;
      snapshot.modules = read_modules();
      const std::vector<ModuleRange> ranges(snapshot.modules.begin(), snapshot.modules.end());
      snapshot.code_checked = code_noted.load(std::memory_order_acquire);

      if (snapshot.code_checked) {
        // Before the graphics DLLs start up the import table of a packed game is not filled in either.
        snapshot.code = code.scan(image, ranges, function_starts);
        snapshot.imports = read_imports(ranges);
        snapshot.graphics = read_graphics(ranges);
      }

      const bool same = std::ranges::equal(snapshot.modules, last.modules, {}, &Module::line, &Module::line) &&
                        snapshot.code == last.code && snapshot.imports == last.imports &&
                        snapshot.graphics == last.graphics &&
                        snapshot.code_checked == last.code_checked;
      last = std::move(snapshot);
      return !same;
    }

    DWORD WINAPI watch(void *) {
      try {
        const auto file = scripts_folder / L"module_watch.txt";
        // A run that ended before its code was looked at must not push out one that has something to tell.
        std::ifstream before(file, std::ios::binary);
        const std::string told((std::istreambuf_iterator<char>(before)), {});
        before.close();
        if (told.find(utf8(unchecked_code)) == told.npos)
          MoveFileExW(file.c_str(), (scripts_folder / L"module_watch-prev.txt").c_str(), MOVEFILE_REPLACE_EXISTING);

        Snapshot last;
        for (std::size_t round = 0;; ++round) {
          if (scan(last) || round == 0) {
            std::ofstream(file, std::ios::binary | std::ios::trunc) << utf8(describe(last));
            log_news(last);
          }

          WaitForSingleObject(code_ready_event,
              round < std::size(first_waits_ms) ? first_waits_ms[round] : later_wait_ms);
        }
      } catch (const std::exception &error) {
        // Only a record: the game goes on without it.
        OutputDebugStringA(error.what());
      } catch (...) {
      }

      return 0;
    }
  } // namespace

  void start_module_watch(const wchar_t *folder) {
    game_folder = folder;
    scripts_folder = game_folder / L"scripts";
    run_started = now();
    code_ready_event = CreateEventW(nullptr, FALSE, FALSE, nullptr); // auto-reset: wakes the watch once
    if (!code_ready_event)
      return; // without it the watch would not wait between scans

    if (const HANDLE thread = CreateThread(nullptr, 0, &watch, nullptr, 0, nullptr)) {
      SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL);
      CloseHandle(thread);
    }
  }

  void note_code_ready(std::uintptr_t game) try {
    IMAGE_NT_HEADERS64 headers{};
    if (!read_headers(game, headers))
      return;

    image = {game, game + headers.OptionalHeader.SizeOfImage, L"SAN8RPK.exe", false, false};
    const auto sections = read_sections(game, headers);
    const auto text = std::ranges::find_if(sections, [](const IMAGE_SECTION_HEADER &section) {
      return memcmp(section.Name, ".text", 6) == 0;
    });
    if (text == sections.end())
      return;

    const auto &directory = headers.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
    std::vector<RUNTIME_FUNCTION> functions(directory.Size / sizeof(RUNTIME_FUNCTION));
    const auto bytes = functions.size() * sizeof(RUNTIME_FUNCTION);
    if (bytes && is_committed_memory(game + directory.VirtualAddress, bytes) &&
        read_self(reinterpret_cast<const void *>(game + directory.VirtualAddress), functions.data(), bytes))
      for (const auto &function : functions)
        function_starts.push_back(game + function.BeginAddress);

    std::ranges::sort(function_starts);
    code.take_baseline(game + text->VirtualAddress, text->Misc.VirtualSize);
    code_noted.store(code.ready(), std::memory_order_release);
    SetEvent(code_ready_event);
  } catch (...) {
    // Short of memory: the game goes on without this record.
  }
}
