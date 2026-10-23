#include "layout_file_list_input.h"
#include "application_profile.h"

namespace nr2003::menus {
// Preserve native event packets, callback epochs, and partial register results.
__declspec(naked) std::uint32_t __fastcall dispatch_file_list_input_006060b0(void*, void*, const std::uint32_t*) {
    __asm {
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	esi, ecx
        mov	eax, dword ptr [edi]
        cmp	eax, 0b0ch
        jne loc_00606189
        mov	cl, byte ptr [esi + 01d4h]
        test	cl, cl
        jne loc_00606189
        push	ebx
        mov	ebx, dword ptr [edi + 010h]
        test	bl, 01h
        je loc_006060f1
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [edi + 08h]
        push	eax
        mov	eax, dword ptr [edi + 04h]
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx + 06ch]
    loc_006060f1:
        test	bl, 04h
        je loc_00606135
        mov	ecx, dword ptr [esi + 01b7h]
        mov	ebx, dword ptr [edi + 08h]
        mov	eax, dword ptr [edi + 04h]
        push	ebp
        mov	ebp, dword ptr [ecx]
        push	ebx
        push	eax
        mov	ecx, ebp
        mov	edx, dword ptr [ebp]
        call	dword ptr [edx + 06ch]
        mov	eax, dword ptr [edi + 04h]
        mov	edx, dword ptr [ebp]
        push	ebx
        push	eax
        mov	ecx, ebp
        call	dword ptr [edx + 068h]
        test	eax, eax
        pop	ebp
        jl loc_00606135
        mov	ecx, esi
        mov	dword ptr [esi + 01bbh], eax
        call refresh_file_list_range_00606020
        mov	ecx, esi
        call notify_file_list_range_observers_00605f80
    loc_00606135:
        mov	ebx, dword ptr [edi + 010h]
        test	bl, 020h
        je loc_0060615b
        mov	eax, dword ptr [esi]
        push	-01h
        mov	ecx, esi
        call	dword ptr [eax + 078h]
        mov	ecx, dword ptr [esi + 01b7h]
        mov	eax, dword ptr [edi + 08h]
        push	eax
        mov	eax, dword ptr [edi + 04h]
        mov	ecx, dword ptr [ecx]
        push	eax
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 06ch]
    loc_0060615b:
        test	bl, 040h
        pop	ebx
        je loc_0060617f
        mov	edx, dword ptr [esi]
        push	01h
        mov	ecx, esi
        call	dword ptr [edx + 078h]
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [edi + 08h]
        push	eax
        mov	eax, dword ptr [edi + 04h]
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx + 06ch]
    loc_0060617f:
        pop	edi
        mov	eax, 0f00dh
        pop	esi
        ret	04h
    loc_00606189:
        cmp	eax, 0b0eh
        jne loc_006061e7
        mov	al, byte ptr [esi + 09h]
        test	al, al
        je loc_006061dd
        mov	al, byte ptr [esi + 01b6h]
        test	al, al
        jne loc_006061ba
        mov	ecx, dword ptr [esi + 01b7h]
        pop	edi
        mov	eax, 0f00dh
        pop	esi
        mov	edx, dword ptr [ecx]
        mov	dword ptr [edx + 047h], 00h
        ret	04h
    loc_006061ba:
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        call tick_file_list_rows_00604ef0
        test	al, al
        je loc_006061dd
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 080h]
        push	eax
        mov	ecx, esi
        call notify_multiline_selection_005fdc00
    loc_006061dd:
        pop	edi
        mov	eax, 0f00dh
        pop	esi
        ret	04h
    loc_006061e7:
        cmp	eax, 0b0bh
        jne loc_00606309
        mov	al, byte ptr [esi + 09h]
        test	al, al
        je loc_00606309
        mov	al, byte ptr [esi + 01b6h]
        test	al, al
        jne loc_00606309
        mov	edi, dword ptr [edi + 04h]
        cmp	edi, 02300h
        jg loc_006062a7
        je loc_00606298
        cmp	edi, 02100h
        jg loc_0060626d
        je loc_0060624c
        cmp	edi, 0ah
        je loc_00606234
        cmp	edi, 020h
        jne loc_00606309
    loc_00606234:
        mov	ecx, esi
        call refresh_file_list_range_00606020
        mov	ecx, esi
        call notify_file_list_range_observers_00605f80
        pop	edi
        mov	eax, 0f00dh
        pop	esi
        ret	04h
    loc_0060624c:
        mov	eax, dword ptr [esi + 01b7h]
        xor	edx, edx
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [ecx + 057h]
        mov	edi, dword ptr [ecx + 063h]
        sub	eax, edi
        inc	eax
        test	eax, eax
        setle	dl
        dec	edx
        and	eax, edx
        push	eax
        jmp loc_006062f3
    loc_0060626d:
        cmp	edi, 02200h
        jne loc_00606309
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	edx, dword ptr [ecx + 063h]
        mov	edi, dword ptr [ecx + 057h]
        mov	eax, dword ptr [ecx + 06fh]
        dec	eax
        lea	edx, [edx + edi - 01h]
        cmp	edx, eax
        jge loc_00606295
        mov	eax, edx
    loc_00606295:
        push	eax
        jmp loc_006062f3
    loc_00606298:
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	edx, dword ptr [ecx + 06fh]
        dec	edx
        push	edx
        jmp loc_006062f3
    loc_006062a7:
        cmp	edi, 02400h
        je loc_006062e9
        cmp	edi, 02600h
        je loc_006062d6
        cmp	edi, 02800h
        jne loc_00606309
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	edx, dword ptr [ecx + 06fh]
        mov	eax, dword ptr [ecx + 057h]
        dec	edx
        cmp	eax, edx
        jge loc_006062f8
        inc	eax
        push	eax
        jmp loc_006062f3
    loc_006062d6:
        mov	eax, dword ptr [esi + 01b7h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [ecx + 057h]
        test	eax, eax
        jle loc_006062f8
        dec	eax
        push	eax
        jmp loc_006062f3
    loc_006062e9:
        mov	ecx, dword ptr [esi + 01b7h]
        push	00h
        mov	ecx, dword ptr [ecx]
    loc_006062f3:
        call select_file_list_row_00605a30
    loc_006062f8:
        mov	ecx, esi
        call refresh_file_list_range_00606020
        pop	edi
        mov	eax, 0f00dh
        pop	esi
        ret	04h
    loc_00606309:
        pop	edi
        mov	eax, 0f00eh
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall tick_file_list_rows_00604ef0(void*, void*) {
    __asm {
        push	ecx
        push	esi
        mov	esi, ecx
        mov	byte ptr [esp + 07h], 00h
        mov	al, byte ptr [esi + 018h]
        test	al, al
        je loc_00604fc1
        mov	eax, dword ptr [esi + 0afh]
        push	ebx
        push	ebp
        push	edi
        mov	edi, dword ptr [esi + 0bbh]
        mov	ecx, edi
        lea	ebp, [ecx + 4*eax]
        cmp	edi, ebp
        je loc_00604f33
    loc_00604f1c:
        mov	ecx, dword ptr [edi]
        call tick_file_list_rows_00604ef0
        test	al, al
        je loc_00604f2c
        mov	byte ptr [esp + 013h], 01h
    loc_00604f2c:
        add	edi, 04h
        cmp	edi, ebp
        jne loc_00604f1c
    loc_00604f33:
        mov	eax, dword ptr [esi + 047h]
        dec	eax
        je loc_00604f75
        dec	eax
        jne loc_00604fa6
        mov	edx, dword ptr [esi + 067h]
        mov	ecx, dword ptr [esi + 06bh]
        inc	edx
        mov	eax, edx
        mov	dword ptr [esi + 067h], edx
        cmp	eax, ecx
        jle loc_00604fa6
        push	01h
        mov	ecx, esi
        mov	dword ptr [esi + 067h], 00h
        call offset_file_list_rows_00605080
        mov	edx, dword ptr [esi + 063h]
        mov	ecx, dword ptr [esi + 06fh]
        mov	bl, al
        mov	eax, dword ptr [esi + 05fh]
        lea	eax, [edx + eax - 01h]
        cmp	eax, ecx
        jl loc_00604f72
        lea	eax, [ecx - 01h]
    loc_00604f72:
        push	eax
        jmp loc_00604f9b
    loc_00604f75:
        mov	edx, dword ptr [esi + 067h]
        mov	ecx, dword ptr [esi + 06bh]
        inc	edx
        mov	eax, edx
        mov	dword ptr [esi + 067h], edx
        cmp	eax, ecx
        jle loc_00604fa6
        push	-01h
        mov	ecx, esi
        mov	dword ptr [esi + 067h], 00h
        call offset_file_list_rows_00605080
        mov	ecx, dword ptr [esi + 05fh]
        mov	bl, al
        push	ecx
    loc_00604f9b:
        mov	ecx, esi
        call select_file_list_popup_00605b80
        test	bl, bl
        jne loc_00604fb6
    loc_00604fa6:
        mov	al, byte ptr [esp + 013h]
        test	al, al
        jne loc_00604fb6
        pop	edi
        pop	ebp
        pop	ebx
        xor	eax, eax
        pop	esi
        pop	ecx
        _emit 0xc3
    loc_00604fb6:
        pop	edi
        pop	ebp
        pop	ebx
        mov	eax, 01h
        pop	esi
        pop	ecx
        _emit 0xc3
    loc_00604fc1:
        xor	al, al
        pop	esi
        pop	ecx
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall offset_file_list_rows_00605080(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 05fh]
        push	esi
        mov	esi, dword ptr [esp + 08h]
        lea	edx, [eax + esi]
        test	edx, edx
        jge loc_00605098
        mov	dword ptr [ecx + 05fh], 00h
        jmp loc_006050ab
    loc_00605098:
        push	edi
        mov	edi, dword ptr [ecx + 063h]
        add	edi, eax
        add	edi, esi
        mov	esi, dword ptr [ecx + 06fh]
        cmp	edi, esi
        pop	edi
        jg loc_006050ab
        mov	dword ptr [ecx + 05fh], edx
    loc_006050ab:
        mov	edx, dword ptr [ecx + 05fh]
        pop	esi
        cmp	edx, eax
        je loc_006050bd
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 08h]
        mov	al, 01h
        ret	04h
    loc_006050bd:
        xor	al, al
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall select_file_list_popup_00605b80(void*, void*, std::uint32_t) {
    __asm {
        push	ebp
        mov	ebp, dword ptr [esp + 08h]
        push	esi
        mov	esi, ecx
        cmp	ebp, dword ptr [esi + 05bh]
        je loc_00605c28
        mov	eax, dword ptr [esi + 0afh]
        push	ebx
        push	edi
        mov	edi, dword ptr [esi + 0bbh]
        mov	ecx, edi
        lea	ebx, [ecx + 4*eax]
        cmp	edi, ebx
        je loc_00605bb6
    loc_00605ba8:
        mov	ecx, dword ptr [edi]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 014h]
        add	edi, 04h
        cmp	edi, ebx
        jne loc_00605ba8
    loc_00605bb6:
        test	ebp, ebp
        jl loc_00605bcd
        cmp	ebp, dword ptr [esi + 0afh]
        jge loc_00605bcd
        mov	eax, dword ptr [esi + 0bbh]
        lea	edi, [eax + 4*ebp]
        jmp loc_00605bdc
    loc_00605bcd:
        mov	ecx, dword ptr [esi + 0afh]
        mov	edx, dword ptr [esi + 0bbh]
        lea	edi, [edx + 4*ecx]
    loc_00605bdc:
        mov	eax, dword ptr [esi + 0afh]
        mov	ecx, dword ptr [esi + 0bbh]
        lea	edx, [ecx + 4*eax]
        cmp	edi, edx
        je loc_00605c1c
        mov	ebx, dword ptr [esi + 05fh]
        mov	edx, ebp
        sub	edx, ebx
        mov	ebx, dword ptr [esi + 0ch]
        imul	edx, dword ptr [esi + 053h]
        mov	ecx, dword ptr [edi]
        add	edx, ebx
        push	edx
        mov	edx, dword ptr [esi + 010h]
        mov	eax, dword ptr [ecx]
        add	edx, 05h
        push	edx
        call	dword ptr [eax + 01ch]
        mov	ecx, dword ptr [edi]
        mov	eax, dword ptr [ecx + 06fh]
        test	eax, eax
        jle loc_00605c1c
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 018h]
    loc_00605c1c:
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        mov	dword ptr [esi + 05bh], ebp
        call	dword ptr [edx + 08h]
        pop	edi
        pop	ebx
    loc_00605c28:
        pop	esi
        pop	ebp
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall notify_file_list_range_observers_00605f80(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, ecx
        call file_list_child_selection_00606840
        mov	ecx, dword ptr [edi + 0ah]
        test	ecx, ecx
        je loc_00605f9c
        mov	edx, dword ptr [ecx]
        push	eax
        push	0aaa4000h
        push	edi
        call	dword ptr [edx + 040h]
    loc_00605f9c:
        mov	esi, dword ptr [edi + 01e8h]
        mov	eax, dword ptr [edi + 01dch]
        mov	ecx, esi
        lea	edi, [ecx + 4*eax]
        cmp	esi, edi
        je loc_00605fbf
    loc_00605fb1:
        mov	ecx, dword ptr [esi]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 04h]
        add	esi, 04h
        cmp	esi, edi
        jne loc_00605fb1
    loc_00605fbf:
        pop	edi
        pop	esi
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall offset_file_list_child_rows_00606940(void*, void*, std::uint32_t) {
    __asm {
        mov	ecx, dword ptr [ecx + 01b7h]
        mov	ecx, dword ptr [ecx]
        jmp offset_file_list_rows_00605080
    }
}
}
