#include "layout_repeat_values.h"
#include "application_profile.h"

namespace nr2003::menus {
// Native public words also hold cached resources and the published allocation output.
__declspec(naked) void* __fastcall initialize_repeat_button_values_005ff0b0(void*, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, const char*, const char*, const char*, const char*) {
    __asm {
        mov	eax, dword ptr [esp + 018h]
        mov	edx, dword ptr [esp + 010h]
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        mov	ecx, dword ptr [esp + 020h]
        push	edi
        push	eax
        mov	eax, dword ptr [esp + 020h]
        push	ecx
        mov	ecx, dword ptr [esp + 020h]
        push	edx
        mov	edx, dword ptr [esp + 020h]
        push	eax
        push	ecx
        push	edx
        mov	ecx, esi
        call initialize_multiline_base_005fdb60
        mov	ecx, dword ptr [esp + 02ch]
        mov	edx, dword ptr [esp + 034h]
        lea	eax, [esi + 012h]
        xor	edi, edi
        mov	dword ptr [esi + 01b2h], eax
        mov	eax, dword ptr [esp + 030h]
        mov	dword ptr [esi + 01beh], edi
        mov	dword ptr [esi + 01c2h], edi
        mov	dword ptr [esi + 01beh], eax
        mov	dword ptr [esi + 01b6h], eax
        mov	eax, dword ptr [esp + 038h]
        mov	dword ptr [esi], offset layout_repeat_button_table_006f92a0
        cmp	eax, edi
        mov	byte ptr [esi + 016h], 00h
        mov	dword ptr [esi + 01cbh], ecx
        mov	dword ptr [esi + 01c2h], edx
        mov	dword ptr [esi + 01c7h], 0ah
        je loc_005ff13a
        mov	dword ptr [esi + 01bah], eax
        jmp loc_005ff144
    loc_005ff13a:
        mov	dword ptr [esi + 01bah], 01h
    loc_005ff144:
        cmp	ecx, edi
        jne loc_005ff156
        mov	ecx, dword ptr [esi + 01bah]
        neg	ecx
        mov	dword ptr [esi + 01bah], ecx
    loc_005ff156:
        mov	edx, dword ptr [esp + 03ch]
        mov	byte ptr [esi + 01c6h], 00h
        push	edx
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        mov	ebx, eax
        mov	eax, dword ptr [esp + 040h]
        push	eax
        mov	dword ptr [esi + 01cfh], ebx
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        mov	ecx, dword ptr [esp + 044h]
        mov	dword ptr [esp + 01ch], eax
        push	ecx
        mov	dword ptr [esi + 01d3h], eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        mov	edx, dword ptr [esp + 048h]
        mov	dword ptr [esp + 018h], eax
        push	edx
        mov	dword ptr [esi + 01d7h], eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        xor	ebp, ebp
        mov	dword ptr [esp + 014h], eax
        test	ebx, ebx
        mov	dword ptr [esi + 01dbh], eax
        je loc_005ff210
        mov	eax, dword ptr [ebx + 0ch]
        push	eax
        mov	dword ptr [esp + 02ch], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        test	eax, eax
        jle loc_005ff1f0
        mov	eax, dword ptr [esp + 028h]
        push	eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	edi, eax
    loc_005ff1f0:
        mov	ecx, dword ptr [esp + 028h]
        push	ecx
        call bitmap_height_0061a8d0
        add	esp, 04h
        test	eax, eax
        jle loc_005ff210
        mov	edx, dword ptr [esp + 028h]
        push	edx
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	ebp, eax
    loc_005ff210:
        mov	eax, dword ptr [esp + 01ch]
        test	eax, eax
        je loc_005ff25b
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 02ch], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	edi, eax
        jge loc_005ff23b
        mov	eax, dword ptr [esp + 028h]
        push	eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	edi, eax
    loc_005ff23b:
        mov	ecx, dword ptr [esp + 028h]
        push	ecx
        call bitmap_height_0061a8d0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005ff25b
        mov	edx, dword ptr [esp + 028h]
        push	edx
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	ebp, eax
    loc_005ff25b:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        je loc_005ff2a6
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 02ch], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	edi, eax
        jge loc_005ff286
        mov	eax, dword ptr [esp + 028h]
        push	eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	edi, eax
    loc_005ff286:
        mov	ecx, dword ptr [esp + 028h]
        push	ecx
        call bitmap_height_0061a8d0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005ff2a6
        mov	edx, dword ptr [esp + 028h]
        push	edx
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	ebp, eax
    loc_005ff2a6:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        je loc_005ff2f1
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 02ch], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	edi, eax
        jge loc_005ff2d1
        mov	eax, dword ptr [esp + 028h]
        push	eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	edi, eax
    loc_005ff2d1:
        mov	ecx, dword ptr [esp + 028h]
        push	ecx
        call bitmap_height_0061a8d0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005ff2f1
        mov	edx, dword ptr [esp + 028h]
        push	edx
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	ebp, eax
    loc_005ff2f1:
        test	ebx, ebx
        je loc_005ff331
        lea	eax, [esp + 028h]
        push	04bh
        push	eax
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_005ff324
        mov	ecx, dword ptr [esp + 028h]
        test	ecx, ecx
        je loc_005ff324
        mov	edx, dword ptr [esp + 024h]
        mov	eax, dword ptr [esp + 020h]
        push	ebp
        push	edi
        push	ebx
        push	edx
        push	eax
        call initialize_repeat_button_sprite_005fed20
        jmp loc_005ff326
    loc_005ff324:
        xor	eax, eax
    loc_005ff326:
        test	eax, eax
        mov	dword ptr [esi + 012h], eax
        je loc_005ff331
        mov	byte ptr [esi + 016h], 01h
    loc_005ff331:
        mov	al, byte ptr [esi + 016h]
        test	al, al
        jne loc_005ff3a2
        test	ebx, ebx
        je loc_005ff349
        push	ebx
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff349:
        mov	eax, dword ptr [esp + 01ch]
        test	eax, eax
        je loc_005ff35e
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff35e:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        je loc_005ff373
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff373:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        je loc_005ff388
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff388:
        xor	eax, eax
        mov	dword ptr [esi + 01cfh], eax
        mov	dword ptr [esi + 01d3h], eax
        mov	dword ptr [esi + 01d7h], eax
        mov	dword ptr [esi + 01dbh], eax
    loc_005ff3a2:
        mov	eax, esi
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	038h
    }
}
}
