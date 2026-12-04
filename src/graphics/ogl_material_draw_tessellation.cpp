#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
#include <cstring>

namespace nr::graphics {
namespace {
inline void lerp_vec4(float* out, const float* a, const float* diff, float t) {
    out[0] = a[0] + diff[0] * t;
    out[1] = a[1] + diff[1] * t;
    out[2] = a[2] + diff[2] * t;
    out[3] = a[3] + diff[3] * t;
}

inline void blend_and_normalize_vec3(float* out, const float* a, float wa, const float* b, float wb) {
    out[0] = a[0] * wa + b[0] * wb;
    out[1] = a[1] * wa + b[1] * wb;
    out[2] = a[2] * wa + b[2] * wb;
    normalize_ogl_material_vector_10058a20(out, nullptr);
}

inline void lerp_and_normalize_vec3(float* out, const float* a, const float* diff, float t) {
    out[0] = a[0] + diff[0] * t;
    out[1] = a[1] + diff[1] * t;
    out[2] = a[2] + diff[2] * t;
    normalize_ogl_material_vector_10058a20(out, nullptr);
}
} // namespace

// 10046980..100483F8. Subdivide a material strip quad into interior strip vertices and indices.
void __fastcall expand_ogl_material_patch_10046980(void* ctx_ptr, void*) {
    auto* const ctx = static_cast<std::uint8_t*>(ctx_ptr);
    const std::int32_t sample_idx = *reinterpret_cast<const std::int32_t*>(ctx + 0x5c2c);
    const auto* const weight_table = *reinterpret_cast<const float* const*>(ctx + 0x5c50);
    const float patch_weight = weight_table[sample_idx];
    const float threshold = *reinterpret_cast<const float*>(ogl_material_draw_view_100670f0);
    if (!(patch_weight > threshold)) {
        return;
    }

    const std::int32_t sample_count = *reinterpret_cast<const std::int32_t*>(ctx + 0x5c54);
    if (sample_idx >= sample_count - 1) {
        return;
    }

    const std::int32_t subdiv_count = *reinterpret_cast<const std::int32_t*>(ctx + 0x5c58);
    if (subdiv_count <= 0) {
        return;
    }

    auto* const right_pos_arr = *reinterpret_cast<float* const*>(ctx + 0x5c04);
    auto* const left_pos_arr = *reinterpret_cast<float* const*>(ctx + 0x5c08);
    auto* const right_nrm_arr = *reinterpret_cast<float* const*>(ctx + 0x5c0c);
    auto* const left_nrm_arr = *reinterpret_cast<float* const*>(ctx + 0x5c10);
    auto* const right_t_arr = *reinterpret_cast<float* const*>(ctx + 0x5c14);
    auto* const left_t_arr = *reinterpret_cast<float* const*>(ctx + 0x5c18);

    float r0_pos[4];
    float r1_pos[4];
    float l0_pos[4];
    float l1_pos[4];
    float r0_nrm[3];
    float r1_nrm[3];
    float l0_nrm[3];
    float l1_nrm[3];

    std::memcpy(r0_pos, right_pos_arr + sample_idx * 4, 16);
    std::memcpy(r1_pos, right_pos_arr + (sample_idx + 1) * 4, 16);
    std::memcpy(l0_pos, left_pos_arr + sample_idx * 4, 16);
    std::memcpy(l1_pos, left_pos_arr + (sample_idx + 1) * 4, 16);
    std::memcpy(r0_nrm, right_nrm_arr + sample_idx * 3, 12);
    std::memcpy(r1_nrm, right_nrm_arr + (sample_idx + 1) * 3, 12);
    std::memcpy(l0_nrm, left_nrm_arr + sample_idx * 3, 12);
    std::memcpy(l1_nrm, left_nrm_arr + (sample_idx + 1) * 3, 12);
    const float r0_t = right_t_arr[sample_idx];
    const float r1_t = right_t_arr[sample_idx + 1];
    const float l0_t = left_t_arr[sample_idx];
    const float l1_t = left_t_arr[sample_idx + 1];

    const std::int32_t patch_idx = *reinterpret_cast<const std::int32_t*>(ctx + 0x5c5c);
    const std::int32_t out_base = patch_idx * subdiv_count + sample_count;
    const std::int32_t saved_vert_count = *reinterpret_cast<const std::int32_t*>(ctx + 0x5c20);
    const bool update_left_edge = (*reinterpret_cast<const std::uint8_t*>(ctx + 0x5c60) != 0);
    const std::int32_t half = subdiv_count / 2;

    auto* const mid_pos_arr = reinterpret_cast<float*>(ctx + 0x4c04);
    auto* const mid_nrm_arr = reinterpret_cast<float*>(ctx + 0x5604);
    auto* const mid_w_arr = reinterpret_cast<float*>(ctx + 0x5b04);

    const float diag_pos_diff[4] = {
        r1_pos[0] - l0_pos[0],
        r1_pos[1] - l0_pos[1],
        r1_pos[2] - l0_pos[2],
        r1_pos[3] - l0_pos[3],
    };
    const float diag_nrm_diff[3] = {
        r1_nrm[0] - l0_nrm[0],
        r1_nrm[1] - l0_nrm[1],
        r1_nrm[2] - l0_nrm[2],
    };

    if (half > 0) {
        const float r_pos_diff[4] = {
            r1_pos[0] - r0_pos[0],
            r1_pos[1] - r0_pos[1],
            r1_pos[2] - r0_pos[2],
            r1_pos[3] - r0_pos[3],
        };
        const float r_t_diff = r1_t - r0_t;
        const float l_pos_diff[4] = {
            l1_pos[0] - l0_pos[0],
            l1_pos[1] - l0_pos[1],
            l1_pos[2] - l0_pos[2],
            l1_pos[3] - l0_pos[3],
        };
        const float l_t_diff = l1_t - l0_t;

        for (std::int32_t k = 0; k < half; ++k) {
            const float s = static_cast<float>(k + 1) * patch_weight / static_cast<float>(subdiv_count + 1);
            const float one_minus_s = ogl_upload_one_100653d0 - s;
            const std::int32_t dst = out_base + k;

            lerp_vec4(right_pos_arr + dst * 4, r0_pos, r_pos_diff, s);
            blend_and_normalize_vec3(right_nrm_arr + dst * 3, r0_nrm, one_minus_s, r1_nrm, s);
            right_t_arr[dst] = r0_t + r_t_diff * s;

            if (update_left_edge) {
                lerp_vec4(left_pos_arr + dst * 4, l0_pos, l_pos_diff, s);
            }
            blend_and_normalize_vec3(left_nrm_arr + dst * 3, l0_nrm, one_minus_s, l1_nrm, s);
            if (update_left_edge) {
                left_t_arr[dst] = l0_t + l_t_diff * s;
            }

            lerp_vec4(mid_pos_arr + k * 4, l0_pos, diag_pos_diff, s);
            lerp_and_normalize_vec3(mid_nrm_arr + k * 3, l0_nrm, diag_nrm_diff, s);
            mid_w_arr[k] = one_minus_s;
        }
    }

    if (half < subdiv_count) {
        const float r_pos_diff[4] = {
            r0_pos[0] - r1_pos[0],
            r0_pos[1] - r1_pos[1],
            r0_pos[2] - r1_pos[2],
            r0_pos[3] - r1_pos[3],
        };
        const float r_t_diff = r0_t - r1_t;
        const float l_pos_diff[4] = {
            l0_pos[0] - l1_pos[0],
            l0_pos[1] - l1_pos[1],
            l0_pos[2] - l1_pos[2],
            l0_pos[3] - l1_pos[3],
        };
        const float l_t_diff = l0_t - l1_t;

        for (std::int32_t k = half; k < subdiv_count; ++k) {
            const float s = static_cast<float>(subdiv_count - k) * patch_weight / static_cast<float>(subdiv_count + 1);
            const float one_minus_s = ogl_upload_one_100653d0 - s;
            const std::int32_t dst = out_base + k;

            lerp_vec4(right_pos_arr + dst * 4, r1_pos, r_pos_diff, s);
            blend_and_normalize_vec3(right_nrm_arr + dst * 3, r1_nrm, one_minus_s, r0_nrm, s);
            right_t_arr[dst] = r1_t + r_t_diff * s;

            if (update_left_edge) {
                lerp_vec4(left_pos_arr + dst * 4, l1_pos, l_pos_diff, s);
            }
            blend_and_normalize_vec3(left_nrm_arr + dst * 3, l1_nrm, one_minus_s, l0_nrm, s);
            if (update_left_edge) {
                left_t_arr[dst] = l1_t + l_t_diff * s;
            }

            lerp_vec4(mid_pos_arr + k * 4, l0_pos, diag_pos_diff, one_minus_s);
            lerp_and_normalize_vec3(mid_nrm_arr + k * 3, l0_nrm, diag_nrm_diff, one_minus_s);
            mid_w_arr[k] = s;
        }
    }

    auto* const uv_out = reinterpret_cast<float*>(ctx);
    auto* const pos_out = reinterpret_cast<float*>(ctx + 0x0800);
    auto* const nrm_out = reinterpret_cast<float*>(ctx + 0x1800);
    auto* const idx_out = reinterpret_cast<std::int32_t*>(ctx + 0x3c00);
    auto& idx_count = *reinterpret_cast<std::int32_t*>(ctx + 0x4400);
    auto& vert_count = *reinterpret_cast<std::int32_t*>(ctx + 0x5c20);

    const float right_u0 = *reinterpret_cast<const float*>(ctx + 0x5c30);
    const float right_du = *reinterpret_cast<const float*>(ctx + 0x5c34);
    const float right_v0 = *reinterpret_cast<const float*>(ctx + 0x5c38);
    const float right_dv = *reinterpret_cast<const float*>(ctx + 0x5c3c);
    const float left_u0 = *reinterpret_cast<const float*>(ctx + 0x5c40);
    const float left_du = *reinterpret_cast<const float*>(ctx + 0x5c44);
    const float left_v0 = *reinterpret_cast<const float*>(ctx + 0x5c48);
    const float left_dv = *reinterpret_cast<const float*>(ctx + 0x5c4c);

    vert_count = saved_vert_count;

    for (std::int32_t k = 0; k < subdiv_count; ++k) {
        const std::int32_t src = out_base + k;
        const std::int32_t v0 = vert_count;
        const std::int32_t v1 = v0 + 1;
        const std::int32_t v2 = v0 + 2;

        std::memcpy(pos_out + v0 * 4, right_pos_arr + src * 4, 16);
        std::memcpy(nrm_out + v0 * 3, right_nrm_arr + src * 3, 12);
        uv_out[v0 * 2 + 0] = right_du * right_t_arr[src] + right_u0;
        uv_out[v0 * 2 + 1] = right_dv * right_t_arr[src] + right_v0;

        std::memcpy(pos_out + v1 * 4, left_pos_arr + src * 4, 16);
        std::memcpy(nrm_out + v1 * 3, left_nrm_arr + src * 3, 12);
        uv_out[v1 * 2 + 0] = left_du * left_t_arr[src] + left_u0;
        uv_out[v1 * 2 + 1] = left_dv * left_t_arr[src] + left_v0;

        std::memcpy(pos_out + v2 * 4, mid_pos_arr + k * 4, 16);
        std::memcpy(nrm_out + v2 * 3, mid_nrm_arr + k * 3, 12);
        uv_out[v2 * 2 + 0] = (uv_out[v1 * 2 + 0] - uv_out[v0 * 2 + 0]) * mid_w_arr[k] + uv_out[v0 * 2 + 0];
        uv_out[v2 * 2 + 1] = (uv_out[v1 * 2 + 1] - uv_out[v0 * 2 + 1]) * mid_w_arr[k] + uv_out[v0 * 2 + 1];

        const std::int32_t ic = idx_count;
        const std::int32_t ic_back = ic + 2 * subdiv_count + 5;
        idx_out[ic] = v0;
        idx_out[ic + 1] = v2;
        idx_out[ic_back] = v1;
        idx_out[ic_back + 1] = v2;

        vert_count = v0 + 3;
        idx_count = ic + 2;
    }

    idx_out[idx_count] = vert_count;
    idx_out[idx_count + 1] = saved_vert_count - 2;
    idx_out[idx_count + 2] = saved_vert_count - 2;
    idx_out[idx_count + 3] = saved_vert_count - 1;
    idx_out[idx_count + 4] = saved_vert_count - 1;
    idx_count += 4 + (2 * subdiv_count + 1);
    idx_out[idx_count] = vert_count + 1;
    ++idx_count;
    *reinterpret_cast<std::int32_t*>(ctx + 0x5c5c) = patch_idx + 1;
}
} // namespace nr::graphics
