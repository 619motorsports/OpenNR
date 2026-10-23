#include "layout_column_row_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "layout_multiline_interaction.h"

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Retain native callback packets and the published iterator and range outputs.
__declspec(naked) std::uint32_t __fastcall remove_column_control_row_00608f80(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 1b6h]
        cmp	dword ptr [eax], 0h
        je loc_00609043
        mov	eax, dword ptr [esi + 1c3h]
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 10h]
        push	edi
        or	edi, -1h
        cmp	ebp, eax
        jge loc_00608fab
        lea	edi, [eax - 1h]
        jmp loc_00608fc8
    loc_00608fab:
        jne loc_00608fc8
        mov	ecx, esi
        mov	edi, eax
        call column_control_row_count_006090a0
        dec	eax
        cmp	edi, eax
        jl loc_00608fc8
    loc_00608fbb:
        mov	ecx, esi
        dec	edi
        call column_control_row_count_006090a0
        dec	eax
        cmp	edi, eax
        jge loc_00608fbb
    loc_00608fc8:
        mov	ebx, dword ptr [esi + 1b6h]
        mov	ecx, dword ptr [esi + 1c3h]
        push	-1h
        push	ecx
        mov	ecx, dword ptr [ebx]
        call clear_column_selection_00607dd0
        mov	ebx, dword ptr [ebx]
        push	ebp
        mov	ecx, ebx
        call remove_column_row_00607c30
        push	-1h
        push	edi
        mov	ecx, ebx
        call mark_column_selection_00607d00
        mov	ecx, esi
        mov	dword ptr [esi + 1c3h], edi
        call column_control_row_count_006090a0
        mov	ecx, esi
        mov	edi, eax
        call column_control_visible_count_006090c0
        cmp	edi, eax
        mov	ecx, esi
        jg loc_00609023
        mov	edx, dword ptr [esi]
        push	0h
        call	dword ptr [edx + 74h]
        mov	ecx, esi
        call notify_column_row_scroll_00608ca0
        pop	edi
        pop	ebp
        pop	ebx
        pop	esi
        ret	4h
    loc_00609023:
        sub	edi, eax
        mov	eax, dword ptr [esi]
        call	dword ptr [eax + 80h]
        cmp	eax, edi
        jl loc_00609039
        mov	edx, dword ptr [esi]
        push	edi
        mov	ecx, esi
        call	dword ptr [edx + 74h]
    loc_00609039:
        mov	ecx, esi
        call notify_column_row_scroll_00608ca0
        pop	edi
        pop	ebp
        pop	ebx
    loc_00609043:
        pop	esi
        ret	4h
    }
}

__declspec(naked) std::uint32_t __fastcall mark_column_selection_00607d00(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        sub	esp, 10h
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        or	edi, -1h
        xor	edx, edx
        mov	eax, dword ptr [esi + 8bh]
        or	ebx, -1h
        dec	eax
        mov	dword ptr [esp + 10h], edx
        mov	dword ptr [esp + 18h], edx
        je loc_00607d30
        dec	eax
        jne loc_00607d35
        mov	al, 1h
        mov	byte ptr [esp + 12h], al
        mov	byte ptr [esp + 1ah], al
        jmp loc_00607d35
    loc_00607d30:
        mov	edi, 2h
    loc_00607d35:
        mov	ecx, dword ptr [esp + 20h]
        cmp	ecx, -1h
        jle loc_00607d79
        mov	eax, dword ptr [esi + 67h]
        cmp	ecx, edx
        jle loc_00607d5a
        mov	edx, dword ptr [esi + 5bh]
        push	ebp
        mov	ebp, eax
        lea	edx, [ebp + 8*edx]
        pop	ebp
    loc_00607d50:
        cmp	eax, edx
        je loc_00607d57
        add	eax, 8h
    loc_00607d57:
        dec	ecx
        jne loc_00607d50
    loc_00607d5a:
        mov	ecx, dword ptr [esi + 5bh]
        mov	edx, dword ptr [esi + 67h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je loc_00607d72
        mov	edx, dword ptr [esp + 10h]
        mov	dword ptr [eax], edi
        add	eax, 4h
        mov	dword ptr [eax], edx
    loc_00607d72:
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 8h]
    loc_00607d79:
        mov	ecx, dword ptr [esp + 24h]
        cmp	ecx, -1h
        jle loc_00607dba
        mov	eax, dword ptr [esi + 77h]
        test	ecx, ecx
        jle loc_00607d9b
        mov	edx, dword ptr [esi + 6bh]
        mov	edi, eax
        lea	edx, [edi + 8*edx]
    loc_00607d91:
        cmp	eax, edx
        je loc_00607d98
        add	eax, 8h
    loc_00607d98:
        dec	ecx
        jne loc_00607d91
    loc_00607d9b:
        mov	ecx, dword ptr [esi + 6bh]
        mov	edx, dword ptr [esi + 77h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je loc_00607db3
        mov	edx, dword ptr [esp + 18h]
        mov	dword ptr [eax], ebx
        add	eax, 4h
        mov	dword ptr [eax], edx
    loc_00607db3:
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 8h]
    loc_00607dba:
        pop	edi
        pop	esi
        pop	ebx
        add	esp, 10h
        ret	8h
    }
}

__declspec(naked) std::uint32_t __fastcall clear_column_selection_00607dd0(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        mov	ecx, dword ptr [esp + 0ch]
        push	edi
        xor	edi, edi
        xor	ebx, ebx
        cmp	ecx, -1h
        jle loc_00607e19
        mov	eax, dword ptr [esi + 67h]
        test	ecx, ecx
        jle loc_00607dfe
        mov	edx, dword ptr [esi + 5bh]
        push	ebp
        mov	ebp, eax
        lea	edx, [ebp + 8*edx]
        pop	ebp
    loc_00607df4:
        cmp	eax, edx
        je loc_00607dfb
        add	eax, 8h
    loc_00607dfb:
        dec	ecx
        jne loc_00607df4
    loc_00607dfe:
        mov	ecx, dword ptr [esi + 5bh]
        mov	edx, dword ptr [esi + 67h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je loc_00607e12
        mov	dword ptr [eax], edi
        add	eax, 4h
        mov	dword ptr [eax], ebx
    loc_00607e12:
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 8h]
    loc_00607e19:
        mov	ecx, dword ptr [esp + 14h]
        cmp	ecx, -1h
        jle loc_00607e58
        mov	eax, dword ptr [esi + 77h]
        test	ecx, ecx
        jle loc_00607e3b
        mov	edx, dword ptr [esi + 6bh]
        mov	edi, eax
        lea	edx, [edi + 8*edx]
    loc_00607e31:
        cmp	eax, edx
        je loc_00607e38
        add	eax, 8h
    loc_00607e38:
        dec	ecx
        jne loc_00607e31
    loc_00607e3b:
        mov	ecx, dword ptr [esi + 6bh]
        mov	edx, dword ptr [esi + 77h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je loc_00607e51
        xor	ecx, ecx
        mov	dword ptr [eax], ecx
        add	eax, 4h
        mov	dword ptr [eax], ecx
    loc_00607e51:
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 8h]
    loc_00607e58:
        pop	edi
        pop	esi
        pop	ebx
        ret	8h
    }
}

__declspec(naked) std::int32_t __fastcall column_row_count_00607ac0(void*, void*) {
    __asm {
        push	ecx
        push	esi
        mov	esi, ecx
        mov	ecx, dword ptr [esi + 53h]
        lea	eax, [esi + 47h]
        test	ecx, ecx
        je loc_00607ad9
        call bff_minimum_0045b2b0
        mov	dword ptr [esp + 4h], eax
        jmp loc_00607ae9
    loc_00607ad9:
        lea	ecx, [esp + 4h]
        push	ecx
        mov	ecx, eax
        call column_tree_end_00609500
        mov	eax, dword ptr [esp + 4h]
    loc_00607ae9:
        lea	ecx, [esi + 4bh]
        pop	esi
        cmp	eax, ecx
        je loc_00607af9
        mov	edx, dword ptr [eax + 14h]
        mov	eax, dword ptr [edx + 0ch]
        pop	ecx
        ret
    loc_00607af9:
        xor	eax, eax
        pop	ecx
        ret
    }
}

__declspec(naked) std::int32_t __fastcall column_control_row_count_006090a0(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 1b6h]
        mov	ecx, dword ptr [eax]
        test	ecx, ecx
        je loc_006090b1
        jmp column_row_count_00607ac0
    loc_006090b1:
        xor	eax, eax
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall notify_column_row_scroll_00608ca0(void*, void*) {
    __asm {
        sub	esp, 8h
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 0ah]
        test	eax, eax
        je loc_00608cdc
        mov	eax, dword ptr [esi]
        lea	ecx, [esp + 4h]
        push	ecx
        mov	ecx, esi
        call	dword ptr [eax + 84h]
        mov	edx, dword ptr [eax + 4h]
        mov	eax, dword ptr [eax]
        push	edx
        push	eax
        mov	ecx, esi
        call notify_multiline_range_005fdc20
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 80h]
        push	eax
        mov	ecx, esi
        call notify_multiline_selection_005fdc00
    loc_00608cdc:
        pop	esi
        add	esp, 8h
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall set_column_control_first_row_006088e0(void*, void*, std::int32_t) {
    __asm {
        mov	ecx, dword ptr [ecx + 1b6h]
        mov	ecx, dword ptr [ecx]
        jmp set_column_first_row_00607920
    }
}

__declspec(naked) std::uint32_t __fastcall set_column_first_row_00607920(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi + 83h]
        call column_row_count_00607ac0
        mov	ecx, eax
        mov	eax, dword ptr [esp + 0ch]
        sub	ecx, edi
        cmp	eax, ecx
        jle loc_0060794a
        mov	edi, dword ptr [esi + 83h]
        mov	ecx, esi
        call column_row_count_00607ac0
        sub	eax, edi
    loc_0060794a:
        test	eax, eax
        jge loc_00607950
        xor	eax, eax
    loc_00607950:
        cmp	eax, dword ptr [esi + 7bh]
        je loc_0060796d
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        mov	dword ptr [esi + 7bh], eax
        mov	dword ptr [esi + 7fh], 0h
        call	dword ptr [edx + 8h]
        pop	edi
        mov	al, 1h
        pop	esi
        ret	4h
    loc_0060796d:
        pop	edi
        xor	al, al
        pop	esi
        ret	4h
    }
}

__declspec(naked) std::uint32_t* __fastcall column_control_scroll_range_00608940(void*, void*, std::uint32_t*) {
    __asm {
        mov	eax, dword ptr [ecx + 1b6h]
        push	esi
        mov	ecx, dword ptr [eax]
        mov	esi, dword ptr [ecx + 83h]
        call column_row_count_00607ac0
        sub	eax, esi
        xor	ecx, ecx
        test	eax, eax
        setle	cl
        dec	ecx
        xor	edx, edx
        and	ecx, eax
        mov	eax, dword ptr [esp + 8h]
        pop	esi
        mov	dword ptr [eax], edx
        mov	dword ptr [eax + 4h], ecx
        ret	4h
    }
}

#pragma runtime_checks("", restore)
std::int32_t __fastcall column_control_visible_count_006090c0(void* control, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<unsigned char*>(control) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    if (!child) return 0;
    return *reinterpret_cast<volatile std::int32_t*>(static_cast<unsigned char*>(child) + 0x83);
}
std::int32_t __fastcall column_control_first_row_00608930(void* control, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<unsigned char*>(control) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    return *reinterpret_cast<volatile std::int32_t*>(static_cast<unsigned char*>(child) + 0x7B);
}
}
