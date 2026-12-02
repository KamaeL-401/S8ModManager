#pragma once

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <array>
#include <cstdint>
#include <vector>

struct AiBattlePoint {
  std::int32_t x = 0, y = 0;
};

// PK 1.1.3: 1D74D00은 x * height + y 순서로 12바이트 원본 레코드를 타일에 연결한다.
// tile+0은 부대·건물과 같은 좌표를 담은 레코드 포인터. tile+8은 거리 계산용 축 좌표다.
struct AiBattleTiles {
  std::byte *tiles = nullptr, *records = nullptr, *records_end = nullptr;
  int width = 0, height = 0, count = 0;
  bool operator==(const AiBattleTiles &) const = default;

  bool valid() const {
    const auto begin = reinterpret_cast<std::uintptr_t>(records);
    const auto end = reinterpret_cast<std::uintptr_t>(records_end);
    return tiles && records && count > 0 && count <= 20000 && width > 0 && height > 0 &&
           std::int64_t(width) * height == count && end >= begin && end - begin >= std::size_t(count) * 12;
  }

  // 원본 칸 조회(1D76A40)와 같은 범위 검사와 인덱스.
  int find(AiBattlePoint p) const {
    return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height ? p.x * height + p.y : -1;
  }

  std::byte *tile(int index) const { return tiles + index * 0x40; }

  // valid()를 통과한 표에서만 호출한다. 잘못 연결된 포인터는 역참조하지 않는다.
  std::byte *read(int index, AiBattlePoint &point) const {
    if (index < 0 || index >= count)
      return nullptr;
    std::byte *record;
    std::memcpy(&record, tile(index), sizeof(record));
    if (record != records + index * 12)
      return nullptr;
    std::memcpy(&point, record, sizeof(point));
    return find(point) == index ? record : nullptr;
  }
};

inline bool ai_battle_leaves_guard(int current, int next, int radius) {
  return current != INT32_MAX && next != INT32_MAX && next > radius && next >= current;
}

inline bool ai_battle_keep_post(int assigned, int today, bool engaged) {
  return assigned == today || (assigned >= 0 && assigned == today - 1 && engaged);
}

struct AiBattleDefenseLine {
  std::int64_t peak = 0;
  int inner_depth = 0, threatened_day = -1;

  // 붕괴·돌파 후에는 같은 날 또는 재배치 중에 바깥 전선으로 되돌아가지 않는다.
  void update(int day, int nearest, int outer, int inner, std::int64_t strength, bool moving) {
    if (!inner_depth)
      peak = std::max(peak, strength);
    if (nearest < outer || (!inner_depth && strength * 100 < peak * 60)) {
      const int depth = std::clamp(nearest - 1, 2, inner);
      inner_depth = inner_depth ? std::min(inner_depth, depth) : depth;
      threatened_day = day;
    } else if (inner_depth && day > threatened_day && !moving) {
      inner_depth = 0;
      peak = 0;
    }
  }
};

inline bool ai_battle_hold_reserve(bool regroup, bool has_reserve, bool reserve_self,
                                   bool outmatched, bool contact, bool danger) {
  return !regroup && (!has_reserve || reserve_self || (outmatched && !contact) || danger);
}

inline bool ai_battle_join_defense(int policy, bool tactics, bool commander, bool regroup) {
  return policy == 1 && tactics && !commander && regroup;
}

// 깊이는 거점에서 지형을 따라 센 걸음 수다. 짝 궁병은 선두보다 거점 쪽에 선다.
inline bool ai_battle_rear_step(int depth, int line_depth, int leader_depth) {
  return depth < line_depth && depth < leader_depth;
}

// 이미 선두 밖에 있는 궁병은 합류 경로의 중간 칸도 쓸 수 있다.
// 후보 중 목표까지의 경로가 짧아지는 칸만 front_step에서 선택한다.
inline bool ai_battle_rear_approach(int current, int next, int line, int leader, bool regroup) {
  return ai_battle_rear_step(next, line, leader) ||
         (regroup && current != INT32_MAX && next <= current &&
          !ai_battle_rear_step(current, line, leader));
}

inline bool ai_battle_retry_move(int action, bool joining, bool fresh, bool attempted) {
  return joining && fresh && !attempted && (action == 2 || action == 6);
}

// 비용이 양수인 빈 칸만 후보로 받는다. 같은 거리면 이동 비용이 낮은 칸을 쓴다.
template <class Cost, class Distance>
int ai_battle_front_step(int count, int start, int target, Cost cost, Distance distance) {
  if (start < 0 || start >= count || target < 0 || target >= count || start == target)
    return -1;
  if (cost(target) > 0)
    return target;
  int best = -1, remaining = distance(start), best_cost = 0;
  if (remaining == INT32_MAX)
    return -1;
  for (int i = 0; i < count; ++i) {
    const int spent = cost(i);
    if (spent <= 0)
      continue;
    const int steps = distance(i);
    if (steps < remaining || (steps == remaining && spent < best_cost)) {
      best = i;
      remaining = steps;
      best_cost = spent;
    }
  }
  return best;
}

// 지형 연결은 전투별로 보관하고, 통행 비용과 점유는 부대 판단 때 읽는다.
struct AiBattleGeometry {
  struct Cell { AiBattlePoint point; std::array<int, 6> neighbors; };
  AiBattleTiles source;
  std::vector<Cell> cells;
  int find(AiBattlePoint point) const { return source.find(point); }

  bool connect(AiBattleTiles table) {
    source = {};
    cells.clear();
    if (!table.valid())
      return false;
    cells.resize(table.count);
    for (int i = 0; i < table.count; ++i) {
      if (!table.read(i, cells[i].point)) {
        cells.clear();
        return false;
      }
    }
    source = table;
    constexpr std::array<AiBattlePoint, 6> directions{{{1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}, {0, 1}}};
    for (auto &cell : cells) {
      const int axial_y = cell.point.y - (cell.point.x + 1) / 2;
      for (std::size_t direction = 0; direction < directions.size(); ++direction) {
        const int x = cell.point.x + directions[direction].x;
        const int y = axial_y + directions[direction].y + (x + 1) / 2;
        cell.neighbors[direction] = find({x, y});
      }
    }
    return true;
  }
};
