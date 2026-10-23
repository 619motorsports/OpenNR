#include "layout_file_list_lifecycle.h"
#include "application_profile.h"

namespace nr2003::menus {
// Preserve native sizing packets, captured rows, fresh callback state, and raw results.
__declspec(naked) std::uint32_t __fastcall resize_file_list_rows_00604dd0(void*, void*) {
    __asm {
        sub	esp, 014h
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        xor	ebx, ebx
        push	edi
        mov	eax, dword ptr [esi + 063h]
        mov	ecx, dword ptr [esi + 010h]
        mov	ebp, dword ptr [esi + 08h]
        mov	edx, dword ptr [esi + 09fh]
        mov	dword ptr [esp + 020h], eax
        mov	eax, dword ptr [esi + 097h]
        sub	ecx, ebp
        mov	dword ptr [esp + 014h], edx
        inc	ecx
        sub	eax, ebx
        mov	dword ptr [esp + 01ch], ecx
        je loc_00604e0c
        dec	eax
        je loc_00604e69
        mov	dword ptr [esi + 097h], ebx
    loc_00604e0c:
        mov	eax, dword ptr [esi + 09bh]
        mov	dword ptr [esi + 063h], eax
    loc_00604e15:
        mov	eax, dword ptr [esi + 063h]
        mov	edi, dword ptr [esp + 020h]
        cmp	edi, eax
        jne loc_00604e24
        cmp	ecx, edx
        je loc_00604e4e
    loc_00604e24:
        mov	edi, dword ptr [esi + 053h]
        mov	ecx, esi
        imul	edi, eax
        mov	eax, dword ptr [esi]
        add	edi, 03h
        push	edi
        push	edx
        call	dword ptr [eax + 024h]
        mov	ecx, dword ptr [esi + 0a7h]
        test	ecx, ecx
        je loc_00604e4e
        lea	eax, [edi - 012h]
        cmp	eax, 014h
        jle loc_00604e4e
        push	eax
        call resize_file_list_scrollbar_005fecf0
    loc_00604e4e:
        mov	esi, dword ptr [esi + 0cbh]
        pop	edi
        test	esi, esi
        je loc_00604ee9
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 014h
        jmp	dword ptr [edx]
    loc_00604e69:
        mov	edi, dword ptr [esi + 07bh]
        mov	dword ptr [esi + 063h], ebx
        mov	eax, dword ptr [esi + 06fh]
        mov	ebp, edi
        lea	eax, [ebp + 4*eax]
        cmp	edi, eax
        mov	dword ptr [esp + 018h], eax
        je loc_00604ec3
        mov	ebp, dword ptr [esi + 093h]
        mov	dword ptr [esp + 010h], 00h
    loc_00604e8e:
        mov	eax, dword ptr [edi]
        push	00h
        push	00h
        push	eax
        mov	ecx, ebp
        call text_width_005fa4d0
        cmp	eax, ebx
        jle loc_00604ea2
        mov	ebx, eax
    loc_00604ea2:
        mov	edx, dword ptr [esp + 010h]
        mov	eax, dword ptr [esp + 018h]
        add	edi, 04h
        inc	edx
        cmp	edi, eax
        mov	dword ptr [esp + 010h], edx
        jne loc_00604e8e
        mov	ecx, edx
        mov	edx, dword ptr [esp + 014h]
        mov	dword ptr [esi + 063h], ecx
        mov	ecx, dword ptr [esp + 01ch]
    loc_00604ec3:
        mov	eax, dword ptr [esi + 0a3h]
        mov	edi, dword ptr [esi + 063h]
        cmp	edi, eax
        jle loc_00604ed3
        mov	dword ptr [esi + 063h], eax
    loc_00604ed3:
        add	ebx, 015h
        cmp	ebx, edx
        jg loc_00604e15
        mov	dword ptr [esp + 014h], ebx
        mov	edx, ebx
        jmp loc_00604e15
    loc_00604ee9:
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 014h
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall clear_file_list_rows_00605510(void*, void*) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 06fh]
        test	eax, eax
        jle loc_0060555d
    loc_0060551c:
        mov	edi, dword ptr [esi + 07bh]
        mov	eax, dword ptr [edi]
        test	eax, eax
        je loc_0060552e
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060552e:
        mov	ebx, dword ptr [esi + 06fh]
        test	ebx, ebx
        je loc_00605556
        mov	eax, dword ptr [esi + 07bh]
        lea	ecx, [eax + 4*ebx]
        lea	eax, [edi + 04h]
        cmp	eax, ecx
        je loc_00605552
        mov	edx, edi
        sub	edx, eax
    loc_00605546:
        mov	edi, dword ptr [eax]
        mov	dword ptr [edx + eax], edi
        add	eax, 04h
        cmp	eax, ecx
        jne loc_00605546
    loc_00605552:
        dec	ebx
        mov	dword ptr [esi + 06fh], ebx
    loc_00605556:
        mov	eax, dword ptr [esi + 06fh]
        test	eax, eax
        jg loc_0060551c
    loc_0060555d:
        mov	eax, dword ptr [esi + 0afh]
        test	eax, eax
        jle loc_006055d0
    loc_00605567:
        mov	edi, dword ptr [esi + 0bbh]
        mov	ecx, dword ptr [esi + 0afh]
        mov	edx, edi
        lea	eax, [edx + 4*ecx]
        cmp	edi, eax
        je loc_006055c6
        mov	ecx, dword ptr [edi]
        push	ecx
        mov	ecx, dword ptr [esi + 0bfh]
        call unbind_view_identity_bridge_006137a0
        mov	ecx, dword ptr [edi]
        test	ecx, ecx
        je loc_00605597
        mov	edx, dword ptr [ecx]
        push	01h
        call	dword ptr [edx + 04h]
    loc_00605597:
        mov	edx, dword ptr [esi + 0afh]
        test	edx, edx
        je loc_006055c6
        mov	eax, dword ptr [esi + 0bbh]
        lea	ecx, [eax + 4*edx]
        lea	eax, [edi + 04h]
        cmp	eax, ecx
        je loc_006055bf
        sub	edi, eax
    loc_006055b3:
        mov	ebx, dword ptr [eax]
        mov	dword ptr [edi + eax], ebx
        add	eax, 04h
        cmp	eax, ecx
        jne loc_006055b3
    loc_006055bf:
        dec	edx
        mov	dword ptr [esi + 0afh], edx
    loc_006055c6:
        mov	eax, dword ptr [esi + 0afh]
        test	eax, eax
        jg loc_00605567
    loc_006055d0:
        mov	ecx, esi
        call resize_file_list_rows_00604dd0
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        pop	edi
        pop	esi
        pop	ebx
        jmp	dword ptr [edx + 08h]
    }
}
__declspec(naked) std::uint32_t __fastcall resize_file_list_scrollbar_005fecf0(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        cmp	eax, 014h
        jle loc_005fed13
        mov	ecx, dword ptr [ecx + 01d0h]
        push	esi
        push	eax
        mov	ecx, dword ptr [ecx]
        mov	eax, dword ptr [ecx + 010h]
        mov	esi, dword ptr [ecx + 08h]
        mov	edx, dword ptr [ecx]
        sub	eax, esi
        inc	eax
        push	eax
        call	dword ptr [edx + 024h]
        pop	esi
    loc_005fed13:
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall dispose_file_list_00606320(void*, void*) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        xor	ebx, ebx
        mov	al, byte ptr [esi + 016h]
        mov	dword ptr [esi], offset layout_file_list_table_006f97e0
        cmp	al, bl
        mov	dword ptr [esi + 01b2h], offset layout_file_list_link_table_006f97dc
        je loc_0060634e
        mov	ecx, dword ptr [esi + 012h]
        cmp	ecx, ebx
        je loc_0060634b
        mov	eax, dword ptr [ecx]
        push	01h
        call	dword ptr [eax + 04h]
    loc_0060634b:
        mov	dword ptr [esi + 012h], ebx
    loc_0060634e:
        mov	eax, dword ptr [esi + 01f8h]
        cmp	eax, ebx
        je loc_00606373
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
        mov	dword ptr [esi + 01f8h], ebx
        mov	dword ptr [esi + 01ech], ebx
        mov	dword ptr [esi + 01f0h], ebx
    loc_00606373:
        mov	eax, dword ptr [esi + 01e8h]
        cmp	eax, ebx
        je loc_00606398
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
        mov	dword ptr [esi + 01e8h], ebx
        mov	dword ptr [esi + 01dch], ebx
        mov	dword ptr [esi + 01e0h], ebx
    loc_00606398:
        mov	ecx, esi
        pop	esi
        pop	ebx
        jmp dispose_multiline_base_005fdbe0
    }
}
__declspec(naked) std::uint32_t __fastcall clear_file_list_control_006063b0(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        call clear_file_list_rows_00605510
        mov	edx, dword ptr [esi]
        push	00h
        mov	ecx, esi
        call	dword ptr [edx + 074h]
        mov	ecx, esi
        pop	esi
        jmp refresh_file_list_range_00606020
    }
}
__declspec(naked) std::uint32_t __fastcall clear_scroll_list_control_00607040(void*, void*) {
    __asm {
        mov	ecx, dword ptr [ecx + 09c9h]
        jmp clear_file_list_control_006063b0
    }
}
__declspec(naked) void* __fastcall destroy_file_list_00607310(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_file_list_00606320
        test	byte ptr [esp + 08h], 01h
        je loc_0060732c
        test	esi, esi
        je loc_0060732c
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060732c:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
}
