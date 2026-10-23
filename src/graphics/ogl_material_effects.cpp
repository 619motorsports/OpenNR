#include "ogl_material_resource.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// rend_ogl.dll 1002A9C0..1002AAE6. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall apply_ogl_nv_material_1002a9c0(void*, void*, std::uint32_t) {
    __asm {
        sub esp, 010h
        push ebx
        mov ebx, dword ptr [esp + 018h]
        push esi
        push ebx
        mov esi, ecx
        call apply_ogl_material_lighting_1002a8e0
        test bl, bl
        jne loc_1002aadf
        push edi
        mov edi, glEnable
        push 086deh
        call edi
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov ebx, 01h
        cmp eax, ebx
        jle loc_1002aa0e
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1002aa0e
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebx
        inc ecx
        push ecx
        call eax
    loc_1002aa0e:
        push 0de1h
        call edi
        mov eax, dword ptr [ogl_renderer_interface_10079e64]
        mov edx, dword ptr [eax + 014h]
        mov dword ptr [esp + 0ch], edx
        mov ecx, dword ptr [eax + 01ch]
        mov dword ptr [esp + 010h], ecx
        mov edx, dword ptr [eax + 018h]
        mov dword ptr [esp + 014h], edx
        fld dword ptr [eax + 020h]
        fld dword ptr [esp + 0ch]
        fmul dword ptr [esi + 018h]
        lea eax, [esp + 0ch]
        push eax
        push 086e1h
        push 086deh
        fstp dword ptr [esp + 018h]
        fld dword ptr [esp + 01ch]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [esp + 020h]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 020h]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 024h]
        call glTexEnvfv
        push 0b57h
        call glDisable
        mov esi, glTexEnvi
        push 086e8h
        push 086dfh
        push 086deh
        call esi
        push 084c0h
        push 086e4h
        push 086deh
        call esi
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], ebx
        jle loc_1002aac6
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1002aac6
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push ecx
        call eax
    loc_1002aac6:
        push 0de1h
        call edi
        push 0de1h
        push 086dfh
        push 086deh
        call esi
        pop edi
    loc_1002aadf:
        pop esi
        pop ebx
        add esp, 010h
        ret 04h
    }
}
// rend_ogl.dll 1002AAF0..1002AC27. Keep native published packets and raw returns.
__declspec(naked) std::uint32_t __fastcall apply_ogl_combiner_material_1002aaf0(void*, void*, std::uint32_t) {
    __asm {
        sub esp, 010h
        push ebx
        mov ebx, dword ptr [esp + 018h]
        push esi
        push ebx
        mov esi, ecx
        call apply_ogl_material_lighting_1002a8e0
        test bl, bl
        jne loc_1002ac20
        push 0b57h
        call glDisable
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 03fh]
        cmp ecx, 01h
        jle loc_1002ab3e
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1002ab3e
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
    loc_1002ab3e:
        mov ebx, glEnable
        push edi
        push 0de1h
        call ebx
        mov edi, glTexEnvi
        push 08570h
        push 02200h
        push 02300h
        call edi
        push 0877bh
        push 08571h
        push 02300h
        call edi
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
        add eax, 084c0h
        push eax
        push 0877ch
        push 02300h
        call edi
        mov eax, dword ptr [ogl_renderer_interface_10079e64]
        pop edi
        mov ecx, dword ptr [eax + 014h]
        mov dword ptr [esp + 08h], ecx
        mov edx, dword ptr [eax + 01ch]
        mov dword ptr [esp + 0ch], edx
        mov ecx, dword ptr [eax + 018h]
        mov dword ptr [esp + 010h], ecx
        fld dword ptr [eax + 020h]
        fld dword ptr [esp + 08h]
        fmul dword ptr [esi + 018h]
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        fstp dword ptr [esp + 08h]
        fld dword ptr [esp + 0ch]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 0ch]
        fld dword ptr [esp + 010h]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 010h]
        fmul dword ptr [esi + 018h]
        fstp dword ptr [esp + 014h]
        jle loc_1002abef
        mov eax, dword ptr [ogl_capabilities_10075d60 + 037h]
        test eax, eax
        je loc_1002abef
        lea edx, [esp + 08h]
        push edx
        push 08775h
        call eax
    loc_1002abef:
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
        cmp ecx, 01h
        jle loc_1002ac19
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1002ac19
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
    loc_1002ac19:
        push 0de1h
        call ebx
    loc_1002ac20:
        pop esi
        pop ebx
        add esp, 010h
        ret 04h
    }
}
}
