#include "menu_column_commands.h"
#include "layout_column_row_selection.h"
#include "layout_column_cells.h"
#include "layout_column_style.h"
namespace nr2003::menus {
// Preserve captured lists, public row words, and nested cell/allocator packets.
__declspec(naked) std::uint32_t __fastcall clear_menu_column_row_0048cde0(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, dword ptr [ecx + 0dh]
        test	esi, esi
        push	edi
        je	loc_0048ce1a
        mov	edi, dword ptr [esp + 0ch]
        test	edi, edi
        jl	loc_0048ce1a
        mov	ecx, esi
        call column_control_row_count_006090a0
        cmp	edi, eax
        jge	loc_0048ce1a
        push offset menu_column_blank_first_0073c124
        push	00h
        push	edi
        mov	ecx, esi
        call set_column_cell_default_00608e50
        push offset menu_column_blank_second_0073c128
        push	01h
        push	edi
        mov	ecx, esi
        call set_column_cell_default_00608e50
    loc_0048ce1a:
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall clear_menu_column_rows_0048ce20(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, ecx
        mov	ecx, dword ptr [edi + 0dh]
        test	ecx, ecx
        je	loc_0048ce4b
        xor	esi, esi
        call column_control_row_count_006090a0
        test	eax, eax
        jle	loc_0048ce4b
    loc_0048ce36:
        push	esi
        mov	ecx, edi
        call clear_menu_column_row_0048cde0
        mov	ecx, dword ptr [edi + 0dh]
        inc	esi
        call column_control_row_count_006090a0
        cmp	esi, eax
        jl	loc_0048ce36
    loc_0048ce4b:
        pop	edi
        pop	esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall enable_menu_column_row_0048ce50(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, dword ptr [ecx + 0dh]
        test	esi, esi
        push	edi
        je	loc_0048ce78
        mov	edi, dword ptr [esp + 0ch]
        test	edi, edi
        jl	loc_0048ce78
        mov	ecx, esi
        call column_control_row_count_006090a0
        cmp	edi, eax
        jge	loc_0048ce78
        push	01h
        push	-01h
        push	edi
        mov	ecx, esi
        call set_column_style_00608840
    loc_0048ce78:
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall disable_menu_column_row_0048ce80(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, dword ptr [ecx + 0dh]
        test	esi, esi
        push	edi
        je	loc_0048cea8
        mov	edi, dword ptr [esp + 0ch]
        test	edi, edi
        jl	loc_0048cea8
        mov	ecx, esi
        call column_control_row_count_006090a0
        cmp	edi, eax
        jge	loc_0048cea8
        push	00h
        push	-01h
        push	edi
        mov	ecx, esi
        call set_column_style_00608840
    loc_0048cea8:
        pop	edi
        pop	esi
        ret	04h
    }
}
}
