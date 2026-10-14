#pragma once

#include "track_edges.h"

namespace nr::physics {

extern const std::uint32_t track_link_constant_006ed098[2];
extern const std::uint32_t track_link_constant_006f4650[2];
extern const std::uint32_t track_link_constant_006ef4c8[2];
extern const std::uint32_t track_link_constant_006ec6d8[1];
extern const std::uint32_t track_link_constant_006ea508[1];
extern const std::uint32_t track_link_constant_006f465c[1];
extern const std::uint32_t track_link_constant_006f4658[1];
extern const std::uint32_t track_link_constant_006efad8[1];
extern const std::uint32_t track_link_constant_006f8b88[1];

// Original callers consume only AL. The bodies retain upper-register residue.
std::uint8_t __cdecl track_bounds_overlap_0051236a(const void*, const void*);
std::uint8_t __cdecl track_line_bounds_overlap_005123ca(float, float, float, float, const void*);
std::uint8_t __cdecl track_segments_intersect_005124ea(float, float, float, float, float, float, float, float);
void __cdecl build_track_bounds_005125ba(const void*, void*);
std::uint8_t __cdecl track_line_intersection_00512d7a(float, float, float, float, float, float, float, float, float*, float*);
void __cdecl build_track_edge_planes_00512dea(void*, const void*, const void*);
// ECX is the original object pointer. EDX is unused. RET 16 retains thiscall cleanup.
void __fastcall calculate_track_point_00519540(const void*, void*, float, float, float*, float*);
void __cdecl normalize_track_vector_005f6a70(float*);
void check_track_link_math();

}

