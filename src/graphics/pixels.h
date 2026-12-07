#pragma once
#include "../platform/msvc_alias.h"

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

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PixelSurface) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, format) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, width) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, height) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, stride) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, pixels) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(PixelSurface, allocation_size) == 0x14), "");

}
