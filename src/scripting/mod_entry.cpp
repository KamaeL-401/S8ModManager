#include "crash_report.h"
#include "../platform/windows/process_memory.h"
#include "game_files.h"
#include "module_watch.h"
#include "native_ui.h"
#include "script_api.h"
#include "../platform/windows/hook.h"
#include "../../third_party/minhook/include/MinHook.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include <array>
#include <atomic>
#include <cwchar>
#include <fstream>

// Other tools (the 8리 scenario generator) search the file for this to tell the mod
// manager apart from other xinput1_4.dll files. Exported so the linker keeps it.
#define S8_STR2(x) #x
#define S8_STR(x) S8_STR2(x)
static_assert(s8::scripting::api_version == 23, "update the marker below");
extern "C" __declspec(dllexport) const char S8ModManagerMarker[] = "S8-MOD-MANAGER api" S8_STR(23);

// The mod manager enters the game as xinput1_4.dll, independently of the cheat
// proxies (hid/dxgi/dinput8). The game imports XInput by ordinal (2 and 3), so
// every forwarder keeps the system DLL's ordinal.
#pragma comment(linker, "/export:XInputGetState=C:\\Windows\\System32\\xinput1_4.XInputGetState,@2")
#pragma comment(linker, "/export:XInputSetState=C:\\Windows\\System32\\xinput1_4.XInputSetState,@3")
#pragma comment(linker, "/export:XInputGetCapabilities=C:\\Windows\\System32\\xinput1_4.XInputGetCapabilities,@4")
#pragma comment(linker, "/export:XInputEnable=C:\\Windows\\System32\\xinput1_4.XInputEnable,@5")
#pragma comment(linker, "/export:XInputGetAudioDeviceIds=C:\\Windows\\System32\\xinput1_4.XInputGetAudioDeviceIds,@6")
#pragma comment(linker, "/export:XInputGetBatteryInformation=C:\\Windows\\System32\\xinput1_4.XInputGetBatteryInformation,@7")
#pragma comment(linker, "/export:XInputGetKeystroke=C:\\Windows\\System32\\xinput1_4.XInputGetKeystroke,@8")
#pragma comment(linker, "/export:XInputGetStateEx=C:\\Windows\\System32\\xinput1_4.#100,@100,NONAME")
#pragma comment(linker, "/export:XInputWaitForGuideButton=C:\\Windows\\System32\\xinput1_4.#101,@101,NONAME")
#pragma comment(linker, "/export:XInputCancelGuideButtonWait=C:\\Windows\\System32\\xinput1_4.#102,@102,NONAME")
#pragma comment(linker, "/export:XInputPowerOffController=C:\\Windows\\System32\\xinput1_4.#103,@103,NONAME")
#pragma comment(linker, "/export:XInputGetBaseBusInformation=C:\\Windows\\System32\\xinput1_4.#104,@104,NONAME")
#pragma comment(linker, "/export:XInputGetCapabilitiesEx=C:\\Windows\\System32\\xinput1_4.#108,@108,NONAME")

namespace s8::scripting {
  const Connection &game_connection();
}

namespace {
  using namespace s8::scripting;

  constexpr DWORD poll_interval_ms = 100;
  constexpr DWORD unpack_timeout_ms = 120000;

  // Decryption is complete once these prologues (also checked by game_connection)
  // read back exactly. No component hooks them.
  struct Probe {
    std::uintptr_t rva;
    std::array<std::uint8_t, 16> bytes;
  };

  constexpr Probe probes[]{
      {0x145A6B0, {0x48, 0x8b, 0xc4, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8d}},
      {0x1461BA0, {0x44, 0x88, 0x4c, 0x24, 0x20, 0x57, 0x48, 0x83, 0xec, 0x50, 0x48, 0xc7, 0x44, 0x24, 0x30, 0xfe}},
      {0x194A050, {0x40, 0x55, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8d, 0xac, 0x24, 0x70, 0x5c}}};

  std::atomic<bool> stopping{false};
  std::uint32_t background_count = 0; // set in DllMain, before the manager thread starts

  // The first hook failure, written to scripts\mod_manager.log for diagnosis.
  struct HookFailure {
    const char *step = nullptr;
    std::uintptr_t rva = 0;
    int status = 0;
  } hook_failure;

  void record_failure(const char *step, void *target, int status) {
    if (hook_failure.step)
      return;
    const auto module = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    hook_failure = {step, reinterpret_cast<std::uintptr_t>(target) - module, status};
  }

  void write_log(const char *message) {
    wchar_t path[MAX_PATH]{};
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&write_log), &self);
    GetModuleFileNameW(self, path, MAX_PATH);
    if (wchar_t *slash = wcsrchr(path, L'\\'))
      wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), L"scripts\\mod_manager.log");
    std::ofstream(path, std::ios::app) << message << '\n';
  }

  // Rejections are shown only inside the game; other hosts (tests) stay silent.
  void report(Status status) {
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);
    const wchar_t *name = wcsrchr(image, L'\\');
    if (_wcsicmp(name ? name + 1 : image, L"SAN8RPK.exe") == 0)
      MessageBoxW(nullptr, status_message(status), L"모드 매니저 연결 거부", MB_OK | MB_ICONERROR);
    OutputDebugStringW(status_message(status));
  }

  bool code_ready(std::uintptr_t module) {
    for (const auto &probe : probes) {
      std::array<std::uint8_t, 16> current{};
      SIZE_T copied = 0;
      if (!s8::platform::windows::read_self(reinterpret_cast<const void *>(module + probe.rva), current.data(),
                             current.size(), &copied) ||
          current != probe.bytes)
        return false;

      // The protection shell decrypts while .text is not executable and then locks all of it at
      // once. Patching before that lock can fault halfway or leave the page non-executable.
      constexpr DWORD executable =
          PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
      MEMORY_BASIC_INFORMATION page{};
      if (!VirtualQuery(reinterpret_cast<const void *>(module + probe.rva), &page, sizeof(page)) ||
          !(page.Protect & executable))
        return false;
    }

    return true;
  }

  std::atomic<bool> batching_hooks{false};

  bool attach() {
    const auto initialized = s8::platform::windows::initialize_hooks();
    if (initialized != MH_OK && initialized != MH_ERROR_ALREADY_INITIALIZED)
      return false;

    UiHookApi hooks{};
    hooks.version = ui_host_version;
    hooks.size = sizeof(hooks);

    hooks.create = [](void *target, void *detour, void **original) -> int {
      const auto hook = s8::platform::windows::create_hook(target, detour);
      if (!hook) {
        record_failure("create", target, hook.error());
        return hook.error();
      }

      *original = hook->original;
      return 0;
    };

    hooks.enable = [](void *target) {
      const int status = batching_hooks.load() ? s8::platform::windows::queue_enable_hook({target, nullptr})
                                               : s8::platform::windows::enable_hook({target, nullptr});
      if (status != 0)
        record_failure("enable", target, status);
      return status;
    };

    hooks.disable = [](void *target) {
      return batching_hooks.load() ? s8::platform::windows::queue_disable_hook({target, nullptr})
                                   : s8::platform::windows::disable_hook({target, nullptr});
    };

    hooks.remove = [](void *target) { return s8::platform::windows::remove_hook({target, nullptr}); };

    // MH_EnableHook suspends every game thread on each call; with ~200 hooks that
    // took about 30 s and ran past the logo movie. Queue them and apply once.
    batching_hooks.store(true);
    const bool attached = attach_native_ui(hooks);
    batching_hooks.store(false);
    const int applied = s8::platform::windows::apply_queued_hooks();

    if (applied != MH_OK) {
      record_failure("apply", nullptr, applied);
      return false;
    }

    return attached;
  }

  bool in_game = false; // set in DllMain: the executable is SAN8RPK.exe

  DWORD WINAPI run_manager(void *) {
    // Before the unpack wait and independent of the code check: native mods
    // check their own patch sites and must work even if the manager declines.
    if (in_game) {
      wchar_t image[MAX_PATH]{};
      GetModuleFileNameW(nullptr, image, MAX_PATH);
      install_crash_report(std::filesystem::path(image).parent_path().c_str());
      start_module_watch(std::filesystem::path(image).parent_path().c_str());
      load_native_mods(std::filesystem::path(image).parent_path());
    }

    const auto module = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto started = GetTickCount64();

    while (!code_ready(module)) {
      if (stopping.load() || GetTickCount64() - started > unpack_timeout_ms) {
        OutputDebugStringW(L"[S8 mods] 게임 코드가 준비되지 않아 모드 매니저를 시작하지 않았습니다.\n");
        return 0;
      }

      Sleep(poll_interval_ms);
    }

    if (in_game)
      note_code_ready(module); // before our own hooks go in
    mark_dlc_faces(module);

    // game_connection() compares in-memory code and caches the result for the
    // process, so it must run only after the executable has been decrypted.
    const auto status = game_connection().status;
    if (status != Status::Ready) {
      report(status);
      return 0;
    }

    if (!attach()) {
      char line[160]{};
      sprintf_s(line, "hook %s failed: rva=0x%llX status=%d", hook_failure.step ? hook_failure.step : "init",
                static_cast<unsigned long long>(hook_failure.rva), hook_failure.status);
      write_log(line);
      report(Status::CodeMismatch);

      return 0;
    }

    apply_background_count(module, background_count);

    while (!stopping.load()) {
      mark_dlc_faces(module);
      refresh_game_publication();
      Sleep(poll_interval_ms);
    }

    return 0;
  }
} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(module);
    // Data files are changed before the game opens them; only inside the game,
    // not in the test hosts that load this DLL.
    wchar_t image[MAX_PATH]{};
    GetModuleFileNameW(nullptr, image, MAX_PATH);
    const wchar_t *name = wcsrchr(image, L'\\');
    in_game = _wcsicmp(name ? name + 1 : image, L"SAN8RPK.exe") == 0;
    if (in_game)
      background_count = apply_game_files(std::filesystem::path(image).parent_path());
    if (const HANDLE thread = CreateThread(nullptr, 0, &run_manager, nullptr, 0, nullptr))
      CloseHandle(thread);
  } else if (reason == DLL_PROCESS_DETACH) {
    stopping.store(true);
    if (reserved && in_game) // ExitProcess; a crash or a kill never gets here
      mark_clean_exit();
  }

  return TRUE;
}
