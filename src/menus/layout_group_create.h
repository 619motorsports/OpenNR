#pragma once
#include "menus/layout_multiline_events.h"

namespace nr2003::menus {
extern void* const layout_group_table_006f9aa8[];
extern void* const layout_multiline_group_table_006f90a0[];
extern void* const layout_record_group_table_006f9b28[];
void* __fastcall initialize_layout_group_0060a010(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_group_values_0060a050(void*, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_multiline_group_005fdcb0(void*, void*, LayoutCursor*);
void* __fastcall initialize_multiline_group_values_005fdd00(void*, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_layout_control_0060a480(void*, void*, LayoutCursor*);
}
