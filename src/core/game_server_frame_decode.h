#pragma once
#include "game_server_track_reset_providers.h"
#include "../physics/model_initialize.h"

namespace nr2003::core {
std::uint32_t __cdecl decode_extended_frame_005a2d70(void*, const void*);
void __cdecl forward_track_position_005f5a30(void*, const void*);
void* __cdecl write_track_quaternion_005f5a60(void*, const void*);
void* __cdecl write_track_quaternion_matrix_005f6e40(void*, const void*);
}
