#include "layout_row_append.h"
namespace nr2003::menus {
// Preserve published allocation words, partial growth state, and the native child packets.
__declspec(naked) std::int32_t __fastcall append_row_list_text_00605640(void*, void*, const std::uint16_t*) {
    __asm {
        sub	esp, 0ch
        push	ebx
        push	esi
        mov	esi, dword ptr [esp + 018h]
        mov	ebx, ecx
        test	esi, esi
        mov	dword ptr [esp + 0ch], ebx
        jne loc_0060565f
        mov	eax, dword ptr [ebx + 06fh]
        pop	esi
        dec	eax
        pop	ebx
        add	esp, 0ch
        ret	04h
    loc_0060565f:
        push	esi
        call layout_text_length_005fa9d0
        lea	eax, [eax + eax + 02h]
        push	eax
        lea	eax, [esp + 010h]
        push	eax
        call mem_allocate_005cfce4
        add	esp, 0ch
        test	eax, eax
        je loc_00605880
        mov	eax, dword ptr [esp + 08h]
        test	eax, eax
        je loc_00605880
        push	ebp
        push	edi
        push	esi
        push	eax
        call copy_layout_text_005fa9f0
        mov	edi, dword ptr [ebx + 06fh]
        mov	eax, dword ptr [ebx + 073h]
        lea	ebp, [ebx + 06fh]
        add	esp, 08h
        cmp	edi, eax
        jl loc_00605707
        mov	ecx, dword ptr [ebp + 08h]
        mov	dword ptr [esp + 020h], 00h
        lea	esi, [ecx + eax]
        lea	eax, [esp + 020h]
        lea	edx, [4*esi]
        push	edx
        push	eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_00605807
        xor	eax, eax
        mov	dword ptr [ebp + 04h], esi
        test	edi, edi
        jle loc_006056f0
    loc_006056d8:
        mov	ecx, dword ptr [esp + 020h]
        lea	ecx, [ecx + 4*eax]
        test	ecx, ecx
        je loc_006056eb
        mov	edx, dword ptr [ebp + 0ch]
        mov	edx, dword ptr [edx + 4*eax]
        mov	dword ptr [ecx], edx
    loc_006056eb:
        inc	eax
        cmp	eax, edi
        jl loc_006056d8
    loc_006056f0:
        mov	eax, dword ptr [ebp + 0ch]
        test	eax, eax
        je loc_00605700
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_00605700:
        mov	eax, dword ptr [esp + 020h]
        mov	dword ptr [ebp + 0ch], eax
    loc_00605707:
        mov	edx, dword ptr [ebp + 0ch]
        lea	eax, [edx + 4*edi]
        test	eax, eax
        je loc_00605717
        mov	ecx, dword ptr [esp + 010h]
        mov	dword ptr [eax], ecx
    loc_00605717:
        inc	edi
        mov	dword ptr [ebp], edi
    loc_0060571b:
        lea	edx, [esp + 020h]
        push	0cfh
        push	edx
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_00605864
        mov	ecx, dword ptr [esp + 020h]
        test	ecx, ecx
        je loc_00605864
        mov	eax, dword ptr [ebx + 0bfh]
        lea	edx, [ebx + 07fh]
        push	eax
        mov	eax, dword ptr [ebx + 04fh]
        push	01h
        push	edx
        mov	edx, dword ptr [ebx + 04bh]
        push	eax
        push	edx
        push	00h
        push	00h
        call initialize_row_list_00604b10
        mov	edi, eax
        test	edi, edi
        mov	dword ptr [esp + 010h], edi
        je loc_00605864
        mov	eax, dword ptr [ebx]
        mov	esi, dword ptr [edi]
        mov	ecx, ebx
        call	dword ptr [eax + 010h]
        push	eax
        mov	ecx, edi
        call	dword ptr [esi + 0ch]
        mov	eax, dword ptr [ebx + 0b3h]
        lea	esi, [ebx + 0afh]
        mov	ebx, dword ptr [ebx + 0afh]
        cmp	ebx, eax
        jl loc_0060582a
        mov	ecx, dword ptr [esi + 08h]
        mov	dword ptr [esp + 020h], 00h
        lea	edi, [ecx + eax]
        lea	eax, [esp + 020h]
        lea	edx, [4*edi]
        push	edx
        push	eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_00605818
        xor	eax, eax
        mov	dword ptr [esi + 04h], edi
        test	ebx, ebx
        jle loc_006057de
    loc_006057c6:
        mov	ecx, dword ptr [esp + 020h]
        lea	ecx, [ecx + 4*eax]
        test	ecx, ecx
        je loc_006057d9
        mov	edx, dword ptr [esi + 0ch]
        mov	edx, dword ptr [edx + 4*eax]
        mov	dword ptr [ecx], edx
    loc_006057d9:
        inc	eax
        cmp	eax, ebx
        jl loc_006057c6
    loc_006057de:
        mov	eax, dword ptr [esi + 0ch]
        push	ebx
        push	eax
        mov	ecx, esi
        call discard_row_elements_006073d0
        mov	eax, dword ptr [esi + 0ch]
        test	eax, eax
        je loc_006057fa
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_006057fa:
        mov	ecx, dword ptr [esp + 020h]
        mov	edi, dword ptr [esp + 010h]
        mov	dword ptr [esi + 0ch], ecx
        jmp loc_0060582a
    loc_00605807:
        lea	ecx, [esp + 018h]
        push	ecx
        mov	ecx, ebp
        call row_text_end_00607390
        jmp loc_0060571b
    loc_00605818:
        lea	edx, [esp + 018h]
        mov	ecx, esi
        push	edx
        call row_child_end_006073b0
        mov	edi, dword ptr [esp + 010h]
        jmp loc_0060583b
    loc_0060582a:
        mov	ecx, dword ptr [esi]
        mov	eax, dword ptr [esi + 0ch]
        lea	eax, [eax + 4*ecx]
        test	eax, eax
        je loc_00605838
        mov	dword ptr [eax], edi
    loc_00605838:
        inc	ecx
        mov	dword ptr [esi], ecx
    loc_0060583b:
        mov	esi, dword ptr [esp + 014h]
        mov	ecx, dword ptr [esi + 0bfh]
        test	ecx, ecx
        je loc_00605853
        mov	edx, dword ptr [esi + 043h]
        push	edx
        push	edi
        call bind_view_identity_00613780
    loc_00605853:
        mov	eax, dword ptr [esi + 043h]
        mov	edx, dword ptr [edi]
        mov	ecx, edi
        mov	dword ptr [edi + 043h], eax
        call	dword ptr [edx + 014h]
        mov	ebx, dword ptr [esp + 014h]
    loc_00605864:
        mov	ecx, ebx
        call resize_file_list_rows_00604dd0
        mov	eax, dword ptr [ebx]
        mov	ecx, ebx
        call	dword ptr [eax + 08h]
        mov	eax, dword ptr [ebp]
        pop	edi
        pop	ebp
        pop	esi
        dec	eax
        pop	ebx
        add	esp, 0ch
        ret	04h
    loc_00605880:
        pop	esi
        or	eax, -01h
        pop	ebx
        add	esp, 0ch
        ret	04h
    }
}
__declspec(naked) void* __fastcall row_text_end_00607390(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [ecx]
        mov	ecx, dword ptr [ecx + 0ch]
        lea	edx, [ecx + 4*eax]
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], edx
        ret	04h
    }
}
__declspec(naked) void* __fastcall row_child_end_006073b0(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [ecx]
        mov	ecx, dword ptr [ecx + 0ch]
        lea	edx, [ecx + 4*eax]
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], edx
        ret	04h
    }
}
__declspec(naked) void __fastcall discard_row_elements_006073d0(void*, void*, void*, std::uint32_t) {
    __asm {
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall append_file_list_text_00606460(void*, void*, const std::uint16_t*) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        mov	esi, ecx
        push	eax
        mov	ecx, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [ecx]
        call append_row_list_text_00605640
        cmp	eax, -01h
        je loc_00606492
        mov	ecx, esi
        call refresh_file_list_range_00606020
        mov	ecx, dword ptr [esi + 0ah]
        call refresh_cached_layout_005fbca0
        mov	eax, 01h
        pop	esi
        ret	04h
    loc_00606492:
        xor	eax, eax
        pop	esi
        ret	04h
    }
}
__declspec(naked) void __fastcall refresh_cached_layout_005fbca0(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 029h]
        push	ecx
        push	eax
        call position_layout_0060d4d0
        add	esp, 08h
        _emit 0c3h
    }
}
}
