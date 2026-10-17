#include "ogl_renderer_module.h"

namespace nr::graphics {

void* ogl_renderer_interface_10079e64 = nullptr;
OglPoolStorage* ogl_pool_1007a664 = nullptr;
OglPoolStorage* ogl_pool_1007a668 = nullptr;
OglPoolStorage* ogl_pool_1007a66c = nullptr;
CRITICAL_SECTION ogl_renderer_lock_10079e70{};
std::uint32_t ogl_renderer_state_1007ae90 = 0;
std::uint32_t ogl_renderer_state_1007ae94 = 0;
std::uint16_t ogl_renderer_state_1007aea2 = 0;
std::uint32_t ogl_renderer_state_1007aea4 = 0;
std::uint32_t ogl_random_seeds_1017a970[2]{};
const float ogl_pool_scale_100665ac = 1.0f / 60.0f;
const float ogl_pool_scale_100665b0 = 1.0f / 3600.0f;
char ogl_glu_module_10070d50[10] = "glu32.dll";
char ogl_gl_module_10070d5c[13] = "opengl32.dll";
char ogl_source_path_10070f00[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\oglrend.cpp";
char ogl_allocation_name_10070f44[16] = "OpenGL renderer";
HWND volatile ogl_configuration_window_10079e8c = nullptr;

}
