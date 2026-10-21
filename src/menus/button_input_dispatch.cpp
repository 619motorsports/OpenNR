#include "button_audio_input.h"
#include "window_dialog_events.h"
#include "../core/crt_locale.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
bool key_matches(std::uint32_t hotkey, std::uint32_t key) {
    const auto hotkey_byte = hotkey & 0xffu;
    if (!hotkey || !core::is_alpha_006c4bfe(static_cast<std::int32_t>(hotkey_byte))) return key == hotkey;
    std::uint32_t first, second;
    const auto key_byte = key & 0xffu;
    // The first lowercase argument remains pending until the second call returns.
    __asm {
        push key_byte
        call core::lower_char_006c6254
        push hotkey_byte
        mov first, eax
        call core::lower_char_006c6254
        add esp, 8
        mov second, eax
    }
    return first == second;
}
void apply_current_state(void* control) {
    __asm {
        mov ecx, control
        mov eax, [ecx+1AEh]
        mov edx, [ecx]
        push eax
        call dword ptr [edx+80h]
    }
}
constexpr std::uint32_t handled = 0xf00d, unhandled = 0xf00e;
}

std::uint32_t __fastcall button_input_mode_zero_0060ae30(void* control, void*, const std::uint32_t* event) {
    const auto kind = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0);
    if (kind == 0xb0b) {
        const auto hotkey = field<std::uint32_t>(control, 0x1b6);
        const auto key = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 4);
        if (!key_matches(hotkey, key) && (!field<std::uint8_t>(control, 9) || key != 10)) return unhandled;
        activate_button_control_0061ac40(control, nullptr);
        return handled;
    }
    if (kind == 0xb0c) {
        const auto flags = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0x10);
        if (flags & 2) press_button_control_0060b360(control, nullptr);
        if (flags & 4) {
            if (field<std::uint8_t>(control, 8) && (field<std::uint8_t>(control, 0x1ae) & 4)
                && !field<std::uint32_t>(control, 0x1ba)) activate_button_control_0061ac40(control, nullptr);
            enable_dialog_action_0060b400(control, nullptr);
        }
        if (flags & 8) release_button_control_0060b440(control, nullptr);
        return handled;
    }
    if (kind == 0xb0e) {
        const auto period = field<std::uint32_t>(control, 0x1ba);
        if (period && (field<std::uint8_t>(control, 0x1ae) & 4)) {
            const auto counter = field<std::uint32_t>(control, 0x1be) - 1u;
            field<std::uint32_t>(control, 0x1be) = counter;
            if (static_cast<std::int32_t>(counter) < 1) {
                field<std::uint32_t>(control, 0x1be) = period;
                field<std::uint8_t>(control, 0x1ad) = 1;
                activate_button_control_0061ac40(control, nullptr);
                field<std::uint8_t>(control, 0x1ad) = 0;
            }
        }
        return handled;
    }
    return unhandled;
}

std::uint32_t __fastcall button_input_mode_one_0060af80(void* control, void*, const std::uint32_t* event) {
    const auto kind = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0);
    if (kind == 0xb0b) {
        const auto key = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 4);
        const auto hotkey = field<std::uint32_t>(control, 0x1b6);
        if (!key_matches(hotkey, key) && (!field<std::uint8_t>(control, 9) || key != 10)) return unhandled;
        if (!(field<std::uint8_t>(control, 0x1ae) & 4)) {
            press_button_control_0060b360(control, nullptr);
            activate_button_control_0061ac40(control, nullptr);
        }
        return handled;
    }
    if (kind == 0xb0c) {
        const auto flags = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0x10);
        if ((flags & 2) && !(field<std::uint8_t>(control, 0x1ae) & 4)) {
            press_button_control_0060b360(control, nullptr);
            activate_button_control_0061ac40(control, nullptr);
        }
        if (flags & 4) apply_current_state(control);
        if (flags & 8) release_button_control_0060b440(control, nullptr);
        return handled;
    }
    return unhandled;
}

std::uint32_t __fastcall button_input_mode_two_0060b080(void* control, void*, const std::uint32_t* event) {
    const auto kind = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0);
    if (kind == 0xb0b) {
        const auto key = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 4);
        const auto hotkey = field<std::uint32_t>(control, 0x1b6);
        if (!key_matches(hotkey, key) && (!field<std::uint8_t>(control, 9) || key != 10)) return unhandled;
        if (!(field<std::uint8_t>(control, 0x1ae) & 4)) press_button_control_0060b360(control, nullptr);
        else enable_dialog_action_0060b400(control, nullptr);
        activate_button_control_0061ac40(control, nullptr);
        return handled;
    }
    if (kind == 0xb0c) {
        const auto flags = field<std::uint32_t>(const_cast<std::uint32_t*>(event), 0x10);
        if (flags & 2) {
            if (!(field<std::uint8_t>(control, 0x1ae) & 4)) press_button_control_0060b360(control, nullptr);
            else enable_dialog_action_0060b400(control, nullptr);
            activate_button_control_0061ac40(control, nullptr);
        }
        if (flags & 4) apply_current_state(control);
        if (flags & 8) release_button_control_0060b440(control, nullptr);
        return handled;
    }
    return unhandled;
}

// Tail calls retain the actual public event-pointer word and the native incoming EAX.
__declspec(naked) std::uint32_t __fastcall dispatch_button_input_0060b1a0(void*, void*, const std::uint32_t*) {
    __asm {
        mov eax, [ecx+1C2h]
        sub eax, 0
        je mode_zero
        dec eax
        je mode_one
        dec eax
        je mode_two
        mov eax, 0F00Eh
        ret 4
    mode_two:
        jmp button_input_mode_two_0060b080
    mode_one:
        jmp button_input_mode_one_0060af80
    mode_zero:
        jmp button_input_mode_zero_0060ae30
    }
}
}
