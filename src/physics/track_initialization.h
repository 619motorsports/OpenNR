#pragma once
#include "../platform/msvc_alias.h"

#include "track_coordinates.h"

namespace nr2003::menus {
std::int32_t __cdecl mem_allocate_005cfce4(void**, std::uint32_t);
void __cdecl mem_free_005cfccc(void*);
}

namespace nr::physics {

struct alignas(4) TrackFpuState {
    std::uint32_t words[27];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackFpuState) == 108), "");

extern float track_float_00bcf6f8;
extern float track_float_00bad934;
extern float track_float_00ba7218;
extern float track_float_00bad910;
extern float track_float_00bcf6f0;
extern std::int32_t track_word_00b9cbb4;
extern std::int32_t track_word_00b9cf58;
extern std::int32_t track_word_00bb3f54;
extern std::int32_t track_word_00ba724c;
extern const std::uint32_t track_constant_006f45d8[1];
extern const std::uint32_t track_constant_006f4628[2];
extern const std::uint32_t track_constant_006ed00c[1];
extern const std::uint32_t track_constant_006ea478[1];
extern const std::uint32_t track_constant_006f4620[1];
extern const std::uint32_t track_constant_006f461c[1];
extern const std::uint32_t track_constant_006e9808[2];
extern const std::uint32_t track_constant_006e97f8[2];
extern const std::uint32_t track_constant_006f4638[2];
extern const std::uint32_t track_constant_006efb78[2];
extern const std::uint32_t track_constant_006ea4b0[2];
extern const std::uint32_t track_constant_006f4640[2];
extern const std::uint32_t track_constant_006f4630[1];

std::uint32_t __cdecl initialize_track_segments_00510b70(const void*);
long double __cdecl track_sample_spacing_005170aa();
double __cdecl initialize_track_segment_00510f00(const void*, float, std::int32_t);
std::uint32_t __cdecl allocate_track_surface_samples_005108f0(const void*);
void __cdecl free_track_surface_samples_00510a80();
void __cdecl free_track_segments_00510b00();
void __cdecl save_track_fpu_0056772e(TrackFpuState*, std::uint32_t rounding, std::uint32_t precision);
void __cdecl restore_track_fpu_0056775d(const TrackFpuState*);
void check_track_fpu();
void check_track_x87_runtime();

// Original x87 entries consume and return ST0.
void __cdecl track_x87_006c6ea0();
void __cdecl track_x87_006c6df0();
void __cdecl track_x87_006c6d40();
void __cdecl build_track_field_005113ba(const void*, void*, float);
void __cdecl build_track_field_005114aa(const void*, void*);
void __cdecl build_track_field_005115ea(const void*, void*, std::int32_t);
void __cdecl build_track_field_0051172a(const void*, void*);
void __cdecl build_track_field_0051177a(const void*, void*);
void __cdecl build_track_field_005117ba(const void*, void*, std::int32_t);
void __cdecl build_track_field_0051193a(const void*, void*);
void __cdecl build_track_field_00511aca(const void*, void*);
void __cdecl build_track_field_00511c9a(const void*, void*, std::int32_t);
void __cdecl build_track_links_0051208a(std::int32_t);

}

