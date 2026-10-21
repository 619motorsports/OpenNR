#pragma once
#include "layout_group_create.h"
#include "window_dialog_events.h"

namespace nr2003::menus {
extern void* const layout_radio_group_table_006f9ba8[32];
extern std::uint32_t layout_group_bounds_00f727fc[4];
extern std::uint8_t layout_group_bounds_initialized_00f7280c;
void* __fastcall initialize_layout_control_0060a520(void*, void*, LayoutCursor*);
void __fastcall dispose_layout_group_0060a0b0(void*, void*);
std::uint32_t __cdecl radio_group_event_adapter_0060a0d0(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall bind_layout_group_event_0060a0f0(void*, void*, void*, std::uint32_t);
std::uint32_t __cdecl register_resource_event_0060e140(void*, const WindowDialogBinding*);
std::uint32_t __fastcall append_radio_group_child_0060a5d0(void*, void*, void*);
std::uint32_t __fastcall handle_radio_group_event_0060a5f0(void*, void*, void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall select_radio_group_index_0060a670(void*, void*, std::int32_t);
void* __fastcall layout_group_bounds_0060a200(void*, void*);
void __cdecl finalize_layout_group_bounds_0060a340();
std::uint32_t __fastcall offset_layout_group_0060a350(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall destroy_layout_group_0060a6d0(void*, void*, std::uint32_t);
void* __fastcall destroy_layout_record_group_0060a700(void*, void*, std::uint32_t);
void* __fastcall destroy_layout_radio_group_0060a730(void*, void*, std::uint32_t);
std::uint32_t __fastcall ignore_layout_group_event_0060a510(void*, void*, void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall unhandled_layout_group_event_005ff930(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall enter_layout_group_005fd960(void*, void*);
std::uint32_t __fastcall leave_layout_group_005fd970(void*, void*);
}
