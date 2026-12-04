#pragma once
#include <cstdint>

namespace nr::graphics {
struct OglNoisePacket {
    union {
        std::uint32_t words[6];
        float values[6];
    };
};
static_assert(sizeof(OglNoisePacket) == 24);

void finish_noise_overlay(volatile OglNoisePacket*, volatile std::uint32_t*);
}
