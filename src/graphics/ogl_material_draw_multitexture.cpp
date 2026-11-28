#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// 10048400..100489FA. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl submit_ogl_expanded_material_patch_10048400(void*, std::uint32_t) {
    __asm {
        sub esp, 010h
        mov eax, dword ptr [ogl_material_draw_view_1017a76c]
        mov ecx, dword ptr [esp + 018h]
        push ebx
        push ebp
        lea ebp, [eax + 05ch]
        lea edx, [8*ecx]
        sub edx, ecx
        mov dword ptr [esp + 0ch], eax
        mov ecx, dword ptr [ebp]
        push esi
        push edi
        lea edx, [ecx + 4*edx + 024h]
        lea ecx, [eax + 038h]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov dword ptr [esp + 018h], ecx
        mov ecx, dword ptr [esp + 024h]
        mov dword ptr [esp + 010h], edx
        mov edx, dword ptr [ebp]
        mov esi, dword ptr [ecx + 08h]
        mov edi, dword ptr [ecx + 04h]
        mov ecx, dword ptr [ogl_configuration_masks_1016d960 + 08h]
        mov ebx, dword ptr [edx + 4*eax + 08h]
        cmp ecx, ebx
        mov dword ptr [esp + 01ch], edi
        je loc_1004849e
        xor ebx, ebx
        test eax, eax
        jl loc_1004848e
        mov dword ptr [esp + 028h], 08h
    loc_10048464:
        mov edx, dword ptr [ebp]
        mov ecx, dword ptr [esp + 028h]
        cmp ebx, eax
        mov ecx, dword ptr [ecx + edx]
        setne al
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0ch]
        mov edx, dword ptr [esp + 028h]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        inc ebx
        add edx, 04h
        cmp ebx, eax
        mov dword ptr [esp + 028h], edx
        jle loc_10048464
    loc_1004848e:
        mov ecx, dword ptr [esp + 014h]
        mov edx, dword ptr [ecx + 05ch]
        mov eax, dword ptr [edx + 4*eax + 08h]
        mov dword ptr [ogl_configuration_masks_1016d960 + 08h], eax
    loc_1004849e:
        cmp dword ptr [ogl_capabilities_10075d60 + 07fh], 06h
        jne loc_100484d3
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
        cmp ecx, 01h
        jle loc_100484f9
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_100484f9
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
        jmp loc_100484f9
    loc_100484d3:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100484f9
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_100484f9
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 01h
        inc ecx
        push ecx
        call eax
    loc_100484f9:
        mov edx, dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 018h]
        mov eax, dword ptr [edx + 010h]
        mov edx, dword ptr [ecx + 4*eax]
        mov eax, dword ptr [edx + 08ch]
        mov ecx, dword ptr [4*eax + ogl_texture_names_1016d9d0]
        push ecx
        push 0de1h
        call glBindTexture
        mov ebx, dword ptr [esp + 024h]
        mov eax, dword ptr [ebx + 010h]
        cmp eax, 040h
        jb loc_10048531
        mov eax, 040h
    loc_10048531:
        mov dword ptr [esp + 028h], eax
        mov ecx, dword ptr [ogl_material_draw_view_1017a768]
        fild dword ptr [esp + 028h]
        cmp esi, ecx
        mov dword ptr [ogl_material_draw_view_10179dfc], eax
        fdivr dword ptr [ogl_upload_one_100653d0]
        fstp dword ptr [esp + 028h]
        mov ebp, dword ptr [esp + 028h]
        je loc_100485b9
        mov edx, dword ptr [esi]
        push offset ogl_material_draw_view_10179be4
        push offset ogl_material_draw_view_101789e4
        push ebp
        inc eax
        push 00h
        push eax
        mov ecx, esi
        mov dword ptr [ogl_material_draw_view_10179de8], offset ogl_material_draw_view_101789e4
        mov dword ptr [ogl_material_draw_view_10179de4], offset ogl_material_draw_view_101785e4
        mov dword ptr [ogl_material_draw_view_10179df0], offset ogl_material_draw_view_101794e4
        mov dword ptr [ogl_material_draw_view_10179dec], offset ogl_material_draw_view_101791e4
        mov dword ptr [ogl_material_draw_view_10179df8], offset ogl_material_draw_view_10179be4
        mov dword ptr [ogl_material_draw_view_10179df4], offset ogl_material_draw_view_10179ae4
        call dword ptr [edx + 04h]
        mov dword ptr [ogl_material_draw_view_10179e34], eax
        mov byte ptr [ogl_material_draw_view_10179e40], 01h
        jmp loc_1004863f
    loc_100485b9:
        mov ecx, dword ptr [ogl_material_draw_view_10179df0]
        mov eax, offset ogl_material_draw_view_101794e4
        cmp ecx, eax
        jne loc_10048601
        mov dword ptr [ogl_material_draw_view_10179de8], offset ogl_material_draw_view_101785e4
        mov dword ptr [ogl_material_draw_view_10179df0], offset ogl_material_draw_view_101791e4
        mov dword ptr [ogl_material_draw_view_10179df8], offset ogl_material_draw_view_10179ae4
        mov dword ptr [ogl_material_draw_view_10179dec], eax
        mov dword ptr [ogl_material_draw_view_10179de4], offset ogl_material_draw_view_101789e4
        mov dword ptr [ogl_material_draw_view_10179df4], offset ogl_material_draw_view_10179be4
        jmp loc_10048638
    loc_10048601:
        mov dword ptr [ogl_material_draw_view_10179de8], offset ogl_material_draw_view_101789e4
        mov dword ptr [ogl_material_draw_view_10179df0], eax
        mov dword ptr [ogl_material_draw_view_10179df8], offset ogl_material_draw_view_10179be4
        mov dword ptr [ogl_material_draw_view_10179dec], offset ogl_material_draw_view_101791e4
        mov dword ptr [ogl_material_draw_view_10179de4], offset ogl_material_draw_view_101785e4
        mov dword ptr [ogl_material_draw_view_10179df4], offset ogl_material_draw_view_10179ae4
    loc_10048638:
        mov byte ptr [ogl_material_draw_view_10179e40], 00h
    loc_1004863f:
        mov ecx, dword ptr [ogl_material_draw_view_10179df0]
        mov edx, dword ptr [ogl_material_draw_view_10179df8]
        mov eax, dword ptr [esi]
        push ecx
        mov ecx, dword ptr [edx]
        mov edx, dword ptr [ogl_material_draw_view_10179e34]
        push ebp
        push ecx
        push edx
        mov ecx, esi
        call dword ptr [eax + 014h]
        mov ecx, dword ptr [ogl_material_draw_view_10179df4]
        mov edx, dword ptr [ogl_material_draw_view_10179de4]
        mov eax, dword ptr [edi]
        push ecx
        mov ecx, dword ptr [ogl_material_draw_view_10179dfc]
        push edx
        push ebp
        inc ecx
        push 00h
        push ecx
        mov ecx, edi
        call dword ptr [eax + 04h]
        mov ecx, dword ptr [ogl_material_draw_view_10179dec]
        mov edx, dword ptr [edi]
        push ecx
        mov ecx, dword ptr [ogl_material_draw_view_10179df4]
        mov dword ptr [ogl_material_draw_view_10179e34], eax
        push ebp
        mov ecx, dword ptr [ecx]
        push ecx
        push eax
        mov ecx, edi
        call dword ptr [edx + 018h]
        mov ebp, dword ptr [esp + 010h]
        mov edx, dword ptr [ebx + 024h]
        mov dword ptr [ogl_material_draw_view_10179e04], esi
        mov dword ptr [ogl_material_draw_view_10179e08], edi
        mov ecx, dword ptr [ebp + 0ch]
        mov dword ptr [ogl_material_draw_view_10179e30], edx
        mov eax, ecx
        add ecx, 07h
        shl eax, 05h
        shl ecx, 05h
        fld dword ptr [eax + edi + 0d4h]
        fstp dword ptr [ogl_material_draw_view_10179e10]
        fld dword ptr [eax + edi + 0d8h]
        fstp dword ptr [ogl_material_draw_view_10179e14]
        fld dword ptr [eax + edi + 0dch]
        fstp dword ptr [ogl_material_draw_view_10179e18]
        fld dword ptr [ecx + edi]
        fstp dword ptr [ogl_material_draw_view_10179e1c]
        fld dword ptr [eax + esi + 0c4h]
        fstp dword ptr [ogl_material_draw_view_10179e20]
        fld dword ptr [eax + esi + 0c8h]
        fstp dword ptr [ogl_material_draw_view_10179e24]
        fld dword ptr [eax + esi + 0cch]
        fstp dword ptr [ogl_material_draw_view_10179e28]
        fld dword ptr [eax + esi + 0d0h]
        mov eax, dword ptr [ebx + 02ch]
        xor esi, esi
        fstp dword ptr [ogl_material_draw_view_10179e2c]
        mov ecx, dword ptr [eax]
        mov eax, dword ptr [ogl_material_draw_view_10179e34]
        cmp eax, esi
        mov dword ptr [ogl_material_draw_view_10179e38], ecx
        mov dword ptr [ogl_material_draw_view_10179e00], esi
        mov dword ptr [ogl_material_draw_view_10179e3c], esi
        mov dword ptr [ogl_material_draw_view_101785e0], esi
        jle loc_100488e7
        xor edi, edi
        xor ebx, ebx
        mov dword ptr [esp + 028h], ebx
    loc_1004875b:
        mov edx, dword ptr [ogl_material_draw_view_10179de4]
        mov eax, dword ptr [ogl_material_draw_view_10179e00]
        add ebx, edx
        mov edx, eax
        shl edx, 04h
        mov ebp, dword ptr [ebx]
        add edx, offset ogl_material_draw_view_101749e0
        lea ecx, [eax + 01h]
        mov dword ptr [edx], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov dword ptr [edx + 04h], ebp
        mov ebp, dword ptr [ebx + 08h]
        mov dword ptr [edx + 08h], ebp
        mov ebx, dword ptr [ebx + 0ch]
        mov dword ptr [edx + 0ch], ebx
        mov ebx, dword ptr [edi + ogl_material_draw_view_101791e4]
        lea edx, [eax + 2*eax]
        lea edx, [4*edx + ogl_material_draw_view_101759e0]
        mov dword ptr [edx], ebx
        mov ebx, dword ptr [edi + ogl_material_draw_view_101791e4 + 4]
        mov dword ptr [edx + 04h], ebx
        mov ebx, dword ptr [edi + ogl_material_draw_view_101791e4 + 8]
        mov dword ptr [edx + 08h], ebx
        mov edx, dword ptr [ogl_material_draw_view_10179df4]
        fld dword ptr [ogl_material_draw_view_10179e14]
        fmul dword ptr [edx + 4*esi]
        mov ebx, dword ptr [esp + 028h]
        fadd dword ptr [ogl_material_draw_view_10179e10]
        fstp dword ptr [8*eax + ogl_material_draw_view_101741e0]
        mov edx, dword ptr [ogl_material_draw_view_10179df4]
        fld dword ptr [ogl_material_draw_view_10179e1c]
        fmul dword ptr [edx + 4*esi]
        fadd dword ptr [ogl_material_draw_view_10179e18]
        fstp dword ptr [8*eax + ogl_material_draw_view_101741e0 + 4]
        mov eax, dword ptr [ogl_material_draw_view_10179de8]
        lea edx, [ebx + eax]
        mov eax, ecx
        shl eax, 04h
        mov ebp, dword ptr [edx]
        add eax, offset ogl_material_draw_view_101749e0
        mov dword ptr [eax], ebp
        mov ebp, dword ptr [edx + 04h]
        mov dword ptr [eax + 04h], ebp
        mov ebp, dword ptr [edx + 08h]
        mov dword ptr [eax + 08h], ebp
        mov edx, dword ptr [edx + 0ch]
        mov dword ptr [eax + 0ch], edx
        mov eax, dword ptr [ogl_material_draw_view_10179df0]
        lea edx, [ecx + 2*ecx]
        add eax, edi
        mov ebp, dword ptr [eax]
        lea edx, [4*edx + ogl_material_draw_view_101759e0]
        mov dword ptr [edx], ebp
        mov ebp, dword ptr [eax + 04h]
        mov dword ptr [edx + 04h], ebp
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [edx + 08h], eax
        mov edx, dword ptr [ogl_material_draw_view_10179df8]
        fld dword ptr [ogl_material_draw_view_10179e24]
        fmul dword ptr [edx + 4*esi]
        fadd dword ptr [ogl_material_draw_view_10179e20]
        fstp dword ptr [8*ecx + ogl_material_draw_view_101741e0]
        mov eax, dword ptr [ogl_material_draw_view_10179df8]
        fld dword ptr [ogl_material_draw_view_10179e2c]
        fmul dword ptr [eax + 4*esi]
        fadd dword ptr [ogl_material_draw_view_10179e28]
        fstp dword ptr [8*ecx + ogl_material_draw_view_101741e0 + 4]
        mov edx, dword ptr [ogl_material_draw_view_101785e0]
        mov ecx, dword ptr [ogl_material_draw_view_10179e00]
        mov dword ptr [4*edx + ogl_material_draw_view_10177de0], ecx
        mov eax, dword ptr [ogl_material_draw_view_10179e00]
        mov ecx, dword ptr [ogl_material_draw_view_101785e0]
        inc eax
        mov dword ptr [4*ecx + ogl_material_draw_view_10177de0 + 4], eax
        mov edx, dword ptr [ogl_material_draw_view_101785e0]
        mov ecx, dword ptr [ogl_material_draw_view_10179e00]
        mov eax, 02h
        add edx, eax
        add ecx, eax
        mov dword ptr [ogl_material_draw_view_101785e0], edx
        mov dword ptr [ogl_material_draw_view_10179e00], ecx
        mov ecx, offset ogl_material_draw_view_101741e0
        mov dword ptr [ogl_material_draw_view_10179e0c], esi
        call expand_ogl_material_patch_10046980
        mov eax, dword ptr [ogl_material_draw_view_10179e34]
        inc esi
        add ebx, 010h
        add edi, 0ch
        cmp esi, eax
        mov dword ptr [esp + 028h], ebx
        jl loc_1004875b
        mov edi, dword ptr [esp + 01ch]
        mov ebx, dword ptr [esp + 024h]
        mov ebp, dword ptr [esp + 010h]
    loc_100488e7:
        mov eax, dword ptr [ebx + 030h]
        test eax, eax
        je loc_10048922
        mov edx, dword ptr [ogl_material_draw_view_1017a76c]
        push offset ogl_material_draw_view_101765e0
        push offset ogl_material_draw_view_101775e0
        push offset ogl_material_draw_view_101741e0
        mov ecx, dword ptr [edx + 05ch]
        push offset ogl_material_draw_view_101749e0
        push 01h
        mov edx, dword ptr [ecx + 0f8h]
        push edx
        push ebp
        push 00h
        push 00h
        push eax
        call draw_ogl_effect_material_polygon_10049430
        add esp, 028h
    loc_10048922:
        mov ebx, dword ptr [ebx + 034h]
        test ebx, ebx
        je loc_1004895c
        mov eax, dword ptr [ogl_material_draw_view_1017a76c]
        push offset ogl_material_draw_view_101765e0
        push offset ogl_material_draw_view_101775e0
        push offset ogl_material_draw_view_101741e0
        mov ecx, dword ptr [eax + 05ch]
        push offset ogl_material_draw_view_101749e0
        push 00h
        mov edx, dword ptr [ecx + 0f8h]
        push edx
        push ebp
        push 00h
        push 00h
        push ebx
        call draw_ogl_effect_material_polygon_10049430
        add esp, 028h
    loc_1004895c:
        mov eax, dword ptr [ogl_material_draw_view_10179e00]
        push eax
        push offset ogl_material_draw_view_101775e0
        push offset ogl_material_draw_view_101759e0
        push offset ogl_material_draw_view_101749e0
        call build_ogl_material_reflection_uv_10045e40
        mov ecx, dword ptr [ogl_material_draw_view_1017a76c]
        add esp, 010h
        mov edx, dword ptr [ecx + 05ch]
        xor ecx, ecx
        mov eax, dword ptr [edx + 0f8h]
        mov dword ptr [esp + 024h], eax
        mov eax, dword ptr [ogl_material_draw_view_10179e00]
        test eax, eax
        jle loc_100489b9
        mov eax, offset ogl_material_draw_view_101765e0 + 4
    loc_1004899c:
        mov edx, dword ptr [esp + 024h]
        inc ecx
        mov dword ptr [eax - 04h], edx
        mov dword ptr [eax], edx
        mov dword ptr [eax + 04h], edx
        mov dword ptr [eax + 08h], edx
        mov edx, dword ptr [ogl_material_draw_view_10179e00]
        add eax, 010h
        cmp ecx, edx
        jl loc_1004899c
    loc_100489b9:
        push 05h
        call glBegin
        mov eax, dword ptr [ogl_material_draw_view_101785e0]
        xor esi, esi
        test eax, eax
        jle loc_100489e6
        mov ebx, glArrayElement
    loc_100489d2:
        mov eax, dword ptr [4*esi + ogl_material_draw_view_10177de0]
        push eax
        call ebx
        mov eax, dword ptr [ogl_material_draw_view_101785e0]
        inc esi
        cmp esi, eax
        jl loc_100489d2
    loc_100489e6:
        call glEnd
        mov dword ptr [ogl_material_draw_view_1017a768], edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 010h
        ret
    }
}
// 10048A00..10048E73. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl submit_ogl_effect_material_chain_10048a00(void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push ebx
        xor edx, edx
        push ebp
        push esi
        cmp eax, edx
        push edi
        mov dword ptr [ogl_material_draw_view_1017a75c], edx
        mov dword ptr [ogl_material_draw_view_1017a768], edx
        mov bl, 01h
        je loc_10048e6e
        mov ebp, glVertexPointer
        mov edi, glTexCoordPointer
    loc_10048a2c:
        mov esi, dword ptr [esp + 014h]
        mov eax, dword ptr [esi]
        mov dword ptr [ogl_material_draw_view_1017a76c], eax
        mov ecx, dword ptr [eax + 050h]
        mov dword ptr [ogl_material_draw_view_1017a760], ecx
        mov eax, dword ptr [eax + 038h]
        cmp ecx, edx
        mov dword ptr [ogl_material_draw_view_1017a764], eax
        je loc_10048d21
        cmp eax, edx
        je loc_10048d21
        mov eax, dword ptr [esi + 028h]
        cmp byte ptr [eax], 00h
        jne loc_10048bbc
        test bl, bl
        jne loc_10048ba6
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov esi, 01h
        cmp eax, esi
        mov dword ptr [ogl_material_draw_view_1017a768], edx
        jle loc_10048ab4
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        cmp eax, edx
        je loc_10048a9a
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], edx
        push ecx
        call eax
        xor edx, edx
    loc_10048a9a:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048ab4
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        cmp eax, edx
        je loc_10048ab4
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push edx
        call eax
    loc_10048ab4:
        push offset ogl_material_draw_view_1016fac0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048ada
        cmp eax, 05h
        je loc_10048ada
        push offset ogl_material_draw_view_101726d0
        jmp loc_10048adf
    loc_10048ada:
        push offset ogl_material_draw_view_10179e48
    loc_10048adf:
        push 08h
        push 01406h
        push 02h
        call edi
        mov ebx, glColorPointer
        push offset ogl_material_draw_view_10172cd0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048b3c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048b21
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], esi
        inc ecx
        push ecx
        call eax
    loc_10048b21:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048b3c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_10048b3c
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc edx
        push edx
        call eax
    loc_10048b3c:
        push offset ogl_material_draw_view_1016fac0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048b62
        cmp eax, 05h
        je loc_10048b62
        push offset ogl_material_draw_view_10179e48
        jmp loc_10048b67
    loc_10048b62:
        push offset ogl_material_draw_view_101726d0
    loc_10048b67:
        push 08h
        push 01406h
        push 02h
        call edi
        push offset ogl_material_draw_view_10172cd0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048ba6
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048ba6
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push ecx
        call eax
    loc_10048ba6:
        mov edx, dword ptr [esp + 018h]
        mov eax, dword ptr [esp + 014h]
        push edx
        push eax
        mov bl, 01h
        call draw_ogl_material_strip_1004aca0
        jmp loc_10048d0f
    loc_10048bbc:
        test bl, bl
        je loc_10048cfe
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov esi, 01h
        cmp eax, esi
        mov dword ptr [ogl_material_draw_view_1017a768], edx
        jle loc_10048c0c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        cmp eax, edx
        je loc_10048bf2
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], edx
        push ecx
        call eax
        xor edx, edx
    loc_10048bf2:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048c0c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        cmp eax, edx
        je loc_10048c0c
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push edx
        call eax
    loc_10048c0c:
        push offset ogl_material_draw_view_101749e0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048c32
        cmp eax, 05h
        je loc_10048c32
        push offset ogl_material_draw_view_101775e0
        jmp loc_10048c37
    loc_10048c32:
        push offset ogl_material_draw_view_101741e0
    loc_10048c37:
        push 08h
        push 01406h
        push 02h
        call edi
        mov ebx, glColorPointer
        push offset ogl_material_draw_view_101765e0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048c94
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048c79
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], esi
        inc ecx
        push ecx
        call eax
    loc_10048c79:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048c94
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_10048c94
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc edx
        push edx
        call eax
    loc_10048c94:
        push offset ogl_material_draw_view_101749e0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048cba
        cmp eax, 05h
        je loc_10048cba
        push offset ogl_material_draw_view_101741e0
        jmp loc_10048cbf
    loc_10048cba:
        push offset ogl_material_draw_view_101775e0
    loc_10048cbf:
        push 08h
        push 01406h
        push 02h
        call edi
        push offset ogl_material_draw_view_101765e0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048cfe
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048cfe
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push ecx
        call eax
    loc_10048cfe:
        mov edx, dword ptr [esp + 018h]
        mov eax, dword ptr [esp + 014h]
        push edx
        push eax
        xor bl, bl
        call submit_ogl_expanded_material_patch_10048400
    loc_10048d0f:
        mov ecx, dword ptr [esp + 01ch]
        add esp, 08h
        mov edx, dword ptr [ecx + 01ch]
        mov dword ptr [esp + 014h], edx
        xor edx, edx
        jmp loc_10048d28
    loc_10048d21:
        mov eax, dword ptr [esi + 01ch]
        mov dword ptr [esp + 014h], eax
    loc_10048d28:
        cmp dword ptr [esp + 014h], edx
        jne loc_10048a2c
        test bl, bl
        jne loc_10048e6e
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov esi, 01h
        cmp eax, esi
        jle loc_10048d7c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        cmp eax, edx
        je loc_10048d62
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], edx
        push ecx
        call eax
        xor edx, edx
    loc_10048d62:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048d7c
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        cmp eax, edx
        je loc_10048d7c
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push edx
        call eax
    loc_10048d7c:
        push offset ogl_material_draw_view_1016fac0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048da2
        cmp eax, 05h
        je loc_10048da2
        push offset ogl_material_draw_view_101726d0
        jmp loc_10048da7
    loc_10048da2:
        push offset ogl_material_draw_view_10179e48
    loc_10048da7:
        push 08h
        push 01406h
        push 02h
        call edi
        mov ebx, glColorPointer
        push offset ogl_material_draw_view_10172cd0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048e04
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048de9
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], esi
        inc ecx
        push ecx
        call eax
    loc_10048de9:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048e04
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_10048e04
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc edx
        push edx
        call eax
    loc_10048e04:
        push offset ogl_material_draw_view_1016fac0
        push 010h
        push 01406h
        push 04h
        call ebp
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_10048e2a
        cmp eax, 05h
        je loc_10048e2a
        push offset ogl_material_draw_view_10179e48
        jmp loc_10048e2f
    loc_10048e2a:
        push offset ogl_material_draw_view_101726d0
    loc_10048e2f:
        push 08h
        push 01406h
        push 02h
        call edi
        push offset ogl_material_draw_view_10172cd0
        push 010h
        push 01406h
        push 04h
        call ebx
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], esi
        jle loc_10048e6e
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10048e6e
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push ecx
        call eax
    loc_10048e6e:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}
// 1004ACA0..1004B3A2. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl draw_ogl_material_strip_1004aca0(void*, std::uint32_t) {
    __asm {
        sub esp, 01ch
        mov ecx, dword ptr [esp + 020h]
        push ebx
        push ebp
        push esi
        mov eax, dword ptr [ecx + 04h]
        mov ebx, dword ptr [ecx + 010h]
        mov dword ptr [esp + 010h], eax
        xor eax, eax
        mov ax, word ptr [ecx + 0dh]
        inc ebx
        imul eax, ebx
        mov ebp, dword ptr [ecx + 08h]
        push edi
        lea edx, [eax + 2*eax]
        mov eax, dword ptr [ecx + 014h]
        lea esi, [eax + 8*edx]
        mov al, byte ptr [ecx + 0ch]
        test al, al
        jne loc_1004ace0
        mov al, byte ptr [ogl_material_draw_view_10072414]
        mov byte ptr [esp + 013h], 00h
        test al, al
        jne loc_1004ace5
    loc_1004ace0:
        mov byte ptr [esp + 013h], 01h
    loc_1004ace5:
        mov eax, dword ptr [ogl_material_draw_view_1017a76c]
        mov edx, dword ptr [esp + 034h]
        mov dword ptr [esp + 020h], eax
        lea ecx, [eax + 05ch]
        lea edi, [8*edx]
        sub edi, edx
        mov dword ptr [esp + 024h], ecx
        mov edx, dword ptr [ecx]
        lea edx, [edx + 4*edi + 024h]
        mov edi, dword ptr [ogl_configuration_masks_1016d960 + 08h]
        mov dword ptr [esp + 01ch], edx
        lea edx, [eax + 038h]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov dword ptr [esp + 028h], edx
        mov edx, dword ptr [ecx]
        cmp edi, dword ptr [edx + 4*eax + 08h]
        je loc_1004ad73
        xor edi, edi
        test eax, eax
        jl loc_1004ad63
        mov dword ptr [esp + 018h], 08h
        jmp loc_1004ad3a
    loc_1004ad36:
        mov ecx, dword ptr [esp + 024h]
    loc_1004ad3a:
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [esp + 018h]
        cmp edi, eax
        mov ecx, dword ptr [edx + ecx]
        setne al
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0ch]
        mov edx, dword ptr [esp + 018h]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        inc edi
        add edx, 04h
        cmp edi, eax
        mov dword ptr [esp + 018h], edx
        jle loc_1004ad36
    loc_1004ad63:
        mov ecx, dword ptr [esp + 020h]
        mov edx, dword ptr [ecx + 05ch]
        mov eax, dword ptr [edx + 4*eax + 08h]
        mov dword ptr [ogl_configuration_masks_1016d960 + 08h], eax
    loc_1004ad73:
        cmp dword ptr [ogl_capabilities_10075d60 + 07fh], 06h
        jne loc_1004ada8
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
        cmp ecx, 01h
        jle loc_1004adce
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1004adce
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
        jmp loc_1004adce
    loc_1004ada8:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_1004adce
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1004adce
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 01h
        inc ecx
        push ecx
        call eax
    loc_1004adce:
        mov edx, dword ptr [esp + 01ch]
        mov ecx, dword ptr [esp + 028h]
        mov eax, dword ptr [edx + 010h]
        mov edx, dword ptr [ecx + 4*eax]
        mov eax, dword ptr [edx + 08ch]
        mov ecx, dword ptr [4*eax + ogl_texture_names_1016d9d0]
        push ecx
        push 0de1h
        call glBindTexture
        mov eax, dword ptr [ogl_material_draw_view_1017a768]
        cmp ebx, 02h
        jne loc_1004b00e
        cmp ebp, eax
        je loc_1004ae23
        mov edx, dword ptr [ebp]
        push offset ogl_material_draw_view_10179e48 + 680h
        push offset ogl_material_draw_view_1016fac0 + 200h
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [edx + 08h]
    loc_1004ae23:
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_1004ae35
        mov eax, dword ptr [ogl_material_draw_view_10072408]
        lea edi, [eax - 01h]
        jmp loc_1004ae3e
    loc_1004ae35:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        lea edi, [ecx + 01h]
    loc_1004ae3e:
        mov ecx, dword ptr [esp + 014h]
        lea eax, [4*edi + ogl_material_draw_view_10179e48 + 600h]
        push eax
        mov eax, edi
        mov edx, dword ptr [ecx]
        shl eax, 04h
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        call dword ptr [edx + 08h]
        mov eax, dword ptr [esp + 034h]
        test eax, eax
        jne loc_1004ae87
        mov ecx, dword ptr [esp + 030h]
        mov al, byte ptr [ecx + 0fh]
        test al, al
        je loc_1004ae87
        mov edx, dword ptr [ebp]
        push 01h
        push esi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov ecx, dword ptr [esp + 014h]
        lea edx, [esi + 018h]
        push 01h
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 020h]
    loc_1004ae87:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        mov edx, dword ptr [esi]
        lea eax, [ecx + 2*ecx]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [esi + 04h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 4], edx
        mov edx, dword ptr [esi + 08h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 8], edx
        mov edx, dword ptr [esi + 0ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 18h], edx
        mov edx, dword ptr [esi + 010h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 1Ch], edx
        mov edx, dword ptr [esi + 014h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 20h], edx
        mov edx, dword ptr [esi + 018h]
        lea eax, [edi + 2*edi]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [esi + 01ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 4], edx
        mov edx, dword ptr [esi + 020h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 8], edx
        mov edx, dword ptr [esi + 024h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 18h], edx
        mov edx, dword ptr [esi + 028h]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 1Ch], edx
        mov edx, dword ptr [esi + 02ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e0 + 20h], edx
        mov eax, dword ptr [esp + 01ch]
        mov edx, dword ptr [eax + 04h]
        test edx, edx
        jle loc_1004b242
        mov edx, dword ptr [eax + 0ch]
        mov esi, dword ptr [esp + 014h]
        mov eax, edx
        add edx, 07h
        shl eax, 05h
        shl edx, 05h
        fld dword ptr [eax + ebp + 0c4h]
        fld dword ptr [eax + ebp + 0c8h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 018h]
        fld dword ptr [eax + ebp + 0d0h]
        fstp dword ptr [esp + 034h]
        fld st(0)
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 600h]
        fadd st(0), st(2)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 034h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 600h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 4h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 608h]
        fadd st(0), st(1)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 10h]
        fstp st(0)
        fld dword ptr [esp + 034h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_10179e48 + 608h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48 + 14h]
        fld dword ptr [eax + esi + 0d4h]
        fld dword ptr [eax + esi + 0d8h]
        fld dword ptr [eax + esi + 0dch]
        fstp dword ptr [esp + 018h]
        fld dword ptr [edx + esi]
        fstp dword ptr [esp + 034h]
        fld st(0)
        fmul dword ptr [4*edi + ogl_material_draw_view_10179e48 + 600h]
        fadd st(0), st(2)
        fstp dword ptr [8*edi + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 034h]
        fmul dword ptr [4*edi + ogl_material_draw_view_10179e48 + 600h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [8*edi + ogl_material_draw_view_10179e48 + 4h]
        fmul dword ptr [4*edi + ogl_material_draw_view_10179e48 + 608h]
        fadd st(0), st(1)
        fstp dword ptr [8*edi + ogl_material_draw_view_10179e48 + 10h]
        fstp st(0)
        fld dword ptr [esp + 034h]
        fmul dword ptr [4*edi + ogl_material_draw_view_10179e48 + 608h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [8*edi + ogl_material_draw_view_10179e48 + 14h]
        jmp loc_1004b242
    loc_1004b00e:
        cmp ebp, eax
        je loc_1004b039
        mov eax, dword ptr [esp + 030h]
        mov edx, dword ptr [ebp]
        push offset ogl_material_draw_view_10179e48 + 680h
        push offset ogl_material_draw_view_1016fac0 + 200h
        mov ecx, dword ptr [eax + 018h]
        mov eax, dword ptr [eax + 010h]
        push ecx
        push eax
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [edx]
    loc_1004b039:
        mov al, byte ptr [esp + 013h]
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        test al, al
        lea edi, [ecx - 01h]
        jne loc_1004b04d
        lea edi, [ecx + 01h]
    loc_1004b04d:
        mov eax, dword ptr [esp + 034h]
        test eax, eax
        jne loc_1004b0c6
        mov eax, dword ptr [esp + 030h]
        mov dl, byte ptr [eax + 0fh]
        test dl, dl
        je loc_1004b0c6
        mov eax, dword ptr [eax + 010h]
        mov edx, dword ptr [ebp]
        push eax
        push esi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov edx, dword ptr [esp + 014h]
        lea ecx, [ebx + 2*ebx]
        mov edx, dword ptr [edx]
        lea eax, [esi + 4*ecx]
        mov ecx, dword ptr [esp + 030h]
        mov dword ptr [esp + 034h], eax
        mov ecx, dword ptr [ecx + 010h]
        push ecx
        mov ecx, dword ptr [esp + 018h]
        push eax
        call dword ptr [edx + 020h]
        mov eax, dword ptr [esp + 030h]
        mov edx, dword ptr [ebp]
        push esi
        mov ecx, dword ptr [eax + 018h]
        mov eax, dword ptr [eax + 010h]
        push ecx
        push eax
        mov ecx, ebp
        call dword ptr [edx + 0ch]
        mov eax, dword ptr [esp + 034h]
        mov ecx, dword ptr [esp + 014h]
        push eax
        mov eax, dword ptr [esp + 034h]
        mov edx, dword ptr [ecx]
        mov ecx, dword ptr [eax + 018h]
        mov eax, dword ptr [eax + 010h]
        push ecx
        mov ecx, dword ptr [esp + 01ch]
        push eax
        call dword ptr [edx + 010h]
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
    loc_1004b0c6:
        test ebx, ebx
        jle loc_1004b124
        lea edx, [ebx + 2*ebx]
        lea eax, [esi + 08h]
        lea ecx, [ecx + 2*ecx]
        mov dword ptr [esp + 034h], ebx
        lea esi, [esi + 4*edx + 08h]
        lea edx, [edi + 2*edi]
        lea ecx, [4*ecx + ogl_material_draw_view_101738e0 + 8]
        lea edx, [4*edx + ogl_material_draw_view_101738e0 + 8]
    loc_1004b0ec:
        mov ebx, dword ptr [eax - 08h]
        add eax, 0ch
        mov dword ptr [ecx - 08h], ebx
        mov ebx, dword ptr [eax - 010h]
        mov dword ptr [ecx - 04h], ebx
        mov ebx, dword ptr [eax - 0ch]
        mov dword ptr [ecx], ebx
        mov ebx, dword ptr [esi - 08h]
        mov dword ptr [edx - 08h], ebx
        mov ebx, dword ptr [esi - 04h]
        mov dword ptr [edx - 04h], ebx
        mov ebx, dword ptr [esi]
        mov dword ptr [edx], ebx
        mov ebx, dword ptr [esp + 034h]
        add esi, 0ch
        add ecx, 018h
        add edx, 018h
        dec ebx
        mov dword ptr [esp + 034h], ebx
        jne loc_1004b0ec
    loc_1004b124:
        lea eax, [4*edi + ogl_material_draw_view_10179e48 + 600h]
        mov esi, dword ptr [esp + 014h]
        push eax
        mov eax, edi
        shl eax, 04h
        mov edx, dword ptr [esi]
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        mov eax, dword ptr [esp + 038h]
        mov ecx, dword ptr [eax + 018h]
        mov eax, dword ptr [eax + 010h]
        push ecx
        push eax
        mov ecx, esi
        call dword ptr [edx]
        mov ebx, eax
        mov eax, dword ptr [esp + 01ch]
        mov ecx, dword ptr [eax + 04h]
        test ecx, ecx
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        jle loc_1004b242
        mov edx, dword ptr [eax + 0ch]
        mov eax, edx
        mov dword ptr [esp + 028h], edx
        shl eax, 05h
        test ebx, ebx
        fld dword ptr [eax + ebp + 0c4h]
        fstp dword ptr [esp + 018h]
        fld dword ptr [eax + ebp + 0c8h]
        fstp dword ptr [esp + 034h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 024h]
        fld dword ptr [eax + ebp + 0d0h]
        fstp dword ptr [esp + 020h]
        jle loc_1004b1dc
        lea ebp, [8*ecx + ogl_material_draw_view_10179e48 + 4h]
        lea edx, [4*ecx + ogl_material_draw_view_10179e48 + 600h]
        mov esi, ebx
    loc_1004b1b0:
        fld dword ptr [esp + 034h]
        fmul dword ptr [edx]
        add edx, 08h
        add ebp, 010h
        dec esi
        fadd dword ptr [esp + 018h]
        fstp dword ptr [ebp - 014h]
        fld dword ptr [esp + 020h]
        fmul dword ptr [edx - 08h]
        fadd dword ptr [esp + 024h]
        fstp dword ptr [ebp - 010h]
        jne loc_1004b1b0
        mov edx, dword ptr [esp + 028h]
        mov esi, dword ptr [esp + 014h]
    loc_1004b1dc:
        fld dword ptr [eax + esi + 0d4h]
        add edx, 07h
        fstp dword ptr [esp + 018h]
        fld dword ptr [eax + esi + 0d8h]
        shl edx, 05h
        fstp dword ptr [esp + 034h]
        fld dword ptr [eax + esi + 0dch]
        test ebx, ebx
        fstp dword ptr [esp + 024h]
        fld dword ptr [edx + esi]
        fstp dword ptr [esp + 020h]
        jle loc_1004b242
        lea edx, [8*edi + ogl_material_draw_view_10179e48 + 4h]
        lea eax, [4*edi + ogl_material_draw_view_10179e48 + 600h]
        mov esi, ebx
    loc_1004b21e:
        fld dword ptr [esp + 034h]
        fmul dword ptr [eax]
        add eax, 08h
        add edx, 010h
        dec esi
        fadd dword ptr [esp + 018h]
        fstp dword ptr [edx - 014h]
        fld dword ptr [esp + 020h]
        fmul dword ptr [eax - 08h]
        fadd dword ptr [esp + 024h]
        fstp dword ptr [edx - 010h]
        jne loc_1004b21e
    loc_1004b242:
        mov al, byte ptr [esp + 013h]
        lea edx, [ebx + ebx]
        test al, al
        mov dword ptr [esp + 034h], edx
        mov ebp, edi
        jne loc_1004b255
        mov ebp, ecx
    loc_1004b255:
        mov esi, dword ptr [esp + 030h]
        mov eax, dword ptr [esi + 030h]
        test eax, eax
        je loc_1004b29c
        mov edx, dword ptr [ogl_material_draw_view_1017a76c]
        push offset ogl_material_draw_view_10172cd0
        push offset ogl_material_draw_view_101726d0
        push offset ogl_material_draw_view_10179e48
        mov edx, dword ptr [edx + 05ch]
        push offset ogl_material_draw_view_1016fac0
        push 01h
        mov edx, dword ptr [edx + 0f8h]
        push edx
        mov edx, dword ptr [esp + 034h]
        push edx
        push ecx
        push edi
        push eax
        call draw_ogl_effect_material_polygon_10049430
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        add esp, 028h
    loc_1004b29c:
        mov eax, dword ptr [esi + 034h]
        test eax, eax
        je loc_1004b2e1
        mov edx, dword ptr [ogl_material_draw_view_1017a76c]
        push offset ogl_material_draw_view_10172cd0
        push offset ogl_material_draw_view_101726d0
        push offset ogl_material_draw_view_10179e48
        mov edx, dword ptr [edx + 05ch]
        push offset ogl_material_draw_view_1016fac0
        push 00h
        lea ecx, [ecx + 2*ebx - 02h]
        mov edx, dword ptr [edx + 0f8h]
        push edx
        mov edx, dword ptr [esp + 034h]
        push edx
        lea edx, [edi + 2*ebx - 02h]
        push ecx
        push edx
        push eax
        call draw_ogl_effect_material_polygon_10049430
        add esp, 028h
    loc_1004b2e1:
        mov eax, dword ptr [esp + 034h]
        cmp eax, 02h
        jle loc_1004b38a
        mov esi, ebp
        mov ebx, eax
        lea ecx, [ebp + 2*ebp]
        lea eax, [8*ebp + ogl_material_draw_view_101726d0]
        shl esi, 04h
        push ebx
        push eax
        lea edx, [4*ecx + ogl_material_draw_view_101738e0]
        lea eax, [esi + ogl_material_draw_view_1016fac0]
        push edx
        push eax
        call build_ogl_material_reflection_uv_10045e40
        mov ecx, dword ptr [ogl_material_draw_view_1017a76c]
        add ebx, ebp
        add esp, 010h
        cmp ebp, ebx
        mov edx, dword ptr [ecx + 05ch]
        mov eax, dword ptr [edx + 0f8h]
        mov dword ptr [esp + 030h], eax
        jge loc_1004b351
        mov ecx, ebx
        lea eax, [esi + ogl_material_draw_view_10172cd0 + 4]
        sub ecx, ebp
    loc_1004b33c:
        mov edx, dword ptr [esp + 030h]
        mov dword ptr [eax - 04h], edx
        mov dword ptr [eax], edx
        mov dword ptr [eax + 04h], edx
        mov dword ptr [eax + 08h], edx
        add eax, 010h
        dec ecx
        jne loc_1004b33c
    loc_1004b351:
        push 05h
        call glBegin
        cmp ebp, ebx
        mov esi, ebp
        jge loc_1004b36d
        mov ebp, glArrayElement
    loc_1004b365:
        push esi
        call ebp
        inc esi
        cmp esi, ebx
        jl loc_1004b365
    loc_1004b36d:
        call glEnd
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [ogl_material_draw_view_10072408], edi
        pop edi
        pop esi
        pop ebp
        mov dword ptr [ogl_material_draw_view_1017a768], eax
        pop ebx
        add esp, 01ch
        ret
    loc_1004b38a:
        mov ecx, dword ptr [esp + 014h]
        mov dword ptr [ogl_material_draw_view_10072408], edi
        pop edi
        pop esi
        pop ebp
        mov dword ptr [ogl_material_draw_view_1017a768], ecx
        pop ebx
        add esp, 01ch
        ret
    }
}
}
