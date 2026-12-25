#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <vector>

namespace s8::scripting::battle_group_panel {
  // 원래 정보판은 556 x 278. 흰 꼭짓점은 왼쪽 판에서 (545,128), 오른쪽 판에서 (11,128).
  constexpr int size = 218, anchor_x = 168, anchor_y = 114;
  constexpr int left_x = 545 - anchor_x, right_x = 556 - left_x - size, top = 128 - anchor_y;
  constexpr int pixels = 512, header = 56;

  // 풍운 장식은 단일 단계 BGRA8 이다. 두 빗면을 따라서는 원래 픽셀을 그대로 두고,
  // 안쪽 가장자리는 수치·특성 단추·깃발에 닿기 전에 흐리게 한다.
  inline std::vector<std::byte> texture(const std::vector<std::byte> &source, bool right) {
    if (source.size() != header + pixels * pixels * 4 || source[37] != std::byte{1} || source[38] != std::byte{0x99})
      return source;

    auto result = source;
    for (int y = 0; y < pixels; ++y) {
      const int dy = std::abs(y * size - anchor_y * pixels);
      const int beyond = std::max(0, dy - 62 * pixels);
      const int edge = std::min(69 * pixels - beyond, dy + 21 * pixels);
      const int fade = 9 * pixels + beyond;
      auto *row = result.data() + header + y * pixels * 4;

      for (int x = 0; x * size < anchor_x * pixels; ++x) {
        const int amount = edge + x * size - anchor_x * pixels;
        if (amount >= fade)
          break;

        auto &alpha = row[x * 4 + 3];
        alpha = static_cast<std::byte>(std::to_integer<int>(alpha) * std::max(0, amount) / fade);
      }

      if (right)
        for (int x = 0; x < pixels / 2; ++x)
          std::swap_ranges(row + x * 4, row + x * 4 + 4, row + (pixels - 1 - x) * 4);
    }

    return result;
  }
} // namespace s8::scripting::battle_group_panel
