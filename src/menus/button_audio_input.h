#pragma once
#include "layout_controls.h"

namespace nr2003::menus {
std::uint32_t __fastcall button_input_mode_zero_0060ae30(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall button_input_mode_one_0060af80(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall button_input_mode_two_0060b080(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall dispatch_button_input_0060b1a0(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall enter_button_pointer_0060b230(void*, void*);
std::uint32_t __fastcall leave_button_pointer_0060b2a0(void*, void*);
std::uint32_t __fastcall press_button_control_0060b360(void*, void*);
std::uint32_t __fastcall release_button_control_0060b440(void*, void*);
std::uint32_t __fastcall activate_button_control_0061ac40(void*, void*);
std::uint32_t __fastcall clear_button_payload_00602a90(void*, void*, std::uint32_t*);
std::uint32_t __fastcall captured_foreground_input_005d0fd0(void*, void*);
}
