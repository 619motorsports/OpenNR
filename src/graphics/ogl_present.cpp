#include "ogl_frame_timing.h"
#include "ogl_configuration_construct.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_convert.h"
#include "ogl_crt_format.h"
#include "ogl_immediate.h"
#include "ogl_smaa_postfx.h"
#include <GL/gl.h>
#include <cstring>

#pragma optimize("", off)
namespace nr::graphics {
namespace {
void overlay(void* table, const char* text, std::int32_t y) {
    std::uint8_t color_bytes[4]{};
    construct_ogl_upload_color_100039d0(color_bytes, nullptr, 255, 0, 0, 255);
    std::uint32_t color_word = 0;
    std::memcpy(&color_word, color_bytes, sizeof(color_word));
    using DrawOverlayText = void (__thiscall*)(void*, std::int32_t, std::int32_t, const char*, std::uint32_t, std::uint32_t);
    ogl_frame_field<DrawOverlayText>(table, 0x8C)(ogl_renderer_interface_10079e64, 5, y, text, color_word, 0);
}
}

// rend_ogl.dll 10012A30..10012BB6. SwapBuffers precedes fresh public flag and color reads.
void __fastcall present_ogl_frame_10012a30(void* object, void*,
    std::uint32_t volatile mask_home, const std::uint8_t* volatile color_home) {
    void* volatile owner = object;
    char text[32];
    update_ogl_frame_timing_1001cce0(ogl_frame_timing_10079f40);
    if (ogl_frame_field<void*>(owner, 0xAA) != nullptr) {
        if (ogl_frame_field<std::uint8_t>(ogl_configuration_10079ed0, 0x3D) != 0) {
            double value = static_cast<double>(ogl_frame_field<float>(ogl_frame_timing_10079f40, 0));
            format_ogl_effect_name_10059e2e(text, ogl_present_text_10070db4, value);
            auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            auto* table = ogl_frame_field<void*>(current, 0);
            overlay(table, text, 5);
            current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            value = static_cast<double>(ogl_frame_field<float>(current, 0x6B));
            format_ogl_effect_name_10059e2e(text, ogl_present_text_10070dc0, value);
            current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            table = ogl_frame_field<void*>(current, 0);
            overlay(table, text, 15);
        }
        auto* drawable = ogl_frame_field<void*>(owner, 0xAA);
        const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
        ogl_smaa::on_present();
        SwapBuffers(dc);
        if (*reinterpret_cast<const volatile std::uint8_t*>(&mask_home) != 0) {
            const auto* input = color_home;
            const float alpha = static_cast<float>(input[3]) * ogl_color_scale_100659a0;
            const float blue = static_cast<float>(input[0]) * ogl_color_scale_100659a0;
            const float green = static_cast<float>(input[1]) * ogl_color_scale_100659a0;
            const float red = static_cast<float>(input[2]) * ogl_color_scale_100659a0;
            glClearColor(red, green, blue, alpha);
            glDisable(GL_SCISSOR_TEST);
            glClear(GL_COLOR_BUFFER_BIT);
            glEnable(GL_SCISSOR_TEST);
        }
    }
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(static_cast<void*>(owner)));
}
}
#pragma optimize("", on)
