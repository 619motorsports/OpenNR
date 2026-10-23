#include "layout_row_list_construction.h"
#include "application_profile.h"
namespace nr2003::menus {
// Native public words and pending resource packets must retain their stack coordinates.
__declspec(naked) void* __fastcall initialize_row_list_00604b10(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint32_t*, std::uint32_t, void*) {
    __asm {
        mov	eax, dword ptr [esp + 0ch]
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 018h]
        mov	edx, dword ptr [esp + 0ch]
        push	esi
        push	edi
        xor	edi, edi
        push	edi
        mov	esi, ecx
        mov	ecx, dword ptr [esp + 01ch]
        push	edi
        push	ebp
        push	eax
        push	ecx
        push	edx
        mov	ecx, esi
        call initialize_view_resource_base_00614fd0
        lea	ebx, [esi + 07bh]
        mov	eax, 04h
        push	010h
        push	ebx
        mov	dword ptr [esi + 06fh], edi
        mov	dword ptr [esi + 073h], eax
        mov	dword ptr [esi + 077h], eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        jne loc_00604b57
        mov	dword ptr [ebx], edi
    loc_00604b57:
        lea	ebx, [esi + 0bbh]
        mov	eax, 04h
        push	010h
        push	ebx
        mov	dword ptr [esi + 0afh], edi
        mov	dword ptr [esi + 0b3h], eax
        mov	dword ptr [esi + 0b7h], eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        jne loc_00604b85
        mov	dword ptr [ebx], edi
    loc_00604b85:
        mov	eax, dword ptr [esp + 024h]
        mov	dword ptr [esi], offset layout_row_list_table_006f9768
        mov	dword ptr [esi + 0a7h], edi
        mov	dword ptr [esi + 0abh], edi
        mov	ecx, dword ptr [eax]
        mov	edx, dword ptr [eax + 04h]
        mov	dword ptr [esi + 07fh], ecx
        mov	ecx, dword ptr [eax + 08h]
        mov	dword ptr [esi + 083h], edx
        mov	edx, dword ptr [eax + 0ch]
        mov	eax, dword ptr [eax + 010h]
        mov	dword ptr [esi + 087h], ecx
        mov	ecx, dword ptr [esp + 01ch]
        mov	dword ptr [esi + 08bh], edx
        mov	edx, dword ptr [esp + 02ch]
        mov	dword ptr [esi + 08fh], eax
        mov	eax, dword ptr [esi + 07fh]
        mov	dword ptr [esi + 057h], edi
        push	eax
        mov	dword ptr [esi + 05bh], edi
        mov	dword ptr [esi + 05fh], edi
        mov	dword ptr [esi + 047h], edi
        mov	dword ptr [esi + 067h], edi
        mov	dword ptr [esi + 06bh], edi
        mov	dword ptr [esi + 0cbh], edi
        mov	dword ptr [esi + 04bh], ecx
        mov	dword ptr [esi + 04fh], ebp
        mov	dword ptr [esi + 0bfh], edx
        call resource_manager_00611db0
        mov	ecx, eax
        call load_layout_font_00612040
        mov	ebx, eax
        mov	eax, dword ptr [esp + 028h]
        cmp	eax, 01h
        mov	dword ptr [esi + 093h], ebx
        jne loc_00604c3f
        push	offset row_list_up_name_00756468
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        push	offset row_list_down_name_00756480
        mov	dword ptr [esi + 0c3h], eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        mov	dword ptr [esi + 0c7h], eax
    loc_00604c3f:
        cmp	ebx, edi
        je loc_00604c52
        mov	ecx, dword ptr [ebx + 010h]
        mov	edx, dword ptr [ebx + 0ch]
        lea	eax, [ecx + edx + 01h]
        mov	dword ptr [esi + 053h], eax
        jmp loc_00604c55
    loc_00604c52:
        mov	dword ptr [esi + 053h], edi
    loc_00604c55:
        lea	eax, [ebp - 02h]
        mov	ecx, dword ptr [esp + 028h]
        cdq
        idiv	dword ptr [esi + 053h]
        mov	edx, dword ptr [esp + 01ch]
        mov	dword ptr [esi + 097h], ecx
        mov	ecx, esi
        mov	dword ptr [esi + 0a3h], ebp
        mov	dword ptr [esi + 09fh], edx
        mov	dword ptr [esi + 063h], 0ffffffffh
        mov	dword ptr [esi + 09bh], eax
        call resize_file_list_rows_00604dd0
        mov	eax, esi
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	01ch
    }
}
__declspec(naked) std::uint32_t __fastcall dispose_row_list_00604ca0(void*, void*) {
    __asm {
        push	ebp
        push	esi
        mov	esi, ecx
        xor	ebp, ebp
        mov	eax, dword ptr [esi + 093h]
        mov	dword ptr [esi], offset layout_row_list_table_006f9768
        cmp	eax, ebp
        je loc_00604cc3
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_00604cc3:
        mov	eax, dword ptr [esi + 0c3h]
        cmp	eax, ebp
        je loc_00604cda
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_00604cda:
        mov	eax, dword ptr [esi + 0c7h]
        cmp	eax, ebp
        je loc_00604cf1
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_00604cf1:
        mov	eax, dword ptr [esi + 06fh]
        push	ebx
        push	edi
        mov	edi, dword ptr [esi + 07bh]
        mov	ecx, edi
        lea	ebx, [ecx + 4*eax]
        cmp	edi, ebx
        je loc_00604d18
    loc_00604d02:
        mov	eax, dword ptr [edi]
        cmp	eax, ebp
        je loc_00604d11
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_00604d11:
        add	edi, 04h
        cmp	edi, ebx
        jne loc_00604d02
    loc_00604d18:
        cmp	dword ptr [esi + 0afh], ebp
        jle loc_00604d87
    loc_00604d20:
        mov	edi, dword ptr [esi + 0bbh]
        mov	edx, dword ptr [esi + 0afh]
        mov	eax, edi
        lea	ecx, [eax + 4*edx]
        cmp	edi, ecx
        je loc_00604d7f
        mov	edx, dword ptr [edi]
        mov	ecx, dword ptr [esi + 0bfh]
        push	edx
        call unbind_view_identity_bridge_006137a0
        mov	ecx, dword ptr [edi]
        cmp	ecx, ebp
        je loc_00604d50
        mov	eax, dword ptr [ecx]
        push	01h
        call	dword ptr [eax + 04h]
    loc_00604d50:
        mov	edx, dword ptr [esi + 0afh]
        cmp	edx, ebp
        je loc_00604d7f
        mov	ecx, dword ptr [esi + 0bbh]
        lea	eax, [edi + 04h]
        lea	ecx, [ecx + 4*edx]
        cmp	eax, ecx
        je loc_00604d78
        sub	edi, eax
    loc_00604d6c:
        mov	ebx, dword ptr [eax]
        mov	dword ptr [edi + eax], ebx
        add	eax, 04h
        cmp	eax, ecx
        jne loc_00604d6c
    loc_00604d78:
        dec	edx
        mov	dword ptr [esi + 0afh], edx
    loc_00604d7f:
        cmp	dword ptr [esi + 0afh], ebp
        jg loc_00604d20
    loc_00604d87:
        mov	eax, dword ptr [esi + 0bbh]
        pop	edi
        cmp	eax, ebp
        pop	ebx
        je loc_00604dae
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
        mov	dword ptr [esi + 0bbh], ebp
        mov	dword ptr [esi + 0afh], ebp
        mov	dword ptr [esi + 0b3h], ebp
    loc_00604dae:
        mov	eax, dword ptr [esi + 07bh]
        cmp	eax, ebp
        je loc_00604dc7
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
        mov	dword ptr [esi + 07bh], ebp
        mov	dword ptr [esi + 06fh], ebp
        mov	dword ptr [esi + 073h], ebp
    loc_00604dc7:
        mov	ecx, esi
        pop	esi
        pop	ebp
        jmp dispose_view_resource_base_00615080
    }
}
__declspec(naked) void* __fastcall destroy_row_list_006072c0(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_row_list_00604ca0
        test	byte ptr [esp + 08h], 01h
        je loc_006072dc
        test	esi, esi
        je loc_006072dc
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_006072dc:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
}
