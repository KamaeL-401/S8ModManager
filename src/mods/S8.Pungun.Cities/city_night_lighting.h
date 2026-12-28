#pragma once

#include "mid_hook.h"
#include "city_expansion.h"
#include <array>
#include <atomic>

namespace s8::pungun::cities {
unsigned current_light_city();
unsigned current_city_environment();
bool is_city_night();
bool is_city_dawn();
bool city_night_camera_active();
bool council_room_night();
unsigned city_dawn_environment();
bool prepare_night_lighting(std::uintptr_t module, const Log& log, std::array<MidHook, 4>& hooks);
void enable_night_lighting();
void install_city_materials(const Log& log, bool (*night_camera)());
}
