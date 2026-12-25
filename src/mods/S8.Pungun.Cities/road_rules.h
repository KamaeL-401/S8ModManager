#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>
#include "../../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"

namespace s8::pungun::cities {
struct RoadSettings {
    static constexpr std::array<const char*, 4> names{"가도", "산길", "수로", "잔도"};
    std::array<int, 4> percent{100, 135, 115, 180};
    std::array<std::uint8_t, 4> caps{10, 7, 8, 4};

    // Only publish a complete set. A* uses unweighted distance as a lower
    // bound, so a multiplier below 1 would invalidate its heuristic.
    bool read(const nlohmann::json& types, bool legacy = false) {
        RoadSettings next;
        const char* key = legacy ? "costPercent" : "distanceMultiplier";

        for (std::size_t i = 0; i < names.size(); ++i) {
            if (!types.contains(names[i])) return false;

            const auto& row = types.at(names[i]);
            if (!row.contains(key) || !row.at(key).is_number() ||
                !row.contains("maxUnits") || !row.at("maxUnits").is_number_integer())
                return false;

            const auto& cap = row.at("maxUnits");
            const double pct = row.at(key).get<double>() * (legacy ? 1.0 : 100.0);
            if (cap < 1 || cap > 10 || !std::isfinite(pct) || pct < 100 || pct > 400 ||
                std::abs(pct - std::round(pct)) > 1e-7)
                return false;

            next.percent[i] = static_cast<int>(std::round(pct));
            next.caps[i] = cap.get<std::uint8_t>();
        }

        *this = next;
        return true;
    }
};

struct RoadRules {
    using Pair = std::array<int, 2>;
    static constexpr int slots = 68;
    bool enabled = false;
    std::vector<Pair> add;
    std::vector<std::vector<int>> remove;  // original endpoints with required stops in order
    std::array<std::array<std::uint8_t, slots>, slots> units{};
    RoadSettings settings;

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

        if (!pairs(config.at("addNative"), 51, add) || !config.at("removeNative").is_array())
            return false;

        for (const auto& path : config.at("removeNative")) {
            if (!path.is_array() || path.size() < 2 || path.size() > slots) return false;

            std::array<bool, slots> seen{};
            std::vector<int> ids;

            for (std::size_t n = 0; n < path.size(); ++n) {
                const auto& value = path[n];
                if (!value.is_number_integer() || value < 1 || value > count) return false;

                const int id = value.get<int>();
                const bool endpoint = n == 0 || n + 1 == path.size();
                if (seen[id] || (id <= 51) != endpoint) return false;

                seen[id] = true;
                ids.push_back(id);
            }

            remove.push_back(std::move(ids));
        }

        const auto& names = RoadSettings::names;
        std::array<std::array<bool, slots>, slots> assigned{};

        for (std::size_t i = 0; i < names.size(); ++i) {
            const auto value = settings.caps[i];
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

        if (config.contains("additionalSurfaces")) {
            const auto& extra = config.at("additionalSurfaces");
            if (!extra.is_object()) return false;

            for (std::size_t i = 0; i < names.size(); ++i) {
                if (!extra.contains(names[i])) continue;

                std::vector<Pair> routes;
                if (!pairs(extra.at(names[i]), count, routes)) return false;

                for (auto [a,b] : routes)
                    units[a][b] = units[b][a] = std::min(units[a][b], settings.caps[i]);
            }
        }

        return true;
    }
};
} // namespace s8::pungun::cities
