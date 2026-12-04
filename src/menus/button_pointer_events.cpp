#include "button_audio_input.h"
#include "menu_voice_lifecycle.h"
#include "window_dialog_events.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using nr2003::core::game_foreground_view_00f75168;
using pump_detail::field;

namespace {

using ApplyButtonStateFn = std::uint32_t(__thiscall*)(void*, std::uint32_t);

inline std::uint32_t apply_button_state(void* control, std::uint32_t state) {
    auto* vtable = field<const std::uintptr_t*>(control, 0);
    return reinterpret_cast<ApplyButtonStateFn>(vtable[0x80 / 4])(control, state);
}

} // namespace

// NR2003.exe 005D0FD0.
std::uint32_t __fastcall captured_foreground_input_005d0fd0(void* view, void*) {
    if (!field<std::uint8_t>(view, 0x24)) return 0;
    return field<std::uint32_t>(view, 0xc);
}

// NR2003.exe 0060B230.
std::uint32_t __fastcall enter_button_pointer_0060b230(void* control, void*) {
    const auto hovered = field<std::uint8_t>(control, 8);
    if (hovered != 0) return hovered;

    const auto flag9 = field<std::uint8_t>(control, 9);
    field<std::uint8_t>(control, 8) = 1;
    if (flag9 != 0 && (field<std::uint8_t>(control, 0x1ae) & 4u) != 0 &&
        field<std::uint32_t>(control, 0x1c2) == 0) {
        return apply_button_state(control, 4u);
    }

    const auto captured = captured_foreground_input_005d0fd0(&game_foreground_view_00f75168, nullptr);
    if (captured != 0) return captured;

    if (auto* sound = field<void*>(control, 0x1f)) {
        play_menu_resource_sound_00619cc0(sound, nullptr, field<std::uint32_t>(control, 0x23));
    }
    const auto next_state = (field<std::uint32_t>(control, 0x1ae) & 4u) | 2u;
    set_layout_child_state_0060b1d0(control, nullptr, next_state);
    return next_state;
}

// NR2003.exe 0060B2A0.
std::uint32_t __fastcall leave_button_pointer_0060b2a0(void* control, void*) {
    if (field<std::uint8_t>(control, 8) == 0) return 0;

    const auto mode = field<std::uint32_t>(control, 0x1c2);
    field<std::uint8_t>(control, 8) = 0;
    if (mode == 0) {
        if (field<std::uint8_t>(control, 9) != 0 && (field<std::uint8_t>(control, 0x1ae) & 4u) != 0) {
            return apply_button_state(control, 2u);
        }
        const auto captured = captured_foreground_input_005d0fd0(&game_foreground_view_00f75168, nullptr);
        if (captured != 0) return captured;
        set_layout_child_state_0060b1d0(control, nullptr, 1u);
        return 1u;
    }

    if (mode == 1 || mode == 2) {
        const auto next_state = field<std::uint32_t>(control, 0x1ae) & ~2u;
        field<std::uint32_t>(control, 0x1ae) = next_state;
        return apply_button_state(control, next_state);
    }
    return mode;
}

} // namespace nr2003::menus
