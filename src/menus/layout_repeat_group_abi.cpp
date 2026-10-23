#include "layout_repeat_group.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::menus {
// The formatter publishes its native 80-byte text buffer and pending varargs.
__declspec(naked) std::uint32_t __fastcall set_repeat_button_step_005ff4f0(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 0eh]
        test	eax, eax
        je loc_005ff501
        mov	edx, dword ptr [eax + 0441h]
        test	edx, edx
        je loc_005ff50b
    loc_005ff501:
        mov	eax, dword ptr [ecx + 01cbh]
        test	eax, eax
        jne loc_005ff51a
    loc_005ff50b:
        mov	eax, dword ptr [esp + 04h]
        neg	eax
        mov	dword ptr [ecx + 01bah], eax
        ret	04h
    loc_005ff51a:
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [ecx + 01bah], eax
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall disable_repeat_group_005ff7c0(void*, void*) {
    __asm {
        jmp disable_layout_group_0060a1d0
    }
}
__declspec(naked) std::uint32_t __fastcall enable_repeat_group_005ff7d0(void*, void*) {
    __asm {
        jmp enable_layout_group_0060a1a0
    }
}
__declspec(naked) std::uint32_t __fastcall refresh_repeat_group_label_005ff7e0(void*, void*) {
    __asm {
        sub	esp, 050h
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 09b9h]
        mov	ecx, dword ptr [esi + 09c1h]
        cmp	ecx, eax
        jge loc_005ff7fc
        mov	dword ptr [esi + 09c1h], eax
    loc_005ff7fc:
        mov	eax, dword ptr [esi + 09bdh]
        mov	ecx, dword ptr [esi + 09c1h]
        cmp	ecx, eax
        jle loc_005ff812
        mov	dword ptr [esi + 09c1h], eax
    loc_005ff812:
        mov	eax, dword ptr [esi + 09c1h]
        lea	ecx, [esp + 04h]
        push	eax
        push	offset layout_repeat_group_format_00755e74
        push	ecx
        call core::format_006c4f81
        mov	esi, dword ptr [esi + 09c5h]
        add	esp, 0ch
        test	esi, esi
        je loc_005ff84b
        mov	edx, dword ptr [esi + 01aeh]
        mov	ecx, dword ptr [edx]
        test	ecx, ecx
        je loc_005ff84b
        mov	eax, dword ptr [ecx]
        lea	edx, [esp + 04h]
        push	edx
        call	dword ptr [eax + 06ch]
    loc_005ff84b:
        pop	esi
        add	esp, 050h
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall bind_repeat_group_child_005ff880(void*, void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	esi, ecx
        push	edi
        call bind_multiline_group_child_005fddc0
        test	al, al
        jne loc_005ff897
        pop	edi
        pop	esi
        ret	04h
    loc_005ff897:
        mov	ecx, edi
        call layout_control_kind_00609e80
        cmp	eax, 0dh
        jne loc_005ff8b5
        mov	eax, dword ptr [esi + 09b5h]
        test	eax, eax
        je loc_005ff8b5
        push	eax
        mov	ecx, edi
        call set_repeat_button_step_005ff4f0
    loc_005ff8b5:
        pop	edi
        mov	al, 01h
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall ignore_repeat_group_geometry_005ffbc0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        ret	010h
    }
}
__declspec(naked) void* __fastcall destroy_repeat_group_005ffbd0(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_layout_group_0060a0b0
        test	byte ptr [esp + 08h], 01h
        je loc_005ffbec
        test	esi, esi
        je loc_005ffbec
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_005ffbec:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
}
