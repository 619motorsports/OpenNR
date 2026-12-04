#pragma once
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_control_lifetime.h"
#include "layout_tiled_button.h"
#include "button_audio_input.h"

namespace nr2003::menus {
extern void* const layout_slider_sprite_table_006f9138[26];
extern void* const layout_slider_table_006f91a0[37];
void* __fastcall initialize_slider_sprite_005fdf70(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall resize_slider_sprite_005fe130(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall dispose_slider_sprite_005fe1b0(void*, void*);
std::uint32_t __fastcall draw_slider_sprite_005fe210(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall initialize_layout_control_005fe3f0(void*, void*, LayoutCursor*);
void __fastcall dispose_layout_slider_005fe630(void*, void*);
std::uint32_t __fastcall set_slider_value_005fe660(void*, void*, std::uint32_t);
std::uint32_t __fastcall adjust_slider_value_005fe6a0(void*, void*, std::uint32_t);
std::uint32_t __fastcall focus_slider_005fe710(void*, void*);
std::uint32_t __fastcall blur_slider_005fe730(void*, void*, std::uint32_t);
std::uint32_t __fastcall enable_slider_005fe750(void*, void*);
std::uint32_t __fastcall disable_slider_005fe760(void*, void*);
std::uint32_t __fastcall show_slider_005fe770(void*, void*);
std::uint32_t __fastcall hide_slider_005fe790(void*, void*);
std::uint32_t __fastcall begin_slider_drag_005fe7b0(void*, void*);
std::uint32_t __fastcall move_slider_drag_005fe7d0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall slider_drag_contains_005fe8e0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall slider_drag_accepts_005fe930(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall end_slider_drag_005fe960(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall arm_slider_drag_005fe9c0(void*, void*);
std::uint32_t __fastcall disarm_slider_drag_005fea10(void*, void*);
std::uint32_t __fastcall dispatch_slider_event_005fea60(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall slider_value_from_position_005fec00(void*, void*, std::uint32_t);
std::uint32_t __fastcall slider_position_from_value_005fec60(void*, void*, std::uint32_t);
std::uint32_t __fastcall notify_slider_value_005feca0(void*, void*, std::uint32_t);
void* __fastcall destroy_slider_sprite_005ffa10(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_slider_range_005ffa40(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall slider_value_005ffa60(void*, void*);
std::uint32_t __fastcall slider_range_005ffa70(void*, void*, std::uint32_t*);
std::uint32_t __fastcall slider_dragging_005ffa90(void*, void*);
std::uint32_t __fastcall slider_accepts_value_005ffaa0(void*, void*, std::uint32_t);
void* __fastcall destroy_layout_slider_005ffad0(void*, void*, std::uint32_t);
void* __fastcall initialize_multiline_base_cursor_005fdbb0(void*, void*, LayoutCursor*);
void __fastcall dispose_multiline_base_005fdbe0(void*, void*);
void __cdecl resize_slider_bitmap_0061aa00(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl release_slider_bitmap_0061aa10(std::uint32_t);
}
