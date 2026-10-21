#include "window_dialog_virtual.h"
#include "application_profile.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00602ED0..00602F08 captures the session before resetting the table.
void __fastcall dispose_window_dialog_00602ed0(void* dialog, void*) {
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = window_dialog_base_table_006f9608;
    if (session) {
        release_view_resource_0060eb30(session);
        if (auto* cache = field<void*>(dialog, 0xC)) unload_profile_cache_005fc720(cache);
        field<void*>(dialog, 0xC) = nullptr;
        field<void*>(dialog, 4) = nullptr;
    }
}

// Main 006046A0..006046C1.
void* __fastcall destroy_window_dialog_006046a0(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 00604720..00604747 resets the embedded listener before session cleanup.
void* __fastcall destroy_file_dialog_00604720(void* dialog, void*, std::uint32_t flags) {
    field<void* const*>(dialog, 0x127) = dialog_listener_base_table_006ee8d0;
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if (flags & 1u) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 006047B0..006047D1.
void* __fastcall destroy_message_dialog_006047b0(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 00604800..00604821.
void* __fastcall destroy_error_dialog_00604800(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 00604850..00604871.
void* __fastcall destroy_ok_cancel_dialog_00604850(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 006048A0..006048C1.
void* __fastcall destroy_yes_no_cancel_dialog_006048a0(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 006048F0..00604911.
void* __fastcall destroy_yes_no_delete_dialog_006048f0(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
// Main 00604940..00604961.
void* __fastcall destroy_cancel_dialog_00604940(void* dialog, void*, std::uint32_t flags) {
    dispose_window_dialog_00602ed0(dialog, nullptr);
    if ((flags & 1u) && dialog) mem_free_005cfccc(dialog);
    return dialog;
}
}
