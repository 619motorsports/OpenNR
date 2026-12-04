#pragma once

#include "renderer_texture_image_lifetime.h"

namespace nr2003::menus {

std::uint32_t __cdecl load_texture_path_005d3b60(const char *, void **);
std::uint32_t __cdecl load_texture_file_005d3bb0(PapyFile *, void **,
                                                 std::uint32_t, std::uint32_t,
                                                 std::uint32_t);
std::uint32_t __cdecl bind_texture_path_005d3d80(const char *, void **);
std::uint32_t __cdecl bind_texture_image_005d39d0(void *, void **,
                                                  std::uint32_t);
void __cdecl retain_graphics_object_005d3e50(void *);
void __cdecl retain_graphics_object_005d3e80(void *);

void check_renderer_texture_references();

} // namespace nr2003::menus

namespace nr2003::server {
std::uint32_t __cdecl load_texture_path_005d3670(const char *, void **);
std::uint32_t __cdecl load_texture_file_005d36c0(PapyFile *, void **,
                                                 std::uint32_t, std::uint32_t,
                                                 std::uint32_t);
std::uint32_t __cdecl bind_texture_path_005d3890(const char *, void **);
std::uint32_t __cdecl bind_texture_image_005d34e0(void *, void **,
                                                  std::uint32_t);
void __cdecl retain_graphics_object_005d3960(void *);
} // namespace nr2003::server
