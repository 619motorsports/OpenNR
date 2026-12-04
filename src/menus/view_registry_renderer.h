#pragma once

#include <cstdint>

namespace nr2003::menus {

extern std::uint32_t registry_renderer_bounds_enabled_00f5e860[];
extern std::uint32_t registry_renderer_extent_00f5e864[];
extern std::uint32_t registry_renderer_width_00f5e868[];
extern std::uint32_t registry_renderer_stride_00f5e86c[];
extern std::int32_t registry_renderer_right_00f5e870[];
extern std::uint32_t registry_renderer_start_00754638[];
extern std::int32_t registry_renderer_left_0075463c[];

void __cdecl begin_registry_renderer_005d4430(std::int32_t, std::int32_t);
void __cdecl set_registry_renderer_bounds_005d43c0(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __cdecl set_registry_renderer_viewport_005d4380(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __cdecl present_registry_renderer_005d4100(std::uint32_t, const void*);
void __cdecl draw_registry_renderer_text_005d4340(std::int32_t, std::int32_t, const char*, std::uint32_t, std::uint32_t);
std::uint8_t* __cdecl construct_registry_color_0047aa90(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl query_registry_renderer_005d4410(std::uint32_t*);
void __cdecl fill_registry_renderer_005d4180(std::int32_t, std::int32_t, std::int32_t, std::int32_t, const void*);

}
