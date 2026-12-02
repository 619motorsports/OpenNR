#include "ogl_perspective_apply.h"
#include <utility>

namespace nr::graphics {

// rend_ogl.dll 100591C7..100593DF.
void* __cdecl multiply_ogl_perspective_matrices_100591c7(void* out_ptr, const void* lhs_ptr, const void* rhs_ptr) {
    auto* out = static_cast<float*>(out_ptr);
    const auto* lhs = static_cast<const float*>(lhs_ptr);
    const auto* rhs = static_cast<const float*>(rhs_ptr);

    for (int row = 0; row < 4; ++row) {
        const float* a = lhs + row * 4;
        float* d = out + row * 4;
        for (int col = 0; col < 4; ++col) {
            d[col] = ((a[0] * rhs[col] + a[1] * rhs[4 + col]) + a[2] * rhs[8 + col]) + a[3] * rhs[12 + col];
        }
    }
    return out;
}

// rend_ogl.dll 10058B60..10058BC6.
void* __fastcall transfer_ogl_float_matrix_10058b60(void* dst_ptr, void*, const void* src_ptr) {
    auto* dst = static_cast<float*>(dst_ptr);
    const auto* src = static_cast<const float*>(src_ptr);
    for (int i = 0; i < 16; ++i) {
        dst[i] = src[i];
    }
    return dst;
}

// rend_ogl.dll 10058DC0..10058E0A.
void* __fastcall transpose_ogl_float_matrix_10058dc0(void* mat_ptr) {
    auto* m = static_cast<float*>(mat_ptr);
    std::swap(m[1], m[4]);
    std::swap(m[2], m[8]);
    std::swap(m[6], m[9]);
    std::swap(m[3], m[12]);
    std::swap(m[7], m[13]);
    std::swap(m[11], m[14]);
    return m;
}

}
