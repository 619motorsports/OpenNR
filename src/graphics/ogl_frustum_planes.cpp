#include "ogl_frustum_planes.h"
namespace nr::graphics {
const float ogl_frustum_minimum_near_10065568 = 0x1.47ae14p-7f;

// rend_ogl.dll 10004920..100049E0. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) std::uint32_t __fastcall publish_ogl_frustum_planes_10004920(void*) {
    __asm {
        fld dword ptr [ecx + 0beh]
        fcomp dword ptr [ogl_frustum_minimum_near_10065568]
        sub esp, 020h
        fnstsw ax
        and eax, 04100h
        jne loc_10004940
        fld dword ptr [ogl_frustum_minimum_near_10065568]
        jmp loc_10004946
    loc_10004940:
        fld dword ptr [ecx + 0beh]
    loc_10004946:
        fld dword ptr [ogl_upload_one_100653d0]
        fdiv dword ptr [ecx + 0beh]
        mov eax, dword ptr [ecx + 0c2h]
        mov dword ptr [esp + 0ch], eax
        mov al, byte ptr [ecx + 01ch]
        test al, al
        fld st(0)
        fmul dword ptr [ecx + 0c6h]
        fmul st(0), st(2)
        _emit 0d9h
        _emit 05ch
        _emit 024h
        _emit 000h
        fld st(0)
        fmul dword ptr [ecx + 0cah]
        fmul st(0), st(2)
        fstp dword ptr [esp + 04h]
        fld st(0)
        fmul dword ptr [ecx + 0ceh]
        fmul st(0), st(2)
        fstp dword ptr [esp + 018h]
        fmul dword ptr [ecx + 0d2h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 01ch]
        fstp dword ptr [esp + 08h]
        je loc_100049b3
        fld dword ptr [esp + 04h]
        fchs
        fstp dword ptr [esp + 010h]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 000h
        fchs
        fstp dword ptr [esp + 014h]
        jmp loc_100049c3
    loc_100049b3:
        _emit 08bh
        _emit 054h
        _emit 024h
        _emit 000h
        mov eax, dword ptr [esp + 04h]
        mov dword ptr [esp + 010h], edx
        mov dword ptr [esp + 014h], eax
    loc_100049c3:
        lea edx, [esp + 08h]
        push 01h
        lea eax, [ecx + 02dh]
        push edx
        add ecx, 01dh
        push eax
        push ecx
        mov ecx, dword ptr [ogl_frustum_plane_manager_1017a914]
        call initialize_ogl_frustum_planes_1004bd80
        add esp, 020h
        ret
    }
}
// rend_ogl.dll 1004BD80..1004C01A. Preserve original public words, exposed packet, and x87 order.
__declspec(naked) std::uint32_t __fastcall initialize_ogl_frustum_planes_1004bd80(void*, void*, const void*, const void*, const void*, std::uint32_t) {
    __asm {
        mov al, byte ptr [esp + 010h]
        sub esp, 06ch
        push ebx
        push ebp
        xor ebx, ebx
        push esi
        push edi
        cmp al, bl
        mov eax, dword ptr [esp + 088h]
        mov edi, ecx
        je loc_1004bda1
        fld dword ptr [eax + 04h]
        fdiv dword ptr [eax]
        jmp loc_1004bda7
    loc_1004bda1:
        fld dword ptr [ogl_upload_one_100653d0]
    loc_1004bda7:
        fld st(0)
        fmul dword ptr [eax + 0ch]
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [eax + 04h]
        mov dword ptr [esp + 01ch], ecx
        mov dword ptr [esp + 064h], edx
        mov ecx, edx
        mov edx, dword ptr [eax]
        fstp dword ptr [esp + 08ch]
        mov dword ptr [esp + 040h], ecx
        mov ecx, edx
        fld st(0)
        fmul dword ptr [eax + 08h]
        mov dword ptr [esp + 028h], ecx
        mov dword ptr [esp + 058h], edx
        mov edx, dword ptr [eax + 04h]
        lea ebp, [edi + 01808h]
        mov dword ptr [esp + 034h], edx
        mov dword ptr [esp + 04ch], edx
        fstp dword ptr [esp + 010h]
        lea edx, [esp + 028h]
        fld st(0)
        fmul dword ptr [eax + 010h]
        fstp dword ptr [esp + 088h]
        fmul dword ptr [eax + 014h]
        fld dword ptr [eax + 0ch]
        fchs
        fst dword ptr [esp + 020h]
        fld dword ptr [eax + 010h]
        fchs
        fst dword ptr [esp + 024h]
        fld dword ptr [esp + 08ch]
        fchs
        fst dword ptr [esp + 08ch]
        fstp dword ptr [esp + 068h]
        fld dword ptr [esp + 088h]
        fchs
        fst dword ptr [esp + 06ch]
        fld dword ptr [esp + 010h]
        fchs
        fst dword ptr [esp + 088h]
        fstp dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 08ch]
        fstp dword ptr [esp + 048h]
        fld dword ptr [eax + 08h]
        fchs
        fstp dword ptr [esp + 05ch]
        mov dword ptr [esp + 038h], ecx
        lea ecx, [esp + 034h]
        fstp dword ptr [esp + 060h]
        push ecx
        push edx
        fstp dword ptr [esp + 034h]
        fld dword ptr [eax + 014h]
        mov eax, dword ptr [esp + 090h]
        mov ecx, ebp
        fchs
        fstp dword ptr [esp + 038h]
        mov dword ptr [esp + 058h], eax
        lea eax, [esp + 024h]
        fchs
        fst dword ptr [esp + 044h]
        fstp dword ptr [esp + 05ch]
        push eax
        call create_ogl_frustum_plane_1004c090
        lea edx, [esp + 04ch]
        lea eax, [esp + 040h]
        push edx
        lea edx, [esp + 05ch]
        lea ecx, [edi + 01818h]
        push eax
        push edx
        mov dword ptr [esp + 01ch], ecx
        call create_ogl_frustum_plane_1004c090
        lea eax, [esp + 040h]
        lea ecx, [edi + 01828h]
        lea edx, [esp + 064h]
        push eax
        mov dword ptr [esp + 018h], ecx
        push edx
        lea eax, [esp + 024h]
        push eax
        call create_ogl_frustum_plane_1004c090
        lea edx, [esp + 028h]
        lea eax, [esp + 034h]
        push edx
        lea edx, [esp + 050h]
        lea ecx, [edi + 01838h]
        push eax
        push edx
        mov dword ptr [esp + 024h], ecx
        call create_ogl_frustum_plane_1004c090
        lea eax, [esp + 058h]
        lea edx, [esp + 01ch]
        push eax
        lea eax, [esp + 02ch]
        lea ecx, [edi + 01848h]
        push edx
        push eax
        mov dword ptr [esp + 098h], ecx
        call create_ogl_frustum_plane_1004c090
        lea edx, [esp + 034h]
        lea eax, [esp + 064h]
        push edx
        lea edx, [esp + 044h]
        lea ecx, [edi + 01858h]
        push eax
        push edx
        mov dword ptr [esp + 094h], ecx
        call create_ogl_frustum_plane_1004c090
        mov eax, dword ptr [esp + 084h]
        lea esi, [edi + 04h]
        push eax
        push esi
        mov word ptr [edi + 01868h], bx
        call transpose_ogl_matrix3_10057ec0
        mov eax, dword ptr [esp + 088h]
        lea ecx, [esp + 078h]
        push ecx
        lea edx, [esi + 024h]
        fld dword ptr [eax]
        fchs
        fstp dword ptr [esp + 07ch]
        fld dword ptr [eax + 04h]
        fchs
        fstp dword ptr [esp + 080h]
        fld dword ptr [eax + 08h]
        fchs
        fstp dword ptr [esp + 084h]
        push esi
        push edx
        call transform_ogl_vector_10058100
        mov eax, 03f800000h
        add esp, 014h
        mov dword ptr [edi + 01804h], esi
        mov dword ptr [esi + 030h], eax
        mov dword ptr [esi + 040h], eax
        mov dword ptr [esi + 050h], eax
        mov eax, dword ptr [esp + 08ch]
        push esi
        push eax
        lea ecx, [esi + 060h]
        mov dword ptr [esi + 034h], ebx
        mov dword ptr [esi + 038h], ebx
        mov dword ptr [esi + 03ch], ebx
        mov dword ptr [esi + 044h], ebx
        mov dword ptr [esi + 048h], ebx
        mov dword ptr [esi + 04ch], ebx
        mov dword ptr [esi + 054h], ebx
        mov dword ptr [esi + 058h], ebx
        mov dword ptr [esi + 05ch], ebx
        call transform_ogl_frustum_plane_1004c130
        mov ecx, dword ptr [esp + 088h]
        push esi
        push ecx
        lea ecx, [esi + 070h]
        call transform_ogl_frustum_plane_1004c130
        mov edx, dword ptr [esp + 010h]
        push esi
        push edx
        lea ecx, [esi + 080h]
        call transform_ogl_frustum_plane_1004c130
        push esi
        push ebp
        lea ecx, [esi + 090h]
        call transform_ogl_frustum_plane_1004c130
        mov eax, dword ptr [esp + 014h]
        push esi
        push eax
        lea ecx, [esi + 0a0h]
        call transform_ogl_frustum_plane_1004c130
        mov ecx, dword ptr [esp + 018h]
        push esi
        push ecx
        lea ecx, [esi + 0b0h]
        call transform_ogl_frustum_plane_1004c130
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 06ch
        ret 010h
    }
}
}
