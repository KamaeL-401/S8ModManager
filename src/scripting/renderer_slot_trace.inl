// #69. Included inside crash_report's anonymous namespace. Never hold the
// history lock across a game call, log write or memory probe.
namespace slot_trace {
  using Address = std::uintptr_t;
  constexpr Address slot_offset = 0x124A7C0;
  constexpr Address pool_size = 0x2000000;
  const Address image = reinterpret_cast<Address>(GetModuleHandleW(nullptr));
  using Allocate = Address (*)(Address, size_t, Address);
  using Return = Address (*)(Address, Address);
  using Drain = void (*)(Address, Address);
  Allocate allocate_original{};
  Return return_original{};
  Drain drain_original{};

  struct Node {
    int32_t object, next;
  };
  struct Event {
    const char *kind;
    ULONGLONG tick;
    DWORD thread;
    Address slot, caller, queue, object, vtable;
    size_t size;
    Node node;
    int32_t refs;
    bool readable;
  };
  constexpr unsigned capacity = 32;
  Event history[capacity]{};
  SRWLOCK lock = SRWLOCK_INIT;
  unsigned long long sequence{};
  std::atomic<unsigned> missed{};
  std::atomic<Address> live{};

  template<class T> bool read_at(Address address, T &value) {
    SIZE_T bytes{};
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void *>(address),
                             &value, sizeof(value), &bytes) && bytes == sizeof(value);
  }

  void remember(Event event) {
    if (!TryAcquireSRWLockExclusive(&lock)) {
      ++missed;
      return;
    }
    history[sequence++ % capacity] = event;
    ReleaseSRWLockExclusive(&lock);
  }

  void flush(const char *reason) {
    Event copy[capacity];
    if (!TryAcquireSRWLockShared(&lock))
      return;
    const auto end = sequence;
    memcpy(copy, history, sizeof(copy));
    ReleaseSRWLockShared(&lock);
    if (!end)
      return;
    char line[512];
    sprintf_s(line, "[slot69] %s pool+124A7C0 pid=%lu events=%llu missed=%u\r\n",
              reason, GetCurrentProcessId(), end, missed.load());
    append_log(line);
    for (auto i = end > capacity ? end - capacity : 0; i < end; ++i) {
      const auto &e = copy[i % capacity];
      sprintf_s(line, "[slot69] #%llu t=%llu tid=%lu %s slot=%llX size=%zu caller=%llX rva=%llX "
                      "queue=%llX raw=%08X next=%08X obj=%llX readable=%d vt=%llX refs=%d\r\n",
                i + 1, e.tick, e.thread, e.kind, e.slot, e.size, e.caller,
                e.caller >= image && e.caller - image < 0x440F000 ? e.caller - image : 0,
                e.queue, unsigned(e.node.object), unsigned(e.node.next), e.object,
                int(e.readable), e.vtable, e.refs);
      append_log(line);
    }
  }

  Address allocate(Address self, size_t size, Address tag) {
    const auto result = allocate_original(self, size, tag);
    if (result && size <= 0x80 && result - *reinterpret_cast<const Address *>(self + 0x20) == slot_offset) {
      const auto error = GetLastError();
      live.store(size == sizeof(Node) ? result : 0);
      Event e{"alloc", GetTickCount64(), GetCurrentThreadId(), result,
              reinterpret_cast<Address>(_ReturnAddress())};
      e.size = size;
      remember(e);
      SetLastError(error);
    }
    return result;
  }

  Address give_back(Address self, Address ptr) {
    if (ptr && ptr - *reinterpret_cast<const Address *>(self + 0x20) == slot_offset) {
      const auto error = GetLastError();
      Address expected = ptr;
      const bool node = live.compare_exchange_strong(expected, 0);
      Event e{"return.begin", GetTickCount64(), GetCurrentThreadId(), ptr,
              reinterpret_cast<Address>(_ReturnAddress())};
      if (node)
        read_at(ptr, e.node);
      remember(e);
      SetLastError(error);
      const auto result = return_original(self, ptr);
      e.kind = "return.end";
      e.tick = GetTickCount64();
      remember(e);
      return result;
    }
    return return_original(self, ptr);
  }

  Address resolve(Address queue, int32_t index) {
    return queue + static_cast<Address>(int64_t(index) * 4);
  }

  void fault(const CONTEXT &context) {
    Address pool{};
    if (read_at(context.R14 + 0x20, pool) && context.Rbx - pool == slot_offset) {
      Event e{"fault", GetTickCount64(), GetCurrentThreadId(), context.Rbx, context.Rip,
              context.Rdi, context.Rcx};
      read_at(context.Rbx, e.node);
      remember(e);
    }
    flush("fault");
  }

  // Only inspect published lists. A producer may still be writing a freshly
  // allocated node. Bound traversal even if the game has a cyclic list.
  void observe(Address queue, Address pool, Address slot, unsigned field, const char *stage, Address caller) {
    int32_t index{};
    if (!read_at(queue + field, index))
      return;
    for (unsigned i = 0; index && i < 256; ++i) {
      const auto address = resolve(queue, index);
      Node node{};
      if (address - pool > pool_size - sizeof(Node) || !read_at(address, node))
        return;
      if (address == slot) {
        Event e{stage, GetTickCount64(), GetCurrentThreadId(), slot, caller, queue};
        e.node = node;
        e.object = resolve(queue, node.object);
        struct Header { Address vtable; int32_t refs; int32_t reserved; } header{};
        e.readable = read_at(e.object, header);
        if (e.readable) {
          e.vtable = header.vtable;
          e.refs = header.refs;
        }
        remember(e);
        return;
      }
      index = node.next;
    }
  }

  using Poll = bool (*)(Address, Address);
  Poll poll_original{};
  struct Wait {
    Address caller;
    ULONGLONG started, polls, submitted;
  };
  thread_local Wait active_wait{};
  constexpr ULONGLONG submit_after_ms = 1000;

  // 원작의 완료 판정과 재시도 순서를 유지한다. 한 해제 호출에는 대기가 최대 한 번 있다.
  bool poll(Address device, Address token) {
    auto &wait = active_wait;
    const auto caller = reinterpret_cast<Address>(_ReturnAddress()) - image;
    if (!wait.caller || (caller != 0x79A455 && caller != 0x79A543 && caller != 0x79A55A))
      return poll_original(device, token);

    if (!wait.polls)
      wait.started = cleanup_clock_ms();
    ++wait.polls;
    const bool done = poll_original(device, token);
    if (!done && wait.submitted)
      return false;

    const auto now = cleanup_clock_ms();
    const auto elapsed = cleanup_elapsed_ms(wait.started, now);
    if (!wait.started || elapsed < submit_after_ms)
      return done;

    const auto error = GetLastError();
    char line[256]{};
    if (!done) {
      wait.submitted = now;
      sprintf_s(line, "[그래픽 대기] 명령 제출 시작 호출=%llX 표식=%llX 경과=%llu밀리초 조회=%llu\r\n",
                wait.caller, token, elapsed, wait.polls);
      append_log(line);
      // 원작 +79A505와 같은 즉시 문맥과 임계 구역을 사용한다.
      const auto guard = *reinterpret_cast<const Address *>(device + 0x30);
      auto *section = reinterpret_cast<CRITICAL_SECTION *>(guard + 0x10);
      if (guard)
        EnterCriticalSection(section);
      (*reinterpret_cast<ID3D11DeviceContext **>(device + 0x10))->Flush();
      if (guard)
        LeaveCriticalSection(section);
      if (const auto returned = cleanup_clock_ms())
        wait.submitted = returned;
      sprintf_s(line, "[그래픽 대기] 명령 제출 반환 표식=%llX 경과=%llu밀리초 조회=%llu\r\n",
                token, cleanup_elapsed_ms(wait.started, wait.submitted), wait.polls);
    } else {
      sprintf_s(line, "[그래픽 대기] 원작 대기 종료 호출=%llX 표식=%llX 경과=%llu밀리초 조회=%llu 추가제출=%d 제출후=%llu밀리초\r\n",
                wait.caller, token, elapsed, wait.polls, int(wait.submitted != 0),
                wait.submitted ? cleanup_elapsed_ms(wait.submitted, now) : 0);
    }
    append_log(line);
    SetLastError(error);
    return done;
  }

  void drain(Address queue, Address renderer) {
    const auto caller = reinterpret_cast<Address>(_ReturnAddress());
    const auto slot = live.load();
    if (slot && queue == renderer + 0x7D8) {
      const auto error = GetLastError();
      const auto allocator = *reinterpret_cast<const Address *>(queue + 8);
      Address pool{};
      if (allocator && read_at(allocator + 0x20, pool) && slot - pool == slot_offset) {
        observe(queue, pool, slot, 0, "registered", caller);
        observe(queue, pool, slot, 0x28, "waiting", caller);
        observe(queue, pool, slot, 0x18, "drain.begin", caller);
      }
      SetLastError(error);
    }
    // 매 프레임 실행되는 첫 호출은 제외하고 강제 정리 분기의 네 호출만 대상으로 한다.
    const auto rva = caller - image;
    const auto previous = active_wait;
    active_wait = {};
    if (rva == 0xD44417 || rva == 0xD44426 || rva == 0xD44435 || rva == 0xD44444)
      active_wait.caller = rva;
    drain_original(queue, renderer);
    active_wait = previous;
  }

  void install() {
    namespace hooks = s8::platform::windows;
    struct Site {
      Address rva;
      unsigned char expected[10];
      void *callback;
    };
    const Site sites[]{
        {0x747910, {0x48,0x89,0x5C,0x24,0x08,0x48,0x89,0x74,0x24,0x10}, reinterpret_cast<void *>(&allocate)},
        {0x747C20, {0x48,0x85,0xD2,0x74,0x2C,0x48,0x8B,0x41,0x20,0x48}, reinterpret_cast<void *>(&give_back)},
        {0xD415D0, {0x48,0x89,0x5C,0x24,0x10,0x48,0x89,0x6C,0x24,0x18}, reinterpret_cast<void *>(&drain)}};
    hooks::Hook created[3]{};
    unsigned count = 0;
    for (const auto &site : sites) {
      unsigned char bytes[10]{};
      if (!read_at(image + site.rva, bytes) || memcmp(bytes, site.expected, sizeof(bytes)))
        break;
      auto hook = hooks::create_hook(reinterpret_cast<void *>(image + site.rva), site.callback);
      if (!hook)
        break;
      created[count++] = *hook;
    }
    if (count == 3) {
      allocate_original = reinterpret_cast<Allocate>(created[0].original);
      return_original = reinterpret_cast<Return>(created[1].original);
      drain_original = reinterpret_cast<Drain>(created[2].original);
      if (!hooks::queue_enable_hook(created[0]) && !hooks::queue_enable_hook(created[1]) &&
          !hooks::queue_enable_hook(created[2])) {
        append_log("[slot69] queued pool+124A7C0\r\n");
        const unsigned char expected[]{0x48,0x89,0x5C,0x24,0x08,0x57,0x48,0x83,0xEC,0x30};
        const unsigned char submit[]{0x48,0x8B,0x4F,0x10,0x48,0x8B,0x01,0xFF,0x90,0x78,0x03,0x00,0x00};
        unsigned char entry[sizeof(expected)]{}, context_call[sizeof(submit)]{};
        if (read_at(image + 0x79A2E0, entry) && !memcmp(entry, expected, sizeof(entry)) &&
            read_at(image + 0x79A518, context_call) && !memcmp(context_call, submit, sizeof(submit))) {
          auto hook = hooks::create_hook(reinterpret_cast<void *>(image + 0x79A2E0), reinterpret_cast<void *>(&poll));
          if (hook) {
            poll_original = reinterpret_cast<Poll>(hook->original);
            if (!hooks::queue_enable_hook(*hook)) {
              append_log("[그래픽 대기] 강제 정리 중 1초 지연 시 명령 제출 예약\r\n");
              return;
            }
            hooks::remove_hook(*hook);
          }
        }
        append_log("[그래픽 대기] 원작 함수 불일치 또는 연결 실패로 명령 제출 생략\r\n");
        return;
      }
    }
    while (count)
      hooks::remove_hook(created[--count]);
    append_log("[slot69] unavailable: signature or hook mismatch\r\n");
  }
}
