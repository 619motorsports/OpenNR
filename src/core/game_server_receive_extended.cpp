#include "game_server_track_extended.h"

namespace nr2003::core {
// NR2003.exe 005A1740, 193 bytes.
__declspec(noinline) std::uint32_t __thiscall ServerModelReceiver::receive_extended_005a1740(std::uint8_t* packet) {
    std::uint8_t* input;
    __asm {
        mov eax, packet
        mov input, eax
    }
    track_reset_field<std::uint32_t>(this, 0x5B6) = 0;
    const auto mode = (track_reset_field<std::uint32_t>(input, 0x3C) >> 29) & 3u;
    track_reset_field<std::uint32_t>(this, 0x5BA) = mode;
    track_reset_field<std::uint8_t>(this, 0x5BE) = 1;
    for (std::uint32_t offset = 0; offset != 64; offset += 4)
        track_reset_field<std::uint32_t>(this, 0x5C3 + offset) = track_reset_field<std::uint32_t>(input, offset);
    const auto count = network::count10_005cebb0(track_reset_field<std::uint16_t>(input, 2) & 0x3FFu);
    track_reset_field<std::uint32_t>(this, 0x5BF) = count;
    const auto current_mode = track_reset_field<std::uint32_t>(this, 0x5BA);
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    if (current_mode == 2)
        return build_track_reset_extended_005a2530(object + 0x603, input, this);
    if (current_mode == 1)
        return build_track_reset_three_005a2bc0(object + 0x613,
            reinterpret_cast<volatile std::uint32_t*>(object + 0x617), object + 0x61B, this);
    if (current_mode == 0)
        return build_track_reset_two_005a2c10(object + 0x613,
            reinterpret_cast<volatile std::uint32_t*>(object + 0x617), this);
    return current_mode;
}
}
