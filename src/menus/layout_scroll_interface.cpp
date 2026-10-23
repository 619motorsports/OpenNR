#include "layout_scroll_interface.h"
#include "layout_radio_group.h"
#include "layout_selection_group.h"
#include "layout_file_list_selection.h"
#include "layout_scroll_notifications.h"
namespace nr2003::menus {
// Public packets, partial EAX results, and native tail receivers remain observable.
__declspec(naked) void* __fastcall destroy_scroll_group_00607360(void*, void*, std::uint32_t) {
    __asm {
        push	esi
        mov	esi, ecx
        call dispose_layout_group_0060a0b0
        test	byte ptr [esp + 08h], 01h
        je loc_0060737c
        test	esi, esi
        je loc_0060737c
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060737c:
        mov	eax, esi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall configure_scroll_group_child_006072a0(void*, void*) {
    __asm {
        xor	edx, edx
        push	esi
        mov	esi, dword ptr [ecx]
        xor	eax, eax
        push	edx
        push	eax
        mov	eax, dword ptr [ecx + 01adh]
        push	eax
        call	dword ptr [esi + 090h]
        pop	esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall forward_scroll_group_selection_00607350(void*, void*, std::uint32_t) {
    __asm {
        jmp set_scroll_list_selection_006070b0
    }
}
std::int32_t __fastcall read_scroll_group_selection_00607160(void* group, void*, std::int32_t* output) {
    const auto value = file_list_selection_006070a0(group, nullptr);
    *static_cast<volatile std::int32_t*>(output) = value;
    return value;
}
__declspec(naked) std::uint32_t __fastcall clear_scroll_group_if_enabled_00607210(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 09cfh]
        test	al, al
        jne loc_0060721f
        jmp clear_file_list_group_state_00607200
    loc_0060721f:
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall enable_scroll_group_if_enabled_00607250(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 09cfh]
        test	al, al
        jne loc_0060725f
        jmp enable_scroll_group_state_00607220
    loc_0060725f:
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall forward_scroll_group_event_00607120(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, ecx
        mov	ecx, dword ptr [esp + 08h]
        push	esi
        cmp	ecx, dword ptr [eax + 09c9h]
        jne loc_00607153
        mov	edx, dword ptr [esp + 014h]
        mov	ecx, dword ptr [eax + 0ah]
        test	edx, edx
        mov	esi, dword ptr [ecx]
        push	edx
        jge loc_0060714a
        push	0aaa4001h
        push	eax
        call	dword ptr [esi + 040h]
        pop	esi
        ret	010h
    loc_0060714a:
        push	0aaa4000h
        push	eax
        call	dword ptr [esi + 040h]
    loc_00607153:
        pop	esi
        ret	010h
    }
}
__declspec(naked) std::uint32_t __fastcall ignore_scroll_group_word_00607340(void*, void*, std::uint32_t) {
    __asm {
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall propagate_scroll_group_range_00607170(void*, void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	ebx
        mov	ebx, dword ptr [esp + 0ch]
        push	esi
        mov	esi, dword ptr [esp + 014h]
        push	edi
        push	esi
        push	ebx
        push	eax
        mov	edi, ecx
        call propagate_multiline_range_005fdf00
        sub	esi, ebx
        jne loc_006071bb
        mov	eax, dword ptr [edi + 05adh]
        cmp	eax, 01h
        jle loc_006071ae
        lea	esi, [edi + 01b1h]
        lea	ebx, [eax - 01h]
    loc_006071a1:
        mov	ecx, dword ptr [esi]
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 04ch]
        add	esi, 04h
        dec	ebx
        jne loc_006071a1
    loc_006071ae:
        mov	byte ptr [edi + 09ceh], 01h
        pop	edi
        pop	esi
        pop	ebx
        ret	0ch
    loc_006071bb:
        mov	al, byte ptr [edi + 09cdh]
        test	al, al
        je loc_006071e6
        mov	eax, dword ptr [edi + 05adh]
        cmp	eax, 01h
        jle loc_006071e6
        lea	esi, [edi + 01b1h]
        lea	ebx, [eax - 01h]
    loc_006071d9:
        mov	ecx, dword ptr [esi]
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 050h]
        add	esi, 04h
        dec	ebx
        jne loc_006071d9
    loc_006071e6:
        mov	byte ptr [edi + 09ceh], 00h
        pop	edi
        pop	esi
        pop	ebx
        ret	0ch
    }
}
}
