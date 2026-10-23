#include "layout_repeat_button.h"
#include "application_profile.h"

namespace nr2003::menus {
// The factory retains its native 16-byte frame and nested public argument homes.
__declspec(naked) std::uint32_t __fastcall draw_repeat_button_sprite_005fed60(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 047h]
        push	00h
        push	00h
        push	00h
        mov	edx, dword ptr [eax + 0ch]
        mov	eax, dword ptr [ecx + 0ch]
        push	00h
        mov	ecx, dword ptr [ecx + 08h]
        push	00h
        push	edx
        add	eax, dword ptr [esp + 020h]
        push	eax
        mov	eax, dword ptr [esp + 020h]
        add	ecx, eax
        push	ecx
        call draw_scaled_tiled_bitmap_0061a920
        add	esp, 020h
        ret	08h
    }
}
__declspec(naked) void* __fastcall initialize_layout_control_005fed90(void*, void*, LayoutCursor*) {
    __asm {
        sub	esp, 010h
        push	ebx
        push	ebp
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 024h]
        mov	esi, ecx
        push	edi
        call initialize_multiline_base_cursor_005fdbb0
        mov	edi, dword ptr [edi + 04h]
        lea	eax, [esi + 012h]
        mov	dword ptr [esi + 01b2h], eax
        xor	ebp, ebp
        mov	eax, dword ptr [edi + 0435h]
        mov	ecx, dword ptr [edi + 0439h]
        mov	dword ptr [esi + 01beh], ebp
        mov	dword ptr [esi + 01c2h], ebp
        mov	dword ptr [esi + 01beh], eax
        mov	dword ptr [esi + 01b6h], eax
        mov	eax, dword ptr [edi + 043dh]
        mov	dword ptr [esi + 01c2h], ecx
        mov	ecx, dword ptr [edi + 0441h]
        cmp	eax, ebp
        mov	dword ptr [esi], offset layout_repeat_button_table_006f92a0
        mov	byte ptr [esi + 016h], 00h
        mov	dword ptr [esi + 01c7h], 0ah
        mov	dword ptr [esi + 01cbh], ecx
        je loc_005fee0d
        mov	dword ptr [esi + 01bah], eax
        jmp loc_005fee17
    loc_005fee0d:
        mov	dword ptr [esi + 01bah], 01h
    loc_005fee17:
        cmp	ecx, ebp
        jne loc_005fee29
        mov	edx, dword ptr [esi + 01bah]
        neg	edx
        mov	dword ptr [esi + 01bah], edx
    loc_005fee29:
        lea	eax, [edi + 01cch]
        mov	byte ptr [esi + 01c6h], 00h
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        lea	ecx, [edi + 020eh]
        mov	ebx, eax
        push	ecx
        mov	dword ptr [esi + 01cfh], ebx
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        lea	edx, [edi + 01edh]
        mov	dword ptr [esp + 014h], eax
        push	edx
        mov	dword ptr [esi + 01d3h], eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        mov	dword ptr [esp + 018h], eax
        mov	dword ptr [esi + 01d7h], eax
        lea	eax, [edi + 022fh]
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call load_bitmap_name_00611f50
        test	ebx, ebx
        mov	dword ptr [esp + 01ch], eax
        mov	dword ptr [esi + 01dbh], eax
        mov	dword ptr [esp + 024h], 00h
        je loc_005feef3
        mov	eax, dword ptr [ebx + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        test	eax, eax
        jle loc_005feed1
        mov	ecx, dword ptr [esp + 010h]
        push	ecx
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	ebp, eax
    loc_005feed1:
        mov	edx, dword ptr [esp + 010h]
        push	edx
        call bitmap_height_0061a8d0
        add	esp, 04h
        test	eax, eax
        jle loc_005feef3
        mov	eax, dword ptr [esp + 010h]
        push	eax
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	dword ptr [esp + 024h], eax
    loc_005feef3:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        je loc_005fef44
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005fef1e
        mov	ecx, dword ptr [esp + 010h]
        push	ecx
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	ebp, eax
    loc_005fef1e:
        mov	edx, dword ptr [esp + 010h]
        push	edx
        call bitmap_height_0061a8d0
        mov	ecx, dword ptr [esp + 028h]
        add	esp, 04h
        cmp	ecx, eax
        jge loc_005fef44
        mov	eax, dword ptr [esp + 010h]
        push	eax
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	dword ptr [esp + 024h], eax
    loc_005fef44:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        je loc_005fef95
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005fef6f
        mov	ecx, dword ptr [esp + 010h]
        push	ecx
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	ebp, eax
    loc_005fef6f:
        mov	edx, dword ptr [esp + 010h]
        push	edx
        call bitmap_height_0061a8d0
        mov	ecx, dword ptr [esp + 028h]
        add	esp, 04h
        cmp	ecx, eax
        jge loc_005fef95
        mov	eax, dword ptr [esp + 010h]
        push	eax
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	dword ptr [esp + 024h], eax
    loc_005fef95:
        mov	eax, dword ptr [esp + 01ch]
        test	eax, eax
        je loc_005fefe6
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_width_0061a8c0
        add	esp, 04h
        cmp	ebp, eax
        jge loc_005fefc0
        mov	ecx, dword ptr [esp + 010h]
        push	ecx
        call bitmap_width_0061a8c0
        add	esp, 04h
        mov	ebp, eax
    loc_005fefc0:
        mov	edx, dword ptr [esp + 010h]
        push	edx
        call bitmap_height_0061a8d0
        mov	ecx, dword ptr [esp + 028h]
        add	esp, 04h
        cmp	ecx, eax
        jge loc_005fefe6
        mov	eax, dword ptr [esp + 010h]
        push	eax
        call bitmap_height_0061a8d0
        add	esp, 04h
        mov	dword ptr [esp + 024h], eax
    loc_005fefe6:
        test	ebx, ebx
        je loc_005ff02e
        lea	ecx, [esp + 010h]
        push	04bh
        push	ecx
        call mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        je loc_005ff021
        mov	ecx, dword ptr [esp + 010h]
        test	ecx, ecx
        je loc_005ff021
        mov	edx, dword ptr [esp + 024h]
        mov	eax, dword ptr [edi + 0108h]
        push	edx
        mov	edx, dword ptr [edi + 0104h]
        push	ebp
        push	ebx
        push	eax
        push	edx
        call initialize_repeat_button_sprite_005fed20
        jmp loc_005ff023
    loc_005ff021:
        xor	eax, eax
    loc_005ff023:
        test	eax, eax
        mov	dword ptr [esi + 012h], eax
        je loc_005ff02e
        mov	byte ptr [esi + 016h], 01h
    loc_005ff02e:
        mov	al, byte ptr [esi + 016h]
        test	al, al
        jne loc_005ff09f
        test	ebx, ebx
        je loc_005ff046
        push	ebx
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff046:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        je loc_005ff05b
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff05b:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        je loc_005ff070
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff070:
        mov	eax, dword ptr [esp + 01ch]
        test	eax, eax
        je loc_005ff085
        push	eax
        call resource_manager_00611db0
        mov	ecx, eax
        call ResourceManager::release_00612950
    loc_005ff085:
        xor	eax, eax
        mov	dword ptr [esi + 01cfh], eax
        mov	dword ptr [esi + 01d3h], eax
        mov	dword ptr [esi + 01d7h], eax
        mov	dword ptr [esi + 01dbh], eax
    loc_005ff09f:
        mov	eax, esi
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 010h
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall bind_repeat_button_event_005ff450(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        push	eax
        mov	esi, ecx
        call bind_layout_event_view_00609d10
        mov	ecx, esi
        call register_layout_allocation_00609e60
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall set_repeat_button_value_005ff470(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 01b6h]
        cmp	edx, eax
        je loc_005ff49e
        mov	dword ptr [ecx + 01b6h], eax
        mov	edx, dword ptr [ecx + 01beh]
        cmp	eax, edx
        jl loc_005ff498
        mov	edx, dword ptr [ecx + 01c2h]
        cmp	eax, edx
        jle loc_005ff49e
    loc_005ff498:
        mov	dword ptr [ecx + 01b6h], edx
    loc_005ff49e:
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall add_repeat_button_value_005ff4b0(void*, void*, std::uint32_t) {
    __asm {
        mov	edx, dword ptr [ecx + 01b6h]
        mov	eax, dword ptr [ecx]
        push	esi
        mov	esi, dword ptr [esp + 08h]
        add	edx, esi
        pop	esi
        mov	dword ptr [esp + 04h], edx
        jmp	dword ptr [eax + 074h]
    }
}
__declspec(naked) std::uint32_t __fastcall set_repeat_button_range_005ff4d0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [esp + 08h]
        mov	dword ptr [ecx + 01beh], eax
        mov	eax, dword ptr [ecx]
        push	00h
        mov	dword ptr [ecx + 01c2h], edx
        call	dword ptr [eax + 078h]
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall enter_repeat_button_005ff530(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 08h]
        test	al, al
        jne loc_005ff540
        mov	byte ptr [ecx + 08h], 01h
        jmp apply_repeat_button_bitmap_005ff590
    loc_005ff540:
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall leave_repeat_button_005ff550(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 08h]
        test	al, al
        je loc_005ff560
        mov	byte ptr [ecx + 08h], 00h
        jmp apply_repeat_button_bitmap_005ff590
    loc_005ff560:
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall show_repeat_button_005ff570(void*, void*) {
    __asm {
        mov	byte ptr [ecx + 08fh], 01h
        jmp apply_repeat_button_bitmap_005ff590
    }
}
__declspec(naked) std::uint32_t __fastcall hide_repeat_button_005ff580(void*, void*) {
    __asm {
        mov	byte ptr [ecx + 08fh], 00h
        jmp apply_repeat_button_bitmap_005ff590
    }
}
__declspec(naked) std::uint32_t __fastcall tick_repeat_button_005ff610(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 08h]
        test	al, al
        je loc_005ff65d
        mov	al, byte ptr [esi + 01c6h]
        test	al, al
        je loc_005ff65d
        mov	eax, dword ptr [esi + 01c7h]
        test	eax, eax
        lea	ecx, [eax - 01h]
        mov	dword ptr [esi + 01c7h], ecx
        jne loc_005ff65d
        mov	eax, dword ptr [esi + 01bah]
        mov	edx, dword ptr [esi]
        push	eax
        mov	ecx, esi
        mov	dword ptr [esi + 01c7h], 02h
        call	dword ptr [edx + 078h]
        mov	ecx, dword ptr [esi + 01b6h]
        push	ecx
        mov	ecx, esi
        call notify_multiline_selection_005fdc00
    loc_005ff65d:
        pop	esi
        _emit 0xc3
    }
}
__declspec(naked) void* __fastcall destroy_repeat_button_sprite_005ffb00(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_view_resource_base_00615080
        test	byte ptr [esp + 08h], 01h
        je loc_005ffb1c
        test	esi, esi
        je loc_005ffb1c
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_005ffb1c:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall repeat_button_value_005ffb30(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 01b6h]
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall repeat_button_range_005ffb40(void*, void*, std::uint32_t*) {
    __asm {
        mov	edx, dword ptr [ecx + 01beh]
        mov	eax, dword ptr [esp + 04h]
        mov	ecx, dword ptr [ecx + 01c2h]
        mov	dword ptr [eax], edx
        mov	dword ptr [eax + 04h], ecx
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall repeat_button_accepts_value_005ffb60(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 01beh]
        cmp	eax, edx
        jl loc_005ffb7e
        cmp	eax, dword ptr [ecx + 01c2h]
        jg loc_005ffb7e
        mov	eax, 01h
        ret	04h
    loc_005ffb7e:
        xor	eax, eax
        ret	04h
    }
}
__declspec(naked) void* __fastcall destroy_repeat_button_005ffb90(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_repeat_button_005ff3b0
        test	byte ptr [esp + 08h], 01h
        je loc_005ffbac
        test	esi, esi
        je loc_005ffbac
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_005ffbac:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
}
