#include "../src/scripting/battle_ai_geometry.h"

#undef NDEBUG
#include <cassert>

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace {
struct Battlefield {
  std::vector<std::byte> tiles, records;
  AiBattleTiles table;
  AiBattleGeometry map;

  Battlefield(int w, int h) : tiles(w * h * 0x40), records(w * h * 12),
      table{tiles.data(), records.data(), records.data() + records.size(), w, h, w * h} {
    for (int i = 0; i < table.count; ++i) {
      auto *record = records.data() + i * 12;
      AiBattlePoint p{i / h, i % h};
      std::memcpy(record, &p, sizeof(p));
      std::memcpy(table.tile(i), &record, sizeof(record));
      p.y -= (p.x + 1) / 2;
      std::memcpy(table.tile(i) + 8, &p, sizeof(p));
    }
  }

  void check() {
    assert(map.connect(table));
    for (int i = 0; i < table.count; ++i) {
      const auto &cell = map.cells[i];
      assert(map.find(cell.point) == i);
      for (int dir = 0; dir < 6; ++dir) {
        const int next = cell.neighbors[dir];
        if (next >= 0)
          assert(map.cells[next].neighbors[(dir + 3) % 6] == i);
      }
    }
  }
};

// Optional integration test. Set SAN8R_GAME_DIR to the PK installation.
// LINK entries 3 and 8..57 are selected by the game's battlefield loader (1D5F680).
void installed_battlefields(const std::filesystem::path &game) {
  std::ifstream file(game / "RES_PK" / "res_0000.bin", std::ios::binary);
  const auto read = [&](void *dst, int size) {
    file.read(static_cast<char *>(dst), size);
    assert(file);
  };
  const auto word = [&] {
    std::uint32_t value;
    read(&value, 4);
    return value;
  };
  assert(word() == 0x4b4e494c && word() >= 58);
  int building_count = 0;
  for (int id = 0; id < 51; ++id) {
    const int entry = id ? id + 7 : 3;
    file.seekg(16 + 8 * entry);
    const auto offset = word(), length = word();
    file.seekg(offset);
    assert(word() == 0x015fe655);
    file.ignore(2);
    const auto width = word(), height = word();
    assert(width == 30 && height == 20);
    Battlefield field(width, height);
    // Packed records occupy 10 bytes on disk, 12 bytes in the runtime vector.
    for (int i = 0; i < field.table.count; ++i)
      read(field.records.data() + i * 12, 10);
    field.check();
    file.ignore(64);
    const int buildings = file.get();
    assert(buildings > 0 && 6079u + 11u * buildings <= length);
    int bases = 0;
    for (int j = 0; j < buildings; ++j) {
      const int kind = file.get();
      AiBattlePoint point;
      read(&point, 8);
      file.ignore(2);
      const int index = field.map.find(point);
      assert(index >= 0);
      if (kind == 1) {
        ++bases;
        if (entry == 38) assert(index == 23 * 20 + 13);
        if (entry == 48) assert(index == 23 * 20 + 2);
      }
    }
    assert(bases == 1);
    building_count += buildings;
  }
  std::printf("PK battlefields passed: 51 maps, 30600 tiles, %d buildings\n", building_count);
}
} // namespace

void battle_ai_geometry() {
  assert(ai_battle_keep_post(4, 4, false)); // Reinforcements cannot reshuffle today's pairs.
  assert(ai_battle_keep_post(3, 4, true));
  assert(!ai_battle_keep_post(3, 4, false));
  assert(!ai_battle_keep_post(2, 4, true));
  // Slot 6. The enemy broke through on day 5 while the defenders were outmatched.
  AiBattleDefenseLine castle;
  castle.update(4, 10, 10, 6, 70727, false);
  assert(!castle.inner_depth);
  castle.update(5, 8, 10, 6, 3481, false);
  assert(castle.inner_depth == 6);
  assert(!ai_battle_hold_reserve(true, true, true, true, false, false));
  assert(ai_battle_join_defense(1, true, false, true));
  assert(!ai_battle_join_defense(1, true, true, true));
  assert(!ai_battle_join_defense(1, false, false, true));
  assert(!ai_battle_join_defense(1, true, false, false));
  // Day 6. Unit 14 moving out of the core must not cancel its new post.
  castle.update(6, 2, 10, 6, 19737, true);
  assert(castle.inner_depth == 2);
  assert(!ai_battle_hold_reserve(true, false, false, true, false, true));
  assert(ai_battle_hold_reserve(false, false, false, true, false, true));
  castle.update(6, 11, 10, 6, 39453, false);
  assert(castle.inner_depth == 2);
  castle.update(7, 11, 10, 6, 39453, true);
  assert(castle.inner_depth == 2);
  castle.update(7, 11, 10, 6, 39453, false);
  assert(!castle.inner_depth && !castle.peak);
  // Losses alone can trigger regrouping. Another stronghold is unaffected.
  AiBattleDefenseLine camp;
  camp.update(1, INT32_MAX, 5, 4, 100, false);
  camp.update(2, 6, 5, 4, 60, false);
  assert(!camp.inner_depth);
  camp.update(2, 6, 5, 4, 59, false);
  assert(camp.inner_depth == 4 && !castle.inner_depth);
  assert(ai_battle_rear_step(9, 10, 10));
  assert(!ai_battle_rear_step(10, 10, 10));
  assert(!ai_battle_rear_step(12, 10, 10));
  assert(!ai_battle_rear_step(9, 10, 8)); // Lead is still approaching.
  assert(!ai_battle_rear_step(INT32_MAX, 10, 10));
  // Unit 13 starts outside the new inner line. A reachable intermediate
  // cell need not be behind the leader yet, but cannot advance farther out.
  const int rear_depth[] = {7, 1, 6, 8, 7};
  const int remaining[] = {8, 0, 6, 4, 9};
  const auto approach = [&](bool joining) {
    return ai_battle_front_step(5, 0, 1, [&](int i) {
      return i >= 2 && ai_battle_rear_approach(7, rear_depth[i], 2, 2, joining) ? 1 : 0;
    }, [&](int i) { return remaining[i]; });
  };
  assert(approach(true) == 2);
  assert(approach(false) == -1);
  assert(!ai_battle_rear_approach(1, 2, 2, 2, true));
  assert(!ai_battle_rear_approach(7, INT32_MAX, 2, 2, true));
  // Unit 16 attacked without a move request. Never replace an existing
  // move, a special action, or an attack after moving or reaching the post.
  for (int action = 0; action <= 6; ++action)
    assert(ai_battle_retry_move(action, true, true, false) == (action == 2 || action == 6));
  assert(!ai_battle_retry_move(2, false, true, false));
  assert(!ai_battle_retry_move(2, true, false, false));
  assert(!ai_battle_retry_move(2, true, true, true));
  // Unit 18 can spend its entire move on the post. If blocked, choose the
  // nearest reachable approach, skipping occupied/reserved cells (cost 0).
  int costs[] = {0, 60, 48, 32, 0, 12};
  int steps[] = {6, 0, 2, 2, 1, 5};
  const auto pick = [&] {
    return ai_battle_front_step(6, 0, 1, [&](int i) { return costs[i]; }, [&](int i) { return steps[i]; });
  };
  assert(pick() == 1);
  costs[1] = 0;
  assert(pick() == 3);
  costs[3] = 0;
  assert(pick() == 2);
  steps[0] = 2;
  assert(pick() == -1);
  steps[0] = INT32_MAX;
  assert(pick() == -1);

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
  Battlefield field(30, 20);
  field.check();
  const auto &map = field.map;
  for (auto p : positions)
    assert(map.find(p) == 20 * p.x + p.y);
  const auto &base = map.cells[map.find({23, 13})];
  assert(base.neighbors[3] == map.find({22, 12}));
  assert(base.neighbors[4] == map.find({22, 13}));
  // Day 3: attacker 6 is two steps from the base via defender 22.
  assert(map.cells[base.neighbors[4]].neighbors[3] == map.find({21, 13}));
  assert(map.find({30, 13}) == -1);
  assert(map.find({23, -10}) == -1);
  assert(map.find({23, 2}) == 462);

  Battlefield small(4, 7);
  small.check();
  auto invalid = small.table;
  --invalid.records_end;
  assert(!small.map.connect(invalid));
  invalid = small.table;
  ++invalid.height;
  assert(!small.map.connect(invalid));
  std::memset(small.table.tile(0), 0, sizeof(void *));
  assert(!small.map.connect(small.table));
  std::memcpy(small.table.tile(0), small.table.tile(1), sizeof(void *));
  assert(!small.map.connect(small.table));
  std::memcpy(field.records.data(), field.records.data() + 12, sizeof(AiBattlePoint));
  assert(!field.map.connect(field.table));
  assert(field.map.find({0, 0}) == -1 && field.map.cells.empty());

  wchar_t *game = nullptr;
  assert(_wdupenv_s(&game, nullptr, L"SAN8R_GAME_DIR") == 0);
  if (game) {
    installed_battlefields(game);
    std::free(game);
  }

  assert(!ai_battle_leaves_guard(INT32_MAX, INT32_MAX, 5));
  assert(!ai_battle_leaves_guard(3, INT32_MAX, 5));
  assert(!ai_battle_leaves_guard(INT32_MAX, 6, 5));
  assert(!ai_battle_leaves_guard(4, 5, 5));
  assert(!ai_battle_leaves_guard(7, 6, 5));
  assert(ai_battle_leaves_guard(5, 6, 5));
  assert(ai_battle_leaves_guard(6, 6, 5));
}
