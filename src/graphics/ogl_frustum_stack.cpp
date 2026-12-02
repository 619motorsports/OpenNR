#include "ogl_frustum_stack.h"
#include <cstdint>

namespace nr::graphics {

// rend_ogl.dll 1004C020..1004C06E.
std::uint32_t __fastcall push_ogl_frustum_frame_1004c020(
    void* manager_ptr,
    void*,
    const void* translation_ptr,
    const void* rotation_ptr) {
    auto* manager = static_cast<std::uint8_t*>(manager_ptr);
    auto& depth = *reinterpret_cast<std::int16_t*>(manager + 0x1868);
    ++depth;

    auto*& current_frame = *reinterpret_cast<void**>(manager + 0x1804);
    void* next_frame = manager + 0x04 + static_cast<std::ptrdiff_t>(depth) * 0xC0;
    transform_ogl_frustum_frame_1004c170(next_frame, nullptr, current_frame, rotation_ptr, translation_ptr);

    current_frame = manager + 0x04 + static_cast<std::ptrdiff_t>(depth) * 0xC0;
    return 0;
}

// rend_ogl.dll 1004C170..1004C2CA.
std::uint32_t __fastcall transform_ogl_frustum_frame_1004c170(
    void* out_frame_ptr,
    void*,
    const void* parent_frame_ptr,
    const void* rotation_ptr,
    const void* translation_ptr) {
    auto* out = static_cast<std::uint8_t*>(out_frame_ptr);
    const auto* parent = static_cast<const std::uint8_t*>(parent_frame_ptr);

    float rotated[3];
    multiply_ogl_matrices3_10057f30(out, parent, rotation_ptr);
    transform_ogl_vector_10058100(rotated, parent, translation_ptr);
    {
        auto* dst_pos = reinterpret_cast<float*>(out + 0x24);
        const auto* src_pos = reinterpret_cast<const float*>(parent + 0x24);
        dst_pos[0] = rotated[0] + src_pos[0];
        dst_pos[1] = rotated[1] + src_pos[1];
        dst_pos[2] = rotated[2] + src_pos[2];
    }

    multiply_ogl_matrices3_10057f30(out + 0x30, parent + 0x30, rotation_ptr);
    transform_ogl_vector_10058100(rotated, parent + 0x30, translation_ptr);
    {
        auto* dst_pos = reinterpret_cast<float*>(out + 0x54);
        const auto* src_pos = reinterpret_cast<const float*>(parent + 0x54);
        dst_pos[0] = rotated[0] + src_pos[0];
        dst_pos[1] = rotated[1] + src_pos[1];
        dst_pos[2] = rotated[2] + src_pos[2];
    }

    const auto* manager = static_cast<const std::uint8_t*>(ogl_frustum_plane_manager_1017a914);
    transform_ogl_frustum_plane_1004c130(out + 0x60, nullptr, manager + 0x1848, out);
    transform_ogl_frustum_plane_1004c130(out + 0x70, nullptr, manager + 0x1858, out);
    transform_ogl_frustum_plane_1004c130(out + 0x80, nullptr, manager + 0x1818, out);
    transform_ogl_frustum_plane_1004c130(out + 0x90, nullptr, manager + 0x1808, out);
    transform_ogl_frustum_plane_1004c130(out + 0xA0, nullptr, manager + 0x1828, out);
    transform_ogl_frustum_plane_1004c130(out + 0xB0, nullptr, manager + 0x1838, out);
    return 0;
}

}
