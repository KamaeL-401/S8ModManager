// Check-AiMarch.ps1 이 현재 소스를 끼워 넣어 컴파일한다.
// ai-original-cases.txt 는 통합치트 1.17 의 기계어를 모의 실행해 얻은 입력과 결과다.
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
template <class T> T &native_field(void *object, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(object) + offset);
}

constexpr std::size_t city_id_capacity = 67;
std::uintptr_t native_ui_module = 0;
std::uintptr_t return_site = 0;
#define _ReturnAddress() reinterpret_cast<void *>(native_ui_module + return_site)
namespace ui_detail { struct Hook { void *original = nullptr; }; }

struct Block { alignas(8) std::array<std::byte, 0x400> bytes{}; };
std::array<Block, 16> cities{}, forces{}, corps{}, people{};
std::array<Block, 0x800> world{};
std::array<std::vector<void *>, 16> residents{};

void *city(int i) { return cities[i].bytes.data(); }
void *force(int i) { return forces[i].bytes.data(); }
void *person(int i) { return people[i].bytes.data(); }
void *ai_world() { return world.data(); }
bool ai_alive(void *object) { return object != nullptr; }

bool ai_is_city(void *, void *object) {
  for (auto &each : cities)
    if (each.bytes.data() == object)
      return true;
  return false;
}

void *ai_force_of(void *object) {
  auto *group = native_field<void *>(object, 0x90);
  return group ? native_field<void *>(group, 0x10) : nullptr;
}

void *player = nullptr;
void *ai_player_force(void *) { return player; }
bool ai_front_player_city(void *, void *) { return false; }

int month = 100;
int ai_month(void *) { return month; }

std::array<void *, 6> ai_neighbours(void *at) {
  std::array<void *, 6> around{};
  for (int i = 0; i < 6; ++i)
    around[i] = native_field<void *>(at, 0x20 + 8 * i);
  return around;
}

bool ai_next_to(void *at, void *other) {
  const auto around = ai_neighbours(at);
  return std::find(around.begin(), around.end(), other) != around.end();
}

bool ai_allied(void *one, void *other) {
  return one == other || native_field<std::int8_t>(one, 0x149 + native_field<std::uint8_t>(other, 8)) > 0 ||
         (native_field<void *>(one, 0x1C8) && native_field<void *>(one, 0x1C8) == native_field<void *>(other, 0x1C8));
}

template <class Visit> void ai_officers(void *at, Visit visit) {
  for (int i = 0; i < 16; ++i)
    if (at == city(i))
      for (void *each : residents[i])
        visit(each);
}

template <class Visit> void ai_list_items(void *list, Visit visit) {
  for (void *each : *static_cast<std::vector<void *> *>(list))
    visit(each);
}

void log_trait(const std::wstring &) {}
std::wstring ai_date(void *) { return {}; }
std::array<bool, 6> ai_decision_items{true, true, true, true, true, true};
bool ai_focus_enabled = false;
constexpr int ai_attack_least = 90;

bool ai_history_on() { return false; }
int ai_region_weight(void *, void *) { return 100; }
void *withdrawn = nullptr;

bool ai_governor_withdrawn(void *, void *target, void *) { return target == withdrawn; }
std::int64_t ai_city_power(void *) { return 1; }
std::int64_t ai_lead(void *, std::int64_t, void *, void *) { return 100; }

bool weapon_field = true;
bool ai_needs_full_army(void *, void *) { return weapon_field; }
int support_event = 0;

struct AiSupportConditions {
  int event = support_event, private_rate = 100;
  static std::int64_t mobilized(void *at) { return native_field<int>(at, 0xC4); }
};

struct AiDefense {
  int base = 0, relief = 0, near_relief = 0, late_relief = 0;
  int total() const { return base + relief; }
};

struct AiFrontEntry {
  int attack = 0, defense = 0, month = 0, committed = 0, additional_goal = 0;
  bool unassigned = false;
  struct { int limit = 0; } candidates{};
};

struct AiFrontHistory {
  struct Record {
    void *world, *city, *force, *district; int month;
  } occupation{}, sortie{}, relief{};

  struct { void *world, *city, *force, *target, *enemy; } objective{};
  std::unordered_map<void *, AiFrontEntry> entries;

  const AiFrontEntry *find(void *, void *, void *, void *target, void *, int now, const AiSupportConditions &) const {
    const auto found = entries.find(target);
    return found != entries.end() && now >= found->second.month && now - found->second.month <= 6
        ? &found->second : nullptr;
  }

  int adjusted(const AiFrontEntry &entry, int, int) const { return entry.defense; }
};

std::array<AiFrontHistory, city_id_capacity + 1> ai_front_history{};

struct AiFrontRequest {
  int priority = 0, urgent = 0, occupation = 0, attack = 0, defense = 0, goal = 0;
};

int occupation_need = 0;
AiFrontRequest ai_battle_supply(void *, void *, void *, int) { return {0, 0, occupation_need}; }
std::unordered_map<void *, AiFrontRequest> front_requests;

AiFrontRequest ai_front_reinforcement(void *, void *at, void *, void *, int, int) { return front_requests[at]; }
constexpr std::array<int, 3> ai_stock_fields{0xC0, 0xC4, 0xBC};
void *income_city = nullptr;
bool ai_income_enabled = true;

bool player_force(void *force) { return force == player; }
using AiPlayerForce = bool (*)(void *);
ui_detail::Hook ai_player_force_hook{reinterpret_cast<void *>(&player_force)};
std::unordered_map<void *, AiFrontRequest> urgent_requests;

AiFrontRequest ai_urgent_request(void *, void *at, void *, int) { return urgent_requests[at]; }
void *wandering = nullptr;
void *ai_wandering_base(void *) { return wandering; }

// @EARLY@
thread_local AiTransportStaff *ai_transport_current = nullptr;

bool ai_transport_staff_reserved(void *who, void *at) {
  const auto &staff = ai_transport_staff[native_field<std::uint8_t>(at, 8)];
  return staff.administrator == who || staff.courier == who;
}

float scores[16]{};
float score_of(void *, void *target) { return scores[native_field<std::uint8_t>(target, 8) - 1]; }
ui_detail::Hook ai_score_hook{reinterpret_cast<void *>(&score_of)};

void reset_ai_free_runtime();

// @BODY@
void reset_ai_free_runtime() {
  ai_free_failures = {};
  ai_free_memories = {};
}

int failures = 0;

void check(bool condition, const std::string &name) {
  if (!condition) {
    std::cerr << name << '\n';
    ++failures;
  }
}

void place(std::uintptr_t rva, void *function) {
  auto *at = reinterpret_cast<std::uint8_t *>(native_ui_module + rva);
  at[0] = 0x48, at[1] = 0xB8;
  std::memcpy(at + 2, &function, 8);
  at[10] = 0xFF, at[11] = 0xE0;
}

template <class T> T &global(std::uintptr_t rva) { return *reinterpret_cast<T *>(native_ui_module + rva); }

void clear() {
  for (auto *group : {&cities, &forces, &corps, &people})
    *group = {};
  world.fill({});
  residents = {};
  ai_defeats = {};
  ai_long_defeats = {};
  ai_risks = {};
  ai_city_progress = {};
  ai_front_history = {};
  ai_transport_staff = {};
  ai_urgent_supply = {};
  ai_front_shares = {};
  ai_shipment = {};
  ai_front_supply = {};
  ai_transport_current = nullptr;
  front_requests.clear();
  occupation_need = 0;
  return_site = 0;
  urgent_requests.clear();
  reset_ai_staff_runtime();
  reset_ai_free_runtime();
  ai_pending_battle = {};
  player = force(9), withdrawn = nullptr, wandering = nullptr, ai_urgent_current = nullptr;
  month = 100, support_event = 0, weapon_field = true, ai_resupply_enabled = true;

  std::fill(std::begin(scores), std::end(scores), 1.0f);
  for (int i = 0; i < 16; ++i) {
    native_field<std::uint8_t>(city(i), 8) = static_cast<std::uint8_t>(i + 1);
    native_field<std::uint8_t>(force(i), 8) = static_cast<std::uint8_t>(i);
    native_field<std::uint16_t>(person(i), 8) = static_cast<std::uint16_t>(i + 1);
    native_field<void *>(corps[i].bytes.data(), 0x10) = force(i);
  }
}

void hold(int c, int f) { native_field<void *>(city(c), 0x90) = f ? corps[f].bytes.data() : nullptr; }

void live(int p, int c, int f, int privates, int power = 1000) {
  static Block role;
  native_field<std::uint8_t>(role.bytes.data(), 8) = 3;
  native_field<void *>(person(p), 0x10) = role.bytes.data();
  native_field<void *>(person(p), 0x18) = force(f);
  native_field<void *>(person(p), 0x20) = city(c);
  native_field<int>(person(p), 0x374) = privates;
  native_field<int>(person(p), 0x368) = power;
  residents[c].push_back(person(p));
}

void compare_original(const char *path) {
  std::ifstream file(path);
  std::unordered_map<std::string, int> passed, total;

  for (std::string line; std::getline(file, line);) {
    std::istringstream in(line);
    std::string kind;
    in >> kind;
    std::vector<int> v;
    for (int value; in >> value;)
      v.push_back(value);
    clear();

    std::size_t at = 0;
    if (kind == "free" || kind == "crowd") {
      for (int i = 0; i < 9; ++i) {
        hold(i, v[at++]);
        native_field<int>(city(i), 0xC4) = v[at++];
        native_field<std::uint8_t>(city(i), 0x105) = static_cast<std::uint8_t>(v[at++]);
        native_field<std::uint8_t>(city(i), 0xE9) = static_cast<std::uint8_t>(v[at++]);
        for (int k = 0; k < 6; ++k, ++at)
          native_field<void *>(city(i), 0x20 + 8 * k) = v[at] < 0 ? nullptr : city(v[at]);
      }

      for (int a = 1; a < 5; ++a)
        for (int b = 1; b < 5; ++b)
          native_field<std::int8_t>(force(a), 0x149 + b) = static_cast<std::int8_t>(v[at++]);
      for (int a = 1; a < 5; ++a)
        native_field<void *>(force(a), 0x1C8) = v[at++] ? &world : nullptr;
    }

    bool same = false;
    if (kind == "free") {
      AiFreeMemory memory;
      void *candidate = city(v[at + 1]);
      if (v[at + 3])
        memory.move_failures = 1, memory.move_target = candidate;
      const AiFreeMoveAttempt attempt{force(v[at]), city(v[at + 2]), nullptr, &memory, true};
      same = ai_free_strength(candidate) == v[at + 4] &&
          ai_free_move_score(candidate, attempt.force, attempt) == v[at + 5];
    } else if (kind == "crowd") {
      void *from = city(v[at]), *to = city(v[at + 1]);
      global<int>(0x3BAF898) = v[at + 2];
      support_event = v[at + 3];
      same = std::abs(ai_crowded_score(from, to, {}, 100.0f) * 1000.0f - v[at + 4]) <= 1.0f;
    } else if (kind == "relief") {
      hold(0, 1), hold(1, 1);
      native_field<int>(city(0), 0x100) = v[0];
      global<int>(0x3BB17B0) = v[1], global<int>(0x3BB17B4) = v[2];
      native_field<int>(city(0), 0xC4) = v[3], native_field<int>(city(0), 0xC0) = v[4];
      live(0, 0, 1, v[5]);
      ai_front_supply.days = v[6];
      ai_front_history[1].relief = {ai_world(), city(0), force(1), city(1), 95};

      int asked[3]{};
      const auto any = ai_relief_demand(city(0), asked, 0);
      same = asked[0] == v[7] && asked[1] == v[8] && asked[2] == 0 && (any != 0) == (v[7] || v[8]);
    } else if (kind == "gold") {
      hold(0, 1), hold(1, 2);
      native_field<int>(city(0), 0x290) = 1;
      native_field<void *>(city(0), 0x20) = city(1);
      native_field<int>(city(0), 0xC4) = v[0];
      live(0, 0, 1, 200000), live(1, 0, 1, 200000);
      ai_gold_supply = true;

      int asked[3]{};
      same = ai_gold_demand(city(0), asked, 0) == 1 && asked[2] == v[1] && !asked[0] && !asked[1];
    } else if (kind == "hold") {
      AiUrgentSupply plan;
      plan.initial = v[0], plan.surplus = v[2], plan.budget = v[3], plan.delivered = v[4];
      same = plan.hold(v[1], v[5], v[6], v[7]) == v[8];
    } else if (kind == "export") {
      native_field<int>(city(0), 0x100) = v[0];
      native_field<int>(city(0), 0xC0) = v[1], native_field<int>(city(0), 0xC4) = v[2],
          native_field<int>(city(0), 0xBC) = v[3];
      native_field<std::uint8_t>(city(0), 0x10A) = static_cast<std::uint8_t>(v[4]);
      native_field<std::uint8_t>(city(0), 0x10B) = static_cast<std::uint8_t>(v[5]);
      native_field<std::uint8_t>(city(0), 0x109) = static_cast<std::uint8_t>(v[6]);
      global<int>(0x3BB17C4) = v[7], global<int>(0x3BB17C8) = v[8], global<int>(0x3BB17CC) = v[9],
          global<int>(0x3BB17D0) = v[10];
      global<int>(0x3BB0090) = v[11], global<int>(0x3BB17C0) = v[12];
      int stock[3]{v[13], v[14], v[15]};
      ai_inland_export(city(0), stock);
      same = std::equal(stock, stock + 3, v.begin() + 16);
    } else if (kind == "safety" || kind == "food" || kind == "troops" || kind == "revive") {
      native_field<void *>(corps[5].bytes.data(), 0x10) = force(1);
      if (v[at++])
        native_field<std::int8_t>(force(2), 0x149 + 3) = native_field<std::int8_t>(force(3), 0x149 + 2) = 1;

      for (int i = 0; i < 9; ++i) {
        const int owner = v[at];
        hold(i, owner);
        native_field<int>(city(i), 0xC4) = v[at + 1], native_field<int>(city(i), 0xC0) = v[at + 2];
        native_field<int>(city(i), 0x290) = v[at + 3];
        native_field<std::uint8_t>(city(i), 0x10A) = static_cast<std::uint8_t>(v[at + 4]);
        native_field<std::uint8_t>(city(i), 0x10B) = static_cast<std::uint8_t>(v[at + 5]);
        native_field<std::uint8_t>(city(i), 0x105) = static_cast<std::uint8_t>(v[at + 6]);
        if (owner)
          live(i, i, owner == 5 ? 1 : owner, v[at + 7],
            static_cast<int>((v[at + 8] * 1000LL + v[at + 7] - 1) / v[at + 7]));
        at += 9;
        for (int k = 0; k < 6; ++k, ++at)
          native_field<void *>(city(i), 0x20 + 8 * k) = v[at] < 0 ? nullptr : city(v[at]);
      }

      if (kind == "safety") {
        occupation_need = v[at + 1];
        same = ai_safety_need(ai_world(), city(v[at]), ai_force_of(city(v[at])), month) == v[at + 2];
      } else if (kind == "revive") {
        void *from = city(v[at]), *to = city(v[at + 1]);
        const auto id = static_cast<std::size_t>(v[at]) + 1;
        ai_city_progress[id].owner = ai_force_of(from);
        ai_city_progress[id].capture = month - v[at + 2];
        ai_front_history[id].entries[to] = {1, 1, month - v[at + 8], v[at + 6], v[at + 5], v[at + 7] != 0, {v[at + 4]}};

        const float score =
            ai_breakthrough_score(ai_world(), from, ai_force_of(from), to, month,
              static_cast<float>(v[at + 3]) / 1000.0f);
        same = std::abs(score * 10000.0f - v[at + 9]) <= 1.0f;
      } else {
        for (int i = 0; i < 9; ++i, at += 4)
          if (v[at])
            front_requests[city(i)] = {0, 0, 0, v[at + 1], v[at + 2], v[at + 3]};

        const AiTransportStaff staff{city(0), force(1), native_field<void *>(city(0), 0x90), ai_world(), nullptr,
            nullptr, month};
        void *front = v[at] < 0 ? nullptr : city(v[at]);
        AiFrontShare share;
        const bool given = kind == "food" ? ai_share_food(staff, front, share) : ai_share_troops(staff, front, share);
        same = given ? v[at + 1] >= 0 && share.to == city(v[at + 1]) && share.amount == v[at + 2] : v[at + 1] < 0;
      }
    } else if (kind == "retry") {
      hold(8, 1);
      for (int k = 0; k < 6; ++k) {
        hold(k, 2);
        native_field<void *>(city(8), 0x20 + 8 * k) = city(k);
        if (v[1 + k])
          ai_front_history[9].entries[city(k)] = {v[7 + k], v[13 + k], month};
      }

      if (v[0] >= 0)
        ai_front_history[9].objective = {ai_world(), city(8), force(1), city(v[0]), force(2)};
      std::array<AiRetryChoice, 6> choices{};
      same = ai_retry_choices(ai_world(), city(8), force(1), nullptr, nullptr, month, choices) == 6;
      for (int k = 0; k < 6; ++k)
        same = same && choices[k].target == city(v[19 + k]);
    }

    ++total[kind];
    passed[kind] += same;
    check(same, "원본과 다름: " + line);
  }

  check(total.size() == 11, "원본 비교 자료 열한 종류를 모두 읽음");
  for (const auto &[kind, count] : total)
    std::cout << "원본 비교 " << kind << ' ' << passed[kind] << '/' << count << '\n';
}

void march_checks() {
  clear();
  AiMarchTry attempt{city(0)};
  ai_march_try = &attempt;
  ai_measured_march = true;
  check(ai_march_gate(99.99f, 80) == 0 && ai_march_gate(100, 101) == 2 && ai_march_gate(101, 101) == 1,
      "전력비 하한 100 경계");
  check(ai_march_chance(104.99f, 80) == 20 && ai_march_chance(105, 80) == 40 && ai_march_chance(109.99f, 80) == 40 &&
            ai_march_chance(110, 80) == 80 && ai_march_chance(100, 10) == 10,
        "단계별 확률 경계");
  attempt.planned = true;
  check(ai_march_gate(60, 50) == 1 && ai_march_chance(101, 80) == 80, "주공은 우리 판단 유지");
  attempt.planned = false;
  ai_measured_march = false;
  check(ai_march_gate(60, 50) == 1 && ai_march_gate(60, 70) == 2 && ai_march_chance(101, 55) == 55, "끄면 원작 판단");
  ai_measured_march = true;
  ai_march_try = nullptr;
  check(ai_march_gate(60, 50) == 1 && ai_march_chance(101, 55) == 55, "공격 판단 밖은 그대로");

  hold(0, 1), hold(1, 2);
  auto weak = [&](float score) { return ai_weak_candidate(ai_world(), city(0), force(1), city(1), month, score); };
  check(weak(0.29f) && !weak(0.30f), "후보 하한 30");
  ai_front_history[1].objective = {ai_world(), city(0), force(1), city(1), force(2)};
  ai_city_progress[1] = {force(1), month, month - 6};
  check(weak(0.19f) && !weak(0.20f), "6개월 정체면 20");
  ai_city_progress[1].capture = month - 9;
  check(weak(0.09f) && !weak(0.10f), "9개월 정체면 10");
  hold(1, 3);
  check(weak(0.29f), "목표의 주인이 바뀌면 정체를 잇지 않음");

  native_field<void *>(corps[1].bytes.data(), 0x30) = force(3);
  check(!weak(0.01f), "군단 목표는 늘 후보");

  clear();
  hold(8, 1);
  for (int k = 0; k < 6; ++k)
    hold(k, 2), native_field<void *>(city(8), 0x20 + 8 * k) = city(k);
  hold(2, 1);

  native_field<std::int8_t>(force(3), 0x149 + 1) = 1;
  hold(3, 3);
  scores[4] = 0.1f;
  withdrawn = city(5);

  std::array<AiRetryChoice, 6> choices{};
  check(ai_retry_choices(ai_world(), city(8), force(1), city(0), city(0), month, choices) == 1 &&
      choices[0].target == city(1),
        "재시도는 이미 고른 곳, 아군, 동맹, 약한 후보, 철수 대상을 뺌");
}

void memory_checks() {
  clear();
  hold(0, 1), hold(1, 2);
  live(0, 0, 1, 5000);
  native_field<int>(city(0), 0xC4) = 10000;

  auto lose = [&](int started, int ended, int winner = 1) {
    ai_pending_battle = {ai_world(), city(0), city(1), force(1), force(2), started, 5000, 10000};
    month = ended;
    ai_note_battle(ai_world(), city(1), force(1), force(2), winner);
  };

  auto score = [&] { return ai_memory_score(city(0), city(1), force(1), month, 100); };
  lose(100, 100);
  check(score() == 100, "한 번 진 목표는 그대로");
  lose(100, 101);
  ai_note_battle(ai_world(), city(1), force(1), force(2), 1);
  check(ai_defeats[1][2].count == 2 && score() == 75, "달을 넘긴 정산도 한 번만 셈");
  month = 113;
  check(score() == 75, "12개월 안은 연패 감점");
  month = 137;
  check(score() == 75, "36개월까지 장기 기억");

  native_field<int>(person(0), 0x374) = 5500;
  check(score() == 100, "전력이 1할 늘면 다시 도전");
  native_field<int>(city(0), 0xC4) = 9999;
  check(score() == 75, "동원 병력이 그때보다 적으면 계속 피함");

  native_field<int>(person(0), 0x374) = 5000;
  month = 138;
  check(score() == 100, "36개월이 지나면 잊음");
  lose(140, 140), lose(141, 141);
  hold(1, 3);
  check(score() == 100, "목표의 주인이 바뀌면 이어지지 않음");
  hold(1, 2);
  lose(150, 150), lose(151, 151), lose(152, 152, 0);
  check(score() == 100, "이기면 지난 패전을 지움");
  ai_pending_battle = {ai_world(), city(0), city(1), force(1), force(2), 160};
  month = 159;
  ai_note_battle(ai_world(), city(1), force(1), force(2), 1);
  check(ai_defeats[1][2].count == 0, "거꾸로 간 달은 세지 않음");

  clear();
  hold(0, 1), hold(1, 2);
  AiDefense defense{8000, 2000, 8000, 3000};
  ai_note_risk(city(0), city(1), force(1), force(2), defense, 13000, month);
  check(score() == 100, "130%는 위험이 아님");
  ai_note_risk(city(0), city(1), force(1), force(2), defense, 10500, month);
  check(std::abs(score() - 85) < 0.01f, "뒤집힐 뻔한 출진은 15% 감점");
  month += 3;
  check(std::abs(score() - 85) < 0.01f, "석 달째까지 유지");
  ++month;
  check(score() == 100, "넉 달째는 원래 점수");
  ai_decision_items[3] = false;
  month = 100;
  check(score() == 100, "기억 항목을 끄면 원래 점수");
  ai_decision_items[3] = true;
}

void staff_checks() {
  clear();
  hold(0, 1), hold(1, 2);
  native_field<int>(city(0), 0x290) = 1;
  native_field<int>(city(0), 0xC4) = 8000;
  ai_staff_guard = true;
  live(0, 0, 1, 5000), live(1, 0, 1, 5000), live(2, 0, 1, 5000), live(3, 0, 1, 100);

  native_field<void *>(city(0), 0x98) = person(3);
  check(ai_admin_allowed(person(0)) && !ai_admin_allowed(person(1)) && ai_admin_allowed(person(2)),
        "사병이 같으면 번호 순서로 필요한 만큼만 지키고 첫 자리는 허용");
  check(ai_admin_allowed(person(0)), "같은 달 같은 사람은 계속 허용");
  ++month;
  check(ai_admin_allowed(person(1)) && !ai_admin_allowed(person(0)), "다음 달은 자리를 새로 정함");
  ai_transport_staff[1].administrator = person(0);
  check(ai_admin_allowed(person(0)), "우리 내정 담당은 막지 않음");
  player = force(1);
  check(ai_admin_allowed(person(1)) && ai_admin_allowed(person(0)), "플레이어 세력은 그대로");
  clear();
  hold(0, 1);

  native_field<int>(city(0), 0x290) = 1;
  native_field<int>(city(0), 0xC4) = 8000;
  live(0, 0, 1, 5000);
  native_field<void *>(city(0), 0x98) = person(0);
  check(ai_admin_allowed(person(0)), "한 명뿐이면 허용");

  ai_mover_hook.original = reinterpret_cast<void *>(+[](void *, void *who, void *to, void *) -> std::uintptr_t {
    native_field<void *>(who, 0x20) = to;
    return 1;
  });
  clear();
  hold(0, 1), hold(1, 1);
  native_field<int>(city(0), 0x290) = 2;
  live(0, 1, 1, 100);
  ai_mover(nullptr, person(0), city(0), nullptr);
  check(ai_arrival_reserved(person(0), city(0)), "전선에 닿은 무장 보호");
  month += 3;
  check(ai_arrival_reserved(person(0), city(0)), "석 달째까지 보호");
  ++month;
  check(!ai_arrival_reserved(person(0), city(0)), "넉 달째는 해제");
  ai_mover(nullptr, person(0), city(0), nullptr);
  hold(0, 2);
  check(!ai_arrival_reserved(person(0), city(0)), "도시를 잃으면 해제");
  hold(0, 1);
  ai_mover(nullptr, person(0), city(0), nullptr);
  ai_mover(nullptr, person(0), city(1), nullptr);
  check(!ai_arrival_reserved(person(0), city(1)), "후방으로 가면 해제");

  clear();
  hold(0, 1), hold(1, 1), hold(2, 2);
  live(0, 0, 1, 100), live(1, 2, 2, 100);
  std::vector<void *> chosen{person(0), person(1)};
  ai_note_relief(&chosen, city(1));
  check(ai_front_history[1].relief.district == city(1) && !ai_front_history[3].relief.city,
      "같은 세력이 보낸 원군만 적음");

  int asked[3]{};
  native_field<int>(person(0), 0x374) = 5000;
  native_field<int>(city(0), 0x100) = 100000;
  global<int>(0x3BB17B0) = 50, global<int>(0x3BB17B4) = 100;
  month += 12;
  check(ai_relief_demand(city(0), asked, 0) == 1 && asked[1] == 5000, "열두 달 동안 재보급 요청");
  ++month;
  asked[0] = asked[1] = 0;
  check(!ai_relief_demand(city(0), asked, 0) && !asked[1], "열세 달째는 요청 없음");
  month -= 13;
  hold(1, 2);
  check(!ai_relief_demand(city(0), asked, 0), "도운 도시를 잃으면 요청 없음");

  clear();
  hold(0, 1), hold(1, 2);
  native_field<int>(city(0), 0x290) = 1;
  native_field<void *>(city(0), 0x20) = city(1);
  native_field<int>(city(0), 0xC4) = 1000;
  live(0, 0, 1, 100000);
  ai_gold_supply = true;
  ai_note_weapon_spending(city(0), force(1), 15000, 7000);
  asked[0] = asked[1] = asked[2] = 0;
  check(ai_gold_demand(city(0), asked, 0) == 1 && asked[2] == 32000, "병기를 못 산 금액까지 요청");
  weapon_field = false;
  month += 12;
  asked[2] = 0;
  check(ai_gold_demand(city(0), asked, 0) == 1 && asked[2] == 32000, "부족 기록은 열두 달 유지");
  ++month;
  asked[2] = 0;
  check(!ai_gold_demand(city(0), asked, 0) && !asked[2], "열세 달째는 요청 없음");
  weapon_field = true;
  asked[2] = 0;

  native_field<int>(city(0), 0xBC) = 20000;
  check(!ai_gold_demand(city(0), asked, 0), "금이 충분하면 요청 없음");
  native_field<int>(city(0), 0xBC) = 0;
  ai_gold_supply = false;
  check(!ai_gold_demand(city(0), asked, 0), "끄면 요청 없음");

  ai_gold_supply = true;
  native_field<int>(city(0), 0x290) = 3;
  native_field<std::uint8_t>(city(0), 0x109) = 1;
  int stock[3]{};
  native_field<int>(city(0), 0xBC) = 10000;
  check(!ai_gold_surplus(city(0), stock, 0), "1만은 남김");

  native_field<int>(city(0), 0xBC) = 12345;
  check(ai_gold_surplus(city(0), stock, 0) == 1 && stock[2] == 2345, "1만을 넘는 금만 내보냄");
  native_field<int>(city(0), 0xBC) = 90000;
  check(ai_gold_surplus(city(0), stock, 0) == 1 && stock[2] == 20000, "한 번에 2만까지");
  stock[2] = 30000;
  check(ai_gold_surplus(city(0), stock, 1) == 1 && stock[2] == 30000, "원작이 더 보내려 하면 줄이지 않음");
}

void urgent_checks() {
  clear();
  for (int i = 0; i < 4; ++i) {
    hold(i, 1);
    native_field<std::uint8_t>(city(i), 0x10B) = 2;
    native_field<int>(city(i), 0x290) = i ? 1 : 0;
  }

  native_field<int>(city(0), 0xC4) = 50000;
  native_field<void *>(city(0), 0x20) = city(1);
  native_field<void *>(city(1), 0x20) = city(2);
  native_field<void *>(city(2), 0x20) = city(3);
  AiTransportStaff staff{city(0), force(1), corps[1].bytes.data(), ai_world()};
  staff.month = month;

  std::vector<void *> list{city(1), city(2)};
  urgent_requests = {{city(1), {8000, 9000}}, {city(2), {9000, 9000}}, {city(3), {12000, 9000}}};
  check(ai_urgent_destination(staff, 40000, &list) == city(2), "목록 안에서 가장 급한 곳을 고름");
  urgent_requests[city(1)].priority = 10900;
  check(ai_urgent_destination(staff, 40000, &list) == city(2), "정한 곳이 목록에 있으면 유지");
  list = {city(1)};
  check(ai_urgent_destination(staff, 40000, &list) == city(1), "보내기 전에 목록에서 빠지면 다시 고름");
  list = {city(2)};
  ai_urgent_supply[1].delivered = 3000;
  check(!ai_urgent_destination(staff, 40000, &list), "이미 보냈으면 다른 곳으로 바꾸지 않음");
  list = {city(1), city(2)};
  staff.month = ++month;
  check(ai_urgent_destination(staff, 40000, &list) == city(1), "다음 달은 새로 고름");
  check(!ai_urgent_destination(staff, 999, &list), "1000명 미만이면 보내지 않음");
}

void selection_checks() {
  clear();
  hold(0, 1), hold(1, 2);
  Block army;
  native_field<void *>(army.bytes.data(), 0) = city(0);
  native_field<void *>(army.bytes.data(), 0x10) = city(1);

  auto with = [&](int privates) {
    native_field<int>(person(0), 0x374) = privates;
    return ai_selection_score(person(0), 1000);
  };

  ai_private_selection = true;
  check(with(20000) == 1000, "컴퓨터 세력의 출진 밖은 그대로");
  ai_selection_army = army.bytes.data();
  check(with(999) == 1000 && with(1000) == 1050 && with(19999) == 1950 && with(20000) == 2000 && with(200000) == 2000,
        "사병 1000당 5%, 최대 100%");
  ai_defeats[1][2] = {force(1), force(2), month, 2};
  check(with(0) == 1001, "연패한 목표는 번호로 구성을 바꿈");
  ai_selection_army = nullptr;
}

void wandering_checks() {
  clear();
  auto **heads = static_cast<void **>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
  void *nodes[2][2]{{city(1), nodes[1]}, {city(2), nullptr}};
  heads[0] = nodes[0];

  global<void **>(0x34C8630) = heads;
  global<void *>(0x34C8628) = heads;
  global<std::uint32_t>(0x34C8660) = 1;
  hold(0, 2), hold(1, 2), hold(2, 3);

  native_field<void *>(city(0), 0x20) = city(1);
  native_field<void *>(city(0), 0x28) = city(2);
  native_field<int>(city(1), 0xC4) = 10000;
  native_field<int>(city(2), 0xC4) = 8999;
  const std::uint32_t handle = 0;
  AiFreeMemory memory;
  AiFreeMoveAttempt attempt{force(1), city(0), nullptr, &memory, true};
  ai_free_move_attempt = &attempt;
  check(ai_free_move_target(&handle, city(1)) == city(2), "1할 넘게 약한 후보로 바꿈");

  native_field<int>(city(2), 0xC4) = 9000;
  check(ai_free_move_target(&handle, city(1)) == city(1), "정확히 9할이면 그대로");
  attempt.pressed = false;
  native_field<int>(city(2), 0xC4) = 100;
  check(ai_free_move_target(&handle, city(1)) == city(1), "막히지 않았으면 원작 선택");
  ai_free_move_attempt = nullptr;

  ai_free_moves = true;
  wandering = city(0);
  native_field<void *>(force(1), 0xC0) = person(0);
  ai_free_move_hook.original = reinterpret_cast<void *>(+[](void *, void *, void *, void *) -> std::uint64_t {
    ai_free_move_attempt->destination = city(1);
    return 0;
  });
  ai_free_move(nullptr, force(1), nullptr, nullptr);
  ai_free_move(nullptr, force(1), nullptr, nullptr);
  check(ai_free_memories[1].move_failures == 2 && ai_free_memories[1].move_target == city(1), "이동 실패를 셈");
  month += 4;
  ai_free_memories[1].observe(force(1), person(0), city(0), month);
  check(!ai_free_memories[1].move_failures, "석 달이 지나면 실패를 잊음");
  ai_free_move(nullptr, force(1), nullptr, nullptr);
  ai_free_memories[1].observe(force(1), person(1), city(0), month);
  check(!ai_free_memories[1].move_failures, "군주가 바뀌면 잊음");
  ai_free_memories[1].guard(month), ai_free_memories[1].guard(month);
  check(ai_free_memories[1].guarded == 1, "원군 방어는 한 달에 한 번만 셈");
  player = force(1);
  ai_free_move_hook.original = reinterpret_cast<void *>(+[](void *, void *, void *, void *) -> std::uint64_t {
    return ai_free_move_attempt ? 1 : 7;
  });
  check(ai_free_move(nullptr, force(1), nullptr, nullptr) == 7, "플레이어 방랑군은 원작 그대로");
}

void office_checks() {
  clear();
  hold(0, 1), hold(1, 1);
  player = force(1);
  static Block role;
  auto &office = native_field<std::uint8_t>(role.bytes.data(), 8);
  auto *self = person(0), *ruler = person(1);
  native_field<void *>(ai_world(), 0xE0) = self;
  native_field<void *>(self, 0x10) = role.bytes.data();
  native_field<void *>(force(1), 0xC0) = ruler;
  native_field<void *>(ruler, 0x20) = city(1);
  income_city = city(0);

  for (const auto site : {0x17A7290, 0x17A757C, 0x17AF1B8, 0x1459415}) {
    return_site = site;
    native_field<void *>(city(0), 0x98) = self;
    native_field<void *>(corps[1].bytes.data(), 0x20) = nullptr;
    office = 3;
    check(ai_is_player_force(force(1)), "태수는 자기 도시 수입");
    office = 4;
    check(!ai_is_player_force(force(1)), "직책이 없으면 도시를 맡아도 제외");
    office = 2;
    check(!ai_is_player_force(force(1)), "군단장 직책은 태수 자리만으로 인정하지 않음");

    native_field<void *>(corps[1].bytes.data(), 0x20) = self;
    check(ai_is_player_force(force(1)), "군단장은 군단 도시 수입");
  }

  for (const auto site : {0x17A6F76, 0x17953A0}) {
    return_site = site;
    office = 2;
    check(ai_is_player_force(force(1)), "세력 수입은 군주가 있는 도시의 군단장을 인정");
    office = 3;
    check(!ai_is_player_force(force(1)), "다른 도시 태수에게는 세력 수입을 인정하지 않음");

    native_field<void *>(city(1), 0x98) = self;
    check(ai_is_player_force(force(1)), "군주가 있는 도시의 태수는 인정");
    native_field<void *>(city(1), 0x98) = nullptr;
    native_field<void *>(force(1), 0xC0) = self;
    check(ai_is_player_force(force(1)), "군주는 언제나 인정");
    native_field<void *>(force(1), 0xC0) = ruler;
  }

  check(!ai_is_player_force(force(2)), "다른 세력은 그대로");
  return_site = 0x1000;
  check(ai_is_player_force(force(1)), "다른 자리의 물음은 원작 그대로");
  native_field<void *>(ai_world(), 0xE0) = nullptr;
  income_city = nullptr;
}

void shipment_checks() {
  clear();
  // 0·1·2 는 한 군단의 전선, 3 은 적.
  for (int i = 0; i < 3; ++i) {
    hold(i, 1);
    native_field<int>(city(i), 0x290) = 1;
    native_field<std::uint8_t>(city(i), 0x10A) = native_field<std::uint8_t>(city(i), 0x10B) = 2;
    native_field<int>(city(i), 0xC4) = 10000;
  }

  hold(3, 2);
  native_field<void *>(city(0), 0x20) = city(1), native_field<void *>(city(0), 0x28) = city(2);
  native_field<int>(city(0), 0xC0) = 100000;
  front_requests[city(1)] = {0, 0, 0, 8000, 10000, 20000};
  front_requests[city(2)] = {0, 0, 0, 8000, 10000, 20000};

  auto &staff = ai_transport_staff[1];
  staff = {city(0), force(1), native_field<void *>(city(0), 0x90), ai_world(), nullptr, nullptr, month};
  ai_transport_current = &staff;
  int stock[3]{};
  check(ai_prepare_shipment(staff, stock, 0, 0, 0) == 1 && stock[0] == 10000 && !stock[1] && !stock[2],
      "넉넉한 군량의 1할을 나눔");
  check(ai_front_shares[1].to == city(1), "동점이면 번호가 앞선 전선");

  int asked[3]{5000, 700, 0};
  ai_shipment_demand(city(2), asked, 1);
  check(asked[0] == 0 && asked[1] == 700, "나누기로 한 군량은 다른 도시로 보내지 않음");
  int empty[3]{9, 9, 9};
  check(ai_shipment_demand(city(1), empty, 0) == 1 && empty[0] == 10000 && !empty[1] && !empty[2],
      "정한 도시에는 정한 만큼");
  ++month, staff.month = month;

  int again[3]{};
  const bool same_quarter = (month - 1) / 3 == (month - 2) / 3;
  check((ai_prepare_shipment(staff, again, 0, 0, 0) == 0) == same_quarter, "나눔은 분기에 한 번");
  month += 3, staff.month = month;
  check(ai_prepare_shipment(staff, again, 0, 0, 0) == 1, "다음 분기에는 다시 나눔");

  int busy[3]{500, 0, 0};
  month += 3, staff.month = month;
  ai_prepare_shipment(staff, busy, 1, 500, 0);
  check(busy[0] == 500 && !ai_front_shares[1].active, "게임이 군량을 내보내는 달에는 나누지 않음");
  ai_resupply_enabled = false;

  int off[3]{1, 2, 3};
  check(ai_shipment_demand(city(1), off, 1) == 1 && off[0] == 1 && off[1] == 2, "전선 보충을 끄면 그대로");

  // 내륙: 수송을 시작하며 급한 전선을 정하고, 다른 도시로 실을 때 그 몫을 남긴다.
  clear();
  for (int i = 0; i < 3; ++i) {
    hold(i, 1);
    native_field<std::uint8_t>(city(i), 0x10B) = 2;
  }

  native_field<void *>(city(0), 0x20) = city(1), native_field<void *>(city(0), 0x28) = city(2);
  native_field<int>(city(0), 0xC4) = 30000;
  urgent_requests[city(1)] = {12000, 8000};
  live(2, 2, 1, 50000);

  native_field<int>(city(2), 0xC4) = 5000, native_field<int>(city(2), 0xC0) = 50000;
  auto &inland = ai_transport_staff[1];
  inland = {city(0), force(1), native_field<void *>(city(0), 0x90), ai_world(), nullptr, nullptr, month};
  ai_transport_current = &inland;

  int goods[3]{0, 10000, 0};
  ai_front_shares[1] = {ai_world(), force(1), city(1), 0, 0, 500, true};
  ai_prepare_shipment(inland, goods, 1, 0, 10000);
  check(goods[1] == 20000 && ai_urgent_supply[1].target == city(1) && ai_urgent_supply[1].budget == 8000 &&
      !ai_urgent_current,
        "내륙 병사를 유지량까지 내보내고 급한 전선 몫을 정함");
  check(!ai_front_shares[1].active, "내륙이 된 도시는 지난 나눔을 버림");

  int wanted[3]{0, 18000, 0};
  ai_shipment_demand(city(2), wanted, 1);
  check(wanted[1] == 12000, "안전한 도시로 실을 때 급한 전선 몫을 남김");
  int direct[3]{0, 18000, 0};
  ai_shipment_demand(city(1), direct, 1);
  check(direct[1] == 18000, "급한 전선으로 실을 때는 줄이지 않음");

  // 군단 우선 전선: 아홉 달 넘게 막히고 석 달 안에 잰 열세 전선만 본다.
  clear();
  void *all[3]{city(0), city(1), city(2)};
  native_field<void **>(ai_world(), 0x7378) = all, native_field<void **>(ai_world(), 0x7380) = all + 3;
  hold(3, 2);

  for (int i = 0; i < 3; ++i) {
    hold(i, 1);
    native_field<int>(city(i), 0x290) = 1;
    native_field<void *>(city(i), 0x20) = city(3);
    ai_city_progress[i + 1].owner = force(1), ai_city_progress[i + 1].capture = month - 9;
  }

  ai_front_history[1].entries[city(3)] = {7000, 10000, month};
  ai_front_history[2].entries[city(3)] = {8000, 10000, month - 3};
  ai_front_history[3].entries[city(3)] = {10000, 10000, month};
  check(ai_corps_front(ai_world(), city(0), force(1), month) == city(0), "묵은 기록은 한 달에 5%씩 낮춤");
  ai_city_progress[1].capture = month - 8;
  check(ai_corps_front(ai_world(), city(0), force(1), month) == city(1), "아홉 달이 안 된 전선은 제외");
  native_field<void **>(ai_world(), 0x7378) = native_field<void **>(ai_world(), 0x7380) = nullptr;
}

int main(int, char **arguments) {
  native_ui_module = reinterpret_cast<std::uintptr_t>(
      VirtualAlloc(nullptr, 0x3C00000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
  static Block settings_block[16];
  place(0x685840, reinterpret_cast<void *>(+[]() -> void * { return settings_block; }));
  place(0x177DB80, reinterpret_cast<void *>(+[](void *) {}));
  place(0x17A74B0, reinterpret_cast<void *>(+[](void *, std::uint16_t, int) { return 1000; }));
  place(0x125AA0, reinterpret_cast<void *>(+[](int, int, int) { return 50; }));
  compare_original(arguments[1]);
  march_checks();
  memory_checks();
  staff_checks();
  urgent_checks();
  selection_checks();
  wandering_checks();
  office_checks();
  shipment_checks();

  std::cout << "출진 보강 검사 실패 " << failures << '\n';
  return failures ? 1 : 0;
}
