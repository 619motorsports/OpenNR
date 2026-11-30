#pragma once

#include "layout_controls.h"

namespace nr2003::menus {
void __cdecl free_layout_event_tree_00609bd0(void*);
void __fastcall clear_layout_event_tree_00609c10(void*, void*);
void __fastcall dispose_layout_control_base_00609c30(void*, void*);
void* __fastcall destroy_layout_control_00609fe0(void*, void*, std::uint32_t);
void __fastcall dispose_layout_button_base_0061ac20(void*, void*);
void* __fastcall destroy_layout_button_list_0060d2d0(void*, void*, std::uint32_t);
void __fastcall dispose_layout_label_button_0060bdc0(void*, void*);
void* __fastcall destroy_layout_label_button_0060d360(void*, void*, std::uint32_t);
void __fastcall dispose_layout_bitmap_button_0060b810(void*, void*);
void* __fastcall destroy_layout_bitmap_button_0060d330(void*, void*, std::uint32_t);
}
