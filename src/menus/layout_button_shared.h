#pragma once
#include "layout_controls.h"

namespace nr2003::menus {
extern std::uint8_t layout_bounds_initialized_00f727e8;
extern std::uint32_t layout_bounds_scratch_00f727ec[4];
extern std::uint8_t layout_default_selection_008ce020[];
std::uint32_t __fastcall layout_control_ready_005fdab0(void*, void*);
std::uint32_t __fastcall layout_control_false_005fd980(void*, void*);
std::uint32_t __fastcall layout_control_false_005fd990(void*, void*);
std::uint32_t __fastcall ignore_layout_control_word_00602a80(void*, void*, std::uint32_t);
std::uint32_t* __fastcall default_layout_selection_005fd9b0(void*, void*, std::uint32_t*);
std::uint32_t __fastcall set_layout_selection_005fd9c0(void*, void*, std::uint32_t);
std::uint32_t __fastcall layout_selection_005fd9d0(void*, void*);
std::uint32_t __fastcall layout_control_focus_byte_005fda10(void*, void*);
void* __fastcall layout_child_bounds_00609f30(void*, void*);
void __cdecl finalize_layout_bounds_00609fa0();
}
