#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_point_light.h"
namespace nr::graphics {
using OglLightDescriptorFactory=void* (__cdecl*)(void*,std::uint32_t,std::uint32_t);
struct OglLightDescriptorRegistration {
 OglLightDescriptorRegistration* volatile next;
 const char* volatile name;
 OglLightDescriptorFactory volatile create;
};
NR_ASSERT_LAYOUT_32((sizeof(OglLightDescriptorRegistration)==12), "");
extern OglLightDescriptorRegistration ogl_infinite_light_registration_10079e24;
extern OglLightDescriptorRegistration ogl_point_light_registration_10079e30;
extern const char ogl_infinite_light_descriptor_name_1006ecc8[24];
extern const char ogl_point_light_descriptor_name_1006ece0[21];
void* __cdecl initialize_ogl_infinite_light_registration_1000fb10();
void* __cdecl register_ogl_infinite_light_descriptor_1000fb20();
void* __cdecl initialize_ogl_point_light_registration_1000fb50();
void* __cdecl register_ogl_point_light_descriptor_1000fb60();
}
