#pragma once
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern void* const ogl_infinite_light_table_100658a8[5];
extern void* const ogl_infinite_light_reference_table_100658a0[2];
extern const char ogl_infinite_light_name_1006ecf8[14];
std::uint32_t __fastcall create_ogl_infinite_light_1000fb90(void*,void*,void**);
void __fastcall set_ogl_infinite_light_direction_10010180(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
void __fastcall set_ogl_infinite_light_first_vector_100101b0(void*,void*,const void*);
void __fastcall set_ogl_infinite_light_second_vector_100101d0(void*,void*,const void*);
const char* __fastcall get_ogl_infinite_light_name_100101f0(void*);
void* __fastcall delete_ogl_infinite_light_10010200(void*,void*,std::uint32_t);
void* __fastcall delete_ogl_reference_base_10010240(void*,void*,std::uint32_t);
void __fastcall retain_ogl_light_10010260(void*);
bool __fastcall release_ogl_light_10010270(void*);
}
