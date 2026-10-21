#pragma once
#include "main_model_render_update.h"

namespace nr2003::network {
void __cdecl model_render_direction_005634a0(void*, void*);
// The complete extended result stays in ST0. No double return narrows it.
void __cdecl model_render_strength_00563530(void*, void*);
std::uint32_t __cdecl emit_model_render_adjustment_00583a00(void*, void*, std::uint32_t, std::uint32_t);
// Genuine native event provider and unsized state views.
std::uint32_t __cdecl emit_model_render_particles_005835b0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
extern const std::uint8_t model_render_constant_006f5d00[];
extern const std::uint8_t model_render_constant_006f5e24[];
extern std::uint8_t model_render_guard_00c08764[];
extern std::uint8_t model_render_direction_00c5345c[];
extern std::uint8_t model_render_scale_00c11fec[];
extern std::uint8_t model_render_minimum_00c533a8[];
extern std::uint8_t model_render_maximum_00c533b8[];
extern std::uint8_t model_render_points_00c533c8[];
}
