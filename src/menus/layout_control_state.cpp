#include "layout_control_state.h"
#include "layout_multiline_events.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 0060AD50..0060AD77.
std::uint32_t __fastcall disable_button_control_0060ad50(void* control, void*) {
    if (field<std::uint8_t>(control, 0x8F) == 0) return 0;
    const auto mode = field<std::uint32_t>(control, 0x1B2);
    field<std::uint8_t>(control, 0x8F) = 0;
    field<std::uint32_t>(control, 0x1B2) = 0;
    return invoke<std::uint32_t>(control, 0x80, mode);
}

// NR2003.exe 0060AD80..0060ADB2.
std::uint32_t __fastcall enable_button_control_0060ad80(void* control, void*) {
    const auto enabled = field<std::uint8_t>(control, 0x8F);
    if (enabled != 0) return enabled;
    const auto mode = field<std::uint32_t>(control, 0x1B2);
    field<std::uint8_t>(control, 0x8F) = 1;
    field<std::uint32_t>(control, 0x1B2) = 0;
    const auto result = invoke<std::uint32_t>(control, 0x80, mode);
    field<std::uint8_t>(control, 8) = 0;
    return result;
}

// NR2003.exe 0060ADC0..0060ADEF.
std::uint32_t __fastcall bind_button_control_view_0060adc0(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    const auto mode = field<std::uint32_t>(control, 0x1B2);
    field<std::uint32_t>(control, 0x1B2) = 0;
    const auto result = invoke<std::uint32_t>(control, 0x80, mode);
    field<std::uint8_t>(control, 8) = 0;
    return result;
}

// NR2003.exe 0060ADF0..0060AE2A.
std::uint32_t __fastcall refresh_button_control_0060adf0(void* control, void*) {
    apply_control_child_configuration_00609d40(control, nullptr);
    const auto mode = field<std::uint32_t>(control, 0x1C2);
    if (mode == 1 || mode == 2) {
        auto* record = field<void*>(control, 0xE);
        if (field<std::uint32_t>(record, 0x445)) {
            set_layout_child_state_0060b1d0(control, nullptr, 4);
            return 0;
        }
    }
    set_layout_child_state_0060b1d0(control, nullptr, 1);
    return 0;
}

// NR2003.exe 0060B200..0060B20D.
std::uint32_t __fastcall acquire_button_control_focus_0060b200(void* control, void*) {
    const auto result = acquire_layout_focus_00609cb0(control, nullptr);
    field<std::uint8_t>(control, 9) = 1;
    return result;
}

// NR2003.exe 0060B210..0060B22B.
std::uint32_t __fastcall release_button_control_focus_0060b210(void* control, void*, void* next) {
    release_layout_focus_00609ce0(control, nullptr, next);
    field<std::uint8_t>(control, 9) = 0;
    return invoke<std::uint32_t>(control, 0x70);
}
}
