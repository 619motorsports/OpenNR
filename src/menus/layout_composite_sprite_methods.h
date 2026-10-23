#pragma once
#include "layout_composite_button.h"

namespace nr2003::menus {
extern void* const layout_bitmap_text_sprite_table_006f9c28[26];
void __fastcall dispose_bitmap_text_sprite_0060a7e0(void*, void*);
std::uint32_t __fastcall draw_bitmap_text_sprite_0060a810(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall invalidate_bitmap_text_sprite_0060cf80(void*, void*);
std::uint32_t __fastcall set_bitmap_text_sprite_order_0060cfb0(void*, void*, std::uint32_t);
std::uint32_t __fastcall bitmap_text_sprite_order_0060cfe0(void*, void*);
std::uint32_t __fastcall hide_bitmap_text_sprite_0060cff0(void*, void*);
std::uint32_t __fastcall show_bitmap_text_sprite_0060d020(void*, void*);
std::uint32_t __fastcall move_bitmap_text_sprite_0060d050(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall bitmap_text_sprite_ready_0060d0a0(void*, void*);
std::uint32_t __fastcall bitmap_text_sprite_live_0060d0d0(void*, void*);
void* __fastcall destroy_bitmap_text_sprite_0060d100(void*, void*, std::uint32_t);
}
