#include "view_registry_geometry.h"
#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include "view_registry_renderer.h"

namespace nr2003::menus {

const float registry_aspect_limit_006f8e34 = 1.34f;
const double view_profile_decay_006f8e38[1] = {0x1.f8p-1};
const float registry_load_scale_y_006ef608[1] = {0x1.b4e81cp-10f};
const float registry_load_scale_x_006ef60c[1] = {0x1.47ae14p-10f};
const float registry_timing_samples_006ea630[1] = {12.0f};
const double registry_timing_minimum_006f0688[1] = {0x1.0c6f7a0b5ed8dp-20};

// Main .data 00754638..0075463F. Renderer code separately reads the first
// dword and reads/writes the second; the right bound is in the zero-fill range.
#pragma section(".data$registry_renderer_bounds", read, write)
__declspec(allocate(".data$registry_renderer_bounds")) std::uint32_t registry_renderer_start_00754638[1] = {1};
__declspec(allocate(".data$registry_renderer_bounds")) std::int32_t registry_renderer_left_0075463c[1] = {0xFFFF};

}
