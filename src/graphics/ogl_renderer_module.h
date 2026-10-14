#pragma once

#include "ogl_texture_interface.h"
#include <Windows.h>
#include <cstring>

void __cdecl rndSeed(int, unsigned int);

namespace nr::graphics {

struct OglRendererStorage { std::uint8_t bytes[0x6F7]; };
struct OglPoolStorage { std::uint8_t bytes[0x40]; };
#pragma pack(push, 1)
struct OglPoolInitialState { std::uint32_t words[6]; std::uint8_t flag; };
#pragma pack(pop)
static_assert(sizeof(OglRendererStorage) == 0x6F7);
static_assert(sizeof(OglPoolStorage) == 0x40);
static_assert(sizeof(OglPoolInitialState) == 25);
static_assert(sizeof(CRITICAL_SECTION) == 24);

// Only individual field accesses and the actual allocations prove these records.
template<class T> T ogl_module_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, sizeof(value));
    return value;
}
template<class T> void ogl_module_store(void* object, std::size_t offset, T value) {
    std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, sizeof(value));
}

extern OglPoolStorage* ogl_pool_1007a664;
extern OglPoolStorage* ogl_pool_1007a668;
extern OglPoolStorage* ogl_pool_1007a66c;
extern CRITICAL_SECTION ogl_renderer_lock_10079e70;
extern std::uint32_t ogl_renderer_state_1007ae90;
extern std::uint32_t ogl_renderer_state_1007ae94;
extern std::uint16_t ogl_renderer_state_1007aea2;
extern std::uint32_t ogl_renderer_state_1007aea4;
extern std::uint32_t ogl_random_seeds_1017a970[2];
extern const float ogl_pool_scale_100665ac;
extern const float ogl_pool_scale_100665b0;
extern char ogl_glu_module_10070d50[10];
extern char ogl_gl_module_10070d5c[13];
extern char ogl_source_path_10070f00[66];
extern char ogl_allocation_name_10070f44[16];

// Actual native tables and code labels remain unresolved, without guessed extents or prototypes.
extern void* ogl_renderer_table_10065c18[];
extern void* ogl_renderer_table_100659f8[];
extern void* ogl_pool_table_100658bc[];
extern void* ogl_pool_table_1006597c[];
extern void* ogl_pool_table_10065ef4[];
extern void* ogl_pool_table_100665a4[];
extern void* ogl_pool_table_10066560[];
extern void* ogl_pool_table_10066558[];
extern void* ogl_pool_table_10066554[];
extern void* ogl_pool_table_1006654c[];
extern const std::uint8_t ogl_callback_code_10011ef0[];
extern const std::uint8_t ogl_callback_code_10011f10[];
extern const std::uint8_t ogl_callback_code_10011f90[];

extern "C" std::int32_t __cdecl rendererBind(void**);
extern "C" void __cdecl rendererUnbind();
void* __cdecl allocate_ogl_renderer_10001000(std::uint32_t, ...);
OglRendererStorage* __fastcall construct_ogl_renderer_100126e0(OglRendererStorage*);
void __fastcall destroy_ogl_renderer_100128d0(OglRendererStorage*);
std::uint32_t __fastcall ready_ogl_renderer_10015b20(const OglRendererStorage*);
OglRendererStorage* __fastcall delete_ogl_renderer_10015b40(OglRendererStorage*, void*, std::uint8_t);
void __fastcall release_ogl_renderer_child_10014cab(OglRendererStorage*);
void __cdecl end_ogl_renderer_10014874();
std::int32_t __cdecl begin_ogl_pools_10021c60();
void __cdecl end_ogl_pools_10021e00();
void __cdecl set_ogl_pool_parameter_10021e40(float);
void __fastcall initialize_ogl_pool_state_10015920(OglPoolInitialState*);
void check_ogl_renderer_module_primitives();

}
