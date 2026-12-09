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
const float ogl_texture_priority_step_100653d8 = 0.0001f;
const float ogl_texture_priority_limit_10066180 = 8.0f;
char ogl_texture_eviction_path_10072348[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\texture.cpp";
}

