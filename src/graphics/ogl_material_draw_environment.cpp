#include "../platform/msvc_alias.h"
#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
#include <cstring>
#include <intrin.h>
namespace nr::graphics {
namespace {
using GetCameraPositionFn = const float* (__thiscall*)(void*);

template<class To, class From>
inline To bit_copy(const From& src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst{};
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}

inline void project_reflection_uv(
    const float* position,
    const float* normal,
    const float* camera_pos,
    const void* view_matrix,
    float* out_uv) {
    const float dx = position[0] - camera_pos[0];
    const float dy = position[1] - camera_pos[1];
    const float dz = position[2] - camera_pos[2];

    const float dist_sq = dz * dz + dy * dy + dx * dx +
        *reinterpret_cast<const float*>(ogl_material_draw_view_1006667c);
    const float half_dist_sq = dist_sq * ogl_region_offset_scale_10065558;
    const std::uint32_t guess_bits = (0xbe7ffffdu - bit_copy<std::uint32_t>(dist_sq)) >> 1;
    float inv_len = bit_copy<float>(guess_bits);
    inv_len = (ogl_timing_low_scale_10065818 - inv_len * inv_len * half_dist_sq) * inv_len;
    inv_len = (ogl_timing_low_scale_10065818 - inv_len * inv_len * half_dist_sq) * inv_len;

    const float vx = dx * inv_len;
    const float vy = dy * inv_len;
    const float vz = dz * inv_len;

    const float dot_scale = (vx * normal[0] + vz * normal[2] + vy * normal[1]) *
        *reinterpret_cast<const float*>(ogl_material_draw_view_10066678);
    const float reflected[3] = {
        dot_scale * normal[0] + vx,
        dot_scale * normal[1] + vy,
        dot_scale * normal[2] + vz,
    };

    float transformed[3];
    transform_ogl_vector_10058100(transformed, view_matrix, reflected);

    const float inv_denom = ogl_upload_one_100653d0 /
        (transformed[2] + *reinterpret_cast<const float*>(ogl_material_draw_view_100670fc));
    const float bias = (transformed[2] + ogl_upload_one_100653d0) * ogl_region_offset_scale_10065558;
    const float span = bit_copy<float>(ogl_noise_span_10065e38);
    out_uv[0] = (transformed[0] * span + bias) * inv_denom;
    out_uv[1] = (transformed[1] * span + bias) * inv_denom;
}
} // namespace

// 10045E40..10045FD5. Compute spherical reflection UVs for contiguous 4-float vertices.
void __cdecl build_ogl_material_reflection_uv_10045e40(
    void* vertices_ptr, void* normals_ptr, void* uvs_ptr, std::uint32_t count) {
    void* const camera = *reinterpret_cast<void* const*>(ogl_material_draw_view_1017a90c);
    void* const* const vtable = *reinterpret_cast<void* const* const*>(camera);
    const float* const cam_src = reinterpret_cast<GetCameraPositionFn>(vtable[0x18 / 4])(camera);
    const float camera_pos[3] = {cam_src[0], cam_src[1], cam_src[2]};

    const auto* const renderer = *reinterpret_cast<const std::uint8_t* const*>(ogl_renderer_interface_10079e64);
    const void* const view_matrix = renderer + 0x24;
    if (count == 0) {
        return;
    }

    const auto* vertex = static_cast<const float*>(vertices_ptr);
    const auto* normal = static_cast<const float*>(normals_ptr);
    auto* uv = static_cast<float*>(uvs_ptr);
    for (std::uint32_t i = 0; i < count; ++i) {
        project_reflection_uv(vertex, normal, camera_pos, view_matrix, uv);
        vertex += 4;
        normal += 3;
        uv += 2;
    }
}

// 10045FE0..1004617D. Compute spherical reflection UVs for pointer-indexed vertices.
void __cdecl build_ogl_material_indexed_reflection_uv_10045fe0(
    void* vertex_ptrs_ptr, void* normals_ptr, void* uvs_ptr, std::uint32_t count) {
    void* const camera = *reinterpret_cast<void* const*>(ogl_material_draw_view_1017a90c);
    void* const* const vtable = *reinterpret_cast<void* const* const*>(camera);
    const float* const cam_src = reinterpret_cast<GetCameraPositionFn>(vtable[0x18 / 4])(camera);
    const float camera_pos[3] = {cam_src[0], cam_src[1], cam_src[2]};

    const auto* const renderer = *reinterpret_cast<const std::uint8_t* const*>(ogl_renderer_interface_10079e64);
    const void* const view_matrix = renderer + 0x24;
    if (count == 0) {
        return;
    }

    const auto* const* vertex_ptrs = static_cast<const float* const*>(vertex_ptrs_ptr);
    const auto* normal = static_cast<const float*>(normals_ptr);
    auto* uv = static_cast<float*>(uvs_ptr);
    for (std::uint32_t i = 0; i < count; ++i) {
        project_reflection_uv(vertex_ptrs[i], normal, camera_pos, view_matrix, uv);
        normal += 3;
        uv += 2;
    }
}
// rend_ogl.dll 1004A470..1004A79D. Keep cached APIs and late pointer homes.
__declspec(noinline) void __cdecl begin_ogl_material_multitexture_1004a470(void*, void*, void*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) <= 1) return;
    auto volatile enable = glEnable;
    enable(0x8037);
    const float units = ogl_frame_field<float>(ogl_material_draw_view_1007241c, 0);
    const float factor = ogl_frame_field<float>(ogl_material_draw_view_10072418, 0);
    glPolygonOffset(factor, units);
    const Word mode = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f);
    if (mode != 4 && mode != 5 && mode != 6) return;
    disable_ogl_lighting_1004c7d0();
    if (mode == 6) {
        const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
        if (count > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
        enable(0x0de1);
    } else {
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
                select(first);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
    }
    auto volatile enable_client = glEnableClientState;
    if (mode == 6) enable_client(0x8074);
    enable_client(0x8076);
    auto volatile disable_client = glDisableClientState;
    disable_client(0x8075);
    const Word vertices = homes[0];
    auto volatile vertex = glVertexPointer;
    vertex(4, GL_FLOAT, 16, reinterpret_cast<void*>(vertices));
    enable_client(0x8078);
    const Word first_coordinates = homes[1];
    glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<void*>(first_coordinates));
    const Word first_colors = homes[3];
    glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<void*>(first_colors));
    if (mode == 6) {
        const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x43);
        if (count > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x43);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
            }
        }
    } else {
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 1;
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                select(first + 1u);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27) + 1u);
            }
        }
    }
    glEnable(0x0de1);
    enable_client(0x8074);
    enable_client(0x8076);
    disable_client(0x8075);
    vertex(4, GL_FLOAT, 16, reinterpret_cast<void*>(vertices));
    enable_client(0x8078);
    const Word second_coordinates = homes[2];
    glTexCoordPointer(2, GL_FLOAT, 8, reinterpret_cast<void*>(second_coordinates));
    const Word second_colors = homes[3];
    glColorPointer(4, GL_FLOAT, 16, reinterpret_cast<void*>(second_colors));
    if (mode != 6 && ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
        if (select) {
            const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
            select(first);
        }
    }
}
// rend_ogl.dll 1004A7A0..1004A98C. Keep cached APIs and the late original home.
__declspec(noinline) void __cdecl end_ogl_material_multitexture_1004a7a0(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    if (units <= 1) return;
    const Word mode = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f);
    auto volatile disable = glDisable;
    if (mode == 6) {
        Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                select(first + last);
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
            }
        }
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
            if (select) select(last + ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
        }
        auto volatile environment = glTexEnvf;
        environment(0x2300, 0x2200, 8448.0f);
        environment(0x2300, 0x8571, 8448.0f);
        auto volatile disable_client = glDisableClientState;
        disable_client(0x8074);
        disable_client(0x8078);
        disable_client(0x8076);
        disable(0x0de1);
        glBindTexture(0x0de1, 0);
        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    } else if (mode == 4 || mode == 5) {
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
                select(first);
                units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
            }
        }
        if (units > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
            if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
        }
        disable(0x86de);
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            if (select) {
                const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 1;
                select(first + 1u);
            }
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
                if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27) + 1u);
            }
        }
        auto volatile disable_client = glDisableClientState;
        disable_client(0x8078);
        disable_client(0x8076);
        disable(0x0de1);
        glBindTexture(0x0de1, 0);
        units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    }
    if (units > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
        if (select) {
            const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
            select(first);
            units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        }
    }
    if (units > 1) {
        const auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
        if (select) select(ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27));
    }
    disable(0x8037);
    glPolygonOffset(0.0f, 0.0f);
    reset_ogl_material_arrays_1004a3f0();
    const Word pass = *home;
    ogl_frame_field<Word>(ogl_material_draw_view_10071aa0, 0) = pass;
    ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 8) = 0;
    glColor3f(1.0f, 1.0f, 1.0f);
}
}
