#pragma once

#include <cstdint>

namespace nr2003::menus {

extern void *renderer_module_00f5e84c;
extern void *renderer_window_00f5e850;
extern void *renderer_context_00f5e854;
extern void *renderer_auxiliary_00f5e858;
extern void *renderer_surface_00f5e85c;

std::int32_t __cdecl bind_renderer_005d3180(const char *path);
std::int32_t __cdecl unbind_renderer_005d3440();
std::int32_t __cdecl desktop_depth_005d3390();
std::int32_t __cdecl configure_renderer_005d31f0(std::uint32_t, std::uint32_t,
                                                 std::uint32_t, std::uint32_t,
                                                 std::uint32_t, std::uint32_t,
                                                 std::uint32_t);
std::int32_t __cdecl attach_renderer_window_005d3280(void *, std::uint32_t);
std::int32_t __cdecl close_renderer_context_005d33e0();
void __cdecl reset_renderer_005d36c0();
void __cdecl warm_renderer_textures_005d4510();
void __cdecl renderer_flag_off_005d3350();
void __cdecl renderer_flag_on_005d3370();
void __cdecl register_renderer_clone_005d5280();
void __cdecl register_renderer_release_005d52a0();
void *__cdecl create_renderer_clone_005d8690();
std::uint32_t __cdecl create_session_renderer_resource_005d44f0(void **);
void __cdecl configure_renderer_ec_005d34a0(std::uint32_t, std::uint32_t);
void __cdecl set_renderer_100_005d3a60(std::uint32_t);
void __cdecl set_renderer_callbacks_005d4480(void *, void *, void *);
std::uint32_t __cdecl begin_renderer_e8_005d40c0();
void *__cdecl renderer_clone_callback_005e3a30(void *, std::uint32_t);
void __cdecl renderer_release_callback_005e3a60(void *);

} // namespace nr2003::menus

namespace nr2003::server {

std::uint32_t __cdecl
configure_renderer_005d2d00(std::uint32_t attach, std::uint32_t mode,
                            std::uint32_t adapter, std::uint32_t width,
                            std::uint32_t height, std::uint32_t format,
                            std::uint32_t enabled);
void __cdecl register_renderer_clone_005d4d90();
void __cdecl register_renderer_release_005d4db0();
std::uint32_t __cdecl query_renderer_modes_005d30b0(void **, std::uint32_t);
void *__cdecl get_renderer_surface_005d3100();
std::uint32_t __cdecl select_renderer_mode_005d3110(void *);

} // namespace nr2003::server
