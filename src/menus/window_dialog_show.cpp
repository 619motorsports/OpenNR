#include "window_dialog_virtual.h"
#include "application_profile.h"
#include "profile_workflow.h"
#include "layout_multiline.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// Main 005FCE80..005FCED9 captures the child again after the rectangle callback.
void __fastcall clear_dialog_message_005fce80(void* control, void*) {
    clear_multiline_rows_005fcee0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr);
    if (field<void*>(control, 0x1AE) && field<std::uint8_t>(control, 0x16)) {
        std::uint32_t point[2];
        auto* result = invoke<std::uint32_t*>(control, 0x84, point);
        auto* child = field<void*>(control, 0x1AE);
        const auto y = *reinterpret_cast<volatile std::uint32_t*>(result + 1);
        const auto x = *reinterpret_cast<volatile std::uint32_t*>(result);
        invoke<void>(child, 0x90, 0u, x, y);
        select_multiline_row_005fdd50(child, nullptr, 0);
    }
}

// Main 005FD0A0..005FD0DB retains the native 8-KiB temporary and null no-op.
std::uint32_t __fastcall set_dialog_message_005fd0a0(void* control, void*, const std::uint8_t* text) {
    std::uint16_t wide[4096];
    if (!text) return 0;
    widen_font_bytes_005faa60(wide, text);
    return set_layout_text_005fcf60(control, nullptr, wide);
}

// Main 006039F0..00603A21 captures the message control before callbacks.
std::uint32_t __fastcall show_message_dialog_006039f0(void* dialog, void*, const std::uint8_t* text) {
    auto* message = field<void*>(dialog, 0x10);
    field<std::uint32_t>(dialog, 8) = 0xABC;
    clear_dialog_message_005fce80(message, nullptr);
    set_dialog_message_005fd0a0(message, nullptr, static_cast<const std::uint8_t* volatile&>(text));
    run_window_dialog_00602f10(dialog, nullptr, 0);
    return field<std::uint32_t>(dialog, 8);
}

// Main 00602F10..00602F5A retains the session across all callbacks.
void __fastcall run_window_dialog_00602f10(void* dialog, void*, std::uint32_t parameter) {
    auto* session = field<void*>(dialog, 4);
    invoke<void>(session, 0x4C);
    detach_dialog_session_0060ea20(session);
    select_dialog_session_0060eb60(session);
    enter_profile_session_0060e8b0();
    const auto forwarded = static_cast<volatile std::uint32_t&>(parameter);
    if (forwarded) invoke<void>(session, 0x50, forwarded);
    run_view_manager_0060e910();
    clear_profile_input_005d0050();
    leave_profile_session_0060e8d0();
    attach_dialog_session_0060ea40(session);
}

// Main 0060EA20..0060EA3A obtains the manager again after the null check.
void __cdecl detach_dialog_session_0060ea20(void* session) {
    if (!get_view_manager_0060ebc0()) return;
    auto* current = static_cast<void* volatile&>(session);
    notify_dialog_session_0060fc50(get_view_manager_0060ebc0(), nullptr, current);
}

// Main 0060FC50..0060FC5B ignores the manager receiver.
void __fastcall notify_dialog_session_0060fc50(ViewManager*, void*, void* session) {
    invoke<void>(session, 0x20);
}

// Main 0060EB60..0060EB81. The null exits define AL only.
std::uint8_t __cdecl select_dialog_session_0060eb60(void* session) {
    if (!get_view_manager_0060ebc0()) return 0;
    auto* current = static_cast<void* volatile&>(session);
    if (!current) return 0;
    return select_view_resource_0060f730(get_view_manager_0060ebc0(), nullptr, current);
}
}
