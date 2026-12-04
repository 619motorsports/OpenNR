#pragma once
#include "layout_tiled_button.h"

namespace nr2003::menus {
extern void* const layout_bitmap_observer_sprite_table_006fa910[26];
extern void* const layout_bitmap_observer_table_006fa978[29];
extern const char bitmap_observer_directory_0075667c[];
void* __fastcall initialize_layout_control_0061aca0(void*, void*, LayoutCursor*);
std::uint32_t __fastcall set_bitmap_observer_0061aee0(void*, void*, void*);
std::uint32_t __fastcall refresh_bitmap_observer_0061af30(void*, void*);
std::uint32_t __fastcall dispatch_bitmap_observer_0061af40(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall activate_bitmap_observer_0061b0f0(void*, void*);
std::uint32_t __fastcall deactivate_bitmap_observer_0061b140(void*, void*);
void __fastcall dispose_bitmap_observer_0061b180(void*, void*);
std::uint32_t __fastcall bind_bitmap_observer_view_0061b1f0(void*, void*, std::uint32_t);
void* __fastcall destroy_bitmap_observer_sprite_0061b210(void*, void*, std::uint32_t);
void* __fastcall destroy_bitmap_observer_0061b240(void*, void*, std::uint32_t);
void __fastcall draw_bitmap_observer_sprite_0061ac90(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl load_bitmap_observer_surface_0061aa60(void**, void*);
std::uint32_t __fastcall register_layout_allocation_00609e60(void*, void*);
std::uint32_t __fastcall register_cached_view_allocation_005fc510(void*, void*, void*);
std::uint32_t __cdecl register_view_allocation_0060eac0(void*, std::uint32_t);
std::uint32_t __cdecl route_view_value_0060e960(std::uint32_t);
std::uint32_t __cdecl current_view_value_0060e980();
}
