#include "window_dialog_virtual.h"
#include "view_manager_pump.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
using pump_detail::field;

// These are the actual native no-op and false-return entries.
// Main 005FAE40 (1 byte).
void __fastcall dialog_noop_005fae40(void*, void*) {}
// Main 005FB700..005FB702.
void __fastcall dialog_noop_005fb700(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}
// Main 005FB710 (1 byte).
void __fastcall dialog_noop_005fb710(void*, void*) {}
// Main 00436E40 (1 byte).
void __fastcall dialog_noop_00436e40(void*, void*) {}
// Main 00436E50 (1 byte).
void __fastcall dialog_noop_00436e50(void*, void*) {}
// Main 005FB720..005FB722.
std::uint8_t __fastcall dialog_false_005fb720(void*, void*) { return 0; }
// Main 00436E60..00436E64.
std::uint8_t __fastcall dialog_false_00436e60(void*, void*, std::uint32_t) { return 0; }

// Main 00604690..0060469A.
std::uint32_t __fastcall window_dialog_ready_00604690(void* dialog, void*) {
    return field<void*>(dialog, 4) != nullptr;
}
// Main 00604700..00604719.
std::uint32_t __fastcall file_dialog_ready_00604700(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<std::uint8_t>(dialog, 0x124);
}
// Main 00604790..006047A6.
std::uint32_t __fastcall message_dialog_ready_00604790(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10);
}
// Main 006047E0..006047FD.
std::uint32_t __fastcall error_dialog_ready_006047e0(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10) && field<std::uint8_t>(dialog, 0x14);
}
// Main 00604830..0060484D.
std::uint32_t __fastcall ok_cancel_dialog_ready_00604830(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10) && field<std::uint8_t>(dialog, 0x14);
}
// Main 00604880..0060489D.
std::uint32_t __fastcall yes_no_cancel_dialog_ready_00604880(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10) && field<std::uint8_t>(dialog, 0x14);
}
// Main 006048D0..006048ED.
std::uint32_t __fastcall yes_no_delete_dialog_ready_006048d0(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10) && field<std::uint8_t>(dialog, 0x14);
}
// Main 00604920..0060493D.
std::uint32_t __fastcall cancel_dialog_ready_00604920(void* dialog, void*) {
    return field<void*>(dialog, 4) && field<void*>(dialog, 0x10) && field<std::uint8_t>(dialog, 0x14);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
