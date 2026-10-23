#include "layout_row_visibility.h"
#include "view_tables.h"
namespace nr2003::menus {
// Callback stack packets and the final child tail retain their native coordinates.
__declspec(naked) std::uint32_t __fastcall hide_row_list_00604fd0(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, ecx
        call hide_view_resource_006151e0
        mov	esi, dword ptr [edi + 0bbh]
        mov	eax, dword ptr [edi + 0afh]
        mov	ecx, esi
        lea	edi, [ecx + 4*eax]
        cmp	esi, edi
        je loc_00604ffc
    loc_00604fee:
        mov	ecx, dword ptr [esi]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 014h]
        add	esi, 04h
        cmp	esi, edi
        jne loc_00604fee
    loc_00604ffc:
        pop	edi
        pop	esi
        _emit 0c3h
    }
}
__declspec(naked) std::uint32_t __fastcall show_row_list_00605000(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	esi, ecx
        call show_view_resource_00615200
        mov	eax, dword ptr [esi + 05bh]
        test	eax, eax
        jl loc_00605023
        cmp	eax, dword ptr [esi + 0afh]
        jge loc_00605023
        mov	ecx, dword ptr [esi + 0bbh]
        lea	edi, [ecx + 4*eax]
        jmp loc_00605032
    loc_00605023:
        mov	edx, dword ptr [esi + 0afh]
        mov	ecx, dword ptr [esi + 0bbh]
        lea	edi, [ecx + 4*edx]
    loc_00605032:
        mov	edx, dword ptr [esi + 0afh]
        mov	ecx, dword ptr [esi + 0bbh]
        lea	edx, [ecx + 4*edx]
        cmp	edi, edx
        je loc_00605074
        push	ebx
        mov	ebx, dword ptr [esi + 05fh]
        sub	eax, ebx
        mov	ebx, dword ptr [esi + 0ch]
        imul	eax, dword ptr [esi + 053h]
        mov	ecx, dword ptr [edi]
        add	eax, ebx
        push	eax
        mov	eax, dword ptr [esi + 010h]
        mov	edx, dword ptr [ecx]
        add	eax, 05h
        push	eax
        call	dword ptr [edx + 01ch]
        mov	ecx, dword ptr [edi]
        pop	ebx
        mov	eax, dword ptr [ecx + 06fh]
        test	eax, eax
        jle loc_00605074
        mov	edx, dword ptr [ecx]
        pop	edi
        pop	esi
        jmp	dword ptr [edx + 018h]
    loc_00605074:
        pop	edi
        pop	esi
        _emit 0c3h
    }
}
}
