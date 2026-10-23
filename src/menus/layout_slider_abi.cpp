#include "layout_slider.h"
#include "application_profile.h"

namespace nr2003::menus {
// Exact entries retain public words, pending packets, partial returns, and signed IDIV.
__declspec(naked) std::uint32_t __fastcall resize_slider_sprite_005fe130(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 010h]
        push	esi
        push	edi
        push	ebp
        push	eax
        mov	esi, ecx
        call resize_view_resource_00615140
        mov	ecx, dword ptr [esi + 061h]
        mov	edi, dword ptr [ecx + 0ch]
        push	edi
        call bitmap_width_0061a8c0
        push	edi
        mov	ebx, eax
        call bitmap_height_0061a8d0
        mov	ecx, eax
        mov	eax, dword ptr [esi + 055h]
        add	esp, 08h
        test	eax, eax
        jne loc_005fe177
        mov	eax, ebp
        cdq
        idiv	ecx
        mov	ecx, edx
        test	ecx, ecx
        jne loc_005fe18b
        mov	ecx, 01h
        jmp loc_005fe18b
    loc_005fe177:
        mov	ebp, dword ptr [esp + 014h]
        mov	eax, ebp
        cdq
        idiv	ebx
        mov	ebx, edx
        test	ebx, ebx
        jne loc_005fe18b
        mov	ebx, 01h
    loc_005fe18b:
        mov	eax, dword ptr [esi + 04fh]
        mov	edx, dword ptr [esi + 065h]
        push	ecx
        push	ebx
        push	00h
        push	00h
        sub	ebp, eax
        push	edi
        push	edx
        mov	dword ptr [esi + 04bh], ebp
        call resize_slider_bitmap_0061aa00
        add	esp, 018h
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall draw_slider_sprite_005fe210(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        sub	esp, 0ch
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 055h]
        test	eax, eax
        jne loc_005fe2fc
        mov	eax, dword ptr [esi + 061h]
        mov	eax, dword ptr [eax + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_height_0061a8d0
        mov	edi, dword ptr [esi + 014h]
        mov	ebx, dword ptr [esi + 0ch]
        sub	edi, ebx
        add	esp, 04h
        mov	dword ptr [esp + 014h], eax
        inc	edi
        xor	eax, eax
        test	edi, edi
        jle loc_005fe299
        mov	ecx, dword ptr [esi + 08h]
        mov	edx, dword ptr [esp + 020h]
        add	ecx, edx
        mov	edx, dword ptr [esp + 024h]
        mov	dword ptr [esp + 018h], ecx
        add	ebx, edx
        jmp loc_005fe263
    loc_005fe25f:
        mov	ecx, dword ptr [esp + 018h]
    loc_005fe263:
        mov	edx, dword ptr [esp + 014h]
        push	00h
        push	00h
        push	00h
        lea	ebp, [eax + edx]
        push	00h
        cmp	ebp, edi
        push	00h
        jg loc_005fe27f
        mov	eax, dword ptr [esp + 024h]
        push	eax
        jmp loc_005fe283
    loc_005fe27f:
        mov	edx, dword ptr [esi + 065h]
        push	edx
    loc_005fe283:
        push	ebx
        push	ecx
        call draw_scaled_tiled_bitmap_0061a920
        mov	edx, dword ptr [esp + 034h]
        mov	eax, ebp
        add	esp, 020h
        add	ebx, edx
        cmp	eax, edi
        jl loc_005fe25f
    loc_005fe299:
        mov	al, byte ptr [esi + 054h]
        test	al, al
        je loc_005fe3dc
        mov	al, byte ptr [esi + 053h]
        mov	ebx, dword ptr [esp + 024h]
        mov	ebp, dword ptr [esi + 0ch]
        push	00h
        push	00h
        push	00h
        push	00h
        push	00h
        test	al, al
        je loc_005fe2e7
        mov	eax, dword ptr [esi + 05dh]
        mov	edx, dword ptr [esi + 047h]
        add	edx, ebp
        mov	ecx, dword ptr [eax + 0ch]
        mov	eax, dword ptr [esi + 08h]
        add	edx, ebx
        push	ecx
        push	edx
        mov	edx, dword ptr [esp + 03ch]
        add	eax, edx
        push	eax
        call draw_scaled_tiled_bitmap_0061a920
        add	esp, 020h
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 0ch
        ret	08h
    loc_005fe2e7:
        mov	ecx, dword ptr [esi + 059h]
        mov	eax, dword ptr [esi + 047h]
        add	eax, ebp
        mov	edx, dword ptr [ecx + 0ch]
        mov	ecx, dword ptr [esi + 08h]
        add	eax, ebx
        jmp loc_005fe3cb
    loc_005fe2fc:
        mov	edx, dword ptr [esi + 061h]
        mov	eax, dword ptr [edx + 0ch]
        push	eax
        mov	dword ptr [esp + 014h], eax
        call bitmap_width_0061a8c0
        mov	edi, dword ptr [esi + 010h]
        mov	ebx, dword ptr [esi + 08h]
        sub	edi, ebx
        add	esp, 04h
        mov	dword ptr [esp + 014h], eax
        inc	edi
        xor	eax, eax
        test	edi, edi
        jle loc_005fe371
        mov	ecx, dword ptr [esi + 0ch]
        mov	edx, dword ptr [esp + 024h]
        add	ecx, edx
        mov	edx, dword ptr [esp + 020h]
        mov	dword ptr [esp + 018h], ecx
        add	ebx, edx
        jmp loc_005fe33b
    loc_005fe337:
        mov	ecx, dword ptr [esp + 018h]
    loc_005fe33b:
        mov	edx, dword ptr [esp + 014h]
        push	00h
        push	00h
        push	00h
        lea	ebp, [eax + edx]
        push	00h
        cmp	ebp, edi
        push	00h
        jg loc_005fe357
        mov	eax, dword ptr [esp + 024h]
        push	eax
        jmp loc_005fe35b
    loc_005fe357:
        mov	edx, dword ptr [esi + 065h]
        push	edx
    loc_005fe35b:
        push	ecx
        push	ebx
        call draw_scaled_tiled_bitmap_0061a920
        mov	edx, dword ptr [esp + 034h]
        mov	eax, ebp
        add	esp, 020h
        add	ebx, edx
        cmp	eax, edi
        jl loc_005fe337
    loc_005fe371:
        mov	al, byte ptr [esi + 054h]
        test	al, al
        je loc_005fe3dc
        mov	al, byte ptr [esi + 053h]
        mov	edi, dword ptr [esi + 08h]
        mov	ebp, dword ptr [esp + 024h]
        push	00h
        push	00h
        push	00h
        push	00h
        push	00h
        test	al, al
        je loc_005fe3bb
        mov	eax, dword ptr [esi + 05dh]
        mov	edx, dword ptr [esi + 0ch]
        add	edx, ebp
        mov	ecx, dword ptr [eax + 0ch]
        mov	eax, dword ptr [esi + 047h]
        push	ecx
        push	edx
        mov	edx, dword ptr [esp + 03ch]
        add	eax, edi
        add	eax, edx
        push	eax
        call draw_scaled_tiled_bitmap_0061a920
        add	esp, 020h
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 0ch
        ret	08h
    loc_005fe3bb:
        mov	ecx, dword ptr [esi + 059h]
        mov	eax, dword ptr [esi + 0ch]
        add	eax, ebp
        mov	edx, dword ptr [ecx + 0ch]
        mov	ecx, dword ptr [esi + 047h]
        add	ecx, edi
    loc_005fe3cb:
        mov	esi, dword ptr [esp + 034h]
        push	edx
        add	ecx, esi
        push	eax
        push	ecx
        call draw_scaled_tiled_bitmap_0061a920
        add	esp, 020h
    loc_005fe3dc:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 0ch
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall set_slider_value_005fe660(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	eax, dword ptr [esp + 08h]
        mov	esi, ecx
        mov	ecx, dword ptr [esi + 01d0h]
        mov	dword ptr [esi + 01c4h], eax
        mov	dword ptr [esi + 01c8h], eax
        cmp	dword ptr [ecx], 00h
        je loc_005fe696
        push	eax
        mov	ecx, esi
        call slider_position_from_value_005fec60
        mov	edx, dword ptr [esi + 01d0h]
        mov	ecx, dword ptr [edx]
        mov	dword ptr [ecx + 047h], eax
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 08h]
    loc_005fe696:
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall adjust_slider_value_005fe6a0(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        mov	esi, ecx
        mov	ecx, dword ptr [esi + 01c4h]
        add	ecx, eax
        mov	eax, dword ptr [esi + 01bch]
        cmp	ecx, eax
        mov	dword ptr [esi + 01c4h], ecx
        jge loc_005fe6c5
        mov	dword ptr [esi + 01c4h], eax
    loc_005fe6c5:
        mov	eax, dword ptr [esi + 01c0h]
        mov	ecx, dword ptr [esi + 01c4h]
        cmp	ecx, eax
        jle loc_005fe6db
        mov	dword ptr [esi + 01c4h], eax
    loc_005fe6db:
        mov	ecx, dword ptr [esi + 01d0h]
        cmp	dword ptr [ecx], 00h
        je loc_005fe704
        mov	edx, dword ptr [esi + 01c4h]
        mov	ecx, esi
        push	edx
        call slider_position_from_value_005fec60
        mov	ecx, dword ptr [esi + 01d0h]
        mov	ecx, dword ptr [ecx]
        mov	edx, dword ptr [ecx]
        mov	dword ptr [ecx + 047h], eax
        call	dword ptr [edx + 08h]
    loc_005fe704:
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall focus_slider_005fe710(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        call acquire_layout_focus_00609cb0
        mov	eax, dword ptr [esi]
        mov	byte ptr [esi + 09h], 01h
        mov	ecx, esi
        pop	esi
        jmp	dword ptr [eax + 070h]
    }
}
__declspec(naked) std::uint32_t __fastcall blur_slider_005fe730(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        push	eax
        mov	esi, ecx
        call release_layout_focus_00609ce0
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        mov	byte ptr [esi + 09h], 00h
        call	dword ptr [edx + 070h]
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall enable_slider_005fe750(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 08h]
        test	al, al
        jne loc_005fe75b
        mov	byte ptr [ecx + 08h], 01h
    loc_005fe75b:
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall disable_slider_005fe760(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 08h]
        test	al, al
        je loc_005fe76b
        mov	byte ptr [ecx + 08h], 00h
    loc_005fe76b:
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall show_slider_005fe770(void*, void*) {
    __asm {
        mov	edx, dword ptr [ecx + 01d0h]
        mov	al, 01h
        mov	byte ptr [ecx + 08fh], al
        mov	edx, dword ptr [edx]
        mov	byte ptr [edx + 054h], al
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 070h]
    }
}
__declspec(naked) std::uint32_t __fastcall hide_slider_005fe790(void*, void*) {
    __asm {
        mov	edx, dword ptr [ecx + 01d0h]
        xor	al, al
        mov	byte ptr [ecx + 08fh], al
        mov	edx, dword ptr [edx]
        mov	byte ptr [edx + 054h], al
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 070h]
    }
}
__declspec(naked) std::uint32_t __fastcall begin_slider_drag_005fe7b0(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 01b2h]
        test	al, al
        jne loc_005fe7c6
        mov	byte ptr [ecx + 01b2h], 01h
        jmp arm_slider_drag_005fe9c0
    loc_005fe7c6:
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall move_slider_drag_005fe7d0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 01b2h]
        test	al, al
        je loc_005fe8d2
        mov	ebx, dword ptr [esp + 014h]
        mov	ebp, dword ptr [esp + 010h]
        push	ebx
        push	ebp
        call slider_drag_contains_005fe8e0
        test	al, al
        mov	eax, dword ptr [esi + 01d0h]
        je loc_005fe8a4
        push	edi
        mov	edi, dword ptr [eax]
        mov	al, byte ptr [edi + 053h]
        test	al, al
        jne loc_005fe815
        mov	edx, dword ptr [edi]
        mov	ecx, edi
        mov	byte ptr [edi + 053h], 01h
        call	dword ptr [edx + 08h]
    loc_005fe815:
        mov	eax, dword ptr [esi + 01b4h]
        test	eax, eax
        mov	eax, dword ptr [edi + 04fh]
        cdq
        jne loc_005fe836
        sub	eax, edx
        sar eax, 1
        sub	ebx, eax
        mov	eax, dword ptr [edi + 0ch]
        sub	ebx, eax
        mov	dword ptr [esi + 01c8h], ebx
        jmp loc_005fe847
    loc_005fe836:
        sub	eax, edx
        sar eax, 1
        sub	ebp, eax
        mov	eax, dword ptr [edi + 08h]
        sub	ebp, eax
        mov	dword ptr [esi + 01c8h], ebp
    loc_005fe847:
        mov	eax, dword ptr [esi + 01c8h]
        mov	ecx, esi
        push	eax
        call slider_value_from_position_005fec00
        mov	ecx, dword ptr [esi + 01bch]
        mov	dword ptr [esi + 01c8h], eax
        cmp	eax, ecx
        pop	edi
        jge loc_005fe86c
        mov	dword ptr [esi + 01c8h], ecx
    loc_005fe86c:
        mov	eax, dword ptr [esi + 01c0h]
        mov	ecx, dword ptr [esi + 01c8h]
        cmp	ecx, eax
        jl loc_005fe882
        mov	dword ptr [esi + 01c8h], eax
    loc_005fe882:
        mov	ecx, dword ptr [esi + 01c8h]
        push	ecx
        mov	ecx, esi
        call notify_slider_value_005feca0
        mov	edx, dword ptr [esi + 01c8h]
        mov	ecx, esi
        push	edx
        call notify_multiline_selection_005fdc00
        pop	esi
        pop	ebp
        pop	ebx
        ret	08h
    loc_005fe8a4:
        mov	ecx, dword ptr [eax]
        mov	al, byte ptr [ecx + 053h]
        test	al, al
        je loc_005fe8b6
        mov	edx, dword ptr [ecx]
        mov	byte ptr [ecx + 053h], 00h
        call	dword ptr [edx + 08h]
    loc_005fe8b6:
        mov	eax, dword ptr [esi + 01c4h]
        mov	ecx, esi
        push	eax
        call notify_slider_value_005feca0
        mov	ecx, dword ptr [esi + 01c4h]
        push	ecx
        mov	ecx, esi
        call notify_multiline_selection_005fdc00
    loc_005fe8d2:
        pop	esi
        pop	ebp
        pop	ebx
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall slider_drag_contains_005fe8e0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 01d0h]
        push	esi
        push	edi
        mov	ecx, dword ptr [eax]
        add	ecx, 08h
        mov	esi, ecx
        mov	eax, dword ptr [esi]
        add	eax, -01eh
        mov	ecx, dword ptr [esi + 04h]
        add	ecx, -01eh
        mov	edx, dword ptr [esi + 08h]
        add	edx, 01eh
        mov	esi, dword ptr [esi + 0ch]
        lea	edi, [esi + 01eh]
        mov	esi, dword ptr [esp + 0ch]
        cmp	eax, esi
        jg loc_005fe928
        mov	eax, dword ptr [esp + 010h]
        cmp	ecx, eax
        jg loc_005fe928
        cmp	edx, esi
        jl loc_005fe928
        cmp	edi, eax
        jl loc_005fe928
        pop	edi
        mov	eax, 01h
        pop	esi
        ret	08h
    loc_005fe928:
        pop	edi
        xor	eax, eax
        pop	esi
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall slider_drag_accepts_005fe930(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	al, byte ptr [ecx + 08h]
        test	al, al
        jne loc_005fe94f
        mov	eax, dword ptr [esp + 08h]
        mov	edx, dword ptr [esp + 04h]
        push	eax
        push	edx
        call slider_drag_contains_005fe8e0
        test	al, al
        jne loc_005fe94f
        xor	eax, eax
        ret	08h
    loc_005fe94f:
        mov	eax, 01h
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall end_slider_drag_005fe960(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 01b2h]
        test	al, al
        je loc_005fe9b1
        mov	eax, dword ptr [esp + 0ch]
        mov	ecx, dword ptr [esp + 08h]
        push	eax
        push	ecx
        mov	ecx, esi
        mov	byte ptr [esi + 01b2h], 00h
        call slider_drag_accepts_005fe930
        test	al, al
        je loc_005fe99c
        mov	edx, dword ptr [esi + 01c8h]
        mov	ecx, esi
        mov	dword ptr [esi + 01c4h], edx
        call activate_button_control_0061ac40
    loc_005fe99c:
        mov	ecx, esi
        call disarm_slider_drag_005fea10
        mov	eax, dword ptr [esi + 01c4h]
        mov	ecx, esi
        push	eax
        call notify_multiline_selection_005fdc00
    loc_005fe9b1:
        pop	esi
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall arm_slider_drag_005fe9c0(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, 01h
        mov	ecx, dword ptr [esi + 01d0h]
        mov	byte ptr [esi + 01b3h], al
        mov	ecx, dword ptr [ecx]
        mov	dl, byte ptr [ecx + 053h]
        test	dl, dl
        jne loc_005fe9e2
        mov	edx, dword ptr [ecx]
        mov	byte ptr [ecx + 053h], al
        call	dword ptr [edx + 08h]
    loc_005fe9e2:
        mov	eax, dword ptr [esi + 01c8h]
        mov	ecx, esi
        push	eax
        call slider_position_from_value_005fec60
        mov	ecx, dword ptr [esi + 01d0h]
        pop	esi
        mov	ecx, dword ptr [ecx]
        mov	edx, dword ptr [ecx]
        mov	dword ptr [ecx + 047h], eax
        jmp	dword ptr [edx + 08h]
    }
}
__declspec(naked) std::uint32_t __fastcall disarm_slider_drag_005fea10(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        xor	al, al
        cmp	byte ptr [esi + 01b3h], al
        je loc_005fea57
        mov	ecx, dword ptr [esi + 01d0h]
        mov	byte ptr [esi + 01b3h], al
        mov	ecx, dword ptr [ecx]
        cmp	byte ptr [ecx + 053h], al
        je loc_005fea38
        mov	edx, dword ptr [ecx]
        mov	byte ptr [ecx + 053h], al
        call	dword ptr [edx + 08h]
    loc_005fea38:
        mov	eax, dword ptr [esi + 01c4h]
        mov	ecx, esi
        push	eax
        call slider_position_from_value_005fec60
        mov	ecx, dword ptr [esi + 01d0h]
        pop	esi
        mov	ecx, dword ptr [ecx]
        mov	edx, dword ptr [ecx]
        mov	dword ptr [ecx + 047h], eax
        jmp	dword ptr [edx + 08h]
    loc_005fea57:
        pop	esi
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall slider_value_from_position_005fec00(void*, void*, std::uint32_t) {
    __asm {
        mov	edx, dword ptr [ecx + 01bch]
        push	ebx
        push	esi
        push	edi
        mov	edi, dword ptr [ecx + 01c0h]
        sub	edi, edx
        test	edi, edi
        mov	ebx, edi
        jg loc_005fec1c
        mov	ebx, 01h
    loc_005fec1c:
        mov	eax, dword ptr [ecx + 01d0h]
        mov	edx, dword ptr [eax]
        mov	esi, dword ptr [edx + 04bh]
        mov	eax, esi
        cdq
        idiv	ebx
        mov	ebx, dword ptr [esp + 010h]
        cdq
        sub	eax, edx
        sar eax, 1
        add	eax, ebx
        imul	eax, edi
        cdq
        idiv	esi
        mov	esi, dword ptr [ecx + 01bch]
        mov	ecx, dword ptr [ecx + 01cch]
        pop	edi
        add	eax, esi
        pop	esi
        test	ecx, ecx
        pop	ebx
        jle loc_005fec58
        cdq
        idiv	ecx
        imul	eax, ecx
    loc_005fec58:
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall slider_position_from_value_005fec60(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 01bch]
        push	esi
        mov	esi, dword ptr [ecx + 01c0h]
        push	edi
        sub	esi, eax
        jne loc_005fec77
        mov	esi, 01h
    loc_005fec77:
        mov	eax, dword ptr [ecx + 01d0h]
        mov	edi, dword ptr [esp + 0ch]
        mov	edx, dword ptr [eax]
        mov	eax, dword ptr [ecx + 01bch]
        sub	edi, eax
        mov	eax, dword ptr [edx + 04bh]
        imul	eax, edi
        cdq
        idiv	esi
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall notify_slider_value_005feca0(void*, void*, std::uint32_t) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        mov	ebx, dword ptr [esp + 0ch]
        push	edi
        mov	eax, dword ptr [esi + 01d0h]
        mov	edi, dword ptr [eax]
        test	edi, edi
        je loc_005fecc5
        push	ebx
        call slider_position_from_value_005fec60
        mov	edx, dword ptr [edi]
        mov	ecx, edi
        mov	dword ptr [edi + 047h], eax
        call	dword ptr [edx + 08h]
    loc_005fecc5:
        mov	ecx, dword ptr [esi + 0ah]
        test	ecx, ecx
        je loc_005fecd8
        mov	eax, dword ptr [ecx]
        push	ebx
        push	0aaa2000h
        push	esi
        call	dword ptr [eax + 040h]
    loc_005fecd8:
        pop	edi
        pop	esi
        pop	ebx
        ret	04h
    }
}
__declspec(naked) void* __fastcall destroy_slider_sprite_005ffa10(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_slider_sprite_005fe1b0
        test	byte ptr [esp + 08h], 01h
        je loc_005ffa2c
        test	esi, esi
        je loc_005ffa2c
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_005ffa2c:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall set_slider_range_005ffa40(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [esp + 08h]
        mov	dword ptr [ecx + 01bch], eax
        mov	eax, dword ptr [ecx]
        push	00h
        mov	dword ptr [ecx + 01c0h], edx
        call	dword ptr [eax + 078h]
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall slider_value_005ffa60(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 01c4h]
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall slider_range_005ffa70(void*, void*, std::uint32_t*) {
    __asm {
        mov	edx, dword ptr [ecx + 01bch]
        mov	eax, dword ptr [esp + 04h]
        mov	ecx, dword ptr [ecx + 01c0h]
        mov	dword ptr [eax], edx
        mov	dword ptr [eax + 04h], ecx
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall slider_dragging_005ffa90(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 01b2h]
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall slider_accepts_value_005ffaa0(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 01bch]
        cmp	eax, edx
        jl loc_005ffabe
        cmp	eax, dword ptr [ecx + 01c0h]
        jg loc_005ffabe
        mov	eax, 01h
        ret	04h
    loc_005ffabe:
        xor	eax, eax
        ret	04h
    }
}
__declspec(naked) void* __fastcall destroy_layout_slider_005ffad0(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_layout_slider_005fe630
        test	byte ptr [esp + 08h], 01h
        je loc_005ffaec
        test	esi, esi
        je loc_005ffaec
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_005ffaec:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
__declspec(naked) void __fastcall dispose_multiline_base_005fdbe0(void*, void*) {
    __asm {
        mov	dword ptr [ecx], offset layout_multiline_base_table_006f9010
        mov	dword ptr [ecx + 01aeh], 00h
        jmp dispose_layout_button_base_0061ac20
    }
}
__declspec(naked) void __cdecl resize_slider_bitmap_0061aa00(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        _emit 0xc3
    }
}
__declspec(naked) void __cdecl release_slider_bitmap_0061aa10(std::uint32_t) {
    __asm {
        _emit 0xc3
    }
}
}
