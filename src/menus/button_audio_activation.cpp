#include "button_audio_input.h"
#include "menu_voice_lifecycle.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
using pump_detail::field;

std::uint32_t __fastcall clear_button_payload_00602a90(void*, void*, std::uint32_t* output) {
    auto* const captured = output;
    *static_cast<volatile std::uint32_t*>(captured) = 0;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(captured));
}

__declspec(noinline) std::uint32_t __fastcall activate_button_control_0061ac40(void* control, void*) {
    volatile std::uint32_t payload = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control));
    auto* sound = field<void*>(control, 0x17);
    if (sound && !field<std::uint8_t>(control, 0x1ad))
        play_menu_resource_sound_00619cc0(sound, nullptr, field<std::uint32_t>(control, 0x1b));
    std::uint32_t result;
    // Slot 34 fills this live word before its value enters the parent's real packet.
    __asm {
        mov esi, control
        mov edx, [esi]
        lea eax, payload
        push eax
        mov ecx, esi
        call dword ptr [edx+34h]
        push ecx
        mov ecx, payload
        mov eax, esp
        push 0AAA0000h
        push esi
        mov [eax], ecx
        mov ecx, [esi+0Ah]
        mov edx, [ecx]
        call dword ptr [edx+40h]
        mov result, eax
    }
    return result;
}

std::uint32_t __fastcall press_button_control_0060b360(void* control, void*) {
    const auto state = field<std::uint32_t>(control, 0x1ae);
    if (!(state & 4u)) {
        set_layout_child_state_0060b1d0(control, nullptr, (state & 2u) | 4u);
        // Both notifications retain their native pending payload store and table order.
        __asm {
            mov esi, control
            push ecx
            mov ecx, [esi+0Ah]
            mov eax, esp
            push 0AAA1002h
            push esi
            mov dword ptr [eax], 0
            mov eax, [ecx]
            call dword ptr [eax+40h]
            push ecx
            mov ecx, [esi+0Ah]
            mov eax, esp
            push 0AAA1001h
            mov edx, [ecx]
            push esi
            mov dword ptr [eax], 0
            call dword ptr [edx+40h]
        }
        const auto period = field<std::uint32_t>(control, 0x1ba);
        if (static_cast<std::int32_t>(period) > 0) {
            field<std::uint32_t>(control, 0x1be) = period << 2;
            activate_button_control_0061ac40(control, nullptr);
        }
    }
    std::uint32_t result = field<std::uint32_t>(control, 0x1c6);
    if (result) result = reinterpret_cast<std::uint32_t(__cdecl*)(void*)>(result)(control);
    auto cursor = field<std::uint32_t>(control, 0x1d6);
    const auto count = field<std::uint32_t>(control, 0x1ca);
    const auto end = cursor + count * 4u;
    while (cursor != end) {
        auto* observer = field<void*>(reinterpret_cast<void*>(cursor), 0);
        __asm {
            mov ecx, observer
            mov eax, [ecx]
            call dword ptr [eax+4]
            mov result, eax
        }
        cursor += 4;
    }
    return result;
}

// The three argument words occupy the actual parent callback packet.
__declspec(naked) std::uint32_t __fastcall release_button_control_0060b440(void*, void*) {
    __asm {
        push ecx
        mov eax, ecx
        mov ecx, esp
        push 0AAA1004h
        push eax
        mov dword ptr [ecx], 1
        mov ecx, [eax+0Ah]
        mov edx, [ecx]
        call dword ptr [edx+40h]
        ret
    }
}
}
