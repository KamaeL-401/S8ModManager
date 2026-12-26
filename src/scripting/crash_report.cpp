#include "crash_report.h"
#include "../platform/windows/hook.h"
#include <intrin.h>
#include <cstdint>
#include <cstring>

#include <windows.h>

#include <dbghelp.h>
#include <d3d11.h>
#include <psapi.h>
#include <tlhelp32.h>

#include <atomic>
#include <cstdio>
#include <cwchar>

// A crash in game code leaves no managed exception in mod_manager.log, so a player's
// report says only "it crashed". This writes where it crashed, as module+offset with
// the return addresses found on the stack, and a small dump next to the log.
namespace s8::scripting {
  namespace {
    using MiniDumpWrite = BOOL(WINAPI *)(HANDLE, DWORD, HANDLE, MINIDUMP_TYPE, PMINIDUMP_EXCEPTION_INFORMATION,
                                         PMINIDUMP_USER_STREAM_INFORMATION, PMINIDUMP_CALLBACK_INFORMATION);

    constexpr int stack_words_scanned = 512;
    constexpr int max_stack_frames = 16;

    wchar_t scripts_folder[MAX_PATH]{};
    MiniDumpWrite write_dump = nullptr;
    LPTOP_LEVEL_EXCEPTION_FILTER previous_filter = nullptr;
    thread_local EditWindowTrace *edit_window_trace = nullptr;
    // Separate budgets keep earlier unrelated faults from hiding the editor path.
    std::atomic<std::uintptr_t> fault_sites[2][16]{};
    bool first_fault_at(std::uintptr_t address) {
      for (auto &site : fault_sites[edit_window_trace != nullptr]) {
        std::uintptr_t existing = 0;
        if (site.compare_exchange_strong(existing, address, std::memory_order_relaxed))
          return true;
        if (existing == address)
          return false;
      }
      return false;
    }
    // One dump per kind and run. A shared flag let an early handled fault use up the run's
    // only dump, so a later hang or crash left none (issue 29).
    std::atomic<bool> dumped_hang{false}, dumped_stall{false}, dumped_exit{false}, dumped_crash{false},
        dumped_code{false}, dumped_memory{false};
    // 같은 스레드에서 바로 앞에 본 예외. 이슈 39 시험(12-15)에서 게임이 먼저 다른 예외를 던지고
    // 원작 튕김 처리기 안에서 다시 접근 위반으로 죽었는데, 첫 예외는 접근 위반이 아니라 기록에 없었다.
    struct SeenException {
      DWORD code;
      std::uintptr_t address;
      ULONGLONG ticks;
    };
    thread_local SeenException last_seen{};
    // 관찰 덤프는 세 장까지. 한 장이면 앞서 넘어간 예외가 써 버려 진짜 튕김 때 남지 않았다(12-15).
    constexpr int fault_dump_limit = 3;
    std::atomic<int> fault_dumps{0};
    bool take_fault_dump() { return fault_dumps.fetch_add(1) < fault_dump_limit; }

    std::atomic<bool> &dump_budget(const wchar_t *kind) {
      if (wcscmp(kind, L"exit") == 0)
        return dumped_exit;
      if (wcscmp(kind, L"code") == 0)
        return dumped_code;
      if (wcscmp(kind, L"memory") == 0)
        return dumped_memory;
      if (wcscmp(kind, L"hang") == 0)
        return dumped_hang;
      if (wcscmp(kind, L"stall") == 0)
        return dumped_stall;
      return dumped_crash;
    }

    bool fatal(DWORD code) {
      switch (code) {
      case EXCEPTION_ACCESS_VIOLATION:
      case EXCEPTION_ILLEGAL_INSTRUCTION:
      case EXCEPTION_PRIV_INSTRUCTION:
      case EXCEPTION_INT_DIVIDE_BY_ZERO:
      case EXCEPTION_STACK_OVERFLOW:
      case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
      case EXCEPTION_IN_PAGE_ERROR:
        return true;
      default:
        return false;
      }
    }

    // "SAN8RPK.exe+1392230"; false when the address is in no loaded image (JIT code).
    bool describe(std::uintptr_t address, char *out, std::size_t size) {
      HMODULE module = nullptr;
      if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              reinterpret_cast<LPCWSTR>(address), &module) ||
          !module)
        return false;
      wchar_t path[MAX_PATH]{};
      GetModuleFileNameW(module, path, MAX_PATH);
      const wchar_t *name = wcsrchr(path, L'\\');
      sprintf_s(out, size, "%ls+%llX", name ? name + 1 : path,
                static_cast<unsigned long long>(address - reinterpret_cast<std::uintptr_t>(module)));
      return true;
    }

    // The runtime turns null references in managed code into access violations it
    // handles itself; only faults inside a loaded image other than the runtime count.
    // The integrated cheat (hid.dll) probes memory under its own handler: four of those
    // at once used up the log and hid the real crash that followed (issues 13, 14).
    bool runtime_module(std::uintptr_t address) {
      HMODULE module = nullptr;
      if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              reinterpret_cast<LPCWSTR>(address), &module) ||
          !module)
        return true;
      wchar_t path[MAX_PATH]{};
      GetModuleFileNameW(module, path, MAX_PATH);
      const wchar_t *name = wcsrchr(path, L'\\');
      name = name ? name + 1 : path;
      return _wcsicmp(name, L"coreclr.dll") == 0 || _wcsicmp(name, L"clrjit.dll") == 0 ||
             _wcsicmp(name, L"ntdll.dll") == 0 || _wcsicmp(name, L"KERNELBASE.dll") == 0 || _wcsicmp(name, L"hid.dll") == 0;
    }

    // Code in no loaded image: managed code the runtime compiled, or a hook stub. Issue 39: six
    // crashes at the same such place (…10FD) left nothing, because runtime_module skips these and
    // the runtime ends the process itself on an access violation it does not handle, so the
    // unhandled filter never runs. Managed null references fault near zero and are caught, so
    // far from the game only reads and writes above the first 64KB, and any execute fault, count.
    // Issue 44: the same crash kept leaving nothing, so it reads or writes near zero. Hook stubs
    // and patch code sit within a rel32 jump (2GB) of the game image, where the runtime does not
    // put compiled code (it allocates beside coreclr.dll), so there a fault near zero counts too.
    bool near_game(std::uintptr_t address) {
      const auto game = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
      constexpr std::uintptr_t reach = 0x80000000;
      return address + reach >= game && address < game + reach;
    }

    bool code_fault(const EXCEPTION_RECORD &record) {
      if (record.ExceptionCode != EXCEPTION_ACCESS_VIOLATION || record.NumberParameters < 2)
        return false;
      HMODULE module = nullptr;
      if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                             static_cast<LPCWSTR>(record.ExceptionAddress), &module) &&
          module)
        return false;
      return record.ExceptionInformation[0] == 8 || record.ExceptionInformation[1] >= 0x10000 ||
             near_game(reinterpret_cast<std::uintptr_t>(record.ExceptionAddress));
    }

    void append_log(const char *text) {
      wchar_t path[MAX_PATH]{};
      swprintf_s(path, L"%lsmod_manager.log", scripts_folder);
      const HANDLE file =
          CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0, nullptr);
      if (file == INVALID_HANDLE_VALUE)
        return;
      DWORD written = 0;
      WriteFile(file, text, static_cast<DWORD>(strlen(text)), &written, nullptr);
      CloseHandle(file);
    }

    // 배속 해제 전후에도 그래픽 대기와 종료 기록에 같은 시계를 쓴다.
    ULONGLONG cleanup_clock_ms() {
      ULONGLONG ticks;
      return QueryUnbiasedInterruptTime(&ticks) ? ticks / 10'000 : 0;
    }

    constexpr ULONGLONG cleanup_elapsed_ms(ULONGLONG started, ULONGLONG now) {
      return now > started ? now - started : 0;
    }

#include "renderer_slot_trace.inl"

    // Return addresses on the stack: words that point into a loaded image just after a call.
    void append_stack(const CONTEXT &context, char *line, std::size_t size) {
      const auto *stack = reinterpret_cast<const std::uintptr_t *>(context.Rsp);
      int frames = 0;
      for (int index = 0; index < stack_words_scanned && frames < max_stack_frames; ++index) {
        std::uintptr_t word = 0;
        SIZE_T copied = 0;
        if (!ReadProcessMemory(GetCurrentProcess(), stack + index, &word, sizeof(word), &copied))
          break;
        std::uint8_t before[6]{};
        if (word < 0x10000 ||
            !ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void *>(word - 6), before, 6, &copied))
          continue;
        // call rel32 (E8), call [rip+x] (FF 15), call reg/[reg] (FF D0..D7, FF 10..17)
        const bool after_call = before[1] == 0xE8 || (before[0] == 0xFF && before[1] == 0x15) ||
                                (before[4] == 0xFF && ((before[5] & 0xF8) == 0xD0 || (before[5] & 0xF8) == 0x10));
        char where[160]{};
        if (!after_call || !describe(word, where, sizeof(where)))
          continue;
        strcat_s(line, size, frames ? " " : "\r\n  stack ");
        strcat_s(line, size, where);
        ++frames;
      }
    }

    // #42: CLR 정보를 읽는 도중 MiniDumpWriteDump 자체가 처리하는 예외로 덤프를 다시 쓰지 않는다.
    thread_local bool writing_dump = false;

    // kind: "crash" (pointers set) or "hang" (no exception).
    void write_minidump(EXCEPTION_POINTERS *pointers, const wchar_t *kind = L"crash") {
      if (!write_dump)
        return;
      if (wcscmp(kind, L"fault") == 0 ? !take_fault_dump() : dump_budget(kind).exchange(true))
        return;
      SYSTEMTIME now{};
      GetLocalTime(&now);
      wchar_t path[MAX_PATH]{};
      swprintf_s(path, L"%ls%ls-%04u%02u%02u-%02u%02u%02u.dmp", scripts_folder, kind, now.wYear, now.wMonth, now.wDay,
                 now.wHour, now.wMinute, now.wSecond);
      const HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
      if (file == INVALID_HANDLE_VALUE)
        return;
      MINIDUMP_EXCEPTION_INFORMATION exception{GetCurrentThreadId(), pointers, FALSE};
      writing_dump = true;
      const bool written = write_dump(GetCurrentProcess(), GetCurrentProcessId(), file,
                                      static_cast<MINIDUMP_TYPE>(MiniDumpWithIndirectlyReferencedMemory |
                                                                 MiniDumpScanMemory),
                                      pointers ? &exception : nullptr, nullptr, nullptr);
      writing_dump = false;
      CloseHandle(file);
      char name[MAX_PATH * 3]{}; // the game folder may hold Hangul: UTF-8, like the rest of the log
      WideCharToMultiByte(CP_UTF8, 0, path, -1, name, sizeof(name), nullptr, nullptr);
      char line[MAX_PATH * 3 + 64]{};
      const char *label = !pointers ? (wcscmp(kind, L"stall") == 0    ? "[전투 진행 없음]"
                                       : wcscmp(kind, L"memory") == 0 ? "[메모리 부족]"
                                                                      : "[멈춤]")
                          : wcscmp(kind, L"fault") == 0 || wcscmp(kind, L"code") == 0 ? "[예외 관찰]"
                                                        : "[튕김]";
      sprintf_s(line, written ? "%s 덤프 %s\r\n" : "%s 덤프를 쓰지 못함 %s\r\n", label, name);
      append_log(line);
    }

    // First chance: the game may still be caught by an outer handler, so this only
    // writes the place; the dump waits for the unhandled filter below.
    void log_exception(EXCEPTION_POINTERS *pointers, const char *label) {
      const auto &record = *pointers->ExceptionRecord;
      const auto address = reinterpret_cast<std::uintptr_t>(record.ExceptionAddress);
      char where[160]{};
      const bool in_module = describe(address, where, sizeof(where));
      if (!in_module)
        sprintf_s(where, "%p", record.ExceptionAddress);
      char line[4096]{};
      SYSTEMTIME now{};
      GetLocalTime(&now);
      sprintf_s(line, "%s %02u:%02u:%02u 스레드 %lu 예외 %08lX 자리 %s", label, now.wHour, now.wMinute, now.wSecond,
                GetCurrentThreadId(), record.ExceptionCode, where);
      if (const auto *trace = edit_window_trace) {
        char stage[256]{};
        sprintf_s(stage, " 주인공 편집: %s 창 %p 슬롯 %d 행 %p", trace->stage, trace->window, trace->slot, trace->row);
        strcat_s(line, stage);
      }
      if (record.ExceptionCode == EXCEPTION_ACCESS_VIOLATION && record.NumberParameters >= 2) {
        char access[80]{};
        sprintf_s(access, " %s %llX", record.ExceptionInformation[0] == 8 ? "실행" : record.ExceptionInformation[0] == 1 ? "쓰기" : "읽기",
                  static_cast<unsigned long long>(record.ExceptionInformation[1]));
        strcat_s(line, access);
      }
      const SeenException previous = last_seen;
      if (previous.code && GetTickCount64() - previous.ticks < 2000) {
        char before[160]{};
        if (!describe(previous.address, before, sizeof(before)))
          sprintf_s(before, "%p", reinterpret_cast<void *>(previous.address));
        char text[256]{};
        sprintf_s(text, " 앞선 예외 %08lX 자리 %s (%llu ms 전)", previous.code, before,
                  GetTickCount64() - previous.ticks);
        strcat_s(line, text);
      }
      const CONTEXT &context = *pointers->ContextRecord;
      char registers[400]{};
      sprintf_s(registers,
                "\r\n  rax %llX rbx %llX rcx %llX rdx %llX rsi %llX rdi %llX r8 %llX r9 %llX rsp %llX",
                context.Rax, context.Rbx, context.Rcx, context.Rdx, context.Rsi, context.Rdi, context.R8, context.R9,
                context.Rsp);
      strcat_s(line, registers);
      if (!in_module) {
        // No image to look the instruction up in later: keep the bytes around it, the rest of the
        // registers, and where the code sits from the game image.
        sprintf_s(registers, "\r\n  rbp %llX r10 %llX r11 %llX r12 %llX r13 %llX r14 %llX r15 %llX 게임 기준 %llX",
                  context.Rbp, context.R10, context.R11, context.R12, context.R13, context.R14, context.R15,
                  static_cast<unsigned long long>(address - reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr))));
        strcat_s(line, registers);
        constexpr int before = 16, after = 32;
        std::uint8_t code[before + after]{};
        SIZE_T copied = 0;
        if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void *>(address - before), code, sizeof(code),
                              &copied) && copied == sizeof(code)) {
          strcat_s(line, "\r\n  code");
          for (int index = 0; index < before + after; ++index) {
            char byte[8]{};
            sprintf_s(byte, index == before ? " | %02X" : " %02X", code[index]);
            strcat_s(line, byte);
          }
        }
      }
      if (record.ExceptionCode != EXCEPTION_STACK_OVERFLOW)
        append_stack(context, line, sizeof(line));
      strcat_s(line, "\r\n");
      append_log(line);
    }

    LONG CALLBACK on_exception(EXCEPTION_POINTERS *pointers) {
      if (writing_dump)
        return EXCEPTION_CONTINUE_SEARCH;
      const auto &record = *pointers->ExceptionRecord;
      const auto address = reinterpret_cast<std::uintptr_t>(record.ExceptionAddress);
      if (fatal(record.ExceptionCode) && !runtime_module(address) && first_fault_at(address)) {
        if (address == reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)) + 0xD4165F)
          slot_trace::fault(*pointers->ContextRecord);
        log_exception(pointers, "[예외 관찰]");
        // 이슈 27: 「예외 관찰」 1초 뒤 게임이 죽었는데 on_unhandled 는 불리지 않았다(나중에 다른
        // 처리기가 최종 필터를 바꿔 낌). 그래서 게임 쪽 접근 위반은 처음 볼 때 덤프를 남긴다. 한 실행에 하나뿐이다.
        if (record.ExceptionCode == EXCEPTION_ACCESS_VIOLATION)
          write_minidump(pointers, L"fault");
      } else if (code_fault(record) && first_fault_at(address)) {
        log_exception(pointers, "[예외 관찰: 모듈 밖 코드]");
        write_minidump(pointers, L"code");
      }
      last_seen = {record.ExceptionCode, address, GetTickCount64()};
      return EXCEPTION_CONTINUE_SEARCH;
    }

    // Run state: scripts\run_state.txt holds "running <version> <start>", then one word added
    // for what ended the run (faulted, hung). A clean exit rewrites it to "clean". The next
    // start reads it, so a report says which version stopped and how, even after an update.
    char manager_version[32] = "?";
    char run_started[32]{};
    std::atomic<bool> run_faulted{false}, run_hung{false};

    void state_path(wchar_t (&path)[MAX_PATH]) { swprintf_s(path, L"%lsrun_state.txt", scripts_folder); }

    void write_state(const char *text) {
      wchar_t path[MAX_PATH]{};
      state_path(path);
      const HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, 0, nullptr);
      if (file == INVALID_HANDLE_VALUE)
        return;
      DWORD written = 0;
      WriteFile(file, text, static_cast<DWORD>(strlen(text)), &written, nullptr);
      CloseHandle(file);
    }

    void write_running_state() {
      char text[160]{};
      sprintf_s(text, "running %s %s%s%s", manager_version, run_started, run_faulted ? " faulted" : "",
                run_hung ? " hung" : "");
      write_state(text);
    }

    void read_manager_version() {
      wchar_t path[MAX_PATH]{};
      swprintf_s(path, L"%lsmods\\s8.manager\\mod.json", scripts_folder);
      const HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
      if (file == INVALID_HANDLE_VALUE)
        return;
      char text[4096]{};
      DWORD read = 0;
      ReadFile(file, text, sizeof(text) - 1, &read, nullptr);
      CloseHandle(file);
      const char *key = strstr(text, "\"version\"");
      const char *open = key ? strchr(key + 9, '"') : nullptr;
      const char *close = open ? strchr(open + 1, '"') : nullptr;
      if (close && close - open - 1 < static_cast<std::ptrdiff_t>(sizeof(manager_version)))
        sprintf_s(manager_version, "%.*s", static_cast<int>(close - open - 1), open + 1);
    }

    void report_previous_run() {
      wchar_t path[MAX_PATH]{};
      state_path(path);
      const HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
      if (file == INVALID_HANDLE_VALUE)
        return;
      char text[160]{};
      DWORD read = 0;
      ReadFile(file, text, sizeof(text) - 1, &read, nullptr);
      CloseHandle(file);
      if (strncmp(text, "running ", 8) != 0)
        return;
      const char *how = strstr(text, " faulted") ? "튕김"
                        : strstr(text, " hung")  ? "멈춘 뒤 강제 종료"
                                                 : "원인 기록 없음(강제 종료이거나 잡지 못한 튕김)";
      char version[32]{}, day[16]{}, time[16]{};
      sscanf_s(text + 8, "%31s %15s %15s", version, static_cast<unsigned>(sizeof(version)), day,
               static_cast<unsigned>(sizeof(day)), time, static_cast<unsigned>(sizeof(time)));
      char line[256]{};
      sprintf_s(line, "[실행] 지난 실행(매니저 %s, %s %s 시작)이 정상 종료 없이 끝남: %s\r\n", version, day, time, how);
      append_log(line);
    }

    // Hang watch: the game window stops answering messages (the same test Windows uses for
    // "not responding"). After hang_seconds the stacks of the game's threads and a dump are
    // written once; when it answers again the length is written, so a long load is told apart.
    constexpr int hang_seconds = 10;
    constexpr int max_threads = 160;

    HWND find_game_window() {
      struct Search {
        DWORD process;
        HWND found;
      } search{GetCurrentProcessId(), nullptr};
      EnumWindows(
          [](HWND window, LPARAM data) -> BOOL {
            auto &search = *reinterpret_cast<Search *>(data);
            DWORD process = 0;
            GetWindowThreadProcessId(window, &process);
            if (process != search.process || !IsWindowVisible(window) || GetWindow(window, GW_OWNER))
              return TRUE;
            search.found = window;
            return FALSE;
          },
          reinterpret_cast<LPARAM>(&search));
      return search.found;
    }

    // Threads are only suspended long enough to copy their registers: nothing that takes a
    // lock (the loader, the heap) runs while one is held, or the watch could hang too.
    void log_thread_stacks() {
      struct Taken {
        DWORD id;
        CONTEXT context;
      };
      static Taken taken[max_threads];
      int count = 0;
      const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
      if (snapshot == INVALID_HANDLE_VALUE)
        return;
      THREADENTRY32 entry{sizeof(entry)};
      for (BOOL more = Thread32First(snapshot, &entry); more && count < max_threads;
           more = Thread32Next(snapshot, &entry)) {
        if (entry.th32OwnerProcessID != GetCurrentProcessId() || entry.th32ThreadID == GetCurrentThreadId())
          continue;
        const HANDLE thread =
            OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID);
        if (!thread)
          continue;
        auto &slot = taken[count];
        slot.id = entry.th32ThreadID;
        slot.context = {};
        slot.context.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        if (SuspendThread(thread) != static_cast<DWORD>(-1)) {
          if (GetThreadContext(thread, &slot.context))
            ++count;
          ResumeThread(thread);
        }
        CloseHandle(thread);
      }
      CloseHandle(snapshot);
      // A thread that waits in game or manager code is the lead; pool and driver threads are left out.
      for (int index = 0; index < count; ++index) {
        static char line[4096];
        line[0] = 0;
        char where[160]{};
        if (!describe(taken[index].context.Rip, where, sizeof(where)))
          strcpy_s(where, "?");
        sprintf_s(line, "  스레드 %lu 자리 %s", taken[index].id, where);
        append_stack(taken[index].context, line, sizeof(line));
        if (!strstr(line, "SAN8RPK") && !strstr(line, "XINPUT1_4") && !strstr(line, "xinput1_4"))
          continue;
        strcat_s(line, "\r\n");
        append_log(line);
      }
    }

    // Battle stall: the window keeps answering but no unit finishes an action (issue 29: the
    // spectated battle stopped while Windows never marked the window "not responding").
    // A player who waits on their own turn looks the same, so the limit is long and it is
    // reported once per run.
    constexpr ULONGLONG battle_stall_ms = 180'000;
    std::atomic<ULONGLONG> battle_progress_at{0}; // 0: not in a battle

    void check_battle_stall() {
      static bool reported = false;
      const auto last = battle_progress_at.load(std::memory_order_relaxed);
      if (reported || !last || GetTickCount64() - last < battle_stall_ms)
        return;
      reported = true;
      SYSTEMTIME now{};
      GetLocalTime(&now);
      char line[200]{};
      sprintf_s(line, "[전투 진행 없음] %02u:%02u:%02u 전투 중 %llu초째 부대 행동이 끝나지 않음(내 차례에 쉬는 중이면 무시). 스레드:\r\n",
                now.wHour, now.wMinute, now.wSecond, battle_stall_ms / 1000);
      append_log(line);
      log_thread_stacks();
      write_minidump(nullptr, L"stall");
    }

    // Cleanup watch: the game ends a run (quit or back to the title) in 169D100, which frees the
    // world's resources. The window stays up until ExitProcess, so the hang test above never fires
    // when this part stops (issue 38: over 20 seconds at exit, no dump). If one call runs longer
    // than cleanup_seconds, the stacks and a dump. A stop after ExitProcess has begun is not seen:
    // that ends this thread too.
    constexpr int cleanup_seconds = 10;
    std::atomic<ULONGLONG> cleanup_started{0}, cleanup_last_started{0};

    static_assert(cleanup_elapsed_ms(36'000, 1'000) == 0);
    static_assert(cleanup_elapsed_ms(1'000, 3'200) == 2'200);

    void check_cleanup() {
      const auto started = cleanup_started.load();
      if (!started || dumped_exit.load() || cleanup_elapsed_ms(started, cleanup_clock_ms()) < cleanup_seconds * 1000ull)
        return;
      SYSTEMTIME now{};
      GetLocalTime(&now);
      char line[160]{};
      sprintf_s(line, "[종료 지연] %02u:%02u:%02u 게임 정리(169D100)가 %d초째 끝나지 않음. 스레드:\r\n", now.wHour,
                now.wMinute, now.wSecond, cleanup_seconds);
      append_log(line);
      log_thread_stacks();
      write_minidump(nullptr, L"exit");
    }

    // Memory watch: issue 39 filled the machine's memory to 99% while the window kept answering, so
    // the hang watch never fired. Once the machine is nearly full and this process holds a large
    // share, the stacks show what keeps taking memory. Once a run.
    constexpr DWORD memory_load_percent = 95;
    constexpr ULONGLONG memory_private_bytes = 4ull << 30;

    void check_memory() {
      static bool reported = false;
      if (reported)
        return;
      MEMORYSTATUSEX system{sizeof(system)};
      PROCESS_MEMORY_COUNTERS_EX own{};
      if (!GlobalMemoryStatusEx(&system) || system.dwMemoryLoad < memory_load_percent ||
          !K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&own), sizeof(own)) ||
          own.PrivateUsage < memory_private_bytes)
        return;
      reported = true;
      SYSTEMTIME now{};
      GetLocalTime(&now);
      char line[256]{};
      sprintf_s(line, "[메모리 부족] %02u:%02u:%02u 컴퓨터 메모리 %lu%%(%.1fGiB 중 여유 %.1fGiB), 게임 커밋 %lluMiB, 작업 집합 %lluMiB. 스레드:\r\n", now.wHour,
                now.wMinute, now.wSecond, system.dwMemoryLoad, system.ullTotalPhys / 1073741824.0,
                system.ullAvailPhys / 1073741824.0, static_cast<unsigned long long>(own.PrivateUsage >> 20),
                static_cast<unsigned long long>(own.WorkingSetSize >> 20));
      append_log(line);
      log_thread_stacks();
      write_minidump(nullptr, L"memory");
    }

    DWORD WINAPI watch_hangs(void *) {
      HWND window = nullptr;
      int unanswered = 0;
      bool reported = false;
      for (;;) {
        Sleep(1000);
        check_battle_stall();
        check_cleanup();
        check_memory();
        if (!window || !IsWindow(window))
          window = find_game_window();
        const bool hung = window && IsHungAppWindow(window);
        if (hung) {
          if (++unanswered < hang_seconds || reported)
            continue;
          reported = true;
          run_hung = true;
          write_running_state();
          SYSTEMTIME now{};
          GetLocalTime(&now);
          char line[160]{};
          sprintf_s(line, "[멈춤] %02u:%02u:%02u 게임 창이 %d초째 응답하지 않음. 스레드:\r\n", now.wHour, now.wMinute,
                    now.wSecond, hang_seconds);
          append_log(line);
          log_thread_stacks();
          write_minidump(nullptr, L"hang");
          continue;
        }
        if (reported) {
          char line[96]{};
          sprintf_s(line, "[멈춤 풀림] 약 %d초 뒤 다시 응답\r\n", unanswered);
          append_log(line);
          run_hung = false;
          write_running_state();
        }
        unanswered = 0;
        reported = false;
      }
    }

    // Hardware in the start record: issue 42 (exit hang in an AMD driver, memory at 95%) could
    // not tell the player's graphics card or memory from the log. Display adapters are read from
    // the registry, not DXGI: dxgi.dll in the game folder may be a cheat proxy that must not load early.
    void utf8(const wchar_t *text, char *out, int size) {
      if (!WideCharToMultiByte(CP_UTF8, 0, text, -1, out, size, nullptr, nullptr))
        out[0] = 0;
    }

    void log_hardware() {
      char line[768]{}, name[256]{};
      using RtlGetVersionFn = LONG(WINAPI *)(OSVERSIONINFOW *);
      OSVERSIONINFOW os{sizeof(os)};
      if (const auto get = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")))
        get(&os);
      wchar_t text[256]{};
      DWORD bytes = sizeof(text);
      if (RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"ProcessorNameString",
                       RRF_RT_REG_SZ, nullptr, text, &bytes) == ERROR_SUCCESS)
        utf8(text, name, sizeof(name));
      MEMORYSTATUSEX memory{sizeof(memory)};
      GlobalMemoryStatusEx(&memory);
      SYSTEM_INFO system{};
      GetNativeSystemInfo(&system);
      // Edition, feature update (23H2) and patch level (UBR): the build number alone does not tell them apart.
      constexpr wchar_t windows_key[] = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
      char edition[64]{}, release[32]{};
      DWORD patch = 0;
      bytes = sizeof(text);
      if (RegGetValueW(HKEY_LOCAL_MACHINE, windows_key, L"EditionID", RRF_RT_REG_SZ, nullptr, text, &bytes) == ERROR_SUCCESS)
        utf8(text, edition, sizeof(edition));
      bytes = sizeof(text);
      if (RegGetValueW(HKEY_LOCAL_MACHINE, windows_key, L"DisplayVersion", RRF_RT_REG_SZ, nullptr, text, &bytes) == ERROR_SUCCESS)
        utf8(text, release, sizeof(release));
      bytes = sizeof(patch);
      RegGetValueW(HKEY_LOCAL_MACHINE, windows_key, L"UBR", RRF_RT_REG_DWORD, nullptr, &patch, &bytes);
      sprintf_s(line, "[하드웨어] 윈도우 %d %s %s (%lu.%lu.%lu.%lu), 처리기 %s(논리 %lu개), 메모리 %.1fGB 중 여유 %.1fGB\r\n",
                os.dwBuildNumber >= 22000 ? 11 : 10, edition[0] ? edition : "?", release[0] ? release : "?", os.dwMajorVersion,
                os.dwMinorVersion, os.dwBuildNumber, patch, name[0] ? name : "?", system.dwNumberOfProcessors,
                memory.ullTotalPhys / 1073741824.0, memory.ullAvailPhys / 1073741824.0);
      append_log(line);

      constexpr wchar_t display_class[] = L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}";
      for (int index = 0; index < 16; ++index) {
        wchar_t key[160]{};
        swprintf_s(key, L"%ls\\%04d", display_class, index);
        wchar_t description[256]{}, version[64]{};
        DWORD size = sizeof(description);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"DriverDesc", RRF_RT_REG_SZ, nullptr, description, &size) != ERROR_SUCCESS)
          continue;
        size = sizeof(version);
        RegGetValueW(HKEY_LOCAL_MACHINE, key, L"DriverVersion", RRF_RT_REG_SZ, nullptr, version, &size);
        ULONGLONG video = 0;
        size = sizeof(video);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"HardwareInformation.qwMemorySize", RRF_RT_REG_QWORD, nullptr, &video,
                         &size) != ERROR_SUCCESS) {
          DWORD video32 = 0;
          size = sizeof(video32);
          if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"HardwareInformation.MemorySize", RRF_RT_DWORD, nullptr, &video32, &size) ==
              ERROR_SUCCESS)
            video = video32;
        }
        char description8[256]{}, version8[64]{};
        utf8(description, description8, sizeof(description8));
        utf8(version, version8, sizeof(version8));
        sprintf_s(line, "[하드웨어] 그래픽 %s, 드라이버 %s, 전용 메모리 %.1fGB\r\n", description8, version8[0] ? version8 : "?",
                  video / 1073741824.0);
        append_log(line);
      }
    }

    LONG WINAPI on_unhandled(EXCEPTION_POINTERS *pointers) {
      if (!run_faulted.exchange(true)) {
        write_running_state();
        log_exception(pointers, "[튕김]");
      }
      write_minidump(pointers);
      return previous_filter ? previous_filter(pointers) : EXCEPTION_CONTINUE_SEARCH;
    }
  } // namespace

  void queue_renderer_slot_trace() { slot_trace::install(); }

  EditWindowTrace::EditWindowTrace(const char *stage, void *window, int slot)
      : stage(stage), window(window), slot(slot), previous(edit_window_trace) {
    edit_window_trace = this;
  }

  EditWindowTrace::~EditWindowTrace() { edit_window_trace = previous; }

  void install_crash_report(const wchar_t *game_folder) {
    swprintf_s(scripts_folder, L"%ls\\scripts\\", game_folder);
    // Loaded now: a crashing process may not be able to load a library.
    if (const HMODULE dbghelp = LoadLibraryW(L"dbghelp.dll"))
      write_dump = reinterpret_cast<MiniDumpWrite>(GetProcAddress(dbghelp, "MiniDumpWriteDump"));
    // First in line: on_exception only looks and passes on, and the runtime's own handler, ahead of
    // a handler added last, can resume a managed fault before a later handler sees it.
    AddVectoredExceptionHandler(1, &on_exception);
    previous_filter = SetUnhandledExceptionFilter(&on_unhandled);

    read_manager_version();
    report_previous_run();
    SYSTEMTIME now{};
    GetLocalTime(&now);
    sprintf_s(run_started, "%04u-%02u-%02u %02u:%02u:%02u", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
              now.wSecond);
    write_running_state();
    char line[128]{};
    sprintf_s(line, "[실행] 시작 매니저 %s %s\r\n", manager_version, run_started);
    append_log(line);
    log_hardware();
    if (const HANDLE thread = CreateThread(nullptr, 0, &watch_hangs, nullptr, 0, nullptr))
      CloseHandle(thread);
  }

  void note_battle_progress(bool in_battle) {
    battle_progress_at.store(in_battle ? GetTickCount64() : 0, std::memory_order_relaxed);
  }

  void note_game_cleanup(bool begin) {
    if (!scripts_folder[0])
      return;
    if (begin)
      slot_trace::flush("cleanup");
    SYSTEMTIME now{};
    GetLocalTime(&now);
    char line[128]{};
    if (begin) {
      cleanup_started = cleanup_last_started = cleanup_clock_ms();
      sprintf_s(line, "[종료] %02u:%02u:%02u 게임 정리 시작\r\n", now.wHour, now.wMinute, now.wSecond);
    } else {
      const auto started = cleanup_started.exchange(0);
      sprintf_s(line, "[종료] 게임 정리 끝(%.1f초)\r\n", started ? cleanup_elapsed_ms(started, cleanup_clock_ms()) / 1000.0 : 0.0);
    }
    append_log(line);
  }

  void mark_clean_exit() {
    if (!scripts_folder[0])
      return;
    // ExitProcess has begun (DLL detach): the whole shutdown time from the last cleanup start, so
    // a slow exit shows even when it stays under the cleanup watch's limit.
    SYSTEMTIME now{};
    GetLocalTime(&now);
    char line[128]{};
    if (const auto started = cleanup_last_started.load())
      sprintf_s(line, "[종료] %02u:%02u:%02u 프로세스 끝남(게임 정리 시작부터 %.1f초)\r\n", now.wHour, now.wMinute,
                now.wSecond, cleanup_elapsed_ms(started, cleanup_clock_ms()) / 1000.0);
    else
      sprintf_s(line, "[종료] %02u:%02u:%02u 프로세스 끝남(게임 정리를 거치지 않음)\r\n", now.wHour, now.wMinute,
                now.wSecond);
    append_log(line);
    if (!run_faulted)
      write_state("clean");
  }
} // namespace s8::scripting
