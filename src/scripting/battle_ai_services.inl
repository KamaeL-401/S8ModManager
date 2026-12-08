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
  std::vector<int> front_owner;
  bool joining = false, move_requested = false, retry_move = false;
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
        if (next < 0 || (allowed && allowed->value(next, true) == INT32_MAX))
          continue;
        auto &node = route.nodes[next];
        if (node.terrain < 0) {
          auto *tile = geometry->source.tile(next);
          // 탐색 예산 안의 이웃 칸만 읽고, 같은 칸의 원본 통행 판정은 한 번만 호출한다.
          node.terrain = reinterpret_cast<bool (*)(void *, void *)>(native_ui_module + 0x1D76440)(tile, unit.object)
            ? reinterpret_cast<std::uint8_t (*)(void *, void *)>(native_ui_module + 0x1D73E00)(tile, unit.object) : 255;
          auto *occupant = native_field<void *>(tile, 0x18);
          if (occupant && reinterpret_cast<std::uint8_t (*)(void *)>(native_ui_module + 0x1E3A710)(occupant) != unit.side)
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

ui_detail::Hook ai_battle_think_hook{}, ai_battle_role_hook{}, ai_battle_sight_hook{}, ai_battle_rank_hook{}, ai_battle_move_hook{};
ui_detail::Hook ai_battle_placement_hook{};
bool ai_battle_hooks_ready = false, ai_battle_placement_ready = false;
std::atomic<bool> ai_battle_sight_enabled{false}, ai_battle_tactics_enabled{false};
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
  // 그날 첫 판단 때의 위치. 이미 움직인 뒤의 판단에서는 기병 추격을 고르지 않는다(이동력이 남지 않아 실패).
  int day = -1, priority_day = -1;
  AiBattlePoint day_position;
  // 기병 추격 결과 확인용: 추격을 고른 때의 목표 병력과 자기 위치. 다음 판단(또는 다음 날)에 견준다.
  void *chase = nullptr;
  int chase_soldiers = 0, chase_turn = -1, chase_number = 0;
  AiBattlePoint chase_from;
};

// 기병 무리가 그날 함께 쫓는 목표. 먼저 고른 기병의 목표를 나머지가 따른다.
void *ai_battle_pack_target = nullptr;
int ai_battle_pack_turn = -1;

// 이번 판단의 전선 상태(ai_battle_role 이 정한다). 성 근접이면 길목을 성 바로 바깥 고리로 당기고,
// 붕괴·성 근접이면 예비 둘도 짝에 넣는다.
thread_local bool ai_battle_inner_line = false, ai_battle_commit_reserve = false;
// 전투 중 길목 부대 전력의 최고치. 지금 전력이 이것의 60% 밑이면 전선 붕괴로 본다.
std::vector<std::pair<void *, AiBattleDefenseLine>> ai_battle_lines;
AiBattleDefenseLine &ai_battle_line(void *building) {
  for (auto &[key, line] : ai_battle_lines)
    if (key == building)
      return line;
  return ai_battle_lines.emplace_back(building, AiBattleDefenseLine{}).second;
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
std::array<AiBattleRole, 60> ai_battle_roles{};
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
  // 지휘관과 「지킴」으로 묶인 부대만 거점 안 지원으로 묶는다. 나머지 자동 수비대는 두 번 이동 안에
  // 닿으면 함께 싸울 전력으로 센다. 자기 부대만 세면 수비대 전체가 한 부대씩 열세로 물러나
  // 집단 요격이 나오지 않았다(2026-12-01 시험: 남은 수비 10만, 8000 부대가 24000 부대를 홀로 견줌).
  const bool restricted = unit.commander || (assigned && role.hold);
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

void reset_ai_battle_runtime() {
  ai_battle_roles = {};
  ai_battle_posts = {};
  ai_battle_geometry = {};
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
    if (!soldiers)
      continue;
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

bool ai_battle_is_cavalry(const AiBattleUnit &unit);

// 전장 배치 덤프: 하루 한 번 건물·부대·통행 칸을 기록한다. tools/battle_layout.py 가 이 줄로 지도를 그린다.
// 화면 조작으로 부대를 보내기 전에 성·관문 위치와 거리를 확인하려고 만들었다(2026-12-01).
int ai_battle_layout_turn = -1;
const void *ai_battle_layout_root = nullptr;

void ai_battle_dump_layout(const AiBattleMap &map, const AiBattleUnit &actor) {
  const int turn = native_field<int>(map.root, 0x28);
  if (ai_battle_layout_root == map.root && ai_battle_layout_turn == turn)
    return;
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
              std::to_wstring(unit.commander) + L" 수비 " +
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

std::uint64_t ai_battle_think(void *brain) {
  const auto original = reinterpret_cast<decltype(&ai_battle_think)>(ai_battle_think_hook.original);
  if (!ai_battle_sight_enabled.load(std::memory_order_relaxed) &&
      !ai_battle_tactics_enabled.load(std::memory_order_relaxed) &&
      std::ranges::none_of(ai_battle_roles, [](const auto &role) { return role.target != nullptr; })) {
    ai_battle_diag(L"판단 훅 불림, 시야·전술 항목 모두 꺼짐");
    return original(brain);
  }
  AiBattleMap map{};
  if (!ai_read_battle_map(map, native_field<void *>(brain, 0), brain, native_field<void *>(brain, 8)))
    return original(brain);
  struct Scope {
    AiBattleMap *previous;
    ~Scope() { ai_battle_map = previous; }
  } scope{std::exchange(ai_battle_map, &map)};
  if (ai_battle_role_session != battle_session_id || ai_battle_role_root != map.root) {
    ai_battle_roles = {};
    ai_battle_posts = {};
    ai_battle_pack_target = nullptr;
    ai_battle_pack_turn = -1;
    ai_battle_lines.clear();
    ai_battle_role_session = battle_session_id;
    ai_battle_role_root = map.root;
  }
  const auto *actor = map.find(map.actor);
  if (map.defender) {
    static const bool trace = [] {
      wchar_t module[MAX_PATH]{};
      const auto size = GetModuleFileNameW(nullptr, module, MAX_PATH);
      return size && size < MAX_PATH &&
             GetFileAttributesW((std::filesystem::path(module).parent_path() / L"scripts" / L"developer_mode").c_str())
                 != INVALID_FILE_ATTRIBUTES;
    }();
    static std::atomic<std::uint64_t> sequence{};
    if (trace) {
      map.trace_id = ++sequence;
      ai_battle_trace(map, L"판단 시작");
    }
  }
  if (map.defender && actor)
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
  auto result = original(brain);
  if (map.joining && map.defender && ai_battle_tactics_enabled.load(std::memory_order_relaxed)) {
    auto &role = ai_battle_roles[actor->number - 1];
    const int day = native_field<int>(map.root, 0x28);
    const auto action = native_field<std::uint8_t>(brain, 0x4F0);
    const bool fresh = role.day == day && role.priority_day != day &&
                       ai_battle_distance(role.day_position, actor->position) == 0;
    if (role.unit == actor->object && role.model == actor->model && role.fronting && !role.target &&
        ai_battle_retry_move(action, map.joining, fresh, map.move_requested)) {
      // 원본이 이동 검사를 생략했을 때만 같은 이동 확정 함수를 쓴다.
      // 성공한 경우 AutoCommand에 돌려주는 행동도 실제 이동 계획과 일치시킨다.
      map.retry_move = true;
      role.priority_day = day;
      const auto accepted = ai_battle_move(static_cast<std::byte *>(brain) + 0xB8, &role.front);
      map.retry_move = false;
      if (static_cast<std::uint8_t>(accepted) && native_field<std::uint8_t>(brain, 0x4F0) == 1)
        result = 1;
      if (map.trace_id)
        ai_battle_trace(map, L"재배치 우선 판단 기존 행동 " + std::to_wstring(action) +
                        L" 이동 승인 " + std::to_wstring(static_cast<std::uint8_t>(accepted)));
    }
  }
  if (map.trace_id)
    ai_battle_trace(map, L"판단 끝 행동 " + std::to_wstring(native_field<std::uint8_t>(brain, 0x4F0)));
  if (map.defender) {
    auto &role = ai_battle_roles[actor->number - 1];
    if (role.unit == actor->object && role.model == actor->model && role.target &&
        native_field<std::uint8_t>(brain, 0x4F0) == 6) {
      role.failed_turn = native_field<int>(map.root, 0x28);
      role.failed_target = role.target;
      role.failed_position = role.destination;
    }
  }
  return result;
}

// 병과: 0 기타(배), 1 보병, 2 기병, 3 궁. 17~20 은 hid.dll 병종(근위병·친위대·금위궁·호표기),
// 21~26 은 우리 병종으로 soldier_type_services.inl 의 바탕 병종을 따른다(예: 단양병 24 는 보병).
int ai_battle_branch(std::uint8_t troop) {
  static constexpr std::uint8_t extra[]{1, 2, 3, 2, 2, 1, 1, 1, 2, 3};  // 17~26
  if (troop >= 1 && troop <= 12)
    return (troop - 1) / 4 + 1;
  return troop >= 17 && troop <= 26 ? extra[troop - 17] : 0;
}
bool ai_battle_is_infantry(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 1; }
bool ai_battle_is_cavalry(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 2; }
bool ai_battle_is_archer(const AiBattleUnit &unit) { return ai_battle_branch(unit.troop) == 3; }

// 길목 차단: 적 부대마다 거점까지의 걸음 지도(guard_routes)를 거꾸로 따라 내려와 「깊이」 칸에서 만나는
// 지점을 그 적의 진입 길목으로 본다. 2걸음 안의 진입점은 한 길목으로 묶고 적 전력이 큰 길목부터 쓴다.
// 기병·지휘관·예비를 뺀 수비대를 보병+궁(없으면 보보·궁궁) 두 부대 짝으로 묶어 길목마다 한 짝씩 둔다.
// 짝의 앞 부대는 길목 칸, 뒷 부대는 궁이면 거점 쪽 한 걸음 뒤, 아니면 같은 깊이 옆 칸에 선다.
struct AiBattleChoke { int cell; std::int64_t weight; };

int ai_battle_front_depth(const AiBattleRegion &guard) {
  return ai_battle_inner_line ? ai_battle_line(guard.building).inner_depth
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
      !ai_battle_keep_post(anchor.day, day, true) || anchor.center != post.center || map.geometry->find(lead->position) != anchor.cell)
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
    if (steps_of(cell) == INT32_MAX || (!ai_battle_inner_line && steps_of(cell) < depth))
      continue;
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
    auto it = std::ranges::find_if(chokes, [&](const AiBattleChoke &choke) { return within_steps(choke.cell, cell, 2); });
    if (it == chokes.end())
      chokes.push_back({cell, enemy.strength});
    else
      it->weight += enemy.strength;
  }
  std::ranges::sort(chokes, [](const AiBattleChoke &a, const AiBattleChoke &b) { return a.weight > b.weight; });
  return chokes;
}

bool ai_battle_front(AiBattleMap &map, const AiBattleUnit &self, const AiBattleRegion &guard,
                     const AiBattleUnit *reserve, const AiBattleUnit *second, AiBattlePoint &out,
                     AiBattlePoint &line_center, std::wstring &detail, bool pack) {
  const auto steps_of = [&](int cell) { return map.guard_routes.value(cell, true); };
  const int depth = ai_battle_front_depth(guard);
  const auto &cells = map.geometry->cells;
  const auto chokes = ai_battle_chokes(map, self.side, guard);
  const int day = native_field<int>(map.root, 0x28);
  auto &owners = map.front_owner;
  owners.assign(cells.size(), 0);
  std::vector<int> occupied(cells.size());
  for (std::size_t i = 0; i < map.unit_count; ++i)
    if (const int at = map.geometry->find(map.units[i].position); at >= 0)
      occupied[at] = map.units[i].number;
  std::vector<int> coverage(chokes.size(), 0);
  // 길목에 설 부대(번호 순): 자동·비지휘관·예비 아님·기병 아님.
  // 기병이 한 부대뿐이면 혼자 나가 죽지 않도록 보병처럼 길목 짝에 넣는다.
  const bool lone_cavalry = ai_battle_commit_reserve || ai_battle_pack_size(map, self.side, reserve, second) < 2;
  std::vector<const AiBattleUnit *> infantry, archers;
  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    if (unit.side != self.side || !unit.automatic || unit.commander ||
        (!ai_battle_commit_reserve && (&unit == reserve || &unit == second)) ||
        (ai_battle_is_cavalry(unit) && !lone_cavalry))
      continue;
    const auto &assigned = ai_battle_roles[unit.number - 1];
    const bool known = assigned.unit == unit.object && assigned.model == unit.model && assigned.guard == guard.building;
    if (&unit != &self && !unit.guarding && !known &&
        !(unit.mobile && ai_battle_inner_line && (guard.kind == 1 || guard.kind == 4)))
      continue;
    if ((unit.guarding && ai_battle_distance(unit.guard_position, guard.center) != 0) ||
        (!unit.guarding && assigned.unit == unit.object && assigned.model == unit.model &&
         assigned.guard && assigned.guard != guard.building))
      continue;
    auto &post = ai_battle_posts[unit.number - 1];
    if (ai_battle_post_matches(post, unit, guard) && steps_of(post.cell) != INT32_MAX &&
        map.find(post.leader) && !owners[post.cell] &&
        (!occupied[post.cell] || occupied[post.cell] == unit.number) &&
        (post.day == day || ai_battle_engaged(map, unit, guard) ||
         (ai_battle_inner_line && post.day == day - 1 &&
          std::ranges::any_of(chokes, [&](const auto &lane) {
            return ai_battle_within(map, post.center, lane.cell, 2);
          })))) {
      post.day = day;
      owners[post.cell] = unit.number;
      if (post.leader == unit.object)
        for (std::size_t k = 0; k < chokes.size(); ++k)
          if (chokes[k].cell == post.center)
            ++coverage[k];
      continue;
    }
    post = {};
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
  const auto free_cell = [&](int origin, int wanted, int number, int limit = INT32_MAX) {
    std::vector<int> ring{origin}, seen{origin};
    for (int radius = 0; radius <= 3; ++radius) {
      int best = -1;
      for (const int cell : ring)
        if ((!owners[cell] || owners[cell] == number) && steps_of(cell) != INT32_MAX &&
            (!occupied[cell] || occupied[cell] == number) && steps_of(cell) > 0 &&
            steps_of(cell) < limit && (wanted < 0 || steps_of(cell) == wanted) &&
            (best < 0 || ai_battle_distance(cells[cell].point, cells[origin].point) <
                           ai_battle_distance(cells[best].point, cells[origin].point)))
          best = cell;
      if (best >= 0)
        return best;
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
  int cell = -1;
  for (std::size_t index = 0; index < pairs.size() && !chokes.empty(); ++index) {
    const auto lane = std::min_element(coverage.begin(), coverage.end());
    const int choke_cell = chokes[lane - coverage.begin()].cell;
    ++*lane;
    const int number = pairs[index].first->number;
    int front = free_cell(choke_cell, depth, number);
    if (front < 0)
      front = free_cell(choke_cell, -1, number);
    if (front < 0)
      continue;
    owners[front] = number;
    int rear = -1;
    if (const auto *partner = pairs[index].second) {
      const int limit = ai_battle_is_archer(*partner) ? std::min(depth, steps_of(front)) : INT32_MAX;
      rear = free_cell(front, limit == INT32_MAX ? depth : limit - 1, partner->number, limit);
      if (rear < 0)
        rear = free_cell(front, -1, partner->number, limit);
      if (rear >= 0)
        owners[rear] = partner->number;
    }
    const auto remember = [&](const AiBattleUnit &unit, int slot) {
      ai_battle_posts[unit.number - 1] = {unit.object, unit.model, guard.building, pairs[index].first->object,
                                         day, depth, slot, choke_cell};
    };
    remember(*pairs[index].first, front);
    if (rear >= 0)
      remember(*pairs[index].second, rear);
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
  const auto &post = ai_battle_posts[self.number - 1];
  if (!ai_battle_post_matches(post, self, guard) || post.day != day || owners[post.cell] != self.number)
    return false;
  out = cells[post.cell].point;
  line_center = cells[post.center].point;
  const auto *leader = map.find(post.leader);
  detail = L"길목 중심 " + ai_battle_xy(line_center) + L" 선두 " + std::to_wstring(leader ? leader->number : 0) +
           (post.leader == self.object ? L" 앞" : L" 뒤") + L" 깊이 " + std::to_wstring(depth);
  return true;
}

int ai_battle_pack_size(const AiBattleMap &map, std::uint8_t side, const void *reserve, const void *second) {
  int count = 0;
  for (std::size_t index = 0; index < map.unit_count; ++index) {
    const auto &unit = map.units[index];
    count += unit.side == side && unit.automatic && !unit.commander && &unit != reserve && &unit != second &&
             ai_battle_is_cavalry(unit);
  }
  return count;
}

// 1496DE0 은 둘째 인자의 (+8 → +0x48) 좌표를 기동 목적지로 복사한다. 좌표만 담은 자리로 칸을 지정한다.
void ai_battle_march(void *context, AiBattlePoint point) {
  struct Body { std::byte pad[0x48]; AiBattlePoint point; } body{};
  body.point = point;
  struct Holder { void *unused, *body; } holder{nullptr, &body};
  const auto result = reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496DE0)(context, &holder);
  if (ai_battle_map && ai_battle_map->trace_id)
    ai_battle_trace(*ai_battle_map, L"목표 지정 " + ai_battle_xy(point) + L" 반환 " +
                    std::to_wstring(static_cast<std::uint8_t>(result)));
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
  auto &role = ai_battle_roles[self.number - 1];
  if (role.unit != self.object || role.model != self.model)
    role = {self.object, self.model};
  role.hold = false;
  auto *brain = map->brain;
  const auto policy = native_field<std::uint8_t>(brain, 0x70) ? native_field<std::uint8_t>(brain, 0x60) : 0;
  const int diag_turn = native_field<int>(map->root, 0x28);
  const auto note = [&](const std::wstring &what) {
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
  if (policy != 3 && !(policy == 1 && (!mobile || (tactics && !self.commander)))) {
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

  map->guard_routes = map->trace(self, guard->center,
                                std::max(guard->intercept_radius, self.movement * 2), true);
  if (map->approach(map->guard_routes, self.position, true) == INT32_MAX) {
    note(L"거점까지 경로 확인 실패, 원본 판단 유지");
    role = {self.object, self.model};
    return result;
  }
  const AiBattleUnit *reserve = nullptr, *second = nullptr;
  std::vector<const AiBattleUnit *> candidates;
  std::int64_t remaining = 0;
  for (std::size_t index = 0; index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    if (unit.side != self.side || !unit.automatic || !unit.guarding ||
        ai_battle_distance(unit.guard_position, guard->center) != 0 ||
        map->approach(map->guard_routes, unit.position, true) > guard->core_radius)
      continue;
    const auto &assigned = ai_battle_roles[unit.number - 1];
    if (assigned.unit == unit.object && assigned.model == unit.model && assigned.target)
      continue;
    if (unit.object != self.object)
      remaining += unit.strength;
    if (!reserve || unit.commander || (!reserve->commander && unit.strength > reserve->strength))
      reserve = &unit;
    candidates.push_back(&unit);
  }
  // 예비 말고도 가장 센 수비대 하나를 거점에 더 남긴다(2026-12-01 시험에서 성에 18060 만 남음).
  // 지휘관이 이 목록에 없으면 예비가 이미 가장 센 부대이므로 그다음 부대를 고른다.
  for (const auto *unit : candidates)
    if (unit != reserve && !unit->commander && (!second || unit->strength > second->strength))
      second = unit;
  const auto danger = map->pressure(guard->center, 0, guard->core_radius + 2);
  // 전력 열세는 바깥 전선의 신규 출동만 제한한다.
  std::int64_t own_total = 0, enemy_total = 0;
  for (std::size_t index = 0; index < map->unit_count; ++index)
    (map->units[index].side == self.side ? own_total : enemy_total) += map->units[index].strength;
  const bool outmatched = own_total * 100 < enemy_total * 60;
  if (outmatched)
    note(L"편제 부족 우리 " + std::to_wstring(own_total) + L" 적 " + std::to_wstring(enemy_total));
  // 전선 붕괴: 길목에 선 부대(기병 제외) 전력이 이번 전투 최고치의 60% 밑으로 떨어짐.
  // 돌파 또는 붕괴 시 거점별로 도착 여부를 추적하고 기동 부대와 예비를 함께 배치한다.
  auto &line = ai_battle_line(guard->building);
  std::int64_t line_now = 0;
  int arrived = 0, pending = 0;
  for (std::size_t index = 0; index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    const auto &assigned = ai_battle_roles[unit.number - 1];
    if (unit.side != self.side || !unit.automatic || unit.commander)
      continue;
    if (!ai_battle_is_cavalry(unit) && assigned.unit == unit.object && assigned.model == unit.model &&
        assigned.guard == guard->building && assigned.fronting)
      line_now += unit.strength;
    const auto &post = ai_battle_posts[unit.number - 1];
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
  line.update(diag_turn, nearest, outer_depth, guard->core_radius + 1, line_now, pending != 0);
  ai_battle_inner_line = ai_battle_commit_reserve = line.inner_depth != 0;
  if (mobile) {
    if (!ai_battle_join_defense(policy, tactics, self.commander, ai_battle_inner_line))
      return result;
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
  const bool hold = !tactics || self.commander ||
                    ai_battle_hold_reserve(ai_battle_inner_line, reserve != nullptr, reserve_self,
                                           outmatched, contact, remaining * 100 < danger * 115);
  role.hold = tactics && hold;
  note(L"병종 " + std::to_wstring(self.troop) + L" 거점 종류 " + std::to_wstring(guard->kind) + L" 지킴 " + std::to_wstring(hold) + L" 위협 " +
       std::to_wstring(danger) + L" 남은 수비 " + std::to_wstring(remaining) + L" 지휘관 " +
       std::to_wstring(self.commander) + L" 예비 " + std::to_wstring(reserve ? reserve->number : 0) + L"·" + std::to_wstring(second ? second->number : 0) +
       L" 전술 " + std::to_wstring(ai_battle_tactics_enabled.load(std::memory_order_relaxed)) +
       L" 가까운 적 " + std::to_wstring(nearest) + L"/" + std::to_wstring(outer_depth) + L" 전선 " +
       std::to_wstring(line_now) + L"/" + std::to_wstring(line.peak));
  // 기병 무리: 따로 움직일 기병이 둘 이상일 때만 기병이 대열을 떠나 함께 추격한다.
  const bool pack = !ai_battle_inner_line && ai_battle_is_cavalry(self) && self.object != (reserve ? reserve->object : nullptr) &&
                    self.object != (second ? second->object : nullptr) &&
                    ai_battle_pack_size(*map, self.side, reserve, second) >= 2;
  // 무리 전력: 함께 움직이는 기병 전력의 합. 약한 기병도 무리 전체보다 약한 적이면 함께 친다.
  std::int64_t pack_strength = 0;
  for (std::size_t index = 0; pack && index < map->unit_count; ++index) {
    const auto &unit = map->units[index];
    if (unit.side == self.side && unit.automatic && !unit.commander && &unit != reserve && &unit != second &&
        ai_battle_is_cavalry(unit))
      pack_strength += unit.strength;
  }
  int seen = 0, unreachable = 0, outnumbered = 0, outside = 0;
  const auto &self_routes = map->unit_routes(self);
  const AiBattleUnit *chosen = nullptr;
  bool breakthrough = false;
  // 점수는 거리 × 100 을 빼서 음수가 흔하다. 0에서 시작하면 거리 65 이상인 적은 늘 버려졌다.
  std::int64_t best = INT64_MIN;
  const int turn = native_field<int>(map->root, 0x28);
  if (role.day != turn) {
    role.day = turn;
    role.day_position = self.position;
  }
  const bool fresh = ai_battle_distance(role.day_position, self.position) == 0;
  // 목표 옆 칸 가운데 이번 차례에 실제로 들어갈 수 있는 가장 싼 칸. 원본 이동 칸 표가 있으면 그것으로,
  // 없으면 우리 경로 계산으로 판정한다. 첫째는 칸 번호(-1 없음), 둘째는 걸음값.
  int native_cells = 0;
  const auto attack_step = [&](const AiBattleUnit &enemy) -> std::pair<int, int> {
    std::pair<int, int> found{-1, INT32_MAX};
    const int at = map->geometry->find(enemy.position);
    if (at < 0)
      return found;
    for (const int next : map->geometry->cells[at].neighbors) {
      if (next < 0)
        continue;
      const auto point = map->geometry->cells[next].point;
      int cost = ai_battle_distance(point, self.position) == 0 ? 0 : ai_battle_native_reach(map->root, map->actor, point);
      if (cost < 0)
        cost = self_routes.value(next, false) <= self.movement ? self_routes.value(next, false) : 0;
      else
        ++native_cells;
      if ((cost > 0 || ai_battle_distance(point, self.position) == 0) && cost < found.second)
        found = {next, cost};
    }
    return found;
  };
  const bool engaged = !hold && contact;
  if (engaged)
    note(L"접전 대열 유지");
  if (!hold && !engaged && !ai_battle_inner_line) {
    for (std::size_t index = 0; index < map->unit_count; ++index) {
      const auto &enemy = map->units[index];
      if (enemy.side == self.side)
        continue;
      if (role.failed_target == enemy.object && turn <= role.failed_turn + 2 &&
          ai_battle_distance(role.failed_position, enemy.position) == 0)
        continue;
      ++seen;
      const int distance = map->approach(self_routes, enemy.position);
      if (distance == INT32_MAX) {
        ++unreachable;
        continue;
      }
      // 기병만 대열을 떠나 따로 움직인다: 이번 차례에 닿는 자기보다 약한 적은 지원 비교 없이 추격한다.
      // 보병·궁은 개별 요격을 하지 않고 전선 대열에서 싸운다.
      if (!pack)
        continue;
      if (fresh && enemy.strength < pack_strength && attack_step(enemy).first >= 0) {
        const auto score = 100000 - enemy.strength * 1000 / std::max<std::int64_t>(pack_strength, 1) - distance * 10 +
                           (enemy.commander ? 2000 : 0) +
                           // 무리의 다른 기병이 오늘 고른 목표를 함께 친다.
                           (ai_battle_pack_turn == turn && ai_battle_pack_target == enemy.object ? 50000 : 0);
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
        ++outnumbered;
        continue;
      }
      const bool can_break = own >= opposition * 2;
      const int depth = map->approach(map->guard_routes, enemy.position, true);
      // 요격은 연결된 거점 외곽, 돌파는 두 번의 이동 안에 도달하는 약한 적 집결점이다.
      if (depth == INT32_MAX || (!can_break && depth > guard->intercept_radius) ||
          (can_break && distance > self.movement * 2)) {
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
      if (score > best) {
        best = score;
        chosen = &enemy;
        breakthrough = can_break;
      }
    }
  }
  if (!hold)
    note(L"적 검토 " + std::to_wstring(seen) + L" 닿지 않음 " + std::to_wstring(unreachable) + L" 열세 " +
         std::to_wstring(outnumbered) + L" 구역 밖 " + std::to_wstring(outside) + L" 고름 " +
         std::to_wstring(chosen ? chosen->number : 0));
  std::wstring detail;
  if (chosen) {
    if (role.target != chosen->object || role.breakthrough != breakthrough)
      log_trait((breakthrough ? L"전장 돌파 부대 " : pack ? L"전장 기병 추격 부대 " : L"전장 요격 부대 ") + std::to_wstring(self.number) +
                L" 목표 " + std::to_wstring(chosen->number) +
                L" 좌표 " + std::to_wstring(chosen->position.x) + L"," + std::to_wstring(chosen->position.y) +
                L" 구역 " + std::to_wstring(map->zone(chosen->position, self.side)) + L" 평가 " + std::to_wstring(best));
    // 기병 추격은 목표 옆 칸 가운데 이번 차례에 가장 싸게 닿는 칸을 직접 목적지로 준다.
    // 목표 부대를 넘기면 원본이 제 길로 가다 다른 적 옆에서 멈춰 그 적을 친다(12-01 시험).
    int attack_cell = -1;
    if (pack && !breakthrough) {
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
             !hold && ai_battle_front(*map, self, *guard, reserve, second, front, center, detail, pack)) {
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
  } else if (role.target || role.fronting || mobile) {
    role.hold = tactics;
    reinterpret_cast<std::uint64_t (*)(void *, void *)>(native_ui_module + 0x1496EB0)(context, guard->building);
    role.target = nullptr;
    role.fronting = false;
    log_trait(L"전장 판단 부대 " + std::to_wstring(self.number) + L" 거점 수비 복귀");
  }
  return result;
}

std::uint64_t ai_battle_move(void *mover, const AiBattlePoint *destination) {
  auto *map = ai_battle_map;
  const bool trace = map && map->trace_id && mover == static_cast<std::byte *>(map->brain) + 0xB8;
  if (trace && destination && !map->retry_move) {
    const auto &role = ai_battle_roles[map->find(map->actor)->number - 1];
    const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) - native_ui_module;
    ai_battle_trace(*map, L"이동 요청 " + ai_battle_xy(*destination) + L" 호출 RVA " + std::to_wstring(caller) +
                    (role.fronting ? L" 전선 이동표 " +
                        std::to_wstring(ai_battle_native_reach(map->root, map->actor, role.front)) : L""));
  }
  const auto forward = [&](const AiBattlePoint *point) {
    const auto sent = point ? *point : AiBattlePoint{};
    const auto result = reinterpret_cast<decltype(&ai_battle_move)>(ai_battle_move_hook.original)(mover, point);
    if (trace)
      ai_battle_trace(*map, L"원본 전달 " + ai_battle_xy(sent) + L" 원본 반환 " +
                      std::to_wstring(static_cast<std::uint8_t>(result)));
    return result;
  };
  const bool tactics = ai_battle_tactics_enabled.load(std::memory_order_relaxed);
  if (map && map->retry_move && !tactics)
    return 0;
  if (destination && map && map->defender && mover == static_cast<std::byte *>(map->brain) + 0xB8 && tactics) {
    const auto &self = *map->find(map->actor);
    const auto &role = ai_battle_roles[self.number - 1];
    // 기병 추격: 원본 이동 시도(1487480)는 목적지 둘레 칸을 따로 점수 매겨 다른 적 옆 칸을 고르기도 한다.
    // 그날 고른 추격 칸이 원본 이동표로 닿으면 목적지를 그 칸으로 바꾼다.
    if (role.unit == self.object && role.chase && role.chase_turn == native_field<int>(map->root, 0x28) &&
        ai_battle_distance(*destination, role.destination) != 0 &&
        ai_battle_native_reach(map->root, map->actor, role.destination) > 0) {
      ai_battle_diag(L"기병 추격 부대 " + std::to_wstring(self.number) + L" 이동 목적지 " +
                     std::to_wstring(destination->x) + L"," + std::to_wstring(destination->y) + L" → " +
                     std::to_wstring(role.destination.x) + L"," + std::to_wstring(role.destination.y));
      const auto chase_cell = role.destination;
      return forward(&chase_cell);
    }
    // 전선 대열 유지: 자기 전선 칸이나 그 옆 칸, 또는 전선 칸에 더 가까워지는 이동만 허락한다.
    // 원본 기동 상태가 적을 쫓아 한 부대씩 대열 밖으로 나가던 것을 막는다. 제자리 공격은 그대로 된다.
    // 기병 무리도 추격하지 않는 동안은 대기 칸 둘레에 묶는다(혼자 센 적에게 붙어 죽던 것, 12-01 시험).
    if (role.unit == self.object && role.model == self.model && role.fronting && !role.target) {
      map->move_requested = true;
      const int target = map->geometry->find(role.front);
      const int next = map->geometry->find(*destination);
      if (target < 0 || next < 0)
        return map->retry_move ? 0 : forward(destination);
      const auto &geometry = *map->geometry;
      const auto table = ai_battle_move_table(map->root, self.object);
      const int start = geometry.find(self.position);
      if (start < 0 || !table.entries || table.width != geometry.source.width ||
          table.height != geometry.source.height || map->front_owner.size() != geometry.cells.size())
        return map->retry_move ? 0 : forward(destination);
      const auto reserved = [&](int i) {
        return map->front_owner[i] && map->front_owner[i] != self.number;
      };
      const auto &post = ai_battle_posts[self.number - 1];
      const bool rear = ai_battle_is_archer(self) && post.unit == self.object && post.model == self.model &&
                        post.guard == role.guard && post.leader != self.object;
      const auto *lead = rear ? map->find(post.leader) : nullptr;
      const int lead_cell = lead ? geometry.find(lead->position) : -1;
      const int lead_depth = map->guard_routes.value(lead_cell, true);
      const auto in_formation = [&](int i) {
        if (!rear)
          return true;
        return ai_battle_rear_step(map->guard_routes.value(i, true), post.depth, lead_depth);
      };
      const int here = map->guard_routes.value(start, true);
      const auto cost = [&](int i) {
        if ((rear && !ai_battle_rear_approach(here, map->guard_routes.value(i, true), post.depth,
                                              lead_depth, map->joining)) ||
            reserved(i) || native_field<void *>(geometry.source.tile(i), 0x18))
          return 0;
        return table.reach(geometry.cells[i].point);
      };
      AiBattleRoutes to_front;
      const auto distance = [&](int i) {
        if (!to_front.ready)
          to_front = map->trace(self, role.front, INT32_MAX, true, nullptr, false, map->joining);
        return to_front.value(i, false);
      };
      const int step = ai_battle_front_step(static_cast<int>(geometry.cells.size()), start, target, cost, distance);
      if (step >= 0) {
        const auto point = geometry.cells[step].point;
        if (trace)
          ai_battle_trace(*map, (step == target ? L"전선 직행 " : L"전선 접근 ") + ai_battle_xy(point));
        return forward(&point);
      }
      if (map->joining) {
        if (trace)
          ai_battle_trace(*map, L"재배치 접근 가능한 칸 없음");
        return 0;
      }
      if (next != start && !in_formation(next)) {
        if (trace)
          ai_battle_trace(*map, L"모드 거부 궁병 선두 추월 반환 0");
        return 0;
      }
      if (reserved(next)) {
        if (trace)
          ai_battle_trace(*map, L"모드 거부 다른 부대 전선 반환 0");
        return 0;
      }
      if (to_front.ready && distance(start) == INT32_MAX)
        return forward(destination);
      // 이미 자리에 섰거나 접근 칸이 없으면 기존 대열 유지 범위 안에서 행동한다.
      const int leash = ai_battle_is_archer(self) ? 2 : ai_battle_is_infantry(self) ? 0 : 1;
      const bool allowed = next == target ||
                           ai_battle_distance(*destination, role.front) < ai_battle_distance(self.position, role.front) ||
                           (ai_battle_within(*map, target, next, leash) &&
                            (!rear || lead_cell < 0 || ai_battle_within(*map, lead_cell, next, 2)));
      if (!allowed) {
        if (trace)
          ai_battle_trace(*map, L"모드 거부 전선 이탈 반환 0");
        ai_battle_diag(L"전선 부대 " + std::to_wstring(self.number) + L" 대열 이탈 이동 막음 → " +
                       std::to_wstring(destination->x) + L"," + std::to_wstring(destination->y));
        return 0;
      }
    }
    if (role.unit == self.object && role.model == self.model && role.hold && role.guard) {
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
            if (trace)
              ai_battle_trace(*map, L"모드 거부 거점 이탈 반환 0");
            return 0;
          }
        }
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
  native_field<int>(evaluation, 0x38) = static_cast<int>(std::min<std::int64_t>(priority, INT32_MAX));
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
  const std::array<void *, 6> detours{reinterpret_cast<void *>(&ai_battle_think), reinterpret_cast<void *>(&ai_battle_role),
                                     reinterpret_cast<void *>(&ai_battle_visible), reinterpret_cast<void *>(&ai_battle_rank),
                                     reinterpret_cast<void *>(&ai_battle_move),
                                     reinterpret_cast<void *>(&ai_battle_set_destination)};
  for (std::size_t index = 0; index < sites.size(); ++index) {
    if (!kept[index]->target) {
      const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + sites[index]), detours[index]);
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
      swprintf_s(text, L"전장 인공지능 훅: %llX 통합 치트 연결 위에 얹음", static_cast<unsigned long long>(sites[index]));
      log_trait(text);
    }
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
