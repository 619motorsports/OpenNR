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
// rend_ogl.dll 10065750..1006575B, complete secondary reference interface.
void* const ogl_display_adapter_reference_table_10065750[3] = {
    reinterpret_cast<void*>(&retain_ogl_named_secondary_100317b0),
    reinterpret_cast<void*>(&release_ogl_named_secondary_10057d00),
    reinterpret_cast<void*>(&delete_ogl_display_adapter_1000a780)};
// rend_ogl.dll 1006575C..1006577B, complete primary interface.
void* const ogl_display_adapter_table_1006575c[8] = {
    reinterpret_cast<void*>(&retain_ogl_named_resource_10055410),
    reinterpret_cast<void*>(&release_ogl_named_resource_10055420),
    reinterpret_cast<void*>(&ogl_profile_KeyName_10022900),
    reinterpret_cast<void*>(&get_ogl_display_mode_1000a730),
    reinterpret_cast<void*>(&get_ogl_client_rectangle_1000a750),
    reinterpret_cast<void*>(&has_ogl_display_capability_1000a6a0),
    reinterpret_cast<void*>(&ogl_default_true_10005a30),
    reinterpret_cast<void*>(&get_ogl_display_label_1000a760)};
// Equal text at 1006E598 is a separate physical owner.
const char ogl_display_label_1006e58c[7] = "OpenGL";
const char ogl_display_label_1006e594[4] = "OGL";
}

