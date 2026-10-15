#include "ogl_immediate.h"
#include <Windows.h>
#include <GL/gl.h>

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
