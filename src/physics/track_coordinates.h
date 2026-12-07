#pragma once
#include "../platform/msvc_alias.h"

#include "track_frame.h"

namespace nr::physics {

struct TrackBoundary {
    std::uint8_t bytes[0x24];
};

struct TrackSurfacePoint { float x, y, z; };

#pragma pack(push, 1)
struct TrackSurfaceFrame {
    TrackSurfacePoint origin;
    std::uint8_t reserved_0c[0x28];
    float tangent_x, tangent_y, distance, lateral;
    std::uint8_t reserved_44[0x10];
    std::uint32_t token;
    float basis[9];
    std::uint8_t reserved_7c[0x1c];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(TrackSurfacePoint) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(TrackSurfaceFrame) == 0x98 && alignof(TrackSurfaceFrame) == 1), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackSurfaceFrame, tangent_x) == 0x34 && offsetof(TrackSurfaceFrame, token) == 0x54), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackSurfaceFrame, basis) == 0x58), "");

NR_ASSERT_LAYOUT_32((sizeof(TrackBoundary) == 0x24), "");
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
std::uint32_t __cdecl sample_track_surface_0051669a(
    const TrackSurfaceFrame*, std::int32_t, const TrackSurfacePoint*, TrackSurfacePoint*,
    TrackSurfacePoint*, TrackSurfacePoint*, std::uint32_t*);
// The scale returns directly in ST0. Curved segments replace the incoming argument word.
float __cdecl track_surface_distance_scale_00516e5a(const TrackSurfaceFrame*);
void check_track_coordinates();

}

namespace nr2003::server {
std::uint32_t __cdecl sample_track_surface_005161aa(
    const nr::physics::TrackSurfaceFrame*, std::int32_t, const nr::physics::TrackSurfacePoint*,
    nr::physics::TrackSurfacePoint*, nr::physics::TrackSurfacePoint*, nr::physics::TrackSurfacePoint*,
    std::uint32_t*);
float __cdecl track_surface_distance_scale_0051696a(const nr::physics::TrackSurfaceFrame*);
}
