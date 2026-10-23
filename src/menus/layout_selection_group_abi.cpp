#include "layout_selection_group.h"
#include "core/task_state_exchange.h"

namespace nr2003::menus {

// Main 0x61b460; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall close_selection_group_0061b460(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 9b5h]
        test	al, al
        je loc_0061b4ab
        mov	ecx, dword ptr [esi + 9beh]
        mov	byte ptr [esi + 9b5h], 0h
        test	ecx, ecx
        je loc_0061b483
        call enable_dialog_action_0060b400
    loc_0061b483:
        mov	esi, dword ptr [esi + 9bah]
        test	esi, esi
        je loc_0061b4ab
        mov	eax, dword ptr [esi + 9c9h]
        test	eax, eax
        je loc_0061b4ab
        mov	cl, 1h
        mov	byte ptr [eax + 1d5h], cl
        mov	byte ptr [eax + 1d4h], cl
        mov	byte ptr [eax + 1d6h], cl
    loc_0061b4ab:
        pop	esi
        ret
    }
}

// Main 0x61b4b0; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall open_selection_group_0061b4b0(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 9b5h]
        test	al, al
        jne loc_0061b4fc
        mov	ecx, dword ptr [esi + 9beh]
        mov	byte ptr [esi + 9b5h], 1h
        test	ecx, ecx
        je loc_0061b4d3
        call press_button_control_0060b360
    loc_0061b4d3:
        mov	esi, dword ptr [esi + 9bah]
        test	esi, esi
        je loc_0061b4fc
        mov	eax, dword ptr [esi + 9c9h]
        test	eax, eax
        je loc_0061b4fc
        mov	byte ptr [eax + 1d5h], 0h
        mov	byte ptr [eax + 1d4h], 1h
        mov	byte ptr [eax + 1d6h], 1h
    loc_0061b4fc:
        pop	esi
        ret
    }
}

// Main 0x61b500; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall close_selection_group_word_0061b500(void*, void*, std::uint32_t) {
    __asm {
        call close_selection_group_0061b460
        ret	4h
    }
}

// Main 0x61b510; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall append_selection_group_child_0061b510(void*, void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	edi, dword ptr [esp + 0ch]
        mov	esi, ecx
        push	edi
        call append_layout_group_child_0060a3c0
        push	0aaa1001h
        push	edi
        mov	ecx, esi
        call bind_layout_group_event_0060a0f0
        pop	edi
        pop	esi
        ret	4h
    }
}

// Main 0x61b530; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall selection_group_reply_0061b530(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, 0f00eh
        ret	4h
    }
}

// Main 0x61b540; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall handle_selection_group_event_0061b540(void*, void*, void*, void*, void*, std::uint32_t) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi]
        call	dword ptr [eax + 74h]
        test	al, al
        je loc_0061b5a1
        mov	edi, dword ptr [esi + 9bah]
        mov	eax, dword ptr [esp + 14h]
        cmp	eax, edi
        jne loc_0061b5c5
        mov	ebx, dword ptr [esp + 1ch]
        mov	ecx, edi
        call file_list_selection_006070a0
        mov	ecx, edi
        push	eax
        call file_list_text_00607030
        test	ebx, ebx
        jl loc_0061b5a7
        mov	ecx, dword ptr [esi + 9b6h]
        mov	ecx, dword ptr [ecx + 1aeh]
        mov	ecx, dword ptr [ecx]
        test	ecx, ecx
        je loc_0061b58b
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx + 68h]
    loc_0061b58b:
        mov	ecx, dword ptr [esi + 0ah]
        push	ebx
        push	0aaa4000h
        push	esi
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 40h]
    loc_0061b59a:
        mov	ecx, esi
    loc_0061b59c:
        call close_selection_group_0061b460
    loc_0061b5a1:
        pop	edi
        pop	esi
        pop	ebx
        ret	10h
    loc_0061b5a7:
        mov	esi, dword ptr [esi + 9b6h]
        mov	ecx, dword ptr [esi + 1aeh]
        mov	ecx, dword ptr [ecx]
        test	ecx, ecx
        je loc_0061b5a1
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx + 68h]
        pop	edi
        pop	esi
        pop	ebx
        ret	10h
    loc_0061b5c5:
        mov	ecx, dword ptr [esi + 9beh]
        cmp	eax, ecx
        jne loc_0061b5e9
        mov	eax, dword ptr [ecx + 1aeh]
        mov	ecx, esi
        shr	eax, 2h
        test	al, 1h
        je loc_0061b59c
        call open_selection_group_0061b4b0
        pop	edi
        pop	esi
        pop	ebx
        ret	10h
    loc_0061b5e9:
        cmp	eax, dword ptr [esi + 9b6h]
        jne loc_0061b5a1
        cmp	dword ptr [esp + 1ch], 0aaa0003h
        jne loc_0061b59a
        mov	ecx, esi
        call open_selection_group_0061b4b0
        mov	ecx, dword ptr [esi + 9bah]
        call focus_file_list_control_006070c0
        pop	edi
        pop	esi
        pop	ebx
        ret	10h
    }
}

// Main 0x61b620; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall selection_group_noop_0061b620(void*, void*) {
    __asm {
        _emit 0xC3
    }
}

// Main 0x606400; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall bind_file_list_text_control_00606400(void*, void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 1b7h]
        mov	edx, dword ptr [esp + 4h]
        mov	ecx, dword ptr [eax]
        mov	dword ptr [ecx + 0abh], edx
        ret	4h
    }
}

// Main 0x6070a0; preserve native pending words and raw registers.
__declspec(naked) std::int32_t __fastcall file_list_selection_006070a0(void*, void*) {
    __asm {
        mov	ecx, dword ptr [ecx + 9c9h]
        jmp file_list_child_selection_00606840
    }
}

// Main 0x6070c0; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall focus_file_list_control_006070c0(void*, void*) {
    __asm {
        sub	esp, 14h
        mov	eax, ecx
        push	esi
        mov	ecx, dword ptr [eax + 0ah]
        mov	esi, dword ptr [eax + 9c9h]
        push	esi
        mov	eax, dword ptr [ecx]
        call	dword ptr [eax + 50h]
        mov	ecx, offset core::game_foreground_view_00f75168
        mov	dword ptr [esp + 4h], 0b0ch
        call scaled_pointer_x_00619ab0
        mov	ecx, offset core::game_foreground_view_00f75168
        mov	dword ptr [esp + 8h], eax
        call scaled_pointer_y_00619af0
        mov	dword ptr [esp + 0ch], eax
        mov	dword ptr [esp + 14h], 2h
        mov	edx, dword ptr [esi]
        lea	eax, [esp + 4h]
        push	eax
        mov	ecx, esi
        call	dword ptr [edx + 8h]
        pop	esi
        add	esp, 14h
        ret
    }
}

// Main 0x607200; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall clear_file_list_group_state_00607200(void*, void*) {
    __asm {
        mov	byte ptr [ecx + 9cdh], 0h
        jmp clear_layout_group_state_0060a140
    }
}

// Main 0x607280; preserve native pending words and raw registers.
__declspec(naked) std::uint32_t __fastcall refresh_file_list_parent_00607280(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 0ah]
        test	eax, eax
        je loc_00607295
        mov	eax, dword ptr [eax + 3dh]
        test	eax, eax
        je loc_00607295
        mov	edx, dword ptr [eax]
        mov	ecx, eax
        jmp	dword ptr [edx + 0ch]
    loc_00607295:
        ret
    }
}
}
