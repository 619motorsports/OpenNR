#include "ogl_depth_atlas.h"
#include <cmath>
#include <cstring>

namespace nr::graphics {
// rend_ogl.dll 10058070, 143 bytes. Only exact input/output identity uses temporary storage.
__declspec(noinline) void __cdecl multiply_ogl_atlas_matrix_10058070(void* output, const void* left, const void* right) {
    float scratch[9];
    auto* destination = (output == left || output == right) ? scratch : static_cast<float*>(output);
    const auto* a = static_cast<const float*>(left);
    const auto* b = static_cast<const float*>(right);
    for (int k = 0; k < 3; ++k) {
        const double a0 = a[k];
        const double a1 = a[k + 3];
        const double a2 = a[k + 6];
        destination[k * 3 + 0] = static_cast<float>((a1 * b[3] + a0 * b[0]) + a2 * b[6]);
        destination[k * 3 + 1] = static_cast<float>((a0 * b[1] + a2 * b[7]) + a1 * b[4]);
        destination[k * 3 + 2] = static_cast<float>((a0 * b[2] + a2 * b[8]) + a1 * b[5]);
    }
    if (destination != output) {
        auto* out = static_cast<volatile float*>(output);
        for (std::size_t i = 0; i != 9; ++i) out[i] = scratch[i];
    }
}

// rend_ogl.dll 1004B530, 47 bytes.
std::uint32_t __fastcall read_ogl_atlas_origin_1004b530(void* manager, void*, void* output) {
    auto* frame = ogl_frame_field<void*>(manager, 0x1804);
    auto* out = static_cast<float*>(output);
    out[0] = -ogl_frame_field<float>(frame, 0x24);
    out[1] = -ogl_frame_field<float>(frame, 0x28);
    out[2] = -ogl_frame_field<float>(frame, 0x2C);
    return transform_ogl_transposed_vector_100581a0(output, frame, output);
}

// rend_ogl.dll 1004B580, 67 bytes.
std::uint32_t __fastcall transform_ogl_atlas_point_1004b580(void* manager, void*, void* output, const void* input) {
    auto* matrix = static_cast<std::uint8_t*>(ogl_frame_field<void*>(manager, 0x1804)) + 0x30;
    const auto* in = static_cast<const float*>(input);
    const float difference[3] = {
        in[0] - ogl_frame_field<float>(matrix, 0x24),
        in[1] - ogl_frame_field<float>(matrix, 0x28),
        in[2] - ogl_frame_field<float>(matrix, 0x2C),
    };
    return transform_ogl_transposed_vector_100581a0(output, matrix, difference);
}

// rend_ogl.dll 1004B5D0, 31 bytes.
void __fastcall transform_ogl_atlas_matrix_1004b5d0(void* manager, void*, void* output, const void* input) {
    auto* matrix = static_cast<std::uint8_t*>(ogl_frame_field<void*>(manager, 0x1804)) + 0x30;
    multiply_ogl_atlas_matrix_10058070(output, matrix, input);
}

// rend_ogl.dll 1004CC50, 214 bytes.
__declspec(noinline) void __cdecl build_ogl_atlas_basis_1004cc50(void* object, const void* direction) {
    const auto* dir = static_cast<const float*>(direction);
    const float dx = dir[0];
    const float dy = dir[1];
    const float dz = dir[2];
    ogl_frame_field<float>(object, 0x34) = dx;
    ogl_frame_field<float>(object, 0x40) = dy;
    ogl_frame_field<float>(object, 0x4c) = dz;

    const double len2d = std::sqrt(static_cast<double>(dy) * dy + static_cast<double>(dx) * dx);
    double min_len = 0.0;
    std::memcpy(&min_len, ogl_depth_atlas_view_10066058, sizeof(min_len));
    float ux = 0.0f;
    float uy = 1.0f;
    if (!(len2d < min_len)) {
        const double inv = static_cast<double>(ogl_upload_one_100653d0) / len2d;
        ux = static_cast<float>(-(inv * dy));
        uy = static_cast<float>(inv * dx);
    }
    ogl_frame_field<float>(object, 0x38) = ux;
    ogl_frame_field<float>(object, 0x44) = uy;
    ogl_frame_field<float>(object, 0x50) = 0.0f;

    ogl_frame_field<float>(object, 0x3c) = static_cast<float>(static_cast<double>(dy) * ogl_image_zero_10065820 - static_cast<double>(uy) * dz);
    ogl_frame_field<float>(object, 0x48) = static_cast<float>(static_cast<double>(ux) * dz - static_cast<double>(dx) * ogl_image_zero_10065820);
    ogl_frame_field<float>(object, 0x54) = static_cast<float>(static_cast<double>(uy) * dx - static_cast<double>(ux) * dy);
}
}
