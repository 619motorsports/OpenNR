#pragma once
#include "layout_group_create.h"
#include "layout_repeat_button.h"
#include "layout_radio_group.h"

namespace nr2003::menus {
extern void* const layout_repeat_group_table_006f9330[37];
extern const char layout_repeat_group_format_00755e74[];
std::uint32_t __fastcall set_repeat_button_step_005ff4f0(void*, void*, std::uint32_t);
void* __fastcall initialize_layout_control_005ff710(void*, void*, LayoutCursor*);
std::uint32_t __fastcall disable_repeat_group_005ff7c0(void*, void*);
std::uint32_t __fastcall enable_repeat_group_005ff7d0(void*, void*);
std::uint32_t __fastcall refresh_repeat_group_label_005ff7e0(void*, void*);
std::uint32_t __fastcall bind_repeat_group_label_005ff850(void*, void*, void*);
std::uint32_t __fastcall bind_repeat_group_child_005ff880(void*, void*, void*);
std::uint32_t __fastcall ignore_repeat_group_geometry_005ffbc0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall destroy_repeat_group_005ffbd0(void*, void*, std::uint32_t);
}
