#include "ogl_immediate.h"
#include <Windows.h>
#include <GL/gl.h>

namespace nr::graphics {

// rend_ogl.dll 10012BC0, 186 bytes. Each component rounds to float before the native call.
void __fastcall clear_ogl_buffers_10012bc0(void*, void*, std::uint8_t flags,
    const std::uint8_t* bgra, float depth) {
    GLbitfield buffers = 0;
    if (flags & 1) {
        float alpha, blue, green, red;
        std::uint32_t scratch;
        __asm {
            MOV EAX,bgra
            XOR ECX,ECX
            XOR EDX,EDX
            MOV CL,byte ptr [EAX + 3]
            MOV DL,byte ptr [EAX]
            MOV scratch,ECX
            XOR ECX,ECX
            FILD scratch
            MOV scratch,EDX
            MOV CL,byte ptr [EAX + 1]
            XOR EDX,EDX
            FMUL dword ptr [ogl_color_scale_100659a0]
            MOV DL,byte ptr [EAX + 2]
            FSTP alpha
            FILD scratch
            MOV scratch,ECX
            FMUL dword ptr [ogl_color_scale_100659a0]
            FSTP blue
            FILD scratch
            MOV scratch,EDX
            FMUL dword ptr [ogl_color_scale_100659a0]
            FSTP green
            FILD scratch
            FMUL dword ptr [ogl_color_scale_100659a0]
            FSTP red
        }
        glClearColor(red, green, blue, alpha);
        buffers = GL_COLOR_BUFFER_BIT;
    }
    if (flags & 2) {
        double native_depth;
        __asm {
            FLD depth
            FSTP native_depth
        }
        glClearDepth(native_depth);
        buffers |= GL_DEPTH_BUFFER_BIT;
    }
    if (buffers) {
        glDisable(GL_SCISSOR_TEST);
        glClear(buffers);
        glEnable(GL_SCISSOR_TEST);
    }
}

// rend_ogl.dll 10012F60, 28 bytes.
void __fastcall set_ogl_immediate_color_10012f60(void*, void*, const std::uint8_t* bgra) {
    glColor4ub(bgra[2], bgra[1], bgra[0], bgra[3]);
}

// rend_ogl.dll 100132D0, 96 bytes.
void __fastcall draw_ogl_integer_line_100132d0(void*, void*, std::int32_t x1, std::int32_t y1,
    std::int32_t x2, std::int32_t y2, const std::uint8_t* bgra) {
    glColor4ub(bgra[2], bgra[1], bgra[0], bgra[3]);
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINES);
    glVertex2i(x1, y1);
    glVertex2i(x2, y2);
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 10013330, 124 bytes. Native rectangle endpoints use wrapped DWORD addition.
void __fastcall fill_ogl_integer_rectangle_10013330(void*, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, const std::uint8_t* bgra) {
    glColor4ub(bgra[2], bgra[1], bgra[0], bgra[3]);
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_POLYGON);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(height));
    glVertex2i(x, bottom);
    const auto right = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width));
    glVertex2i(right, bottom);
    glVertex2i(right, y);
    glVertex2i(x, y);
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

}
