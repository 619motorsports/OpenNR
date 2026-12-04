#include "ogl_material_orchestrator.h"
#include <Windows.h>
#include <GL/gl.h>
#include <cstring>
#include <intrin.h>

namespace nr::graphics {
namespace {
float bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::uint8_t* active_pass_entry(std::uint8_t* desc) {
    const auto index = *reinterpret_cast<const std::uint32_t*>(desc + 0x1C);
    return *reinterpret_cast<std::uint8_t**>(desc + 0x08 + index * sizeof(void*));
}

void select_texture_unit_0() {
    if (ogl_material_state_100dc330[4] != 0) {
        if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
            using ActiveTextureFn = void(__stdcall*)(GLenum);
            const auto active_texture = *reinterpret_cast<const ActiveTextureFn*>(ogl_capabilities_10075d60 + 0x2B);
            if (active_texture != nullptr) {
                const auto base_unit = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x27);
                *reinterpret_cast<std::uint32_t*>(ogl_capabilities_10075d60 + 0x0C) = 0;
                active_texture(static_cast<GLenum>(base_unit));
            }
        }
        ogl_material_state_100dc330[4] = 0;
    }
}
} // namespace

#pragma runtime_checks("", off)
// rend_ogl.dll 10029010..100290A7.
std::uint32_t __fastcall build_ogl_material_passes_10029010(void* self, void* packet, std::uint32_t, std::uint32_t, std::uint32_t) {
    reset_ogl_material_state();
    if (build_ogl_opaque_material_10029c50(self, packet) != 1) return 0;
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress());
    std::uint32_t result = 1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(homes + 3) != 0)
        result = build_ogl_effect_material_10029490(self, packet);
    const auto texture = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(self) + 0x48);
    if (texture != 0 && build_ogl_base_material_10029ad0(self, packet) != 1) return 0;
    return result;
}
#pragma runtime_checks("", restore)

// rend_ogl.dll 10029C50..10029E22.
std::uint32_t __fastcall build_ogl_opaque_material_10029c50(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit_0();

    const auto has_texture = *reinterpret_cast<const std::uint32_t*>(base + 0x40);
    const auto active_unit = ogl_material_state_100dc330[4];
    if (has_texture != 0) {
        if (ogl_material_state_100dc330[7 + active_unit] != 1) {
            glEnable(GL_TEXTURE_2D);
            ogl_material_state_100dc330[7 + ogl_material_state_100dc330[4]] = 1;
        }
        glColor3f(1.0f, 1.0f, 1.0f);
        auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 1;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 1;
    } else {
        if (ogl_material_state_100dc330[7 + active_unit] != 0) {
            glDisable(GL_TEXTURE_2D);
            ogl_material_state_100dc330[7 + ogl_material_state_100dc330[4]] = 0;
        }
        auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
        glColor4fv(reinterpret_cast<const GLfloat*>(desc + 0xC0));
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 2;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 2;
    }

    if (ogl_material_state_100dc330[3] != 1) {
        glDepthMask(GL_TRUE);
        ogl_material_state_100dc330[3] = 1;
    }
    if (ogl_material_state_100dc330[5] != GL_LESS) {
        glDepthFunc(GL_LESS);
        ogl_material_state_100dc330[5] = GL_LESS;
    }
    if (ogl_material_state_100dc330[2] != 0) {
        glDisable(GL_ALPHA_TEST);
        ogl_material_state_100dc330[2] = 0;
    }
    if (bits_to_float(ogl_material_state_100dc330[6]) != bits_to_float(ogl_material_alpha_100667bc[0])) {
        glAlphaFunc(GL_GEQUAL, bits_to_float(ogl_material_alpha_100667bc[0]));
        ogl_material_state_100dc330[6] = ogl_material_alpha_100667bc[0];
    }
    if (ogl_material_state_100dc330[1] != 0) {
        glDisable(GL_BLEND);
        ogl_material_state_100dc330[1] = 0;
    }

    const auto flags = *reinterpret_cast<const std::uint32_t*>(base + 0x0C);
    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    auto* entry = active_pass_entry(desc);
    std::uint32_t use_lighting = 0;
    if ((flags & 0x04u) != 0) {
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
    } else if ((flags & 0x02u) != 0) {
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 1;
    } else {
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
        use_lighting = 1;
    }

    return finish_ogl_material_10029840(self, nullptr, 2, 1, use_lighting);
}
} // namespace nr::graphics
