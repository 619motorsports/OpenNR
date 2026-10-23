#include "layout_scroll_notifications.h"
#include "application_profile.h"

namespace nr2003::menus {
// Preserve partial returns, native pending focus words, and tail-call receivers.
__declspec(naked) std::uint32_t __fastcall enable_scroll_link_00606ca0(void*, void*, std::uint32_t) {
    __asm {
        mov	al, byte ptr [esp + 04h]
        push	esi
        push	edi
        mov	edi, ecx
        test	al, al
        jne loc_00606ce8
        lea	esi, [edi - 09c5h]
        mov	ecx, esi
        call activate_scroll_parent_00607260
        mov	ecx, esi
        call enable_scroll_group_state_00607220
        mov	ecx, esi
        call focus_scroll_first_child_00607050
        mov	eax, dword ptr [edi - 0418h]
        cmp	eax, 01h
        jle loc_00606ce8
        lea	esi, [edi - 0814h]
        lea	edi, [eax - 01h]
    loc_00606cdb:
        mov	ecx, dword ptr [esi]
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 050h]
        add	esi, 04h
        dec	edi
        jne loc_00606cdb
    loc_00606ce8:
        pop	edi
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall disable_scroll_link_00606cf0(void*, void*, std::uint32_t) {
    __asm {
        mov	al, byte ptr [esp + 04h]
        push	esi
        test	al, al
        mov	esi, ecx
        je loc_00606d34
        push	ebx
        lea	ebx, [esi - 09c5h]
        mov	ecx, ebx
        call clear_file_list_group_state_00607200
        mov	eax, dword ptr [esi - 0418h]
        cmp	eax, 01h
        jle loc_00606d2c
        push	edi
        add	esi, 0fffff7ech
        lea	edi, [eax - 01h]
    loc_00606d1e:
        mov	ecx, dword ptr [esi]
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 04ch]
        add	esi, 04h
        dec	edi
        jne loc_00606d1e
        pop	edi
    loc_00606d2c:
        mov	ecx, ebx
        call refresh_file_list_parent_00607280
        pop	ebx
    loc_00606d34:
        pop	esi
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall focus_scroll_first_child_00607050(void*, void*) {
    __asm {
        mov	eax, ecx
        mov	ecx, dword ptr [eax + 0ah]
        mov	eax, dword ptr [eax + 01adh]
        push	eax
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 050h]
        _emit 0xc3
    }
}
__declspec(naked) std::uint32_t __fastcall enable_scroll_group_state_00607220(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 09ceh]
        mov	byte ptr [esi + 09cdh], 01h
        test	al, al
        je loc_00607245
        call set_layout_control_state_00609e40
        mov	ecx, dword ptr [esi + 01adh]
        pop	esi
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 050h]
    loc_00607245:
        pop	esi
        jmp set_layout_group_state_0060a170
    }
}
__declspec(naked) std::uint32_t __fastcall activate_scroll_parent_00607260(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 0ah]
        test	eax, eax
        je loc_00607275
        mov	eax, dword ptr [eax + 03dh]
        test	eax, eax
        je loc_00607275
        mov	edx, dword ptr [eax]
        mov	ecx, eax
        jmp	dword ptr [edx + 010h]
    loc_00607275:
        _emit 0xc3
    }
}
}
