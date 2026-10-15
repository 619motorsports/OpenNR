#include "ogl_drawable.h"
#include <GL/gl.h>

namespace nr::graphics {
// rend_ogl.dll 10007030, 28 bytes.
void __fastcall release_ogl_alpha_texture_10007030(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x5B)) {
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x5B));
        ogl_frame_field<GLuint>(renderer, 0x5B) = 0;
    }
}

// rend_ogl.dll 100138A0, 28 bytes.
void __fastcall release_ogl_noise_texture_100138a0(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x5F)) {
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x5F));
        ogl_frame_field<GLuint>(renderer, 0x5F) = 0;
    }
}

// rend_ogl.dll 10013AF0, 44 bytes.
void __fastcall release_ogl_white_texture_10013af0(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x63)) {
        const auto resource = ogl_frame_field<void*>(renderer, 0x67);
        if (resource) {
            const auto table = ogl_frame_field<void*>(resource, 8);
            using Release = void (__fastcall*)(void*);
            const auto release = ogl_frame_field<Release>(table, 4);
            release(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 8));
        }
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x63));
        ogl_frame_field<GLuint>(renderer, 0x63) = 0;
    }
}
}
