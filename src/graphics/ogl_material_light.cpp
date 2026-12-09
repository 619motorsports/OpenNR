#include "ogl_material_light.h"
#include <windows.h>
#include <GL/gl.h>
namespace nr::graphics {

alignas(4) std::uint8_t ogl_stored_diffuse_1017a804[16];
alignas(4) std::uint8_t ogl_stored_ambient_1017a82c[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8b4[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8f8[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8a0[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a88c[16];

namespace {
using ActiveTextureFn = void(__stdcall*)(GLenum);

void initialize_light(std::uint8_t* channels) {
    for (unsigned offset = 0; offset < 12; offset += 4) ogl_module_store(channels, offset, 0.0f);
    ogl_module_store(channels, 12, 1.0f);
}

void apply_tex_env_mode(std::uint32_t mode) {
    if (mode == 1) {
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    } else if (mode == 2) {
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }
}
}

// rend_ogl.dll 1004C450 -> 1004C460.
void __cdecl initialize_ogl_static_1004c450() {
    initialize_light(ogl_stored_ambient_1017a82c);
}

// rend_ogl.dll 1004C490 -> 1004C4A0.
void __cdecl initialize_ogl_static_1004c490() {
    initialize_light(ogl_stored_diffuse_1017a804);
}

// rend_ogl.dll 1004C4D0, 1004C510, 1004C550, 1004C590.
void __cdecl initialize_ogl_static_1004c4d0() { initialize_light(ogl_saved_light_vector_1017a8b4); }
void __cdecl initialize_ogl_static_1004c510() { initialize_light(ogl_saved_light_vector_1017a8f8); }
void __cdecl initialize_ogl_static_1004c550() { initialize_light(ogl_saved_light_vector_1017a8a0); }
void __cdecl initialize_ogl_static_1004c590() { initialize_light(ogl_saved_light_vector_1017a88c); }

// rend_ogl.dll 1002A8E0..1002A9BD.
std::uint32_t __fastcall apply_ogl_material_lighting_1002a8e0(void* self, void*, std::uint32_t) {
    const auto* obj = static_cast<const std::uint8_t*>(self);
    glFogfv(GL_FOG_COLOR, static_cast<const GLfloat*>(publish_ogl_fog_color_1004c610()));
    glCallList(*reinterpret_cast<const GLuint*>(obj + 0x14));

    if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
        const auto active_texture = *reinterpret_cast<const ActiveTextureFn*>(ogl_capabilities_10075d60 + 0x2b);
        if (active_texture != nullptr) {
            const auto base_unit = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x27);
            *reinterpret_cast<std::uint32_t*>(ogl_capabilities_10075d60 + 0x0c) = 0;
            active_texture(base_unit);
        }
    }

    const auto light_mode = *reinterpret_cast<const std::uint32_t*>(obj + 0x08);
    if (light_mode == 0) {
        apply_tex_env_mode(*reinterpret_cast<const std::uint32_t*>(obj + 0x0c));
        disable_ogl_lighting_1004c7d0();
        return 0;
    }

    if (ogl_lighting_inputs_10072430[0] != 0) {
        if (light_mode == 1) {
            apply_ogl_ambient_lighting_1004c810();
        } else {
            apply_ogl_stored_lighting_1004c900();
        }
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        return 0;
    }

    disable_ogl_lighting_1004c7d0();
    apply_tex_env_mode(*reinterpret_cast<const std::uint32_t*>(obj + 0x10));
    return 0;
}

// rend_ogl.dll 1004C7D0..1004C802.
std::uint32_t __cdecl disable_ogl_lighting_1004c7d0() {
    auto& state = *reinterpret_cast<std::uint32_t*>(ogl_light_registry_1017a910 + 0x0c);
    if (ogl_lighting_inputs_10072430[0x3c] == 0 || state == 1 || state == 3 || state == 4) {
        glDisable(GL_LIGHTING);
        state = 2;
    }
    return 0;
}

// rend_ogl.dll 1004C810..1004C8F2.
std::uint32_t __cdecl apply_ogl_ambient_lighting_1004c810() {
    auto& state = *reinterpret_cast<std::uint32_t*>(ogl_light_registry_1017a910 + 0x0c);
    if (ogl_lighting_inputs_10072430[0x11] == 0) {
        glDisable(GL_LIGHTING);
        state = 3;
        return 0;
    }

    if (ogl_lighting_inputs_10072430[0x3c] == 0 || state == 1 || state == 2 || state == 4) {
        glEnable(GL_LIGHTING);
        const float ambient[4] = {
            *reinterpret_cast<const float*>(ogl_lighting_inputs_10072430 + 0x04),
            *reinterpret_cast<const float*>(ogl_lighting_inputs_10072430 + 0x08),
            *reinterpret_cast<const float*>(ogl_lighting_inputs_10072430 + 0x0c),
            1.0f,
        };
        const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, zero);
        glLightfv(GL_LIGHT0, GL_SPECULAR, zero);
        state = 3;
    }
    return 0;
}

// rend_ogl.dll 1004C900..1004C98F.
std::uint32_t __cdecl apply_ogl_stored_lighting_1004c900() {
    auto& state = *reinterpret_cast<std::uint32_t*>(ogl_light_registry_1017a910 + 0x0c);
    if (ogl_lighting_inputs_10072430[0x3c] == 0 || state == 1 || state == 2 || state == 3) {
        if (ogl_light_registry_1017a910[0x10] == 0) {
            glLightfv(GL_LIGHT0, GL_AMBIENT, reinterpret_cast<const GLfloat*>(ogl_stored_ambient_1017a82c));
            glLightfv(GL_LIGHT0, GL_DIFFUSE, reinterpret_cast<const GLfloat*>(ogl_stored_diffuse_1017a804));
            glLightfv(GL_LIGHT0, GL_SPECULAR, reinterpret_cast<const GLfloat*>(ogl_stored_diffuse_1017a804));
            if (ogl_lighting_inputs_10072430[0x11] != 0) {
                glEnable(GL_LIGHTING);
            }
        } else {
            apply_ogl_ambient_lighting_1004c810();
        }
        state = 4;
    }
    return 0;
}
}
