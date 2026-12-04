#include "ogl_material_resource.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
namespace {
using ActiveTextureFn = void(__stdcall*)(GLenum);
using BumpParameterfvFn = void(__stdcall*)(GLenum, const float*);

void select_texture_unit(std::uint32_t unit) {
    if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) <= 1) return;
    const auto active_texture = *reinterpret_cast<const ActiveTextureFn*>(ogl_capabilities_10075d60 + 0x2b);
    if (active_texture == nullptr) return;
    const auto base_unit = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x27);
    *reinterpret_cast<std::uint32_t*>(ogl_capabilities_10075d60 + 0x0c) = unit;
    active_texture(base_unit + unit);
}

void build_bump_matrix(const void* self, float out_matrix[4]) {
    const auto* renderer = static_cast<const std::uint8_t*>(ogl_renderer_interface_10079e64);
    const float scale = *reinterpret_cast<const float*>(static_cast<const std::uint8_t*>(self) + 0x18);
    out_matrix[0] = *reinterpret_cast<const float*>(renderer + 0x14) * scale;
    out_matrix[1] = *reinterpret_cast<const float*>(renderer + 0x1c) * scale;
    out_matrix[2] = *reinterpret_cast<const float*>(renderer + 0x18) * scale;
    out_matrix[3] = *reinterpret_cast<const float*>(renderer + 0x20) * scale;
}
}

// rend_ogl.dll 1002A9C0..1002AAE6.
std::uint32_t __fastcall apply_ogl_nv_material_1002a9c0(void* self, void*, std::uint32_t flag) {
    apply_ogl_material_lighting_1002a8e0(self, nullptr, flag);
    if ((flag & 0xffu) != 0) return 0;

    glEnable(0x86de); // GL_TEXTURE_SHADER_NV
    select_texture_unit(1);
    glEnable(GL_TEXTURE_2D);

    float offset_matrix[4];
    build_bump_matrix(self, offset_matrix);
    glTexEnvfv(0x86de, 0x86e1, offset_matrix); // GL_OFFSET_TEXTURE_MATRIX_NV
    glDisable(GL_COLOR_MATERIAL);
    glTexEnvi(0x86de, 0x86df, 0x86e8); // GL_SHADER_OPERATION_NV = GL_OFFSET_TEXTURE_2D_NV
    glTexEnvi(0x86de, 0x86e4, 0x84c0); // GL_PREVIOUS_TEXTURE_INPUT_NV = GL_TEXTURE0

    select_texture_unit(0);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(0x86de, 0x86df, GL_TEXTURE_2D);
    return 0;
}

// rend_ogl.dll 1002AAF0..1002AC27.
std::uint32_t __fastcall apply_ogl_combiner_material_1002aaf0(void* self, void*, std::uint32_t flag) {
    apply_ogl_material_lighting_1002a8e0(self, nullptr, flag);
    if ((flag & 0xffu) != 0) return 0;

    glDisable(GL_COLOR_MATERIAL);
    select_texture_unit(*reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x3f));
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, 0x8570); // GL_COMBINE
    glTexEnvi(GL_TEXTURE_ENV, 0x8571, 0x877b); // GL_COMBINE_RGB = GL_BUMP_ENVMAP_ATI
    const auto target_unit = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x43);
    glTexEnvi(GL_TEXTURE_ENV, 0x877c, static_cast<GLint>(0x84c0u + target_unit)); // GL_BUMP_TARGET_UNITS_ATI

    float rot_matrix[4];
    build_bump_matrix(self, rot_matrix);
    if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
        const auto bump_param = *reinterpret_cast<const BumpParameterfvFn*>(ogl_capabilities_10075d60 + 0x37);
        if (bump_param != nullptr) {
            bump_param(0x8775, rot_matrix); // GL_BUMP_ROT_MATRIX_ATI
        }
    }

    select_texture_unit(*reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x43));
    glEnable(GL_TEXTURE_2D);
    return 0;
}
}
