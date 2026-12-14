#pragma once
#include "../../third_party/nlohmann_json/single_include/nlohmann/json.hpp"
#include <Windows.h>
#include <array>
#include <string>
#include <vector>

namespace s8::scripting {
struct OwnSoldierType {
  std::uint8_t id, base, cost, attack, defense;
  std::wstring name, description;
  std::uint8_t model{};
};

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
  auto text = [](const Json &v, int max_length) {
    const auto &s = v.get_ref<const std::string &>();
    if (s.empty() || s.size() > 4u * max_length || s.find_first_of("\r\n\0", 0, 3) != std::string::npos)
      throw std::invalid_argument("soldier text");
    std::wstring wide(max_length, L'\0');
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), static_cast<int>(s.size()), wide.data(), max_length);
    if (!n)
      throw std::invalid_argument("soldier text length");
    wide.resize(n);
    return wide;
  };
  std::vector<OwnSoldierType> result;
  for (const auto &row : rows) {
    OwnSoldierType type{number(row.at("id"), 21, 29), number(row.at("base"), 1, 12),
                        number(row.at("cost"), 0, 255), number(row.at("attack"), 1, 255),
                        number(row.at("defense"), 1, 255), text(row.at("name"), 6),
                        text(row.at("description"), 80), number(row.at("model"), 1, 12)};
    if (type.id != 21 + result.size() || (type.base - 1) / 4 != (type.model - 1) / 4)
      throw std::invalid_argument("soldier id or model");
    std::wstring unlocks;
    for (const auto &technique : techniques) {
      for (const auto &effect : technique.at("effects")) {
        if (effect.value("kind", "") != "soldierType" || effect.value("amount", 0) != type.id)
          continue;
        if (!unlocks.empty())
          unlocks += L" / ";
        unlocks += text(technique.at("name"), 48);
        break;
      }
    }
    type.description += unlocks.empty() ? L"  (편제 불가)" : L"  해금 기법 「" + unlocks + L"」";
    result.push_back(std::move(type));
  }
  return result;
}
} // namespace s8::scripting
