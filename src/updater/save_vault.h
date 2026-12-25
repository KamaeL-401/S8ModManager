#pragma once
#include "updater.h"
#include <array>

namespace s8::updater::vault {
namespace fs = std::filesystem;
constexpr uint64_t budget = 10'000'000;
constexpr unsigned file_limit = 550;

struct Paths {
    fs::path saves, archive;
};

Paths folders();

struct Usage {
    uint64_t bytes = 0;
    unsigned files = 0;
    bool readable = true;

    std::wstring label() const;
    int percent() const;
};

Usage usage(const fs::path &directory);

struct Slot {
    bool automatic = false, pk = false;
    int number = 0;
    int maximum() const { return pk || automatic ? 50 : 30; }
    std::wstring name() const;
};

struct Row {
    Slot slot;
    fs::path archive;
    std::wstring officer, scenario, date;
    uint64_t bytes = 0, packed = 0;
    unsigned companions = 0;
    std::string digest;
};

struct Listing {
    std::vector<Row> rows;
    unsigned skipped = 0;
    std::wstring error;
};

Listing list(const Paths &, bool archived);
using Result = std::expected<void, std::wstring>;
Result store(const Paths &, const Row &);
Result restore(const Paths &, const Row &, int number, std::string_view expected_target);
std::expected<std::string, std::wstring> target_digest(const Paths &, Slot);

} // namespace s8::updater::vault
