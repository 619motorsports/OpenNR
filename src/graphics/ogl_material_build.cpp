#include "ogl_material_build.h"
#include <windows.h>
#include <GL/gl.h>
#include <cstring>
#include <intrin.h>
namespace nr::graphics {
namespace {
constexpr std::uint32_t kDefaultAlphaBits = 0x3b810204u;

float float_from_bits(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

void activate_material_unit(std::uint32_t unit) {
    if (ogl_material_state_100dc330[0x10 / 4] != unit) {
        if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 0x19) > 1) {
            select_ogl_material_unit_1002ddf0(ogl_capabilities_10075d60, nullptr, unit);
        }
        ogl_material_state_100dc330[0x10 / 4] = unit;
    }
}

void enable_current_unit_texture_2d() {
    const auto unit = ogl_material_state_100dc330[0x10 / 4];
    if (ogl_material_state_100dc330[0x1c / 4 + unit] != 1) {
        glEnable(GL_TEXTURE_2D);
        ogl_material_state_100dc330[0x1c / 4 + ogl_material_state_100dc330[0x10 / 4]] = 1;
    }
}

void ensure_default_alpha_func() {
    const float current = float_from_bits(static_cast<std::uint32_t>(ogl_material_state_100dc330[0x18 / 4]));
    const float target = *reinterpret_cast<const float*>(ogl_material_alpha_100667bc);
    if (current != target) {
        glAlphaFunc(GL_GEQUAL, float_from_bits(kDefaultAlphaBits));
        ogl_material_state_100dc330[0x18 / 4] = kDefaultAlphaBits;
    }
}
}

// rend_ogl.dll 10029490..100296DE.
std::uint32_t __fastcall build_ogl_effect_material_10029490(void* self, void*) {
    if (begin_ogl_effect_material_list_10029760(self, nullptr) != 1) return 0;

    if (ogl_material_state_100dc330[0x0c / 4] != 0) {
        glDepthMask(GL_FALSE);
        ogl_material_state_100dc330[0x0c / 4] = 0;
    }
    if (ogl_material_state_100dc330[0x14 / 4] != GL_LEQUAL) {
        glDepthFunc(GL_LEQUAL);
        ogl_material_state_100dc330[0x14 / 4] = GL_LEQUAL;
    }

    auto* const obj = static_cast<std::uint8_t*>(self);
    auto* aux = *reinterpret_cast<std::uint8_t**>(obj + 0x5c);
    auto count = *reinterpret_cast<const std::uint32_t*>(aux + 0x1c);
    auto* record = *reinterpret_cast<std::uint8_t**>(aux + count * 4 + 0x08);
    *reinterpret_cast<std::uint32_t*>(record + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(record + 0x0c) = 0;

    glFogfv(GL_FOG_COLOR, reinterpret_cast<const GLfloat*>(ogl_material_black_fog_10071a80));
    if (ogl_material_state_100dc330[0x08 / 4] != 0) {
        glDisable(GL_ALPHA_TEST);
        ogl_material_state_100dc330[0x08 / 4] = 0;
    }
    ensure_default_alpha_func();

    if (ogl_material_state_100dc330[0x04 / 4] != 1) {
        glEnable(GL_BLEND);
        ogl_material_state_100dc330[0x04 / 4] = 1;
    }
    glBlendFunc(GL_ONE, GL_ONE);

    std::uint32_t unit_a = 0;
    std::uint32_t unit_b = 1;
    const auto capability = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x7f);
    if (capability == 4 || capability == 5) {
        aux = *reinterpret_cast<std::uint8_t**>(obj + 0x5c);
        count = *reinterpret_cast<const std::uint32_t*>(aux + 0x1c);
        record = *reinterpret_cast<std::uint8_t**>(aux + count * 4 + 0x08);
        if (record != nullptr) {
            *reinterpret_cast<std::uint32_t*>(record + 0x18) =
                *reinterpret_cast<const std::uint32_t*>(aux + 0xf4);
        }
        activate_material_unit(1);
        enable_current_unit_texture_2d();
        activate_material_unit(0);
        enable_current_unit_texture_2d();
    } else if (capability == 6) {
        unit_a = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x3f);
        unit_b = *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 0x43);
        activate_material_unit(unit_a);
        enable_current_unit_texture_2d();
        activate_material_unit(unit_b);
        set_ogl_material_texture_1002de20(const_cast<std::uint32_t*>(ogl_material_state_100dc330), nullptr, 1);
    }

    return finish_ogl_effect_material_10029980(self, nullptr, 0, 6, 4, 1, unit_a, unit_b);
}
// rend_ogl.dll 10029840..1002997A.
#pragma runtime_checks("", off)
#pragma optimize("", off)
std::uint32_t __fastcall finish_ogl_material_10029840(void* self, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Active = void (APIENTRY*)(GLenum);
    const Word object = reinterpret_cast<Word>(self);
    const Word state = reinterpret_cast<Word>(ogl_material_state_100dc330);
    const Word capability = reinterpret_cast<Word>(ogl_capabilities_10075d60);
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word selected = *reinterpret_cast<const volatile Word*>(state + 0x10u);
    const Word limit = *reinterpret_cast<const volatile Word*>(capability + 0x19u);
    if (static_cast<std::int32_t>(limit) > 1) {
        decltype(&glDisable) const volatile disable = glDisable;
        Word unit = 1;
        do {
            if (unit != selected) {
                if (*reinterpret_cast<const volatile std::int32_t*>(capability + 0x19u) > 1) {
                    const Word active = *reinterpret_cast<const volatile Word*>(capability + 0x2bu);
                    if (active != 0) {
                        const Word first = *reinterpret_cast<const volatile Word*>(capability + 0x27u);
                        *reinterpret_cast<volatile Word*>(capability + 0x0cu) = unit;
                        reinterpret_cast<Active>(active)(first + unit);
                    }
                }
                selected = unit;
                *reinterpret_cast<volatile Word*>(state + 0x10u) = selected;
            }
            if (*reinterpret_cast<const volatile Word*>(state + selected * 4u + 0x1cu) != 0) {
                disable(GL_TEXTURE_2D);
                const Word current = *reinterpret_cast<const volatile Word*>(state + 0x10u);
                *reinterpret_cast<volatile Word*>(state + current * 4u + 0x1cu) = 0;
                selected = *reinterpret_cast<const volatile Word*>(state + 0x10u);
            }
            unit += 1u;
        } while (static_cast<std::int32_t>(unit) < static_cast<std::int32_t>(limit));
    }
    if (selected != 0) {
        if (*reinterpret_cast<const volatile std::int32_t*>(capability + 0x19u) > 1) {
            const Word active = *reinterpret_cast<const volatile Word*>(capability + 0x2bu);
            if (active != 0) {
                const Word first = *reinterpret_cast<const volatile Word*>(capability + 0x27u);
                *reinterpret_cast<volatile Word*>(capability + 0x0cu) = 0;
                reinterpret_cast<Active>(active)(first);
            }
        }
        *reinterpret_cast<volatile Word*>(state + 0x10u) = 0;
    }
    glEndList();
    if (!consume_ogl_error_100143b3(ogl_material_finish_path_10071c88, 0x1021u, 1)) {
        const Word texture = *reinterpret_cast<const volatile Word*>(state + 0x1cu);
        const Word auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
        const Word count = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
        const Word record = auxiliary + count * 28u + 0x24u;
        *reinterpret_cast<volatile Word*>(record + 4u) = texture == 1u ? 1u : 0u;
        const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
        *reinterpret_cast<volatile std::uint8_t*>(record + 8u) = flag;
        const Word second = homes[1];
        *reinterpret_cast<volatile Word*>(record) = second;
        const Word first = homes[0];
        *reinterpret_cast<volatile Word*>(record + 0x0cu) = first;
        const Word current = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
        *reinterpret_cast<volatile Word*>(auxiliary + 0x1cu) = current + 1u;
        return 1;
    }
    const Word auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
    const Word count = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
    const Word node = *reinterpret_cast<const volatile Word*>(auxiliary + count * 4u + 8u);
    const Word table = *reinterpret_cast<const volatile Word*>(node);
    using Release = void (__thiscall*)(void*);
    const Word release = *reinterpret_cast<const volatile Word*>(table + 4u);
    reinterpret_cast<Release>(release)(reinterpret_cast<void*>(node));
    const Word current_auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
    const Word current = *reinterpret_cast<const volatile Word*>(current_auxiliary + 0x1cu);
    *reinterpret_cast<volatile Word*>(current_auxiliary + current * 4u + 8u) = 0;
    return 0;
}
// rend_ogl.dll 10029980..10029AC0.
std::uint32_t __fastcall finish_ogl_effect_material_10029980(void* self, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Active = void (APIENTRY*)(GLenum);
    const Word object = reinterpret_cast<Word>(self);
    const Word state = reinterpret_cast<Word>(ogl_material_state_100dc330);
    const Word capability = reinterpret_cast<Word>(ogl_capabilities_10075d60);
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word selected = *reinterpret_cast<const volatile Word*>(state + 0x10u);
    const Word limit = *reinterpret_cast<const volatile Word*>(capability + 0x19u);
    if (static_cast<std::int32_t>(limit) > 0) {
        decltype(&glDisable) const volatile disable = glDisable;
        Word unit = 0;
        do {
            if (unit != homes[4] && unit != homes[5]) {
                if (unit != selected) {
                    if (*reinterpret_cast<const volatile std::int32_t*>(capability + 0x19u) > 1) {
                        const Word active = *reinterpret_cast<const volatile Word*>(capability + 0x2bu);
                        if (active != 0) {
                            const Word first = *reinterpret_cast<const volatile Word*>(capability + 0x27u);
                            *reinterpret_cast<volatile Word*>(capability + 0x0cu) = unit;
                            reinterpret_cast<Active>(active)(first + unit);
                        }
                    }
                    selected = unit;
                    *reinterpret_cast<volatile Word*>(state + 0x10u) = selected;
                }
                if (*reinterpret_cast<const volatile Word*>(state + selected * 4u + 0x1cu) != 0) {
                    disable(GL_TEXTURE_2D);
                    const Word current = *reinterpret_cast<const volatile Word*>(state + 0x10u);
                    *reinterpret_cast<volatile Word*>(state + current * 4u + 0x1cu) = 0;
                    selected = *reinterpret_cast<const volatile Word*>(state + 0x10u);
                }
            }
            unit += 1u;
        } while (static_cast<std::int32_t>(unit) < static_cast<std::int32_t>(limit));
    }
    if (selected != 0) {
        if (*reinterpret_cast<const volatile std::int32_t*>(capability + 0x19u) > 1) {
            const Word active = *reinterpret_cast<const volatile Word*>(capability + 0x2bu);
            if (active != 0) {
                const Word first = *reinterpret_cast<const volatile Word*>(capability + 0x27u);
                *reinterpret_cast<volatile Word*>(capability + 0x0cu) = 0;
                reinterpret_cast<Active>(active)(first);
            }
        }
        *reinterpret_cast<volatile Word*>(state + 0x10u) = 0;
    }
    glEndList();
    if (!consume_ogl_error_100143b3(ogl_effect_finish_path_10071cc8, 0x1067u, 1)) {
        const Word auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
        const Word count = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
        const Word record = auxiliary + count * 28u + 0x24u;
        const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(homes + 3);
        *reinterpret_cast<volatile std::uint8_t*>(record + 8u) = flag;
        const Word third = homes[2];
        *reinterpret_cast<volatile Word*>(record) = third;
        const Word first = homes[0];
        *reinterpret_cast<volatile Word*>(record + 4u) = 2;
        *reinterpret_cast<volatile Word*>(record + 0x0cu) = first;
        const Word second = homes[1];
        *reinterpret_cast<volatile Word*>(record + 0x10u) = second;
        const Word current = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
        *reinterpret_cast<volatile Word*>(auxiliary + 0x1cu) = current + 1u;
        return 1;
    }
    const Word auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
    const Word count = *reinterpret_cast<const volatile Word*>(auxiliary + 0x1cu);
    const Word node = *reinterpret_cast<const volatile Word*>(auxiliary + count * 4u + 8u);
    const Word table = *reinterpret_cast<const volatile Word*>(node);
    using Release = void (__thiscall*)(void*);
    const Word release = *reinterpret_cast<const volatile Word*>(table + 4u);
    reinterpret_cast<Release>(release)(reinterpret_cast<void*>(node));
    const Word current_auxiliary = *reinterpret_cast<const volatile Word*>(object + 0x5cu);
    const Word current = *reinterpret_cast<const volatile Word*>(current_auxiliary + 0x1cu);
    *reinterpret_cast<volatile Word*>(current_auxiliary + current * 4u + 8u) = 0;
    return 0;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// rend_ogl.dll 10029AD0..10029C43.
std::uint32_t __fastcall build_ogl_base_material_10029ad0(void* self, void*) {
    if (begin_ogl_material_list_100296e0(self, nullptr) != 1) return 0;

    activate_material_unit(0);

    auto* const obj = static_cast<std::uint8_t*>(self);
    auto* const aux = *reinterpret_cast<std::uint8_t**>(obj + 0x5c);
    const auto count = *reinterpret_cast<const std::uint32_t*>(aux + 0x1c);
    auto* const record = *reinterpret_cast<std::uint8_t**>(aux + count * 4 + 0x08);
    *reinterpret_cast<std::uint32_t*>(record + 0x08) = 0;
    *reinterpret_cast<std::uint32_t*>(record + 0x0c) = 1;

    if (ogl_material_state_100dc330[0x0c / 4] != 0) {
        glDepthMask(GL_FALSE);
        ogl_material_state_100dc330[0x0c / 4] = 0;
    }
    if (ogl_material_state_100dc330[0x14 / 4] != GL_EQUAL) {
        glDepthFunc(GL_EQUAL);
        ogl_material_state_100dc330[0x14 / 4] = GL_EQUAL;
    }

    const float white_fog[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    glFogfv(GL_FOG_COLOR, white_fog);

    enable_current_unit_texture_2d();

    if (ogl_material_state_100dc330[0x08 / 4] != 0) {
        glDisable(GL_ALPHA_TEST);
        ogl_material_state_100dc330[0x08 / 4] = 0;
    }
    ensure_default_alpha_func();

    if (ogl_material_state_100dc330[0x04 / 4] != 1) {
        glEnable(GL_BLEND);
        ogl_material_state_100dc330[0x04 / 4] = 1;
    }
    glBlendFunc(GL_DST_COLOR, GL_ZERO);

    return finish_ogl_material_10029840(self, nullptr, 4, 2, 0);
}

// rend_ogl.dll 1002DDF0..1002DE11.
std::uint32_t __fastcall select_ogl_material_unit_1002ddf0(void* caps_ptr, void*, std::uint32_t unit) {
    auto* const caps = static_cast<std::uint8_t*>(caps_ptr);
    if (*reinterpret_cast<const std::int32_t*>(caps + 0x19) > 1) {
        using ActiveTextureFn = void(APIENTRY*)(GLenum);
        const auto active_texture = *reinterpret_cast<const ActiveTextureFn*>(caps + 0x2b);
        if (active_texture != nullptr) {
            *reinterpret_cast<std::uint32_t*>(caps + 0x0c) = unit;
            const auto base_unit = *reinterpret_cast<const std::uint32_t*>(caps + 0x27);
            active_texture(base_unit + unit);
        }
    }
    return 0;
}

// rend_ogl.dll 1002DE20..1002DE5D.
std::uint32_t __fastcall set_ogl_material_texture_1002de20(void* state_ptr, void*, std::uint32_t enable) {
    auto* const state = static_cast<std::uint32_t*>(state_ptr);
    const auto unit = state[0x10 / 4];
    if (state[0x1c / 4 + unit] != enable) {
        if (enable != 0) {
            glEnable(GL_TEXTURE_2D);
        } else {
            glDisable(GL_TEXTURE_2D);
        }
        state[0x1c / 4 + state[0x10 / 4]] = enable;
    }
    return 0;
}
}
