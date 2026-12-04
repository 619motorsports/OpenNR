#include "ogl_bitmap_font.h"
#include "ogl_first_context.h"

namespace nr::graphics {

const float ogl_font_cell_10065718 = 0x1p-4f;

// rend_ogl.dll 10006DA0, 474 bytes.
void __fastcall draw_ogl_bitmap_text_10006da0(void* renderer, void*, std::int32_t x, std::int32_t y,
    const std::uint8_t* text, std::uint32_t color, std::uint32_t) {
    float viewport[4]{};
    glGetFloatv(GL_VIEWPORT, viewport);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    ortho_ogl_100594f0(0.0, static_cast<double>(viewport[2]), 0.0, static_cast<double>(viewport[3]));
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<GLuint>(renderer, 0x5B));
    const auto* color_bytes = reinterpret_cast<const std::uint8_t*>(&color);
    glColor4ub(color_bytes[2], color_bytes[1], color_bytes[0], color_bytes[3]);
    const auto converted_height = static_cast<std::uint32_t>(static_cast<std::int32_t>(viewport[3]));
    const auto bottom = converted_height - static_cast<std::uint32_t>(y) - 9u;
    if (text) {
        for (std::uint32_t advance = 0; *text != 0; ++text, advance += 8u) {
            const std::uint32_t glyph = *text;
            const float row = static_cast<float>(glyph >> 4) * ogl_font_cell_10065718;
            const float column = static_cast<float>(glyph & 15u) * ogl_font_cell_10065718;
            const float next_row = row + ogl_font_cell_10065718;
            const float next_column = column + ogl_font_cell_10065718;
            const auto x0 = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance);
            const auto x1 = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance + 8u);
            const auto y0 = static_cast<std::int32_t>(bottom);
            const auto y1 = static_cast<std::int32_t>(bottom + 8u);
            glBegin(GL_POLYGON);
            glTexCoord2f(column, row);
            glVertex2i(x0, y1);
            glTexCoord2f(column, next_row);
            glVertex2i(x0, y0);
            glTexCoord2f(next_column, next_row);
            glVertex2i(x1, y0);
            glTexCoord2f(next_column, row);
            glVertex2i(x1, y1);
            glEnd();
        }
    }
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}
}
