#include "ogl_frustum_planes.h"

namespace nr::graphics {

// rend_ogl.dll 1004C090..1004C12E.
std::uint32_t __fastcall create_ogl_frustum_plane_1004c090(
    void* out_plane_ptr,
    void*,
    const void* p0_ptr,
    const void* p1_ptr,
    const void* p2_ptr) {
    auto* plane = static_cast<float*>(out_plane_ptr);
    const auto* p0 = static_cast<const float*>(p0_ptr);
    const auto* p1 = static_cast<const float*>(p1_ptr);
    const auto* p2 = static_cast<const float*>(p2_ptr);

    const float ux = p2[0] - p1[0];
    const float uy = p2[1] - p1[1];
    const float uz = p2[2] - p1[2];

    const float vx = p0[0] - p1[0];
    const float vy = p0[1] - p1[1];
    const float vz = p0[2] - p1[2];

    plane[2] = vy * ux - vx * uy;
    plane[0] = vz * uy - vy * uz;
    plane[1] = uz * vx - vz * ux;

    normalize_ogl_vector_10057e50(plane);
    plane[3] = -((p0[0] * plane[0] + p0[1] * plane[1]) + p0[2] * plane[2]);
    return 0;
}

// rend_ogl.dll 1004C130..1004C168.
std::uint32_t __fastcall transform_ogl_frustum_plane_1004c130(
    void* out_plane_ptr,
    void*,
    const void* src_plane_ptr,
    const void* frame_ptr) {
    auto* out = static_cast<float*>(out_plane_ptr);
    const auto* src = static_cast<const float*>(src_plane_ptr);
    const auto* frame = static_cast<const float*>(frame_ptr);

    transform_ogl_transposed_vector_100581a0(out, frame, src);
    out[3] = ((frame[11] * src[2] + frame[10] * src[1]) + frame[9] * src[0]) + src[3];
    return 0;
}

// rend_ogl.dll 10057EC0..10057F2F.
void* __cdecl transpose_ogl_matrix3_10057ec0(void* dst_ptr, const void* src_ptr) {
    auto* dst = static_cast<float*>(dst_ptr);
    const auto* src = static_cast<const float*>(src_ptr);

    if (dst != src) {
        dst[0] = src[0];
        dst[1] = src[3];
        dst[2] = src[6];
        dst[3] = src[1];
        dst[4] = src[4];
        dst[5] = src[7];
        dst[6] = src[2];
        dst[7] = src[5];
        dst[8] = src[8];
        return dst;
    }

    const float m01 = dst[1];
    const float m02 = dst[2];
    const float m12 = dst[5];
    dst[1] = dst[3];
    dst[2] = dst[6];
    dst[3] = m01;
    dst[5] = dst[7];
    dst[6] = m02;
    dst[7] = m12;
    return dst;
}

// rend_ogl.dll 100581A0..10058218.
std::uint32_t __cdecl transform_ogl_transposed_vector_100581a0(
    void* out_ptr,
    const void* matrix_ptr,
    const void* vec_ptr) {
    auto* out = static_cast<float*>(out_ptr);
    const auto* m = static_cast<const float*>(matrix_ptr);
    const auto* v = static_cast<const float*>(vec_ptr);

    float temp[3];
    float* dst = (out == v) ? temp : out;

    dst[0] = (m[6] * v[2] + m[3] * v[1]) + m[0] * v[0];
    dst[1] = (m[1] * v[0] + m[7] * v[2]) + m[4] * v[1];
    dst[2] = (m[2] * v[0] + m[8] * v[2]) + m[5] * v[1];

    if (dst != out) {
        out[0] = dst[0];
        out[1] = dst[1];
        out[2] = dst[2];
    }
    return 0;
}

}
