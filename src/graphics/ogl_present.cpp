#include "ogl_frame_timing.h"
#include "ogl_configuration_construct.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_convert.h"
#include "ogl_crt_format.h"
#include "ogl_immediate.h"
#include <GL/gl.h>

#pragma optimize("", off)
namespace nr::graphics {
namespace {
void overlay(void* table, const char* text, std::int32_t y) {
    __asm {
        mov edi, table
        push 0
        push ecx
        mov ecx, esp
        push 255
        push 0
        push 0
        push 255
        call construct_ogl_upload_color_100039d0
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        push text
        push y
        push 5
        call dword ptr [edi+8Ch]
    }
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
            double value;
            __asm {
                fld dword ptr [ogl_frame_timing_10079f40]
                fstp qword ptr value
            }
            format_ogl_effect_name_10059e2e(text, ogl_present_text_10070db4, value);
            auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            auto* table = ogl_frame_field<void*>(current, 0);
            overlay(table, text, 5);
            current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            __asm {
                mov eax, current
                fld dword ptr [eax+6Bh]
                fstp qword ptr value
            }
            format_ogl_effect_name_10059e2e(text, ogl_present_text_10070dc0, value);
            current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
            table = ogl_frame_field<void*>(current, 0);
            overlay(table, text, 15);
        }
        auto* drawable = ogl_frame_field<void*>(owner, 0xAA);
        const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
        SwapBuffers(dc);
        if (*reinterpret_cast<const volatile std::uint8_t*>(&mask_home) != 0) {
            auto* input = color_home;
            auto* scratch = &mask_home;
            float alpha, blue, green, red;
            __asm {
                mov eax, input
                mov esi, scratch
                xor ecx, ecx
                xor edx, edx
                mov cl, byte ptr [eax+3]
                mov dl, byte ptr [eax]
                mov dword ptr [esi], ecx
                xor ecx, ecx
                fild dword ptr [esi]
                mov dword ptr [esi], edx
                mov cl, byte ptr [eax+1]
                xor edx, edx
                fmul dword ptr [ogl_color_scale_100659a0]
                mov dl, byte ptr [eax+2]
                fstp dword ptr alpha
                fild dword ptr [esi]
                mov dword ptr [esi], ecx
                fmul dword ptr [ogl_color_scale_100659a0]
                fstp dword ptr blue
                fild dword ptr [esi]
                mov dword ptr [esi], edx
                fmul dword ptr [ogl_color_scale_100659a0]
                fstp dword ptr green
                fild dword ptr [esi]
                fmul dword ptr [ogl_color_scale_100659a0]
                fstp dword ptr red
            }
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
