// Standalone regression against an RVA-mapped PK image, without starting the game.
#include "../../src/mods/S8.Pungun.Cities/city_intel.h"
#include "../../src/mods/S8.Pungun.Cities/force_cities.h"
#include "../../src/mods/S8.Pungun.Cities/spy_missions.cpp"
#include "../../src/mods/S8.Pungun.Travel/travellers.h"
#include <cstdio>
#include <fstream>
#include <sstream>

using namespace s8::pungun::cities;
namespace s8::pungun::cities {
  bool travel_save_ready() { return true; }
  bool travelling(int) { return false; }
  void begin_travel_month_turn() {}
} // namespace s8::pungun::cities
namespace {
  bool object_active(Ptr p) { return field<unsigned char>(p, 0x0f) != 0; }
  template <class T> void put(Ptr p, int offset, T value) {
    std::memcpy(reinterpret_cast<void *>(p + offset), &value, sizeof(T));
  }
  int failures{};
  void expect(bool condition, const char *name) {
    if (!condition)
      ++failures;
    std::printf("%s %s\n", condition ? "PASS" : "FAIL", name);
  }
  void check_governor_gate(Ptr module, Ptr ordinary, Ptr spy) {
    // Call the installed 1453040 hook using the game's RBX (officer node)
    // and RDX (score row). Replace both exits in the test image with a return.
    const unsigned char invoke[]{
        0x53, 0x56, 0x41, 0x55, 0x48, 0x89, 0xcb, 0x48, 0x83, 0xec, 0x20,
        0xe8, 0x10, 0, 0, 0, 0x48, 0x83, 0xc4, 0x20, 0x41, 0x5d, 0x5e, 0x5b, 0xc3};
    const unsigned char score[]{0x8b, 0xc6, 0xc3}; // return ESI
    const unsigned char skipped[]{0x33, 0xc0, 0xc3};
    write_code(module + 0x1453020, invoke, sizeof(invoke));
    write_code(module + 0x1453047, score, sizeof(score));
    write_code(module + 0x145331b, skipped, sizeof(skipped));
    std::array<unsigned char, 0x17> row{};
    row[0x16] = 197;
    auto select = native<int (*)(const Ptr *, const unsigned char *)>(0x1453020);
    expect(select(&ordinary, row.data()) == 197, "AI domestic score replays MOVZX for ordinary officer");
    expect(select(&spy, row.data()) == 0, "AI domestic score skips dispatched officer");
  }
  void verify_route(const wchar_t *roads, int target, int progress) {
    std::ifstream input(roads, std::ios::binary);
    travel::Field field;
    field.load(input);
    travel::Traveller spy(field, {123, 49, false, 3, target, 2209, progress}, 1);
    std::array<bool, 68> cities{};
    for (int leg = progress >= 1000 ? 1 : 0; leg < 2; ++leg) {
      const int gate = field.gates[leg == 0 ? target : 49];
      expect(spy.destination(cities) == gate, "ordered destination and home gate");
      spy.depart(field.route(spy.road.at, gate));
      expect(spy.shown(), "dispatched model on road");
      for (int frame = 0; !spy.road.path.empty() && frame < 300000; ++frame)
        spy.tick(1.f / 30);
      expect(spy.who.progress == (leg + 1) * 1000 && spy.road.at == gate && !spy.shown(), "arrived and hidden in city");
    }
  }
} // namespace
int wmain(int argc, wchar_t **argv) {
  if (argc != 3)
    return 2;
  verify_route(argv[2], 51, 0);
  verify_route(argv[2], 52, 490);
  verify_route(argv[2], 65, 1480);
  std::ifstream input(argv[1], std::ios::binary);
  std::vector<char> image((std::istreambuf_iterator<char>(input)), {});
  if (image.size() < 0x3bb9000)
    return 2;
  const Ptr module = Ptr(VirtualAlloc(nullptr, image.size(), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
  if (!module)
    return 2;
  std::memcpy(reinterpret_cast<void *>(module), image.data(), image.size());
  const Log log = [](const std::string &message) { std::puts(message.c_str()); };
  if (!install_force_city_array(module, log) || !install_city_intel(module, 16, log))
    return 3;

  {
    std::array<unsigned char, 0x2500> stack{};
    BranchFrame frame{};
    frame.regs.rbp = Ptr(stack.data() + 0x80);
    unsigned char accepted = 1;
    put(frame.regs.rbp, -0x60, Ptr(&accepted));
    frame.regs.rax = 1;
    put(frame.regs.rbp, 0x2430, std::uint8_t(17));
    spy_acceptance(frame.regs);
    spy_answer(frame.regs);
    expect(!frame.continuation, "other orders retain their dialogue");
    put(frame.regs.rbp, 0x2430, std::uint8_t(16));
    frame.regs.rax = 0;
    spy_answer(frame.regs);
    spy_remaining_lines(frame.regs);
    expect(!frame.continuation, "spy refusal remains visible");
    accepted = 2;
    frame.regs.rax = 1;
    spy_acceptance(frame.regs);
    expect(frame.continuation == module + 0x1924dc1, "accepted spy goes to dialogue cleanup");
    spy_answer(frame.regs);
    expect(frame.continuation == module + 0x1925042, "spy answer goes to dialogue cleanup");
    spy_remaining_lines(frame.regs);
    expect(frame.continuation == module + 0x19169d9, "accepted spy skips remaining lines");
  }

  std::vector<unsigned char> storage(0x3c21a00);
  const Ptr w = Ptr(storage.data());
  std::array<Ptr, 10> table{};
  table[9] = Ptr(object_active);
  std::array<std::array<unsigned char, 0x400>, 7> objects{};
  for (auto &object : objects) {
    put(Ptr(object.data()), 0, Ptr(table.data()));
    object[0x0f] = 1;
  }
  const Ptr agent = Ptr(objects[0].data()), role = Ptr(objects[1].data()), faction = Ptr(objects[2].data());
  const Ptr home = Ptr(objects[3].data()), target = Ptr(objects[4].data()), district = Ptr(objects[5].data()),
            enemy = Ptr(objects[6].data());
  put(module, 0x2e98bc8, w);
  put(w, 0x21bdf0 + 8 * 123, agent);
  put(agent, 8, std::uint16_t(123));
  put(agent, 0x10, role);
  put(agent, 0x18, faction);
  put(agent, 0x20, home);
  put(role, 8, std::uint8_t(7));
  put(faction, 8, std::uint8_t(3));
  put(home, 8, std::uint8_t(4));
  put(target, 0x90, district);
  put(district, 0x10, enemy);
  put(enemy, 8, std::uint8_t(5));
  put(w, 0x72d0, std::uint16_t(201));
  // 기재 효과 조회와 연출만 대체하고 재행동 부여·소진은 원작 1902DC0을 실행한다.
  const unsigned char noEffect[]{0x33, 0xc0, 0xc3};
  const unsigned char effect[]{0xb8, 1, 0, 0, 0, 0xc3};
  write_code(module + 0x19034e0, noEffect, sizeof(noEffect));
  write_code(module + 0x17aad60, noEffect, sizeof(noEffect));
  put(agent, 0x320, 0x400u);
  expect(S8CouncilAction(123, 0) && field<unsigned>(agent, 0x320) == 0x400, "preview preserves action");
  expect(S8CouncilAction(123, 1) && !S8CouncilAction(123, 1) && field<unsigned>(agent, 0x320) == 0x401,
         "ordinary actor has one command");
  write_code(module + 0x17aad60, effect, sizeof(effect));
  for (int destination : {51, 52, 65}) {
    put(agent, 0x320, 0x400u);
    expect(S8CouncilAction(123, 1) && field<unsigned>(agent, 0x320) == 0x480, "native second action granted");
    put(w, 0x72d2, std::uint8_t(1));
    put(w, 0x3c21770 + 8 * destination, target);
    put(target, 8, std::uint8_t(destination));
    auto &cell = destination < 52 ? storage[0xfa + destination] : force_city_array_bytes()[255 * 16 + destination - 52];
    cell = 0;
    SpyMission order{};
    Registers regs{};
    regs.r13 = w;
    regs.rsi = regs.r14 = agent;
    regs.rcx = destination;
    regs.r8 = 7;
    staging = &order;
    capture_spy_grant(regs);
    dialogue(agent, agent, agent, 0, 0, 1);
    staging = nullptr;
    expect(order.notice == 1, "deferred spy report requested without dispatch dialogue");
    restore_spies({order});
    expect(assigned(123) && S8CouncilAction(123, 0), "spy remains reserved but can act");
    BranchFrame frame{};
    frame.regs.r14 = frame.regs.rbx = agent;
    {
      CouncilSelection strategy(Selection::strategy);
      council_self(frame.regs);
      council_leader(frame.regs);
      council_subordinate(frame.regs);
      expect(!frame.continuation, "strategy candidates keep second action");
      CouncilSelection spy(Selection::spy);
      council_self(frame.regs);
      expect(frame.continuation == module + 0x17aabca, "spy cannot dispatch self twice");
      council_leader(frame.regs);
      expect(frame.continuation == module + 0x17aac45, "spy cannot dispatch leader twice");
      council_subordinate(frame.regs);
      expect(frame.continuation == module + 0x17aacf0, "spy cannot dispatch subordinate twice");
    }
    put(w, 0x72d2, std::uint8_t(2));
    expect(!S8CouncilAction(123, 0), "old dispatch cannot reuse grant");
    put(w, 0x72d2, std::uint8_t(1));
    expect(S8CouncilAction(123, 1) && !S8CouncilAction(123, 1) && field<unsigned>(agent, 0x320) == 0x481,
           "native second action consumed, third rejected");
    if (destination == 51)
      check_governor_gate(module, role, agent);
    unsigned char why = 255;
    expect(cell == 0 && assigned(123) && !eligible(agent, &why, 7, 1) && why == 1, "dispatch and shared eligibility");
    expect(native<int (*)(Ptr)>(0x17a8010)(agent) == 0, "AI mobility and manager ai_movable");
    expect(!native<bool (*)(Ptr, Ptr, Ptr, int, int)>(0x1902120)(agent, home, agent, 1, 0),
           "player transfer even in permissive mode");
    ai_order(agent, agent, target, 0, false); // native command would require a live engine
    expect(spy_snapshot().size() == 1, "AI duplicate suppressed");
    expect(!S8SpyCouncil(1) && cell == 0, "same council cannot settle");
    S8SpyTravelled(123, order.month, destination, 480);
    std::stringstream save;
    write_spies(save, spy_snapshot());
    restore_spies({});
    read_spies(save);
    int origin{}, issued{}, progress{};
    expect(S8SpyTrip(123, &origin, &issued, &progress) == destination && origin == 4 && progress == 480 &&
               assigned(123),
           "restored route and reservation");
    put(w, 0x72d2, std::uint8_t(2));
    finish(false);
    expect(cell == 0 && assigned(123), "quarterly intermediate month");
    // A confirmed council in February models the monthly option independently of the host INI.
    if (destination != 52)
      put(w, 0x72d2, std::uint8_t(4));
    if (destination == 65)
      finish(false); // world transition without player attendance
    expect(S8SpyCouncil(1) == (1 << 24 | 123 << 8 | destination) && cell == 7 && !assigned(123),
           "due grant, report and immediate release");
    cell = 5;
    expect(!S8SpyCouncil(1) && cell == 5, "no replay or duration refresh");
    for (int change = 0; change < 3; ++change) {
      restore_spies({order});
      if (change == 0)
        put(agent, 0x0f, std::uint8_t(0));
      if (change == 1)
        put(agent, 0x18, enemy);
      if (change == 2)
        put(district, 0x10, faction);
      expect(!assigned(123), "invalid mission releases immediately");
      put(agent, 0x0f, std::uint8_t(1));
      put(agent, 0x18, faction);
      put(district, 0x10, enemy);
      expect(S8SpyCouncil(1) == (2 << 24 | 123 << 8 | destination) && cell == 5, "cancelled mission cannot reactivate");
    }
  }
  return failures != 0;
}
