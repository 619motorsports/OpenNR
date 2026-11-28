#include "ogl_depth_atlas.h"

namespace nr::graphics {
namespace {
// Read the count, indices, and child after OpenGL calls.
template<GLenum Mode>
__forceinline void draw_triangle_elements(void* object) {
    glBegin(Mode);
    std::uint32_t index = 0;
    if (ogl_frame_field<std::int32_t>(object, 0x30) > 0) {
        auto volatile element = &glArrayElement;
        do {
            auto* indices = ogl_frame_field<const volatile std::int32_t*>(object, 0x34);
            element(indices[index]);
            const auto count = ogl_frame_field<std::int32_t>(object, 0x30);
            ++index;
            if (static_cast<std::int32_t>(index) >= count) break;
        } while (true);
    }
    glEnd();
    auto* child = ogl_frame_field<void*>(object, 0x2C);
    if (!child) return;
    auto* table = ogl_frame_field<const std::uint8_t*>(child, 0);
    const auto draw = *reinterpret_cast<void (__thiscall* const volatile*)(void*)>(table + 0x44);
    draw(child);
}
}

// 1002D230, 1002D390, and 1002D4F0.
void __fastcall draw_ogl_triangle_strip_1002d230(void* object) {
    draw_triangle_elements<GL_TRIANGLE_STRIP>(object);
}

void __fastcall draw_ogl_triangle_fan_1002d390(void* object) {
    draw_triangle_elements<GL_TRIANGLE_FAN>(object);
}

void __fastcall draw_ogl_triangle_list_1002d4f0(void* object) {
    draw_triangle_elements<GL_TRIANGLES>(object);
}

// rend_ogl.dll 1004AC20, 127 bytes.
std::uint8_t __fastcall draw_ogl_atlas_strip_1004ac20(void* object) {
    if (!test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, static_cast<std::uint8_t*>(object) + 0xC)) return 0;
    auto* texture = ogl_frame_field<void*>(object, 0x28);
    const auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[index]);
    glVertexPointer(3, GL_FLOAT, 12, ogl_frame_field<void*>(object, 0x30));
    glNormalPointer(GL_FLOAT, 12, ogl_frame_field<void*>(object, 0x34));
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_frame_field<void*>(object, 0x2C));
    glDrawArrays(GL_TRIANGLE_STRIP, 0, ogl_frame_field<GLsizei>(object, 0x38));
    return 1;
}
// rend_ogl.dll 100510F0, 151 bytes. Reload list links after each strip submission.
std::uint8_t __fastcall draw_ogl_atlas_strip_list_100510f0(void* resource) {
    auto* renderer = ogl_renderer_interface_10079e64;
    auto* table = ogl_frame_field<const std::uint8_t*>(renderer, 0);
    const auto reset = *reinterpret_cast<void (__thiscall* const volatile*)(void*)>(table + 0x180);
    reset(renderer);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    auto volatile enable = &glEnable;
    enable(GL_BLEND);
    enable(GL_TEXTURE_2D);
    enable(GL_ALPHA_TEST);
    glDisableClientState(0x8076);
    auto volatile enable_client = &glEnableClientState;
    enable_client(0x8074);
    enable_client(0x8075);
    enable_client(0x8078);
    auto* node = ogl_frame_field<void*>(resource, 0x2BF9A);
    auto* sentinel = static_cast<std::uint8_t*>(resource) + 0x2BF96;
    std::uint8_t result = 0;
    while (node != sentinel) {
        result |= draw_ogl_atlas_strip_1004ac20(ogl_frame_field<void*>(node, 8));
        node = ogl_frame_field<void*>(node, 4);
    }
    return result;
}
}
