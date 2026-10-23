#include "layout_scroll_values.h"
#include "application_profile.h"

namespace nr2003::menus {
// Keep the native S-20 child-binding word, captured registers, and partial EAX return.
__declspec(naked) std::uint32_t __fastcall append_scroll_child_00606f60(void*, void*, void*) {
    __asm {
        push	ecx
        push	ebp
        push	esi
        mov	esi, ecx
        push	edi
        mov	dword ptr [esp + 0ch], 00h
        mov	eax, dword ptr [esi + 09b5h]
        test	eax, eax
        mov	ebp, eax
        jg loc_00606f7f
        mov	ebp, 01h
    loc_00606f7f:
        mov	edi, dword ptr [esp + 014h]
        test	edi, edi
        je loc_00606fd1
        mov	eax, dword ptr [esi]
        push	edi
        mov	ecx, esi
        call	dword ptr [eax + 080h]
        test	al, al
        je loc_00606fc9
        mov	ecx, edi
        call layout_control_kind_00609e80
        cmp	eax, 0ch
        jne loc_00606fa6
        mov	dword ptr [esp + 0ch], edi
    loc_00606fa6:
        mov	ecx, edi
        call layout_control_kind_00609e80
        sub	eax, 0ch
        je loc_00606fbf
        dec	eax
        jne loc_00606fd1
        push	ebp
        mov	ecx, edi
        call set_repeat_button_step_005ff4f0
        jmp loc_00606fd1
    loc_00606fbf:
        push	ebp
        mov	ecx, edi
        call set_slider_step_005fece0
        jmp loc_00606fd1
    loc_00606fc9:
        push	edi
        mov	ecx, esi
        call append_layout_group_child_0060a3c0
    loc_00606fd1:
        mov	ecx, edi
        call layout_control_kind_00609e80
        cmp	eax, 010h
        jne loc_00607013
        push	0aaa4000h
        push	edi
        mov	ecx, esi
        mov	dword ptr [esi + 09c9h], edi
        call bind_layout_group_event_0060a0f0
        mov	ecx, dword ptr [esi + 09c9h]
        push	0aaa4001h
        push	ecx
        mov	ecx, esi
        call bind_layout_group_event_0060a0f0
        mov	edx, dword ptr [esp + 0ch]
        mov	ecx, dword ptr [esi + 09c9h]
        push	edx
        call attach_scroll_slider_006063e0
    loc_00607013:
        xor	al, al
        mov	byte ptr [esi + 09cdh], 01h
        mov	byte ptr [esi + 09ceh], al
        mov	byte ptr [esi + 09cfh], al
        pop	edi
        pop	esi
        pop	ebp
        pop	ecx
        ret	04h
    }
}
}
