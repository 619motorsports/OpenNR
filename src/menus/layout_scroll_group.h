#pragma once
#include "layout_repeat_group.h"
namespace nr2003::menus {
extern void* const layout_scroll_group_table_006f9880[];
extern void* const layout_scroll_group_link_table_006f9874[];
extern void* const layout_scroll_group_link_base_table_006f9914[];
std::uint32_t __fastcall set_slider_step_005fece0(void*, void*, std::uint32_t);
std::uint32_t __fastcall attach_scroll_slider_006063e0(void*, void*, void*);
void* __fastcall initialize_layout_control_00606d40(void*, void*, LayoutCursor*);
}
