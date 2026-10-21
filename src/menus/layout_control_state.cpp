#include "layout_control_state.h"
#include "layout_multiline_events.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060AD50..0060AD77 retains incoming upper EAX when already disabled.
__declspec(naked) std::uint32_t __fastcall disable_button_control_0060ad50(void*, void*) {
    __asm {
        mov al, [ecx+8Fh]
        xor edx, edx
        cmp al, dl
        je disabled
        mov eax, [ecx+1B2h]
        mov [ecx+8Fh], dl
        mov [ecx+1B2h], edx
        mov edx, [ecx]
        push eax
        call dword ptr [edx+80h]
    disabled:
        ret
    }
}

// Main 0060AD80..0060ADB2 retains the pending mode through both stores.
__declspec(naked) std::uint32_t __fastcall enable_button_control_0060ad80(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov al, [esi+8Fh]
        test al, al
        jne enabled
        mov eax, [esi+1B2h]
        mov edx, [esi]
        push eax
        mov byte ptr [esi+8Fh], 1
        mov dword ptr [esi+1B2h], 0
        call dword ptr [edx+80h]
        mov byte ptr [esi+8], 0
    enabled:
        pop esi
        ret
    }
}

// Main 0060ADC0..0060ADEF pushes the old mode before clearing it.
__declspec(noinline) std::uint32_t __fastcall bind_button_control_view_0060adc0(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, static_cast<volatile std::uint32_t&>(view));
    std::uint32_t result;
    __asm {
        mov ecx, control
        mov eax, [ecx+1B2h]
        mov edx, [ecx]
        push eax
        mov dword ptr [ecx+1B2h], 0
        call dword ptr [edx+80h]
        mov ecx, control
        mov byte ptr [ecx+8], 0
        mov result, eax
    }
    return result;
}

// Main 0060ADF0..0060AE2A samples mode and record after child callbacks.
__declspec(noinline) std::uint32_t __fastcall refresh_button_control_0060adf0(void* control, void*) {
    apply_control_child_configuration_00609d40(control, nullptr);
    const auto mode = field<std::uint32_t>(control, 0x1C2);
    if (mode == 1 || mode == 2) {
        auto* record = field<void*>(control, 0xE);
        if (field<std::uint32_t>(record, 0x445)) {
            std::uint32_t result;
            __asm {
                push 4
                mov ecx, control
                call set_layout_child_state_0060b1d0
                mov result, eax
            }
            return result;
        }
    }
    std::uint32_t result;
    __asm {
        push 1
        mov ecx, control
        call set_layout_child_state_0060b1d0
        mov result, eax
    }
    return result;
}

// Main 0060B200..0060B20D supplies the original incoming EAX to the focus provider.
__declspec(naked) std::uint32_t __fastcall acquire_button_control_focus_0060b200(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call acquire_layout_focus_00609cb0
        mov byte ptr [esi+9], 1
        pop esi
        ret
    }
}

// Main 0060B210..0060B22B forwards the real focus result through invalidation.
__declspec(naked) std::uint32_t __fastcall release_button_control_focus_0060b210(void*, void*, void*) {
    __asm {
        mov eax, [esp+4]
        push esi
        push eax
        mov esi, ecx
        call release_layout_focus_00609ce0
        mov edx, [esi]
        mov ecx, esi
        mov byte ptr [esi+9], 0
        call dword ptr [edx+70h]
        pop esi
        ret 4
    }
}
}
