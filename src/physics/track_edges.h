#pragma once
#include "../platform/msvc_alias.h"

#include "track_fields.h"

namespace nr::physics {

struct TrackCurveCoefficients {
    float values[5];
};
NR_ASSERT_LAYOUT_32((sizeof(float) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(TrackCurveCoefficients) == 20), "");

extern const std::uint32_t track_edge_constant_006ecfc8[1];
extern const std::uint32_t track_edge_constant_006ea668[2];
extern const std::uint32_t track_edge_constant_006e9838[2];
extern const std::uint32_t track_edge_constant_006f3e2c[1];

// The original helper consumes only the low mode byte from the stack word.
void __cdecl build_track_curve_005f65a0(const void*, double, double, std::uint32_t,
    TrackCurveCoefficients*, TrackCurveCoefficients*);

}

