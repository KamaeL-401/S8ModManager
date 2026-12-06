#pragma once

#include "city_expansion.h"

namespace s8::pungun::cities {

bool install_city_night(std::uintptr_t module, const Log& log);
std::uint32_t night_month();
void restore_night_month(std::uint32_t date);

} // namespace s8::pungun::cities
