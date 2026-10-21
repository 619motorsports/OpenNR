#pragma once

#include "window_dialogs.h"

namespace nr2003::menus {
extern const char dialog_ok_label_0075639c[3];
extern const char dialog_yes_label_007563a0[4];
void __fastcall dialog_control_noop_005fd9a0(void*, void*, const char*);

void __cdecl show_error_dialog_00603f70(const std::uint8_t*);
std::uint32_t __cdecl show_ok_cancel_dialog_00603fa0(const std::uint8_t*);
std::uint32_t __cdecl show_labeled_dialog_00603fc0(const std::uint8_t*, const char*);
std::uint32_t __cdecl show_yes_cancel_dialog_00604010(const std::uint8_t*);
std::uint32_t __cdecl show_yes_no_cancel_dialog_00604030(const std::uint8_t*);
std::uint32_t __cdecl show_yes_no_delete_dialog_00604070(const std::uint8_t*);
}
