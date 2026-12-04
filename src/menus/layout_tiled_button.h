#pragma once
#include "layout_composite_button.h"

namespace nr2003::menus {
extern void* const layout_tiled_button_table_006f9f20[34];
extern void* const layout_tiled_sprite_table_006f9c90[26];
extern const std::uint32_t tiled_first_suffix_007564a8;
extern const std::uint16_t tiled_first_suffix_007564ac;
extern const std::uint8_t tiled_first_suffix_007564ae;
extern const std::uint32_t tiled_pressed_suffix_007564b0;
extern const std::uint16_t tiled_pressed_suffix_007564b4;
extern const std::uint8_t tiled_pressed_suffix_007564b6;
extern const std::uint32_t tiled_hover_suffix_007564b8;
extern const std::uint16_t tiled_hover_suffix_007564bc;
extern const std::uint8_t tiled_hover_suffix_007564be;
extern const std::uint32_t tiled_disabled_suffix_007564c0;
extern const std::uint16_t tiled_disabled_suffix_007564c4;
extern const std::uint8_t tiled_disabled_suffix_007564c6;
void* __fastcall initialize_layout_control_0060c6e0(void*, void*, LayoutCursor*);
void __fastcall dispose_tiled_button_0060c870(void*, void*);
std::uint32_t __fastcall load_tiled_button_surfaces_0060c930(void*, void*, void*);
void __cdecl tile_button_surface_0060cc60(void*, void*);
void __fastcall release_tiled_button_surfaces_0060cd00(void*, void*);
std::uint32_t __fastcall apply_tiled_button_state_0060cd60(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_tiled_button_text_0060ceb0(void*, void*, std::uint32_t);
void* __fastcall destroy_tiled_button_0060d410(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_tiled_sprite_text_0060a9b0(void*, void*, std::uint32_t);
void* __fastcall initialize_tiled_sprite_0060aa60(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, const char*, void*);
void __fastcall dispose_tiled_sprite_0060ab00(void*, void*);
void __fastcall draw_tiled_sprite_0060ab30(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall replace_tiled_sprite_bitmap_0060abd0(void*, void*, void*);
void* __fastcall destroy_tiled_sprite_0060d130(void*, void*, std::uint32_t);
void __cdecl copy_tiled_surface_0061a910(void*, std::uint32_t, std::uint32_t, void*);
void __cdecl clear_tiled_surface_0061a9d0(void*, std::uint32_t);
void __cdecl free_tiled_surface_0061a9e0(void*);
std::uint32_t __cdecl allocate_tiled_surface_0061a9f0(void**, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl draw_scaled_tiled_bitmap_0061a920(std::uint32_t, std::uint32_t, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}
