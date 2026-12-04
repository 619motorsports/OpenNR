#pragma once

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct PixelSurface {
    std::uint32_t format;
    std::int32_t width;
    std::int32_t height;
    std::uint32_t stride;
    std::uint8_t* pixels;
    std::uint32_t allocation_size;

    std::uint8_t* read_color(std::uint8_t* output, std::int32_t x, std::int32_t y) const;
    void write_color(std::uint32_t color, std::int32_t x, std::int32_t y);
    std::uint8_t* read_rgb565(std::uint8_t* output, std::int32_t x, std::int32_t y) const;
    void write_rgb565(std::uint32_t color, std::int32_t x, std::int32_t y);
};

static_assert(sizeof(void*) == 4);
static_assert(sizeof(PixelSurface) == 24);
static_assert(offsetof(PixelSurface, format) == 0);
static_assert(offsetof(PixelSurface, width) == 4);
static_assert(offsetof(PixelSurface, height) == 8);
static_assert(offsetof(PixelSurface, stride) == 0x0c);
static_assert(offsetof(PixelSurface, pixels) == 0x10);
static_assert(offsetof(PixelSurface, allocation_size) == 0x14);

}
