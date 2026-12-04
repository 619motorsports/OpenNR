#include "ogl_renderer_module.h"
#include "ogl_renderer_factories.h"
#include "ogl_drawable.h"
#include "ogl_effect_textures.h"
#include "ogl_material_factory.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_perspective_view.h"
#include "ogl_point_light.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_shader_cache.h"
#include "ogl_white_resource.h"
#include <initializer_list>
#include <intrin.h>
#include "ogl_compiled_state.h"
#include "surface_conversion.h"
#include <algorithm>

namespace nr::graphics {

void* ogl_renderer_interface_10079e64 = nullptr;
OglPoolStorage* ogl_pool_1007a664 = nullptr;
OglPoolStorage* ogl_pool_1007a668 = nullptr;
OglPoolStorage* ogl_pool_1007a66c = nullptr;
// Separate renderer-owned pointer cells in the native loader-zero data.
alignas(void*) std::uint8_t ogl_point_light_registry_1007a65c[4]{};
alignas(void*) std::uint8_t ogl_shader_registry_1007a660[4]{};
alignas(void*) std::uint8_t ogl_light_registry_1017a910[4]{};
alignas(void*) std::uint8_t ogl_material_draw_view_1017a90c[4]{};
void* ogl_frustum_plane_manager_1017a914 = nullptr;
// rend_ogl.dll 1016D9D0..1016F9CF: texture name slots, initially zero.
volatile std::uint32_t ogl_texture_names_1016d9d0[0x800];
CRITICAL_SECTION ogl_renderer_lock_10079e70{};
OglSceneMatrixBank ogl_scene_matrix_bank_1007a688{};
std::uint32_t ogl_scene_matrix_markers_1007aea8[0x200]{};
std::uint8_t ogl_scene_matrix_flag_100dc2e0 = 0;
std::uint8_t ogl_scene_matrix_flag_100dc2e1 = 0;
std::uint32_t ogl_random_seeds_1017a970[2]{};
alignas(std::uint32_t) std::uint8_t ogl_pow_fast_mode_1017a978[4]{};
const float ogl_pool_scale_100665ac = 1.0f / 60.0f;
const float ogl_pool_scale_100665b0 = 1.0f / 3600.0f;
char ogl_glu_module_10070d50[10] = "glu32.dll";
char ogl_gl_module_10070d5c[13] = "opengl32.dll";
char ogl_source_path_10070f00[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\oglrend.cpp";
char ogl_allocation_name_10070f44[16] = "OpenGL renderer";
// Native10079E88..10079E8B is a separate loader-zero image-renderer pointer cell.
void* renderer_10079e88 = nullptr;
HWND volatile ogl_configuration_window_10079e8c = nullptr;

namespace {

// Native deleting slot 10025D60 shares the exit callback's reset.
OglSceneMatrixBank* __fastcall deleteSceneMatrixBank_10025d60(
    OglSceneMatrixBank* bank, void*, std::uint32_t flags) {
    bank->clearState();
    bank->table = ogl_scene_matrix_table_1006661c;
    if (flags & 1u) {
        ogl_mem_free_10057d08(bank);
    }
    return bank;
}

void __cdecl resetSceneMatrixBank_100236d0() {
    auto& bank = ogl_scene_matrix_bank_1007a688;
    bank.table = ogl_scene_matrix_table_1006661c;
    bank.clearState();
}

} // namespace

OglSceneMatrixDelete const ogl_scene_matrix_table_1006661c[1]{deleteSceneMatrixBank_10025d60};

// 10023640 runs 10023650, then registers the exit callback via 100236C0.
void __cdecl initialize_ogl_static_10023640() {
    auto& bank = ogl_scene_matrix_bank_1007a688;
    bank.matrixIndex = 0;
    for (auto& matrix : bank.matrices) {
        initialize_ogl_perspective_matrix_10058a70(matrix);
    }
    bank.state1007ae90 = 0;
    bank.state1007ae94 = 0;
    bank.state1007aea0 = 0;
    bank.state1007aea2 = 0;
    bank.state1007aea4 = 0;
    ogl_scene_matrix_flag_100dc2e0 = 0;
    ogl_scene_matrix_flag_100dc2e1 = 0;
    bank.table = ogl_scene_matrix_table_1006661c;
    std::fill_n(ogl_scene_matrix_markers_1007aea8, 0x200, 0xffffffffu);
    register_ogl_exit_callback_100595d3(resetSceneMatrixBank_100236d0);
}

}

