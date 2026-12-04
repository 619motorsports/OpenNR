#include "game_server_track_reset_providers.h"

namespace {
using nr2003::core::track_reset_field;

std::uint32_t receive_three(void* model, std::uint32_t tick, std::uint32_t first,
                            std::uint32_t second, std::uint32_t third) {
    track_reset_field<std::uint32_t>(model, 0x5B6) = 0;
    track_reset_field<std::uint8_t>(model, 0x5BE) = 0;
    track_reset_field<std::uint32_t>(model, 0x613) = first;
    track_reset_field<std::uint32_t>(model, 0x5BF) = tick;
    track_reset_field<std::uint32_t>(model, 0x5BA) = 1;
    track_reset_field<std::uint32_t>(model, 0x617) = second;
    track_reset_field<std::uint32_t>(model, 0x61B) = third;
    return second;
}

std::uint32_t receive_two(void* model, std::uint32_t tick, std::uint32_t first, std::uint32_t second) {
    track_reset_field<std::uint32_t>(model, 0x5B6) = 0;
    track_reset_field<std::uint32_t>(model, 0x5BA) = 0;
    track_reset_field<std::uint8_t>(model, 0x5BE) = 0;
    track_reset_field<std::uint32_t>(model, 0x5BF) = tick;
    track_reset_field<std::uint32_t>(model, 0x613) = first;
    track_reset_field<std::uint32_t>(model, 0x617) = second;
    return second;
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 005A1390 and 005A13E0.
std::uint32_t __fastcall receive_track_reset_three_005a1390(void* model, void*, std::uint32_t tick,
    std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    return receive_three(model, tick, first, second, third);
}
std::uint32_t __fastcall receive_track_reset_two_005a13e0(void* model, void*, std::uint32_t tick,
    std::uint32_t first, std::uint32_t second) {
    return receive_two(model, tick, first, second);
}
}
#else
namespace nr2003::core {
// Main 005A1880 and 005A18D0.
std::uint32_t __thiscall TrackResetReceiver::receive_three_005a1880(
    std::uint32_t tick, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    return receive_three(this, tick, first, second, third);
}
std::uint32_t __thiscall TrackResetReceiver::receive_two_005a18d0(
    std::uint32_t tick, std::uint32_t first, std::uint32_t second) {
    return receive_two(this, tick, first, second);
}
}
#endif
