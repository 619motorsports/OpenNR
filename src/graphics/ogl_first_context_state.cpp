#include "../platform/msvc_alias.h"
#include "ogl_first_context.h"
#include <GL/glu.h>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

namespace nr::graphics {

// rend_ogl.dll 100594F0, 6 bytes. Actual GLU import entry.
void __stdcall ortho_ogl_100594f0(double left, double right, double bottom, double top) {
    [[clang::musttail]] return gluOrtho2D(left, right, bottom, top);
}
// rend_ogl.dll 100133B0, 553 bytes.
void __fastcall initialize_ogl_draw_state_100133b0(OglRendererStorage* renderer) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    using Drawable = void* (__fastcall*)(void*);
    const auto current_renderer = ogl_renderer_interface_10079e64;
    const auto table = ogl_frame_field<void*>(current_renderer, 0);
    const auto get_drawable = ogl_frame_field<Drawable>(table, 0x210);
    const auto drawable = get_drawable(current_renderer);
    const auto window = ogl_frame_field<HWND>(drawable, 8);
    GetClientRect(window, reinterpret_cast<RECT*>(reinterpret_cast<std::uintptr_t>(drawable) + 0x14));
    const auto initial_left = ogl_frame_field<std::uint32_t>(drawable, 0x14);
    if (initial_left == ogl_frame_field<std::uint32_t>(drawable, 0x1C))
        ogl_frame_field<std::uint32_t>(drawable, 0x1C) = initial_left + 1u;
    const auto initial_top = ogl_frame_field<std::uint32_t>(drawable, 0x18);
    if (initial_top == ogl_frame_field<std::uint32_t>(drawable, 0x20))
        ogl_frame_field<std::uint32_t>(drawable, 0x20) = initial_top + 1u;
    const auto left = ogl_frame_field<std::uint32_t>(drawable, 0x14);
    const auto right = ogl_frame_field<std::uint32_t>(drawable, 0x1C);
    const auto bottom = ogl_frame_field<std::uint32_t>(drawable, 0x20);
    const auto top = ogl_frame_field<std::uint32_t>(drawable, 0x18);
    auto width = static_cast<std::int32_t>(right - left);
    const auto height = static_cast<std::int32_t>(bottom - top);
    const auto aspect = static_cast<long double>(width) / height;
    if (aspect >= ogl_initial_math_10065e30) {
        const auto scaled = static_cast<std::int32_t>(static_cast<std::uint32_t>(height) * 4u);
        const auto third = scaled / 3;
        const auto difference = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(third));
        const auto half = difference / 2;
        width = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(half) * 2u);
    }
    const auto adjusted_right = static_cast<std::int32_t>(left + static_cast<std::uint32_t>(width));
    ortho_ogl_100594f0(static_cast<double>(static_cast<std::int32_t>(left)),
        static_cast<double>(adjusted_right), static_cast<double>(static_cast<std::int32_t>(bottom)),
        static_cast<double>(static_cast<std::int32_t>(top)));
    using Reset = void (__fastcall*)(OglRendererStorage*);
    const auto renderer_table = ogl_frame_field<void*>(renderer, 0);
    const auto reset = ogl_frame_field<Reset>(renderer_table, 0x180);
    reset(renderer);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_GEN_S);
    glDisable(GL_TEXTURE_GEN_T);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_ALPHA_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    const std::uint32_t alpha_bits = 0x3B810204;
    glAlphaFunc(GL_GEQUAL, ogl_module_field<float>(&alpha_bits, 0));
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glShadeModel(GL_SMOOTH);
    glPolygonMode(GL_FRONT, GL_FILL);
    const auto scissor_height = ogl_frame_field<std::uint32_t>(renderer, 0xA2);
    const auto scissor_width = ogl_frame_field<std::int32_t>(renderer, 0x9E);
    const auto scissor_bottom = ogl_frame_field<std::uint32_t>(drawable, 0x20);
    const auto scissor_top = ogl_frame_field<std::uint32_t>(renderer, 0x9A);
    const auto scissor_left = ogl_frame_field<std::int32_t>(renderer, 0x96);
    glScissor(scissor_left, static_cast<std::int32_t>(scissor_bottom - scissor_top - scissor_height),
        scissor_width, static_cast<std::int32_t>(scissor_height));
    glEnable(GL_SCISSOR_TEST);
    glEnable(GL_DITHER);
    glEnable(GL_TEXTURE_2D);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, 8448.0f);
    glDisable(GL_FOG);
    const auto viewport_height = ogl_frame_field<std::uint32_t>(renderer, 0x8A);
    const auto viewport_width = ogl_frame_field<std::int32_t>(renderer, 0x86);
    const auto viewport_bottom = ogl_frame_field<std::uint32_t>(drawable, 0x20);
    const auto viewport_top = ogl_frame_field<std::uint32_t>(renderer, 0x82);
    const auto viewport_left = ogl_frame_field<std::int32_t>(renderer, 0x7E);
    glViewport(viewport_left, static_cast<std::int32_t>(viewport_bottom - viewport_top - viewport_height),
        viewport_width, static_cast<std::int32_t>(viewport_height));
}
}
