#pragma once

#include "track_frame.h"

namespace nr::physics {

struct TrackBoundary {
    std::uint8_t bytes[0x24];
};

static_assert(sizeof(TrackBoundary) == 0x24);
extern std::int32_t track_segment_count_00bad920;
extern std::uint8_t* track_segments_00bcf734;
extern float track_surface_resolution_00bba5a0;
extern float track_surface_scale_0074c36c;
extern const std::uint32_t track_surface_noise_006f41d8[256];
extern const float track_one_006e97d8;
extern const float track_half_006ea44c;
extern const float track_zero_006ea454;
extern const float track_three_halves_006ea494;
extern const float track_five_006ea514;

// Only the pointer occupies ECX. All four float arguments stay on the stack.
std::uint32_t __fastcall track_boundary_nonnegative_005195d0(TrackBoundary*, float, float, float, float);
void __cdecl adjust_track_surface_00513eaa(void*, std::uint32_t, float, float, float, float*, float*);
void check_track_coordinates();

}
