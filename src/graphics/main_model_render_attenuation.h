#pragma once
#include <cstdint>

namespace nr2003::graphics {
using ModelAttenuationCallback = double (__cdecl*)(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t);
// The double declarations carry native raw ST0, without an added QWORD spill.
double __cdecl sample_model_track_attenuation_0051658a(void*, ModelAttenuationCallback);
double __cdecl model_track_attenuation_callback_00564ad0(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t);
double __cdecl mix_model_sound_curves_005577d0(void*, std::uint32_t, std::uint32_t);
// Source integration entry; returns raw ST0 through the actual shared body, with explicit caller-owned homes.
void __cdecl mix_model_sound_curves_in_frame(volatile std::uint32_t*, volatile std::uint32_t*);

extern const std::uint8_t model_attenuation_scale_006f5e38[];
extern const std::uint8_t model_attenuation_boundary_006f5e3c[];
extern std::uint8_t model_sound_curve_buffers_00bf8a08[];
extern std::uint8_t model_sound_curve_override_00bf8a88[];
extern std::uint8_t model_sound_curve_minimum_00bf8ad4[];
extern std::uint8_t model_sound_curve_maximum_00bf8ad8[];
}
