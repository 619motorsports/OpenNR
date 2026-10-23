#include "layout_file_list_selection.h"
#include "application_profile.h"

namespace nr2003::menus {
// Preserve partial results and published range and observer argument homes.
__declspec(naked) std::uint32_t __fastcall select_file_list_row_00605a30(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 057h]
        cmp	eax, edx
        je loc_00605a70
        cmp	eax, dword ptr [ecx + 06fh]
        jge loc_00605a70
        test	eax, eax
        mov	dword ptr [ecx + 057h], eax
        mov	dword ptr [ecx + 05bh], eax
        jl loc_00605a66
        cmp	eax, dword ptr [ecx + 05fh]
        jge loc_00605a52
        mov	dword ptr [ecx + 05fh], eax
    loc_00605a52:
        mov	edx, dword ptr [ecx + 063h]
        push	esi
        mov	esi, dword ptr [ecx + 05fh]
        add	esi, edx
        cmp	eax, esi
        pop	esi
        jl loc_00605a66
        sub	eax, edx
        inc	eax
        mov	dword ptr [ecx + 05fh], eax
    loc_00605a66:
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 08h]
        mov	al, 01h
        ret	04h
    loc_00605a70:
        xor	al, al
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall notify_file_list_observers_00605fd0(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, ecx
        mov	eax, dword ptr [edi + 0ah]
        test	eax, eax
        je loc_00605ffa
        push	ecx
        mov	esi, esp
        call file_list_child_selection_00606840
        mov	ecx, 0fffffffeh
        push	0aaa4001h
        sub	ecx, eax
        push	edi
        mov	dword ptr [esi], ecx
        mov	ecx, dword ptr [edi + 0ah]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 040h]
    loc_00605ffa:
        mov	esi, dword ptr [edi + 01f8h]
        mov	eax, dword ptr [edi + 01ech]
        mov	ecx, esi
        lea	edi, [ecx + 4*eax]
        cmp	esi, edi
        je loc_0060601d
    loc_0060600f:
        mov	ecx, dword ptr [esi]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 04h]
        add	esi, 04h
        cmp	esi, edi
        jne loc_0060600f
    loc_0060601d:
        pop	edi
        pop	esi
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall refresh_file_list_range_00606020(void*, void*) {
    __asm {
        sub	esp, 08h
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 0ah]
        test	eax, eax
        je loc_0060605c
        mov	eax, dword ptr [esi]
        lea	ecx, [esp + 04h]
        push	ecx
        mov	ecx, esi
        call	dword ptr [eax + 084h]
        mov	edx, dword ptr [eax + 04h]
        mov	eax, dword ptr [eax]
        push	edx
        push	eax
        mov	ecx, esi
        call notify_multiline_range_005fdc20
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 080h]
        push	eax
        mov	ecx, esi
        call notify_multiline_selection_005fdc00
    loc_0060605c:
        pop	esi
        add	esp, 08h
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall set_file_list_selection_00606850(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	ebx
        mov	ebx, ecx
        cmp	eax, 010000h
        mov	dword ptr [ebx + 01bbh], 00h
        jl loc_006068f2
        push	ebp
        push	esi
        mov	esi, eax
        and	eax, 0ffffh
        mov	ebp, eax
        mov	eax, dword ptr [ebx + 01b7h]
        sar	esi, 010h
        push	edi
        mov	edi, dword ptr [eax]
        dec	esi
        mov	ecx, edi
        push	esi
        call select_file_list_row_00605a30
        test	esi, esi
        jl loc_006068a3
        cmp	esi, dword ptr [edi + 0afh]
        jge loc_006068a3
        mov	ecx, dword ptr [edi + 0bbh]
        lea	eax, [ecx + 4*esi]
        jmp loc_006068b2
    loc_006068a3:
        mov	edx, dword ptr [edi + 0afh]
        mov	eax, dword ptr [edi + 0bbh]
        lea	eax, [eax + 4*edx]
    loc_006068b2:
        mov	ecx, dword ptr [edi + 0afh]
        mov	edx, dword ptr [edi + 0bbh]
        lea	ecx, [edx + 4*ecx]
        cmp	eax, ecx
        je loc_006068d3
        mov	eax, dword ptr [eax]
        test	eax, eax
        je loc_006068d3
        push	ebp
        mov	ecx, eax
        call select_file_list_row_00605a30
    loc_006068d3:
        pop	edi
        pop	esi
        pop	ebp
        mov	ecx, ebx
        mov	dword ptr [ebx + 01bbh], 01h
        call refresh_file_list_range_00606020
        mov	ecx, ebx
        call notify_file_list_observers_00605fd0
        pop	ebx
        ret	04h
    loc_006068f2:
        mov	edx, dword ptr [ebx + 01b7h]
        push	eax
        mov	ecx, dword ptr [edx]
        call select_file_list_row_00605a30
        mov	ecx, ebx
        call refresh_file_list_range_00606020
        mov	ecx, ebx
        call notify_file_list_observers_00605fd0
        pop	ebx
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall set_scroll_list_selection_006070b0(void*, void*, std::uint32_t) {
    __asm {
        mov	ecx, dword ptr [ecx + 09c9h]
        jmp set_file_list_selection_00606850
    }
}
}
