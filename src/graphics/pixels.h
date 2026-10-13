#pragma once

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct PixelSurface {
    std::uint8_t unknown[12];
    std::uint32_t stride;
    std::uint8_t* pixels;

    std::uint8_t* read_rgb565(std::uint8_t* output, std::int32_t x, std::int32_t y) const;
    void write_rgb565(std::uint32_t color, std::int32_t x, std::int32_t y);
};

static_assert(sizeof(void*) == 4);
static_assert(sizeof(PixelSurface) == 20);
static_assert(offsetof(PixelSurface, stride) == 0x0c);
static_assert(offsetof(PixelSurface, pixels) == 0x10);

}
