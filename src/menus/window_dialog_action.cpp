#include "window_dialog_events.h"
#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// Main 0060B320..0060B350 captures the full state before the bit test.
void __fastcall disable_dialog_action_0060b320(void* action, void*) {
    const auto state = field<std::uint32_t>(action, 0x1AE);
    if (state & 4) return;
    set_layout_child_state_0060b1d0(action, nullptr, (state & 2) | 4);
    auto* parent = field<void*>(action, 0xA);
    invoke<void>(parent, 0x40, action, 0xAAA1002u, 0u);
}

// Main 0060B400..0060B436 reads the parent after the state callback.
void __fastcall enable_dialog_action_0060b400(void* action, void*) {
    if (!(field<std::uint8_t>(action, 0x1AE) & 4)) return;
    const std::uint32_t mode = field<std::uint8_t>(action, 8) ? 2 : 1;
    set_layout_child_state_0060b1d0(action, nullptr, mode);
    auto* parent = field<void*>(action, 0xA);
    invoke<void>(parent, 0x40, action, 0xAAA1003u, 0u);
}
}
