#pragma once

#include "city_expansion.h"
#include "mid_hook.h"

namespace s8::pungun::cities {

std::vector<MidHook> prepare_transport_trace(std::uintptr_t module, int slots, const Log& log);

}
