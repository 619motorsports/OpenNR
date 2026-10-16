#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 005A1880, 67 bytes. Keep the original incoming-word read/store order.
__declspec(noinline) std::uint32_t __thiscall TrackResetReceiver::receive_three_005a1880(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto first = incoming[1];
    track_reset_field<std::uint32_t>(this, 0x5B6) = 0;
    track_reset_field<std::uint8_t>(this, 0x5BE) = 0;
    const auto tick = incoming[0];
    track_reset_field<std::uint32_t>(this, 0x613) = first;
    const auto third = incoming[3];
    track_reset_field<std::uint32_t>(this, 0x5BF) = tick;
    const auto second = incoming[2];
    track_reset_field<std::uint32_t>(this, 0x5BA) = 1;
    track_reset_field<std::uint32_t>(this, 0x617) = second;
    track_reset_field<std::uint32_t>(this, 0x61B) = third;
    return second;
}

// NR2003.exe 005A18D0, 53 bytes. EAX returns the complete second output word.
__declspec(noinline) std::uint32_t __thiscall TrackResetReceiver::receive_two_005a18d0(
    std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto first = incoming[1];
    track_reset_field<std::uint32_t>(this, 0x5B6) = 0;
    track_reset_field<std::uint32_t>(this, 0x5BA) = 0;
    track_reset_field<std::uint8_t>(this, 0x5BE) = 0;
    const auto tick = incoming[0];
    track_reset_field<std::uint32_t>(this, 0x5BF) = tick;
    const auto second = incoming[2];
    track_reset_field<std::uint32_t>(this, 0x613) = first;
    track_reset_field<std::uint32_t>(this, 0x617) = second;
    return second;
}
}
