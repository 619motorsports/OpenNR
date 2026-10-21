#include "window_dialog_virtual.h"
#include "application_view_session.h"
#include "core/series_selection.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00438C20..00438C3F.
void* __fastcall destroy_dialog_listener_base_00438c20(void* listener, void*, std::uint32_t flags) {
    const auto release = static_cast<volatile std::uint32_t&>(flags) & 1u;
    field<void* const*>(listener, 0) = dialog_listener_base_table_006ee8d0;
    if (release) mem_free_005cfccc(listener);
    return listener;
}
// Main 006046E0..006046FF.
void* __fastcall destroy_dialog_listener_006046e0(void* listener, void*, std::uint32_t flags) {
    const auto release = static_cast<volatile std::uint32_t&>(flags) & 1u;
    field<void* const*>(listener, 0) = dialog_listener_base_table_006ee8d0;
    if (release) mem_free_005cfccc(listener);
    return listener;
}
// Main 006046D0..006046D9.
void __fastcall bind_dialog_listener_006046d0(void* listener, void*, void* dialog) {
    field<void*>(listener, 4) = dialog;
}
// Main 00602F60..00602F71.
void __fastcall cancel_dialog_listener_00602f60(void* listener, void*) {
    if (auto* dialog = field<void*>(listener, 4)) set_dialog_result_00603de0(dialog, nullptr, 0xABE);
}
// Main 00604750..0060476B compares inline bytes, not the stored pointers.
std::uint32_t __fastcall equal_dialog_listener_00604750(void* listener, void*, const void* other) {
    return core::compare_strings_006c6530(static_cast<const char*>(listener) + 4,
        static_cast<const char*>(other) + 4) == 0;
}
// Main 00604770..0060478F.
std::uint8_t __fastcall less_dialog_listener_00604770(void* listener, void*, const void* other) {
    return core::compare_strings_006c6530(static_cast<const char*>(listener) + 4,
        static_cast<const char*>(other) + 4) < 0;
}
// Main 00603DE0..00603DEE.
void __fastcall set_dialog_result_00603de0(void* dialog, void*, std::uint32_t result) {
    field<std::uint32_t>(dialog, 8) = result;
    request_view_exit_0060e930();
}
}
