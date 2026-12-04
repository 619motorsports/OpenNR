#include "ogl_frustum_stack.h"
#include <cstring>

namespace nr::graphics {

// rend_ogl.dll 10057F30..10057FC4.
std::uint32_t __cdecl multiply_ogl_matrices3_10057f30(void* out_ptr, const void* lhs_ptr, const void* rhs_ptr) {
    auto* out = static_cast<float*>(out_ptr);
    const auto* lhs = static_cast<const float*>(lhs_ptr);
    const auto* rhs = static_cast<const float*>(rhs_ptr);

    float temp[9];
    float* dst = (out == lhs || out == rhs) ? temp : out;

    for (int row = 0; row < 3; ++row) {
        const float* a = lhs + row * 3;
        float* d = dst + row * 3;
        d[0] = (a[2] * rhs[6] + a[1] * rhs[3]) + a[0] * rhs[0];
        d[1] = (a[2] * rhs[7] + a[1] * rhs[4]) + a[0] * rhs[1];
        d[2] = (a[2] * rhs[8] + a[1] * rhs[5]) + a[0] * rhs[2];
    }

    if (dst != out) {
        std::memcpy(out, dst, sizeof(temp));
    }
    return 0;
}

}
