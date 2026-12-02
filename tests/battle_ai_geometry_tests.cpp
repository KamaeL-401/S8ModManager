#include "../src/scripting/battle_ai_geometry.h"

#undef NDEBUG
#include <cassert>

void battle_ai_geometry() {
  // Issue #16: first occupied row of each column in the terrain dump.
  constexpr int first[] = {0, -1, -1, -2, -2, -3, -3, -4, -4, -5, -5, -6, -6, -7, -7,
                           -8, -8, -9, -9, -10, -10, -11, -11, -12, -12, -13, -13, -14, -14, -15};
  constexpr AiBattlePoint positions[] = {
      // Day 1: buildings, attackers, defenders.
      {23, 13}, {2, 16}, {11, 17},
      {13, 2}, {15, 2}, {5, 16}, {5, 18}, {7, 11}, {8, 9}, {5, 5}, {4, 4}, {6, 16}, {6, 18},
      {27, 12}, {22, 13}, {22, 15}, {25, 12}, {22, 14}, {24, 12},
      // Day 2: buildings, attackers, defenders.
      {23, 13}, {2, 16}, {11, 17},
      {19, 5}, {24, 4}, {10, 17}, {10, 16}, {11, 9}, {12, 8}, {14, 1}, {13, 1}, {8, 17}, {9, 18},
      {27, 12}, {22, 13}, {22, 15}, {25, 12}, {22, 14}, {24, 12},
      // Day 3: buildings, attackers, defenders.
      {23, 13}, {2, 16}, {11, 17},
      {22, 6}, {27, 11}, {10, 17}, {10, 16}, {21, 14}, {21, 13}, {23, 3}, {11, 16}, {10, 18},
      {27, 12}, {22, 13}, {22, 15}, {25, 12}, {22, 14}, {24, 12},
  };
  for (bool axial : {true, false}) {
    AiBattleGeometry map;
    // Reverse tile order to check that lookup preserves native tile indices.
    for (int x = 29; x >= 0; --x)
      for (int y = 19; y >= 0; --y)
        map.cells.push_back({{x, y + (axial ? first[x] : 0)}, {}});
    assert(map.connect());
    for (auto p : positions)
      assert(map.find(p) == 599 - (20 * p.x + p.y));
    for (int i = 0; i < 600; ++i) {
      const auto &cell = map.cells[i];
      assert(map.find(cell.point) == i);
      for (int dir = 0; dir < 6; ++dir) {
        const int next = cell.neighbors[dir];
        if (next >= 0)
          assert(map.cells[next].neighbors[(dir + 3) % 6] == i);
      }
    }
    const auto &base = map.cells[map.find({23, 13})];
    assert(base.neighbors[3] == map.find({22, 12}));
    assert(base.neighbors[4] == map.find({22, 13}));
    // Day 3: attacker 6 is two steps from the base via defender 22.
    assert(map.cells[base.neighbors[4]].neighbors[3] == map.find({21, 13}));
    assert(map.find({30, 13}) == -1);
  }

  AiBattleGeometry invalid;
  invalid.cells = {{{0, -1}, {}}, {{1, 0}, {}}};
  assert(!invalid.connect());
  invalid.cells = {{{0, 0}, {}}, {{0, 0}, {}}};
  assert(!invalid.connect());

  assert(!ai_battle_leaves_guard(INT32_MAX, INT32_MAX, 5));
  assert(!ai_battle_leaves_guard(3, INT32_MAX, 5));
  assert(!ai_battle_leaves_guard(INT32_MAX, 6, 5));
  assert(!ai_battle_leaves_guard(4, 5, 5));
  assert(!ai_battle_leaves_guard(7, 6, 5));
  assert(ai_battle_leaves_guard(5, 6, 5));
  assert(ai_battle_leaves_guard(6, 6, 5));
}
