#pragma once
#include "layout_layered_methods.h"
#include "layout_layered_text.h"

namespace nr2003::menus {
extern void* const layout_composite_button_table_006f9e90[35];
extern void* const layout_bitmap_text_sprite_table_006f9c28[];
void* __fastcall initialize_layout_control_0060bfd0(void*, void*, LayoutCursor*);
void __fastcall build_composite_button_0060c190(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, const char*, const char*, std::int32_t*,
    std::int32_t*, const char*, const char*, const char*, const char*, const char*, std::uint32_t);
void __fastcall dispose_composite_button_0060c3b0(void*, void*);
std::uint32_t __fastcall apply_composite_button_state_0060c4e0(void*, void*, std::uint32_t);
void* __fastcall destroy_composite_button_0060d3e0(void*, void*, std::uint32_t);
void* __fastcall initialize_bitmap_text_sprite_0060a760(void*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, void*);
std::uint32_t __fastcall replace_composite_bitmap_0060a840(void*, void*, void*);
std::uint32_t __fastcall set_composite_text_layer_0060a8a0(void*, void*, std::uint32_t,
    std::uint32_t, std::uint32_t, const char*, std::uint32_t);
std::uint32_t __fastcall set_composite_layer_color_0060a8f0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall merge_composite_bounds_0060a920(void*, void*);
std::uint32_t __fastcall set_composite_button_checked_0060d390(void*, void*, std::uint32_t);
std::uint32_t __fastcall composite_button_payload_0060d3b0(void*, void*, std::uint32_t*);
std::uint32_t __fastcall composite_button_checked_0060d3d0(void*, void*);
std::uint32_t __fastcall set_composite_button_text_0060ce90(void*, void*, std::uint32_t);
}
