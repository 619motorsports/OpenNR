#pragma once
#include <cstdint>
#include "track_path_file.h"

namespace nr::physics {
// Internal math entries preserve their native extended ST0 result without a C++ spill.
void __cdecl configure_track_path_model_0050cd80();
double __fastcall derive_track_path_distance_0050b8e0(void*, void*, std::uint32_t);
std::uint32_t __fastcall build_track_path_spline_00526b90(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
void __fastcall derive_track_path_controls_0050a230(void*,void*,std::uint32_t);
long double __cdecl solve_track_path_primary_0050b200(std::uint32_t, const float*, const void*,
    const float*, const float*, float*, std::int32_t, float*);
long double __cdecl solve_track_path_secondary_0050b530(std::uint32_t, const float*, const void*,
    const float*, const float*, float*, std::int32_t, float*, float, float);
bool __cdecl compare_track_path_range_0052f2c0(float,float,float);
void __fastcall derive_track_path_offsets_0050be30(void*,void*,std::uint32_t);
long double __cdecl evaluate_track_path_response_0050baf0(std::uint32_t,std::uint32_t,float);
long double __cdecl evaluate_track_path_drag_0050a170(float);
long double __cdecl evaluate_track_path_lift_0050b4c0(float,float);
void* __cdecl selected_track_path_model_00432d10(std::int32_t);
long double __cdecl interpolate_track_path_front_00410a90(const void*, float);
long double __cdecl interpolate_track_path_rear_00410ae0(const void*, float);
long double __cdecl interpolate_track_path_front_raw_004108b0(const void*, float);
long double __cdecl interpolate_track_path_rear_raw_004108d0(const void*, float);
long double __cdecl evaluate_track_path_rear_0050a1b0(float);
long double __cdecl evaluate_track_path_front_0050a1f0(float);
long double __cdecl evaluate_track_path_power(long double, long double);
}

namespace nr2003::server {
void __cdecl configure_track_path_model_0050c890();
long double __cdecl evaluate_track_path_response_0050b600(std::uint32_t,std::uint32_t,float);
void __fastcall derive_track_path_offsets_0050b940(void*,void*,std::uint32_t);
long double __cdecl evaluate_track_path_drag_00509c80(float);
long double __cdecl evaluate_track_path_rear_00509cc0(float);
long double __cdecl evaluate_track_path_front_00509d00(float);
long double __cdecl evaluate_track_path_lift_0050afd0(float,float);
long double __cdecl solve_track_path_primary_0050ad10(std::uint32_t, const float*, const void*,
    const float*, const float*, float*, std::int32_t, float*);
long double __cdecl solve_track_path_secondary_0050b040(std::uint32_t, const float*, const void*,
    const float*, const float*, float*, std::int32_t, float*, float, float);
void __fastcall derive_track_path_controls_00509d40(void*,void*,std::uint32_t);
long double __cdecl interpolate_track_path_front_00410a90(const void*, float);
long double __cdecl interpolate_track_path_rear_00410ae0(const void*, float);
// ECX is the receiver, EDX is unused at entry, and the remaining arguments are on the stack.
// The distance return is live in ST0; the spline result is read from AL.
double __fastcall derive_track_path_distance_0050b3f0(void*, void*, std::uint32_t);
std::uint32_t __fastcall build_track_path_spline_005266a0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
}
