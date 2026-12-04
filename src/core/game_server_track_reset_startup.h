#pragma once
#include "game_server_track_reset_providers.h"
#include "crt_x87_acos.h"
#include "../network/tapi_static_startup.h"

namespace nr2003::core {
void __cdecl initialize_track_reset_descriptors_005a1d30();
void __cdecl initialize_track_reset_descriptor_005bea40(void*, float, float, std::uint32_t, std::uint32_t);
void __cdecl initialize_track_reset_linear_scale_005a1a70();
void __cdecl initialize_track_reset_angular_scale_005a1ad0();
void __cdecl start_track_reset_linear_scale_005a1a60();
void __cdecl start_track_reset_angular_scale_005a1ac0();
extern const std::uint8_t track_reset_range_006f6edc[];
extern const std::uint8_t track_reset_range_006f6ee0[];
}

namespace nr2003::server {
void __cdecl initialize_track_reset_descriptor_005be550(void*, float, float, std::uint32_t, std::uint32_t);
}
