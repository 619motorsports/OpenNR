#include "window_dialog_commands.h"
#include "view_manager_pump.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0075639C..0075639E and 007563A0..007563A3, without alignment padding.
const char dialog_ok_label_0075639c[3] = "Ok";
const char dialog_yes_label_007563a0[4] = "Yes";

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// Main 005FD9A0..005FD9A2 is the genuine one-argument no-op.
void __fastcall dialog_control_noop_005fd9a0(void*, void*, const char*) {}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// Main 00603F70..00603F98 captures the table before publishing the active dialog.
void __cdecl show_error_dialog_00603f70(const std::uint8_t* text) {
    auto* dialog = *error_window_dialog_00f727cc;
    if (!dialog) return;
    auto* message = static_cast<const std::uint8_t* volatile&>(text);
    auto* table = field<const volatile std::uintptr_t*>(dialog, 0);
    auto* previous = *active_window_dialog_00f727c0;
    *active_window_dialog_00f727c0 = dialog;
    reinterpret_cast<void(__thiscall*)(void*, const std::uint8_t*)>(table[0x24 / 4])(dialog, message);
    *active_window_dialog_00f727c0 = previous;
}

// Main 00603FC0..00604009 reads the public message word after the label callback.
__declspec(noinline) std::uint32_t __cdecl show_labeled_dialog_00603fc0(const std::uint8_t* text, const char* label) {
    auto* dialog = *ok_cancel_window_dialog_00f727d0;
    if (!dialog) return 0xABC;
    auto* caption = static_cast<const char* volatile&>(label);
    auto* previous = *active_window_dialog_00f727c0;
    *active_window_dialog_00f727c0 = dialog;
    auto* button = field<void*>(dialog, 0x15);
    auto* button_table = field<const volatile std::uintptr_t*>(button, 0);
    reinterpret_cast<void(__thiscall*)(void*, const char*)>(button_table[0x30 / 4])(button, caption);
    auto* message = static_cast<const std::uint8_t* volatile&>(text);
    std::uint32_t result;
    do {
        auto* current = *ok_cancel_window_dialog_00f727d0;
        auto* table = field<const volatile std::uintptr_t*>(current, 0);
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint8_t*)>(table[0x24 / 4])(current, message);
    } while (result == 0xAC1);
    *active_window_dialog_00f727c0 = previous;
    return result;
}

// Main 00603FA0..00603FB2.
std::uint32_t __cdecl show_ok_cancel_dialog_00603fa0(const std::uint8_t* text) {
    return show_labeled_dialog_00603fc0(text, dialog_ok_label_0075639c);
}

// Main 00604010..00604022.
std::uint32_t __cdecl show_yes_cancel_dialog_00604010(const std::uint8_t* text) {
    return show_labeled_dialog_00603fc0(text, dialog_yes_label_007563a0);
}

// Main 00604030..0060406E retains the first receiver and refreshes it only on retry.
std::uint32_t __cdecl show_yes_no_cancel_dialog_00604030(const std::uint8_t* text) {
    auto* dialog = *yes_no_cancel_window_dialog_00f727d4;
    if (!dialog) return 0xABC;
    auto* message = static_cast<const std::uint8_t* volatile&>(text);
    auto* previous = *active_window_dialog_00f727c0;
    *active_window_dialog_00f727c0 = dialog;
    std::uint32_t result;
    while (true) {
        auto* table = field<const volatile std::uintptr_t*>(dialog, 0);
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint8_t*)>(table[0x24 / 4])(dialog, message);
        if (result != 0xAC1) break;
        dialog = *yes_no_cancel_window_dialog_00f727d4;
    }
    *active_window_dialog_00f727c0 = previous;
    return result;
}

// Main 00604070..006040AE has the distinct missing-dialog result 0xABD.
std::uint32_t __cdecl show_yes_no_delete_dialog_00604070(const std::uint8_t* text) {
    auto* dialog = *yes_no_delete_window_dialog_00f727d8;
    if (!dialog) return 0xABD;
    auto* message = static_cast<const std::uint8_t* volatile&>(text);
    auto* previous = *active_window_dialog_00f727c0;
    *active_window_dialog_00f727c0 = dialog;
    std::uint32_t result;
    while (true) {
        auto* table = field<const volatile std::uintptr_t*>(dialog, 0);
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint8_t*)>(table[0x24 / 4])(dialog, message);
        if (result != 0xAC1) break;
        dialog = *yes_no_delete_window_dialog_00f727d8;
    }
    *active_window_dialog_00f727c0 = previous;
    return result;
}
}
