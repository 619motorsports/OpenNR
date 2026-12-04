#pragma once
#include "core/game_server_frame_decode.h"
#include "core/game_server_track_extended.h"
#include "core/game_server_session_transition.h"
#include "core/task_scheduler.h"
#include "physics/model_damage_totals.h"
#include "physics/track_surface_population.h"

namespace nr2003::core {
struct ShortModelPrediction {
    std::uint32_t __thiscall predict_0059fad0(std::int32_t, void*, std::uint32_t, std::uint32_t);
};
// Address-only native receiver. No storage size or ownership is implied.
struct ShortModelAuxiliary {
    std::uint32_t __thiscall decode_packet_005a0030(const void*, std::uint32_t rate_bits);
    std::uint32_t __thiscall accept_frame_005a01e0(
        std::uint32_t model, const void* frame, std::uint32_t tick,
        std::uint32_t rate_bits, std::uint32_t mode);
    std::uint32_t __thiscall accept_grouped_three_005a0760(
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t);
    std::uint32_t __thiscall accept_grouped_two_005a0970(
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t);
};
std::uint32_t __cdecl unpack_short_frame_005a2cc0(void*, void*, void*, void*, void*, void*, const void*);
std::uint32_t __cdecl decode_short_packet_flags_005a2f30(
    volatile std::uint32_t*, volatile std::uint32_t*, volatile std::uint32_t*, std::uint32_t);
std::uint32_t __cdecl decode_short_model_state_005a2fd0(void*, const void*);
std::uint32_t __cdecl decode_extended_model_state_005a2db0(void*, const void*);
std::uint32_t __cdecl write_track_angles_005f5a90(void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl track_direction_angles_005f5d60(void*, void*, void*, void*, const void*);
std::uint32_t __cdecl build_track_quaternion_005f7200(void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl multiply_track_quaternions_005f7050(void*, const void*, const void*);
// These two original cdecl entries return in ST0.
long double __cdecl unpack_track_position_00516e0a(std::int32_t);
long double __cdecl unpack_track_descriptor_005beaf0(const void*, std::int32_t);
extern const std::uint8_t short_model_literal_006f6f20[];
extern const std::uint8_t short_model_literal_006f6ea0[];
extern const std::uint8_t short_model_literal_006f6ea4[];
}

namespace nr2003::server {
std::uint32_t __cdecl build_track_quaternion_005f6d10(void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl multiply_track_quaternions_005f6b60(void*, const void*, const void*);
}
