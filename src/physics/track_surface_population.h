#pragma once

#include "track_initialization.h"
#include "core/random.h"

namespace nr::physics {

extern float surface_amplitudes_00bad900[4];
extern float surface_lengths_00ba71c4[4];
extern float surface_next_sample_00ba72ec;
extern std::int32_t surface_sample_index_00bb3f5c;
extern const std::uint32_t surface_milli_006ea67c;
extern const std::uint32_t surface_eighth_006f4614;
extern const std::uint32_t surface_epsilon_006f4618;
extern const std::uint32_t surface_limit_006f45dc;
extern const std::uint32_t surface_three_quarters_006ed6c8;
extern const std::uint32_t surface_quarter_006ea50c;
extern const std::uint32_t surface_default_record_006f45e0[12];

void __cdecl build_surface_sample_values_00510100(void*, const void*, float, float, std::int32_t);
void __cdecl subdivide_surface_samples_005101c0(void*, float, float, float, float, float, float);
void __cdecl midpoint_surface_sample_005102e0(float*, float*, float, float, float, float, float);
// Original extended result occupies ST0.
void __cdecl surface_random_offset_005103a0(float);
void __cdecl populate_track_surface_samples_005105c0(const void*);
void check_track_surface_population();

}
