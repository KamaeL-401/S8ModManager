#pragma once

#include <cstdint>
#include <ranges>
#include <vector>

namespace s8::scripting {
  struct OfficerArea {
    int x, y, width, height, action;
  };

  // The action of the area under a point, the one added last first; -1 for none.
  inline int officer_area_at(const std::vector<OfficerArea> &areas, std::int64_t x, std::int64_t y) {
    for (const auto &area : areas | std::views::reverse)
      if (x >= area.x && x < area.x + area.width && y >= area.y && y < area.y + area.height)
        return area.action;
    return -1;
  }
} // namespace s8::scripting
