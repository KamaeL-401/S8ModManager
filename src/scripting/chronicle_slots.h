#pragma once
#include <cstddef>
#include <cstdint>
// Published rooms 0..56 (units 0..227) must never move.
// Only the next-version build may claim rooms after the 40 editor books.
namespace chronicle_slots {
constexpr std::size_t legacy = 17, users = 40, stages = 4;
constexpr std::size_t first_extra = legacy + users;
#ifdef PUNGUN_NEXT_CHRONICLES
constexpr std::size_t extra = 8;
#else
constexpr std::size_t extra = 0;
#endif
constexpr std::size_t groups = first_extra + extra, units = groups * stages;

constexpr std::uint16_t group(std::size_t room) {
  return static_cast<std::uint16_t>(room < legacy ? 284 + room : 283 - (room - legacy));
}

constexpr std::uint16_t event(std::size_t slot) {
  if (slot >= first_extra * stages)
    return static_cast<std::uint16_t>(1168 + slot - first_extra * stages);
  return static_cast<std::uint16_t>(slot < legacy * stages ? 1100 + slot :
      1096 - (slot / stages - legacy) * stages + slot % stages);
}

// Invalid IDs map to a sentinel outside the binding array.
constexpr std::size_t unit(std::uint32_t id) {
  if (id >= 1168 && id < 1168 + extra * stages)
    return first_extra * stages + id - 1168;
  if (id >= 1100 && id < 1100 + legacy * stages)
    return id - 1100;
  if (id < 1100 - users * stages || id >= 1100)
    return units;

  return (legacy + (1099 - id) / stages) * stages + (id - 940) % stages;
}

static_assert([] {
  for (std::size_t i = 0; i < units; ++i)
    if (unit(event(i)) != i || group(i / stages) < 244 - extra || group(i / stages) > 300)
      return false;
  return event(67) == 1167 && event(68) == 1096 && event(224) == 940 && event(227) == 943 &&
         group(56) == 244 && unit(939) == units && unit(1200) == units &&
         (extra == 0 ? unit(1168) == units :
          group(57) == 243 && group(64) == 236 && event(228) == 1168 && event(259) == 1199);
}());
}
