#include "ogl_bitmap_font.h"
#include "ogl_first_context.h"

namespace nr::graphics {

const float ogl_font_cell_10065718 = 0x1p-4f;

namespace {
using MatrixMode = void (__stdcall*)(GLenum);
using MatrixStack = void (__stdcall*)();
using RawCoordinate = void (__stdcall*)(std::uint32_t, std::uint32_t);
using Vertex = void (__stdcall*)(std::int32_t, std::int32_t);

struct FontScratch {
    const std::uint8_t* text;
    float viewport[4];
};
static_assert(sizeof(FontScratch) == 20 && offsetof(FontScratch, viewport) == 4);

__declspec(noinline) void load_font_identity() {
    glLoadIdentity();
}

void glyph_coordinates(std::uint32_t glyph, volatile float* row, volatile float* column) {
    const auto glyph_row = glyph >> 4;
    const auto glyph_column = glyph & 15;
    __asm {
        mov eax, column
        mov ecx, glyph_row
        mov dword ptr [eax], ecx
        fild dword ptr [eax]
        fmul dword ptr [ogl_font_cell_10065718]
        mov edx, row
        fstp dword ptr [edx]
        mov ecx, glyph_column
        mov dword ptr [eax], ecx
        fild dword ptr [eax]
        fmul dword ptr [ogl_font_cell_10065718]
        fstp dword ptr [eax]
    }
}

void next_glyph_coordinate(volatile float* input, volatile float* output) {
    __asm {
        mov eax, input
        fld dword ptr [eax]
        fadd dword ptr [ogl_font_cell_10065718]
        mov eax, output
        fstp dword ptr [eax]
    }
}
}

// rend_ogl.dll 10006DA0, 474 bytes. Incoming y, text, and color words become glyph scratch.
void __fastcall draw_ogl_bitmap_text_10006da0(void* renderer, void*, volatile std::int32_t x, volatile std::int32_t y,
    const std::uint8_t* volatile text, volatile std::uint32_t color, std::uint32_t) {
    const auto initial_text = text;
    volatile FontScratch saved;
    saved.text = initial_text;
    glGetFloatv(GL_VIEWPORT, const_cast<float*>(saved.viewport));
    MatrixMode matrix_mode;
    __asm {
        mov eax, dword ptr [glMatrixMode]
        mov matrix_mode, eax
    }
    matrix_mode(GL_MODELVIEW);
    MatrixStack push_matrix;
    __asm {
        mov eax, dword ptr [glPushMatrix]
        mov push_matrix, eax
    }
    push_matrix();
    load_font_identity();
    matrix_mode(GL_PROJECTION);
    push_matrix();
    load_font_identity();
    auto* viewport = saved.viewport;
    double width, height;
    __asm {
        mov eax, viewport
        fld dword ptr [eax + 12]
        fstp height
        fld dword ptr [eax + 8]
        fstp width
    }
    ortho_ogl_100594f0(0.0, width, 0.0, height);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<GLuint>(renderer, 0x5B));
    auto* color_word = &color;
    __asm {
        mov esi, color_word
        mov edx, dword ptr [esi + 3]
        mov eax, dword ptr [esi]
        mov ecx, dword ptr [esi + 1]
        push edx
        mov edx, dword ptr [esi + 2]
        push eax
        push ecx
        push edx
        call glColor4ub
    }
    std::uint32_t converted_height;
    __asm {
        mov eax, viewport
        fld dword ptr [eax + 12]
        call truncate_ogl_x87_10059614
        mov converted_height, eax
    }
    const auto bottom = converted_height - static_cast<std::uint32_t>(y) - 9u;
    std::uint32_t advance = 0;
    if (initial_text) {
        RawCoordinate coordinate;
        Vertex vertex;
        __asm {
            mov eax, dword ptr [glTexCoord2f]
            mov coordinate, eax
            mov eax, dword ptr [glVertex2i]
            mov vertex, eax
        }
        auto* row = reinterpret_cast<volatile float*>(&y);
        volatile float* column;
        // The compiler's protected pointer copy is not the native incoming word.
        __asm {
            lea eax, [ebp + 0x10]
            mov column, eax
        }
        auto* corner = reinterpret_cast<volatile float*>(&color);
        auto* row_bits = reinterpret_cast<volatile std::uint32_t*>(row);
        auto* column_bits = reinterpret_cast<volatile std::uint32_t*>(column);
        auto* corner_bits = reinterpret_cast<volatile std::uint32_t*>(corner);
        do {
            const auto glyph = *reinterpret_cast<const volatile std::uint8_t*>(saved.text);
            if (!glyph) break;
            glyph_coordinates(glyph, row, column);
            glBegin(GL_POLYGON);
            coordinate(*column_bits, *row_bits);
            vertex(static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance), static_cast<std::int32_t>(bottom + 8u));
            next_glyph_coordinate(row, corner);
            coordinate(*column_bits, *corner_bits);
            vertex(static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance), static_cast<std::int32_t>(bottom));
            next_glyph_coordinate(column, column);
            coordinate(*column_bits, *corner_bits);
            vertex(static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance + 8u), static_cast<std::int32_t>(bottom));
            coordinate(*column_bits, *row_bits);
            vertex(static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + advance + 8u), static_cast<std::int32_t>(bottom + 8u));
            glEnd();
            const auto previous = saved.text;
            advance += 8u;
            saved.text = reinterpret_cast<const std::uint8_t*>(reinterpret_cast<std::uintptr_t>(previous) + 1u);
        } while (saved.text);
        __asm {
            mov eax, dword ptr [glMatrixMode]
            mov matrix_mode, eax
        }
    }
    MatrixStack pop_matrix;
    __asm {
        mov eax, dword ptr [glPopMatrix]
        mov pop_matrix, eax
    }
    pop_matrix();
    matrix_mode(GL_MODELVIEW);
    pop_matrix();
}
}
