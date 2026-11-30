#pragma once

#include <cstdint>

namespace nr2003::core {
void *__cdecl load_crew_texture_004288e0(std::uint8_t *row,
                                         std::uint8_t *model);
void *__cdecl lookup_crew_texture_00574840(std::uint32_t index);
} // namespace nr2003::core

namespace nr2003::server {
void *__cdecl load_crew_texture_004288e0(std::uint8_t *row,
                                         std::uint8_t *model);
void *__cdecl lookup_crew_texture_00574350(std::uint32_t index);
} // namespace nr2003::server
