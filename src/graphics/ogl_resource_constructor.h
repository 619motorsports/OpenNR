#pragma once
#include "ogl_named_resource.h"
#include "ogl_pbuffer.h"

namespace nr::graphics {
extern const void* const ogl_resource_table_100672b0[57];
struct OglScenePrimaryTable;
struct OglSceneAlternateTable;
extern const OglScenePrimaryTable ogl_resource_table_100671c0;
extern const OglSceneAlternateTable ogl_resource_table_100671b0;
extern const void* const ogl_resource_view_table_100654a8[25];
extern const void* const ogl_resource_view_table_1006568c[12];
extern const void* const ogl_resource_view_table_10065628[25];
extern std::uint8_t ogl_resource_guard_1017fd50[];
extern std::uint8_t ogl_resource_guard_1017fd51[];
extern std::uint8_t ogl_resource_guard_1017ad15[];
extern std::uint8_t ogl_resource_shared_1017fd60[];
extern std::uint8_t ogl_resource_shared_1017fd70[];
extern std::uint8_t ogl_resource_shared_1017ad20[];

using OglResourceElementConstructor = void* (__fastcall*)(void*);
void* __fastcall construct_ogl_resource_10050410(void*);
std::uint32_t __stdcall construct_ogl_resource_array_100059b0(void*, std::uint32_t, std::uint32_t, OglResourceElementConstructor);
void* __fastcall construct_ogl_resource_pair_10055310(void*);
void* __fastcall construct_ogl_resource_color_10055330(void*, void*, std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t);
void* __fastcall construct_ogl_resource_chain_10055350(void*);
void* __fastcall construct_ogl_resource_slot_10055370(void*);
void* __fastcall initialize_ogl_resource_slot_pool_100553a0(void*);
void* __cdecl get_ogl_resource_shared_state_10057960();
std::uint32_t __fastcall create_ogl_resource_view_10005690(void*, void*, void**);
std::uint32_t __fastcall set_ogl_resource_view_parameters_10005950(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl set_ogl_resource_rotation_10058300(void*, float, float, float);
std::uint32_t __stdcall create_ogl_resource_instance_1001d870(void*, void*, void**);
std::uint32_t __stdcall get_ogl_resource_child_view_1001daa0(void*);
std::uint32_t __stdcall dispatch_ogl_resource_child_1001dad0(void*, std::uint32_t, std::uint32_t);
}
