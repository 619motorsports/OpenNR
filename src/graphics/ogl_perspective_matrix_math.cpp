#include "ogl_perspective_apply.h"
namespace nr::graphics {
// rend_ogl.dll 100591C7..100593DF. Native x87 order and exposed frame are retained.
__declspec(naked) void* __cdecl multiply_ogl_perspective_matrices_100591c7(void*, const void*, const void*) {
    __asm {
        push ebp
        mov ebp, esp
        push esi
        push edi
        mov esi, dword ptr [ebp + 0ch]
        mov edi, dword ptr [ebp + 010h]
        mov eax, dword ptr [ebp + 08h]
        fld dword ptr [esi]
        fmul dword ptr [edi]
        fld dword ptr [esi + 04h]
        fmul dword ptr [edi + 010h]
        faddp st(1), st
        fld dword ptr [esi + 08h]
        fmul dword ptr [edi + 020h]
        faddp st(1), st
        fld dword ptr [esi + 0ch]
        fmul dword ptr [edi + 030h]
        faddp st(1), st
        fstp dword ptr [eax]
        fld dword ptr [esi]
        fmul dword ptr [edi + 04h]
        fld dword ptr [esi + 04h]
        fmul dword ptr [edi + 014h]
        faddp st(1), st
        fld dword ptr [esi + 08h]
        fmul dword ptr [edi + 024h]
        faddp st(1), st
        fld dword ptr [esi + 0ch]
        fmul dword ptr [edi + 034h]
        faddp st(1), st
        fstp dword ptr [eax + 04h]
        fld dword ptr [esi]
        fmul dword ptr [edi + 08h]
        fld dword ptr [esi + 04h]
        fmul dword ptr [edi + 018h]
        faddp st(1), st
        fld dword ptr [esi + 08h]
        fmul dword ptr [edi + 028h]
        faddp st(1), st
        fld dword ptr [esi + 0ch]
        fmul dword ptr [edi + 038h]
        faddp st(1), st
        fstp dword ptr [eax + 08h]
        fld dword ptr [esi]
        fmul dword ptr [edi + 0ch]
        fld dword ptr [esi + 04h]
        fmul dword ptr [edi + 01ch]
        faddp st(1), st
        fld dword ptr [esi + 08h]
        fmul dword ptr [edi + 02ch]
        faddp st(1), st
        fld dword ptr [esi + 0ch]
        fmul dword ptr [edi + 03ch]
        faddp st(1), st
        fstp dword ptr [eax + 0ch]
        fld dword ptr [esi + 010h]
        fmul dword ptr [edi]
        fld dword ptr [esi + 014h]
        fmul dword ptr [edi + 010h]
        faddp st(1), st
        fld dword ptr [esi + 018h]
        fmul dword ptr [edi + 020h]
        faddp st(1), st
        fld dword ptr [esi + 01ch]
        fmul dword ptr [edi + 030h]
        faddp st(1), st
        fstp dword ptr [eax + 010h]
        fld dword ptr [esi + 010h]
        fmul dword ptr [edi + 04h]
        fld dword ptr [esi + 014h]
        fmul dword ptr [edi + 014h]
        faddp st(1), st
        fld dword ptr [esi + 018h]
        fmul dword ptr [edi + 024h]
        faddp st(1), st
        fld dword ptr [esi + 01ch]
        fmul dword ptr [edi + 034h]
        faddp st(1), st
        fstp dword ptr [eax + 014h]
        fld dword ptr [esi + 010h]
        fmul dword ptr [edi + 08h]
        fld dword ptr [esi + 014h]
        fmul dword ptr [edi + 018h]
        faddp st(1), st
        fld dword ptr [esi + 018h]
        fmul dword ptr [edi + 028h]
        faddp st(1), st
        fld dword ptr [esi + 01ch]
        fmul dword ptr [edi + 038h]
        faddp st(1), st
        fstp dword ptr [eax + 018h]
        fld dword ptr [esi + 010h]
        fmul dword ptr [edi + 0ch]
        fld dword ptr [esi + 014h]
        fmul dword ptr [edi + 01ch]
        faddp st(1), st
        fld dword ptr [esi + 018h]
        fmul dword ptr [edi + 02ch]
        faddp st(1), st
        fld dword ptr [esi + 01ch]
        fmul dword ptr [edi + 03ch]
        faddp st(1), st
        fstp dword ptr [eax + 01ch]
        fld dword ptr [esi + 020h]
        fmul dword ptr [edi]
        fld dword ptr [esi + 024h]
        fmul dword ptr [edi + 010h]
        faddp st(1), st
        fld dword ptr [esi + 028h]
        fmul dword ptr [edi + 020h]
        faddp st(1), st
        fld dword ptr [esi + 02ch]
        fmul dword ptr [edi + 030h]
        faddp st(1), st
        fstp dword ptr [eax + 020h]
        fld dword ptr [esi + 020h]
        fmul dword ptr [edi + 04h]
        fld dword ptr [esi + 024h]
        fmul dword ptr [edi + 014h]
        faddp st(1), st
        fld dword ptr [esi + 028h]
        fmul dword ptr [edi + 024h]
        faddp st(1), st
        fld dword ptr [esi + 02ch]
        fmul dword ptr [edi + 034h]
        faddp st(1), st
        fstp dword ptr [eax + 024h]
        fld dword ptr [esi + 020h]
        fmul dword ptr [edi + 08h]
        fld dword ptr [esi + 024h]
        fmul dword ptr [edi + 018h]
        faddp st(1), st
        fld dword ptr [esi + 028h]
        fmul dword ptr [edi + 028h]
        faddp st(1), st
        fld dword ptr [esi + 02ch]
        fmul dword ptr [edi + 038h]
        faddp st(1), st
        fstp dword ptr [eax + 028h]
        fld dword ptr [esi + 020h]
        fmul dword ptr [edi + 0ch]
        fld dword ptr [esi + 024h]
        fmul dword ptr [edi + 01ch]
        faddp st(1), st
        fld dword ptr [esi + 028h]
        fmul dword ptr [edi + 02ch]
        faddp st(1), st
        fld dword ptr [esi + 02ch]
        fmul dword ptr [edi + 03ch]
        faddp st(1), st
        fstp dword ptr [eax + 02ch]
        fld dword ptr [esi + 030h]
        fmul dword ptr [edi]
        fld dword ptr [esi + 034h]
        fmul dword ptr [edi + 010h]
        faddp st(1), st
        fld dword ptr [esi + 038h]
        fmul dword ptr [edi + 020h]
        faddp st(1), st
        fld dword ptr [esi + 03ch]
        fmul dword ptr [edi + 030h]
        faddp st(1), st
        fstp dword ptr [eax + 030h]
        fld dword ptr [esi + 030h]
        fmul dword ptr [edi + 04h]
        fld dword ptr [esi + 034h]
        fmul dword ptr [edi + 014h]
        faddp st(1), st
        fld dword ptr [esi + 038h]
        fmul dword ptr [edi + 024h]
        faddp st(1), st
        fld dword ptr [esi + 03ch]
        fmul dword ptr [edi + 034h]
        faddp st(1), st
        fstp dword ptr [eax + 034h]
        fld dword ptr [esi + 030h]
        fmul dword ptr [edi + 08h]
        fld dword ptr [esi + 034h]
        fmul dword ptr [edi + 018h]
        faddp st(1), st
        fld dword ptr [esi + 038h]
        fmul dword ptr [edi + 028h]
        faddp st(1), st
        fld dword ptr [esi + 03ch]
        fmul dword ptr [edi + 038h]
        faddp st(1), st
        fstp dword ptr [eax + 038h]
        fld dword ptr [esi + 030h]
        fmul dword ptr [edi + 0ch]
        fld dword ptr [esi + 034h]
        fmul dword ptr [edi + 01ch]
        faddp st(1), st
        fld dword ptr [esi + 038h]
        fmul dword ptr [edi + 02ch]
        faddp st(1), st
        fld dword ptr [esi + 03ch]
        fmul dword ptr [edi + 03ch]
        faddp st(1), st
        fstp dword ptr [eax + 03ch]
        pop edi
        pop esi
        pop ebp
        ret 
    }
}
// rend_ogl.dll 10058B60..10058BC6. Native x87 order and exposed frame are retained.
__declspec(naked) void* __fastcall transfer_ogl_float_matrix_10058b60(void*, void*, const void*) {
    __asm {
        mov eax, ecx
        mov ecx, dword ptr [esp + 04h]
        fld dword ptr [ecx]
        fstp dword ptr [eax]
        fld dword ptr [ecx + 04h]
        fstp dword ptr [eax + 04h]
        fld dword ptr [ecx + 08h]
        fstp dword ptr [eax + 08h]
        fld dword ptr [ecx + 0ch]
        fstp dword ptr [eax + 0ch]
        fld dword ptr [ecx + 010h]
        fstp dword ptr [eax + 010h]
        fld dword ptr [ecx + 014h]
        fstp dword ptr [eax + 014h]
        fld dword ptr [ecx + 018h]
        fstp dword ptr [eax + 018h]
        fld dword ptr [ecx + 01ch]
        fstp dword ptr [eax + 01ch]
        fld dword ptr [ecx + 020h]
        fstp dword ptr [eax + 020h]
        fld dword ptr [ecx + 024h]
        fstp dword ptr [eax + 024h]
        fld dword ptr [ecx + 028h]
        fstp dword ptr [eax + 028h]
        fld dword ptr [ecx + 02ch]
        fstp dword ptr [eax + 02ch]
        fld dword ptr [ecx + 030h]
        fstp dword ptr [eax + 030h]
        fld dword ptr [ecx + 034h]
        fstp dword ptr [eax + 034h]
        fld dword ptr [ecx + 038h]
        fstp dword ptr [eax + 038h]
        fld dword ptr [ecx + 03ch]
        fstp dword ptr [eax + 03ch]
        ret 04h
    }
}
// rend_ogl.dll 10058DC0..10058E0A. Native x87 order and exposed frame are retained.
__declspec(naked) void* __fastcall transpose_ogl_float_matrix_10058dc0(void*) {
    __asm {
        mov eax, ecx
        fld dword ptr [eax + 04h]
        fld dword ptr [eax + 010h]
        fstp dword ptr [eax + 04h]
        fstp dword ptr [eax + 010h]
        fld dword ptr [eax + 08h]
        fld dword ptr [eax + 020h]
        fstp dword ptr [eax + 08h]
        fstp dword ptr [eax + 020h]
        fld dword ptr [eax + 018h]
        fld dword ptr [eax + 024h]
        fstp dword ptr [eax + 018h]
        fstp dword ptr [eax + 024h]
        fld dword ptr [eax + 0ch]
        fld dword ptr [eax + 030h]
        fstp dword ptr [eax + 0ch]
        fstp dword ptr [eax + 030h]
        fld dword ptr [eax + 01ch]
        fld dword ptr [eax + 034h]
        fstp dword ptr [eax + 01ch]
        fstp dword ptr [eax + 034h]
        fld dword ptr [eax + 02ch]
        fld dword ptr [eax + 038h]
        fstp dword ptr [eax + 02ch]
        fstp dword ptr [eax + 038h]
        ret 
    }
}
}
