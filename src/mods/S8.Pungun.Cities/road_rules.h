#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>
#include "../../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"

namespace s8::pungun::cities {
struct RoadRules {
    using Pair = std::array<int, 2>;
    static constexpr int slots = 68;
    bool enabled = false;
    std::vector<Pair> add, remove;
    std::array<std::array<std::uint8_t, slots>, slots> units{};
    std::array<int, 4> percent{100, 135, 115, 180};

    int limit(int a, int b, int original) const {
        if (a < 1 || a >= slots || b < 1 || b >= slots || !units[a][b])
            return original;
        return std::min(original, int(units[a][b]));
    }

    bool read(const nlohmann::json& doc, int count) {
        if (count >= slots) return false;
        if (!doc.contains("roads")) return true;
        enabled = true;
        const auto& config = doc.at("roads");
        const auto pairs = [](const nlohmann::json& list, int last, std::vector<Pair>& output) {
            if (!list.is_array()) return false;
            for (const auto& row : list) {
                if (!row.is_array() || row.size() != 2 || !row[0].is_number_integer() || !row[1].is_number_integer())
                    return false;
                const auto pair = row.get<Pair>();
                if (pair[0] < 1 || pair[1] < 1 || pair[0] > last || pair[1] > last || pair[0] == pair[1])
                    return false;
                output.push_back(pair);
            }
            return true;
        };
        if (!pairs(config.at("addNative"), 51, add) || !pairs(config.at("removeNative"), 51, remove))
            return false;
        constexpr const char* names[]{"가도", "산길", "수로", "잔도"};
        std::array<std::array<bool, slots>, slots> assigned{};
        for (int i = 0; i < 4; ++i) {
            const auto& rule = config.at("types").at(names[i]);
            const int cap = rule.at("maxUnits").get<int>();
            percent[i] = rule.at("costPercent").get<int>();
            if (cap < 1 || cap > 10 || percent[i] < 100 || percent[i] > 400) return false;
            const auto value = static_cast<std::uint8_t>(cap);
            if (!i) {
                for (auto& row : units) row.fill(value);
                continue;
            }
            std::vector<Pair> routes;
            if (!pairs(config.at("routes").at(names[i]), count, routes)) return false;
            for (auto [a,b] : routes) {
                if (assigned[a][b]) return false;
                assigned[a][b] = assigned[b][a] = true;
                units[a][b] = units[b][a] = value;
            }
        }
        return true;
    }
};
} // namespace s8::pungun::cities
