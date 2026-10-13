#pragma once

#include <cstdint>

namespace nr2003::menus {

extern void* renderer_module_00f5e84c;
extern void* renderer_window_00f5e850;
extern void* renderer_context_00f5e854;
extern void* renderer_auxiliary_00f5e858;
extern void* renderer_surface_00f5e85c;

std::int32_t __cdecl bind_renderer_005d3180(const char* path);
std::int32_t __cdecl unbind_renderer_005d3440();
std::int32_t __cdecl desktop_depth_005d3390();
std::int32_t __cdecl configure_renderer_005d31f0(std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __cdecl attach_renderer_window_005d3280(void*, std::uint32_t);
std::int32_t __cdecl close_renderer_context_005d33e0();
void __cdecl reset_renderer_005d36c0();
void __cdecl renderer_flag_off_005d3350();
void __cdecl renderer_flag_on_005d3370();
void __cdecl register_renderer_clone_005d5280();
void __cdecl register_renderer_release_005d52a0();
void* __cdecl create_renderer_clone_005d8690();
void* __cdecl renderer_clone_callback_005e3a30(void*, std::uint32_t);
void __cdecl renderer_release_callback_005e3a60(void*);

}
