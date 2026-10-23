#include "layout_column_selection.h"
#include "layout_column_row_selection.h"

namespace nr2003::menus {
// Native public outputs, pending calls, and saved selection scratch can alias.
__declspec(naked) std::uint32_t __fastcall column_control_selection_00608b70(void*, void*, std::uint32_t*, std::uint32_t*) {
    __asm {
        push	esi
        mov	esi, ecx
        call column_selection_enabled_00608c60
        test	eax, eax
        je loc_00608b98
        mov	ecx, dword ptr [esp + 08h]
        mov	eax, dword ptr [esi + 01c3h]
        mov	dword ptr [ecx], eax
        mov	eax, dword ptr [esp + 0ch]
        test	eax, eax
        je loc_00608b98
        mov	edx, dword ptr [esi + 01c7h]
        mov	dword ptr [eax], edx
    loc_00608b98:
        pop	esi
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall set_column_control_selection_00608ba0(void*, void*, std::int32_t, std::int32_t, std::uint32_t) {
    __asm {
        push	ecx
        push	esi
        mov	esi, ecx
        mov	byte ptr [esp + 07h], 00h
        call column_selection_enabled_00608c60
        test	eax, eax
        je loc_00608c59
        mov	eax, dword ptr [esi + 01b6h]
        push	ebx
        push	ebp
        push	edi
        mov	ebx, dword ptr [eax]
        mov	ecx, ebx
        call column_row_count_00607ac0
        mov	edi, dword ptr [esp + 018h]
        cmp	edi, eax
        jge loc_00608c25
        mov	eax, dword ptr [esi + 01c3h]
        mov	ebp, dword ptr [esp + 01ch]
        cmp	eax, edi
        jne loc_00608be6
        cmp	dword ptr [esi + 01c7h], ebp
        je loc_00608c25
    loc_00608be6:
        cmp	eax, -01h
        jne loc_00608bf3
        cmp	dword ptr [esi + 01c7h], eax
        je loc_00608c02
    loc_00608bf3:
        mov	ecx, dword ptr [esi + 01c7h]
        push	ecx
        push	eax
        mov	ecx, ebx
        call clear_column_selection_00607dd0
    loc_00608c02:
        cmp	edi, -01h
        mov	dword ptr [esi + 01c3h], edi
        mov	dword ptr [esi + 01c7h], ebp
        jne loc_00608c17
        cmp	ebp, edi
        je loc_00608c20
    loc_00608c17:
        push	ebp
        push	edi
        mov	ecx, ebx
        call mark_column_selection_00607d00
    loc_00608c20:
        mov	byte ptr [esp + 013h], 01h
    loc_00608c25:
        mov	al, byte ptr [esp + 020h]
        test	al, al
        je loc_00608c40
        mov	eax, dword ptr [esi + 01c3h]
        cmp	eax, -01h
        je loc_00608c40
        push	eax
        mov	ecx, ebx
        call ensure_column_row_visible_00608520
    loc_00608c40:
        mov	al, byte ptr [esp + 013h]
        pop	edi
        pop	ebp
        pop	ebx
        test	al, al
        je loc_00608c59
        mov	ecx, esi
        call notify_column_row_scroll_00608ca0
        mov	ecx, esi
        call column_selection_hook_00608d70
    loc_00608c59:
        pop	esi
        pop	ecx
        ret	0ch
    }
}
__declspec(naked) std::uint32_t __fastcall ensure_column_row_visible_00608520(void*, void*, std::int32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	eax, dword ptr [esi + 07bh]
        cmp	edi, eax
        jl loc_0060853b
        mov	ecx, dword ptr [esi + 083h]
        add	ecx, eax
        cmp	edi, ecx
        jl loc_00608577
    loc_0060853b:
        push	ebx
        mov	ebx, dword ptr [esi + 083h]
        mov	ecx, esi
        call column_row_count_00607ac0
        mov	edx, ebx
        mov	dword ptr [esi + 07fh], 00h
        sub	edx, eax
        add	edx, edi
        test	edx, edx
        jle loc_0060856c
        sub	eax, ebx
        mov	ecx, esi
        mov	dword ptr [esi + 07bh], eax
        mov	eax, dword ptr [esi]
        call	dword ptr [eax + 08h]
        pop	ebx
        pop	edi
        pop	esi
        ret	04h
    loc_0060856c:
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        mov	dword ptr [esi + 07bh], edi
        call	dword ptr [eax + 08h]
        pop	ebx
    loc_00608577:
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall column_selection_hook_00608d70(void*, void*) {
    __asm {
        _emit 0xC3
    }
}

__declspec(noinline) std::uint32_t __fastcall column_selection_enabled_00608c60(void* object, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(object) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    return child ? *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(child) + 0x8B) : 0;
}
}
