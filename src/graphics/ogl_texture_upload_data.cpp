#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <windows.h>

namespace nr::graphics {
// rend_ogl.dll 100653D0, complete readonly float.
const float ogl_upload_one_100653d0 = 1.0f;
// 1016FA1C..1016FA27: texture bytes and the priority at offset eight.
alignas(std::uint32_t) std::uint8_t ogl_texture_accounting_1016fa1c[12]{};
// Native writable literals, each complete through its terminator.
char ogl_upload_path_10072108[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_10072150[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_10072198[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_100721e0[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_10072228[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_10072270[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_100722b8[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
char ogl_upload_path_10072300[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
}

