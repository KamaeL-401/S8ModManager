// City income and upkeep: the game computes them per city (gold, grain, troops) and per
// officer (salary) with its own formula and trait bonus, for the quarterly settlement,
// the city screen's forecast and the AI. Mods change the results through
// CityIncomeRequested.
ui_detail::Hook gold_income_hook{}, grain_income_hook{}, troop_income_hook{}, salary_hook{}, grain_upkeep_hook{};

enum IncomeKind : int { GoldIncome, GrainIncome, TroopIncome, Salary, GrainUpkeep };

std::atomic<bool> income_watched{false};
thread_local bool income_dispatching = false;
thread_local std::int64_t income_delta = 0;
// Set while the quarterly settlement runs on this thread (settlement_step): the income asked for
// now is the one that is paid, not a forecast. Passed on as bit 16 of the event's owner.
thread_local bool income_settling = false;

std::int64_t adjust_income(IncomeKind kind, void *city, std::int64_t amount) {
  // Worker threads compute income too. If another dispatch is running, keep the
  // game's amount rather than wait: a waiting worker could hold up that dispatch.
  if (!city || !income_watched.load(std::memory_order_relaxed) || income_dispatching || amount < 0 ||
      amount > 0x7FFFFFFF)
    return amount;

  std::unique_lock guard(dispatch_lock, std::try_to_lock);
  if (!guard)
    return amount;

  const auto city_id = read_native<std::uint8_t>(static_cast<std::byte *>(city) + 8).value_or(0);
  if (city_id < 1 || city_id > native_max_city_id())
    return amount;

  income_dispatching = true;
  income_delta = 0;
  dispatch_mod_event(Event::CityIncomeRequested, kind | (city_id << 8) | (income_settling ? 0x10000 : 0),
                     static_cast<int>(amount));
  const auto delta = income_delta;
  income_dispatching = false;

  return std::clamp<std::int64_t>(amount + delta, 0, 0x7FFFFFFF);
}

// The city whose income or draft the game is working out on this thread, for the
// duration of the game's own function (ai_services.inl, income by office).
thread_local void *income_city = nullptr;

struct IncomeCity {
  explicit IncomeCity(void *city) : outer(std::exchange(income_city, city)) {}
  ~IncomeCity() { income_city = outer; }
  IncomeCity(const IncomeCity &) = delete;
  IncomeCity &operator=(const IncomeCity &) = delete;

  void *outer;
};

std::uint32_t gold_income(void *city, std::uint64_t a2, std::uint64_t a3) {
  const IncomeCity asked(city);
  const auto amount = reinterpret_cast<std::uint32_t (*)(void *, std::uint64_t, std::uint64_t)>(
      gold_income_hook.original)(city, a2, a3);
  return static_cast<std::uint32_t>(adjust_income(GoldIncome, city, amount));
}

// The game's formula can give a negative grain income; that is left as it is.
std::int32_t grain_income(void *city, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4, std::uint64_t a5) {
  using Original = std::int32_t (*)(void *, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
  const IncomeCity asked(city);
  const auto amount = reinterpret_cast<Original>(grain_income_hook.original)(city, a2, a3, a4, a5);

  return static_cast<std::int32_t>(adjust_income(GrainIncome, city, amount));
}

// The grain the city's troops eat in a year (taken in July); the city screen shows it
// as the yearly expense.
std::uint32_t grain_upkeep(std::int32_t troops, void *city) {
  const auto amount =
      reinterpret_cast<std::uint32_t (*)(std::int32_t, void *)>(grain_upkeep_hook.original)(troops, city);
  return static_cast<std::uint32_t>(adjust_income(GrainUpkeep, city, amount));
}

std::int32_t troop_income(void *city) {
  const IncomeCity asked(city);
  const auto amount = reinterpret_cast<std::int32_t (*)(void *)>(troop_income_hook.original)(city);
  return static_cast<std::int32_t>(adjust_income(TroopIncome, city, amount));
}

// One officer's salary (the settlement and the city screen add them up); the
// officer's own city (+20) is the city asked about.
std::uint32_t officer_salary(void *officer) {
  const auto amount = reinterpret_cast<std::uint32_t (*)(void *)>(salary_hook.original)(officer);
  if (!officer || !income_watched.load(std::memory_order_relaxed))
    return amount;

  void *city = read_native<void *>(static_cast<std::byte *>(officer) + 0x20).value_or(nullptr);
  const auto salary = static_cast<std::uint16_t>(amount);
  return static_cast<std::uint32_t>(std::min<std::int64_t>(adjust_income(Salary, city, salary), 0xFFFF));
}

std::optional<std::int64_t> invoke_income_service(Operation operation, std::uint64_t target) {
  if (operation == Operation::WatchCityIncome) {
    income_watched.store(target != 0);
    return 0;
  }

  if (operation != Operation::AddCityIncome)
    return std::nullopt;
  if (script_callback_event != Event::CityIncomeRequested || !income_dispatching)
    return -1;

  income_delta += static_cast<std::int64_t>(target);
  return 0;
}

// Other officers' salaries are not asked of the salary function: the game reads the
// salary of the officer's rank (+F0, then +E) in place, in a dozen copies of the same
// code. Each copy is replaced by a jump to a stub that saves the registers and lets
// salary_site compute the value. A site whose bytes are not the game's own (another
// mod patched it) is left alone.
struct SavedRegisters {
  std::uint64_t flags, r15, r14, r13, r12, r11, r10, r9, r8, rdi, rsi, rbp, rbx, rdx, rcx, rax;
};

enum class SalarySiteKind : std::uint8_t {
  RankRead, // mov rax,[officer+F0]; movzx eax,word [rax+E]  (11 bytes, officer in a register)
  SumEdi,   // movzx eax,word [rbx+E]; add edi,eax  (officer at [[rsp+38]])
  PlayerOrRank, // mov rax,[rdi]; mov rcx,rdi: the start of "player ? salary function : rank
                // salary" (officer in rdi, rank in rsi), resumed at the add that follows
  ReadXor,  // movzx eax,word [rsi+E]; xor ecx,ecx  (officer in rdi)
  PayR8     // movzx r8d,word [rbx+E]  (officer in r14): the settlement takes this from the city
};

struct SalarySite {
  std::uintptr_t rva;
  SalarySiteKind kind;
  std::uint64_t SavedRegisters::*officer; // RankRead only
  std::uintptr_t resume = 0;               // where the stub returns; 0: right after the site
};

constexpr SalarySite salary_sites[]{
    {0x144CE15, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x1453A15, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x145508C, SalarySiteKind::RankRead, &SavedRegisters::r14},
    {0x170C399, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x172ABC4, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x177D3D4, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x17A6354, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x17A6704, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x1961050, SalarySiteKind::RankRead, &SavedRegisters::rsi},
    {0x1C72743, SalarySiteKind::RankRead, &SavedRegisters::r14},
    {0x5E0EB4, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x5FF135, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x5FF2E4, SalarySiteKind::RankRead, &SavedRegisters::rbx},
    {0x166DF41, SalarySiteKind::SumEdi, nullptr},
    {0x166E041, SalarySiteKind::SumEdi, nullptr},
    {0x637CC2, SalarySiteKind::PlayerOrRank, nullptr, 0x637CED},
    {0x63E2E9, SalarySiteKind::ReadXor, nullptr},
    {0x1C728F9, SalarySiteKind::PayR8, nullptr},
};

std::uint16_t adjusted_salary(void *officer, std::uint16_t salary) {
  if (!income_watched.load(std::memory_order_relaxed))
    return salary;
  void *city = read_native<void *>(static_cast<std::byte *>(officer) + 0x20).value_or(nullptr);
  return static_cast<std::uint16_t>(std::min<std::int64_t>(adjust_income(Salary, city, salary), 0xFFFF));
}

std::uint16_t rank_salary(std::uint64_t rank) { return *reinterpret_cast<std::uint16_t *>(rank + 0xE); }

void salary_site(SavedRegisters *registers, std::uint64_t index) noexcept {
  const auto &site = salary_sites[index];
  switch (site.kind) {
  case SalarySiteKind::RankRead: {
    auto *officer = reinterpret_cast<std::byte *>(registers->*site.officer);
    const auto rank = *reinterpret_cast<std::uint64_t *>(officer + 0xF0);
    registers->rax = adjusted_salary(officer, rank_salary(rank));

    return;
  }

  case SalarySiteKind::SumEdi: {
    // The registers were saved just below the site's stack pointer.
    const auto stack = reinterpret_cast<std::uintptr_t>(registers) + sizeof(SavedRegisters);
    auto *officer = **reinterpret_cast<void ***>(stack + 0x38);
    registers->rax = adjusted_salary(officer, rank_salary(registers->rbx));
    registers->rdi = static_cast<std::uint32_t>(registers->rdi + registers->rax);

    return;
  }

  case SalarySiteKind::PlayerOrRank: {
    // The player's own branch jumps into the add after the rank read, so the
    // branch is replaced from its start: both outcomes are computed here.
    auto *officer = reinterpret_cast<void *>(registers->rdi);
    void *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
    registers->rax = root && officer == native_field<void *>(root, 0xE0)
                         ? officer_salary(officer)
                         : adjusted_salary(officer, rank_salary(registers->rsi));

    return;
  }

  case SalarySiteKind::ReadXor:
    registers->rax = adjusted_salary(reinterpret_cast<void *>(registers->rdi), rank_salary(registers->rsi));
    registers->rcx = 0;
    registers->flags = (registers->flags & ~0x8D5ull) | 0x44; // xor: ZF and PF set, CF OF SF clear
    return;
  case SalarySiteKind::PayR8:
    registers->r8 = adjusted_salary(reinterpret_cast<void *>(registers->r14), rank_salary(registers->rbx));
    return;
  }
}

// Behind the overlay cheat's 「추가 기재」: two pay sites it rewrites (1C728F9, 166E041) jump
// back to fixed places in the game. There the cheat's salary is already in the register,
// so the stub there adjusts that value instead of the rank's.
enum class SalaryAfterCheat : std::uint64_t { Pay, Sum };

void salary_after_cheat(SavedRegisters *registers, std::uint64_t which) noexcept {
  if (static_cast<SalaryAfterCheat>(which) == SalaryAfterCheat::Pay) {
    registers->r8 =
        adjusted_salary(reinterpret_cast<void *>(registers->r14), static_cast<std::uint16_t>(registers->r8));
    return;
  }

  const auto stack = reinterpret_cast<std::uintptr_t>(registers) + sizeof(SavedRegisters);
  auto *officer = **reinterpret_cast<void ***>(stack + 0x38);
  const auto base = static_cast<std::uint16_t>(registers->rax);
  const auto adjusted = adjusted_salary(officer, base);
  registers->rdi = static_cast<std::uint32_t>(registers->rdi - base + adjusted);
  registers->rax = adjusted;
}

std::vector<std::byte> salary_stub(std::uint64_t index, std::uintptr_t back,
                                   void (*callback)(SavedRegisters *, std::uint64_t) noexcept = &salary_site,
                                   std::span<const std::uint8_t> tail = {}) {
  std::vector<std::byte> code;
  const auto emit = [&](std::initializer_list<int> bytes) {
    for (int b : bytes)
      code.push_back(static_cast<std::byte>(b));
  };

  const auto emit64 = [&](std::uint64_t value) {
    for (int i = 0; i < 8; ++i)
      code.push_back(static_cast<std::byte>(value >> (i * 8)));
  };

  // push rax..r15 (not rsp), pushfq: the SavedRegisters layout, lowest first.
  emit({0x50, 0x51, 0x52, 0x53, 0x55, 0x56, 0x57, 0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, 0x41, 0x54, 0x41,
        0x55, 0x41, 0x56, 0x41, 0x57, 0x9C});
  emit({0x48, 0x89, 0xE5});                         // mov rbp, rsp
  emit({0x48, 0x83, 0xE4, 0xF0});                   // and rsp, -16
  emit({0x48, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00}); // sub rsp, 0x80: shadow space and xmm0-5
  for (int i = 0; i < 6; ++i)
    emit({0xF3, 0x0F, 0x7F, 0x44 | (i << 3), 0x24, 0x20 + i * 16}); // movdqu [rsp+20+i*16], xmm_i
  emit({0x48, 0x89, 0xE9});                                         // mov rcx, rbp
  emit({0x48, 0xBA});                                               // mov rdx, index
  emit64(index);
  emit({0x48, 0xB8}); // mov rax, salary_site
  emit64(reinterpret_cast<std::uint64_t>(callback));
  emit({0xFF, 0xD0}); // call rax
  for (int i = 0; i < 6; ++i)
    emit({0xF3, 0x0F, 0x6F, 0x44 | (i << 3), 0x24, 0x20 + i * 16}); // movdqu xmm_i, [rsp+20+i*16]
  emit({0x48, 0x89, 0xEC});                                         // mov rsp, rbp
  emit({0x9D, 0x41, 0x5F, 0x41, 0x5E, 0x41, 0x5D, 0x41, 0x5C, 0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5F,
        0x5E, 0x5D, 0x5B, 0x5A, 0x59, 0x58});

  if (!tail.empty()) {
    for (auto b : tail)
      code.push_back(static_cast<std::byte>(b));
    return code;
  }

  emit({0xFF, 0x25, 0x00, 0x00, 0x00, 0x00}); // jmp [rip]
  emit64(back);
  return code;
}

// Puts a jump at at (length bytes, the rest nop) to stub, if at still holds expected.
bool patch_jump(std::uintptr_t at, std::span<const std::uint8_t> expected, std::uintptr_t stub) {
  namespace pw = s8::platform::windows;
  std::array<std::uint8_t, 16> jump{};
  std::fill(jump.begin(), jump.end(), std::uint8_t{0x90});
  jump[0] = 0xE9;

  const auto relative =
      static_cast<std::int32_t>(static_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(at + 5));
  std::memcpy(&jump[1], &relative, 4);
  const pw::CodePatch patch{at, std::as_bytes(expected), std::as_bytes(std::span(jump.data(), expected.size()))};
  auto result = pw::commit_code_patches(std::span(&patch, 1));

  for (int retry = 0; retry < 200 && (result == pw::CodePatchResult::Busy ||
                                      result == pw::CodePatchResult::ThreadAccessFailed ||
                                      result == pw::CodePatchResult::ThreadSuspendFailed ||
                                      result == pw::CodePatchResult::ThreadContextFailed);
       ++retry) {
    Sleep(10);
    result = pw::commit_code_patches(std::span(&patch, 1));
  }

  return pw::code_patch_succeeded(result);
}

void install_salary_after_cheat(std::uintptr_t module, std::uintptr_t memory) {
  // 1C72901: jg 1C729B9, right after the cheat's cmp r8d,r13d.
  constexpr std::uint8_t pay_expected[]{0x0F, 0x8F, 0xB2, 0x00, 0x00, 0x00};
  // 166E047: a nine-byte nop after the cheat's add edi,eax.
  constexpr std::uint8_t sum_expected[]{0x66, 0x0F, 0x1F, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00};
  const auto pay_at = module + 0x1C72901, sum_at = module + 0x166E047;

  std::uint8_t pay_tail[]{
      0x45, 0x39, 0xE8,                         // cmp r8d, r13d
      0x7E, 0x0E,                               // jle next
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // jmp [rip] 1C729B9
      0xFF, 0x25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // next: jmp [rip] 1C72907
  };

  const std::uint64_t taken = module + 0x1C729B9, next = module + 0x1C72907;
  std::memcpy(pay_tail + 11, &taken, 8);
  std::memcpy(pay_tail + 25, &next, 8);

  struct Site {
    std::uintptr_t at;
    std::span<const std::uint8_t> expected;
    std::vector<std::byte> code;
    const wchar_t *name;
  } sites[]{
      {
        pay_at, pay_expected,
       salary_stub(static_cast<std::uint64_t>(SalaryAfterCheat::Pay), 0, &salary_after_cheat, pay_tail), L"정산"
      },
      {sum_at, sum_expected,
       salary_stub(static_cast<std::uint64_t>(SalaryAfterCheat::Sum), module + 0x166E050, &salary_after_cheat),
       L"합계"},
  };

  for (std::size_t i = 0; i < std::size(sites); ++i) {
    auto &site = sites[i];
    const auto stub = memory + i * 0x100;
    std::memcpy(reinterpret_cast<void *>(stub), site.code.data(), site.code.size());
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), site.code.size());
    log_trait(std::wstring(L"봉급 ") + site.name +
              (patch_jump(site.at, site.expected, stub) ? L": 통합 치트 뒤에 연결" : L": 통합 치트 뒤 연결 실패"));
  }
}

bool is_game_salary_code(const std::uint8_t *b, SalarySiteKind kind) {
  constexpr std::uint8_t sum_edi[]{0x0F, 0xB7, 0x43, 0x0E, 0x03, 0xF8};
  constexpr std::uint8_t player_or_rank[]{0x48, 0x8B, 0x07, 0x48, 0x8B, 0xCF};
  constexpr std::uint8_t read_xor[]{0x0F, 0xB7, 0x46, 0x0E, 0x33, 0xC9};
  constexpr std::uint8_t pay_r8[]{0x44, 0x0F, 0xB7, 0x43, 0x0E};

  switch (kind) {
  case SalarySiteKind::RankRead:
    return b[1] == 0x8B && b[3] == 0xF0 && b[4] == 0 && b[5] == 0 && b[6] == 0 && b[7] == 0x0F && b[8] == 0xB7 &&
           b[9] == 0x40 && b[10] == 0x0E;
  case SalarySiteKind::SumEdi:
    return std::memcmp(b, sum_edi, 6) == 0;
  case SalarySiteKind::PlayerOrRank:
    return std::memcmp(b, player_or_rank, 6) == 0;
  case SalarySiteKind::ReadXor:
    return std::memcmp(b, read_xor, 6) == 0;
  case SalarySiteKind::PayR8:
    return std::memcmp(b, pay_r8, 5) == 0;
  }

  return false;
}

void install_salary_sites(std::uintptr_t module) {
  namespace pw = s8::platform::windows;
  constexpr std::size_t stub_size = 0x100;
  const auto memory = pw::allocate_code_near(module + 0x1000000, stub_size * (std::size(salary_sites) + 2));
  if (!memory) {
    log_trait(L"봉급 자리: 코드 공간을 얻지 못했습니다.");
    return;
  }

  int applied = 0;
  const bool cheat = overlay_cheat_present();
  if (cheat)
    install_salary_after_cheat(module, memory + stub_size * std::size(salary_sites));

  for (std::size_t i = 0; i < std::size(salary_sites); ++i) {
    const auto &site = salary_sites[i];
    const auto at = module + site.rva;
    const bool read = site.kind == SalarySiteKind::RankRead;
    const std::size_t length = read ? 11 : site.kind == SalarySiteKind::PayR8 ? 5 : 6;
    std::array<std::byte, 11> expected{};
    std::memcpy(expected.data(), reinterpret_cast<const void *>(at), length);
    wchar_t line[96];

    // Two of these the cheat's 「추가 기재」 rewrites too; with the cheat loaded it keeps them
    // and the adjustment moves behind its code (install_salary_after_cheat).
    if (cheat && (site.rva == 0x166E041 || site.rva == 0x1C728F9)) {
      swprintf_s(line, L"봉급 자리 %llX: 통합 치트에 양보", static_cast<unsigned long long>(site.rva));
      log_trait(line);
      continue;
    }

    if (!is_game_salary_code(reinterpret_cast<const std::uint8_t *>(expected.data()), site.kind)) {
      swprintf_s(line, L"봉급 자리 %llX: 원래 바이트가 아니라 건너뜀", static_cast<unsigned long long>(site.rva));
      log_trait(line);
      continue;
    }

    const auto stub = memory + i * stub_size;
    const auto code = salary_stub(i, site.resume ? module + site.resume : at + length);
    std::memcpy(reinterpret_cast<void *>(stub), code.data(), code.size());
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(stub), code.size());

    // jmp stub, then nop; a RankRead keeps its movzx, so a thread stopped on it
    // still runs the game's own instruction.
    auto replacement = expected;
    const auto relative =
        static_cast<std::int32_t>(static_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(at + 5));
    replacement[0] = std::byte{0xE9};
    std::memcpy(&replacement[1], &relative, 4);
    if (length > 5)
      replacement[5] = std::byte{0x90};
    if (read)
      replacement[6] = std::byte{0x90};

    const pw::CodePatch patch{at, std::span<const std::byte>(expected.data(), length),
                              std::span<const std::byte>(replacement.data(), length)};
    // Busy (a thread is on the site) and failing to open, stop or read one of the
    // game's threads pass; try again for up to about two seconds.
    const auto passing = [](pw::CodePatchResult r) {
      return r == pw::CodePatchResult::Busy || r == pw::CodePatchResult::ThreadAccessFailed ||
             r == pw::CodePatchResult::ThreadSuspendFailed || r == pw::CodePatchResult::ThreadContextFailed ||
             r == pw::CodePatchResult::ThreadEnumerationFailed;
    };

    auto result = pw::CodePatchResult::Busy;
    for (int attempt = 0; attempt < 200 && passing(result); ++attempt) {
      result = pw::commit_code_patches(std::span(&patch, 1));
      if (passing(result))
        Sleep(10);
    }

    if (pw::code_patch_succeeded(result)) {
      ++applied;
      continue;
    }

    swprintf_s(line, L"봉급 자리 %llX: 바꾸지 못함(%d)", static_cast<unsigned long long>(site.rva),
        static_cast<int>(result));
    log_trait(line);
  }

  wchar_t line[64];
  swprintf_s(line, L"봉급 자리 %d/%zu곳 연결", applied, std::size(salary_sites));
  log_trait(line);
}
