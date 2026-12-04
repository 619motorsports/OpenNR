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
char ogl_display_profile_text_100711d8[13] = "rend_ogl.ini";
char ogl_display_profile_text_100711e8[6] = "Width";
char ogl_display_profile_text_100711f0[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_10071208[7] = "Height";
char ogl_display_profile_text_10071210[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_10071228[13] = "BitsPerPixel";
char ogl_display_profile_text_10071238[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_10071250[15] = "TextureSetSize";
char ogl_display_profile_text_10071260[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_10071278[17] = "TestedFullScreen";
char ogl_display_profile_text_1007128c[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_100712a4[9] = "PolyRate";
char ogl_display_profile_text_100712b0[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_100713dc[13] = "rend_ogl.ini";
char ogl_display_profile_text_100713ec[6] = "Width";
char ogl_display_profile_text_100713f4[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_1007140c[7] = "Height";
char ogl_display_profile_text_10071414[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_1007142c[13] = "BitsPerPixel";
char ogl_display_profile_text_1007143c[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_10071454[15] = "TextureSetSize";
char ogl_display_profile_text_10071464[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_1007147c[17] = "TestedFullScreen";
char ogl_display_profile_text_10071490[24] = "3D Accelerator Analysis";
char ogl_display_profile_text_100714a8[5] = "%.2f";
char ogl_display_profile_text_100714b0[9] = "PolyRate";
char ogl_display_profile_text_100714bc[24] = "3D Accelerator Analysis";
}
