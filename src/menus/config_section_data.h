#pragma once

namespace nr2003::menus::config {
extern const volatile double x_section_camber_limit_0042f390;
extern const volatile double section_height_limit_0042f398;
extern const volatile double section_offset_limit_0042f3a0;
extern const volatile double w_section_height_limit_0042f3f0;
extern const volatile double vertex_copy_upper_0042f828;
extern const volatile float vertex_copy_lower_0042f830;

using ConfigGeometryCallback = void(__cdecl*)(void*);
extern ConfigGeometryCallback volatile geometry_loaded_callback_00436d08;
extern ConfigGeometryCallback volatile appearance_load_hook_00446870;
} // namespace nr2003::menus::config
