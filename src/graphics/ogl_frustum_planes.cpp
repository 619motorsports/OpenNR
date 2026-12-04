#include "ogl_frustum_planes.h"
#include <cstdint>

namespace nr::graphics {

const float ogl_frustum_minimum_near_10065568 = 0x1.47ae14p-7f;

// rend_ogl.dll 10004920..100049E0.
std::uint32_t __fastcall publish_ogl_frustum_planes_10004920(void* ctx_ptr) {
    auto* ctx = static_cast<std::uint8_t*>(ctx_ptr);
    const float raw_near = *reinterpret_cast<const float*>(ctx + 0xBE);
    const float clamped_near = (raw_near > ogl_frustum_minimum_near_10065568)
        ? ogl_frustum_minimum_near_10065568
        : raw_near;

    const float inv_near = ogl_upload_one_100653d0 / raw_near;
    const float left = (inv_near * *reinterpret_cast<const float*>(ctx + 0xC6)) * clamped_near;
    const float right = (inv_near * *reinterpret_cast<const float*>(ctx + 0xCA)) * clamped_near;

    float bounds[6];
    bounds[0] = clamped_near;
    bounds[1] = *reinterpret_cast<const float*>(ctx + 0xC2);
    bounds[4] = (inv_near * *reinterpret_cast<const float*>(ctx + 0xCE)) * clamped_near;
    bounds[5] = (inv_near * *reinterpret_cast<const float*>(ctx + 0xD2)) * clamped_near;

    if (ctx[0x1C] != 0) {
        bounds[2] = -right;
        bounds[3] = -left;
    } else {
        bounds[2] = left;
        bounds[3] = right;
    }

    return initialize_ogl_frustum_planes_1004bd80(
        ogl_frustum_plane_manager_1017a914,
        nullptr,
        ctx + 0x1D,
        ctx + 0x2D,
        bounds,
        1);
}

// rend_ogl.dll 1004BD80..1004C01A.
std::uint32_t __fastcall initialize_ogl_frustum_planes_1004bd80(
    void* manager_ptr,
    void*,
    const void* origin_ptr,
    const void* rotation_ptr,
    const void* bounds_ptr,
    std::uint32_t is_perspective) {
    auto* manager = static_cast<std::uint8_t*>(manager_ptr);
    const auto* origin = static_cast<const float*>(origin_ptr);
    const auto* bounds = static_cast<const float*>(bounds_ptr);

    const float scale = (static_cast<std::uint8_t>(is_perspective) != 0)
        ? (bounds[1] / bounds[0])
        : ogl_upload_one_100653d0;

    const float near_d = bounds[0];
    const float far_d = bounds[1];
    const float neg_left = -bounds[2];
    const float neg_right = -bounds[3];
    const float neg_bottom = -bounds[4];
    const float neg_top = -bounds[5];

    const float neg_far_left = -(scale * bounds[2]);
    const float neg_far_right = -(scale * bounds[3]);
    const float neg_far_bottom = -(scale * bounds[4]);
    const float neg_far_top = -(scale * bounds[5]);

    const float c0[3] = {near_d, neg_right, neg_bottom};
    const float c1[3] = {near_d, neg_right, neg_top};
    const float c2[3] = {far_d, neg_far_right, neg_far_top};
    const float c3[3] = {far_d, neg_far_left, neg_far_bottom};
    const float c4[3] = {far_d, neg_far_left, neg_far_top};
    const float c5[3] = {near_d, neg_left, neg_bottom};
    const float c6[3] = {far_d, neg_far_right, neg_far_bottom};

    void* plane_1808 = manager + 0x1808;
    void* plane_1818 = manager + 0x1818;
    void* plane_1828 = manager + 0x1828;
    void* plane_1838 = manager + 0x1838;
    void* plane_1848 = manager + 0x1848;
    void* plane_1858 = manager + 0x1858;

    create_ogl_frustum_plane_1004c090(plane_1808, nullptr, c0, c1, c2);
    create_ogl_frustum_plane_1004c090(plane_1818, nullptr, c5, c3, c4);
    create_ogl_frustum_plane_1004c090(plane_1828, nullptr, c0, c6, c3);
    create_ogl_frustum_plane_1004c090(plane_1838, nullptr, c4, c2, c1);
    create_ogl_frustum_plane_1004c090(plane_1848, nullptr, c1, c0, c5);
    create_ogl_frustum_plane_1004c090(plane_1858, nullptr, c3, c6, c2);

    auto* frame0 = manager + 0x04;
    *reinterpret_cast<std::uint16_t*>(manager + 0x1868) = 0;
    transpose_ogl_matrix3_10057ec0(frame0, rotation_ptr);

    const float neg_origin[3] = {-origin[0], -origin[1], -origin[2]};
    transform_ogl_vector_10058100(frame0 + 0x24, frame0, neg_origin);

    *reinterpret_cast<void**>(manager + 0x1804) = frame0;
    auto* local_rot = reinterpret_cast<float*>(frame0 + 0x30);
    local_rot[0] = 1.0f;
    local_rot[1] = 0.0f;
    local_rot[2] = 0.0f;
    local_rot[3] = 0.0f;
    local_rot[4] = 1.0f;
    local_rot[5] = 0.0f;
    local_rot[6] = 0.0f;
    local_rot[7] = 0.0f;
    local_rot[8] = 1.0f;
    auto* local_pos = reinterpret_cast<float*>(frame0 + 0x54);
    local_pos[0] = 0.0f;
    local_pos[1] = 0.0f;
    local_pos[2] = 0.0f;

    transform_ogl_frustum_plane_1004c130(frame0 + 0x60, nullptr, plane_1848, frame0);
    transform_ogl_frustum_plane_1004c130(frame0 + 0x70, nullptr, plane_1858, frame0);
    transform_ogl_frustum_plane_1004c130(frame0 + 0x80, nullptr, plane_1818, frame0);
    transform_ogl_frustum_plane_1004c130(frame0 + 0x90, nullptr, plane_1808, frame0);
    transform_ogl_frustum_plane_1004c130(frame0 + 0xA0, nullptr, plane_1828, frame0);
    transform_ogl_frustum_plane_1004c130(frame0 + 0xB0, nullptr, plane_1838, frame0);
    return 0;
}

}
