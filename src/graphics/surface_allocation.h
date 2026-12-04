#pragma once

#include "pixels.h"

namespace nr::graphics {

extern std::uint32_t allocated_surface_bytes;

std::int32_t create_surface(PixelSurface** output, std::uint32_t format,
    std::int32_t width, std::int32_t height);
void release_surface(PixelSurface* surface);

}
