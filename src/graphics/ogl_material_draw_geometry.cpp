#include "ogl_material_draw.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include <cstring>
#include <intrin.h>
namespace nr::graphics {
namespace {
using StateApplyFn = void (__thiscall*)(void*, std::uint32_t);
using EdgeEvalRangeFn = std::int32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, float*, float*);
using EdgeEvalPairFn = void (__thiscall*)(void*, float*, float*);
using EdgeNormalRangeFn = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, float*);
using EdgeNormalBuildFn = void (__thiscall*)(void*, float*, std::uint32_t);

inline void apply_material_pass_state(const std::uint8_t* owner) {
    std::int32_t active_pass = *reinterpret_cast<const std::int32_t*>(ogl_material_draw_view_10071aa0);
    const auto* mat_state = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
    const std::uint32_t current_mask = *reinterpret_cast<const std::uint32_t*>(ogl_configuration_masks_1016d960 + 8);
    if (current_mask == *reinterpret_cast<const std::uint32_t*>(mat_state + active_pass * 4 + 8)) {
        return;
    }
    for (std::int32_t i = 0; i <= active_pass; ++i) {
        const auto* state_table = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
        void* const state_obj = *reinterpret_cast<void* const*>(state_table + 8 + i * 4);
        void* const* const vtable = *reinterpret_cast<void* const* const*>(state_obj);
        reinterpret_cast<StateApplyFn>(vtable[0x0c / 4])(state_obj, static_cast<std::uint32_t>(i != active_pass));
        active_pass = *reinterpret_cast<const std::int32_t*>(ogl_material_draw_view_10071aa0);
    }
    const auto* final_state = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
    *reinterpret_cast<std::uint32_t*>(ogl_configuration_masks_1016d960 + 8) =
        *reinterpret_cast<const std::uint32_t*>(final_state + active_pass * 4 + 8);
}
} // namespace

// 10046390..10046971. Submit a linked chain of material strips and attached polygons.
void __cdecl submit_ogl_material_chain_10046390(void* node_ptr, std::uint32_t pass_index) {
    auto* node = static_cast<std::uint8_t*>(node_ptr);
    if (!node) {
        return;
    }

    const std::uint32_t pass_offset = pass_index * 28u;
    auto* const pos_buf = reinterpret_cast<float*>(ogl_material_draw_view_1016fac0);
    auto* const nrm_buf = reinterpret_cast<float*>(ogl_material_draw_view_101738e0);
    auto* const uv_buf = reinterpret_cast<float*>(ogl_material_draw_view_10179e48);
    auto* const t_buf = reinterpret_cast<float*>(ogl_material_draw_view_10179e48 + 0x600);

    while (node) {
        void* const right_edge = *reinterpret_cast<void* const*>(node + 0x04);
        void* const left_edge = *reinterpret_cast<void* const*>(node + 0x08);
        std::int32_t count = *reinterpret_cast<const std::int32_t*>(node + 0x10) + 1;
        const std::uint32_t normal_index =
            static_cast<std::uint32_t>(*reinterpret_cast<const std::uint16_t*>(node + 0x0d)) *
            static_cast<std::uint32_t>(count);
        auto* const normal_src = reinterpret_cast<float*>(
            *reinterpret_cast<std::uint8_t* const*>(node + 0x14) + normal_index * 24u);
        const bool reverse_winding =
            (*reinterpret_cast<const std::uint8_t*>(node + 0x0c) != 0) ||
            (ogl_material_draw_view_10072414[0] == 0);

        const auto* const owner = *reinterpret_cast<const std::uint8_t* const*>(node + 0x00);
        const auto* const mat_state = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
        const auto* const pass_desc = mat_state + pass_offset + 0x24;

        if (*reinterpret_cast<const std::uint32_t*>(pass_desc) == 2u &&
            ogl_configuration_10079ed0[0x29] == 0) {
            node = *reinterpret_cast<std::uint8_t* const*>(node + 0x1c);
            continue;
        }

        apply_material_pass_state(owner);

        void* const cached_edge = *reinterpret_cast<void* const*>(ogl_material_draw_view_1017a748);
        auto& base_index = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10072408);
        std::int32_t left_idx = 0;
        std::int32_t right_idx = 0;

        if (count == 2) {
            if (left_edge != cached_edge) {
                base_index = 0x20;
                void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
                reinterpret_cast<EdgeEvalPairFn>(left_vtbl[0x08 / 4])(left_edge, pos_buf + 0x20 * 4, t_buf + 0x20);
            }
            right_idx = reverse_winding ? (base_index - 1) : (base_index + 1);
            void* const* const right_vtbl = *reinterpret_cast<void* const* const*>(right_edge);
            reinterpret_cast<EdgeEvalPairFn>(right_vtbl[0x08 / 4])(right_edge, pos_buf + right_idx * 4, t_buf + right_idx);

            if (pass_index == 0 && *reinterpret_cast<const std::uint8_t*>(node + 0x0f) != 0) {
                void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
                reinterpret_cast<EdgeNormalBuildFn>(left_vtbl[0x1c / 4])(left_edge, normal_src, 1u);
                reinterpret_cast<EdgeNormalBuildFn>(right_vtbl[0x20 / 4])(right_edge, normal_src + 6, 1u);
            }

            left_idx = base_index;
            std::memcpy(nrm_buf + left_idx * 3, normal_src, 12);
            std::memcpy(nrm_buf + (left_idx + 2) * 3, normal_src + 3, 12);
            std::memcpy(nrm_buf + right_idx * 3, normal_src + 6, 12);
            std::memcpy(nrm_buf + (right_idx + 2) * 3, normal_src + 9, 12);

            if (*reinterpret_cast<const std::int32_t*>(pass_desc + 4) > 0) {
                const std::uint32_t ch = *reinterpret_cast<const std::uint32_t*>(pass_desc + 0x0c);
                const auto* const left_uv = reinterpret_cast<const float*>(
                    static_cast<const std::uint8_t*>(left_edge) + (ch << 5) + 0xc4);
                uv_buf[left_idx * 2 + 0] = left_uv[1] * t_buf[left_idx] + left_uv[0];
                uv_buf[left_idx * 2 + 1] = left_uv[3] * t_buf[left_idx] + left_uv[2];
                uv_buf[(left_idx + 2) * 2 + 0] = left_uv[1] * t_buf[left_idx + 2] + left_uv[0];
                uv_buf[(left_idx + 2) * 2 + 1] = left_uv[3] * t_buf[left_idx + 2] + left_uv[2];

                const auto* const right_uv = reinterpret_cast<const float*>(
                    static_cast<const std::uint8_t*>(right_edge) + (ch << 5) + 0xd4);
                uv_buf[right_idx * 2 + 0] = right_uv[1] * t_buf[right_idx] + right_uv[0];
                uv_buf[right_idx * 2 + 1] = right_uv[3] * t_buf[right_idx] + right_uv[2];
                uv_buf[(right_idx + 2) * 2 + 0] = right_uv[1] * t_buf[right_idx + 2] + right_uv[0];
                uv_buf[(right_idx + 2) * 2 + 1] = right_uv[3] * t_buf[right_idx + 2] + right_uv[2];
            }
        } else {
            const std::uint32_t seg_count = *reinterpret_cast<const std::uint32_t*>(node + 0x10);
            const std::uint32_t seg_param = *reinterpret_cast<const std::uint32_t*>(node + 0x18);
            if (left_edge != cached_edge) {
                base_index = 0x20;
                void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
                reinterpret_cast<EdgeEvalRangeFn>(left_vtbl[0x00 / 4])(
                    left_edge, seg_count, seg_param, pos_buf + 0x20 * 4, t_buf + 0x20);
            }
            right_idx = reverse_winding ? (base_index - 1) : (base_index + 1);

            if (pass_index == 0 && *reinterpret_cast<const std::uint8_t*>(node + 0x0f) != 0) {
                void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
                void* const* const right_vtbl = *reinterpret_cast<void* const* const*>(right_edge);
                float* const right_normal_src = normal_src + count * 3;
                reinterpret_cast<EdgeNormalBuildFn>(left_vtbl[0x1c / 4])(left_edge, normal_src, seg_count);
                reinterpret_cast<EdgeNormalBuildFn>(right_vtbl[0x20 / 4])(right_edge, right_normal_src, seg_count);
                reinterpret_cast<EdgeNormalRangeFn>(left_vtbl[0x0c / 4])(left_edge, seg_count, seg_param, normal_src);
                reinterpret_cast<EdgeNormalRangeFn>(right_vtbl[0x10 / 4])(right_edge, seg_count, seg_param, right_normal_src);
            }

            left_idx = base_index;
            for (std::int32_t i = 0; i < count; ++i) {
                std::memcpy(nrm_buf + (left_idx + 2 * i) * 3, normal_src + i * 3, 12);
                std::memcpy(nrm_buf + (right_idx + 2 * i) * 3, normal_src + (count + i) * 3, 12);
            }

            void* const* const right_vtbl = *reinterpret_cast<void* const* const*>(right_edge);
            count = reinterpret_cast<EdgeEvalRangeFn>(right_vtbl[0x00 / 4])(
                right_edge, seg_count, seg_param, pos_buf + right_idx * 4, t_buf + right_idx);
            left_idx = base_index;

            if (*reinterpret_cast<const std::int32_t*>(pass_desc + 4) > 0) {
                const std::uint32_t ch = *reinterpret_cast<const std::uint32_t*>(pass_desc + 0x0c);
                const auto* const left_uv = reinterpret_cast<const float*>(
                    static_cast<const std::uint8_t*>(left_edge) + (ch << 5) + 0xc4);
                for (std::int32_t i = 0; i < count; ++i) {
                    const std::int32_t idx = left_idx + 2 * i;
                    uv_buf[idx * 2 + 0] = left_uv[1] * t_buf[idx] + left_uv[0];
                    uv_buf[idx * 2 + 1] = left_uv[3] * t_buf[idx] + left_uv[2];
                }

                const auto* const right_uv = reinterpret_cast<const float*>(
                    static_cast<const std::uint8_t*>(right_edge) + (ch << 5) + 0xd4);
                for (std::int32_t i = 0; i < count; ++i) {
                    const std::int32_t idx = right_idx + 2 * i;
                    uv_buf[idx * 2 + 0] = right_uv[1] * t_buf[idx] + right_uv[0];
                    uv_buf[idx * 2 + 1] = right_uv[3] * t_buf[idx] + right_uv[2];
                }
            }
        }

        const std::int32_t strip_verts = count * 2;
        const std::int32_t start_idx = reverse_winding ? right_idx : left_idx;

        if (void* const poly0 = *reinterpret_cast<void* const*>(node + 0x30)) {
            draw_ogl_material_polygon_100492c0(
                poly0,
                static_cast<std::uint32_t>(right_idx),
                static_cast<std::uint32_t>(left_idx),
                reinterpret_cast<std::uint32_t>(pass_desc),
                1u);
            left_idx = base_index;
        }
        if (void* const poly1 = *reinterpret_cast<void* const*>(node + 0x34)) {
            draw_ogl_material_polygon_100492c0(
                poly1,
                static_cast<std::uint32_t>(right_idx + 2 * count - 2),
                static_cast<std::uint32_t>(left_idx + 2 * count - 2),
                reinterpret_cast<std::uint32_t>(pass_desc),
                0u);
        }

        if (strip_verts > 2) {
            glBegin(GL_TRIANGLE_STRIP);
            for (std::int32_t i = start_idx; i < start_idx + strip_verts; ++i) {
                glArrayElement(static_cast<GLint>(i));
            }
            glEnd();
        }

        base_index = right_idx;
        *reinterpret_cast<void**>(ogl_material_draw_view_1017a748) = right_edge;
        node = *reinterpret_cast<std::uint8_t* const*>(node + 0x1c);
    }
}
// rend_ogl.dll 100492C0..10049424. Keep the original stamp and reverse-flag homes.
__declspec(noinline) void __cdecl draw_ogl_material_polygon_100492c0(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word polygon = homes[0];
    const Word material = *reinterpret_cast<const volatile Word*>(polygon + 0x14u);
    const Word owner = *reinterpret_cast<const volatile Word*>(polygon + 0x10u);
    Word stamp = *reinterpret_cast<const volatile Word*>(owner + 0x84u);
    const Word previous = *reinterpret_cast<const volatile Word*>(material + 0x84u);
    homes[0] = stamp;
    if (stamp != previous) {
        Word count = *reinterpret_cast<const volatile Word*>(material + 0x14u);
        if (static_cast<std::int32_t>(count) > 0) {
            Word list = *reinterpret_cast<const volatile Word*>(material + 0x18u);
            do {
                const Word coefficients = *reinterpret_cast<const volatile Word*>(list);
                prepare_ogl_material_coefficients_10043200(reinterpret_cast<void*>(coefficients), nullptr,
                    reinterpret_cast<Word>(ogl_material_draw_view_1016fa80), 1);
                list += 4u;
            } while (--count != 0);
            stamp = homes[0];
        }
        *reinterpret_cast<volatile Word*>(material + 0x84u) = stamp;
    }
    const Word descriptor = homes[3];
    const Word textures = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
    if (static_cast<std::int32_t>(textures) > 0) {
        const Word selector = *reinterpret_cast<const volatile Word*>(descriptor + 0xcu);
        Word coordinates = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + 4u * selector);
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 4);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                Word normal_offset = index * 12u;
                coordinates += index * 8u;
                do {
                    glTexCoord2fv(reinterpret_cast<const GLfloat*>(coordinates));
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    coordinates -= 8u;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word count = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(count) > 0) {
                Word index = 0;
                Word normal_offset = 0;
                do {
                    glTexCoord2fv(reinterpret_cast<const GLfloat*>(coordinates));
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    count = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                    coordinates += 8u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
        }
    } else {
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 4);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                auto volatile vertex_call = glVertex4fv;
                Word normal_offset = index * 12u;
                do {
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word count = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(count) > 0) {
                auto volatile vertex_call = glVertex4fv;
                Word index = 0;
                Word normal_offset = 0;
                do {
                    const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(vertices + 4u * index);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    count = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
        }
    }
    glEnd();
}
// rend_ogl.dll 10049430..10049819. Keep live homes and the two texture-unit epochs.
__declspec(noinline) void __cdecl draw_ogl_effect_material_polygon_10049430(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    using Unit = void (APIENTRY*)(Word);
    using Coordinate = void (APIENTRY*)(Word, const GLfloat*);
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word capabilities = reinterpret_cast<Word>(ogl_capabilities_10075d60);
    const Word initial_mode = *reinterpret_cast<const volatile Word*>(capabilities + 0x7fu);
    Word first_unit = 0;
    Word second_unit = 1;
    if (initial_mode == 6) {
        first_unit = *reinterpret_cast<const volatile Word*>(capabilities + 0x3fu);
        second_unit = *reinterpret_cast<const volatile Word*>(capabilities + 0x43u);
    }
    const Word polygon = homes[0];
    const Word material = *reinterpret_cast<const volatile Word*>(polygon + 0x14u);
    const Word owner = *reinterpret_cast<const volatile Word*>(polygon + 0x10u);
    Word stamp = *reinterpret_cast<const volatile Word*>(owner + 0x84u);
    const Word previous = *reinterpret_cast<const volatile Word*>(material + 0x84u);
    homes[0] = stamp;
    if (stamp != previous) {
        Word count = *reinterpret_cast<const volatile Word*>(material + 0x14u);
        if (static_cast<std::int32_t>(count) > 0) {
            Word list = *reinterpret_cast<const volatile Word*>(material + 0x18u);
            do {
                const Word coefficients = *reinterpret_cast<const volatile Word*>(list);
                prepare_ogl_material_coefficients_10043200(reinterpret_cast<void*>(coefficients), nullptr,
                    reinterpret_cast<Word>(ogl_material_draw_view_1016fa80), 1);
                list += 4u;
            } while (--count != 0);
            stamp = homes[0];
        }
        *reinterpret_cast<volatile Word*>(material + 0x84u) = stamp;
    }
    const Word descriptor = homes[3];
    const Word textures = *reinterpret_cast<const volatile Word*>(descriptor + 4u);
    if (static_cast<std::int32_t>(textures) > 0) {
        const Word first_selector = *reinterpret_cast<const volatile Word*>(descriptor + 0xcu);
        const Word second_selector = *reinterpret_cast<const volatile Word*>(descriptor + 0x10u);
        const Word mode = *reinterpret_cast<const volatile Word*>(capabilities + 0x7fu);
        const Word first = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + first_selector * 4u);
        const Word second = *reinterpret_cast<const volatile Word*>(polygon + 0x18u + second_selector * 4u);
        homes[0] = first;
        if (mode == 6) {
            const Word units = *reinterpret_cast<const volatile Word*>(capabilities + 0x19u);
            const Word colors = *reinterpret_cast<const volatile Word*>(polygon + 0xcu);
            if (static_cast<std::int32_t>(units) > 1) {
                const Word client = *reinterpret_cast<const volatile Word*>(capabilities + 0x2fu);
                if (client) {
                    const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                    reinterpret_cast<Unit>(client)(base + first_unit);
                }
                if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                    const Word select = *reinterpret_cast<const volatile Word*>(capabilities + 0x2bu);
                    if (select) {
                        const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                        *reinterpret_cast<volatile Word*>(capabilities + 0xcu) = first_unit;
                        reinterpret_cast<Unit>(select)(base + first_unit);
                    }
                }
            }
            if (colors) {
                Word count = *reinterpret_cast<const volatile Word*>(polygon);
                if (static_cast<std::int32_t>(count) > 0) {
                    Word output = colors + 0xcu;
                    do {
                        const Word alpha = homes[4];
                        *reinterpret_cast<volatile Word*>(output) = alpha;
                        output += 16u;
                    } while (--count != 0);
                }
                glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<const void*>(colors));
            } else glDisableClientState(0x8076);
            glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<const void*>(first));
            if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                const Word client = *reinterpret_cast<const volatile Word*>(capabilities + 0x2fu);
                if (client) {
                    const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                    reinterpret_cast<Unit>(client)(base + second_unit);
                }
                if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                    const Word select = *reinterpret_cast<const volatile Word*>(capabilities + 0x2bu);
                    if (select) {
                        const Word base = *reinterpret_cast<const volatile Word*>(capabilities + 0x27u);
                        *reinterpret_cast<volatile Word*>(capabilities + 0xcu) = second_unit;
                        reinterpret_cast<Unit>(select)(base + second_unit);
                    }
                }
            }
            if (colors) glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<const void*>(colors));
            else glDisableClientState(0x8076);
            glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<const void*>(second));
            const Word count = *reinterpret_cast<const volatile Word*>(polygon);
            const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
            const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
            build_ogl_material_indexed_reflection_uv_10045fe0(reinterpret_cast<void*>(vertices),
                reinterpret_cast<void*>(normals), reinterpret_cast<void*>(second), count);
            glBegin(6);
            const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
            if (reverse) {
                Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
                if (static_cast<std::int32_t>(index) >= 0) {
                    auto volatile element = glArrayElement;
                    do { element(static_cast<GLint>(index)); } while (static_cast<std::int32_t>(--index) >= 0);
                }
            } else {
                Word last = *reinterpret_cast<const volatile Word*>(polygon);
                if (static_cast<std::int32_t>(last) > 0) {
                    auto volatile element = glArrayElement;
                    Word index = 0;
                    do {
                        element(static_cast<GLint>(index));
                        last = *reinterpret_cast<const volatile Word*>(polygon);
                    } while (static_cast<std::int32_t>(++index) < static_cast<std::int32_t>(last));
                }
            }
            glEnd();
            const Word fourth = homes[9];
            const Word third = homes[8];
            const Word next_second = homes[7];
            const Word next_first = homes[6];
            begin_ogl_material_multitexture_1004a470(reinterpret_cast<void*>(next_first),
                reinterpret_cast<void*>(next_second), reinterpret_cast<void*>(third), reinterpret_cast<void*>(fourth));
            return;
        }
        const Word alpha = homes[4];
        float color[4] = {1.0f, 1.0f, 1.0f};
        std::memcpy(color + 3, &alpha, sizeof(alpha));
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
        const Word count = *reinterpret_cast<const volatile Word*>(polygon);
        const Word vertices = *reinterpret_cast<const volatile Word*>(polygon + 4u);
        const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
        build_ogl_material_indexed_reflection_uv_10045fe0(reinterpret_cast<void*>(vertices),
            reinterpret_cast<void*>(normals), reinterpret_cast<void*>(second), count);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                Word difference = homes[0] - second;
                Word coordinates = second + index * 8u;
                auto volatile color_call = glColor4fv;
                homes[5] = difference;
                for (;;) {
                    if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                        Word entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        if (entry) {
                            reinterpret_cast<Coordinate>(entry)(first_unit, reinterpret_cast<const GLfloat*>(coordinates + difference));
                            entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        }
                        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1 && entry)
                            reinterpret_cast<Coordinate>(entry)(second_unit, reinterpret_cast<const GLfloat*>(coordinates));
                    }
                    color_call(color);
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    --index;
                    coordinates -= 8u;
                    if (static_cast<std::int32_t>(index) < 0) break;
                    difference = homes[5];
                }
            }
        } else {
            Word last = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(last) > 0) {
                Word difference = homes[0] - second;
                Word coordinates = second;
                auto volatile color_call = glColor4fv;
                homes[5] = difference;
                Word index = 0;
                for (;;) {
                    if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1) {
                        Word entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        if (entry) {
                            reinterpret_cast<Coordinate>(entry)(first_unit, reinterpret_cast<const GLfloat*>(coordinates + difference));
                            entry = *reinterpret_cast<const volatile Word*>(capabilities + 0x33u);
                        }
                        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(capabilities + 0x19u)) > 1 && entry)
                            reinterpret_cast<Coordinate>(entry)(second_unit, reinterpret_cast<const GLfloat*>(coordinates));
                    }
                    color_call(color);
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    glVertex4fv(reinterpret_cast<const GLfloat*>(vertex));
                    last = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    coordinates += 8u;
                    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(last)) break;
                    difference = homes[5];
                }
            }
        }
    } else {
        glBegin(6);
        const Byte reverse = *reinterpret_cast<const volatile Byte*>(homes + 5);
        if (reverse) {
            Word index = *reinterpret_cast<const volatile Word*>(polygon) - 1u;
            if (static_cast<std::int32_t>(index) >= 0) {
                auto volatile vertex_call = glVertex4fv;
                Word normal_offset = index * 12u;
                do {
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    --index;
                    normal_offset -= 12u;
                } while (static_cast<std::int32_t>(index) >= 0);
            }
        } else {
            Word last = *reinterpret_cast<const volatile Word*>(polygon);
            if (static_cast<std::int32_t>(last) > 0) {
                auto volatile vertex_call = glVertex4fv;
                Word index = 0;
                Word normal_offset = 0;
                do {
                    const Word pointers = *reinterpret_cast<const volatile Word*>(polygon + 4u);
                    const Word vertex = *reinterpret_cast<const volatile Word*>(pointers + index * 4u);
                    vertex_call(reinterpret_cast<const GLfloat*>(vertex));
                    const Word normals = *reinterpret_cast<const volatile Word*>(polygon + 8u);
                    glNormal3fv(reinterpret_cast<const GLfloat*>(normals + normal_offset));
                    last = *reinterpret_cast<const volatile Word*>(polygon);
                    ++index;
                    normal_offset += 12u;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(last));
            }
        }
    }
    glEnd();
}
// 10058A20..10058A6F. Normalize a 3-float vector in-place if its length exceeds threshold.
void* __fastcall normalize_ogl_material_vector_10058a20(void* receiver, void*) {
    auto* const v = static_cast<float*>(receiver);
    const double x = v[0];
    const double y = v[1];
    const double z = v[2];
    const double len = std::sqrt(x * x + y * y + z * z);
    const double threshold = *reinterpret_cast<const double*>(ogl_material_draw_view_100673d0);
    if (len > threshold) {
        const double inv_len = static_cast<double>(ogl_upload_one_100653d0) / len;
        v[0] = static_cast<float>(inv_len * v[0]);
        v[1] = static_cast<float>(inv_len * v[1]);
        v[2] = static_cast<float>(inv_len * v[2]);
    }
    return receiver;
}
}
