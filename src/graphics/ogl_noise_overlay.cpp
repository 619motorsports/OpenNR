#include "ogl_noise_overlay.h"
#include "ogl_first_context.h"
#include <GL/gl.h>

#pragma runtime_checks("", off)
namespace nr::graphics {
const std::uint32_t ogl_noise_span_10065e38 = 0x3ecccccd;
const std::uint64_t ogl_noise_turn_10065e40 = 0x401921fb54441c5f;
namespace {
using Word = std::uint32_t;
using TextureCoordinate = void (APIENTRY*)(Word, Word);

// Q is the original 24-byte packet. Public words begin at Q+28.
void finish_noise_overlay(volatile Word* q) {
    const Word cosine = q[3];
    const Word sine = q[2];
    q[4] = cosine;
    Word first, second;
    TextureCoordinate coordinate;
    __asm {
        mov edx, q
        fld dword ptr [edx + 10h]
        fadd dword ptr [edx]
        mov eax, dword ptr [glTexCoord2f]
        mov coordinate, eax
    }
    q[5] = sine;
    __asm {
        fstp second
        mov edx, q
        fld dword ptr [edx + 4]
        fsub dword ptr [edx + 14h]
        fstp first
    }
    coordinate(first, second);
    const Word y = q[8];
    const Word height = q[10];
    const Word x = q[7];
    decltype(&glVertex2i) vertex;
    __asm {
        mov eax, dword ptr [glVertex2i]
        mov vertex, eax
    }
    const Word bottom = y + height;
    vertex(x, bottom);
    // Native stores reuse the original second and fourth public words.
    __asm {
        mov edx, q
        fld dword ptr [edx + 8]
        fmul dword ptr [ogl_noise_span_10065e38]
        fstp dword ptr [edx + 20h]
        fld dword ptr [edx + 0ch]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd dword ptr [edx + 4]
        fstp dword ptr [edx + 28h]
        fld dword ptr [edx + 20h]
        fadd dword ptr [edx + 10h]
        fadd dword ptr [edx]
        fstp second
        fld dword ptr [edx + 28h]
        fsub dword ptr [edx + 14h]
        fstp first
    }
    coordinate(first, second);
    const Word width = q[9];
    const Word late_x = q[7];
    const Word right = late_x + width;
    q[9] = right;
    vertex(right, bottom);
    __asm {
        mov edx, q
        fld dword ptr [edx + 20h]
        fadd dword ptr [edx]
        fstp second
    }
    const Word third_first = q[10];
    coordinate(third_first, second);
    const Word late_right = q[9];
    vertex(late_right, y);
    const Word fourth_second = q[0];
    const Word fourth_first = q[1];
    coordinate(fourth_first, fourth_second);
    const Word final_x = q[7];
    vertex(final_x, y);
    glEnd();
    decltype(&glEnable) enable;
    __asm {
        mov eax, dword ptr [glEnable]
        mov enable, eax
    }
    enable(GL_SCISSOR_TEST);
    enable(GL_BLEND);
}
}

// rend_ogl.dll 100135E0..10013751. RNG calls retain their three native homes.
__declspec(naked) void __fastcall draw_ogl_noise_overlay_100135e0(void*, void*,
    Word, Word, Word, Word) {
    __asm {
        sub esp, 18h
        push ebx
        push ebp
        push esi
        push edi
        push 0ffh
        push 0ffh
        push 0ffh
        push 0ffh
        mov esi, ecx
        call glColor4ub
        mov eax, dword ptr [esi + 5fh]
        push eax
        push 0de1h
        call glBindTexture
        mov esi, dword ptr [glDisable]
        push 0c11h
        call esi
        push 0be2h
        call esi
        push 0
        call uniform_ogl_random_10059440
        fstp dword ptr [esp + 18h]
        push 0
        call uniform_ogl_random_10059440
        fstp dword ptr [esp + 18h]
        push 0
        call uniform_ogl_random_10059440
        fmul qword ptr [ogl_noise_turn_10065e40]
        add esp, 0ch
        fld st(0)
        fcos
        push 9
        fstp dword ptr [esp + 20h]
        fsin
        fstp dword ptr [esp + 1ch]
        call glBegin
        lea eax, [esp + 10h]
        push eax
        call finish_noise_overlay
        add esp, 4
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 18h
        ret 10h
    }
}
}
