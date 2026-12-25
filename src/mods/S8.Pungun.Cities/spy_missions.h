#pragma once
#include "mid_hook.h"
#include <array>
#include <iosfwd>

namespace s8::pungun::cities {
  // One accepted 1934630 invocation builds a list containing its single target.
  // Persist IDs and the native log entry's value fields, never engine pointers.
  struct SpyMission {
    int month{}, commander{}, officer{}, force{}, origin{}, target{}, owner{}, duration{};
    int notice{}, completed{}, logEntry{}, credits{}, progress{};
    std::array<unsigned char, 0x298> history{};
  };

  using SpyMissions = std::vector<SpyMission>;
  SpyMissions spy_snapshot(std::array<unsigned char, 16> *intel = nullptr);
  void restore_spies(SpyMissions);
  void read_spies(std::istream &);
  void write_spies(std::ostream &, const SpyMissions &);
  void capture_spy_grant(Registers &);
  bool install_spy_missions(std::uintptr_t module, int lastCity);
  bool travel_save_ready();
  void write_city_intel(std::uintptr_t world, int city, unsigned char duration);
} // namespace s8::pungun::cities
