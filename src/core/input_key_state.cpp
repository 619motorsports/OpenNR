#include "window_input_startup.h"

namespace nr2003::core {
std::uint32_t __cdecl press_input_key_005d0230(std::uint32_t index) {
    std::uint32_t bit = 0;
    bool toggle = false;
    switch (index) {
    case 0x10: bit = 0x10000; break;
    case 0xC0: bit = 0x20000; break;
    case 0x11: bit = 0x40000; break;
    case 0xC1: bit = 0x80000; break;
    case 0x12: bit = 0x100000; break;
    case 0xC2: bit = 0x200000; break;
    case 0x14: bit = 0x400000; toggle = true; break;
    case 0xC3: bit = 0x800000; toggle = true; break;
    case 0xC4: bit = 0x1000000; toggle = true; break;
    }
    if (bit) {
        const auto previous = window_input_word(profile_input_buttons_00f5d1ac);
        window_input_word(profile_input_buttons_00f5d1ac) = toggle ? previous ^ bit : previous | bit;
    }
    auto* key = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(profile_input_keys_00f5cd90) + index * 4u);
    const auto previous = *key;
    const auto modifiers = window_input_word(profile_input_buttons_00f5d1ac);
    window_input_byte(profile_input_flag_00f5d1a8) = 1;
    *key = (previous & 0xFE00FFFFu) | modifiers | 3;
    return index;
}

std::uint32_t __cdecl release_input_key_005d0320(std::uint32_t index) {
    std::uint32_t bit = 0;
    switch (index) {
    case 0x10: bit = 0x10000; break;
    case 0xC0: bit = 0x20000; break;
    case 0x11: bit = 0x40000; break;
    case 0xC1: bit = 0x80000; break;
    case 0x12: bit = 0x100000; break;
    case 0xC2: bit = 0x200000; break;
    }
    if (bit) {
        const auto previous = window_input_word(profile_input_buttons_00f5d1ac);
        window_input_word(profile_input_buttons_00f5d1ac) = previous & ~bit;
    }
    auto* key = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(profile_input_keys_00f5cd90) + index * 4u);
    *key &= 0xFFFFFFFEu;
    return index;
}
}
