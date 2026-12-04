#include "button_audio_input.h"
#include "window_dialog_events.h"
#include "../core/crt_locale.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
bool key_matches(std::uint32_t hotkey, std::uint32_t key) {
    const auto hotkey_byte = hotkey & 0xffu;
    if (!hotkey || !core::is_alpha_006c4bfe(static_cast<std::int32_t>(hotkey_byte))) return key == hotkey;
    const auto first = core::lower_char_006c6254(static_cast<std::int32_t>(key & 0xffu));
    const auto second = core::lower_char_006c6254(static_cast<std::int32_t>(hotkey_byte));
    return first == second;
}
void apply_current_state(void* control) {
    using ApplyStateFn = void(__thiscall*)(void*, std::uint32_t);
    auto* vtable = field<const std::uintptr_t*>(control, 0);
    reinterpret_cast<ApplyStateFn>(vtable[0x80 / 4])(control, field<std::uint32_t>(control, 0x1ae));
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

// NR2003.exe 0060B1A0.
std::uint32_t __fastcall dispatch_button_input_0060b1a0(void* control, void*, const std::uint32_t* event) {
    switch (field<std::uint32_t>(control, 0x1c2)) {
        case 0: return button_input_mode_zero_0060ae30(control, nullptr, event);
        case 1: return button_input_mode_one_0060af80(control, nullptr, event);
        case 2: return button_input_mode_two_0060b080(control, nullptr, event);
        default: return unhandled;
    }
}
}
