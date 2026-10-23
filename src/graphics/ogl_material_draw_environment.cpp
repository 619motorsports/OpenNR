#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// 10045E40..10045FD5. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl build_ogl_material_reflection_uv_10045e40(void*, void*, void*, std::uint32_t) {
    __asm {
        sub esp, 028h
        mov ecx, dword ptr [ogl_material_draw_view_1017a90c]
        push ebp
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 018h]
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [eax + 04h]
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [esp + 014h], ecx
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov dword ptr [esp + 01ch], eax
        mov eax, dword ptr [esp + 03ch]
        mov dword ptr [esp + 018h], edx
        test eax, eax
        lea ebp, [ecx + 024h]
        je loc_10045fd0
        push ebx
        mov ebx, dword ptr [esp + 03ch]
        push esi
        mov esi, dword ptr [esp + 03ch]
        push edi
        mov edi, dword ptr [esp + 03ch]
        mov dword ptr [esp + 010h], eax
    loc_10045e8b:
        fld dword ptr [edi]
        fsub dword ptr [esp + 020h]
        fld dword ptr [edi + 04h]
        fsub dword ptr [esp + 024h]
        fld dword ptr [edi + 08h]
        fsub dword ptr [esp + 028h]
        mov edx, 0be7ffffdh
        fst dword ptr [esp + 01ch]
        fmul dword ptr [esp + 01ch]
        fld st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fadd dword ptr [ogl_material_draw_view_1006667c]
        fstp dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 044h]
        fld dword ptr [esp + 044h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        sub edx, ecx
        shr edx, 1
        mov dword ptr [esp + 048h], edx
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 048h]
        fmul st(0), st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul dword ptr [esp + 048h]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul st(0), st(1)
        fstp dword ptr [esp + 048h]
        fstp st(0)
        fstp st(0)
        fld dword ptr [esp + 048h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 014h]
        fld dword ptr [esp + 048h]
        fmul st(0), st(1)
        fstp st(2)
        fstp st(0)
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 01ch]
        fld dword ptr [esp + 014h]
        fmul dword ptr [esi]
        fld st(1)
        fmul dword ptr [esi + 08h]
        faddp st(1), st(0)
        fld st(2)
        fmul dword ptr [esi + 04h]
        faddp st(1), st(0)
        fmul dword ptr [ogl_material_draw_view_10066678]
        fld st(0)
        fmul dword ptr [esi]
        fadd dword ptr [esp + 014h]
        fstp dword ptr [esp + 014h]
        fld st(0)
        fmul dword ptr [esi + 04h]
        fadd st(0), st(3)
        fstp dword ptr [esp + 018h]
        fmul dword ptr [esi + 08h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 01ch]
        fstp st(0)
        fstp st(0)
        lea eax, [esp + 014h]
        lea ecx, [esp + 02ch]
        push eax
        push ebp
        push ecx
        call transform_ogl_vector_10058100
        fld dword ptr [esp + 040h]
        fadd dword ptr [ogl_material_draw_view_100670fc]
        mov eax, dword ptr [esp + 01ch]
        add esp, 0ch
        add edi, 010h
        add esi, 0ch
        fdivr dword ptr [ogl_upload_one_100653d0]
        add ebx, 08h
        dec eax
        mov dword ptr [esp + 010h], eax
        fld dword ptr [esp + 034h]
        fadd dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld dword ptr [esp + 02ch]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 08h]
        fld dword ptr [esp + 030h]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [ebx - 04h]
        fstp st(0)
        fstp st(0)
        jne loc_10045e8b
        pop edi
        pop esi
        pop ebx
    loc_10045fd0:
        pop ebp
        add esp, 028h
        ret
    }
}
// 10045FE0..1004617D. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl build_ogl_material_indexed_reflection_uv_10045fe0(void*, void*, void*, std::uint32_t) {
    __asm {
        sub esp, 028h
        mov ecx, dword ptr [ogl_material_draw_view_1017a90c]
        push ebp
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 018h]
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [eax + 04h]
        mov eax, dword ptr [eax + 08h]
        mov dword ptr [esp + 014h], ecx
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov dword ptr [esp + 01ch], eax
        mov eax, dword ptr [esp + 03ch]
        mov dword ptr [esp + 018h], edx
        test eax, eax
        lea ebp, [ecx + 024h]
        je loc_10046178
        push ebx
        mov ebx, dword ptr [esp + 034h]
        push esi
        mov esi, dword ptr [esp + 03ch]
        push edi
        mov edi, dword ptr [esp + 044h]
        mov dword ptr [esp + 010h], eax
    loc_1004602b:
        mov eax, dword ptr [ebx]
        mov edx, 0be7ffffdh
        fld dword ptr [eax]
        fsub dword ptr [esp + 020h]
        fstp dword ptr [esp + 014h]
        fld dword ptr [eax + 04h]
        fsub dword ptr [esp + 024h]
        fstp dword ptr [esp + 018h]
        fld dword ptr [eax + 08h]
        fsub dword ptr [esp + 028h]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esp + 018h]
        fmul dword ptr [esp + 018h]
        faddp st(1), st(0)
        fld dword ptr [esp + 014h]
        fmul dword ptr [esp + 014h]
        faddp st(1), st(0)
        fadd dword ptr [ogl_material_draw_view_1006667c]
        fstp dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 044h]
        fld dword ptr [esp + 044h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        sub edx, ecx
        shr edx, 1
        mov dword ptr [esp + 048h], edx
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 048h]
        fmul st(0), st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul dword ptr [esp + 048h]
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [ogl_timing_low_scale_10065818]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fld dword ptr [esp + 014h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 014h]
        fld dword ptr [esp + 018h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 018h]
        fmulp st(1), st(0)
        fld dword ptr [esp + 018h]
        fmul dword ptr [esi + 04h]
        fld dword ptr [esp + 014h]
        fmul dword ptr [esi]
        faddp st(1), st(0)
        fld st(1)
        fmul dword ptr [esi + 08h]
        faddp st(1), st(0)
        fmul dword ptr [ogl_material_draw_view_10066678]
        fld st(0)
        fmul dword ptr [esi]
        fadd dword ptr [esp + 014h]
        fstp dword ptr [esp + 014h]
        fld st(0)
        fmul dword ptr [esi + 04h]
        fadd dword ptr [esp + 018h]
        fstp dword ptr [esp + 018h]
        fmul dword ptr [esi + 08h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 01ch]
        fstp st(0)
        lea eax, [esp + 014h]
        lea ecx, [esp + 02ch]
        push eax
        push ebp
        push ecx
        call transform_ogl_vector_10058100
        fld dword ptr [esp + 040h]
        fadd dword ptr [ogl_material_draw_view_100670fc]
        mov eax, dword ptr [esp + 01ch]
        add esp, 0ch
        add ebx, 04h
        add esi, 0ch
        fdivr dword ptr [ogl_upload_one_100653d0]
        add edi, 08h
        dec eax
        mov dword ptr [esp + 010h], eax
        fld dword ptr [esp + 034h]
        fadd dword ptr [ogl_upload_one_100653d0]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fld dword ptr [esp + 02ch]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [edi - 08h]
        fld dword ptr [esp + 030h]
        fmul dword ptr [ogl_noise_span_10065e38]
        fadd st(0), st(1)
        fmul st(0), st(2)
        fstp dword ptr [edi - 04h]
        fstp st(0)
        fstp st(0)
        jne loc_1004602b
        pop edi
        pop esi
        pop ebx
    loc_10046178:
        pop ebp
        add esp, 028h
        ret
    }
}
// 1004A470..1004A79E. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl begin_ogl_material_multitexture_1004a470(void*, void*, void*, void*) {
    __asm {
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        push ebx
        push ebp
        push esi
        push edi
        mov edi, 01h
        cmp eax, edi
        jle loc_1004a799
        mov esi, glEnable
        push 08037h
        call esi
        mov eax, dword ptr [ogl_material_draw_view_1007241c]
        mov ecx, dword ptr [ogl_material_draw_view_10072418]
        push eax
        push ecx
        call glPolygonOffset
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        cmp eax, 04h
        je loc_1004a630
        cmp eax, 05h
        je loc_1004a630
        cmp eax, 06h
        jne loc_1004a799
        call disable_ogl_lighting_1004c7d0
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 03fh]
        cmp ecx, edi
        jle loc_1004a516
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1004a4f9
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
        mov eax, dword ptr [ogl_capabilities_10075d60 + 03fh]
    loc_1004a4f9:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
        jle loc_1004a516
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test ecx, ecx
        je loc_1004a516
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        add eax, edx
        push eax
        call ecx
    loc_1004a516:
        push 0de1h
        call esi
        mov esi, glEnableClientState
        push 08074h
        call esi
        push 08076h
        call esi
        mov edi, glDisableClientState
        push 08075h
        call edi
        mov ebx, dword ptr [esp + 014h]
        mov ebp, glVertexPointer
        push ebx
        push 010h
        push 01406h
        push 04h
        call ebp
        push 08078h
        call esi
        mov eax, dword ptr [esp + 018h]
        push eax
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        mov ecx, dword ptr [esp + 020h]
        push ecx
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
        cmp ecx, 01h
        jle loc_1004a5d0
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1004a5b2
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], eax
        add edx, eax
        push edx
        call ecx
        mov eax, dword ptr [ogl_capabilities_10075d60 + 043h]
    loc_1004a5b2:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_1004a5d0
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test ecx, ecx
        je loc_1004a5d0
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        add eax, edx
        push eax
        call ecx
    loc_1004a5d0:
        push 0de1h
        call glEnable
        push 08074h
        call esi
        push 08076h
        call esi
        push 08075h
        call edi
        push ebx
        push 010h
        push 01406h
        push 04h
        call ebp
        push 08078h
        call esi
        mov eax, dword ptr [esp + 01ch]
        push eax
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        mov ecx, dword ptr [esp + 020h]
        push ecx
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_1004a630:
        call disable_ogl_lighting_1004c7d0
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
        jle loc_1004a673
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1004a659
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push edx
        call eax
    loc_1004a659:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], edi
        jle loc_1004a673
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a673
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push ecx
        call eax
    loc_1004a673:
        mov esi, glEnableClientState
        push 08076h
        call esi
        mov edi, glDisableClientState
        push 08075h
        call edi
        mov ebx, dword ptr [esp + 014h]
        mov ebp, glVertexPointer
        push ebx
        push 010h
        push 01406h
        push 04h
        call ebp
        push 08078h
        call esi
        mov edx, dword ptr [esp + 018h]
        push edx
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        mov eax, dword ptr [esp + 020h]
        push eax
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov ecx, 01h
        cmp eax, ecx
        jle loc_1004a719
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1004a6fe
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ecx
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc ecx
        push ecx
        call eax
        mov ecx, 01h
    loc_1004a6fe:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], ecx
        jle loc_1004a719
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a719
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc edx
        push edx
        call eax
    loc_1004a719:
        push 0de1h
        call glEnable
        push 08074h
        call esi
        push 08076h
        call esi
        push 08075h
        call edi
        push ebx
        push 010h
        push 01406h
        push 04h
        call ebp
        push 08078h
        call esi
        mov eax, dword ptr [esp + 01ch]
        push eax
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        mov ecx, dword ptr [esp + 020h]
        push ecx
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_1004a799
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1004a799
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push edx
        call eax
    loc_1004a799:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}
// 1004A7A0..1004A98D. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl end_ogl_material_multitexture_1004a7a0(std::uint32_t) {
    __asm {
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        cmp eax, 01h
        jle loc_1004a98c
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 07fh]
        push esi
        push edi
        mov edi, glDisable
        cmp ecx, 04h
        je loc_1004a85a
        cmp ecx, 05h
        je loc_1004a85a
        cmp ecx, 06h
        jne loc_1004a90d
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 03fh]
        cmp eax, 01h
        jle loc_1004a820
        mov edx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test edx, edx
        je loc_1004a807
        mov eax, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ecx
        add eax, ecx
        push eax
        call edx
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 03fh]
    loc_1004a807:
        cmp eax, 01h
        jle loc_1004a820
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a820
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        add ecx, edx
        push ecx
        call eax
    loc_1004a820:
        mov esi, glTexEnvf
        push 046040000h
        push 02200h
        push 02300h
        call esi
        push 046040000h
        push 08571h
        push 02300h
        call esi
        mov esi, glDisableClientState
        push 08074h
        call esi
        jmp loc_1004a8e6
    loc_1004a85a:
        cmp eax, 01h
        jle loc_1004a897
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1004a880
        mov eax, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push eax
        call ecx
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_1004a880:
        cmp eax, 01h
        jle loc_1004a897
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a897
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push ecx
        call eax
    loc_1004a897:
        push 086deh
        call edi
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_1004a8e0
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1004a8c4
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 01h
        inc edx
        push edx
        call eax
    loc_1004a8c4:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_1004a8e0
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a8e0
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        inc ecx
        push ecx
        call eax
    loc_1004a8e0:
        mov esi, glDisableClientState
    loc_1004a8e6:
        push 08078h
        call esi
        push 08076h
        call esi
        push 0de1h
        call edi
        push 00h
        push 0de1h
        call glBindTexture
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_1004a90d:
        cmp eax, 01h
        jle loc_1004a94b
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test ecx, ecx
        je loc_1004a934
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push edx
        call ecx
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
    loc_1004a934:
        cmp eax, 01h
        jle loc_1004a94b
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_1004a94b
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        push ecx
        call eax
    loc_1004a94b:
        push 08037h
        call edi
        push 00h
        push 00h
        call glPolygonOffset
        call reset_ogl_material_arrays_1004a3f0
        mov edx, dword ptr [esp + 0ch]
        push 03f800000h
        push 03f800000h
        push 03f800000h
        mov dword ptr [ogl_material_draw_view_10071aa0], edx
        mov dword ptr [ogl_configuration_masks_1016d960 + 08h], 00h
        call glColor3f
        pop edi
        pop esi
    loc_1004a98c:
        ret
    }
}
}
