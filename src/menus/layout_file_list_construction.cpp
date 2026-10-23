#include "layout_file_list_construction.h"
namespace nr2003::menus {
// Preserve the published style packet, original public output word, and nested call homes.
__declspec(naked) void* __fastcall initialize_layout_control_00605dc0(void*, void*, LayoutCursor*) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        sub	esp, 014h
        push	ebx
        push	ebp
        push	esi
        push	edi
        push	eax
        mov	esi, ecx
        call initialize_multiline_base_cursor_005fdbb0
        lea	ebp, [esi + 01b2h]
        lea	eax, [esi + 012h]
        xor	ebx, ebx
        xor	ecx, ecx
        mov	dword ptr [ebp], offset layout_file_list_link_base_table_006f9870
        mov	dword ptr [esi + 01b7h], eax
        xor	eax, eax
        mov	dword ptr [esi + 01bbh], ebx
        xor	edx, edx
        mov	dword ptr [esi + 01cbh], eax
        lea	edi, [esi + 01e8h]
        mov	eax, 04h
        push	010h
        mov	dword ptr [esi + 01c3h], edx
        mov	dword ptr [esi + 01c7h], ebx
        mov	dword ptr [esi + 01cfh], ecx
        push	edi
        mov	dword ptr [esi + 01dch], ebx
        mov	dword ptr [esi + 01e0h], eax
        mov	dword ptr [esi + 01e4h], eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        jne loc_00605e3d
        mov	dword ptr [edi], ebx
    loc_00605e3d:
        lea	edi, [esi + 01f8h]
        mov	eax, 04h
        push	010h
        push	edi
        mov	dword ptr [esi + 01ech], ebx
        mov	dword ptr [esi + 01f0h], eax
        mov	dword ptr [esi + 01f4h], eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        jne loc_00605e6b
        mov	dword ptr [edi], ebx
    loc_00605e6b:
        mov	ecx, dword ptr [esp + 028h]
        push	0cfh
        mov	dword ptr [esi], offset layout_file_list_table_006f97e0
        mov	dword ptr [ebp], offset layout_file_list_link_table_006f97dc
        mov	edi, dword ptr [ecx + 04h]
        mov	byte ptr [esi + 016h], bl
        mov	byte ptr [esi + 01d3h], bl
        mov	byte ptr [esi + 01d4h], bl
        lea	ecx, [edi + 01edh]
        lea	edx, [edi + 0305h]
        lea	eax, [edi + 01cch]
        mov	dword ptr [esp + 01ch], ecx
        mov	dword ptr [esp + 014h], edx
        mov	edx, dword ptr [edi + 02f5h]
        mov	dword ptr [esp + 018h], eax
        mov	eax, dword ptr [edi + 02f9h]
        lea	ecx, [esp + 02ch]
        mov	dword ptr [esi + 01bfh], ebx
        push	ecx
        mov	byte ptr [esi + 01d7h], 01h
        mov	dword ptr [esi + 01d8h], ebx
        mov	byte ptr [esi + 01d6h], bl
        mov	dword ptr [esp + 024h], edx
        mov	dword ptr [esp + 028h], eax
        mov	byte ptr [esi + 01b6h], 01h
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_00605f33
        mov	ecx, dword ptr [esp + 028h]
        cmp	ecx, ebx
        je loc_00605f33
        mov	edx, dword ptr [edi + 0441h]
        push	ebx
        lea	eax, [esp + 014h]
        push	edx
        mov	edx, dword ptr [edi + 0110h]
        push	eax
        mov	eax, dword ptr [edi + 010ch]
        push	edx
        mov	edx, dword ptr [edi + 0108h]
        add	eax, 011h
        push	eax
        mov	eax, dword ptr [edi + 0104h]
        push	edx
        push	eax
        call initialize_row_list_00604b10
        mov	edi, eax
        jmp loc_00605f35
    loc_00605f33:
        xor	edi, edi
    loc_00605f35:
        cmp	edi, ebx
        mov	dword ptr [esi + 012h], edi
        je loc_00605f5a
        mov	edx, dword ptr [edi]
        push	0ah
        mov	ecx, edi
        call	dword ptr [edx + 0ch]
        mov	eax, dword ptr [esi + 01b7h]
        mov	dword ptr [edi + 043h], esi
        mov	byte ptr [esi + 016h], 01h
        mov	ecx, dword ptr [eax]
        mov	dword ptr [ecx + 0cbh], ebp
    loc_00605f5a:
        mov	eax, esi
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 014h
        ret	04h
    }
}
}
