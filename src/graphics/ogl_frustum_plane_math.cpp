#include "ogl_frustum_planes.h"
namespace nr::graphics {
// rend_ogl.dll 1004C090..1004C12E. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) std::uint32_t __fastcall create_ogl_frustum_plane_1004c090(void*, void*, const void*, const void*, const void*) {
    __asm {
        sub esp, 018h
        mov eax, dword ptr [esp + 020h]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 028h]
        push edi
        mov edi, dword ptr [esp + 024h]
        fld dword ptr [ecx]
        fsub dword ptr [eax]
        fld dword ptr [ecx + 04h]
        fsub dword ptr [eax + 04h]
        fld dword ptr [ecx + 08h]
        fsub dword ptr [eax + 08h]
        push esi
        fstp dword ptr [esp + 020h]
        fld dword ptr [edi]
        fsub dword ptr [eax]
        fstp dword ptr [esp + 0ch]
        fld dword ptr [edi + 04h]
        fsub dword ptr [eax + 04h]
        fld dword ptr [edi + 08h]
        fsub dword ptr [eax + 08h]
        fstp dword ptr [esp + 014h]
        fld st(0)
        fmul st(0), st(3)
        fld dword ptr [esp + 0ch]
        fmul st(0), st(3)
        fsubp st(1), st
        fstp dword ptr [esi + 08h]
        fld dword ptr [esp + 014h]
        fmul st(0), st(2)
        fxch st(1)
        fmul dword ptr [esp + 020h]
        fsubp st(1), st
        fstp dword ptr [esi]
        fstp st(0)
        fld dword ptr [esp + 020h]
        fmul dword ptr [esp + 0ch]
        fld dword ptr [esp + 014h]
        fmul st(0), st(2)
        fsubp st(1), st
        fstp dword ptr [esi + 04h]
        fstp st(0)
        call nr::physics::normalize_track_vector_005f6a70
        fld dword ptr [edi]
        fmul dword ptr [esi]
        fld dword ptr [edi + 04h]
        fmul dword ptr [esi + 04h]
        add esp, 04h
        faddp st(1), st
        fld dword ptr [edi + 08h]
        fmul dword ptr [esi + 08h]
        pop edi
        faddp st(1), st
        fchs
        fstp dword ptr [esi + 0ch]
        pop esi
        add esp, 018h
        ret 0ch
    }
}
// rend_ogl.dll 1004C130..1004C168. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) std::uint32_t __fastcall transform_ogl_frustum_plane_1004c130(void*, void*, const void*, const void*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0ch]
        push edi
        mov edi, dword ptr [esp + 014h]
        mov ebx, ecx
        push esi
        push edi
        push ebx
        call transform_ogl_transposed_vector_100581a0
        fld dword ptr [edi + 02ch]
        fmul dword ptr [esi + 08h]
        fld dword ptr [edi + 028h]
        fmul dword ptr [esi + 04h]
        add esp, 0ch
        faddp st(1), st
        fld dword ptr [edi + 024h]
        fmul dword ptr [esi]
        pop edi
        faddp st(1), st
        fadd dword ptr [esi + 0ch]
        pop esi
        fstp dword ptr [ebx + 0ch]
        pop ebx
        ret 08h
    }
}
// rend_ogl.dll 10057EC0..10057F2F. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) void* __cdecl transpose_ogl_matrix3_10057ec0(void*, const void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        mov ecx, dword ptr [esp + 08h]
        cmp eax, ecx
        je loc_10057f01
        mov edx, dword ptr [ecx]
        mov dword ptr [eax], edx
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [eax + 04h], edx
        mov edx, dword ptr [ecx + 018h]
        mov dword ptr [eax + 08h], edx
        mov edx, dword ptr [ecx + 04h]
        mov dword ptr [eax + 0ch], edx
        mov edx, dword ptr [ecx + 010h]
        mov dword ptr [eax + 010h], edx
        mov edx, dword ptr [ecx + 01ch]
        mov dword ptr [eax + 014h], edx
        mov edx, dword ptr [ecx + 08h]
        mov dword ptr [eax + 018h], edx
        mov edx, dword ptr [ecx + 014h]
        mov dword ptr [eax + 01ch], edx
        mov ecx, dword ptr [ecx + 020h]
        mov dword ptr [eax + 020h], ecx
        ret
    loc_10057f01:
        mov edx, dword ptr [ecx + 014h]
        fld dword ptr [ecx + 04h]
        fld dword ptr [ecx + 08h]
        fxch st(1)
        mov dword ptr [esp + 04h], edx
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [eax + 04h], edx
        mov edx, dword ptr [ecx + 018h]
        mov dword ptr [eax + 08h], edx
        mov ecx, dword ptr [ecx + 01ch]
        fstp dword ptr [eax + 0ch]
        mov edx, dword ptr [esp + 04h]
        mov dword ptr [eax + 014h], ecx
        fstp dword ptr [eax + 018h]
        mov dword ptr [eax + 01ch], edx
        ret
    }
}
// rend_ogl.dll 100581A0..10058218. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) std::uint32_t __cdecl transform_ogl_transposed_vector_100581a0(void*, const void*, const void*) {
    __asm {
        mov eax, dword ptr [esp + 0ch]
        sub esp, 0ch
        _emit 08dh
        _emit 054h
        _emit 024h
        _emit 000h
        push esi
        mov esi, dword ptr [esp + 014h]
        cmp esi, eax
        je loc_100581b6
        mov edx, esi
    loc_100581b6:
        mov ecx, dword ptr [esp + 018h]
        cmp edx, esi
        fld dword ptr [ecx + 018h]
        fmul dword ptr [eax + 08h]
        fld dword ptr [ecx + 0ch]
        fmul dword ptr [eax + 04h]
        faddp st(1), st
        fld dword ptr [ecx]
        fmul dword ptr [eax]
        faddp st(1), st
        fstp dword ptr [edx]
        fld dword ptr [ecx + 04h]
        fmul dword ptr [eax]
        fld dword ptr [ecx + 01ch]
        fmul dword ptr [eax + 08h]
        faddp st(1), st
        fld dword ptr [ecx + 010h]
        fmul dword ptr [eax + 04h]
        faddp st(1), st
        fstp dword ptr [edx + 04h]
        fld dword ptr [ecx + 08h]
        fmul dword ptr [eax]
        fld dword ptr [ecx + 020h]
        fmul dword ptr [eax + 08h]
        faddp st(1), st
        fld dword ptr [ecx + 014h]
        fmul dword ptr [eax + 04h]
        faddp st(1), st
        fstp dword ptr [edx + 08h]
        je loc_10058214
        mov eax, dword ptr [edx]
        mov dword ptr [esi], eax
        mov ecx, dword ptr [edx + 04h]
        mov dword ptr [esi + 04h], ecx
        mov edx, dword ptr [edx + 08h]
        mov dword ptr [esi + 08h], edx
    loc_10058214:
        pop esi
        add esp, 0ch
        ret
    }
}
}
