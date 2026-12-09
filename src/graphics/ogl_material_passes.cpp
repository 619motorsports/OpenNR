#include "ogl_material_passes.h"
#include <windows.h>
#include <GL/gl.h>
#include <cstring>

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

void select_texture_unit(std::uint32_t unit) {
    if (ogl_material_state_100dc330[4] != unit) {
        if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
            using ActiveTextureFn = void(__stdcall*)(GLenum);
            const auto active_texture = *reinterpret_cast<const ActiveTextureFn*>(ogl_capabilities_10075d60 + 0x2B);
            if (active_texture != nullptr) {
                const auto base_unit = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x27);
                *reinterpret_cast<std::uint32_t*>(ogl_capabilities_10075d60 + 0x0C) = unit;
                active_texture(static_cast<GLenum>(base_unit + unit));
            }
        }
        ogl_material_state_100dc330[4] = unit;
    }
}

void set_texture_2d(bool enable) {
    const std::uint32_t desired = enable ? 1u : 0u;
    const auto unit = ogl_material_state_100dc330[4];
    if (ogl_material_state_100dc330[7 + unit] != desired) {
        if (enable) {
            glEnable(GL_TEXTURE_2D);
        } else {
            glDisable(GL_TEXTURE_2D);
        }
        ogl_material_state_100dc330[7 + ogl_material_state_100dc330[4]] = desired;
    }
}

void set_depth_mask(std::uint32_t enable) {
    if (ogl_material_state_100dc330[3] != enable) {
        glDepthMask(enable != 0 ? GL_TRUE : GL_FALSE);
        ogl_material_state_100dc330[3] = enable;
    }
}

void set_depth_func(GLenum func) {
    if (ogl_material_state_100dc330[5] != static_cast<std::uint32_t>(func)) {
        glDepthFunc(func);
        ogl_material_state_100dc330[5] = static_cast<std::uint32_t>(func);
    }
}

void set_blend(bool enable) {
    const std::uint32_t desired = enable ? 1u : 0u;
    if (ogl_material_state_100dc330[1] != desired) {
        if (enable) {
            glEnable(GL_BLEND);
        } else {
            glDisable(GL_BLEND);
        }
        ogl_material_state_100dc330[1] = desired;
    }
}

void set_alpha_test(bool enable) {
    const std::uint32_t desired = enable ? 1u : 0u;
    if (ogl_material_state_100dc330[2] != desired) {
        if (enable) {
            glEnable(GL_ALPHA_TEST);
        } else {
            glDisable(GL_ALPHA_TEST);
        }
        ogl_material_state_100dc330[2] = desired;
    }
}

void set_alpha_ref(std::uint32_t target_bits) {
    const float current = bits_to_float(ogl_material_state_100dc330[6]);
    const float target = bits_to_float(target_bits);
    if (current != target) {
        glAlphaFunc(GL_GEQUAL, target);
        ogl_material_state_100dc330[6] = target_bits;
    }
}
} // namespace

// rend_ogl.dll 10029E30, 1018 bytes.
std::uint32_t __fastcall build_ogl_primary_pass_10029e30(
    void* self, void* packet, std::uint32_t has_alpha_pass, std::uint32_t) {
    std::uint32_t use_lighting = 0;
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    const std::uint32_t depth_write = (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) != 2) ? 1u : 0u;
    set_depth_mask(depth_write);

    const auto flags = *reinterpret_cast<const std::uint32_t*>(base + 0x0C);
    if ((flags & 0x04u) != 0) {
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
        *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 1;
    } else if ((flags & 0x02u) != 0) {
        glColor3f(1.0f, 1.0f, 1.0f);
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 1;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 1;
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
        use_lighting = 1;
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 1;
    }

    if (static_cast<std::uint8_t>(has_alpha_pass) != 0) {
        set_depth_func(GL_LEQUAL);
        desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
        if (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) != 0) {
            set_blend(true);
            set_alpha_test(true);
            set_alpha_ref(ogl_material_alpha_threshold_100667fc[0]);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else {
            set_blend(false);
            set_alpha_test(false);
            set_alpha_ref(ogl_material_alpha_100667bc[0]);
        }
    } else {
        glMaterialfv(GL_FRONT, GL_SPECULAR, reinterpret_cast<const GLfloat*>(ogl_material_black_color_10066664));
        glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);

        if (*reinterpret_cast<const std::uint32_t*>(base + 0x40) != 0) {
            desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
            ogl_material_blend_color_10071a70[3] = *reinterpret_cast<const std::uint32_t*>(desc + 0xE0);
            glMaterialfv(GL_FRONT, GL_AMBIENT, reinterpret_cast<const GLfloat*>(ogl_material_blend_color_10071a70));
            glMaterialfv(GL_FRONT, GL_DIFFUSE, reinterpret_cast<const GLfloat*>(ogl_material_blend_color_10071a70));
        } else {
            desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
            glMaterialfv(GL_FRONT, GL_AMBIENT, reinterpret_cast<const GLfloat*>(desc + 0xB0));
            glMaterialfv(GL_FRONT, GL_DIFFUSE, reinterpret_cast<const GLfloat*>(desc + 0xC0));
        }

        if ((*reinterpret_cast<const std::uint32_t*>(base + 0x0C) & 0x02u) != 0) {
            set_depth_func(GL_LEQUAL);
            desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
            glColor4fv(reinterpret_cast<const GLfloat*>(desc + 0xC0));
            auto* entry = active_pass_entry(desc);
            *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 2;
            *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 2;
        } else {
            set_depth_func(GL_LESS);
        }

        desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
        const auto alpha_mode = *reinterpret_cast<const std::uint32_t*>(desc + 0xEC);
        if (alpha_mode != 0) {
            set_blend(true);
            set_alpha_test(true);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            const std::uint32_t target_alpha =
                (alpha_mode == 2) ? ogl_material_alpha_100667bc[0] : ogl_material_alpha_threshold_100667fc[0];
            set_alpha_ref(target_alpha);
        } else {
            set_blend(false);
            set_alpha_test(false);
            set_alpha_ref(ogl_material_alpha_100667bc[0]);
        }
    }

    set_texture_2d(*reinterpret_cast<const std::uint32_t*>(base + 0x40) != 0);
    return finish_ogl_material_10029840(self, nullptr, 2, 1, use_lighting);
}

// rend_ogl.dll 1002A240, 412 bytes.
std::uint32_t __fastcall build_ogl_untextured_pass_1002a240(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);
    set_texture_2d(false);
    set_depth_mask(1);
    set_depth_func(GL_LESS);
    set_blend(false);
    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    auto* entry = active_pass_entry(desc);
    *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
    *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 2;

    glMaterialfv(GL_FRONT, GL_SPECULAR, reinterpret_cast<const GLfloat*>(desc + 0xD0));
    glMaterialf(GL_FRONT, GL_SHININESS, *reinterpret_cast<const GLfloat*>(desc + 0xE4));
    glMaterialfv(GL_FRONT, GL_AMBIENT, reinterpret_cast<const GLfloat*>(desc + 0xB0));
    glMaterialfv(GL_FRONT, GL_DIFFUSE, reinterpret_cast<const GLfloat*>(desc + 0xC0));
    glColor4fv(reinterpret_cast<const GLfloat*>(desc + 0xC0));

    return finish_ogl_material_10029840(self, nullptr, 2, 0x20, 1);
}

// rend_ogl.dll 1002A3E0, 387 bytes.
std::uint32_t __fastcall build_ogl_modulated_pass_1002a3e0(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);

    const auto flags = *reinterpret_cast<const std::uint32_t*>(base + 0x0C);
    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    auto* entry = active_pass_entry(desc);
    std::uint32_t use_lighting = 0;

    if ((flags & 0x04u) != 0) {
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
        *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 2;
    } else {
        if ((flags & 0x02u) != 0) {
            *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 1;
        } else {
            *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
            use_lighting = 1;
        }
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 2;
    }

    set_depth_mask(1);
    set_depth_func(GL_LEQUAL);
    glColor3fv(reinterpret_cast<const GLfloat*>(desc + 0xC0));
    set_texture_2d(true);
    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);
    set_blend(false);

    return finish_ogl_material_10029840(self, nullptr, 4, 0x10, use_lighting);
}

// rend_ogl.dll 1002A570, 372 bytes.
std::uint32_t __fastcall build_ogl_alpha_pass_1002a570(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    auto* entry = active_pass_entry(desc);
    *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 1;

    set_depth_mask(0);
    set_depth_func(GL_EQUAL);

    const GLfloat white_fog[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    glFogfv(GL_FOG_COLOR, white_fog);

    set_texture_2d(true);
    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);
    set_blend(true);
    glBlendFunc(GL_DST_COLOR, GL_ZERO);

    return finish_ogl_material_10029840(self, nullptr, 4, 2, 0);
}

// rend_ogl.dll 1002A6F0, 494 bytes.
std::uint32_t __fastcall build_ogl_detail_pass_1002a6f0(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);
    set_depth_mask(0);

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    const GLenum depth_func = (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) != 0) ? GL_LEQUAL : GL_EQUAL;
    set_depth_func(depth_func);

    auto* entry = active_pass_entry(desc);
    *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
    glColor3f(1.0f, 1.0f, 1.0f);
    glFogfv(GL_FOG_COLOR, reinterpret_cast<const GLfloat*>(ogl_material_black_fog_10071a80));

    glMaterialfv(GL_FRONT, GL_SPECULAR, reinterpret_cast<const GLfloat*>(desc + 0xD0));
    glMaterialf(GL_FRONT, GL_SHININESS, *reinterpret_cast<const GLfloat*>(desc + 0xE4));
    glMaterialfv(GL_FRONT, GL_AMBIENT, reinterpret_cast<const GLfloat*>(ogl_material_black_color_10066664));
    glMaterialfv(GL_FRONT, GL_DIFFUSE, reinterpret_cast<const GLfloat*>(ogl_material_black_color_10066664));

    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);
    set_blend(true);
    glBlendFunc(GL_ONE, GL_ONE);
    set_texture_2d(*reinterpret_cast<const std::uint32_t*>(base + 0x4C) != 0);

    return finish_ogl_material_10029840(self, nullptr, 5, 8, 1);
}

// rend_ogl.dll 1002AC50, 384 bytes.
std::uint32_t __fastcall build_ogl_masked_detail_pass_1002ac50(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);
    glFogfv(GL_FOG_COLOR, reinterpret_cast<const GLfloat*>(ogl_material_black_fog_10071a80));

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    auto* entry = active_pass_entry(desc);
    *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 2;

    set_depth_mask(0);
    const GLenum depth_func = (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) != 0) ? GL_LEQUAL : GL_EQUAL;
    set_depth_func(depth_func);

    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);
    set_texture_2d(true);
    set_blend(true);
    glBlendFunc(GL_ONE, GL_ONE);

    const float scale =
        (*reinterpret_cast<const float*>(desc + 0xE4)) * bits_to_float(ogl_material_pass_scale_10066800[0]);
    glColor3f(scale, scale, scale);

    return finish_ogl_material_10029840(self, nullptr, 6, 4, 1);
}

// rend_ogl.dll 1002ADD0, 647 bytes.
std::uint32_t __fastcall build_ogl_multi_texture_pass_1002add0(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    if (ogl_material_state_100dc330[4] != 0) {
        if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
            select_ogl_material_unit_1002ddf0(ogl_capabilities_10075d60, nullptr, 0);
        }
        ogl_material_state_100dc330[4] = 0;
    }

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    if (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) == 0) {
        set_blend(false);
        set_alpha_test(false);
        set_alpha_ref(ogl_material_alpha_100667bc[0]);
    } else {
        set_blend(true);
        set_alpha_test(true);
        set_alpha_ref(ogl_material_alpha_threshold_100667fc[0]);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    const auto flags = *reinterpret_cast<const std::uint32_t*>(base + 0x0C);
    std::uint32_t use_lighting = 0;
    if ((flags & 0x04u) != 0) {
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
        *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 1;
    } else if ((flags & 0x02u) != 0) {
        glColor3f(1.0f, 1.0f, 1.0f);
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 1;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 1;
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
        use_lighting = 1;
        auto* entry = active_pass_entry(desc);
        *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 2;
        *reinterpret_cast<std::uint32_t*>(entry + 0x10) = 1;
    }

    set_depth_mask(1);
    set_depth_func(GL_LEQUAL);

    select_texture_unit(1);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    set_texture_2d(true);

    select_texture_unit(0);
    set_ogl_material_texture_1002de20(const_cast<std::uint32_t*>(ogl_material_state_100dc330), nullptr, 1);

    return finish_ogl_effect_material_10029980(self, nullptr, 2, 4, 0x10, use_lighting, 0, 1);
}

// rend_ogl.dll 1002B060, 494 bytes.
std::uint32_t __fastcall build_ogl_multi_detail_pass_1002b060(void* self, void* packet) {
    if (begin_ogl_material_list_100296e0(self, packet) != 1) {
        return 0;
    }

    auto* base = static_cast<std::uint8_t*>(self);
    select_texture_unit(0);
    set_depth_mask(0);

    auto* desc = *reinterpret_cast<std::uint8_t**>(base + 0x5C);
    const GLenum depth_func = (*reinterpret_cast<const std::uint32_t*>(desc + 0xEC) != 0) ? GL_LEQUAL : GL_EQUAL;
    set_depth_func(depth_func);

    glFogfv(GL_FOG_COLOR, reinterpret_cast<const GLfloat*>(ogl_material_black_fog_10071a80));
    auto* entry = active_pass_entry(desc);
    *reinterpret_cast<std::uint32_t*>(entry + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(entry + 0x0C) = 1;

    set_alpha_test(false);
    set_alpha_ref(ogl_material_alpha_100667bc[0]);
    set_blend(true);
    glBlendFunc(GL_ONE, GL_ONE);

    select_texture_unit(1);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    set_texture_2d(true);

    select_texture_unit(0);
    set_texture_2d(true);

    return finish_ogl_effect_material_10029980(self, nullptr, 5, 6, 4, 1, 0, 1);
}
} // namespace nr::graphics
