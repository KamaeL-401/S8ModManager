#include <unordered_map>

// 주소와 호출 계약: docs/research/battle-ai/11_전장AI_현행분석과_개선설계.md.
int ai_battle_distance(const AiBattlePoint &one, const AiBattlePoint &other) {
  return reinterpret_cast<int (*)(const AiBattlePoint *, const AiBattlePoint *)>(native_ui_module + 0x1D784F0)(
      &one, &other);
}

struct AiBattleUnit {
  void *object = nullptr, *model = nullptr;
  AiBattlePoint position;
  std::int64_t strength = 0;
  std::uint32_t soldiers = 0;
  int morale = 0;
  // 상태 이상(모델 +0x230 기록): 종류(혼란 7, 나머지 번호는 기록으로 확인 중)와 남은 기간. 0 이면 없음.
  int status = 0, status_days = 0;

  // 이동 못 하는 상태(혼란 7, 12-10 화면 확인). 상태마다 막히는 행동이 달라 확인된 것만 판단에 쓴다.
  bool stuck() const { return status == 7; }
  int movement = 1;
  std::uint8_t number = 0, side = 0;
  // 병종 번호(효과 159 의 번호): 1~4 보병, 5~8 기병, 9~12 궁, 13~16 배.
  std::uint8_t troop = 0;
  bool commander = false, automatic = false, guarding = false, mobile = false;
  AiBattlePoint guard_position;
};

AiBattleGeometry ai_battle_geometry;

struct AiBattleRoutes {
  struct Node { int cost = INT32_MAX, steps = INT32_MAX, terrain = -1; };
  std::unordered_map<int, Node> nodes;
  bool ready = false;

  int value(int index, bool steps) const {
    const auto it = nodes.find(index);
    return it == nodes.end() ? INT32_MAX : steps ? it->second.steps : it->second.cost;
  }
};

struct AiBattleRegion {
  void *building = nullptr;
  AiBattlePoint center;
  std::uint8_t side = 0, kind = 0;
  int core_radius = 0, intercept_radius = 0;
};

bool ai_battle_support_allowed(const AiBattleUnit &unit, AiBattlePoint point);

struct AiBattleMap;
// 물과 땅 사이를 도하구 없이 곧장 넘는 이웃 칸인지(원작에서 갈 수 없는 길).
bool ai_battle_crosses_bank(const AiBattleMap &map, int from, int to);

struct AiBattleMap {
  std::uint64_t trace_id = 0;
  void *root = nullptr, *context = nullptr, *brain = nullptr, *actor = nullptr;
  std::array<AiBattleUnit, 60> units{};
  std::array<AiBattleRegion, 10> regions{};
  std::size_t unit_count = 0, region_count = 0;
  std::uint8_t side = 0;
  bool automatic = false, defender = false, full_sight = false;
  AiBattleGeometry *geometry = nullptr;
  std::array<AiBattleRoutes, 60> routes;
  AiBattleRoutes guard_routes;
  battle_journal::plan::ThreatMap threats;
  std::array<int, 60> attack_priority{};
  const AiBattleUnit *objective = nullptr;
  bool objective_attempted = false;
  bool objective_wait = false;
  int relief_cell = -1;
  const wchar_t *relief_reason = L"no_role";
  int relief_depth = 0;
  int defense_core = 0;
  int rally_cell = -1;
  bool last_stand = false;
  // Only a per-target landing hint. Native attack ranks can arrive later.
  std::array<int,60> counter_cell_plus_one{};
  bool fire_attempted = false;
  mutable int fire_grid = 0;
  const AiBattleUnit *blocked_strike = nullptr;
  bool infantry_flank = false;
  int ranged_reach = -1;
  bool attack_attempted = false, blocked_for_safety = false, no_firing_position = false;
  std::vector<int> front_owner;
  bool joining = false, move_requested = false, retry_move = false, dispersing = false;
  std::array<AiBattleRoutes, 10> region_routes;
  std::array<AiBattleRoutes, 60> held_routes;

  // 적 부대 옆 칸인지(차단 범위). 그 칸에 들어가면 그 차례 이동이 멈춘다.
  bool controlled(int index, std::uint8_t own_side) const {
    for (const int next : geometry->cells[index].neighbors) {
      if (next < 0)
        continue;
      auto *occupant = native_field<void *>(geometry->source.tile(next), 0x18);
      if (occupant && reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(occupant) != own_side)
        return true;
    }

    return false;
  }

  AiBattleRoutes trace(const AiBattleUnit &unit, AiBattlePoint start, int budget, bool steps_only = false,
                       const AiBattleRoutes *allowed = nullptr, bool control = false, bool return_path = false) const {
    AiBattleRoutes route;
    route.ready = true;
    const int origin = geometry->find(start);
    if (origin < 0)
      return route;

    MoveCostQuery query{unit.object};
    struct Scope { MoveCostQuery *previous; ~Scope() { move_cost_query = previous; } }
      scope{std::exchange(move_cost_query, &query)};

    // 전선에서 거꾸로 탐색할 때 적 통제 칸을 연달아 지나는 길은 여러 차례가 걸린다.
    // 한 칸 옆으로 빠져나가는 우회로도 접근으로 계산한다.
    std::vector<bool> exposed;
    if (return_path) {
      exposed.resize(geometry->cells.size());
      for (std::size_t i = 0; i < unit_count; ++i) {
        const int at = geometry->find(units[i].position);
        if (units[i].side == unit.side || at < 0)
          continue;
        for (const int next : geometry->cells[at].neighbors)
          if (next >= 0)
            exposed[next] = true;
      }
    }

    using Entry = std::pair<int, int>;
    const auto greater = [](const Entry &a, const Entry &b) { return a > b; };
    std::vector<Entry> pending{{0, origin}};
    route.nodes[origin].cost = route.nodes[origin].steps = 0;

    while (!pending.empty()) {
      std::pop_heap(pending.begin(), pending.end(), greater);
      const auto [cost, index] = pending.back();
      pending.pop_back();
      if (cost != route.nodes[index].cost || cost >= budget)
        continue;

      const int steps = route.nodes[index].steps;
      if (control && index != origin && controlled(index, unit.side))
        continue;

      for (const int next : geometry->cells[index].neighbors) {
        // 원본 통행 판정은 칸마다 따로 해서 물↔땅을 도하구 없이 넘는 길도 열어 둔다. 그 길로 전선 거리를 재면
        // 강 건너 전선으로 가는 부대가 도하구 대신 강둑을 따라 내려갔다(이슈 28, 12-10 시험).
        if (next < 0 || (allowed && allowed->value(next, true) == INT32_MAX) ||
            ai_battle_crosses_bank(*this, index, next))
          continue;

        auto &node = route.nodes[next];
        if (node.terrain < 0) {
          auto *tile = geometry->source.tile(next);
          // 탐색 예산 안의 이웃 칸만 읽고, 같은 칸의 원본 통행 판정은 한 번만 호출한다.
          node.terrain = reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1D76440)(tile, unit.object)
            ? reinterpret_cast<std::uint8_t (*)(void *, void *)>(native_ui_module + 0x1D73E00)(tile, unit.object) : 255;
          auto *occupant = native_field<void *>(tile, 0x18);
          if (occupant &&
              reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(occupant) != unit.side)
            node.terrain = 255;
        }

        if (node.terrain == 255)
          continue;

        const int candidate = cost + (steps_only ? 1 : std::max(node.terrain, 1)) +
                              (return_path && exposed[next] ? 3 : 0);
        if (candidate <= budget && candidate < node.cost) {
          node.cost = candidate;
          node.steps = steps + 1;
          pending.emplace_back(candidate, next);
          std::push_heap(pending.begin(), pending.end(), greater);
        }
      }
    }

    return route;
  }

  // 적 점유 칸에는 진입하지 않고 실제로 접근 가능한 인접 칸까지 평가한다.
  int approach(const AiBattleRoutes &route, AiBattlePoint point, bool steps = false) const {
    const int index = geometry->find(point);
    if (index < 0)
      return INT32_MAX;

    int result = route.value(index, steps);
    for (const int neighbor : geometry->cells[index].neighbors)
      if (neighbor >= 0 && route.value(neighbor, steps) != INT32_MAX)
        result = std::min(result, route.value(neighbor, steps) + 1);
    return result;
  }

  const AiBattleRoutes &unit_routes(const AiBattleUnit &unit) {
    auto &route = routes[unit.number - 1];
    if (!route.ready)
      route = trace(unit, unit.position, unit.movement * 2, false,
                    held_routes[unit.number - 1].ready ? &held_routes[unit.number - 1] : nullptr, true);
    return route;
  }

  std::int64_t support(AiBattlePoint point, std::uint8_t side, void *excluded = nullptr) {
    std::int64_t result = 0;
    for (std::size_t index = 0; index < unit_count; ++index) {
      const auto &unit = units[index];
      if (unit.side == side && unit.object != excluded &&
          ai_battle_support_allowed(unit, point) &&
          ai_battle_distance(unit.position, point) <= unit.movement * 2 + 1 &&
          approach(unit_routes(unit), point) <= unit.movement * 2)
        result += unit.strength;
    }

    return result;
  }

  const AiBattleUnit *find(void *object) const {
    for (std::size_t index = 0; index < unit_count; ++index)
      if (units[index].object == object)
        return &units[index];
    return nullptr;
  }

  // 좌표별 색에 해당하는 분류. 화면과 게임의 시야 자료는 바꾸지 않는다.
  // 1: 본진, 2: 외곽, 4: 요격 구역. 겹치는 구역은 비트로 함께 표현한다.
  unsigned zone(const AiBattlePoint &point, std::uint8_t side) {
    unsigned result = 0;
    for (std::size_t index = 0; index < region_count; ++index) {
      const auto &region = regions[index];
      if (region.side != side)
        continue;

      auto &route = region_routes[index];
      if (!route.ready)
        route = trace(*find(actor), region.center, region.intercept_radius, true);
      const int distance = approach(route, point, true);
      if (distance <= region.core_radius)
        result |= region.kind == 1 || region.kind == 4 ? 1u : 2u;
      if (distance <= region.intercept_radius)
        result |= 4u;
    }

    return result;
  }

  std::int64_t pressure(const AiBattlePoint &point, std::uint8_t side, int radius,
                        void *excluded = nullptr) const {
    std::int64_t result = 0;
    for (std::size_t index = 0; index < unit_count; ++index) {
      const auto &unit = units[index];
      if (unit.side == side && unit.object != excluded && ai_battle_distance(point, unit.position) <= radius)
        result += unit.strength;
    }

    return result;
  }
};

ui_detail::Hook ai_battle_think_hook{}, ai_battle_role_hook{}, ai_battle_sight_hook{}, ai_battle_rank_hook{},
    ai_battle_move_hook{};
ui_detail::Hook ai_battle_placement_hook{};
bool ai_battle_hooks_ready = false, ai_battle_placement_ready = false;
std::atomic<bool> ai_battle_sight_enabled{false}, ai_battle_tactics_enabled{false};

bool battle_objectives_enabled() {
  return ai_battle_tactics_enabled.load(std::memory_order_relaxed);
}

std::atomic<bool> ai_battle_placement_enabled{false};
thread_local AiBattleMap *ai_battle_map = nullptr;
game::NativePatchGroup ai_battle_arrival_patch{};
std::atomic<int> ai_battle_arrival_pending{-1};

struct AiBattleRole {
  void *unit = nullptr, *model = nullptr, *guard = nullptr, *target = nullptr;
  AiBattlePoint destination;
  void *failed_target = nullptr;
  AiBattlePoint failed_position;
  int failed_turn = -1;
  bool breakthrough = false, hold = false;
  // 전선 배치: 기동 방침의 목적지(두뇌 +0x88)를 전선 칸으로 둔 상태.
  AiBattlePoint front, front_center;
  bool fronting = false;
  // 빈 적 본진으로 가는 중.
  bool raid = false;
  // 그날 첫 판단 때의 위치. 이미 움직인 뒤의 판단에서는 기병 추격을 고르지 않는다(이동력이 남지 않아 실패).
  int day = -1, priority_day = -1;
  AiBattlePoint day_position;
  // A confirmed move overrides the old post. While awaiting confirmation
  // keep the accepted tile only in the projected occupancy.
  AiBattlePoint approved_from{}, approved_to{-1,-1};
  int approved_day = -1;
  bool can_cover = false;
  int pursuit_day = -1;
  int stalled_day = -1;
  int pursuit_blocked_day = -1, flank_day = -1;
  int escape_day = -1;
  void *blocked_enemy = nullptr, *blocked_model = nullptr;
  AiBattlePoint stalled_at{-1,-1};
  void *pursuit_target = nullptr, *pursuit_model = nullptr;
  int guard_attempt = -1;
  int cover_day = -1;
  void *covered = nullptr, *covered_model = nullptr;
  int rejected_post = -1, rejected_day = -1;
  // 기병 추격 결과 확인용: 추격을 고른 때의 목표 병력과 자기 위치. 다음 판단(또는 다음 날)에 견준다.
  void *chase = nullptr;
  int chase_soldiers = 0, chase_turn = -1, chase_number = 0;
  AiBattlePoint chase_from;
};

// 기병 무리가 그날 함께 쫓는 목표. 먼저 고른 기병의 목표를 나머지가 따른다.
void *ai_battle_pack_target = nullptr;
int ai_battle_pack_turn = -1;

// 전장에서 사라진 부대 감지. 병사 0 으로 목록에 남은 것을 봤으면 전멸, 아니면 원인 미확인으로 남긴다.
// 마지막으로 본 병사 수는 적 차례 전 값이라 그것으로 퇴각을 추정하면 틀린다(12-11: 부대별 전멸을 퇴각으로 적음).
struct AiBattleSeen {
  std::uint32_t soldiers = 0, most = 0;
  int morale = 0, turn = -1;
  AiBattlePoint position;
  std::uint8_t side = 0;
  bool gone = false, wiped = false;
  int dueled = -1; // 단기접전에 들어간 날
};

std::array<AiBattleSeen, 60> ai_battle_seen{};

// Per-building history. The active mission and landing observation belong
// to one decision, so neither can leak into the next unit's early exits.
using AiDefenseOperation = battle_journal::plan::DefenseOperation;
std::vector<std::pair<void *, AiDefenseOperation>> ai_battle_lines;

AiDefenseOperation &ai_battle_operation(void *building) {
  for (auto &[key, op] : ai_battle_lines)
    if (key == building) return op;
  return ai_battle_lines.emplace_back(building, AiDefenseOperation{}).second;
}

// 길목에 서지 않고 따로 움직일 수 있는 기병 수(자동·비지휘관·예비 아님).
int ai_battle_pack_size(const AiBattleMap &map, std::uint8_t side, const void *reserve, const void *second);

// 원본 이동 칸 표의 걸음값. 도달 검사 1E262B0 과 같은 판정을 한다.
// 이동 행동 객체(1487480 과 같은 사슬) +0x58 에 칸마다 6바이트: +2 막힘 표시(1·2), +4 걸음값(0·FFFF 는 못 감).
// 표가 없거나 다른 부대 것이면 -1, 못 가면 0, 가면 걸음값.
// 전장 뿌리(map.root)는 1487480 의 *plVar2 와 같다(+0x50 → +0x18 이 지형 표인 것으로 맞춰 봄).
struct AiBattleMoveTable {
  std::byte *entries = nullptr;
  int width = 0, height = 0, limit = 0;

  int reach(AiBattlePoint point) const {
    if (!entries)
      return -1;
    if (point.x < 0 || point.x >= width || point.y < 0 || point.y >= height)
      return 0;

    auto *entry = entries + (static_cast<std::size_t>(height) * point.x + point.y) * 6;
    const auto cost = native_field<std::uint16_t>(entry, 4);
    const auto flags = native_field<std::uint8_t>(entry, 2);

    return cost == 0 || cost == 0xFFFF || (flags & 3) || cost > limit ? 0 : cost;
  }
};

AiBattleMoveTable ai_battle_move_table(void *stage, void *unit) {
  auto *field = stage ? native_field<void *>(stage, 0x50) : nullptr;
  auto *control = field ? native_field<void *>(field, 0x108) : nullptr;
  auto *action = control ? native_field<std::byte *>(control, 0x58) : nullptr;
  if (!action)
    return {};

  auto *move = action + 0x20;
  if (!reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E25FE0)(move) ||
      native_field<void *>(move, 8) != unit || !native_field<std::uint8_t>(move, 0xA8))
    return {};

  const int limit = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E25D80)(move);
  const int width = native_field<int>(move, 0x60), height = native_field<int>(move, 0x64);
  if (width <= 0 || height <= 0 || std::int64_t(width) * height > 20000)
    return {};

  return {native_field<std::byte *>(move, 0x58), width, height, limit};
}

int ai_battle_native_reach(void *stage, void *unit, AiBattlePoint point) {
  return ai_battle_move_table(stage, unit).reach(point);
}

// 길목 배치는 하루 한 번 공유한다. 접전 중인 보병과 그 짝은 다음 날에도 같은 자리를 쓴다.
struct AiBattlePost {
  void *unit = nullptr, *model = nullptr, *guard = nullptr, *leader = nullptr;
  int day = -1, depth = -1, cell = -1, center = -1;
};

std::array<AiBattlePost, 60> ai_battle_posts{};
std::array<battle_journal::plan::PostProgress,60> ai_post_progress{};
std::array<battle_journal::plan::Reassignment,60> ai_reassignments{};
std::array<AiBattleRole, 60> ai_battle_roles{};
battle_journal::plan::ArrivalRoster ai_defense_roster{};
std::uint64_t ai_battle_role_session = 0;
void *ai_battle_role_root = nullptr;

bool ai_battle_support_allowed(const AiBattleUnit &unit, AiBattlePoint point) {
  auto &map = *ai_battle_map;
  if (unit.side != map.side)
    return true;
  if (!unit.automatic)
    return false;

  const auto &role = ai_battle_roles[unit.number - 1];
  const bool assigned = role.unit == unit.object && role.model == unit.model;
  const AiBattleRegion *guard = nullptr;

  for (std::size_t index = 0; index < map.region_count; ++index) {
    const auto &region = map.regions[index];
    if (region.side == unit.side &&
        ((assigned && role.guard == region.building) ||
         (unit.guarding && ai_battle_distance(unit.guard_position, region.center) == 0))) {
      guard = &region;
      break;
    }
  }

  // 「지킴」으로 묶인 부대만 거점 안 지원으로 묶는다. 나머지 자동 수비대는 두 번 이동 안에
  // 닿으면 함께 싸울 전력으로 센다. 자기 부대만 세면 수비대 전체가 한 부대씩 열세로 물러나
  // 집단 요격이 나오지 않았다(2026-12-01 시험: 남은 수비 10만, 8000 부대가 24000 부대를 홀로 견줌).
  const bool restricted = assigned && role.hold;
  if (!restricted)
    return true;
  if (!guard || ai_battle_distance(point, guard->center) > guard->core_radius + 1)
    return false;

  auto &route = map.held_routes[unit.number - 1];
  if (!route.ready)
    route = map.trace(unit, guard->center, guard->core_radius, true);
  return map.approach(route, point, true) <= guard->core_radius;
}

// 시험용 진단 기록. 같은 문장은 전투마다 한 번만, 전투당 400줄까지만 남긴다.
std::mutex ai_battle_diag_mutex;
std::unordered_map<std::wstring, bool> ai_battle_diag_seen;
std::uint64_t ai_battle_diag_session = ~0ull;

void ai_battle_diag(const std::wstring &text) {
  std::lock_guard lock(ai_battle_diag_mutex);
  if (ai_battle_diag_session != battle_session_id) {
    ai_battle_diag_seen.clear();
    ai_battle_diag_session = battle_session_id;
  }

  if (ai_battle_diag_seen.size() < 400 && ai_battle_diag_seen.emplace(text, true).second)
    log_trait(L"전장 진단: " + text);
}

bool ai_battle_is_cavalry(const AiBattleUnit &unit);
#include "battle_ai_observer.inl"

battle_journal::plan::ReliefBook ai_battle_relief_book;

battle_journal::plan::RaidPlan ai_raid_plan;
std::vector<char> ai_logged_fire;

bool ai_raid_member(const AiBattleUnit &u,int day) {
  return ai_raid_plan.day==day && ai_raid_plan.slot({u.number,u.object,u.model})>=0;
}

// PK changes a defender to mobile while it marches to our post.
// Count it only for the original post's guard and only at its actual cell.
bool ai_guard_duty(const AiBattleUnit &u,const AiBattleRegion &guard,int day) {
  if (u.side!=guard.side || !u.automatic || !u.soldiers || u.stuck() || ai_raid_member(u,day)) return false;

  const auto &r=ai_battle_roles[u.number-1];
  const bool live=r.unit==u.object && r.model==u.model;
  if (live && (r.target || r.chase || r.raid)) return false;
  if (u.guarding) return battle_journal::plan::same(u.guard_position,guard.center);

  return u.mobile && live && r.fronting && r.guard==guard.building;
}

void reset_ai_battle_runtime() {
  ai_raid_plan = {};
  ai_logged_fire.clear();
  ai_battle_relief_book = {};
  battle_journal::reset();
  ai_multi_hits.clear();
  ai_battle_roles = {};
  ai_defense_roster = {};
  ai_battle_posts = {};
  ai_post_progress = {};
  ai_reassignments = {};
  ai_battle_geometry = {};

  // 전투가 바뀌면 지난 전투의 길목 최고 전력·기병 목표·강둑 돌파도 버린다. 건물 포인터가 다시 쓰이면
  // 옛 내곽 깊이를 이어받았다.
  ai_battle_lines.clear();
  ai_battle_pack_target = nullptr;
  ai_battle_pack_turn = -1;
  ai_battle_seen = {};
  ai_battle_role_session = 0;
  ai_battle_role_root = nullptr;
}

AiBattleTiles ai_battle_tiles(void *terrain) {
  if (!terrain)
    return {};
  return {native_field<std::byte *>(terrain, 0x1A0), native_field<std::byte *>(terrain, 0x20),
          native_field<std::byte *>(terrain, 0x28), native_field<int>(terrain, 0x14),
          native_field<int>(terrain, 0x18), native_field<int>(terrain, 0x198)};
}

int ai_battle_terrain(const AiBattleMap &map, int cell);
bool ai_battle_water(int terrain);

// Build once per AI decision, after ai_read_battle_map has applied sight.
// Never cache model/entry pointers across units, sessions or roster changes.
void ai_battle_read_threats(AiBattleMap &map) {
  namespace plan = battle_journal::plan;
  auto &risk = map.threats;
  const auto &grid = map.geometry->source;
  if (!map.defender || !ai_battle_tactics_enabled.load(std::memory_order_relaxed) || grid.count <= 0 ||
      grid.count > 600 || grid.count != std::int64_t(grid.width) * grid.height)
    return;

  risk.width = grid.width;
  risk.height = grid.height;
  using Check = std::uint8_t (*)(void **, std::uint32_t, const std::uint32_t *);
  using Range = void *(*)(void **, void *, void *);
  using Area = std::uint8_t (*)(void **, void *, void *);
  using Recipient = std::uint8_t (*)(void *, void *, std::uint8_t, std::uint8_t);

  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &enemy = map.units[i];
    if (enemy.side == map.side || !enemy.model || !enemy.soldiers || enemy.stuck())
      continue;

    auto **list = reinterpret_cast<void **>(static_cast<std::byte *>(enemy.model) + 0x5D0);
    if (read_native<void *>(list).value_or(nullptr) != enemy.object)
      continue;

    const auto first = read_native<std::uintptr_t>(list + 1).value_or(0);
    const auto end = read_native<std::uintptr_t>(list + 2).value_or(0);
    const auto cap = read_native<std::uintptr_t>(list + 3).value_or(0);
    if (!first || end < first || end > cap || (end - first) % 0x28 || (end - first) / 0x28 > 151)
      continue;

    const int here = grid.find(enemy.position);
    if (here < 0) continue;

    std::vector<std::pair<AiBattlePoint, int>> origins;
    bool traced = false;

    for (unsigned j = 0; j < (end - first) / 0x28; ++j) {
      auto *entry = reinterpret_cast<std::byte *>(first + j * 0x28);
      auto *def = read_native<std::byte *>(entry).value_or(nullptr);
      const int rank = read_native<int>(entry + 8).value_or(0);
      if (!def || rank < 1 || rank > 3 || read_native<int>(entry + 0x10).value_or(0) <= 0)
        continue;

      const int id = read_native<std::uint8_t>(def + 8).value_or(0);
      if (!id || id > 150)
        continue;

      auto *primary = def + 0x16 + (rank - 1) * 0x22;
      const auto target = read_native<std::uint8_t>(primary + 2).value_or(0);
      const bool directed = target==1 || target==3;
      if (!directed && id!=35) continue;

      auto **args = reinterpret_cast<void **>(entry);
      const auto area = reinterpret_cast<Area>(native_ui_module + 0x1E120A0);
      const auto pattern = area(args, enemy.object, primary);
      auto *second = primary + 0xE;
      const auto second_target = native_field<std::uint8_t>(second, 2);
      const auto extra =
          static_cast<std::uint8_t>((second_target == 1 || second_target == 3) && native_field<std::uint16_t>(second, 0)
                                        ? area(args, enemy.object, second)
                                        : 0);
      const bool special = id==35 && (!directed || (pattern<=1 && extra<=1));
      const bool single=!special && pattern==1 && extra<=1;
      if (!special && !single && pattern<=1 && extra<=1) continue;

      // PK Check uses bit (reason - 1). Defer missing current target
      // and target-effect checks only. Uses, morale and status still apply.
      const std::uint32_t flags = (1u << 7) | (1u << 10) | (1u << 11);
      const auto check = reinterpret_cast<Check>(native_ui_module + 0x1E129C0);
      auto reason = check(list, j, &flags);
      const int required = read_native<std::uint8_t>(def + 0xE).value_or(0);
      const bool conditional = reason == 7 && plan::forecast_morale(enemy.morale, required);

      if (conditional) {
        // Ask PK again so an early morale failure cannot hide other restrictions.
        const std::uint32_t future = flags | (1u << 6);
        reason = check(list, j, &future);
      }

      if (special) {
        risk.special_seen |= 1ull << enemy.number;
        risk.special_ready |= !reason && !conditional;
        if (battle_journal::decision) battle_journal::record(L"special_watch",[&](auto &o){
          o << L" caster=" << +enemy.number << L" tactic=" << id << L" rank=" << rank
            << L" effect=" << native_field<std::uint16_t>(primary,0) << L" target_kind=" << +target
            << L" pattern=" << +pattern << L" extra=" << +extra << L" reason=" << +reason
            << L" ready=" << (!reason && !conditional);
        });
        continue;
      }

      if (reason) {
        if (battle_journal::decision)
          battle_journal::record(L"tactic_skip", [&](auto &o) {
            o << L" caster=" << +enemy.number << L" tactic=" << id << L" rank=" << rank << L" reason=" << +reason
              << L" morale=" << enemy.morale << L" required=" << required;
          });
        continue;
      }

      plan::TileMask aims{};
      reinterpret_cast<Range>(native_ui_module + 0x1E11A90)(args, &aims, enemy.object);
      if (!traced && enemy.movement > 0) {
        traced = true;
        const auto route = map.trace(enemy, enemy.position, enemy.movement, false, nullptr, true);
        const bool water = ai_battle_water(ai_battle_terrain(map, here));

        for (int k = 0; k < grid.count; ++k) {
          const int cost = route.value(k, false);
          if (k != here && cost > 0 && cost <= enemy.movement && !native_field<void *>(grid.tile(k), 0x18) &&
              ai_battle_water(ai_battle_terrain(map, k)) == water)
            origins.emplace_back(map.geometry->cells[k].point, cost);
        }
      }

      if (single) {
        plan::AimRings rings;
        int count=0;

        for (int k=0;k<grid.count;++k) if (aims.has(k)) {
          rings.include(enemy.position,map.geometry->cells[k].point);
          ++count;
        }

        if (!count) continue;

        risk.singles.push_back({aims,enemy.position,enemy.number,id,rank,grid.height,true,conditional});
        for (const auto &[from,cost]:origins) {
          plan::TileMask moved{};
          rings.each(from,grid.width,grid.height,[&](int k){ moved.words[k/64]|=1ull<<(k%64); });
          risk.singles.push_back({moved,from,enemy.number,id,rank,grid.height,false,conditional});
        }

        if (battle_journal::decision)
          battle_journal::record(L"single_range",[&](auto &o){
            o << L" caster=" << +enemy.number << L" tactic=" << id << L" rank=" << rank
              << L" aims=" << count << L" origins=" << origins.size() << L" conditional=" << conditional;
          });
        continue;
      }

      const auto start = risk.casts.size();
      const auto append = [&](AiBattlePoint from, int cost, int k) {
        const auto aim = map.geometry->cells[k].point;
        plan::Threat cast{{}, aim, enemy.number, id, rank, pattern, false, from, cost, conditional};
        AiBattlePoint size{};
        if (!tactic_mask(enemy.object, aim, pattern, cast.cells, size, &from) ||
            size.x != grid.width || size.y != grid.height)
          return;

        if (extra && extra != pattern) {
          plan::TileMask additional{};
          if (tactic_mask(enemy.object, aim, extra, additional, size, &from))
            cast.cells.merge(additional);
        }

        cast.building = target == 3 && reinterpret_cast<Recipient>(native_ui_module +
                                                                   0x1E11330)(enemy.object, grid.tile(k), 2, 0) != 0;
        risk.casts.push_back(cast);
      };

      plan::AimRings rings;
      for (int k = 0; k < grid.count; ++k) {
        if (!aims.has(k)) continue;
        rings.include(enemy.position, map.geometry->cells[k].point);
        append(enemy.position, 0, k);
      }

      const auto stationary = risk.casts.size() - start;
      for (const auto &[from, cost] : origins)
        rings.each(from, grid.width, grid.height, [&](int k) { append(from, cost, k); });
      if (battle_journal::decision)
        battle_journal::record(L"tactic_range", [&](auto &o) {
          o << L" caster=" << +enemy.number << L" tactic=" << id << L" rank=" << rank << L" pattern=" << +pattern
            << L" secondary=" << +extra << L" aims=" << stationary << L" origins=" << origins.size()
            << L" mobile_aims=" << (risk.casts.size() - start - stationary)
            << L" morale=" << enemy.morale << L" required=" << required << L" conditional=" << conditional;
        });
    }
  }

  risk.index_casts();
}

bool ai_read_battle_map(AiBattleMap &map, void *context, void *brain, void *actor) {
  auto *model = native_field<void *>(actor, 8);
  map.context = context;
  map.root = native_field<void *>(native_field<void *>(model, 0x10), 0);
  map.brain = brain;
  map.actor = actor;
  map.side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(actor);
  map.automatic = !reinterpret_cast<bool (*)(void *, bool, bool)>(native_ui_module + 0x1E435B0)(actor, true, false) &&
                  !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E41B10)(actor);
  map.defender = map.side == 1 && map.automatic;
  map.full_sight = map.defender && ai_battle_sight_enabled.load(std::memory_order_relaxed);

  auto *services = native_field<void *>(map.root, 0x50);
  auto *terrain_map = native_field<void *>(services, 0x18);
  const auto table = ai_battle_tiles(terrain_map);
  if (ai_battle_role_session != battle_session_id || ai_battle_role_root != map.root)
    reset_ai_battle_runtime();
  ai_battle_role_session = battle_session_id;
  ai_battle_role_root = map.root;

  if ((ai_battle_geometry.cells.empty() || ai_battle_geometry.source != table) &&
      !ai_battle_geometry.connect(table)) {
    ai_battle_diag(L"전장 원본 좌표 확인 실패, 원본 판단 유지");
    return false;
  }

  map.geometry = &ai_battle_geometry;
  auto *collection = native_field<void *>(services, 0x108);
  auto **begin = native_field<void **>(collection, 0x20);
  auto **end = native_field<void **>(collection, 0x28);
  const auto first = reinterpret_cast<std::uintptr_t>(begin), last = reinterpret_cast<std::uintptr_t>(end);
  auto **buildings = native_field<void **>(services, 0x40);
  auto **buildings_end = native_field<void **>(services, 0x48);
  const auto building_first = reinterpret_cast<std::uintptr_t>(buildings);
  const auto building_last = reinterpret_cast<std::uintptr_t>(buildings_end);

  if (last < first || (last - first) % sizeof(void *) || (last - first) / sizeof(void *) > map.units.size() ||
      building_last < building_first || (building_last - building_first) % sizeof(void *) ||
      (building_last - building_first) / sizeof(void *) > map.regions.size()) {
    ai_battle_diag(L"읽기 실패 부대 목록 " + std::to_wstring((last - first) / sizeof(void *)) + L"/" +
                   std::to_wstring(map.units.size()) + L" 건물 " +
                   std::to_wstring((building_last - building_first) / sizeof(void *)) + L"/" +
                   std::to_wstring(map.regions.size()));
    return false;
  }

  std::array<void *, 2> commanders{};
  for (unsigned side = 0; side < commanders.size(); ++side) {
    auto *side_state = native_field<void *>(map.root, (side + 2) * sizeof(void *));
    auto *army = side_state ? native_field<void *>(side_state, 0x20) : nullptr;
    commanders[side] = army ? native_field<void *>(army, 0xA8) : nullptr;
  }

  for (auto **entry = begin; entry != end; ++entry) {
    auto *unit = *entry;
    if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188 ||
        !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E3A770)(unit))
      continue;

    auto *unit_model = native_field<void *>(unit, 8);
    const auto soldiers = native_field<std::uint16_t>(unit_model, 0x38);
    if (!soldiers) {
      // 병사 0 으로 아직 목록에 남은 부대는 전멸이 확인된 것이다(이탈 기록에서 쓴다).
      const auto number = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(unit))[1])(unit);
      if (number >= 1 && number <= ai_battle_seen.size())
        ai_battle_seen[number - 1].wiped = true;
      continue;
    }

    const auto side = reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit);
    if (side > 1) {
      ai_battle_diag(L"읽기 실패 부대 편 " + std::to_wstring(side));
      return false;
    }

    if (side != map.side && !map.full_sight &&
        !reinterpret_cast<bool (*)(void *, std::uint8_t, bool)>(ai_battle_sight_hook.original)(unit, map.side, false))
      continue;

    auto &out = map.units[map.unit_count++];
    out.object = unit;
    out.model = unit_model;
    out.position = native_field<AiBattlePoint>(unit_model, 0x48);
    out.soldiers = soldiers;
    out.side = side;
    out.number = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(unit))[1])(unit);

    if (out.number < 1 || out.number > ai_battle_roles.size()) {
      ai_battle_diag(L"읽기 실패 부대 번호 " + std::to_wstring(out.number));
      return false;
    }

    out.commander = unit == commanders[side];
    out.automatic = !reinterpret_cast<bool (*)(void *, bool, bool)>(native_ui_module + 0x1E435B0)(unit, true, false) &&
                    !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E41B10)(unit);
    auto **brains = native_field<void **>(map.root, 0x68D8);
    if (brains && out.number <= native_field<std::uint32_t>(map.root, 0x68E0)) {
      auto *unit_brain = brains[out.number - 1];
      out.mobile = unit_brain && native_field<std::uint8_t>(unit_brain, 0x70) &&
                   native_field<std::uint8_t>(unit_brain, 0x60) == 1;
      if (unit_brain && native_field<std::uint8_t>(unit_brain, 0x70) &&
          native_field<std::uint8_t>(unit_brain, 0x60) == 3) {
        out.guarding = true;
        out.guard_position = native_field<AiBattlePoint>(unit_brain, 0x88);
      }
    }

    const auto morale = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E3A5D0)(unit);
    out.morale = morale;
    const auto vtable = *static_cast<void ***>(unit);
    const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(vtable[0xF8 / 8])(unit);
    auto *stats = reinterpret_cast<void *(*)(void *, std::uint8_t)>(vtable[0x98 / 8])(unit, variant);
    std::array<std::byte, 48> no_target{};
    const auto stat = reinterpret_cast<std::uint64_t (*)(void *, int, void *, char)>(native_ui_module + 0x1E3BC50);
    const auto attack = stat(stats, 7, no_target.data(), 1);
    const auto defense = stat(stats, 8, no_target.data(), 1);
    out.movement = std::max(1, static_cast<int>(stat(stats, 6, no_target.data(), 0)));

    // 병종은 효과 계산(battle_stat_services.inl)과 같은 경로로 읽는다.
    if (auto *troop = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x1E3A8E0)(
            unit, reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A650)(unit)))
      out.troop = native_field<std::uint8_t>(troop, 8);
    // 병종과 능력을 반영하는 원본 기초 공격·방어를 사용한다. 전법 피해 예측은 별도다.
    if (native_field<std::uintptr_t>(unit_model, 0x230) == native_ui_module + 0x2717EF8 &&
        native_field<int>(unit_model, 0x248) > 0) {
      out.status = native_field<int>(unit_model, 0x238);
      out.status_days = native_field<int>(unit_model, 0x248);
    }

    out.strength = static_cast<std::int64_t>(soldiers) * (50 + std::clamp(morale, 0, 255)) *
                   static_cast<std::int64_t>(attack + defense) / 20000;
  }

  for (auto **entry = buildings; entry != buildings_end; ++entry) {
    auto *building = *entry;
    if (!building ||
        (reinterpret_cast<bool (*)(void *)>((*static_cast<void ***>(building))[10])(building) &&
         !native_field<std::uint32_t>(building, 0x28)))
      continue;

    auto *record = native_field<void *>(building, 0x18);
    if (!record)
      continue;

    auto &region = map.regions[map.region_count++];
    region.building = building;
    region.center = native_field<AiBattlePoint>(building, 0x34);
    region.side = native_field<std::uint8_t>(building, 0x30);
    region.kind = native_field<std::uint8_t>(record, 0xC);
    region.core_radius = region.kind == 1 || region.kind == 4 ? 5 : 3;
    region.intercept_radius = region.kind == 1 || region.kind == 4 ? 12 : 7;
  }

  const bool ready = map.find(actor) && native_field<void *>(context, 0) == brain;
  if (!ready)
    ai_battle_diag(L"읽기 실패 판단 부대 없음 편 " + std::to_wstring(map.side) + L" 보이는 부대 " +
                   std::to_wstring(map.unit_count));
  else
    ai_battle_diag(L"읽기 성공 편 " + std::to_wstring(map.side) + L" 자동 " + std::to_wstring(map.automatic) +
                   L" 전체시야 " + std::to_wstring(map.full_sight) + L" 부대 " + std::to_wstring(map.unit_count) +
                   L" 건물 " + std::to_wstring(map.region_count));
  return ready;
}

std::uint64_t ai_battle_visible(void *unit, std::uint8_t side, bool removed) {
  const auto original = reinterpret_cast<decltype(&ai_battle_visible)>(ai_battle_sight_hook.original);
  const auto visible = original(unit, side, removed);
  if (static_cast<std::uint8_t>(visible) || !ai_battle_map || !ai_battle_map->full_sight || side != 1)
    return visible;

  // 현재 판단의 전장 목록에 있는 생존 부대만 대상으로 한다. 시야 비트맵은 바꾸지 않는다.
  return ai_battle_map->find(unit) ? 1 : visible;
}



// 전장 배치 덤프: 하루 한 번 건물·부대·통행 칸을 기록한다. tools/battle_layout.py 가 이 줄로 지도를 그린다.
// 화면 조작으로 부대를 보내기 전에 성·관문 위치와 거리를 확인하려고 만들었다(2026-12-01).
int ai_battle_layout_turn = -1;
const void *ai_battle_layout_root = nullptr;

// 학습용 전장 기록: scriptsattle_records\<날짜>.jsonl 에 하루 한 줄. 플레이어 부대(자동 0)의 진출까지
// 모든 부대 위치를 남긴다. 첫날 줄에는 지형 번호 격자(행마다 칸 지형 번호, 0 은 칸 없음)를 함께 싣는다.
int ai_battle_terrain(const AiBattleMap &map, int cell);
std::string ai_battle_battle_id;

void ai_battle_record_day(const AiBattleMap &map, int turn, bool first_day, int min_x, int max_x, int min_y,
    int max_y) {
  wchar_t executable[MAX_PATH];
  const auto length = GetModuleFileNameW(nullptr, executable, MAX_PATH);
  if (!length || length >= MAX_PATH)
    return;

  SYSTEMTIME now{};
  GetLocalTime(&now);
  if (first_day || ai_battle_battle_id.empty()) {
    char id[32];
    std::snprintf(id, sizeof(id), "%04u%02u%02u-%02u%02u%02u", now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
                  now.wSecond);
    ai_battle_battle_id = id;
  }

  const auto folder = std::filesystem::path(executable).parent_path() / L"scripts" / L"battle_records";
  std::error_code error;
  std::filesystem::create_directories(folder, error);
  wchar_t name[32];
  swprintf_s(name, L"%04u%02u%02u.jsonl", now.wYear, now.wMonth, now.wDay);

  std::string line = "{\"battle\":\"" + ai_battle_battle_id + "\",\"day\":" + std::to_string(turn) +
                     ",\"x\":[" + std::to_string(min_x) + "," + std::to_string(max_x) + "],\"y\":[" +
                     std::to_string(min_y) + "," + std::to_string(max_y) + "],\"buildings\":[";
  for (std::size_t i = 0; i < map.region_count; ++i) {
    const auto &region = map.regions[i];
    line += (i ? "," : "") + std::string("{\"kind\":") + std::to_string(region.kind) + ",\"side\":" +
            std::to_string(region.side) + ",\"x\":" + std::to_string(region.center.x) + ",\"y\":" +
            std::to_string(region.center.y) + "}";
  }

  line += "],\"units\":[";
  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &unit = map.units[i];
    line += (i ? "," : "") + std::string("{\"n\":") + std::to_string(unit.number) + ",\"side\":" +
            std::to_string(unit.side) + ",\"auto\":" + std::to_string(unit.automatic ? 1 : 0) + ",\"cmd\":" +
            std::to_string(unit.commander ? 1 : 0) + ",\"troop\":" + std::to_string(unit.troop) + ",\"soldiers\":" +
            std::to_string(unit.soldiers) + ",\"strength\":" + std::to_string(unit.strength) + ",\"x\":" +
            std::to_string(unit.position.x) + ",\"y\":" + std::to_string(unit.position.y) + ",\"terrain\":" +
            std::to_string(ai_battle_terrain(map, map.geometry->find(unit.position))) + ",\"status\":" +
            std::to_string(unit.status) + ",\"morale\":" + std::to_string(unit.morale) + ",\"days\":"
            + std::to_string(unit.status_days) + "}";
  }

  line += "]";
  if (first_day) {
    line += ",\"terrain\":[";
    for (int y = min_y; y <= max_y; ++y) {
      line += (y != min_y ? ",\"" : "\"");
      for (int x = min_x; x <= max_x; ++x) {
        const int kind = ai_battle_terrain(map, map.geometry->find({x, y}));
        line += static_cast<char>(kind < 10 ? '0' + kind : 'a' + kind - 10);
      }

      line += "\"";
    }

    line += "]";
  }

  line += "}\n";
  if (FILE *file = _wfsopen((folder / name).c_str(), L"ab", _SH_DENYWR)) {
    std::fwrite(line.data(), 1, line.size(), file);
    std::fclose(file);
  }
}

// 보이는 부대를 기록하고, 전에 보던 우리 편 부대(전체 시야면 양편)가 목록에서 빠지면 한 번 남긴다.
// 「전장 부대 이탈」 줄은 개발 모드와 관계없이 남긴다(전투마다 부대 수만큼이 상한).
void ai_battle_track_losses(const AiBattleMap &map) {
  const int turn = native_field<int>(map.root, 0x28);
  std::array<bool, 60> present{};

  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    auto &seen = ai_battle_seen[unit.number - 1];
    present[unit.number - 1] = true;
    seen.soldiers = unit.soldiers;
    seen.most = std::max(seen.most, unit.soldiers);
    seen.morale = unit.morale;
    seen.turn = turn;
    seen.position = unit.position;
    seen.side = unit.side;
    seen.gone = false;
    seen.wiped = false;
  }

  for (std::size_t index = 0; index < ai_battle_seen.size(); ++index) {
    auto &seen = ai_battle_seen[index];
    if (present[index] || seen.turn < 0 || seen.gone || (seen.side != map.side && !map.full_sight))
      continue;

    seen.gone = true;
    const bool by_tactic = tactic_wiped_session == battle_session_id && tactic_wiped_units[index];
    const bool wiped = seen.wiped || by_tactic;
    const bool after_duel = seen.dueled >= 0 && turn - seen.dueled <= 1;
    battle_journal::record(L"exit", [&](auto &o) {
      const auto cast = battle_journal::current().wiped[index + 1];
      o << L" previous=" << battle_journal::state.pending[index + 1].id
        << L" generation=" << battle_journal::current().generation[index + 1]
        << L" day=" << turn << L" unit=" << index + 1 << L" side=" << +seen.side << L" cast=" << cast
        << L" reason=" << (cast ? "tactic" : seen.wiped ? "zero" : after_duel ? "after_duel" : "unknown")
        << L" legacy_tactic=" << by_tactic << L" last_soldiers=" << seen.soldiers;
    });
    battle_journal::current().wiped[index + 1] = 0;
    battle_journal::current().forecasts[index + 1] = {};
    battle_journal::current().observed[index + 1] = {};
    battle_journal::current().accepted[index + 1] = {};
    battle_journal::state.moved[index + 1] = false;

    battle_journal::close_assignment(static_cast<int>(index+1),"exit");
    battle_journal::current().area[index + 1] = {};
    battle_journal::state.pending[index + 1] = {};
    log_trait(L"전장 부대 이탈 " + std::to_wstring(index + 1) + L" 편 " + std::to_wstring(seen.side) + L" " +
              std::to_wstring(turn) + L"일 "
              + (by_tactic ? L"전법에 전멸" : wiped ? L"전멸" : after_duel ? L"단기접전 뒤 사라짐"
                : L"사라짐(원인 미확인)") + L" 마지막 병사 " +
              std::to_wstring(seen.soldiers) + L"/" + std::to_wstring(seen.most) + L" 사기 " +
              std::to_wstring(seen.morale) + L" 위치 " + std::to_wstring(seen.position.x) + L"," +
              std::to_wstring(seen.position.y) + L" (" + std::to_wstring(seen.turn) + L"일에 마지막으로 봄)");
  }
}

void ai_battle_dump_layout(const AiBattleMap &map, const AiBattleUnit &actor) {
  const int turn = native_field<int>(map.root, 0x28);
  if (ai_battle_layout_root == map.root && ai_battle_layout_turn == turn)
    return;

  const bool first_day = ai_battle_layout_root != map.root;
  ai_battle_layout_root = map.root;
  ai_battle_layout_turn = turn;
  const auto &cells = map.geometry->cells;
  int min_x = INT32_MAX, max_x = INT32_MIN, min_y = INT32_MAX, max_y = INT32_MIN;

  for (const auto &cell : cells) {
    min_x = std::min(min_x, cell.point.x), max_x = std::max(max_x, cell.point.x);
    min_y = std::min(min_y, cell.point.y), max_y = std::max(max_y, cell.point.y);
  }

  const auto point = [](AiBattlePoint p) { return std::to_wstring(p.x) + L"," + std::to_wstring(p.y); };
  log_trait(L"전장 배치 시작 " + std::to_wstring(turn) + L"일 x " + std::to_wstring(min_x) + L".." +
            std::to_wstring(max_x) + L" y " + std::to_wstring(min_y) + L".." + std::to_wstring(max_y) + L" 판단 편 " +
            std::to_wstring(map.side) + L" 판단 부대 " + std::to_wstring(actor.number));

  for (std::size_t index = 0; index < map.region_count; ++index) {
    const auto &region = map.regions[index];
    log_trait(L"전장 배치 건물 " + std::to_wstring(index) + L" 종류 " + std::to_wstring(region.kind) + L" 편 " +
              std::to_wstring(region.side) + L" 위치 " + point(region.center) + L" 핵심 " +
              std::to_wstring(region.core_radius) + L" 요격 " + std::to_wstring(region.intercept_radius));
  }

  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    log_trait(L"전장 배치 부대 " + std::to_wstring(unit.number) + L" 편 " + std::to_wstring(unit.side) + L" 병종 " +
              std::to_wstring(unit.troop) + L" 병사 " + std::to_wstring(unit.soldiers) + L" 위치 " +
              point(unit.position) + L" 전력 " + std::to_wstring(unit.strength) + L" 이동 " +
              std::to_wstring(unit.movement) + L" 자동 " + std::to_wstring(unit.automatic) + L" 지휘관 " +
              std::to_wstring(unit.commander) + L" 상태 " + std::to_wstring(unit.status) + L"/"
              + std::to_wstring(unit.status_days) + L" 수비 " +
              (unit.guarding ? point(unit.guard_position) : std::wstring(L"-")));
  }

  // 통행: 판단 부대 기준 원본 통행 판정. '.' 지나감, '#' 못 지나감, ' ' 칸 없음.
  // 경로 계산(trace)과 같이 이동 비용 질의 범위 안에서 부른다.
  MoveCostQuery query{actor.object};
  struct Scope { MoveCostQuery *previous; ~Scope() { move_cost_query = previous; } }
    scope{std::exchange(move_cost_query, &query)};

  for (int y = min_y; y <= max_y; ++y) {
    std::wstring row;
    for (int x = min_x; x <= max_x; ++x) {
      const int at = map.geometry->find({x, y});
      if (at < 0) {
        row += L' ';
        continue;
      }

      auto *tile = map.geometry->source.tile(at);
      row += reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1D76440)(tile, actor.object) ? L'.' : L'#';
    }

    log_trait(L"전장 배치 지형 " + std::to_wstring(y) + L" " + row);
  }

  log_trait(L"전장 배치 끝 " + std::to_wstring(turn) + L"일");
  ai_battle_record_day(map, turn, first_day, min_x, max_x, min_y, max_y);
}

std::wstring ai_battle_xy(AiBattlePoint p) {
  return std::to_wstring(p.x) + L"," + std::to_wstring(p.y);
}

// 하루에 같은 부대가 여러 번 판단한다. 이동 추적은 개발 모드에서만, 중복 제거 없이 남긴다.
void ai_battle_trace(const AiBattleMap &map, const std::wstring &event) {
  const auto &unit = *map.find(map.actor);
  const auto &role = ai_battle_roles[unit.number - 1];
  const bool front = role.unit == unit.object && role.model == unit.model && role.fronting;
  log_trait(L"전장 이동 추적 #" + std::to_wstring(map.trace_id) + L" " +
            std::to_wstring(native_field<int>(map.root, 0x28)) + L"일 부대 " + std::to_wstring(unit.number) +
            L" 위치 " + ai_battle_xy(native_field<AiBattlePoint>(unit.model, 0x48)) +
            L" 전선 " + (front ? ai_battle_xy(role.front) : L"-") +
            L" 방침 " + std::to_wstring(native_field<std::uint8_t>(map.brain, 0x70)
                                        ? native_field<std::uint8_t>(map.brain, 0x60) : 0) +
            L" 원본목표 " + ai_battle_xy(native_field<AiBattlePoint>(map.brain, 0x88)) + L" " + event);
}

std::uint64_t ai_battle_move(void *mover, const AiBattlePoint *destination);
bool ai_battle_idle_spread(AiBattleMap &map, const AiBattleUnit &actor, int day, AiBattlePoint &out);
bool ai_battle_is_archer(const AiBattleUnit &unit);

// PK builds separate vectors for attacks from here and after a move
// (148A0F0). The rank callback runs for both. Never treat a damage
// estimate or an assumed bow range as authority to submit an attack.
int ai_battle_attack_list(const AiBattleMap &map, const void *enemy, int offset) {
  const auto *p = static_cast<const std::byte *>(map.brain) + offset;
  const auto begin = read_native<std::uintptr_t>(p).value_or(0);
  const auto end = read_native<std::uintptr_t>(p + 8).value_or(0);
  const auto cap = read_native<std::uintptr_t>(p + 16).value_or(0);
  if (!begin && !end && !cap) return 0;
  if (!begin || begin > end || end > cap || (end - begin) % 8 || end - begin > 60 * 8) return -1;

  for (auto at = begin; at < end; at += 8)
    if (read_native<void *>(reinterpret_cast<void *>(at)).value_or(nullptr) == enemy) return 1;
  return 0;
}

// Preserve the exact target a direct attack would select when moving to fire.
const AiBattleUnit *ai_direct_target(const AiBattleMap &map,const AiBattleUnit &self,int &moving) {
  const AiBattleUnit *target = nullptr;
  int priority = 0;

  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &unit = map.units[i];
    if (unit.side == self.side || !unit.object || !unit.model || !unit.soldiers || !unit.number ||
        unit.number > 60) continue;

    const int score = map.attack_priority[unit.number - 1];
    if (score <= 0) continue;

    if (ai_battle_attack_list(map, unit.object, 0x2A8) != 1) {
      moving += ai_battle_attack_list(map, unit.object, 0x2C0) == 1;
      continue;
    }

    if (!target || score > priority || (score == priority && unit.number < target->number)) {
      target = &unit;
      priority = score;
    }
  }

  return target;
}

bool ai_battle_attack_here(AiBattleMap &map, const AiBattleUnit &self, const wchar_t *why,
                           const AiBattleUnit *required = nullptr) {
  if ((!map.defender && !required) || map.attack_attempted || map.retry_move || self.stuck() ||
      !ai_battle_tactics_enabled.load(std::memory_order_relaxed)) return false;

  const int action = native_field<std::uint8_t>(map.brain, 0x4F0);
  if (action != 0 && action != 6) return false;

  int moving=0;
  const auto *target=required ? required : ai_direct_target(map,self,moving);
  if (required && (required->side == self.side || map.attack_priority[required->number - 1] <= 0 ||
                   ai_battle_attack_list(map, required->object, 0x2A8) != 1)) return false;

  const int priority=target ? map.attack_priority[target->number-1] : 0;
  bool accepted = false;
  if (target && native_field<void *>(map.brain, 8) == self.object &&
      native_field<void *>(target->object, 8) == target->model &&
      battle_journal::plan::same(native_field<AiBattlePoint>(target->model, 0x48), target->position)) {
    map.attack_attempted = true;
    // Exactly the unit attack plan used by 14900D0. PK validates the
    // acting unit, target and tactic, and sets action 2 on acceptance.
    auto *attack = static_cast<std::byte *>(map.brain) + 0x278;
    reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1489920)(attack, target->object);
    accepted = native_field<std::uint8_t>(map.brain, 0x4F0) == 2;
  }

  if (battle_journal::decision)
    battle_journal::record(L"attack_here", [&](auto &o) {
      o << L" unit=" << +self.number << L" reason=" << why << L" enemy=" << (target ? +target->number : 0)
        << L" priority=" << priority << L" move_only=" << moving << L" attempted=" << map.attack_attempted
        << L" accepted=" << accepted;
    });
  return accepted;
}

bool ai_battle_is_infantry(const AiBattleUnit &unit);
bool ai_battle_cell_burning(const AiBattleMap &map, int cell);

bool ai_has_direct(const AiBattleMap &map, const AiBattleUnit &self) {
  for (std::size_t n=0; n<map.unit_count; ++n) {
    const auto &e = map.units[n];
    if (e.side != self.side && e.soldiers && e.object && e.number && e.number <= map.attack_priority.size() &&
        map.attack_priority[e.number-1] > 0 && ai_battle_attack_list(map,e.object,0x2A8) == 1) return true;
  }

  return false;
}

bool ai_direct_before_march(const AiBattleMap &map, const AiBattleUnit &self) {
  const auto &r = ai_battle_roles[self.number-1];
  if (r.unit != self.object || r.model != self.model || (!r.fronting && !r.hold && !r.target) ||
      r.raid || r.chase || map.relief_cell >= 0 || map.attack_attempted ||
      map.retry_move || self.stuck()) return false;

  const int start = map.geometry->find(self.position);
  return start >= 0 && !ai_battle_cell_burning(map,start) && ai_has_direct(map,self);
}

bool ai_arrived_for_attack(const AiBattleMap &map, const AiBattleUnit &self, int day) {
  const auto &r = ai_battle_roles[self.number-1];
  if (r.unit != self.object || r.model != self.model || r.pursuit_day != day || !r.pursuit_target ||
      r.hold || r.raid || !battle_journal::plan::same(self.position,r.approved_to))
    return false;

  const int start = map.geometry->find(self.position);
  if (start < 0 || ai_battle_cell_burning(map,start)) return false;

  const auto *target = map.find(r.pursuit_target);
  return target && target->model == r.pursuit_model && target->side != self.side && target->soldiers &&
         (ai_battle_distance(self.position,target->position) == 1 ||
          ((ai_battle_is_archer(self) || (self.troop>=13 && self.troop<=16)) &&
           ai_battle_attack_list(map,target->object,0x2A8) == 1));
}

bool ai_ship_counter(const AiBattleUnit &u);
bool ai_can_pursue(AiBattleMap &map,const AiBattleUnit &actor,int day);
bool ai_can_reposition_archer(AiBattleMap &map,const AiBattleUnit &actor,int day);
void ai_sync_relief(const AiBattleMap &map,int day);

std::uint64_t ai_battle_think(void *brain) {
  const auto original = reinterpret_cast<decltype(&ai_battle_think)>(ai_battle_think_hook.original);
  if (!ai_battle_sight_enabled.load(std::memory_order_relaxed) &&
      !ai_battle_tactics_enabled.load(std::memory_order_relaxed) &&
      std::ranges::none_of(ai_battle_roles, [](const auto &role) { return role.target != nullptr; })) {
    ai_battle_diag(L"판단 훅 불림, 시야·전술 항목 모두 꺼짐");
    return original(brain);
  }

  AiBattleMap map{};
  if (!ai_read_battle_map(map, native_field<void *>(brain, 0), brain, native_field<void *>(brain, 8))) {
    battle_journal::record(L"skip", [](auto &o) { o << L" reason=map_unavailable"; });
    return original(brain);
  }

  struct Scope {
    AiBattleMap *previous;
    ~Scope() { ai_battle_map = previous; }
  } scope{std::exchange(ai_battle_map, &map)};

  const auto *actor = map.find(map.actor);
  // 전투 식별자를 매 판단마다 지금 보이는 부대에 다시 대조한다. 지난 차례의 좌표를 따라가지 않는다.
  if (map.automatic && !actor->stuck() && battle_objectives_enabled() && !battle_objectives.empty()) {
    const auto identity = [](const AiBattleUnit &u) -> std::uint64_t {
      const auto it = battle_unit_ids.find(u.object);
      return it != battle_unit_ids.end() && it->second.first == u.model ? it->second.second : 0;
    };

    const auto own = identity(*actor);
    for (const auto &goal : battle_objectives) {
      if (goal.actor != own) continue;
      for (std::size_t i = 0; i < map.unit_count; ++i) {
        const auto &unit = map.units[i];
        if (&unit == actor || !unit.soldiers || identity(unit) != goal.target) continue;
        if (unit.side == actor->side && unit.morale > 35 &&
            unit.soldiers * 10ull > 4ull * reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A860)(
              unit.object))
          continue;
        if (!unit.number || unit.number > map.attack_priority.size()) continue;

        map.objective = &unit;
        break;
      }

      if (map.objective) break;
    }
  }

  battle_journal::Observation observation(map,*actor,native_field<int>(map.root, 0x28));
  if (map.defender) {
    const int today=native_field<int>(map.root,0x28);
    ai_defense_roster.begin(today,map.full_sight);

    for (std::size_t i=0;i<map.unit_count;++i) {
      const auto &u=map.units[i];
      if (u.side==map.side) ai_defense_roster.observe({u.number,u.object,u.model},u.soldiers);
    }

    ai_defense_roster.day=today;
  }

  if (map.defender && battle_journal::enabled() && map.geometry && map.geometry->source.count>0 &&
      map.geometry->source.count<=600 && map.geometry->cells.size()==std::size_t(map.geometry->source.count)) {
    const auto &cells=map.geometry->cells;
    if (ai_logged_fire.size()!=cells.size()) ai_logged_fire.assign(cells.size(),0);

    for (int i=0;i<map.geometry->source.count;++i) {
      const bool active=ai_battle_cell_burning(map,i);
      if (map.fire_grid<0) break;
      if (active==bool(ai_logged_fire[i])) continue;

      ai_logged_fire[i]=active;
      battle_journal::record(L"fire_tile",[&](auto &o){
        o << L" day=" << native_field<int>(map.root,0x28) << L" cell=" << cells[i].point.x << L',' << cells[i].point.y
          << L" terrain=" << ai_battle_terrain(map,i) << L" active=" << active;
      });
    }
  }

  ai_battle_read_threats(map);
  ai_battle_track_losses(map);

  // Before the original brain can select a role, attack or movement.
  if (auto *obs = battle_journal::Observation::active) obs->begin_turn();
  static const bool trace = [] {
    wchar_t module[MAX_PATH]{};
    const auto size = GetModuleFileNameW(nullptr, module, MAX_PATH);
    return size && size < MAX_PATH &&
           GetFileAttributesW((std::filesystem::path(module).parent_path() / L"scripts" / L"developer_mode").c_str())
               != INVALID_FILE_ATTRIBUTES;
  }();
  if (map.defender) {
    static std::atomic<std::uint64_t> sequence{};
    if (trace) {
      map.trace_id = ++sequence;
      ai_battle_trace(map, L"판단 시작");
    }
  }

  // 배치 덤프와 학습용 기록 파일은 개발 모드에서만 남긴다. 일반 사용자 폴더에 날마다 상한 없이 쌓였다.
  if (trace && map.defender && actor)
    ai_battle_dump_layout(map, *actor);
  if (map.defender) {
    // 기병 추격 결과: 판단 함수는 명령만 내리고 이동·공격은 그 뒤에 일어난다.
    // 그래서 추격을 고른 다음 날 첫 판단에서 목표 병력과 붙어 있는지를 견준다.
    auto &role = ai_battle_roles[actor->number - 1];
    const int turn = native_field<int>(map.root, 0x28);
    // 추격 목표는 공격 순위 보강에도 쓰이므로 그 날이 끝날 때까지 남겨 둔다.
    if (role.chase && role.unit == actor->object && turn != role.chase_turn) {
      const auto *target = map.find(role.chase);
      bool adjacent = false;
      if (const int at = map.geometry->find(actor->position); target && at >= 0)
        for (const int next : map.geometry->cells[at].neighbors)
          adjacent = adjacent || (next >= 0 && next == map.geometry->find(target->position));
      if (battle_journal::decision)
        battle_journal::record(L"chase_result", [&](auto &o) {
          o << L" enemy=" << role.chase_number << L" old_day=" << role.chase_turn
            << L" before=" << role.chase_soldiers << L" after=";
          if (target) o << target->soldiers;
          else o << L"unknown";
          o << L" adjacent=" << adjacent;
        });
      log_trait(L"전장 기병 추격 결과 부대 " + std::to_wstring(actor->number) + L" 목표 " +
                std::to_wstring(role.chase_number) + L" 목표 병력 " + std::to_wstring(role.chase_soldiers) + L"→" +
                (target ? std::to_wstring(target->soldiers) : std::wstring(L"없음")) + L" 위치 " +
                std::to_wstring(role.chase_from.x) + L"," + std::to_wstring(role.chase_from.y) + L"→" +
                std::to_wstring(actor->position.x) + L"," + std::to_wstring(actor->position.y) + L" 붙음 " +
                (adjacent ? L"예" : L"아니오") + L" " + std::to_wstring(role.chase_turn) + L"일→" +
                std::to_wstring(turn) + L"일");
      role.chase = nullptr;
    }
  }

  const bool plan_relief = map.defender && ai_battle_tactics_enabled.load(std::memory_order_relaxed);
  if (plan_relief) ai_sync_relief(map,native_field<int>(map.root,0x28));
  else if (map.defender) ai_battle_relief_book = {};
  auto result = original(brain);
  // 대기만 선택한 부대도 원작의 공격 후보와 이번 차례 이동표로 한 번 더 판단한다.
  if (map.objective && !map.move_requested && !map.attack_attempted && !map.objective_attempted &&
      native_field<std::uint8_t>(brain, 0x4F0) == 6 &&
      !ai_battle_cell_burning(map, map.geometry->find(actor->position))) {
    if (ai_battle_attack_here(map, *actor, L"memory_wait", map.objective))
      result = 2;
    else if (!map.attack_attempted) {
      map.objective_wait = true;
      const auto sent = ai_battle_move(static_cast<std::byte *>(brain) + 0xB8, &actor->position);
      map.objective_wait = false;
      if (native_field<std::uint8_t>(brain, 0x4F0) == 2) result = 2;
      else if (static_cast<std::uint8_t>(sent) && native_field<std::uint8_t>(brain, 0x4F0) == 1) result = 1;
    }
  }

  // PK can skip its movement callback for a waiting unit. Try one
  // evacuation before a direct attack or ordinary regroup. Never replace
  // an accepted attack or a move already submitted to the game.
  if (map.automatic && !map.fire_attempted && !map.move_requested && !map.attack_attempted &&
      native_field<std::uint8_t>(brain,0x4F0) == 6 && !actor->stuck() &&
      ai_battle_tactics_enabled.load(std::memory_order_relaxed) &&
      ai_battle_cell_burning(map,map.geometry->find(actor->position))) {
    const auto sent = ai_battle_move(static_cast<std::byte *>(brain)+0xB8,&actor->position);
    if (static_cast<std::uint8_t>(sent) && native_field<std::uint8_t>(brain,0x4F0) == 1) result = 1;
  }

  if (map.defender && native_field<std::uint8_t>(brain, 0x4F0) == 6 &&
      ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
    const bool arrived = ai_arrived_for_attack(map,*actor,native_field<int>(map.root,0x28));
    const bool local_attack = map.relief_depth > 0 && map.relief_cell >= 0 && ai_has_direct(map,*actor);
    if ((map.blocked_for_safety || arrived || local_attack || ai_direct_before_march(map,*actor)) &&
        ai_battle_attack_here(map,*actor,map.blocked_for_safety ? L"blocked_wait" :
                              arrived ? L"pursuit_wait" : L"direct_wait")) {
      if (local_attack) {
        map.relief_cell = -1;
        map.relief_reason = L"direct_attack";
      }

      result = 2;
    }
  }

  if (!map.attack_attempted && map.defender &&
      native_field<std::uint8_t>(brain, 0x4F0) == 6 &&
      ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
    auto &role = ai_battle_roles[actor->number - 1];
    const int day = native_field<int>(map.root, 0x28);
    const auto action = native_field<std::uint8_t>(brain, 0x4F0);
    const bool fresh = role.day == day && role.priority_day != day &&
                       ai_battle_distance(role.day_position, actor->position) == 0;
    AiBattlePoint spread_to{};
    const bool guarding = role.hold && role.guard && !role.fronting && role.guard_attempt != day;
    const bool rescue = map.relief_cell >= 0 && !map.move_requested && fresh;
    const bool shoot = !rescue && fresh && !map.move_requested && role.fronting && !role.target &&
                       ai_battle_is_archer(*actor) && ai_can_reposition_archer(map,*actor,day);
    const bool delayed=ai_defense_roster.delayed({actor->number,actor->object,actor->model},day);
    const bool protect=actor->commander && !actor->stuck() && role.approved_day!=day &&
        ai_defense_roster.vulnerable({actor->number,actor->object,actor->model},actor->soldiers) &&
        !ai_has_direct(map,*actor) && !map.fire_attempted;
    const bool idle_contact = action==6 && (role.fronting || role.target) &&
                              (ai_battle_is_infantry(*actor) || ai_ship_counter(*actor));
    const bool retry = !rescue && role.unit == actor->object && role.model == actor->model &&
                       (protect || idle_contact || (!role.target && (role.fronting || guarding)) ||
                         (delayed && role.target)) &&
                       ai_battle_retry_move(action,
                         protect || delayed || shoot || map.joining || guarding || !map.threats.casts.empty() ||
                                            idle_contact,
                                            fresh, map.move_requested);
    const bool pursue = retry && idle_contact &&
                        ai_can_pursue(map,*actor,day);
    const bool spread = retry && (!role.target || delayed) && !protect && !shoot && !pursue &&
        ai_battle_idle_spread(map, *actor, day, spread_to);

    if (rescue || (retry && (protect || (role.fronting && map.joining) || spread || pursue || shoot))) {
      // 원본이 이동 검사를 생략했을 때만 같은 이동 확정 함수를 쓴다.
      // 성공한 경우 AutoCommand에 돌려주는 행동도 실제 이동 계획과 일치시킨다.
      if (battle_journal::decision)
        battle_journal::record(L"retry", [&](auto &o) { o << L" previous_action=" << +action; });
      map.retry_move = true;
      role.priority_day = day;
      map.dispersing = spread;

      const auto *to =
          rescue ? &map.geometry->cells[map.relief_cell].point : protect ? &actor->position : spread ? &spread_to :
                       (pursue && role.target) ? &role.destination : &role.front;
      const auto accepted = ai_battle_move(static_cast<std::byte *>(brain) + 0xB8, to);
      map.dispersing = false;
      map.retry_move = false;
      if (static_cast<std::uint8_t>(accepted) && native_field<std::uint8_t>(brain, 0x4F0) == 1)
        result = 1;
      if (map.trace_id)
        ai_battle_trace(map, L"재배치 우선 판단 기존 행동 " + std::to_wstring(action) +
                        L" 이동 승인 " + std::to_wstring(static_cast<std::uint8_t>(accepted)));
    }
  }

  if (map.defender && ai_battle_tactics_enabled.load(std::memory_order_relaxed) && battle_journal::decision)
    battle_journal::record(L"relief_check",[&](auto &o) {
      o << L" unit=" << +actor->number << L" reason=" << map.relief_reason << L" cell=" << map.relief_cell
        << L" inner=" << (map.relief_depth > 0);
    });
  if (map.defender && ai_battle_is_infantry(*actor)) {
    auto &r = ai_battle_roles[actor->number-1];
    const int action = native_field<std::uint8_t>(brain,0x4F0);
    if (r.unit == actor->object && r.model == actor->model) {
      if (action == 2) {
        r.pursuit_blocked_day = -1;
        r.blocked_enemy = r.blocked_model = nullptr;
      } else if (map.blocked_strike && (action == 1 || action == 6)) {
        r.pursuit_blocked_day = native_field<int>(map.root,0x28);
        r.blocked_enemy = map.blocked_strike->object;
        r.blocked_model = map.blocked_strike->model;
        if (map.infantry_flank && action == 1 && r.approved_day == r.pursuit_blocked_day)
          r.flank_day = r.approved_day;
      }
    }
  }

  if (map.defender && ai_battle_is_archer(*actor)) {
    auto &r = ai_battle_roles[actor->number-1];
    const int day = native_field<int>(map.root,0x28);
    if (r.unit == actor->object && r.model == actor->model) {
      if (native_field<std::uint8_t>(brain,0x4F0) != 6 || !battle_journal::plan::same(actor->position,r.day_position))
        r.stalled_day = -1;
      else if (map.no_firing_position && r.approved_day != day && r.stalled_day != day) {
        r.stalled_day = day;
        r.stalled_at = actor->position;
        battle_journal::record(L"ranged_wait",[&](auto &o){
          o << L" unit=" << +actor->number << L" day=" << day << L" safety=" << map.blocked_for_safety;
        });
      }
    }
  }

  if (battle_journal::decision)
    battle_journal::record(L"action", [&](auto &o) {
      o << L" action=" << +native_field<std::uint8_t>(brain, 0x4F0) << L" joining=" << map.joining
        << L" move_requested=" << map.move_requested << L" selected_action=" << result;
    });
  if (map.trace_id)
    ai_battle_trace(map, L"판단 끝 행동 " + std::to_wstring(native_field<std::uint8_t>(brain, 0x4F0)));
  if (map.defender) {
    auto &role = ai_battle_roles[actor->number - 1];
    if (role.unit == actor->object && role.model == actor->model && role.target &&
        native_field<std::uint8_t>(brain, 0x4F0) == 6) {
      role.failed_turn = native_field<int>(map.root, 0x28);
      role.failed_target = role.target;
      role.failed_position = role.destination;
      if (battle_journal::decision)
        battle_journal::record(L"failed_target", [&](auto &o) {
          const auto *target = map.find(role.target);
          o << L" until=" << role.failed_turn + 2 << L" cell=" << role.failed_position.x << L','
              << role.failed_position.y;
          if (target) o << L" enemy=" << +target->number << L" enemy_pos=" << target->position.x << L','
              << target->position.y;
        });
    }
  }

  if (plan_relief) {
    ai_battle_relief_book.acted[actor->number] = {actor->number,actor->object,actor->model};
    auto &job = ai_battle_relief_book.jobs[actor->number];
    if (!job.accepted) job = {};
  }

  if (battle_journal::decision && map.defender) {
    auto &h = battle_journal::current();
    h.previous_casts = std::move(map.threats.casts);
    h.previous_singles = std::move(map.threats.singles);
    h.special_seen = map.threats.special_seen;
    h.previous_decision = battle_journal::decision;
    h.previous_day = native_field<int>(map.root, 0x28);
    h.previous_root = map.root;
    h.previous_casters = {};
    h.previous_models = {};

    for (std::size_t i = 0; i < map.unit_count; ++i) {
      const auto &unit = map.units[i];
      if (unit.side != map.side && unit.number && unit.number <= 60) {
        h.previous_casters[unit.number] = unit.object;
        h.previous_models[unit.number] = unit.model;
      }
    }
  }

  return result;
}

// 병과: 0 기타(배), 1 보병, 2 기병, 3 궁. 17~20 은 hid.dll 병종(근위병·친위대·금위궁·호표기),
// 전투 AI와 기법 보너스 모두 외형이 아닌 바탕 병종의 병과를 따른다.
int ai_battle_branch(std::uint8_t troop) {
  static constexpr std::uint8_t extra[]{1, 2, 3, 2};
  if (troop >= 17 && troop <= 20)
    return extra[troop - 17];

  if (troop >= 21 && troop <= 29) {
    const auto &types = soldier_catalog();
    const auto index = static_cast<std::size_t>(troop - 21);
    if (index >= types.size())
      return 0;

    troop = types[index].base;
  }

  return troop >= 1 && troop <= 12 ? (troop - 1) / 4 + 1 : 0;
}

bool ai_battle_is_infantry(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 1; }
bool ai_battle_is_cavalry(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 2; }
bool ai_battle_is_archer(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 3; }

// 길목 차단: 적 부대마다 거점까지의 걸음 지도(guard_routes)를 거꾸로 따라 내려와 「깊이」 칸에서 만나는
// 지점을 그 적의 진입 길목으로 본다. 2걸음 안의 진입점은 한 길목으로 묶고 적 전력이 큰 길목부터 쓴다.
// 기병·지휘관·예비를 뺀 수비대를 보병+궁(없으면 보보·궁궁) 두 부대 짝으로 묶어 길목마다 한 짝씩 둔다.
// 짝의 앞 부대는 길목 칸, 뒷 부대는 궁이면 거점 쪽 한 걸음 뒤, 아니면 같은 깊이 옆 칸에 선다.
// breach: 전선 깊이보다 성에 더 들어온 적(우회해 성벽에 붙은 적)이 만든 길목. 먼저 채운다.
struct AiBattleChoke { int cell; std::int64_t weight; bool crossing = false; bool breach = false; std::vector<int> enemies{}; };

// 칸 지형 번호: 칸 객체 +0x10 → +8. 번호 뜻은 아래 상수 주석(11 강·12 호수·16 도하구). docs/Lua_API.md 표와 번호가 다르다.
int ai_battle_terrain(const AiBattleMap &map, int cell) {
  if (cell < 0 || cell >= map.geometry->source.count)
    return 0;
  auto *terrain = native_field<void *>(map.geometry->source.tile(cell), 0x10);
  return terrain ? native_field<std::uint8_t>(terrain, 8) : 0;
}

// 지형 번호(통합치트 이름표, RES_PK\res_0000.bin 50맵과 대조): 11 강, 12 호수, 16 도하구.
// 호수는 15·39·40번 맵에 있다.
constexpr int kAiBattleWaterTerrain = 11;
constexpr int kAiBattleLakeTerrain = 12;
constexpr int kAiBattleCrossingTerrain = 16;

bool ai_battle_water(int terrain) { return terrain == kAiBattleWaterTerrain || terrain == kAiBattleLakeTerrain; }

bool ai_battle_crosses_bank(const AiBattleMap &map, int from, int to) {
  const int here = ai_battle_terrain(map, from), there = ai_battle_terrain(map, to);
  return ai_battle_water(here) != ai_battle_water(there) && here != kAiBattleCrossingTerrain &&
         there != kAiBattleCrossingTerrain;
}

// 원작 이동 규칙대로 센 걸음 지도: 물(강·호수)과 땅 사이는 도하구(16)를 거쳐야만 넘어간다.
// 거점 판정(성까지 누가 더 가까운가)에 쓴다. 통과 못 하는 지형은 따지지 않고 칸 수만 센다.
std::vector<int> ai_battle_crossing_steps(const AiBattleMap &map, int origin) {
  const auto &cells = map.geometry->cells;
  std::vector<int> steps(cells.size(), INT32_MAX);
  if (origin < 0)
    return steps;

  std::vector<int> queue{origin};
  steps[origin] = 0;

  for (std::size_t head = 0; head < queue.size(); ++head) {
    const int cell = queue[head];
    for (const int next : cells[cell].neighbors) {
      if (next < 0 || steps[next] != INT32_MAX)
        continue;
      if (ai_battle_crosses_bank(map, cell, next))
        continue;

      steps[next] = steps[cell] + 1;
      queue.push_back(next);
    }
  }

  return steps;
}

// 고립 강둑에 남기로 한 부대(전투마다 비움).
void *ai_battle_stranded_root = nullptr;
std::vector<void *> ai_battle_stranded_units;

// 강 지도의 길목: 배는 도하구(16)로만 뭍에 오른다(원작 이동 규칙). 지킬 곳에서 물을 밟지 않고 닿는
// 도하구 가운데 적 배가 물길로 닿는 것을 가까운 순서로 돌려준다. 강둑에 늘어서 봐야 배는 오르지 못하고
// 화전만 맞는다(이슈 28, 12-10 시험). 없으면 빈 목록이고, 그때는 땅 길목 규칙을 쓴다.
std::vector<AiBattleChoke> ai_battle_crossings(const AiBattleMap &map, std::uint8_t own_side,
                                               const AiBattleRegion &guard, bool &landed) {
  std::vector<AiBattleChoke> found;
  landed = false;
  const auto &cells = map.geometry->cells;
  const int start = map.geometry->find(guard.center);
  if (start < 0)
    return found;

  std::vector<int> enemy_at(cells.size(), 0);
  bool afloat = false;

  for (std::size_t i = 0; i < map.unit_count; ++i)
    if (const int at = map.geometry->find(map.units[i].position); map.units[i].side != own_side && at >= 0) {
      enemy_at[at] = static_cast<int>(i) + 1;
      afloat |= ai_battle_water(ai_battle_terrain(map, at)) || ai_battle_terrain(map, at) == kAiBattleCrossingTerrain;
    }

  if (!afloat)
    return found;

  std::vector<char> land(cells.size(), 0);
  std::vector<int> queue{start};
  land[start] = 1;

  for (std::size_t head = 0; head < queue.size(); ++head) {
    const int cell = queue[head];
    if (enemy_at[cell]) {
      landed = true;
      found.clear();
      return found;
    }

    if (ai_battle_terrain(map, cell) == kAiBattleCrossingTerrain) {
      if (map.guard_routes.value(cell, true) != INT32_MAX)
        found.push_back({cell, 0, true});
      continue;
    }

    for (const int next : cells[cell].neighbors)
      if (next >= 0 && !land[next] && !ai_battle_water(ai_battle_terrain(map, next))) {
        land[next] = 1;
        queue.push_back(next);
      }
  }

  // 도하구에서 물길(강·호수·도하구)로 가장 가까운 적 배까지의 걸음.
  std::erase_if(found, [&](AiBattleChoke &crossing) {
    std::vector<int> steps(cells.size(), -1);
    std::vector<int> water{crossing.cell};
    steps[crossing.cell] = 0;

    for (std::size_t head = 0; head < water.size(); ++head) {
      const int cell = water[head];
      if (enemy_at[cell]) {
        crossing.weight = 1000000 - steps[cell];
        return false;
      }

      for (const int next : cells[cell].neighbors)
        if (next >= 0 && steps[next] < 0 &&
            (ai_battle_water(ai_battle_terrain(map, next)) ||
              ai_battle_terrain(map, next) == kAiBattleCrossingTerrain)) {
          steps[next] = steps[cell] + 1;
          water.push_back(next);
        }
    }

    return true;
  });
  std::ranges::sort(found, [](const AiBattleChoke &a, const AiBattleChoke &b) { return a.weight > b.weight; });
  return found;
}

int ai_battle_front_depth(const AiBattleRegion &guard) {
  const auto &op=ai_battle_operation(guard.building);
  return op.inner() ? op.live.line.inner_depth
                              : std::max(guard.core_radius + 1, guard.intercept_radius - 2);
}

bool ai_battle_within(const AiBattleMap &map, int origin, int other, int radius) {
  if (origin < 0 || other < 0 || static_cast<std::size_t>(origin) >= map.geometry->cells.size())
    return false;

  const auto &cells = map.geometry->cells;
  std::vector<int> ring{origin}, seen{origin};

  for (int step = 0; step < radius; ++step) {
    std::vector<int> outer;
    for (const int cell : ring)
      for (const int next : cells[cell].neighbors)
        if (next >= 0 && std::ranges::find(seen, next) == seen.end()) {
          if (next == other)
            return true;
          seen.push_back(next);
          outer.push_back(next);
        }

    ring = std::move(outer);
  }

  return origin == other;
}

bool ai_battle_post_matches(const AiBattlePost &post, const AiBattleUnit &unit, const AiBattleRegion &guard) {
  return post.unit == unit.object && post.model == unit.model && post.guard == guard.building &&
         post.depth == ai_battle_front_depth(guard) && post.cell >= 0 && post.center >= 0 &&
         static_cast<std::size_t>(post.cell) < ai_battle_geometry.cells.size() &&
         static_cast<std::size_t>(post.center) < ai_battle_geometry.cells.size();
}

bool ai_battle_engaged(const AiBattleMap &map, const AiBattleUnit &unit, const AiBattleRegion &guard) {
  const auto &post = ai_battle_posts[unit.number - 1];
  const int day = native_field<int>(map.root, 0x28);
  if (!ai_battle_post_matches(post, unit, guard) || !ai_battle_keep_post(post.day, day, true))
    return false;

  const auto *lead = map.find(post.leader);
  if (!lead || !lead->automatic || lead->side != unit.side || !ai_battle_is_infantry(*lead))
    return false;

  const auto &anchor = ai_battle_posts[lead->number - 1];
  if (!ai_battle_post_matches(anchor, *lead, guard) || anchor.leader != lead->object ||
      !ai_battle_keep_post(anchor.day, day, true) || anchor.center != post.center ||
      map.geometry->find(lead->position) != anchor.cell)
    return false;

  for (std::size_t i = 0; i < map.unit_count; ++i)
    if (map.units[i].side != unit.side &&
        ai_battle_within(map, anchor.cell, map.geometry->find(map.units[i].position), 3))
      return true;
  return false;
}

// 적 진입 길목 목록(적 전력 큰 순). 칸 번호는 guard_routes 의 「깊이」 칸이다.
std::vector<AiBattleChoke> ai_battle_chokes(const AiBattleMap &map, std::uint8_t own_side,
                                            const AiBattleRegion &guard) {
  const auto &routes = map.guard_routes;
  const auto steps_of = [&](int cell) { return routes.value(cell, true); };
  const int depth = ai_battle_front_depth(guard);
  const auto &cells = map.geometry->cells;

  const auto within_steps = [&](int origin, int other, int radius) {
    return ai_battle_within(map, origin, other, radius);
  };

  std::vector<AiBattleChoke> chokes;
  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &enemy = map.units[index];
    if (enemy.side == own_side)
      continue;

    int cell = map.geometry->find(enemy.position);
    if (cell < 0)
      continue;

    // 적 칸 자체가 걸음 지도 밖(점유 칸)이면 가장 얕은 이웃에서 시작한다.
    if (steps_of(cell) == INT32_MAX)
      for (const int next : cells[cell].neighbors)
        if (next >= 0 && steps_of(next) < steps_of(cell))
          cell = next;
    if (steps_of(cell) == INT32_MAX)
      continue;

    // 전선 깊이 안쪽(성벽 쪽)까지 들어온 적을 예전엔 버렸다. 그래서 동쪽 평야로 돌아 성벽을 친 적을 막을
    // 길목이 생기지 않았다(12-11 시험: 적 3·4번이 성 동쪽 11,14·10,13, 우리 열네 부대는 모두 서쪽 길).
    const bool breach = steps_of(cell) < depth;
    while (steps_of(cell) > depth) {
      int best = -1;
      for (const int next : cells[cell].neighbors)
        if (next >= 0 && steps_of(next) == steps_of(cell) - 1 &&
            (best < 0 || ai_battle_distance(cells[next].point, guard.center) <
                           ai_battle_distance(cells[best].point, guard.center)))
          best = next;
      if (best < 0)
        break;

      cell = best;
    }

    if (steps_of(cell) > depth)
      continue;

    // 길목을 합치는 거리. 얕은 전선(내곽·외곽 거점)은 둘레가 짧아 2걸음으로 합치면 양쪽에서 돌아오는 적이
    // 한 길목으로 묶여 대열이 한쪽에 몰렸다(12-11 시험: 우회 기동 두 부대). 그때는 1걸음 안만 합친다.
    const int merge = ai_battle_operation(guard.building).inner() || depth <= 3 ? 1 : 2;
    auto it = std::ranges::find_if(chokes, [&](const AiBattleChoke &choke) {
      return within_steps(choke.cell, cell, merge);
    });
    if (it == chokes.end())
      chokes.push_back({cell, enemy.strength, false, breach, {enemy.number}});
    else {
      it->weight += enemy.strength;
      it->breach = it->breach || breach;
      it->enemies.push_back(enemy.number);
    }
  }

  std::ranges::sort(chokes, [](const AiBattleChoke &a, const AiBattleChoke &b) {
    return a.breach != b.breach ? a.breach : a.weight > b.weight;
  });
  return chokes;
}

// 불 붙은 칸: 원본 칸 객체 +0x38(시험 도구 prepare-treatment.js 로 확인). 우리 칸 표(지형 +0x1A0)의 객체가
// 부대가 가리키는 칸 객체(모델 +0x40)와 같은지 처음 한 번 맞춰 보고, 다르면 불을 읽지 않는다.
bool ai_battle_cell_burning(const AiBattleMap &map, int cell) {
  if (cell < 0 || !map.geometry || cell >= map.geometry->source.count)
    return false;

  // The native tile bit is live. Only cache the identity check for
  // this map snapshot, never the presence of flames or a ship status.
  if (!map.fire_grid) {
    map.fire_grid = -1;
    for (std::size_t i = 0; i < map.unit_count; ++i) {
      const int at = map.geometry->find(map.units[i].position);
      if (at >= 0 && map.units[i].model &&
          native_field<std::byte *>(map.units[i].model,0x40) == map.geometry->source.tile(at)) {
        map.fire_grid = 1;
        break;
      }
    }

    static std::atomic_int reported{};
    if (reported.exchange(map.fire_grid,std::memory_order_relaxed) != map.fire_grid)
      log_trait(map.fire_grid > 0 ? L"전장 불 칸: 칸 표 확인" : L"전장 불 칸: 칸 표가 부대 칸과 달라 불을 읽지 않음");
  }

  if (map.fire_grid < 0 || map.geometry->source.tile(cell)[0x38] == std::byte{}) return false;

  // Rivers and lakes carry burning units, not a burning destination.
  return !ai_battle_water(ai_battle_terrain(map,cell));
}

// 전선 칸에서 이 걸음 수 안으로 나가 바로 칠 수 있는 원본 이동은 목줄에 걸지 않는다.
// Same variant and range query as PK 148A0F0. This only predicts a
// firing position. PK rebuilds the direct vector after moving.
int ai_battle_current_range(void *unit) {
  const auto vtable = *static_cast<void ***>(unit);
  const auto variant = reinterpret_cast<std::uint8_t (*)(void *)>(vtable[0xF8 / 8])(unit);
  return reinterpret_cast<int (*)(void *,std::uint8_t)>(native_ui_module + 0x1E25D00)(unit,variant);
}

constexpr int ai_battle_front_strike_reach = 3;
// 범위 전법 사용자에게서 이 칸 수 안이면 범위에 들 수 있다고 본다(12-13 기록에서 관측 사거리 3).
constexpr int ai_battle_area_threat_reach = 3;

// Share refusals only within this battle day. A later move must still
// recreate a legal multi-hit by the same caster before this affects it.
struct AiBattleAvoided {
  std::uint64_t session{};
  void *root{}, *object{}, *model{};
  int day{};
  battle_journal::plan::AvoidedAim threat{};
};

std::array<AiBattleAvoided, 60> ai_battle_avoided{};

void ai_battle_remember_avoid(const AiBattleMap &map, const AiBattleUnit &actor, int day,
                              AiBattlePoint cell, const battle_journal::plan::HitGroup &hit) {
  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &caster = map.units[i];
    if (caster.number == hit.caster && caster.side != actor.side) {
      ai_battle_avoided[actor.number - 1] = {
        battle_session_id, map.root, caster.object, caster.model, day,
                                          {cell, hit.aim, hit.caster, hit.tactic}
      };

      return;
    }
  }
}

// The live movement gate also works with developer logging disabled.
battle_journal::plan::Board ai_battle_spacing_board(const AiBattleMap &map, const AiBattleUnit &self, int day) {
  namespace plan = battle_journal::plan;
  plan::Board board;
  board.actor = self.number;
  board.budget = self.movement;

  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &u = map.units[i];
    auto &item = board.units[board.count++];
    item.id = u.number;
    item.at = u.position;
    item.soldiers = u.soldiers;
    item.power = u.strength;
    item.available = !u.stuck() && u.soldiers > 0;
    item.ally = u.side == self.side;
    if (item.ally && u.commander) board.commander = u.number;
    if (item.ally && u.number != self.number &&
        ai_multi_hits.paired(battle_session_id,map.root,day,{self.number,self.object,self.model},
          {u.number,u.object,u.model}))
      board.recent_partners |= 1ull << (u.number-1);

    if (!item.ally) {
      for (const auto &old : ai_battle_avoided)
        if (old.session == battle_session_id && old.root == map.root && old.day == day &&
            old.threat.caster == u.number && old.object == u.object && old.model == u.model)
          board.avoided.push_back(old.threat);
      item.area = tactic_area_session == battle_session_id && u.number >= 1 &&
                  u.number <= tactic_area_casters.size() && tactic_area_casters[u.number-1];
      continue;
    }

    const auto &post = ai_battle_posts[u.number-1];
    const auto &role = ai_battle_roles[u.number-1];
    AiBattlePoint assigned{-1,-1};
    if (post.unit == u.object && post.model == u.model && post.day == day && u.automatic && !u.stuck() &&
        post.cell >= 0 && static_cast<std::size_t>(post.cell) < map.geometry->cells.size())
      assigned = map.geometry->cells[post.cell].point;

    const bool valid = role.unit == u.object && role.model == u.model;
    const bool pending = valid && role.approved_day == day && plan::same(role.approved_from,u.position);
    const bool moved = valid && role.day == day && !plan::same(role.day_position,u.position);
    item.reserved = plan::projected_cell(u.position,assigned,pending ? role.approved_to : AiBattlePoint{-1,-1},moved);
    if (!pending && !moved && assigned.x>=0 && !plan::same(assigned,u.position))
      board.tentative |= 1ull << (u.number-1);
  }

  return board;
}

// Resolve one guard action without changing the unit's native role.
// A guard may spread or cover only while staying in its own core.
int ai_guard_choice(AiBattleMap &map, const AiBattleUnit &self, int day, int requested, bool blocked) {
  namespace plan = battle_journal::plan;
  auto &role = ai_battle_roles[self.number - 1];
  const auto &geo = *map.geometry;
  const int start = geo.find(self.position);
  if (!role.hold || !role.guard || role.fronting || role.target || role.chase || role.raid ||
      role.unit != self.object || role.model != self.model || role.day != day || role.guard_attempt == day ||
      !plan::same(role.day_position, self.position) || !self.automatic || self.stuck() ||
      start < 0 || !map.guard_routes.ready || ai_battle_cell_burning(map, start))
    return -1;

  const AiBattleRegion *region = nullptr;
  for (std::size_t i = 0; i < map.region_count; ++i)
    if (map.regions[i].building == role.guard && map.regions[i].side == self.side) region = &map.regions[i];
  const int depth = map.approach(map.guard_routes, self.position, true);
  if (!region || depth > region->core_radius) return -1; // never interrupt a return

  const auto board = ai_battle_spacing_board(map, self, day);
  for (int i = 0; i < board.count; ++i)
    if (!board.units[i].ally && plan::distance(board.units[i].at, self.position) <= 1)
      return -1; // preserve the native disengage/attack choice
  const auto here = plan::guard_score(board, map.threats, self.position, start, depth, 0);
  const bool moving = !blocked && requested >= 0 && requested != start;
  const auto proposed = moving ? plan::guard_score(board, map.threats, geo.cells[requested].point, requested,
                                                    map.approach(map.guard_routes, geo.cells[requested].point, true), 0)
                               : here;
  const bool spread = !map.threats.casts.empty() && (proposed.danger.shared() || proposed.crowded());
  if (!spread && (moving || !role.can_cover)) return -1;

  const auto table = ai_battle_move_table(map.root, self.object);
  if (!table.entries || table.width != geo.source.width || table.height != geo.source.height) return -1;

  const auto water = [&](int i) { return ai_battle_water(ai_battle_terrain(map, i)); };
  // Only assist a threatened ally we can reach and defend now. Reserve
  // units and commanders continue to protect the garrison.
  std::array<plan::GuardNeed, 60> needs{};
  int need_count = 0;
  if (!moving && role.can_cover && !self.commander) {
    for (int i = 0; i < board.count; ++i) {
      const auto &u = map.units[i];
      const auto need = plan::guard_need(board, board.units[i]);
      if (!need.sufficient(self.strength) || plan::distance(u.position, self.position) <= 1 ||
          map.approach(map.guard_routes, u.position, true) > region->core_radius) continue;

      bool assigned = false;
      for (std::size_t k = 0; k < map.unit_count; ++k) {
        const auto &other = map.units[k];
        const auto &r = ai_battle_roles[other.number - 1];
        if (other.side == self.side && other.soldiers && r.unit == other.object && r.model == other.model &&
            r.guard == role.guard && r.hold && r.cover_day == day && r.covered == u.object &&
            r.covered_model == u.model) assigned = true;
      }

      if (!assigned) needs[need_count++] = need;
    }
  }

  if (!spread && !need_count) return -1;

  auto best = here;
  int legal = 0;

  for (int i = 0; i < static_cast<int>(geo.cells.size()); ++i) {
    if (i == start || i == requested || (role.rejected_day == day && role.rejected_post == i)) continue;

    const auto cell = geo.cells[i].point;
    const int cost = table.reach(cell);
    if (cost <= 0 || (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] &&
                       map.front_owner[i] != self.number) || native_field<void *>(geo.source.tile(i), 0x18) ||
        ai_battle_cell_burning(map, i) || ai_battle_terrain(map, i) == kAiBattleCrossingTerrain ||
        water(i) != water(start)) continue;

    const int d = map.approach(map.guard_routes, cell, true);
    if (d > region->core_radius || plan::crowd_at(board, cell).conflict) continue;

    ++legal;
    auto option = plan::guard_score(board, map.threats, cell, i, d, cost);
    plan::GuardNeed target{};
    bool contact = false;

    for (int k = 0; k < board.count; ++k) {
      const auto &enemy = board.units[k];
      if (enemy.ally || !enemy.soldiers) continue;

      const int gap = plan::distance(cell, enemy.at);
      contact |= gap == 1;
      if (!need_count || gap > (ai_battle_is_archer(self) ? 2 : 1)) continue;

      const int at = geo.find(enemy.at);
      if (at < 0 || (!ai_battle_is_archer(self) && water(at) != water(i))) continue;

      for (int n = 0; n < need_count; ++n) {
        const auto &need = needs[n];
        for (int a = 0; a < board.count; ++a) {
          const auto &u = board.units[a];
          if (u.id == need.ally && plan::distance(u.at, cell) == 1 && plan::distance(u.at, enemy.at) == 1 &&
              need.precedes(target)) target = need;
        }
      }
    }

    option.cover = target.ally;
    if ((contact && !option.cover) || (!spread && !option.cover) ||
        !plan::guard_improves(option, here) || (moving && option.safety() >= proposed.safety())) continue;

    if (option.order() < best.order()) best = option;
  }

  const bool veto = moving && (proposed.danger.key() > here.danger.key() ||
                                (proposed.crowded() && proposed.safety() > here.safety()));
  const int choice = best.cell != start ? best.cell : veto ? start : -1;
  if (battle_journal::decision)
    battle_journal::record(L"guard_choice", [&](auto &o) {
      o << L" unit=" << +self.number << L" day=" << day << L" requested=" << requested << L" blocked=" << blocked
        << L" legal=" << legal << L" choice=" << choice << L" cover=" << best.cover << L" cost=" << best.cost
        << L" depth=" << best.depth << L" core=" << region->core_radius << L" support=" << best.nearby
        << L" own=" << best.own << L" enemy=" << best.enemy << L" hold_hits=" << here.danger.hits()
        << L" requested_hits=" << proposed.danger.hits() << L" after_hits=" << best.danger.hits()
        << L" cluster=" << proposed.cluster << L" after_cluster=" << best.cluster;
    });
  role.covered = role.covered_model = nullptr;
  role.cover_day = -1;

  if (best.cover)
    for (std::size_t i = 0; i < map.unit_count; ++i)
      if (map.units[i].number == best.cover) {
        role.covered = map.units[i].object;
        role.covered_model = map.units[i].model;
      }

  return choice;
}

// A ranked move-and-attack is a different action from occupying a post.
// Only allow one native move. Compare attack cells before non-attacking
// spread cells, irrespective of an exceptional opponent's power score.
bool ai_defense_step(const AiBattleMap &map,const AiBattleUnit &actor,AiBattlePoint at) {
  if (!map.defense_core || battle_journal::plan::same(at,actor.position)) return true;
  return battle_journal::plan::defense_step(map.defense_core,
      map.approach(map.guard_routes,actor.position,true),map.approach(map.guard_routes,at,true));
}

struct AiStrikeStep {
  int cell = -1, enemy = 0;
  const AiBattleUnit *target = nullptr;
  bool approach = false;
  battle_journal::plan::StrikeChoice choice = battle_journal::plan::StrikeChoice::normal;
  bool escape=false;
};

// A defender may not get another turn before a predicted cast. A direct
// attack is displaced only by a safe shot at the very same live enemy.
AiStrikeStep ai_fire_and_spread(const AiBattleMap &map,const AiBattleUnit &self,int day) {
  namespace plan=battle_journal::plan;
  const auto &role=ai_battle_roles[self.number-1];
  if (!map.automatic || self.commander || self.stuck() || !role.fronting || role.target ||
      role.hold || role.raid || role.chase || role.day!=day || role.approved_day==day ||
      role.pursuit_day==day || !plan::same(self.position,role.day_position) ||
      role.unit!=self.object || role.model!=self.model || map.relief_cell>=0 ||
      map.threats.casts.empty() || native_field<void*>(map.brain,8)!=self.object) return {};

  int moving=0;
  const auto *enemy=ai_direct_target(map,self,moving);
  if (!enemy || ai_battle_attack_list(map,enemy->object,0x2C0)!=1 ||
      native_field<void*>(enemy->object,8)!=enemy->model ||
      !plan::same(native_field<AiBattlePoint>(enemy->model,0x48),enemy->position)) return {};

  const auto &geo=*map.geometry;
  const int start=geo.find(self.position);
  const auto table=ai_battle_move_table(map.root,self.object);
  if (start<0 || geo.find(enemy->position)<0 || !table.entries ||
      table.width!=geo.source.width || table.height!=geo.source.height) return {};

  auto board=ai_battle_spacing_board(map,self,day);
  board.keep_confirmed_positions();
  const auto hold=map.threats.evaluate_at(board,self.position);
  if (hold.now.count<2) return {};

  const int terrain=ai_battle_terrain(map,start);
  const int range=ai_battle_current_range(self.object);
  if (terrain<0 || terrain==kAiBattleCrossingTerrain || range<1 ||
      range>std::max(table.width,table.height) || plan::distance(self.position,enemy->position)>range)
    return {};

  const auto pressure=plan::commander_risk(board,self.position,self.strength);
  const auto singles=map.threats.single_pressure(self.position);
  int best=-1,checked=0;
  std::tuple<int,int,int,int,int,int> score{};

  for (int i=0;i<static_cast<int>(geo.cells.size());++i) {
    const auto at=geo.cells[i].point;
    const int gap=plan::distance(at,enemy->position);
    if (gap<1 || gap>range || i==start || (role.rejected_day==day && role.rejected_post==i) ||
        !ai_defense_step(map,self,at) || ai_battle_relief_book.reserved(i,self.number) ||
        (i<static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i]!=self.number)) continue;

    const int cost=table.reach(at);
    if (cost<=0 || native_field<void*>(geo.source.tile(i),0x18) || ai_battle_cell_burning(map,i)) continue;

    const int ground=ai_battle_terrain(map,i);
    if (ground<0 || ground==kAiBattleCrossingTerrain || ai_battle_water(ground)!=ai_battle_water(terrain)) continue;

    ++checked;
    const auto crowd=plan::crowd_at(board,at);
    if (crowd.conflict || crowd.now.neighbors>1 || crowd.next.neighbors>1 ||
        map.threats.evaluate_at(board,at).shared() || map.threats.single_pressure(at)>singles ||
        plan::commander_risk(board,at,self.strength)>pressure) continue;
    if (ai_battle_is_archer(self) && plan::distance(self.position,enemy->position)>1 && gap==1) continue;

    const auto candidate=std::tuple{crowd.now.neighbors,crowd.next.neighbors,
        plan::distance(at,role.front),-gap,cost,i};
    if (best<0 || candidate<score) {
      score=candidate;
      best=i;
    }
  }

  if (battle_journal::decision)
    battle_journal::record(L"split_strike",[&](auto &o) {
      o << L" day=" << day << L" unit=" << +self.number << L" enemy=" << +enemy->number << L" hits=" << hold.now.count
        << L" ready=" << hold.observed_ready << L" checked=" << checked << L" cell=" << best;
      if (best>=0) o << L" to=" << geo.cells[best].point.x << L',' << geo.cells[best].point.y;
    });
  return best<0 ? AiStrikeStep{} : AiStrikeStep{best,enemy->number,enemy,false};
}

bool ai_ship_counter(const AiBattleUnit &u) {
  const auto &role=ai_battle_roles[u.number-1];
  return u.troop>=13 && u.troop<=16 && (role.target || role.fronting);
}

AiStrikeStep ai_contact_step(AiBattleMap &map, const AiBattleUnit &self, int day,
                                AiBattlePoint request, bool probe = false) {
  namespace plan = battle_journal::plan;
  const auto &role = ai_battle_roles[self.number-1];
  const auto &geo = *map.geometry;
  const int start = geo.find(self.position), post = geo.find(role.front);
  const bool ship=ai_ship_counter(self);

  if ((!ship && !ai_battle_is_infantry(self)) || self.commander || self.stuck() ||
      map.move_requested || map.dispersing || map.relief_cell >= 0 ||
      role.unit != self.object || role.model != self.model || role.hold || role.raid || role.chase ||
      (!role.fronting && !role.target) || (role.fronting && post < 0) || role.day != day ||
      role.approved_day == day || role.pursuit_day == day || !plan::same(role.day_position,self.position) ||
      start < 0 || ai_battle_cell_burning(map,start) || map.attack_attempted ||
      native_field<void *>(map.brain,8) != self.object) return {};

  const int action = native_field<std::uint8_t>(map.brain,0x4F0);
  if (action != 0 && action != 6) return {};

  const auto table = ai_battle_move_table(map.root,self.object);
  if (!table.entries || table.width != geo.source.width || table.height != geo.source.height) return {};

  const auto land = [&](int i) {
    const int t = ai_battle_terrain(map,i);
    return t >= 0 && !ai_battle_water(t) && t != kAiBattleCrossingTerrain;
  };

  if (ship ? !ai_battle_water(ai_battle_terrain(map,start)) : !land(start)) return {};

  const auto board = ai_battle_spacing_board(map,self,day);
  const auto hold = map.threats.evaluate_at(board,self.position);
  AiStrikeStep best;
  std::tuple<decltype(plan::strike_risk(hold,0)),int,int,int,int,int> key{};
  const auto standing = plan::crowd_at(board,self.position);
  const auto confirmed=map.threats.evaluate_at(board,self.position,true);
  const int home_depth=map.approach(map.guard_routes,self.position,true);
  const int radius=ship ? ai_battle_current_range(self.object) : 1;
  if (radius<1 || radius>std::max(table.width,table.height)) return {};

  const auto open = [&](int i,int landing=-1,bool sideways=false) {
    return i >= 0 && i != start && !(role.rejected_day == day && role.rejected_post == i) &&
           table.reach(geo.cells[i].point) > 0 && !ai_battle_cell_burning(map,i) &&
           (ship ? (ai_battle_water(ai_battle_terrain(map,i)) ||
                    (land(i) && i==landing)) : land(i)) &&
           (sideways || ai_defense_step(map,self,geo.cells[i].point)) &&
           !(i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != self.number) &&
           !ai_battle_relief_book.reserved(i,self.number) && !native_field<void *>(geo.source.tile(i),0x18);
  };

  int checked = 0, rejected = 0, blocked_score = 0;
  bool alternate=false,best_shared=false;
  int alternatives=0,late=0,reviewed=0;
  const int original=role.target ? geo.find(role.destination) : -1;
  const AiBattleUnit *blocked = nullptr;

  for (std::size_t n=0; n<map.unit_count; ++n) {
    const auto &e = map.units[n];
    if (e.side == self.side || !e.object || !e.soldiers || !e.number || e.number > map.attack_priority.size()) continue;

    const int priority = map.attack_priority[e.number-1];
    if (priority <= 0) continue;

    // Never abandon a confirmed direct option for a hypothetical one.
    if (ai_battle_attack_list(map,e.object,0x2A8) != 0) return {};

    const bool backup=role.target && role.target!=e.object;
    const int approved=map.counter_cell_plus_one[e.number-1]-1;
    if (ai_battle_attack_list(map,e.object,0x2C0) != 1 ||
        native_field<void *>(e.object,8) != e.model || !e.model ||
        !plan::same(native_field<AiBattlePoint>(e.model,0x48),e.position)) continue;

    const int target = geo.find(e.position);
    if (target<0) continue;

    const bool requested=plan::distance(request,e.position)<=radius && !map.retry_move;
    if (backup) ++alternatives;
    ++reviewed;
    const bool newly_ranked=approved<0 && (backup || !role.target);
    if (newly_ranked) ++late;

    int reachable=0,guard_rejected=0,closed=0,exposed=0,legal=0;
    const int landing=backup ? approved : role.target ? original : -1;

    const auto inspect=[&](int i) {
      if (i<0 || i==start) return;

      const auto at=geo.cells[i].point;
      const int gap=plan::distance(at,e.position);
      if (gap<1 || gap>radius) return;

      const int cost=table.reach(at);
      if (cost<=0) return;

      ++reachable;
      const bool sideways=!ai_defense_step(map,self,at);
      if (sideways && !plan::escape_contact(map.defense_core,home_depth,
          map.approach(map.guard_routes,at,true),role.escape_day,day,confirmed.now.count>=2)) {
        ++guard_rejected;
        return;
      }

      // The native list does not grant permission to land on an arbitrary
      // shore. An unplanned naval counter must stay on water.
      if (!open(i,landing,sideways) || (ship && !ai_battle_water(ai_battle_terrain(map,i)) && gap!=1)) {
        ++closed;
        return;
      }

      const auto nearby=plan::crowd_at(board,at);
      if (nearby.conflict) {
        ++closed;
        return;
      }

      if (role.fronting && !requested && plan::distance(at,role.front)>ai_battle_front_strike_reach &&
          plan::distance(at,role.front)>=plan::distance(self.position,role.front) &&
          !confirmed.shared()) {
            ++guard_rejected;
            return;
          }

      ++checked;
      const auto risk=map.threats.evaluate_at(board,at);
      const auto actual=board.tentative ? map.threats.evaluate_at(board,at,true) : risk;
      auto choice=plan::ranked_strike(map.threats,board,at,hold,risk,false,nearby.now.neighbors);

      // Re-check late candidates against real positions and accepted moves.
      // Unapproved posts may neither mask a shared hit nor veto a clean one.
      if (!actual.shared() && risk.shared()) choice=plan::StrikeChoice::projected_only;
      if (((ship || backup || sideways) && actual.shared()) ||
          choice==plan::StrikeChoice::reject || (map.threats.casts.empty() &&
          plan::crowd_block(nearby,standing,ai_battle_area_threat_reach)!=plan::CrowdBlock::none)) {
        if (!ship && !backup && priority>blocked_score) {
          blocked=&e;
          blocked_score=priority;
        }

        ++rejected;
        ++exposed;
        return;
      }

      ++legal;
      const auto candidate=std::tuple{plan::strike_risk(actual,nearby.now.neighbors),-priority,
                                      int(!plan::same(at,request)),cost,int(e.number),i};
      const bool shared=actual.shared();
      if (!best.target || std::tie(shared,sideways,backup,choice,candidate)<
          std::tie(best_shared,best.escape,alternate,best.choice,key)) {
        best_shared=shared;
        alternate=backup;
        key=candidate;
        best={i,e.number,&e,false,choice,sideways};
      }
    };

    if (radius==1) {
      for (const int i:geo.cells[target].neighbors) inspect(i);
    } else {
      for (int i=0;i<static_cast<int>(geo.cells.size());++i) inspect(i);
    }

    if (!probe && battle_journal::decision)
      battle_journal::record(L"counter_scan",[&](auto &o) {
        o << L" unit=" << +self.number << L" enemy=" << +e.number << L" late=" << newly_ranked
          << L" range=" << radius << L" reachable=" << reachable << L" guard=" << guard_rejected
          << L" closed=" << closed << L" exposed=" << exposed << L" legal=" << legal;
      });
  }

  // A blocked attack is still a useful objective. Stage one hex
  // behind contact. If the same opponent blocked us yesterday at
  // range two, allow one lateral flank, never a daily oscillation.
  bool repeated = false, flank = false;
  if (!ship && !best.target && blocked && !map.dispersing) {
    map.blocked_strike = blocked;
    const int gap = plan::distance(self.position,blocked->position);
    repeated = role.pursuit_blocked_day >= 0 && role.pursuit_blocked_day == day-1 &&
               role.blocked_enemy == blocked->object && role.blocked_model == blocked->model;
    const bool lateral = repeated && gap == 2 && role.flank_day != day-1;
    std::tuple<int,int,int,int,int> approach_key{};

    if (gap > 2 || lateral) {
      for (int i=0; i<static_cast<int>(geo.cells.size()); ++i) {
        const auto at = geo.cells[i].point;
        const int left = plan::distance(at,blocked->position);
        if (left < 2 || left > 3 || (left >= gap && !lateral) ||
            (lateral && (left != 2 || plan::distance(at,self.position) > 2)) || !open(i)) continue;

        const auto nearby = plan::crowd_at(board,at);
        if (nearby.conflict || nearby.now.neighbors > standing.now.neighbors ||
            plan::crowd_block(nearby,standing,ai_battle_area_threat_reach) != plan::CrowdBlock::none ||
            map.threats.evaluate_at(board,at).shared()) continue;

        bool contact = false;
        for (std::size_t k=0; k<map.unit_count; ++k) {
          const auto &other = map.units[k];
          if (other.side != self.side && other.soldiers && plan::distance(at,other.position) <= 1) {
            contact = true;
            break;
          }
        }

        if (contact) continue;

        const auto candidate = std::tuple{left,nearby.now.neighbors,table.reach(at),
                                          role.fronting ? plan::distance(at,role.front) : 0,i};
        if (!best.target || candidate < approach_key) {
          approach_key = candidate;
          best = {i,blocked->number,blocked,true};
          flank = lateral;
        }
      }
    }
  }

  if (!probe && reviewed && battle_journal::decision) {
    const auto *old=map.find(role.target);
    battle_journal::record(L"counter_review",[&](auto &o) {
      o << L" unit=" << +self.number << L" primary=" << (old ? +old->number : 0)
        << L" reviewed=" << reviewed << L" late=" << late << L" escape=" << best.escape
        << L" candidates=" << alternatives << L" switched=" << (alternate && !best.approach)
        << L" enemy=" << best.enemy << L" ship=" << ship << L" cell=" << best.cell;
    });
  }

  if (!probe) map.infantry_flank = flank;
  if ((!probe || !best.target) && checked && battle_journal::decision)
    battle_journal::record(ship ? L"ship_counter" : L"infantry_pursuit",[&](auto &o){
      o << L" unit=" << +self.number << L" enemy=" << best.enemy << L" cell=" << best.cell
        << L" request=" << request.x << L',' << request.y << L" retry=" << map.retry_move
        << L" checked=" << checked << L" unsafe=" << rejected << L" hold_hits=" << hold.hits()
        << L" step_hits=" << (best.target ? std::get<0>(std::get<0>(key)) : -1)
        << L" blocked_enemy=" << (blocked ? +blocked->number : 0) << L" repeat=" << repeated
        << L" approach=" << best.approach << L" flank=" << flank;
    });
  return best;
}

AiStrikeStep ai_ranged_step(AiBattleMap &map, const AiBattleUnit &self, int day,
                            AiBattlePoint request, bool probe = false) {
  namespace plan = battle_journal::plan;
  const auto &role = ai_battle_roles[self.number-1];
  const auto &geo = *map.geometry;
  const int start = geo.find(self.position);

  if (!ai_battle_is_archer(self) || self.commander || self.stuck() ||
      role.unit != self.object || role.model != self.model || role.hold || role.raid || role.chase ||
      !role.fronting || role.target || geo.find(role.front) < 0 || role.day != day ||
      role.approved_day == day || role.pursuit_day == day || !plan::same(role.day_position,self.position) ||
      start < 0 || ai_battle_cell_burning(map,start) || map.attack_attempted || map.move_requested ||
      map.relief_cell >= 0 || map.dispersing || native_field<void *>(map.brain,8) != self.object) return {};

  const int action = native_field<std::uint8_t>(map.brain,0x4F0);
  if (action != 0 && action != 6) return {};

  std::array<const AiBattleUnit *,60> targets{};
  int count = 0;

  for (std::size_t n=0; n<map.unit_count; ++n) {
    const auto &e = map.units[n];
    if (e.side == self.side || !e.object || !e.soldiers || !e.number || e.number > map.attack_priority.size() ||
        map.attack_priority[e.number-1] <= 0) continue;
    if (ai_battle_attack_list(map,e.object,0x2A8) != 0) return {};

    if (ai_battle_attack_list(map,e.object,0x2C0) == 1 && e.model && geo.find(e.position) >= 0 &&
        native_field<void *>(e.object,8) == e.model && plan::same(native_field<AiBattlePoint>(e.model,0x48),e.position))
      targets[count++] = &e;
  }

  if (!count) return {};

  const auto table = ai_battle_move_table(map.root,self.object);
  if (!table.entries || table.width != geo.source.width || table.height != geo.source.height) return {};

  if (map.ranged_reach < 0) map.ranged_reach = ai_battle_current_range(self.object);
  const int range = map.ranged_reach;
  if (range < 1 || range > std::max(table.width,table.height)) return {};

  const int terrain = ai_battle_terrain(map,start);
  if (terrain < 0 || terrain == kAiBattleCrossingTerrain || ai_battle_water(terrain)) return {};

  const bool stalled = role.stalled_day >= 0 && role.stalled_day == day-1 && plan::same(role.stalled_at,self.position);
  const auto board = ai_battle_spacing_board(map,self,day);
  const auto hold = map.threats.evaluate_at(board,self.position);
  const auto crowd = plan::crowd_at(board,self.position);
  AiStrikeStep best{};
  std::tuple<int,decltype(plan::strike_risk(hold,0)),int,int,int,int,int,int> key{};
  int checked = 0, unsafe = 0;

  // Inspect each reachable tile once, even if several enemies share it.
  for (int i=0; i<static_cast<int>(geo.cells.size()); ++i) {
    const auto at = geo.cells[i].point;
    const int cost = table.reach(at);
    if (cost <= 0 || i == start || (role.rejected_day == day && role.rejected_post == i) ||
        (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != self.number) ||
        ai_battle_relief_book.reserved(i,self.number)) continue;

    const int t = ai_battle_terrain(map,i);
    if (t < 0 || t == kAiBattleCrossingTerrain || ai_battle_water(t) || ai_battle_cell_burning(map,i) ||
        native_field<void *>(geo.source.tile(i),0x18)) continue;

    const auto nearby = plan::crowd_at(board,at);
    if (nearby.conflict) continue;

    const auto risk = map.threats.evaluate_at(board,at);
    if (!ai_defense_step(map,self,at)) continue;

    const auto choice = plan::ranked_strike(map.threats,board,at,hold,risk,true,nearby.now.neighbors);
    bool safe = choice!=plan::StrikeChoice::reject &&
        (!map.threats.casts.empty() ||
          plan::crowd_block(nearby,crowd,ai_battle_area_threat_reach) == plan::CrowdBlock::none);
    if (choice==plan::StrikeChoice::ranged_pair)
      for (std::size_t k=0;k<map.unit_count;++k) {
        const auto &other=map.units[k];
        if (other.side!=self.side && other.soldiers && plan::distance(at,other.position)<=1) safe=false;
      }

    for (int n=0; n<count; ++n) {
      const auto &e = *targets[n];
      const int gap = plan::distance(at,e.position);
      const bool approach = gap > range;
      if (!gap || (approach && (!stalled || gap >= plan::distance(self.position,e.position)))) continue;

      ++checked;
      if (!safe || (approach && risk.shared())) {
        ++unsafe;
        continue;
      }

      const auto candidate = std::tuple{int(approach),plan::strike_risk(risk,nearby.now.neighbors),
          approach ? gap : int(gap == 1),-map.attack_priority[e.number-1],
          int(probe || map.retry_move || !plan::same(at,request)),cost,int(e.number),i};

      if (!best.target || std::tuple{approach,choice,candidate}<std::tuple{best.approach,best.choice,key}) {
        key = candidate;
        best = {i,e.number,&e,approach,choice};
      }
    }
  }

  if (!best.target) map.no_firing_position = true;
  if ((!probe || !best.target) && battle_journal::decision)
    battle_journal::record(L"ranged_step",[&](auto &o){
      o << L" unit=" << +self.number << L" enemy=" << best.enemy << L" cell=" << best.cell
        << L" range=" << range << L" targets=" << count << L" checked=" << checked << L" unsafe=" << unsafe
        << L" stalled=" << stalled << L" approach=" << best.approach << L" hold_hits=" << hold.hits()
        << L" step_hits=" << (best.target ? std::get<0>(std::get<1>(key)) : -1)
        << L" hold_now=" << hold.now.count << L" step_now=" << (best.target ? std::get<1>(std::get<1>(key)) : -1)
        << L" hold_ready_now=" << hold.observed_ready
        << L" step_ready_now=" << (best.target ? std::get<2>(std::get<1>(key)) : -1);
    });
  return best;
}

bool ai_can_reposition_archer(AiBattleMap &map,const AiBattleUnit &actor,int day) {
  return ai_ranged_step(map,actor,day,{-1,-1},true).target != nullptr;
}

bool ai_can_pursue(AiBattleMap &map,const AiBattleUnit &actor,int day) {
  return ai_contact_step(map,actor,day,{-1,-1},true).target != nullptr;
}

// A bow shot and a ready single-target tactic by the same enemy represent
// one possible attacker. Query native ranges once per actor, not per tile.
struct AiCommandPressure {
  std::array<int,60> reach{};

  void collect(const AiBattleMap &map,const AiBattleUnit &self) {
    for (std::size_t j=0;j<map.unit_count;++j) {
      const auto &e=map.units[j];
      if (e.side==self.side || !e.soldiers || e.stuck() || !e.object || !e.number || e.number>60) continue;

      const int radius=ai_battle_current_range(e.object);
      const auto &source=map.geometry->source;
      reach[j]=radius>0 && radius<=std::max(source.width,source.height) ? radius : 1;
    }
  }

  int count(const AiBattleMap &map,AiBattlePoint at) const {
    std::uint64_t mask=0;
    for (std::size_t j=0;j<map.unit_count;++j) {
      const auto &e=map.units[j];
      if (reach[j] && battle_journal::plan::distance(at,e.position)<=reach[j])
        mask|=1ull<<(e.number-1);
    }

    for (const auto &s:map.threats.singles)
      if (!s.conditional && s.stationary && s.caster>=1 && s.caster<=60 && s.covers(at))
        mask|=1ull<<(s.caster-1);
    return std::popcount(mask);
  }
};

// Depleted commanders select before the normal march. For other commanders
// also inspect the actual endpoint after the formation or spread redirect.
AiStrikeStep ai_command_choice(AiBattleMap &map,const AiBattleUnit &self,int day,
                               const AiBattlePoint *endpoint=nullptr) {
  namespace plan=battle_journal::plan;
  const auto &r=ai_battle_roles[self.number-1];
  const bool depleted=ai_defense_roster.vulnerable({self.number,self.object,self.model},self.soldiers);
  if (!self.commander || self.stuck() ||
      (!endpoint && !depleted && (!map.defense_core || !r.target || r.raid || r.chase || r.hold)) ||
      r.unit!=self.object || r.model!=self.model || r.day!=day || r.approved_day==day ||
      !plan::same(r.day_position,self.position) || map.attack_attempted || (!endpoint && map.move_requested) ||
      map.relief_cell>=0 || ai_has_direct(map,self) ||
      native_field<void*>(map.brain,8)!=self.object) return {};

  int core=map.defense_core;
  if (!core && r.hold && r.guard) {
    for (std::size_t i=0;i<map.region_count;++i)
      if (map.regions[i].building==r.guard) core=map.regions[i].core_radius;
    if (!core) return {};
  }

  const auto &geo=*map.geometry;
  const int start=geo.find(self.position);
  if (start<0 || ai_battle_cell_burning(map,start)) return {};

  const auto table=ai_battle_move_table(map.root,self.object);
  if (!table.entries || table.width!=geo.source.width || table.height!=geo.source.height) return {};

  const int ground=ai_battle_terrain(map,start);
  if (ground<0 || ground==kAiBattleCrossingTerrain) return {};

  AiCommandPressure pressure;
  pressure.collect(map,self);
  const int present=pressure.count(map,self.position);
  const int proposed=endpoint ? pressure.count(map,*endpoint) : 0;
  if (endpoint && (proposed<=present || proposed<2 || geo.find(*endpoint)<0)) return {};

  const int range=ai_battle_is_archer(self) ? ai_battle_current_range(self.object) : 1;
  std::vector<const AiBattleUnit*> targets;

  for (std::size_t i=0;i<map.unit_count;++i) {
    const auto &e=map.units[i];
    if (e.side==self.side || !e.soldiers || !e.object || !e.model || !e.number ||
        e.number>map.attack_priority.size() || map.attack_priority[e.number-1]<=0 ||
        ai_battle_attack_list(map,e.object,0x2C0)!=1 || native_field<void*>(e.object,8)!=e.model ||
        !plan::same(native_field<AiBattlePoint>(e.model,0x48),e.position)) continue;
    targets.push_back(&e);
  }

  auto board=ai_battle_spacing_board(map,self,day);
  board.keep_confirmed_positions();
  const auto hold=map.threats.evaluate_at(board,self.position);
  const int current_depth=map.approach(map.guard_routes,self.position,true);

  const auto score=[&](AiBattlePoint at,int priority,int cost) {
    const auto [adjacent,close,power]=plan::commander_risk(board,at,self.strength);
    const auto singles=map.threats.single_pressure(at);
    const int exposed=pressure.count(map,at);
    const int depth=map.approach(map.guard_routes,at,true);
    const int progress=endpoint ? plan::distance(at,*endpoint) : r.fronting ? plan::distance(at,r.front) : 0;
    const int danger=exposed+int(plan::same(at,self.position) && hold.shared());

    return std::tuple{(endpoint || depleted) ? danger : 0,(endpoint || depleted) ? exposed : 0,adjacent,
                      depleted ? close : 0,depleted ? std::get<1>(singles) : 0,
                      -priority,singles,close,power,depleted ? depth : 0,progress,cost};
  };

  auto best=score(self.position,0,0);
  AiStrikeStep choice{};

  for (int i=0;i<static_cast<int>(geo.cells.size());++i) {
    const auto at=geo.cells[i].point;
    const int cost=table.reach(at);
    if (i==start || cost<=0 || !plan::defense_step(core,current_depth,map.approach(map.guard_routes,at,true)) ||
        ai_battle_cell_burning(map,i) ||
        (r.rejected_day==day && r.rejected_post==i) || ai_battle_relief_book.reserved(i,self.number) ||
        (i<static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i]!=self.number) ||
        native_field<void*>(geo.source.tile(i),0x18) || plan::crowd_at(board,at).conflict) continue;

    const int terrain=ai_battle_terrain(map,i);
    if (terrain<0 || terrain==kAiBattleCrossingTerrain || ai_battle_water(terrain)!=ai_battle_water(ground) ||
        map.threats.evaluate_at(board,at,true).shared()) continue;

    int priority=0;
    const AiBattleUnit *target=nullptr;

    for (const auto *e:targets)
      if (plan::distance(at,e->position)<=range && map.attack_priority[e->number-1]>priority) {
        target=e;
        priority=map.attack_priority[e->number-1];
      }

    if (!target && !endpoint && !depleted && !hold.shared()) continue;

    const auto key=score(at,priority,cost);
    if (key<best || (!endpoint && !depleted && hold.shared() && choice.cell<0 && std::get<2>(key)<=std::get<2>(best))) {
      best=key;
      choice={i,target ? int(target->number) : 0,target,false};
    }
  }

  if (battle_journal::decision)
    battle_journal::record(L"commander_choice",[&](auto &o) {
      if (choice.cell>=0) o << L" to=" << geo.cells[choice.cell].point.x << L',' << geo.cells[choice.cell].point.y;
      o << L" unit=" << +self.number << L" soldiers=" << self.soldiers << L" day=" << day
        << L" mode=" << (choice.target ? L"attack" : choice.cell>=0 ? L"withdraw" : L"stay")
        << L" cell=" << choice.cell << L" enemy=" << choice.enemy
        << L" before=" << std::get<0>(map.threats.single_pressure(self.position))
        << L" after=" << std::get<0>(std::get<6>(best))
        << L" fragile=" << depleted << L" assigned_target=" << (r.target!=nullptr)
        << L" final_check=" << (endpoint!=nullptr) << L" requested_pressure=" << proposed
        << L" pressure_before=" << present
        << L" pressure_after=" << (choice.cell>=0 ? pressure.count(map,geo.cells[choice.cell].point) : present);
    });
  if (choice.cell<0 && (endpoint || depleted || !targets.empty())) choice.cell=start;
  return choice;
}

// The old post may be many turns away. After a real shared hit, try
// nearby legal cells preserving an attack before ordinary regrouping.
int ai_split_survivors(const AiBattleMap &map,const AiBattleUnit &actor,int day) {
  namespace plan = battle_journal::plan;
  const auto &role = ai_battle_roles[actor.number-1];
  const plan::Identity who{actor.number,actor.object,actor.model};
  const bool arrival=ai_defense_roster.fresh(who,day);
  const bool delayed=ai_defense_roster.delayed(who,day);
  if ((!delayed && ((!arrival && ai_multi_hits.pairs.empty()) || map.threats.casts.empty())) ||
      ((!role.fronting || role.target) && !(delayed && role.target)) ||
      role.chase || role.raid || role.hold || actor.stuck() ||
      role.unit != actor.object || role.model != actor.model || role.day != day ||
      role.approved_day == day || !plan::same(actor.position,role.day_position)) return -1;

  const auto board = ai_battle_spacing_board(map,actor,day);
  if (!arrival && !delayed && !board.recent_partners) return -1;

  const auto hold = map.threats.evaluate_at(board,actor.position,true);
  const int neighbors=plan::crowd_at(board,actor.position).now.neighbors;
  const bool preventive=(arrival || delayed) && !hold.paired;
  if (actor.commander || map.relief_cell>=0 || ai_has_direct(map,actor)) return -1;

  const bool crowded=delayed ? neighbors>=2 || hold.now.count>=2 : arrival && hold.now.count>=3;
  if (!hold.paired && !crowded) return -1;

  const auto &geo = *map.geometry;
  const int start = geo.find(actor.position);
  const auto table = ai_battle_move_table(map.root,actor.object);
  if (start < 0 || ai_battle_cell_burning(map,start) || !table.entries ||
      table.width != geo.source.width || table.height != geo.source.height) return -1;

  const int terrain = ai_battle_terrain(map,start);
  if (terrain == kAiBattleCrossingTerrain) return -1;

  std::vector<AiBattlePoint> attacks;
  for (std::size_t n=0; n<map.unit_count; ++n) {
    const auto &e = map.units[n];
    if (e.side != actor.side && e.soldiers && e.number && e.number <= map.attack_priority.size() &&
        map.attack_priority[e.number-1] > 0 && ai_battle_attack_list(map,e.object,0x2C0) == 1)
      attacks.push_back(e.position);
  }

  int best = -1;
  const int reach=ai_battle_is_archer(actor) ? ai_battle_current_range(actor.object) : 1;
  std::tuple<int,int,int,int,int,int,int> key{};
  const auto pressure=plan::commander_risk(board,actor.position,actor.strength);

  for (int i=0; i<static_cast<int>(geo.cells.size()); ++i) {
    const auto cell = geo.cells[i].point;
    const bool outside_ring=plan::distance(cell,actor.position)>2;
    if (i == start || !ai_defense_step(map,actor,cell) || (outside_ring && !delayed) ||
        ai_battle_relief_book.reserved(i,actor.number) ||
        (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != actor.number) ||
        (role.rejected_day == day && role.rejected_post == i)) continue;

    const int cost = table.reach(cell);
    if (cost <= 0 || native_field<void *>(geo.source.tile(i),0x18) || ai_battle_cell_burning(map,i) ||
        plan::crowd_at(board,cell).conflict) continue;

    const int land = ai_battle_terrain(map,i);
    if (land == kAiBattleCrossingTerrain || ai_battle_water(terrain) != ai_battle_water(land)) continue;

    const auto risk = map.threats.evaluate_at(board,cell,true);
    const int nearby=plan::crowd_at(board,cell).now.neighbors;
    if (delayed && hold.now.count<2 && nearby>=neighbors) continue;
    if (risk.shared() && ((!preventive && !delayed) || risk.paired || risk.repeat.count>=2 ||
        risk.hits()>=hold.now.count || risk.observed_ready>hold.observed_ready ||
        risk.observed_stationary>hold.observed_stationary)) continue;

    const bool strike = std::any_of(attacks.begin(),attacks.end(),[&](auto enemy){
      return plan::distance(cell,enemy) <= reach;
    });
    if (!strike && !delayed && preventive && !attacks.empty()) continue;

    // Beyond the local ring, only accept a clean exit that doesn't
    // charge stronger enemies or carry a defender away from its guard.
    if (outside_ring && !strike) {
      if (risk.shared() || plan::commander_risk(board,cell,actor.strength)>pressure) continue;
      if (!map.defense_core && map.guard_routes.ready &&
          map.approach(map.guard_routes,cell,true)>map.approach(map.guard_routes,actor.position,true)) continue;
    }

    const auto score = std::tuple{risk.hits(),int(!strike),int(outside_ring && !strike),delayed ? nearby : 0,
                                  plan::distance(cell,role.target ? role.destination : role.front),cost,i};
    if (best < 0 || score < key) {
      best = i;
      key = score;
    }
  }

  if (battle_journal::decision)
    battle_journal::record(delayed || preventive ? L"arrival_split" : L"pair_split",[&](auto &o){
      if (best>=0) o << L" to=" << geo.cells[best].point.x << L',' << geo.cells[best].point.y;
      o << L" delayed=" << delayed << L" extended=" << (best>=0 && std::get<2>(key))
        << L" neighbors=" << neighbors
        << L" after_neighbors=" << (best>=0 ? plan::crowd_at(board,geo.cells[best].point).now.neighbors : neighbors);
      o << L" unit=" << +actor.number << L" day=" << day << L" hits=" << hold.hits()
        << L" cell=" << best << L" strike=" << (best >= 0 && !std::get<1>(key))
        << L" after=" << (best>=0 ? std::get<0>(key) : hold.hits());
    });
  return best;
}

// Search the native move table, including lateral and rear steps when
// staying put already exposes multiple units. Never chase a hypothetical
// safety gain across the map or transfer a larger risk to the next post.
int ai_battle_spread_cell(const AiBattleMap &map, const AiBattleUnit &actor, int day,
                          const battle_journal::plan::Board &board, const battle_journal::plan::Danger &hold,
                          const battle_journal::plan::Danger &proposed, int excluded) {
  namespace plan = battle_journal::plan;
  const auto &role = ai_battle_roles[actor.number - 1];
  const auto &geo = *map.geometry;
  const int front = geo.find(role.front), start = geo.find(actor.position);
  if (role.unit != actor.object || role.model != actor.model || !role.fronting || role.target || role.chase ||
      role.hold || role.raid || actor.stuck() || front < 0 || start < 0 ||
      ai_battle_cell_burning(map, start))
    return -1;

  const auto table = ai_battle_move_table(map.root, actor.object);
  if (!table.entries || table.width != geo.source.width || table.height != geo.source.height)
    return -1;

  const int gap = plan::distance(actor.position, role.front);
  const int terrain = ai_battle_terrain(map, front);
  int best = -1;
  auto score = std::tuple{proposed.key(), INT32_MAX, INT32_MAX};

  for (int i = 0; i < static_cast<int>(geo.cells.size()); ++i) {
    if (i == start || i == excluded || (role.rejected_day == day && role.rejected_post == i)) continue;

    const auto cell = geo.cells[i].point;
    const int distance = plan::distance(cell, role.front);
    const int cost = table.reach(cell);
    if (cost <= 0 || distance > 2 || !ai_defense_step(map,actor,cell) || (!hold.shared() && distance >= gap) ||
        (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != actor.number) ||
        native_field<void *>(geo.source.tile(i), 0x18) || ai_battle_cell_burning(map, i))
      continue;

    const int land = ai_battle_terrain(map, i);
    if (land == kAiBattleCrossingTerrain || ai_battle_water(land) != ai_battle_water(terrain) ||
        plan::crowd_at(board, cell).conflict)
      continue;

    const auto risk = map.threats.evaluate_at(board, cell);
    if (risk.paired || risk.key() > hold.key() || risk.key() >= proposed.key() ||
        (distance >= gap && risk.key() >= hold.key()) || risk.now.count > std::max(hold.now.count, 1))
      continue;

    const auto candidate = std::tuple{risk.key(), distance, cost};
    if (candidate < score) {
      score = candidate;
      best = i;
    }
  }

  return best;
}

// PK decides the path. Only the tile occupied at the turn boundary
// causes terrain fire damage. Do not remove intermediate tiles from reach.
int ai_fire_endpoint(AiBattleMap &map,const AiBattleUnit &actor,AiBattlePoint wanted,bool escaping) {
  namespace plan = battle_journal::plan;
  const auto &geo = *map.geometry;
  const int start = geo.find(actor.position);
  if (start < 0 || actor.stuck()) return -1;

  const auto table = ai_battle_move_table(map.root,actor.object);
  if (!table.entries || table.width != geo.source.width || table.height != geo.source.height) return -1;

  const int day = native_field<int>(map.root,0x28);
  const auto &r = ai_battle_roles[actor.number-1];
  const bool own = map.defender && r.unit == actor.object && r.model == actor.model;
  const auto board = ai_battle_spacing_board(map,actor,day);
  const auto hold = map.threats.evaluate_at(board,actor.position);
  const auto crowd = plan::crowd_at(board,actor.position);
  const int terrain = ai_battle_terrain(map,start);
  const int gap = plan::distance(actor.position,wanted);
  const AiBattleRegion *guard = nullptr;
  if (own && r.hold && r.guard)
    for (std::size_t j=0; j<map.region_count; ++j)
      if (map.regions[j].building == r.guard) guard = &map.regions[j];

  const int depth = guard ? map.approach(map.guard_routes,actor.position,true) : 0;
  const int reach = ai_battle_is_archer(actor) ? ai_battle_current_range(actor.object) : 1;
  int best = -1;

  // Escape first. Minimize real and accepted joint exposure before
  // speculative posts, offensive value or the original destination.
  AiCommandPressure pressure;
  const bool protect=actor.commander && map.defender;
  if (protect) pressure.collect(map,actor);
  using FireKey=std::tuple<int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int>;

  FireKey key{};
  for (int i=0; i<static_cast<int>(geo.cells.size()); ++i) {
    const auto at = geo.cells[i].point;
    const int cost = table.reach(at);
    if (i == start || cost <= 0 || ai_battle_cell_burning(map,i) ||
        native_field<void *>(geo.source.tile(i),0x18) ||
        (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != actor.number) ||
        (map.defender && ai_battle_relief_book.reserved(i,actor.number)) ||
        (own && r.rejected_day == day && r.rejected_post == i)) continue;

    const int ground = ai_battle_terrain(map,i);
    if (ground < 0 || (ground == kAiBattleCrossingTerrain && terrain != ground) ||
        (ai_battle_water(terrain) != ai_battle_water(ground) && terrain != kAiBattleCrossingTerrain)) continue;

    const auto nearby = plan::crowd_at(board,at);
    if (nearby.conflict) continue;

    const int remaining = plan::distance(at,wanted);
    const bool leaves =
        guard && ai_battle_leaves_guard(depth,map.approach(map.guard_routes,at,true),guard->core_radius);
    const auto risk = map.threats.evaluate_at(board,at);
    if (!escaping && (leaves || remaining > gap || !plan::pursuit_safe(hold,risk) ||
        (map.threats.casts.empty() &&
          plan::crowd_block(nearby,crowd,ai_battle_area_threat_reach) != plan::CrowdBlock::none)))
      continue;

    int strike = 0;
    for (std::size_t j=0; j<map.unit_count; ++j) {
      const auto &e = map.units[j];
      if (e.side == actor.side || !e.soldiers || !e.number || e.number > map.attack_priority.size() ||
          map.attack_priority[e.number-1] <= strike || plan::distance(at,e.position) > reach ||
          ai_battle_attack_list(map,e.object,0x2C0) != 1) continue;
      strike = map.attack_priority[e.number-1];
    }

    const auto actual=board.tentative ? map.threats.evaluate_at(board,at,true) : risk;
    const int adjacent=nearby.now.neighbors;
    const bool outside=leaves || (map.defender && !ai_defense_step(map,actor,at));

    const FireKey candidate{
        actual.shared() ? actual.hits() : 0, actual.now.count>=2 ? actual.now.count : 0,
        int(actual.paired || actual.repeat.count>=2),actual.observed_ready,actual.observed_stationary,
        actual.ready_hits,actual.stationary_hits,int(outside),protect ? pressure.count(map,at) : 0,
        adjacent,actual.hits(),risk.hits(),
        -strike,remaining,cost,i};

    if (best < 0 || candidate < key) {
      best = i;
      key = candidate;
    }
  }

  if (best>=0 && battle_journal::decision)
    battle_journal::record(L"fire_choice",[&](auto &o){
      o << L" unit=" << +actor.number << L" cell=" << best << L" confirmed=" << std::get<10>(key)
        << L" projected=" << std::get<11>(key) << L" outside=" << std::get<7>(key)
        << L" neighbors=" << std::get<9>(key) << L" pressure=" << std::get<8>(key);
    });
  return best;
}

// A defending unit may already be standing in a common footprint and
// never request movement. Retry at most once, using the native action path.
bool ai_battle_idle_spread(AiBattleMap &map, const AiBattleUnit &actor, int day, AiBattlePoint &out) {
  if (ai_battle_roles[actor.number - 1].hold) {
    const int best = ai_guard_choice(map, actor, day, -1, false);
    if (best < 0) return false;

    out = map.geometry->cells[best].point;
    return true;
  }

  if (const int i = ai_split_survivors(map, actor, day); i >= 0) {
    out = map.geometry->cells[i].point;
    return true;
  }

  if (map.threats.casts.empty() || ai_battle_roles[actor.number-1].target) return false;

  const auto board = ai_battle_spacing_board(map, actor, day);
  const auto hold = map.threats.evaluate_at(board, actor.position);
  if (hold.now.count < 2) return false;

  const int best = ai_battle_spread_cell(map, actor, day, board, hold, hold, -1);
  if (best >= 0) out = map.geometry->cells[best].point;
  if (battle_journal::decision)
    battle_journal::record(L"tactic_spread", [&](auto &o) {
      o << L" unit=" << +actor.number << L" hits=" << hold.now.count << L" alternative=" << best
        << L" after=" << (best < 0 ? hold.now.count : map.threats.evaluate_at(board, out).now.count);
    });

  return best >= 0;
}

// The native reach table belongs only to the active unit. Other defenders'
// assignments remain provisional until each gets its own decision.
// Measure on the field before changing any posts. Include eligible survivors
// outside the core in the denominator. A dead, routed or detached guard is
// never an anchor, nor is a unit that is about to leave this position.
void ai_local_line(const AiBattleMap &map,const AiBattleRegion &guard,int day,
                   battle_journal::plan::LinePower &power) {
  namespace plan=battle_journal::plan;
  std::array<bool,60> present{};

  for (std::size_t i=0;i<map.unit_count;++i) {
    const auto &u=map.units[i];
    if (!u.number || u.number>60 || u.side!=guard.side || !u.automatic || !u.soldiers ||
        u.stuck() || ai_raid_member(u,day)) continue;

    const auto &r=ai_battle_roles[u.number-1];
    const bool live=r.unit==u.object && r.model==u.model;
    if (live && (r.raid || r.chase)) continue;
    if (live && r.guard ? r.guard!=guard.building :
        (!u.guarding || !plan::same(u.guard_position,guard.center))) continue;

    const int at=map.geometry->find(u.position);
    const bool leaving=live && r.approved_day==day && plan::same(r.approved_from,u.position) &&
                       !plan::same(r.approved_to,u.position);
    present[i]=!leaving && at>=0 && !ai_battle_cell_burning(map,at) &&
               map.guard_routes.value(at,true)<=guard.core_radius;
    if (!present[i]) power.observe_local(u.strength,false);
  }

  for (std::size_t i=0;i<map.unit_count;++i) {
    if (!present[i]) continue;

    bool covered=false;
    for (std::size_t j=0;j<map.unit_count;++j) {
      if (i==j || !present[j]) continue;
      const int gap=plan::distance(map.units[i].position,map.units[j].position);
      if (gap>0 && gap<=2) {
        covered=true;
        break;
      }
    }

    power.observe_local(map.units[i].strength,covered);
  }
}

// Return a real defender, never an unexecuted post. A guard that attacked
// without moving can still cover the next unit standing near the castle.
int ai_support_anchor(const AiBattleMap &map,const AiBattleUnit &self,const AiBattleRegion &guard,
                      int day,AiBattlePoint at) {
  namespace plan=battle_journal::plan;
  for (std::size_t j=0;j<map.unit_count;++j) {
    const auto &u=map.units[j];
    if (!u.number || u.number>60 || u.number==self.number || u.side!=guard.side || !u.soldiers ||
        !u.automatic || u.stuck() || plan::distance(u.position,at)>2 || ai_raid_member(u,day)) continue;

    const auto &r=ai_battle_roles[u.number-1];
    const bool live=r.unit==u.object && r.model==u.model;
    if (live && (r.raid || r.chase || (r.approved_day==day && plan::same(r.approved_from,u.position) &&
        !plan::same(r.approved_to,u.position)))) continue;
    if (live && r.guard ? r.guard!=guard.building :
        (!u.guarding || !plan::same(u.guard_position,guard.center))) continue;

    const int cell=map.geometry->find(u.position);
    if (cell>=0 && map.guard_routes.value(cell,true)<=guard.core_radius && !ai_battle_cell_burning(map,cell))
      return u.number;
  }

  return 0;
}

// An intermediate step is not a new assignment. Prefer a supported return
// over a long detour. Only a blocked order may settle for partial progress.
int ai_return_step(const AiBattleMap &map,const AiBattleUnit &self,int day,int planned,const wchar_t *reason) {
  namespace plan=battle_journal::plan;
  const auto &r=ai_battle_roles[self.number-1];
  const auto &geo=*map.geometry;
  if (!map.defender || !map.automatic || !map.guard_routes.ready || self.commander || self.stuck() ||
      !r.guard || !map.defense_core || r.hold || r.raid || r.chase || (!r.fronting && !r.target) ||
      r.unit!=self.object || r.model!=self.model || r.day!=day || r.approved_day==day ||
      !plan::same(r.day_position,self.position) || map.dispersing || map.attack_attempted ||
      map.relief_cell>=0 || ai_has_direct(map,self) || native_field<void*>(map.brain,8)!=self.object) return -1;

  const auto action=native_field<std::uint8_t>(map.brain,0x4F0);
  if (action!=0 && action!=6) return -1;

  const AiBattleRegion *guard=nullptr;
  for (std::size_t j=0;j<map.region_count;++j)
    if (map.regions[j].building==r.guard && map.regions[j].side==self.side) guard=&map.regions[j];
  if (!guard) return -1;

  const int start=geo.find(self.position);
  const auto table=ai_battle_move_table(map.root,self.object);
  if (start<0 || ai_battle_cell_burning(map,start) || !table.entries ||
      table.width!=geo.source.width || table.height!=geo.source.height) return -1;

  const int ground=ai_battle_terrain(map,start);
  const int from=map.approach(map.guard_routes,self.position,true);
  if (ground<0 || ground==kAiBattleCrossingTerrain || from==INT32_MAX) return -1;

  if (planned>=0) {
    if (planned==start || planned==map.rally_cell || !map.joining || !r.fronting || r.target) return -1;

    const auto point=geo.cells[planned].point;
    if (map.approach(map.guard_routes,point,true)<=guard->core_radius &&
        ai_support_anchor(map,self,*guard,day,point)) return -1;

    const int range=ai_battle_current_range(self.object);
    for (std::size_t j=0;j<map.unit_count;++j) {
      const auto &e=map.units[j];
      if (e.side!=self.side && e.soldiers && e.object && e.number && e.number<=60 &&
          map.attack_priority[e.number-1]>0 && plan::distance(point,e.position)<=range &&
          ai_battle_attack_list(map,e.object,0x2C0)==1) return -1;
    }
  }

  auto board=ai_battle_spacing_board(map,self,day);
  board.keep_confirmed_positions();
  const bool exposed=map.threats.evaluate_at(board,self.position).shared();
  const bool covered=from<=guard->core_radius && ai_support_anchor(map,self,*guard,day,self.position);
  if (covered && !exposed) return -1;

  const auto before=plan::commander_risk(board,self.position,self.strength);
  int best=-1,ally=0;
  decltype(plan::return_score(0,0,0,0,0,0)) score{};

  for (int i=0;i<static_cast<int>(geo.cells.size());++i) {
    const auto at=geo.cells[i].point;
    const int cost=table.reach(at);
    if (cost<=0 || i==start || i==planned || (r.rejected_day==day && r.rejected_post==i) ||
        (i<static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i]!=self.number) ||
        ai_battle_relief_book.reserved(i,self.number) || native_field<void*>(geo.source.tile(i),0x18) ||
        ai_battle_cell_burning(map,i)) continue;

    const int terrain=ai_battle_terrain(map,i);
    const int depth=map.approach(map.guard_routes,at,true);
    if (terrain<0 || terrain==kAiBattleCrossingTerrain || ai_battle_water(terrain)!=ai_battle_water(ground) ||
        depth<=0 || !plan::defense_step(map.defense_core,from,depth)) continue;

    const int anchor=depth<=guard->core_radius ? ai_support_anchor(map,self,*guard,day,at) : 0;
    if (!anchor && (planned>=0 || (depth>=from && !exposed))) continue;

    const auto crowd=plan::crowd_at(board,at);
    if (crowd.conflict || crowd.now.neighbors>1 || crowd.next.neighbors>1 ||
        plan::commander_risk(board,at,self.strength)>before ||
        map.threats.evaluate_at(board,at).shared()) continue;

    const auto key=plan::return_score(anchor,crowd.now.neighbors,depth,
        plan::distance(at,r.fronting ? r.front : guard->center),cost,i);
    if (best<0 || key<score) {
      score=key;
      best=i;
      ally=anchor;
    }
  }

  if (battle_journal::decision && (best>=0 || planned<0))
    battle_journal::record(L"support_return",[&](auto &o) {
      o << L" unit=" << +self.number << L" reason=" << reason << L" before=" << from
        << L" planned=" << planned << L" cell=" << best << L" anchor=" << ally;
      if (best>=0) o << L" to=" << geo.cells[best].point.x << L',' << geo.cells[best].point.y;
    });
  return best;
}

// rear: 성 뒤 칸을 빼서 남은 자리가 없다(최후의 저항으로 넘긴다).
struct AiRallySlot { int cell=-1, anchor=0, cost=0; bool rear=false; };

// 성은 대개 전장 가장자리(한 면) 또는 모서리(두 면)에 붙어 있다. 성에서 그 방향 전장 길이의 4분의 1 안에 있는
// 면을 「가까운 면」으로 본다. 둘 다 아니면 가장 가까운 면 하나만 쓴다. 가까운 면 모두에 성보다 가깝거나 같고
// 한 면이라도 더 가까운 칸을 성 뒤로 본다.
// 직선 방향이나 걸음 수로 재면 배로 상륙하는 샛길 쪽을 성 뒤로 잘못 봤다(12-17 지적).
// 12-17 시험: 재집결이 성 뒤 아군 곁 칸을 골라 양임이 성 뒤 28,0 으로 가 혼자 남았다.
bool ai_battle_behind_guard(const AiBattleMap &map,const AiBattleRegion &guard,AiBattlePoint at) {
  const int width=map.geometry->source.width, height=map.geometry->source.height;
  const auto &c=guard.center;
  const int gap_x=std::min(c.x,width-1-c.x), gap_y=std::min(c.y,height-1-c.y);
  bool use_x=gap_x*4<=width, use_y=gap_y*4<=height;
  if (!use_x && !use_y) (gap_x*height<=gap_y*width ? use_x : use_y)=true;  // 길이에 비례해 더 가까운 면

  const int dx=c.x<=width-1-c.x ? c.x-at.x : at.x-c.x;   // 양수면 성보다 그 가로 면에 가깝다
  const int dy=c.y<=height-1-c.y ? c.y-at.y : at.y-c.y;  // 양수면 성보다 그 세로 면에 가깝다
  if ((use_x && dx<0) || (use_y && dy<0)) return false;

  return (use_x && dx>0) || (use_y && dy>0);
}

// 최후의 저항 목표: 성 요격 구역 안에서 두 차례 안에 닿는 적 가운데 성에 가장 가까운 적, 같으면 약한 적.
const AiBattleUnit *ai_battle_last_stand_target(AiBattleMap &map,const AiBattleUnit &self,const AiBattleRegion &guard) {
  const AiBattleUnit *best=nullptr;
  int best_depth=INT32_MAX;
  const auto &routes=map.unit_routes(self);

  for (std::size_t j=0;j<map.unit_count;++j) {
    const auto &e=map.units[j];
    if (e.side==self.side || !e.soldiers || !e.object) continue;

    const int depth=map.approach(map.guard_routes,e.position,true);
    if (depth>guard.intercept_radius || map.approach(routes,e.position)>self.movement*2) continue;

    if (!best || depth<best_depth || (depth==best_depth && e.strength<best->strength)) {
      best=&e;
      best_depth=depth;
    }
  }

  return best;
}

AiRallySlot ai_rally_slot(const AiBattleMap &map,const AiBattleUnit &self,const AiBattleRegion &guard,
                          int day,int planned,int retired,int depth,bool regroup) {
  namespace plan=battle_journal::plan;
  const auto &geo=*map.geometry;
  const auto table=ai_battle_move_table(map.root,self.object);
  const int start=geo.find(self.position);
  const auto &role=ai_battle_roles[self.number-1];

  if (start<0 || start==planned || self.stuck() || !table.entries ||
      table.width!=geo.source.width || table.height!=geo.source.height ||
      (role.unit==self.object && role.model==self.model && role.approved_day==day)) return {};

  const int land=ai_battle_terrain(map,start);
  if (land<0 || land==kAiBattleCrossingTerrain) return {};

  auto board=ai_battle_spacing_board(map,self,day);
  board.keep_confirmed_positions();
  const auto before=plan::commander_risk(board,self.position,self.strength);
  AiRallySlot best{};
  bool rear=false;
  std::tuple<int,int,int,int,int,int> rank{};

  for (int i=0;i<static_cast<int>(geo.cells.size());++i) {
    const auto at=geo.cells[i].point;
    const int cost=table.reach(at);
    if (i==start || i==retired || cost<=0 || (role.rejected_day==day && role.rejected_post==i) ||
        (map.front_owner[i] && map.front_owner[i]!=self.number) ||
        ai_battle_relief_book.reserved(i,self.number) || native_field<void*>(geo.source.tile(i),0x18) ||
        ai_battle_cell_burning(map,i) || !ai_defense_step(map,self,at)) continue;

    const int d=map.guard_routes.value(i,true);
    const int ground=ai_battle_terrain(map,i);
    if (d<=0 || d>std::max(depth,guard.core_radius) || ground<0 ||
        ground==kAiBattleCrossingTerrain || ai_battle_water(ground)!=ai_battle_water(land)) continue;

    const auto crowd=plan::crowd_at(board,at);
    if (crowd.conflict || crowd.now.neighbors>1 || crowd.next.neighbors>1 ||
        map.threats.evaluate_at(board,at).shared() ||
        plan::commander_risk(board,at,self.strength)>before) continue;
    if (i==planned && retired<0 && !regroup) return {};

    const int anchor=ai_support_anchor(map,self,guard,day,at);
    if (i==planned && anchor && retired<0) return {};
    if (!anchor && retired<0) continue;

    if (ai_battle_behind_guard(map,guard,at)) {
      rear=true;
      continue;
    }

    const auto score=std::tuple{regroup && !anchor ? 1:0,i==planned ? 0:1,anchor ? 0:1,
                                crowd.now.neighbors,std::abs(depth-d),cost};
    if (best.cell<0 || score<rank) {
      best={i,anchor,cost};
      rank=score;
    }
  }

  best.rear=best.cell<0 && rear;
  return best;
}

bool ai_battle_front(AiBattleMap &map, const AiBattleUnit &self, const AiBattleRegion &guard,
                     const AiBattleUnit *reserve, const AiBattleUnit *second, AiBattlePoint &out,
                     AiBattlePoint &line_center, std::wstring &detail, bool pack,
                     std::vector<AiBattleChoke> chokes) {
  const auto &operation = ai_battle_operation(guard.building);
  const bool ai_battle_inner_line = operation.inner();
  const bool ai_battle_commit_reserve = ai_battle_inner_line;
  const auto steps_of = [&](int cell) { return map.guard_routes.value(cell, true); };
  const int depth = ai_battle_front_depth(guard);
  const auto &cells = map.geometry->cells;
  const bool crossing = !chokes.empty();
  if (!crossing)
    chokes = ai_battle_chokes(map, self.side, guard);

  const int day = native_field<int>(map.root, 0x28);
  auto &owners = map.front_owner;
  owners.assign(cells.size(), 0);
  std::array<int,60> released{};
  released.fill(-1);

  const auto rejected = [&](int number, int cell) {
    if (released[number-1]==cell) return true;

    const auto &r = ai_battle_roles[number-1];
    if (r.rejected_day != day || r.rejected_post != cell) return false;

    const auto *u = map.find(r.unit);
    return u && u->model == r.model && u->number == number;
  };

  std::vector<int> occupied(cells.size());
  for (std::size_t i = 0; i < map.unit_count; ++i)
    if (const int at = map.geometry->find(map.units[i].position); at >= 0)
      occupied[at] = map.units[i].number;
  std::vector<int> coverage(chokes.size(), 0);
  const bool breached = std::ranges::any_of(chokes, [](const auto &lane) { return lane.breach; });

  // 길목에 설 부대(번호 순): 자동·예비 아님·기병 아님. 지휘관은 늘 한 짝의 뒤(거점 쪽) 칸에 선다(이슈 28:
  // 지휘관만 따로 판단하던 길이 여러 갈래라 고칠 때마다 혼자 적에게 붙어 죽었다).
  // 기병이 한 부대뿐이면 혼자 나가 죽지 않도록 보병처럼 길목 짝에 넣는다.
  const bool lone_cavalry = !operation.allow_pack() ||
                            ai_battle_pack_size(map, self.side, reserve, second) < 2;
  std::vector<const AiBattleUnit *> infantry, archers;
  const AiBattleUnit *chief = nullptr;

  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    if (unit.side != self.side || !unit.automatic || ai_raid_member(unit,day) ||
        (!ai_battle_commit_reserve && (&unit == reserve || &unit == second)) ||
        (ai_battle_is_cavalry(unit) && !lone_cavalry) ||
        unit.stuck())  // 혼란 부대는 못 움직여 짝에 넣지 않는다(손량 혼란 3일, 12-10).
      continue;

    const auto &assigned = ai_battle_roles[unit.number - 1];
    const bool known = assigned.unit == unit.object && assigned.model == unit.model && assigned.guard == guard.building;
    if (&unit != &self && !unit.guarding && !known &&
        !(unit.mobile && ai_battle_inner_line && (guard.kind == 1 || guard.kind == 4)))
      continue;

    // 우회 차단으로 성 수비로 돌린 부대는 원본 수비 위치가 길목 거점 그대로라도 성 전선에 넣는다.
    if ((unit.guarding && !known && ai_battle_distance(unit.guard_position, guard.center) != 0) ||
        (!unit.guarding && assigned.unit == unit.object && assigned.model == unit.model &&
         assigned.guard && assigned.guard != guard.building))
      continue;

    auto &post = ai_battle_posts[unit.number - 1];
    const bool engaged = ai_battle_engaged(map, unit, guard);
    auto &progress=ai_post_progress[unit.number-1];
    if (ai_battle_inner_line && ai_battle_post_matches(post,unit,guard)) {
      const bool busy=engaged || unit.stuck() || (known && (assigned.target || assigned.chase ||
          assigned.approved_day==day || assigned.pursuit_day==day));
      const int gap=battle_journal::plan::distance(unit.position,cells[post.cell].point);
      if (progress.update({unit.number,unit.object,unit.model},guard.building,post.cell,day,gap,busy)) {
        released[unit.number-1]=post.cell;
        ai_reassignments[unit.number-1]={{unit.number,unit.object,unit.model},guard.building,day,post.cell};
        if (battle_journal::decision)
          battle_journal::record(L"post_stalled",[&](auto &o) {
            o << L" unit=" << +unit.number << L" day=" << day << L" cell=" << post.cell
              << L" gap=" << gap << L" days=" << progress.stalled;
          });
        progress={};
      }
    } else progress={};

    // 성벽에 붙은 적이 있으면 접전 중이 아닌 부대는 그 돌파 길목 근처 자리만 지킨다(어제 서쪽 자리에 묶이지 않게).
    const bool held_elsewhere = breached && post.day != day && !engaged &&
                                std::ranges::none_of(chokes, [&](const auto &lane) {
                                  return lane.breach && ai_battle_within(map, post.center, lane.cell, 2);
                                });
    if (!held_elsewhere && ai_battle_post_matches(post, unit, guard) && !rejected(unit.number,post.cell) &&
        steps_of(post.cell) != INT32_MAX && (!map.defense_core || steps_of(post.cell)<=map.defense_core) &&
        map.find(post.leader) && !owners[post.cell] && !ai_battle_cell_burning(map, post.cell) &&
        (!occupied[post.cell] || occupied[post.cell] == unit.number) &&
        (post.day == day || engaged ||
         (ai_battle_inner_line && post.day == day - 1 &&
          std::ranges::any_of(chokes, [&](const auto &lane) {
            return ai_battle_within(map, post.center, lane.cell, 2);
          })))) {
      if (battle_journal::decision)
        battle_journal::record(L"post_kept", [&](auto &o) {
          o << L" unit=" << +unit.number << L" cell=" << post.cell << L" assigned_day=" << post.day
            << L" engaged=" << engaged << L" breached=" << breached;
        });
      post.day = day;
      owners[post.cell] = unit.number;
      if (post.leader == unit.object)
        for (std::size_t k = 0; k < chokes.size(); ++k)
          if (chokes[k].cell == post.center)
            ++coverage[k];
      continue;
    }

    if (battle_journal::decision && post.unit)
      battle_journal::record(L"post_released", [&](auto &o) {
        o << L" unit=" << +unit.number << L" cell=" << post.cell << L" breach_elsewhere=" << held_elsewhere
          << L" engaged=" << engaged << L" old_day=" << post.day;
      });
    post = {};
    if (unit.commander)
      chief = &unit;
    else
      (ai_battle_is_archer(unit) ? archers : infantry).push_back(&unit);
  }

  std::vector<std::pair<const AiBattleUnit *, const AiBattleUnit *>> pairs;
  std::size_t foot = 0, bow = 0;
  while (foot < infantry.size() && bow < archers.size())
    pairs.emplace_back(infantry[foot++], archers[bow++]);
  for (; foot < infantry.size(); foot += 2)
    pairs.emplace_back(infantry[foot], foot + 1 < infantry.size() ? infantry[foot + 1] : nullptr);
  for (; bow < archers.size(); bow += 2)
    pairs.emplace_back(archers[bow], bow + 1 < archers.size() ? archers[bow + 1] : nullptr);

  // 이미 배정된 기병 대기 칸도 보호한다.
  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &unit = map.units[i];
    const auto &role = ai_battle_roles[unit.number - 1];
    if (unit.side != self.side || &unit == &self || role.unit != unit.object || role.model != unit.model ||
        ai_battle_commit_reserve || !ai_battle_is_cavalry(unit) || !role.fronting || role.target || role.day != day)
      continue;

    if (const int at = map.geometry->find(role.front); at >= 0)
      owners[at] = unit.number;
  }

  // 범위 전법으로 우리 두 부대 이상을 한 번에 깎은 적이 살아 있으면, 같은 거리의 칸 가운데 우리 부대와 덜 붙은
  // 칸을 고른다(12-11 시험: 적 1번의 전법 10·7·23 이 나란히 선 2~3부대를 한꺼번에 전멸시킴).
  std::vector<char> ally(cells.size());
  bool spread = map.threats.special_ready || !map.threats.casts.empty();

  for (std::size_t i = 0; i < map.unit_count; ++i) {
    const auto &unit = map.units[i];
    if (const int at = map.geometry->find(unit.position); at >= 0 && unit.side == self.side)
      ally[at] = 1;
    if (unit.side != self.side && tactic_area_session == battle_session_id && unit.number >= 1 &&
        unit.number <= tactic_area_casters.size() && tactic_area_casters[unit.number - 1])
      spread = true;
  }

  const auto crowd = [&](int cell, int number) {
    int count = 0;
    for (const int next : cells[cell].neighbors)
      if (next >= 0 && ((ally[next] && occupied[next] != number) || (owners[next] && owners[next] != number)))
        ++count;
    return count;
  };

  const auto free_cell = [&](int origin, int wanted, int number, int limit = INT32_MAX) {
    // Same ring and depth restrictions as before. Compare the future cluster
    // first, including a lead provisionally assigned before its rear partner.
    auto projected = spread ? ai_battle_spacing_board(map,self,day) : battle_journal::plan::Board{};
    projected.actor = number;
    if (spread && owners[origin]) {
      for (int i = 0; i < projected.count; ++i) {
        auto &u = projected.units[i];
        if (u.id == owners[origin] && ai_battle_posts[u.id-1].unit != map.units[i].object)
          u.reserved = cells[origin].point;
      }
    }

    const auto exposure = [&](int slot) {
      const auto group = battle_journal::plan::largest_cluster(projected,cells[slot].point,true);
      const auto danger = map.threats.evaluate_at(projected, cells[slot].point);
      const int adjacent = crowd(slot,number);
      const int water = map.threats.water_crowd(ai_battle_water(ai_battle_terrain(map,slot)),adjacent);

      return std::tuple{danger.key(), group.count, group.soldiers, water, adjacent,
                        map.threats.single_pressure(cells[slot].point)};
    };

    std::vector<int> ring{origin}, seen{origin};
    int best = -1;
    decltype(exposure(origin)) safest{};
    int last_radius = 3;

    for (int radius = 0; radius <= last_radius; ++radius) {
      for (const int cell : ring)
        if (!rejected(number,cell) && (!owners[cell] || owners[cell] == number) &&
            (!map.defense_core || steps_of(cell)<=map.defense_core) &&
            steps_of(cell) != INT32_MAX && !ai_battle_cell_burning(map, cell) &&
            // 도하구 칸에 땅 부대가 서면 배가 된다(12-10 화면). 도하구 길목은 그 뭍 쪽 칸에 선다.
            !(crossing &&
              (ai_battle_water(ai_battle_terrain(map, cell)) ||
                ai_battle_terrain(map, cell) == kAiBattleCrossingTerrain)) &&
            (!occupied[cell] || occupied[cell] == number) && steps_of(cell) > 0 &&
            steps_of(cell) < limit && (wanted < 0 || steps_of(cell) == wanted)) {
          if (auto *obs = battle_journal::Observation::active; obs && number == self.number)
            obs->add(ai_battle_inner_line ? battle_journal::plan::Task::regroup
              : battle_journal::plan::Task::front, cell);
          const auto risk = spread ? exposure(cell) : decltype(safest){};
          if (best < 0 || risk < safest ||
              (risk == safest && ai_battle_distance(cells[cell].point, cells[origin].point) <
                                  ai_battle_distance(cells[best].point, cells[origin].point))) {
            best = cell;
            safest = risk;
          }
        }

      // If the first ring is covered, also inspect its immediate alternatives
      // without relaxing the guard depth or the caller's rear limit.
      if (best >= 0 && radius < last_radius && std::get<0>(safest) != battle_journal::plan::Danger{}.key()) {
        last_radius = radius + 1;
      } else if (best >= 0) {
        if (auto *obs = battle_journal::Observation::active; obs)
          obs->preview_post(number, cells[best].point);
        if (battle_journal::decision)
          battle_journal::record(L"post", [&](auto &o) {
            o << L" unit=" << number << L" origin=" << origin << L" depth=" << wanted << L" radius=" << radius
              << L" checked=" << ring.size() << L" chosen=" << best << L" spread=" << spread << L" projected_units="
              << std::get<1>(safest) << L" projected_cluster=" << std::get<2>(safest) << L" tactic_hits="
              << std::get<0>(std::get<0>(std::get<0>(safest)));
          });
        return best;
      }

      std::vector<int> outer;
      for (const int cell : ring)
        for (const int next : cells[cell].neighbors)
          if (next >= 0 && std::ranges::find(seen, next) == seen.end()) {
            seen.push_back(next);
            outer.push_back(next);
          }

      ring = std::move(outer);
    }

    return -1;
  };

  // 지휘관은 빈 뒤 칸이 있는 짝에 넣고, 없으면 첫 짝의 뒤 칸을 받고 밀려난 부대가 새 짝을 이끈다.
  // 다른 부대가 이미 그날 자리를 받아 짝 목록이 비면, 뒤 칸이 빈 선두를 찾아 그 뒤에 붙는다
  // (12-10 시험: 혼자 짝의 선두가 되어 앞장섰다).
  if (chief) {
    const auto open = std::ranges::find_if(pairs, [](const auto &pair) { return !pair.second; });
    const AiBattlePost *anchor = nullptr;

    for (const auto &lead : ai_battle_posts) {
      const auto *owner = lead.unit ? map.find(lead.unit) : nullptr;
      if (anchor || !owner || owner->side != self.side || lead.guard != guard.building || lead.day != day ||
          lead.leader != lead.unit || lead.cell < 0 || lead.unit == chief->object)
        continue;
      if (std::ranges::none_of(ai_battle_posts, [&](const auto &other) {
            return other.leader == lead.unit && other.unit != lead.unit && other.day == day;
          }))
        anchor = &lead;
    }

    if (open != pairs.end())
      open->second = chief;
    else if (!pairs.empty())
      pairs.emplace_back(std::exchange(pairs.front().second, chief), nullptr);
    else if (anchor) {
      if (const int rear = free_cell(anchor->cell, -1, chief->number, steps_of(anchor->cell)); rear >= 0) {
        owners[rear] = chief->number;
        ai_battle_posts[chief->number - 1] = {
          chief->object, chief->model, guard.building, anchor->leader,
                                              day, depth, rear, anchor->center
        };
      }
    } else
      pairs.emplace_back(chief, nullptr);
  }

  int cell = -1;
  for (std::size_t index = 0; index < pairs.size() && !chokes.empty(); ++index) {
    const auto lane = std::min_element(coverage.begin(), coverage.end());
    const int choke_cell = chokes[lane - coverage.begin()].cell;
    ++*lane;
    const int number = pairs[index].first->number;

    // 도하구 길목은 깊이를 따지지 않고 도하구 바로 뒤 뭍 칸에 선다.
    int front = crossing ? -1 : free_cell(choke_cell, depth, number);
    if (front < 0)
      front = free_cell(choke_cell, -1, number);
    if (front < 0)
      continue;

    owners[front] = number;
    int rear = -1;
    if (const auto *partner = pairs[index].second) {
      const int limit =
          ai_battle_is_archer(*partner) || partner->commander ? std::min(depth, steps_of(front)) : INT32_MAX;
      rear = crossing ? -1 : free_cell(front, limit == INT32_MAX ? depth : limit - 1, partner->number, limit);
      if (rear < 0)
        rear = free_cell(front, -1, partner->number, limit);
      if (rear >= 0)
        owners[rear] = partner->number;
    }

    const auto remember = [&](const AiBattleUnit &unit, int slot) {
      ai_battle_posts[unit.number - 1] = {
        unit.object, unit.model, guard.building, pairs[index].first->object,
                                         day, depth, slot, choke_cell
      };
    };

    remember(*pairs[index].first, front);
    if (rear >= 0)
      remember(*pairs[index].second, rear);
  }

  if (!chokes.empty()) {
    std::wstring lanes;
    for (std::size_t k = 0; k < chokes.size(); ++k) {
      const auto &point = cells[chokes[k].cell].point;
      lanes += L" / " + std::to_wstring(point.x) + L","
          + std::to_wstring(point.y) + (chokes[k].breach ? L" 돌파" : L"") +
               L" 전력 " + std::to_wstring(chokes[k].weight) + L" 배정 " + std::to_wstring(coverage[k]) + L" 적";
      for (const int enemy : chokes[k].enemies)
        lanes += L" " + std::to_wstring(enemy);
    }

    ai_battle_diag(L"길목 판단 " + std::to_wstring(day) + L"일 깊이 " + std::to_wstring(depth) +
                   (spread ? L" 범위 전법 경계(간격 벌림)" : L"") + lanes);
  }

  if (battle_journal::decision) {
    battle_journal::record(L"lanes", [&](auto &o) {
      o << L" depth=" << depth << L" spread=" << spread << L" crossing=" << crossing
        << L" lanes=" << chokes.size() << L" paired=" << pairs.size();
      for (std::size_t k = 0; k < chokes.size(); ++k)
        o << L" lane=" << chokes[k].cell << L',' << chokes[k].weight << L',' << coverage[k] << L',' << chokes[k].breach;
    });
  }

  if (pack) {
    if (chokes.empty())
      return false;

    // 가장 센 길목 두 걸음 뒤에 기병 대기 칸을 한 부대씩 배정한다.
    const int origin = chokes.front().cell;
    cell = free_cell(origin, depth - 2, self.number);
    if (cell < 0)
      cell = free_cell(origin, depth - 1, self.number);
    if (cell < 0)
      return false;

    owners[cell] = self.number;
    out = line_center = cells[cell].point;
    detail = L"기병 대기";

    return true;
  }

  auto &post = ai_battle_posts[self.number - 1];
  const bool assigned=ai_battle_post_matches(post,self,guard) && post.day==day && owners[post.cell]==self.number;
  auto &ticket=ai_reassignments[self.number-1];
  const bool stalled=ticket.pending({self.number,self.object,self.model},guard.building,day);
  const bool regroup=operation.needs_rally();

  if (ai_battle_inner_line && (stalled || regroup) && !ai_battle_engaged(map,self,guard)) {
    const int planned=assigned ? post.cell : -1;
    const auto slot=ai_rally_slot(map,self,guard,day,planned,stalled ? ticket.released : -1,depth,regroup);
    if (battle_journal::decision && (stalled || slot.cell>=0))
      battle_journal::record(L"rally_plan",[&](auto &o) {
        o << L" unit=" << +self.number << L" day=" << day << L" stale=" << stalled
          << L" old=" << (stalled ? ticket.released : -1) << L" planned=" << planned
          << L" cell=" << slot.cell << L" anchor=" << slot.anchor << L" cost=" << slot.cost << L" rear=" << slot.rear;
        if (slot.cell>=0) o << L" to=" << cells[slot.cell].point.x << L',' << cells[slot.cell].point.y;
      });
    if (slot.cell>=0) {
      if (assigned) owners[planned]=0;
      owners[slot.cell]=self.number;
      post={self.object,self.model,guard.building,self.object,day,depth,slot.cell,slot.cell};
      map.rally_cell=slot.cell;
      out=line_center=cells[slot.cell].point;
      detail=L"근거리 전선";
      ticket={};

      return true;
    }

    // 재집결할 곳이 성 뒤뿐이면 물러서지 않고 성 주변 적을 친다(호출한 쪽이 최후의 저항으로 처리).
    // 오늘 받은 길목 자리가 있으면 그 자리가 먼저다(아래에서 그 칸으로 간다).
    if (slot.rear && !assigned) {
      ticket={};
      map.last_stand=true;
      return false;
    }

    if (stalled && assigned && !battle_journal::plan::same(self.position,cells[planned].point)) {
      owners[planned]=0;
      post={};
      return false;
    }
  }

  if (!assigned) return false;

  out = cells[post.cell].point;
  line_center = cells[post.center].point;
  // The live free_cell() stops at the first nonempty ring and may not run at
  // all for a kept post. Compare adjacent cells within one step of its depth independently.
  // Only use cached routes and terrain already available to this decision.
  if (auto *obs = battle_journal::Observation::active; (obs || !map.threats.casts.empty()) && !self.stuck()) {
    const auto board = ai_battle_spacing_board(map, self, day);
    auto best = map.threats.evaluate_at(board, out);
    int alternative = -1;

    const auto land = [&](int cell) {
      const int t = ai_battle_terrain(map,cell);
      return !ai_battle_water(t) && t != kAiBattleCrossingTerrain;
    };

    const int depth_here = steps_of(post.cell);
    for (const int cell : cells[post.cell].neighbors) {
      if (cell < 0) continue;

      const auto point = cells[cell].point;
      const auto cost = map.routes[self.number - 1].value(cell,false);
      const auto gap = battle_journal::plan::distance(point,line_center);
      const char *why = nullptr;

      // 같은 깊이만 보면 길목 근처엔 후보가 거의 없었다(12-13 시험: 109칸 중 88칸 제외). 한 걸음 앞뒤까지 본다.
      if (depth_here == INT32_MAX || steps_of(cell) == INT32_MAX || steps_of(cell) <= 0 ||
          std::abs(steps_of(cell) - depth_here) > 1)
        why = "depth";
      else if (rejected(self.number,cell)) why = "rejected_today";
      else if (gap > (post.leader == self.object ? 1 : 2)) why = "lane_gap";
      else if (owners[cell] && owners[cell] != self.number) why = "reserved";
      else if (occupied[cell] && occupied[cell] != self.number) why = "occupied";
      else if (cost == INT32_MAX || cost > self.movement) why = "unreachable";
      else if (!land(cell) || !land(post.cell)) why = "water_or_crossing";
      else if (ai_battle_cell_burning(map,cell)) why = "fire";
      if (why) {
        if (obs)
          battle_journal::record(L"spacing_rejected",
                                 [&](auto &o) { o << L" cell=" << point.x << L',' << point.y << L" reason=" << why; });
      } else {
        if (obs)
          obs->add(ai_battle_inner_line ? battle_journal::plan::Task::regroup : battle_journal::plan::Task::front, cell,
                   0, cost, true);
        if (best.shared()) {
          const auto exposure = map.threats.evaluate_at(board, point);
          if (exposure.key() < best.key() && !battle_journal::plan::crowd_at(board, point).conflict) {
            best = exposure;
            alternative = cell;
          }
        }
      }
    }

    if (alternative >= 0) {
      if (obs)
        battle_journal::record(L"tactic_post", [&](auto &o) {
          o << L" unit=" << +self.number << L" from=" << post.cell << L" to=" << alternative << L" hits="
            << best.now.count << L" projected=" << best.next.count;
        });
      owners[post.cell] = 0;
      owners[alternative] = self.number;
      post.cell = alternative;
      out = cells[alternative].point;
    }
  }

  const auto *leader = map.find(post.leader);
  detail = (ai_battle_terrain(map, post.center) == kAiBattleCrossingTerrain ? L"도하구 길목 "
      : L"길목 중심 ") + ai_battle_xy(line_center) + L" 선두 " + std::to_wstring(leader ? leader->number : 0) +
           (post.leader == self.object ? L" 앞" : L" 뒤") + L" 깊이 " + std::to_wstring(depth);
  return true;
}

int ai_battle_pack_size(const AiBattleMap &map, std::uint8_t side, const void *reserve, const void *second) {
  int count = 0;
  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    count += unit.side == side && unit.automatic && !unit.commander && &unit != reserve && &unit != second &&
             ai_battle_is_cavalry(unit) && !ai_raid_member(unit,native_field<int>(map.root,0x28));
  }

  return count;
}

// 1496DE0 은 둘째 인자의 (+8 → +0x48) 좌표를 기동 목적지로 복사한다. 좌표만 담은 자리로 칸을 지정한다.
bool ai_battle_march(void *context, AiBattlePoint point) {
  struct Body { std::byte pad[0x48]; AiBattlePoint point; } body{};
  body.point = point;
  struct Holder { void *unused, *body; } holder{nullptr, &body};
  const auto result =
      reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496DE0)(context, &holder);
  if (ai_battle_map && ai_battle_map->trace_id)
    ai_battle_trace(*ai_battle_map, L"목표 지정 " + ai_battle_xy(point) + L" 반환 " +
                    std::to_wstring(static_cast<std::uint8_t>(result)));

  return static_cast<std::uint8_t>(result) != 0;
}

// 첫날 외곽 거점 수비대 편성(정책 25). 원작은 전투마다 외곽 거점(요새·관문)에 수비대를 둘 때도, 전원을 성에
// 둘 때도 있다(12-11 같은 전장 세 판). 켜면 1일째에 성 수비대 일부를 원작 수비 지정 함수 1496EB0 으로 외곽
// 거점 수비로 바꾼다(방침 3, 두뇌 +0x88 = 거점 +0x34). 이후는 원작·우리 수비 판단을 그대로 받는다.
// 원작은 설정 +0x1894(매개변수 7, 기본 5턴)부터 주변에 적 없는 외곽 수비대를 본진으로 되돌린다.
std::atomic_bool ai_battle_outposts_enabled{false};
// 외곽 거점 하나마다 채울 우리 전력의 몫(%). 성에는 지휘관 말고도 이만큼의 부대 수를 남긴다.
constexpr std::int64_t ai_battle_outpost_share = 30;
constexpr int ai_battle_outpost_keep = 2;
std::array<void *, 60> ai_battle_outpost_plan{};
const void *ai_battle_outpost_root = nullptr;

void ai_battle_plan_outposts(const AiBattleMap &map) {
  if (ai_battle_outpost_root == map.root)
    return;

  ai_battle_outpost_root = map.root;
  ai_battle_outpost_plan = {};
  const AiBattleRegion *castle = nullptr;
  std::vector<const AiBattleRegion *> outposts;

  for (std::size_t index = 0; index < map.region_count; ++index) {
    const auto &region = map.regions[index];
    if (region.side != map.side)
      continue;
    if (region.kind == 1)
      castle = &region;
    else if (region.kind != 4)
      outposts.push_back(&region);
  }

  if (!castle || outposts.empty())
    return;

  std::int64_t total = 0;
  std::vector<const AiBattleUnit *> castle_guards;

  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    if (unit.side != map.side || !unit.automatic)
      continue;

    total += unit.strength;
    if (unit.guarding && !unit.commander && ai_battle_distance(unit.guard_position, castle->center) == 0)
      castle_guards.push_back(&unit);
  }

  int left = static_cast<int>(castle_guards.size());
  for (const auto *outpost : outposts) {
    std::int64_t held = 0;
    for (std::size_t index = 0; index < map.unit_count; ++index) {
      const auto &unit = map.units[index];
      if (unit.side == map.side && unit.guarding && ai_battle_distance(unit.guard_position, outpost->center) == 0)
        held += unit.strength;
    }

    std::ranges::sort(castle_guards, {}, [&](const AiBattleUnit *unit) {
      return ai_battle_distance(unit->position, outpost->center);
    });
    std::wstring sent;

    for (const auto *unit : castle_guards) {
      if (held * 100 >= total * ai_battle_outpost_share || left <= ai_battle_outpost_keep)
        break;
      if (ai_battle_outpost_plan[unit->number - 1])
        continue;

      ai_battle_outpost_plan[unit->number - 1] = outpost->building;
      held += unit->strength;
      --left;
      sent += L" " + std::to_wstring(unit->number);
    }

    log_trait(L"전장 외곽 거점 수비 편성 " + std::to_wstring(outpost->center.x) + L"," +
              std::to_wstring(outpost->center.y) + L" 종류 " + std::to_wstring(outpost->kind) + L" 부대" +
              (sent.empty() ? L" 없음" : sent) + L" 전력 " + std::to_wstring(held) + L"/" + std::to_wstring(total));
  }
}

// Plan with visible units only. Predictions for another helper are
// tentative until its own brain supplies the actual movement table.
battle_journal::plan::Identity ai_identity(const AiBattleUnit &u) {
  return {u.number,u.object,u.model};
}

void ai_sync_relief(const AiBattleMap &map, int day) {
  namespace plan = battle_journal::plan;
  ai_battle_relief_book.advance(day,map.full_sight);

  const auto living = [&](plan::Identity id) -> const AiBattleUnit * {
    for (std::size_t k=0; k<map.unit_count; ++k)
      if (const auto &u = map.units[k]; u.side == map.side && u.soldiers && ai_identity(u) == id) return &u;
    return nullptr;
  };

  for (auto &job : ai_battle_relief_book.jobs) {
    if (!job.target.id) continue;

    const auto *helper = living(job.helper), *target = living(job.target);
    if (!helper || !target || helper->stuck()) {
      job = {};
      continue;
    }

    if (job.accepted && !job.arrived && map.geometry->find(helper->position) == job.step) {
      job.arrived = true;
      battle_journal::record(L"relief_arrival",[&](auto &o) {
        o << L" helper=" << job.helper.id << L" ally=" << job.target.id << L" day=" << day
          << L" adjacent=" << (plan::distance(helper->position,target->position) == 1);
      });
    }
  }
}

int ai_choose_relief(AiBattleMap &map, const AiBattleUnit &actor, const AiBattleRegion &guard,
                     const AiBattleUnit *reserve, const AiBattleUnit *second, int day) {
  namespace plan = battle_journal::plan;
  const auto &geo = *map.geometry;
  const bool inner = map.relief_depth > 0;
  auto &book = ai_battle_relief_book;
  auto &mine = book.jobs[actor.number];
  map.relief_reason = L"acted";
  if (book.acted[actor.number] == ai_identity(actor)) return -1;

  const auto eligible = [&](const AiBattleUnit &u) {
    if (u.side != actor.side || !u.automatic || !u.soldiers || u.stuck() || u.commander ||
        &u == reserve || &u == second || u.movement <= 0 || u.strength <= 0 ||
        book.acted[u.number] == ai_identity(u) || ai_raid_member(u,day)) return false;

    const auto &r = ai_battle_roles[u.number-1];
    const bool live = r.unit == u.object && r.model == u.model;
    if (!(u.guarding && plan::same(u.guard_position,guard.center)) && !(live && r.guard == guard.building))
        return false;
    if (live && (r.target || r.chase || r.raid || r.approved_day == day ||
        (r.day == day && !plan::same(r.day_position,u.position)))) return false;

    const int at = geo.find(u.position);
    if (at < 0 || ai_battle_cell_burning(map,at) || ai_battle_engaged(map,u,guard) ||
        std::ranges::find(ai_battle_stranded_units,u.object) != ai_battle_stranded_units.end()) return false;

    for (std::size_t i=0; i<map.unit_count; ++i)
      if (map.units[i].side != u.side && plan::distance(u.position,map.units[i].position) == 1) return false;
    return true;
  };

  if (!eligible(actor)) {
    map.relief_reason = actor.commander ? L"commander" : actor.stuck() ? L"stuck" : L"ineligible";
    if (!mine.accepted) mine = {};
    return -1;
  }

  auto board = ai_battle_spacing_board(map,actor,day);
  // Count real defenders and accepted moves only. An unvisited formation
  // post provides no support and cannot hide a threatened unit.
  board.actor = 0;
  std::array<const AiBattleUnit *,61> units{};

  for (std::size_t i=0;i<map.unit_count;++i) {
    const auto &u = map.units[i];
    units[u.number] = &u;
    const auto &r = ai_battle_roles[u.number-1];
    auto &v = board.units[i];
    if (v.ally && !(r.unit == u.object && r.model == u.model && r.approved_day == day &&
                    plan::same(r.approved_from,u.position))) v.reserved = {-1,-1};
  }

  std::vector<plan::GuardNeed> needs;
  for (int i=0; i<board.count; ++i) {
    // Keep today's team together after the first helper arrives. Count
    // accepted helpers below, not once in the baseline and again as bids.
    auto need = plan::guard_need(board,board.units[i]);
    if (!need.enemy) continue;

    for (const auto &job : book.jobs) {
      if (!job.accepted || job.target.id != need.ally) continue;

      const auto &helper = *units[job.helper.id];
      const auto &r = ai_battle_roles[job.helper.id-1];
      const bool pending = r.unit == helper.object && r.model == helper.model && r.approved_day == day &&
                           plan::same(r.approved_from,helper.position);
      const auto pos = pending ? r.approved_to : helper.position;
      if (plan::distance(pos,board.units[i].at) == 1) need.own -= helper.strength;
    }

    if (need.urgent()) needs.push_back(need);
  }

  std::sort(needs.begin(),needs.end(),[](const auto &a,const auto &b){return a.precedes(b);});
  for (auto &job : book.jobs) {
    if (!job.target.id) continue;
    if (std::ranges::none_of(needs,[&](const auto &n){return n.ally == job.target.id;})) {
      battle_journal::record(L"relief_release",[&](auto &o){
        o << L" helper=" << job.helper.id << L" ally=" << job.target.id << L" reason=pressure_eased";
      });
      job = {};
    }
  }

  map.relief_reason = L"no_urgent_ally";
  if (needs.empty()) return -1;

  map.relief_reason = L"covered";
  bool sought = false, routed = false, dispatched = false;

  // Rebid unsent helpers. Keep confirmed orders, including arrivals, so
  // they cannot be promised again to a more distant crisis.
  for (auto &job : book.jobs)
    if (!job.accepted) job = {};
  for (const auto &need : needs) {
    const auto &ally = *units[need.ally];
    const auto target = ai_identity(ally);
    if (inner) {
      const auto &assigned_role = ai_battle_roles[ally.number-1];
      const bool same_guard = (ally.guarding && plan::same(ally.guard_position,guard.center)) ||
          (assigned_role.unit == ally.object && assigned_role.model == ally.model &&
            assigned_role.guard == guard.building);
      if (!same_guard || map.approach(map.guard_routes,ally.position,true) > map.relief_depth) {
        if (!sought) map.relief_reason = L"outside_line";
        continue;
      }
    }

    const auto goal = geo.find(ally.position);
    if (goal < 0) continue;

    std::int64_t assigned = 0;
    for (const auto &job : book.jobs)
      if (job.target == target && job.accepted) assigned += units[job.helper.id]->strength;
    if (5*(need.own+assigned) >= 6*need.enemy) continue;

    sought = true;
    std::vector<plan::ReliefBid> bids;

    for (std::size_t n=0; n<map.unit_count; ++n) {
      const auto &u = map.units[n];
      const auto id = ai_identity(u);
      if (!eligible(u) || !book.available(id,target) ||
          plan::distance(u.position,ally.position)>u.movement*2+1) continue;

      const int start = geo.find(u.position);
      const int depth = inner ? map.approach(map.guard_routes,u.position,true) : 0;
      const bool afloat = ai_battle_water(ai_battle_terrain(map,start));

      const auto compatible = [&](int i) {
        const int t = ai_battle_terrain(map,i);
        return t != kAiBattleCrossingTerrain && ai_battle_water(t) == afloat;
      };

      const auto can_attack = [&](AiBattlePoint at) {
        for (std::size_t k=0; k<map.unit_count; ++k) {
          const auto &e = map.units[k];
          if (e.side == actor.side || !e.soldiers || e.stuck() || plan::distance(e.position,ally.position)!=1) continue;

          const int cell = geo.find(e.position);
          if (cell >= 0 && (ai_battle_is_archer(u) || compatible(cell)) &&
              plan::distance(at,e.position) <= (ai_battle_is_archer(u) ? 2 : 1)) return true;
        }

        return false;
      };

      const auto costs = map.trace(u,u.position,u.movement*2,false,
                         map.held_routes[u.number-1].ready ? &map.held_routes[u.number-1] : nullptr);
      const auto view = ai_battle_spacing_board(map,u,day);

      const auto endpoint = [&](int i) {
        // Transit is allowed. Check both today's rest and tomorrow's goal.
        if (ai_battle_cell_burning(map,i)) return false;
        if (inner && (!plan::inner_support(depth,map.guard_routes.value(i,true),guard.core_radius,map.relief_depth) ||
            (i < static_cast<int>(map.front_owner.size()) && map.front_owner[i] && map.front_owner[i] != u.number)))
          return false;
        return !plan::crowd_at(view,geo.cells[i].point).conflict &&
               !map.threats.evaluate_at(view,geo.cells[i].point).shared();
      };

      const auto paths = plan::relief_paths(geo,start,u.movement,[&](int from,int i) {
        const auto it = costs.nodes.find(i);
        if (it == costs.nodes.end() || it->second.terrain < 0 || it->second.terrain >= 255 ||
            !compatible(i) || ai_battle_crosses_bank(map,from,i) ||
            native_field<void *>(geo.source.tile(i),0x18) || book.reserved(i,u.number)) return 0;
        return std::max(1,it->second.terrain);
      },[&](int i) {
        for (std::size_t k=0; k<map.unit_count; ++k)
          if (map.units[k].side != u.side && plan::distance(geo.cells[i].point,map.units[k].position)==1) return true;
        return false;
      },endpoint);
      // Require a reachable neighbor of the ally. A melee helper must be
      // able to meet a hostile there or on a separate legal attack cell.
      bool reaches_ally = false, attack = false;
      std::vector<plan::ReliefBid> options;

      for (int i=0; i<static_cast<int>(paths.size()); ++i) {
        const auto path = paths[i];
        if (path.step < 0) continue;

        const auto at = geo.cells[i].point;
        const int gap = plan::distance(at,ally.position);
        if (gap > 2 || !endpoint(i)) continue;

        const bool strike = can_attack(at);
        if (inner && (gap != 1 || !strike || path.step != i || path.cost > u.movement)) continue;
        if (!strike && gap != 1) continue;

        reaches_ally |= gap == 1;
        attack |= strike;
        options.push_back({id,u.strength,path.cost,path.step,i});
      }

      if (reaches_ally && attack) {
        const bool immediate = std::ranges::any_of(options,[&](const auto &o){
          return o.cost <= u.movement && can_attack(geo.cells[o.goal].point);
        });
        for (const auto &o : options)
          if (immediate ? o.cost <= u.movement && can_attack(geo.cells[o.goal].point) :
              plan::distance(geo.cells[o.goal].point,ally.position)==1) bids.push_back(o);
      }
    }

    routed |= !bids.empty();
    if (!plan::assign_relief(book,need,target,bids,assigned)) continue;

    dispatched = true;
    if (mine.target == target) {
      map.relief_reason = inner ? L"inner_assigned" : L"assigned";
      battle_journal::record(L"relief_plan",[&](auto &o){
        o << L" helper=" << +actor.number << L" ally=" << need.ally << L" day=" << day << L" first=" << mine.first
          << L" own=" << need.own << L" enemy=" << need.enemy << L" step=" << mine.step << L" goal=" << mine.goal
          << L" inner_depth=" << map.relief_depth;
      });
      return mine.step;
    }
  }

  if (sought) map.relief_reason = dispatched ? L"other_helper" : routed ? L"insufficient" : L"no_route";
  return -1;
}

std::uint64_t ai_battle_role(void *context) {
  const auto original = reinterpret_cast<decltype(&ai_battle_role)>(ai_battle_role_hook.original);
  auto *map = ai_battle_map;
  if (map && map->defender && map->context == context) {
    const auto &self = *map->find(map->actor);
    auto &previous = ai_battle_roles[self.number - 1];
    if (previous.unit == self.object && previous.model == self.model)
      previous.hold = false;
  }

  const auto result = original(context);
  if (!map || !map->defender || map->context != context)
    return result;

  if (map->trace_id)
    ai_battle_trace(*map, L"원본 역할 판단 직후");
  const auto &self = *map->find(map->actor);
  auto *obs = battle_journal::Observation::active;
  if (obs) {
    obs->begin_role();
    battle_journal::record(L"policy", [&](auto &o) {
      o << L" original_changed=" << +static_cast<std::uint8_t>(result)
        << L" outpost=" << ai_battle_outposts_enabled.load(std::memory_order_relaxed);
    });
  }

  auto &role = ai_battle_roles[self.number - 1];
  if (role.unit != self.object || role.model != self.model)
    role = {self.object, self.model};
  role.hold = false;
  role.can_cover = false;
  map->defense_core = 0;
  map->rally_cell = -1;
  map->last_stand = false;
  map->counter_cell_plus_one={};
  if (role.cover_day != native_field<int>(map->root, 0x28))
    role.covered = role.covered_model = nullptr;

  const bool was_raid = role.raid;
  role.raid = false;
  auto *brain = map->brain;
  const auto policy = native_field<std::uint8_t>(brain, 0x70) ? native_field<std::uint8_t>(brain, 0x60) : 0;
  const int diag_turn = native_field<int>(map->root, 0x28);
  map->relief_reason = L"policy";

  const auto note = [&](const std::wstring &what) {
    if (obs) battle_journal::record(L"role", [&](auto &o) { o << L" policy=" << +policy << L" " << what; });
    ai_battle_diag(L"수비 부대 " + std::to_wstring(self.number) + L" " + std::to_wstring(diag_turn) + L"일 " + what);
  };

  // 원본이 군량·본진 위협·기준점 상실로 역할을 바꾼 경우 그 결과를 우선한다.
  if (static_cast<std::uint8_t>(result)) {
    note(L"원본이 역할을 바꿈, 보강 안 함");
    role.fronting = false;
    role.guard = role.target = role.chase = nullptr;
    role.hold = false;

    return result;
  }

  if (diag_turn == 1 && ai_battle_outposts_enabled.load(std::memory_order_relaxed)) {
    ai_battle_plan_outposts(*map);
    if (auto *outpost = ai_battle_outpost_plan[self.number - 1]; outpost && policy == 3) {
      ai_battle_outpost_plan[self.number - 1] = nullptr;
      reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496EB0)(context, outpost);
      note(L"외곽 거점 수비로 바꿈");
    }
  }

  if (policy == 1 && role.target &&
      ai_battle_distance(native_field<AiBattlePoint>(brain, 0x88), role.destination) != 0) {
    note(L"추격 지점이 바뀌어 역할 비움");
    role = {self.object, self.model};
    return result;
  }

  // 전선으로 보낸 부대는 기동 방침이므로 목적지가 우리가 준 전선 칸일 때만 이어서 판단한다.
  const bool fronting = policy == 1 && role.fronting && !role.target && role.guard &&
                        ai_battle_distance(native_field<AiBattlePoint>(brain, 0x88), role.front) == 0;
  if (!fronting)
    role.fronting = false;
  const bool tactics = ai_battle_tactics_enabled.load(std::memory_order_relaxed);
  const bool mobile = policy == 1 && !fronting && !role.target;

  // 기동 방침의 지휘관도 본진 빈틈·고립 강둑 판단은 받는다(12-10: 손량이 「보강 안 함」으로 원본 귀환).
  if (policy != 3 && !(policy == 1 && (!mobile || tactics))) {
    note(L"원본 역할 " + std::to_wstring(policy) + L", 보강 안 함");
    return result;
  }

  if (policy == 3) {
    role.guard = nullptr;
    const auto guard_position = native_field<AiBattlePoint>(brain, 0x88);
    for (std::size_t index = 0; index < map->region_count; ++index)
      if (map->regions[index].side == self.side &&
          ai_battle_distance(guard_position, map->regions[index].center) == 0)
        role.guard = map->regions[index].building;
  }

  const AiBattleRegion *guard = nullptr;
  for (std::size_t index = 0; index < map->region_count; ++index)
    if (map->regions[index].building == role.guard && map->regions[index].side == self.side)
      guard = &map->regions[index];

  // 수비 원군의 기동 목표는 건물이 아니다. 아군 성 또는 본진만 재편성 기준으로 삼는다.
  map->relief_reason = L"no_guard";
  if (!guard && mobile)
    for (std::size_t i = 0; i < map->region_count; ++i) {
      const auto &region = map->regions[i];
      if (region.side == self.side && (region.kind == 1 || region.kind == 4) &&
          (!guard || region.kind < guard->kind))
        guard = &region;
    }

  if (!guard) {
    note(L"원본 역할 " + std::to_wstring(policy) + L", 지킬 거점을 건물 목록에서 못 찾음");
    if (!role.target || static_cast<std::uint8_t>(reinterpret_cast<std::uint64_t (*)(void *)>(
                            native_ui_module + 0x14974C0)(context)))
      role = {self.object, self.model};

    return result;
  }

  // 우회 차단(이슈 28): 지키는 곳이 성이 아니고, 적이 이 부대보다 우리 성에 더 가까우면 그 길목은 이미
  // 뚫린 것이다. 성을 지키는 쪽으로 물러나 성 앞 전선을 잡는다. 날마다 다시 따지므로 적이 물러나면 돌아간다.
  bool bypassed = false;
  // 고립 강둑(이슈 28): 성과 땅으로 이어지지 않은 강둑의 수비대는 적 함대가 물길을 끊으면 갇힌다.
  // 원군을 뺀 수비군(원본 수비 위치가 있는 부대) 전력이 공격군의 70% 이상이면 그 강둑에 남아 강길을 막고,
  // 모자라면 적이 성에 더 가까워지기를 기다리지 않고 첫날부터 성 쪽으로 빠진다.
  bool hold_river = false, withdraw = false, stranded = false;
  if (guard->kind != 1)
    for (std::size_t index = 0; index < map->region_count; ++index) {
      const auto &castle = map->regions[index];
      if (castle.side != self.side || castle.kind != 1)
        continue;

      const auto &cells = map->geometry->cells;
      const int origin = map->geometry->find(castle.center), here = map->geometry->find(self.position);
      if (origin < 0 || here < 0)
        break;

      std::vector<char> bank(cells.size());
      std::vector<int> queue{origin};
      bank[origin] = 1;

      for (std::size_t head = 0; head < queue.size(); ++head)
        for (const int next : cells[queue[head]].neighbors)
          if (next >= 0 && !bank[next] && !ai_battle_water(ai_battle_terrain(*map, next))) {
            bank[next] = 1;
            queue.push_back(next);
          }

      if (bank[here])
        break;

      if (ai_battle_stranded_root != map->root) {
        ai_battle_stranded_root = map->root;
        ai_battle_stranded_units.clear();
      }

      // 한 번 남기로 한 부대는 그 전투 동안 남는다. 도하구에 올라 배가 된 뒤 다시 따지면 길이 열린 것처럼
      // 보여 판단이 뒤집혔다(12-10 시험: 손량이 도하구 칸에 갇힘).
      if (std::ranges::find(ai_battle_stranded_units, self.object) != ai_battle_stranded_units.end()) {
        stranded = true;
        note(L"고립 강둑: 남기로 한 부대");
        break;
      }

      std::int64_t city = 0, attackers = 0;
      for (std::size_t other = 0; other < map->unit_count; ++other) {
        const auto &unit = map->units[other];
        if (unit.side != self.side)
          attackers += unit.strength;
        else if (unit.guarding || ai_battle_roles[unit.number - 1].guard)
          city += unit.stuck() ? 0 : unit.strength;  // 성 쪽으로 돌린 뒤에는 원본 수비 위치가 지워지므로 우리 배정도 센다.
      }

      hold_river = city * 100 >= attackers * 70;
      // 빠지는 길이 적 배 옆 칸을 지나야만 하면 빠지지 않는다. 1일차에 함대가 가운데 도하구 앞을 막고 있는데
      // 그리로 셋이 몰려가 녹았다(12-10 시험). 그때는 이 강둑 거점을 지키고, 같은 강둑에 올 원군과 합류한다.
      std::vector<char> exposed(cells.size()), seen(cells.size());

      for (std::size_t other = 0; other < map->unit_count; ++other)
        if (const int at = map->geometry->find(map->units[other].position);
            at >= 0 && map->units[other].side != self.side) {
          exposed[at] = 1;
          for (const int next : cells[at].neighbors)
            if (next >= 0)
              exposed[next] = 1;
        }

      bool open = false;
      std::vector<int> path{here};
      seen[here] = 1;

      for (std::size_t head = 0; head < path.size() && !open; ++head) {
        open = bank[path[head]];
        for (const int next : cells[path[head]].neighbors)
          if (next >= 0 && !seen[next] && !exposed[next] && !ai_battle_crosses_bank(*map, path[head], next)) {
            seen[next] = 1;
            path.push_back(next);
          }
      }

      withdraw = !hold_river && open;
      stranded = !withdraw;
      if (stranded)
        ai_battle_stranded_units.push_back(self.object);
      note(L"고립 강둑: 수비군 " + std::to_wstring(city) + L" 공격군 " + std::to_wstring(attackers) +
           (hold_river ? L", 남아 강길을 막음" : open ? L", 성 쪽으로 미리 빠짐" : L", 빠질 길이 적에 막혀 남음"));
      break;
    }

  // Recheck the entire roster on each activation, including castle-side actors.
  const AiBattleRegion *home = nullptr;
  std::vector<char> castle_bank;

  for (std::size_t index = 0; index < map->region_count; ++index) {
    const auto &castle = map->regions[index];
    if (castle.side != self.side || castle.kind != 1)
      continue;

    const auto &cells = map->geometry->cells;
    const int origin = map->geometry->find(castle.center), here = map->geometry->find(self.position);
    if (origin < 0 || here < 0)
      break;

    auto &bank = castle_bank;
    bank.assign(cells.size(), 0);
    std::vector<int> queue{origin};
    bank[origin] = 1;

    for (std::size_t head = 0; head < queue.size(); ++head)
      for (const int next : cells[queue[head]].neighbors)
        if (next >= 0 && !bank[next] && !ai_battle_water(ai_battle_terrain(*map, next))) {
          bank[next] = 1;
          queue.push_back(next);
        }

    home = &castle;
    break;
  }

  bool recall = false, castle_urgent = false;
  if (home && tactics) {
    namespace plan = battle_journal::plan;
    const auto &geo = *map->geometry;
    const auto home_steps = ai_battle_crossing_steps(*map,geo.find(home->center));

    for (std::size_t i=0;i<map->unit_count;++i) {
      const auto &u = map->units[i];
      const int at = geo.find(u.position);
      if (u.side!=self.side && u.soldiers && at>=0 && home_steps[at]<=home->core_radius+1) {
        recall = true;
        castle_urgent |= home_steps[at]<=home->core_radius;
      }
    }

    for (std::size_t index=0;index<map->region_count;++index) {
      const auto &camp = map->regions[index];
      if (camp.side==self.side || camp.kind!=4) continue;

      const int center = geo.find(camp.center);
      if (center<0) break;

      const auto steps = ai_battle_crossing_steps(*map,center);
      auto &raid = ai_raid_plan;
      std::vector<plan::RaidBid> bids;

      for (std::size_t i=0;i<map->unit_count;++i) {
        const auto &u = map->units[i];
        const int at = geo.find(u.position);
        if (!u.soldiers || at<0) continue;

        if (u.side!=self.side) {
          bids.push_back({ai_identity(u),steps[at],u.strength,true,false});
          continue;
        }

        if (!u.automatic || u.stuck() || !u.number || u.number>60 || home_steps[at]==INT32_MAX) continue;

        const auto &r = ai_battle_roles[u.number-1];
        const auto &book = ai_battle_relief_book;
        const auto id = ai_identity(u);
        const bool continuing = raid.day==diag_turn && raid.slot(id)>=0;
        const bool busy = (r.unit==u.object && r.model==u.model && (r.target || r.chase)) ||
            (book.day==diag_turn && (book.jobs[u.number].helper==id || (!continuing && book.acted[u.number]==id)));
        bool allow = (u.guarding || u.mobile || u.object==self.object) && !u.commander && !castle_bank[at] && !busy &&
            u.movement>0 && !ai_battle_cell_burning(*map,at);
        for (std::size_t k=0;allow && k<map->unit_count;++k)
          if (map->units[k].side!=u.side && plan::distance(u.position,map->units[k].position)<=1) allow=false;
        bids.push_back({id,steps[at],u.strength,false,allow});
      }

      raid.update(diag_turn,camp.building,recall,bids);
      // Reserve two distinct dry, empty approaches before committing either march.
      for (int k=0;k<raid.count;++k) {
        const auto &member=raid.members[k];
        auto available=[&](int cell) {
          if (cell<0 || (k && raid.goals[0]==cell) || steps[cell]==INT32_MAX) return false;

          const int terrain=ai_battle_terrain(*map,cell);
          auto *occupant=native_field<void *>(geo.source.tile(cell),0x18);
          return terrain && !ai_battle_water(terrain) && terrain!=kAiBattleCrossingTerrain &&
              (!occupant || occupant==member.object) && !ai_battle_cell_burning(*map,cell) &&
              !ai_battle_relief_book.reserved(cell,member.id) &&
              (cell>=int(map->front_owner.size()) || !map->front_owner[cell] || map->front_owner[cell]==member.id);
        };

        if (available(raid.goals[k])) continue;

        int best=-1;
        for (int cell:geo.cells[center].neighbors)
          if (available(cell) && (best<0 || steps[cell]<steps[best])) best=cell;
        if (best<0) {
          raid.kept+=raid.count;
          raid.count=0;
          raid.reserve+=raid.sent;
          raid.sent=0;
          raid.reason=L"no_goal";
          break;
        }

        raid.goals[k]=best;
      }

      const int slot=raid.slot(ai_identity(self));
      if (obs) battle_journal::record(L"raid_check",[&](auto &o){
        o << L" day=" << diag_turn << L" unit=" << +self.number << L" reason=" << raid.reason
          << L" count=" << raid.count << L" slot=" << slot << L" kept=" << raid.kept
          << L" sent=" << raid.sent << L" reserve=" << raid.reserve << L" defenders=" << raid.opposition
          << L" first=" << (raid.count ? raid.members[0].id : 0) << L" second="
          << (raid.count==2 ? raid.members[1].id : 0);
      });
      if (slot<0) break;

      const auto point=geo.cells[raid.goals[slot]].point;
      const bool arrived=plan::same(point,self.position);
      if (!arrived) {
        ai_battle_march(context,point);
        if (!plan::same(native_field<AiBattlePoint>(brain,0x88),point)) {
          raid.count=0;
          raid.reason=L"march_failed";
          if (obs) battle_journal::record(L"raid_cancel",[&](auto &o){
            o << L" reason=march_failed unit=" << +self.number;
          });
          break;
        }
      }

      ai_battle_posts[self.number-1]={};
      role.guard=guard->building;
      role.target=role.chase=nullptr;
      role.fronting=role.raid=true;
      role.front=role.front_center=point;
      map->relief_reason=L"raid";
      if (obs) battle_journal::record(L"raid",[&](auto &o){
        o << L" cell=" << point.x << L',' << point.y << L" defenders=" << raid.opposition
          << L" day=" << diag_turn << L" unit=" << +self.number << L" slot=" << slot << L" arrived=" << arrived;
      });

      return result;
    }
  }

  if (home && (recall || (was_raid && fronting))) {
    // A raid recall is not a bypass for every existing defender.
    bypassed=guard!=home || (was_raid && fronting);
    guard=home;
    stranded=false;
    if (was_raid && fronting) {
      reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496EB0)(context,home->building);
      role={self.object,self.model};
    }

    role.guard=home->building;
  }

  if (guard->kind != 1 && !stranded)
    for (std::size_t index = 0; index < map->region_count; ++index) {
      const auto &castle = map->regions[index];
      if (castle.side != self.side || castle.kind != 1)
        continue;

      // 물↔땅은 도하구로만 넘어가는 원작 규칙으로 센다. 강에 뜬 배가 강둑 너머 성까지 곧장 가는 것으로
      // 재면 적이 실제보다 가깝게 나와 길목을 너무 일찍 버렸다(12-10 시험).
      const auto castle_steps = ai_battle_crossing_steps(*map, map->geometry->find(castle.center));
      const auto steps_at = [&](AiBattlePoint point) {
        const int at = map->geometry->find(point);
        return at < 0 ? INT32_MAX : castle_steps[at];
      };

      const int own_steps = steps_at(self.position);
      int enemy_steps = INT32_MAX;
      for (std::size_t other = 0; other < map->unit_count; ++other)
        if (map->units[other].side != self.side)
          enemy_steps = std::min(enemy_steps, steps_at(map->units[other].position));
      if (own_steps == INT32_MAX || (!withdraw && enemy_steps >= own_steps))
        continue;

      note(L"우회 차단: 적이 성까지 " + std::to_wstring(enemy_steps) + L"걸음, 이 부대 " +
           std::to_wstring(own_steps) + L"걸음, 성 수비로 물러남");
      guard = &castle;
      role.guard = castle.building;
      bypassed = true;
      break;
    }

  map->guard_routes = map->trace(self, guard->center,
                                std::max(guard->intercept_radius, self.movement * 2), true);
  if (map->approach(map->guard_routes, self.position, true) == INT32_MAX) {
    map->relief_reason = L"guard_route";
    note(L"거점까지 경로 확인 실패, 원본 판단 유지");
    role = {self.object, self.model};

    return result;
  }

  const AiBattleUnit *reserve = nullptr, *second = nullptr;
  std::vector<const AiBattleUnit *> candidates;
  std::int64_t remaining = 0;

  for (std::size_t index = 0; index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    if (!ai_guard_duty(unit,*guard,diag_turn) ||
        map->approach(map->guard_routes,unit.position,true)>guard->core_radius)
      continue;

    if (unit.object != self.object)
      remaining += unit.strength;
    // 지휘관은 예비로 거점에 남기지 않는다. 혼자 남아 지켜봤자 소용없고 전선 뒤 칸으로 함께 간다(12-10).
    if (!unit.commander && (!reserve || unit.strength > reserve->strength))
      reserve = &unit;
    candidates.push_back(&unit);
  }

  // 거점 핵심 반경 안에 수비대가 하나도 없으면 예비가 비어, 「예비 없으면 지킴」 때문에 전원이 거점에 묶였다
  // (12-11 시험: 수비 10부대가 성 5칸 밖에 배치되어 모두 지킴). 그때는 이 거점을 지키는 부대 가운데 거점에
  // 가장 가까운 부대(지휘관 제외)를 예비로 세우고 나머지는 풀어 준다.
  if (!reserve) {
    int closest = INT32_MAX;
    for (std::size_t index = 0; index < map->unit_count; ++index) {
      const auto &unit = map->units[index];
      if (unit.commander || !ai_guard_duty(unit,*guard,diag_turn)) continue;

      const int depth = map->approach(map->guard_routes, unit.position, true);
      if (depth < closest) {
        closest = depth;
        reserve = &unit;
      }
    }

    if (reserve)
      note(L"핵심 반경 안 수비 없음, 가장 가까운 부대 " + std::to_wstring(reserve->number) + L" 예비 (거리 " +
           std::to_wstring(closest) + L")");
  }

  // 예비 말고도 가장 센 수비대 하나를 거점에 더 남긴다(2026-12-01 시험에서 성에 18060 만 남음).
  // 예비 다음으로 센 부대(지휘관 제외)를 고른다.
  for (const auto *unit : candidates)
    if (unit != reserve && !unit->commander && (!second || unit->strength > second->strength))
      second = unit;
  const auto danger = map->pressure(guard->center, 0, guard->core_radius + 2);

  // 전력 열세는 바깥 전선의 신규 출동만 제한한다.
  std::int64_t own_total = 0, enemy_total = 0;
  for (std::size_t index = 0; index < map->unit_count; ++index)
    if (!ai_raid_member(map->units[index],diag_turn))
      (map->units[index].side == self.side ? own_total : enemy_total) += map->units[index].strength;
  const bool outmatched = own_total * 100 < enemy_total * 60;
  if (outmatched)
    note(L"편제 부족 우리 " + std::to_wstring(own_total) + L" 적 " + std::to_wstring(enemy_total));

  // 전선 붕괴: 길목에 선 부대(기병 제외) 전력이 이번 전투 최고치의 60% 밑으로 떨어짐.
  // 돌파 또는 붕괴 시 거점별로 도착 여부를 추적하고 기동 부대와 예비를 함께 배치한다.
  auto &operation=ai_battle_operation(guard->building);
  auto &line=operation.live.line;
  battle_journal::plan::LinePower power{};
  ai_local_line(*map,*guard,diag_turn,power);

  bool landed=false;
  auto crossings=ai_battle_crossings(*map,self.side,*guard,landed);
  int arrived = 0, pending = 0;

  for (std::size_t index = 0; index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    const auto &assigned = ai_battle_roles[unit.number - 1];
    if (unit.side != self.side || !unit.automatic || ai_raid_member(unit,diag_turn))
      continue;

    const auto &post = ai_battle_posts[unit.number - 1];
    if (!ai_battle_is_cavalry(unit) && assigned.unit == unit.object && assigned.model == unit.model &&
        assigned.guard == guard->building && assigned.fronting && !assigned.raid && !assigned.chase &&
        !assigned.target) {
      const bool valid=post.unit==unit.object && post.model==unit.model && post.guard==guard->building &&
          ai_battle_keep_post(post.day,diag_turn,true) && post.cell>=0 &&
          post.cell<static_cast<int>(map->geometry->cells.size());
      const bool advancing=valid && assigned.approved_day==diag_turn && assigned.pursuit_day!=diag_turn &&
          battle_journal::plan::same(assigned.approved_from,unit.position);
      power.add(unit.strength,valid && map->geometry->find(unit.position)==post.cell,
                advancing,valid && post.leader==unit.object);
    }

    if (line.inner_depth && post.unit == unit.object && post.model == unit.model &&
        post.guard == guard->building && post.depth == line.inner_depth &&
        ai_battle_keep_post(post.day, diag_turn, true) && map->guard_routes.value(post.cell, true) != INT32_MAX) {
      if (map->geometry->find(unit.position) == post.cell)
        ++arrived;
      else
        ++pending;
    }
  }

  int nearest = INT32_MAX;
  for (std::size_t index = 0; index < map->unit_count; ++index)
    if (map->units[index].side != self.side)
      nearest = std::min(nearest, map->approach(map->guard_routes, map->units[index].position, true));
  const int outer_depth = std::max(guard->core_radius + 1, guard->intercept_radius - 2);
  const int previous_depth = line.inner_depth;

  // 우회 차단이면 적이 이미 우리보다 성에 가깝다. 도하구를 거친 걸음으로는 적이 멀어 보여도(강 위 함대)
  // 전선을 세운다. 안 그러면 성 수비로 돌린 부대가 강 건너에서 지킴으로 멈춘다(12-10 시험).
  const auto previous_phase=operation.phase;
  const bool critical=guard==home ? castle_urgent : nearest<=guard->core_radius;
  operation.update(diag_turn,map->full_sight,nearest,outer_depth,guard->core_radius,power,
                   power.moving>0,bypassed,critical);
  const bool ai_battle_inner_line=operation.inner();
  map->defense_core=operation.emergency() ? guard->core_radius : 0;
  if (obs) battle_journal::record(L"defense_phase",[&](auto &o){
    o << L" day=" << diag_turn << L" unit=" << +self.number << L" guard=" << guard->center.x << L',' << guard->center.y
      << L" from=" << battle_journal::plan::phase_name(previous_phase)
      << L" phase=" << battle_journal::plan::phase_name(operation.phase)
      << L" landed=" << landed << L" recall=" << recall << L" urgent=" << critical
      << L" bypass=" << bypassed << L" formed=" << operation.live.formed << L" nearest=" << nearest
      << L" assigned=" << power.assigned << L" arrived=" << power.arrived << L" moving=" << power.moving
      << L" unknown=" << power.unknown << L" peak=" << line.peak << L" depth=" << line.inner_depth
      << L" local_available=" << power.available << L" supported=" << power.supported
      << L" local_pct=" << operation.local_percent
      << L" recovery_peak=" << operation.recovery_peak << L" recovery_pct=" << operation.recovery_percent
      << L" recovery_day=" << operation.recovery_day << L" calm_since=" << operation.calm_since
      << L" baseline=" << operation.assigned_baseline.inner_depth
      << L" reserve=" << (reserve ? +reserve->number : 0) << L" second=" << (second ? +second->number : 0)
      << L" remaining=" << remaining;
  });

  if (mobile && !recall && !operation.emergency()) {
    if (!ai_battle_join_defense(policy, tactics, self.commander, ai_battle_inner_line)) {
      map->relief_reason = L"mobile";
      if (obs) battle_journal::record(L"keep_mobile", [&](auto &o) { o << L" inner=" << ai_battle_inner_line; });
      return result;
    }

    role.guard = guard->building;
    note(L"기동 부대 전선 재편성 합류");
  }

  if (ai_battle_inner_line) {
    role.chase = nullptr;
    if (previous_depth != line.inner_depth)
      arrived = pending = 0;
    note(L"내곽 전선 재정비 깊이 " + std::to_wstring(line.inner_depth) +
         L" 기존 배치 도착 " + std::to_wstring(arrived) + L" 이동 중 " + std::to_wstring(pending) +
         L" 가장 가까운 적 " + std::to_wstring(nearest));
  }

  const bool reserve_self = reserve == &self || second == &self;
  const bool contact = ai_battle_engaged(*map, self, *guard);
  const bool hold = !tactics ||
                    ai_battle_hold_reserve(ai_battle_inner_line, reserve != nullptr, reserve_self,
                                           outmatched, contact, remaining * 100 < danger * 115);
  role.hold = tactics && hold;
  role.can_cover = role.hold && !reserve_self && !self.commander && !ai_battle_inner_line && !bypassed &&
                   !contact &&
                   std::find(ai_battle_stranded_units.begin(), ai_battle_stranded_units.end(), self.object) ==
                       ai_battle_stranded_units.end();
  note(L"병종 " + std::to_wstring(self.troop) + L" 거점 종류 " + std::to_wstring(guard->kind) + L" 지킴 "
      + std::to_wstring(hold) + L" 위협 " +
       std::to_wstring(danger) + L" 남은 수비 " + std::to_wstring(remaining) + L" 지휘관 " +
       std::to_wstring(self.commander) + L" 예비 " + std::to_wstring(reserve ? reserve->number : 0) + L"·"
       + std::to_wstring(second ? second->number : 0) +
       L" 전술 " + std::to_wstring(ai_battle_tactics_enabled.load(std::memory_order_relaxed)) +
       L" 가까운 적 " + std::to_wstring(nearest) + L"/" + std::to_wstring(outer_depth) + L" 전선 " +
       std::to_wstring(power.arrived) + L"/" + std::to_wstring(line.peak));

  // 기병 무리: 따로 움직일 기병이 둘 이상일 때만 기병이 대열을 떠나 함께 추격한다.
  const bool pack =
      operation.allow_pack() && ai_battle_is_cavalry(self) && self.object != (reserve ? reserve->object : nullptr) &&
                    self.object != (second ? second->object : nullptr) &&
                    ai_battle_pack_size(*map, self.side, reserve, second) >= 2;
  // 무리 전력: 함께 움직이는 기병 전력의 합. 약한 기병도 무리 전체보다 약한 적이면 함께 친다.
  std::int64_t pack_strength = 0;

  for (std::size_t index = 0; pack && index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    if (unit.side == self.side && unit.automatic && !unit.commander && &unit != reserve && &unit != second &&
        ai_battle_is_cavalry(unit) && !ai_raid_member(unit,diag_turn))
      pack_strength += unit.strength;
  }

  int seen = 0, unreachable = 0, outnumbered = 0, outside = 0, too_far = 0;
  const auto &self_routes = map->unit_routes(self);
  const AiBattleUnit *chosen = nullptr;
  bool breakthrough = false, strike = false;

  // 점수는 거리 × 100 을 빼서 음수가 흔하다. 0에서 시작하면 거리 65 이상인 적은 늘 버려졌다.
  std::int64_t best = INT64_MIN;
  const int turn = native_field<int>(map->root, 0x28);
  if (role.day != turn) {
    role.day = turn;
    role.day_position = self.position;
  }

  role.approved_day = -1; // own next decision has a fresh position
  const bool fresh = ai_battle_distance(role.day_position, self.position) == 0;

  // Inner relief never sends a helper beyond the current line.
  // Under pressure only rotate within the core with another defender left.
  const bool threatened = remaining*100 < danger*115;
  map->relief_depth = operation.relief_radius(threatened,guard->core_radius);
  if (ai_battle_inner_line || previous_phase!=operation.phase || bypassed || threatened) {
    // Supersede unsent jobs. An accepted native move cannot be withdrawn.
    for (auto &job : ai_battle_relief_book.jobs)
      if (!job.accepted) job = {};
  }

  if (!fresh) map->relief_reason = L"moved";
  else if (bypassed) map->relief_reason = L"bypassed";
  else if (!reserve) map->relief_reason = L"no_reserve";
  else if (reserve_self) map->relief_reason = L"reserve";
  else if (contact) map->relief_reason = L"contact";
  else if (threatened && (!ai_battle_inner_line || !remaining || map->relief_depth <= 0))
    map->relief_reason = L"guard_danger";
  else if (tactics) {
    map->relief_cell = ai_choose_relief(*map,self,*guard,reserve,second,turn);
    if (map->relief_cell >= 0) {
      // One movement override, not a persistent change to PK's guard policy.
      role.hold = false;
      role.can_cover = false;
      return result;
    }
  }
  // 목표 옆 칸 가운데 이번 차례에 실제로 들어갈 수 있는 가장 싼 칸. 원본 이동 칸 표가 있으면 그것으로,
  // 없으면 우리 경로 계산으로 판정한다. 첫째는 칸 번호(-1 없음), 둘째는 걸음값.
  int native_cells = 0;
  int observed_cell = -1, observed_cost = -1;

  const auto attack_step = [&](const AiBattleUnit &enemy) -> std::pair<int, int> {
    std::pair<int, int> found{-1, INT32_MAX};
    const int at = map->geometry->find(enemy.position);
    if (at < 0)
      return found;
    for (const int next : map->geometry->cells[at].neighbors) {
      if (next < 0)
        continue;

      const auto point = map->geometry->cells[next].point;
      if (!ai_defense_step(*map,self,point)) continue;
      if (ai_battle_cell_burning(*map,next) && ai_battle_distance(point,self.position)) continue;

      int cost = ai_battle_distance(point, self.position) == 0 ? 0
          : ai_battle_native_reach(map->root, map->actor, point);
      if (cost < 0)
        cost = self_routes.value(next, false) <= self.movement ? self_routes.value(next, false) : 0;
      else
        ++native_cells;
      if ((cost > 0 || ai_battle_distance(point, self.position) == 0) && cost < found.second)
        found = {next, cost};
    }
    observed_cell = found.first;
    observed_cost = found.second;
    return found;
  };

  const bool engaged = !hold && contact;
  if (obs) obs->front(*guard,line,nearest,outer_depth,bypassed,pending != 0,hold,engaged,pack,reserve,second);

  const auto consider = [&](const AiBattleUnit &enemy, battle_journal::plan::Task task, std::int64_t score) {
    if (!obs) return;
    obs->add(task,observed_cell,enemy.number,observed_cost);
    battle_journal::record(L"target", [&](auto &o) {
      o << L" enemy=" << +enemy.number << L" score=" << score << L" previous_best=" << best
        << L" cell=" << observed_cell << L" cost=" << observed_cost;
    });
  };

  if (engaged)
    note(L"접전 대열 유지");
  if (!hold && !engaged) {
    for (std::size_t index = 0; index < map->unit_count; ++index) {
      const auto &enemy = map->units[index];
      if (enemy.side == self.side)
        continue;

      const auto reject = [&](const wchar_t *why) {
        if (obs) battle_journal::record(L"target_rejected", [&](auto &o) {
          o << L" enemy=" << +enemy.number << L" reason=" << why;
        });
      };

      if (role.failed_target == enemy.object && turn <= role.failed_turn + 2 &&
          ai_battle_distance(role.failed_position, enemy.position) == 0) {
        reject(L"recent_failure");
        continue;
      }

      ++seen;
      observed_cell = -1;
      observed_cost = -1;
      const int distance = map->approach(self_routes, enemy.position);

      if (distance == INT32_MAX) {
        reject(L"no_route");
        ++unreachable;
        continue;
      }

      // 기병 무리가 아닌 부대(대열의 보병, 내곽 전선으로 물러난 부대)는 멀리 쫓지 않되, 이번 차례에 옆 칸까지
      // 닿고 지원 전력이 밀리지 않는 적은 친다. 치고 빠지는 부대를 그냥 두던 것을 막는다(이슈 28).
      // This loop plans pursuit. Keep archers out of melee pursuit
      // while leaving their direct attacks to PK's current-cell list.
      if (!pack) {
        if (ai_battle_is_archer(self)) {
          if (obs)
            battle_journal::record(L"ranged_target", [&](auto &o) {
              o << L" enemy=" << +enemy.number << L" distance=" << ai_battle_distance(self.position, enemy.position)
                << L" evaluation=native_attack";
            });
          continue;
        }

        if (!fresh) {
          reject(L"moved");
          continue;
        }

        if (attack_step(enemy).first < 0) {
          reject(L"no_attack_cell");
          ++too_far;
          continue;
        }

        const auto own = map->support(enemy.position, self.side, reserve ? reserve->object : nullptr);
        const auto opposition = map->support(enemy.position, enemy.side);
        // 지원 전력이 적의 8할만 되어도 친다. 대열 옆에서 치는 것이라 같은 전력을 요구하면 거의 나가지 않았다.
        if (own * 100 < opposition * 80) {
          reject(L"support");
          ++outnumbered;
          continue;
        }

        const auto score = own * 1000 / std::max<std::int64_t>(opposition, 1) - distance * 10 +
                           (enemy.commander ? 2000 : 0) + (enemy.stuck() ? 1500
                             : 0) + (enemy.object == role.target ? 500 : 0);
        if (enemy.number && enemy.number<=map->counter_cell_plus_one.size())
          map->counter_cell_plus_one[enemy.number-1]=observed_cell+1;
        consider(enemy,battle_journal::plan::Task::counter,score);
        if (score > best) {
          best = score;
          chosen = &enemy;
          breakthrough = false;
          strike = true;
        }

        continue;
      }

      if (fresh && enemy.strength < pack_strength && attack_step(enemy).first >= 0) {
        const auto score = 100000 - enemy.strength * 1000 / std::max<std::int64_t>(pack_strength, 1) - distance * 10 +
                           (enemy.commander ? 2000 : 0) + (enemy.stuck() ? 1500 : 0) +
                           // 무리의 다른 기병이 오늘 고른 목표를 함께 친다.
                           (ai_battle_pack_turn == turn && ai_battle_pack_target == enemy.object ? 50000 : 0);
        consider(enemy,battle_journal::plan::Task::chase,score);
        if (score > best) {
          best = score;
          chosen = &enemy;
          breakthrough = false;
        }

        continue;
      }

      const auto own = map->support(enemy.position, self.side, reserve ? reserve->object : nullptr);
      const auto opposition = map->support(enemy.position, enemy.side);
      // 지원 전력이 적과 같기만 해도 나간다. 1.15배였을 때는 원군까지 붙어도 문턱을 못 넘어 요격이
      // 한 번도 나오지 않았다(2026-12-01 시험, 262898 대 기준 263115).
      if (own < opposition) {
        int helpers = 0;
        for (std::size_t other = 0; other < map->unit_count; ++other) {
          const auto &unit = map->units[other];
          if (unit.side == self.side && unit.object != (reserve ? reserve->object : nullptr) &&
              ai_battle_support_allowed(unit, enemy.position) &&
              ai_battle_distance(unit.position, enemy.position) <= unit.movement * 2 + 1 &&
              map->approach(map->unit_routes(unit), enemy.position) <= unit.movement * 2)
            ++helpers;
        }

        note(L"열세 목표 " + std::to_wstring(enemy.number) + L" 거리 " + std::to_wstring(distance) +
             L" 우리 지원 " + std::to_wstring(own) + L"(" + std::to_wstring(helpers) + L"부대) 적 지원 " +
             std::to_wstring(opposition) + L" 적 전력 " + std::to_wstring(enemy.strength) + L" 내 전력 " +
             std::to_wstring(self.strength) + L" 이동력 " + std::to_wstring(self.movement));
        reject(L"support");
        ++outnumbered;
        continue;
      }

      const bool can_break = own >= opposition * 2;
      const int depth = map->approach(map->guard_routes, enemy.position, true);
      // 요격은 연결된 거점 외곽, 돌파는 두 번의 이동 안에 도달하는 약한 적 집결점이다.
      if (depth == INT32_MAX || (!can_break && depth > guard->intercept_radius) ||
          (can_break && distance > self.movement * 2)) {
        reject(L"outside_zone");
        ++outside;
        continue;
      }

      auto score = own * 1000 / std::max<std::int64_t>(opposition, 1) +
                   self.strength * 1000 / std::max<std::int64_t>(enemy.strength, 1) - distance * 10;
      if (enemy.commander && enemy.strength < self.strength)
        score += 2000;
      if (ai_battle_distance(enemy.position, guard->center) <= guard->core_radius)
        score += 3000;
      if (enemy.object == role.target)
        score += 500;
      consider(enemy,battle_journal::plan::Task::intercept,score);

      if (score > best) {
        best = score;
        chosen = &enemy;
        breakthrough = can_break;
      }
    }
  }

  if (!hold)
    note(L"적 검토 " + std::to_wstring(seen) + L" 닿지 않음 " + std::to_wstring(unreachable) + L" 열세 " +
         std::to_wstring(outnumbered) + L" 구역 밖 " + std::to_wstring(outside) + L" 이번 차례 못 닿음 " +
         std::to_wstring(too_far) + L" 고름 " +
         std::to_wstring(chosen ? chosen->number : 0));
  std::wstring detail;
  if (chosen) {
    if (role.target != chosen->object || role.breakthrough != breakthrough)
      log_trait((breakthrough ? L"전장 돌파 부대 " : strike ? L"전장 반격 부대 " : pack ? L"전장 기병 추격 부대 "
        : L"전장 요격 부대 ") + std::to_wstring(self.number) +
                L" 목표 " + std::to_wstring(chosen->number) +
                L" 좌표 " + std::to_wstring(chosen->position.x) + L"," + std::to_wstring(chosen->position.y) +
                L" 구역 " + std::to_wstring(map->zone(chosen->position, self.side)) + L" 평가 "
                + std::to_wstring(best));
    // 기병 추격은 목표 옆 칸 가운데 이번 차례에 가장 싸게 닿는 칸을 직접 목적지로 준다.
    // 목표 부대를 넘기면 원본이 제 길로 가다 다른 적 옆에서 멈춰 그 적을 친다(12-01 시험).
    int attack_cell = -1;
    if ((pack || strike) && !breakthrough) {
      native_cells = 0;
      attack_cell = attack_step(*chosen).first;
      if (attack_cell >= 0)
        log_trait(L"전장 기병 추격 칸 부대 " + std::to_wstring(self.number) + L" → " +
                  std::to_wstring(map->geometry->cells[attack_cell].point.x) + L"," +
                  std::to_wstring(map->geometry->cells[attack_cell].point.y) + L" 판정 " +
                  (native_cells ? L"원본 이동표" : L"자체 경로"));
    }

    if (attack_cell >= 0)
      ai_battle_march(context, map->geometry->cells[attack_cell].point);
    else
      reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496DE0)(context, chosen->object);
    if (pack && !breakthrough) {
      ai_battle_pack_target = chosen->object;
      ai_battle_pack_turn = turn;
    }

    if (pack && !breakthrough && role.chase != chosen->object) {
      role.chase = chosen->object;
      role.chase_soldiers = chosen->soldiers;
      role.chase_number = chosen->number;
      role.chase_turn = turn;
      role.chase_from = self.position;
    }

    role.target = chosen->object;
    role.destination = attack_cell >= 0 ? map->geometry->cells[attack_cell].point : chosen->position;
    role.breakthrough = breakthrough;
    role.fronting = false;
  } else if (role.chase && role.chase_turn == turn && !hold) {
    // 추격하러 움직인 뒤의 판단: 그 날은 전선으로 되돌리지 않고 원본이 옆의 목표를 치게 둔다.
  } else if (AiBattlePoint front, center;
             !hold && ai_battle_front(*map, self, *guard, reserve, second, front, center, detail, pack,
               std::move(crossings))) {
    if (!role.fronting || ai_battle_distance(role.front, front) != 0) {
      ai_battle_march(context, front);
      log_trait(L"전장 전선 부대 " + std::to_wstring(self.number) + L" " + std::to_wstring(turn) + L"일 → " +
                std::to_wstring(front.x) + L"," + std::to_wstring(front.y) + L" " + detail);
    }

    role.target = nullptr;
    role.front = front;
    role.front_center = center;
    role.fronting = true;
    map->joining = ai_battle_inner_line && ai_battle_distance(self.position, front) != 0;
  } else if (const AiBattleUnit *last = map->last_stand ? ai_battle_last_stand_target(*map, self, *guard) : nullptr) {
    // 최후의 저항: 재집결 자리가 성 뒤뿐이다. 물러서지 않고 성 요격 구역 안의 적을 전력 비교 없이 친다.
    reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496DE0)(context, last->object);
    log_trait(L"전장 최후 저항 부대 " + std::to_wstring(self.number) + L" " + std::to_wstring(turn) + L"일 목표 " +
              std::to_wstring(last->number) + L" 좌표 " + ai_battle_xy(last->position));
    role.target = last->object;
    role.destination = last->position;
    role.breakthrough = false;
    role.fronting = false;
  } else if (role.target || role.fronting || mobile) {
    role.hold = tactics;
    reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496EB0)(context, guard->building);
    role.target = nullptr;
    role.fronting = false;
    log_trait(L"전장 판단 부대 " + std::to_wstring(self.number) + L" 거점 수비 복귀");
  }

  if (obs) {
    battle_journal::record(L"intent", [&](auto &o) {
      o << L" front=" << role.fronting << L" hold=" << role.hold << L" breakthrough=" << breakthrough
        << L" joining=" << map->joining << L" chase=" << (role.chase != nullptr) << L" target="
        << (chosen ? +chosen->number : 0) << L" best=" << (chosen ? best : 0);
    });
    obs->compare(role,strike,pack);
    // 시험 적용(12-13): 평가기가 같은 임무에서 더 안전한 분산 칸을 권고하면 그 칸으로 실제 배치를 옮긴다.
    // 평가기는 개발 모드에서만 돌므로 이 적용도 개발 모드에서만 일어난다.
    if (role.fronting && !role.target && map->rally_cell<0 && obs->has_alternative) {
      const auto to = obs->alternative.cell;
      const int cell = map->geometry->find(to);
      auto &post = ai_battle_posts[self.number - 1];
      const bool valid = cell >= 0 && post.unit == self.object && post.model == self.model &&
          post.day == turn && post.guard == role.guard && post.cell == map->geometry->find(role.front) &&
          post.cell >= 0 &&
          static_cast<std::size_t>(cell) < map->front_owner.size() &&
          (!map->front_owner[cell] || map->front_owner[cell] == self.number);
      const auto board = ai_battle_spacing_board(*map, self, turn);

      if (valid && map->threats.evaluate_at(board, to).key() > map->threats.evaluate_at(board, role.front).key()) {
        battle_journal::record(L"spacing_skipped", [](auto &o) { o << L" reason=tactic_exposure"; });
      } else if (valid && ai_battle_march(context, to)) {
        const auto from = role.front;
        if (static_cast<std::size_t>(post.cell) < map->front_owner.size() && map->front_owner[post.cell] == self.number)
          map->front_owner[post.cell] = 0;
        map->front_owner[cell] = self.number;
        post.cell = cell;
        role.front = to;
        map->joining = ai_battle_inner_line && !battle_journal::plan::same(self.position,to);
        obs->applied(from,post.guard);
        log_trait(L"전장 분산 적용 부대 " + std::to_wstring(self.number) + L" " + std::to_wstring(turn) + L"일 " +
                  ai_battle_xy(from) + L" → " + ai_battle_xy(to));
        battle_journal::record(L"spacing_applied", [&](auto &o) {
          o << L" unit=" << +self.number << L" from=" << from.x << L',' << from.y << L" to=" << to.x << L',' << to.y;
        });
      } else {
        if (valid) {
          role.rejected_post = cell;
          role.rejected_day = turn;
        }

        battle_journal::record(L"spacing_skipped", [&](auto &o) {
          o << L" unit=" << +self.number << L" reason=" << (valid ? "march_rejected" : "post_invalid");
        });
      }
    }

    if (role.fronting && !role.target)
      obs->preview_strikes(ai_battle_front_strike_reach,ai_battle_is_archer(self) ? 2 : 1);
  }

  return result;
}

std::uint64_t ai_battle_move(void *mover, const AiBattlePoint *destination) {
  namespace plan = battle_journal::plan;
  auto *map = ai_battle_map;
  const bool trace = map && map->trace_id && mover == static_cast<std::byte *>(map->brain) + 0xB8;
  if (trace && destination && !map->retry_move) {
    const auto &role = ai_battle_roles[map->find(map->actor)->number - 1];
    const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
    ai_battle_trace(*map, L"이동 요청 " + ai_battle_xy(*destination) + L" 호출 RVA " + std::to_wstring(caller) +
                    (role.fronting ? L" 전선 이동표 " +
                        std::to_wstring(ai_battle_native_reach(map->root, map->actor, role.front)) : L""));
  }

  auto *movement = map && mover == static_cast<std::byte *>(map->brain) + 0xB8
                       ? battle_journal::Observation::active : nullptr;
  if (movement) movement->strike = false;
  if (movement && destination)
    battle_journal::record(L"move_request", [&](auto &o) {
      o << L" cell=" << destination->x << L',' << destination->y << L" retry=" << map->retry_move;
    });

  const auto denied = [&](const wchar_t *why) -> std::uint64_t {
    if (map && mover == static_cast<std::byte *>(map->brain) + 0xB8 &&
        (!std::wcscmp(why, L"tactic_hold") || !std::wcscmp(why, L"guard_exposure") ||
         !std::wcscmp(why, L"guard_leash") || !std::wcscmp(why, L"area_no_step") || !std::wcscmp(why, L"area_hold")))
      map->blocked_for_safety = true;
    if (movement) battle_journal::record(L"move_blocked", [&](auto &o) { o << L" reason=" << why; });
    return 0;
  };

  const auto release_post = [&](const AiBattleUnit &u, int cell, const char *why) {
    auto &role = ai_battle_roles[u.number-1];
    auto &post = ai_battle_posts[u.number-1];
    if (cell < 0 || post.cell != cell || post.unit != u.object || post.model != u.model ||
        role.unit != u.object || role.model != u.model || role.guard != post.guard) return;

    role.rejected_day = native_field<int>(map->root,0x28);
    role.rejected_post = cell;
    if (static_cast<std::size_t>(cell) < map->front_owner.size() && map->front_owner[cell] == u.number)
      map->front_owner[cell] = 0;

    // Keep role.front until the next role pass recognizes the game's march
    // target. Clearing fronting here would strand a commander in mobile policy.
    post = {};
    if (movement) {
      battle_journal::close_assignment(u.number,why);
      battle_journal::record(L"post_retry", [&](auto &o) {
        o << L" unit=" << +u.number << L" cell=" << cell << L" reason=" << why << L" released=1";
      });
    }
  };

  const bool tactics = ai_battle_tactics_enabled.load(std::memory_order_relaxed);
  const bool automatic = map && tactics && map->automatic && destination &&
                         mover == static_cast<std::byte *>(map->brain) + 0xB8;
  const auto *moving_actor = automatic ? map->find(map->actor) : nullptr;
  const bool escaping = moving_actor && ai_battle_cell_burning(*map,map->geometry->find(moving_actor->position));
  enum class Dispatch { ordinary, withdrawal, split, escape_contact, support };

  const auto forward = [&](const AiBattlePoint *point, const AiBattleUnit *pursuit = nullptr,
                           Dispatch mode=Dispatch::ordinary) {
    // Last check covers ordinary marches, strikes, chase, retries and
    // redirects. Compare with staying put, not just another unsafe post.
    AiBattlePoint chosen{};
    if (!pursuit && point && map && map->defender && !map->dispersing && !map->threats.casts.empty() &&
        mover == static_cast<std::byte *>(map->brain) + 0xB8 &&
        ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
      const auto &actor = *map->find(map->actor);
      const auto &role = ai_battle_roles[actor.number - 1];
      const auto &geo = *map->geometry;
      const int start = geo.find(actor.position), dest = geo.find(*point);

      if (start >= 0 && dest >= 0 && dest != start && !ai_battle_cell_burning(*map, start)) {
        const int day = native_field<int>(map->root, 0x28);
        auto board = ai_battle_spacing_board(*map, actor, day);
        // A withdrawal, split or local defense was selected against
        // observed positions plus moves the game has accepted. Use the
        // same board for the final check and any alternative search.
        if (mode!=Dispatch::ordinary || map->rally_cell==dest) {
          if (board.tentative && battle_journal::decision)
            battle_journal::record(L"dispatch_risk",[&](auto &o) {
              o << L" unit=" << +actor.number << L" mode="
                << (mode==Dispatch::withdrawal ? L"withdraw" : mode==Dispatch::split ? L"split" :
                    mode==Dispatch::support ? L"support" : L"rally")
                << L" projected=" << map->threats.evaluate_at(board,*point).hits()
                << L" confirmed=" << map->threats.evaluate_at(board,*point,true).hits();
            });
          board.keep_confirmed_positions();
        }

        const auto proposed = map->threats.evaluate_at(board, *point);
        const auto hold = map->threats.evaluate_at(board, actor.position);

        // A tie between two exposed cells is not a reason to skip the
        // search. Allow a lateral step even when already on the post.
        const bool worse = proposed.shared() && (proposed.key() > hold.key() || (proposed.paired && !hold.paired) ||
                                                  plan::worsens_observed(hold,proposed));
        const bool exposed = proposed.shared() && hold.shared() && !map->dispersing;
        int best = worse || exposed
                             ? ai_battle_spread_cell(*map, actor, day, board, hold, proposed, dest)
                             : -1;
        const auto &hit = proposed.repeat.count > 1 ? proposed.repeat : proposed.worst();
        const bool opens_aim = exposed && proposed.key() == hold.key() && hit.count >= 3 &&
                               plan::same(hit.aim, *point) && !hit.conditional &&
                               role.unit == actor.object && role.model == actor.model && role.fronting &&
                               !role.target && !role.chase;

        if (best<0 && (worse || opens_aim) && mode==Dispatch::ordinary) {
          best=ai_return_step(*map,actor,day,-1,L"cast");
          if (best>=0) board.keep_confirmed_positions();
        }

        if (movement && proposed.shared())
          battle_journal::record(L"tactic_step", [&](auto &o) {
            o << L" unit=" << +actor.number << L" hold=" << hold.hits() << L" proposed=" << proposed.hits()
              << L" hold_ready=" << hold.ready_hits << L" proposed_ready=" << proposed.ready_hits
              << L" hold_stationary=" << hold.stationary_hits << L" proposed_stationary=" << proposed.stationary_hits
              << L" hold_now=" << hold.now.count << L" proposed_now=" << proposed.now.count
              << L" hold_observed_ready=" << hold.observed_ready << L" proposed_observed_ready="
              << proposed.observed_ready
              << L" hold_observed_stationary=" << hold.observed_stationary
              << L" proposed_observed_stationary=" << proposed.observed_stationary
              << L" alternative=" << best << L" opens_aim=" << opens_aim << L" paired=" << proposed.paired;
          });
        if (worse || best >= 0 || opens_aim) {
          ai_battle_remember_avoid(*map, actor, day, *point, hit);
          if (movement)
            battle_journal::record(L"tactic_avoid", [&](auto &o) {
              o << L" unit=" << +actor.number << L" caster=" << hit.caster << L" tactic=" << hit.tactic << L" aim="
                << hit.aim.x << L',' << hit.aim.y << L" hits=" << hit.count << L" soldiers=" << hit.soldiers
                << L" cell=" << point->x << L',' << point->y << L" alternative=" << best
                << L" origin=" << hit.origin.x << L',' << hit.origin.y << L" move_cost=" << hit.cost
                << L" repeat=" << (proposed.repeat.count > 1) << L" conditional=" << hit.conditional
                << L" hold_hits=" << hold.hits() << L" after="
                << (best < 0 ? hold.hits() : map->threats.evaluate_at(board, geo.cells[best].point).hits());
            });
          if (best < 0) {
            map->move_requested = true;
            if (role.fronting && !role.target && plan::same(role.front, *point))
              release_post(actor, dest, "tactic_exposure");
            return denied(L"tactic_hold");
          }

          chosen = geo.cells[best].point;
          point = &chosen;
          if (movement)
            movement->strike = false;
        }
      }
    }

    // All AI dispatch paths converge here, including chase, strike
    // exceptions and native movement without an assigned formation.
    if (moving_actor && point && (escaping || ai_battle_cell_burning(*map,map->geometry->find(*point)))) {
      const auto &actor = *moving_actor;
      const int action = native_field<std::uint8_t>(map->brain,0x4F0);
      if (map->fire_attempted || (action != 0 && action != 6)) return denied(L"fire_action");

      map->fire_attempted = map->move_requested = true;
      map->blocked_for_safety = true;
      const int alt = ai_fire_endpoint(*map,actor,*point,escaping);
      if (battle_journal::decision)
        battle_journal::record(L"fire_step",[&](auto &o) {
          o << L" unit=" << +actor.number << L" escape=" << escaping << L" from=" << actor.position.x
            << L',' << actor.position.y << L" request=" << point->x << L',' << point->y << L" cell=" << alt;
        });
      if (alt < 0 || ai_battle_cell_burning(*map,alt)) return denied(L"terrain_fire");

      chosen = map->geometry->cells[alt].point;
      point = &chosen;
      pursuit = nullptr;
      if (movement) movement->strike = false;
    }

    if (moving_actor && point && !escaping && map->defender && !(mode==Dispatch::escape_contact && pursuit) &&
        !ai_defense_step(*map,*moving_actor,*point)) {
      const int alt=mode==Dispatch::ordinary && !pursuit && !map->fire_attempted ?
          ai_return_step(*map,*moving_actor,native_field<int>(map->root,0x28),-1,L"core") : -1;
      if (alt<0) {
        map->blocked_for_safety=true;
        return denied(L"defense_core");
      }

      chosen=map->geometry->cells[alt].point;
      point=&chosen;
      map->move_requested=true;
      if (movement) movement->strike=false;
    }

    if (moving_actor && moving_actor->commander && map->defender && point && !escaping &&
        !pursuit && mode!=Dispatch::withdrawal && !map->fire_attempted &&
        !plan::same(*point,moving_actor->position)) {
      const auto action=native_field<std::uint8_t>(map->brain,0x4F0);
      if (action==0 || action==6) {
        const auto last=ai_command_choice(*map,*moving_actor,native_field<int>(map->root,0x28),point);
        if (last.cell>=0) {
          map->move_requested=true;
          chosen=map->geometry->cells[last.cell].point;
          if (plan::same(chosen,moving_actor->position)) return denied(L"commander_hold");

          point=&chosen;
          pursuit=last.target;
          if (movement) {
            movement->check_step(chosen,pursuit ? L"pursuit" : L"withdraw");
            movement->strike=pursuit!=nullptr;
          }
        }
      }
    }

    const auto sent = point ? *point : AiBattlePoint{};
    if (map && point && map->defender && mover == static_cast<std::byte *>(map->brain) + 0xB8 &&
        ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
      const auto &u = *map->find(map->actor);
      auto &r = ai_battle_roles[u.number - 1];
      if (r.unit == u.object && r.model == u.model && r.hold) {
        r.guard_attempt = native_field<int>(map->root, 0x28);
        map->move_requested = true;
      }
    }

    if (movement && point && !movement->strike)
      movement->check_step(sent, L"forward");
    const auto result = reinterpret_cast<decltype(&ai_battle_move)>(ai_battle_move_hook.original)(mover, point);
    if (point && map && map->defender && mover == static_cast<std::byte *>(map->brain) + 0xB8 &&
        ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
      const auto &u = *map->find(map->actor);
      auto &role = ai_battle_roles[u.number-1];
      if (role.unit == u.object && role.model == u.model) {
        if (static_cast<std::uint8_t>(result)) {
          role.approved_day = native_field<int>(map->root,0x28);
          if (role.hold && role.covered) role.cover_day = role.approved_day;
          role.approved_from = u.position;
          role.approved_to = sent;
          if (mode==Dispatch::escape_contact && pursuit) role.escape_day=role.approved_day;

          if (pursuit) {
            role.pursuit_day = role.approved_day;
            role.pursuit_target = pursuit->object;
            role.pursuit_model = pursuit->model;
          }
        } else if (role.fronting && !role.target && plan::same(role.front,sent) &&
                   !plan::same(u.position,sent) && (map->retry_move ||
                   (movement && battle_journal::state.assignments[u.number].id))) {
          release_post(u,map->geometry->find(sent),"native_rejected");
        }
      }
    }

    if (movement && point) {
      const bool accepted = static_cast<std::uint8_t>(result) != 0;
      if (accepted)
        movement->accept(sent);
      battle_journal::record(L"move_result", [&](auto &o) {
        o << L" cell=" << sent.x << L',' << sent.y << L" accepted=" << accepted << L" strike=" << movement->strike;
      });
    }

    if (trace)
      ai_battle_trace(*map, L"원본 전달 " + ai_battle_xy(sent) + L" 원본 반환 " +
                      std::to_wstring(static_cast<std::uint8_t>(result)));
    return result;
  };

  if (moving_actor && map->fire_attempted) return denied(L"fire_attempted");
  if (escaping) return forward(destination);
  if (map && map->retry_move && !tactics)
    return 0;

  if (moving_actor && map->objective && !map->objective_attempted && !map->move_requested &&
      !map->retry_move && !map->attack_attempted) {
    const auto &self = *moving_actor;
    const auto &goal = *map->objective;
    const auto action = native_field<std::uint8_t>(map->brain,0x4F0);
    const bool aid = self.side == goal.side;

    if (action == 0 || action == 6) {
      map->objective_attempted = true;
      if (!aid && ai_battle_attack_here(*map,self,L"memory_before_move",&goal))
        return denied(L"attack_selected");

      // 원작이 고른 이동 후 공격 칸은 그대로 전달한다.
      if (!aid && !map->objective_wait && map->attack_priority[goal.number-1] > 0 &&
          ai_battle_attack_list(*map,goal.object,0x2C0) == 1) {
        map->move_requested = true;
        return forward(destination);
      }

      const auto &geo = *map->geometry;
      const auto table = ai_battle_move_table(map->root,self.object);
      if (!map->attack_attempted && table.entries && table.width == geo.source.width &&
          table.height == geo.source.height && (!aid || ai_battle_distance(self.position,goal.position) > 2)) {
        const auto route = map->trace(self,goal.position,INT32_MAX);
        const auto board = ai_battle_spacing_board(*map,self,native_field<int>(map->root,0x28));
        int best = -1, remaining = route.value(geo.find(self.position),false);

        for (int i=0; i<geo.source.count; ++i) {
          const auto at = geo.cells[i].point;
          const int cost = route.value(i,false);
          if (cost >= remaining || table.reach(at) <= 0 || native_field<void *>(geo.source.tile(i),0x18) ||
              ai_battle_cell_burning(*map,i) || !ai_defense_step(*map,self,at) ||
              (i < static_cast<int>(map->front_owner.size()) && map->front_owner[i] &&
                map->front_owner[i]!=self.number) ||
              (map->defender && (ai_battle_relief_book.reserved(i,self.number) || plan::crowd_at(board,at).conflict)))
            continue;

          best = i;
          remaining = cost;
        }

        if (best >= 0) {
          map->move_requested = true;
          const auto cell = geo.cells[best].point;
          const auto result = forward(&cell);
          battle_journal::record(L"memory_move",[&](auto &o) {
            o << L" actor=" << +self.number << L" target=" << +goal.number << L" aid=" << aid
              << L" requested=" << cell.x << L',' << cell.y << L" accepted=" << +static_cast<std::uint8_t>(result);
          });

          return result;
        }
      }
    }
  }

  if (map && map->objective_wait) return 0;

  if (destination && map && map->defender && mover == static_cast<std::byte *>(map->brain) + 0xB8 && tactics) {
    const auto &self = *map->find(map->actor);
    const auto &role = ai_battle_roles[self.number - 1];
    const int original_action = native_field<std::uint8_t>(map->brain,0x4F0);
    if (!map->retry_move && !map->move_requested && !map->attack_attempted &&
        (original_action == 0 || original_action == 6)) {
      const int day=native_field<int>(map->root,0x28);
      const auto split=ai_fire_and_spread(*map,self,day);
      if (split.target) {
        const auto cell=map->geometry->cells[split.cell].point;
        map->move_requested=true;
        if (movement) {
          movement->check_step(cell,L"pursuit");
          movement->strike=true;
        }

        const auto result=forward(&cell,split.target);
        if (!static_cast<std::uint8_t>(result) && ai_battle_attack_here(*map,self,L"split_rejected"))
          return denied(L"attack_selected");

        return result;
      }

      const int i=ai_split_survivors(*map,self,day);
      if (i >= 0) {
        map->move_requested = true;
        const auto cell = map->geometry->cells[i].point;
        return forward(&cell,nullptr,Dispatch::split);
      }
    }

    // A local reinforcement must not replace an available attack.
    if (map->relief_depth > 0 && map->relief_cell >= 0 && !map->retry_move && !map->move_requested &&
        (original_action == 0 || original_action == 6) && ai_has_direct(*map,self) &&
        ai_battle_attack_here(*map,self,L"inner_direct")) {
      ai_battle_relief_book.jobs[self.number] = {};
      map->relief_cell = -1;
      map->relief_reason = L"direct_attack";

      return denied(L"attack_selected");
    }

    if (map->relief_cell >= 0 && (original_action == 0 || original_action == 6)) {
      auto &job = ai_battle_relief_book.jobs[self.number];
      if (job.accepted || map->move_requested) return denied(L"relief_attempted");

      const int day = native_field<int>(map->root,0x28);
      const int i = map->relief_cell;
      const auto cell = map->geometry->cells[i].point;
      const auto board = ai_battle_spacing_board(*map,self,day);

      if (job.step == i && job.helper.object == self.object && job.helper.model == self.model &&
          !ai_battle_cell_burning(*map,i) && !plan::crowd_at(board,cell).conflict &&
          !map->threats.evaluate_at(board,cell).shared() && ai_battle_native_reach(map->root,self.object,cell) > 0) {
        map->move_requested = true;
        const auto accepted = forward(&cell);
        job.accepted = static_cast<std::uint8_t>(accepted) != 0;
        battle_journal::record(L"relief_move",[&](auto &o) {
          o << L" helper=" << +self.number << L" ally=" << job.target.id << L" cell=" << i
            << L" accepted=" << job.accepted;
        });

        return accepted;
      }

      job = {};
      map->relief_cell = -1;
      map->relief_reason = L"route_changed";
      if (map->retry_move) return denied(L"relief_unavailable");
    }

    // A confirmed attack already in range beats an ordinary formation move,
    // even on a shared tile. Emergency split and relief have first refusal.
    if ((original_action == 0 || original_action == 6) && !map->move_requested &&
        ai_direct_before_march(*map,self) && ai_battle_attack_here(*map,self,L"direct_before_move"))
      return denied(L"attack_selected");
    if (map->attack_attempted && native_field<std::uint8_t>(map->brain, 0x4F0) == 2)
      return denied(L"attack_selected");

    if (self.commander && (original_action==0 || original_action==6)) {
      const auto choice=ai_command_choice(*map,self,native_field<int>(map->root,0x28));
      if (choice.cell>=0) {
        map->move_requested=true;
        const auto at=map->geometry->cells[choice.cell].point;
        if (plan::same(at,self.position)) return denied(L"commander_hold");

        if (movement) {
          movement->check_step(at,choice.target ? L"pursuit" : L"withdraw");
          movement->strike=choice.target!=nullptr;
        }

        return forward(&at,choice.target,choice.target ? Dispatch::ordinary : Dispatch::withdrawal);
      }
    }

    if (ai_battle_is_infantry(self) || ai_battle_is_archer(self) || ai_ship_counter(self)) {
      const int day = native_field<int>(map->root,0x28);
      if (!map->retry_move && ai_arrived_for_attack(*map,self,day) &&
          ai_battle_attack_here(*map,self,L"pursuit_arrival"))
        return denied(L"attack_selected");

      const auto strike = ai_battle_is_archer(self) ? ai_ranged_step(*map,self,day,*destination) :
                                                    ai_contact_step(*map,self,day,*destination);
      if (strike.target) {
        map->move_requested = true;
        const auto cell = map->geometry->cells[strike.cell].point;
        if (!strike.approach && battle_journal::decision) {
          const auto board = ai_battle_spacing_board(*map,self,day);
          const auto hold = map->threats.evaluate_at(board,self.position);
          const auto step = map->threats.evaluate_at(board,cell);
          battle_journal::record(L"strike_choice",[&](auto &o){
            o << L" unit=" << +self.number << L" enemy=" << strike.enemy << L" day=" << day
              << L" cell=" << cell.x << L',' << cell.y << L" reason="
              << (strike.choice==plan::StrikeChoice::projected_only ? L"projected_only" :
                  strike.choice==plan::StrikeChoice::equal ? L"equal" :
                  strike.choice==plan::StrikeChoice::ranged_pair ? L"ranged_pair" : L"normal")
              << L" confirmed=" << map->threats.evaluate_at(board,cell,true).hits()
              << L" hold=" << hold.hits() << L" step=" << step.hits()
              << L" hold_now=" << hold.now.count << L" step_now=" << step.now.count
              << L" hold_ready=" << hold.observed_ready << L" step_ready=" << step.observed_ready
              << L" hold_stationary=" << hold.observed_stationary << L" step_stationary=" << step.observed_stationary;
          });
        }

        if (movement) {
          movement->check_step(cell,strike.approach ? L"approach" : L"pursuit");
          movement->strike = !strike.approach;
        }

        return forward(&cell,strike.target,strike.escape ? Dispatch::escape_contact : Dispatch::ordinary);
      }
    }

    if (map->retry_move && map->dispersing) {
      map->move_requested = true;
      return forward(destination);
    }

    // 기병 추격: 원본 이동 시도(1487480)는 목적지 둘레 칸을 따로 점수 매겨 다른 적 옆 칸을 고르기도 한다.
    // 그날 고른 추격 칸이 원본 이동표로 닿으면 목적지를 그 칸으로 바꾼다.
    if (role.unit == self.object && role.chase && role.chase_turn == native_field<int>(map->root, 0x28) &&
        ai_battle_distance(*destination, role.destination) != 0 &&
        ai_battle_native_reach(map->root, map->actor, role.destination) > 0) {
      ai_battle_diag(L"기병 추격 부대 " + std::to_wstring(self.number) + L" 이동 목적지 " +
                     std::to_wstring(destination->x) + L"," + std::to_wstring(destination->y) + L" → " +
                     std::to_wstring(role.destination.x) + L"," + std::to_wstring(role.destination.y));
      const auto chase_cell = role.destination;
      if (movement) battle_journal::record(L"chase_redirect", [&](auto &o) {
        o << L" cell=" << chase_cell.x << L',' << chase_cell.y;
      });

      return forward(&chase_cell);
    }

    // 전선 대열 유지: 자기 전선 칸이나 그 옆 칸, 또는 전선 칸에 더 가까워지는 이동만 허락한다.
    // 원본 기동 상태가 적을 쫓아 한 부대씩 대열 밖으로 나가던 것을 막는다. 제자리 공격은 그대로 된다.
    // 기병 무리도 추격하지 않는 동안은 대기 칸 둘레에 묶는다(혼자 센 적에게 붙어 죽던 것, 12-01 시험).
    // 불 붙은 칸에 선 부대는 대열에 묶지 않고 원본이 빠져나가게 둔다.
    if (role.unit == self.object && role.model == self.model && role.fronting && !role.target &&
        !ai_battle_cell_burning(*map, map->geometry->find(self.position))) {
      map->move_requested = true;
      const int target = map->geometry->find(role.front);
      const int next = map->geometry->find(*destination);
      if (target < 0 || next < 0)
        return map->retry_move ? denied(L"retry_unavailable") : forward(destination);
      if (role.rejected_post == target && role.rejected_day == native_field<int>(map->root,0x28))
        return denied(L"await_reassignment");

      // 전선 칸에서 3칸 안으로 나가 바로 칠 수 있는 이동은 대열 이탈로 보지 않는다. 한 칸 떨어진 적을
      // 치지 못하고 제자리 대기만 하던 것(12-11 시험: 원본이 3,4 로 치러 가려던 것을 막음).
      plan::Board projection{};
      plan::Crowd post_risk{};
      bool redirect = false;
      if (ai_battle_within(*map, target, next, ai_battle_front_strike_reach)) {
        const int reach = ai_battle_is_archer(self) ? 2 : 1;
        const bool strike =
            std::any_of(map->units.begin(), map->units.begin() + map->unit_count, [&](const auto &enemy) {
          return enemy.side != self.side && ai_battle_distance(enemy.position, *destination) <= reach;
        });

        const auto land = [&](int i) {
          const int terrain = ai_battle_terrain(*map, i);
          return !ai_battle_water(terrain) && terrain != kAiBattleCrossingTerrain;
        };

        // When we can forecast actual casts, compare those first. Otherwise
        // retain the older observed-caster heuristic as a fallback.
        if (strike && map->threats.casts.empty() && tactic_area_session == battle_session_id) {
          projection = ai_battle_spacing_board(*map,self,native_field<int>(map->root,0x28));
          post_risk = plan::crowd_at(projection,role.front);
          const auto step_risk = plan::crowd_at(projection,*destination);
          const auto block = plan::crowd_block(step_risk,post_risk,ai_battle_area_threat_reach);
          redirect = block != plan::CrowdBlock::none;

          if (movement) {
            battle_journal::record(L"area_check", [&](auto &o) {
              o << L" unit=" << +self.number << L" cell=" << destination->x << L',' << destination->y
                << L" post=" << role.front.x << L',' << role.front.y << L" caster=" << step_risk.now.caster
                << L" range=" << step_risk.now.range << L" post_neighbors=" << post_risk.now.neighbors
                << L" step_neighbors=" << step_risk.now.neighbors << L" post_next=" << post_risk.next.neighbors
                << L" step_next=" << step_risk.next.neighbors << L" post_future=" << post_risk.future.soldiers
                << L" step_future=" << step_risk.future.soldiers << L" center=" << step_risk.future.center
                << L" blocked=" << redirect << L" reason=" << plan::block_names[int(block)];
            });
            if (redirect) movement->check_step(*destination,L"blocked");
          }

          if (redirect && trace)
            ai_battle_trace(*map,L"범위 전법 밀집 이동 차단 후 전선 재탐색 " + ai_battle_xy(*destination));
        }

        if (!redirect && strike && land(next) == land(target) && ai_defense_step(*map,self,*destination)) {
          if (movement) {
            movement->check_step(*destination,L"strike");
            movement->strike = true;
            battle_journal::record(L"strike_exception", [&](auto &o) {
              o << L" post=" << target << L" step=" << next << L" reach=" << reach;
            });
          }

          if (trace)
            ai_battle_trace(*map, L"전선 3칸 안 공격 이동 허용 " + ai_battle_xy(*destination));
          return forward(destination);
        }
      }

      const auto &geometry = *map->geometry;
      const auto table = ai_battle_move_table(map->root, self.object);
      const int start = geometry.find(self.position);
      if (redirect && start == target) return denied(L"area_hold");
      if (start < 0 || !table.entries || table.width != geometry.source.width ||
          table.height != geometry.source.height)
        return redirect ? denied(L"area_no_table") : map->retry_move ? denied(L"retry_unavailable")
        : forward(destination);

      const auto reserved = [&](int i) {
        // 지휘관은 전선 배정(ai_battle_front)을 거치지 않아 배정표가 비어 있다. 그때도 길 보정은 한다(이슈 28:
        // 원본이 지휘관만 적 함대 쪽 물길로 보내 혼자 싸우다 죽음).
        return map->front_owner.size() == geometry.cells.size() && map->front_owner[i] &&
            map->front_owner[i] != self.number;
      };

      const auto cost = [&](int i) {
        if (reserved(i) || !ai_defense_step(*map,self,geometry.cells[i].point) ||
            ai_battle_cell_burning(*map,i) || native_field<void *>(geometry.source.tile(i), 0x18))
          return 0;
        return table.reach(geometry.cells[i].point);
      };

      AiBattleRoutes to_front;
      const auto distance = [&](int i) {
        if (!to_front.ready)
          to_front = map->trace(self, role.front, INT32_MAX, true, nullptr, false, map->joining);
        return to_front.value(i, false);
      };

      const auto safe = [&](int i) {
        const auto terrain = ai_battle_terrain(*map,i);
        const auto goal = ai_battle_terrain(*map,target);
        if (ai_battle_cell_burning(*map,i) || terrain == kAiBattleCrossingTerrain ||
            ai_battle_water(terrain) != ai_battle_water(goal)) return false;

        const auto risk = plan::crowd_at(projection,geometry.cells[i].point);
        return !risk.conflict &&
            plan::crowd_block(risk,post_risk,ai_battle_area_threat_reach) == plan::CrowdBlock::none;
      };

      const int count = static_cast<int>(geometry.cells.size());
      int step = redirect ? plan::safe_front_step(count,start,target,next,cost,distance,safe)
                          : ai_battle_front_step(count,start,target,cost,distance);
      // A commander who has just fired often has only a short march left.
      // Compare actual reachable endpoints, including the original request.
      // Keep the original step if no less exposed route still makes progress.
      if (self.commander && step>=0 && step!=target && !redirect && !role.raid && !role.chase &&
          !ai_battle_water(ai_battle_terrain(*map,start)) && !ai_battle_water(ai_battle_terrain(*map,target))) {
        const auto board=ai_battle_spacing_board(*map,self,native_field<int>(map->root,0x28));
        const auto pressure=[&](int i){return plan::commander_risk(board,geometry.cells[i].point,self.strength);};
        const int original=step;
        const auto before=pressure(original);

        if (std::get<1>(before)>0 && distance(start)!=INT32_MAX) {
          const auto baseline=map->threats.evaluate_at(board,geometry.cells[original].point);
          auto best=std::tuple{before,distance(original),cost(original)};

          for (int i=0;i<count;++i) {
            if (i==start || i==original || cost(i)<=0 || distance(i)>=distance(start) ||
                ai_battle_relief_book.reserved(i,self.number) ||
                (role.rejected_day==role.day && role.rejected_post==i)) continue;

            const int terrain=ai_battle_terrain(*map,i);
            const auto at=geometry.cells[i].point;
            if (terrain==kAiBattleCrossingTerrain || ai_battle_water(terrain) ||
                plan::crowd_at(board,at).conflict) continue;

            const auto risk=pressure(i);
            if (risk>=before) continue;

            const auto exposure=map->threats.evaluate_at(board,at);
            if (exposure.key()>baseline.key() || plan::worsens_observed(baseline,exposure)) continue;

            const auto candidate=std::tuple{risk,distance(i),cost(i)};
            if (candidate<best) {
              best=candidate;
              step=i;
            }
          }

          if (movement) battle_journal::record(L"commander_step",[&](auto &o){
            const auto after=pressure(step);
            o << L" unit=" << +self.number << L" original=" << original << L" step=" << step
              << L" changed=" << (step!=original) << L" adjacent=" << std::get<0>(before)
              << L" after_adjacent=" << std::get<0>(after) << L" close=" << std::get<1>(before)
              << L" after_close=" << std::get<1>(after);
          });
        }
      }

      if (redirect) {
        if (movement) battle_journal::record(L"area_redirect", [&](auto &o) {
          o << L" unit=" << +self.number << L" blocked_cell=" << next << L" target=" << target
            << L" step=" << step << L" direct=" << (step == target) << L" reach=" << table.reach(role.front)
            << L" result=" << (step < 0 ? "none" : step == target ? "post" : "approach");
        });
        if (step < 0) {
          if (post_risk.conflict || ai_battle_cell_burning(*map,target) ||
              (movement && battle_journal::state.assignments[self.number].id))
            release_post(self,target,"no_safe_step");
          return denied(L"area_no_step");
        }
      }

      if (map->joining && !redirect && !self.commander && step!=target) {
        const int back=ai_return_step(*map,self,native_field<int>(map->root,0x28),step,
                                      step<0 ? L"unreachable" : L"isolated");
        if (back>=0) {
          const auto point=geometry.cells[back].point;
          return forward(&point,nullptr,Dispatch::support);
        }
      }

      if (step >= 0) {
        const auto point = geometry.cells[step].point;
        if (movement) battle_journal::record(L"front_step", [&](auto &o) {
          o << L" step=" << step << L" post=" << target << L" direct=" << (step == target);
        });
        if (trace)
          ai_battle_trace(*map, (step == target ? L"전선 직행 " : L"전선 접근 ") + ai_battle_xy(point));

        return forward(&point);
      }

      if (map->joining) {
        if (trace)
          ai_battle_trace(*map, L"재배치 접근 가능한 칸 없음");
        return denied(L"no_regroup_step");
      }

      if (reserved(next)) {
        if (trace)
          ai_battle_trace(*map, L"모드 거부 다른 부대 전선 반환 0");
        return denied(L"reserved");
      }

      // 우리 길찾기로 전선에 못 닿아 원본에 맡길 때도, 뭍 전선 부대가 물·도하구 칸에 서지는 않게 한다
      // (12-10: 손량이 뒤 칸 대신 도하구 칸에 올라 배가 되어 사흘 갇힘).
      if (to_front.ready && distance(start) == INT32_MAX) {
        const auto afloat = [&](int i) {
          const int terrain = ai_battle_terrain(*map, i);
          return ai_battle_water(terrain) || terrain == kAiBattleCrossingTerrain;
        };

        if (afloat(next) != afloat(target) && afloat(next) != afloat(start)) {
          if (trace)
            ai_battle_trace(*map, L"모드 거부 물 칸 진입 반환 0");
          return denied(L"water");
        }

        return forward(destination);
      }

      // 이미 자리에 섰거나 접근 칸이 없으면 기존 대열 유지 범위 안에서 행동한다.
      const int leash = ai_battle_is_archer(self) ? 2 : ai_battle_is_infantry(self) ? 0 : 1;
      // 뭍 전선 칸을 받은 부대가 물·도하구 칸으로 가면 배가 된다. 직선으로 가까워져도 허락하지 않는다
      // (12-10 시험: 손량이 뒤 칸 대신 도하구 칸에 올라 갇힘).
      const auto afloat = [&](int i) {
        const int terrain = ai_battle_terrain(*map, i);
        return ai_battle_water(terrain) || terrain == kAiBattleCrossingTerrain;
      };

      const bool allowed = next == target ||
                           (afloat(next) == afloat(target) &&
                            (ai_battle_distance(*destination, role.front) < ai_battle_distance(self.position,
                              role.front) ||
                             ai_battle_within(*map, target, next, leash)));
      if (!allowed) {
        if (trace)
          ai_battle_trace(*map, L"모드 거부 전선 이탈 반환 0");
        ai_battle_diag(L"전선 부대 " + std::to_wstring(self.number) + L" 대열 이탈 이동 막음 → " +
                       std::to_wstring(destination->x) + L"," + std::to_wstring(destination->y));
        return denied(L"front_leash");
      }
    }

    // 적과 맞닿은 부대는 거점 이탈 금지를 풀어 빠져나가거나 맞서게 둔다(이슈 28: 포위된 채 묶여 죽음).
    bool cornered = false;
    for (std::size_t index = 0; index < map->unit_count; ++index)
      cornered |= map->units[index].side != self.side &&
      ai_battle_distance(map->units[index].position, self.position) <= 1;
    if (!cornered && role.unit == self.object && role.model == self.model && role.hold && role.guard) {
      for (std::size_t index = 0; index < map->region_count; ++index) {
        const auto &region = map->regions[index];
        if (region.building != role.guard)
          continue;

        const int next_depth = map->approach(map->guard_routes, *destination, true);
        const int current_depth = map->approach(map->guard_routes, self.position, true);
        if (ai_battle_leaves_guard(current_depth, next_depth, region.core_radius)) {
          // 원본 수비 이동은 목표 태그를 비우고 자기 거점으로 경로를 고른다(1493FD0).
          // 복귀 경로는 벽을 우회하며 일시적으로 거점에서 멀어질 수 있다.
          const bool returning = current_depth > region.core_radius &&
            native_field<std::uint8_t>(map->brain, 0x70) &&
            native_field<std::uint8_t>(map->brain, 0x60) == 3 &&
            native_field<std::uint8_t>(map->brain, 0x90) == 0 &&
            ai_battle_distance(native_field<AiBattlePoint>(map->brain, 0x88), region.center) == 0;
          if (!returning) {
            const int best = ai_guard_choice(*map, self, native_field<int>(map->root, 0x28),
                                             map->geometry->find(*destination), true);
            if (best >= 0) return forward(&map->geometry->cells[best].point);

            if (trace)
              ai_battle_trace(*map, L"모드 거부 거점 이탈 반환 0");
            return denied(L"guard_leash");
          }
        } else if (current_depth <= region.core_radius && next_depth <= region.core_radius) {
          const int best = ai_guard_choice(*map, self, native_field<int>(map->root, 0x28),
                                           map->geometry->find(*destination), false);
          if (best >= 0 && best == map->geometry->find(self.position)) {
            map->move_requested = true;
            return denied(L"guard_exposure");
          }

          if (best >= 0) return forward(&map->geometry->cells[best].point);
        }

        break;
      }
    }
  }

  return forward(destination);
}

// 시험용 부대 이동 명령: 게임 폴더 scripts\battle_cmd.txt 의 「부대번호 x,y」 줄(# 뒤는 주석).
// 개발 모드가 「자동화」일 때만 읽는다(scripts\developer_mode 내용이 automation).
// 이동 행동 객체가 경로를 만들 때(1E24410, 플레이어 클릭은 1E17C70 계열이 직접 부름) 플레이어 부대에 명령이 있으면
// 원본 이동 칸 표에서 이번 차례에 닿는 칸 가운데 명령 칸에 가장 가까운 칸으로 목적지를 바꾼다.
// 화면 좌표를 몰라도 이동 범위 안 아무 칸이나 누르면 된다(2026-12-01, 손상향을 우리 진채로 보낸 일 뒤).
ui_detail::Hook ai_battle_destination_hook{};
std::unordered_map<int, AiBattlePoint> ai_battle_commands;
std::filesystem::file_time_type ai_battle_commands_time{};
std::pair<int, int> ai_battle_command_logged{-1, -1};

const std::unordered_map<int, AiBattlePoint> &ai_battle_command_table() {
  // 경로 함수는 차례마다 수백 번 불리므로 파일은 1초에 한 번만 살핀다.
  static std::uint64_t checked = 0;
  const auto now = GetTickCount64();
  if (now - checked < 1000)
    return ai_battle_commands;

  checked = now;
  wchar_t module[MAX_PATH]{};
  GetModuleFileNameW(nullptr, module, MAX_PATH);
  const auto scripts = std::filesystem::path(module).parent_path() / L"scripts";

  // Only in the developer mode's 「자동화」 level (S8.Scripting.DeveloperMode writes "automation"):
  // a leftover command file must never steer a player's own clicks.
  bool automation = false;
  if (FILE *mode = _wfopen((scripts / L"developer_mode").c_str(), L"r")) {
    char text[32]{};
    std::fgets(text, sizeof text, mode);
    std::fclose(mode);
    automation = std::strncmp(text, "automation", 10) == 0;
  }

  if (!automation) {
    if (!ai_battle_commands.empty())
      log_trait(L"전장 이동 명령 끔(개발 모드 자동화 아님)");
    ai_battle_commands.clear();
    ai_battle_commands_time = {};

    return ai_battle_commands;
  }

  const auto path = scripts / L"battle_cmd.txt";
  std::error_code error;
  const auto stamp = std::filesystem::last_write_time(path, error);
  if (error) {
    ai_battle_commands.clear();
    return ai_battle_commands;
  }

  if (stamp == ai_battle_commands_time)
    return ai_battle_commands;

  ai_battle_commands_time = stamp;
  ai_battle_commands.clear();
  if (FILE *file = _wfopen(path.c_str(), L"r")) {
    char line[128];
    while (std::fgets(line, sizeof line, file)) {
      int number = 0, x = 0, y = 0;
      if (line[0] != '#' && std::sscanf(line, "%d %d,%d", &number, &x, &y) == 3)
        ai_battle_commands[number] = {x, y};
    }

    std::fclose(file);
  }

  log_trait(L"전장 이동 명령 읽음 " + std::to_wstring(ai_battle_commands.size()) + L"건");
  return ai_battle_commands;
}

void *ai_battle_set_destination(void *move, void *out, const AiBattlePoint *destination, std::uint64_t fourth) {
  const auto original = reinterpret_cast<decltype(&ai_battle_set_destination)>(ai_battle_destination_hook.original);
  auto *owner = move ? native_field<void *>(move, 8) : nullptr;
  if (destination && ai_battle_map && ai_battle_map->trace_id && owner == ai_battle_map->actor)
    ai_battle_trace(*ai_battle_map, L"원본 경로 요청 " + ai_battle_xy(*destination));

  // 플레이어 클릭도 이 함수를 지난다(2026-12-02 기록: 누른 칸 6,13 → 13,8). 그래서 명령 표는 개발 모드
  // 「자동화」에서만 읽는다. 표 칸 번호는 지도 좌표 그대로다(2026-12-01 AI 목적지로 확인).
  if (!destination || !owner || !native_field<std::byte *>(move, 0x58) || native_field<int>(move, 0x60) <= 0)
    return original(move, out, destination, fourth);

  const auto &commands = ai_battle_command_table();
  if (commands.empty())
    return original(move, out, destination, fourth);

  const int number = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(owner))[1])(owner);
  const auto found = commands.find(number);
  if (found == commands.end())
    return original(move, out, destination, fourth);

  const auto wanted = found->second;
  const int limit = reinterpret_cast<int (*)(void *)>(native_ui_module + 0x1E25D80)(move);
  const int width = native_field<int>(move, 0x60), height = native_field<int>(move, 0x64);
  auto *table = native_field<std::byte *>(move, 0x58);
  const auto &geometry = ai_battle_geometry;
  AiBattlePoint best = *destination;
  int best_distance = ai_battle_distance(*destination, wanted), best_cost = INT32_MAX;

  for (int x = 0; table && x < width; ++x)
    for (int y = 0; y < height; ++y) {
      auto *entry = table + (static_cast<std::size_t>(height) * x + y) * 6;
      const auto cost = *reinterpret_cast<std::uint16_t *>(entry + 4);
      if (cost == 0 || cost == 0xFFFF || (*reinterpret_cast<std::uint8_t *>(entry + 2) & 3) || cost > limit)
        continue;

      // 다른 부대가 선 칸은 목적지가 될 수 없다(지형 칸 +0x18 점유 부대).
      if (const int at = geometry.find({x, y}); at >= 0) {
        if (ai_battle_map && ai_battle_map->automatic && ai_battle_map->actor == owner &&
            ai_battle_tactics_enabled.load(std::memory_order_relaxed) && ai_battle_cell_burning(*ai_battle_map,at))
          continue;
        auto *occupant = native_field<void *>(geometry.source.tile(at), 0x18);
        if (occupant && occupant != owner)
          continue;
      }

      const int distance = ai_battle_distance({x, y}, wanted);
      if (distance < best_distance || (distance == best_distance && cost < best_cost))
        best = {x, y}, best_distance = distance, best_cost = cost;
    }

  if (best.x == destination->x && best.y == destination->y)
    return original(move, out, destination, fourth);

  const std::pair<int, int> key{number, best.x * 1000 + best.y};
  if (key != ai_battle_command_logged) {
    ai_battle_command_logged = key;
    log_trait(L"전장 이동 명령 부대 " + std::to_wstring(number) + L" 명령 " + std::to_wstring(wanted.x) + L"," +
              std::to_wstring(wanted.y) + L" 누른 칸 " + std::to_wstring(destination->x) + L"," +
              std::to_wstring(destination->y) + L" → " + std::to_wstring(best.x) + L"," + std::to_wstring(best.y) +
              L" 남은 걸음 " + std::to_wstring(best_distance));
  }

  return original(move, out, &best, fourth);
}

void ai_battle_rank(void *evaluation, void *target) {
  reinterpret_cast<decltype(&ai_battle_rank)>(ai_battle_rank_hook.original)(evaluation, target);
  auto *map = ai_battle_map;
  if (!map || !map->automatic || !ai_battle_tactics_enabled.load(std::memory_order_relaxed))
    return;

  const auto *enemy = map->find(target);
  const auto *self = map->find(map->actor);
  const auto damage = native_field<int>(evaluation, 0x38);
  if (!enemy || enemy->side == self->side || damage <= 0)
    return;

  // 공격 평가 기록의 비교값만 보강한다. 실제 피해와 전법 실행 자료는 원본 그대로다.
  std::int64_t priority = damage;
  priority += static_cast<std::int64_t>(damage) * std::min<std::int64_t>(self->strength, enemy->strength * 3) /
              std::max<std::int64_t>(enemy->strength, 1);
  if (static_cast<std::uint32_t>(damage) >= enemy->soldiers)
    priority += enemy->soldiers * 2;
  if (enemy->commander && enemy->strength < self->strength &&
      map->pressure(enemy->position, enemy->side, 4) <= map->pressure(self->position, self->side, 6))
    priority += enemy->soldiers * 3;

  // 기병 추격 목표는 옆에 다른 적이 있어도 먼저 친다.
  if (const auto &role = ai_battle_roles[self->number - 1]; role.unit == self->object && role.chase == enemy->object)
    priority += 1000000;
  if (map->objective == enemy) priority += 10000000;
  if ((map->defender || map->objective == enemy) && enemy->number && enemy->number <= map->attack_priority.size())
    map->attack_priority[enemy->number - 1] = static_cast<int>(std::min<std::int64_t>(priority, INT32_MAX));
  if (battle_journal::decision) {
    const auto &r = ai_battle_roles[self->number - 1];
    battle_journal::record(L"rank", [&](auto &o) {
      o << L" enemy=" << +enemy->number << L" damage=" << damage << L" priority=" << priority
        << L" distance=" << ai_battle_distance(self->position, enemy->position)
        << L" direct=" << ai_battle_attack_list(*map, target, 0x2A8)
        << L" after_move=" << ai_battle_attack_list(*map, target, 0x2C0)
        << L" bonus=" << (r.unit == self->object && r.chase == enemy->object)
        << L" chase_day=" << r.chase_turn << L" active_target=" << (r.target == enemy->object)
        << L" stale=" << (r.unit == self->object && r.chase == enemy->object && (r.target != enemy->object ||
                          r.chase_turn != battle_journal::Observation::active->day || r.model != self->model));
    });
  }

  native_field<int>(evaluation, 0x38) = static_cast<int>(std::min<std::int64_t>(priority, INT32_MAX));
}

// 공격 단계 8 에서 단기접전 성립을 판정하는 원본(1E19230 → 1E639B0). 성립하면 단계가 9 가 된다.
// 1E639B0 은 AI 평가(1E21180)에서도 불려 그쪽은 실제 접전이 아니므로 이 단계 함수에 건다.
ui_detail::Hook ai_battle_duel_hook{};

std::uint64_t ai_battle_duel_step(std::byte *state) {
  const auto original = reinterpret_cast<decltype(&ai_battle_duel_step)>(ai_battle_duel_hook.original);
  const bool checking = state && native_field<int>(state, 0x38) == 8;
  const auto result = original(state);
  if (!checking || native_field<int>(state, 0x38) != 9)
    return result;

  auto *attacker = native_field<void *>(state, 8);
  auto *defender = native_field<void *>(state, 0x20);

  const auto describe = [](void *unit) {
    if (!unit || native_field<std::uintptr_t>(unit, 0) != native_ui_module + 0x2718188)
      return std::wstring(L"?");
    const auto number = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(unit))[1])(unit);
    return std::to_wstring(number) + L"(편 " +
           std::to_wstring(reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit))
           + L") 병사 " +
           std::to_wstring(reinterpret_cast<unsigned (*)(void *)>(native_ui_module + 0x1E3A8D0)(unit));
  };

  auto *model = attacker ? native_field<void *>(attacker, 8) : nullptr;
  auto *root = model ? native_field<void *>(native_field<void *>(model, 0x10), 0) : nullptr;
  const int day = root ? native_field<int>(root, 0x28) : -1;

  for (auto *unit : {attacker, defender})
    if (unit && native_field<std::uintptr_t>(unit, 0) == native_ui_module + 0x2718188) {
      const auto number = reinterpret_cast<std::uint8_t (*)(void *)>((*static_cast<void ***>(unit))[1])(unit);
      if (number >= 1 && number <= ai_battle_seen.size())
        ai_battle_seen[number - 1].dueled = day;
    }

  log_trait(L"전장 단기접전 " + std::to_wstring(day) + L"일 공격 " + describe(attacker) + L" → 수비 "
      + describe(defender));
  return result;
}

bool ai_ensure_battle_hooks() {
  if (ai_battle_hooks_ready)
    return true;

  constexpr std::array<std::uintptr_t, 6> sites{0x14900D0, 0x1496900, 0x1E40B00, 0x1494E90, 0x1488000, 0x1E24410};
  constexpr auto think = game::native_hex("48895C241048896C24184889742420");
  constexpr auto role = game::native_hex("48895C240848896C24104889742418");
  constexpr auto sight = game::native_hex("48895C24084889742410574883EC20");
  constexpr auto rank = game::native_hex("488BC45557415441564157488D6C2490");

  // 전체를 만들고 활성화한 뒤에만 기능 표시를 켠다. 중간 실패 시 이미 만든 훅도 비활성화한다.
  const std::array<std::span<const std::byte>, 6> heads{think, role, sight, rank, sight, role};
  // 통합치트(V1.15~)가 이동 칸 표 1488000 등에 먼저 점프를 걸어 둔다(이슈 26·27). 기재 훅과 같이
  // 그 점프 위에 얹는다: 우리 우회가 먼저 돌고, 원본 호출은 통합치트를 거쳐 원본으로 간다.
  const bool cheat = overlay_cheat_present();
  std::array<bool, 6> on_cheat{};

  for (std::size_t index = 0; index < sites.size(); ++index) {
    if (game::native_bytes_match(native_ui_module + sites[index], heads[index]))
      continue;

    if (cheat && *reinterpret_cast<const std::uint8_t *>(native_ui_module + sites[index]) == 0xE9) {
      on_cheat[index] = true;
      continue;
    }

    // 다른 모드나 통합치트가 먼저 고친 자리를 알 수 있게, 어긋난 자리와 지금 바이트를 한 번만 남긴다.
    static std::atomic_bool reported;
    if (!reported.exchange(true)) {
      const auto *bytes = reinterpret_cast<const std::uint8_t *>(native_ui_module + sites[index]);
      wchar_t text[96];
      swprintf_s(text, L"전장 인공지능 훅: %llX 머리가 다름 (%02X %02X %02X %02X %02X %02X %02X %02X)",
                 static_cast<unsigned long long>(sites[index]), bytes[0], bytes[1], bytes[2], bytes[3], bytes[4],
                 bytes[5], bytes[6], bytes[7]);
      log_trait(text);
    }

    return false;
  }

  std::array<ui_detail::Hook *, 6> kept{&ai_battle_think_hook, &ai_battle_role_hook,
                                      &ai_battle_sight_hook, &ai_battle_rank_hook, &ai_battle_move_hook,
                                      &ai_battle_destination_hook};

  const std::array<void *, 6> detours{reinterpret_cast<void *>(&ai_battle_think),
      reinterpret_cast<void *>(&ai_battle_role),
                                     reinterpret_cast<void *>(&ai_battle_visible),
                                     reinterpret_cast<void *>(&ai_battle_rank),
                                     reinterpret_cast<void *>(&ai_battle_move),
                                     reinterpret_cast<void *>(&ai_battle_set_destination)};

  for (std::size_t index = 0; index < sites.size(); ++index) {
    if (!kept[index]->target) {
      const auto hook =
          ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + sites[index]), detours[index]);
      if (!hook)
        return false;
      *kept[index] = *hook;
    }
  }

  for (std::size_t index = 0; index < kept.size(); ++index) {
    if (ui_detail::enable_hook(*kept[index]) != 0) {
      for (std::size_t undo = 0; undo < index; ++undo)
        ui_detail::disable_hook(*kept[undo]);
      return false;
    }
  }

  for (std::size_t index = 0; index < sites.size(); ++index)
    if (on_cheat[index]) {
      wchar_t text[64];
      swprintf_s(text, L"전장 인공지능 훅: %llX 통합 치트 연결 위에 얹음",
          static_cast<unsigned long long>(sites[index]));
      log_trait(text);
    }

  // 단기접전 기록은 부가 기능이라 실패해도 나머지 훅은 그대로 둔다.
  constexpr auto duel_head = game::native_hex("40534883EC2083793808");
  if (!ai_battle_duel_hook.target && game::native_bytes_match(native_ui_module + 0x1E19230, duel_head)) {
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + 0x1E19230),
                                                 reinterpret_cast<void *>(&ai_battle_duel_step))) {
      ai_battle_duel_hook = *hook;
      if (ui_detail::enable_hook(ai_battle_duel_hook) != 0)
        log_trait(L"전장 단기접전 기록 훅 켜기 실패");
    }
  } else if (!ai_battle_duel_hook.target)
    log_trait(L"전장 단기접전 기록 훅: 1E19230 머리가 다름");

  return ai_battle_hooks_ready = true;
}

bool set_ai_battle_sight(bool enabled) {
  if (enabled && !ai_ensure_battle_hooks())
    return false;
  if (ai_battle_sight_enabled.exchange(enabled, std::memory_order_relaxed) != enabled)
    log_trait(enabled ? L"전장 진단: 수비 전체 시야 켬" : L"전장 진단: 수비 전체 시야 끔");
  return true;
}

bool set_ai_battle_tactics(bool enabled) {
  if (!enabled) battle_objectives.clear();
  if (enabled && !ai_ensure_battle_hooks())
    return false;

  if (ai_battle_tactics_enabled.exchange(enabled, std::memory_order_relaxed) != enabled)
    log_trait(enabled ? L"전장 진단: 요격·역할 전술 켬" : L"전장 진단: 요격·역할 전술 끔");
  return true;
}

bool apply_ai_battle_arrival(bool enabled) {
  constexpr auto original = game::native_hex("136CD8015B6CD801");
  constexpr auto replacement = game::native_hex("5B6CD801136CD801");
  if (ai_battle_arrival_patch.applied == enabled)
    return true;

  if (enabled && !ai_battle_arrival_patch.count) {
    // 다른 모드가 이미 같은 순서를 적용했다면 소유권을 가져오거나 끌 때 되돌리지 않는다.
    if (game::native_bytes_match(native_ui_module + 0x1D86D58, replacement))
      return true;
    if (!game::native_bytes_match(native_ui_module + 0x1D86585, game::native_hex("FFC883F80E")) ||
        !game::native_bytes_match(native_ui_module + 0x1D86C51, game::native_hex("E85AAA0B00")) ||
        !game::native_bytes_match(native_ui_module + 0x1D86C60, game::native_hex("E86B660B00")) ||
        !game::append_native_patch(ai_battle_arrival_patch, native_ui_module + 0x1D86D58, original, replacement))
      return false;
  }

  return game::set_native_patch_group(ai_battle_arrival_patch, enabled);
}

bool set_ai_battle_arrival(bool enabled) {
  ai_battle_arrival_pending.store(enabled ? 1 : 0, std::memory_order_relaxed);
  const bool done = apply_ai_battle_arrival(enabled);
  if (done)
    ai_battle_arrival_pending.store(-1, std::memory_order_relaxed);

  return done;
}

void retry_ai_battle_arrival() {
  if (ai_battle_arrival_pending.load(std::memory_order_relaxed) < 0)
    return;

  std::lock_guard lock(ai_war_policy_mutex);
  const int requested = ai_battle_arrival_pending.load(std::memory_order_relaxed);
  if (requested >= 0 && apply_ai_battle_arrival(requested != 0)) {
    ai_battle_arrival_pending.store(-1, std::memory_order_relaxed);
    log_trait(requested ? L"원군 행동 순서 적용 재시도 완료" : L"원군 행동 순서 복원 재시도 완료");
  }
}

std::uint64_t ai_battle_placement(void *unit) {
  const auto original = reinterpret_cast<decltype(&ai_battle_placement)>(ai_battle_placement_hook.original);
  if (!ai_battle_placement_enabled.load(std::memory_order_relaxed) ||
      reinterpret_cast<std::uintptr_t>(_ReturnAddress()) != native_ui_module + 0x1E37C29 || !unit)
    return original(unit);

  auto *model = native_field<void *>(unit, 8);
  if (native_field<std::uint8_t>(model, 0x5D) != 3 ||
      native_field<std::uint8_t>(model, 0x5C) < 1 || native_field<std::uint8_t>(model, 0x5C) > 2 ||
      reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(unit) != 1 ||
      reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E41B10)(unit))
    return original(unit);

  auto *context = native_field<void *>(model, 0x10);
  auto *root = native_field<void *>(context, 0);
  auto *map = native_field<void *>(native_field<void *>(root, 0x50), 0x18);
  auto *base = reinterpret_cast<void *(*)(void *, std::uint8_t)>(native_ui_module + 0x1D5B1E0)(context, 1);
  if (!base)
    return original(unit);

  auto center = native_field<AiBattlePoint>(base, 0x34);
  auto *side = native_field<void *>(root, 0x18);
  auto *army = side ? native_field<void *>(side, 0x20) : nullptr;
  auto *commander = army ? native_field<void *>(army, 0xA8) : nullptr;
  if (commander && native_field<std::uintptr_t>(commander, 0) == native_ui_module + 0x2718188 &&
      reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1E3A770)(commander))
    center = native_field<AiBattlePoint>(native_field<void *>(commander, 8), 0x48);

  const auto table = ai_battle_tiles(map);
  if (!table.valid() || table.find(center) < 0)
    return original(unit);

  void *chosen = nullptr;
  int nearest = 6;

  for (int index = 0; index < table.count; ++index) {
    AiBattlePoint point;
    auto *info = table.read(index, point);
    if (!info)
      return original(unit);

    auto *tile = table.tile(index);
    const int distance = ai_battle_distance(center, point);
    if (distance < 1 || distance >= nearest || native_field<void *>(tile, 0x18) || native_field<void *>(tile, 0x20))
      continue;

    if (native_field<std::uint8_t>(info, 9) != 10 &&
        reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1D76440)(tile, unit)) {
      chosen = info;
      nearest = distance;
    }
  }

  return chosen ? native_field<std::uint64_t>(chosen, 0) : original(unit);
}

bool set_ai_battle_placement(bool enabled) {
  if (enabled && !ai_battle_placement_ready) {
    // 치트(hid.dll)의 「수비측 원군 위치 변경」이 1E37C24 호출 대상을 자기 함수로 바꿔 두면
    // 반환 주소가 달라 이 훅은 원본으로만 넘긴다. 치트가 그 기능을 끄고 호출부를 되돌리면 그때부터 일한다.
    if (!game::native_bytes_match(native_ui_module + 0x1E37C24, game::native_hex("E8E79B0000")))
      log_trait(L"수비 원군 배치: 치트 선택기가 호출부를 쓰는 동안은 치트 배치를 따름");
    if (!game::native_bytes_match(native_ui_module + 0x1E41891, game::native_hex("488B0344386009")) ||
        !game::native_bytes_match(native_ui_module + 0x1E41810, game::native_hex("48895C24205641544155415641574883")))
      return false;

    if (!ai_battle_placement_hook.target) {
      const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + 0x1E41810),
                                               reinterpret_cast<void *>(&ai_battle_placement));
      if (!hook)
        return false;
      ai_battle_placement_hook = *hook;
    }

    if (ui_detail::enable_hook(ai_battle_placement_hook) != 0)
      return false;

    ai_battle_placement_ready = true;
  }

  ai_battle_placement_enabled.store(enabled, std::memory_order_relaxed);
  return true;
}
