#include "ogl_framebuffer.h"
#include <GL/gl.h>

namespace nr::graphics {

// rend_ogl.dll 10012950, 220 bytes. The capability fields stay views of the actual unresolved object.
void __cdecl reset_ogl_texture_bindings_10012950() {
    if (wglGetCurrentContext()) {
        auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        if (units > 1) {
            auto unit = units - 1;
            do {
                if (units > 1) {
                    const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                    if (active) {
                        const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                        ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x0C) = unit;
                        active(base + static_cast<std::uint32_t>(unit));
                        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                    }
                    if (units > 1) {
                        const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
                        if (client) {
                            const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                            client(base + static_cast<std::uint32_t>(unit));
                        }
                    }
                }
                glDisable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, 0);
                glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                --unit;
                if (unit < 0) break;
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
            } while (true);
        } else {
            glDisable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, 0);
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        }
    }
    consume_ogl_error_100143b3(ogl_texture_reset_path_10070d70, 0x2EC, 1);
}

}
