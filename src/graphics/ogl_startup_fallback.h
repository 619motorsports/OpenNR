#pragma once

#include "ogl_startup_profile.h"
#include "ogl_named_region_construct_draw.h"
#include "ogl_texture_pressure.h"

namespace nr::graphics {

extern std::uint8_t ogl_configuration_10079ed0[];
extern const float ogl_configuration_limit_10066178;
extern const float ogl_configuration_limit_1006617c;
extern const float ogl_configuration_limit_10066184;

std::uint32_t __cdecl initialize_ogl_profile_1001a5d0();
std::uint32_t __fastcall select_ogl_profile_defaults_1001af90(void*);

}
