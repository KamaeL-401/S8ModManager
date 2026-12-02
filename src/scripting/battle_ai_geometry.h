#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>

struct AiBattlePoint {
  std::int32_t x = 0, y = 0;
};

// 부대·건물·이동 명령은 열마다 반 칸씩 어긋난 좌표를 쓴다.
// #16의 지형 표는 축 좌표다. 이미 변환된 전장은 그대로 둔다.
enum class AiBattleLayout { offset, axial, unknown };

inline AiBattlePoint ai_battle_tile_point(AiBattlePoint p, AiBattleLayout layout) {
  if (layout == AiBattleLayout::axial)
    p.y += (p.x + 1) / 2;
  return p;
}

template <class Read>
AiBattleLayout ai_battle_layout(int count, Read read) {
  int width = 0, height = 0;
  bool negative_y = false;
  for (int i = 0; i < count; ++i) {
    const auto p = read(i);
    if (p.x < 0 || p.x >= count || p.y < -count || p.y >= count)
      return AiBattleLayout::unknown;
    negative_y |= p.y < 0;
    const auto converted = ai_battle_tile_point(p, AiBattleLayout::axial);
    if (converted.y < 0)
      return AiBattleLayout::unknown;
    width = std::max(width, p.x + 1);
    height = std::max(height, converted.y + 1);
  }
  if (!negative_y)
    return AiBattleLayout::offset;
  return std::int64_t(width) * height == count ? AiBattleLayout::axial : AiBattleLayout::unknown;
}

inline bool ai_battle_leaves_guard(int current, int next, int radius) {
  return current != INT32_MAX && next != INT32_MAX && next > radius && next >= current;
}

// 지형 연결은 전투별로 보관하고, 통행 비용과 점유는 부대 판단 때 읽는다.
struct AiBattleGeometry {
  struct Cell { AiBattlePoint point; std::array<int, 6> neighbors; };
  void *tiles = nullptr;
  std::vector<Cell> cells;
  std::vector<int> ordered;
  int find(AiBattlePoint point) const {
    const auto less = [&](int index, const AiBattlePoint &other) {
      const auto p = cells[index].point;
      return p.x < other.x || (p.x == other.x && p.y < other.y);
    };
    const auto it = std::lower_bound(ordered.begin(), ordered.end(), point, less);
    return it != ordered.end() && cells[*it].point.x == point.x && cells[*it].point.y == point.y ? *it : -1;
  }

  bool connect() {
    const auto layout = ai_battle_layout(static_cast<int>(cells.size()), [&](int i) { return cells[i].point; });
    if (layout == AiBattleLayout::unknown)
      return false;
    ordered.resize(cells.size());
    for (std::size_t i = 0; i < cells.size(); ++i) {
      cells[i].point = ai_battle_tile_point(cells[i].point, layout);
      ordered[i] = static_cast<int>(i);
    }
    std::sort(ordered.begin(), ordered.end(), [&](int a, int b) {
      const auto x = cells[a].point, y = cells[b].point;
      return x.x < y.x || (x.x == y.x && x.y < y.y);
    });
    for (std::size_t i = 1; i < ordered.size(); ++i) {
      const auto a = cells[ordered[i - 1]].point, b = cells[ordered[i]].point;
      if (a.x == b.x && a.y == b.y)
        return false;
    }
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
