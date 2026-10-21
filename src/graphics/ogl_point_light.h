#pragma once
#include "ogl_infinite_light.h"
namespace nr::graphics {
extern void* const ogl_point_light_archive_table_100658c4[2];
extern void* const ogl_point_light_reference_table_100658d0[17];
extern void* const ogl_point_light_table_10065914[6];
extern void* const ogl_light_archive_base_table_1006592c[2];
extern void* const ogl_light_reference_base_table_10065938[17];
extern const char ogl_point_light_name_1006ed08[11];
extern std::uint8_t ogl_light_registry_1017a910[];
extern std::uint8_t ogl_point_light_registry_1007a65c[];
std::uint32_t __fastcall create_ogl_point_light_1000fce0(void*,void*,void**);
void __fastcall destroy_ogl_point_light_1000fdb0(void*);
void __fastcall set_ogl_point_light_position_10010290(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
void __fastcall set_ogl_point_light_first_vector_100102b0(void*,void*,const void*);
void __fastcall set_ogl_point_light_second_vector_100102d0(void*,void*,const void*);
void* __fastcall get_ogl_point_light_position_100102f0(void*,void*,void*);
const char* __fastcall get_ogl_point_light_name_10010310(void*);
void* __fastcall delete_ogl_point_light_10010320(void*,void*,std::uint32_t);
void* __fastcall construct_ogl_point_light_10010350(void*);
void __fastcall retain_ogl_point_light_archive_100103f0(void*);
bool __fastcall release_ogl_point_light_archive_10010400(void*);
void* __fastcall get_ogl_light_reference_10016c00(void*);
void* __cdecl create_ogl_infinite_light_descriptor_1000fc20(void*,std::uint32_t,std::uint32_t);
void* __cdecl create_ogl_point_light_descriptor_1000fde0(void*,std::uint32_t,std::uint32_t);
void* __cdecl create_ogl_infinite_light_reference_10010120(void*,std::uint32_t,std::uint32_t);
void* __cdecl create_ogl_point_light_reference_10010150(void*,std::uint32_t,std::uint32_t);
void* __fastcall get_ogl_light_array_end_100103d0(void*,void*,void**);
}
