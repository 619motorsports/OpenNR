#include "ogl_material_draw.h"
#include <windows.h>
#include <GL/gl.h>
#include <cstring>

namespace nr::graphics {
namespace {
using StateApplyFn = void (__thiscall*)(void*, std::uint32_t);
using EdgeEvalRangeFn = std::int32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, float*, float*);
using EdgeEvalSubdivFn = std::int32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, float, float*, float*);
using EdgeEvalPairFn = void (__thiscall*)(void*, float*, float*);
using EdgeNormalRangeFn = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, float*);
using EdgeNormalSubdivFn = void (__thiscall*)(void*, std::int32_t, float, float, float*);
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

inline void select_effect_texture_unit_and_bind(const std::uint8_t* owner, const std::uint8_t* pass_desc) {
    const std::uint32_t mode = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x7f);
    const std::uint32_t unit = (mode == 6u) ? ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x43) : 1u;
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        if (const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b)) {
            const std::uint32_t base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x0c) = unit;
            select(base + unit);
        }
    }

    const std::uint32_t tex_slot = *reinterpret_cast<const std::uint32_t*>(pass_desc + 0x10);
    const auto* const tex_obj = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x38 + tex_slot * 4);
    const std::uint32_t tex_idx = *reinterpret_cast<const std::uint32_t*>(tex_obj + 0x8c);
    const GLuint gl_name = static_cast<GLuint>(ogl_texture_names_1016d9d0[tex_idx]);
    glBindTexture(GL_TEXTURE_2D, gl_name);
}

inline void select_active_and_client_unit(std::uint32_t unit) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) <= 1) {
        return;
    }
    if (const auto active_tex = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b)) {
        const std::uint32_t base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
        ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x0c) = unit;
        active_tex(base + unit);
    }
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        if (const auto client_tex = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f)) {
            const std::uint32_t base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            client_tex(base + unit);
        }
    }
}

inline void bind_effect_vertex_arrays(
    const void* positions, const void* uv_when_4_or_5, const void* uv_other, const void* colors) {
    const auto swapped = [] {
        const std::uint32_t mode = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x7f);
        return mode == 4u || mode == 5u;
    };

    select_active_and_client_unit(0u);
    glVertexPointer(4, GL_FLOAT, 16, positions);
    glTexCoordPointer(2, GL_FLOAT, 8, swapped() ? uv_when_4_or_5 : uv_other);
    glColorPointer(4, GL_FLOAT, 16, colors);

    select_active_and_client_unit(1u);
    glVertexPointer(4, GL_FLOAT, 16, positions);
    glTexCoordPointer(2, GL_FLOAT, 8, swapped() ? uv_other : uv_when_4_or_5);
    glColorPointer(4, GL_FLOAT, 16, colors);

    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        if (const auto active_tex = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b)) {
            const std::uint32_t base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x0c) = 0u;
            active_tex(base);
        }
    }
}
} // namespace

// 10048400..100489FA. Expand and submit a tessellated effect material patch.
void __cdecl submit_ogl_expanded_material_patch_10048400(void* node_ptr, std::uint32_t pass_index) {
    const auto* const node = static_cast<const std::uint8_t*>(node_ptr);
    const auto* const owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
    const auto* const mat_state = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
    const auto* const pass_desc = mat_state + pass_index * 28u + 0x24;

    void* const right_edge = *reinterpret_cast<void* const*>(node + 0x04);
    void* const left_edge = *reinterpret_cast<void* const*>(node + 0x08);

    apply_material_pass_state(owner);
    select_effect_texture_unit_and_bind(owner, pass_desc);

    std::uint32_t segs = *reinterpret_cast<const std::uint32_t*>(node + 0x10);
    if (segs >= 0x40u) {
        segs = 0x40u;
    }
    *reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_10179dfc) = segs;
    const float inv_segs = ogl_upload_one_100653d0 / static_cast<float>(static_cast<std::int32_t>(segs));

    auto& right_pos_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179de4);
    auto& left_pos_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179de8);
    auto& right_nrm_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179dec);
    auto& left_nrm_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179df0);
    auto& right_t_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179df4);
    auto& left_t_ptr = *reinterpret_cast<float**>(ogl_material_draw_view_10179df8);
    auto& sample_count = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10179e34);

    auto* const buf_pos_a = reinterpret_cast<float*>(ogl_material_draw_view_101785e4);
    auto* const buf_pos_b = reinterpret_cast<float*>(ogl_material_draw_view_101789e4);
    auto* const buf_nrm_a = reinterpret_cast<float*>(ogl_material_draw_view_101791e4);
    auto* const buf_nrm_b = reinterpret_cast<float*>(ogl_material_draw_view_101794e4);
    auto* const buf_t_a = reinterpret_cast<float*>(ogl_material_draw_view_10179ae4);
    auto* const buf_t_b = reinterpret_cast<float*>(ogl_material_draw_view_10179be4);

    if (left_edge != *reinterpret_cast<void* const*>(ogl_material_draw_view_1017a768)) {
        left_pos_ptr = buf_pos_b;
        right_pos_ptr = buf_pos_a;
        left_nrm_ptr = buf_nrm_b;
        right_nrm_ptr = buf_nrm_a;
        left_t_ptr = buf_t_b;
        right_t_ptr = buf_t_a;

        void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
        sample_count = reinterpret_cast<EdgeEvalSubdivFn>(left_vtbl[0x04 / 4])(
            left_edge, segs + 1u, 0u, inv_segs, buf_pos_b, buf_t_b);
        ogl_material_draw_view_10179e40[0] = 1;
    } else {
        if (left_nrm_ptr == buf_nrm_b) {
            left_pos_ptr = buf_pos_a;
            left_nrm_ptr = buf_nrm_a;
            left_t_ptr = buf_t_a;
            right_nrm_ptr = buf_nrm_b;
            right_pos_ptr = buf_pos_b;
            right_t_ptr = buf_t_b;
        } else {
            left_pos_ptr = buf_pos_b;
            left_nrm_ptr = buf_nrm_b;
            left_t_ptr = buf_t_b;
            right_nrm_ptr = buf_nrm_a;
            right_pos_ptr = buf_pos_a;
            right_t_ptr = buf_t_a;
        }
        ogl_material_draw_view_10179e40[0] = 0;
    }

    void* const* const left_vtbl = *reinterpret_cast<void* const* const*>(left_edge);
    reinterpret_cast<EdgeNormalSubdivFn>(left_vtbl[0x14 / 4])(
        left_edge, sample_count, left_t_ptr[0], inv_segs, left_nrm_ptr);

    void* const* const right_vtbl = *reinterpret_cast<void* const* const*>(right_edge);
    sample_count = reinterpret_cast<EdgeEvalSubdivFn>(right_vtbl[0x04 / 4])(
        right_edge,
        *reinterpret_cast<const std::uint32_t*>(ogl_material_draw_view_10179dfc) + 1u,
        0u,
        inv_segs,
        right_pos_ptr,
        right_t_ptr);
    reinterpret_cast<EdgeNormalSubdivFn>(right_vtbl[0x18 / 4])(
        right_edge, sample_count, right_t_ptr[0], inv_segs, right_nrm_ptr);

    *reinterpret_cast<void**>(ogl_material_draw_view_10179e04) = left_edge;
    *reinterpret_cast<void**>(ogl_material_draw_view_10179e08) = right_edge;
    *reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_10179e30) =
        *reinterpret_cast<const std::uint32_t*>(node + 0x24);

    const std::uint32_t ch = *reinterpret_cast<const std::uint32_t*>(pass_desc + 0x0c);
    const auto* const right_uv_src = reinterpret_cast<const float*>(
        static_cast<const std::uint8_t*>(right_edge) + (ch << 5) + 0xd4);
    const auto* const left_uv_src = reinterpret_cast<const float*>(
        static_cast<const std::uint8_t*>(left_edge) + (ch << 5) + 0xc4);
    auto& right_u0 = *reinterpret_cast<float*>(ogl_material_draw_view_10179e10);
    auto& right_du = *reinterpret_cast<float*>(ogl_material_draw_view_10179e14);
    auto& right_v0 = *reinterpret_cast<float*>(ogl_material_draw_view_10179e18);
    auto& right_dv = *reinterpret_cast<float*>(ogl_material_draw_view_10179e1c);
    auto& left_u0 = *reinterpret_cast<float*>(ogl_material_draw_view_10179e20);
    auto& left_du = *reinterpret_cast<float*>(ogl_material_draw_view_10179e24);
    auto& left_v0 = *reinterpret_cast<float*>(ogl_material_draw_view_10179e28);
    auto& left_dv = *reinterpret_cast<float*>(ogl_material_draw_view_10179e2c);
    right_u0 = right_uv_src[0];
    right_du = right_uv_src[1];
    right_v0 = right_uv_src[2];
    right_dv = right_uv_src[3];
    left_u0 = left_uv_src[0];
    left_du = left_uv_src[1];
    left_v0 = left_uv_src[2];
    left_dv = left_uv_src[3];

    const auto* const subdiv_ptr = *reinterpret_cast<const std::uint32_t* const*>(node + 0x2c);
    *reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_10179e38) = *subdiv_ptr;

    auto& vert_count = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10179e00);
    auto& patch_count = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10179e3c);
    auto& idx_count = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_101785e0);
    vert_count = 0;
    patch_count = 0;
    idx_count = 0;

    auto* const uv_out = reinterpret_cast<float*>(ogl_material_draw_view_101741e0);
    auto* const pos_out = reinterpret_cast<float*>(ogl_material_draw_view_101749e0);
    auto* const nrm_out = reinterpret_cast<float*>(ogl_material_draw_view_101759e0);
    auto* const idx_out = reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10177de0);

    for (std::int32_t i = 0; i < sample_count; ++i) {
        const std::int32_t v0 = vert_count;
        const std::int32_t v1 = v0 + 1;

        std::memcpy(pos_out + v0 * 4, right_pos_ptr + i * 4, 16);
        std::memcpy(nrm_out + v0 * 3, buf_nrm_a + i * 3, 12);
        uv_out[v0 * 2 + 0] = right_du * right_t_ptr[i] + right_u0;
        uv_out[v0 * 2 + 1] = right_dv * right_t_ptr[i] + right_v0;

        std::memcpy(pos_out + v1 * 4, left_pos_ptr + i * 4, 16);
        std::memcpy(nrm_out + v1 * 3, left_nrm_ptr + i * 3, 12);
        uv_out[v1 * 2 + 0] = left_du * left_t_ptr[i] + left_u0;
        uv_out[v1 * 2 + 1] = left_dv * left_t_ptr[i] + left_v0;

        idx_out[idx_count] = v0;
        idx_out[idx_count + 1] = v1;
        idx_count += 2;
        vert_count = v0 + 2;

        *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10179e0c) = i;
        expand_ogl_material_patch_10046980(ogl_material_draw_view_101741e0, nullptr);
    }

    if (void* const poly0 = *reinterpret_cast<void* const*>(node + 0x30)) {
        const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
        const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
        const std::uint32_t alpha = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
        draw_ogl_effect_material_polygon_10049430(
            poly0, 0u, 0u,
            reinterpret_cast<std::uint32_t>(pass_desc),
            alpha, 1u,
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101749e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101741e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101775e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101765e0));
    }
    if (void* const poly1 = *reinterpret_cast<void* const*>(node + 0x34)) {
        const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
        const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
        const std::uint32_t alpha = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
        draw_ogl_effect_material_polygon_10049430(
            poly1, 0u, 0u,
            reinterpret_cast<std::uint32_t>(pass_desc),
            alpha, 0u,
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101749e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101741e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101775e0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101765e0));
    }

    build_ogl_material_reflection_uv_10045e40(
        ogl_material_draw_view_101749e0,
        ogl_material_draw_view_101759e0,
        ogl_material_draw_view_101775e0,
        static_cast<std::uint32_t>(vert_count));

    const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
    const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
    const std::uint32_t color_word = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
    auto* const color_out = reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_101765e0);
    for (std::int32_t i = 0; i < vert_count; ++i) {
        color_out[i * 4 + 0] = color_word;
        color_out[i * 4 + 1] = color_word;
        color_out[i * 4 + 2] = color_word;
        color_out[i * 4 + 3] = color_word;
    }

    glBegin(GL_TRIANGLE_STRIP);
    for (std::int32_t i = 0; i < idx_count; ++i) {
        glArrayElement(static_cast<GLint>(idx_out[i]));
    }
    glEnd();

    *reinterpret_cast<void**>(ogl_material_draw_view_1017a768) = right_edge;
}

// 10048A00..10048E73. Submit a linked chain of effect strips and expanded patches.
void __cdecl submit_ogl_effect_material_chain_10048a00(void* node_ptr, std::uint32_t pass_index) {
    *reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_1017a75c) = 0u;
    *reinterpret_cast<void**>(ogl_material_draw_view_1017a768) = nullptr;

    auto* node = static_cast<std::uint8_t*>(node_ptr);
    if (!node) {
        return;
    }

    bool using_strip_arrays = true;
    while (node) {
        const auto* const owner = *reinterpret_cast<const std::uint8_t* const*>(node + 0x00);
        *reinterpret_cast<const std::uint8_t**>(ogl_material_draw_view_1017a76c) = owner;
        void* const field50 = *reinterpret_cast<void* const*>(owner + 0x50);
        void* const field38 = *reinterpret_cast<void* const*>(owner + 0x38);
        *reinterpret_cast<void**>(ogl_material_draw_view_1017a760) = field50;
        *reinterpret_cast<void**>(ogl_material_draw_view_1017a764) = field38;

        if (field50 && field38) {
            const auto* const expanded_flag = *reinterpret_cast<const std::uint8_t* const*>(node + 0x28);
            if (*expanded_flag == 0) {
                if (!using_strip_arrays) {
                    *reinterpret_cast<void**>(ogl_material_draw_view_1017a768) = nullptr;
                    bind_effect_vertex_arrays(
                        ogl_material_draw_view_1016fac0,
                        ogl_material_draw_view_10179e48,
                        ogl_material_draw_view_101726d0,
                        ogl_material_draw_view_10172cd0);
                }
                using_strip_arrays = true;
                draw_ogl_material_strip_1004aca0(node, pass_index);
            } else {
                if (using_strip_arrays) {
                    *reinterpret_cast<void**>(ogl_material_draw_view_1017a768) = nullptr;
                    bind_effect_vertex_arrays(
                        ogl_material_draw_view_101749e0,
                        ogl_material_draw_view_101741e0,
                        ogl_material_draw_view_101775e0,
                        ogl_material_draw_view_101765e0);
                }
                using_strip_arrays = false;
                submit_ogl_expanded_material_patch_10048400(node, pass_index);
            }
        }

        node = *reinterpret_cast<std::uint8_t* const*>(node + 0x1c);
    }

    if (!using_strip_arrays) {
        bind_effect_vertex_arrays(
            ogl_material_draw_view_1016fac0,
            ogl_material_draw_view_10179e48,
            ogl_material_draw_view_101726d0,
            ogl_material_draw_view_10172cd0);
    }
}

// 1004ACA0..1004B3A2. Draw a single effect material strip with reflection UVs and attached polygons.
void __cdecl draw_ogl_material_strip_1004aca0(void* node_ptr, std::uint32_t pass_index) {
    const auto* const node = static_cast<const std::uint8_t*>(node_ptr);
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

    const auto* const owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
    const auto* const mat_state = *reinterpret_cast<const std::uint8_t* const*>(owner + 0x5c);
    const auto* const pass_desc = mat_state + pass_index * 28u + 0x24;

    apply_material_pass_state(owner);
    select_effect_texture_unit_and_bind(owner, pass_desc);

    auto* const pos_buf = reinterpret_cast<float*>(ogl_material_draw_view_1016fac0);
    auto* const nrm_buf = reinterpret_cast<float*>(ogl_material_draw_view_101738e0);
    auto* const uv_buf = reinterpret_cast<float*>(ogl_material_draw_view_10179e48);
    auto* const t_buf = reinterpret_cast<float*>(ogl_material_draw_view_10179e48 + 0x600);
    auto& base_index = *reinterpret_cast<std::int32_t*>(ogl_material_draw_view_10072408);
    void* const cached_edge = *reinterpret_cast<void* const*>(ogl_material_draw_view_1017a768);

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
        const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
        const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
        const std::uint32_t alpha = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
        draw_ogl_effect_material_polygon_10049430(
            poly0,
            static_cast<std::uint32_t>(right_idx),
            static_cast<std::uint32_t>(left_idx),
            reinterpret_cast<std::uint32_t>(pass_desc),
            alpha, 1u,
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_1016fac0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_10179e48),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101726d0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_10172cd0));
        left_idx = base_index;
    }
    if (void* const poly1 = *reinterpret_cast<void* const*>(node + 0x34)) {
        const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
        const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
        const std::uint32_t alpha = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
        draw_ogl_effect_material_polygon_10049430(
            poly1,
            static_cast<std::uint32_t>(right_idx + 2 * count - 2),
            static_cast<std::uint32_t>(left_idx + 2 * count - 2),
            reinterpret_cast<std::uint32_t>(pass_desc),
            alpha, 0u,
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_1016fac0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_10179e48),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_101726d0),
            reinterpret_cast<std::uint32_t>(ogl_material_draw_view_10172cd0));
    }

    if (strip_verts > 2) {
        auto* const refl_uv_buf = reinterpret_cast<float*>(ogl_material_draw_view_101726d0);
        build_ogl_material_reflection_uv_10045e40(
            pos_buf + start_idx * 4,
            nrm_buf + start_idx * 3,
            refl_uv_buf + start_idx * 2,
            static_cast<std::uint32_t>(strip_verts));

        const auto* const cur_owner = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_draw_view_1017a76c);
        const auto* const cur_state = *reinterpret_cast<const std::uint8_t* const*>(cur_owner + 0x5c);
        const std::uint32_t color_word = *reinterpret_cast<const std::uint32_t*>(cur_state + 0xf8);
        auto* const color_buf = reinterpret_cast<std::uint32_t*>(ogl_material_draw_view_10172cd0);
        for (std::int32_t i = start_idx; i < start_idx + strip_verts; ++i) {
            color_buf[i * 4 + 0] = color_word;
            color_buf[i * 4 + 1] = color_word;
            color_buf[i * 4 + 2] = color_word;
            color_buf[i * 4 + 3] = color_word;
        }

        glBegin(GL_TRIANGLE_STRIP);
        for (std::int32_t i = start_idx; i < start_idx + strip_verts; ++i) {
            glArrayElement(static_cast<GLint>(i));
        }
        glEnd();
    }

    base_index = right_idx;
    *reinterpret_cast<void**>(ogl_material_draw_view_1017a768) = right_edge;
}
} // namespace nr::graphics
