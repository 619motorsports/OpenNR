#include "button_audio_input.h"
#include "menu_voice_lifecycle.h"
#include "window_dialog_events.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using nr2003::core::game_foreground_view_00f75168;

std::uint32_t __fastcall captured_foreground_input_005d0fd0(void* view, void*) {
    if (!pump_detail::field<std::uint8_t>(view, 0x24)) return 0;
    return pump_detail::field<std::uint32_t>(view, 0xc);
}

// The no-change paths return the native partial EAX, including incoming upper bits.
__declspec(naked) std::uint32_t __fastcall enter_button_pointer_0060b230(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov al, [esi+8]
        test al, al
        jne done
        mov al, [esi+9]
        mov byte ptr [esi+8], 1
        test al, al
        je query_capture
        test byte ptr [esi+1AEh], 4
        je query_capture
        mov eax, [esi+1C2h]
        test eax, eax
        jne query_capture
        mov eax, [esi]
        push 4
        call dword ptr [eax+80h]
        pop esi
        ret
    query_capture:
        mov ecx, offset game_foreground_view_00f75168
        call captured_foreground_input_005d0fd0
        test eax, eax
        jne done
        mov ecx, [esi+1Fh]
        test ecx, ecx
        je set_state
        mov edx, [esi+23h]
        push edx
        call play_menu_resource_sound_00619cc0
    set_state:
        mov eax, [esi+1AEh]
        mov ecx, esi
        and eax, 4
        or al, 2
        push eax
        call set_layout_child_state_0060b1d0
    done:
        pop esi
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall leave_button_pointer_0060b2a0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov al, [esi+8]
        test al, al
        je done
        mov eax, [esi+1C2h]
        mov byte ptr [esi+8], 0
        test eax, eax
        jne other_mode
        mov al, [esi+9]
        test al, al
        je query_capture
        test byte ptr [esi+1AEh], 4
        je query_capture
        mov eax, [esi]
        push 2
        call dword ptr [eax+80h]
        pop esi
        ret
    query_capture:
        mov ecx, offset game_foreground_view_00f75168
        call captured_foreground_input_005d0fd0
        test eax, eax
        jne done
        push 1
        mov ecx, esi
        call set_layout_child_state_0060b1d0
        pop esi
        ret
    other_mode:
        cmp eax, 1
        je clear_hover
        cmp eax, 2
        jne done
    clear_hover:
        mov edx, [esi+1AEh]
        mov ecx, esi
        and edx, -3
        mov [esi+1AEh], edx
        mov eax, edx
        mov edx, [esi]
        push eax
        call dword ptr [edx+80h]
    done:
        pop esi
        ret
    }
}
}
