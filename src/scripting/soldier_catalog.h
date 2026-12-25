#pragma once
#include "../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"
#include <Windows.h>
#include <array>
#include <optional>
#include <string>
#include <vector>

namespace s8::scripting {
inline std::wstring soldier_text(const nlohmann::json &v, int max_length);

struct SoldierOverride {
  unsigned id;
  std::optional<std::uint8_t> cost, attack, defense, initiative, damage, range;
  std::wstring name;

  void apply(std::byte *record) const {
    // 통합치트가 채우기 전의 빈 기록은 그대로 둔다.
    if (!record || std::to_integer<unsigned>(record[8]) != id || record[0x15] == std::byte{})
      return;

    if (cost) record[0x11] = std::byte{*cost};
    if (initiative) record[0x12] = std::byte{*initiative};
    if (damage) record[0x13] = std::byte{*damage};
    if (range) record[0x14] = std::byte{*range};
    if (attack) record[0x15] = std::byte{*attack};
    if (defense) record[0x16] = std::byte{*defense};
  }
};

inline std::vector<SoldierOverride> read_soldier_overrides(const nlohmann::json &rows) {
  if (!rows.is_array())
    throw std::invalid_argument("soldierOverrides");

  std::array<bool, 21> used{};
  std::vector<SoldierOverride> result;

  for (const auto &row : rows) {
    const auto &id = row.at("id");
    if (!id.is_number_integer() || id < 1 || id > 20 || used[id.get<unsigned>()])
      throw std::invalid_argument("soldierOverrides.id");

    used[id.get<unsigned>()] = true;
    auto field = [&](const char *key, int low, int high = 255) -> std::optional<std::uint8_t> {
      auto it = row.find(key);
      if (it == row.end() || it->is_null()) return {};
      if (!it->is_number_integer() || *it < low || *it > high)
        throw std::invalid_argument(key);

      return it->get<std::uint8_t>();
    };

    result.push_back({id.get<unsigned>(), field("cost", 0), field("attack", 1), field("defense", 1),
                      field("initiative", 0), field("damage", 0), field("range", 0, 3),
                      row.contains("name") && !row.at("name").is_null() ? soldier_text(row.at("name"), 6) : L""});
  }

  return result;
}

struct OwnSoldierType {
  std::uint8_t id, base, cost, attack, defense;
  std::wstring name, description;
  std::uint8_t model{};
};

inline std::wstring soldier_text(const nlohmann::json &v, int max_length) {
  const auto &s = v.get_ref<const std::string &>();
  if (s.empty() || s.size() > 4u * max_length || s.find_first_of("\r\n\0", 0, 3) != std::string::npos)
    throw std::invalid_argument("soldier text");

  std::wstring wide(max_length, L'\0');
  int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), static_cast<int>(s.size()), wide.data(),
      max_length);
  if (!n)
    throw std::invalid_argument("soldier text length");

  wide.resize(n);
  return wide;
}

inline std::wstring soldier_unlocks(const nlohmann::json &techniques, unsigned id) {
    std::wstring unlocks;
    for (const auto &technique : techniques) {
      for (const auto &effect : technique.at("effects")) {
        if (effect.value("kind", "") != "soldierType" || effect.value("amount", 0) != id)
          continue;

        if (!unlocks.empty())
          unlocks += L" / ";
        unlocks += soldier_text(technique.at("name"), 48);
        break;
      }
    }

    return unlocks.empty() ? L"  (풍운 기법으로 편제 불가)" : L"  해금 기법 「" + unlocks + L"」";
}

// Keep all strings and the two model lookups on the same immutable startup snapshot.
inline std::vector<OwnSoldierType> read_soldier_catalog(const nlohmann::json &root) {
  using Json = nlohmann::json;
  const auto &rows = root.at("soldierTypes");
  const auto &techniques = root.at("techniques");
  if (!rows.is_array() || rows.size() < 6 || rows.size() > 9 || !techniques.is_object())
    throw std::invalid_argument("soldierTypes");

  auto number = [](const Json &v, int low, int high) {
    if (!v.is_number_integer() || v < low || v > high)
      throw std::invalid_argument("soldier type value");
    return v.get<std::uint8_t>();
  };

  std::vector<OwnSoldierType> result;
  for (const auto &row : rows) {
    OwnSoldierType type{number(row.at("id"), 21, 29), number(row.at("base"), 1, 12),
                        number(row.at("cost"), 0, 255), number(row.at("attack"), 1, 255),
                        number(row.at("defense"), 1, 255), soldier_text(row.at("name"), 6),
                        soldier_text(row.at("description"), 80), number(row.at("model"), 1, 12)};

    if (type.id != 21 + result.size() || (type.base - 1) / 4 != (type.model - 1) / 4)
      throw std::invalid_argument("soldier id or model");

    type.description += soldier_unlocks(techniques, type.id);
    result.push_back(std::move(type));
  }

  return result;
}
} // namespace s8::scripting
