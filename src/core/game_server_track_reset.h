#pragma once
#include "game_server_track_initialize.h"
#include "game_server_receive.h"
#include "game_server_session_step.h"

namespace nr2003::core {
// Native mode and packet interfaces.
std::uint32_t __cdecl track_reset_mode_005a1f80(void*);
void __cdecl build_track_reset_packet_005a2980(void*, void*);
std::uint32_t __cdecl build_track_reset_three_005a2bc0(void*, volatile std::uint32_t*, void*, void*);
std::uint32_t __cdecl build_track_reset_two_005a2c10(void*, volatile std::uint32_t*, void*);
struct TrackResetReceiver {
    std::uint32_t __thiscall receive_three_005a1880(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    std::uint32_t __thiscall receive_two_005a18d0(std::uint32_t, std::uint32_t, std::uint32_t);
};
extern const std::uint8_t track_reset_angle_limit_006f51ec[];
extern const std::uint8_t track_reset_projection_scale_006f51dc[];
extern const std::uint8_t track_reset_channel_scale_006f51f0[];
}
