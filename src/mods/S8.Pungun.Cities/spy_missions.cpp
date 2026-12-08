#include "spy_missions.h"
#include "city_expansion.h"
#include "force_cities.h"
#include "travel_plans.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <MinHook.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <cstring>
#include <filesystem>
#include <istream>
#include <mutex>
#include <ostream>
#include <utility>

namespace s8::pungun::cities {
  namespace {
    using Ptr = std::uintptr_t;
    Ptr game{};
    int lastCity{};
    std::atomic<bool> installed{};
    std::recursive_mutex guard;
    SpyMissions missions;
    // The accepted-command wrapper constructs exactly one city node for 18AB860.
    // Only calls on its stack are deferred. Failed/cancelled orders never enter here.
    thread_local SpyMission *staging{};
    template <class T> T field(Ptr p, int n) { return p ? *reinterpret_cast<const T *>(p + n) : T{}; }
    template <class F> F native(int rva) { return reinterpret_cast<F>(game + rva); }
    Ptr world() { return field<Ptr>(game, 0x2e98bc8); }
    int date(Ptr w) { return field<unsigned short>(w, 0x72d0) * 12 + field<unsigned char>(w, 0x72d2); }
    int id(Ptr p) { return field<unsigned short>(p, 8); }
    int number(Ptr p) { return field<unsigned char>(p, 8); }
    int force(Ptr p) { return number(field<Ptr>(p, 0x18)); }
    int owner(Ptr city) { return number(field<Ptr>(field<Ptr>(city, 0x90), 0x10)); }
    Ptr city_at(Ptr w, int i) { return i >= 1 && i <= lastCity ? field<Ptr>(w, 0x3c21770 + i * 8) : 0; }
    Ptr person(Ptr w, int i) { return i >= 1 && i <= 5200 ? field<Ptr>(w, 0x21bdf0 + i * 8) : 0; }
    bool active(Ptr p) { return p && reinterpret_cast<bool (*)(Ptr)>(field<Ptr>(field<Ptr>(p, 0), 0x48))(p); }
    bool valid(const SpyMission &m, Ptr w) {
      const Ptr agent = person(w, m.officer), target = city_at(w, m.target);
      if (!active(agent) || id(agent) != m.officer || force(agent) != m.force || !active(target) ||
          owner(target) != m.owner)
        return false;
      const auto role = native<unsigned char (*)(Ptr)>(0x17126c0)(agent);
      return role >= 1 && role <= 9;
    }
    bool pending(SpyMission &mission, Ptr w) {
      if (mission.completed || !w)
        return false;
      if (valid(mission, w))
        return true;
      mission.completed = 2;
      return false;
    }
    // 첩보 임무 중이거나 자율 여행으로 길 위에 있는 장수. 둘 다 도시를 비웠으니 후보에서 뺀다.
    bool assigned(int officer) {
      if (!installed || !officer)
        return false;
      if (travelling(officer))
        return true;
      std::lock_guard lock(guard);
      for (auto &mission : missions)
        if (mission.officer == officer && pending(mission, world()))
          return true;
      return false;
    }
    using Eligibility = bool (*)(Ptr, unsigned char *, unsigned short, int);
    thread_local bool selectingCouncilOfficer{};
    struct CouncilSelection {
      bool previous = std::exchange(selectingCouncilOfficer, true);
      ~CouncilSelection() { selectingCouncilOfficer = previous; }
    };
    int council_candidates(Ptr issuer, Ptr list, Ptr mode) {
      CouncilSelection selection;
      return native<int (*)(Ptr, Ptr, Ptr)>(0x17aab20)(issuer, list, mode);
    }
    Eligibility originalEligibility{};
    bool eligible(Ptr agent, unsigned char *reason, unsigned short command, int mode) {
      if (assigned(id(agent))) {
        *reason = 1;
        return false;
      }
      CouncilSelection selection;
      return native<Eligibility>(0x1933340)(agent, reason, command, mode);
    }
    // 1460F22·14613C7 (AI 전후방 행정 인원·수송 담당 고르기) 은 통합치트 「AI 전투 빈도」도 자기 조각으로 바꾸는 호출이다.
    // 거기서 호출 대상을 바꾸면 치트가 원본 바이트 불일치로 「AI 전투 빈도」 전체를 보류한다. 그래서 두 호출은 그대로 두고
    // 1933340 입구에서 거른다: 그 자리에서 곧장 불렀거나 게임 밖(치트 조각)에서 불렀을 때만. 다른 게임 호출부는 원래대로 둔다.
    Ptr gameEnd{}, ownBegin{}, ownEnd{};
    bool eligibility_entry(Ptr agent, unsigned char *reason, unsigned short command, int mode) {
      const auto caller = reinterpret_cast<Ptr>(_ReturnAddress());
      const bool transport = caller == game + 0x1460f27 || caller == game + 0x14613cc;
      const bool outside = (caller < game || caller >= gameEnd) && (caller < ownBegin || caller >= ownEnd);
      if ((transport || outside) && assigned(id(agent))) {
        *reason = 1;
        return false;
      }
      return originalEligibility(agent, reason, command, mode);
    }
    bool hook_eligibility() {
      const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(game);
      gameEnd = game + reinterpret_cast<const IMAGE_NT_HEADERS64 *>(game + dos->e_lfanew)->OptionalHeader.SizeOfImage;
      HMODULE own{};
      if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              reinterpret_cast<LPCWSTR>(&eligibility_entry), &own))
        return false;
      const auto *ownDos = reinterpret_cast<const IMAGE_DOS_HEADER *>(own);
      ownBegin = Ptr(own);
      ownEnd = ownBegin + reinterpret_cast<const IMAGE_NT_HEADERS64 *>(ownBegin + ownDos->e_lfanew)->OptionalHeader.SizeOfImage;
      const MH_STATUS init = MH_Initialize();
      auto *target = reinterpret_cast<void *>(game + 0x1933340);
      return (init == MH_OK || init == MH_ERROR_ALREADY_INITIALIZED) &&
             MH_CreateHook(target, reinterpret_cast<void *>(&eligibility_entry), reinterpret_cast<void **>(&originalEligibility)) == MH_OK &&
             MH_EnableHook(target) == MH_OK;
    }
    void skip_assignment(Registers &regs, Ptr candidate, int skip) {
      if (assigned(id(candidate)))
        reinterpret_cast<BranchFrame &>(regs).continuation = game + skip;
    }
    void move_candidate(Registers &r) {
      if (!assigned(id(r.rcx)))
        return;
      r.rax = 0;
      reinterpret_cast<BranchFrame &>(r).continuation = game + 0x17a822e; // original RET, before prologue
    }
    void governor_score(Registers &r) { skip_assignment(r, field<Ptr>(r.rbx, 0), 0x145331b); }
    void governor_application(Registers &r) { skip_assignment(r, field<Ptr>(r.rax, 0), 0x1e8e770); }
    void work_order(Registers &r) { skip_assignment(r, field<Ptr>(r.rbx, 0), 0x1ea2196); }
    // The work dialog takes a separate candidate list and writes its selection
    // into another list. Keep the window's full roster for existing duties.
    bool work_picker(Ptr *options, unsigned char duty, unsigned char training, Ptr detail, Ptr city) {
      using Open = bool (*)(Ptr *, unsigned char, unsigned char, Ptr, Ptr);
      auto open = native<Open>(0x1355a10);
      const Ptr original = options[0];
      const Ptr index = field<Ptr>(original, 8);
      const unsigned count = field<unsigned>(game, 0x34c8660);
      const Ptr pool = field<Ptr>(game, 0x34c8630);
      if (!index || !pool || field<unsigned>(index, 0) >= count)
        return open(options, duty, training, detail, city);
      Ptr head = reinterpret_cast<const Ptr *>(pool)[field<unsigned>(index, 0)];
      std::vector<Ptr> candidates;
      bool omitted = false;
      for (Ptr node = head; node; node = field<Ptr>(node, 8)) {
        const Ptr officer = field<Ptr>(node, 0);
        if (assigned(id(officer)))
          omitted = true;
        else
          candidates.push_back(officer);
      }
      if (!omitted)
        return open(options, duty, training, detail, city);
      std::array<Ptr, 2> visible{};
      native<void (*)(void *)>(0x1c860)(visible.data());
      for (const auto &officer : candidates)
        native<void (*)(void *, const Ptr *)>(0x1a0c0)(visible.data(), &officer);
      options[0] = Ptr(visible.data());
      const bool result = open(options, duty, training, detail, city);
      options[0] = original;
      native<void (*)(void *)>(0x9f3c0)(visible.data());
      return result;
    }
    void work_application(Registers &r) { skip_assignment(r, r.rbx, 0x1e9fcc6); }
    void training_order(Registers &r) { skip_assignment(r, r.rdi, 0x1e89dc8); }
    // Only the offensive formation (army kind 1) enters this candidate-removal loop.
    void attack_candidate(Registers &r) { skip_assignment(r, r.rsi, 0x1463117); }
    void depart_city_candidate(Registers &r) { skip_assignment(r, r.rcx, 0x143d59c); }
    void transfer_candidate(Registers &r) { skip_assignment(r, r.rbx, 0x19021b1); }
    void manual_attack_candidate(Registers &r) {
      if (r.rdi == 1)
        skip_assignment(r, r.rbx, 0x189cd50);
    }
    void manual_city_attack_candidate(Registers &r) { skip_assignment(r, r.rdi, 0x189cb70); }
    // City exchange (talk) candidates, 185AD00: rbx is the officer before the 0x324 flag test.
    void exchange_candidate(Registers &r) { skip_assignment(r, r.rbx, 0x185aed0); }
    void council_self(Registers &r) {
      if (selectingCouncilOfficer)
        skip_assignment(r, r.r14, 0x17aabca);
    }
    void council_leader(Registers &r) {
      if (selectingCouncilOfficer)
        skip_assignment(r, r.r14, 0x17aac45);
    }
    void council_subordinate(Registers &r) {
      if (selectingCouncilOfficer)
        skip_assignment(r, r.rbx, 0x17aacf0);
    }
    bool monthly() {
      wchar_t file[MAX_PATH]{};
      const HMODULE hid = GetModuleHandleW(L"hid.dll");
      if (!hid || !GetModuleFileNameW(hid, file, MAX_PATH))
        return false;
      const auto ini = std::filesystem::path(file).parent_path() / L"monthly_council.ini";
      return GetPrivateProfileIntW(L"Council", L"Monthly", 0, ini.c_str()) != 0;
    }
    using Settlement = void (*)(Ptr, Ptr, Ptr, bool);
    void settle_order(Ptr commander, Ptr agent, Ptr list, bool display) {
      SpyMission record{};
      const bool enabled = installed && travel_save_ready();
      auto *outer = staging;
      staging = enabled ? &record : nullptr;
      native<Settlement>(0x18ab860)(commander, agent, list, display);
      staging = outer;
      if (record.target) {
        std::lock_guard lock(guard);
        missions.push_back(record);
      }
    }
    using Order = void (*)(Ptr, Ptr, Ptr, Ptr, bool);
    void ai_order(Ptr issuer, Ptr agent, Ptr target, Ptr unknown, bool display) {
      if (installed) {
        std::lock_guard lock(guard);
        const int faction = force(agent), destination = number(target);
        for (auto &m : missions)
          if (m.force == faction && (m.target == destination || m.officer == id(agent)) && pending(m, world()))
            return;
      }
      native<Order>(0x1934630)(issuer, agent, target, unknown, display);
    }
    using Dialogue = void (*)(Ptr, Ptr, Ptr, Ptr, Ptr, int);
    void dialogue(Ptr issuer, Ptr agent, Ptr hero, Ptr leader, Ptr list, int count) {
      if (!staging || !staging->target) {
        native<Dialogue>(0x18ab5a0)(issuer, agent, hero, leader, list, count);
        return;
      }
      staging->notice = hero && (hero == issuer || hero == agent || hero == leader);
    }
    using History = void (*)(Ptr, const void *, bool);
    void history(Ptr manager, const void *entry, bool show) {
      if (!staging || !staging->target) {
        native<History>(0x1389590)(manager, entry, show);
        return;
      }
      std::memcpy(staging->history.data(), entry, staging->history.size());
      staging->logEntry = show ? 2 : 1;
    }
    using Credit = void (*)(Ptr, int, int, int, int, int, int, Ptr, Ptr, bool);
    void credit(Ptr who, int kind, int code, int d, int e, int count, int g, Ptr h, Ptr i, bool show) {
      if (!staging || !staging->target) {
        native<Credit>(0x17b2f20)(who, kind, code, d, e, count, g, h, i, show);
        return;
      }
      // These two sites use 0x37/0x39 for the issuer and 0x38 for a different agent.
      staging->credits |= code == 0x38 ? 2 : 1;
    }
    void finish(bool actualCouncil) {
      std::lock_guard lock(guard);
      if (missions.empty())
        return;
      const Ptr w = world();
      if (!w)
        return;
      const int now = date(w);
      const bool council = actualCouncil || (now - 1) % 3 == 0 || monthly();
      for (auto &m : missions) {
        if (!pending(m, w) || !council || now <= m.month)
          continue;
        m.completed = 1;
        write_city_intel(w, m.target, static_cast<unsigned char>(m.duration));
        if (m.logEntry)
          native<History>(0x1389590)(game + 0x2edbb60, m.history.data(), m.logEntry == 2);
        const Ptr issuer = person(w, m.commander), agent = person(w, m.officer), hero = field<Ptr>(w, 0xe0);
        auto grant = native<Credit>(0x17b2f20);
        if ((m.credits & 1) && active(issuer) && force(issuer) == m.force)
          grant(issuer, 2, issuer == agent ? 0x39 : 0x37, 0, 0, 1, 0, 0, 0, issuer == hero);
        if (m.credits & 2)
          grant(agent, 2, 0x38, 0, 0, 1, 0, 0, 0, agent == hero);
      }
      std::erase_if(missions, [](const auto &m) { return m.completed && !m.notice; });
    }
    std::uint64_t monthly_intel(Ptr state) {
      begin_travel_month_turn();
      const auto result = native<std::uint64_t (*)(Ptr)>(0x1c790a0)(state);
      finish(false); // after the original expired last month's intelligence
      return result;
    }
  } // namespace

  void capture_spy_grant(Registers &r) {
    const auto target = static_cast<int>(r.rcx);
    if (!staging) {
      write_city_intel(r.r13, target, static_cast<unsigned char>(r.r8));
      return;
    }
    auto &m = *staging;
    m.month = date(r.r13);
    m.commander = id(r.r14);
    m.officer = id(r.rsi);
    m.force = force(r.rsi);
    m.origin = number(field<Ptr>(r.rsi, 0x20));
    m.target = target;
    m.owner = owner(city_at(r.r13, target));
    m.duration = static_cast<unsigned char>(r.r8);
  }
  SpyMissions spy_snapshot(std::array<unsigned char, 14> *intel) {
    std::lock_guard lock(guard);
    if (intel) {
      const auto forceBytes = force_city_array_bytes();
      constexpr int first = 255 * 16;
      if (forceBytes.size() >= first + intel->size())
        std::copy_n(forceBytes.begin() + first, intel->size(), intel->begin());
    }
    return missions;
  }
  void restore_spies(SpyMissions value) {
    std::lock_guard lock(guard);
    missions = std::move(value);
  }
  void write_spies(std::ostream &out, const SpyMissions &list) {
    const std::uint32_t header[]{0x31595053u, static_cast<std::uint32_t>(list.size())};
    out.write(reinterpret_cast<const char *>(header), sizeof(header));
    if (!list.empty())
      out.write(reinterpret_cast<const char *>(list.data()), list.size() * sizeof(SpyMission));
  }
  void read_spies(std::istream &in) {
    std::uint32_t header[2]{};
    if (!in.read(reinterpret_cast<char *>(header), sizeof(header)) || header[0] != 0x31595053u || header[1] > 65536)
      return;
    SpyMissions list(header[1]);
    if (!list.empty() && !in.read(reinterpret_cast<char *>(list.data()), list.size() * sizeof(SpyMission)))
      return;
    for (auto &m : list) {
      if (m.month < 1 || m.officer < 1 || m.officer > 5200 || m.commander < 1 || m.commander > 5200 || m.force < 1 ||
          m.force > 255 || m.target < 1 || m.target > 65 || m.origin < 1 || m.origin > 65 || m.duration < 0 ||
          m.duration > 255 || m.completed < 0 || m.completed > 2 || m.progress < 0 || m.progress > 2000 ||
          m.notice < 0 || m.notice > 1 || m.logEntry < 0 || m.logEntry > 2 || m.credits < 0 || m.credits > 3)
        return;
      m.history[0x84] = m.history[0x85] = 0;
      m.history[0x292] = m.history[0x293] = 0;
    }
    restore_spies(std::move(list));
  }
  extern "C" __declspec(dllexport) int S8SpyAssigned(int officer) { return assigned(officer); }
  extern "C" __declspec(dllexport) int S8SpyTrip(int officer, int *origin, int *issued, int *progress) {
    std::lock_guard lock(guard);
    for (auto &m : missions)
      if (m.officer == officer && pending(m, world())) {
        *origin = m.origin;
        *issued = m.month;
        const int elapsed = std::max(0, date(world()) - m.month);
        const int interval = 3 - (m.month - 1) % 3;
        *progress = std::max(m.progress, std::min(2000, 2000 * elapsed / interval));
        return m.target;
      }
    return 0;
  }
  extern "C" __declspec(dllexport) void S8SpyTravelled(int officer, int issued, int target, int progress) {
    std::lock_guard lock(guard);
    for (auto &m : missions)
      if (m.officer == officer && m.month == issued && m.target == target && !m.completed)
        m.progress = std::clamp(progress, m.progress, 2000);
  }
  extern "C" __declspec(dllexport) int S8SpyCouncil(int action) {
    if (!installed)
      return 0;
    if (action == 1)
      finish(true);
    if (action == 2)
      finish(false);
    std::lock_guard lock(guard);
    if (action == 0)
      return !missions.empty();
    auto it = std::find_if(missions.begin(), missions.end(), [](const auto &m) { return m.completed && m.notice; });
    if (it == missions.end())
      return 0;
    const int packed = it->target | (it->officer << 8) | (it->completed << 24);
    missions.erase(it);
    return packed;
  }

  bool install_spy_missions(Ptr module, int maximum) {
    game = module;
    lastCity = maximum;
    struct Site {
      int at, target;
      Ptr replacement;
    };
    std::vector<Site> sites{{0x19348f4, 0x18ab860, Ptr(settle_order)}, {0x145822c, 0x1934630, Ptr(ai_order)},
                            {0x18aba60, 0x18ab5a0, Ptr(dialogue)},     {0x18abbba, 0x1389590, Ptr(history)},
                            {0x18abcb7, 0x17b2f20, Ptr(credit)},       {0x18abcee, 0x17b2f20, Ptr(credit)},
                            {0x1c7ac5d, 0x1c790a0, Ptr(monthly_intel)}, {0x1ea2074, 0x1355a10, Ptr(work_picker)}};
    // New council command predicates and their officer lists. General purpose and
    // defense eligibility callers continue to call the game's routine directly.
    for (int at :
         {0x144537f, 0x1451a45, 0x1459647, 0x1461725, 0x14617ee, 0x18a17a2, 0x18a2400, 0x18a26b2,
          0x18a2988, 0x18a325e, 0x18a336e, 0x18a357e, 0x18a37a2, 0x18a39e2, 0x18a3ea2, 0x18a4422, 0x18a4a57, 0x18a984d,
          0x18aea9f, 0x18b0bff, 0x18b3fac, 0x18b6b7c, 0x18b98c1, 0x18c7285, 0x18c7f0c, 0x18c81a0, 0x18d68ce, 0x18d923f,
          0x18dbd81, 0x18df0b4, 0x18e3e7e, 0x18e669c, 0x18eaec1, 0x18eebb2, 0x192a3d3, 0x19d26b0, 0x19d308f})
      sites.push_back({at, 0x1933340, Ptr(eligible)});
    // These council screens fill a separate list for the actual executor, after
    // the commander's qualification has already succeeded.
    for (int at : {0x18a98eb, 0x18ab00e, 0x18aec11, 0x18b0d71, 0x18b4125, 0x18b6cf5, 0x18b9a32, 0x18c7b47, 0x18c82e5,
                   0x18cfb6d, 0x18d697a, 0x18d92dc, 0x18dbe24, 0x18e3f2a, 0x18e6731, 0x18eaf49, 0x18eec69, 0x19656a5,
                   0x196794b, 0x196811c, 0x1969beb, 0x196f741, 0x19735a3, 0x197a6e8, 0x197b4db, 0x197eeeb, 0x1980a6b,
                   0x1985dd1, 0x1986b74, 0x1989323, 0x198d89e, 0x19926c0, 0x19990bd, 0x19a0581, 0x19a26bb, 0x19ae388,
                   0x19b064b, 0x19b13d1, 0x19b3b1a, 0x19b780c, 0x19d31c1, 0x19d48b6})
      sites.push_back({at, 0x17aab20, Ptr(council_candidates)});
    struct Gate {
      int at;
      std::vector<unsigned char> bytes;
      MidHandler handler;
      Replay replay = Replay::original;
    };
    const Gate gates[]{{0x17a8010, {0x48, 0x89, 0x5c, 0x24, 0x10}, move_candidate},
                       {0x1453040, {0x4c, 0x8b, 0x2b, 0x0f, 0xb6, 0x72, 0x16}, governor_score},
                       {0x1e8e744, {0x48, 0x8b, 0x18, 0x48, 0x85, 0xdb}, governor_application},
                       {0x1ea20e4, {0x48, 0x8b, 0x3b, 0x48, 0x85, 0xff}, work_order},
                       {0x1e9f9e0, {0x44, 0x38, 0xb3, 0x50, 0x03, 0, 0}, work_application},
                       {0x1e89dc2, {0x88, 0x87, 0x52, 0x03, 0, 0}, training_order},
                       {0x14630db, {0x48, 0x85, 0xf6, 0x74, 0x2e}, attack_candidate, Replay::trailingShortJcc},
                       {0x143d593, {0xf6, 0x81, 0x20, 0x03, 0, 0, 1}, depart_city_candidate},
                       {0x189cc8f, {0xf6, 0x83, 0x20, 0x03, 0, 0, 1}, manual_attack_candidate},
                       {0x189ca63, {0x84, 0x9f, 0x20, 0x03, 0, 0}, manual_city_attack_candidate},
                       {0x185ae8c, {0x0f, 0xb6, 0x83, 0x24, 0x03, 0, 0}, exchange_candidate},
                       {0x17aabb0, {0x41, 0xf6, 0x86, 0x20, 0x03, 0, 0, 1}, council_self},
                       {0x17aac2b, {0x41, 0xf6, 0x86, 0x20, 0x03, 0, 0, 1}, council_leader},
                       {0x17aaccb, {0xf6, 0x83, 0x20, 0x03, 0, 0, 1}, council_subordinate},
                       // ConferenceMove/Transfer both enumerate through 1902120. This check
                       // precedes the mode that bypasses the native action-done flag.
                       {0x1902175, {0x48, 0x8b, 0x4b, 0x18, 0x48, 0x39, 0x4e, 0x18}, transfer_candidate}};
    std::vector<MidHook> prepared;
    for (const auto &gate : gates) {
      MidHook hook;
      if (!prepare_mid_hook(game, gate.at, gate.bytes, gate.handler, hook, gate.replay, true))
        return false;
      prepared.push_back(std::move(hook));
    }
    for (const auto &s : sites) {
      std::int32_t delta;
      std::memcpy(&delta, reinterpret_cast<void *>(game + s.at + 1), 4);
      if (field<unsigned char>(game, s.at) != 0xe8 || s.at + 5 + delta != s.target)
        return false;
    }
    auto *thunks = allocate_near(game, 16 * std::size(sites));
    if (!thunks)
      return false;
    for (const auto &s : sites) {
      const unsigned char jump[]{0xff, 0x25, 0, 0, 0, 0};
      std::memcpy(thunks, jump, 6);
      std::memcpy(thunks + 6, &s.replacement, 8);
      FlushInstructionCache(GetCurrentProcess(), thunks, 14);
      const auto delta = static_cast<std::int32_t>(Ptr(thunks) - (game + s.at + 5));
      if (!write_code(game + s.at + 1, &delta, 4))
        return false;
      thunks += 16;
    }
    for (const auto &hook : prepared)
      if (!write_code(hook.site, hook.patch.data(), hook.patch.size()))
        return false;
    if (!hook_eligibility())
      return false;
    installed = true;
    return true;
  }
} // namespace s8::pungun::cities
