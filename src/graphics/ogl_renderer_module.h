#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_texture_interface.h"
#include <windows.h>
#include <cstring>

void __cdecl rndSeed(int, unsigned int);

namespace nr::graphics {

struct OglRendererStorage { std::uint8_t bytes[0x6F7]; };
struct OglPoolStorage { std::uint8_t bytes[0x40]; };
#pragma pack(push, 1)
struct OglPoolInitialState { std::uint32_t words[6]; std::uint8_t flag; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(OglRendererStorage) == 0x6F7), "");
NR_ASSERT_LAYOUT_32((sizeof(OglPoolStorage) == 0x40), "");
NR_ASSERT_LAYOUT_32((sizeof(OglPoolInitialState) == 25), "");
NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 24), "");
NR_ASSERT_LAYOUT_32((sizeof(HWND) == 4), "");

struct OglSceneMatrixBank;
using OglSceneMatrixDelete = OglSceneMatrixBank* (__fastcall*)(OglSceneMatrixBank*, void*, std::uint32_t);
struct OglSceneMatrixBank {
    OglSceneMatrixDelete const* table;
    std::uint32_t matrixIndex;
    std::uint32_t matrices[32][16];
    std::uint32_t state1007ae90;
    std::uint32_t state1007ae94;
    std::uint8_t reserved[8];
    std::uint16_t state1007aea0;
    std::uint16_t state1007aea2;
    std::uint32_t state1007aea4;

    void clearState() {
        state1007ae94 = 0;
        state1007ae90 = 0;
        state1007aea2 = 0;
        state1007aea4 = 0;
    }
};
NR_ASSERT_LAYOUT_32((offsetof(OglSceneMatrixBank, matrices) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglSceneMatrixBank, state1007aea2) == 0x81a), "");
NR_ASSERT_LAYOUT_32((sizeof(OglSceneMatrixBank) == 0x820), "");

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
extern OglSceneMatrixBank ogl_scene_matrix_bank_1007a688;
extern std::uint32_t ogl_scene_matrix_markers_1007aea8[0x200];
extern std::uint8_t ogl_scene_matrix_flag_100dc2e0;
extern std::uint8_t ogl_scene_matrix_flag_100dc2e1;
extern OglSceneMatrixDelete const ogl_scene_matrix_table_1006661c[1];
void __cdecl initialize_ogl_static_10023640();
extern std::uint32_t ogl_random_seeds_1017a970[2];
extern volatile std::uint32_t ogl_texture_names_1016d9d0[0x800];
extern std::uint8_t ogl_configuration_10079ed0[0x6c];
extern const float ogl_pool_scale_100665ac;
extern const float ogl_pool_scale_100665b0;
extern char ogl_glu_module_10070d50[10];
extern char ogl_gl_module_10070d5c[13];
extern char ogl_source_path_10070f00[66];
extern char ogl_allocation_name_10070f44[16];
extern HWND volatile ogl_configuration_window_10079e8c;

extern void* const ogl_renderer_table_10065c18[132];
struct OglRendererTable;
extern const OglRendererTable ogl_renderer_table_100659f8;
extern void* ogl_pool_table_100658bc[];
extern void* ogl_pool_table_1006597c[];
extern void* ogl_pool_table_10065ef4[];
extern void* ogl_pool_table_100665a4[];
extern void* ogl_pool_table_10066560[];
extern void* ogl_pool_table_10066558[];
extern void* ogl_pool_table_10066554[];
extern void* ogl_pool_table_1006654c[];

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
