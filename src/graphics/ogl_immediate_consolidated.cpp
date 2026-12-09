#include "ogl_immediate.h"
#include <windows.h>
#include <GL/gl.h>

// === src/graphics/ogl_immediate_clear.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10012BC0, 186 bytes. Each component rounds to float before the native call.
void __fastcall clear_ogl_buffers_10012bc0(void*, void*, std::uint8_t flags,
    const std::uint8_t* bgra, float depth) {
    GLbitfield buffers = 0;
    if (flags & 1) {
        const auto* bytes = static_cast<const std::uint8_t*>(bgra);
        const float scale = ogl_color_scale_100659a0;
        const float alpha = static_cast<float>(bytes[3]) * scale;
        const float blue = static_cast<float>(bytes[0]) * scale;
        const float green = static_cast<float>(bytes[1]) * scale;
        const float red = static_cast<float>(bytes[2]) * scale;
        glClearColor(red, green, blue, alpha);
        buffers = GL_COLOR_BUFFER_BIT;
    }
    if (flags & 2) {
        glClearDepth(static_cast<double>(depth));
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

// === src/graphics/ogl_immediate_lines.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10012F80, 116 bytes.
void __fastcall draw_ogl_lines3_10012f80(void*, void*, std::int32_t count,
    const std::int32_t* indices, const OglImmediateVertex* vertices) {
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINES);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& vertex = vertices[indices ? indices[i] : i];
        glVertex3d(vertex.x, vertex.y, vertex.z);
    }
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 10013000, 108 bytes. Two-dimensional input still has the native 24-byte stride.
void __fastcall draw_ogl_lines2_10013000(void*, void*, std::int32_t count,
    const std::int32_t* indices, const OglImmediateVertex* vertices) {
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINES);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& vertex = vertices[indices ? indices[i] : i];
        glVertex2d(vertex.x, vertex.y);
    }
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 10013070, 97 bytes.
void __fastcall draw_ogl_loop3_10013070(void*, void*, std::int32_t count, const OglImmediateVertex* vertices) {
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINE_LOOP);
    for (; count > 0; --count, ++vertices) glVertex3d(vertices->x, vertices->y, vertices->z);
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 100130E0, 86 bytes.
void __fastcall draw_ogl_loop2_100130e0(void*, void*, std::int32_t count, const OglImmediateVertex* vertices) {
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINE_LOOP);
    for (; count > 0; --count, ++vertices) glVertex2d(vertices->x, vertices->y);
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 10013140, 86 bytes.
void __fastcall draw_ogl_strip2_10013140(void*, void*, std::int32_t count, const OglImmediateVertex* vertices) {
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_LINE_STRIP);
    for (; count > 0; --count, ++vertices) glVertex2d(vertices->x, vertices->y);
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 100131A0, 60 bytes.
void __fastcall begin_ogl_lines_100131a0(void*, void*, std::uint8_t closed, std::uint8_t connected) {
    glDisable(GL_TEXTURE_2D);
    glBegin(closed ? GL_LINE_LOOP : connected ? GL_LINE_STRIP : GL_LINES);
}

// rend_ogl.dll 100131E0, 18 bytes. The native body consumes neither a receiver nor stack arguments.
void __cdecl end_ogl_lines_100131e0() {
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

// rend_ogl.dll 10013200, 50 bytes.
void __fastcall submit_ogl_vertices2_10013200(void*, void*, std::int32_t count, const OglImmediateVertex* vertices) {
    for (; count > 0; --count, ++vertices) glVertex2d(vertices->x, vertices->y);
}

// rend_ogl.dll 10013240, 140 bytes. Texture coordinates precede the matching position read and native call.
void __fastcall draw_ogl_textured_quads_10013240(void*, void*, std::int32_t count,
    const std::int32_t* indices, const OglImmediateVertex* vertices, const OglImmediateVertex* coordinates) {
    glBegin(GL_QUADS);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto index = indices ? indices[i] : i;
        const auto& texture = coordinates[index];
        glTexCoord2d(texture.x, texture.y);
        const auto& vertex = vertices[index];
        glVertex2d(vertex.x, vertex.y);
    }
    glEnd();
}

}

// === src/graphics/ogl_immediate_data.cpp ===
namespace nr::graphics {
const float ogl_color_scale_100659a0 = 1.0f / 255.0f;
}
