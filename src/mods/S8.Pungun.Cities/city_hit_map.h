#pragma once

#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

namespace s8::pungun::cities {

// 게임과 같은 열 우선 순서. 0은 기존 판정을 유지하는 픽셀이다.
struct CityHitMap {
    static constexpr int width = 1920, height = 1080;
    std::vector<std::uint8_t> ids = std::vector<std::uint8_t>(width * height);

    // 지도 팩의 단일 BC3 G1T에서 알파만 읽는다. 패딩과 커서의 빛 번짐은 제외한다.
    bool add(const std::filesystem::path& path, int id, const std::array<int, 4>& rect,
             std::vector<std::uint8_t>& coverage) {
        const auto [left, top, w, h] = rect;
        if (id <= 0 || id > 255 || left < 0 || top < 0 || w <= 0 || h <= 0 ||
            w > width - left || h > height - top)
            return false;

        std::ifstream in(path, std::ios::binary);
        std::uint8_t header[56];
        if (!in.read(reinterpret_cast<char*>(header), sizeof(header)) ||
            std::memcmp(header, "GT1G0600", 8) || header[12] != 32 || header[16] != 1 ||
            header[32] != 4 || header[37] != 8 || header[44] != 12)
            return false;

        const int tw = 1 << (header[38] & 15), th = 1 << (header[38] >> 4);
        if (tw < w || th < h || tw < 4 || th < 4 || tw > 2048 || th > 2048)
            return false;

        std::vector<std::uint8_t> blocks(tw * th);
        if (!in.read(reinterpret_cast<char*>(blocks.data()), blocks.size()))
            return false;

        for (int y = 0; y < h; y += 4) {
            for (int x = 0; x < w; x += 4) {
                const auto* block = blocks.data() + y * tw + x * 4;
                int alpha[8] = {block[0], block[1], 0, 0, 0, 0, 0, 255};
                const int steps = alpha[0] > alpha[1] ? 7 : 5;
                for (int j = 1; j < steps; ++j)
                    alpha[j + 1] = ((steps - j) * alpha[0] + j * alpha[1]) / steps;

                std::uint64_t bits = 0;
                std::memcpy(&bits, block + 2, 6);

                for (int i = 0; i < 16; ++i, bits >>= 3) {
                    const int dx = x + i % 4, dy = y + i / 4;
                    if (dx >= w || dy >= h)
                        continue;

                    const int pos = (left + dx) * height + top + dy;
                    const int a = alpha[bits & 7];
                    if (a >= 32 && a > coverage[pos]) {
                        coverage[pos] = static_cast<std::uint8_t>(a);
                        ids[pos] = static_cast<std::uint8_t>(id);
                    }
                }
            }
        }

        return true;
    }
};

} // namespace s8::pungun::cities
