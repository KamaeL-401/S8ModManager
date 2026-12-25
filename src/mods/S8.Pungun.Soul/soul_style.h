#pragma once
#include <cstdint>
#include <iterator>

namespace s8::pungun::soul {
struct OfficerSpeech { std::uint8_t style, variant; };

inline constexpr OfficerSpeech officer_speech[] = {
    {0, 0},
#include "soul_styles.inc"
};

static_assert(std::size(officer_speech) == 1001);

inline constexpr unsigned style_of(unsigned id) {
    return id < std::size(officer_speech) ? officer_speech[id].style : 0;
}

inline constexpr unsigned variant_of(unsigned id) {
    return id < std::size(officer_speech) ? officer_speech[id].variant : 0;
}
}
