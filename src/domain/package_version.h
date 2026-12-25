#pragma once

#include <charconv>
#include <compare>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>

namespace s8 {
struct PackageVersion {
    std::uint32_t major{}, minor{}, patch{}, issue{}, revision{};

    auto operator<=>(const PackageVersion &other) const {
        auto key = [](const PackageVersion &v) {
            return std::tuple{v.major, v.minor, v.patch, v.issue == 0, v.issue, v.revision};
        };

        return key(*this) <=> key(other);
    }

    bool operator==(const PackageVersion &) const = default;

    std::string string() const {
        auto text = std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
        if (issue)
            text += "-fix." + std::to_string(issue) + "." + std::to_string(revision);
        return text;
    }
};

inline std::optional<PackageVersion> parse_package_version(std::string_view text) {
    const auto number = [&](std::uint32_t &part, bool canonical = false) {
        if (text.empty())
            return false;

        const char *first = text.data();
        const auto [next, error] = std::from_chars(first, first + text.size(), part);
        if (error != std::errc{} || (canonical && next - first > 1 && *first == '0'))
            return false;

        text.remove_prefix(next - first);
        return true;
    };

    const auto consume = [&](std::string_view token) {
        if (!text.starts_with(token))
            return false;
        text.remove_prefix(token.size());
        return true;
    };

    PackageVersion v;
    // Existing stable manifests also accept zero-padded fields. Diagnostic tags are canonical.
    const bool diagnostic = text.find('-') != text.npos;
    if (!number(v.major, diagnostic) || !consume(".") || !number(v.minor, diagnostic) ||
        !consume(".") || !number(v.patch, diagnostic))
        return std::nullopt;
    if (!text.empty() && !(consume("-fix.") && number(v.issue, true) && v.issue &&
                           consume(".") && number(v.revision, true) && text.empty()))
        return std::nullopt;

    return v;
}
} // namespace s8
