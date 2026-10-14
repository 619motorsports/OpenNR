#include "audio_buffer_layout.h"

namespace nr2003::menus {

__declspec(naked) void __cdecl transform_listener_vector_005f6dc0(float*, const float*, const float*) {
    __asm {
        mov eax, dword ptr [esp + 0ch]
        sub esp, 0ch
        // The original LEA retains its zero displacement byte.
        _emit 08dh
        _emit 054h
        _emit 024h
        _emit 000h
        push esi
        mov esi, dword ptr [esp + 14h]
        cmp esi, eax
        je transform_target
        mov edx, esi
    transform_target:
        mov ecx, dword ptr [esp + 18h]
        cmp edx, esi
        fld dword ptr [ecx + 18h]
        fmul dword ptr [eax + 8]
        fld dword ptr [ecx + 0ch]
        fmul dword ptr [eax + 4]
        faddp st(1), st(0)
        fld dword ptr [ecx]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fstp dword ptr [edx]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax]
        fld dword ptr [ecx + 1ch]
        fmul dword ptr [eax + 8]
        faddp st(1), st(0)
        fld dword ptr [ecx + 10h]
        fmul dword ptr [eax + 4]
        faddp st(1), st(0)
        fstp dword ptr [edx + 4]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax]
        fld dword ptr [ecx + 20h]
        fmul dword ptr [eax + 8]
        faddp st(1), st(0)
        fld dword ptr [ecx + 14h]
        fmul dword ptr [eax + 4]
        faddp st(1), st(0)
        fstp dword ptr [edx + 8]
        je transform_done
        mov eax, dword ptr [edx]
        mov dword ptr [esi], eax
        mov ecx, dword ptr [edx + 4]
        mov dword ptr [esi + 4], ecx
        mov edx, dword ptr [edx + 8]
        mov dword ptr [esi + 8], edx
    transform_done:
        pop esi
        add esp, 0ch
        ret
    }
}

}
