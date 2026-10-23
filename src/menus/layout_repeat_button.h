#pragma once
#include "layout_slider.h"
#include "layout_bitmap_observer.h"

namespace nr2003::menus {
extern void* const layout_repeat_button_sprite_table_006f9238[26];
extern void* const layout_repeat_button_table_006f92a0[36];
void* __fastcall initialize_repeat_button_sprite_005fed20(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall draw_repeat_button_sprite_005fed60(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall initialize_layout_control_005fed90(void*, void*, LayoutCursor*);
void __fastcall dispose_repeat_button_005ff3b0(void*, void*);
std::uint32_t __fastcall bind_repeat_button_event_005ff450(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_repeat_button_value_005ff470(void*, void*, std::uint32_t);
std::uint32_t __fastcall add_repeat_button_value_005ff4b0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_repeat_button_range_005ff4d0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall enter_repeat_button_005ff530(void*, void*);
std::uint32_t __fastcall leave_repeat_button_005ff550(void*, void*);
std::uint32_t __fastcall show_repeat_button_005ff570(void*, void*);
std::uint32_t __fastcall hide_repeat_button_005ff580(void*, void*);
std::uint32_t __fastcall apply_repeat_button_bitmap_005ff590(void*, void*);
std::uint32_t __fastcall tick_repeat_button_005ff610(void*, void*);
std::uint32_t __fastcall dispatch_repeat_button_event_005ff660(void*, void*, const std::uint32_t*);
void* __fastcall destroy_repeat_button_sprite_005ffb00(void*, void*, std::uint32_t);
std::uint32_t __fastcall repeat_button_value_005ffb30(void*, void*);
std::uint32_t __fastcall repeat_button_range_005ffb40(void*, void*, std::uint32_t*);
std::uint32_t __fastcall repeat_button_accepts_value_005ffb60(void*, void*, std::uint32_t);
void* __fastcall destroy_repeat_button_005ffb90(void*, void*, std::uint32_t);
}
