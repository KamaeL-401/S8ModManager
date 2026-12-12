#pragma once
#include <cstddef>
#include <cstdint>
// Logical slot IDs 0..67 are stable.
// User groups grow backwards into unused PK rows, stages still run forwards.
namespace chronicle_slots {
constexpr std::size_t legacy = 17, users = 40, stages = 4;
constexpr std::size_t groups = legacy + users, units = groups * stages;
constexpr std::uint16_t group(std::size_t room) {
  return static_cast<std::uint16_t>(room < legacy ? 284 + room : 283 - (room - legacy));
}
constexpr std::uint16_t event(std::size_t slot) {
  return static_cast<std::uint16_t>(slot < legacy * stages ? 1100 + slot :
      1096 - (slot / stages - legacy) * stages + slot % stages);
}
// Invalid IDs map to a sentinel outside the binding array.
constexpr std::size_t unit(std::uint32_t id) {
  if (id >= 1100 && id < 1100 + legacy * stages)
    return id - 1100;
  if (id < 1100 - users * stages || id >= 1100)
    return units;
  return (legacy + (1099 - id) / stages) * stages + (id - 940) % stages;
}
static_assert([] {
  for (std::size_t i = 0; i < units; ++i)
    if (unit(event(i)) != i || group(i / stages) < 244 || group(i / stages) > 300)
      return false;
  return event(67) == 1167 && event(68) == 1096 && event(224) == 940 && event(227) == 943 &&
         unit(939) == units && unit(1168) == units;
}());
}
