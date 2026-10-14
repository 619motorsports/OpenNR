#include "startup_audio.h"

#include <cassert>

namespace nr2003::menus {

void check_sound_array_constructor() {
    std::uint8_t storage[16];
    for (auto& byte : storage) byte = 0xA5;

    const std::uint32_t counts[] = {0U, 0x80000001U, 0xFFFFFFFFU};
    for (const auto count : counts) {
        construct_sound_sample_array_00401fc0(storage + 4, 0xBD, count, nullptr);
        for (const auto byte : storage) assert(byte == 0xA5);
    }
}

}
