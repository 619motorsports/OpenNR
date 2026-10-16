#include "ogl_named_resource_draw.h"

namespace nr::graphics {
namespace {

void prepare_compact_draw(void* region, void* index, void* x, void* y, void* scale_x, void* scale_y) {
    __asm {
        mov esi, region
        mov eax, scale_x
        fld dword ptr [eax]
        fmul dword ptr [esi + 16]
        mov edx, x
        fsubr dword ptr [edx]
        fstp dword ptr [edx]
        mov eax, scale_y
        fld dword ptr [eax]
        fmul dword ptr [esi + 20]
        mov edx, y
        fsubr dword ptr [edx]
        fstp dword ptr [edx]
        mov eax, scale_x
        fld dword ptr [eax]
        fmul dword ptr [esi + 24]
        mov edx, index
        fstp dword ptr [edx]
        mov eax, scale_y
        fld dword ptr [eax]
        fmul dword ptr [esi + 28]
        mov edx, scale_x
        fstp dword ptr [edx]
    }
}

void add_compact_coordinate(void* output, const void* first, const void* second) {
    __asm {
        mov eax, first
        fld dword ptr [eax]
        mov eax, second
        fadd dword ptr [eax]
        mov eax, output
        fstp dword ptr [eax]
    }
}

}

// rend_ogl.dll 10030570, 257 bytes. Five interface words are unused, but the native method pops all eleven words.
void __fastcall draw_ogl_compact_resource_10030570(void* object, void*, std::uint32_t index,
    float x, float y, std::uint32_t color, float scale_x, float scale_y,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto captured_index = *reinterpret_cast<volatile std::uint32_t*>(&index);
    const auto captured_color = *reinterpret_cast<volatile std::uint32_t*>(&color);
    auto* regions = ogl_frame_field<void*>(object, 0x111);
    auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + (captured_index << 5));
    prepare_compact_draw(region, &index, &x, &y, &scale_x, &scale_y);
    glColor4ub(static_cast<GLubyte>(captured_color >> 16), static_cast<GLubyte>(captured_color >> 8),
        static_cast<GLubyte>(captured_color), static_cast<GLubyte>(captured_color >> 24));
    auto* textures = ogl_frame_field<void*>(object, 0x115);
    const auto texture = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(textures) + captured_index * 4u), 0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBegin(GL_POLYGON);
    const auto first_v = ogl_frame_field<float>(region, 12);
    const auto first_u = ogl_frame_field<float>(region, 0);
    const auto texcoord = &glTexCoord2f;
    texcoord(first_u, first_v);
    add_compact_coordinate(&scale_x, &scale_x, &y);
    const auto first_x = *reinterpret_cast<volatile float*>(&x);
    const auto vertex = &glVertex2f;
    const auto bottom = *reinterpret_cast<volatile float*>(&scale_x);
    vertex(first_x, bottom);
    const auto second_v = ogl_frame_field<float>(region, 12);
    const auto second_u = ogl_frame_field<float>(region, 4);
    texcoord(second_u, second_v);
    add_compact_coordinate(&scale_x, &index, &x);
    const auto right = *reinterpret_cast<volatile float*>(&scale_x);
    vertex(right, bottom);
    const auto third_v = ogl_frame_field<float>(region, 8);
    const auto third_u = ogl_frame_field<float>(region, 4);
    texcoord(third_u, third_v);
    vertex(right, *reinterpret_cast<volatile float*>(&y));
    const auto fourth_v = ogl_frame_field<float>(region, 8);
    const auto fourth_u = ogl_frame_field<float>(region, 0);
    texcoord(fourth_u, fourth_v);
    const auto last_y = *reinterpret_cast<volatile float*>(&y);
    const auto last_x = *reinterpret_cast<volatile float*>(&x);
    vertex(last_x, last_y);
    glEnd();
}

}
