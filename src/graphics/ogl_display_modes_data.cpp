#include "ogl_display_modes.h"
#include "ogl_texture_interface.h"
#include "ogl_crt_error.h"
#include <GL/gl.h>
#include <intrin.h>
#include "ogl_profile_export_leaves.h"
#include "ogl_compiled_state.h"
#include "ogl_display_adapter.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_screenshot.h"
#include "ogl_display_profile.h"
#include "ogl_startup_profile.h"
#include "ogl_crt_format.h"
#include "ogl_rts_program_profile.h"

namespace nr::graphics {
// rend_ogl.dll 10065798..100657AF: two distinct three-slot interfaces.
void* const ogl_display_mode_table_10065798[3] = {
    reinterpret_cast<void*>(&ogl_profile_FileID_1000a810),
    reinterpret_cast<void*>(&ogl_profile_SectionName_1000a820),
    reinterpret_cast<void*>(&ogl_profile_KeyName_10022900)};
void* const ogl_display_mode_base_table_100657a4[3] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c)};
// Independent native float words; no alignment bytes belong to these owners.
const float ogl_display_aspect_100657b0 = 1.26f;
const float ogl_display_aspect_100657b4 = 1.24f;
const float ogl_display_aspect_100657b8 = 1.34f;
const float ogl_display_aspect_100657bc = 1.32f;
const char ogl_display_name_1006e598[7] = "OpenGL";
}

