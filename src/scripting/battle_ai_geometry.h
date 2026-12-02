#pragma once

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
