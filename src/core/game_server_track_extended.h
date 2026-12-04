#pragma once
#include "game_server_track_reset_providers.h"
#include "../physics/track_links.h"

namespace nr2003::core {
void __cdecl build_live_short_model_packet_005a2280(void*);
std::uint32_t __cdecl build_track_reset_extended_005a2530(void*, void*, void*);
float* __cdecl build_track_normal_basis_005f5e50(float* output, float* tangent, float* normal);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void*, void*, void*, const void*);
extern const std::uint8_t track_frame_angle_006f4a4c[];
}

namespace nr2003::server {
std::uint32_t __fastcall receive_embedded_car_packet_005a1250(void*, void*, std::uint8_t*);
void __cdecl build_live_short_model_packet_005a1d90(void*);
std::uint32_t __cdecl build_track_reset_extended_005a2040(void*, void*, void*);
float* __cdecl build_track_normal_basis_005f5960(float* output, float* tangent, float* normal);
std::uint32_t __cdecl extract_track_frame_angles_005f6fd0(void*, void*, void*, const void*);
}
