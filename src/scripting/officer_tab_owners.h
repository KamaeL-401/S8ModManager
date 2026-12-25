#pragma once
#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace s8::scripting {
  // One officer dialog tab per mod. A mod keeps its number for the run, so a tab that is taken out
  // and put back stays where it was. OfficerDetailsRequested carries the number in its high byte.
  class OfficerTabOwners {
  public:
    int find(std::string_view mod) const {
      const auto owner = std::ranges::find(owners_, mod);
      return owner == owners_.end() ? 0 : static_cast<int>(owner - owners_.begin()) + 1;
    }

    int claim(std::string_view mod) {
      if (const int number = find(mod))
        return number;

      owners_.emplace_back(mod);
      return static_cast<int>(owners_.size());
    }

    std::string owner_of(int event_page) const {
      const auto index = static_cast<std::size_t>(event_page >> 8) - 1;
      return index < owners_.size() ? owners_[index] : std::string{};
    }

  private:
    std::vector<std::string> owners_;
  };
} // namespace s8::scripting
